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

#ifndef GUCEF_SCENE_ISCENEBRIDGES_H
#define GUCEF_SCENE_ISCENEBRIDGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERFACES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Resolves a named socket transform (e.g., skeletal bone socket) in parent local space.
 *  Positions are returned in Float64 so LWC scenes preserve precision.
 */
class GUCEF_SCENE_PUBLIC_CPP ISocketTransformProvider
{
    public:

    virtual ~ISocketTransformProvider() {}

    virtual bool TryGetSocketLocalTransform(
        SEntityId parentEntity,
        const CORE::CString& socketName,
        Float64 outPos[ 3 ],
        Float64 outQuatXYZW[ 4 ] ) const = 0;
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: contiguous camera-relative Float32 transform upload batch for render bridges
struct SRenderTransformBatch
{
    const SEntityId* entities;
    const UInt64* renderHandles;
    const Float32* positions;        /**< 3 * count (camera-relative) */
    const Float32* orientationsXYZW; /**< 4 * count */
    const Float32* scales;           /**< 3 * count */
    const UInt8* visibleFlags;       /**< count */
    UInt32 count;

    SRenderTransformBatch( void )
        : entities( GUCEF_NULL )
        , renderHandles( GUCEF_NULL )
        , positions( GUCEF_NULL )
        , orientationsXYZW( GUCEF_NULL )
        , scales( GUCEF_NULL )
        , visibleFlags( GUCEF_NULL )
        , count( 0U )
    {
    }
};

/**
 *  Abstract renderer bridge (zero Ogre/Vulkan/GL types in gucefSCENE).
 *  Multiple bridges can attach to one scene world simultaneously (e.g., Ogre 14.6.3 + OgreNext 3.0).
 */
class GUCEF_SCENE_PUBLIC_CPP ISceneRenderBridge
{
    public:

    virtual ~ISceneRenderBridge() {}

    virtual const char* GetBridgeName( void ) const = 0;
    virtual void BeginFrameSync( const Float64 cameraOrigin[ 3 ] ) = 0;
    virtual void PushTransformBatch( const SRenderTransformBatch& batch ) = 0;
    virtual void OnEntityDestroyed( SEntityId entity ) = 0;
    virtual void EndFrameSync( void ) = 0;
};

/*-------------------------------------------------------------------------*/

/** Built-in no-op / counting render bridge for headless servers & unit tests */
class GUCEF_SCENE_PUBLIC_CPP CNullRenderBridge : public ISceneRenderBridge
{
    public:

    CNullRenderBridge( void ) : m_syncCount( 0U ), m_lastBatchCount( 0U ), m_destroyedCount( 0U ) {}
    virtual ~CNullRenderBridge() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const char* GetBridgeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "CNullRenderBridge"; }
    virtual void BeginFrameSync( const Float64[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE { ++m_syncCount; }
    virtual void PushTransformBatch( const SRenderTransformBatch& batch ) GUCEF_VIRTUAL_OVERRIDE { m_lastBatchCount = batch.count; }
    virtual void OnEntityDestroyed( SEntityId ) GUCEF_VIRTUAL_OVERRIDE { ++m_destroyedCount; }
    virtual void EndFrameSync( void ) GUCEF_VIRTUAL_OVERRIDE {}

    UInt32 GetSyncCount( void ) const { return m_syncCount; }
    UInt32 GetLastBatchCount( void ) const { return m_lastBatchCount; }
    UInt32 GetDestroyedCount( void ) const { return m_destroyedCount; }

    private:

    UInt32 m_syncCount;
    UInt32 m_lastBatchCount;
    UInt32 m_destroyedCount;
};

/*-------------------------------------------------------------------------*/

/** Abstract physics domain bridge (implemented by plugins/SCENE/scenebridgePHYSICS) */
class GUCEF_SCENE_PUBLIC_CPP IScenePhysicsBridge
{
    public:

    virtual ~IScenePhysicsBridge() {}

    virtual void SyncToPhysics( Float64 fixedDt ) = 0;
    virtual void StepPhysics( Float64 fixedDt ) = 0;
    virtual void SyncFromPhysics( Float64 alpha ) = 0;
    virtual void OnEntityDestroyed( SEntityId entity ) = 0;
};

/** Abstract animation domain bridge (implemented by plugins/SCENE/scenebridgeANIMATION) */
class GUCEF_SCENE_PUBLIC_CPP ISceneAnimationBridge
{
    public:

    virtual ~ISceneAnimationBridge() {}

    virtual void UpdateAnimation( Float64 dt ) = 0;
    virtual void OnEntityDestroyed( SEntityId entity ) = 0;
};

/** Abstract audio domain bridge (implemented by plugins/SCENE/scenebridgeAUDIO) */
class GUCEF_SCENE_PUBLIC_CPP ISceneAudioBridge
{
    public:

    virtual ~ISceneAudioBridge() {}

    virtual void SyncAudio( Float64 dt ) = 0;
    virtual void OnEntityDestroyed( SEntityId entity ) = 0;
};

/** Abstract networking/replication bridge (implemented by plugins/SCENE/scenebridgeDRN) */
class GUCEF_SCENE_PUBLIC_CPP ISceneReplicationBridge
{
    public:

    virtual ~ISceneReplicationBridge() {}

    virtual void ReceiveReplication( Float64 dt ) = 0;
    virtual void SendReplication( Float64 dt ) = 0;
    virtual void OnEntityDestroyed( SEntityId entity ) = 0;
};

/** Custom phased system callback registered with a CTSceneWorld */
class GUCEF_SCENE_PUBLIC_CPP ISceneSystem
{
    public:

    virtual ~ISceneSystem() {}

    virtual const char* GetSystemName( void ) const = 0;
    virtual TSceneTickPhase GetPhase( void ) const = 0;
    virtual void Execute( Float64 dt ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_ISCENEBRIDGES_H ? */
