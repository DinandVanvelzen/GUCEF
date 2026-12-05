"""Trains a Piper voice with piper1-gpl, inside the training image (train.sh starts it).

Goes on from the newest whole checkpoint of the run, else starts from the base voice. Beside what piper1-gpl does:
saves last.ckpt every few minutes and when asked to stop (SIGTERM, after the epoch), keeps a checkpoint at intervals,
writes progress.json, and speaks fixed sentences now and then into samples/ so the voice can be listened to.

The checkpoints it loads are Python pickles: the base voice (checked against its SHA-256 by train.sh) and those this
run wrote itself.
"""
import argparse, json, logging, os, signal, statistics, subprocess, sys, time, wave

try:
    import torch
    from lightning.pytorch.callbacks import Callback, ModelCheckpoint
    from piper.phoneme_ids import phonemes_to_ids
    from piper.phonemize_espeak import EspeakPhonemizer
    from piper.train.__main__ import VitsLightningCLI
    from piper.train.vits.dataset import VitsDataModule
    from piper.train.vits.lightning import VitsModel
except ImportError:  # outside the training image (tests of the parts that need none of this)
    Callback = object
    torch = None

sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import checkpoints  # noqa: E402

LOG = logging.getLogger("train")
STOP = False
OUT_OF_MEMORY = 75  # exit code: try again with a smaller batch
SMALLEST_BATCH = 4

# the "high" quality of Piper: a larger decoder (as the high checkpoints of rhasspy/piper-checkpoints were trained)
HIGH = ["--model.resblock", "1", "--model.resblock_kernel_sizes", "[3,7,11]",
        "--model.resblock_dilation_sizes", "[[1,3,5],[1,3,5],[1,3,5]]", "--model.upsample_rates", "[8,8,2,2]",
        "--model.upsample_initial_channel", "512", "--model.upsample_kernel_sizes", "[16,16,4,4]"]


def ask_to_stop(*_):
    global STOP
    STOP = True
    LOG.info("asked to stop: finishing this epoch")


def write_json(path, data):
    with open(path + ".tmp", "w", encoding="utf-8") as target:
        json.dump(data, target, indent=1)
    os.replace(path + ".tmp", path)


class Run(Callback):
    def __init__(self, args):
        self.args, self.times, self.mark, self.saved = args, [], None, time.time()
        self.last = os.path.join(args.run, "checkpoints", "last.ckpt")

    def save(self, trainer, epochs):
        # the note is taken away first: a checkpoint without it counts as the newest, one with a wrong one would not
        note = os.path.join(self.args.run, "checkpoints", "last.json")
        if os.path.exists(note):
            os.remove(note)
        trainer.save_checkpoint(self.last)
        write_json(note, {"epochs": epochs})
        self.saved = time.time()
        LOG.info("saved last.ckpt after %d epochs", epochs)

    def progress(self, trainer, state, epochs):
        median = statistics.median(self.times) if self.times else None
        losses = {k: round(float(v), 4) for k, v in trainer.callback_metrics.items()
                  if k in ("val_mel", "val_vocoder_mel", "train_mel", "loss_g", "loss_d")}
        data = {"state": state, "epochs": epochs, "max_epochs": trainer.max_epochs, "batch": self.args.batch,
                "seconds_per_epoch": round(median, 1) if median else "?",
                "eta_seconds": median * max(0, trainer.max_epochs - epochs) if median else None,
                "vram_peak_mib": torch.cuda.max_memory_reserved() // 2 ** 20 if torch.cuda.is_available() else 0,
                "losses": losses, "updated": int(time.time())}
        write_json(os.path.join(self.args.run, "progress.json"), data)
        return data

    def speak(self, trainer, model, epochs):
        """The fixed sentences, spoken by the model as it is. Never stops training."""
        try:
            with open(self.args.sentences, encoding="utf-8") as source:
                sentences = [line.strip() for line in source if line.strip()]
            folder = os.path.join(self.args.run, "samples", "epoch-%05d" % epochs)
            os.makedirs(folder, exist_ok=True)
            phonemizer = EspeakPhonemizer()
            rate = model.hparams.sample_rate
            was_training = model.model_g.training
            model.model_g.eval()
            devices = [model.device.index or 0] if model.device.type == "cuda" else []
            try:
                with torch.random.fork_rng(devices=devices), torch.inference_mode():
                    torch.manual_seed(1)
                    for number, sentence in enumerate(sentences, 1):
                        parts = []
                        for phonemes in phonemizer.phonemize(self.args.espeak_voice, sentence):
                            ids = torch.LongTensor(phonemes_to_ids(phonemes)).unsqueeze(0).to(model.device)
                            length = torch.LongTensor([ids.size(1)]).to(model.device)
                            audio = model(ids, length, [self.args.noise_scale, self.args.length_scale,
                                                        self.args.noise_w])
                            parts.append(audio.float().flatten().cpu())
                            parts.append(torch.zeros(rate // 4))
                        audio = torch.cat(parts)
                        audio = audio / max(0.01, float(audio.abs().max()))
                        with wave.open(os.path.join(folder, "%02d.wav" % number), "wb") as target:
                            target.setnchannels(1)
                            target.setsampwidth(2)
                            target.setframerate(rate)
                            target.writeframes((audio * 32767).short().numpy().tobytes())
            finally:
                model.model_g.train(was_training)
            LOG.info("samples written to %s", folder)
        except Exception:  # pragma: no cover - listening aid only
            LOG.warning("could not write samples", exc_info=True)

    def on_train_start(self, trainer, model):
        # after Lightning has set its own handlers
        signal.signal(signal.SIGTERM, ask_to_stop)
        signal.signal(signal.SIGINT, ask_to_stop)
        if trainer.current_epoch == 0:
            self.speak(trainer, model, 0)  # the base voice, to compare with
        self.mark = time.time()
        self.progress(trainer, "training", trainer.current_epoch)

    def on_train_epoch_end(self, trainer, model):
        now = time.time()
        self.times = (self.times + [now - self.mark])[-20:]
        self.mark = now
        epochs = trainer.current_epoch + 1
        end = STOP or epochs >= trainer.max_epochs
        if end or now - self.saved >= self.args.save_minutes * 60:
            self.save(trainer, epochs)
        if epochs % self.args.samples_every == 0 or epochs >= trainer.max_epochs:
            self.speak(trainer, model, epochs)
        state = "complete" if epochs >= trainer.max_epochs else "stopped" if STOP else "training"
        data = self.progress(trainer, state, epochs)
        LOG.info("epoch %d/%d  %s s/epoch  ETA %s  %s  peak %s MiB", epochs, trainer.max_epochs,
                 data["seconds_per_epoch"], checkpoints.hours(data["eta_seconds"]),
                 "  ".join("%s %.3f" % kv for kv in sorted(data["losses"].items())), data["vram_peak_mib"])
        if STOP:
            trainer.should_stop = True


def next_batch(batch):
    """The batch size to try after running out of video memory with this one, or None."""
    smaller = batch * 3 // 4
    return smaller if smaller >= SMALLEST_BATCH else None


def supervise(arguments, batch, command=None):
    """Runs training in a process of its own, and again with a smaller batch when the video memory does not do."""
    command = command or [sys.executable, os.path.abspath(__file__), "--worker"]
    child = None
    stopping = []

    def forward(number, _):
        stopping.append(number)
        if child is not None and child.poll() is None:
            child.send_signal(number)

    signal.signal(signal.SIGTERM, forward)
    signal.signal(signal.SIGINT, forward)
    while True:
        child = subprocess.Popen(command + arguments + ["--batch", str(batch)])
        code = child.wait()
        if code != OUT_OF_MEMORY or stopping:
            return code if code >= 0 else 128 - code
        batch = next_batch(batch)
        if batch is None:
            print("out of video memory even with a small batch", flush=True)
            return 1
        print("out of video memory: going on with batch %d" % batch, flush=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--run", required=True)
    parser.add_argument("--name", required=True)
    parser.add_argument("--base", required=True)
    parser.add_argument("--quality", default="medium", choices=["medium", "high"])
    parser.add_argument("--espeak-voice", required=True)
    parser.add_argument("--epochs", type=int, required=True)
    parser.add_argument("--batch", type=int, required=True)
    parser.add_argument("--precision", default="auto")
    parser.add_argument("--save-minutes", type=float, default=10)
    parser.add_argument("--samples-every", type=int, required=True)
    parser.add_argument("--keep-every", type=int, required=True)
    parser.add_argument("--sentences", required=True)
    parser.add_argument("--noise-scale", type=float, default=0.667)
    parser.add_argument("--noise-w", type=float, default=0.8)
    parser.add_argument("--length-scale", type=float, default=1.0)
    parser.add_argument("--reserve-mib", type=int, default=2000, help="video memory to leave free")
    parser.add_argument("--workers", type=int, default=4)
    args = parser.parse_args()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s: %(message)s")
    signal.signal(signal.SIGTERM, ask_to_stop)
    signal.signal(signal.SIGINT, ask_to_stop)

    torch.backends.cuda.matmul.allow_tf32 = True
    torch.backends.cudnn.allow_tf32 = True
    torch.backends.cudnn.deterministic = False
    if args.precision == "auto":
        # half the video memory and faster, where the GPU does it (Ampere and newer)
        args.precision = "bf16-mixed" if torch.cuda.is_bf16_supported() else "32-true"
    free, total = torch.cuda.mem_get_info()
    # a ceiling, so training runs out of memory itself rather than take what the other services on the GPU need
    share = max(0.1, min(1.0, (free // 2 ** 20 - args.reserve_mib) / (total // 2 ** 20)))
    torch.cuda.set_per_process_memory_fraction(share)
    LOG.info("%s: %d of %d MiB free, training may use %.0f%% of the whole, batch %d, %s", torch.cuda.get_device_name(),
             free // 2 ** 20, total // 2 ** 20, share * 100, args.batch, args.precision)

    run = args.run
    os.makedirs(os.path.join(run, "checkpoints"), exist_ok=True)
    resume = checkpoints.resume(run)
    done = next((e for e, n in reversed(checkpoints.checkpoints(run))
                 if resume and n == os.path.basename(resume)), 0)
    if done >= args.epochs:
        LOG.info("%d epochs are done already; raise --epochs to train on", done)
        return 0

    data = os.path.join(run, "dataset")
    cli = ["fit",
           "--seed_everything", "1234",
           "--data.voice_name", args.name,
           "--data.csv_path", os.path.join(data, "metadata.csv"),
           "--data.audio_dir", os.path.join(data, "audio"),
           "--data.espeak_voice", args.espeak_voice,
           "--data.cache_dir", os.path.join(run, "cache"),
           "--data.config_path", os.path.join(run, "config.json"),
           "--data.batch_size", str(args.batch),
           "--data.validation_split", "0.03",
           "--data.num_test_examples", "5",
           "--data.num_workers", str(args.workers),
           "--data.length_bucketing", "true",
           "--model.sample_rate", "22050",
           # the extra discriminator on spectra: fewer metallic artifacts, no cost when speaking
           "--model.use_mrd", "true",
           # the quality predictor would be fetched and run from the internet; the samples are there to listen to
           "--model.mos_metric", "none",
           "--trainer.max_epochs", str(args.epochs),
           "--trainer.default_root_dir", run,
           "--trainer.accelerator", "gpu",
           "--trainer.devices", "1",
           "--trainer.precision", args.precision,
           "--trainer.enable_progress_bar", "false",
           "--trainer.num_sanity_val_steps", "0",
           # numbers only, in metrics/: no audio, which would grow to gigabytes over a run
           "--trainer.logger", "lightning.pytorch.loggers.CSVLogger",
           "--trainer.logger.save_dir", run, "--trainer.logger.name", "metrics"]
    if args.quality == "high":
        cli += HIGH
    if resume:
        LOG.info("going on from %s (%d epochs)", resume, done)
        cli += ["--ckpt_path", resume]
    else:
        LOG.info("starting from the base voice %s", args.base)
        cli += ["--model.warmstart_ckpt", args.base]

    keep = os.path.join(run, "checkpoints")
    callbacks = [
        Run(args),
        ModelCheckpoint(dirpath=keep, monitor=None, save_top_k=-1, every_n_epochs=args.keep_every,
                        filename="epoch={epoch}", auto_insert_metric_name=False),
        ModelCheckpoint(dirpath=keep, monitor="val_mel", mode="min", save_top_k=1,
                        filename="best-mel-epoch={epoch}", auto_insert_metric_name=False),
    ]
    try:
        VitsLightningCLI(VitsModel, VitsDataModule, args=cli,
                         trainer_defaults={"max_epochs": -1, "callbacks": callbacks})
    except torch.OutOfMemoryError:
        LOG.error("OutOfMemoryError with batch %d", args.batch, exc_info=True)
        return OUT_OF_MEMORY
    return 0


if __name__ == "__main__":
    if "--worker" in sys.argv:
        sys.argv.remove("--worker")
        sys.exit(main())
    at = sys.argv.index("--batch")
    sys.exit(supervise(sys.argv[1:at] + sys.argv[at + 2:], int(sys.argv[at + 1])))
