# Picture models on the media GPU: measurements

The pictures are made on the media GPU, a 12 GB card that also holds the voice (zonos3) and speech to text (speaches).
Under load (three voices and two transcriptions at once) those two take about 8.3 GB together, and the voice keeps
part of what it took, so about 4 GB is left. The picture server gets a budget of 2.3 GiB of it; the rest of its
weights stay in main memory and are moved to the GPU part by part (stable-diffusion.cpp `--offload-to-cpu --max-vram`).
The budget changes the speed, not the picture.

Runtime: sd-server of stable-diffusion.cpp, tag `master-1221-9e2415c`, built for CUDA compute capability 8.6.
Pictures of 1024x1024 unless said otherwise, seed 42, the settings of `models.conf`. The time is from the request to
the PNG, the first picture after a start included. The video memory is the peak of the server process.

| Model | Licence | Files | Main memory | Budget | Video memory | Seconds per picture |
|---|---|---|---|---|---|---|
| Z-Image Turbo, Q8 (8 steps) | Apache 2.0 | 11 GB | 10.4 GiB | 3 GiB | 3922 MiB | 28.1, 27.4, 26.5 |
| Z-Image Turbo, Q8 | | | | 2 GiB | 2496 MiB | 30.8, 29.4, 29.7 |
| FLUX 3 Image Klein, Q8 (16 steps) | FLUX Kommunity | 11 GB | | 3 GiB | 3936 MiB | 52.0, 49.9, 49.9 |
| Ming-Image 0.2 Design (12 steps) | MIT | 43 GB | 39 GiB | 2.3 GiB | 2806 MiB | 61.2, 42.0, 42.7 |

Through the MCP server (`gucefMcpImage`, `image_generate`, 1152x896), with the same containers, users and read-only file
systems as the pod, 2.3 GiB budget:

| Model | Alone | During the voice and speech load | Peak of the whole GPU during the load |
|---|---|---|---|
| Z-Image Turbo | 31.6 s, 28.5 s; 2692 MiB | 38.3 s, 38.2 s | 10843 of 12288 MiB |
| Ming-Image 0.2 Design | | 69.2 s, 55.9 s | 11241 of 12288 MiB |

The voice and speech to text answered during and after every run.

## What the pictures show

Three prompts: a photograph of an old fisherman, a bakery front with the texts "Jarvis Bakery" and "Fresh bread
daily", and a watercolour of a fox reading under a glowing mushroom at dusk. Samples are outside the repository, in
`~/image-samples/<model>/` on the machine they were made on.

- **Z-Image Turbo**: a convincing photograph; both texts exactly right; a clean storybook watercolour. A portrait of a
  laughing woman and a lighthouse in a storm were of the same level.
- **FLUX 3 Klein**: the most pleasing light in the photograph and a fine watercolour, but invented lettering on a
  neighbouring shop, and the dusk was not there. Twice as slow as Z-Image.
- **Ming-Image 0.2 Design**: the most natural photograph and the richest illustration (dusk, detail), but "daily daily."
  on the board and made-up small text on a poster. Its text encoder runs only in BF16 here (37 GB; the int8 and w4a8
  files are refused by this sd-server), and decoding falls back to tiles within the budget.
- Ming-Image is first among open models on the Artificial Analysis text-to-image ranking, FLUX 3 Klein fourth,
  Z-Image Turbo lower; the models in between (MiniMax H3-Image, Qwen-Image 2.1) have licences that do not allow free
  use.

## Choice

`zimage` is the default: its pictures hold their own against the other two, its text is the most reliable, it is the
fastest (half a minute, which matters while someone waits in a call), it needs a quarter of the files and main memory
of Ming-Image, and it has the most permissive licence. `IMAGEGEN_MODEL=ming` in `config.env` gives the finer
illustrations of Ming-Image for about twice the wait.
