# computebridgeMATH

Bridge between gucefMATH and gucefCOMPUTE: it adds multi core and accelerator providers to the batch kernels of gucefMATH, with a cost model that picks the provider per batch size.

## Main classes

`CMathBridgeGlobal`, `CMathAccelerator`, `CMathCostModel`, `CMathKernelDecls`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefCOMPUTE.
- Loaded at run time through the plugin system by the application that wants it.
