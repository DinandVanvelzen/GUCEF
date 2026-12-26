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

#ifndef GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H
#include "gucefPHYSICS_CollisionDispatchTable.h"
#define GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H
#endif /* GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H ? */

#include "gucefPHYSICS_CTBroadphase.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INNER HELPERS                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::CAabbQueryVisitor::CAabbQueryVisitor( const CTBroadphase& bp,
                                                                    const TTree* activeTree,
                                                                    GUCEF::vector< UInt32 >& outProxyKeys )
    : m_bp( bp )
    , m_activeTree( activeTree )
    , m_outProxyKeys( outProxyKeys )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::CAabbQueryVisitor::Visit( Int32 treeProxyId )
{
    if ( GUCEF_NULL == m_activeTree )
        return true;
    const UInt32 proxyKey = m_activeTree->GetUserData( treeProxyId );
    if ( proxyKey < static_cast< UInt32 >( m_bp.m_proxies.size() ) && m_bp.m_proxies[ proxyKey ].alive )
        m_outProxyKeys.push_back( proxyKey );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::CPairQueryVisitor::CPairQueryVisitor( const CTBroadphase& bp,
                                                                    UInt32 sourceProxyKey,
                                                                    const CPhysicsLayerMatrix& layerMatrix,
                                                                    const IBroadphaseExclusionFilter* exclusionFilter,
                                                                    GUCEF::vector< SBroadphasePair >& outPairs )
    : m_bp( bp )
    , m_sourceProxyKey( sourceProxyKey )
    , m_activeTree( GUCEF_NULL )
    , m_layerMatrix( layerMatrix )
    , m_exclusionFilter( exclusionFilter )
    , m_outPairs( outPairs )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::CPairQueryVisitor::Visit( Int32 treeProxyId )
{
    if ( GUCEF_NULL == m_activeTree )
        return true;
    const UInt32 otherKey = m_activeTree->GetUserData( treeProxyId );
    if ( otherKey == m_sourceProxyKey )
        return true;
    if ( !m_bp.PassesPairFilter( m_sourceProxyKey, otherKey, m_layerMatrix, m_exclusionFilter ) )
        return true;

    SBroadphasePair pair;
    if ( m_sourceProxyKey < otherKey )
    {
        pair.proxyKeyA = m_sourceProxyKey;
        pair.proxyKeyB = otherKey;
    }
    else
    {
        pair.proxyKeyA = otherKey;
        pair.proxyKeyB = m_sourceProxyKey;
    }
    m_outPairs.push_back( pair );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::CQueryChunkBody::CQueryChunkBody( const CTBroadphase& bp,
                                                                const CPhysicsLayerMatrix& layerMatrix,
                                                                const IBroadphaseExclusionFilter* exclusionFilter,
                                                                UInt32 blockSize,
                                                                GUCEF::vector< GUCEF::vector< SBroadphasePair > >& participantPairs )
    : m_bp( bp )
    , m_layerMatrix( layerMatrix )
    , m_exclusionFilter( exclusionFilter )
    , m_blockSize( blockSize )
    , m_participantPairs( participantPairs )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::CQueryChunkBody::~CQueryChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::CQueryChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    const UInt32 total = static_cast< UInt32 >( m_bp.m_movedProxies.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total )
        end = total;
    if ( begin >= end )
        return;

    GUCEF::vector< SBroadphasePair >& dst = m_participantPairs[ participantIndex ];
    for ( UInt32 i = begin; i < end; ++i )
        m_bp.QuerySingleProxy( m_bp.m_movedProxies[ i ], m_layerMatrix, m_exclusionFilter, dst );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::CTBroadphase( void )
    : m_proxies()
    , m_freeProxies()
    , m_movedProxies()
    , m_participantPairs()
    , m_liveProxyCount( 0 )
    , m_staticStaticExaminedCount( 0 )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTBroadphase< T, TPosition >::~CTBroadphase()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::Configure( const TPosition& margin, const TPosition& displacementMultiplier )
{
    for ( UInt32 i = 0; i < 3U; ++i )
    {
        m_trees[ i ].SetMargin( margin );
        m_trees[ i ].SetDisplacementMultiplier( displacementMultiplier );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::Clear( void )
{
    for ( UInt32 i = 0; i < 3U; ++i )
        m_trees[ i ].Clear();
    m_proxies.clear();
    m_freeProxies.clear();
    m_movedProxies.clear();
    m_liveProxyCount = 0;
    m_staticStaticExaminedCount = 0;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::Reserve( UInt32 proxyCapacity )
{
    m_proxies.reserve( proxyCapacity );
    m_freeProxies.reserve( proxyCapacity );
    m_movedProxies.reserve( proxyCapacity );
    for ( UInt32 i = 0; i < 3U; ++i )
        m_trees[ i ].Reserve( proxyCapacity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::IsSensorProxy( const SProxyRecord& rec )
{
    return 0 != ( rec.colliderFlags & PHYSICSCOLLIDER_SENSOR )
        || 0 != ( rec.filter.flags & PHYSICSCOLLIDER_SENSOR );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::IsDisabledProxy( const SProxyRecord& rec )
{
    return rec.bodyDisabled
        || 0 != ( rec.colliderFlags & PHYSICSCOLLIDER_DISABLED )
        || 0 != ( rec.filter.flags & PHYSICSCOLLIDER_DISABLED );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBroadphase< T, TPosition >::TreeIndexForBodyType( TPhysicsBodyType bodyType )
{
    switch ( bodyType )
    {
        case PHYSICSBODYTYPE_STATIC:    return TreeStatic;
        case PHYSICSBODYTYPE_KINEMATIC: return TreeKinematic;
        default:                        return TreeDynamic;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTBroadphase< T, TPosition >::CreateProxy( TPhysicsBodyType bodyType,
                                           TPhysicsShapeType shapeType,
                                           UInt32 bodyIndex,
                                           const SPhysicsObjectId& bodyId,
                                           const SPhysicsObjectId& colliderId,
                                           const TAabb& tightBounds,
                                           const SPhysicsCollisionFilter& filter,
                                           UInt32 colliderFlags,
                                           bool bodyDisabled )
{GUCEF_TRACE;

    UInt32 key = 0;
    if ( !m_freeProxies.empty() )
    {
        key = m_freeProxies.back();
        m_freeProxies.pop_back();
    }
    else
    {
        key = static_cast< UInt32 >( m_proxies.size() );
        m_proxies.push_back( SProxyRecord() );
    }

    const UInt32 treeIdx = TreeIndexForBodyType( bodyType );
    SProxyRecord& rec = m_proxies[ key ];
    rec.treeIndex = treeIdx;
    rec.treeProxyId = m_trees[ treeIdx ].CreateProxy( tightBounds, key );
    rec.bodyIndex = bodyIndex;
    rec.bodyId = bodyId;
    rec.colliderId = colliderId;
    rec.bodyType = bodyType;
    rec.shapeType = shapeType;
    rec.filter = filter;
    rec.colliderFlags = colliderFlags;
    rec.bodyDisabled = bodyDisabled;
    rec.alive = true;
    rec.queuedMove = true;

    m_movedProxies.push_back( key );
    ++m_liveProxyCount;
    return key;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::DestroyProxy( UInt32 proxyKey )
{GUCEF_TRACE;

    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return;
    SProxyRecord& rec = m_proxies[ proxyKey ];
    if ( !rec.alive )
        return;

    m_trees[ rec.treeIndex ].DestroyProxy( rec.treeProxyId );
    rec.treeProxyId = TTree::NullProxy;
    rec.alive = false;
    rec.queuedMove = false;
    m_freeProxies.push_back( proxyKey );
    if ( m_liveProxyCount > 0 )
        --m_liveProxyCount;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::MoveProxy( UInt32 proxyKey, const TAabb& tightBounds, const TVector& displacement )
{
    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return false;
    SProxyRecord& rec = m_proxies[ proxyKey ];
    if ( !rec.alive )
        return false;

    const bool reinserted = m_trees[ rec.treeIndex ].MoveProxy( rec.treeProxyId, tightBounds, displacement );
    if ( reinserted && !rec.queuedMove )
    {
        rec.queuedMove = true;
        m_movedProxies.push_back( proxyKey );
    }
    return reinserted;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::QueueProxyQuery( UInt32 proxyKey )
{
    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return;
    SProxyRecord& rec = m_proxies[ proxyKey ];
    if ( !rec.alive || rec.queuedMove )
        return;
    rec.queuedMove = true;
    m_movedProxies.push_back( proxyKey );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::UpdateProxyFilter( UInt32 proxyKey,
                                                 const SPhysicsCollisionFilter& filter,
                                                 UInt32 colliderFlags,
                                                 bool bodyDisabled )
{
    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return;
    SProxyRecord& rec = m_proxies[ proxyKey ];
    if ( !rec.alive )
        return;
    rec.filter = filter;
    rec.colliderFlags = colliderFlags;
    rec.bodyDisabled = bodyDisabled;
    QueueProxyQuery( proxyKey );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::PassesPairFilter( UInt32 proxyKeyA,
                                                UInt32 proxyKeyB,
                                                const CPhysicsLayerMatrix& layerMatrix,
                                                const IBroadphaseExclusionFilter* exclusionFilter ) const
{
    if ( proxyKeyA >= static_cast< UInt32 >( m_proxies.size() )
      || proxyKeyB >= static_cast< UInt32 >( m_proxies.size() ) )
        return false;

    const SProxyRecord& a = m_proxies[ proxyKeyA ];
    const SProxyRecord& b = m_proxies[ proxyKeyB ];
    if ( !a.alive || !b.alive )
        return false;

    /* 1. Same body */
    if ( a.bodyIndex == b.bodyIndex )
        return false;

    /* 2. Disabled collider or body */
    if ( IsDisabledProxy( a ) || IsDisabledProxy( b ) )
        return false;

    /* 3. Both non-dynamic (no response unless sensor detects static) */
    const bool aDyn = ( PHYSICSBODYTYPE_DYNAMIC == a.bodyType );
    const bool bDyn = ( PHYSICSBODYTYPE_DYNAMIC == b.bodyType );
    if ( !aDyn && !bDyn )
    {
        if ( TreeStatic == a.treeIndex && TreeStatic == b.treeIndex )
            return false;
        const bool aSensStatic = IsSensorProxy( a ) && ( 0 != ( ( a.colliderFlags | a.filter.flags ) & PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC ) );
        const bool bSensStatic = IsSensorProxy( b ) && ( 0 != ( ( b.colliderFlags | b.filter.flags ) & PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC ) );
        if ( !aSensStatic && !bSensStatic )
            return false;
    }

    /* 4. Supported shape pair */
    if ( !CTCollisionDispatchTable< T >::CanCollideShapeTypes( a.shapeType, b.shapeType ) )
        return false;

    /* 5. Layer matrix */
    if ( !layerMatrix.Collides( a.filter.layer, b.filter.layer ) )
        return false;

    /* 6. Non-zero equal group never collides */
    if ( 0 != a.filter.group && a.filter.group == b.filter.group )
        return false;

    /* 7. Joint-excluded body pair */
    if ( GUCEF_NULL != exclusionFilter && exclusionFilter->IsBodyPairExcluded( a.bodyIndex, b.bodyIndex ) )
        return false;

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::QuerySingleProxy( UInt32 proxyKey,
                                                const CPhysicsLayerMatrix& layerMatrix,
                                                const IBroadphaseExclusionFilter* exclusionFilter,
                                                GUCEF::vector< SBroadphasePair >& outPairs ) const
{
    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return;
    const SProxyRecord& rec = m_proxies[ proxyKey ];
    if ( !rec.alive || IsDisabledProxy( rec ) )
        return;

    const TAabb& fatBounds = m_trees[ rec.treeIndex ].GetFatBounds( rec.treeProxyId );
    CPairQueryVisitor visitor( *this, proxyKey, layerMatrix, exclusionFilter, outPairs );

    if ( TreeDynamic == rec.treeIndex )
    {
        /* Dynamic queries dynamic, kinematic and static */
        visitor.m_activeTree = &m_trees[ TreeDynamic ];
        m_trees[ TreeDynamic ].Query( fatBounds, visitor );
        visitor.m_activeTree = &m_trees[ TreeKinematic ];
        m_trees[ TreeKinematic ].Query( fatBounds, visitor );
        visitor.m_activeTree = &m_trees[ TreeStatic ];
        m_trees[ TreeStatic ].Query( fatBounds, visitor );
    }
    else if ( TreeKinematic == rec.treeIndex )
    {
        /* Kinematic queries dynamic, plus kinematic/static only if sensor-detects-static */
        visitor.m_activeTree = &m_trees[ TreeDynamic ];
        m_trees[ TreeDynamic ].Query( fatBounds, visitor );
        if ( IsSensorProxy( rec ) && ( 0 != ( ( rec.colliderFlags | rec.filter.flags ) & PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC ) ) )
        {
            visitor.m_activeTree = &m_trees[ TreeKinematic ];
            m_trees[ TreeKinematic ].Query( fatBounds, visitor );
            visitor.m_activeTree = &m_trees[ TreeStatic ];
            m_trees[ TreeStatic ].Query( fatBounds, visitor );
        }
    }
    else
    {
        /* Static never queries static (static-static never examined) */
        visitor.m_activeTree = &m_trees[ TreeDynamic ];
        m_trees[ TreeDynamic ].Query( fatBounds, visitor );
        visitor.m_activeTree = &m_trees[ TreeKinematic ];
        m_trees[ TreeKinematic ].Query( fatBounds, visitor );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::SortPairs( GUCEF::vector< SBroadphasePair >& pairs )
{
    const size_t n = pairs.size();
    if ( n < 2U )
        return;

    /* Deterministic iterative heapsort (zero recursion, O(n log n) worst case, C++98-safe) */
    for ( size_t start = n / 2U; start > 0; --start )
    {
        size_t root = start - 1U;
        while ( root * 2U + 1U < n )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < n && pairs[ child ] < pairs[ child + 1U ] )
                ++child;
            if ( pairs[ root ] < pairs[ child ] )
            {
                const SBroadphasePair tmp = pairs[ root ];
                pairs[ root ] = pairs[ child ];
                pairs[ child ] = tmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }

    for ( size_t end = n; end > 1U; --end )
    {
        const size_t last = end - 1U;
        const SBroadphasePair tmp = pairs[ 0 ];
        pairs[ 0 ] = pairs[ last ];
        pairs[ last ] = tmp;

        size_t root = 0;
        while ( root * 2U + 1U < last )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < last && pairs[ child ] < pairs[ child + 1U ] )
                ++child;
            if ( pairs[ root ] < pairs[ child ] )
            {
                const SBroadphasePair swapTmp = pairs[ root ];
                pairs[ root ] = pairs[ child ];
                pairs[ child ] = swapTmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::SortAndDedupePairs( GUCEF::vector< SBroadphasePair >& pairs )
{
    if ( pairs.size() < 2U )
        return;

    SortPairs( pairs );
    size_t write = 1U;
    for ( size_t read = 1U; read < pairs.size(); ++read )
    {
        if ( !( pairs[ read ] == pairs[ write - 1U ] ) )
            pairs[ write++ ] = pairs[ read ];
    }
    pairs.resize( write );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTBroadphase< T, TPosition >::FindNewPairs( const CPhysicsLayerMatrix& layerMatrix,
                                            const IBroadphaseExclusionFilter* exclusionFilter,
                                            CIPhysicsParallelExecutor* executor,
                                            UInt32 minParallelBatch,
                                            GUCEF::vector< SBroadphasePair >& outPairs )
{GUCEF_TRACE;

    outPairs.clear();
    const UInt32 movedCount = static_cast< UInt32 >( m_movedProxies.size() );
    if ( 0 == movedCount )
        return PHYSICSRESULT_SUCCESS;

    /* Canonical deterministic move order before querying */
    for ( size_t i = 0; i < m_movedProxies.size(); ++i )
    {
        const UInt32 k = m_movedProxies[ i ];
        if ( k < static_cast< UInt32 >( m_proxies.size() ) )
            m_proxies[ k ].queuedMove = false;
    }

    const bool useParallel = ( GUCEF_NULL != executor )
                          && ( executor->GetMaxParticipantCount() > 1U )
                          && ( movedCount >= minParallelBatch );

    TPhysicsResult result = PHYSICSRESULT_SUCCESS;
    if ( useParallel )
    {
        const UInt32 participants = executor->GetMaxParticipantCount();
        if ( m_participantPairs.size() < static_cast< size_t >( participants ) )
            m_participantPairs.resize( static_cast< size_t >( participants ) );
        for ( UInt32 p = 0; p < participants; ++p )
            m_participantPairs[ p ].clear();

        const UInt32 blockSize = 32U;
        const UInt32 chunkCount = ( movedCount + blockSize - 1U ) / blockSize;
        CQueryChunkBody body( *this, layerMatrix, exclusionFilter, blockSize, m_participantPairs );
        result = executor->Run( body, chunkCount );

        size_t totalPairs = 0;
        for ( UInt32 p = 0; p < participants; ++p )
            totalPairs += m_participantPairs[ p ].size();
        outPairs.reserve( totalPairs );
        for ( UInt32 p = 0; p < participants; ++p )
        {
            const GUCEF::vector< SBroadphasePair >& src = m_participantPairs[ p ];
            for ( size_t i = 0; i < src.size(); ++i )
                outPairs.push_back( src[ i ] );
        }
    }
    else
    {
        for ( UInt32 i = 0; i < movedCount; ++i )
            QuerySingleProxy( m_movedProxies[ i ], layerMatrix, exclusionFilter, outPairs );
    }

    m_movedProxies.clear();
    SortAndDedupePairs( outPairs );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::QueryAabb( const TAabb& bounds,
                                         UInt32 treeMask,
                                         GUCEF::vector< UInt32 >& outProxyKeys ) const
{
    outProxyKeys.clear();
    for ( UInt32 t = 0; t < 3U; ++t )
    {
        if ( 0 == ( treeMask & ( 1U << t ) ) )
            continue;
        CAabbQueryVisitor visitor( *this, &m_trees[ t ], outProxyKeys );
        m_trees[ t ].Query( bounds, visitor );
    }

    const size_t n = outProxyKeys.size();
    if ( n < 2U )
        return;

    /* Deterministic iterative heapsort + dedupe (zero recursion, C++98-safe) */
    for ( size_t start = n / 2U; start > 0; --start )
    {
        size_t root = start - 1U;
        while ( root * 2U + 1U < n )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < n && outProxyKeys[ child ] < outProxyKeys[ child + 1U ] )
                ++child;
            if ( outProxyKeys[ root ] < outProxyKeys[ child ] )
            {
                const UInt32 tmp = outProxyKeys[ root ];
                outProxyKeys[ root ] = outProxyKeys[ child ];
                outProxyKeys[ child ] = tmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }
    for ( size_t end = n; end > 1U; --end )
    {
        const size_t last = end - 1U;
        const UInt32 tmp = outProxyKeys[ 0 ];
        outProxyKeys[ 0 ] = outProxyKeys[ last ];
        outProxyKeys[ last ] = tmp;

        size_t root = 0;
        while ( root * 2U + 1U < last )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < last && outProxyKeys[ child ] < outProxyKeys[ child + 1U ] )
                ++child;
            if ( outProxyKeys[ root ] < outProxyKeys[ child ] )
            {
                const UInt32 swapTmp = outProxyKeys[ root ];
                outProxyKeys[ root ] = outProxyKeys[ child ];
                outProxyKeys[ child ] = swapTmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }

    size_t write = 1U;
    for ( size_t read = 1U; read < n; ++read )
    {
        if ( outProxyKeys[ read ] != outProxyKeys[ write - 1U ] )
            outProxyKeys[ write++ ] = outProxyKeys[ read ];
    }
    outProxyKeys.resize( write );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::TestOverlap( UInt32 proxyKeyA, UInt32 proxyKeyB ) const
{
    if ( proxyKeyA >= static_cast< UInt32 >( m_proxies.size() )
      || proxyKeyB >= static_cast< UInt32 >( m_proxies.size() ) )
        return false;
    const SProxyRecord& a = m_proxies[ proxyKeyA ];
    const SProxyRecord& b = m_proxies[ proxyKeyB ];
    if ( !a.alive || !b.alive )
        return false;

    const TAabb& boxA = m_trees[ a.treeIndex ].GetFatBounds( a.treeProxyId );
    const TAabb& boxB = m_trees[ b.treeIndex ].GetFatBounds( b.treeProxyId );
    return boxA.min.x <= boxB.max.x && boxA.max.x >= boxB.min.x
        && boxA.min.y <= boxB.max.y && boxA.max.y >= boxB.min.y
        && boxA.min.z <= boxB.max.z && boxA.max.z >= boxB.min.z;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTBroadphase< T, TPosition >::TAabb&
CTBroadphase< T, TPosition >::GetFatBounds( UInt32 proxyKey ) const
{
    const SProxyRecord& rec = m_proxies[ proxyKey ];
    return m_trees[ rec.treeIndex ].GetFatBounds( rec.treeProxyId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTBroadphase< T, TPosition >::SProxyRecord*
CTBroadphase< T, TPosition >::GetProxy( UInt32 proxyKey ) const
{
    if ( proxyKey >= static_cast< UInt32 >( m_proxies.size() ) )
        return GUCEF_NULL;
    return m_proxies[ proxyKey ].alive ? &m_proxies[ proxyKey ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::IsProxyAlive( UInt32 proxyKey ) const
{
    return ( proxyKey < static_cast< UInt32 >( m_proxies.size() ) ) && m_proxies[ proxyKey ].alive;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTBroadphase< T, TPosition >::ShiftOrigin( const TVector& offset )
{
    for ( UInt32 i = 0; i < 3U; ++i )
        m_trees[ i ].ShiftOrigin( offset );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTBroadphase< T, TPosition >::Validate( void ) const
{
    for ( UInt32 i = 0; i < 3U; ++i )
    {
        if ( !m_trees[ i ].Validate() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBroadphase< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBroadphase< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBroadphase< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTBroadphase< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
