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

#ifndef GUCEF_MATH_SIMD_CONFIG_H
#include "gucefMATH_simd_config.h"
#define GUCEF_MATH_SIMD_CONFIG_H
#endif /* GUCEF_MATH_SIMD_CONFIG_H ? */

#if GUCEF_MATH_SIMD_HAVE_SSE2
  #include <emmintrin.h>
#endif

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#include "gucefPHYSICS_CTContactSolverWide.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL SCALAR & SSE2 HELPERS                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Helper class encapsulating exact scalar & non-FMA SSE2 lane math */
class CContactSolverWideImpl
{
    public:

    template < typename T, typename TPosition >
    static void SolveScalarOne( typename CTContactSolverWide< T, TPosition >::SConstraintRef& c,
                                const T& subStepDt,
                                const T& linearSlop,
                                const T& maxPushVel,
                                const T& biasRate,
                                const T& massScale,
                                const T& impulseScale,
                                bool useBias )
    {
        typedef MATH::CTNumericTraits< T > TMathTraits;
        typedef MATH::CTVector3D< T > TVector3;
        typedef typename CTContactSolverWide< T, TPosition >::SPointRef SPointRef;
        const T zero = TMathTraits::Zero();

        for ( UInt32 p = 0; p < c.pointCount; ++p )
        {
            SPointRef& pp = c.points[ p ];
            const TVector3 dpRel = ( c.dPosB + c.dAngB.Cross( *pp.rB ) ) - ( c.dPosA + c.dAngA.Cross( *pp.rA ) );
            const T sep = pp.baseSeparation + dpRel.Dot( c.normal );

            const TVector3 dv = ( c.vB + c.wB.Cross( *pp.rB ) ) - ( c.vA + c.wA.Cross( *pp.rA ) );
            const T vn = dv.Dot( c.normal );

            T deltaImp = zero;
            if ( sep > zero )
            {
                const T specBias = ( subStepDt > zero ) ? ( sep / subStepDt ) : zero;
                deltaImp = -pp.normalMass * ( vn + specBias );
            }
            else if ( useBias )
            {
                const T sepEff = sep + linearSlop;
                T bias = zero;
                if ( sepEff < zero )
                {
                    bias = biasRate * sepEff;
                    if ( bias < -maxPushVel )
                        bias = -maxPushVel;
                }
                deltaImp = -pp.normalMass * massScale * ( vn + bias ) - impulseScale * ( *pp.normalImpulse );
            }
            else
            {
                deltaImp = -pp.normalMass * vn;
            }

            const T oldImp = *pp.normalImpulse;
            T newImp = oldImp + deltaImp;
            if ( newImp < zero ) newImp = zero;
            deltaImp = newImp - oldImp;
            *pp.normalImpulse = newImp;
            if ( newImp > *pp.maxNormalImpulse )
                *pp.maxNormalImpulse = newImp;
            if ( useBias )
                *pp.totalNormalImpulse += deltaImp;

            const TVector3 P = c.normal * deltaImp;
            if ( c.dynA )
            {
                c.vA -= TVector3( P.x * c.invMassA.x, P.y * c.invMassA.y, P.z * c.invMassA.z );
                c.wA -= c.invInertiaA * pp.rA->Cross( P );
            }
            if ( c.dynB )
            {
                c.vB += TVector3( P.x * c.invMassB.x, P.y * c.invMassB.y, P.z * c.invMassB.z );
                c.wB += c.invInertiaB * pp.rB->Cross( P );
            }
        }

        if ( c.friction > zero )
        {
            for ( UInt32 p = 0; p < c.pointCount; ++p )
            {
                SPointRef& pp = c.points[ p ];
                const T maxFric = c.friction * ( *pp.normalImpulse );
                const TVector3 dv = ( c.vB + c.wB.Cross( *pp.rB ) ) - ( c.vA + c.wA.Cross( *pp.rA ) ) - c.surfaceVelocity;
                const T vt1 = dv.Dot( c.tangent1 );
                const T vt2 = dv.Dot( c.tangent2 );

                const T old1 = *pp.tangentImpulse1;
                const T old2 = *pp.tangentImpulse2;
                T new1 = old1 - pp.tangentMass1 * vt1;
                T new2 = old2 - pp.tangentMass2 * vt2;

                const T magSq = new1 * new1 + new2 * new2;
                const T maxSq = maxFric * maxFric;
                if ( magSq > maxSq && magSq > zero )
                {
                    const T scale = maxFric / TMathTraits::Sqrt( magSq );
                    new1 *= scale;
                    new2 *= scale;
                }

                const T d1 = new1 - old1;
                const T d2 = new2 - old2;
                *pp.tangentImpulse1 = new1;
                *pp.tangentImpulse2 = new2;
                if ( useBias )
                {
                    *pp.totalTangentImpulse1 += d1;
                    *pp.totalTangentImpulse2 += d2;
                }

                const TVector3 P = c.tangent1 * d1 + c.tangent2 * d2;
                if ( c.dynA )
                {
                    c.vA -= TVector3( P.x * c.invMassA.x, P.y * c.invMassA.y, P.z * c.invMassA.z );
                    c.wA -= c.invInertiaA * pp.rA->Cross( P );
                }
                if ( c.dynB )
                {
                    c.vB += TVector3( P.x * c.invMassB.x, P.y * c.invMassB.y, P.z * c.invMassB.z );
                    c.wB += c.invInertiaB * pp.rB->Cross( P );
                }
            }
        }

        if ( c.rollingResistance > zero && c.pointCount > 0U )
        {
            SPointRef& pp = c.points[ 0 ];
            const T maxRoll = c.rollingResistance * ( *pp.normalImpulse );
            const T relSpin = ( c.wB - c.wA ).Dot( c.normal );
            const T angDenom = c.normal.Dot( c.invInertiaA * c.normal ) + c.normal.Dot( c.invInertiaB * c.normal );
            if ( angDenom > CTPhysicsKindTraits< T >::FromFloat64( 1e-12 ) )
            {
                const T oldR = *pp.rollingImpulse;
                T newR = oldR - relSpin / angDenom;
                if ( newR > maxRoll ) newR = maxRoll;
                if ( newR < -maxRoll ) newR = -maxRoll;
                const T dR = newR - oldR;
                *pp.rollingImpulse = newR;
                const TVector3 L = c.normal * dR;
                if ( c.dynA ) c.wA -= c.invInertiaA * L;
                if ( c.dynB ) c.wB += c.invInertiaB * L;
            }
        }
    }

#if GUCEF_MATH_SIMD_HAVE_SSE2
    static GUCEF_PHYSICS_FORCE_INLINE __m128 Select( __m128 mask, __m128 a, __m128 b )
    {
        return _mm_or_ps( _mm_and_ps( mask, a ), _mm_andnot_ps( mask, b ) );
    }

    static GUCEF_PHYSICS_FORCE_INLINE __m128 Dot3( __m128 ax, __m128 ay, __m128 az,
                                                   __m128 bx, __m128 by, __m128 bz )
    {
        return _mm_add_ps( _mm_add_ps( _mm_mul_ps( ax, bx ), _mm_mul_ps( ay, by ) ), _mm_mul_ps( az, bz ) );
    }

    static GUCEF_PHYSICS_FORCE_INLINE void Cross( __m128 ax, __m128 ay, __m128 az,
                                                  __m128 bx, __m128 by, __m128 bz,
                                                  __m128& ox, __m128& oy, __m128& oz )
    {
        const __m128 sign = _mm_set1_ps( -0.0f );
        ox = _mm_add_ps( _mm_mul_ps( ay, bz ), _mm_mul_ps( _mm_xor_ps( az, sign ), by ) );
        oy = _mm_add_ps( _mm_mul_ps( az, bx ), _mm_mul_ps( _mm_xor_ps( ax, sign ), bz ) );
        oz = _mm_add_ps( _mm_mul_ps( ax, by ), _mm_mul_ps( _mm_xor_ps( ay, sign ), bx ) );
    }

    static GUCEF_PHYSICS_FORCE_INLINE void Mat3Mul( const __m128 m[ 9 ],
                                                    __m128 vx, __m128 vy, __m128 vz,
                                                    __m128& ox, __m128& oy, __m128& oz )
    {
        ox = _mm_add_ps( _mm_add_ps( _mm_mul_ps( m[ 0 ], vx ), _mm_mul_ps( m[ 3 ], vy ) ), _mm_mul_ps( m[ 6 ], vz ) );
        oy = _mm_add_ps( _mm_add_ps( _mm_mul_ps( m[ 1 ], vx ), _mm_mul_ps( m[ 4 ], vy ) ), _mm_mul_ps( m[ 7 ], vz ) );
        oz = _mm_add_ps( _mm_add_ps( _mm_mul_ps( m[ 2 ], vx ), _mm_mul_ps( m[ 5 ], vy ) ), _mm_mul_ps( m[ 8 ], vz ) );
    }

    template < typename TPosition >
    static void SolveBlock4Sse2( typename CTContactSolverWide< Float32, TPosition >::SConstraintRef lanes[ 4 ],
                                Float32 subStepDt,
                                Float32 linearSlop,
                                Float32 maxPushVel,
                                Float32 biasRate,
                                Float32 massScale,
                                Float32 impulseScale,
                                bool useBias )
    {
        const __m128 zero = _mm_setzero_ps();
        const __m128 sign = _mm_set1_ps( -0.0f );
        const __m128 dt4 = _mm_set1_ps( subStepDt );
        const __m128 slop4 = _mm_set1_ps( linearSlop );
        const __m128 negMaxPush4 = _mm_set1_ps( -maxPushVel );
        const __m128 biasRate4 = _mm_set1_ps( biasRate );
        const __m128 massScale4 = _mm_set1_ps( massScale );
        const __m128 impScale4 = _mm_set1_ps( impulseScale );
        const __m128 dtGtZero = _mm_cmpgt_ps( dt4, zero );

        __m128 vAx = _mm_set_ps( lanes[ 3 ].vA.x, lanes[ 2 ].vA.x, lanes[ 1 ].vA.x, lanes[ 0 ].vA.x );
        __m128 vAy = _mm_set_ps( lanes[ 3 ].vA.y, lanes[ 2 ].vA.y, lanes[ 1 ].vA.y, lanes[ 0 ].vA.y );
        __m128 vAz = _mm_set_ps( lanes[ 3 ].vA.z, lanes[ 2 ].vA.z, lanes[ 1 ].vA.z, lanes[ 0 ].vA.z );
        __m128 wAx = _mm_set_ps( lanes[ 3 ].wA.x, lanes[ 2 ].wA.x, lanes[ 1 ].wA.x, lanes[ 0 ].wA.x );
        __m128 wAy = _mm_set_ps( lanes[ 3 ].wA.y, lanes[ 2 ].wA.y, lanes[ 1 ].wA.y, lanes[ 0 ].wA.y );
        __m128 wAz = _mm_set_ps( lanes[ 3 ].wA.z, lanes[ 2 ].wA.z, lanes[ 1 ].wA.z, lanes[ 0 ].wA.z );

        __m128 vBx = _mm_set_ps( lanes[ 3 ].vB.x, lanes[ 2 ].vB.x, lanes[ 1 ].vB.x, lanes[ 0 ].vB.x );
        __m128 vBy = _mm_set_ps( lanes[ 3 ].vB.y, lanes[ 2 ].vB.y, lanes[ 1 ].vB.y, lanes[ 0 ].vB.y );
        __m128 vBz = _mm_set_ps( lanes[ 3 ].vB.z, lanes[ 2 ].vB.z, lanes[ 1 ].vB.z, lanes[ 0 ].vB.z );
        __m128 wBx = _mm_set_ps( lanes[ 3 ].wB.x, lanes[ 2 ].wB.x, lanes[ 1 ].wB.x, lanes[ 0 ].wB.x );
        __m128 wBy = _mm_set_ps( lanes[ 3 ].wB.y, lanes[ 2 ].wB.y, lanes[ 1 ].wB.y, lanes[ 0 ].wB.y );
        __m128 wBz = _mm_set_ps( lanes[ 3 ].wB.z, lanes[ 2 ].wB.z, lanes[ 1 ].wB.z, lanes[ 0 ].wB.z );

        const __m128 dPosAx = _mm_set_ps( lanes[ 3 ].dPosA.x, lanes[ 2 ].dPosA.x, lanes[ 1 ].dPosA.x, lanes[ 0 ].dPosA.x );
        const __m128 dPosAy = _mm_set_ps( lanes[ 3 ].dPosA.y, lanes[ 2 ].dPosA.y, lanes[ 1 ].dPosA.y, lanes[ 0 ].dPosA.y );
        const __m128 dPosAz = _mm_set_ps( lanes[ 3 ].dPosA.z, lanes[ 2 ].dPosA.z, lanes[ 1 ].dPosA.z, lanes[ 0 ].dPosA.z );
        const __m128 dAngAx = _mm_set_ps( lanes[ 3 ].dAngA.x, lanes[ 2 ].dAngA.x, lanes[ 1 ].dAngA.x, lanes[ 0 ].dAngA.x );
        const __m128 dAngAy = _mm_set_ps( lanes[ 3 ].dAngA.y, lanes[ 2 ].dAngA.y, lanes[ 1 ].dAngA.y, lanes[ 0 ].dAngA.y );
        const __m128 dAngAz = _mm_set_ps( lanes[ 3 ].dAngA.z, lanes[ 2 ].dAngA.z, lanes[ 1 ].dAngA.z, lanes[ 0 ].dAngA.z );

        const __m128 dPosBx = _mm_set_ps( lanes[ 3 ].dPosB.x, lanes[ 2 ].dPosB.x, lanes[ 1 ].dPosB.x, lanes[ 0 ].dPosB.x );
        const __m128 dPosBy = _mm_set_ps( lanes[ 3 ].dPosB.y, lanes[ 2 ].dPosB.y, lanes[ 1 ].dPosB.y, lanes[ 0 ].dPosB.y );
        const __m128 dPosBz = _mm_set_ps( lanes[ 3 ].dPosB.z, lanes[ 2 ].dPosB.z, lanes[ 1 ].dPosB.z, lanes[ 0 ].dPosB.z );
        const __m128 dAngBx = _mm_set_ps( lanes[ 3 ].dAngB.x, lanes[ 2 ].dAngB.x, lanes[ 1 ].dAngB.x, lanes[ 0 ].dAngB.x );
        const __m128 dAngBy = _mm_set_ps( lanes[ 3 ].dAngB.y, lanes[ 2 ].dAngB.y, lanes[ 1 ].dAngB.y, lanes[ 0 ].dAngB.y );
        const __m128 dAngBz = _mm_set_ps( lanes[ 3 ].dAngB.z, lanes[ 2 ].dAngB.z, lanes[ 1 ].dAngB.z, lanes[ 0 ].dAngB.z );

        const __m128 invMAx = _mm_set_ps( lanes[ 3 ].invMassA.x, lanes[ 2 ].invMassA.x, lanes[ 1 ].invMassA.x, lanes[ 0 ].invMassA.x );
        const __m128 invMAy = _mm_set_ps( lanes[ 3 ].invMassA.y, lanes[ 2 ].invMassA.y, lanes[ 1 ].invMassA.y, lanes[ 0 ].invMassA.y );
        const __m128 invMAz = _mm_set_ps( lanes[ 3 ].invMassA.z, lanes[ 2 ].invMassA.z, lanes[ 1 ].invMassA.z, lanes[ 0 ].invMassA.z );
        const __m128 invMBx = _mm_set_ps( lanes[ 3 ].invMassB.x, lanes[ 2 ].invMassB.x, lanes[ 1 ].invMassB.x, lanes[ 0 ].invMassB.x );
        const __m128 invMBy = _mm_set_ps( lanes[ 3 ].invMassB.y, lanes[ 2 ].invMassB.y, lanes[ 1 ].invMassB.y, lanes[ 0 ].invMassB.y );
        const __m128 invMBz = _mm_set_ps( lanes[ 3 ].invMassB.z, lanes[ 2 ].invMassB.z, lanes[ 1 ].invMassB.z, lanes[ 0 ].invMassB.z );

        __m128 invIA[ 9 ];
        __m128 invIB[ 9 ];
        for ( UInt32 k = 0; k < 9U; ++k )
        {
            invIA[ k ] = _mm_set_ps( lanes[ 3 ].invInertiaA.GetData()[ k ],
                                     lanes[ 2 ].invInertiaA.GetData()[ k ],
                                     lanes[ 1 ].invInertiaA.GetData()[ k ],
                                     lanes[ 0 ].invInertiaA.GetData()[ k ] );
            invIB[ k ] = _mm_set_ps( lanes[ 3 ].invInertiaB.GetData()[ k ],
                                     lanes[ 2 ].invInertiaB.GetData()[ k ],
                                     lanes[ 1 ].invInertiaB.GetData()[ k ],
                                     lanes[ 0 ].invInertiaB.GetData()[ k ] );
        }

        const __m128 nx = _mm_set_ps( lanes[ 3 ].normal.x, lanes[ 2 ].normal.x, lanes[ 1 ].normal.x, lanes[ 0 ].normal.x );
        const __m128 ny = _mm_set_ps( lanes[ 3 ].normal.y, lanes[ 2 ].normal.y, lanes[ 1 ].normal.y, lanes[ 0 ].normal.y );
        const __m128 nz = _mm_set_ps( lanes[ 3 ].normal.z, lanes[ 2 ].normal.z, lanes[ 1 ].normal.z, lanes[ 0 ].normal.z );

        const __m128 t1x = _mm_set_ps( lanes[ 3 ].tangent1.x, lanes[ 2 ].tangent1.x, lanes[ 1 ].tangent1.x, lanes[ 0 ].tangent1.x );
        const __m128 t1y = _mm_set_ps( lanes[ 3 ].tangent1.y, lanes[ 2 ].tangent1.y, lanes[ 1 ].tangent1.y, lanes[ 0 ].tangent1.y );
        const __m128 t1z = _mm_set_ps( lanes[ 3 ].tangent1.z, lanes[ 2 ].tangent1.z, lanes[ 1 ].tangent1.z, lanes[ 0 ].tangent1.z );

        const __m128 t2x = _mm_set_ps( lanes[ 3 ].tangent2.x, lanes[ 2 ].tangent2.x, lanes[ 1 ].tangent2.x, lanes[ 0 ].tangent2.x );
        const __m128 t2y = _mm_set_ps( lanes[ 3 ].tangent2.y, lanes[ 2 ].tangent2.y, lanes[ 1 ].tangent2.y, lanes[ 0 ].tangent2.y );
        const __m128 t2z = _mm_set_ps( lanes[ 3 ].tangent2.z, lanes[ 2 ].tangent2.z, lanes[ 1 ].tangent2.z, lanes[ 0 ].tangent2.z );

        const __m128 svx = _mm_set_ps( lanes[ 3 ].surfaceVelocity.x, lanes[ 2 ].surfaceVelocity.x, lanes[ 1 ].surfaceVelocity.x, lanes[ 0 ].surfaceVelocity.x );
        const __m128 svy = _mm_set_ps( lanes[ 3 ].surfaceVelocity.y, lanes[ 2 ].surfaceVelocity.y, lanes[ 1 ].surfaceVelocity.y, lanes[ 0 ].surfaceVelocity.y );
        const __m128 svz = _mm_set_ps( lanes[ 3 ].surfaceVelocity.z, lanes[ 2 ].surfaceVelocity.z, lanes[ 1 ].surfaceVelocity.z, lanes[ 0 ].surfaceVelocity.z );

        const __m128 fric4 = _mm_set_ps( lanes[ 3 ].friction, lanes[ 2 ].friction, lanes[ 1 ].friction, lanes[ 0 ].friction );
        const __m128 roll4 = _mm_set_ps( lanes[ 3 ].rollingResistance, lanes[ 2 ].rollingResistance, lanes[ 1 ].rollingResistance, lanes[ 0 ].rollingResistance );

        const __m128 dynAMask = _mm_castsi128_ps( _mm_set_epi32( lanes[ 3 ].dynA ? -1 : 0, lanes[ 2 ].dynA ? -1 : 0, lanes[ 1 ].dynA ? -1 : 0, lanes[ 0 ].dynA ? -1 : 0 ) );
        const __m128 dynBMask = _mm_castsi128_ps( _mm_set_epi32( lanes[ 3 ].dynB ? -1 : 0, lanes[ 2 ].dynB ? -1 : 0, lanes[ 1 ].dynB ? -1 : 0, lanes[ 0 ].dynB ? -1 : 0 ) );

        UInt32 maxPts = 0U;
        for ( UInt32 l = 0; l < 4U; ++l )
            if ( lanes[ l ].pointCount > maxPts ) maxPts = lanes[ l ].pointCount;
        if ( maxPts > 4U ) maxPts = 4U;

        const __m128i ptCounts = _mm_set_epi32( static_cast< Int32 >( lanes[ 3 ].pointCount ),
                                                static_cast< Int32 >( lanes[ 2 ].pointCount ),
                                                static_cast< Int32 >( lanes[ 1 ].pointCount ),
                                                static_cast< Int32 >( lanes[ 0 ].pointCount ) );

        /* Normal impulse pass */
        for ( UInt32 p = 0; p < maxPts; ++p )
        {
            const __m128 act = _mm_castsi128_ps( _mm_cmpgt_epi32( ptCounts, _mm_set1_epi32( static_cast< Int32 >( p ) ) ) );

            Float32 rAxArr[ 4 ] = { 0, 0, 0, 0 }, rAyArr[ 4 ] = { 0, 0, 0, 0 }, rAzArr[ 4 ] = { 0, 0, 0, 0 };
            Float32 rBxArr[ 4 ] = { 0, 0, 0, 0 }, rByArr[ 4 ] = { 0, 0, 0, 0 }, rBzArr[ 4 ] = { 0, 0, 0, 0 };
            Float32 sepArr[ 4 ] = { 0, 0, 0, 0 }, nmArr[ 4 ] = { 0, 0, 0, 0 }, impArr[ 4 ] = { 0, 0, 0, 0 };
            Float32 maxImpArr[ 4 ] = { 0, 0, 0, 0 }, totImpArr[ 4 ] = { 0, 0, 0, 0 };

            for ( UInt32 l = 0; l < 4U; ++l )
            {
                if ( p < lanes[ l ].pointCount )
                {
                    rAxArr[ l ] = lanes[ l ].points[ p ].rA->x; rAyArr[ l ] = lanes[ l ].points[ p ].rA->y; rAzArr[ l ] = lanes[ l ].points[ p ].rA->z;
                    rBxArr[ l ] = lanes[ l ].points[ p ].rB->x; rByArr[ l ] = lanes[ l ].points[ p ].rB->y; rBzArr[ l ] = lanes[ l ].points[ p ].rB->z;
                    sepArr[ l ] = lanes[ l ].points[ p ].baseSeparation;
                    nmArr[ l ] = lanes[ l ].points[ p ].normalMass;
                    impArr[ l ] = *lanes[ l ].points[ p ].normalImpulse;
                    maxImpArr[ l ] = *lanes[ l ].points[ p ].maxNormalImpulse;
                    totImpArr[ l ] = *lanes[ l ].points[ p ].totalNormalImpulse;
                }
            }

            const __m128 rAx = _mm_loadu_ps( rAxArr ); const __m128 rAy = _mm_loadu_ps( rAyArr ); const __m128 rAz = _mm_loadu_ps( rAzArr );
            const __m128 rBx = _mm_loadu_ps( rBxArr ); const __m128 rBy = _mm_loadu_ps( rByArr ); const __m128 rBz = _mm_loadu_ps( rBzArr );
            const __m128 baseSep = _mm_loadu_ps( sepArr );
            const __m128 normalMass = _mm_loadu_ps( nmArr );
            const __m128 oldImp = _mm_loadu_ps( impArr );

            __m128 cBx, cBy, cBz, cAx, cAy, cAz;
            Cross( dAngBx, dAngBy, dAngBz, rBx, rBy, rBz, cBx, cBy, cBz );
            Cross( dAngAx, dAngAy, dAngAz, rAx, rAy, rAz, cAx, cAy, cAz );
            const __m128 sep = _mm_add_ps( baseSep, Dot3(
                _mm_sub_ps( _mm_add_ps( dPosBx, cBx ), _mm_add_ps( dPosAx, cAx ) ),
                _mm_sub_ps( _mm_add_ps( dPosBy, cBy ), _mm_add_ps( dPosAy, cAy ) ),
                _mm_sub_ps( _mm_add_ps( dPosBz, cBz ), _mm_add_ps( dPosAz, cAz ) ),
                nx, ny, nz ) );

            __m128 wBrx, wBry, wBrz, wArx, wAry, wArz;
            Cross( wBx, wBy, wBz, rBx, rBy, rBz, wBrx, wBry, wBrz );
            Cross( wAx, wAy, wAz, rAx, rAy, rAz, wArx, wAry, wArz );
            const __m128 vn = Dot3(
                _mm_sub_ps( _mm_add_ps( vBx, wBrx ), _mm_add_ps( vAx, wArx ) ),
                _mm_sub_ps( _mm_add_ps( vBy, wBry ), _mm_add_ps( vAy, wAry ) ),
                _mm_sub_ps( _mm_add_ps( vBz, wBrz ), _mm_add_ps( vAz, wArz ) ),
                nx, ny, nz );

            const __m128 negNm = _mm_xor_ps( normalMass, sign );
            const __m128 sepGt0 = _mm_cmpgt_ps( sep, zero );
            const __m128 specBias = _mm_and_ps( dtGtZero, _mm_div_ps( sep, dt4 ) );
            const __m128 deltaSpec = _mm_mul_ps( negNm, _mm_add_ps( vn, specBias ) );

            __m128 deltaNonSpec;
            if ( useBias )
            {
                const __m128 sepEff = _mm_add_ps( sep, slop4 );
                const __m128 sepEffLt0 = _mm_cmplt_ps( sepEff, zero );
                __m128 bias = _mm_mul_ps( biasRate4, sepEff );
                bias = _mm_max_ps( bias, negMaxPush4 );
                bias = _mm_and_ps( sepEffLt0, bias );
                deltaNonSpec = _mm_sub_ps( _mm_mul_ps( _mm_mul_ps( negNm, massScale4 ), _mm_add_ps( vn, bias ) ),
                                           _mm_mul_ps( impScale4, oldImp ) );
            }
            else
            {
                deltaNonSpec = _mm_mul_ps( negNm, vn );
            }

            __m128 deltaImp = Select( sepGt0, deltaSpec, deltaNonSpec );
            __m128 newImp = _mm_max_ps( zero, _mm_add_ps( oldImp, deltaImp ) );
            deltaImp = _mm_sub_ps( newImp, oldImp );

            __m128 maxImp = _mm_max_ps( _mm_loadu_ps( maxImpArr ), newImp );
            __m128 totImp = _mm_loadu_ps( totImpArr );
            if ( useBias )
                totImp = _mm_add_ps( totImp, deltaImp );

            _mm_storeu_ps( impArr, newImp );
            _mm_storeu_ps( maxImpArr, maxImp );
            _mm_storeu_ps( totImpArr, totImp );
            for ( UInt32 l = 0; l < 4U; ++l )
            {
                if ( p < lanes[ l ].pointCount )
                {
                    *lanes[ l ].points[ p ].normalImpulse = impArr[ l ];
                    *lanes[ l ].points[ p ].maxNormalImpulse = maxImpArr[ l ];
                    if ( useBias )
                        *lanes[ l ].points[ p ].totalNormalImpulse = totImpArr[ l ];
                }
            }

            const __m128 Px = _mm_mul_ps( nx, deltaImp );
            const __m128 Py = _mm_mul_ps( ny, deltaImp );
            const __m128 Pz = _mm_mul_ps( nz, deltaImp );

            const __m128 aActive = _mm_and_ps( act, dynAMask );
            const __m128 bActive = _mm_and_ps( act, dynBMask );

            __m128 tAx, tAy, tAz, dAwx, dAwy, dAwz;
            Cross( rAx, rAy, rAz, Px, Py, Pz, tAx, tAy, tAz );
            Mat3Mul( invIA, tAx, tAy, tAz, dAwx, dAwy, dAwz );
            vAx = Select( aActive, _mm_sub_ps( vAx, _mm_mul_ps( Px, invMAx ) ), vAx );
            vAy = Select( aActive, _mm_sub_ps( vAy, _mm_mul_ps( Py, invMAy ) ), vAy );
            vAz = Select( aActive, _mm_sub_ps( vAz, _mm_mul_ps( Pz, invMAz ) ), vAz );
            wAx = Select( aActive, _mm_sub_ps( wAx, dAwx ), wAx );
            wAy = Select( aActive, _mm_sub_ps( wAy, dAwy ), wAy );
            wAz = Select( aActive, _mm_sub_ps( wAz, dAwz ), wAz );

            __m128 tBx, tBy, tBz, dBwx, dBwy, dBwz;
            Cross( rBx, rBy, rBz, Px, Py, Pz, tBx, tBy, tBz );
            Mat3Mul( invIB, tBx, tBy, tBz, dBwx, dBwy, dBwz );
            vBx = Select( bActive, _mm_add_ps( vBx, _mm_mul_ps( Px, invMBx ) ), vBx );
            vBy = Select( bActive, _mm_add_ps( vBy, _mm_mul_ps( Py, invMBy ) ), vBy );
            vBz = Select( bActive, _mm_add_ps( vBz, _mm_mul_ps( Pz, invMBz ) ), vBz );
            wBx = Select( bActive, _mm_add_ps( wBx, dBwx ), wBx );
            wBy = Select( bActive, _mm_add_ps( wBy, dBwy ), wBy );
            wBz = Select( bActive, _mm_add_ps( wBz, dBwz ), wBz );
        }

        /* Friction impulse pass */
        const __m128 fricMask = _mm_cmpgt_ps( fric4, zero );
        if ( 0 != _mm_movemask_ps( fricMask ) )
        {
            for ( UInt32 p = 0; p < maxPts; ++p )
            {
                const __m128 act = _mm_and_ps( fricMask, _mm_castsi128_ps( _mm_cmpgt_epi32( ptCounts, _mm_set1_epi32( static_cast< Int32 >( p ) ) ) ) );

                Float32 rAxArr[ 4 ] = { 0, 0, 0, 0 }, rAyArr[ 4 ] = { 0, 0, 0, 0 }, rAzArr[ 4 ] = { 0, 0, 0, 0 };
                Float32 rBxArr[ 4 ] = { 0, 0, 0, 0 }, rByArr[ 4 ] = { 0, 0, 0, 0 }, rBzArr[ 4 ] = { 0, 0, 0, 0 };
                Float32 nImpArr[ 4 ] = { 0, 0, 0, 0 }, tm1Arr[ 4 ] = { 0, 0, 0, 0 }, tm2Arr[ 4 ] = { 0, 0, 0, 0 };
                Float32 ti1Arr[ 4 ] = { 0, 0, 0, 0 }, ti2Arr[ 4 ] = { 0, 0, 0, 0 };
                Float32 tot1Arr[ 4 ] = { 0, 0, 0, 0 }, tot2Arr[ 4 ] = { 0, 0, 0, 0 };

                for ( UInt32 l = 0; l < 4U; ++l )
                {
                    if ( p < lanes[ l ].pointCount )
                    {
                        rAxArr[ l ] = lanes[ l ].points[ p ].rA->x; rAyArr[ l ] = lanes[ l ].points[ p ].rA->y; rAzArr[ l ] = lanes[ l ].points[ p ].rA->z;
                        rBxArr[ l ] = lanes[ l ].points[ p ].rB->x; rByArr[ l ] = lanes[ l ].points[ p ].rB->y; rBzArr[ l ] = lanes[ l ].points[ p ].rB->z;
                        nImpArr[ l ] = *lanes[ l ].points[ p ].normalImpulse;
                        tm1Arr[ l ] = lanes[ l ].points[ p ].tangentMass1;
                        tm2Arr[ l ] = lanes[ l ].points[ p ].tangentMass2;
                        ti1Arr[ l ] = *lanes[ l ].points[ p ].tangentImpulse1;
                        ti2Arr[ l ] = *lanes[ l ].points[ p ].tangentImpulse2;
                        tot1Arr[ l ] = *lanes[ l ].points[ p ].totalTangentImpulse1;
                        tot2Arr[ l ] = *lanes[ l ].points[ p ].totalTangentImpulse2;
                    }
                }

                const __m128 rAx = _mm_loadu_ps( rAxArr ); const __m128 rAy = _mm_loadu_ps( rAyArr ); const __m128 rAz = _mm_loadu_ps( rAzArr );
                const __m128 rBx = _mm_loadu_ps( rBxArr ); const __m128 rBy = _mm_loadu_ps( rByArr ); const __m128 rBz = _mm_loadu_ps( rBzArr );
                const __m128 maxFric = _mm_mul_ps( fric4, _mm_loadu_ps( nImpArr ) );

                __m128 wBrx, wBry, wBrz, wArx, wAry, wArz;
                Cross( wBx, wBy, wBz, rBx, rBy, rBz, wBrx, wBry, wBrz );
                Cross( wAx, wAy, wAz, rAx, rAy, rAz, wArx, wAry, wArz );
                const __m128 dvx = _mm_sub_ps( _mm_sub_ps( _mm_add_ps( vBx, wBrx ), _mm_add_ps( vAx, wArx ) ), svx );
                const __m128 dvy = _mm_sub_ps( _mm_sub_ps( _mm_add_ps( vBy, wBry ), _mm_add_ps( vAy, wAry ) ), svy );
                const __m128 dvz = _mm_sub_ps( _mm_sub_ps( _mm_add_ps( vBz, wBrz ), _mm_add_ps( vAz, wArz ) ), svz );

                const __m128 vt1 = Dot3( dvx, dvy, dvz, t1x, t1y, t1z );
                const __m128 vt2 = Dot3( dvx, dvy, dvz, t2x, t2y, t2z );

                const __m128 old1 = _mm_loadu_ps( ti1Arr );
                const __m128 old2 = _mm_loadu_ps( ti2Arr );
                __m128 new1 = _mm_sub_ps( old1, _mm_mul_ps( _mm_loadu_ps( tm1Arr ), vt1 ) );
                __m128 new2 = _mm_sub_ps( old2, _mm_mul_ps( _mm_loadu_ps( tm2Arr ), vt2 ) );

                const __m128 magSq = _mm_add_ps( _mm_mul_ps( new1, new1 ), _mm_mul_ps( new2, new2 ) );
                const __m128 maxSq = _mm_mul_ps( maxFric, maxFric );
                const __m128 clampMask = _mm_and_ps( _mm_cmpgt_ps( magSq, maxSq ), _mm_cmpgt_ps( magSq, zero ) );
                if ( 0 != _mm_movemask_ps( clampMask ) )
                {
                    const __m128 scale = _mm_div_ps( maxFric, _mm_sqrt_ps( _mm_max_ps( magSq, _mm_set1_ps( 1e-30f ) ) ) );
                    new1 = Select( clampMask, _mm_mul_ps( new1, scale ), new1 );
                    new2 = Select( clampMask, _mm_mul_ps( new2, scale ), new2 );
                }

                const __m128 d1 = _mm_sub_ps( new1, old1 );
                const __m128 d2 = _mm_sub_ps( new2, old2 );
                __m128 tot1 = _mm_loadu_ps( tot1Arr );
                __m128 tot2 = _mm_loadu_ps( tot2Arr );
                if ( useBias )
                {
                    tot1 = _mm_add_ps( tot1, d1 );
                    tot2 = _mm_add_ps( tot2, d2 );
                }

                _mm_storeu_ps( ti1Arr, new1 );
                _mm_storeu_ps( ti2Arr, new2 );
                _mm_storeu_ps( tot1Arr, tot1 );
                _mm_storeu_ps( tot2Arr, tot2 );
                for ( UInt32 l = 0; l < 4U; ++l )
                {
                    if ( lanes[ l ].friction > 0.0f && p < lanes[ l ].pointCount )
                    {
                        *lanes[ l ].points[ p ].tangentImpulse1 = ti1Arr[ l ];
                        *lanes[ l ].points[ p ].tangentImpulse2 = ti2Arr[ l ];
                        if ( useBias )
                        {
                            *lanes[ l ].points[ p ].totalTangentImpulse1 = tot1Arr[ l ];
                            *lanes[ l ].points[ p ].totalTangentImpulse2 = tot2Arr[ l ];
                        }
                    }
                }

                const __m128 Px = _mm_add_ps( _mm_mul_ps( t1x, d1 ), _mm_mul_ps( t2x, d2 ) );
                const __m128 Py = _mm_add_ps( _mm_mul_ps( t1y, d1 ), _mm_mul_ps( t2y, d2 ) );
                const __m128 Pz = _mm_add_ps( _mm_mul_ps( t1z, d1 ), _mm_mul_ps( t2z, d2 ) );

                const __m128 aActive = _mm_and_ps( act, dynAMask );
                const __m128 bActive = _mm_and_ps( act, dynBMask );

                __m128 tAx, tAy, tAz, dAwx, dAwy, dAwz;
                Cross( rAx, rAy, rAz, Px, Py, Pz, tAx, tAy, tAz );
                Mat3Mul( invIA, tAx, tAy, tAz, dAwx, dAwy, dAwz );
                vAx = Select( aActive, _mm_sub_ps( vAx, _mm_mul_ps( Px, invMAx ) ), vAx );
                vAy = Select( aActive, _mm_sub_ps( vAy, _mm_mul_ps( Py, invMAy ) ), vAy );
                vAz = Select( aActive, _mm_sub_ps( vAz, _mm_mul_ps( Pz, invMAz ) ), vAz );
                wAx = Select( aActive, _mm_sub_ps( wAx, dAwx ), wAx );
                wAy = Select( aActive, _mm_sub_ps( wAy, dAwy ), wAy );
                wAz = Select( aActive, _mm_sub_ps( wAz, dAwz ), wAz );

                __m128 tBx, tBy, tBz, dBwx, dBwy, dBwz;
                Cross( rBx, rBy, rBz, Px, Py, Pz, tBx, tBy, tBz );
                Mat3Mul( invIB, tBx, tBy, tBz, dBwx, dBwy, dBwz );
                vBx = Select( bActive, _mm_add_ps( vBx, _mm_mul_ps( Px, invMBx ) ), vBx );
                vBy = Select( bActive, _mm_add_ps( vBy, _mm_mul_ps( Py, invMBy ) ), vBy );
                vBz = Select( bActive, _mm_add_ps( vBz, _mm_mul_ps( Pz, invMBz ) ), vBz );
                wBx = Select( bActive, _mm_add_ps( wBx, dBwx ), wBx );
                wBy = Select( bActive, _mm_add_ps( wBy, dBwy ), wBy );
                wBz = Select( bActive, _mm_add_ps( wBz, dBwz ), wBz );
            }
        }

        /* Optional rolling resistance (scalar tail only when any lane enables it) */
        const __m128 rollMask = _mm_cmpgt_ps( roll4, zero );
        Float32 vAxA[ 4 ], vAyA[ 4 ], vAzA[ 4 ], wAxA[ 4 ], wAyA[ 4 ], wAzA[ 4 ];
        Float32 vBxA[ 4 ], vByA[ 4 ], vBzA[ 4 ], wBxA[ 4 ], wByA[ 4 ], wBzA[ 4 ];
        _mm_storeu_ps( vAxA, vAx ); _mm_storeu_ps( vAyA, vAy ); _mm_storeu_ps( vAzA, vAz );
        _mm_storeu_ps( wAxA, wAx ); _mm_storeu_ps( wAyA, wAy ); _mm_storeu_ps( wAzA, wAz );
        _mm_storeu_ps( vBxA, vBx ); _mm_storeu_ps( vByA, vBy ); _mm_storeu_ps( vBzA, vBz );
        _mm_storeu_ps( wBxA, wBx ); _mm_storeu_ps( wByA, wBy ); _mm_storeu_ps( wBzA, wBz );

        for ( UInt32 l = 0; l < 4U; ++l )
        {
            lanes[ l ].vA = MATH::CTVector3D< Float32 >( vAxA[ l ], vAyA[ l ], vAzA[ l ] );
            lanes[ l ].wA = MATH::CTVector3D< Float32 >( wAxA[ l ], wAyA[ l ], wAzA[ l ] );
            lanes[ l ].vB = MATH::CTVector3D< Float32 >( vBxA[ l ], vByA[ l ], vBzA[ l ] );
            lanes[ l ].wB = MATH::CTVector3D< Float32 >( wBxA[ l ], wByA[ l ], wBzA[ l ] );
        }

        if ( 0 != _mm_movemask_ps( rollMask ) )
        {
            for ( UInt32 l = 0; l < 4U; ++l )
            {
                typename CTContactSolverWide< Float32, TPosition >::SConstraintRef& c = lanes[ l ];
                if ( c.rollingResistance > 0.0f && c.pointCount > 0U )
                {
                    typename CTContactSolverWide< Float32, TPosition >::SPointRef& pp = c.points[ 0 ];
                    const Float32 maxRoll = c.rollingResistance * ( *pp.normalImpulse );
                    const Float32 relSpin = ( c.wB - c.wA ).Dot( c.normal );
                    const Float32 angDenom = c.normal.Dot( c.invInertiaA * c.normal ) + c.normal.Dot( c.invInertiaB * c.normal );
                    if ( angDenom > 1e-12f )
                    {
                        const Float32 oldR = *pp.rollingImpulse;
                        Float32 newR = oldR - relSpin / angDenom;
                        if ( newR > maxRoll ) newR = maxRoll;
                        if ( newR < -maxRoll ) newR = -maxRoll;
                        const Float32 dR = newR - oldR;
                        *pp.rollingImpulse = newR;
                        const MATH::CTVector3D< Float32 > L = c.normal * dR;
                        if ( c.dynA ) c.wA -= c.invInertiaA * L;
                        if ( c.dynB ) c.wB += c.invInertiaB * L;
                    }
                }
            }
        }
    }
#endif
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEMPLATE IMPLEMENTATIONS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTContactSolverWide< T, TPosition >::GetSimdWidth( void )
{
    return 1U;
}

template < typename T, typename TPosition >
const char*
CTContactSolverWide< T, TPosition >::GetSimdBackendName( void )
{
    return "SCALAR";
}

template < typename T, typename TPosition >
void
CTContactSolverWide< T, TPosition >::SolveBlock4( SConstraintRef lanes[ 4 ],
                                                  const T& subStepDt,
                                                  const T& linearSlop,
                                                  const T& maxPushVel,
                                                  const T& biasRate,
                                                  const T& massScale,
                                                  const T& impulseScale,
                                                  bool useBias )
{
    for ( UInt32 l = 0; l < 4U; ++l )
        CContactSolverWideImpl::SolveScalarOne< T, TPosition >( lanes[ l ], subStepDt, linearSlop, maxPushVel, biasRate, massScale, impulseScale, useBias );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      FLOAT32 SSE2 SPECIALIZATIONS                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

#if GUCEF_MATH_SIMD_HAVE_SSE2
template <>
UInt32
CTContactSolverWide< Float32, Float32 >::GetSimdWidth( void )
{
    return 4U;
}

template <>
const char*
CTContactSolverWide< Float32, Float32 >::GetSimdBackendName( void )
{
    return "SSE2-4";
}

template <>
void
CTContactSolverWide< Float32, Float32 >::SolveBlock4( SConstraintRef lanes[ 4 ],
                                                      const Float32& subStepDt,
                                                      const Float32& linearSlop,
                                                      const Float32& maxPushVel,
                                                      const Float32& biasRate,
                                                      const Float32& massScale,
                                                      const Float32& impulseScale,
                                                      bool useBias )
{
    CContactSolverWideImpl::SolveBlock4Sse2< Float32 >( lanes, subStepDt, linearSlop, maxPushVel, biasRate, massScale, impulseScale, useBias );
}

template <>
UInt32
CTContactSolverWide< Float32, Float64 >::GetSimdWidth( void )
{
    return 4U;
}

template <>
const char*
CTContactSolverWide< Float32, Float64 >::GetSimdBackendName( void )
{
    return "SSE2-4";
}

template <>
void
CTContactSolverWide< Float32, Float64 >::SolveBlock4( SConstraintRef lanes[ 4 ],
                                                      const Float32& subStepDt,
                                                      const Float32& linearSlop,
                                                      const Float32& maxPushVel,
                                                      const Float32& biasRate,
                                                      const Float32& massScale,
                                                      const Float32& impulseScale,
                                                      bool useBias )
{
    CContactSolverWideImpl::SolveBlock4Sse2< Float64 >( lanes, subStepDt, linearSlop, maxPushVel, biasRate, massScale, impulseScale, useBias );
}
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolverWide< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
