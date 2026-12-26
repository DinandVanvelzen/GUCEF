/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain obtain a copy of the License at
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

#include <math.h>

#ifndef GUCEF_MATH_SIMD_CONFIG_H
#include "gucefMATH_simd_config.h"
#define GUCEF_MATH_SIMD_CONFIG_H
#endif /* GUCEF_MATH_SIMD_CONFIG_H ? */

#if GUCEF_MATH_SIMD_HAVE_SSE2
  #include <emmintrin.h>
#endif

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#include "gucefPHYSICS_COrbitalMechanics.h"
#include "gucefPHYSICS_CPlanetaryAtmosphere.h"
#include "gucefPHYSICS_CNuclearPhysics.h"
#include "gucefPHYSICS_CBlackHolePhysics.h"
#include "gucefPHYSICS_CPhysicsDeformableTerrain.h"
#include "gucefPHYSICS_PhysicsBatchKernels.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL KERNEL HELPERS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Internal helper class grouping templated bit-exact kernel bodies (avoids file-local free functions) */
class CPhysicsBatchKernelImpl
{
    public:

    template < typename T, typename TArgs >
    static void IntegrateVelocitiesScalar( const TArgs& args )
    {
        typedef MATH::CTNumericTraits< T > TTraits;
        const T zero = TTraits::Zero();
        const T one = TTraits::One();
        const T dt = args.dt;

        for ( UInt32 i = 0; i < args.count; ++i )
        {
            const T invM = args.invMass[ i ];
            if ( invM <= zero )
                continue;

            const UInt32 vBase = i * 3U;
            const T gScale = ( GUCEF_NULL != args.gravityScale ) ? args.gravityScale[ i ] : one;
            const T linDamp = ( GUCEF_NULL != args.linearDamping ) ? args.linearDamping[ i ] : zero;
            const T angDamp = ( GUCEF_NULL != args.angularDamping ) ? args.angularDamping[ i ] : zero;

            const T fx = ( GUCEF_NULL != args.force ) ? args.force[ vBase + 0U ] : zero;
            const T fy = ( GUCEF_NULL != args.force ) ? args.force[ vBase + 1U ] : zero;
            const T fz = ( GUCEF_NULL != args.force ) ? args.force[ vBase + 2U ] : zero;

            T vx = args.linVel[ vBase + 0U ] + ( args.gravityX * gScale + fx * invM ) * dt;
            T vy = args.linVel[ vBase + 1U ] + ( args.gravityY * gScale + fy * invM ) * dt;
            T vz = args.linVel[ vBase + 2U ] + ( args.gravityZ * gScale + fz * invM ) * dt;

            T lFactor = one - linDamp * dt;
            if ( lFactor < zero ) lFactor = zero;
            vx = vx * lFactor;
            vy = vy * lFactor;
            vz = vz * lFactor;

            args.linVel[ vBase + 0U ] = vx;
            args.linVel[ vBase + 1U ] = vy;
            args.linVel[ vBase + 2U ] = vz;

            T wx = args.angVel[ vBase + 0U ];
            T wy = args.angVel[ vBase + 1U ];
            T wz = args.angVel[ vBase + 2U ];

            if ( GUCEF_NULL != args.torque && GUCEF_NULL != args.invInertiaWorld )
            {
                const T tx = args.torque[ vBase + 0U ];
                const T ty = args.torque[ vBase + 1U ];
                const T tz = args.torque[ vBase + 2U ];
                const T* m = args.invInertiaWorld + ( i * 9U );
                const T dwx = ( m[ 0 ] * tx + m[ 3 ] * ty ) + m[ 6 ] * tz;
                const T dwy = ( m[ 1 ] * tx + m[ 4 ] * ty ) + m[ 7 ] * tz;
                const T dwz = ( m[ 2 ] * tx + m[ 5 ] * ty ) + m[ 8 ] * tz;
                wx = wx + dwx * dt;
                wy = wy + dwy * dt;
                wz = wz + dwz * dt;
            }

            T aFactor = one - angDamp * dt;
            if ( aFactor < zero ) aFactor = zero;
            args.angVel[ vBase + 0U ] = wx * aFactor;
            args.angVel[ vBase + 1U ] = wy * aFactor;
            args.angVel[ vBase + 2U ] = wz * aFactor;
        }
    }

    template < typename T, typename TArgs >
    static void IntegratePositionsScalar( const TArgs& args )
    {
        typedef MATH::CTNumericTraits< T > TTraits;
        const T zero = TTraits::Zero();
        const T one = TTraits::One();
        const T half = one / TTraits::FromInt32( 2 );
        const T halfDt = args.dt * half;

        for ( UInt32 i = 0; i < args.count; ++i )
        {
            const UInt32 vBase = i * 3U;
            const UInt32 qBase = i * 4U;

            const T vx = args.linVel[ vBase + 0U ];
            const T vy = args.linVel[ vBase + 1U ];
            const T vz = args.linVel[ vBase + 2U ];

            args.positions[ vBase + 0U ] = args.positions[ vBase + 0U ] + vx * args.dt;
            args.positions[ vBase + 1U ] = args.positions[ vBase + 1U ] + vy * args.dt;
            args.positions[ vBase + 2U ] = args.positions[ vBase + 2U ] + vz * args.dt;

            const T wx = args.angVel[ vBase + 0U ];
            const T wy = args.angVel[ vBase + 1U ];
            const T wz = args.angVel[ vBase + 2U ];

            const T qx = args.orientations[ qBase + 0U ];
            const T qy = args.orientations[ qBase + 1U ];
            const T qz = args.orientations[ qBase + 2U ];
            const T qw = args.orientations[ qBase + 3U ];

            /* dq = 0.5 * dt * (wx, wy, wz, 0) * (qx, qy, qz, qw) */
            const T dqx = ( ( wx * qw + wy * qz ) - wz * qy ) * halfDt;
            const T dqy = ( ( wy * qw + wz * qx ) - wx * qz ) * halfDt;
            const T dqz = ( ( wz * qw + wx * qy ) - wy * qx ) * halfDt;
            const T dqw = ( ( ( -wx ) * qx - wy * qy ) - wz * qz ) * halfDt;

            T nx = qx + dqx;
            T ny = qy + dqy;
            T nz = qz + dqz;
            T nw = qw + dqw;

            const T nSq = ( ( nx * nx + ny * ny ) + nz * nz ) + nw * nw;
            if ( nSq > zero )
            {
                const T invLen = one / TTraits::Sqrt( nSq );
                nx = nx * invLen;
                ny = ny * invLen;
                nz = nz * invLen;
                nw = nw * invLen;
            }
            else
            {
                nx = zero; ny = zero; nz = zero; nw = one;
            }

            args.orientations[ qBase + 0U ] = nx;
            args.orientations[ qBase + 1U ] = ny;
            args.orientations[ qBase + 2U ] = nz;
            args.orientations[ qBase + 3U ] = nw;
        }
    }

    template < typename T >
    static void QuatToRot3x3( const T& x, const T& y, const T& z, const T& w, T r[ 9 ] )
    {
        typedef MATH::CTNumericTraits< T > TTraits;
        const T one = TTraits::One();
        const T two = TTraits::FromInt32( 2 );
        const T xx = x * x; const T yy = y * y; const T zz = z * z;
        const T xy = x * y; const T xz = x * z; const T yz = y * z;
        const T wx = w * x; const T wy = w * y; const T wz = w * z;

        /* Column-major */
        r[ 0 ] = one - two * ( yy + zz );
        r[ 1 ] = two * ( xy + wz );
        r[ 2 ] = two * ( xz - wy );

        r[ 3 ] = two * ( xy - wz );
        r[ 4 ] = one - two * ( xx + zz );
        r[ 5 ] = two * ( yz + wx );

        r[ 6 ] = two * ( xz + wy );
        r[ 7 ] = two * ( yz - wx );
        r[ 8 ] = one - two * ( xx + yy );
    }

    template < typename T, typename TArgs >
    static void UpdateWorldInertiaScalar( const TArgs& args )
    {
        for ( UInt32 i = 0; i < args.count; ++i )
        {
            const UInt32 qBase = i * 4U;
            const UInt32 lBase = i * 3U;
            const UInt32 mBase = i * 9U;

            T r[ 9 ];
            QuatToRot3x3( args.orientations[ qBase + 0U ],
                          args.orientations[ qBase + 1U ],
                          args.orientations[ qBase + 2U ],
                          args.orientations[ qBase + 3U ], r );

            const T d0 = args.localInvInertia[ lBase + 0U ];
            const T d1 = args.localInvInertia[ lBase + 1U ];
            const T d2 = args.localInvInertia[ lBase + 2U ];

            /* RS = R * diag(d0, d1, d2) */
            const T rs0 = r[ 0 ] * d0; const T rs1 = r[ 1 ] * d0; const T rs2 = r[ 2 ] * d0;
            const T rs3 = r[ 3 ] * d1; const T rs4 = r[ 4 ] * d1; const T rs5 = r[ 5 ] * d1;
            const T rs6 = r[ 6 ] * d2; const T rs7 = r[ 7 ] * d2; const T rs8 = r[ 8 ] * d2;

            /* out = RS * R^T (column-major) */
            T* out = args.worldInvInertia + mBase;
            out[ 0 ] = ( rs0 * r[ 0 ] + rs3 * r[ 3 ] ) + rs6 * r[ 6 ];
            out[ 1 ] = ( rs1 * r[ 0 ] + rs4 * r[ 3 ] ) + rs7 * r[ 6 ];
            out[ 2 ] = ( rs2 * r[ 0 ] + rs5 * r[ 3 ] ) + rs8 * r[ 6 ];
            out[ 3 ] = ( rs0 * r[ 1 ] + rs3 * r[ 4 ] ) + rs6 * r[ 7 ];
            out[ 4 ] = ( rs1 * r[ 1 ] + rs4 * r[ 4 ] ) + rs7 * r[ 7 ];
            out[ 5 ] = ( rs2 * r[ 1 ] + rs5 * r[ 4 ] ) + rs8 * r[ 7 ];
            out[ 6 ] = ( rs0 * r[ 2 ] + rs3 * r[ 5 ] ) + rs6 * r[ 8 ];
            out[ 7 ] = ( rs1 * r[ 2 ] + rs4 * r[ 5 ] ) + rs7 * r[ 8 ];
            out[ 8 ] = ( rs2 * r[ 2 ] + rs5 * r[ 5 ] ) + rs8 * r[ 8 ];
        }
    }

    template < typename T, typename TArgs >
    static void UpdateBoundsScalar( const TArgs& args )
    {
        typedef MATH::CTNumericTraits< T > TTraits;
        const T zero = TTraits::Zero();
        const T margin = args.margin;

        for ( UInt32 i = 0; i < args.count; ++i )
        {
            const UInt32 vBase = i * 3U;
            const T px = args.positions[ vBase + 0U ];
            const T py = args.positions[ vBase + 1U ];
            const T pz = args.positions[ vBase + 2U ];
            const T hx = args.halfExtents[ vBase + 0U ];
            const T hy = args.halfExtents[ vBase + 1U ];
            const T hz = args.halfExtents[ vBase + 2U ];

            T ex = hx;
            T ey = hy;
            T ez = hz;
            if ( GUCEF_NULL != args.orientations )
            {
                const UInt32 qBase = i * 4U;
                T r[ 9 ];
                QuatToRot3x3( args.orientations[ qBase + 0U ],
                              args.orientations[ qBase + 1U ],
                              args.orientations[ qBase + 2U ],
                              args.orientations[ qBase + 3U ], r );
                for ( UInt32 k = 0; k < 9U; ++k )
                {
                    if ( r[ k ] < zero ) r[ k ] = -r[ k ];
                }
                ex = ( r[ 0 ] * hx + r[ 3 ] * hy ) + r[ 6 ] * hz;
                ey = ( r[ 1 ] * hx + r[ 4 ] * hy ) + r[ 7 ] * hz;
                ez = ( r[ 2 ] * hx + r[ 5 ] * hy ) + r[ 8 ] * hz;
            }

            args.aabbMin[ vBase + 0U ] = ( px - ex ) - margin;
            args.aabbMin[ vBase + 1U ] = ( py - ey ) - margin;
            args.aabbMin[ vBase + 2U ] = ( pz - ez ) - margin;
            args.aabbMax[ vBase + 0U ] = ( px + ex ) + margin;
            args.aabbMax[ vBase + 1U ] = ( py + ey ) + margin;
            args.aabbMax[ vBase + 2U ] = ( pz + ez ) + margin;
        }
    }

    static void SpherePairSingle( const SPhysicsSpherePairContactsF32Args& args, UInt32 i )
    {
        const UInt32 v = i * 3U;
        const Float32 dx = args.posB[ v + 0U ] - args.posA[ v + 0U ];
        const Float32 dy = args.posB[ v + 1U ] - args.posA[ v + 1U ];
        const Float32 dz = args.posB[ v + 2U ] - args.posA[ v + 2U ];
        const Float32 rSum = args.radA[ i ] + args.radB[ i ];
        const Float32 distSq = ( dx * dx + dy * dy ) + dz * dz;
        const Float32 dist = sqrtf( distSq );
        const Float32 sep = dist - rSum;

        Float32 nx = 0.0f;
        Float32 ny = 1.0f;
        Float32 nz = 0.0f;
        if ( dist > 1e-6f )
        {
            const Float32 invD = 1.0f / dist;
            nx = dx * invD;
            ny = dy * invD;
            nz = dz * invD;
        }

        const Float32 contactDist = args.radA[ i ] + sep * 0.5f;
        args.outNormal[ v + 0U ] = nx;
        args.outNormal[ v + 1U ] = ny;
        args.outNormal[ v + 2U ] = nz;
        args.outPoint[ v + 0U ] = args.posA[ v + 0U ] + nx * contactDist;
        args.outPoint[ v + 1U ] = args.posA[ v + 1U ] + ny * contactDist;
        args.outPoint[ v + 2U ] = args.posA[ v + 2U ] + nz * contactDist;
        args.outSeparation[ i ] = sep;
        args.outHit[ i ] = ( sep <= 0.0f ) ? 1U : 0U;
    }

    static Float32 ClampF32( Float32 v, Float32 lo, Float32 hi )
    {
        if ( v < lo ) return lo;
        if ( v > hi ) return hi;
        return v;
    }

    static void ClosestPointsOnSegmentsF32( const Float32 p1[ 3 ], const Float32 q1[ 3 ],
                                            const Float32 p2[ 3 ], const Float32 q2[ 3 ],
                                            Float32 c1[ 3 ], Float32 c2[ 3 ] )
    {
        const Float32 d1x = q1[ 0 ] - p1[ 0 ];
        const Float32 d1y = q1[ 1 ] - p1[ 1 ];
        const Float32 d1z = q1[ 2 ] - p1[ 2 ];
        const Float32 d2x = q2[ 0 ] - p2[ 0 ];
        const Float32 d2y = q2[ 1 ] - p2[ 1 ];
        const Float32 d2z = q2[ 2 ] - p2[ 2 ];
        const Float32 rx = p1[ 0 ] - p2[ 0 ];
        const Float32 ry = p1[ 1 ] - p2[ 1 ];
        const Float32 rz = p1[ 2 ] - p2[ 2 ];

        const Float32 a = ( d1x * d1x + d1y * d1y ) + d1z * d1z;
        const Float32 e = ( d2x * d2x + d2y * d2y ) + d2z * d2z;
        const Float32 f = ( d2x * rx + d2y * ry ) + d2z * rz;

        Float32 s = 0.0f;
        Float32 t = 0.0f;
        const Float32 eps = 1e-12f;

        if ( a <= eps && e <= eps )
        {
            s = 0.0f; t = 0.0f;
        }
        else if ( a <= eps )
        {
            s = 0.0f;
            t = ClampF32( f / e, 0.0f, 1.0f );
        }
        else
        {
            const Float32 c = ( d1x * rx + d1y * ry ) + d1z * rz;
            if ( e <= eps )
            {
                t = 0.0f;
                s = ClampF32( -c / a, 0.0f, 1.0f );
            }
            else
            {
                const Float32 b = ( d1x * d2x + d1y * d2y ) + d1z * d2z;
                const Float32 denom = a * e - b * b;
                if ( denom != 0.0f )
                    s = ClampF32( ( b * f - c * e ) / denom, 0.0f, 1.0f );
                else
                    s = 0.0f;

                t = ( b * s + f ) / e;
                if ( t < 0.0f )
                {
                    t = 0.0f;
                    s = ClampF32( -c / a, 0.0f, 1.0f );
                }
                else if ( t > 1.0f )
                {
                    t = 1.0f;
                    s = ClampF32( ( b - c ) / a, 0.0f, 1.0f );
                }
            }
        }

        c1[ 0 ] = p1[ 0 ] + d1x * s;
        c1[ 1 ] = p1[ 1 ] + d1y * s;
        c1[ 2 ] = p1[ 2 ] + d1z * s;
        c2[ 0 ] = p2[ 0 ] + d2x * t;
        c2[ 1 ] = p2[ 1 ] + d2y * t;
        c2[ 2 ] = p2[ 2 ] + d2z * t;
    }

    static Float32 Dot3F32( const Float32 a[ 3 ], const Float32 b[ 3 ] )
    {
        return ( a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] ) + a[ 2 ] * b[ 2 ];
    }

    static Float32 AbsF32( Float32 x )
    {
        return ( x < 0.0f ) ? -x : x;
    }

    static void BoxPairSingle( const SPhysicsBoxPairContactsF32Args& args, UInt32 i )
    {
        const UInt32 v = i * 3U;
        const UInt32 q = i * 4U;

        Float32 rotA[ 9 ];
        Float32 rotB[ 9 ];
        QuatToRot3x3( args.quatA[ q + 0U ], args.quatA[ q + 1U ], args.quatA[ q + 2U ], args.quatA[ q + 3U ], rotA );
        QuatToRot3x3( args.quatB[ q + 0U ], args.quatB[ q + 1U ], args.quatB[ q + 2U ], args.quatB[ q + 3U ], rotB );

        const Float32 hA[ 3 ] = { args.halfA[ v + 0U ], args.halfA[ v + 1U ], args.halfA[ v + 2U ] };
        const Float32 hB[ 3 ] = { args.halfB[ v + 0U ], args.halfB[ v + 1U ], args.halfB[ v + 2U ] };
        const Float32 dVec[ 3 ] = {
            args.posB[ v + 0U ] - args.posA[ v + 0U ],
            args.posB[ v + 1U ] - args.posA[ v + 1U ],
            args.posB[ v + 2U ] - args.posA[ v + 2U ]
        };

        /* 6 face axes (3 from A, 3 from B) for fast SAT separating distance & minimum penetration axis */
        Float32 bestSep = -1e30f;
        Float32 bestNormal[ 3 ] = { 0.0f, 1.0f, 0.0f };

        for ( UInt32 axisIdx = 0; axisIdx < 6U; ++axisIdx )
        {
            const Float32* src = ( axisIdx < 3U ) ? ( rotA + axisIdx * 3U ) : ( rotB + ( axisIdx - 3U ) * 3U );
            const Float32 axis[ 3 ] = { src[ 0 ], src[ 1 ], src[ 2 ] };

            const Float32 distCenter = Dot3F32( dVec, axis );
            const Float32 projA =
                ( hA[ 0 ] * AbsF32( Dot3F32( rotA + 0, axis ) ) +
                  hA[ 1 ] * AbsF32( Dot3F32( rotA + 3, axis ) ) ) +
                  hA[ 2 ] * AbsF32( Dot3F32( rotA + 6, axis ) );
            const Float32 projB =
                ( hB[ 0 ] * AbsF32( Dot3F32( rotB + 0, axis ) ) +
                  hB[ 1 ] * AbsF32( Dot3F32( rotB + 3, axis ) ) ) +
                  hB[ 2 ] * AbsF32( Dot3F32( rotB + 6, axis ) );
            const Float32 sep = AbsF32( distCenter ) - ( projA + projB );
            if ( sep > bestSep )
            {
                bestSep = sep;
                const Float32 sign = ( distCenter < 0.0f ) ? -1.0f : 1.0f;
                bestNormal[ 0 ] = axis[ 0 ] * sign;
                bestNormal[ 1 ] = axis[ 1 ] * sign;
                bestNormal[ 2 ] = axis[ 2 ] * sign;
            }
        }

        const Float32 mid[ 3 ] = {
            ( args.posA[ v + 0U ] + args.posB[ v + 0U ] ) * 0.5f,
            ( args.posA[ v + 1U ] + args.posB[ v + 1U ] ) * 0.5f,
            ( args.posA[ v + 2U ] + args.posB[ v + 2U ] ) * 0.5f
        };

        args.outNormal[ v + 0U ] = bestNormal[ 0 ];
        args.outNormal[ v + 1U ] = bestNormal[ 1 ];
        args.outNormal[ v + 2U ] = bestNormal[ 2 ];
        args.outPoint[ v + 0U ] = mid[ 0 ];
        args.outPoint[ v + 1U ] = mid[ 1 ];
        args.outPoint[ v + 2U ] = mid[ 2 ];
        args.outSeparation[ i ] = bestSep;
        args.outHit[ i ] = ( bestSep <= 0.0f ) ? 1U : 0U;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      SCALAR PROVIDERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::IntegrateVelocitiesF32Scalar( void*, const SPhysicsIntegrateVelocitiesF32Args& args )
{
    CPhysicsBatchKernelImpl::IntegrateVelocitiesScalar< Float32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegrateVelocitiesF64Scalar( void*, const SPhysicsIntegrateVelocitiesF64Args& args )
{
    CPhysicsBatchKernelImpl::IntegrateVelocitiesScalar< Float64 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegrateVelocitiesFx64Scalar( void*, const SPhysicsIntegrateVelocitiesFx64Args& args )
{
    CPhysicsBatchKernelImpl::IntegrateVelocitiesScalar< MATH::TFixed32_32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegratePositionsF32Scalar( void*, const SPhysicsIntegratePositionsF32Args& args )
{
    CPhysicsBatchKernelImpl::IntegratePositionsScalar< Float32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegratePositionsF64Scalar( void*, const SPhysicsIntegratePositionsF64Args& args )
{
    CPhysicsBatchKernelImpl::IntegratePositionsScalar< Float64 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegratePositionsFx64Scalar( void*, const SPhysicsIntegratePositionsFx64Args& args )
{
    CPhysicsBatchKernelImpl::IntegratePositionsScalar< MATH::TFixed32_32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::UpdateWorldInertiaF32Scalar( void*, const SPhysicsUpdateWorldInertiaF32Args& args )
{
    CPhysicsBatchKernelImpl::UpdateWorldInertiaScalar< Float32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::UpdateWorldInertiaF64Scalar( void*, const SPhysicsUpdateWorldInertiaF64Args& args )
{
    CPhysicsBatchKernelImpl::UpdateWorldInertiaScalar< Float64 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::UpdateWorldInertiaFx64Scalar( void*, const SPhysicsUpdateWorldInertiaFx64Args& args )
{
    CPhysicsBatchKernelImpl::UpdateWorldInertiaScalar< MATH::TFixed32_32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::UpdateBoundsF32Scalar( void*, const SPhysicsUpdateBoundsF32Args& args )
{
    CPhysicsBatchKernelImpl::UpdateBoundsScalar< Float32 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::UpdateBoundsF64Scalar( void*, const SPhysicsUpdateBoundsF64Args& args )
{
    CPhysicsBatchKernelImpl::UpdateBoundsScalar< Float64 >( args );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::SpherePairContactsF32Scalar( void*, const SPhysicsSpherePairContactsF32Args& args )
{
    for ( UInt32 i = 0; i < args.count; ++i )
        CPhysicsBatchKernelImpl::SpherePairSingle( args, i );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::CapsulePairContactsF32Scalar( void*, const SPhysicsCapsulePairContactsF32Args& args )
{
    for ( UInt32 i = 0; i < args.count; ++i )
    {
        const UInt32 v = i * 3U;
        Float32 cA[ 3 ];
        Float32 cB[ 3 ];
        CPhysicsBatchKernelImpl::ClosestPointsOnSegmentsF32( args.a0 + v, args.a1 + v, args.b0 + v, args.b1 + v, cA, cB );
        const Float32 dx = cB[ 0 ] - cA[ 0 ];
        const Float32 dy = cB[ 1 ] - cA[ 1 ];
        const Float32 dz = cB[ 2 ] - cA[ 2 ];
        const Float32 distSq = ( dx * dx + dy * dy ) + dz * dz;
        const Float32 dist = sqrtf( distSq );
        const Float32 sep = dist - ( args.radA[ i ] + args.radB[ i ] );

        Float32 nx = 0.0f; Float32 ny = 1.0f; Float32 nz = 0.0f;
        if ( dist > 1e-6f )
        {
            const Float32 invD = 1.0f / dist;
            nx = dx * invD; ny = dy * invD; nz = dz * invD;
        }
        const Float32 cd = args.radA[ i ] + sep * 0.5f;
        args.outNormal[ v + 0U ] = nx;
        args.outNormal[ v + 1U ] = ny;
        args.outNormal[ v + 2U ] = nz;
        args.outPoint[ v + 0U ] = cA[ 0 ] + nx * cd;
        args.outPoint[ v + 1U ] = cA[ 1 ] + ny * cd;
        args.outPoint[ v + 2U ] = cA[ 2 ] + nz * cd;
        args.outSeparation[ i ] = sep;
        args.outHit[ i ] = ( sep <= 0.0f ) ? 1U : 0U;
    }
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::BoxPairContactsF32Scalar( void*, const SPhysicsBoxPairContactsF32Args& args )
{
    for ( UInt32 i = 0; i < args.count; ++i )
        CPhysicsBatchKernelImpl::BoxPairSingle( args, i );
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::FluidPredictF32Scalar( void*, const SPhysicsFluidPredictF32Args& args )
{
    const Float32 maxSpdSq = args.maxSpeed * args.maxSpeed;
    const Float32 gxDt = args.gravityX * args.dt;
    const Float32 gyDt = args.gravityY * args.dt;
    const Float32 gzDt = args.gravityZ * args.dt;

    for ( UInt32 i = 0; i < args.count; ++i )
    {
        const UInt32 v = i * 3U;
        if ( GUCEF_NULL != args.pinned && args.pinned[ i ] != 0U )
        {
            args.predPos[ v + 0U ] = args.pos[ v + 0U ];
            args.predPos[ v + 1U ] = args.pos[ v + 1U ];
            args.predPos[ v + 2U ] = args.pos[ v + 2U ];
            args.vel[ v + 0U ] = 0.0f;
            args.vel[ v + 1U ] = 0.0f;
            args.vel[ v + 2U ] = 0.0f;
            continue;
        }
        Float32 vx = args.vel[ v + 0U ] + gxDt;
        Float32 vy = args.vel[ v + 1U ] + gyDt;
        Float32 vz = args.vel[ v + 2U ] + gzDt;
        if ( args.maxSpeed > 0.0f )
        {
            const Float32 spdSq = ( vx * vx + vy * vy ) + vz * vz;
            if ( spdSq > maxSpdSq )
            {
                const Float32 spd = sqrtf( spdSq );
                if ( spd > 1e-6f )
                {
                    const Float32 sc = args.maxSpeed / spd;
                    vx *= sc;
                    vy *= sc;
                    vz *= sc;
                }
            }
        }
        args.vel[ v + 0U ] = vx;
        args.vel[ v + 1U ] = vy;
        args.vel[ v + 2U ] = vz;
        args.predPos[ v + 0U ] = args.pos[ v + 0U ] + vx * args.dt;
        args.predPos[ v + 1U ] = args.pos[ v + 1U ] + vy * args.dt;
        args.predPos[ v + 2U ] = args.pos[ v + 2U ] + vz * args.dt;
    }
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::ClothDistanceColorF32Scalar( void*, const SPhysicsClothDistanceColorF32Args& args )
{
    const Float32 dtSq = args.dt * args.dt;
    for ( UInt32 i = 0; i < args.count; ++i )
    {
        const UInt32 a = args.idxA[ i ];
        const UInt32 b = args.idxB[ i ];
        const Float32 wA = args.invMass[ a ];
        const Float32 wB = args.invMass[ b ];
        const Float32 wSum = wA + wB;
        if ( wSum <= 0.0f )
            continue;
        const UInt32 va = a * 3U;
        const UInt32 vb = b * 3U;
        const Float32 dx = args.pos[ vb + 0U ] - args.pos[ va + 0U ];
        const Float32 dy = args.pos[ vb + 1U ] - args.pos[ va + 1U ];
        const Float32 dz = args.pos[ vb + 2U ] - args.pos[ va + 2U ];
        const Float32 distSq = ( dx * dx + dy * dy ) + dz * dz;
        if ( distSq <= 1e-12f )
            continue;
        const Float32 dist = sqrtf( distSq );
        const Float32 c = dist - args.restLen[ i ];
        const Float32 alphaTilde = ( dtSq > 1e-12f ) ? ( args.compliance[ i ] / dtSq ) : 0.0f;
        const Float32 denom = wSum + alphaTilde;
        if ( denom <= 1e-8f )
            continue;
        const Float32 dLambda = ( -c - alphaTilde * args.lambda[ i ] ) / denom;
        args.lambda[ i ] += dLambda;
        const Float32 invD = dLambda / dist;
        const Float32 cx = dx * invD;
        const Float32 cy = dy * invD;
        const Float32 cz = dz * invD;
        if ( wA > 0.0f )
        {
            args.pos[ va + 0U ] -= cx * wA;
            args.pos[ va + 1U ] -= cy * wA;
            args.pos[ va + 2U ] -= cz * wA;
        }
        if ( wB > 0.0f )
        {
            args.pos[ vb + 0U ] += cx * wB;
            args.pos[ vb + 1U ] += cy * wB;
            args.pos[ vb + 2U ] += cz * wB;
        }
    }
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::ForceFieldEvalBodiesF32Scalar( void*, const SPhysicsForceFieldEvalBodiesF32Args& args )
{
    const Float32 radSq = args.radius * args.radius;
    for ( UInt32 i = 0; i < args.count; ++i )
    {
        const UInt32 v = i * 3U;
        const Float32 dx = args.pos[ v + 0U ] - args.centerX;
        const Float32 dy = args.pos[ v + 1U ] - args.centerY;
        const Float32 dz = args.pos[ v + 2U ] - args.centerZ;
        const Float32 dSq = ( dx * dx + dy * dy ) + dz * dz;
        Float32 fx = args.linearFX;
        Float32 fy = args.linearFY;
        Float32 fz = args.linearFZ;
        if ( args.radius > 0.0f && dSq < radSq )
        {
            const Float32 d = sqrtf( dSq );
            if ( d > 1e-6f )
            {
                const Float32 scale = ( 1.0f - d / args.radius ) * args.radialStrength / d;
                fx += dx * scale;
                fy += dy * scale;
                fz += dz * scale;
            }
        }
        args.outForce[ v + 0U ] = fx;
        args.outForce[ v + 1U ] = fy;
        args.outForce[ v + 2U ] = fz;
    }
    return MATH::MATHSTATUS_OK;
}

MATH::TMathStatus
CPhysicsBatchKernels::QueryRayBatchF32Scalar( void*, const SPhysicsQueryRayBatchF32Args& args )
{
    for ( UInt32 r = 0; r < args.count; ++r )
    {
        const UInt32 rv = r * 3U;
        const Float32 ox = args.rayOrigins[ rv + 0U ];
        const Float32 oy = args.rayOrigins[ rv + 1U ];
        const Float32 oz = args.rayOrigins[ rv + 2U ];
        const Float32 dx = args.rayDirs[ rv + 0U ];
        const Float32 dy = args.rayDirs[ rv + 1U ];
        const Float32 dz = args.rayDirs[ rv + 2U ];
        Float32 bestT = args.rayMaxDists[ r ];
        Int32 bestIdx = -1;

        for ( UInt32 s = 0; s < args.sphereCount; ++s )
        {
            const UInt32 sv = s * 3U;
            const Float32 mx = ox - args.sphereCenters[ sv + 0U ];
            const Float32 my = oy - args.sphereCenters[ sv + 1U ];
            const Float32 mz = oz - args.sphereCenters[ sv + 2U ];
            const Float32 b = ( mx * dx + my * dy ) + mz * dz;
            const Float32 rad = args.sphereRadii[ s ];
            const Float32 c = ( ( mx * mx + my * my ) + mz * mz ) - rad * rad;
            if ( c > 0.0f && b > 0.0f )
                continue;
            const Float32 discr = b * b - c;
            if ( discr < 0.0f )
                continue;
            Float32 t = -b - sqrtf( discr );
            if ( t < 0.0f )
                t = 0.0f;
            if ( t < bestT )
            {
                bestT = t;
                bestIdx = static_cast< Int32 >( s );
            }
        }
        args.outHitDist[ r ] = ( bestIdx >= 0 ) ? bestT : args.rayMaxDists[ r ];
        args.outHitIndex[ r ] = bestIdx;
    }
    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SSE2 BIT-EXACT SIMD PROVIDERS (non-FMA)                            //
//                                                                         //
//-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::IntegrateVelocitiesF32Simd( void* ctx, const SPhysicsIntegrateVelocitiesF32Args& args )
{
#if GUCEF_MATH_SIMD_HAVE_SSE2
    const __m128 zero = _mm_setzero_ps();
    const __m128 one = _mm_set1_ps( 1.0f );
    const __m128 dt4 = _mm_set1_ps( args.dt );
    const __m128 gx4 = _mm_set1_ps( args.gravityX );
    const __m128 gy4 = _mm_set1_ps( args.gravityY );
    const __m128 gz4 = _mm_set1_ps( args.gravityZ );

    UInt32 i = 0;
    for ( ; i + 4U <= args.count; i += 4U )
    {
        const __m128 invM = _mm_loadu_ps( args.invMass + i );
        const __m128 dynMask = _mm_cmpgt_ps( invM, zero );

        const __m128 gScale = ( GUCEF_NULL != args.gravityScale ) ? _mm_loadu_ps( args.gravityScale + i ) : one;
        const __m128 linDamp = ( GUCEF_NULL != args.linearDamping ) ? _mm_loadu_ps( args.linearDamping + i ) : zero;
        const __m128 angDamp = ( GUCEF_NULL != args.angularDamping ) ? _mm_loadu_ps( args.angularDamping + i ) : zero;

        Float32 vxArr[ 4 ], vyArr[ 4 ], vzArr[ 4 ];
        Float32 wxArr[ 4 ], wyArr[ 4 ], wzArr[ 4 ];
        Float32 fxArr[ 4 ] = { 0, 0, 0, 0 }, fyArr[ 4 ] = { 0, 0, 0, 0 }, fzArr[ 4 ] = { 0, 0, 0, 0 };
        Float32 dwxArr[ 4 ] = { 0, 0, 0, 0 }, dwyArr[ 4 ] = { 0, 0, 0, 0 }, dwzArr[ 4 ] = { 0, 0, 0, 0 };

        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 vb = ( i + lane ) * 3U;
            vxArr[ lane ] = args.linVel[ vb + 0U ];
            vyArr[ lane ] = args.linVel[ vb + 1U ];
            vzArr[ lane ] = args.linVel[ vb + 2U ];
            wxArr[ lane ] = args.angVel[ vb + 0U ];
            wyArr[ lane ] = args.angVel[ vb + 1U ];
            wzArr[ lane ] = args.angVel[ vb + 2U ];
            if ( GUCEF_NULL != args.force )
            {
                fxArr[ lane ] = args.force[ vb + 0U ];
                fyArr[ lane ] = args.force[ vb + 1U ];
                fzArr[ lane ] = args.force[ vb + 2U ];
            }
            if ( GUCEF_NULL != args.torque && GUCEF_NULL != args.invInertiaWorld )
            {
                const Float32 tx = args.torque[ vb + 0U ];
                const Float32 ty = args.torque[ vb + 1U ];
                const Float32 tz = args.torque[ vb + 2U ];
                const Float32* m = args.invInertiaWorld + ( ( i + lane ) * 9U );
                dwxArr[ lane ] = ( m[ 0 ] * tx + m[ 3 ] * ty ) + m[ 6 ] * tz;
                dwyArr[ lane ] = ( m[ 1 ] * tx + m[ 4 ] * ty ) + m[ 7 ] * tz;
                dwzArr[ lane ] = ( m[ 2 ] * tx + m[ 5 ] * ty ) + m[ 8 ] * tz;
            }
        }

        __m128 vx = _mm_add_ps( _mm_loadu_ps( vxArr ), _mm_mul_ps( _mm_add_ps( _mm_mul_ps( gx4, gScale ), _mm_mul_ps( _mm_loadu_ps( fxArr ), invM ) ), dt4 ) );
        __m128 vy = _mm_add_ps( _mm_loadu_ps( vyArr ), _mm_mul_ps( _mm_add_ps( _mm_mul_ps( gy4, gScale ), _mm_mul_ps( _mm_loadu_ps( fyArr ), invM ) ), dt4 ) );
        __m128 vz = _mm_add_ps( _mm_loadu_ps( vzArr ), _mm_mul_ps( _mm_add_ps( _mm_mul_ps( gz4, gScale ), _mm_mul_ps( _mm_loadu_ps( fzArr ), invM ) ), dt4 ) );

        __m128 lFactor = _mm_max_ps( zero, _mm_sub_ps( one, _mm_mul_ps( linDamp, dt4 ) ) );
        vx = _mm_mul_ps( vx, lFactor );
        vy = _mm_mul_ps( vy, lFactor );
        vz = _mm_mul_ps( vz, lFactor );

        __m128 wx = _mm_loadu_ps( wxArr );
        __m128 wy = _mm_loadu_ps( wyArr );
        __m128 wz = _mm_loadu_ps( wzArr );
        if ( GUCEF_NULL != args.torque && GUCEF_NULL != args.invInertiaWorld )
        {
            wx = _mm_add_ps( wx, _mm_mul_ps( _mm_loadu_ps( dwxArr ), dt4 ) );
            wy = _mm_add_ps( wy, _mm_mul_ps( _mm_loadu_ps( dwyArr ), dt4 ) );
            wz = _mm_add_ps( wz, _mm_mul_ps( _mm_loadu_ps( dwzArr ), dt4 ) );
        }

        __m128 aFactor = _mm_max_ps( zero, _mm_sub_ps( one, _mm_mul_ps( angDamp, dt4 ) ) );
        wx = _mm_mul_ps( wx, aFactor );
        wy = _mm_mul_ps( wy, aFactor );
        wz = _mm_mul_ps( wz, aFactor );

        /* Mask inactive (static/kinematic) bodies to preserve exact prior values */
        vx = _mm_or_ps( _mm_and_ps( dynMask, vx ), _mm_andnot_ps( dynMask, _mm_loadu_ps( vxArr ) ) );
        vy = _mm_or_ps( _mm_and_ps( dynMask, vy ), _mm_andnot_ps( dynMask, _mm_loadu_ps( vyArr ) ) );
        vz = _mm_or_ps( _mm_and_ps( dynMask, vz ), _mm_andnot_ps( dynMask, _mm_loadu_ps( vzArr ) ) );
        wx = _mm_or_ps( _mm_and_ps( dynMask, wx ), _mm_andnot_ps( dynMask, _mm_loadu_ps( wxArr ) ) );
        wy = _mm_or_ps( _mm_and_ps( dynMask, wy ), _mm_andnot_ps( dynMask, _mm_loadu_ps( wyArr ) ) );
        wz = _mm_or_ps( _mm_and_ps( dynMask, wz ), _mm_andnot_ps( dynMask, _mm_loadu_ps( wzArr ) ) );

        _mm_storeu_ps( vxArr, vx ); _mm_storeu_ps( vyArr, vy ); _mm_storeu_ps( vzArr, vz );
        _mm_storeu_ps( wxArr, wx ); _mm_storeu_ps( wyArr, wy ); _mm_storeu_ps( wzArr, wz );
        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 vb = ( i + lane ) * 3U;
            args.linVel[ vb + 0U ] = vxArr[ lane ];
            args.linVel[ vb + 1U ] = vyArr[ lane ];
            args.linVel[ vb + 2U ] = vzArr[ lane ];
            args.angVel[ vb + 0U ] = wxArr[ lane ];
            args.angVel[ vb + 1U ] = wyArr[ lane ];
            args.angVel[ vb + 2U ] = wzArr[ lane ];
        }
    }

    if ( i < args.count )
    {
        SPhysicsIntegrateVelocitiesF32Args tail = args;
        tail.linVel = args.linVel + i * 3U;
        tail.angVel = args.angVel + i * 3U;
        tail.force = ( GUCEF_NULL != args.force ) ? ( args.force + i * 3U ) : GUCEF_NULL;
        tail.torque = ( GUCEF_NULL != args.torque ) ? ( args.torque + i * 3U ) : GUCEF_NULL;
        tail.invMass = args.invMass + i;
        tail.invInertiaWorld = ( GUCEF_NULL != args.invInertiaWorld ) ? ( args.invInertiaWorld + i * 9U ) : GUCEF_NULL;
        tail.gravityScale = ( GUCEF_NULL != args.gravityScale ) ? ( args.gravityScale + i ) : GUCEF_NULL;
        tail.linearDamping = ( GUCEF_NULL != args.linearDamping ) ? ( args.linearDamping + i ) : GUCEF_NULL;
        tail.angularDamping = ( GUCEF_NULL != args.angularDamping ) ? ( args.angularDamping + i ) : GUCEF_NULL;
        tail.count = args.count - i;
        return IntegrateVelocitiesF32Scalar( ctx, tail );
    }
    return MATH::MATHSTATUS_OK;
#else
    return IntegrateVelocitiesF32Scalar( ctx, args );
#endif
}

MATH::TMathStatus
CPhysicsBatchKernels::IntegratePositionsF32Simd( void* ctx, const SPhysicsIntegratePositionsF32Args& args )
{
#if GUCEF_MATH_SIMD_HAVE_SSE2
    const __m128 zero = _mm_setzero_ps();
    const __m128 one = _mm_set1_ps( 1.0f );
    const __m128 signMask = _mm_set1_ps( -0.0f );
    const __m128 dt4 = _mm_set1_ps( args.dt );
    const __m128 halfDt4 = _mm_set1_ps( args.dt * 0.5f );

    UInt32 i = 0;
    for ( ; i + 4U <= args.count; i += 4U )
    {
        Float32 pxA[ 4 ], pyA[ 4 ], pzA[ 4 ];
        Float32 vxA[ 4 ], vyA[ 4 ], vzA[ 4 ];
        Float32 wxA[ 4 ], wyA[ 4 ], wzA[ 4 ];
        Float32 qxA[ 4 ], qyA[ 4 ], qzA[ 4 ], qwA[ 4 ];

        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 vb = ( i + lane ) * 3U;
            const UInt32 qb = ( i + lane ) * 4U;
            pxA[ lane ] = args.positions[ vb + 0U ]; pyA[ lane ] = args.positions[ vb + 1U ]; pzA[ lane ] = args.positions[ vb + 2U ];
            vxA[ lane ] = args.linVel[ vb + 0U ];    vyA[ lane ] = args.linVel[ vb + 1U ];    vzA[ lane ] = args.linVel[ vb + 2U ];
            wxA[ lane ] = args.angVel[ vb + 0U ];    wyA[ lane ] = args.angVel[ vb + 1U ];    wzA[ lane ] = args.angVel[ vb + 2U ];
            qxA[ lane ] = args.orientations[ qb + 0U ]; qyA[ lane ] = args.orientations[ qb + 1U ];
            qzA[ lane ] = args.orientations[ qb + 2U ]; qwA[ lane ] = args.orientations[ qb + 3U ];
        }

        const __m128 px = _mm_add_ps( _mm_loadu_ps( pxA ), _mm_mul_ps( _mm_loadu_ps( vxA ), dt4 ) );
        const __m128 py = _mm_add_ps( _mm_loadu_ps( pyA ), _mm_mul_ps( _mm_loadu_ps( vyA ), dt4 ) );
        const __m128 pz = _mm_add_ps( _mm_loadu_ps( pzA ), _mm_mul_ps( _mm_loadu_ps( vzA ), dt4 ) );

        const __m128 wx = _mm_loadu_ps( wxA );
        const __m128 wy = _mm_loadu_ps( wyA );
        const __m128 wz = _mm_loadu_ps( wzA );
        const __m128 qx = _mm_loadu_ps( qxA );
        const __m128 qy = _mm_loadu_ps( qyA );
        const __m128 qz = _mm_loadu_ps( qzA );
        const __m128 qw = _mm_loadu_ps( qwA );

        const __m128 dqx = _mm_mul_ps( _mm_sub_ps( _mm_add_ps( _mm_mul_ps( wx, qw ), _mm_mul_ps( wy, qz ) ), _mm_mul_ps( wz, qy ) ), halfDt4 );
        const __m128 dqy = _mm_mul_ps( _mm_sub_ps( _mm_add_ps( _mm_mul_ps( wy, qw ), _mm_mul_ps( wz, qx ) ), _mm_mul_ps( wx, qz ) ), halfDt4 );
        const __m128 dqz = _mm_mul_ps( _mm_sub_ps( _mm_add_ps( _mm_mul_ps( wz, qw ), _mm_mul_ps( wx, qy ) ), _mm_mul_ps( wy, qx ) ), halfDt4 );
        const __m128 negWx = _mm_xor_ps( wx, signMask );
        const __m128 dqw = _mm_mul_ps( _mm_sub_ps( _mm_sub_ps( _mm_mul_ps( negWx, qx ), _mm_mul_ps( wy, qy ) ), _mm_mul_ps( wz, qz ) ), halfDt4 );

        __m128 nx = _mm_add_ps( qx, dqx );
        __m128 ny = _mm_add_ps( qy, dqy );
        __m128 nz = _mm_add_ps( qz, dqz );
        __m128 nw = _mm_add_ps( qw, dqw );

        const __m128 nSq = _mm_add_ps( _mm_add_ps( _mm_add_ps( _mm_mul_ps( nx, nx ), _mm_mul_ps( ny, ny ) ), _mm_mul_ps( nz, nz ) ), _mm_mul_ps( nw, nw ) );
        const __m128 posMask = _mm_cmpgt_ps( nSq, zero );
        const __m128 invLen = _mm_div_ps( one, _mm_sqrt_ps( nSq ) );

        nx = _mm_and_ps( posMask, _mm_mul_ps( nx, invLen ) );
        ny = _mm_and_ps( posMask, _mm_mul_ps( ny, invLen ) );
        nz = _mm_and_ps( posMask, _mm_mul_ps( nz, invLen ) );
        nw = _mm_or_ps( _mm_and_ps( posMask, _mm_mul_ps( nw, invLen ) ), _mm_andnot_ps( posMask, one ) );

        _mm_storeu_ps( pxA, px ); _mm_storeu_ps( pyA, py ); _mm_storeu_ps( pzA, pz );
        _mm_storeu_ps( qxA, nx ); _mm_storeu_ps( qyA, ny ); _mm_storeu_ps( qzA, nz ); _mm_storeu_ps( qwA, nw );
        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 vb = ( i + lane ) * 3U;
            const UInt32 qb = ( i + lane ) * 4U;
            args.positions[ vb + 0U ] = pxA[ lane ]; args.positions[ vb + 1U ] = pyA[ lane ]; args.positions[ vb + 2U ] = pzA[ lane ];
            args.orientations[ qb + 0U ] = qxA[ lane ]; args.orientations[ qb + 1U ] = qyA[ lane ];
            args.orientations[ qb + 2U ] = qzA[ lane ]; args.orientations[ qb + 3U ] = qwA[ lane ];
        }
    }

    if ( i < args.count )
    {
        SPhysicsIntegratePositionsF32Args tail = args;
        tail.positions = args.positions + i * 3U;
        tail.orientations = args.orientations + i * 4U;
        tail.linVel = args.linVel + i * 3U;
        tail.angVel = args.angVel + i * 3U;
        tail.count = args.count - i;
        return IntegratePositionsF32Scalar( ctx, tail );
    }
    return MATH::MATHSTATUS_OK;
#else
    return IntegratePositionsF32Scalar( ctx, args );
#endif
}

MATH::TMathStatus
CPhysicsBatchKernels::SpherePairContactsF32Simd( void* ctx, const SPhysicsSpherePairContactsF32Args& args )
{
#if GUCEF_MATH_SIMD_HAVE_SSE2
    const __m128 one = _mm_set1_ps( 1.0f );
    const __m128 half = _mm_set1_ps( 0.5f );
    const __m128 eps = _mm_set1_ps( 1e-6f );

    UInt32 i = 0;
    for ( ; i + 4U <= args.count; i += 4U )
    {
        Float32 axA[ 4 ], ayA[ 4 ], azA[ 4 ], bxA[ 4 ], byA[ 4 ], bzA[ 4 ];
        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 v = ( i + lane ) * 3U;
            axA[ lane ] = args.posA[ v + 0U ]; ayA[ lane ] = args.posA[ v + 1U ]; azA[ lane ] = args.posA[ v + 2U ];
            bxA[ lane ] = args.posB[ v + 0U ]; byA[ lane ] = args.posB[ v + 1U ]; bzA[ lane ] = args.posB[ v + 2U ];
        }
        const __m128 ax = _mm_loadu_ps( axA ); const __m128 ay = _mm_loadu_ps( ayA ); const __m128 az = _mm_loadu_ps( azA );
        const __m128 dx = _mm_sub_ps( _mm_loadu_ps( bxA ), ax );
        const __m128 dy = _mm_sub_ps( _mm_loadu_ps( byA ), ay );
        const __m128 dz = _mm_sub_ps( _mm_loadu_ps( bzA ), az );
        const __m128 rA = _mm_loadu_ps( args.radA + i );
        const __m128 rB = _mm_loadu_ps( args.radB + i );
        const __m128 rSum = _mm_add_ps( rA, rB );
        const __m128 distSq = _mm_add_ps( _mm_add_ps( _mm_mul_ps( dx, dx ), _mm_mul_ps( dy, dy ) ), _mm_mul_ps( dz, dz ) );
        const __m128 dist = _mm_sqrt_ps( distSq );
        const __m128 sep = _mm_sub_ps( dist, rSum );

        const __m128 validMask = _mm_cmpgt_ps( dist, eps );
        const __m128 invD = _mm_div_ps( one, dist );
        const __m128 nx = _mm_and_ps( validMask, _mm_mul_ps( dx, invD ) );
        const __m128 ny = _mm_or_ps( _mm_and_ps( validMask, _mm_mul_ps( dy, invD ) ), _mm_andnot_ps( validMask, one ) );
        const __m128 nz = _mm_and_ps( validMask, _mm_mul_ps( dz, invD ) );

        const __m128 cd = _mm_add_ps( rA, _mm_mul_ps( sep, half ) );
        const __m128 px = _mm_add_ps( ax, _mm_mul_ps( nx, cd ) );
        const __m128 py = _mm_add_ps( ay, _mm_mul_ps( ny, cd ) );
        const __m128 pz = _mm_add_ps( az, _mm_mul_ps( nz, cd ) );

        Float32 nxA[ 4 ], nyA[ 4 ], nzA[ 4 ], pxA[ 4 ], pyA[ 4 ], pzA[ 4 ], sepA[ 4 ];
        _mm_storeu_ps( nxA, nx ); _mm_storeu_ps( nyA, ny ); _mm_storeu_ps( nzA, nz );
        _mm_storeu_ps( pxA, px ); _mm_storeu_ps( pyA, py ); _mm_storeu_ps( pzA, pz );
        _mm_storeu_ps( sepA, sep );

        for ( UInt32 lane = 0; lane < 4U; ++lane )
        {
            const UInt32 v = ( i + lane ) * 3U;
            args.outNormal[ v + 0U ] = nxA[ lane ]; args.outNormal[ v + 1U ] = nyA[ lane ]; args.outNormal[ v + 2U ] = nzA[ lane ];
            args.outPoint[ v + 0U ] = pxA[ lane ];  args.outPoint[ v + 1U ] = pyA[ lane ];  args.outPoint[ v + 2U ] = pzA[ lane ];
            args.outSeparation[ i + lane ] = sepA[ lane ];
            args.outHit[ i + lane ] = ( sepA[ lane ] <= 0.0f ) ? 1U : 0U;
        }
    }

    if ( i < args.count )
    {
        SPhysicsSpherePairContactsF32Args tail = args;
        tail.posA = args.posA + i * 3U;
        tail.radA = args.radA + i;
        tail.posB = args.posB + i * 3U;
        tail.radB = args.radB + i;
        tail.outNormal = args.outNormal + i * 3U;
        tail.outPoint = args.outPoint + i * 3U;
        tail.outSeparation = args.outSeparation + i;
        tail.outHit = args.outHit + i;
        tail.count = args.count - i;
        return SpherePairContactsF32Scalar( ctx, tail );
    }
    return MATH::MATHSTATUS_OK;
#else
    return SpherePairContactsF32Scalar( ctx, args );
#endif
}

MATH::TMathStatus
CPhysicsBatchKernels::FluidPredictF32Simd( void* ctx, const SPhysicsFluidPredictF32Args& args )
{
#if GUCEF_MATH_SIMD_HAVE_SSE2
    const __m128 gxDt = _mm_set1_ps( args.gravityX * args.dt );
    const __m128 gyDt = _mm_set1_ps( args.gravityY * args.dt );
    const __m128 gzDt = _mm_set1_ps( args.gravityZ * args.dt );
    const __m128 dtV = _mm_set1_ps( args.dt );
    const __m128 maxSpdV = _mm_set1_ps( args.maxSpeed );
    const __m128 maxSpdSqV = _mm_set1_ps( args.maxSpeed * args.maxSpeed );
    const __m128 epsV = _mm_set1_ps( 1e-6f );
    const bool clampSpeed = ( args.maxSpeed > 0.0f );

    UInt32 i = 0U;
    for ( ; i + 4U <= args.count; i += 4U )
    {
        if ( GUCEF_NULL != args.pinned &&
             ( args.pinned[ i ] | args.pinned[ i + 1U ] | args.pinned[ i + 2U ] | args.pinned[ i + 3U ] ) != 0U )
        {
            SPhysicsFluidPredictF32Args slice = args;
            slice.pos = args.pos + i * 3U;
            slice.predPos = args.predPos + i * 3U;
            slice.vel = args.vel + i * 3U;
            slice.pinned = args.pinned + i;
            slice.count = 4U;
            FluidPredictF32Scalar( ctx, slice );
            continue;
        }
        Float32 px[ 4 ], py[ 4 ], pz[ 4 ], vx[ 4 ], vy[ 4 ], vz[ 4 ];
        for ( UInt32 lane = 0U; lane < 4U; ++lane )
        {
            const UInt32 v = ( i + lane ) * 3U;
            px[ lane ] = args.pos[ v + 0U ];
            py[ lane ] = args.pos[ v + 1U ];
            pz[ lane ] = args.pos[ v + 2U ];
            vx[ lane ] = args.vel[ v + 0U ];
            vy[ lane ] = args.vel[ v + 1U ];
            vz[ lane ] = args.vel[ v + 2U ];
        }
        __m128 lvx = _mm_add_ps( _mm_loadu_ps( vx ), gxDt );
        __m128 lvy = _mm_add_ps( _mm_loadu_ps( vy ), gyDt );
        __m128 lvz = _mm_add_ps( _mm_loadu_ps( vz ), gzDt );
        if ( clampSpeed )
        {
            const __m128 spdSq = _mm_add_ps( _mm_add_ps( _mm_mul_ps( lvx, lvx ), _mm_mul_ps( lvy, lvy ) ), _mm_mul_ps( lvz, lvz ) );
            const __m128 spd = _mm_sqrt_ps( spdSq );
            const __m128 mask = _mm_and_ps( _mm_cmpgt_ps( spdSq, maxSpdSqV ), _mm_cmpgt_ps( spd, epsV ) );
            const __m128 safeSpd = _mm_or_ps( _mm_and_ps( mask, spd ), _mm_andnot_ps( mask, _mm_set1_ps( 1.0f ) ) );
            const __m128 scale = _mm_div_ps( maxSpdV, safeSpd );
            const __m128 effScale = _mm_or_ps( _mm_and_ps( mask, scale ), _mm_andnot_ps( mask, _mm_set1_ps( 1.0f ) ) );
            lvx = _mm_mul_ps( lvx, effScale );
            lvy = _mm_mul_ps( lvy, effScale );
            lvz = _mm_mul_ps( lvz, effScale );
        }
        const __m128 opx = _mm_add_ps( _mm_loadu_ps( px ), _mm_mul_ps( lvx, dtV ) );
        const __m128 opy = _mm_add_ps( _mm_loadu_ps( py ), _mm_mul_ps( lvy, dtV ) );
        const __m128 opz = _mm_add_ps( _mm_loadu_ps( pz ), _mm_mul_ps( lvz, dtV ) );
        _mm_storeu_ps( vx, lvx );
        _mm_storeu_ps( vy, lvy );
        _mm_storeu_ps( vz, lvz );
        _mm_storeu_ps( px, opx );
        _mm_storeu_ps( py, opy );
        _mm_storeu_ps( pz, opz );
        for ( UInt32 lane = 0U; lane < 4U; ++lane )
        {
            const UInt32 v = ( i + lane ) * 3U;
            args.vel[ v + 0U ] = vx[ lane ];
            args.vel[ v + 1U ] = vy[ lane ];
            args.vel[ v + 2U ] = vz[ lane ];
            args.predPos[ v + 0U ] = px[ lane ];
            args.predPos[ v + 1U ] = py[ lane ];
            args.predPos[ v + 2U ] = pz[ lane ];
        }
    }
    if ( i < args.count )
    {
        SPhysicsFluidPredictF32Args tail = args;
        tail.pos = args.pos + i * 3U;
        tail.predPos = args.predPos + i * 3U;
        tail.vel = args.vel + i * 3U;
        tail.pinned = ( GUCEF_NULL != args.pinned ) ? ( args.pinned + i ) : GUCEF_NULL;
        tail.count = args.count - i;
        return FluidPredictF32Scalar( ctx, tail );
    }
    return MATH::MATHSTATUS_OK;
#else
    return FluidPredictF32Scalar( ctx, args );
#endif
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::NBodyGravityF64Scalar( void*, const SPhysicsNBodyGravityF64Args& args )
{
    if ( args.targetCount == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.mass || GUCEF_NULL == args.outAcc ||
         args.targetBegin > args.bodyCount || args.targetCount > ( args.bodyCount - args.targetBegin ) )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 G = args.gravitationalConstant;
    const Float64 epsSq = args.softeningSq;
    const UInt32 n = args.bodyCount;
    const UInt32 end = args.targetBegin + args.targetCount;

    for ( UInt32 i = args.targetBegin; i < end; ++i )
    {
        const size_t bi = static_cast< size_t >( i ) * 3U;
        const Float64 xi = args.pos[ bi ];
        const Float64 yi = args.pos[ bi + 1U ];
        const Float64 zi = args.pos[ bi + 2U ];
        Float64 ax = 0.0;
        Float64 ay = 0.0;
        Float64 az = 0.0;

        for ( UInt32 j = 0U; j < n; ++j )
        {
            if ( j == i )
                continue;
            const size_t bj = static_cast< size_t >( j ) * 3U;
            const Float64 dx = args.pos[ bj ]      - xi;
            const Float64 dy = args.pos[ bj + 1U ] - yi;
            const Float64 dz = args.pos[ bj + 2U ] - zi;
            const Float64 distSq = dx * dx + dy * dy + dz * dz + epsSq;
            if ( distSq <= 0.0 )
                continue;
            const Float64 invDist = 1.0 / sqrt( distSq );
            const Float64 invDist3 = invDist * invDist * invDist;
            const Float64 s = G * args.mass[ j ] * invDist3;
            ax += dx * s;
            ay += dy * s;
            az += dz * s;
        }

        args.outAcc[ bi ]      = ax;
        args.outAcc[ bi + 1U ] = ay;
        args.outAcc[ bi + 2U ] = az;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::KeplerPropagateF64Scalar( void*, const SPhysicsKeplerPropagateF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.vel )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 mu = ( GUCEF_NULL != args.mu ) ? args.mu[ i ] : args.defaultMu;
        const SOrbitalStateVector st(
            MATH::CTVector3D< Float64 >( args.pos[ b ], args.pos[ b + 1U ], args.pos[ b + 2U ] ),
            MATH::CTVector3D< Float64 >( args.vel[ b ], args.vel[ b + 1U ], args.vel[ b + 2U ] ) );
        const SOrbitalStateVector out = COrbitalMechanics::PropagateKeplerUniversal( st, mu, args.dt );
        args.pos[ b ]      = out.position.x;
        args.pos[ b + 1U ] = out.position.y;
        args.pos[ b + 2U ] = out.position.z;
        args.vel[ b ]      = out.velocity.x;
        args.vel[ b + 1U ] = out.velocity.y;
        args.vel[ b + 2U ] = out.velocity.z;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::AtmoDragF64Scalar( void*, const SPhysicsAtmoDragF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.vel ||
         GUCEF_NULL == args.dragAreaOverMass || GUCEF_NULL == args.outAcc )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 px = args.pos[ b ];
        const Float64 py = args.pos[ b + 1U ];
        const Float64 pz = args.pos[ b + 2U ];
        const Float64 vx = args.vel[ b ];
        const Float64 vy = args.vel[ b + 1U ];
        const Float64 vz = args.vel[ b + 2U ];
        const Float64 alt = sqrt( px * px + py * py + pz * pz ) - args.planetRadiusM;

        Float64 rho = 0.0;
        if ( args.useUS76 != 0U )
        {
            const SAtmosphereSample sample = CPlanetaryAtmosphere::EvaluateUSStandard1976( alt );
            rho = sample.densityKgM3;
        }
        else if ( args.scaleHeightM > 0.0 && args.surfaceDensityKgM3 > 0.0 )
        {
            rho = args.surfaceDensityKgM3 * exp( -alt / args.scaleHeightM );
        }

        const Float64 speed = sqrt( vx * vx + vy * vy + vz * vz );
        const Float64 k = -0.5 * rho * args.dragAreaOverMass[ i ] * speed;
        args.outAcc[ b ]      = k * vx;
        args.outAcc[ b + 1U ] = k * vy;
        args.outAcc[ b + 2U ] = k * vz;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::ChargedParticleBorisF64Scalar( void*, const SPhysicsChargedParticleBorisF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.vel ||
         GUCEF_NULL == args.chargeC || GUCEF_NULL == args.massKg )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 invC2 = 1.0 / ( c * c );
    const Float64 halfDt = 0.5 * args.dt;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const Float64 m = args.massKg[ i ];
        if ( m <= 0.0 )
            continue;
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 qOverM = args.chargeC[ i ] / m;

        const Float64 vx = args.vel[ b ];
        const Float64 vy = args.vel[ b + 1U ];
        const Float64 vz = args.vel[ b + 2U ];
        const Float64 v2 = vx * vx + vy * vy + vz * vz;
        const Float64 beta2 = ( v2 * invC2 < 0.9999999999 ) ? ( v2 * invC2 ) : 0.9999999999;
        const Float64 gamma = 1.0 / sqrt( 1.0 - beta2 );

        /* Relativistic proper velocity u = gamma * v */
        const Float64 uMinusX = gamma * vx + qOverM * args.ex * halfDt;
        const Float64 uMinusY = gamma * vy + qOverM * args.ey * halfDt;
        const Float64 uMinusZ = gamma * vz + qOverM * args.ez * halfDt;

        const Float64 uMinus2 = uMinusX * uMinusX + uMinusY * uMinusY + uMinusZ * uMinusZ;
        const Float64 gammaMinus = sqrt( 1.0 + uMinus2 * invC2 );
        const Float64 tScale = ( qOverM * halfDt ) / gammaMinus;
        const Float64 tx = tScale * args.bx;
        const Float64 ty = tScale * args.by;
        const Float64 tz = tScale * args.bz;

        const Float64 uPrimeX = uMinusX + ( uMinusY * tz - uMinusZ * ty );
        const Float64 uPrimeY = uMinusY + ( uMinusZ * tx - uMinusX * tz );
        const Float64 uPrimeZ = uMinusZ + ( uMinusX * ty - uMinusY * tx );

        const Float64 sScale = 2.0 / ( 1.0 + tx * tx + ty * ty + tz * tz );
        const Float64 sx = sScale * tx;
        const Float64 sy = sScale * ty;
        const Float64 sz = sScale * tz;

        const Float64 uPlusX = uMinusX + ( uPrimeY * sz - uPrimeZ * sy );
        const Float64 uPlusY = uMinusY + ( uPrimeZ * sx - uPrimeX * sz );
        const Float64 uPlusZ = uMinusZ + ( uPrimeX * sy - uPrimeY * sx );

        const Float64 uNewX = uPlusX + qOverM * args.ex * halfDt;
        const Float64 uNewY = uPlusY + qOverM * args.ey * halfDt;
        const Float64 uNewZ = uPlusZ + qOverM * args.ez * halfDt;

        const Float64 uNew2 = uNewX * uNewX + uNewY * uNewY + uNewZ * uNewZ;
        const Float64 invGammaNew = 1.0 / sqrt( 1.0 + uNew2 * invC2 );

        const Float64 vnX = uNewX * invGammaNew;
        const Float64 vnY = uNewY * invGammaNew;
        const Float64 vnZ = uNewZ * invGammaNew;

        args.vel[ b ]      = vnX;
        args.vel[ b + 1U ] = vnY;
        args.vel[ b + 2U ] = vnZ;
        args.pos[ b ]      += vnX * args.dt;
        args.pos[ b + 1U ] += vnY * args.dt;
        args.pos[ b + 2U ] += vnZ * args.dt;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::CoulombNBodyF64Scalar( void*, const SPhysicsCoulombNBodyF64Args& args )
{
    if ( args.targetCount == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.chargeC || GUCEF_NULL == args.massKg || GUCEF_NULL == args.outAcc ||
         args.targetBegin > args.bodyCount || args.targetCount > ( args.bodyCount - args.targetBegin ) )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 k = args.coulombK;
    const Float64 epsSq = args.softeningSq;
    const UInt32 n = args.bodyCount;
    const UInt32 end = args.targetBegin + args.targetCount;

    for ( UInt32 i = args.targetBegin; i < end; ++i )
    {
        const size_t bi = static_cast< size_t >( i ) * 3U;
        const Float64 mi = args.massKg[ i ];
        if ( mi <= 0.0 )
        {
            args.outAcc[ bi ] = 0.0;
            args.outAcc[ bi + 1U ] = 0.0;
            args.outAcc[ bi + 2U ] = 0.0;
            continue;
        }
        const Float64 xi = args.pos[ bi ];
        const Float64 yi = args.pos[ bi + 1U ];
        const Float64 zi = args.pos[ bi + 2U ];
        const Float64 kQiOverM = ( k * args.chargeC[ i ] ) / mi;
        Float64 ax = 0.0;
        Float64 ay = 0.0;
        Float64 az = 0.0;

        for ( UInt32 j = 0U; j < n; ++j )
        {
            if ( j == i )
                continue;
            const size_t bj = static_cast< size_t >( j ) * 3U;
            /* Vector from j to i: like charges repel */
            const Float64 dx = xi - args.pos[ bj ];
            const Float64 dy = yi - args.pos[ bj + 1U ];
            const Float64 dz = zi - args.pos[ bj + 2U ];
            const Float64 distSq = dx * dx + dy * dy + dz * dz + epsSq;
            if ( distSq <= 0.0 )
                continue;
            const Float64 invDist = 1.0 / sqrt( distSq );
            const Float64 invDist3 = invDist * invDist * invDist;
            const Float64 s = kQiOverM * args.chargeC[ j ] * invDist3;
            ax += dx * s;
            ay += dy * s;
            az += dz * s;
        }

        args.outAcc[ bi ]      = ax;
        args.outAcc[ bi + 1U ] = ay;
        args.outAcc[ bi + 2U ] = az;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::IsotopeDecayBatchF64Scalar( void*, const SPhysicsIsotopeDecayBatchF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.nucleiCount || GUCEF_NULL == args.halfLifeS )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const Float64 n0 = args.nucleiCount[ i ];
        const Float64 tHalf = args.halfLifeS[ i ];
        const Float64 nNow = CNuclearPhysics::ComputeRemainingQuantity( n0, tHalf, args.dt );
        args.nucleiCount[ i ] = nNow;

        const Float64 act = CNuclearPhysics::ComputeActivityBq( nNow, tHalf );
        if ( GUCEF_NULL != args.outActivityBq )
            args.outActivityBq[ i ] = act;
        if ( GUCEF_NULL != args.outDecayHeatW )
        {
            const Float64 eMeV = ( GUCEF_NULL != args.decayEnergyMeV ) ? args.decayEnergyMeV[ i ] : 0.0;
            args.outDecayHeatW[ i ] = CNuclearPhysics::ComputeDecayHeatPowerW( act, eMeV );
        }
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::SchwarzschildGeodesicBatchF64Scalar( void*, const SPhysicsSchwarzschildGeodesicBatchF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.r || GUCEF_NULL == args.phi || GUCEF_NULL == args.pr ||
         GUCEF_NULL == args.angularMomentumL || GUCEF_NULL == args.isNull || GUCEF_NULL == args.captured )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        SSchwarzschildGeodesicState st;
        st.r = args.r[ i ];
        st.phi = args.phi[ i ];
        st.pr = args.pr[ i ];
        st.angularMomentumL = args.angularMomentumL[ i ];
        st.energyE = ( GUCEF_NULL != args.energyE ) ? args.energyE[ i ] : 1.0;
        st.isNull = ( args.isNull[ i ] != 0U );
        st.captured = ( args.captured[ i ] != 0U );

        CBlackHolePhysics::PropagateSchwarzschildGeodesic( st, args.massKg, args.dLambda, args.subSteps );

        args.r[ i ] = st.r;
        args.phi[ i ] = st.phi;
        args.pr[ i ] = st.pr;
        args.captured[ i ] = st.captured ? 1U : 0U;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::LennardJonesNBodyF64Scalar( void*, const SPhysicsLennardJonesNBodyF64Args& args )
{
    if ( args.targetCount == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.massKg || GUCEF_NULL == args.outAcc ||
         args.targetBegin > args.bodyCount || args.targetCount > ( args.bodyCount - args.targetBegin ) )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 eps = args.epsilon;
    const Float64 sig2 = args.sigma * args.sigma;
    const Float64 rCut2 = ( args.cutoffRadius > 0.0 ) ? ( args.cutoffRadius * args.cutoffRadius ) : 0.0;
    const UInt32 n = args.bodyCount;
    const UInt32 end = args.targetBegin + args.targetCount;

    for ( UInt32 i = args.targetBegin; i < end; ++i )
    {
        const size_t bi = static_cast< size_t >( i ) * 3U;
        const Float64 mi = args.massKg[ i ];
        if ( mi <= 0.0 )
        {
            args.outAcc[ bi ] = 0.0; args.outAcc[ bi + 1U ] = 0.0; args.outAcc[ bi + 2U ] = 0.0;
            continue;
        }
        const Float64 xi = args.pos[ bi ];
        const Float64 yi = args.pos[ bi + 1U ];
        const Float64 zi = args.pos[ bi + 2U ];
        Float64 fx = 0.0, fy = 0.0, fz = 0.0;

        for ( UInt32 j = 0U; j < n; ++j )
        {
            if ( j == i ) continue;
            const size_t bj = static_cast< size_t >( j ) * 3U;
            const Float64 dx = xi - args.pos[ bj ];
            const Float64 dy = yi - args.pos[ bj + 1U ];
            const Float64 dz = zi - args.pos[ bj + 2U ];
            const Float64 r2 = dx * dx + dy * dy + dz * dz;
            if ( r2 <= 0.0 || ( rCut2 > 0.0 && r2 > rCut2 ) )
                continue;
            const Float64 invR2 = 1.0 / r2;
            const Float64 sr2 = sig2 * invR2;
            const Float64 sr6 = sr2 * sr2 * sr2;
            const Float64 fOverR = 24.0 * eps * invR2 * ( 2.0 * sr6 * sr6 - sr6 );
            fx += dx * fOverR;
            fy += dy * fOverR;
            fz += dz * fOverR;
        }

        const Float64 invM = 1.0 / mi;
        args.outAcc[ bi ]      = fx * invM;
        args.outAcc[ bi + 1U ] = fy * invM;
        args.outAcc[ bi + 2U ] = fz * invM;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::YukawaScreenedNBodyF64Scalar( void*, const SPhysicsYukawaScreenedNBodyF64Args& args )
{
    if ( args.targetCount == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.charge || GUCEF_NULL == args.massKg || GUCEF_NULL == args.outAcc ||
         args.targetBegin > args.bodyCount || args.targetCount > ( args.bodyCount - args.targetBegin ) )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 g = args.couplingG;
    const Float64 kappa = args.screeningKappa;
    const Float64 epsSq = args.softeningSq;
    const UInt32 n = args.bodyCount;
    const UInt32 end = args.targetBegin + args.targetCount;

    for ( UInt32 i = args.targetBegin; i < end; ++i )
    {
        const size_t bi = static_cast< size_t >( i ) * 3U;
        const Float64 mi = args.massKg[ i ];
        if ( mi <= 0.0 )
        {
            args.outAcc[ bi ] = 0.0; args.outAcc[ bi + 1U ] = 0.0; args.outAcc[ bi + 2U ] = 0.0;
            continue;
        }
        const Float64 xi = args.pos[ bi ];
        const Float64 yi = args.pos[ bi + 1U ];
        const Float64 zi = args.pos[ bi + 2U ];
        const Float64 gQiOverM = ( g * args.charge[ i ] ) / mi;
        Float64 ax = 0.0, ay = 0.0, az = 0.0;

        for ( UInt32 j = 0U; j < n; ++j )
        {
            if ( j == i ) continue;
            const size_t bj = static_cast< size_t >( j ) * 3U;
            const Float64 dx = xi - args.pos[ bj ];
            const Float64 dy = yi - args.pos[ bj + 1U ];
            const Float64 dz = zi - args.pos[ bj + 2U ];
            const Float64 r2 = dx * dx + dy * dy + dz * dz + epsSq;
            if ( r2 <= 0.0 ) continue;
            const Float64 r = sqrt( r2 );
            const Float64 invR3 = 1.0 / ( r2 * r );
            const Float64 s = gQiOverM * args.charge[ j ] * exp( -kappa * r ) * ( 1.0 + kappa * r ) * invR3;
            ax += dx * s;
            ay += dy * s;
            az += dz * s;
        }

        args.outAcc[ bi ]      = ax;
        args.outAcc[ bi + 1U ] = ay;
        args.outAcc[ bi + 2U ] = az;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::AerodynamicLiftDragF64Scalar( void*, const SPhysicsAerodynamicLiftDragF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.densityKgM3 || GUCEF_NULL == args.speedMS || GUCEF_NULL == args.refAreaM2 ||
         GUCEF_NULL == args.cl || GUCEF_NULL == args.cd || GUCEF_NULL == args.outLiftN || GUCEF_NULL == args.outDragN )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const Float64 qS = 0.5 * args.densityKgM3[ i ] * args.speedMS[ i ] * args.speedMS[ i ] * args.refAreaM2[ i ];
        args.outLiftN[ i ] = qS * args.cl[ i ];
        args.outDragN[ i ] = qS * args.cd[ i ];
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::Wave1DStepF64Scalar( void*, const SPhysicsWave1DStepF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.uPrev || GUCEF_NULL == args.uCurr || GUCEF_NULL == args.uNext || args.gridBegin < 1U )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 cflSq = args.cflSq;
    const UInt32 end = args.gridBegin + args.count;
    for ( UInt32 i = args.gridBegin; i < end; ++i )
    {
        const Float64 c = args.uCurr[ i ];
        args.uNext[ i ] = 2.0 * c - args.uPrev[ i ] + cflSq * ( args.uCurr[ i + 1U ] - 2.0 * c + args.uCurr[ i - 1U ] );
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::HairStrandStepF64Scalar( void*, const SPhysicsHairStrandStepF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.pos || GUCEF_NULL == args.prevPos || GUCEF_NULL == args.restLen || args.particlesPerStrand < 2U )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const UInt32 pps = args.particlesPerStrand;
    const UInt32 segs = pps - 1U;
    const UInt32 iters = ( args.solverIterations > 0U ) ? args.solverIterations : 1U;
    const Float64 velKeep = ( args.damping <= 0.0 ) ? 1.0 : ( ( args.damping >= 1.0 ) ? 0.0 : ( 1.0 - args.damping ) );
    const Float64 accX = args.gravityX + args.windX;
    const Float64 accY = args.gravityY + args.windY;
    const Float64 accZ = args.gravityZ + args.windZ;
    const Float64 dtSq = args.dt * args.dt;

    for ( UInt32 s = 0U; s < args.count; ++s )
    {
        Float64* sp = args.pos + static_cast< size_t >( s ) * pps * 3U;
        Float64* spp = args.prevPos + static_cast< size_t >( s ) * pps * 3U;
        const Float64* rl = args.restLen + static_cast< size_t >( s ) * segs;

        /* Verlet predict (particle 0 is pinned root) */
        for ( UInt32 p = 1U; p < pps; ++p )
        {
            const size_t b = static_cast< size_t >( p ) * 3U;
            const Float64 cx = sp[ b ];
            const Float64 cy = sp[ b + 1U ];
            const Float64 cz = sp[ b + 2U ];
            const Float64 vx = ( cx - spp[ b ] ) * velKeep;
            const Float64 vy = ( cy - spp[ b + 1U ] ) * velKeep;
            const Float64 vz = ( cz - spp[ b + 2U ] ) * velKeep;
            spp[ b ]      = cx;
            spp[ b + 1U ] = cy;
            spp[ b + 2U ] = cz;
            sp[ b ]       = cx + vx + accX * dtSq;
            sp[ b + 1U ]  = cy + vy + accY * dtSq;
            sp[ b + 2U ]  = cz + vz + accZ * dtSq;
        }

        /* Distance constraint projection */
        for ( UInt32 it = 0U; it < iters; ++it )
        {
            for ( UInt32 e = 0U; e < segs; ++e )
            {
                const size_t a = static_cast< size_t >( e ) * 3U;
                const size_t b = static_cast< size_t >( e + 1U ) * 3U;
                const Float64 dx = sp[ b ]      - sp[ a ];
                const Float64 dy = sp[ b + 1U ] - sp[ a + 1U ];
                const Float64 dz = sp[ b + 2U ] - sp[ a + 2U ];
                const Float64 len = sqrt( dx * dx + dy * dy + dz * dz );
                if ( len <= 1.0e-12 )
                    continue;
                const Float64 diff = ( len - rl[ e ] ) / len;
                if ( e == 0U )
                {
                    sp[ b ]      -= dx * diff;
                    sp[ b + 1U ] -= dy * diff;
                    sp[ b + 2U ] -= dz * diff;
                }
                else
                {
                    const Float64 hDiff = 0.5 * diff;
                    sp[ a ]      += dx * hDiff;
                    sp[ a + 1U ] += dy * hDiff;
                    sp[ a + 2U ] += dz * hDiff;
                    sp[ b ]      -= dx * hDiff;
                    sp[ b + 1U ] -= dy * hDiff;
                    sp[ b + 2U ] -= dz * hDiff;
                }
            }
        }
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::ShallowWaterStepF64Scalar( void*, const SPhysicsShallowWaterStepF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.hPrev || GUCEF_NULL == args.hCurr || GUCEF_NULL == args.hNext ||
         args.nx < 3U || args.nz < 3U )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const UInt32 nx = args.nx;
    const UInt32 nz = args.nz;
    const UInt32 total = nx * nz;
    if ( args.cellBegin > total || args.count > ( total - args.cellBegin ) )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 cflSq = args.cflSq;
    const Float64 damp = args.dampingFactor;
    const UInt32 end = args.cellBegin + args.count;

    for ( UInt32 idx = args.cellBegin; idx < end; ++idx )
    {
        const UInt32 z = idx / nx;
        const UInt32 x = idx - z * nx;
        if ( x == 0U || x == ( nx - 1U ) || z == 0U || z == ( nz - 1U ) )
        {
            args.hNext[ idx ] = args.hCurr[ idx ];
            continue;
        }
        const Float64 c = args.hCurr[ idx ];
        const Float64 lap = args.hCurr[ idx - 1U ] + args.hCurr[ idx + 1U ] +
                            args.hCurr[ idx - nx ] + args.hCurr[ idx + nx ] - 4.0 * c;
        args.hNext[ idx ] = c + ( c - args.hPrev[ idx ] ) * damp + cflSq * lap;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::TerrainImprintF64Scalar( void*, const SPhysicsTerrainImprintF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.contactPressure || GUCEF_NULL == args.tireWidthB || GUCEF_NULL == args.outSinkage )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    STerrainBekkerWongParams params;
    params.kc = args.kc;
    params.kphi = args.kphi;
    params.n = args.n;
    params.elastoplasticRecovery = args.elastoplasticRecovery;
    params.bermRatio = 0.0;
    params.maxSinkage = args.maxSinkage;

    const Float64 plasticFactor = ( args.elastoplasticRecovery <= 0.0 ) ? 1.0 :
                                  ( ( args.elastoplasticRecovery >= 1.0 ) ? 0.0 : ( 1.0 - args.elastoplasticRecovery ) );

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const Float64 z = CPhysicsDeformableTerrain::ComputeBekkerWongSinkage(
            args.contactPressure[ i ], args.tireWidthB[ i ], params );
        args.outSinkage[ i ] = z;
        if ( GUCEF_NULL != args.outRutDepth )
            args.outRutDepth[ i ] = z * plasticFactor;
    }

    return MATH::MATHSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

MATH::TMathStatus
CPhysicsBatchKernels::PhysicsLodEvalF64Scalar( void*, const SPhysicsPhysicsLodEvalF64Args& args )
{
    if ( args.count == 0U )
        return MATH::MATHSTATUS_OK;
    if ( GUCEF_NULL == args.bodyPos || GUCEF_NULL == args.outDistance || GUCEF_NULL == args.outTier )
        return MATH::MATHSTATUS_INVALID_OPERAND;

    const Float64 ox = args.observerX;
    const Float64 oy = args.observerY;
    const Float64 oz = args.observerZ;
    const Float64 dFull = args.fullMaxDist;
    const Float64 dRed = args.reducedMaxDist;
    const Float64 dKin = args.kinematicMaxDist;
    const Float64 hyst = ( args.hysteresis > 0.0 ) ? args.hysteresis : 0.0;

    for ( UInt32 i = 0U; i < args.count; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 dx = args.bodyPos[ b ]      - ox;
        const Float64 dy = args.bodyPos[ b + 1U ] - oy;
        const Float64 dz = args.bodyPos[ b + 2U ] - oz;
        const Float64 dist = sqrt( dx * dx + dy * dy + dz * dz );
        args.outDistance[ i ] = dist;

        const bool hasPrev = ( GUCEF_NULL != args.prevTier );
        const UInt8 prev = hasPrev ? args.prevTier[ i ] : 255U;

        UInt8 tier = 3U;
        if ( !hasPrev || prev > 3U )
        {
            if ( dist <= dFull ) tier = 0U;
            else if ( dist <= dRed ) tier = 1U;
            else if ( dist <= dKin ) tier = 2U;
            else tier = 3U;
        }
        else
        {
            tier = prev;
            if ( tier == 0U )
            {
                if ( dist > dKin + hyst ) tier = 3U;
                else if ( dist > dRed + hyst ) tier = 2U;
                else if ( dist > dFull + hyst ) tier = 1U;
            }
            else if ( tier == 1U )
            {
                if ( dist <= dFull - hyst ) tier = 0U;
                else if ( dist > dKin + hyst ) tier = 3U;
                else if ( dist > dRed + hyst ) tier = 2U;
            }
            else if ( tier == 2U )
            {
                if ( dist <= dFull - hyst ) tier = 0U;
                else if ( dist <= dRed - hyst ) tier = 1U;
                else if ( dist > dKin + hyst ) tier = 3U;
            }
            else
            {
                if ( dist <= dFull - hyst ) tier = 0U;
                else if ( dist <= dRed - hyst ) tier = 1U;
                else if ( dist <= dKin - hyst ) tier = 2U;
            }
        }

        args.outTier[ i ] = tier;
    }

    return MATH::MATHSTATUS_OK;
}

const char*
CPhysicsBatchKernels::GetKernelId( UInt32 kernelId )
{
    switch ( kernelId )
    {
        case PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32:  return "PHYSICS.IntegrateVelocities.F32";
        case PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F64:  return "PHYSICS.IntegrateVelocities.F64";
        case PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64: return "PHYSICS.IntegrateVelocities.FX64";
        case PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32:   return "PHYSICS.IntegratePositions.F32";
        case PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F64:   return "PHYSICS.IntegratePositions.F64";
        case PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_FX64:  return "PHYSICS.IntegratePositions.FX64";
        case PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32:  return "PHYSICS.UpdateWorldInertia.F32";
        case PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F64:  return "PHYSICS.UpdateWorldInertia.F64";
        case PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_FX64: return "PHYSICS.UpdateWorldInertia.FX64";
        case PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32:         return "PHYSICS.UpdateBounds.F32";
        case PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F64:         return "PHYSICS.UpdateBounds.F64";
        case PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32:  return "PHYSICS.SpherePairContacts.F32";
        case PHYSICSBATCHKERNEL_CAPSULE_PAIR_CONTACTS_F32: return "PHYSICS.CapsulePairContacts.F32";
        case PHYSICSBATCHKERNEL_BOX_PAIR_CONTACTS_F32:     return "PHYSICS.BoxPairContacts.F32";
        case PHYSICSBATCHKERNEL_FLUID_PREDICT_F32:         return "PHYSICS.FluidPredict.F32";
        case PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32:  return "PHYSICS.ClothDistanceColor.F32";
        case PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32:return "PHYSICS.ForceFieldEvalBodies.F32";
        case PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32:       return "PHYSICS.QueryRayBatch.F32";
        case PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64:              return "PHYSICS.NBodyGravity.F64";
        case PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64:           return "PHYSICS.KeplerPropagate.F64";
        case PHYSICSBATCHKERNEL_ATMO_DRAG_F64:                  return "PHYSICS.AtmoDrag.F64";
        case PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64:     return "PHYSICS.ChargedParticleBoris.F64";
        case PHYSICSBATCHKERNEL_COULOMB_NBODY_F64:              return "PHYSICS.CoulombNBody.F64";
        case PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64:        return "PHYSICS.IsotopeDecayBatch.F64";
        case PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64: return "PHYSICS.SchwarzschildGeodesicBatch.F64";
        case PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64:        return "PHYSICS.LennardJonesNBody.F64";
        case PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64:      return "PHYSICS.YukawaScreenedNBody.F64";
        case PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64:      return "PHYSICS.AerodynamicLiftDrag.F64";
        case PHYSICSBATCHKERNEL_WAVE1D_STEP_F64:                return "PHYSICS.Wave1DStep.F64";
        case PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64:           return "PHYSICS.HairStrandStep.F64";
        case PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64:         return "PHYSICS.ShallowWaterStep.F64";
        case PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64:            return "PHYSICS.TerrainImprint.F64";
        case PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64:           return "PHYSICS.PhysicsLodEval.F64";
        default: return GUCEF_NULL;
    }
}

bool
CPhysicsBatchKernels::IsKernelAlwaysDeterministic( UInt32 kernelId )
{
    return PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64 == kernelId
        || PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_FX64 == kernelId
        || PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_FX64 == kernelId;
}

UInt32
CPhysicsBatchKernels::RegisterBuiltInKernels( MATH::CMathBatchDispatcher& dispatcher, const void* owner )
{GUCEF_TRACE;

    if ( GUCEF_NULL == owner )
        return 0U;

    UInt32 registered = 0U;

    // GUCEF_STRUCT_JUSTIFIED: table descriptor local to RegisterBuiltInKernels
    struct SKernelEntry
    {
        UInt32 id;
        MATH::TMathBatchGenericFunction scalarFn;
        MATH::TMathBatchGenericFunction simdFn;
    };

    const SKernelEntry table[ PHYSICSBATCHKERNEL_COUNT ] =
    {
        { PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegrateVelocitiesF32Scalar ),  reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegrateVelocitiesF32Simd ) },
        { PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F64,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegrateVelocitiesF64Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64, reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegrateVelocitiesFx64Scalar ), GUCEF_NULL },
        { PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32,   reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegratePositionsF32Scalar ),   reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegratePositionsF32Simd ) },
        { PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F64,   reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegratePositionsF64Scalar ),   GUCEF_NULL },
        { PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_FX64,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &IntegratePositionsFx64Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &UpdateWorldInertiaF32Scalar ),   GUCEF_NULL },
        { PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F64,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &UpdateWorldInertiaF64Scalar ),   GUCEF_NULL },
        { PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_FX64, reinterpret_cast< MATH::TMathBatchGenericFunction >( &UpdateWorldInertiaFx64Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &UpdateBoundsF32Scalar ),         GUCEF_NULL },
        { PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F64,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &UpdateBoundsF64Scalar ),         GUCEF_NULL },
        { PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &SpherePairContactsF32Scalar ),   reinterpret_cast< MATH::TMathBatchGenericFunction >( &SpherePairContactsF32Simd ) },
        { PHYSICSBATCHKERNEL_CAPSULE_PAIR_CONTACTS_F32, reinterpret_cast< MATH::TMathBatchGenericFunction >( &CapsulePairContactsF32Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_BOX_PAIR_CONTACTS_F32,      reinterpret_cast< MATH::TMathBatchGenericFunction >( &BoxPairContactsF32Scalar ),       GUCEF_NULL },
        { PHYSICSBATCHKERNEL_FLUID_PREDICT_F32,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &FluidPredictF32Scalar ),          reinterpret_cast< MATH::TMathBatchGenericFunction >( &FluidPredictF32Simd ) },
        { PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32,   reinterpret_cast< MATH::TMathBatchGenericFunction >( &ClothDistanceColorF32Scalar ),    GUCEF_NULL },
        { PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32, reinterpret_cast< MATH::TMathBatchGenericFunction >( &ForceFieldEvalBodiesF32Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32,        reinterpret_cast< MATH::TMathBatchGenericFunction >( &QueryRayBatchF32Scalar ),         GUCEF_NULL },
        { PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &NBodyGravityF64Scalar ),          GUCEF_NULL },
        { PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64,       reinterpret_cast< MATH::TMathBatchGenericFunction >( &KeplerPropagateF64Scalar ),       GUCEF_NULL },
        { PHYSICSBATCHKERNEL_ATMO_DRAG_F64,                     reinterpret_cast< MATH::TMathBatchGenericFunction >( &AtmoDragF64Scalar ),                     GUCEF_NULL },
        { PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64,        reinterpret_cast< MATH::TMathBatchGenericFunction >( &ChargedParticleBorisF64Scalar ),        GUCEF_NULL },
        { PHYSICSBATCHKERNEL_COULOMB_NBODY_F64,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &CoulombNBodyF64Scalar ),                 GUCEF_NULL },
        { PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64,           reinterpret_cast< MATH::TMathBatchGenericFunction >( &IsotopeDecayBatchF64Scalar ),           GUCEF_NULL },
        { PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &SchwarzschildGeodesicBatchF64Scalar ),  GUCEF_NULL },
        { PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64,           reinterpret_cast< MATH::TMathBatchGenericFunction >( &LennardJonesNBodyF64Scalar ),           GUCEF_NULL },
        { PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &YukawaScreenedNBodyF64Scalar ),         GUCEF_NULL },
        { PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &AerodynamicLiftDragF64Scalar ),         GUCEF_NULL },
        { PHYSICSBATCHKERNEL_WAVE1D_STEP_F64,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &Wave1DStepF64Scalar ),                 GUCEF_NULL },
        { PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64,            reinterpret_cast< MATH::TMathBatchGenericFunction >( &HairStrandStepF64Scalar ),            GUCEF_NULL },
        { PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &ShallowWaterStepF64Scalar ),          GUCEF_NULL },
        { PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64,             reinterpret_cast< MATH::TMathBatchGenericFunction >( &TerrainImprintF64Scalar ),             GUCEF_NULL },
        { PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64,            reinterpret_cast< MATH::TMathBatchGenericFunction >( &PhysicsLodEvalF64Scalar ),            GUCEF_NULL }
    };

    for ( UInt32 i = 0; i < PHYSICSBATCHKERNEL_COUNT; ++i )
    {
        const MATH::TMathBatchKernel k = static_cast< MATH::TMathBatchKernel >( table[ i ].id );
        const char* idStr = GetKernelId( table[ i ].id );
        if ( !dispatcher.RegisterExternalKernel( k, idStr, IsKernelAlwaysDeterministic( table[ i ].id ), owner ) )
            continue;

        MATH::SMathBatchProvider scalarProv;
        scalarProv.tier = MATH::MATHBATCHTIER_SCALAR;
        scalarProv.name = "gucefPHYSICS scalar";
        scalarProv.function = table[ i ].scalarFn;
        scalarProv.minCount = 0U;
        scalarProv.maxCount = 0xFFFFFFFFU;
        scalarProv.flags = MATH::MATHPROVIDER_BITEXACT;
        scalarProv.alignment = 0U;
        scalarProv.requiredCpuFeatures = 0ULL;
        scalarProv.context = GUCEF_NULL;
        if ( dispatcher.RegisterProvider( k, scalarProv, owner ) )
            ++registered;

#if GUCEF_MATH_SIMD_HAVE_SSE2
        if ( GUCEF_NULL != table[ i ].simdFn )
        {
            MATH::SMathBatchProvider simdProv;
            simdProv.tier = MATH::MATHBATCHTIER_SIMD;
            simdProv.name = "gucefPHYSICS SSE2 bit-exact";
            simdProv.function = table[ i ].simdFn;
            simdProv.minCount = 4U;
            simdProv.maxCount = 0xFFFFFFFFU;
            simdProv.flags = MATH::MATHPROVIDER_BITEXACT;
            simdProv.alignment = 0U;
            simdProv.requiredCpuFeatures = 0ULL;
            simdProv.context = GUCEF_NULL;
            dispatcher.RegisterProvider( k, simdProv, owner );
        }
#endif
    }

    return registered;
}

UInt32
CPhysicsBatchKernels::UnregisterBuiltInKernels( MATH::CMathBatchDispatcher& dispatcher, const void* owner )
{GUCEF_TRACE;

    if ( GUCEF_NULL == owner )
        return 0U;
    return dispatcher.UnregisterProviders( owner );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
