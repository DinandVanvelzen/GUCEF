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

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsSoftBody.h"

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

// GUCEF_STRUCT_JUSTIFIED: deterministic cube root helper for both float and Q32.32 fixed-point
struct SSoftBodyHelpers
{
    template < typename T >
    static T CubeRootSafe( const T& v )
    {
        const T zero = MATH::CTNumericTraits< T >::Zero();
        if ( v <= zero )
            return MATH::CTNumericTraits< T >::One();
        /* Newton-Raphson iterations starting from positive initial guess (no libm call on fixed path) */
        const T one = MATH::CTNumericTraits< T >::One();
        const T two = MATH::CTNumericTraits< T >::FromInt32( 2 );
        const T three = MATH::CTNumericTraits< T >::FromInt32( 3 );
        T x = ( v > one ) ? v * CTPhysicsKindTraits< T >::FromFloat64( 0.5 ) + CTPhysicsKindTraits< T >::FromFloat64( 0.5 ) : one;
        for ( UInt32 i = 0U; i < 8U; ++i )
        {
            const T x2 = x * x;
            if ( x2 <= CTPhysicsKindTraits< T >::FromFloat64( 1e-6 ) )
                break;
            x = ( two * x + v / x2 ) / three;
        }
        return x;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      SMat3 IMPLEMENTATION                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::Identity( void )
{
    const T z = TMathTraits::Zero();
    const T o = TMathTraits::One();
    return FromColumns( TVector3( o, z, z ), TVector3( z, o, z ), TVector3( z, z, o ) );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::FromColumns( const TVector3& a, const TVector3& b, const TVector3& c )
{
    SMat3 m;
    m.c0 = a;
    m.c1 = b;
    m.c2 = c;
    return m;
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::Mul( const SMat3& a, const SMat3& b )
{
    return FromColumns(
        a.c0 * b.c0.x + a.c1 * b.c0.y + a.c2 * b.c0.z,
        a.c0 * b.c1.x + a.c1 * b.c1.y + a.c2 * b.c1.z,
        a.c0 * b.c2.x + a.c1 * b.c2.y + a.c2 * b.c2.z );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::MulTransposeB( const SMat3& a, const SMat3& b )
{
    return FromColumns(
        a.c0 * b.c0.x + a.c1 * b.c1.x + a.c2 * b.c2.x,
        a.c0 * b.c0.y + a.c1 * b.c1.y + a.c2 * b.c2.y,
        a.c0 * b.c0.z + a.c1 * b.c1.z + a.c2 * b.c2.z );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::MulTransposeA( const SMat3& a, const SMat3& b )
{
    return FromColumns(
        TVector3( a.c0.Dot( b.c0 ), a.c1.Dot( b.c0 ), a.c2.Dot( b.c0 ) ),
        TVector3( a.c0.Dot( b.c1 ), a.c1.Dot( b.c1 ), a.c2.Dot( b.c1 ) ),
        TVector3( a.c0.Dot( b.c2 ), a.c1.Dot( b.c2 ), a.c2.Dot( b.c2 ) ) );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::Scale( const SMat3& a, const T& s )
{
    return FromColumns( a.c0 * s, a.c1 * s, a.c2 * s );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::Add( const SMat3& a, const SMat3& b )
{
    return FromColumns( a.c0 + b.c0, a.c1 + b.c1, a.c2 + b.c2 );
}

template < typename T, typename TPosition >
T
CTPhysicsSoftBody< T, TPosition >::SMat3::Det( const SMat3& m )
{
    return m.c0.Dot( m.c1.Cross( m.c2 ) );
}

template < typename T, typename TPosition >
typename CTPhysicsSoftBody< T, TPosition >::SMat3
CTPhysicsSoftBody< T, TPosition >::SMat3::Cofactor( const SMat3& m )
{
    return FromColumns( m.c1.Cross( m.c2 ), m.c2.Cross( m.c0 ), m.c0.Cross( m.c1 ) );
}

template < typename T, typename TPosition >
bool
CTPhysicsSoftBody< T, TPosition >::SMat3::Inverse( const SMat3& m, SMat3& outInv )
{
    const T det = Det( m );
    const T absDet = ( det < TMathTraits::Zero() ) ? -det : det;
    if ( absDet <= TKind::FromFloat64( 1e-6 ) )
        return false;
    const SMat3 cof = Cofactor( m );
    const T invDet = TMathTraits::One() / det;
    outInv = FromColumns(
        TVector3( cof.c0.x, cof.c1.x, cof.c2.x ) * invDet,
        TVector3( cof.c0.y, cof.c1.y, cof.c2.y ) * invDet,
        TVector3( cof.c0.z, cof.c1.z, cof.c2.z ) * invDet );
    return true;
}

template < typename T, typename TPosition >
T
CTPhysicsSoftBody< T, TPosition >::SMat3::FrobNormSq( const SMat3& m )
{
    return m.c0.GetSquaredLength() + m.c1.GetSquaredLength() + m.c2.GetSquaredLength();
}

template < typename T, typename TPosition >
T
CTPhysicsSoftBody< T, TPosition >::SMat3::Trace( const SMat3& m )
{
    return m.c0.x + m.c1.y + m.c2.z;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CTPhysicsSoftBody IMPLEMENTATION                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSoftBody< T, TPosition >::CTPhysicsSoftBody( void )
    : m_desc()
    , m_solver()
    , m_positions()
    , m_prevPositions()
    , m_velocities()
    , m_invMasses()
    , m_restInvMasses()
    , m_tets()
    , m_tetOrder()
    , m_colliders()
    , m_tetColorCount( 0U )
    , m_restTotalVolume( TMathTraits::Zero() )
{
}

template < typename T, typename TPosition >
CTPhysicsSoftBody< T, TPosition >::~CTPhysicsSoftBody()
{
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::Clear( void )
{
    m_positions.clear();
    m_prevPositions.clear();
    m_velocities.clear();
    m_invMasses.clear();
    m_restInvMasses.clear();
    m_tets.clear();
    m_tetOrder.clear();
    m_colliders.clear();
    m_tetColorCount = 0U;
    m_restTotalVolume = TMathTraits::Zero();
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::InitializeTetBox( const TVector3& halfExtents,
                                                     const TVector3& origin,
                                                     const T& totalMass )
{
    const T hx = halfExtents.x;
    const T hy = halfExtents.y;
    const T hz = halfExtents.z;

    GUCEF::vector< TVector3 > verts( 8U );
    verts[ 0 ] = origin + TVector3( -hx, -hy, -hz );
    verts[ 1 ] = origin + TVector3(  hx, -hy, -hz );
    verts[ 2 ] = origin + TVector3(  hx,  hy, -hz );
    verts[ 3 ] = origin + TVector3( -hx,  hy, -hz );
    verts[ 4 ] = origin + TVector3( -hx, -hy,  hz );
    verts[ 5 ] = origin + TVector3(  hx, -hy,  hz );
    verts[ 6 ] = origin + TVector3(  hx,  hy,  hz );
    verts[ 7 ] = origin + TVector3( -hx,  hy,  hz );

    const T invVertMass = ( totalMass > TKind::FromFloat64( 1e-6 ) ) ? ( TMathTraits::FromInt32( 8 ) / totalMass ) : TMathTraits::Zero();
    GUCEF::vector< T > invMasses( 8U, invVertMass );

    const UInt32 rawTets[ 20 ] = {
        0U, 1U, 3U, 4U,
        1U, 2U, 3U, 6U,
        1U, 4U, 5U, 6U,
        3U, 4U, 6U, 7U,
        1U, 3U, 4U, 6U
    };
    GUCEF::vector< UInt32 > indices( rawTets, rawTets + 20U );
    InitializeTetMesh( verts, invMasses, indices );
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::InitializeTetMesh( const GUCEF::vector< TVector3 >& vertices,
                                                      const GUCEF::vector< T >& invMasses,
                                                      const GUCEF::vector< UInt32 >& tetIndices )
{
    Clear();
    if ( vertices.size() < 4U || tetIndices.size() < 4U )
        return;

    m_positions = vertices;
    m_prevPositions = vertices;
    m_velocities.resize( vertices.size(), TVector3() );
    m_invMasses.resize( vertices.size(), TMathTraits::One() );
    for ( size_t i = 0; i < vertices.size() && i < invMasses.size(); ++i )
        m_invMasses[ i ] = invMasses[ i ];
    m_restInvMasses = m_invMasses;

    const T zero = TMathTraits::Zero();
    const T oneSixth = TMathTraits::One() / TMathTraits::FromInt32( 6 );
    const size_t tetCount = tetIndices.size() / 4U;
    m_tets.reserve( tetCount );

    for ( size_t t = 0; t < tetCount; ++t )
    {
        UInt32 v0 = tetIndices[ t * 4U + 0U ];
        UInt32 v1 = tetIndices[ t * 4U + 1U ];
        UInt32 v2 = tetIndices[ t * 4U + 2U ];
        UInt32 v3 = tetIndices[ t * 4U + 3U ];
        if ( v0 >= vertices.size() || v1 >= vertices.size() || v2 >= vertices.size() || v3 >= vertices.size() )
            continue;

        SMat3 dm = SMat3::FromColumns( m_positions[ v1 ] - m_positions[ v0 ],
                                       m_positions[ v2 ] - m_positions[ v0 ],
                                       m_positions[ v3 ] - m_positions[ v0 ] );
        T det = SMat3::Det( dm );
        if ( det < zero )
        {
            const UInt32 tmp = v2;
            v2 = v3;
            v3 = tmp;
            dm = SMat3::FromColumns( m_positions[ v1 ] - m_positions[ v0 ],
                                     m_positions[ v2 ] - m_positions[ v0 ],
                                     m_positions[ v3 ] - m_positions[ v0 ] );
            det = SMat3::Det( dm );
        }
        SMat3 dmInv;
        if ( det <= TKind::FromFloat64( 1e-6 ) || !SMat3::Inverse( dm, dmInv ) )
            continue;

        STetRecord rec;
        rec.v[ 0 ] = v0;
        rec.v[ 1 ] = v1;
        rec.v[ 2 ] = v2;
        rec.v[ 3 ] = v3;
        rec.dmInv = dmInv;
        rec.fpInv = SMat3::Identity();
        rec.restVolume = det * oneSixth;
        rec.lambdaDev = zero;
        rec.lambdaHyd = zero;
        rec.plasticAmount = zero;
        rec.color = 0U;
        m_restTotalVolume += rec.restVolume;
        m_tets.push_back( rec );
    }

    BuildTetColors();
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::BuildTetColors( void )
{
    GUCEF::vector< UInt32 > vertColorMask( m_positions.size(), 0U );
    m_tetColorCount = 0U;
    for ( size_t i = 0; i < m_tets.size(); ++i )
    {
        STetRecord& tet = m_tets[ i ];
        const UInt32 used = vertColorMask[ tet.v[ 0 ] ] | vertColorMask[ tet.v[ 1 ] ]
                          | vertColorMask[ tet.v[ 2 ] ] | vertColorMask[ tet.v[ 3 ] ];
        UInt32 color = 0U;
        while ( color < 31U && ( used & ( 1U << color ) ) != 0U )
            ++color;
        tet.color = color;
        for ( UInt32 k = 0U; k < 4U; ++k )
            vertColorMask[ tet.v[ k ] ] |= ( 1U << color );
        if ( color + 1U > m_tetColorCount )
            m_tetColorCount = color + 1U;
    }

    m_tetOrder.clear();
    m_tetOrder.reserve( m_tets.size() );
    for ( UInt32 c = 0U; c < m_tetColorCount; ++c )
    {
        for ( size_t i = 0; i < m_tets.size(); ++i )
        {
            if ( m_tets[ i ].color == c )
                m_tetOrder.push_back( static_cast< UInt32 >( i ) );
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::PinVertex( UInt32 vertexIdx, bool pinned )
{
    if ( vertexIdx >= m_invMasses.size() )
        return;
    m_invMasses[ vertexIdx ] = pinned ? TMathTraits::Zero() : m_restInvMasses[ vertexIdx ];
    if ( pinned )
        m_velocities[ vertexIdx ] = TVector3();
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::AddColliderProxy( const TColliderProxy& proxy )
{
    m_colliders.push_back( proxy );
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::ClearColliderProxies( void )
{
    m_colliders.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::ApplyTetGradientStep( STetRecord& tet,
                                                         const TVector3& g0,
                                                         const TVector3& g1,
                                                         const TVector3& g2,
                                                         const TVector3& g3,
                                                         const T& constraintVal,
                                                         const T& alphaTilde,
                                                         T& lambdaInOut,
                                                         const T& maxVertDisp )
{
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T w0 = m_invMasses[ tet.v[ 0 ] ];
    const T w1 = m_invMasses[ tet.v[ 1 ] ];
    const T w2 = m_invMasses[ tet.v[ 2 ] ];
    const T w3 = m_invMasses[ tet.v[ 3 ] ];

    const T denom = w0 * g0.GetSquaredLength()
                  + w1 * g1.GetSquaredLength()
                  + w2 * g2.GetSquaredLength()
                  + w3 * g3.GetSquaredLength()
                  + alphaTilde;
    if ( denom <= eps )
        return;

    const T dLambda = ( -constraintVal - alphaTilde * lambdaInOut ) / denom;
    lambdaInOut += dLambda;

    const TVector3 grads[ 4 ] = { g0, g1, g2, g3 };
    const T ws[ 4 ] = { w0, w1, w2, w3 };
    for ( UInt32 k = 0U; k < 4U; ++k )
    {
        if ( ws[ k ] <= zero )
            continue;
        TVector3 dx = grads[ k ] * ( ws[ k ] * dLambda );
        const T dxLenSq = dx.GetSquaredLength();
        if ( dxLenSq > maxVertDisp * maxVertDisp )
        {
            const T dxLen = TMathTraits::Sqrt( dxLenSq );
            if ( dxLen > eps )
                dx = dx * ( maxVertDisp / dxLen );
        }
        m_positions[ tet.v[ k ] ] += dx;
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::SolveTetNeoHookean( STetRecord& tet, const T& mu, const T& lambdaLame, const T& dt )
{
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    const T charLen = SSoftBodyHelpers::CubeRootSafe( tet.restVolume );
    const T maxDisp = charLen * TKind::FromFloat64( 0.25 );
    const SMat3 qEff = SMat3::Mul( tet.dmInv, tet.fpInv );

    /* Hydrostatic (volume) constraint: C_H = det(F) - (1 + mu / lambdaLame) */
    if ( lambdaLame > eps && tet.restVolume > eps )
    {
        const SMat3 ds = SMat3::FromColumns( m_positions[ tet.v[ 1 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 2 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 3 ] ] - m_positions[ tet.v[ 0 ] ] );
        const SMat3 f = SMat3::Mul( ds, qEff );
        const T restOffset = mu / lambdaLame;
        const T cH = SMat3::Det( f ) - ( one + restOffset );
        const SMat3 pH = SMat3::Cofactor( f );
        const SMat3 gMat = SMat3::MulTransposeB( pH, qEff );
        const TVector3 g0 = -( gMat.c0 + gMat.c1 + gMat.c2 );
        const T alphaH = TSolver::ComputeAlphaTilde( one / ( lambdaLame * tet.restVolume ), dt );
        ApplyTetGradientStep( tet, g0, gMat.c0, gMat.c1, gMat.c2, cH, alphaH, tet.lambdaHyd, maxDisp );
    }

    /* Deviatoric (shape) constraint: C_D = ||F||_F */
    if ( mu > eps && tet.restVolume > eps )
    {
        const SMat3 ds = SMat3::FromColumns( m_positions[ tet.v[ 1 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 2 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 3 ] ] - m_positions[ tet.v[ 0 ] ] );
        const SMat3 f = SMat3::Mul( ds, qEff );
        const T frobSq = SMat3::FrobNormSq( f );
        const T cD = TMathTraits::Sqrt( frobSq );
        if ( cD > eps )
        {
            const SMat3 pD = SMat3::Scale( f, one / cD );
            const SMat3 gMat = SMat3::MulTransposeB( pD, qEff );
            const TVector3 g0 = -( gMat.c0 + gMat.c1 + gMat.c2 );
            const T alphaD = TSolver::ComputeAlphaTilde( one / ( mu * tet.restVolume ), dt );
            ApplyTetGradientStep( tet, g0, gMat.c0, gMat.c1, gMat.c2, cD, alphaD, tet.lambdaDev, maxDisp );
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::SolveTetStvk( STetRecord& tet, const T& mu, const T& lambdaLame, const T& dt )
{
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-5 );
    const T charLen = SSoftBodyHelpers::CubeRootSafe( tet.restVolume );
    const T maxDisp = charLen * TKind::FromFloat64( 0.25 );
    const SMat3 qEff = SMat3::Mul( tet.dmInv, tet.fpInv );
    const SMat3 ident = SMat3::Identity();

    const SMat3 ds = SMat3::FromColumns( m_positions[ tet.v[ 1 ] ] - m_positions[ tet.v[ 0 ] ],
                                         m_positions[ tet.v[ 2 ] ] - m_positions[ tet.v[ 0 ] ],
                                         m_positions[ tet.v[ 3 ] ] - m_positions[ tet.v[ 0 ] ] );
    const SMat3 f = SMat3::Mul( ds, qEff );

    /* Inversion protection hydrostatic fallback */
    const T detF = SMat3::Det( f );
    if ( detF < TKind::FromFloat64( 0.25 ) && lambdaLame > eps && tet.restVolume > eps )
    {
        const T cVol = detF - one;
        const SMat3 pVol = SMat3::Cofactor( f );
        const SMat3 gMat = SMat3::MulTransposeB( pVol, qEff );
        const TVector3 g0 = -( gMat.c0 + gMat.c1 + gMat.c2 );
        const T alphaVol = TSolver::ComputeAlphaTilde( one / ( lambdaLame * tet.restVolume ), dt );
        ApplyTetGradientStep( tet, g0, gMat.c0, gMat.c1, gMat.c2, cVol, alphaVol, tet.lambdaHyd, maxDisp );
        return;
    }

    /* Green-Lagrange strain E = 0.5 * (F^T * F - I) */
    const SMat3 ftF = SMat3::MulTransposeA( f, f );
    const SMat3 eGL = SMat3::Scale( SMat3::Add( ftF, SMat3::Scale( ident, -one ) ), half );
    const T trE = SMat3::Trace( eGL );
    const T wEnergy = mu * SMat3::FrobNormSq( eGL ) + half * lambdaLame * trE * trE;
    if ( wEnergy > eps && tet.restVolume > eps )
    {
        /* Normalized PK1 stress gradient (scale by 1 / (E_scale) to keep Q32.32 magnitudes small) */
        const T normScale = ( mu + lambdaLame > eps ) ? ( mu + lambdaLame ) : one;
        const T muN = mu / normScale;
        const T lamN = lambdaLame / normScale;
        const T wNorm = muN * SMat3::FrobNormSq( eGL ) + half * lamN * trE * trE;
        const T cStvk = TMathTraits::Sqrt( two * wNorm );
        if ( cStvk > eps )
        {
            const SMat3 stress = SMat3::Add( SMat3::Scale( eGL, two * muN ), SMat3::Scale( ident, lamN * trE ) );
            const SMat3 pk1 = SMat3::Mul( f, stress );
            const SMat3 gradF = SMat3::Scale( pk1, one / cStvk );
            const SMat3 gMat = SMat3::MulTransposeB( gradF, qEff );
            const TVector3 g0 = -( gMat.c0 + gMat.c1 + gMat.c2 );
            const T alphaS = TSolver::ComputeAlphaTilde( one / ( normScale * tet.restVolume ), dt );
            ApplyTetGradientStep( tet, g0, gMat.c0, gMat.c1, gMat.c2, cStvk, alphaS, tet.lambdaDev, maxDisp );
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::UpdateTetPlasticity( STetRecord& tet )
{
    if ( tet.plasticAmount >= m_desc.m_maxPlasticity )
        return;

    const T one = TMathTraits::One();
    const T half = TKind::FromFloat64( 0.5 );
    const T oneThird = one / TMathTraits::FromInt32( 3 );
    const T eps = TKind::FromFloat64( 1e-5 );
    const SMat3 ident = SMat3::Identity();

    const SMat3 qEff = SMat3::Mul( tet.dmInv, tet.fpInv );
    const SMat3 ds = SMat3::FromColumns( m_positions[ tet.v[ 1 ] ] - m_positions[ tet.v[ 0 ] ],
                                         m_positions[ tet.v[ 2 ] ] - m_positions[ tet.v[ 0 ] ],
                                         m_positions[ tet.v[ 3 ] ] - m_positions[ tet.v[ 0 ] ] );
    const SMat3 f = SMat3::Mul( ds, qEff );

    /* Rotation-invariant Green-Lagrange deviatoric strain (pure rigid rotation -> E_gl = 0 -> zero plasticity!) */
    const SMat3 ftF = SMat3::MulTransposeA( f, f );
    const SMat3 eGL = SMat3::Scale( SMat3::Add( ftF, SMat3::Scale( ident, -one ) ), half );
    const T trE = SMat3::Trace( eGL );
    const SMat3 eDev = SMat3::Add( eGL, SMat3::Scale( ident, -trE * oneThird ) );
    const T vmSq = ( TMathTraits::FromInt32( 2 ) * oneThird ) * SMat3::FrobNormSq( eDev );
    if ( vmSq <= eps * eps )
        return;
    const T vmStrain = TMathTraits::Sqrt( vmSq );
    if ( vmStrain <= m_desc.m_yieldThreshold )
        return;

    const T excess = vmStrain - m_desc.m_yieldThreshold;
    const T alpha = TSolver::ClampScalar( m_desc.m_creepRate * excess / vmStrain, TMathTraits::Zero(), TKind::FromFloat64( 0.25 ) );
    SMat3 sStep = SMat3::Add( ident, SMat3::Scale( eDev, alpha ) );
    const T detS = SMat3::Det( sStep );
    if ( detS <= TKind::FromFloat64( 0.2 ) )
        return;
    const T invCbrt = one / SSoftBodyHelpers::CubeRootSafe( detS );
    sStep = SMat3::Scale( sStep, invCbrt );

    SMat3 sStepInv;
    if ( !SMat3::Inverse( sStep, sStepInv ) )
        return;

    tet.fpInv = SMat3::Mul( tet.fpInv, sStepInv );
    tet.plasticAmount += alpha * excess;
    if ( tet.plasticAmount > m_desc.m_maxPlasticity )
        tet.plasticAmount = m_desc.m_maxPlasticity;
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::Step( const T& dt,
                                         TWorld* world,
                                         const TForceFieldManager* forceFields )
{
    const size_t vertCount = m_positions.size();
    if ( vertCount == 0U || m_tets.empty() || dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const UInt32 subSteps = ( m_desc.m_subSteps > 0U ) ? m_desc.m_subSteps : 1U;
    const UInt32 iters = ( m_desc.m_solverIterations > 0U ) ? m_desc.m_solverIterations : 1U;
    const T h = dt / TMathTraits::FromInt32( static_cast< Int32 >( subSteps ) );
    const T dampFactor = TSolver::ClampScalar( one - m_desc.m_damping, zero, one );

    const T nu = TSolver::ClampScalar( m_desc.m_poissonsRatio, TKind::FromFloat64( 0.01 ), TKind::FromFloat64( 0.48 ) );
    const T mu = m_desc.m_youngsModulus / ( two * ( one + nu ) );
    const T lambdaLame = ( m_desc.m_youngsModulus * nu ) / ( ( one + nu ) * ( one - two * nu ) );

    m_solver.ClearRigidImpulses();
    if ( world != GUCEF_NULL )
    {
        for ( size_t c = 0; c < m_colliders.size(); ++c )
            TSolver::SyncProxyFromWorld( *world, m_colliders[ c ] );
    }

    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        /* Step 1: Predict vertex positions */
        for ( size_t i = 0; i < vertCount; ++i )
        {
            m_prevPositions[ i ] = m_positions[ i ];
            if ( m_invMasses[ i ] <= zero )
                continue;
            TVector3 accel = m_desc.m_gravity;
            if ( forceFields != GUCEF_NULL )
            {
                SPhysicsForceFieldSample< T > sample;
                forceFields->EvaluateAtPoint( TPosVector3( static_cast< TPosition >( m_positions[ i ].x ),
                                                           static_cast< TPosition >( m_positions[ i ].y ),
                                                           static_cast< TPosition >( m_positions[ i ].z ) ),
                                              m_velocities[ i ],
                                              m_desc.m_layerMask,
                                              sample );
                if ( sample.hasGravityOverride )
                    accel = sample.gravityOverride;
                accel += sample.force * m_invMasses[ i ];
            }
            m_velocities[ i ] += accel * h;
            m_positions[ i ] += m_velocities[ i ] * h;
        }

        /* Step 2: Reset Lagrange multipliers */
        for ( size_t t = 0; t < m_tets.size(); ++t )
        {
            m_tets[ t ].lambdaDev = zero;
            m_tets[ t ].lambdaHyd = zero;
        }

        /* Step 3: Vertex-disjoint coloured XPBD FEM solve */
        for ( UInt32 iter = 0U; iter < iters; ++iter )
        {
            for ( size_t o = 0; o < m_tetOrder.size(); ++o )
            {
                STetRecord& tet = m_tets[ m_tetOrder[ o ] ];
                if ( PHYSICSSOFTBODY_STVK == m_desc.m_model )
                    SolveTetStvk( tet, mu, lambdaLame, h );
                else
                    SolveTetNeoHookean( tet, mu, lambdaLame, h );
            }
        }

        /* Step 4: Optional rotation-invariant plastic yield update */
        if ( m_desc.m_enablePlasticity )
        {
            for ( size_t t = 0; t < m_tets.size(); ++t )
                UpdateTetPlasticity( m_tets[ t ] );
        }

        /* Step 5: Rigid proxy contacts with two-way coupling */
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

        /* Step 6: Update velocities */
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
CTPhysicsSoftBody< T, TPosition >::GetVertexPosition( UInt32 vertexIdx ) const
{
    if ( vertexIdx >= m_positions.size() )
        return TVector3();
    return m_positions[ vertexIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::SetVertexPosition( UInt32 vertexIdx, const TVector3& pos )
{
    if ( vertexIdx >= m_positions.size() )
        return;
    m_positions[ vertexIdx ] = pos;
    m_prevPositions[ vertexIdx ] = pos;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsSoftBody< T, TPosition >::GetVertexVelocity( UInt32 vertexIdx ) const
{
    if ( vertexIdx >= m_velocities.size() )
        return TVector3();
    return m_velocities[ vertexIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsSoftBody< T, TPosition >::SetVertexVelocity( UInt32 vertexIdx, const TVector3& vel )
{
    if ( vertexIdx >= m_velocities.size() )
        return;
    m_velocities[ vertexIdx ] = vel;
}

template < typename T, typename TPosition >
T
CTPhysicsSoftBody< T, TPosition >::ComputeTotalVolume( void ) const
{
    const T oneSixth = TMathTraits::One() / TMathTraits::FromInt32( 6 );
    T vol = TMathTraits::Zero();
    for ( size_t t = 0; t < m_tets.size(); ++t )
    {
        const STetRecord& tet = m_tets[ t ];
        const SMat3 ds = SMat3::FromColumns( m_positions[ tet.v[ 1 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 2 ] ] - m_positions[ tet.v[ 0 ] ],
                                             m_positions[ tet.v[ 3 ] ] - m_positions[ tet.v[ 0 ] ] );
        vol += SMat3::Det( ds ) * oneSixth;
    }
    return vol;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsSoftBody< T, TPosition >::ComputeCenterOfMass( void ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    T totalM = zero;
    TVector3 sum;
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        if ( m_restInvMasses[ i ] <= zero )
            continue;
        const T m = one / m_restInvMasses[ i ];
        totalM += m;
        sum += m_positions[ i ] * m;
    }
    if ( totalM <= zero )
        return TVector3();
    return sum / totalM;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsSoftBody< T, TPosition >::ComputeTotalLinearMomentum( void ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    TVector3 p;
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        if ( m_invMasses[ i ] <= zero )
            continue;
        p += m_velocities[ i ] * ( one / m_invMasses[ i ] );
    }
    return p;
}

template < typename T, typename TPosition >
T
CTPhysicsSoftBody< T, TPosition >::GetTetPlasticAmount( UInt32 tetIdx ) const
{
    if ( tetIdx >= m_tets.size() )
        return TMathTraits::Zero();
    return m_tets[ tetIdx ].plasticAmount;
}

template < typename T, typename TPosition >
UInt64
CTPhysicsSoftBody< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( GetVertexCount() );
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        hasher.UpdateScalar( m_positions[ i ].x );
        hasher.UpdateScalar( m_positions[ i ].y );
        hasher.UpdateScalar( m_positions[ i ].z );
    }
    for ( size_t t = 0; t < m_tets.size(); ++t )
        hasher.UpdateScalar( m_tets[ t ].plasticAmount );
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
