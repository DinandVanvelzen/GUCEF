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

#include <algorithm>

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsCloth.h"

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

// GUCEF_STRUCT_JUSTIFIED: static helper predicates for deterministic cloth edge sorting and spatial hashing
struct SClothHelpers
{
    static UInt64 PackEdgeKey( UInt32 a, UInt32 b )
    {
        const UInt32 lo = ( a < b ) ? a : b;
        const UInt32 hi = ( a < b ) ? b : a;
        return ( static_cast< UInt64 >( lo ) << 32 ) | static_cast< UInt64 >( hi );
    }

    static UInt32 HashCell( Int32 cx, Int32 cy, Int32 cz, UInt32 tableMask )
    {
        const UInt32 h = static_cast< UInt32 >( cx ) * 73856093U
                       ^ static_cast< UInt32 >( cy ) * 19349663U
                       ^ static_cast< UInt32 >( cz ) * 83492791U;
        return h & tableMask;
    }

    template < typename TSharedEdge >
    static bool SharedEdgeLess( const TSharedEdge& l, const TSharedEdge& r )
    {
        if ( l.a != r.a ) return l.a < r.a;
        if ( l.b != r.b ) return l.b < r.b;
        return l.opp < r.opp;
    }

    template < typename T >
    static T ComputeDihedralAngle( const MATH::CTVector3D< T >& p0,
                                   const MATH::CTVector3D< T >& p1,
                                   const MATH::CTVector3D< T >& p2,
                                   const MATH::CTVector3D< T >& p3 )
    {
        const T zero = MATH::CTNumericTraits< T >::Zero();
        const T one = MATH::CTNumericTraits< T >::One();
        const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-6 );
        const MATH::CTVector3D< T > e = p1 - p0;
        const T eLen = e.GetLength();
        if ( eLen <= eps ) return zero;
        const MATH::CTVector3D< T > eHat = e / eLen;
        MATH::CTVector3D< T > n1 = ( p2 - p0 ).Cross( e );
        MATH::CTVector3D< T > n2 = e.Cross( p3 - p0 );
        const T n1Len = n1.GetLength();
        const T n2Len = n2.GetLength();
        if ( n1Len <= eps || n2Len <= eps ) return zero;
        n1 = n1 / n1Len;
        n2 = n2 / n2Len;
        T cosTheta = n1.Dot( n2 );
        if ( cosTheta < -one ) cosTheta = -one;
        if ( cosTheta > one ) cosTheta = one;
        const T sinTheta = ( n1.Cross( n2 ) ).Dot( eHat );
        return MATH::CTNumericTraits< T >::Atan2( sinTheta, cosTheta );
    }

    template < typename TConstraint >
    static void SortColorOrder( GUCEF::vector< UInt32 >& order,
                                const GUCEF::vector< TConstraint >& constraints,
                                UInt32 colorCount )
    {
        order.clear();
        order.reserve( constraints.size() );
        for ( UInt32 c = 0U; c < colorCount; ++c )
        {
            for ( size_t i = 0; i < constraints.size(); ++i )
            {
                if ( constraints[ i ].color == c )
                    order.push_back( static_cast< UInt32 >( i ) );
            }
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsCloth< T, TPosition >::CTPhysicsCloth( void )
    : m_desc()
    , m_constantWind()
    , m_solver()
    , m_positions()
    , m_prevPositions()
    , m_velocities()
    , m_invMasses()
    , m_restInvMasses()
    , m_triangles()
    , m_skinTargets()
    , m_colliders()
    , m_distanceConstraints()
    , m_bendConstraints()
    , m_tetherConstraints()
    , m_distanceOrder()
    , m_bendOrder()
    , m_distanceColorCount( 0U )
    , m_bendColorCount( 0U )
    , m_hashCellHead( 1024U, -1 )
    , m_hashNext()
    , m_edgeSetKeys()
    , m_lastSelfCollisionCount( 0U )
{
}

template < typename T, typename TPosition >
CTPhysicsCloth< T, TPosition >::~CTPhysicsCloth()
{
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::Clear( void )
{
    m_positions.clear();
    m_prevPositions.clear();
    m_velocities.clear();
    m_invMasses.clear();
    m_restInvMasses.clear();
    m_triangles.clear();
    m_skinTargets.clear();
    m_colliders.clear();
    m_distanceConstraints.clear();
    m_bendConstraints.clear();
    m_tetherConstraints.clear();
    m_distanceOrder.clear();
    m_bendOrder.clear();
    m_distanceColorCount = 0U;
    m_bendColorCount = 0U;
    m_hashNext.clear();
    m_edgeSetKeys.clear();
    m_lastSelfCollisionCount = 0U;
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::InitializeGrid( UInt32 cols,
                                                UInt32 rows,
                                                const T& spacingX,
                                                const T& spacingZ,
                                                const TVector3& origin,
                                                const T& massPerVertex )
{
    Clear();
    if ( cols < 2U || rows < 2U )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T invM = ( massPerVertex > TKind::FromFloat64( 1e-6 ) ) ? ( one / massPerVertex ) : zero;

    const UInt32 vertCount = cols * rows;
    m_positions.resize( vertCount );
    m_prevPositions.resize( vertCount );
    m_velocities.resize( vertCount, TVector3() );
    m_invMasses.resize( vertCount, invM );
    m_restInvMasses.resize( vertCount, invM );
    m_hashNext.resize( vertCount, -1 );

    for ( UInt32 r = 0U; r < rows; ++r )
    {
        for ( UInt32 c = 0U; c < cols; ++c )
        {
            const UInt32 idx = r * cols + c;
            const TVector3 p(
                origin.x + spacingX * TMathTraits::FromInt32( static_cast< Int32 >( c ) ),
                origin.y,
                origin.z + spacingZ * TMathTraits::FromInt32( static_cast< Int32 >( r ) ) );
            m_positions[ idx ] = p;
            m_prevPositions[ idx ] = p;
        }
    }

    m_triangles.reserve( static_cast< size_t >( cols - 1U ) * ( rows - 1U ) * 6U );
    for ( UInt32 r = 0U; r < rows - 1U; ++r )
    {
        for ( UInt32 c = 0U; c < cols - 1U; ++c )
        {
            const UInt32 v00 = r * cols + c;
            const UInt32 v10 = v00 + 1U;
            const UInt32 v01 = v00 + cols;
            const UInt32 v11 = v01 + 1U;

            m_triangles.push_back( v00 );
            m_triangles.push_back( v01 );
            m_triangles.push_back( v10 );

            m_triangles.push_back( v10 );
            m_triangles.push_back( v01 );
            m_triangles.push_back( v11 );
        }
    }

    BuildConstraintsFromTriangles();
    BuildConstraintColors();
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::InitializeMesh( const GUCEF::vector< TVector3 >& vertices,
                                                const GUCEF::vector< T >& invMasses,
                                                const GUCEF::vector< UInt32 >& triangleIndices )
{
    Clear();
    if ( vertices.empty() || triangleIndices.size() < 3U )
        return;

    m_positions = vertices;
    m_prevPositions = vertices;
    m_velocities.resize( vertices.size(), TVector3() );
    m_invMasses.resize( vertices.size(), TMathTraits::One() );
    for ( size_t i = 0; i < vertices.size() && i < invMasses.size(); ++i )
        m_invMasses[ i ] = invMasses[ i ];
    m_restInvMasses = m_invMasses;
    m_triangles = triangleIndices;
    m_hashNext.resize( vertices.size(), -1 );

    BuildConstraintsFromTriangles();
    BuildConstraintColors();
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::BuildConstraintsFromTriangles( void )
{
    m_distanceConstraints.clear();
    m_bendConstraints.clear();
    m_edgeSetKeys.clear();

    const size_t triCount = m_triangles.size() / 3U;
    GUCEF::vector< SSharedEdge > sharedEdges;
    sharedEdges.reserve( triCount * 3U );

    for ( size_t t = 0; t < triCount; ++t )
    {
        const UInt32 i0 = m_triangles[ t * 3U + 0U ];
        const UInt32 i1 = m_triangles[ t * 3U + 1U ];
        const UInt32 i2 = m_triangles[ t * 3U + 2U ];
        if ( i0 >= m_positions.size() || i1 >= m_positions.size() || i2 >= m_positions.size() )
            continue;

        const UInt32 pairs[ 3 ][ 3 ] = {
            { i0, i1, i2 },
            { i1, i2, i0 },
            { i2, i0, i1 }
        };
        for ( UInt32 e = 0U; e < 3U; ++e )
        {
            const UInt32 a = ( pairs[ e ][ 0 ] < pairs[ e ][ 1 ] ) ? pairs[ e ][ 0 ] : pairs[ e ][ 1 ];
            const UInt32 b = ( pairs[ e ][ 0 ] < pairs[ e ][ 1 ] ) ? pairs[ e ][ 1 ] : pairs[ e ][ 0 ];
            SSharedEdge se;
            se.a = a;
            se.b = b;
            se.opp = pairs[ e ][ 2 ];
            sharedEdges.push_back( se );
        }
    }

    std::sort( sharedEdges.begin(), sharedEdges.end(), SClothHelpers::SharedEdgeLess< SSharedEdge > );

    size_t idx = 0;
    while ( idx < sharedEdges.size() )
    {
        const SSharedEdge& first = sharedEdges[ idx ];
        size_t end = idx + 1;
        while ( end < sharedEdges.size() && sharedEdges[ end ].a == first.a && sharedEdges[ end ].b == first.b )
            ++end;

        const T restLen = ( m_positions[ first.b ] - m_positions[ first.a ] ).GetLength();
        SDistanceConstraint dc;
        dc.i0 = first.a;
        dc.i1 = first.b;
        dc.restLen = restLen;
        dc.compliance = ( end - idx >= 2U ) ? m_desc.m_shearCompliance : m_desc.m_stretchCompliance;
        dc.lambda = TMathTraits::Zero();
        dc.color = 0U;
        m_distanceConstraints.push_back( dc );
        m_edgeSetKeys.push_back( SClothHelpers::PackEdgeKey( first.a, first.b ) );

        if ( end - idx >= 2U )
        {
            const UInt32 p2 = first.opp;
            const UInt32 p3 = sharedEdges[ idx + 1 ].opp;
            if ( p2 != p3 )
            {
                SBendConstraint bc;
                bc.i0 = first.a;
                bc.i1 = first.b;
                bc.i2 = p2;
                bc.i3 = p3;
                bc.restAngle = SClothHelpers::ComputeDihedralAngle( m_positions[ first.a ], m_positions[ first.b ], m_positions[ p2 ], m_positions[ p3 ] );
                bc.compliance = m_desc.m_bendCompliance;
                bc.lambda = TMathTraits::Zero();
                bc.color = 0U;
                m_bendConstraints.push_back( bc );
            }
        }

        idx = end;
    }

    std::sort( m_edgeSetKeys.begin(), m_edgeSetKeys.end() );
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::BuildConstraintColors( void )
{
    const size_t vertCount = m_positions.size();
    GUCEF::vector< UInt32 > vertColorMask( vertCount, 0U );

    /* Greedy vertex-disjoint colouring for distance constraints (up to 32 colors in mask, overflow rounds cleanly) */
    m_distanceColorCount = 0U;
    for ( size_t i = 0; i < m_distanceConstraints.size(); ++i )
    {
        SDistanceConstraint& c = m_distanceConstraints[ i ];
        const UInt32 used = vertColorMask[ c.i0 ] | vertColorMask[ c.i1 ];
        UInt32 color = 0U;
        while ( color < 31U && ( used & ( 1U << color ) ) != 0U )
            ++color;
        c.color = color;
        vertColorMask[ c.i0 ] |= ( 1U << color );
        vertColorMask[ c.i1 ] |= ( 1U << color );
        if ( color + 1U > m_distanceColorCount )
            m_distanceColorCount = color + 1U;
    }
    SClothHelpers::SortColorOrder( m_distanceOrder, m_distanceConstraints, m_distanceColorCount );

    /* Greedy vertex-disjoint colouring for dihedral bend constraints */
    for ( size_t v = 0; v < vertCount; ++v )
        vertColorMask[ v ] = 0U;
    m_bendColorCount = 0U;
    for ( size_t i = 0; i < m_bendConstraints.size(); ++i )
    {
        SBendConstraint& c = m_bendConstraints[ i ];
        const UInt32 used = vertColorMask[ c.i0 ] | vertColorMask[ c.i1 ] | vertColorMask[ c.i2 ] | vertColorMask[ c.i3 ];
        UInt32 color = 0U;
        while ( color < 31U && ( used & ( 1U << color ) ) != 0U )
            ++color;
        c.color = color;
        vertColorMask[ c.i0 ] |= ( 1U << color );
        vertColorMask[ c.i1 ] |= ( 1U << color );
        vertColorMask[ c.i2 ] |= ( 1U << color );
        vertColorMask[ c.i3 ] |= ( 1U << color );
        if ( color + 1U > m_bendColorCount )
            m_bendColorCount = color + 1U;
    }
    SClothHelpers::SortColorOrder( m_bendOrder, m_bendConstraints, m_bendColorCount );
}

template < typename T, typename TPosition >
bool
CTPhysicsCloth< T, TPosition >::AreVerticesAdjacent( UInt32 a, UInt32 b ) const
{
    const UInt64 key = SClothHelpers::PackEdgeKey( a, b );
    return std::binary_search( m_edgeSetKeys.begin(), m_edgeSetKeys.end(), key );
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::PinVertex( UInt32 vertexIdx, bool pinned )
{
    if ( vertexIdx >= m_invMasses.size() )
        return;
    m_invMasses[ vertexIdx ] = pinned ? TMathTraits::Zero() : m_restInvMasses[ vertexIdx ];
    if ( pinned )
        m_velocities[ vertexIdx ] = TVector3();
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::BuildTethersFromPinnedVertices( void )
{
    m_tetherConstraints.clear();
    const T zero = TMathTraits::Zero();
    const size_t vertCount = m_positions.size();
    for ( size_t v = 0; v < vertCount; ++v )
    {
        if ( m_invMasses[ v ] <= zero )
            continue;
        bool found = false;
        UInt32 bestAnchor = 0U;
        T bestDistSq = zero;
        for ( size_t a = 0; a < vertCount; ++a )
        {
            if ( m_invMasses[ a ] > zero )
                continue;
            const T dSq = ( m_positions[ v ] - m_positions[ a ] ).GetSquaredLength();
            if ( !found || dSq < bestDistSq )
            {
                found = true;
                bestAnchor = static_cast< UInt32 >( a );
                bestDistSq = dSq;
            }
        }
        if ( found )
        {
            STetherConstraint tc;
            tc.anchorIdx = bestAnchor;
            tc.vertexIdx = static_cast< UInt32 >( v );
            tc.maxDist = TMathTraits::Sqrt( bestDistSq ) * m_desc.m_tetherMaxScale;
            m_tetherConstraints.push_back( tc );
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::SetSkinTargets( const GUCEF::vector< TSkinTarget >& targets )
{
    m_skinTargets = targets;
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::AddColliderProxy( const TColliderProxy& proxy )
{
    m_colliders.push_back( proxy );
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::ClearColliderProxies( void )
{
    m_colliders.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::SolveSelfCollisions( const T& thickness )
{
    const size_t vertCount = m_positions.size();
    if ( vertCount < 2U )
        return;

    const T zero = TMathTraits::Zero();
    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-6 );
    const T cellSize = ( thickness * TMathTraits::FromInt32( 2 ) > TKind::FromFloat64( 1e-3 ) ) ? ( thickness * TMathTraits::FromInt32( 2 ) ) : TKind::FromFloat64( 1e-3 );
    const T invCellSize = TMathTraits::One() / cellSize;
    const T thickSq = thickness * thickness;
    const UInt32 tableSize = static_cast< UInt32 >( m_hashCellHead.size() );
    const UInt32 tableMask = tableSize - 1U;

    for ( UInt32 i = 0U; i < tableSize; ++i )
        m_hashCellHead[ i ] = -1;

    for ( size_t i = 0; i < vertCount; ++i )
    {
        const TVector3& p = m_positions[ i ];
        const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( p.x * invCellSize ) );
        const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( p.y * invCellSize ) );
        const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( p.z * invCellSize ) );
        const UInt32 bucket = SClothHelpers::HashCell( cx, cy, cz, tableMask );
        m_hashNext[ i ] = m_hashCellHead[ bucket ];
        m_hashCellHead[ bucket ] = static_cast< Int32 >( i );
    }

    for ( size_t i = 0; i < vertCount; ++i )
    {
        const TVector3& pi = m_positions[ i ];
        const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invCellSize ) );
        const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invCellSize ) );
        const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invCellSize ) );

        for ( Int32 dz = -1; dz <= 1; ++dz )
        {
            for ( Int32 dy = -1; dy <= 1; ++dy )
            {
                for ( Int32 dx = -1; dx <= 1; ++dx )
                {
                    const UInt32 bucket = SClothHelpers::HashCell( cx + dx, cy + dy, cz + dz, tableMask );
                    Int32 j = m_hashCellHead[ bucket ];
                    while ( j >= 0 )
                    {
                        const UInt32 uj = static_cast< UInt32 >( j );
                        j = m_hashNext[ uj ];
                        if ( uj <= i )
                            continue;
                        if ( AreVerticesAdjacent( static_cast< UInt32 >( i ), uj ) )
                            continue;
                        const T wSum = m_invMasses[ i ] + m_invMasses[ uj ];
                        if ( wSum <= zero )
                            continue;

                        const TVector3 diff = m_positions[ uj ] - m_positions[ i ];
                        const T dSq = diff.GetSquaredLength();
                        if ( dSq >= thickSq || dSq <= eps * eps )
                            continue;

                        const T d = TMathTraits::Sqrt( dSq );
                        const TVector3 n = diff / d;
                        const T pen = ( thickness - d ) * m_desc.m_selfCollisionStiffness;
                        const T scaleI = m_invMasses[ i ] / wSum;
                        const T scaleJ = m_invMasses[ uj ] / wSum;

                        m_positions[ i ] -= n * ( pen * scaleI );
                        m_positions[ uj ] += n * ( pen * scaleJ );

                        /* Tangential friction */
                        const TVector3 relV = ( m_positions[ uj ] - m_prevPositions[ uj ] ) - ( m_positions[ i ] - m_prevPositions[ i ] );
                        const TVector3 tanV = relV - n * relV.Dot( n );
                        const T fricScale = m_desc.m_friction * half;
                        m_positions[ i ] += tanV * ( fricScale * scaleI );
                        m_positions[ uj ] -= tanV * ( fricScale * scaleJ );
                        ++m_lastSelfCollisionCount;
                    }
                }
            }
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::Step( const T& dt,
                                      TWorld* world,
                                      const TForceFieldManager* forceFields )
{
    const size_t vertCount = m_positions.size();
    if ( vertCount == 0U || dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    const UInt32 subSteps = ( m_desc.m_subSteps > 0U ) ? m_desc.m_subSteps : 1U;
    const UInt32 iters = ( m_desc.m_solverIterations > 0U ) ? m_desc.m_solverIterations : 1U;
    const T h = dt / TMathTraits::FromInt32( static_cast< Int32 >( subSteps ) );
    const T dampFactor = TSolver::ClampScalar( one - m_desc.m_damping, zero, one );
    const T maxAeroAccel = TKind::FromFloat64( 200.0 );
    const T oneThird = one / TMathTraits::FromInt32( 3 );
    const T half = TKind::FromFloat64( 0.5 );

    m_lastSelfCollisionCount = 0U;
    m_solver.ClearRigidImpulses();

    if ( world != GUCEF_NULL )
    {
        for ( size_t c = 0; c < m_colliders.size(); ++c )
            TSolver::SyncProxyFromWorld( *world, m_colliders[ c ] );
    }

    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        /* Step 1: External forces & gravity */
        for ( size_t i = 0; i < vertCount; ++i )
        {
            if ( m_invMasses[ i ] <= zero )
            {
                m_prevPositions[ i ] = m_positions[ i ];
                continue;
            }
            TVector3 accel = m_desc.m_gravity;
            if ( forceFields != GUCEF_NULL )
            {
                SPhysicsForceFieldSample< T > sample;
                const TPosVector3 posP( static_cast< TPosition >( m_positions[ i ].x ),
                                        static_cast< TPosition >( m_positions[ i ].y ),
                                        static_cast< TPosition >( m_positions[ i ].z ) );
                forceFields->EvaluateAtPoint( posP, m_velocities[ i ], m_desc.m_layerMask, sample );
                if ( sample.hasGravityOverride )
                    accel = sample.gravityOverride;
                accel += sample.force * m_invMasses[ i ];
            }
            m_velocities[ i ] += accel * h;
        }

        /* Step 2: Aerodynamic triangle drag & lift from wind */
        const size_t triCount = m_triangles.size() / 3U;
        for ( size_t t = 0; t < triCount; ++t )
        {
            const UInt32 i0 = m_triangles[ t * 3U + 0U ];
            const UInt32 i1 = m_triangles[ t * 3U + 1U ];
            const UInt32 i2 = m_triangles[ t * 3U + 2U ];
            if ( i0 >= vertCount || i1 >= vertCount || i2 >= vertCount )
                continue;

            const TVector3 e1 = m_positions[ i1 ] - m_positions[ i0 ];
            const TVector3 e2 = m_positions[ i2 ] - m_positions[ i0 ];
            const TVector3 crossVec = e1.Cross( e2 );
            const T doubleArea = crossVec.GetLength();
            if ( doubleArea <= eps )
                continue;
            const T area = doubleArea * half;
            const TVector3 n = crossVec / doubleArea;

            const TVector3 vTri = ( m_velocities[ i0 ] + m_velocities[ i1 ] + m_velocities[ i2 ] ) * oneThird;
            TVector3 vWind = m_constantWind;
            if ( forceFields != GUCEF_NULL )
            {
                const TVector3 cen = ( m_positions[ i0 ] + m_positions[ i1 ] + m_positions[ i2 ] ) * oneThird;
                SPhysicsForceFieldSample< T > sample;
                forceFields->EvaluateAtPoint( TPosVector3( static_cast< TPosition >( cen.x ),
                                                           static_cast< TPosition >( cen.y ),
                                                           static_cast< TPosition >( cen.z ) ),
                                              vTri,
                                              m_desc.m_layerMask,
                                              sample );
                vWind += sample.windVelocity;
            }

            const TVector3 vRel = vWind - vTri;
            const T vRelSq = vRel.GetSquaredLength();
            if ( vRelSq <= eps )
                continue;
            const T vRelMag = TMathTraits::Sqrt( vRelSq );
            if ( vRelMag <= eps )
                continue;
            const T vDotN = vRel.Dot( n );
            const T qDyn = half * m_desc.m_airDensity * area * vRelMag;
            const TVector3 fDrag = n * ( qDyn * m_desc.m_dragCoeff * vDotN );
            const TVector3 tangent = vRel - n * vDotN;
            const TVector3 fLift = tangent * ( qDyn * m_desc.m_liftCoeff );
            const TVector3 fPerVert = ( fDrag + fLift ) * oneThird;

            const UInt32 triIdx[ 3 ] = { i0, i1, i2 };
            for ( UInt32 k = 0U; k < 3U; ++k )
            {
                const UInt32 vi = triIdx[ k ];
                if ( m_invMasses[ vi ] > zero )
                {
                    TVector3 dv = fPerVert * ( m_invMasses[ vi ] * h );
                    const T maxDv = maxAeroAccel * h;
                    dv.x = TSolver::ClampScalar( dv.x, -maxDv, maxDv );
                    dv.y = TSolver::ClampScalar( dv.y, -maxDv, maxDv );
                    dv.z = TSolver::ClampScalar( dv.z, -maxDv, maxDv );
                    m_velocities[ vi ] += dv;
                }
            }
        }

        /* Step 3: Predict positions & apply skin-target pins */
        for ( size_t i = 0; i < vertCount; ++i )
        {
            m_prevPositions[ i ] = m_positions[ i ];
            if ( m_invMasses[ i ] > zero )
                m_positions[ i ] += m_velocities[ i ] * h;

            if ( i < m_skinTargets.size() )
            {
                const TSkinTarget& st = m_skinTargets[ i ];
                if ( st.m_pinWeight >= one )
                {
                    m_positions[ i ] = st.m_targetPosition;
                }
                else if ( st.m_pinWeight > zero )
                {
                    m_positions[ i ] = m_positions[ i ] + ( st.m_targetPosition - m_positions[ i ] ) * st.m_pinWeight;
                }
            }
        }

        /* Step 4: XPBD constraint solve (distance, bend, tether, backstop) */
        for ( size_t i = 0; i < m_distanceConstraints.size(); ++i )
            m_distanceConstraints[ i ].lambda = zero;
        for ( size_t i = 0; i < m_bendConstraints.size(); ++i )
            m_bendConstraints[ i ].lambda = zero;

        for ( UInt32 iter = 0U; iter < iters; ++iter )
        {
            for ( size_t o = 0; o < m_distanceOrder.size(); ++o )
            {
                SDistanceConstraint& dc = m_distanceConstraints[ m_distanceOrder[ o ] ];
                TSolver::SolveDistanceConstraint( m_positions[ dc.i0 ], m_invMasses[ dc.i0 ],
                                                  m_positions[ dc.i1 ], m_invMasses[ dc.i1 ],
                                                  dc.restLen, dc.compliance, h, dc.lambda );
            }

            for ( size_t o = 0; o < m_bendOrder.size(); ++o )
            {
                SBendConstraint& bc = m_bendConstraints[ m_bendOrder[ o ] ];
                TSolver::SolveDihedralBendConstraint( m_positions[ bc.i0 ], m_invMasses[ bc.i0 ],
                                                      m_positions[ bc.i1 ], m_invMasses[ bc.i1 ],
                                                      m_positions[ bc.i2 ], m_invMasses[ bc.i2 ],
                                                      m_positions[ bc.i3 ], m_invMasses[ bc.i3 ],
                                                      bc.restAngle, bc.compliance, h, bc.lambda );
            }

            for ( size_t i = 0; i < m_tetherConstraints.size(); ++i )
            {
                const STetherConstraint& tc = m_tetherConstraints[ i ];
                if ( m_invMasses[ tc.vertexIdx ] <= zero )
                    continue;
                const TVector3 diff = m_positions[ tc.vertexIdx ] - m_positions[ tc.anchorIdx ];
                const T dist = diff.GetLength();
                if ( dist > tc.maxDist && dist > eps )
                {
                    const T corr = ( dist - tc.maxDist ) / dist;
                    m_positions[ tc.vertexIdx ] -= diff * corr;
                }
            }

            if ( !m_skinTargets.empty() )
            {
                for ( size_t i = 0; i < vertCount && i < m_skinTargets.size(); ++i )
                {
                    if ( m_invMasses[ i ] <= zero )
                        continue;
                    const TSkinTarget& st = m_skinTargets[ i ];
                    if ( st.m_backstopRadius <= zero )
                        continue;
                    const TVector3 backCenter = st.m_targetPosition - st.m_backstopNormal * st.m_backstopRadius;
                    const TVector3 toVert = m_positions[ i ] - backCenter;
                    const T d = toVert.GetLength();
                    if ( d < st.m_backstopRadius && d > eps )
                    {
                        m_positions[ i ] = backCenter + toVert * ( st.m_backstopRadius / d );
                    }
                    else if ( d <= eps )
                    {
                        m_positions[ i ] = st.m_targetPosition;
                    }
                }
            }
        }

        /* Step 5: Rigid proxy collisions */
        for ( size_t c = 0; c < m_colliders.size(); ++c )
        {
            const TColliderProxy& proxy = m_colliders[ c ];
            for ( size_t i = 0; i < vertCount; ++i )
            {
                if ( m_invMasses[ i ] <= zero )
                    continue;
                TVector3 impOnBody;
                TVector3 contactPt;
                if ( TSolver::SolvePointColliderContact( m_positions[ i ], m_prevPositions[ i ],
                                                         m_invMasses[ i ], m_desc.m_thickness,
                                                         proxy, h, impOnBody, contactPt ) )
                {
                    if ( proxy.m_bodyId.IsValid() && proxy.m_invMass > zero )
                        m_solver.AccumulateRigidImpulse( proxy.m_bodyId, impOnBody, contactPt );
                }
            }
        }

        /* Step 6: Spatial-hash self-collision */
        if ( m_desc.m_enableSelfCollision )
            SolveSelfCollisions( m_desc.m_thickness );

        /* Step 7: Velocity update */
        for ( size_t i = 0; i < vertCount; ++i )
        {
            if ( m_invMasses[ i ] <= zero )
                m_velocities[ i ] = TVector3();
            else
                m_velocities[ i ] = ( ( m_positions[ i ] - m_prevPositions[ i ] ) / h ) * dampFactor;
        }
    }

    if ( world != GUCEF_NULL )
        m_solver.FlushRigidImpulsesToWorld( *world );
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsCloth< T, TPosition >::GetVertexPosition( UInt32 vertexIdx ) const
{
    if ( vertexIdx >= m_positions.size() )
        return TVector3();
    return m_positions[ vertexIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsCloth< T, TPosition >::SetVertexPosition( UInt32 vertexIdx, const TVector3& pos )
{
    if ( vertexIdx >= m_positions.size() )
        return;
    m_positions[ vertexIdx ] = pos;
    m_prevPositions[ vertexIdx ] = pos;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsCloth< T, TPosition >::GetVertexVelocity( UInt32 vertexIdx ) const
{
    if ( vertexIdx >= m_velocities.size() )
        return TVector3();
    return m_velocities[ vertexIdx ];
}

template < typename T, typename TPosition >
UInt64
CTPhysicsCloth< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( GetVertexCount() );
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        hasher.UpdateScalar( m_positions[ i ].x );
        hasher.UpdateScalar( m_positions[ i ].y );
        hasher.UpdateScalar( m_positions[ i ].z );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
