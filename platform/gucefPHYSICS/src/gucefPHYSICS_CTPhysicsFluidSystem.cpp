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

#include <string.h>

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#include "gucefPHYSICS_PhysicsBatchKernels.h"
#define GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#endif /* GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsFluidSystem.h"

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

// GUCEF_STRUCT_JUSTIFIED: normalized dimensionless Poly6/Spiky kernels & spatial hash (Q32.32 safe)
struct SFluidHelpers
{
    static UInt32 HashCell( Int32 cx, Int32 cy, Int32 cz, UInt32 tableMask )
    {
        const UInt32 h = static_cast< UInt32 >( cx ) * 73856093U
                       ^ static_cast< UInt32 >( cy ) * 19349663U
                       ^ static_cast< UInt32 >( cz ) * 83492791U;
        return h & tableMask;
    }

    /** Normalized Poly6 shape W_hat(q) = (315 / (64 * pi)) * (1 - q^2)^3, peak 1.56668 */
    template < typename T >
    static T Poly6Hat( const T& qSq )
    {
        const T one = MATH::CTNumericTraits< T >::One();
        const T zero = MATH::CTNumericTraits< T >::Zero();
        if ( qSq >= one )
            return zero;
        const T u = one - qSq;
        return CTPhysicsKindTraits< T >::FromFloat64( 315.0 / ( 64.0 * 3.14159265358979323846 ) ) * u * u * u;
    }

    /** Normalized Spiky gradient magnitude G_hat(q) = (45 / pi) * (1 - q)^2, peak 14.32394 */
    template < typename T >
    static T SpikyGradHat( const T& q )
    {
        const T one = MATH::CTNumericTraits< T >::One();
        const T zero = MATH::CTNumericTraits< T >::Zero();
        if ( q >= one )
            return zero;
        const T u = one - q;
        return CTPhysicsKindTraits< T >::FromFloat64( 45.0 / 3.14159265358979323846 ) * u * u;
    }

    template < typename T >
    static T PowUInt( const T& base, UInt32 exp )
    {
        T res = MATH::CTNumericTraits< T >::One();
        for ( UInt32 i = 0U; i < exp; ++i )
            res *= base;
        return res;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsFluidSystem< T, TPosition >::CTPhysicsFluidSystem( void )
    : m_desc()
    , m_solver()
    , m_phases()
    , m_colliders()
    , m_positions()
    , m_predPositions()
    , m_velocities()
    , m_densityRatios()
    , m_lambdas()
    , m_deltaPos()
    , m_vorticity()
    , m_phaseIds()
    , m_flags()
    , m_hashCellHead( HashTableSize, -1 )
    , m_hashNext()
    , m_foamBuffer()
    , m_foamCursor( 0U )
{
    m_phases.push_back( TPhaseParams::Water() );
    if ( m_desc.m_maxFoamParticles > 0U )
        m_foamBuffer.resize( m_desc.m_maxFoamParticles );
}

template < typename T, typename TPosition >
CTPhysicsFluidSystem< T, TPosition >::~CTPhysicsFluidSystem()
{
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::Clear( void )
{
    m_positions.clear();
    m_predPositions.clear();
    m_velocities.clear();
    m_densityRatios.clear();
    m_lambdas.clear();
    m_deltaPos.clear();
    m_vorticity.clear();
    m_phaseIds.clear();
    m_flags.clear();
    m_hashNext.clear();
    m_colliders.clear();
    m_foamCursor = 0U;
    for ( size_t i = 0; i < m_foamBuffer.size(); ++i )
        m_foamBuffer[ i ] = TFoamParticle();
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::SetDesc( const TDesc& desc )
{
    m_desc = desc;
    if ( m_foamBuffer.size() != m_desc.m_maxFoamParticles )
    {
        m_foamBuffer.clear();
        m_foamBuffer.resize( m_desc.m_maxFoamParticles );
        m_foamCursor = 0U;
    }
}

template < typename T, typename TPosition >
UInt32
CTPhysicsFluidSystem< T, TPosition >::AddPhase( const TPhaseParams& params )
{
    const UInt32 id = static_cast< UInt32 >( m_phases.size() );
    m_phases.push_back( params );
    return id;
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::SetPhase( UInt32 phaseId, const TPhaseParams& params )
{
    if ( phaseId < m_phases.size() )
        m_phases[ phaseId ] = params;
}

template < typename T, typename TPosition >
const typename CTPhysicsFluidSystem< T, TPosition >::TPhaseParams&
CTPhysicsFluidSystem< T, TPosition >::GetPhase( UInt32 phaseId ) const
{
    if ( phaseId < m_phases.size() )
        return m_phases[ phaseId ];
    return m_phases[ 0 ];
}

template < typename T, typename TPosition >
UInt32
CTPhysicsFluidSystem< T, TPosition >::AddParticle( const TVector3& pos, const TVector3& vel, UInt32 phaseId )
{
    const UInt32 idx = static_cast< UInt32 >( m_positions.size() );
    m_positions.push_back( pos );
    m_predPositions.push_back( pos );
    m_velocities.push_back( vel );
    m_densityRatios.push_back( TMathTraits::Zero() );
    m_lambdas.push_back( TMathTraits::Zero() );
    m_deltaPos.push_back( TVector3() );
    m_vorticity.push_back( TVector3() );
    m_phaseIds.push_back( phaseId < m_phases.size() ? phaseId : 0U );
    m_flags.push_back( 0U );
    m_hashNext.push_back( -1 );
    return idx;
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::EmitBlock( const TVector3& minCorner,
                                                 UInt32 countX,
                                                 UInt32 countY,
                                                 UInt32 countZ,
                                                 const T& spacing,
                                                 UInt32 phaseId )
{
    for ( UInt32 z = 0U; z < countZ; ++z )
    {
        for ( UInt32 y = 0U; y < countY; ++y )
        {
            for ( UInt32 x = 0U; x < countX; ++x )
            {
                const TVector3 p(
                    minCorner.x + spacing * TMathTraits::FromInt32( static_cast< Int32 >( x ) ),
                    minCorner.y + spacing * TMathTraits::FromInt32( static_cast< Int32 >( y ) ),
                    minCorner.z + spacing * TMathTraits::FromInt32( static_cast< Int32 >( z ) ) );
                AddParticle( p, TVector3(), phaseId );
            }
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::AddColliderProxy( const TColliderProxy& proxy )
{
    m_colliders.push_back( proxy );
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::ClearColliderProxies( void )
{
    m_colliders.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::RebuildSpatialHash( const T& cellSize )
{
    const T eps = TKind::FromFloat64( 1e-4 );
    const T safeCell = ( cellSize > eps ) ? cellSize : TKind::FromFloat64( 0.2 );
    const T invCell = TMathTraits::One() / safeCell;
    const UInt32 tableMask = HashTableSize - 1U;

    for ( UInt32 i = 0U; i < HashTableSize; ++i )
        m_hashCellHead[ i ] = -1;

    const size_t n = m_predPositions.size();
    for ( size_t i = 0; i < n; ++i )
    {
        const TVector3& p = m_predPositions[ i ];
        const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( p.x * invCell ) );
        const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( p.y * invCell ) );
        const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( p.z * invCell ) );
        const UInt32 bucket = SFluidHelpers::HashCell( cx, cy, cz, tableMask );
        m_hashNext[ i ] = m_hashCellHead[ bucket ];
        m_hashCellHead[ bucket ] = static_cast< Int32 >( i );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::SolveGranularPair( UInt32 i, UInt32 j, const TPhaseParams& pI, const TPhaseParams& pJ )
{
    const T zero = TMathTraits::Zero();
    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-5 );
    const T dMin = pI.m_particleRadius + pJ.m_particleRadius;
    const TVector3 diff = m_predPositions[ j ] - m_predPositions[ i ];
    const T dSq = diff.GetSquaredLength();

    const T cohRange = dMin * TKind::FromFloat64( 1.25 );
    if ( dSq >= cohRange * cohRange || dSq <= eps * eps )
        return;

    const T dist = TMathTraits::Sqrt( dSq );
    if ( dist <= eps )
        return;
    const TVector3 n = diff / dist;

    if ( dist < dMin )
    {
        const T pen = dMin - dist;
        const TVector3 dp = n * ( pen * half );
        m_predPositions[ i ] -= dp;
        m_predPositions[ j ] += dp;

        /* Granular Coulomb static/dynamic friction (angle of repose) */
        const T muS = ( pI.m_staticFriction + pJ.m_staticFriction ) * half;
        const T muD = ( pI.m_dynamicFriction + pJ.m_dynamicFriction ) * half;
        const TVector3 relDisp = ( m_predPositions[ j ] - m_positions[ j ] ) - ( m_predPositions[ i ] - m_positions[ i ] );
        const TVector3 tanDisp = relDisp - n * relDisp.Dot( n );
        const T tanLen = tanDisp.GetLength();
        if ( tanLen > eps )
        {
            const T staticCap = muS * pen;
            T removeLen = zero;
            if ( tanLen <= staticCap )
                removeLen = tanLen;
            else
                removeLen = ( muD * pen < tanLen ) ? ( muD * pen ) : tanLen;
            const TVector3 fricDp = tanDisp * ( removeLen * half / tanLen );
            m_predPositions[ i ] += fricDp;
            m_predPositions[ j ] -= fricDp;
        }
    }
    else
    {
        const T coh = ( pI.m_cohesion + pJ.m_cohesion ) * half;
        if ( coh > zero )
        {
            const T pull = coh * TKind::FromFloat64( 0.08 ) * ( dist - dMin );
            const TVector3 cDp = n * ( pull * half );
            m_predPositions[ i ] += cDp;
            m_predPositions[ j ] -= cDp;
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::EnforceContainerBounds( UInt32 i, const TPhaseParams& phase )
{
    if ( !m_desc.m_useContainerBounds )
        return;
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T r = phase.m_particleRadius;
    TVector3& p = m_predPositions[ i ];
    const TVector3& pPrev = m_positions[ i ];

    const T minX = m_desc.m_boundsMin.x + r;
    const T maxX = m_desc.m_boundsMax.x - r;
    const T minY = m_desc.m_boundsMin.y + r;
    const T maxY = m_desc.m_boundsMax.y - r;
    const T minZ = m_desc.m_boundsMin.z + r;
    const T maxZ = m_desc.m_boundsMax.z - r;

    bool hitFloor = false;
    if ( p.x < minX ) p.x = minX;
    if ( p.x > maxX ) p.x = maxX;
    if ( p.y < minY ) { p.y = minY; hitFloor = true; }
    if ( p.y > maxY ) p.y = maxY;
    if ( p.z < minZ ) p.z = minZ;
    if ( p.z > maxZ ) p.z = maxZ;

    /* Apply floor friction for realistic granular pile angle-of-repose */
    if ( hitFloor )
    {
        const T fric = phase.m_isGranular ? phase.m_staticFriction : m_desc.m_boundaryFriction;
        const T damp = TSolver::ClampScalar( one - fric, zero, one );
        p.x = pPrev.x + ( p.x - pPrev.x ) * damp;
        p.z = pPrev.z + ( p.z - pPrev.z ) * damp;
    }
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::EmitFoam( const TVector3& pos, const TVector3& vel, TPhysicsFoamParticleKind kind )
{
    if ( m_foamBuffer.empty() )
        return;
    TFoamParticle& slot = m_foamBuffer[ m_foamCursor ];
    slot.m_position = pos;
    slot.m_velocity = vel;
    slot.m_lifeRemaining = m_desc.m_foamLifetime;
    slot.m_kind = kind;
    slot.m_active = true;
    m_foamCursor = ( m_foamCursor + 1U ) % static_cast< UInt32 >( m_foamBuffer.size() );
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::TryBatchPredict( const T& h )
{
    const size_t n = m_positions.size();
    for ( size_t i = 0; i < n; ++i )
    {
        m_velocities[ i ] += m_desc.m_gravity * h;
        const T spdSq = m_velocities[ i ].GetSquaredLength();
        if ( spdSq > m_desc.m_maxVelocity * m_desc.m_maxVelocity )
        {
            const T spd = TMathTraits::Sqrt( spdSq );
            if ( spd > TKind::FromFloat64( 1e-5 ) )
                m_velocities[ i ] = m_velocities[ i ] * ( m_desc.m_maxVelocity / spd );
        }
        m_predPositions[ i ] = m_positions[ i ] + m_velocities[ i ] * h;
    }
}

template < typename T, typename TPosition >
void
CTPhysicsFluidSystem< T, TPosition >::Step( const T& dt,
                                            TWorld* world,
                                            const TForceFieldManager* forceFields )
{
    const size_t n = m_positions.size();
    if ( n == 0U || dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    const UInt32 subSteps = ( m_desc.m_subSteps > 0U ) ? m_desc.m_subSteps : 1U;
    const UInt32 iters = ( m_desc.m_solverIterations > 0U ) ? m_desc.m_solverIterations : 1U;
    const T h = dt / TMathTraits::FromInt32( static_cast< Int32 >( subSteps ) );
    const T smoothR = ( m_desc.m_smoothingRadius > TKind::FromFloat64( 0.05 ) ) ? m_desc.m_smoothingRadius : TKind::FromFloat64( 0.2 );
    const T smoothRSq = smoothR * smoothR;
    const T invSmoothR = one / smoothR;
    const T h3 = smoothR * smoothR * smoothR;
    const T maxCorr = smoothR * TKind::FromFloat64( 0.25 );
    const T wDq = SFluidHelpers::Poly6Hat( m_desc.m_tensileDqFraction * m_desc.m_tensileDqFraction );
    const UInt32 hashMask = HashTableSize - 1U;

    /* Update foam lifetimes */
    for ( size_t i = 0; i < m_foamBuffer.size(); ++i )
    {
        if ( !m_foamBuffer[ i ].m_active )
            continue;
        m_foamBuffer[ i ].m_lifeRemaining -= dt;
        if ( m_foamBuffer[ i ].m_lifeRemaining <= zero )
            m_foamBuffer[ i ].m_active = false;
        else
            m_foamBuffer[ i ].m_position += m_foamBuffer[ i ].m_velocity * dt;
    }

    m_solver.ClearRigidImpulses();
    if ( world != GUCEF_NULL )
    {
        for ( size_t c = 0; c < m_colliders.size(); ++c )
            TSolver::SyncProxyFromWorld( *world, m_colliders[ c ] );
    }

    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        /* Stage 1: Predict */
        if ( forceFields == GUCEF_NULL )
        {
            TryBatchPredict( h );
        }
        else
        {
            for ( size_t i = 0; i < n; ++i )
            {
                const TPhaseParams& phase = GetPhase( m_phaseIds[ i ] );
                TVector3 accel = m_desc.m_gravity;
                SPhysicsForceFieldSample< T > sample;
                forceFields->EvaluateAtPoint( TPosVector3( static_cast< TPosition >( m_positions[ i ].x ),
                                                           static_cast< TPosition >( m_positions[ i ].y ),
                                                           static_cast< TPosition >( m_positions[ i ].z ) ),
                                              m_velocities[ i ],
                                              m_desc.m_layerMask,
                                              sample );
                if ( sample.hasGravityOverride )
                    accel = sample.gravityOverride;
                if ( phase.m_particleMass > eps )
                    accel += sample.force / phase.m_particleMass;
                m_velocities[ i ] += accel * h;
                m_predPositions[ i ] = m_positions[ i ] + m_velocities[ i ] * h;
            }
        }

        /* Stage 2: Spatial hash */
        RebuildSpatialHash( smoothR );

        /* Stage 3: Incompressibility & granular contact iterations */
        for ( UInt32 iter = 0U; iter < iters; ++iter )
        {
            /* 3a: Compute normalized density ratio & Lagrange multiplier lambda for liquid particles */
            for ( size_t i = 0; i < n; ++i )
            {
                const TPhaseParams& pI = GetPhase( m_phaseIds[ i ] );
                if ( pI.m_isGranular )
                {
                    m_densityRatios[ i ] = one;
                    m_lambdas[ i ] = zero;
                    continue;
                }
                const T mFactor = ( pI.m_restDensity * h3 > eps ) ? ( pI.m_particleMass / ( pI.m_restDensity * h3 ) ) : one;
                const TVector3& pi = m_predPositions[ i ];
                const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invSmoothR ) );
                const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invSmoothR ) );
                const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invSmoothR ) );

                T rhoRatio = zero;
                T sumGradSq = zero;
                TVector3 gradI;

                for ( Int32 dz = -1; dz <= 1; ++dz )
                {
                    for ( Int32 dy = -1; dy <= 1; ++dy )
                    {
                        for ( Int32 dx = -1; dx <= 1; ++dx )
                        {
                            Int32 j = m_hashCellHead[ SFluidHelpers::HashCell( cx + dx, cy + dy, cz + dz, hashMask ) ];
                            while ( j >= 0 )
                            {
                                const UInt32 uj = static_cast< UInt32 >( j );
                                j = m_hashNext[ uj ];
                                const TVector3 r = pi - m_predPositions[ uj ];
                                const T rSq = r.GetSquaredLength();
                                if ( rSq >= smoothRSq )
                                    continue;
                                const T qSq = rSq / smoothRSq;
                                rhoRatio += mFactor * SFluidHelpers::Poly6Hat( qSq );
                                if ( uj != i && rSq > eps * eps )
                                {
                                    const T rLen = TMathTraits::Sqrt( rSq );
                                    const T q = rLen * invSmoothR;
                                    const T gMag = mFactor * SFluidHelpers::SpikyGradHat( q );
                                    const TVector3 gVec = ( r / rLen ) * ( -gMag );
                                    gradI += gVec;
                                    sumGradSq += gVec.GetSquaredLength();
                                }
                            }
                        }
                    }
                }
                sumGradSq += gradI.GetSquaredLength();
                m_densityRatios[ i ] = rhoRatio;
                const T c = rhoRatio - one;
                if ( c > zero )
                    m_lambdas[ i ] = -c / ( sumGradSq + m_desc.m_relaxationEpsilon );
                else
                    m_lambdas[ i ] = zero;
            }

            /* 3b: Position correction deltaPos with tensile instability s_corr */
            for ( size_t i = 0; i < n; ++i )
            {
                const TPhaseParams& pI = GetPhase( m_phaseIds[ i ] );
                if ( pI.m_isGranular )
                {
                    m_deltaPos[ i ] = TVector3();
                    continue;
                }
                const T mFactor = ( pI.m_restDensity * h3 > eps ) ? ( pI.m_particleMass / ( pI.m_restDensity * h3 ) ) : one;
                const TVector3& pi = m_predPositions[ i ];
                const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invSmoothR ) );
                const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invSmoothR ) );
                const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invSmoothR ) );

                TVector3 dp;
                for ( Int32 dz = -1; dz <= 1; ++dz )
                {
                    for ( Int32 dy = -1; dy <= 1; ++dy )
                    {
                        for ( Int32 dx = -1; dx <= 1; ++dx )
                        {
                            Int32 j = m_hashCellHead[ SFluidHelpers::HashCell( cx + dx, cy + dy, cz + dz, hashMask ) ];
                            while ( j >= 0 )
                            {
                                const UInt32 uj = static_cast< UInt32 >( j );
                                j = m_hashNext[ uj ];
                                if ( uj == i )
                                    continue;
                                const TVector3 r = pi - m_predPositions[ uj ];
                                const T rSq = r.GetSquaredLength();
                                if ( rSq >= smoothRSq || rSq <= eps * eps )
                                    continue;
                                const T rLen = TMathTraits::Sqrt( rSq );
                                const T q = rLen * invSmoothR;
                                const T qSq = rSq / smoothRSq;

                                T sCorr = zero;
                                if ( m_desc.m_tensileK > zero && wDq > eps )
                                {
                                    const T ratio = SFluidHelpers::Poly6Hat( qSq ) / wDq;
                                    sCorr = -m_desc.m_tensileK * SFluidHelpers::PowUInt( ratio, m_desc.m_tensileN );
                                }
                                const T gMag = mFactor * SFluidHelpers::SpikyGradHat( q );
                                const T weight = ( m_lambdas[ i ] + m_lambdas[ uj ] + sCorr ) * gMag;
                                /* gradW_spiky = -gMag * (r / rLen), and lambda < 0 when compressed -> -weight pushes apart! */
                                dp += ( r / rLen ) * ( -weight * smoothR );
                            }
                        }
                    }
                }
                const T dpLenSq = dp.GetSquaredLength();
                if ( dpLenSq > maxCorr * maxCorr )
                {
                    const T dpLen = TMathTraits::Sqrt( dpLenSq );
                    if ( dpLen > eps )
                        dp = dp * ( maxCorr / dpLen );
                }
                m_deltaPos[ i ] = dp;
            }

            /* 3c: Apply liquid corrections & resolve granular pairs */
            for ( size_t i = 0; i < n; ++i )
                m_predPositions[ i ] += m_deltaPos[ i ];

            for ( size_t i = 0; i < n; ++i )
            {
                const TPhaseParams& pI = GetPhase( m_phaseIds[ i ] );
                if ( !pI.m_isGranular )
                    continue;
                const TVector3& pi = m_predPositions[ i ];
                const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invSmoothR ) );
                const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invSmoothR ) );
                const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invSmoothR ) );

                for ( Int32 dz = -1; dz <= 1; ++dz )
                {
                    for ( Int32 dy = -1; dy <= 1; ++dy )
                    {
                        for ( Int32 dx = -1; dx <= 1; ++dx )
                        {
                            Int32 j = m_hashCellHead[ SFluidHelpers::HashCell( cx + dx, cy + dy, cz + dz, hashMask ) ];
                            while ( j >= 0 )
                            {
                                const UInt32 uj = static_cast< UInt32 >( j );
                                j = m_hashNext[ uj ];
                                if ( uj <= i )
                                    continue;
                                SolveGranularPair( static_cast< UInt32 >( i ), uj, pI, GetPhase( m_phaseIds[ uj ] ) );
                            }
                        }
                    }
                }
            }

            /* 3d: Rigid-body collider proxies & container bounds */
            for ( size_t c = 0; c < m_colliders.size(); ++c )
            {
                const TColliderProxy& proxy = m_colliders[ c ];
                for ( size_t i = 0; i < n; ++i )
                {
                    const TPhaseParams& phase = GetPhase( m_phaseIds[ i ] );
                    const T invM = ( phase.m_particleMass > eps ) ? ( one / phase.m_particleMass ) : one;
                    TVector3 impOnBody;
                    TVector3 contactPt;
                    if ( TSolver::SolvePointColliderContact( m_predPositions[ i ], m_positions[ i ],
                                                             invM, phase.m_particleRadius,
                                                             proxy, h, impOnBody, contactPt ) )
                    {
                        if ( iter == 0U && proxy.m_bodyId.IsValid() && proxy.m_invMass > zero )
                            m_solver.AccumulateRigidImpulse( proxy.m_bodyId, impOnBody, contactPt );
                    }
                }
            }

            for ( size_t i = 0; i < n; ++i )
                EnforceContainerBounds( static_cast< UInt32 >( i ), GetPhase( m_phaseIds[ i ] ) );
        }

        /* Refresh post-correction density ratios for liquid particles so ComputeMaxDensityError() is accurate */
        RebuildSpatialHash( smoothR );
        for ( size_t i = 0; i < n; ++i )
        {
            const TPhaseParams& pI = GetPhase( m_phaseIds[ i ] );
            if ( pI.m_isGranular )
                continue;
            const T mFactor = ( pI.m_restDensity * h3 > eps ) ? ( pI.m_particleMass / ( pI.m_restDensity * h3 ) ) : one;
            const TVector3& pi = m_predPositions[ i ];
            const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invSmoothR ) );
            const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invSmoothR ) );
            const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invSmoothR ) );
            T rhoRatio = zero;
            for ( Int32 dz = -1; dz <= 1; ++dz )
            {
                for ( Int32 dy = -1; dy <= 1; ++dy )
                {
                    for ( Int32 dx = -1; dx <= 1; ++dx )
                    {
                        Int32 j = m_hashCellHead[ SFluidHelpers::HashCell( cx + dx, cy + dy, cz + dz, hashMask ) ];
                        while ( j >= 0 )
                        {
                            const UInt32 uj = static_cast< UInt32 >( j );
                            j = m_hashNext[ uj ];
                            const TVector3 r = pi - m_predPositions[ uj ];
                            const T rSq = r.GetSquaredLength();
                            if ( rSq < smoothRSq )
                                rhoRatio += mFactor * SFluidHelpers::Poly6Hat( rSq / smoothRSq );
                        }
                    }
                }
            }
            m_densityRatios[ i ] = rhoRatio;
        }

        /* Stage 4: Velocity update */
        for ( size_t i = 0; i < n; ++i )
        {
            TVector3 v = ( m_predPositions[ i ] - m_positions[ i ] ) / h;
            const T spdSq = v.GetSquaredLength();
            if ( spdSq > m_desc.m_maxVelocity * m_desc.m_maxVelocity )
            {
                const T spd = TMathTraits::Sqrt( spdSq );
                if ( spd > eps )
                    v = v * ( m_desc.m_maxVelocity / spd );
            }
            m_velocities[ i ] = v;
            m_positions[ i ] = m_predPositions[ i ];
        }

        /* Stage 5: XSPH viscosity, vorticity & foam emission for liquid phases */
        for ( size_t i = 0; i < n; ++i )
        {
            const TPhaseParams& pI = GetPhase( m_phaseIds[ i ] );
            if ( pI.m_isGranular )
                continue;
            const TVector3& pi = m_positions[ i ];
            const Int32 cx = static_cast< Int32 >( TKind::ToFloat64( pi.x * invSmoothR ) );
            const Int32 cy = static_cast< Int32 >( TKind::ToFloat64( pi.y * invSmoothR ) );
            const Int32 cz = static_cast< Int32 >( TKind::ToFloat64( pi.z * invSmoothR ) );

            TVector3 xsph;
            TVector3 curl;
            for ( Int32 dz = -1; dz <= 1; ++dz )
            {
                for ( Int32 dy = -1; dy <= 1; ++dy )
                {
                    for ( Int32 dx = -1; dx <= 1; ++dx )
                    {
                        Int32 j = m_hashCellHead[ SFluidHelpers::HashCell( cx + dx, cy + dy, cz + dz, hashMask ) ];
                        while ( j >= 0 )
                        {
                            const UInt32 uj = static_cast< UInt32 >( j );
                            j = m_hashNext[ uj ];
                            if ( uj == i )
                                continue;
                            const TVector3 r = pi - m_positions[ uj ];
                            const T rSq = r.GetSquaredLength();
                            if ( rSq >= smoothRSq )
                                continue;
                            const TVector3 vDiff = m_velocities[ uj ] - m_velocities[ i ];
                            const T w = SFluidHelpers::Poly6Hat( rSq / smoothRSq );
                            xsph += vDiff * w;
                            if ( rSq > eps * eps && pI.m_vorticityStrength > zero )
                            {
                                const T rLen = TMathTraits::Sqrt( rSq );
                                curl += vDiff.Cross( r / rLen ) * SFluidHelpers::SpikyGradHat( rLen * invSmoothR );
                            }
                        }
                    }
                }
            }
            m_velocities[ i ] += xsph * pI.m_viscosity;
            m_vorticity[ i ] = curl;
            if ( pI.m_vorticityStrength > zero )
            {
                const T curlLen = curl.GetLength();
                if ( curlLen > eps )
                    m_velocities[ i ] += ( curl / curlLen ) * ( pI.m_vorticityStrength * h );
            }

            if ( s == subSteps - 1U && !m_foamBuffer.empty() )
            {
                const T speed = m_velocities[ i ].GetLength();
                const T vortMag = m_vorticity[ i ].GetLength();
                if ( speed > m_desc.m_foamVelocityThreshold )
                    EmitFoam( m_positions[ i ], m_velocities[ i ], PHYSICSFOAM_SPRAY );
                else if ( vortMag > m_desc.m_foamVorticityThreshold )
                    EmitFoam( m_positions[ i ], m_velocities[ i ], PHYSICSFOAM_FOAM );
            }
        }
    }

    if ( world != GUCEF_NULL )
        m_solver.FlushRigidImpulsesToWorld( *world );
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsFluidSystem< T, TPosition >::GetParticlePosition( UInt32 idx ) const
{
    if ( idx >= m_positions.size() )
        return TVector3();
    return m_positions[ idx ];
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsFluidSystem< T, TPosition >::GetParticleVelocity( UInt32 idx ) const
{
    if ( idx >= m_velocities.size() )
        return TVector3();
    return m_velocities[ idx ];
}

template < typename T, typename TPosition >
T
CTPhysicsFluidSystem< T, TPosition >::GetParticleDensityRatio( UInt32 idx ) const
{
    if ( idx >= m_densityRatios.size() )
        return TMathTraits::Zero();
    return m_densityRatios[ idx ];
}

template < typename T, typename TPosition >
T
CTPhysicsFluidSystem< T, TPosition >::ComputeMaxDensityError( void ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    T maxErr = zero;
    for ( size_t i = 0; i < m_densityRatios.size(); ++i )
    {
        if ( GetPhase( m_phaseIds[ i ] ).m_isGranular )
            continue;
        const T err = m_densityRatios[ i ] - one;
        if ( err > maxErr )
            maxErr = err;
    }
    return maxErr;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsFluidSystem< T, TPosition >::GetActiveFoamCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_foamBuffer.size(); ++i )
    {
        if ( m_foamBuffer[ i ].m_active )
            ++count;
    }
    return count;
}

template < typename T, typename TPosition >
const typename CTPhysicsFluidSystem< T, TPosition >::TFoamParticle&
CTPhysicsFluidSystem< T, TPosition >::GetFoamParticle( UInt32 idx ) const
{
    return m_foamBuffer[ idx ];
}

template < typename T, typename TPosition >
UInt64
CTPhysicsFluidSystem< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( GetParticleCount() );
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        hasher.UpdateScalar( m_positions[ i ].x );
        hasher.UpdateScalar( m_positions[ i ].y );
        hasher.UpdateScalar( m_positions[ i ].z );
    }
    for ( size_t i = 0; i < m_velocities.size(); ++i )
    {
        hasher.UpdateScalar( m_velocities[ i ].x );
        hasher.UpdateScalar( m_velocities[ i ].y );
        hasher.UpdateScalar( m_velocities[ i ].z );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
