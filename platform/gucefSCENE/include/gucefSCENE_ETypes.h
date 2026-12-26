/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_SCENE_ETYPES_H
#define GUCEF_SCENE_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_ETYPES_H
#include "gucefGEOMETRY_ETypes.h"
#define GUCEF_GEOMETRY_ETYPES_H
#endif /* GUCEF_GEOMETRY_ETYPES_H ? */

#ifdef __cplusplus

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::UInt8   UInt8;
typedef MATH::Int8    Int8;
typedef MATH::UInt16  UInt16;
typedef MATH::Int16   Int16;
typedef MATH::UInt32  UInt32;
typedef MATH::Int32   Int32;
typedef MATH::UInt64  UInt64;
typedef MATH::Int64   Int64;
typedef MATH::Float32 Float32;
typedef MATH::Float64 Float64;

/*-------------------------------------------------------------------------*/

/** Status codes returned by fallible gucefSCENE operations */
enum ESceneResult
{
    SCENERESULT_SUCCESS = 0         ,
    SCENERESULT_INVALID_ARGUMENT    ,
    SCENERESULT_NOT_FOUND           ,
    SCENERESULT_ALREADY_EXISTS      ,
    SCENERESULT_STALE_HANDLE        ,
    SCENERESULT_CYCLE_DETECTED      ,
    SCENERESULT_CAPACITY_REACHED    ,
    SCENERESULT_INVALID_STATE       ,
    SCENERESULT_SERIALIZATION_ERROR ,
    SCENERESULT_UNSUPPORTED
};
typedef enum ESceneResult TSceneResult;

/*-------------------------------------------------------------------------*/

/** Lifecycle states for an entity slot */
enum EEntityLifecycle
{
    ENTITYLIFECYCLE_FREE = 0        ,
    ENTITYLIFECYCLE_CREATED         ,
    ENTITYLIFECYCLE_INITIALIZED     ,
    ENTITYLIFECYCLE_ACTIVE          ,
    ENTITYLIFECYCLE_DORMANT         ,
    ENTITYLIFECYCLE_PENDING_DESTROY ,
    ENTITYLIFECYCLE_DESTROYED
};
typedef enum EEntityLifecycle TEntityLifecycle;

/*-------------------------------------------------------------------------*/

/** Simulation determinism profile of a scene world */
enum EDeterminismMode
{
    DETERMINISMMODE_FAST_SIM = 0          ,
    DETERMINISMMODE_REPRODUCIBLE_LOCAL    ,
    DETERMINISMMODE_DETERMINISTIC_LOCKSTEP
};
typedef enum EDeterminismMode TDeterminismMode;

/*-------------------------------------------------------------------------*/

/** Canonical 12-phase frame tick pipeline */
enum ESceneTickPhase
{
    SCENEPHASE_NET_RECEIVE = 0        , /**< Phase 0: drain inbound replication / lockstep inputs */
    SCENEPHASE_COMMAND_FLUSH_PRE      , /**< Phase 1: apply deferred structural commands */
    SCENEPHASE_FIXED_GAMEPLAY         , /**< Phase 2: fixed-step gameplay / scripts / AI */
    SCENEPHASE_PHYSICS_SYNC_IN        , /**< Phase 3: push kinematic / target transforms to physics */
    SCENEPHASE_PHYSICS_STEP           , /**< Phase 4: step physics world(s) */
    SCENEPHASE_PHYSICS_SYNC_OUT       , /**< Phase 5: pull dynamic transforms & contact events */
    SCENEPHASE_ANIMATION_UPDATE       , /**< Phase 6: evaluate animation graphs, root motion & sockets */
    SCENEPHASE_TRANSFORM_PROPAGATE    , /**< Phase 7: depth-bucketed dirty world-transform propagation */
    SCENEPHASE_AUDIO_SYNC             , /**< Phase 8: sync listener, emitters, Doppler & contact audio */
    SCENEPHASE_RENDER_SYNC            , /**< Phase 9: push camera-relative batches to ISceneRenderBridge(s) */
    SCENEPHASE_NET_SEND               , /**< Phase 10: pack dirty state deltas / lockstep hash */
    SCENEPHASE_POST_FRAME_CLEANUP     , /**< Phase 11: destroy pending entities, reset scratch arenas */

    SCENEPHASE_COUNT
};
typedef enum ESceneTickPhase TSceneTickPhase;

/*-------------------------------------------------------------------------*/

/** Replication authority mode per entity */
enum EEntityAuthorityMode
{
    ENTITYAUTH_LOCAL_ONLY = 0  ,
    ENTITYAUTH_HOST            ,
    ENTITYAUTH_OWNER           ,
    ENTITYAUTH_PREDICTED_OWNER ,
    ENTITYAUTH_PROPOSAL_VOTE   ,
    ENTITYAUTH_LOCKSTEP
};
typedef enum EEntityAuthorityMode TEntityAuthorityMode;

/*-------------------------------------------------------------------------*/

/** Transform dirty tracking bitmask */
enum ETransformDirtyFlags
{
    TRANSFORMDIRTY_NONE     = 0       ,
    TRANSFORMDIRTY_LOCAL    = 1 << 0  ,
    TRANSFORMDIRTY_WORLD    = 1 << 1  ,
    TRANSFORMDIRTY_BOUNDS   = 1 << 2  ,
    TRANSFORMDIRTY_NET      = 1 << 3  ,
    TRANSFORMDIRTY_RENDER   = 1 << 4
};
typedef UInt32 TTransformDirtyFlags;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_ETYPES_H ? */
