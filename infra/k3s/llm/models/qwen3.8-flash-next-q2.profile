# Model profile of ../setup.sh (see ../README.md#swapping-models)
# The part of the model outside the GPUs is held in memory instead of read from the disk as needed, and the large
# batch size sends prompts to the GPUs in bigger pieces: both make reading prompts several times faster.
# Sampling as Unsloth recommends for thinking mode; medium reasoning effort keeps agent turns short.
PROFILE_DESCRIPTION="Qwen3.8 Flash-Next 125B MoE, Q2: smaller and faster, lower quality"
PROFILE_HF="unsloth/Qwen3.8-Flash-Next-GGUF:UD-Q2_K_XL"
PROFILE_ALIAS="qwen3.8-flash-next"
PROFILE_DOWNLOAD_GB=80
PROFILE_MIN_VRAM_MIB=22000
PROFILE_MIN_TOTAL_MIB=98304
PROFILE_ARGS='--load-mode none --lazy-mode off -b 2048 -ub 2048 --jinja --temp 1.0 --top-p 0.95 --top-k 20 --min-p 0.0 --chat-template-kwargs {"reasoning_effort":"medium"}'
