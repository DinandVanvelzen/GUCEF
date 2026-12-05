"""Exports a checkpoint of a run as a Piper voice, NAME.onnx with NAME.onnx.json, inside the training image.

Only a checkpoint of the run itself is loaded (a Python pickle).
"""
import argparse, json, os, subprocess, sys, wave


def voice_config(config, name, language, quality, noise_scale, noise_w, length_scale):
    """The .onnx.json of the voice: what training wrote, plus what the voice service and Piper's tools read."""
    config = dict(config)
    config["dataset"] = name
    config["audio"] = dict(config.get("audio", {}), quality=quality)
    config["language"] = {"code": language}
    config["inference"] = {"noise_scale": noise_scale, "length_scale": length_scale, "noise_w": noise_w}
    return config


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--run", required=True)
    parser.add_argument("--checkpoint", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--name", required=True)
    parser.add_argument("--language", required=True)
    parser.add_argument("--quality", required=True)
    parser.add_argument("--noise-scale", type=float, required=True)
    parser.add_argument("--noise-w", type=float, required=True)
    parser.add_argument("--length-scale", type=float, required=True)
    args = parser.parse_args()
    folder = os.path.realpath(os.path.join(args.run, "checkpoints"))
    checkpoint = os.path.realpath(args.checkpoint)
    if os.path.dirname(checkpoint) != folder:
        sys.exit("only checkpoints of this run are loaded: %s is not in %s" % (args.checkpoint, folder))
    os.makedirs(args.out, exist_ok=True)
    model = os.path.join(args.out, args.name + ".onnx")
    subprocess.run([sys.executable, "-m", "piper.train.export_onnx", "--checkpoint", checkpoint,
                    "--output-file", model + ".new"], check=True)
    with open(os.path.join(args.run, "config.json"), encoding="utf-8") as source:
        config = voice_config(json.load(source), args.name, args.language, args.quality,
                              args.noise_scale, args.noise_w, args.length_scale)
    os.replace(model + ".new", model)
    with open(model + ".json", "w", encoding="utf-8") as target:
        json.dump(config, target, ensure_ascii=False, indent=2)
    # speaks one sentence with the exported voice: a model that cannot do that is of no use
    from piper import PiperVoice
    with wave.open(os.path.join(args.out, "check.wav"), "wb") as target:
        PiperVoice.load(model).synthesize_wav("This is the exported voice. How does it sound?", target)
    print("exported %s (and .json), check.wav beside it" % model)


if __name__ == "__main__":
    main()
