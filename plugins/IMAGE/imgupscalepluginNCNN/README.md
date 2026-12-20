# imgupscalepluginNCNN

gucefIMAGE upscaler "realesrgan": Real-ESRGAN neural networks on ncnn, with Vulkan or on the CPU.

## Main classes

`CRealEsrganImageUpscaler`.

## Dependencies and users

- Built as: shared library for linux, mswin.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, ncnn.
- Loaded at run time through the plugin system by the application that wants it.
