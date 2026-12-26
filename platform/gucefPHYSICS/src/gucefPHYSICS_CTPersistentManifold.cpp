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

#include "gucefPHYSICS_CTPersistentManifold.h"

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

template < typename T >
CTPersistentManifold< T >::CTPersistentManifold( void )
    : m_normal()
    , m_localNormalA()
    , m_pointCount( 0 )
    , m_gjkCache()
{
    for ( UInt32 i = 0; i < MaxPoints; ++i )
        m_points[ i ] = SManifoldPoint();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPersistentManifold< T >::CTPersistentManifold( const CTPersistentManifold& src )
    : m_normal( src.m_normal )
    , m_localNormalA( src.m_localNormalA )
    , m_pointCount( src.m_pointCount )
    , m_gjkCache( src.m_gjkCache )
{
    for ( UInt32 i = 0; i < MaxPoints; ++i )
        m_points[ i ] = src.m_points[ i ];
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPersistentManifold< T >::~CTPersistentManifold()
{
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPersistentManifold< T >&
CTPersistentManifold< T >::operator=( const CTPersistentManifold& src )
{
    if ( this != &src )
    {
        m_normal = src.m_normal;
        m_localNormalA = src.m_localNormalA;
        m_pointCount = src.m_pointCount;
        m_gjkCache = src.m_gjkCache;
        for ( UInt32 i = 0; i < MaxPoints; ++i )
            m_points[ i ] = src.m_points[ i ];
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPersistentManifold< T >::Clear( void )
{
    m_normal = TVector3();
    m_localNormalA = TVector3();
    m_pointCount = 0;
    for ( UInt32 i = 0; i < MaxPoints; ++i )
        m_points[ i ] = SManifoldPoint();
    m_gjkCache.Reset();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPersistentManifold< T >::ResetPoints( void )
{
    m_normal = TVector3();
    m_localNormalA = TVector3();
    m_pointCount = 0;
    for ( UInt32 i = 0; i < MaxPoints; ++i )
        m_points[ i ] = SManifoldPoint();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPersistentManifold< T >::IsTouching( void ) const
{
    const T zero = TMathTraits::Zero();
    for ( UInt32 i = 0; i < m_pointCount; ++i )
    {
        if ( m_points[ i ].separation <= zero )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTPersistentManifold< T >::GetMaxPenetration( void ) const
{
    const T zero = TMathTraits::Zero();
    T best = zero;
    for ( UInt32 i = 0; i < m_pointCount; ++i )
    {
        const T pen = -m_points[ i ].separation;
        if ( pen > best )
            best = pen;
    }
    return best;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPersistentManifold< T >::UpdateFromSingleShot( const TSingleShotManifold& freshInAFrame,
                                                 const TTransform3& transformBInA,
                                                 const TQuat& rotAWorld,
                                                 const T& linearSlop,
                                                 const T& speculativeDistance )
{GUCEF_TRACE;

    TSingleShotManifold reduced = freshInAFrame;
    if ( reduced.pointCount > static_cast< UInt32 >( MaxPoints ) )
        reduced.Reduce( static_cast< UInt32 >( MaxPoints ) );

    SManifoldPoint oldPoints[ MaxPoints ];
    const UInt32 oldCount = m_pointCount;
    for ( UInt32 i = 0; i < oldCount && i < static_cast< UInt32 >( MaxPoints ); ++i )
        oldPoints[ i ] = m_points[ i ];

    bool oldMatched[ MaxPoints ];
    for ( UInt32 i = 0; i < MaxPoints; ++i )
        oldMatched[ i ] = false;

    const T maxSep = ( speculativeDistance > TMathTraits::Zero() ) ? speculativeDistance : TMathTraits::Zero();
    const T slopSq = ( linearSlop > TMathTraits::Zero() ) ? ( linearSlop * linearSlop ) : TMathTraits::Zero();

    const TTransform3 invBInA = transformBInA.Inverse();

    UInt32 outCount = 0;
    for ( UInt32 i = 0; i < reduced.pointCount && outCount < static_cast< UInt32 >( MaxPoints ); ++i )
    {
        const GEOMETRY::SContactPoint< T >& cp = reduced.points[ i ];
        const T separation = -cp.depth;
        if ( separation > maxSep )
            continue;

        SManifoldPoint dst;
        dst.localAnchorA = cp.pointOnA;
        dst.localAnchorB = invBInA.TransformPoint( cp.pointOnB );
        dst.separation = separation;
        dst.featureId = cp.featureId;
        dst.persisted = false;

        /* Match previous manifold point: exact non-zero featureId first */
        UInt32 matchIdx = static_cast< UInt32 >( MaxPoints );
        if ( 0 != dst.featureId )
        {
            for ( UInt32 j = 0; j < oldCount && j < static_cast< UInt32 >( MaxPoints ); ++j )
            {
                if ( !oldMatched[ j ] && oldPoints[ j ].featureId == dst.featureId )
                {
                    matchIdx = j;
                    break;
                }
            }
        }

        /* Fallback: anchor proximity within linearSlop on both colliders */
        if ( matchIdx == static_cast< UInt32 >( MaxPoints ) && slopSq > TMathTraits::Zero() )
        {
            T bestDistSq = slopSq;
            for ( UInt32 j = 0; j < oldCount && j < static_cast< UInt32 >( MaxPoints ); ++j )
            {
                if ( oldMatched[ j ] )
                    continue;
                const T dASq = ( dst.localAnchorA - oldPoints[ j ].localAnchorA ).GetSquaredLength();
                const T dBSq = ( dst.localAnchorB - oldPoints[ j ].localAnchorB ).GetSquaredLength();
                if ( dASq <= slopSq && dBSq <= slopSq )
                {
                    const T total = dASq + dBSq;
                    if ( matchIdx == static_cast< UInt32 >( MaxPoints ) || total < bestDistSq )
                    {
                        bestDistSq = total;
                        matchIdx = j;
                    }
                }
            }
        }

        if ( matchIdx < static_cast< UInt32 >( MaxPoints ) )
        {
            oldMatched[ matchIdx ] = true;
            dst.normalImpulse = oldPoints[ matchIdx ].normalImpulse;
            dst.tangentImpulse1 = oldPoints[ matchIdx ].tangentImpulse1;
            dst.tangentImpulse2 = oldPoints[ matchIdx ].tangentImpulse2;
            dst.rollingImpulse = oldPoints[ matchIdx ].rollingImpulse;
            dst.persisted = true;
        }

        m_points[ outCount++ ] = dst;
    }

    for ( UInt32 i = outCount; i < static_cast< UInt32 >( MaxPoints ); ++i )
        m_points[ i ] = SManifoldPoint();

    m_pointCount = outCount;
    if ( outCount > 0 )
    {
        m_localNormalA = reduced.normal;
        m_normal = rotAWorld.Rotate( reduced.normal );
    }
    else
    {
        m_localNormalA = TVector3();
        m_normal = TVector3();
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPersistentManifold< T >::HashState( CPhysicsStateHasher& hasher ) const
{
    hasher.UpdateScalar( m_normal.x );
    hasher.UpdateScalar( m_normal.y );
    hasher.UpdateScalar( m_normal.z );
    hasher.UpdateScalar( m_localNormalA.x );
    hasher.UpdateScalar( m_localNormalA.y );
    hasher.UpdateScalar( m_localNormalA.z );
    hasher.UpdateUInt32( m_pointCount );

    for ( UInt32 i = 0; i < m_pointCount && i < static_cast< UInt32 >( MaxPoints ); ++i )
    {
        const SManifoldPoint& p = m_points[ i ];
        hasher.UpdateScalar( p.localAnchorA.x );
        hasher.UpdateScalar( p.localAnchorA.y );
        hasher.UpdateScalar( p.localAnchorA.z );
        hasher.UpdateScalar( p.localAnchorB.x );
        hasher.UpdateScalar( p.localAnchorB.y );
        hasher.UpdateScalar( p.localAnchorB.z );
        hasher.UpdateScalar( p.separation );
        hasher.UpdateUInt32( p.featureId );
        hasher.UpdateScalar( p.normalImpulse );
        hasher.UpdateScalar( p.tangentImpulse1 );
        hasher.UpdateScalar( p.tangentImpulse2 );
        hasher.UpdateScalar( p.rollingImpulse );
        hasher.UpdateBool( p.persisted );
    }

    hasher.UpdateUInt32( m_gjkCache.count );
    for ( UInt32 i = 0; i < m_gjkCache.count && i < 4U; ++i )
    {
        hasher.UpdateScalar( m_gjkCache.directions[ i ].x );
        hasher.UpdateScalar( m_gjkCache.directions[ i ].y );
        hasher.UpdateScalar( m_gjkCache.directions[ i ].z );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTPersistentManifold< T >::GetSerializedByteSize( void )
{
    const UInt32 s = static_cast< UInt32 >( sizeof( T ) );
    const UInt32 pointBytes = 11U * s + static_cast< UInt32 >( sizeof( UInt32 ) ) + 1U;
    return 6U * s
         + static_cast< UInt32 >( sizeof( UInt32 ) )
         + static_cast< UInt32 >( MaxPoints ) * pointBytes
         + static_cast< UInt32 >( sizeof( UInt32 ) )
         + 4U * 3U * s;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPersistentManifold< T >::WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const
{
    out.CopyFrom( offset, sizeof( T ), &m_normal.x ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( T ), &m_normal.y ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( T ), &m_normal.z ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( T ), &m_localNormalA.x ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( T ), &m_localNormalA.y ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( T ), &m_localNormalA.z ); offset += sizeof( T );
    out.CopyFrom( offset, sizeof( UInt32 ), &m_pointCount ); offset += sizeof( UInt32 );

    for ( UInt32 i = 0; i < static_cast< UInt32 >( MaxPoints ); ++i )
    {
        const SManifoldPoint& p = m_points[ i ];
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorA.x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorA.y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorA.z ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorB.x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorB.y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.localAnchorB.z ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.separation ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( UInt32 ), &p.featureId ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( T ), &p.normalImpulse ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.tangentImpulse1 ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.tangentImpulse2 ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &p.rollingImpulse ); offset += sizeof( T );
        const UInt8 persistedByte = p.persisted ? 1U : 0U;
        out.CopyFrom( offset, 1, &persistedByte ); offset += 1U;
    }

    out.CopyFrom( offset, sizeof( UInt32 ), &m_gjkCache.count ); offset += sizeof( UInt32 );
    for ( UInt32 i = 0; i < 4U; ++i )
    {
        out.CopyFrom( offset, sizeof( T ), &m_gjkCache.directions[ i ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &m_gjkCache.directions[ i ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &m_gjkCache.directions[ i ].z ); offset += sizeof( T );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPersistentManifold< T >::ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset )
{
    const UInt32 needed = GetSerializedByteSize();
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( needed ) > static_cast< UInt64 >( endOffset ) )
        return false;

    in.CopyTo( offset, sizeof( T ), &m_normal.x ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( T ), &m_normal.y ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( T ), &m_normal.z ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( T ), &m_localNormalA.x ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( T ), &m_localNormalA.y ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( T ), &m_localNormalA.z ); offset += sizeof( T );
    in.CopyTo( offset, sizeof( UInt32 ), &m_pointCount ); offset += sizeof( UInt32 );
    if ( m_pointCount > static_cast< UInt32 >( MaxPoints ) )
        return false;

    for ( UInt32 i = 0; i < static_cast< UInt32 >( MaxPoints ); ++i )
    {
        SManifoldPoint& p = m_points[ i ];
        in.CopyTo( offset, sizeof( T ), &p.localAnchorA.x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.localAnchorA.y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.localAnchorA.z ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.localAnchorB.x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.localAnchorB.y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.localAnchorB.z ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.separation ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( UInt32 ), &p.featureId ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( T ), &p.normalImpulse ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.tangentImpulse1 ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.tangentImpulse2 ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &p.rollingImpulse ); offset += sizeof( T );
        UInt8 persistedByte = 0;
        in.CopyTo( offset, 1, &persistedByte ); offset += 1U;
        p.persisted = ( 0 != persistedByte );
    }

    in.CopyTo( offset, sizeof( UInt32 ), &m_gjkCache.count ); offset += sizeof( UInt32 );
    if ( m_gjkCache.count > 4U )
        return false;
    for ( UInt32 i = 0; i < 4U; ++i )
    {
        in.CopyTo( offset, sizeof( T ), &m_gjkCache.directions[ i ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &m_gjkCache.directions[ i ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &m_gjkCache.directions[ i ].z ); offset += sizeof( T );
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPersistentManifold< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPersistentManifold< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPersistentManifold< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
