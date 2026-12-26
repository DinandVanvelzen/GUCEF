/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PHYSICS_PHYSICSTYPES_H
#define GUCEF_PHYSICS_PHYSICSTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsKindTraits;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorldSettings;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTMassProperties;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsMaterial;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSphereShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsCapsuleShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsBoxShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsCylinderShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsConeShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsConvexHullShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsMeshShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsHeightFieldShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsPlaneShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsCompoundShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsMutableCompoundShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsDecoratedShape;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsShapeDesc;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsShapeCooker;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsColliderDesc;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsCollider;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPersistentManifold;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTCollisionDispatchTable;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTContactCache;

template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsBodyDesc;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTSolverSet;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsStepContext;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTBroadphase;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTNarrowphase;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTContactModifier;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsStepEvents;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CIPhysicsObjectEventListener;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsEventDispatcher;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTContactSolver;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTJointSolver;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsJoint;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsBody;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSceneQueries;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTCharacterControllerSettings;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTCharacterController;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsDebugDraw;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsRenderInterpolator;
template < typename T, typename TPosition = T > class CTPhysicsBodyReplicationState;
template < typename T, typename TPosition = T > class CTPhysicsBodyBinder;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorldDescription;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSceneSettings;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsScene;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSceneNodeSync;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTBuiltinPhysicsScene;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsArticulation;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsActiveRagdoll;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsForceField;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsForceFieldManager;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWaterQueryInterface;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsBuoyancyBody;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsVehicle;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsTrackedVehicle;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTDeformableSolver;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsCloth;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsRope;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSoftBody;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsGeometryCollection;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsConnectivityGraph;
template < typename T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsFractureCooker;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsClusterUnion;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsFluidSystem;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld2D;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsScene2D;
template < typename T, typename TPosition = T > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsRewindBuffer;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/* Kind traits typedefs */
typedef CTPhysicsKindTraits< Float32 >                  TPhysicsKindTraits32;
typedef CTPhysicsKindTraits< Float64 >                  TPhysicsKindTraits64;
typedef CTPhysicsKindTraits< MATH::TFixed32_32 >        TPhysicsKindTraitsFixed;

/* World settings typedefs */
typedef CTPhysicsWorldSettings< Float32 >               CPhysicsWorldSettings;
typedef CTPhysicsWorldSettings< Float64 >               CPhysicsWorldSettings64;
typedef CTPhysicsWorldSettings< MATH::TFixed32_32 >     CPhysicsWorldSettingsFixed;

/* Mass properties typedefs */
typedef CTMassProperties< Float32 >                     CMassProperties;
typedef CTMassProperties< Float64 >                     CMassProperties64;
typedef CTMassProperties< MATH::TFixed32_32 >           CMassPropertiesFixed;

/* Material typedefs */
typedef CTPhysicsMaterial< Float32 >                    CPhysicsMaterial;
typedef CTPhysicsMaterial< Float64 >                    CPhysicsMaterial64;
typedef CTPhysicsMaterial< MATH::TFixed32_32 >          CPhysicsMaterialFixed;

/* Shape typedefs */
typedef CTPhysicsShape< Float32 >                       CPhysicsShape;
typedef CTPhysicsShape< Float64 >                       CPhysicsShape64;
typedef CTPhysicsShape< MATH::TFixed32_32 >             CPhysicsShapeFixed;

typedef CORE::CTSharedPtr< CPhysicsShape, MT::CMutex >       TPhysicsShapePtr;
typedef CORE::CTSharedPtr< CPhysicsShape64, MT::CMutex >     TPhysicsShape64Ptr;
typedef CORE::CTSharedPtr< CPhysicsShapeFixed, MT::CMutex >  TPhysicsShapeFixedPtr;

typedef CTPhysicsSphereShape< Float32 >                 CPhysicsSphereShape;
typedef CTPhysicsSphereShape< Float64 >                 CPhysicsSphereShape64;
typedef CTPhysicsSphereShape< MATH::TFixed32_32 >       CPhysicsSphereShapeFixed;

typedef CTPhysicsCapsuleShape< Float32 >                CPhysicsCapsuleShape;
typedef CTPhysicsCapsuleShape< Float64 >                CPhysicsCapsuleShape64;
typedef CTPhysicsCapsuleShape< MATH::TFixed32_32 >      CPhysicsCapsuleShapeFixed;

typedef CTPhysicsBoxShape< Float32 >                    CPhysicsBoxShape;
typedef CTPhysicsBoxShape< Float64 >                    CPhysicsBoxShape64;
typedef CTPhysicsBoxShape< MATH::TFixed32_32 >          CPhysicsBoxShapeFixed;

typedef CTPhysicsCylinderShape< Float32 >               CPhysicsCylinderShape;
typedef CTPhysicsCylinderShape< Float64 >               CPhysicsCylinderShape64;
typedef CTPhysicsCylinderShape< MATH::TFixed32_32 >     CPhysicsCylinderShapeFixed;

typedef CTPhysicsConeShape< Float32 >                   CPhysicsConeShape;
typedef CTPhysicsConeShape< Float64 >                   CPhysicsConeShape64;
typedef CTPhysicsConeShape< MATH::TFixed32_32 >         CPhysicsConeShapeFixed;

typedef CTPhysicsConvexHullShape< Float32 >             CPhysicsConvexHullShape;
typedef CTPhysicsConvexHullShape< Float64 >             CPhysicsConvexHullShape64;
typedef CTPhysicsConvexHullShape< MATH::TFixed32_32 >   CPhysicsConvexHullShapeFixed;

typedef CTPhysicsMeshShape< Float32 >                   CPhysicsMeshShape;
typedef CTPhysicsMeshShape< Float64 >                   CPhysicsMeshShape64;
typedef CTPhysicsMeshShape< MATH::TFixed32_32 >         CPhysicsMeshShapeFixed;

typedef CTPhysicsHeightFieldShape< Float32 >            CPhysicsHeightFieldShape;
typedef CTPhysicsHeightFieldShape< Float64 >            CPhysicsHeightFieldShape64;
typedef CTPhysicsHeightFieldShape< MATH::TFixed32_32 >  CPhysicsHeightFieldShapeFixed;

typedef CTPhysicsPlaneShape< Float32 >                  CPhysicsPlaneShape;
typedef CTPhysicsPlaneShape< Float64 >                  CPhysicsPlaneShape64;
typedef CTPhysicsPlaneShape< MATH::TFixed32_32 >        CPhysicsPlaneShapeFixed;

typedef CTPhysicsCompoundShape< Float32 >               CPhysicsCompoundShape;
typedef CTPhysicsCompoundShape< Float64 >               CPhysicsCompoundShape64;
typedef CTPhysicsCompoundShape< MATH::TFixed32_32 >     CPhysicsCompoundShapeFixed;

typedef CTPhysicsMutableCompoundShape< Float32 >        CPhysicsMutableCompoundShape;
typedef CTPhysicsMutableCompoundShape< Float64 >        CPhysicsMutableCompoundShape64;
typedef CTPhysicsMutableCompoundShape< MATH::TFixed32_32 > CPhysicsMutableCompoundShapeFixed;

typedef CTPhysicsDecoratedShape< Float32 >              CPhysicsDecoratedShape;
typedef CTPhysicsDecoratedShape< Float64 >              CPhysicsDecoratedShape64;
typedef CTPhysicsDecoratedShape< MATH::TFixed32_32 >    CPhysicsDecoratedShapeFixed;

typedef CTPhysicsShapeDesc< Float32 >                   CPhysicsShapeDesc;
typedef CTPhysicsShapeDesc< Float64 >                   CPhysicsShapeDesc64;
typedef CTPhysicsShapeDesc< MATH::TFixed32_32 >         CPhysicsShapeDescFixed;

typedef CTPhysicsShapeCooker< Float32 >                 CPhysicsShapeCooker;
typedef CTPhysicsShapeCooker< Float64 >                 CPhysicsShapeCooker64;
typedef CTPhysicsShapeCooker< MATH::TFixed32_32 >       CPhysicsShapeCookerFixed;

/* Collider typedefs */
typedef CTPhysicsColliderDesc< Float32 >                CPhysicsColliderDesc;
typedef CTPhysicsColliderDesc< Float64 >                CPhysicsColliderDesc64;
typedef CTPhysicsColliderDesc< MATH::TFixed32_32 >      CPhysicsColliderDescFixed;

typedef CTPhysicsCollider< Float32 >                    CPhysicsCollider;
typedef CTPhysicsCollider< Float64 >                    CPhysicsCollider64;
typedef CTPhysicsCollider< MATH::TFixed32_32 >          CPhysicsColliderFixed;

/* Collision pipeline typedefs */
typedef CTPersistentManifold< Float32 >                 CPersistentManifold;
typedef CTPersistentManifold< Float64 >                 CPersistentManifold64;
typedef CTPersistentManifold< MATH::TFixed32_32 >       CPersistentManifoldFixed;

typedef CTContactCache< Float32 >                       CContactCache;
typedef CTContactCache< Float64 >                       CContactCache64;
typedef CTContactCache< MATH::TFixed32_32 >             CContactCacheFixed;

typedef CTBroadphase< Float32, Float32 >                CBroadphase;
typedef CTBroadphase< Float32, Float64 >                CBroadphaseLarge;
typedef CTBroadphase< Float64, Float64 >                CBroadphase64;
typedef CTBroadphase< MATH::TFixed32_32, MATH::TFixed32_32 > CBroadphaseFixed;

typedef CTNarrowphase< Float32, Float32 >               CNarrowphase;
typedef CTNarrowphase< Float32, Float64 >               CNarrowphaseLarge;
typedef CTNarrowphase< Float64, Float64 >               CNarrowphase64;
typedef CTNarrowphase< MATH::TFixed32_32, MATH::TFixed32_32 > CNarrowphaseFixed;

/* Solver & event typedefs (Wave P3a) */
typedef CTContactModifier< Float32, Float32 >           CContactModifier;
typedef CTContactModifier< Float32, Float64 >           CContactModifierLarge;
typedef CTContactModifier< Float64, Float64 >           CContactModifier64;
typedef CTContactModifier< MATH::TFixed32_32, MATH::TFixed32_32 > CContactModifierFixed;

typedef CTPhysicsStepEvents< Float32, Float32 >         CPhysicsStepEvents;
typedef CTPhysicsStepEvents< Float32, Float64 >         CPhysicsStepEventsLarge;
typedef CTPhysicsStepEvents< Float64, Float64 >         CPhysicsStepEvents64;
typedef CTPhysicsStepEvents< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsStepEventsFixed;

typedef CIPhysicsObjectEventListener< Float32, Float32 > IPhysicsObjectEventListener;
typedef CIPhysicsObjectEventListener< Float32, Float64 > IPhysicsObjectEventListenerLarge;
typedef CIPhysicsObjectEventListener< Float64, Float64 > IPhysicsObjectEventListener64;
typedef CIPhysicsObjectEventListener< MATH::TFixed32_32, MATH::TFixed32_32 > IPhysicsObjectEventListenerFixed;

typedef CTPhysicsEventDispatcher< Float32, Float32 >    CPhysicsEventDispatcher;
typedef CTPhysicsEventDispatcher< Float32, Float64 >    CPhysicsEventDispatcherLarge;
typedef CTPhysicsEventDispatcher< Float64, Float64 >    CPhysicsEventDispatcher64;
typedef CTPhysicsEventDispatcher< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsEventDispatcherFixed;

typedef CTContactSolver< Float32, Float32 >             CContactSolver;
typedef CTContactSolver< Float32, Float64 >             CContactSolverLarge;
typedef CTContactSolver< Float64, Float64 >             CContactSolver64;
typedef CTContactSolver< MATH::TFixed32_32, MATH::TFixed32_32 > CContactSolverFixed;

/* Joint typedefs (Wave P3b) */
typedef CTJointSolver< Float32, Float32 >               CJointSolver;
typedef CTJointSolver< Float32, Float64 >               CJointSolverLarge;
typedef CTJointSolver< Float64, Float64 >               CJointSolver64;
typedef CTJointSolver< MATH::TFixed32_32, MATH::TFixed32_32 > CJointSolverFixed;

typedef CTPhysicsJoint< Float32, Float32 >              CPhysicsJoint;
typedef CTPhysicsJoint< Float32, Float64 >              CPhysicsJointLarge;
typedef CTPhysicsJoint< Float64, Float64 >              CPhysicsJoint64;
typedef CTPhysicsJoint< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsJointFixed;

/* Body desc typedefs */
typedef CTPhysicsBodyDesc< Float32, Float32 >           CPhysicsBodyDesc;
typedef CTPhysicsBodyDesc< Float32, Float64 >           CPhysicsBodyDescLarge;
typedef CTPhysicsBodyDesc< Float64, Float64 >           CPhysicsBodyDesc64;
typedef CTPhysicsBodyDesc< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsBodyDescFixed;

/* Solver set typedefs */
typedef CTSolverSet< Float32, Float32 >                 CPhysicsSolverSet;
typedef CTSolverSet< Float32, Float64 >                 CPhysicsSolverSetLarge;
typedef CTSolverSet< Float64, Float64 >                 CPhysicsSolverSet64;
typedef CTSolverSet< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSolverSetFixed;

/* World typedefs */
typedef CTPhysicsWorld< Float32, Float32 >              CPhysicsWorld;
typedef CTPhysicsWorld< Float32, Float64 >              CPhysicsWorldLarge;
typedef CTPhysicsWorld< Float64, Float64 >              CPhysicsWorld64;
typedef CTPhysicsWorld< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsWorldFixed;

/* Body typedefs */
typedef CTPhysicsBody< Float32, Float32 >               CPhysicsBody;
typedef CTPhysicsBody< Float32, Float64 >               CPhysicsBodyLarge;
typedef CTPhysicsBody< Float64, Float64 >               CPhysicsBody64;
typedef CTPhysicsBody< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsBodyFixed;

/* Scene queries & character controller typedefs (Wave P4a) */
typedef CTPhysicsSceneQueries< Float32, Float32 >       CPhysicsSceneQueries;
typedef CTPhysicsSceneQueries< Float32, Float64 >       CPhysicsSceneQueriesLarge;
typedef CTPhysicsSceneQueries< Float64, Float64 >       CPhysicsSceneQueries64;
typedef CTPhysicsSceneQueries< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSceneQueriesFixed;

typedef CTCharacterControllerSettings< Float32 >        CCharacterControllerSettings;
typedef CTCharacterControllerSettings< Float64 >        CCharacterControllerSettings64;
typedef CTCharacterControllerSettings< MATH::TFixed32_32 > CCharacterControllerSettingsFixed;

typedef CTCharacterController< Float32, Float32 >       CCharacterController;
typedef CTCharacterController< Float32, Float64 >       CCharacterControllerLarge;
typedef CTCharacterController< Float64, Float64 >       CCharacterController64;
typedef CTCharacterController< MATH::TFixed32_32, MATH::TFixed32_32 > CCharacterControllerFixed;

/* Presentation, replication & world serialization typedefs (Wave P4c) */
typedef CTPhysicsDebugDraw< Float32, Float32 >          CPhysicsDebugDraw;
typedef CTPhysicsDebugDraw< Float32, Float64 >          CPhysicsDebugDrawLarge;
typedef CTPhysicsDebugDraw< Float64, Float64 >          CPhysicsDebugDraw64;
typedef CTPhysicsDebugDraw< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsDebugDrawFixed;

typedef CTPhysicsRenderInterpolator< Float32, Float32 > CPhysicsRenderInterpolator;
typedef CTPhysicsRenderInterpolator< Float32, Float64 > CPhysicsRenderInterpolatorLarge;
typedef CTPhysicsRenderInterpolator< Float64, Float64 > CPhysicsRenderInterpolator64;
typedef CTPhysicsRenderInterpolator< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsRenderInterpolatorFixed;

typedef CTPhysicsBodyReplicationState< Float32, Float32 > CPhysicsBodyReplicationState;
typedef CTPhysicsBodyReplicationState< Float32, Float64 > CPhysicsBodyReplicationStateLarge;
typedef CTPhysicsBodyReplicationState< Float64, Float64 > CPhysicsBodyReplicationState64;
typedef CTPhysicsBodyReplicationState< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsBodyReplicationStateFixed;

typedef CTPhysicsBodyBinder< Float32, Float32 >         CPhysicsBodyBinder;
typedef CTPhysicsBodyBinder< Float32, Float64 >         CPhysicsBodyBinderLarge;
typedef CTPhysicsBodyBinder< Float64, Float64 >         CPhysicsBodyBinder64;
typedef CTPhysicsBodyBinder< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsBodyBinderFixed;

typedef CTPhysicsWorldDescription< Float32, Float32 >   CPhysicsWorldDescription;
typedef CTPhysicsWorldDescription< Float32, Float64 >   CPhysicsWorldDescriptionLarge;
typedef CTPhysicsWorldDescription< Float64, Float64 >   CPhysicsWorldDescription64;
typedef CTPhysicsWorldDescription< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsWorldDescriptionFixed;

/* Scene & backend typedefs (Wave P5a) */
typedef CTPhysicsSceneSettings< Float32, Float32 >      CPhysicsSceneSettings;
typedef CTPhysicsSceneSettings< Float32, Float64 >      CPhysicsSceneSettingsLarge;
typedef CTPhysicsSceneSettings< Float64, Float64 >      CPhysicsSceneSettings64;
typedef CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSceneSettingsFixed;

typedef CTPhysicsScene< Float32, Float32 >              CPhysicsScene;
typedef CTPhysicsScene< Float32, Float64 >              CPhysicsSceneLarge;
typedef CTPhysicsScene< Float64, Float64 >              CPhysicsScene64;
typedef CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSceneFixed;

typedef CTPhysicsSceneNodeSync< Float32, Float32 >      CPhysicsSceneNodeSync;
typedef CTPhysicsSceneNodeSync< Float32, Float64 >      CPhysicsSceneNodeSyncLarge;
typedef CTPhysicsSceneNodeSync< Float64, Float64 >      CPhysicsSceneNodeSync64;
typedef CTPhysicsSceneNodeSync< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSceneNodeSyncFixed;

typedef CTBuiltinPhysicsScene< Float32, Float32 >       CBuiltinPhysicsScene;
typedef CTBuiltinPhysicsScene< Float32, Float64 >       CBuiltinPhysicsSceneLarge;
typedef CTBuiltinPhysicsScene< Float64, Float64 >       CBuiltinPhysicsScene64;
typedef CTBuiltinPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 > CBuiltinPhysicsSceneFixed;

/* Articulations & active ragdolls typedefs (Wave P7) */
typedef CTPhysicsArticulation< Float32, Float32 >         CPhysicsArticulation;
typedef CTPhysicsArticulation< Float32, Float64 >         CPhysicsArticulationLarge;
typedef CTPhysicsArticulation< Float64, Float64 >         CPhysicsArticulation64;
typedef CTPhysicsArticulation< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsArticulationFixed;

typedef CTPhysicsActiveRagdoll< Float32, Float32 >        CPhysicsActiveRagdoll;
typedef CTPhysicsActiveRagdoll< Float32, Float64 >        CPhysicsActiveRagdollLarge;
typedef CTPhysicsActiveRagdoll< Float64, Float64 >        CPhysicsActiveRagdoll64;
typedef CTPhysicsActiveRagdoll< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsActiveRagdollFixed;

/* Force fields, buoyancy & vehicles typedefs (Wave P8) */
typedef CTPhysicsForceField< Float32, Float32 >           CPhysicsForceField;
typedef CTPhysicsForceField< Float32, Float64 >           CPhysicsForceFieldLarge;
typedef CTPhysicsForceField< Float64, Float64 >           CPhysicsForceField64;
typedef CTPhysicsForceField< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsForceFieldFixed;

typedef CTPhysicsForceFieldManager< Float32, Float32 >    CPhysicsForceFieldManager;
typedef CTPhysicsForceFieldManager< Float32, Float64 >    CPhysicsForceFieldManagerLarge;
typedef CTPhysicsForceFieldManager< Float64, Float64 >    CPhysicsForceFieldManager64;
typedef CTPhysicsForceFieldManager< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsForceFieldManagerFixed;

typedef CTPhysicsBuoyancyBody< Float32, Float32 >         CPhysicsBuoyancyBody;
typedef CTPhysicsBuoyancyBody< Float32, Float64 >         CPhysicsBuoyancyBodyLarge;
typedef CTPhysicsBuoyancyBody< Float64, Float64 >         CPhysicsBuoyancyBody64;
typedef CTPhysicsBuoyancyBody< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsBuoyancyBodyFixed;

typedef CTPhysicsVehicle< Float32, Float32 >              CPhysicsVehicle;
typedef CTPhysicsVehicle< Float32, Float64 >              CPhysicsVehicleLarge;
typedef CTPhysicsVehicle< Float64, Float64 >              CPhysicsVehicle64;
typedef CTPhysicsVehicle< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsVehicleFixed;

typedef CTPhysicsTrackedVehicle< Float32, Float32 >       CPhysicsTrackedVehicle;
typedef CTPhysicsTrackedVehicle< Float32, Float64 >       CPhysicsTrackedVehicleLarge;
typedef CTPhysicsTrackedVehicle< Float64, Float64 >       CPhysicsTrackedVehicle64;
typedef CTPhysicsTrackedVehicle< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsTrackedVehicleFixed;

/* Deformables typedefs (Wave P9) */
typedef CTDeformableSolver< Float32, Float32 >            CDeformableSolver;
typedef CTDeformableSolver< Float32, Float64 >            CDeformableSolverLarge;
typedef CTDeformableSolver< Float64, Float64 >            CDeformableSolver64;
typedef CTDeformableSolver< MATH::TFixed32_32, MATH::TFixed32_32 > CDeformableSolverFixed;

typedef CTPhysicsCloth< Float32, Float32 >                CPhysicsCloth;
typedef CTPhysicsCloth< Float32, Float64 >                CPhysicsClothLarge;
typedef CTPhysicsCloth< Float64, Float64 >                CPhysicsCloth64;
typedef CTPhysicsCloth< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsClothFixed;

typedef CTPhysicsRope< Float32, Float32 >                 CPhysicsRope;
typedef CTPhysicsRope< Float32, Float64 >                 CPhysicsRopeLarge;
typedef CTPhysicsRope< Float64, Float64 >                 CPhysicsRope64;
typedef CTPhysicsRope< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsRopeFixed;

typedef CTPhysicsSoftBody< Float32, Float32 >             CPhysicsSoftBody;
typedef CTPhysicsSoftBody< Float32, Float64 >             CPhysicsSoftBodyLarge;
typedef CTPhysicsSoftBody< Float64, Float64 >             CPhysicsSoftBody64;
typedef CTPhysicsSoftBody< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsSoftBodyFixed;

/* Fracture & destruction typedefs (Wave P10) */
typedef CTPhysicsGeometryCollection< Float32 >            CPhysicsGeometryCollection;
typedef CTPhysicsGeometryCollection< Float64 >            CPhysicsGeometryCollection64;
typedef CTPhysicsGeometryCollection< MATH::TFixed32_32 >  CPhysicsGeometryCollectionFixed;

typedef CTPhysicsConnectivityGraph< Float32 >             CPhysicsConnectivityGraph;
typedef CTPhysicsConnectivityGraph< Float64 >             CPhysicsConnectivityGraph64;
typedef CTPhysicsConnectivityGraph< MATH::TFixed32_32 >   CPhysicsConnectivityGraphFixed;

typedef CTPhysicsFractureCooker< Float32 >                CPhysicsFractureCooker;
typedef CTPhysicsFractureCooker< Float64 >                CPhysicsFractureCooker64;
typedef CTPhysicsFractureCooker< MATH::TFixed32_32 >      CPhysicsFractureCookerFixed;

typedef CTPhysicsClusterUnion< Float32, Float32 >         CPhysicsClusterUnion;
typedef CTPhysicsClusterUnion< Float32, Float64 >         CPhysicsClusterUnionLarge;
typedef CTPhysicsClusterUnion< Float64, Float64 >         CPhysicsClusterUnion64;
typedef CTPhysicsClusterUnion< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsClusterUnionFixed;

/* Fluids & granular particles typedefs (Wave P11) */
typedef CTPhysicsFluidSystem< Float32, Float32 >          CPhysicsFluidSystem;
typedef CTPhysicsFluidSystem< Float32, Float64 >          CPhysicsFluidSystemLarge;
typedef CTPhysicsFluidSystem< Float64, Float64 >          CPhysicsFluidSystem64;
typedef CTPhysicsFluidSystem< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsFluidSystemFixed;

/* Native 2D physics & rewind buffer typedefs (Wave P12) */
typedef CTPhysicsWorld2D< Float32, Float32 >              CPhysicsWorld2D;
typedef CTPhysicsWorld2D< Float32, Float64 >              CPhysicsWorld2DLarge;
typedef CTPhysicsWorld2D< Float64, Float64 >              CPhysicsWorld2D64;
typedef CTPhysicsWorld2D< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsWorld2DFixed;

typedef CTPhysicsScene2D< Float32, Float32 >              CPhysicsScene2D;
typedef CTPhysicsScene2D< Float32, Float64 >              CPhysicsScene2DLarge;
typedef CTPhysicsScene2D< Float64, Float64 >              CPhysicsScene2D64;
typedef CTPhysicsScene2D< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsScene2DFixed;

typedef CTPhysicsRewindBuffer< Float32, Float32 >         CPhysicsRewindBuffer;
typedef CTPhysicsRewindBuffer< Float32, Float64 >         CPhysicsRewindBufferLarge;
typedef CTPhysicsRewindBuffer< Float64, Float64 >         CPhysicsRewindBuffer64;
typedef CTPhysicsRewindBuffer< MATH::TFixed32_32, MATH::TFixed32_32 > CPhysicsRewindBufferFixed;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_PHYSICSTYPES_H ? */
