# gucefPHYSICS

Rigid-body physics simulation module on top of gucefMATH and gucefGEOMETRY, supporting Float32, Float64 and deterministic fixed-point (Q32.32) worlds.

## Wave P1a foundation

- Module lifecycle and global singleton: `CModule`, `CPhysicsGlobal`, `CPhysicsEvents`.
- Core types and traits: `ETypes`, `physicstypes.h`, `CTPhysicsKindTraits`, `SPhysicsObjectId`.
- Collision filtering: `SPhysicsCollisionFilter`, `CPhysicsLayerMatrix` (64 x 64 symmetric bit matrix with named layers and DataNode serialization).
- World settings: `CTPhysicsWorldSettings` (`CORE::CIConfigurable`, exact DataNode and JSON round-trip including fixed-point decimal strings).
- Parallel execution and scratch memory: `CIPhysicsParallelExecutor`, `CPhysicsSerialExecutor`, `CPhysicsWorkerTaskConsumer`, `CPhysicsTaskPoolExecutor`, `CPhysicsStagedRun`, `CPhysicsStepArena`.

## Dependencies

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefGEOMETRY.
- Compiled with `-ffp-contract=off` (GCC/Clang) and `/fp:precise` (MSVC).
