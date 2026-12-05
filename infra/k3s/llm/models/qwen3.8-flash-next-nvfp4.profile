# Model profile of ../setup.sh (see ../README.md#swapping-models)
# NVIDIA's 4-bit floating point quantization, on Basalt only. Faster than the Q4 of qwen3.8-flash-next and, by
# Basalt's measurements, slightly further from the full precision model.
PROFILE_DESCRIPTION="Qwen3.8 Flash-Next 125B MoE, NVFP4: fastest, Blackwell GPUs only"
PROFILE_ENGINES="basalt"
PROFILE_HF="nvidia/Qwen3.8-Flash-Next-NVFP4"
PROFILE_ALIAS="qwen3.8-flash-next-nvfp4"
PROFILE_DOWNLOAD_GB=132
PROFILE_MIN_VRAM_MIB=22000
PROFILE_MIN_TOTAL_MIB=131072
PROFILE_BASALT_PACK_REPO="jesdga/Qwen3.8-Flash-Next-Basalt"
PROFILE_BASALT_PACK_FILE="Qwen3.8-FN-NVFP4-DQ6_K.basalt"
PROFILE_BASALT_ENTRY='"kv": "int8", "reasoning-effort": "medium"'
PROFILE_BASALT_MIN_VRAM_MIB=22000
