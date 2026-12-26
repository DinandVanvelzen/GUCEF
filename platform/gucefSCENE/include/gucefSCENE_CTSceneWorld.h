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

#ifndef GUCEF_SCENE_CTSCENEWORLD_H
#define GUCEF_SCENE_CTSCENEWORLD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

#ifndef GUCEF_SCENE_CCOMPONENTSCHEMA_H
#include "gucefSCENE_CComponentSchema.h"
#define GUCEF_SCENE_CCOMPONENTSCHEMA_H
#endif /* GUCEF_SCENE_CCOMPONENTSCHEMA_H ? */

#ifndef GUCEF_SCENE_CCOMPONENTSTORAGE_H
#include "gucefSCENE_CComponentStorage.h"
#define GUCEF_SCENE_CCOMPONENTSTORAGE_H
#endif /* GUCEF_SCENE_CCOMPONENTSTORAGE_H ? */

#ifndef GUCEF_SCENE_CTTRANSFORMCOMPONENT_H
#include "gucefSCENE_CTTransformComponent.h"
#define GUCEF_SCENE_CTTRANSFORMCOMPONENT_H
#endif /* GUCEF_SCENE_CTTRANSFORMCOMPONENT_H ? */

#ifndef GUCEF_SCENE_ISCENEBRIDGES_H
#include "gucefSCENE_ISceneBridges.h"
#define GUCEF_SCENE_ISCENEBRIDGES_H
#endif /* GUCEF_SCENE_ISCENEBRIDGES_H ? */

#ifndef GUCEF_SCENE_CSCEENCOMMANDBUFFER_H
#include "gucefSCENE_CSceneCommandBuffer.h"
#define GUCEF_SCENE_CSCEENCOMMANDBUFFER_H
#endif /* GUCEF_SCENE_CSCEENCOMMANDBUFFER_H ? */

#ifndef GUCEF_SCENE_CSCENESTATEHASHER_H
#include "gucefSCENE_CSceneStateHasher.h"
#define GUCEF_SCENE_CSCENESTATEHASHER_H
#endif /* GUCEF_SCENE_CSCENESTATEHASHER_H ? */

#ifndef GUCEF_SCENE_STANDARDCOMPONENTS_H
#include "gucefSCENE_StandardComponents.h"
#define GUCEF_SCENE_STANDARDCOMPONENTS_H
#endif /* GUCEF_SCENE_STANDARDCOMPONENTS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: configuration record for constructing a CTSceneWorld
struct SSceneWorldConfig
{
    CORE::CString worldName;
    TDeterminismMode determinismMode;
    Float64 fixedStepSeconds;
    Float64 maxFrameDeltaSeconds;
    UInt32 maxFixedStepsPerFrame;
    UInt64 rngSeed;
    UInt64 guidSeed;
    UInt32 initialEntityCapacity;

    SSceneWorldConfig( void )
        : worldName( "SceneWorld" )
        , determinismMode( DETERMINISMMODE_REPRODUCIBLE_LOCAL )
        , fixedStepSeconds( 1.0 / 60.0 )
        , maxFrameDeltaSeconds( 0.25 )
        , maxFixedStepsPerFrame( 8U )
        , rngSeed( 0x5EED123456789ABFULL )
        , guidSeed( 0x1000200030004000ULL )
        , initialEntityCapacity( 64U )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: per-slot entity metadata in the world slot table
struct SEntitySlot
{
    UInt32 generation;
    TEntityLifecycle lifecycle;
    SEntityGuid guid;
    UInt64 spawnSeq;
    bool hasHotRow;

    SEntitySlot( void )
        : generation( 1U )
        , lifecycle( ENTITYLIFECYCLE_FREE )
        , guid()
        , spawnSeq( 0ULL )
        , hasHotRow( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Unified multi-world scene container binding entities, generational handles,
 *  hybrid hot-archetype + sparse-set component storage, precision-parameterized
 *  transform hierarchy, fixed-step 12-phase tick pipeline, command buffer,
 *  deterministic PRNG & FNV-1a state hashing, floating-origin LWC rebasing, and
 *  pluggable domain bridges (physics, animation, audio, replication, multi-render).
 *
 *  Explicitly instantiated for:
 *    - (Float32, Float32)             -> CSceneWorld32
 *    - (Float32, Float64)             -> CSceneWorld   (default LWC)
 *    - (Float64, Float64)             -> CSceneWorld64
 *    - (TFixed32_32, TFixed32_32)     -> CSceneWorldFixed
 */
template < typename T, typename TPosition = T >
class CTSceneWorld
{
    public:

    typedef MATH::CTVector3D< T > TVec3;
    typedef MATH::CTVector3D< TPosition > TPos3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef STransformData< T, TPosition > TTransformData;
    typedef CTTransformHierarchy< T, TPosition > TTransformHierarchy;

    explicit CTSceneWorld( const SSceneWorldConfig& config = SSceneWorldConfig(),
                           CComponentRegistry* registry = GUCEF_NULL );
    ~CTSceneWorld();

    const CORE::CString& GetWorldName( void ) const { return m_config.worldName; }
    void SetWorldName( const CORE::CString& name ) { m_config.worldName = name; }
    const CORE::CString& GetTargetLine( void ) const { return m_targetLine; }
    void SetTargetLine( const CORE::CString& targetLine ) { m_targetLine = targetLine; }
    void SetSceneProperty( const CORE::CString& name, const CORE::CString& value, const CORE::CString& type = "str" );
    bool TryGetSceneProperty( const CORE::CString& name, CORE::CString& outValue ) const;
    const GUCEF::vector< SScenePropertyEntry >& GetSceneProperties( void ) const { return m_sceneProperties; }
    void ClearSceneProperties( void ) { m_sceneProperties.clear(); }
    TDeterminismMode GetDeterminismMode( void ) const { return m_config.determinismMode; }
    Float64 GetFixedStepSeconds( void ) const { return m_config.fixedStepSeconds; }
    UInt64 GetTickCount( void ) const { return m_tickCount; }
    UInt64 GetFrameCount( void ) const { return m_frameCount; }
    Float64 GetAccumulatorSeconds( void ) const { return m_accumulator; }

    CComponentRegistry& GetComponentRegistry( void ) { return *m_registry; }
    const CComponentRegistry& GetComponentRegistry( void ) const { return *m_registry; }

    /* Entity lifecycle */
    SEntityId CreateEntity( const SEntityGuid& explicitGuid = SEntityGuid::Invalid() );
    TSceneResult ActivateEntity( SEntityId id );
    TSceneResult SetEntityDormant( SEntityId id );
    TSceneResult RequestDestroyEntity( SEntityId id );
    TSceneResult DestroyEntityImmediate( SEntityId id );

    bool IsAlive( SEntityId id ) const;
    TEntityLifecycle GetLifecycle( SEntityId id ) const;
    SEntityGuid GetEntityGuid( SEntityId id ) const;
    SEntityId FindEntityByGuid( const SEntityGuid& guid ) const;
    UInt64 GetEntitySpawnSeq( SEntityId id ) const;
    UInt32 GetAliveEntityCount( void ) const { return m_aliveCount; }
    UInt32 GetSlotCount( void ) const { return static_cast< UInt32 >( m_slots.size() ); }
    void GetAliveEntities( GUCEF::vector< SEntityId >& outEntities ) const;
    void ClearAllEntities( void );

    /* Hybrid component storage */
    void* AddOrGetComponentRaw( SEntityId id, TComponentTypeId typeId, bool* outAdded = GUCEF_NULL );
    void* GetComponentRaw( SEntityId id, TComponentTypeId typeId );
    const void* GetComponentRaw( SEntityId id, TComponentTypeId typeId ) const;
    bool HasComponentRaw( SEntityId id, TComponentTypeId typeId ) const;
    TSceneResult RemoveComponentRaw( SEntityId id, TComponentTypeId typeId );

    template < typename TComp >
    TComp* AddOrGetComponent( SEntityId id, const char* typeName )
    {
        return static_cast< TComp* >( AddOrGetComponentRaw( id, CComponentRegistry::ComputeTypeId( typeName ) ) );
    }

    template < typename TComp >
    TComp* GetComponent( SEntityId id, const char* typeName )
    {
        return static_cast< TComp* >( GetComponentRaw( id, CComponentRegistry::ComputeTypeId( typeName ) ) );
    }

    template < typename TComp >
    const TComp* GetComponent( SEntityId id, const char* typeName ) const
    {
        return static_cast< const TComp* >( GetComponentRaw( id, CComponentRegistry::ComputeTypeId( typeName ) ) );
    }

    template < typename TComp >
    bool HasComponent( SEntityId id, const char* typeName ) const
    {
        return HasComponentRaw( id, CComponentRegistry::ComputeTypeId( typeName ) );
    }

    /* Hot archetype table direct access (Bounds + Velocity) */
    CArchetypeChunkTable& GetHotTable( void ) { return m_hotTable; }
    const CArchetypeChunkTable& GetHotTable( void ) const { return m_hotTable; }

    /* Transform hierarchy & floating-origin LWC */
    TTransformHierarchy& GetTransforms( void ) { return m_transforms; }
    const TTransformHierarchy& GetTransforms( void ) const { return m_transforms; }
    TSceneResult SetParent( SEntityId child, SEntityId parent, const CORE::CString& socketName = CORE::CString::Empty );
    SEntityId GetParent( SEntityId child ) const;
    void SetLocalTransform( SEntityId id, const TPos3& pos, const TQuat& rot, const TVec3& scale );
    void SetLocalPosition( SEntityId id, const TPos3& pos );
    void SetLocalRotation( SEntityId id, const TQuat& rot );
    void SetLocalScale( SEntityId id, const TVec3& scale );
    void PropagateTransforms( void );
    void RebaseOrigin( const TPos3& originShift );
    const TPos3& GetOriginOffset( void ) const { return m_originOffset; }
    void SetCameraOrigin( Float64 x, Float64 y, Float64 z );

    /* Command buffer */
    CSceneCommandBuffer& GetCommandBuffer( void ) { return m_commandBuffer; }
    const CSceneCommandBuffer& GetCommandBuffer( void ) const { return m_commandBuffer; }
    UInt32 FlushCommandBuffer( void );

    /* Domain bridges & phased systems */
    void SetPhysicsBridge( IScenePhysicsBridge* bridge ) { m_physicsBridge = bridge; }
    IScenePhysicsBridge* GetPhysicsBridge( void ) const { return m_physicsBridge; }

    void SetAnimationBridge( ISceneAnimationBridge* bridge ) { m_animationBridge = bridge; }
    ISceneAnimationBridge* GetAnimationBridge( void ) const { return m_animationBridge; }

    void SetAudioBridge( ISceneAudioBridge* bridge ) { m_audioBridge = bridge; }
    ISceneAudioBridge* GetAudioBridge( void ) const { return m_audioBridge; }

    void SetReplicationBridge( ISceneReplicationBridge* bridge ) { m_replicationBridge = bridge; }
    ISceneReplicationBridge* GetReplicationBridge( void ) const { return m_replicationBridge; }

    void SetSocketTransformProvider( ISocketTransformProvider* provider ) { m_socketProvider = provider; }
    ISocketTransformProvider* GetSocketTransformProvider( void ) const { return m_socketProvider; }

    void AddRenderBridge( ISceneRenderBridge* bridge );
    void RemoveRenderBridge( ISceneRenderBridge* bridge );
    UInt32 GetRenderBridgeCount( void ) const { return static_cast< UInt32 >( m_renderBridges.size() ); }

    void RegisterSystem( ISceneSystem* system );
    void UnregisterSystem( ISceneSystem* system );
    UInt32 GetSystemCount( void ) const { return static_cast< UInt32 >( m_systems.size() ); }

    /* Tick pipeline */
    UInt32 Tick( Float64 frameDeltaSeconds );
    void StepFixedOnce( void );
    void RecordPhaseExecution( GUCEF::vector< TSceneTickPhase >& outTrace, bool enable );

    /* Deterministic PRNG & state hashing */
    UInt64 NextRandomUInt64( void );
    UInt64 GetRngState( void ) const { return m_rngState; }
    void SetRngState( UInt64 state ) { m_rngState = state; }
    UInt64 GetNextSpawnSeq( void ) const { return m_nextSpawnSeq; }
    void SetNextSpawnSeq( UInt64 seq ) { m_nextSpawnSeq = seq; }
    UInt64 GetNextGuidSeed( void ) const { return m_nextGuidSeed; }
    void SetNextGuidSeed( UInt64 seed ) { m_nextGuidSeed = seed; }
    void SetTickCount( UInt64 count ) { m_tickCount = count; }
    UInt64 ComputeStateHash( void ) const;

    /* Sparse pool inspection for serialization */
    UInt32 GetSparsePoolCount( void ) const { return static_cast< UInt32 >( m_sparsePools.size() ); }
    CSparseComponentPool* GetSparsePoolAt( UInt32 index ) { return m_sparsePools[ index ]; }
    const CSparseComponentPool* GetSparsePoolAt( UInt32 index ) const { return m_sparsePools[ index ]; }
    void GetRegisteredSparseTypeIds( GUCEF::vector< TComponentTypeId >& outIds ) const;

    private:

    CTSceneWorld( const CTSceneWorld& src );
    CTSceneWorld& operator=( const CTSceneWorld& src );

    void InitHotTableColumns( void );
    CSparseComponentPool* FindOrCreateSparsePool( TComponentTypeId typeId );
    CSparseComponentPool* FindSparsePool( TComponentTypeId typeId ) const;
    UInt32 AcquireFreeSlot( void );
    void ReturnFreeSlot( UInt32 index );
    void RunPhase( TSceneTickPhase phase, Float64 dt );
    void PushRenderBatches( void );
    void CleanupPendingDestroys( void );
    void NotifyBridgesDestroyed( SEntityId id );

    SSceneWorldConfig m_config;
    CComponentRegistry* m_registry;
    CORE::CString m_targetLine;
    GUCEF::vector< SScenePropertyEntry > m_sceneProperties;

    GUCEF::vector< SEntitySlot > m_slots;
    GUCEF::vector< UInt32 > m_freeSlots;
    GUCEF::vector< UInt32 > m_pendingDestroySlots;
    GUCEF::vector< UInt32 > m_slotGenerations;
    UInt32 m_aliveCount;
    UInt64 m_nextSpawnSeq;
    UInt64 m_nextGuidSeed;
    UInt64 m_rngState;
    UInt64 m_tickCount;
    UInt64 m_frameCount;
    Float64 m_accumulator;
    Float64 m_cameraOrigin[ 3 ];
    TPos3 m_originOffset;

    TTransformHierarchy m_transforms;
    CArchetypeChunkTable m_hotTable;
    GUCEF::vector< CSparseComponentPool* > m_sparsePools;
    CSceneCommandBuffer m_commandBuffer;

    TComponentTypeId m_boundsTypeId;
    TComponentTypeId m_velocityTypeId;
    TComponentTypeId m_renderableTypeId;

    IScenePhysicsBridge* m_physicsBridge;
    ISceneAnimationBridge* m_animationBridge;
    ISceneAudioBridge* m_audioBridge;
    ISceneReplicationBridge* m_replicationBridge;
    ISocketTransformProvider* m_socketProvider;
    GUCEF::vector< ISceneRenderBridge* > m_renderBridges;
    GUCEF::vector< ISceneSystem* > m_systems;

    GUCEF::vector< TSceneTickPhase >* m_phaseTrace;
    bool m_traceEnabled;

    /* Scratch buffers for camera-relative render batch submission */
    GUCEF::vector< SEntityId > m_batchEntities;
    GUCEF::vector< UInt64 >    m_batchHandles;
    GUCEF::vector< Float32 >   m_batchPositions;
    GUCEF::vector< Float32 >   m_batchQuats;
    GUCEF::vector< Float32 >   m_batchScales;
    GUCEF::vector< UInt8 >     m_batchVisible;
};

/*-------------------------------------------------------------------------*/

typedef CTSceneWorld< Float32, Float32 >                       CSceneWorld32;
typedef CTSceneWorld< Float32, Float64 >                       CSceneWorld;
typedef CTSceneWorld< Float64, Float64 >                       CSceneWorld64;
typedef CTSceneWorld< MATH::TFixed32_32, MATH::TFixed32_32 >   CSceneWorldFixed;

#ifndef GUCEF_SCENE_BUILD_MODULE
extern template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float32, Float32 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float32, Float64 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float64, Float64 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_SCENE_BUILD_MODULE ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CTSCENEWORLD_H ? */
