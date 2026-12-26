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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <algorithm>

#include "gucefSCENE_CTSceneWorld.h"
#include "gucefSCENE_CSceneGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
ToFloat64Scalar( Float32 v )
{
    return static_cast< Float64 >( v );
}

static Float64
ToFloat64Scalar( Float64 v )
{
    return v;
}

static Float64
ToFloat64Scalar( const MATH::TFixed32_32& v )
{
    return v.ToFloat64();
}

static Float32
ToFloat32Scalar( Float32 v )
{
    return v;
}

static Float32
ToFloat32Scalar( Float64 v )
{
    return static_cast< Float32 >( v );
}

static Float32
ToFloat32Scalar( const MATH::TFixed32_32& v )
{
    return v.ToFloat32();
}

static void
FromFloat64Scalar( Float64 v, Float32& out )
{
    out = static_cast< Float32 >( v );
}

static void
FromFloat64Scalar( Float64 v, Float64& out )
{
    out = v;
}

static void
FromFloat64Scalar( Float64 v, MATH::TFixed32_32& out )
{
    out = MATH::TFixed32_32( v );
}

static void
HashScalar( CSceneStateHasher& hasher, Float32 v )
{
    hasher.UpdateFloat32( v );
}

static void
HashScalar( CSceneStateHasher& hasher, Float64 v )
{
    hasher.UpdateFloat64( v );
}

static void
HashScalar( CSceneStateHasher& hasher, const MATH::TFixed32_32& v )
{
    hasher.UpdateFixed32_32( v );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CTSceneWorld                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTSceneWorld< T, TPosition >::CTSceneWorld( const SSceneWorldConfig& config,
                                            CComponentRegistry* registry )
    : m_config( config )
    , m_registry( GUCEF_NULL != registry ? registry : &CSceneGlobal::Instance()->GetComponentRegistry() )
    , m_targetLine()
    , m_sceneProperties()
    , m_slots()
    , m_freeSlots()
    , m_pendingDestroySlots()
    , m_slotGenerations()
    , m_aliveCount( 0U )
    , m_nextSpawnSeq( 1ULL )
    , m_nextGuidSeed( config.guidSeed )
    , m_rngState( config.rngSeed )
    , m_tickCount( 0ULL )
    , m_frameCount( 0ULL )
    , m_accumulator( 0.0 )
    , m_originOffset( MATH::CTNumericTraits< TPosition >::Zero(),
                      MATH::CTNumericTraits< TPosition >::Zero(),
                      MATH::CTNumericTraits< TPosition >::Zero() )
    , m_transforms()
    , m_hotTable()
    , m_sparsePools()
    , m_commandBuffer()
    , m_boundsTypeId( CComponentRegistry::ComputeTypeId( "Bounds" ) )
    , m_velocityTypeId( CComponentRegistry::ComputeTypeId( "Velocity" ) )
    , m_renderableTypeId( CComponentRegistry::ComputeTypeId( "RenderableRef" ) )
    , m_physicsBridge( GUCEF_NULL )
    , m_animationBridge( GUCEF_NULL )
    , m_audioBridge( GUCEF_NULL )
    , m_replicationBridge( GUCEF_NULL )
    , m_socketProvider( GUCEF_NULL )
    , m_renderBridges()
    , m_systems()
    , m_phaseTrace( GUCEF_NULL )
    , m_traceEnabled( false )
    , m_batchEntities()
    , m_batchHandles()
    , m_batchPositions()
    , m_batchQuats()
    , m_batchScales()
    , m_batchVisible()
{
    m_cameraOrigin[ 0 ] = m_cameraOrigin[ 1 ] = m_cameraOrigin[ 2 ] = 0.0;
    if ( m_config.initialEntityCapacity > 0U )
    {
        m_slots.reserve( m_config.initialEntityCapacity );
        m_slotGenerations.reserve( m_config.initialEntityCapacity );
    }
    InitHotTableColumns();
}

template < typename T, typename TPosition >
CTSceneWorld< T, TPosition >::~CTSceneWorld()
{
    ClearAllEntities();
    for ( size_t i = 0U; i < m_sparsePools.size(); ++i )
    {
        m_sparsePools[ i ]->~CSparseComponentPool();
        free( m_sparsePools[ i ] );
    }
    m_sparsePools.clear();
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::InitHotTableColumns( void )
{
    const SComponentTypeDesc* boundsDesc = m_registry->FindById( m_boundsTypeId );
    if ( GUCEF_NULL != boundsDesc )
        m_hotTable.AddColumn( *boundsDesc );
    const SComponentTypeDesc* velDesc = m_registry->FindById( m_velocityTypeId );
    if ( GUCEF_NULL != velDesc )
        m_hotTable.AddColumn( *velDesc );
}

template < typename T, typename TPosition >
CSparseComponentPool*
CTSceneWorld< T, TPosition >::FindSparsePool( TComponentTypeId typeId ) const
{
    for ( size_t i = 0U; i < m_sparsePools.size(); ++i )
    {
        if ( m_sparsePools[ i ]->GetTypeId() == typeId )
            return m_sparsePools[ i ];
    }
    return GUCEF_NULL;
}

template < typename T, typename TPosition >
CSparseComponentPool*
CTSceneWorld< T, TPosition >::FindOrCreateSparsePool( TComponentTypeId typeId )
{
    CSparseComponentPool* existing = FindSparsePool( typeId );
    if ( GUCEF_NULL != existing )
        return existing;

    const SComponentTypeDesc* desc = m_registry->FindById( typeId );
    if ( GUCEF_NULL == desc )
        return GUCEF_NULL;

    void* mem = malloc( sizeof( CSparseComponentPool ) );
    if ( GUCEF_NULL == mem )
        return GUCEF_NULL;
    CSparseComponentPool* pool = new ( mem ) CSparseComponentPool( *desc );
    m_sparsePools.push_back( pool );
    return pool;
}

template < typename T, typename TPosition >
UInt32
CTSceneWorld< T, TPosition >::AcquireFreeSlot( void )
{
    if ( !m_freeSlots.empty() )
    {
        if ( DETERMINISMMODE_DETERMINISTIC_LOCKSTEP == m_config.determinismMode )
        {
            /* Deterministic lowest-index slot recycling */
            size_t minPos = 0U;
            for ( size_t i = 1U; i < m_freeSlots.size(); ++i )
            {
                if ( m_freeSlots[ i ] < m_freeSlots[ minPos ] )
                    minPos = i;
            }
            const UInt32 idx = m_freeSlots[ minPos ];
            m_freeSlots[ minPos ] = m_freeSlots.back();
            m_freeSlots.pop_back();
            return idx;
        }
        const UInt32 idx = m_freeSlots.back();
        m_freeSlots.pop_back();
        return idx;
    }

    const UInt32 idx = static_cast< UInt32 >( m_slots.size() );
    SEntitySlot slot;
    slot.generation = 1U;
    slot.lifecycle = ENTITYLIFECYCLE_FREE;
    m_slots.push_back( slot );
    m_slotGenerations.push_back( 1U );
    m_transforms.EnsureSlot( idx );
    return idx;
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::ReturnFreeSlot( UInt32 index )
{
    m_slots[ index ].lifecycle = ENTITYLIFECYCLE_FREE;
    m_slots[ index ].guid = SEntityGuid::Invalid();
    m_slots[ index ].spawnSeq = 0ULL;
    m_slots[ index ].hasHotRow = false;
    ++m_slots[ index ].generation;
    if ( 0U == m_slots[ index ].generation )
        m_slots[ index ].generation = 1U;
    m_slotGenerations[ index ] = m_slots[ index ].generation;
    m_freeSlots.push_back( index );
}

template < typename T, typename TPosition >
SEntityId
CTSceneWorld< T, TPosition >::CreateEntity( const SEntityGuid& explicitGuid )
{
    const UInt32 idx = AcquireFreeSlot();
    SEntitySlot& slot = m_slots[ idx ];
    slot.lifecycle = ENTITYLIFECYCLE_INITIALIZED;
    slot.spawnSeq = m_nextSpawnSeq++;
    if ( explicitGuid.IsValid() )
    {
        slot.guid = explicitGuid;
    }
    else
    {
        slot.guid = SEntityGuid::GenerateFromSeed( m_nextGuidSeed++ );
    }
    m_transforms.ResetSlot( idx );
    m_transforms.EnsureSlot( idx );
    ++m_aliveCount;
    return SEntityId::Make( idx, slot.generation );
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::ActivateEntity( SEntityId id )
{
    if ( !IsAlive( id ) )
        return SCENERESULT_STALE_HANDLE;
    SEntitySlot& slot = m_slots[ id.index ];
    if ( ENTITYLIFECYCLE_PENDING_DESTROY == slot.lifecycle )
        return SCENERESULT_INVALID_STATE;
    slot.lifecycle = ENTITYLIFECYCLE_ACTIVE;
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::SetEntityDormant( SEntityId id )
{
    if ( !IsAlive( id ) )
        return SCENERESULT_STALE_HANDLE;
    SEntitySlot& slot = m_slots[ id.index ];
    if ( ENTITYLIFECYCLE_PENDING_DESTROY == slot.lifecycle )
        return SCENERESULT_INVALID_STATE;
    slot.lifecycle = ENTITYLIFECYCLE_DORMANT;
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::RequestDestroyEntity( SEntityId id )
{
    if ( !IsAlive( id ) )
        return SCENERESULT_STALE_HANDLE;
    SEntitySlot& slot = m_slots[ id.index ];
    if ( ENTITYLIFECYCLE_PENDING_DESTROY != slot.lifecycle )
    {
        slot.lifecycle = ENTITYLIFECYCLE_PENDING_DESTROY;
        m_pendingDestroySlots.push_back( id.index );
    }
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::NotifyBridgesDestroyed( SEntityId id )
{
    if ( GUCEF_NULL != m_physicsBridge )
        m_physicsBridge->OnEntityDestroyed( id );
    if ( GUCEF_NULL != m_animationBridge )
        m_animationBridge->OnEntityDestroyed( id );
    if ( GUCEF_NULL != m_audioBridge )
        m_audioBridge->OnEntityDestroyed( id );
    if ( GUCEF_NULL != m_replicationBridge )
        m_replicationBridge->OnEntityDestroyed( id );
    for ( size_t i = 0U; i < m_renderBridges.size(); ++i )
        m_renderBridges[ i ]->OnEntityDestroyed( id );
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::DestroyEntityImmediate( SEntityId id )
{
    if ( !IsAlive( id ) )
        return SCENERESULT_STALE_HANDLE;

    /* Detach children so hierarchy stays valid */
    UInt32 child = m_transforms.GetNode( id.index ).firstChildIndex;
    while ( GUCEF_UINT32MAX != child )
    {
        const UInt32 next = m_transforms.GetNode( child ).nextSiblingIndex;
        m_transforms.SetParent( child, GUCEF_UINT32MAX );
        child = next;
    }
    m_transforms.SetParent( id.index, GUCEF_UINT32MAX );

    NotifyBridgesDestroyed( id );

    if ( m_slots[ id.index ].hasHotRow )
    {
        UInt32 movedIdx = GUCEF_UINT32MAX;
        m_hotTable.RemoveEntitySwapPop( id.index, movedIdx );
        m_slots[ id.index ].hasHotRow = false;
    }

    for ( size_t i = 0U; i < m_sparsePools.size(); ++i )
        m_sparsePools[ i ]->Remove( id.index );

    m_transforms.ResetSlot( id.index );
    ReturnFreeSlot( id.index );
    if ( m_aliveCount > 0U )
        --m_aliveCount;
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
bool
CTSceneWorld< T, TPosition >::IsAlive( SEntityId id ) const
{
    if ( !id.IsValid() || id.index >= m_slots.size() )
        return false;
    const SEntitySlot& slot = m_slots[ id.index ];
    return slot.generation == id.generation &&
           slot.lifecycle != ENTITYLIFECYCLE_FREE &&
           slot.lifecycle != ENTITYLIFECYCLE_DESTROYED;
}

template < typename T, typename TPosition >
TEntityLifecycle
CTSceneWorld< T, TPosition >::GetLifecycle( SEntityId id ) const
{
    if ( !id.IsValid() || id.index >= m_slots.size() )
        return ENTITYLIFECYCLE_FREE;
    const SEntitySlot& slot = m_slots[ id.index ];
    if ( slot.generation != id.generation )
        return ENTITYLIFECYCLE_DESTROYED;
    return slot.lifecycle;
}

template < typename T, typename TPosition >
SEntityGuid
CTSceneWorld< T, TPosition >::GetEntityGuid( SEntityId id ) const
{
    if ( !IsAlive( id ) )
        return SEntityGuid::Invalid();
    return m_slots[ id.index ].guid;
}

template < typename T, typename TPosition >
SEntityId
CTSceneWorld< T, TPosition >::FindEntityByGuid( const SEntityGuid& guid ) const
{
    if ( !guid.IsValid() )
        return SEntityId::Invalid();
    for ( UInt32 i = 0U; i < static_cast< UInt32 >( m_slots.size() ); ++i )
    {
        const SEntitySlot& slot = m_slots[ i ];
        if ( slot.lifecycle != ENTITYLIFECYCLE_FREE &&
             slot.lifecycle != ENTITYLIFECYCLE_DESTROYED &&
             slot.guid == guid )
        {
            return SEntityId::Make( i, slot.generation );
        }
    }
    return SEntityId::Invalid();
}

template < typename T, typename TPosition >
UInt64
CTSceneWorld< T, TPosition >::GetEntitySpawnSeq( SEntityId id ) const
{
    if ( !IsAlive( id ) )
        return 0ULL;
    return m_slots[ id.index ].spawnSeq;
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::GetAliveEntities( GUCEF::vector< SEntityId >& outEntities ) const
{
    outEntities.clear();
    for ( UInt32 i = 0U; i < static_cast< UInt32 >( m_slots.size() ); ++i )
    {
        const SEntitySlot& slot = m_slots[ i ];
        if ( slot.lifecycle != ENTITYLIFECYCLE_FREE &&
             slot.lifecycle != ENTITYLIFECYCLE_DESTROYED )
        {
            outEntities.push_back( SEntityId::Make( i, slot.generation ) );
        }
    }
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::ClearAllEntities( void )
{
    for ( UInt32 i = 0U; i < static_cast< UInt32 >( m_slots.size() ); ++i )
    {
        const SEntitySlot& slot = m_slots[ i ];
        if ( slot.lifecycle != ENTITYLIFECYCLE_FREE &&
             slot.lifecycle != ENTITYLIFECYCLE_DESTROYED )
        {
            NotifyBridgesDestroyed( SEntityId::Make( i, slot.generation ) );
        }
    }
    m_hotTable.Clear();
    for ( size_t i = 0U; i < m_sparsePools.size(); ++i )
        m_sparsePools[ i ]->Clear();
    m_transforms.Clear();
    m_slots.clear();
    m_freeSlots.clear();
    m_pendingDestroySlots.clear();
    m_slotGenerations.clear();
    m_commandBuffer.Clear();
    m_aliveCount = 0U;
    m_nextSpawnSeq = 1ULL;
    m_nextGuidSeed = m_config.guidSeed;
    m_rngState = m_config.rngSeed;
    m_tickCount = 0ULL;
    m_frameCount = 0ULL;
    m_accumulator = 0.0;
    m_originOffset = TPos3( MATH::CTNumericTraits< TPosition >::Zero(),
                            MATH::CTNumericTraits< TPosition >::Zero(),
                            MATH::CTNumericTraits< TPosition >::Zero() );
    m_sceneProperties.clear();
    m_targetLine.Clear();
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetSceneProperty( const CORE::CString& name, const CORE::CString& value, const CORE::CString& type )
{
    for ( size_t i = 0U; i < m_sceneProperties.size(); ++i )
    {
        if ( m_sceneProperties[ i ].name == name )
        {
            m_sceneProperties[ i ].type = type;
            m_sceneProperties[ i ].value = value;
            return;
        }
    }
    m_sceneProperties.push_back( SScenePropertyEntry( name, type, value ) );
}

template < typename T, typename TPosition >
bool
CTSceneWorld< T, TPosition >::TryGetSceneProperty( const CORE::CString& name, CORE::CString& outValue ) const
{
    for ( size_t i = 0U; i < m_sceneProperties.size(); ++i )
    {
        if ( m_sceneProperties[ i ].name == name )
        {
            outValue = m_sceneProperties[ i ].value;
            return true;
        }
    }
    return false;
}

template < typename T, typename TPosition >
void*
CTSceneWorld< T, TPosition >::AddOrGetComponentRaw( SEntityId id, TComponentTypeId typeId, bool* outAdded )
{
    if ( !IsAlive( id ) )
        return GUCEF_NULL;

    if ( m_hotTable.HasColumn( typeId ) )
    {
        const bool hadRow = m_slots[ id.index ].hasHotRow;
        UInt32 row = GUCEF_UINT32MAX;
        if ( !hadRow )
        {
            row = m_hotTable.InsertEntity( id.index );
            m_slots[ id.index ].hasHotRow = true;
        }
        else
        {
            row = m_hotTable.FindRow( id.index );
        }
        if ( GUCEF_NULL != outAdded )
            *outAdded = !hadRow;
        return m_hotTable.GetColumnData( typeId, row );
    }

    CSparseComponentPool* pool = FindOrCreateSparsePool( typeId );
    if ( GUCEF_NULL == pool )
        return GUCEF_NULL;
    bool added = false;
    void* ptr = pool->AddOrGet( id.index, added );
    if ( GUCEF_NULL != outAdded )
        *outAdded = added;
    return ptr;
}

template < typename T, typename TPosition >
void*
CTSceneWorld< T, TPosition >::GetComponentRaw( SEntityId id, TComponentTypeId typeId )
{
    if ( !IsAlive( id ) )
        return GUCEF_NULL;
    if ( m_hotTable.HasColumn( typeId ) )
    {
        if ( !m_slots[ id.index ].hasHotRow )
            return GUCEF_NULL;
        const UInt32 row = m_hotTable.FindRow( id.index );
        if ( GUCEF_UINT32MAX == row )
            return GUCEF_NULL;
        return m_hotTable.GetColumnData( typeId, row );
    }
    CSparseComponentPool* pool = FindSparsePool( typeId );
    return GUCEF_NULL != pool ? pool->Get( id.index ) : GUCEF_NULL;
}

template < typename T, typename TPosition >
const void*
CTSceneWorld< T, TPosition >::GetComponentRaw( SEntityId id, TComponentTypeId typeId ) const
{
    if ( !IsAlive( id ) )
        return GUCEF_NULL;
    if ( m_hotTable.HasColumn( typeId ) )
    {
        if ( !m_slots[ id.index ].hasHotRow )
            return GUCEF_NULL;
        const UInt32 row = m_hotTable.FindRow( id.index );
        if ( GUCEF_UINT32MAX == row )
            return GUCEF_NULL;
        return m_hotTable.GetColumnData( typeId, row );
    }
    const CSparseComponentPool* pool = FindSparsePool( typeId );
    return GUCEF_NULL != pool ? pool->Get( id.index ) : GUCEF_NULL;
}

template < typename T, typename TPosition >
bool
CTSceneWorld< T, TPosition >::HasComponentRaw( SEntityId id, TComponentTypeId typeId ) const
{
    return GUCEF_NULL != GetComponentRaw( id, typeId );
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::RemoveComponentRaw( SEntityId id, TComponentTypeId typeId )
{
    if ( !IsAlive( id ) )
        return SCENERESULT_STALE_HANDLE;
    if ( m_hotTable.HasColumn( typeId ) )
    {
        if ( !m_slots[ id.index ].hasHotRow )
            return SCENERESULT_NOT_FOUND;
        UInt32 movedIdx = GUCEF_UINT32MAX;
        m_hotTable.RemoveEntitySwapPop( id.index, movedIdx );
        m_slots[ id.index ].hasHotRow = false;
        return SCENERESULT_SUCCESS;
    }
    CSparseComponentPool* pool = FindSparsePool( typeId );
    if ( GUCEF_NULL == pool || !pool->Remove( id.index ) )
        return SCENERESULT_NOT_FOUND;
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
TSceneResult
CTSceneWorld< T, TPosition >::SetParent( SEntityId child, SEntityId parent, const CORE::CString& socketName )
{
    if ( !IsAlive( child ) )
        return SCENERESULT_STALE_HANDLE;
    if ( parent.IsValid() && !IsAlive( parent ) )
        return SCENERESULT_STALE_HANDLE;
    return m_transforms.SetParent( child.index, parent.IsValid() ? parent.index : GUCEF_UINT32MAX, socketName );
}

template < typename T, typename TPosition >
SEntityId
CTSceneWorld< T, TPosition >::GetParent( SEntityId child ) const
{
    if ( !IsAlive( child ) )
        return SEntityId::Invalid();
    const UInt32 pIdx = m_transforms.GetNode( child.index ).parentIndex;
    if ( GUCEF_UINT32MAX == pIdx )
        return SEntityId::Invalid();
    return SEntityId::Make( pIdx, m_slots[ pIdx ].generation );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetLocalTransform( SEntityId id, const TPos3& pos, const TQuat& rot, const TVec3& scale )
{
    if ( IsAlive( id ) )
        m_transforms.SetLocalTransform( id.index, pos, rot, scale );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetLocalPosition( SEntityId id, const TPos3& pos )
{
    if ( IsAlive( id ) )
        m_transforms.SetLocalPosition( id.index, pos );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetLocalRotation( SEntityId id, const TQuat& rot )
{
    if ( IsAlive( id ) )
        m_transforms.SetLocalRotation( id.index, rot );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetLocalScale( SEntityId id, const TVec3& scale )
{
    if ( IsAlive( id ) )
        m_transforms.SetLocalScale( id.index, scale );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::PropagateTransforms( void )
{
    const UInt32* gens = m_slotGenerations.empty() ? GUCEF_NULL : &m_slotGenerations[ 0 ];
    m_transforms.PropagateDirty( m_socketProvider, gens );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::RebaseOrigin( const TPos3& originShift )
{
    m_originOffset = m_originOffset + originShift;
    m_transforms.RebaseOrigin( originShift );
    m_cameraOrigin[ 0 ] -= ToFloat64Scalar( originShift.x );
    m_cameraOrigin[ 1 ] -= ToFloat64Scalar( originShift.y );
    m_cameraOrigin[ 2 ] -= ToFloat64Scalar( originShift.z );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::SetCameraOrigin( Float64 x, Float64 y, Float64 z )
{
    m_cameraOrigin[ 0 ] = x;
    m_cameraOrigin[ 1 ] = y;
    m_cameraOrigin[ 2 ] = z;
}

template < typename T, typename TPosition >
UInt32
CTSceneWorld< T, TPosition >::FlushCommandBuffer( void )
{
    const UInt32 count = m_commandBuffer.GetCount();
    for ( UInt32 i = 0U; i < count; ++i )
    {
        const SSceneCommand& cmd = m_commandBuffer.GetAt( i );
        switch ( cmd.type )
        {
            case SCENECMD_DESTROY_ENTITY:
                RequestDestroyEntity( cmd.entity );
                break;
            case SCENECMD_SET_PARENT:
                SetParent( cmd.entity, cmd.targetParent, cmd.text );
                break;
            case SCENECMD_SET_LOCAL_POS:
            {
                TPos3 p;
                FromFloat64Scalar( cmd.pos[ 0 ], p.x );
                FromFloat64Scalar( cmd.pos[ 1 ], p.y );
                FromFloat64Scalar( cmd.pos[ 2 ], p.z );
                SetLocalPosition( cmd.entity, p );
                break;
            }
            case SCENECMD_SET_ACTIVE:
                if ( cmd.flag )
                    ActivateEntity( cmd.entity );
                else
                    SetEntityDormant( cmd.entity );
                break;
            case SCENECMD_REMOVE_COMPONENT:
                RemoveComponentRaw( cmd.entity, cmd.componentTypeId );
                break;
            default:
                break;
        }
    }
    m_commandBuffer.Clear();
    return count;
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::AddRenderBridge( ISceneRenderBridge* bridge )
{
    if ( GUCEF_NULL == bridge )
        return;
    for ( size_t i = 0U; i < m_renderBridges.size(); ++i )
    {
        if ( m_renderBridges[ i ] == bridge )
            return;
    }
    m_renderBridges.push_back( bridge );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::RemoveRenderBridge( ISceneRenderBridge* bridge )
{
    for ( size_t i = 0U; i < m_renderBridges.size(); ++i )
    {
        if ( m_renderBridges[ i ] == bridge )
        {
            m_renderBridges.erase( m_renderBridges.begin() + static_cast< ptrdiff_t >( i ) );
            return;
        }
    }
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::RegisterSystem( ISceneSystem* system )
{
    if ( GUCEF_NULL == system )
        return;
    for ( size_t i = 0U; i < m_systems.size(); ++i )
    {
        if ( m_systems[ i ] == system )
            return;
    }
    m_systems.push_back( system );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::UnregisterSystem( ISceneSystem* system )
{
    for ( size_t i = 0U; i < m_systems.size(); ++i )
    {
        if ( m_systems[ i ] == system )
        {
            m_systems.erase( m_systems.begin() + static_cast< ptrdiff_t >( i ) );
            return;
        }
    }
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::RecordPhaseExecution( GUCEF::vector< TSceneTickPhase >& outTrace, bool enable )
{
    m_phaseTrace = enable ? &outTrace : GUCEF_NULL;
    m_traceEnabled = enable;
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::PushRenderBatches( void )
{
    if ( m_renderBridges.empty() )
        return;

    m_batchEntities.clear();
    m_batchHandles.clear();
    m_batchPositions.clear();
    m_batchQuats.clear();
    m_batchScales.clear();
    m_batchVisible.clear();

    const CSparseComponentPool* renderPool = FindSparsePool( m_renderableTypeId );
    if ( GUCEF_NULL != renderPool )
    {
        const UInt32 count = renderPool->GetCount();
        for ( UInt32 r = 0U; r < count; ++r )
        {
            const UInt32 idx = renderPool->GetEntityIndexAt( r );
            if ( idx >= m_slots.size() || m_slots[ idx ].lifecycle != ENTITYLIFECYCLE_ACTIVE )
                continue;
            const SRenderableRefComponent* rr = static_cast< const SRenderableRefComponent* >( renderPool->GetDataAt( r ) );
            const TTransformData& td = m_transforms.GetTransform( idx );

            m_batchEntities.push_back( SEntityId::Make( idx, m_slots[ idx ].generation ) );
            m_batchHandles.push_back( rr->renderHandle );
            m_batchPositions.push_back( static_cast< Float32 >( ToFloat64Scalar( td.worldPos.x ) - m_cameraOrigin[ 0 ] ) );
            m_batchPositions.push_back( static_cast< Float32 >( ToFloat64Scalar( td.worldPos.y ) - m_cameraOrigin[ 1 ] ) );
            m_batchPositions.push_back( static_cast< Float32 >( ToFloat64Scalar( td.worldPos.z ) - m_cameraOrigin[ 2 ] ) );
            m_batchQuats.push_back( ToFloat32Scalar( td.worldRot.x ) );
            m_batchQuats.push_back( ToFloat32Scalar( td.worldRot.y ) );
            m_batchQuats.push_back( ToFloat32Scalar( td.worldRot.z ) );
            m_batchQuats.push_back( ToFloat32Scalar( td.worldRot.w ) );
            m_batchScales.push_back( ToFloat32Scalar( td.worldScale.x ) );
            m_batchScales.push_back( ToFloat32Scalar( td.worldScale.y ) );
            m_batchScales.push_back( ToFloat32Scalar( td.worldScale.z ) );
            m_batchVisible.push_back( rr->visible ? 1U : 0U );
        }
    }

    SRenderTransformBatch batch;
    batch.count = static_cast< UInt32 >( m_batchEntities.size() );
    if ( batch.count > 0U )
    {
        batch.entities = &m_batchEntities[ 0 ];
        batch.renderHandles = &m_batchHandles[ 0 ];
        batch.positions = &m_batchPositions[ 0 ];
        batch.orientationsXYZW = &m_batchQuats[ 0 ];
        batch.scales = &m_batchScales[ 0 ];
        batch.visibleFlags = &m_batchVisible[ 0 ];
    }

    for ( size_t i = 0U; i < m_renderBridges.size(); ++i )
    {
        ISceneRenderBridge* rb = m_renderBridges[ i ];
        rb->BeginFrameSync( m_cameraOrigin );
        rb->PushTransformBatch( batch );
        rb->EndFrameSync();
    }
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::CleanupPendingDestroys( void )
{
    for ( size_t i = 0U; i < m_pendingDestroySlots.size(); ++i )
    {
        const UInt32 idx = m_pendingDestroySlots[ i ];
        if ( idx < m_slots.size() && ENTITYLIFECYCLE_PENDING_DESTROY == m_slots[ idx ].lifecycle )
        {
            DestroyEntityImmediate( SEntityId::Make( idx, m_slots[ idx ].generation ) );
        }
    }
    m_pendingDestroySlots.clear();
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::RunPhase( TSceneTickPhase phase, Float64 dt )
{
    if ( m_traceEnabled && GUCEF_NULL != m_phaseTrace )
        m_phaseTrace->push_back( phase );

    switch ( phase )
    {
        case SCENEPHASE_NET_RECEIVE:
            if ( GUCEF_NULL != m_replicationBridge )
                m_replicationBridge->ReceiveReplication( dt );
            break;
        case SCENEPHASE_COMMAND_FLUSH_PRE:
            FlushCommandBuffer();
            break;
        case SCENEPHASE_FIXED_GAMEPLAY:
            break;
        case SCENEPHASE_PHYSICS_SYNC_IN:
            if ( GUCEF_NULL != m_physicsBridge )
                m_physicsBridge->SyncToPhysics( dt );
            break;
        case SCENEPHASE_PHYSICS_STEP:
            if ( GUCEF_NULL != m_physicsBridge )
                m_physicsBridge->StepPhysics( dt );
            break;
        case SCENEPHASE_PHYSICS_SYNC_OUT:
            if ( GUCEF_NULL != m_physicsBridge )
                m_physicsBridge->SyncFromPhysics( 1.0 );
            break;
        case SCENEPHASE_ANIMATION_UPDATE:
            if ( GUCEF_NULL != m_animationBridge )
                m_animationBridge->UpdateAnimation( dt );
            break;
        case SCENEPHASE_TRANSFORM_PROPAGATE:
            PropagateTransforms();
            break;
        case SCENEPHASE_AUDIO_SYNC:
            if ( GUCEF_NULL != m_audioBridge )
                m_audioBridge->SyncAudio( dt );
            break;
        case SCENEPHASE_RENDER_SYNC:
            PushRenderBatches();
            break;
        case SCENEPHASE_NET_SEND:
            if ( GUCEF_NULL != m_replicationBridge )
                m_replicationBridge->SendReplication( dt );
            break;
        case SCENEPHASE_POST_FRAME_CLEANUP:
            CleanupPendingDestroys();
            break;
        default:
            break;
    }

    for ( size_t i = 0U; i < m_systems.size(); ++i )
    {
        if ( m_systems[ i ]->GetPhase() == phase )
            m_systems[ i ]->Execute( dt );
    }
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::StepFixedOnce( void )
{
    const Float64 dt = m_config.fixedStepSeconds;
    for ( int p = 0; p < static_cast< int >( SCENEPHASE_COUNT ); ++p )
    {
        RunPhase( static_cast< TSceneTickPhase >( p ), dt );
    }
    ++m_tickCount;
}

template < typename T, typename TPosition >
UInt32
CTSceneWorld< T, TPosition >::Tick( Float64 frameDeltaSeconds )
{
    Float64 clamped = frameDeltaSeconds;
    if ( clamped < 0.0 )
        clamped = 0.0;
    if ( clamped > m_config.maxFrameDeltaSeconds )
        clamped = m_config.maxFrameDeltaSeconds;

    m_accumulator += clamped;
    UInt32 stepsExecuted = 0U;
    while ( m_accumulator >= m_config.fixedStepSeconds && stepsExecuted < m_config.maxFixedStepsPerFrame )
    {
        StepFixedOnce();
        m_accumulator -= m_config.fixedStepSeconds;
        ++stepsExecuted;
    }
    ++m_frameCount;
    return stepsExecuted;
}

template < typename T, typename TPosition >
UInt64
CTSceneWorld< T, TPosition >::NextRandomUInt64( void )
{
    return SEntityGuid::SplitMix64( m_rngState );
}

template < typename T, typename TPosition >
void
CTSceneWorld< T, TPosition >::GetRegisteredSparseTypeIds( GUCEF::vector< TComponentTypeId >& outIds ) const
{
    outIds.clear();
    for ( size_t i = 0U; i < m_sparsePools.size(); ++i )
        outIds.push_back( m_sparsePools[ i ]->GetTypeId() );
}

template < typename T, typename TPosition >
UInt64
CTSceneWorld< T, TPosition >::ComputeStateHash( void ) const
{
    CSceneStateHasher hasher;
    hasher.UpdateUInt64( m_tickCount );
    hasher.UpdateUInt64( m_rngState );
    hasher.UpdateUInt32( m_aliveCount );

    /* Hash alive entities in canonical index order */
    for ( UInt32 i = 0U; i < static_cast< UInt32 >( m_slots.size() ); ++i )
    {
        const SEntitySlot& slot = m_slots[ i ];
        if ( slot.lifecycle == ENTITYLIFECYCLE_FREE || slot.lifecycle == ENTITYLIFECYCLE_DESTROYED )
            continue;

        hasher.UpdateUInt32( i );
        hasher.UpdateUInt32( slot.generation );
        hasher.UpdateUInt32( static_cast< UInt32 >( slot.lifecycle ) );
        hasher.UpdateUInt64( slot.spawnSeq );

        const TTransformData& td = m_transforms.GetTransform( i );
        HashScalar( hasher, td.localPos.x );
        HashScalar( hasher, td.localPos.y );
        HashScalar( hasher, td.localPos.z );
        HashScalar( hasher, td.localRot.x );
        HashScalar( hasher, td.localRot.y );
        HashScalar( hasher, td.localRot.z );
        HashScalar( hasher, td.localRot.w );
        HashScalar( hasher, td.localScale.x );
        HashScalar( hasher, td.localScale.y );
        HashScalar( hasher, td.localScale.z );

        const SHierarchyNode& node = m_transforms.GetNode( i );
        hasher.UpdateUInt32( node.parentIndex );
    }

    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float32, Float32 >;
template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float32, Float64 >;
template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< Float64, Float64 >;
template class GUCEF_SCENE_PUBLIC_CPP CTSceneWorld< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
