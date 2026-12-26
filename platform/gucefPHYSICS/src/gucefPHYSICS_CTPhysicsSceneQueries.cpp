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

#include "gucefPHYSICS_CTPhysicsSceneQueries.h"
#include "gucefPHYSICS_CTPhysicsWorld.h"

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
CTPhysicsSceneQueries< T, TPosition >::CRayBatchChunkBody::CRayBatchChunkBody( const CTPhysicsSceneQueries& queries,
                                                                               const TRay* rays,
                                                                               UInt32 count,
                                                                               const T& maxDistance,
                                                                               const SPhysicsQueryFilter& filter,
                                                                               TRayHit* hits,
                                                                               bool* hitFlags,
                                                                               UInt32 blockSize )
    : m_queries( queries )
    , m_rays( rays )
    , m_count( count )
    , m_maxDistance( maxDistance )
    , m_filter( filter )
    , m_hits( hits )
    , m_hitFlags( hitFlags )
    , m_blockSize( blockSize )
{
}

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >::CRayBatchChunkBody::~CRayBatchChunkBody()
{
}

template < typename T, typename TPosition >
void
CTPhysicsSceneQueries< T, TPosition >::CRayBatchChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) participantIndex;
    const UInt32 begin = chunkIndex * m_blockSize;
    if ( begin >= m_count )
        return;
    const UInt32 end = ( begin + m_blockSize < m_count ) ? ( begin + m_blockSize ) : m_count;
    for ( UInt32 i = begin; i < end; ++i )
    {
        TRayHit h;
        const bool ok = m_queries.RayCast( m_rays[ i ], m_maxDistance, m_filter, h );
        if ( GUCEF_NULL != m_hitFlags )
            m_hitFlags[ i ] = ok;
        if ( GUCEF_NULL != m_hits )
            m_hits[ i ] = h;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      LIFECYCLE & HELPERS                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >::CTPhysicsSceneQueries( const TWorld* world )
    : m_world( world )
{
}

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >::CTPhysicsSceneQueries( const CTPhysicsSceneQueries& src )
    : m_world( src.m_world )
{
}

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >::~CTPhysicsSceneQueries()
{
}

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >&
CTPhysicsSceneQueries< T, TPosition >::operator=( const CTPhysicsSceneQueries& src )
{
    if ( this != &src )
        m_world = src.m_world;
    return *this;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneQueries< T, TPosition >::ComputeTreeMask( const SPhysicsQueryFilter& filter ) const
{
    typedef CTBroadphase< T, TPosition > TBp;
    const bool staticOnly = ( 0 != ( filter.flags & PHYSICSQUERY_STATIC_ONLY ) );
    const bool dynamicOnly = ( 0 != ( filter.flags & PHYSICSQUERY_DYNAMIC_ONLY ) );
    if ( staticOnly && !dynamicOnly )
        return ( 1U << TBp::TreeStatic );
    if ( dynamicOnly && !staticOnly )
        return ( 1U << TBp::TreeDynamic );
    return ( 1U << TBp::TreeStatic ) | ( 1U << TBp::TreeKinematic ) | ( 1U << TBp::TreeDynamic );
}

template < typename T, typename TPosition >
bool
CTPhysicsSceneQueries< T, TPosition >::ResolveProxyData( UInt32 proxyKey,
                                                         const SPhysicsQueryFilter& filter,
                                                         const CTPhysicsShape< T >*& outShape,
                                                         TTransform& outWorldTransform,
                                                         SPhysicsObjectId& outBodyId,
                                                         SPhysicsObjectId& outColliderId,
                                                         UInt64& outUserId,
                                                         UInt32& outMaterialId ) const
{
    typedef CTBroadphase< T, TPosition > TBp;
    typedef typename TWorld::SBodyRecord SBodyRec;
    typedef typename TWorld::TCollider TCol;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    outShape = GUCEF_NULL;
    if ( GUCEF_NULL == m_world )
        return false;

    const typename TBp::SProxyRecord* p = m_world->m_broadphase.GetProxy( proxyKey );
    if ( GUCEF_NULL == p || !p->alive || TBp::IsDisabledProxy( *p ) )
        return false;

    if ( filter.excludeBody.IsValid() && p->bodyId == filter.excludeBody )
        return false;

    const bool isSensor = TBp::IsSensorProxy( *p );
    if ( isSensor && ( 0 == ( filter.flags & PHYSICSQUERY_INCLUDE_SENSORS ) ) )
        return false;

    if ( 0 != ( filter.flags & PHYSICSQUERY_STATIC_ONLY ) && PHYSICSBODYTYPE_STATIC != p->bodyType )
        return false;
    if ( 0 != ( filter.flags & PHYSICSQUERY_DYNAMIC_ONLY ) && PHYSICSBODYTYPE_DYNAMIC != p->bodyType )
        return false;

    const UInt64 layerBit = ( p->filter.layer < 64U ) ? ( static_cast< UInt64 >( 1 ) << p->filter.layer ) : 0ULL;
    if ( 0ULL == ( filter.layerMask & layerBit ) )
        return false;

    if ( 0U != filter.group && filter.group == p->filter.group )
        return false;

    const SBodyRec* rec = m_world->ResolveBodyRecord( p->bodyId );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return false;

    const UInt64 userId = rec->body->GetUserId();
    if ( GUCEF_NULL != filter.callback && !filter.callback->ShouldAcceptCollider( p->bodyId, p->colliderId, userId, p->filter.layer, isSensor ) )
        return false;

    const TCol* col = GUCEF_NULL;
    if ( 0 == ( p->colliderId.index & 0x80000000U ) )
    {
        if ( rec->body->GetColliderCount() > 0U )
        {
            const TCol* firstCol = rec->body->GetCollider( 0U );
            if ( GUCEF_NULL != firstCol && firstCol->m_colliderId == p->colliderId )
                col = firstCol;
        }
    }
    else
    {
        const UInt32 poolIdx = p->colliderId.index & 0x7FFFFFFFU;
        if ( poolIdx < static_cast< UInt32 >( m_world->m_overflowColliders.size() )
          && m_world->m_overflowColliders[ poolIdx ].alive
          && m_world->m_overflowColliders[ poolIdx ].collider.m_colliderId == p->colliderId )
        {
            col = &m_world->m_overflowColliders[ poolIdx ].collider;
        }
    }
    if ( GUCEF_NULL == col || col->m_shape.IsNULL() )
        return false;

    const CTSolverSet< T, TPosition >& set = m_world->m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    const TPosVec bodyOrigin = set.ComputeNodeOriginPosition( slot );
    const TQuat& bodyRot = set.m_rotations[ slot ];
    const TPosVec localPosPos(
        static_cast< TPosition >( col->m_localTransform.position.x ),
        static_cast< TPosition >( col->m_localTransform.position.y ),
        static_cast< TPosition >( col->m_localTransform.position.z ) );
    const MATH::CTQuaternion< TPosition > bodyRotPos = MATH::CTQuaternion< TPosition >::FromXYZW(
        static_cast< TPosition >( bodyRot.x ), static_cast< TPosition >( bodyRot.y ),
        static_cast< TPosition >( bodyRot.z ), static_cast< TPosition >( bodyRot.w ) );
    const TPosVec worldPos = bodyOrigin + bodyRotPos.Rotate( localPosPos );
    const TQuat worldRot = ( bodyRot * col->m_localTransform.rotation ).Normalized();

    outShape = col->m_shape.GetPointerAlways();
    outWorldTransform = TTransform( worldPos, worldRot, col->m_localTransform.scale );
    outBodyId = p->bodyId;
    outColliderId = p->colliderId;
    outUserId = userId;
    outMaterialId = col->m_material.m_userMaterialId;
    return true;
}

template < typename T, typename TPosition >
void
CTPhysicsSceneQueries< T, TPosition >::SortRayHits( GUCEF::vector< TRayHit >& hits )
{
    for ( size_t i = 1; i < hits.size(); ++i )
    {
        const TRayHit key = hits[ i ];
        size_t k = i;
        while ( k > 0 )
        {
            const TRayHit& prev = hits[ k - 1 ];
            const bool less = ( key.distance < prev.distance )
                           || ( key.distance == prev.distance && key.colliderId.index < prev.colliderId.index )
                           || ( key.distance == prev.distance && key.colliderId.index == prev.colliderId.index && key.subShapeIndex < prev.subShapeIndex );
            if ( !less )
                break;
            hits[ k ] = prev;
            --k;
        }
        hits[ k ] = key;
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSceneQueries< T, TPosition >::SortOverlapHits( GUCEF::vector< SPhysicsOverlapHit >& hits )
{
    for ( size_t i = 1; i < hits.size(); ++i )
    {
        const SPhysicsOverlapHit key = hits[ i ];
        size_t k = i;
        while ( k > 0 && key.colliderId.index < hits[ k - 1 ].colliderId.index )
        {
            hits[ k ] = hits[ k - 1 ];
            --k;
        }
        hits[ k ] = key;
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSceneQueries< T, TPosition >::SortCollideHits( GUCEF::vector< TCollideShapeHit >& hits )
{
    for ( size_t i = 1; i < hits.size(); ++i )
    {
        const TCollideShapeHit key = hits[ i ];
        size_t k = i;
        while ( k > 0 )
        {
            const TCollideShapeHit& prev = hits[ k - 1 ];
            const bool less = ( key.penetrationDepth > prev.penetrationDepth )
                           || ( key.penetrationDepth == prev.penetrationDepth && key.colliderId.index < prev.colliderId.index );
            if ( !less )
                break;
            hits[ k ] = prev;
            --k;
        }
        hits[ k ] = key;
    }
}

template < typename T, typename TPosition >
typename CTPhysicsSceneQueries< T, TPosition >::TAabbPos
CTPhysicsSceneQueries< T, TPosition >::ComputeWorldBoundsForShape( const CTPhysicsShape< T >& shape, const TTransform& pose )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    const GEOMETRY::CTAxisAlignedBox3D< T >& localBounds = shape.GetLocalBounds();
    if ( localBounds.IsEmpty() )
        return TAabbPos( MATH::CTPoint3D< TPosition >( pose.position.x, pose.position.y, pose.position.z ),
                         MATH::CTPoint3D< TPosition >( pose.position.x, pose.position.y, pose.position.z ) );

    const T half = TTraits::Half();
    const MATH::CTPoint3D< T > cLocal(
        ( localBounds.min.x + localBounds.max.x ) * half,
        ( localBounds.min.y + localBounds.max.y ) * half,
        ( localBounds.min.z + localBounds.max.z ) * half );
    const TVector3 eLocal(
        ( localBounds.max.x - localBounds.min.x ) * half * TTraits::Abs( pose.scale.x ),
        ( localBounds.max.y - localBounds.min.y ) * half * TTraits::Abs( pose.scale.y ),
        ( localBounds.max.z - localBounds.min.z ) * half * TTraits::Abs( pose.scale.z ) );
    const TVector3 cScaled( cLocal.x * pose.scale.x, cLocal.y * pose.scale.y, cLocal.z * pose.scale.z );
    const TVector3 cRot = pose.rotation.Rotate( cScaled );
    const TPosVec wc = pose.position + TPosVec(
        static_cast< TPosition >( cRot.x ),
        static_cast< TPosition >( cRot.y ),
        static_cast< TPosition >( cRot.z ) );
    const MATH::CTMatrix3D< T > rm = MATH::CTMatrix3D< T >::FromQuaternion( pose.rotation );
    const TPosVec we(
        static_cast< TPosition >( TTraits::Abs( rm( 0, 0 ) ) * eLocal.x + TTraits::Abs( rm( 0, 1 ) ) * eLocal.y + TTraits::Abs( rm( 0, 2 ) ) * eLocal.z ),
        static_cast< TPosition >( TTraits::Abs( rm( 1, 0 ) ) * eLocal.x + TTraits::Abs( rm( 1, 1 ) ) * eLocal.y + TTraits::Abs( rm( 1, 2 ) ) * eLocal.z ),
        static_cast< TPosition >( TTraits::Abs( rm( 2, 0 ) ) * eLocal.x + TTraits::Abs( rm( 2, 1 ) ) * eLocal.y + TTraits::Abs( rm( 2, 2 ) ) * eLocal.z ) );
    return TAabbPos(
        MATH::CTPoint3D< TPosition >( wc.x - we.x, wc.y - we.y, wc.z - we.z ),
        MATH::CTPoint3D< TPosition >( wc.x + we.x, wc.y + we.y, wc.z + we.z ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      QUERY OPERATIONS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsSceneQueries< T, TPosition >::RayCast( const TRay& ray,
                                                const T& maxDistance,
                                                const SPhysicsQueryFilter& filter,
                                                TRayHit& hit ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    hit = TRayHit();
    if ( GUCEF_NULL == m_world || maxDistance < TTraits::Zero() )
        return false;

    const TPosition maxDPos = static_cast< TPosition >( maxDistance );
    const TPosVec dirPos = ray.direction.AsVector();
    const TPosVec endPos( ray.origin.x + dirPos.x * maxDPos, ray.origin.y + dirPos.y * maxDPos, ray.origin.z + dirPos.z * maxDPos );
    const TAabbPos rayBounds(
        TPosPoint3(
            ( ray.origin.x < endPos.x ) ? ray.origin.x : endPos.x,
            ( ray.origin.y < endPos.y ) ? ray.origin.y : endPos.y,
            ( ray.origin.z < endPos.z ) ? ray.origin.z : endPos.z ),
        TPosPoint3(
            ( ray.origin.x > endPos.x ) ? ray.origin.x : endPos.x,
            ( ray.origin.y > endPos.y ) ? ray.origin.y : endPos.y,
            ( ray.origin.z > endPos.z ) ? ray.origin.z : endPos.z ) );

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( rayBounds, ComputeTreeMask( filter ), proxies );

    const bool hitBack = ( 0 != ( filter.flags & PHYSICSQUERY_BACKFACES ) );
    const bool ignoreInside = ( 0 != ( filter.flags & PHYSICSQUERY_IGNORE_STARTED_INSIDE ) );
    const TVector3 worldUnitDir = TVector3( static_cast< T >( dirPos.x ), static_cast< T >( dirPos.y ), static_cast< T >( dirPos.z ) ).Normalized();

    bool anyHit = false;
    T bestDist = maxDistance;
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* shape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, shape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec relOrigPos( ray.origin.x - worldXf.position.x, ray.origin.y - worldXf.position.y, ray.origin.z - worldXf.position.z );
        const TQuat invRot = worldXf.rotation.Inverse();
        const T scale = ( TTraits::Abs( worldXf.scale.x ) > TTraits::Zero() ) ? TTraits::Abs( worldXf.scale.x ) : TTraits::One();
        const T invScale = TTraits::One() / scale;
        const TVector3 localOrigVec = invRot.Rotate( TVector3( static_cast< T >( relOrigPos.x ), static_cast< T >( relOrigPos.y ), static_cast< T >( relOrigPos.z ) ) ) * invScale;
        const MATH::CTPoint3D< T > localOrig( localOrigVec.x, localOrigVec.y, localOrigVec.z );
        const TVector3 localDir = invRot.Rotate( worldUnitDir ).Normalized();

        T localDist = TTraits::Zero();
        MATH::CTPoint3D< T > localPt;
        TVector3 localNorm;
        UInt32 subIdx = 0U;
        bool startedInside = false;
        if ( CTCollisionDispatchTable< T >::RayCastShape( *shape, localOrig, localDir, bestDist * invScale, hitBack, ignoreInside, localDist, localPt, localNorm, subIdx, startedInside ) )
        {
            const T worldDist = localDist * scale;
            const bool better = ( !anyHit )
                             || ( worldDist < bestDist )
                             || ( worldDist == bestDist && ( colId.index < hit.colliderId.index || ( colId.index == hit.colliderId.index && subIdx < hit.subShapeIndex ) ) );
            if ( better )
            {
                anyHit = true;
                bestDist = worldDist;
                const TVector3 worldPtRel = worldXf.rotation.Rotate( TVector3( localPt.x * scale, localPt.y * scale, localPt.z * scale ) );
                hit.bodyId = bodyId;
                hit.colliderId = colId;
                hit.userId = userId;
                hit.distance = worldDist;
                hit.point = TPosPoint3(
                    worldXf.position.x + static_cast< TPosition >( worldPtRel.x ),
                    worldXf.position.y + static_cast< TPosition >( worldPtRel.y ),
                    worldXf.position.z + static_cast< TPosition >( worldPtRel.z ) );
                hit.normal = worldXf.rotation.Rotate( localNorm ).Normalized();
                hit.subShapeIndex = subIdx;
                hit.materialId = matId;
                hit.startedInside = startedInside;
            }
        }
    }
    return anyHit;
}

template < typename T, typename TPosition >
bool
CTPhysicsSceneQueries< T, TPosition >::RayCastAny( const TRay& ray,
                                                   const T& maxDistance,
                                                   const SPhysicsQueryFilter& filter ) const
{
    TRayHit dummy;
    return RayCast( ray, maxDistance, filter, dummy );
}

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneQueries< T, TPosition >::RayCastAll( const TRay& ray,
                                                   const T& maxDistance,
                                                   const SPhysicsQueryFilter& filter,
                                                   GUCEF::vector< TRayHit >& hits ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    hits.clear();
    if ( GUCEF_NULL == m_world || maxDistance < TTraits::Zero() )
        return 0U;

    const TPosition maxDPos = static_cast< TPosition >( maxDistance );
    const TPosVec dirPos = ray.direction.AsVector();
    const TPosVec endPos( ray.origin.x + dirPos.x * maxDPos, ray.origin.y + dirPos.y * maxDPos, ray.origin.z + dirPos.z * maxDPos );
    const TAabbPos rayBounds(
        TPosPoint3(
            ( ray.origin.x < endPos.x ) ? ray.origin.x : endPos.x,
            ( ray.origin.y < endPos.y ) ? ray.origin.y : endPos.y,
            ( ray.origin.z < endPos.z ) ? ray.origin.z : endPos.z ),
        TPosPoint3(
            ( ray.origin.x > endPos.x ) ? ray.origin.x : endPos.x,
            ( ray.origin.y > endPos.y ) ? ray.origin.y : endPos.y,
            ( ray.origin.z > endPos.z ) ? ray.origin.z : endPos.z ) );

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( rayBounds, ComputeTreeMask( filter ), proxies );

    const bool hitBack = ( 0 != ( filter.flags & PHYSICSQUERY_BACKFACES ) );
    const bool ignoreInside = ( 0 != ( filter.flags & PHYSICSQUERY_IGNORE_STARTED_INSIDE ) );
    const TVector3 worldUnitDir = TVector3( static_cast< T >( dirPos.x ), static_cast< T >( dirPos.y ), static_cast< T >( dirPos.z ) ).Normalized();

    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* shape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, shape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec relOrigPos( ray.origin.x - worldXf.position.x, ray.origin.y - worldXf.position.y, ray.origin.z - worldXf.position.z );
        const TQuat invRot = worldXf.rotation.Inverse();
        const T scale = ( TTraits::Abs( worldXf.scale.x ) > TTraits::Zero() ) ? TTraits::Abs( worldXf.scale.x ) : TTraits::One();
        const T invScale = TTraits::One() / scale;
        const TVector3 localOrigVec = invRot.Rotate( TVector3( static_cast< T >( relOrigPos.x ), static_cast< T >( relOrigPos.y ), static_cast< T >( relOrigPos.z ) ) ) * invScale;
        const MATH::CTPoint3D< T > localOrig( localOrigVec.x, localOrigVec.y, localOrigVec.z );
        const TVector3 localDir = invRot.Rotate( worldUnitDir ).Normalized();

        T localDist = TTraits::Zero();
        MATH::CTPoint3D< T > localPt;
        TVector3 localNorm;
        UInt32 subIdx = 0U;
        bool startedInside = false;
        if ( CTCollisionDispatchTable< T >::RayCastShape( *shape, localOrig, localDir, maxDistance * invScale, hitBack, ignoreInside, localDist, localPt, localNorm, subIdx, startedInside ) )
        {
            TRayHit h;
            const TVector3 worldPtRel = worldXf.rotation.Rotate( TVector3( localPt.x * scale, localPt.y * scale, localPt.z * scale ) );
            h.bodyId = bodyId;
            h.colliderId = colId;
            h.userId = userId;
            h.distance = localDist * scale;
            h.point = TPosPoint3(
                worldXf.position.x + static_cast< TPosition >( worldPtRel.x ),
                worldXf.position.y + static_cast< TPosition >( worldPtRel.y ),
                worldXf.position.z + static_cast< TPosition >( worldPtRel.z ) );
            h.normal = worldXf.rotation.Rotate( localNorm ).Normalized();
            h.subShapeIndex = subIdx;
            h.materialId = matId;
            h.startedInside = startedInside;
            hits.push_back( h );
        }
    }

    SortRayHits( hits );
    return static_cast< UInt32 >( hits.size() );
}

template < typename T, typename TPosition >
bool
CTPhysicsSceneQueries< T, TPosition >::ShapeCast( const CTPhysicsShape< T >& shape,
                                                  const TTransform& start,
                                                  const TVector3& translation,
                                                  const SPhysicsQueryFilter& filter,
                                                  TShapeCastHit& hit ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef GEOMETRY::CTMotion3D< T > TMotion;

    hit = TShapeCastHit();
    if ( GUCEF_NULL == m_world )
        return false;

    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    const T transLen = translation.GetLength();
    const TPosition transPosX = static_cast< TPosition >( translation.x );
    const TPosition transPosY = static_cast< TPosition >( translation.y );
    const TPosition transPosZ = static_cast< TPosition >( translation.z );
    const TTransform endPose( start.position + TPosVec( transPosX, transPosY, transPosZ ), start.rotation, start.scale );
    const TAabbPos a0 = ComputeWorldBoundsForShape( shape, start );
    const TAabbPos a1 = ComputeWorldBoundsForShape( shape, endPose );
    const TAabbPos swept(
        TPosPoint3(
            ( a0.min.x < a1.min.x ) ? a0.min.x : a1.min.x,
            ( a0.min.y < a1.min.y ) ? a0.min.y : a1.min.y,
            ( a0.min.z < a1.min.z ) ? a0.min.z : a1.min.z ),
        TPosPoint3(
            ( a0.max.x > a1.max.x ) ? a0.max.x : a1.max.x,
            ( a0.max.y > a1.max.y ) ? a0.max.y : a1.max.y,
            ( a0.max.z > a1.max.z ) ? a0.max.z : a1.max.z ) );

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( swept, ComputeTreeMask( filter ), proxies );

    const bool ignoreInside = ( 0 != ( filter.flags & PHYSICSQUERY_IGNORE_STARTED_INSIDE ) );
    const T scaleA = ( TTraits::Abs( start.scale.x ) > zero ) ? TTraits::Abs( start.scale.x ) : one;
    const TMotion motA = TMotion::FromPlacements(
        MATH::CTPoint3D< T >(), start.rotation,
        MATH::CTPoint3D< T >( translation.x, translation.y, translation.z ), start.rotation );

    bool anyHit = false;
    T bestFrac = one;
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* targetShape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, targetShape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec dB = worldXf.position - start.position;
        const T scaleB = ( TTraits::Abs( worldXf.scale.x ) > zero ) ? TTraits::Abs( worldXf.scale.x ) : one;
        const TMotion motB = TMotion::AtRest(
            MATH::CTPoint3D< T >( static_cast< T >( dB.x ), static_cast< T >( dB.y ), static_cast< T >( dB.z ) ),
            worldXf.rotation );

        GEOMETRY::TTimeOfImpactState st = GEOMETRY::TOISTATE_SEPARATED;
        T toi = one;
        TVector3 outNormA;
        MATH::CTPoint3D< T > ptOnBLocal;
        if ( !CTCollisionDispatchTable< T >::ComputeTimeOfImpact( shape, motA, scaleA, *targetShape, motB, scaleB, zero, st, toi, outNormA, ptOnBLocal ) )
            continue;

        const bool startedInside = ( GEOMETRY::TOISTATE_OVERLAPPING == st );
        if ( startedInside && ignoreInside )
            continue;

        const bool better = ( !anyHit )
                         || ( toi < bestFrac )
                         || ( toi == bestFrac && colId.index < hit.colliderId.index );
        if ( better )
        {
            anyHit = true;
            bestFrac = toi;
            hit.bodyId = bodyId;
            hit.colliderId = colId;
            hit.userId = userId;
            hit.fraction = toi;
            hit.distance = toi * transLen;
            hit.point = TPosPoint3(
                start.position.x + static_cast< TPosition >( ptOnBLocal.x ),
                start.position.y + static_cast< TPosition >( ptOnBLocal.y ),
                start.position.z + static_cast< TPosition >( ptOnBLocal.z ) );
            hit.normal = outNormA;
            hit.subShapeIndex = 0U;
            hit.materialId = matId;
            hit.startedInside = startedInside;
        }
    }
    return anyHit;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneQueries< T, TPosition >::Overlap( const CTPhysicsShape< T >& shape,
                                                const TTransform& pose,
                                                const SPhysicsQueryFilter& filter,
                                                GUCEF::vector< SPhysicsOverlapHit >& hits ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    hits.clear();
    if ( GUCEF_NULL == m_world )
        return 0U;

    const TAabbPos bounds = ComputeWorldBoundsForShape( shape, pose );
    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( bounds, ComputeTreeMask( filter ), proxies );
    if ( proxies.empty() )
        return 0U;

    // GUCEF_ALLOC_JUSTIFIED: temporary per-call EPA workspace avoids large stack frame and keeps concurrent queries race-free
    GEOMETRY::CTEpa< T >* epa = GUCEF_NEW GEOMETRY::CTEpa< T >();
    const TQuat invRotA = pose.rotation.Inverse();
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* targetShape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, targetShape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec deltaPos = worldXf.position - pose.position;
        const TVector3 relPos = invRotA.Rotate( TVector3( static_cast< T >( deltaPos.x ), static_cast< T >( deltaPos.y ), static_cast< T >( deltaPos.z ) ) );
        const TQuat relRot = ( invRotA * worldXf.rotation ).Normalized();
        const MATH::CTTransform3D< T > bInA( relPos, relRot, worldXf.scale );

        GEOMETRY::CTContactManifold< T > m;
        if ( CTCollisionDispatchTable< T >::Collide( shape, *targetShape, bInA, TTraits::Zero(), GUCEF_NULL, *epa, true, m, 0U ) )
        {
            SPhysicsOverlapHit oh;
            oh.bodyId = bodyId;
            oh.colliderId = colId;
            oh.userId = userId;
            oh.subShapeIndex = 0U;
            hits.push_back( oh );
        }
    }
    // GUCEF_ALLOC_JUSTIFIED: freeing temporary per-call EPA workspace
    GUCEF_DELETE epa;

    SortOverlapHits( hits );
    return static_cast< UInt32 >( hits.size() );
}

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneQueries< T, TPosition >::OverlapBounds( const TAabbPos& bounds,
                                                      const SPhysicsQueryFilter& filter,
                                                      GUCEF::vector< SPhysicsOverlapHit >& hits ) const
{
    hits.clear();
    if ( GUCEF_NULL == m_world )
        return 0U;

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( bounds, ComputeTreeMask( filter ), proxies );
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* shape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, shape, worldXf, bodyId, colId, userId, matId ) )
            continue;
        SPhysicsOverlapHit oh;
        oh.bodyId = bodyId;
        oh.colliderId = colId;
        oh.userId = userId;
        oh.subShapeIndex = 0U;
        hits.push_back( oh );
    }

    SortOverlapHits( hits );
    return static_cast< UInt32 >( hits.size() );
}

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneQueries< T, TPosition >::CollideShape( const CTPhysicsShape< T >& shape,
                                                     const TTransform& pose,
                                                     const T& maxSeparation,
                                                     const SPhysicsQueryFilter& filter,
                                                     GUCEF::vector< TCollideShapeHit >& hits ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    hits.clear();
    if ( GUCEF_NULL == m_world )
        return 0U;

    const T sep = ( maxSeparation > TTraits::Zero() ) ? maxSeparation : TTraits::Zero();
    const TPosition sepPos = static_cast< TPosition >( sep );
    TAabbPos bounds = ComputeWorldBoundsForShape( shape, pose );
    bounds = TAabbPos(
        TPosPoint3( bounds.min.x - sepPos, bounds.min.y - sepPos, bounds.min.z - sepPos ),
        TPosPoint3( bounds.max.x + sepPos, bounds.max.y + sepPos, bounds.max.z + sepPos ) );

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( bounds, ComputeTreeMask( filter ), proxies );
    if ( proxies.empty() )
        return 0U;

    // GUCEF_ALLOC_JUSTIFIED: temporary per-call EPA workspace avoids large stack frame and keeps concurrent queries race-free
    GEOMETRY::CTEpa< T >* epa = GUCEF_NEW GEOMETRY::CTEpa< T >();
    const TQuat invRotA = pose.rotation.Inverse();
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* targetShape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, targetShape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec deltaPos = worldXf.position - pose.position;
        const TVector3 relPos = invRotA.Rotate( TVector3( static_cast< T >( deltaPos.x ), static_cast< T >( deltaPos.y ), static_cast< T >( deltaPos.z ) ) );
        const TQuat relRot = ( invRotA * worldXf.rotation ).Normalized();
        const MATH::CTTransform3D< T > bInA( relPos, relRot, worldXf.scale );

        GEOMETRY::CTContactManifold< T > m;
        if ( CTCollisionDispatchTable< T >::Collide( shape, *targetShape, bInA, sep, GUCEF_NULL, *epa, false, m, 0U ) && m.pointCount > 0U )
        {
            UInt32 bestPt = 0U;
            for ( UInt32 p = 1U; p < m.pointCount; ++p )
            {
                if ( m.points[ p ].depth > m.points[ bestPt ].depth )
                    bestPt = p;
            }
            const GEOMETRY::SContactPoint< T >& cp = m.points[ bestPt ];
            if ( -cp.depth > sep )
                continue;

            const TVector3 wA = pose.rotation.Rotate( TVector3( cp.pointOnA.x, cp.pointOnA.y, cp.pointOnA.z ) );
            const TVector3 wB = pose.rotation.Rotate( TVector3( cp.pointOnB.x, cp.pointOnB.y, cp.pointOnB.z ) );
            TCollideShapeHit ch;
            ch.bodyId = bodyId;
            ch.colliderId = colId;
            ch.userId = userId;
            ch.pointOnQuery = TPosPoint3( pose.position.x + static_cast< TPosition >( wA.x ), pose.position.y + static_cast< TPosition >( wA.y ), pose.position.z + static_cast< TPosition >( wA.z ) );
            ch.pointOnTarget = TPosPoint3( pose.position.x + static_cast< TPosition >( wB.x ), pose.position.y + static_cast< TPosition >( wB.y ), pose.position.z + static_cast< TPosition >( wB.z ) );
            /* Dispatch manifold normal points A (query) -> B (target); invert so it points target -> query */
            ch.normal = -( pose.rotation.Rotate( m.normal ).Normalized() );
            ch.penetrationDepth = cp.depth;
            ch.subShapeIndex = 0U;
            ch.materialId = matId;
            hits.push_back( ch );
        }
    }
    // GUCEF_ALLOC_JUSTIFIED: freeing temporary per-call EPA workspace
    GUCEF_DELETE epa;

    SortCollideHits( hits );
    return static_cast< UInt32 >( hits.size() );
}

template < typename T, typename TPosition >
bool
CTPhysicsSceneQueries< T, TPosition >::ClosestPoint( const TPosPoint3& point,
                                                     const T& maxDistance,
                                                     const SPhysicsQueryFilter& filter,
                                                     TRayHit& hit ) const
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< TPosition > TPosVec;
    typedef MATH::CTQuaternion< T > TQuat;

    hit = TRayHit();
    if ( GUCEF_NULL == m_world || maxDistance < TTraits::Zero() )
        return false;

    const TPosition r = static_cast< TPosition >( maxDistance );
    const TAabbPos queryBox(
        TPosPoint3( point.x - r, point.y - r, point.z - r ),
        TPosPoint3( point.x + r, point.y + r, point.z + r ) );

    GUCEF::vector< UInt32 > proxies;
    m_world->m_broadphase.QueryAabb( queryBox, ComputeTreeMask( filter ), proxies );

    bool any = false;
    T bestDist = maxDistance;
    for ( size_t i = 0; i < proxies.size(); ++i )
    {
        const CTPhysicsShape< T >* shape = GUCEF_NULL;
        TTransform worldXf;
        SPhysicsObjectId bodyId, colId;
        UInt64 userId = 0ULL;
        UInt32 matId = 0U;
        if ( !ResolveProxyData( proxies[ i ], filter, shape, worldXf, bodyId, colId, userId, matId ) )
            continue;

        const TPosVec relPos( point.x - worldXf.position.x, point.y - worldXf.position.y, point.z - worldXf.position.z );
        const TQuat invRot = worldXf.rotation.Inverse();
        const T scale = ( TTraits::Abs( worldXf.scale.x ) > TTraits::Zero() ) ? TTraits::Abs( worldXf.scale.x ) : TTraits::One();
        const T invScale = TTraits::One() / scale;
        const TVector3 lpVec = invRot.Rotate( TVector3( static_cast< T >( relPos.x ), static_cast< T >( relPos.y ), static_cast< T >( relPos.z ) ) ) * invScale;
        const MATH::CTPoint3D< T > lp( lpVec.x, lpVec.y, lpVec.z );

        MATH::CTPoint3D< T > cpLocal;
        TVector3 normLocal;
        T distLocal = TTraits::Zero();
        UInt32 subIdx = 0U;
        if ( CTCollisionDispatchTable< T >::ClosestPointOnShape( *shape, lp, cpLocal, normLocal, distLocal, subIdx ) )
        {
            const T worldDist = distLocal * scale;
            if ( worldDist <= bestDist )
            {
                const bool better = ( !any ) || ( worldDist < bestDist ) || ( worldDist == bestDist && colId.index < hit.colliderId.index );
                if ( better )
                {
                    any = true;
                    bestDist = worldDist;
                    const TVector3 wCp = worldXf.rotation.Rotate( TVector3( cpLocal.x * scale, cpLocal.y * scale, cpLocal.z * scale ) );
                    hit.bodyId = bodyId;
                    hit.colliderId = colId;
                    hit.userId = userId;
                    hit.distance = worldDist;
                    hit.point = TPosPoint3(
                        worldXf.position.x + static_cast< TPosition >( wCp.x ),
                        worldXf.position.y + static_cast< TPosition >( wCp.y ),
                        worldXf.position.z + static_cast< TPosition >( wCp.z ) );
                    hit.normal = worldXf.rotation.Rotate( normLocal ).Normalized();
                    hit.subShapeIndex = subIdx;
                    hit.materialId = matId;
                    hit.startedInside = ( worldDist == TTraits::Zero() );
                }
            }
        }
    }
    return any;
}

template < typename T, typename TPosition >
void
CTPhysicsSceneQueries< T, TPosition >::RayCastBatch( const TRay* rays,
                                                     UInt32 count,
                                                     const T& maxDistance,
                                                     const SPhysicsQueryFilter& filter,
                                                     TRayHit* hits,
                                                     bool* hitFlags ) const
{
    if ( GUCEF_NULL == m_world || GUCEF_NULL == rays || 0U == count )
        return;

    CIPhysicsParallelExecutor* exec = m_world->GetExecutor();
    const bool useParallel = ( GUCEF_NULL != exec ) && ( exec->GetMaxParticipantCount() > 1U ) && ( count >= 32U );
    if ( useParallel )
    {
        const UInt32 blockSize = 16U;
        const UInt32 chunkCount = ( count + blockSize - 1U ) / blockSize;
        CRayBatchChunkBody body( *this, rays, count, maxDistance, filter, hits, hitFlags, blockSize );
        exec->Run( body, chunkCount );
    }
    else
    {
        for ( UInt32 i = 0; i < count; ++i )
        {
            TRayHit h;
            const bool ok = RayCast( rays[ i ], maxDistance, filter, h );
            if ( GUCEF_NULL != hitFlags )
                hitFlags[ i ] = ok;
            if ( GUCEF_NULL != hits )
                hits[ i ] = h;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
