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

#include "gucefPHYSICS_CPhysicsHairGroom.h"

#include <cmath>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      LOCAL HELPERS                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
HairClampF64( Float64 v, Float64 lo, Float64 hi )
{
    if ( v < lo )
        return lo;
    if ( v > hi )
        return hi;
    return v;
}

static Float64
HairAbsF64( Float64 v )
{
    return ( v < 0.0 ) ? -v : v;
}

static Float64
HairMaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static SHairVec3
HairVecSub( const SHairVec3& a, const SHairVec3& b )
{
    return SHairVec3( a.x - b.x, a.y - b.y, a.z - b.z );
}

static SHairVec3
HairVecAdd( const SHairVec3& a, const SHairVec3& b )
{
    return SHairVec3( a.x + b.x, a.y + b.y, a.z + b.z );
}

static SHairVec3
HairVecScale( const SHairVec3& a, Float64 s )
{
    return SHairVec3( a.x * s, a.y * s, a.z * s );
}

static Float64
HairVecDot( const SHairVec3& a, const SHairVec3& b )
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Float64
HairVecLen( const SHairVec3& a )
{
    return ::sqrt( HairVecDot( a, a ) );
}

static void
HairPushOutCapsule( SHairVec3& pos, const SHairCapsuleCollider& capsule )
{
    if ( capsule.radius <= 0.0 )
        return;

    const SHairVec3 ab = HairVecSub( capsule.b, capsule.a );
    const Float64 abLenSq = HairVecDot( ab, ab );
    Float64 t = 0.0;
    if ( abLenSq > 1.0e-12 )
    {
        t = HairClampF64( HairVecDot( HairVecSub( pos, capsule.a ), ab ) / abLenSq, 0.0, 1.0 );
    }

    const SHairVec3 closest = HairVecAdd( capsule.a, HairVecScale( ab, t ) );
    const SHairVec3 diff = HairVecSub( pos, closest );
    const Float64 distSq = HairVecDot( diff, diff );
    const Float64 rSq = capsule.radius * capsule.radius;

    if ( distSq < rSq )
    {
        if ( distSq > 1.0e-12 )
        {
            const Float64 invDist = 1.0 / ::sqrt( distSq );
            pos.x = closest.x + diff.x * invDist * capsule.radius;
            pos.y = closest.y + diff.y * invDist * capsule.radius;
            pos.z = closest.z + diff.z * invDist * capsule.radius;
        }
        else
        {
            pos.x = closest.x;
            pos.y = closest.y + capsule.radius;
            pos.z = closest.z;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsHairGroom::CPhysicsHairGroom( void )
    : m_config()
    , m_guideStrands()
    , m_colliders()
    , m_childStrands()
    , m_meanScratch()
    , m_meanCountScratch()
    , m_simTime( 0.0 )
    , m_maxStretchError( 0.0 )
{
}

/*-------------------------------------------------------------------------*/

CPhysicsHairGroom::~CPhysicsHairGroom()
{
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::Reset( void )
{
    m_guideStrands.clear();
    m_colliders.clear();
    m_childStrands.clear();
    m_meanScratch.clear();
    m_meanCountScratch.clear();
    m_simTime = 0.0;
    m_maxStretchError = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::SetConfig( const SHairGroomConfig& config )
{
    m_config = config;
}

/*-------------------------------------------------------------------------*/

const SHairGroomConfig&
CPhysicsHairGroom::GetConfig( void ) const
{
    return m_config;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsHairGroom::AddGuideStrand( const SHairStrandDesc& desc )
{
    if ( desc.restPositions.empty() )
        return 0xFFFFFFFFU;

    const UInt32 count = static_cast< UInt32 >( desc.restPositions.size() );
    SGuideStrandState state;
    state.positions = desc.restPositions;
    state.prevPositions = desc.restPositions;
    state.velocities.resize( count, SHairVec3() );
    state.invMass.resize( count, 1.0 );
    state.invMass[ 0 ] = 0.0;
    state.rootTarget = desc.restPositions[ 0 ];
    state.rootToTipStiffnessRoot = HairClampF64( desc.rootToTipStiffnessRoot, 0.0, 1.0 );
    state.rootToTipStiffnessTip = HairClampF64( desc.rootToTipStiffnessTip, 0.0, 1.0 );
    state.dampingRoot = HairClampF64( desc.dampingRoot, 0.0, 1.0 );
    state.dampingTip = HairClampF64( desc.dampingTip, 0.0, 1.0 );
    state.clumpWeight = HairClampF64( desc.clumpWeight, 0.0, 1.0 );
    state.clumpGuideIndex = desc.clumpGuideIndex;

    if ( count > 1U )
    {
        state.restLengths.resize( count - 1U, 0.0 );
        state.lambdas.resize( count - 1U, 0.0 );
        for ( UInt32 i = 0U; i + 1U < count; ++i )
        {
            const SHairVec3 seg = HairVecSub( desc.restPositions[ i + 1U ], desc.restPositions[ i ] );
            state.restLengths[ i ] = HairVecLen( seg );
        }
    }

    const UInt32 index = static_cast< UInt32 >( m_guideStrands.size() );
    m_guideStrands.push_back( state );
    return index;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::AddCapsuleCollider( const SHairCapsuleCollider& collider )
{
    m_colliders.push_back( collider );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::ClearCapsuleColliders( void )
{
    m_colliders.clear();
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::UpdateCapsuleCollider( UInt32 index, const SHairCapsuleCollider& collider )
{
    if ( index < static_cast< UInt32 >( m_colliders.size() ) )
    {
        m_colliders[ index ] = collider;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsHairGroom::AddChildStrand( const SHairChildStrandBind& bind )
{
    const UInt32 index = static_cast< UInt32 >( m_childStrands.size() );
    m_childStrands.push_back( bind );
    return index;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::Step( Float64 dt )
{
    if ( dt <= 0.0 )
        return;

    m_simTime += dt;

    const UInt32 guideCount = static_cast< UInt32 >( m_guideStrands.size() );
    if ( guideCount == 0U )
    {
        m_maxStretchError = 0.0;
        return;
    }

    const UInt32 iterations = ( m_config.solverIterations > 0U ) ? m_config.solverIterations : 1U;
    const Float64 maxStretchRatio = HairMaxF64( m_config.maxStretchRatio, 1.0 );
    const Float64 rootPinStiffness = HairClampF64( m_config.rootPinStiffness, 0.0, 1.0 );
    const Float64 dt2 = dt * dt;
    const Float64 invDt = 1.0 / dt;
    const Float64 clumpBlendBase = 1.0 - ::exp( -8.0 * dt );

    /* Compute mean particle positions across all guide strands for fallback clumping */
    UInt32 maxParticles = 0U;
    for ( UInt32 g = 0U; g < guideCount; ++g )
    {
        const UInt32 n = static_cast< UInt32 >( m_guideStrands[ g ].positions.size() );
        if ( n > maxParticles )
            maxParticles = n;
    }

    m_meanScratch.resize( maxParticles );
    m_meanCountScratch.resize( maxParticles );
    for ( UInt32 i = 0U; i < maxParticles; ++i )
    {
        m_meanScratch[ i ] = SHairVec3();
        m_meanCountScratch[ i ] = 0U;
    }

    for ( UInt32 g = 0U; g < guideCount; ++g )
    {
        const SGuideStrandState& strand = m_guideStrands[ g ];
        const UInt32 n = static_cast< UInt32 >( strand.positions.size() );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            m_meanScratch[ i ].x += strand.positions[ i ].x;
            m_meanScratch[ i ].y += strand.positions[ i ].y;
            m_meanScratch[ i ].z += strand.positions[ i ].z;
            m_meanCountScratch[ i ] += 1U;
        }
    }

    /* Pre-integration snapshot of clump guide positions requires using prevPositions */
    /* Save prevPositions and integrate external forces (gravity + wind + turbulence) */
    for ( UInt32 g = 0U; g < guideCount; ++g )
    {
        SGuideStrandState& strand = m_guideStrands[ g ];
        const UInt32 n = static_cast< UInt32 >( strand.positions.size() );
        if ( n == 0U )
            continue;

        for ( UInt32 i = 0U; i < n; ++i )
        {
            strand.prevPositions[ i ] = strand.positions[ i ];
        }

        const UInt32 segCount = static_cast< UInt32 >( strand.lambdas.size() );
        for ( UInt32 i = 0U; i < segCount; ++i )
        {
            strand.lambdas[ i ] = 0.0;
        }

        /* Update root mass based on rootPinStiffness */
        strand.invMass[ 0 ] = ( rootPinStiffness >= 1.0 ) ? 0.0 : ( 1.0 - rootPinStiffness );
    }

    for ( UInt32 g = 0U; g < guideCount; ++g )
    {
        SGuideStrandState& strand = m_guideStrands[ g ];
        const UInt32 n = static_cast< UInt32 >( strand.positions.size() );
        if ( n == 0U )
            continue;

        const bool hasExplicitClump = ( strand.clumpGuideIndex < guideCount && strand.clumpGuideIndex != g );
        const Float64 clumpPull = strand.clumpWeight * clumpBlendBase;

        for ( UInt32 i = 0U; i < n; ++i )
        {
            const Float64 t = ( n > 1U ) ? ( static_cast< Float64 >( i ) / static_cast< Float64 >( n - 1U ) ) : 0.0;
            const Float64 damp = HairClampF64( strand.dampingRoot + ( strand.dampingTip - strand.dampingRoot ) * t, 0.0, 1.0 );
            const Float64 dampFactor = ( damp >= 1.0 ) ? 0.0 : ::pow( 1.0 - damp, dt * 60.0 );

            if ( i == 0U && rootPinStiffness >= 1.0 )
            {
                strand.positions[ 0 ] = strand.rootTarget;
                continue;
            }

            SHairVec3 acc = HairVecAdd( m_config.gravity, m_config.wind );
            if ( m_config.windTurbulence != 0.0 )
            {
                const Float64 phase = m_simTime * 3.7 + static_cast< Float64 >( g ) * 1.13 + static_cast< Float64 >( i ) * 0.67;
                acc.x += ::sin( phase ) * m_config.windTurbulence;
                acc.y += ::sin( phase * 1.31 + 1.5707963267948966 ) * m_config.windTurbulence * 0.5;
                acc.z += ::cos( phase * 0.89 + 0.73 ) * m_config.windTurbulence;
            }

            strand.velocities[ i ].x = ( strand.velocities[ i ].x + acc.x * dt ) * dampFactor;
            strand.velocities[ i ].y = ( strand.velocities[ i ].y + acc.y * dt ) * dampFactor;
            strand.velocities[ i ].z = ( strand.velocities[ i ].z + acc.z * dt ) * dampFactor;

            strand.positions[ i ].x += strand.velocities[ i ].x * dt;
            strand.positions[ i ].y += strand.velocities[ i ].y * dt;
            strand.positions[ i ].z += strand.velocities[ i ].z * dt;

            if ( i == 0U && rootPinStiffness > 0.0 )
            {
                strand.positions[ 0 ].x += ( strand.rootTarget.x - strand.positions[ 0 ].x ) * rootPinStiffness;
                strand.positions[ 0 ].y += ( strand.rootTarget.y - strand.positions[ 0 ].y ) * rootPinStiffness;
                strand.positions[ 0 ].z += ( strand.rootTarget.z - strand.positions[ 0 ].z ) * rootPinStiffness;
            }
            else if ( i > 0U && clumpPull > 0.0 )
            {
                if ( hasExplicitClump )
                {
                    const SGuideStrandState& targetStrand = m_guideStrands[ strand.clumpGuideIndex ];
                    const UInt32 targetN = static_cast< UInt32 >( targetStrand.prevPositions.size() );
                    if ( targetN > 0U )
                    {
                        const UInt32 targetIdx = ( i < targetN ) ? i : ( targetN - 1U );
                        const SHairVec3& targetPos = targetStrand.prevPositions[ targetIdx ];
                        strand.positions[ i ].x += ( targetPos.x - strand.positions[ i ].x ) * clumpPull;
                        strand.positions[ i ].y += ( targetPos.y - strand.positions[ i ].y ) * clumpPull;
                        strand.positions[ i ].z += ( targetPos.z - strand.positions[ i ].z ) * clumpPull;
                    }
                }
                else if ( m_meanCountScratch[ i ] > 1U )
                {
                    const Float64 invOther = 1.0 / static_cast< Float64 >( m_meanCountScratch[ i ] - 1U );
                    const Float64 tx = ( m_meanScratch[ i ].x - strand.prevPositions[ i ].x ) * invOther;
                    const Float64 ty = ( m_meanScratch[ i ].y - strand.prevPositions[ i ].y ) * invOther;
                    const Float64 tz = ( m_meanScratch[ i ].z - strand.prevPositions[ i ].z ) * invOther;
                    strand.positions[ i ].x += ( tx - strand.positions[ i ].x ) * clumpPull;
                    strand.positions[ i ].y += ( ty - strand.positions[ i ].y ) * clumpPull;
                    strand.positions[ i ].z += ( tz - strand.positions[ i ].z ) * clumpPull;
                }
            }
        }
    }

    const UInt32 colliderCount = static_cast< UInt32 >( m_colliders.size() );

    /* XPBD constraint solve iterations */
    for ( UInt32 iter = 0U; iter < iterations; ++iter )
    {
        for ( UInt32 g = 0U; g < guideCount; ++g )
        {
            SGuideStrandState& strand = m_guideStrands[ g ];
            const UInt32 n = static_cast< UInt32 >( strand.positions.size() );
            if ( n == 0U )
                continue;

            /* Root pin */
            if ( rootPinStiffness >= 1.0 )
            {
                strand.positions[ 0 ] = strand.rootTarget;
            }
            else if ( rootPinStiffness > 0.0 )
            {
                strand.positions[ 0 ].x += ( strand.rootTarget.x - strand.positions[ 0 ].x ) * rootPinStiffness;
                strand.positions[ 0 ].y += ( strand.rootTarget.y - strand.positions[ 0 ].y ) * rootPinStiffness;
                strand.positions[ 0 ].z += ( strand.rootTarget.z - strand.positions[ 0 ].z ) * rootPinStiffness;
            }

            /* Distance constraints with XPBD compliance driven by root-to-tip stiffness curve */
            const UInt32 segCount = ( n > 1U ) ? ( n - 1U ) : 0U;
            for ( UInt32 i = 0U; i < segCount; ++i )
            {
                const Float64 restLen = strand.restLengths[ i ];
                const Float64 t = ( segCount > 1U ) ? ( static_cast< Float64 >( i ) / static_cast< Float64 >( segCount - 1U ) ) : 0.0;
                const Float64 stiffness = HairClampF64(
                    strand.rootToTipStiffnessRoot + ( strand.rootToTipStiffnessTip - strand.rootToTipStiffnessRoot ) * t,
                    0.0, 1.0 );

                SHairVec3& pA = strand.positions[ i ];
                SHairVec3& pB = strand.positions[ i + 1U ];
                const SHairVec3 delta = HairVecSub( pB, pA );
                const Float64 dist = HairVecLen( delta );
                if ( dist <= 1.0e-12 )
                    continue;

                const Float64 wA = strand.invMass[ i ];
                const Float64 wB = strand.invMass[ i + 1U ];
                const Float64 wSum = wA + wB;

                if ( stiffness > 0.0 && wSum > 0.0 )
                {
                    const Float64 oneMinusS = 1.0 - stiffness;
                    const Float64 alpha = oneMinusS * oneMinusS * 0.01;
                    const Float64 alphaTilde = alpha / dt2;
                    const Float64 c = dist - restLen;
                    const Float64 denom = wSum + alphaTilde;
                    const Float64 dLambda = ( -c - alphaTilde * strand.lambdas[ i ] ) / denom;
                    strand.lambdas[ i ] += dLambda;

                    const Float64 invDist = 1.0 / dist;
                    const Float64 nx = delta.x * invDist;
                    const Float64 ny = delta.y * invDist;
                    const Float64 nz = delta.z * invDist;

                    pA.x -= nx * wA * dLambda;
                    pA.y -= ny * wA * dLambda;
                    pA.z -= nz * wA * dLambda;

                    pB.x += nx * wB * dLambda;
                    pB.y += ny * wB * dLambda;
                    pB.z += nz * wB * dLambda;
                }

                /* Hard max stretch ratio clamp from root toward tip */
                if ( restLen > 1.0e-12 )
                {
                    const SHairVec3 postDelta = HairVecSub( pB, pA );
                    const Float64 postDist = HairVecLen( postDelta );
                    const Float64 maxLen = restLen * maxStretchRatio;
                    if ( postDist > maxLen && postDist > 1.0e-12 )
                    {
                        const Float64 scale = maxLen / postDist;
                        pB.x = pA.x + postDelta.x * scale;
                        pB.y = pA.y + postDelta.y * scale;
                        pB.z = pA.z + postDelta.z * scale;
                    }
                }
            }

            /* Capsule-chain collision pushout */
            if ( colliderCount > 0U )
            {
                const UInt32 startIdx = ( rootPinStiffness >= 1.0 ) ? 1U : 0U;
                for ( UInt32 i = startIdx; i < n; ++i )
                {
                    for ( UInt32 c = 0U; c < colliderCount; ++c )
                    {
                        HairPushOutCapsule( strand.positions[ i ], m_colliders[ c ] );
                    }
                }
            }
        }
    }

    /* Update velocities and measure maximum stretch error */
    Float64 maxErr = 0.0;
    for ( UInt32 g = 0U; g < guideCount; ++g )
    {
        SGuideStrandState& strand = m_guideStrands[ g ];
        const UInt32 n = static_cast< UInt32 >( strand.positions.size() );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            strand.velocities[ i ].x = ( strand.positions[ i ].x - strand.prevPositions[ i ].x ) * invDt;
            strand.velocities[ i ].y = ( strand.positions[ i ].y - strand.prevPositions[ i ].y ) * invDt;
            strand.velocities[ i ].z = ( strand.positions[ i ].z - strand.prevPositions[ i ].z ) * invDt;
        }

        const UInt32 segCount = ( n > 1U ) ? ( n - 1U ) : 0U;
        for ( UInt32 i = 0U; i < segCount; ++i )
        {
            const Float64 restLen = strand.restLengths[ i ];
            if ( restLen > 1.0e-12 )
            {
                const Float64 dist = HairVecLen( HairVecSub( strand.positions[ i + 1U ], strand.positions[ i ] ) );
                const Float64 relErr = HairAbsF64( dist - restLen ) / restLen;
                if ( relErr > maxErr )
                    maxErr = relErr;
            }
        }
    }

    m_maxStretchError = maxErr;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::SetRootPosition( UInt32 guideIndex, const SHairVec3& rootPos )
{
    if ( guideIndex >= static_cast< UInt32 >( m_guideStrands.size() ) )
        return;

    SGuideStrandState& strand = m_guideStrands[ guideIndex ];
    strand.rootTarget = rootPos;
    if ( !strand.positions.empty() )
    {
        strand.positions[ 0 ] = rootPos;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsHairGroom::GetGuideStrandCount( void ) const
{
    return static_cast< UInt32 >( m_guideStrands.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsHairGroom::GetGuideParticleCount( UInt32 guideIndex ) const
{
    if ( guideIndex >= static_cast< UInt32 >( m_guideStrands.size() ) )
        return 0U;
    return static_cast< UInt32 >( m_guideStrands[ guideIndex ].positions.size() );
}

/*-------------------------------------------------------------------------*/

SHairVec3
CPhysicsHairGroom::GetGuideParticlePosition( UInt32 guideIndex, UInt32 particleIndex ) const
{
    if ( guideIndex >= static_cast< UInt32 >( m_guideStrands.size() ) )
        return SHairVec3();
    const SGuideStrandState& strand = m_guideStrands[ guideIndex ];
    if ( particleIndex >= static_cast< UInt32 >( strand.positions.size() ) )
        return SHairVec3();
    return strand.positions[ particleIndex ];
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::GetGuideStrandPositions( UInt32 guideIndex, GUCEF::vector< SHairVec3 >& outPositions ) const
{
    outPositions.clear();
    if ( guideIndex >= static_cast< UInt32 >( m_guideStrands.size() ) )
        return;
    outPositions = m_guideStrands[ guideIndex ].positions;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsHairGroom::GetChildStrandCount( void ) const
{
    return static_cast< UInt32 >( m_childStrands.size() );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsHairGroom::EvaluateChildStrand( UInt32 childIndex, GUCEF::vector< SHairVec3 >& outPositions ) const
{
    outPositions.clear();
    if ( childIndex >= static_cast< UInt32 >( m_childStrands.size() ) )
        return;

    const UInt32 guideCount = static_cast< UInt32 >( m_guideStrands.size() );
    const SHairChildStrandBind& bind = m_childStrands[ childIndex ];
    if ( bind.guideA >= guideCount )
        return;

    const UInt32 guideBIdx = ( bind.guideB < guideCount ) ? bind.guideB : bind.guideA;
    const GUCEF::vector< SHairVec3 >& posA = m_guideStrands[ bind.guideA ].positions;
    const GUCEF::vector< SHairVec3 >& posB = m_guideStrands[ guideBIdx ].positions;
    const UInt32 countA = static_cast< UInt32 >( posA.size() );
    const UInt32 countB = static_cast< UInt32 >( posB.size() );
    const UInt32 count = ( countA < countB ) ? countA : countB;

    const Float64 wA = HairClampF64( bind.weightA, 0.0, 1.0 );
    const Float64 wB = 1.0 - wA;

    outPositions.reserve( count );
    for ( UInt32 i = 0U; i < count; ++i )
    {
        SHairVec3 p;
        p.x = posA[ i ].x * wA + posB[ i ].x * wB + bind.offsetX;
        p.y = posA[ i ].y * wA + posB[ i ].y * wB + bind.offsetY;
        p.z = posA[ i ].z * wA + posB[ i ].z * wB + bind.offsetZ;
        outPositions.push_back( p );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsHairGroom::GetMaxStretchError( void ) const
{
    return m_maxStretchError;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsHairGroom::GetSimTime( void ) const
{
    return m_simTime;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PHYSICS */
} /* namespace GUCEF */
