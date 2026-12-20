# gucefMATH

Math: scalars, vectors, matrices, quaternions, transforms, colour, coordinate systems, curves and splines, linear algebra, statistics, random numbers, noise, FFT, spherical harmonics and a dispatch table for batch kernels.

## Main classes

The `CTVector*`, `CTMatrix*`, `CTQuaternion`, `CTTransform*` templates; `CCoordinateSystem`; `CPcg32`, `CPerlinNoise`; `CRealFft`, `CComplexFft`; `CMathBatchDispatcher`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Used by: AssetConverter, AssetConverterLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT and 30 more; also test applications such as AssetConverterLib_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
