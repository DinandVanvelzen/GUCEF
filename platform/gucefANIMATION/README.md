# gucefANIMATION

Skeletal animation: skeletons, poses, clips, animation graphs and state machines, blending, retargeting, inverse kinematics and procedural motion, cloth and hair data, and the codecs and binary formats for clips and skeletons.

## Main classes

`CAnimationClip`, `CAnimationClipEditor`, `CAnimationClipLibrary`; `CAnimationGraphDefinition` / `CAnimationGraphInstance` with `CIAnimationGraphNode` kinds; `CAnimationPlayer`; `CAnimationCodecRegistry` and `CIAnimationCodec`; `CChainRetargetProcessor`; `CFullBodyIkSolver`; `CClothSolver`.

## Muscle clips

`CMuscleSpaceDecoder` turns clips of humanoid muscle values into role space clips, with the limits, axes and reference angles of `CMuscleTable`
(`data/rigprofiles/humanoid.muscles.json`). A value of 0 is the middle of the range of a muscle; the reference pose, arms to the sides, is at the reference
angles. The position of such a clip is the centre of mass of the body in units of its height in the reference pose and its rotation that of the
torso, so `CMuscleBodyModel` finds the hips from the pose, with the masses and joints of the table. `SetReferencePose()` gives it the
joints of the avatar the clips were made for (`CMuscleReferenceRole`); the pose of the bones then follows that avatar. Foot goals become the goal tracks of
`CHumanoidFootIk`. Not decoded: the spreading of twists over the next bone, stretched limbs and translated bones.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefMATH, gucefGEOMETRY.
- Used by: AssetConverterLib, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, animpluginOGRE, animpluginOGRENEXT, assetcookerOGRE, assetcookerOGRECOMMON and 6 more; also test applications such as AssetConverterLib_TestApp, AssetWorkbenchStageOGRENEXT_TestApp, animpluginOGRENEXT_TestApp.
