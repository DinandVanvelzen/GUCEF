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

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsMutableCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY_H
#include "gucefPHYSICS_CTPhysicsBody.h"
#define GUCEF_PHYSICS_CTPHYSICSBODY_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODY_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsClusterUnion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: AABB overlap test for deterministic fracture bond generation
struct SClusterBondHelpers
{
    template < typename T >
    static bool ComputeExpandedAabbOverlapArea( const GEOMETRY::CTAxisAlignedBox3D< T >& a,
                                                const MATH::CTVector3D< T >& offsetA,
                                                const GEOMETRY::CTAxisAlignedBox3D< T >& b,
                                                const MATH::CTVector3D< T >& offsetB,
                                                const T& margin,
                                                T& outArea )
    {
        const T zero = MATH::CTNumericTraits< T >::Zero();
        const T aMinX = a.min.x + offsetA.x - margin;
        const T aMinY = a.min.y + offsetA.y - margin;
        const T aMinZ = a.min.z + offsetA.z - margin;
        const T aMaxX = a.max.x + offsetA.x + margin;
        const T aMaxY = a.max.y + offsetA.y + margin;
        const T aMaxZ = a.max.z + offsetA.z + margin;

        const T bMinX = b.min.x + offsetB.x - margin;
        const T bMinY = b.min.y + offsetB.y - margin;
        const T bMinZ = b.min.z + offsetB.z - margin;
        const T bMaxX = b.max.x + offsetB.x + margin;
        const T bMaxY = b.max.y + offsetB.y + margin;
        const T bMaxZ = b.max.z + offsetB.z + margin;

        const T ox = ( ( aMaxX < bMaxX ) ? aMaxX : bMaxX ) - ( ( aMinX > bMinX ) ? aMinX : bMinX );
        const T oy = ( ( aMaxY < bMaxY ) ? aMaxY : bMaxY ) - ( ( aMinY > bMinY ) ? aMinY : bMinY );
        const T oz = ( ( aMaxZ < bMaxZ ) ? aMaxZ : bMaxZ ) - ( ( aMinZ > bMinZ ) ? aMinZ : bMinZ );
        if ( ox <= zero || oy <= zero || oz <= zero )
        {
            outArea = zero;
            return false;
        }
        const T ax = oy * oz;
        const T ay = ox * oz;
        const T az = ox * oy;
        outArea = ( ax >= ay && ax >= az ) ? ax : ( ( ay >= az ) ? ay : az );
        return true;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsClusterUnion< T, TPosition >::CTPhysicsClusterUnion( void )
    : m_collection()
    , m_graph()
    , m_debrisBudget()
    , m_clusters()
    , m_bodyPool()
    , m_bodyPoolInUse()
    , m_nextClusterId( 1U )
{
}

template < typename T, typename TPosition >
CTPhysicsClusterUnion< T, TPosition >::~CTPhysicsClusterUnion()
{
    Clear( GUCEF_NULL );
}

template < typename T, typename TPosition >
void
CTPhysicsClusterUnion< T, TPosition >::Clear( TWorld* world )
{
    if ( world != GUCEF_NULL )
    {
        for ( size_t i = 0; i < m_clusters.size(); ++i )
        {
            if ( m_clusters[ i ].m_active && m_clusters[ i ].m_bodyPoolIndex < m_bodyPool.size() && m_bodyPool[ m_clusters[ i ].m_bodyPoolIndex ] != GUCEF_NULL )
                world->RemoveBody( *m_bodyPool[ m_clusters[ i ].m_bodyPoolIndex ] );
        }
    }
    for ( size_t i = 0; i < m_bodyPool.size(); ++i )
    {
        if ( m_bodyPool[ i ] != GUCEF_NULL )
        {
            // GUCEF_ALLOC_JUSTIFIED: release pre-allocated stable CTPhysicsBody pool slot
            GUCEF_DELETE m_bodyPool[ i ];
            m_bodyPool[ i ] = GUCEF_NULL;
        }
    }
    m_bodyPool.clear();
    m_bodyPoolInUse.clear();
    m_clusters.clear();
    m_graph.Clear();
    m_debrisBudget.Clear();
    m_collection.Clear();
    m_nextClusterId = 1U;
}

template < typename T, typename TPosition >
typename CTPhysicsClusterUnion< T, TPosition >::TPhysicsShapePtr
CTPhysicsClusterUnion< T, TPosition >::BuildCompoundShapeForChunks( const GUCEF::vector< UInt32 >& chunkIndices,
                                                                    const TVector3& originOffset,
                                                                    CTMassProperties< T >& outMassProps ) const
{
    // GUCEF_ALLOC_JUSTIFIED: mutable compound shape owned by CTSharedPtr
    CTPhysicsMutableCompoundShape< T >* rawCompound = GUCEF_NEW CTPhysicsMutableCompoundShape< T >();
    for ( size_t i = 0; i < chunkIndices.size(); ++i )
    {
        const SPhysicsFractureChunk< T >& ch = m_collection.GetChunk( chunkIndices[ i ] );
        if ( ch.m_shape.GetPointerAlways() == GUCEF_NULL )
            continue;
        MATH::CTTransform3D< T > localXf = ch.m_restLocalTransform;
        localXf.position -= originOffset;
        rawCompound->AddChild( ch.m_shape, localXf );
    }
    rawCompound->CommitChanges();
    outMassProps = rawCompound->GetUnitMassProperties().ScaledByDensity( m_collection.GetDensity() );
    return TPhysicsShapePtr( rawCompound );
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsClusterUnion< T, TPosition >::ComputeMassWeightedLocalCentroid( const GUCEF::vector< UInt32 >& chunkIndices ) const
{
    const T zero = TMathTraits::Zero();
    T totalM = zero;
    TVector3 sum;
    for ( size_t i = 0; i < chunkIndices.size(); ++i )
    {
        const SPhysicsFractureChunk< T >& ch = m_collection.GetChunk( chunkIndices[ i ] );
        const T m = ( ch.m_restMassProperties.m_mass > zero ) ? ch.m_restMassProperties.m_mass : TMathTraits::One();
        totalM += m;
        sum += ch.m_restLocalTransform.position * m;
    }
    if ( totalM <= zero )
        return TVector3();
    return sum / totalM;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsClusterUnion< T, TPosition >::FindFreeBodyPoolIndex( void ) const
{
    for ( size_t i = 0; i < m_bodyPoolInUse.size(); ++i )
    {
        if ( m_bodyPoolInUse[ i ] == 0U )
            return static_cast< UInt32 >( i );
    }
    return GUCEF_UINT32MAX;
}

template < typename T, typename TPosition >
Int32
CTPhysicsClusterUnion< T, TPosition >::FindClusterIndexByBodyId( const SPhysicsObjectId& bodyId ) const
{
    if ( !bodyId.IsValid() )
        return -1;
    for ( size_t i = 0; i < m_clusters.size(); ++i )
    {
        if ( m_clusters[ i ].m_active && m_clusters[ i ].m_bodyId == bodyId )
            return static_cast< Int32 >( i );
    }
    return -1;
}

template < typename T, typename TPosition >
bool
CTPhysicsClusterUnion< T, TPosition >::Initialize( TWorld& world,
                                                   const TCollection& collection,
                                                   const TTransform& initialTransform,
                                                   const T& defaultBondThreshold,
                                                   UInt32 maxActiveClusters )
{
    Clear( &world );
    m_collection = collection;
    GUCEF::vector< UInt32 > leaves;
    m_collection.CollectLeafChunkIndices( leaves );
    if ( leaves.empty() || maxActiveClusters < 1U )
        return false;

    const UInt32 totalPool = maxActiveClusters + 1U;
    m_bodyPool.resize( totalPool, GUCEF_NULL );
    m_bodyPoolInUse.resize( totalPool, 0U );
    for ( UInt32 i = 0U; i < totalPool; ++i )
    {
        // GUCEF_ALLOC_JUSTIFIED: stable caller-owned CTPhysicsBody address required by CTPhysicsWorld
        m_bodyPool[ i ] = GUCEF_NEW TBody();
    }
    m_debrisBudget.Initialize( maxActiveClusters );

    /* Build connectivity graph over all collection chunk indices */
    const UInt32 chunkCount = m_collection.GetChunkCount();
    m_graph.Initialize( chunkCount );
    const T margin = TKind::FromFloat64( 0.05 );
    for ( size_t i = 0; i < leaves.size(); ++i )
    {
        const SPhysicsFractureChunk< T >& ca = m_collection.GetChunk( leaves[ i ] );
        if ( ca.m_shape.GetPointerAlways() == GUCEF_NULL )
            continue;
        for ( size_t j = i + 1; j < leaves.size(); ++j )
        {
            const SPhysicsFractureChunk< T >& cb = m_collection.GetChunk( leaves[ j ] );
            if ( cb.m_shape.GetPointerAlways() == GUCEF_NULL )
                continue;
            T overlapArea = TMathTraits::Zero();
            if ( SClusterBondHelpers::ComputeExpandedAabbOverlapArea( ca.m_shape->GetLocalBounds(),
                                                                      ca.m_restLocalTransform.position,
                                                                      cb.m_shape->GetLocalBounds(),
                                                                      cb.m_restLocalTransform.position,
                                                                      margin,
                                                                      overlapArea ) )
            {
                m_graph.AddBond( ca.m_chunkIndex, cb.m_chunkIndex, overlapArea, defaultBondThreshold, 0U );
            }
        }
    }

    /* Spawn primary intact root cluster body */
    CTMassProperties< T > rootMassProps;
    TPhysicsShapePtr rootShape = BuildCompoundShapeForChunks( leaves, TVector3(), rootMassProps );
    CTPhysicsBodyDesc< T, TPosition > desc( PHYSICSBODYTYPE_DYNAMIC );
    CTPhysicsColliderDesc< T > col( rootShape );
    col.m_material.m_density = m_collection.GetDensity();
    desc.AddCollider( col );
    desc.m_initialTransform = initialTransform;

    m_bodyPoolInUse[ 0 ] = 1U;
    if ( PHYSICSRESULT_SUCCESS != world.AddBody( *m_bodyPool[ 0 ], desc ) )
    {
        Clear( GUCEF_NULL );
        return false;
    }
    if ( rootMassProps.IsValid() )
        world.SetBodyMassProperties( m_bodyPool[ 0 ]->GetId(), rootMassProps );

    TActiveCluster rootCluster;
    rootCluster.m_clusterId = m_nextClusterId++;
    rootCluster.m_bodyId = m_bodyPool[ 0 ]->GetId();
    rootCluster.m_bodyPoolIndex = 0U;
    rootCluster.m_debrisSlotIndex = GUCEF_UINT32MAX;
    rootCluster.m_chunkIndices = leaves;
    rootCluster.m_shape = rootShape;
    rootCluster.m_active = true;
    m_clusters.push_back( rootCluster );
    return true;
}

template < typename T, typename TPosition >
void
CTPhysicsClusterUnion< T, TPosition >::ApplyChunkStrain( UInt32 chunkIndex, const T& strainAmount )
{
    m_graph.InjectExternalStrain( chunkIndex, strainAmount );
}

template < typename T, typename TPosition >
void
CTPhysicsClusterUnion< T, TPosition >::ApplyRadialStrain( const TWorld& world,
                                                          const TVector3& worldPoint,
                                                          const T& radius,
                                                          const T& strainMagnitude )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    if ( radius <= zero || strainMagnitude <= zero )
        return;

    for ( size_t c = 0; c < m_clusters.size(); ++c )
    {
        const TActiveCluster& cl = m_clusters[ c ];
        if ( !cl.m_active || !cl.m_bodyId.IsValid() )
            continue;
        const TTransform xf = world.GetBodyTransform( cl.m_bodyId );
        const TVector3 bodyPos( static_cast< T >( xf.position.x ),
                                static_cast< T >( xf.position.y ),
                                static_cast< T >( xf.position.z ) );
        for ( size_t k = 0; k < cl.m_chunkIndices.size(); ++k )
        {
            const UInt32 chunkIdx = cl.m_chunkIndices[ k ];
            const SPhysicsFractureChunk< T >& ch = m_collection.GetChunk( chunkIdx );
            const TVector3 chunkWorld = bodyPos + xf.rotation.Rotate( ch.m_restLocalTransform.position );
            const T dist = ( chunkWorld - worldPoint ).GetLength();
            if ( dist <= radius )
            {
                const T falloff = one - ( dist / radius );
                m_graph.InjectExternalStrain( chunkIdx, strainMagnitude * falloff );
            }
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsClusterUnion< T, TPosition >::ApplyContactForceReports( const GUCEF::vector< SPhysicsContactForceReport< T, TPosition > >& reports,
                                                                 const T& impulseToStrainScale )
{
    if ( impulseToStrainScale <= TMathTraits::Zero() )
        return;
    for ( size_t r = 0; r < reports.size(); ++r )
    {
        const SPhysicsContactForceReport< T, TPosition >& rep = reports[ r ];
        const T strain = rep.normalImpulse * impulseToStrainScale;
        if ( strain <= TMathTraits::Zero() )
            continue;
        const Int32 idxA = FindClusterIndexByBodyId( rep.bodyIdA );
        if ( idxA >= 0 && !m_clusters[ static_cast< size_t >( idxA ) ].m_chunkIndices.empty() )
            m_graph.InjectExternalStrain( m_clusters[ static_cast< size_t >( idxA ) ].m_chunkIndices[ 0 ], strain );
        const Int32 idxB = FindClusterIndexByBodyId( rep.bodyIdB );
        if ( idxB >= 0 && !m_clusters[ static_cast< size_t >( idxB ) ].m_chunkIndices.empty() )
            m_graph.InjectExternalStrain( m_clusters[ static_cast< size_t >( idxB ) ].m_chunkIndices[ 0 ], strain );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsClusterUnion< T, TPosition >::ApplyForceFieldStrain( const TWorld& world,
                                                              const TForceFieldManager& ffMgr,
                                                              UInt64 layerMask )
{
    const T zero = TMathTraits::Zero();
    for ( size_t c = 0; c < m_clusters.size(); ++c )
    {
        const TActiveCluster& cl = m_clusters[ c ];
        if ( !cl.m_active || !cl.m_bodyId.IsValid() )
            continue;
        const TTransform xf = world.GetBodyTransform( cl.m_bodyId );
        const TVector3 bodyPos( static_cast< T >( xf.position.x ),
                                static_cast< T >( xf.position.y ),
                                static_cast< T >( xf.position.z ) );
        const TVector3 bodyVel = world.GetBodyLinearVelocity( cl.m_bodyId );
        for ( size_t k = 0; k < cl.m_chunkIndices.size(); ++k )
        {
            const UInt32 chunkIdx = cl.m_chunkIndices[ k ];
            const SPhysicsFractureChunk< T >& ch = m_collection.GetChunk( chunkIdx );
            const TVector3 cw = bodyPos + xf.rotation.Rotate( ch.m_restLocalTransform.position );
            SPhysicsForceFieldSample< T > sample;
            ffMgr.EvaluateAtPoint( MATH::CTVector3D< TPosition >( static_cast< TPosition >( cw.x ),
                                                                  static_cast< TPosition >( cw.y ),
                                                                  static_cast< TPosition >( cw.z ) ),
                                   bodyVel,
                                   layerMask,
                                   sample );
            if ( sample.strain > zero )
                m_graph.InjectExternalStrain( chunkIdx, sample.strain );
        }
    }
}

template < typename T, typename TPosition >
UInt32
CTPhysicsClusterUnion< T, TPosition >::ProcessFractures( TWorld& world,
                                                         GUCEF::vector< TSplitRecord >& outSplits,
                                                         UInt32 maxHops )
{
    outSplits.clear();
    const UInt32 brokenNow = m_graph.PropagateAndBreak( maxHops );
    if ( brokenNow == 0U )
        return 0U;

    const T peakStrain = m_graph.GetLastPeakStrain();
    const size_t initialClusterCount = m_clusters.size();
    UInt32 spawnedCount = 0U;

    for ( size_t ci = 0; ci < initialClusterCount; ++ci )
    {
        if ( !m_clusters[ ci ].m_active || m_clusters[ ci ].m_chunkIndices.size() < 2U )
            continue;

        GUCEF::vector< GUCEF::vector< UInt32 > > components;
        m_graph.ExtractConnectedComponentsForSubset( m_clusters[ ci ].m_chunkIndices, components );
        if ( components.size() < 2U )
            continue;

        /* Select kept component: largest chunk count, tie-break smallest chunk index */
        size_t keptIdx = 0;
        for ( size_t comp = 1; comp < components.size(); ++comp )
        {
            if ( components[ comp ].size() > components[ keptIdx ].size() )
                keptIdx = comp;
        }

        const TTransform parentXf = world.GetBodyTransform( m_clusters[ ci ].m_bodyId );
        const TVector3 parentPos( static_cast< T >( parentXf.position.x ),
                                  static_cast< T >( parentXf.position.y ),
                                  static_cast< T >( parentXf.position.z ) );
        const TVector3 parentLinVel = world.GetBodyLinearVelocity( m_clusters[ ci ].m_bodyId );
        const TVector3 parentAngVel = world.GetBodyAngularVelocity( m_clusters[ ci ].m_bodyId );
        const UInt32 sourceClusterId = m_clusters[ ci ].m_clusterId;

        /* Update kept cluster in-place */
        CTMassProperties< T > keptMassProps;
        TPhysicsShapePtr keptShape = BuildCompoundShapeForChunks( components[ keptIdx ], TVector3(), keptMassProps );
        m_clusters[ ci ].m_chunkIndices = components[ keptIdx ];
        m_clusters[ ci ].m_shape = keptShape;
        if ( keptMassProps.IsValid() )
            world.SetBodyMassProperties( m_clusters[ ci ].m_bodyId, keptMassProps );

        /* Spawn detached components in deterministic ascending chunk[0] order */
        for ( size_t comp = 0; comp < components.size(); ++comp )
        {
            if ( comp == keptIdx )
                continue;

            const GUCEF::vector< UInt32 >& detChunks = components[ comp ];
            const TVector3 localCom = ComputeMassWeightedLocalCentroid( detChunks );
            const TVector3 rWorld = parentXf.rotation.Rotate( localCom );
            const TVector3 childPos = parentPos + rWorld;
            const TVector3 childVel = parentLinVel + parentAngVel.Cross( rWorld );

            CTMassProperties< T > childMassProps;
            TPhysicsShapePtr childShape = BuildCompoundShapeForChunks( detChunks, localCom, childMassProps );

            SPhysicsObjectId evictedId = SPhysicsObjectId::Invalid();
            const UInt32 debrisSlot = m_debrisBudget.AcquireSlot( SPhysicsObjectId::Invalid(), detChunks[ 0 ], &evictedId );
            if ( evictedId.IsValid() )
            {
                const Int32 evIdx = FindClusterIndexByBodyId( evictedId );
                if ( evIdx >= 0 )
                {
                    const UInt32 evPoolIdx = m_clusters[ static_cast< size_t >( evIdx ) ].m_bodyPoolIndex;
                    if ( evPoolIdx < m_bodyPool.size() && m_bodyPool[ evPoolIdx ] != GUCEF_NULL )
                        world.RemoveBody( *m_bodyPool[ evPoolIdx ] );
                    m_bodyPoolInUse[ evPoolIdx ] = 0U;
                    m_clusters[ static_cast< size_t >( evIdx ) ].m_active = false;
                    m_clusters[ static_cast< size_t >( evIdx ) ].m_bodyId = SPhysicsObjectId::Invalid();
                }
            }

            const UInt32 poolIdx = FindFreeBodyPoolIndex();
            if ( poolIdx == GUCEF_UINT32MAX )
                continue;

            CTPhysicsBodyDesc< T, TPosition > childDesc( PHYSICSBODYTYPE_DYNAMIC );
            CTPhysicsColliderDesc< T > childCol( childShape );
            childCol.m_material.m_density = m_collection.GetDensity();
            childDesc.AddCollider( childCol );
            childDesc.m_initialTransform.position = MATH::CTVector3D< TPosition >(
                static_cast< TPosition >( childPos.x ),
                static_cast< TPosition >( childPos.y ),
                static_cast< TPosition >( childPos.z ) );
            childDesc.m_initialTransform.rotation = parentXf.rotation;

            m_bodyPoolInUse[ poolIdx ] = 1U;
            if ( PHYSICSRESULT_SUCCESS != world.AddBody( *m_bodyPool[ poolIdx ], childDesc ) )
            {
                m_bodyPoolInUse[ poolIdx ] = 0U;
                continue;
            }

            const SPhysicsObjectId childBodyId = m_bodyPool[ poolIdx ]->GetId();
            if ( childMassProps.IsValid() )
                world.SetBodyMassProperties( childBodyId, childMassProps );
            world.SetBodyLinearVelocity( childBodyId, childVel );
            world.SetBodyAngularVelocity( childBodyId, parentAngVel );

            TActiveCluster newCluster;
            newCluster.m_clusterId = m_nextClusterId++;
            newCluster.m_bodyId = childBodyId;
            newCluster.m_bodyPoolIndex = poolIdx;
            newCluster.m_debrisSlotIndex = debrisSlot;
            newCluster.m_chunkIndices = detChunks;
            newCluster.m_shape = childShape;
            newCluster.m_active = true;
            m_clusters.push_back( newCluster );

            TSplitRecord rec;
            rec.m_sourceClusterId = sourceClusterId;
            rec.m_newClusterId = newCluster.m_clusterId;
            rec.m_chunkIndices = detChunks;
            rec.m_peakStrain = peakStrain;
            rec.m_brokenEdgeCount = brokenNow;
            outSplits.push_back( rec );
            ++spawnedCount;
        }
    }

    return spawnedCount;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsClusterUnion< T, TPosition >::GetActiveClusterCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_clusters.size(); ++i )
    {
        if ( m_clusters[ i ].m_active )
            ++count;
    }
    return count;
}

template < typename T, typename TPosition >
const typename CTPhysicsClusterUnion< T, TPosition >::TActiveCluster&
CTPhysicsClusterUnion< T, TPosition >::GetCluster( UInt32 idx ) const
{
    return m_clusters[ idx ];
}

template < typename T, typename TPosition >
UInt64
CTPhysicsClusterUnion< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt64( m_graph.ComputeStateHash() );
    hasher.UpdateUInt64( m_debrisBudget.ComputeStateHash() );
    hasher.UpdateUInt32( static_cast< UInt32 >( m_clusters.size() ) );
    for ( size_t i = 0; i < m_clusters.size(); ++i )
    {
        const TActiveCluster& cl = m_clusters[ i ];
        hasher.UpdateUInt32( cl.m_clusterId );
        hasher.UpdateBool( cl.m_active );
        hasher.UpdateUInt32( static_cast< UInt32 >( cl.m_chunkIndices.size() ) );
        for ( size_t k = 0; k < cl.m_chunkIndices.size(); ++k )
            hasher.UpdateUInt32( cl.m_chunkIndices[ k ] );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
