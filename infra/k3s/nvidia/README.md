# NVIDIA GPU support

Makes an NVIDIA GPU on the k3s node usable by pods. All scripts skip themselves when no NVIDIA GPU is present.

| Script | Runs as | Does |
|---|---|---|
| `setup-host.sh` | root | Installs/upgrades the NVIDIA driver (Ubuntu) and the NVIDIA container toolkit |
| `setup-display.sh` | root | Keeps Xorg on the GPU with the monitors, leaving the other GPUs to compute; run by `setup-host.sh` |
| `setup.sh` | user | Labels the node, installs the NVIDIA device plugin with time-slicing, runs an `nvidia-smi` smoke test pod |
| `uninstall.sh` | user | Removes the device plugin and node labels; leaves the host driver installed |
| `media_gpu.sh` | sourced | Chooses the GPU of speech to text, the voice and other media workloads ("Media GPU") |

## Usage

```bash
sudo ./setup-host.sh --check   # report what would change, change nothing
sudo ./setup-host.sh           # exit code 10 = reboot required, re-run afterwards
./setup.sh
```

`setup-host.sh` on a node where k3s is already running: a newly installed container toolkit is only picked up when k3s restarts.
A driver install requires a reboot, which covers that. Without a reboot, pass `--restart-k3s` (running pods keep running).

## Driver policy

- The driver is changed only when the loaded/installed driver is older than `NVIDIA_MIN_DRIVER_VERSION` (default 570).
- The package installed is the one `ubuntu-drivers devices` marks as recommended, or `NVIDIA_DRIVER_PACKAGE`.
- Before changing anything, the installed NVIDIA packages are recorded in `/var/backups/gucef-k3s/nvidia-packages-<timestamp>.txt`.
  Restore with `sudo apt-get install $(cat <file>)`. If the new driver fails to install, the script restores them automatically.
- Secure Boot: the kernel module signing key must be enrolled (MOK prompt) during the reboot.
- Distributions other than Ubuntu: install the driver and `nvidia-container-toolkit` manually.

## Display GPU

On a machine with more than one NVIDIA GPU, `setup-display.sh` writes `/etc/X11/xorg.conf`, so Xorg uses only the GPU with
the connected monitor (`NVIDIA_DISPLAY_GPU` chooses another one). It takes effect after a reboot or a restart of the display
manager; `nvidia-smi` then lists `Xorg` on that GPU only. Removing the file undoes it. An `xorg.conf` the script did not write
is left alone.

It is the main configuration file on purpose: a snippet in `xorg.conf.d` is also read by X servers started with their own
configuration file, such as those of xrdp, and a `Device` section for the nvidia driver stops them from starting (remote
desktop then shows an empty window).

## Using the GPU in a pod

```yaml
spec:
  runtimeClassName: nvidia
  containers:
    - name: app
      resources:
        limits:
          nvidia.com/gpu: 1
```

## Time-slicing

Each physical GPU is advertised as `GPU_TIMESLICE_REPLICAS` (default 4) `nvidia.com/gpu` resources, so several pods can share it.
VRAM is not isolated: the pods sharing a GPU must fit in its VRAM together. Budget VRAM per service, e.g. on a 12 GB card:

| Service | VRAM |
|---|---|
| LLM server (`../llm`) | ~10 GB, reserve configurable via `LLM_VRAM_RESERVE_MIB` |
| Speech-to-text (Whisper large-v3-turbo, int8_float16) | ~1.3 GB |
| Voice (`../tts`, ZONOS3-Mini, two requests at a time) | ~2.3 GB |

## Choosing GPUs

`setup.sh` records every GPU of the node in the annotation `gucef.org/gpus` (`uuid:vram-mib:role:compute-capability`, comma separated;
role `display` for the X server's GPU, `compute` for the others) and the driver version in `gucef.org/nvidia-driver`. Run it again after adding, removing or moving cards.

The device plugin hands out any GPU. A workload that needs particular GPUs, such as the LLM server (`../llm`), names them
in `NVIDIA_VISIBLE_DEVICES` (with `runtimeClassName: nvidia`) and requests no `nvidia.com/gpu`. The scheduler does not
count such a workload: a pod that requests `nvidia.com/gpu` can be given the same GPU.

## Media GPU

Speech to text (`../stt`), the voice (`../tts`) and later other media workloads share one GPU, chosen by `media_gpu.sh`:

| Machine | Media GPU |
|---|---|
| several GPUs | one that no other workload names in `NVIDIA_VISIBLE_DEVICES`: the display GPU first, then the most video memory; named, without an `nvidia.com/gpu` limit |
| one GPU | requested with `nvidia.com/gpu: 1`, unless the LLM server runs on it (then CPU) |
| no GPU, or none free | CPU |

`STT_GPU` / `TTS_GPU` in their `config.env` override it (`none`, or a GPU UUID). The choice is made when their
`setup.sh` runs: run it again after the LLM server changes GPUs. `./media_gpu_test.sh` tests the rules.

## Node labels

| Label | Value |
|---|---|
| `nvidia.com/gpu.present` | `true` (schedules the device plugin) |
| `gucef.org/gpu` | `nvidia` |
| `gucef.org/gpu-vram-mib` | VRAM of the smallest GPU in MiB |
| `gucef.org/gpu-count` | number of physical GPUs |
| `gucef.org/gpu-vram-total-mib` | VRAM of all GPUs together in MiB |

## Settings

Copy `config.env.example` to `config.env` (gitignored) and edit.

## Docker

Only k3s (containerd) is configured. To use the GPU from Docker on the same host as well:
`sudo nvidia-ctk runtime configure --runtime=docker && sudo systemctl restart docker`.
