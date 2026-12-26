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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CPHYSICSBACKEND_H
#include "gucefPHYSICS_CPhysicsBackend.h"
#define GUCEF_PHYSICS_CPHYSICSBACKEND_H
#endif /* GUCEF_PHYSICS_CPHYSICSBACKEND_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#include "gucefPHYSICS_CTPhysicsShapeCooker.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#include "gucefPHYSICS_CTPhysicsSceneQueries.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H ? */

#include "gucefPHYSICS_CTBuiltinPhysicsScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBuiltinPhysicsScene< T, TPosition >::CTBuiltinPhysicsScene( CPhysicsBackend* backend,
                                                              const TSceneSettings& settings )
    : CTPhysicsScene< T, TPosition >()
    , m_backend( backend )
    , m_world( settings.m_worldSettings, settings.m_simulationSpace )
    , m_shapes()
    , m_freeShapeIndices()
    , m_ownedBodiesByWorldIndex()
    , m_nodeSync()
    , m_characters()
    , m_freeCharIndices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBuiltinPhysicsScene< T, TPosition >::~CTBuiltinPhysicsScene()
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_characters.size(); ++i )
    {
        if ( m_characters[ i ].alive && GUCEF_NULL != m_characters[ i ].controller )
        {
            // GUCEF_ALLOC_JUSTIFIED: destroy scene-owned character controller
            GUCEF_DELETE m_characters[ i ].controller;
            m_characters[ i ].controller = GUCEF_NULL;
            m_characters[ i ].alive = false;
        }
    }
    m_characters.clear();
    m_freeCharIndices.clear();

    m_nodeSync.Clear();

    for ( size_t i = 0; i < m_ownedBodiesByWorldIndex.size(); ++i )
    {
        if ( GUCEF_NULL != m_ownedBodiesByWorldIndex[ i ] )
        {
            // GUCEF_ALLOC_JUSTIFIED: destroy scene-owned body node (destructor detaches from m_world)
            GUCEF_DELETE m_ownedBodiesByWorldIndex[ i ];
            m_ownedBodiesByWorldIndex[ i ] = GUCEF_NULL;
        }
    }
    m_ownedBodiesByWorldIndex.clear();
    m_shapes.clear();
    m_freeShapeIndices.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CPhysicsBackend*
CTBuiltinPhysicsScene< T, TPosition >::GetBackend( void ) const
{
    return m_backend;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBuiltinPhysicsScene< T, TPosition >::GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const
{
    if ( GUCEF_NULL != m_backend )
        m_backend->GetCapabilities( capabilities );
    else
        capabilities.Clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTBuiltinPhysicsScene< T, TPosition >::TSpace&
CTBuiltinPhysicsScene< T, TPosition >::GetSimulationSpace( void )
{
    return m_world.GetSimulationSpace();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTBuiltinPhysicsScene< T, TPosition >::TSpace&
CTBuiltinPhysicsScene< T, TPosition >::GetSimulationSpace( void ) const
{
    return m_world.GetSimulationSpace();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTBuiltinPhysicsScene< T, TPosition >::TShapePtr
CTBuiltinPhysicsScene< T, TPosition >::ResolveShape( const TPhysicsShapeHandle& handle ) const
{
    if ( !handle.IsValid() || handle.index >= static_cast< UInt32 >( m_shapes.size() ) )
        return TShapePtr();
    const SShapeSlot& slot = m_shapes[ handle.index ];
    if ( !slot.alive || slot.generation != handle.generation )
        return TShapePtr();
    return slot.shape;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::CreateShape( const TShapeDesc& desc, TPhysicsShapeHandle& outHandle )
{
    outHandle = TPhysicsShapeHandle::Invalid();
    CTPhysicsShapeCooker< T > cooker;
    TShapePtr shape;
    const TPhysicsResult cookRes = cooker.Cook( desc, shape );
    if ( PHYSICSRESULT_SUCCESS != cookRes )
        return cookRes;
    return RegisterShape( shape, outHandle );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::RegisterShape( const TShapePtr& shape, TPhysicsShapeHandle& outHandle )
{
    outHandle = TPhysicsShapeHandle::Invalid();
    if ( shape.IsNULL() )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    UInt32 idx = 0U;
    if ( !m_freeShapeIndices.empty() )
    {
        idx = m_freeShapeIndices.back();
        m_freeShapeIndices.pop_back();
    }
    else
    {
        idx = static_cast< UInt32 >( m_shapes.size() );
        m_shapes.push_back( SShapeSlot() );
    }

    SShapeSlot& slot = m_shapes[ idx ];
    slot.shape = shape;
    slot.alive = true;
    outHandle = SPhysicsObjectId::Make( idx, slot.generation );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::ReleaseShape( const TPhysicsShapeHandle& handle )
{
    if ( !handle.IsValid() || handle.index >= static_cast< UInt32 >( m_shapes.size() ) )
        return PHYSICSRESULT_NOT_FOUND;
    SShapeSlot& slot = m_shapes[ handle.index ];
    if ( !slot.alive || slot.generation != handle.generation )
        return PHYSICSRESULT_NOT_FOUND;

    slot.shape.Unlink();
    slot.alive = false;
    ++slot.generation;
    m_freeShapeIndices.push_back( handle.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::CreateBody( const TBodyDesc& desc, TSpace* node, SPhysicsObjectId& outBodyId )
{
    outBodyId = SPhysicsObjectId::Invalid();
    // GUCEF_ALLOC_JUSTIFIED: scene-owned body node detached/destroyed by DestroyBody or destructor
    TBody* body = GUCEF_NEW TBody();
    const TPhysicsResult res = m_world.AddBody( *body, desc );
    if ( PHYSICSRESULT_SUCCESS != res )
    {
        // GUCEF_ALLOC_JUSTIFIED: cleanup on failed AddBody
        GUCEF_DELETE body;
        return res;
    }

    outBodyId = body->GetId();
    if ( outBodyId.index >= static_cast< UInt32 >( m_ownedBodiesByWorldIndex.size() ) )
        m_ownedBodiesByWorldIndex.resize( outBodyId.index + 1U, GUCEF_NULL );
    m_ownedBodiesByWorldIndex[ outBodyId.index ] = body;

    if ( GUCEF_NULL != node )
        m_nodeSync.RegisterBinding( outBodyId, node );

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::DestroyBody( const SPhysicsObjectId& bodyId )
{
    TBody* body = m_world.FindBody( bodyId );
    if ( GUCEF_NULL == body )
        return PHYSICSRESULT_NOT_FOUND;

    m_nodeSync.UnregisterBinding( bodyId );
    const TPhysicsResult res = m_world.RemoveBody( *body );
    if ( bodyId.index < static_cast< UInt32 >( m_ownedBodiesByWorldIndex.size() ) &&
         m_ownedBodiesByWorldIndex[ bodyId.index ] == body )
    {
        m_ownedBodiesByWorldIndex[ bodyId.index ] = GUCEF_NULL;
        // GUCEF_ALLOC_JUSTIFIED: destroy scene-owned body node
        GUCEF_DELETE body;
    }
    return res;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetTransform( const SPhysicsObjectId& bodyId, const TTransform& simSpaceTransform )
{
    return m_world.SetBodyTransform( bodyId, simSpaceTransform );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::GetTransform( const SPhysicsObjectId& bodyId, TTransform& outTransform ) const
{
    if ( GUCEF_NULL == m_world.FindBody( bodyId ) )
        return PHYSICSRESULT_NOT_FOUND;
    outTransform = m_world.GetBodyTransform( bodyId );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::GetTransforms( const SPhysicsObjectId* ids, UInt32 count, TTransform* outTransforms ) const
{
    if ( GUCEF_NULL == ids || GUCEF_NULL == outTransforms )
        return 0U;
    UInt32 copied = 0U;
    for ( UInt32 i = 0U; i < count; ++i )
    {
        if ( GUCEF_NULL != m_world.FindBody( ids[ i ] ) )
            outTransforms[ i ] = m_world.GetBodyTransform( ids[ i ] );
        else
            outTransforms[ i ] = TTransform::Identity();
        ++copied;
    }
    return copied;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetLinearVelocity( const SPhysicsObjectId& bodyId, const TVector3& velocity )
{
    return m_world.SetBodyLinearVelocity( bodyId, velocity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetAngularVelocity( const SPhysicsObjectId& bodyId, const TVector3& angularVelocity )
{
    return m_world.SetBodyAngularVelocity( bodyId, angularVelocity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::GetVelocities( const SPhysicsObjectId& bodyId, TVector3& outLinear, TVector3& outAngular ) const
{
    if ( GUCEF_NULL == m_world.FindBody( bodyId ) )
        return PHYSICSRESULT_NOT_FOUND;
    outLinear = m_world.GetBodyLinearVelocity( bodyId );
    outAngular = m_world.GetBodyAngularVelocity( bodyId );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::AddForce( const SPhysicsObjectId& bodyId, const TVector3& force )
{
    return m_world.AddBodyForce( bodyId, force );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::AddTorque( const SPhysicsObjectId& bodyId, const TVector3& torque )
{
    return m_world.AddBodyTorque( bodyId, torque );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::AddImpulse( const SPhysicsObjectId& bodyId, const TVector3& impulse )
{
    return m_world.AddBodyImpulse( bodyId, impulse );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::AddImpulseAtPoint( const SPhysicsObjectId& bodyId, const TVector3& impulse, const TPosPoint3& simSpacePoint )
{
    return m_world.AddBodyImpulseAtPoint( bodyId, impulse, simSpacePoint );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetKinematicTarget( const SPhysicsObjectId& bodyId, const TTransform& targetTransform, const T& timeStep )
{
    return m_world.SetBodyKinematicTarget( bodyId, targetTransform, timeStep );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetMassProperties( const SPhysicsObjectId& bodyId, const TMassProps& massProperties )
{
    return m_world.SetBodyMassProperties( bodyId, massProperties );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetDofMask( const SPhysicsObjectId& bodyId, UInt32 dofMask )
{
    return m_world.SetBodyDofMask( bodyId, dofMask );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::SetEnabled( const SPhysicsObjectId& bodyId, bool enabled )
{
    return m_world.SetBodyEnabled( bodyId, enabled );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::WakeUp( const SPhysicsObjectId& bodyId )
{
    return m_world.WakeBody( bodyId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBuiltinPhysicsScene< T, TPosition >::IsSleeping( const SPhysicsObjectId& bodyId ) const
{
    return m_world.IsBodySleeping( bodyId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::GetBodyCount( void ) const
{
    return m_world.GetBodyCount();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::AddCollider( const SPhysicsObjectId& bodyId,
                                                    const TPhysicsShapeHandle& shapeHandle,
                                                    const TColliderDesc& desc,
                                                    SPhysicsObjectId* outColliderId )
{
    TBody* body = m_world.FindBody( bodyId );
    if ( GUCEF_NULL == body )
        return PHYSICSRESULT_NOT_FOUND;

    TColliderDesc resolved = desc;
    if ( shapeHandle.IsValid() )
    {
        resolved.m_shape = ResolveShape( shapeHandle );
        if ( resolved.m_shape.IsNULL() )
            return PHYSICSRESULT_NOT_FOUND;
    }
    return m_world.AddColliderToBody( *body, resolved, outColliderId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::RemoveCollider( const SPhysicsObjectId& bodyId,
                                                       const SPhysicsObjectId& colliderId )
{
    TBody* body = m_world.FindBody( bodyId );
    if ( GUCEF_NULL == body )
        return PHYSICSRESULT_NOT_FOUND;
    return m_world.RemoveColliderFromBody( *body, colliderId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::CreateJoint( const TJointDescBase& desc, SPhysicsObjectId& outJointId )
{
    outJointId = SPhysicsObjectId::Invalid();
    return m_world.AddJoint( desc, &outJointId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::DestroyJoint( const SPhysicsObjectId& jointId )
{
    return m_world.RemoveJoint( jointId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::GetJointCount( void ) const
{
    return m_world.GetJointCount();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::CreateCharacter( const TCharSettings& settings,
                                                        const TPosVector3& initialPos,
                                                        SPhysicsObjectId& outCharId )
{
    outCharId = SPhysicsObjectId::Invalid();
    // GUCEF_ALLOC_JUSTIFIED: scene-owned character controller
    TCharacter* cc = GUCEF_NEW TCharacter();
    const TPhysicsResult res = cc->Init( m_world, settings, initialPos );
    if ( PHYSICSRESULT_SUCCESS != res )
    {
        // GUCEF_ALLOC_JUSTIFIED: cleanup on failed character Init
        GUCEF_DELETE cc;
        return res;
    }

    UInt32 idx = 0U;
    if ( !m_freeCharIndices.empty() )
    {
        idx = m_freeCharIndices.back();
        m_freeCharIndices.pop_back();
    }
    else
    {
        idx = static_cast< UInt32 >( m_characters.size() );
        m_characters.push_back( SCharSlot() );
    }

    SCharSlot& slot = m_characters[ idx ];
    slot.controller = cc;
    slot.alive = true;
    outCharId = SPhysicsObjectId::Make( idx, slot.generation );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::MoveCharacter( const SPhysicsObjectId& charId,
                                                      const TVector3& desiredVelocity,
                                                      const T& dt,
                                                      TCharMoveResult& outResult )
{
    if ( !charId.IsValid() || charId.index >= static_cast< UInt32 >( m_characters.size() ) )
        return PHYSICSRESULT_NOT_FOUND;
    SCharSlot& slot = m_characters[ charId.index ];
    if ( !slot.alive || slot.generation != charId.generation || GUCEF_NULL == slot.controller )
        return PHYSICSRESULT_NOT_FOUND;
    return slot.controller->Update( desiredVelocity, dt, outResult );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::DestroyCharacter( const SPhysicsObjectId& charId )
{
    if ( !charId.IsValid() || charId.index >= static_cast< UInt32 >( m_characters.size() ) )
        return PHYSICSRESULT_NOT_FOUND;
    SCharSlot& slot = m_characters[ charId.index ];
    if ( !slot.alive || slot.generation != charId.generation )
        return PHYSICSRESULT_NOT_FOUND;

    // GUCEF_ALLOC_JUSTIFIED: destroy scene-owned character controller
    GUCEF_DELETE slot.controller;
    slot.controller = GUCEF_NULL;
    slot.alive = false;
    ++slot.generation;
    m_freeCharIndices.push_back( charId.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::Step( const T& timeStep )
{
    const TPhysicsResult res = m_world.Step( timeStep );
    if ( PHYSICSRESULT_SUCCESS == res && m_nodeSync.GetBindingCount() > 0U )
        m_nodeSync.SyncOut( *this );
    return res;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTBuiltinPhysicsScene< T, TPosition >::TStepEvents&
CTBuiltinPhysicsScene< T, TPosition >::GetStepEvents( void ) const
{
    return m_world.GetStepEvents();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const CPhysicsStepStatistics&
CTBuiltinPhysicsScene< T, TPosition >::GetStepStatistics( void ) const
{
    return m_world.GetStepStatistics();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt64
CTBuiltinPhysicsScene< T, TPosition >::GetStepCount( void ) const
{
    return m_world.GetStepCount();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBuiltinPhysicsScene< T, TPosition >::RayCast( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit& outHit ) const
{
    return m_world.GetQueries().RayCast( ray, maxDistance, filter, outHit );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::RayCastAll( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, GUCEF::vector< TRayHit >& outHits ) const
{
    return m_world.GetQueries().RayCastAll( ray, maxDistance, filter, outHits );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBuiltinPhysicsScene< T, TPosition >::RayCastBatch( const TRay* rays, UInt32 count, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit* outHits, bool* outHasHit ) const
{
    m_world.GetQueries().RayCastBatch( rays, count, maxDistance, filter, outHits, outHasHit );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBuiltinPhysicsScene< T, TPosition >::ShapeCast( const TPhysicsShapeHandle& shapeHandle, const TTransform& start, const TVector3& translation, const SPhysicsQueryFilter& filter, TShapeCastHit& outHit ) const
{
    const TShapePtr shape = ResolveShape( shapeHandle );
    if ( shape.IsNULL() )
        return false;
    return m_world.GetQueries().ShapeCast( *shape, start, translation, filter, outHit );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::Overlap( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const SPhysicsQueryFilter& filter, GUCEF::vector< SPhysicsOverlapHit >& outHits ) const
{
    const TShapePtr shape = ResolveShape( shapeHandle );
    if ( shape.IsNULL() )
    {
        outHits.clear();
        return 0U;
    }
    return m_world.GetQueries().Overlap( *shape, pose, filter, outHits );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBuiltinPhysicsScene< T, TPosition >::CollideShape( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const T& separationTolerance, const SPhysicsQueryFilter& filter, GUCEF::vector< TCollideShapeHit >& outHits ) const
{
    const TShapePtr shape = ResolveShape( shapeHandle );
    if ( shape.IsNULL() )
    {
        outHits.clear();
        return 0U;
    }
    return m_world.GetQueries().CollideShape( *shape, pose, separationTolerance, filter, outHits );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::ComputeStateHash( UInt64& outHash ) const
{
    outHash = m_world.ComputeStateHash();
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::WriteState( CORE::CDynamicBuffer& out ) const
{
    return m_world.WriteState( out );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::ReadState( const CORE::CDynamicBuffer& in )
{
    return m_world.ReadState( in );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBuiltinPhysicsScene< T, TPosition >::GetDebugDraw( TDebugDraw& out, UInt32 flags ) const
{
    m_world.GetDebugDraw( out, flags );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
