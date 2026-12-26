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

#include "gucefPHYSICS_CTNarrowphase.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INNER CHUNK BODY                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTNarrowphase< T, TPosition >::CUpdateChunkBody::CUpdateChunkBody( CTNarrowphase& narrowphase,
                                                                   TContactCache& contactCache,
                                                                   const TAccessor& accessor,
                                                                   const T& linearSlop,
                                                                   const T& speculativeDistance,
                                                                   const T& timeStep,
                                                                   UInt32 blockSize )
    : m_narrowphase( narrowphase )
    , m_contactCache( contactCache )
    , m_accessor( accessor )
    , m_linearSlop( linearSlop )
    , m_speculativeDistance( speculativeDistance )
    , m_timeStep( timeStep )
    , m_blockSize( blockSize )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTNarrowphase< T, TPosition >::CUpdateChunkBody::~CUpdateChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTNarrowphase< T, TPosition >::CUpdateChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    const UInt32 total = m_contactCache.GetContactCount();
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total )
        end = total;
    if ( begin < end )
        m_narrowphase.UpdateRange( m_contactCache, m_accessor, m_linearSlop, m_speculativeDistance, m_timeStep, begin, end, participantIndex );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTNarrowphase< T, TPosition >::CTNarrowphase( void )
    : m_epaWorkspaces()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTNarrowphase< T, TPosition >::~CTNarrowphase()
{
    for ( size_t i = 0; i < m_epaWorkspaces.size(); ++i )
    {
        if ( GUCEF_NULL != m_epaWorkspaces[ i ] )
        {
            // GUCEF_ALLOC_JUSTIFIED: releasing per-participant EPA workspace owned by CTNarrowphase
            GUCEF_DELETE m_epaWorkspaces[ i ];
            m_epaWorkspaces[ i ] = GUCEF_NULL;
        }
    }
    m_epaWorkspaces.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTNarrowphase< T, TPosition >::EnsureParticipants( UInt32 participantCount )
{
    if ( participantCount < 1U )
        participantCount = 1U;
    while ( static_cast< UInt32 >( m_epaWorkspaces.size() ) < participantCount )
    {
        // GUCEF_ALLOC_JUSTIFIED: persistent per-participant EPA workspace avoids stack overflow and steady-state allocation
        m_epaWorkspaces.push_back( GUCEF_NEW TEpa() );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTNarrowphase< T, TPosition >::UpdateRange( TContactCache& contactCache,
                                            const TAccessor& accessor,
                                            const T& linearSlop,
                                            const T& speculativeDistance,
                                            const T& timeStep,
                                            UInt32 begin,
                                            UInt32 end,
                                            UInt32 participantIndex )
{
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTTransform3D< T > TLocalTransform3;
    typedef MATH::CTTransform3D< T, TPosition > TWorldTransform;

    TEpa& epa = *m_epaWorkspaces[ participantIndex % static_cast< UInt32 >( m_epaWorkspaces.size() ) ];
    GUCEF::vector< typename TContactCache::SContactRecord >& contacts = contactCache.GetContacts();

    for ( UInt32 i = begin; i < end; ++i )
    {
        typename TContactCache::SContactRecord& rec = contacts[ i ];
        rec.wasTouching = rec.isTouching;
        rec.beginTouching = false;
        rec.endTouching = false;

        const CTPhysicsShape< T >* shapeA = GUCEF_NULL;
        const CTPhysicsShape< T >* shapeB = GUCEF_NULL;
        TWorldTransform worldA;
        TWorldTransform worldB;

        if ( !accessor.GetColliderShapeAndTransform( rec.bodyIdA, rec.colliderIdA, shapeA, worldA )
          || !accessor.GetColliderShapeAndTransform( rec.bodyIdB, rec.colliderIdB, shapeB, worldB )
          || GUCEF_NULL == shapeA
          || GUCEF_NULL == shapeB )
        {
            rec.isTouching = false;
            if ( !rec.isSensorPair )
                rec.manifold.ResetPoints();
            if ( rec.wasTouching )
                rec.endTouching = true;
            continue;
        }

        /* Compute B relative to A in TPosition first for exact large-world cancellation (design §6.6) */
        const TPosVector3 deltaPos = worldB.position - worldA.position;
        const TQuat invRotA = worldA.rotation.Inverse();
        const TVector3 relPosInA = invRotA.Rotate( TVector3(
            static_cast< T >( deltaPos.x ),
            static_cast< T >( deltaPos.y ),
            static_cast< T >( deltaPos.z ) ) );
        const TQuat relRot = ( invRotA * worldB.rotation ).Normalized();
        const TLocalTransform3 transformBInA( relPosInA, relRot, worldB.scale );

        const T pairSpecDist = ( timeStep > MATH::CTNumericTraits< T >::Zero() )
            ? ( speculativeDistance + accessor.GetColliderApproachBound( rec.bodyIdA, timeStep ) + accessor.GetColliderApproachBound( rec.bodyIdB, timeStep ) )
            : speculativeDistance;

        GEOMETRY::CTContactManifold< T > freshManifold;
        const bool touching = CTCollisionDispatchTable< T >::Collide(
            *shapeA, *shapeB, transformBInA, pairSpecDist,
            rec.isSensorPair ? GUCEF_NULL : &rec.manifold.m_gjkCache,
            epa, rec.isSensorPair, freshManifold, 0U );

        if ( rec.isSensorPair )
        {
            rec.manifold.Clear();
            rec.isTouching = touching;
        }
        else
        {
            rec.manifold.UpdateFromSingleShot( freshManifold, transformBInA, worldA.rotation, linearSlop, pairSpecDist );
            rec.isTouching = rec.manifold.IsTouching();
        }

        if ( !rec.wasTouching && rec.isTouching )
            rec.beginTouching = true;
        else if ( rec.wasTouching && !rec.isTouching )
            rec.endTouching = true;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTNarrowphase< T, TPosition >::UpdateContacts( TContactCache& contactCache,
                                               const TAccessor& accessor,
                                               const T& linearSlop,
                                               const T& speculativeDistance,
                                               const T& timeStep,
                                               CIPhysicsParallelExecutor* executor,
                                               UInt32 minParallelBatch )
{GUCEF_TRACE;

    const UInt32 contactCount = contactCache.GetContactCount();
    if ( 0 == contactCount )
        return PHYSICSRESULT_SUCCESS;

    const bool useParallel = ( GUCEF_NULL != executor )
                          && ( executor->GetMaxParticipantCount() > 1U )
                          && ( contactCount >= minParallelBatch );

    if ( useParallel )
    {
        EnsureParticipants( executor->GetMaxParticipantCount() );
        const UInt32 blockSize = 32U;
        const UInt32 chunkCount = ( contactCount + blockSize - 1U ) / blockSize;
        CUpdateChunkBody body( *this, contactCache, accessor, linearSlop, speculativeDistance, timeStep, blockSize );
        return executor->Run( body, chunkCount );
    }

    EnsureParticipants( 1U );
    UpdateRange( contactCache, accessor, linearSlop, speculativeDistance, timeStep, 0U, contactCount, 0U );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTNarrowphase< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
