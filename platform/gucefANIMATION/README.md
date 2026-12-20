# gucefANIMATION

Skeletal animation: skeletons, poses, clips, animation graphs and state machines, blending, retargeting, inverse kinematics and procedural motion, cloth and hair data, and the codecs and binary formats for clips and skeletons.

## Main classes

`CAnimationClip`, `CAnimationClipEditor`, `CAnimationClipLibrary`; `CAnimationGraphDefinition` / `CAnimationGraphInstance` with `CIAnimationGraphNode` kinds; `CAnimationPlayer`; `CAnimationCodecRegistry` and `CIAnimationCodec`; `CChainRetargetProcessor`; `CFullBodyIkSolver`; `CClothSolver`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefMATH, gucefGEOMETRY.
- Used by: AssetConverterLib, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, animpluginOGRE, animpluginOGRENEXT, assetcookerOGRE, assetcookerOGRECOMMON and 6 more; also test applications such as AssetConverterLib_TestApp, AssetWorkbenchStageOGRENEXT_TestApp, animpluginOGRENEXT_TestApp.
