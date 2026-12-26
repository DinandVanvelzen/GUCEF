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

#include <math.h>

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#include "gucefPHYSICS_PhysicsBatchKernels.h"
#include "gucefPHYSICS_COrbitalMechanics.h"
#include "gucefPHYSICS_CNBodySpaceSimulator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CNBodySpaceSimulator                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CNBodySpaceSimulator::CNBodySpaceSimulator( void )
    : m_gravitationalConstant( CAstroConstants::G() )
    , m_softeningLength( 0.0 )
    , m_integrator( NBODYINTEGRATOR_VELOCITY_VERLET )
    , m_useBatchDispatcher( true )
    , m_pos()
    , m_vel()
    , m_acc()
    , m_mass()
    , m_radius()
    , m_dragCoeff()
    , m_refArea()
    , m_fixed()
{
}

/*-------------------------------------------------------------------------*/

CNBodySpaceSimulator::~CNBodySpaceSimulator()
{
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::SetGravitationalConstant( Float64 g )
{
    m_gravitationalConstant = ( g >= 0.0 ) ? g : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::SetSofteningLength( Float64 softeningM )
{
    m_softeningLength = ( softeningM >= 0.0 ) ? softeningM : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::Clear( void )
{
    m_pos.clear();
    m_vel.clear();
    m_acc.clear();
    m_mass.clear();
    m_radius.clear();
    m_dragCoeff.clear();
    m_refArea.clear();
    m_fixed.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CNBodySpaceSimulator::AddBody( const SNBodyDesc& desc )
{
    const UInt32 idx = static_cast< UInt32 >( m_mass.size() );
    m_pos.push_back( desc.position.x );
    m_pos.push_back( desc.position.y );
    m_pos.push_back( desc.position.z );
    m_vel.push_back( desc.velocity.x );
    m_vel.push_back( desc.velocity.y );
    m_vel.push_back( desc.velocity.z );
    m_acc.push_back( 0.0 );
    m_acc.push_back( 0.0 );
    m_acc.push_back( 0.0 );
    m_mass.push_back( desc.massKg );
    m_radius.push_back( desc.radiusM );
    m_dragCoeff.push_back( desc.dragCoeff );
    m_refArea.push_back( desc.refAreaM2 );
    m_fixed.push_back( desc.fixed ? 1U : 0U );
    return idx;
}

/*-------------------------------------------------------------------------*/

CNBodySpaceSimulator::TVec3
CNBodySpaceSimulator::GetBodyPosition( UInt32 index ) const
{
    const size_t base = static_cast< size_t >( index ) * 3U;
    if ( base + 2U >= m_pos.size() )
        return TVec3( 0.0, 0.0, 0.0 );
    return TVec3( m_pos[ base ], m_pos[ base + 1U ], m_pos[ base + 2U ] );
}

/*-------------------------------------------------------------------------*/

CNBodySpaceSimulator::TVec3
CNBodySpaceSimulator::GetBodyVelocity( UInt32 index ) const
{
    const size_t base = static_cast< size_t >( index ) * 3U;
    if ( base + 2U >= m_vel.size() )
        return TVec3( 0.0, 0.0, 0.0 );
    return TVec3( m_vel[ base ], m_vel[ base + 1U ], m_vel[ base + 2U ] );
}

/*-------------------------------------------------------------------------*/

CNBodySpaceSimulator::TVec3
CNBodySpaceSimulator::GetBodyAcceleration( UInt32 index ) const
{
    const size_t base = static_cast< size_t >( index ) * 3U;
    if ( base + 2U >= m_acc.size() )
        return TVec3( 0.0, 0.0, 0.0 );
    return TVec3( m_acc[ base ], m_acc[ base + 1U ], m_acc[ base + 2U ] );
}

/*-------------------------------------------------------------------------*/

Float64
CNBodySpaceSimulator::GetBodyMass( UInt32 index ) const
{
    if ( index >= m_mass.size() )
        return 0.0;
    return m_mass[ index ];
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::ComputeAccelerationsForState( const GUCEF::vector< Float64 >& pos, GUCEF::vector< Float64 >& outAcc ) const
{
    const UInt32 n = static_cast< UInt32 >( m_mass.size() );
    outAcc.assign( static_cast< size_t >( n ) * 3U, 0.0 );
    if ( n == 0U )
        return;

    SPhysicsNBodyGravityF64Args args;
    args.pos = &pos[ 0 ];
    args.mass = &m_mass[ 0 ];
    args.outAcc = &outAcc[ 0 ];
    args.gravitationalConstant = m_gravitationalConstant;
    args.softeningSq = m_softeningLength * m_softeningLength;
    args.bodyCount = n;
    args.targetBegin = 0U;
    args.targetCount = n;

    bool dispatched = false;
    if ( m_useBatchDispatcher )
    {
        MATH::CMathGlobal* mathGlobal = MATH::CMathGlobal::Instance();
        if ( GUCEF_NULL != mathGlobal )
        {
            const MATH::TMathBatchKernel kernel = static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64 );
            const MATH::TMathStatus st = mathGlobal->GetBatchDispatcher().Execute( kernel, args, n, 0U, args.pos, args.outAcc );
            dispatched = ( MATH::MATHSTATUS_OK == st );
        }
    }
    if ( !dispatched )
    {
        CPhysicsBatchKernels::NBodyGravityF64Scalar( GUCEF_NULL, args );
    }

    for ( UInt32 i = 0U; i < n; ++i )
    {
        if ( m_fixed[ i ] )
        {
            const size_t b = static_cast< size_t >( i ) * 3U;
            outAcc[ b ] = 0.0;
            outAcc[ b + 1U ] = 0.0;
            outAcc[ b + 2U ] = 0.0;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::ComputeAccelerations( GUCEF::vector< Float64 >& outAcc ) const
{
    ComputeAccelerationsForState( m_pos, outAcc );
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::StepVelocityVerlet( Float64 dt )
{
    const UInt32 n = static_cast< UInt32 >( m_mass.size() );
    if ( n == 0U )
        return;

    ComputeAccelerationsForState( m_pos, m_acc );
    const Float64 halfDt = 0.5 * dt;

    for ( UInt32 i = 0U; i < n; ++i )
    {
        if ( m_fixed[ i ] )
            continue;
        const size_t b = static_cast< size_t >( i ) * 3U;
        m_vel[ b ]      += m_acc[ b ]      * halfDt;
        m_vel[ b + 1U ] += m_acc[ b + 1U ] * halfDt;
        m_vel[ b + 2U ] += m_acc[ b + 2U ] * halfDt;
        m_pos[ b ]      += m_vel[ b ]      * dt;
        m_pos[ b + 1U ] += m_vel[ b + 1U ] * dt;
        m_pos[ b + 2U ] += m_vel[ b + 2U ] * dt;
    }

    ComputeAccelerationsForState( m_pos, m_acc );

    for ( UInt32 i = 0U; i < n; ++i )
    {
        if ( m_fixed[ i ] )
            continue;
        const size_t b = static_cast< size_t >( i ) * 3U;
        m_vel[ b ]      += m_acc[ b ]      * halfDt;
        m_vel[ b + 1U ] += m_acc[ b + 1U ] * halfDt;
        m_vel[ b + 2U ] += m_acc[ b + 2U ] * halfDt;
    }
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::StepYoshida4( Float64 dt )
{
    const UInt32 n = static_cast< UInt32 >( m_mass.size() );
    if ( n == 0U )
        return;

    /* 4th-order symplectic Yoshida coefficients */
    static const Float64 w0 = -1.7024143839193153; /* -2^(1/3) / (2 - 2^(1/3)) */
    static const Float64 w1 =  1.3512071919596578; /*  1 / (2 - 2^(1/3)) */
    static const Float64 c[ 4 ] = { 0.5 * w1, 0.5 * ( w0 + w1 ), 0.5 * ( w0 + w1 ), 0.5 * w1 };
    static const Float64 d[ 3 ] = { w1, w0, w1 };

    for ( UInt32 s = 0U; s < 3U; ++s )
    {
        const Float64 cdt = c[ s ] * dt;
        const Float64 ddt = d[ s ] * dt;

        for ( UInt32 i = 0U; i < n; ++i )
        {
            if ( m_fixed[ i ] )
                continue;
            const size_t b = static_cast< size_t >( i ) * 3U;
            m_pos[ b ]      += m_vel[ b ]      * cdt;
            m_pos[ b + 1U ] += m_vel[ b + 1U ] * cdt;
            m_pos[ b + 2U ] += m_vel[ b + 2U ] * cdt;
        }

        ComputeAccelerationsForState( m_pos, m_acc );

        for ( UInt32 i = 0U; i < n; ++i )
        {
            if ( m_fixed[ i ] )
                continue;
            const size_t b = static_cast< size_t >( i ) * 3U;
            m_vel[ b ]      += m_acc[ b ]      * ddt;
            m_vel[ b + 1U ] += m_acc[ b + 1U ] * ddt;
            m_vel[ b + 2U ] += m_acc[ b + 2U ] * ddt;
        }
    }

    const Float64 c3dt = c[ 3 ] * dt;
    for ( UInt32 i = 0U; i < n; ++i )
    {
        if ( m_fixed[ i ] )
            continue;
        const size_t b = static_cast< size_t >( i ) * 3U;
        m_pos[ b ]      += m_vel[ b ]      * c3dt;
        m_pos[ b + 1U ] += m_vel[ b + 1U ] * c3dt;
        m_pos[ b + 2U ] += m_vel[ b + 2U ] * c3dt;
    }
    ComputeAccelerationsForState( m_pos, m_acc );
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::StepRK4( Float64 dt )
{
    const UInt32 n = static_cast< UInt32 >( m_mass.size() );
    if ( n == 0U )
        return;

    const size_t sz = static_cast< size_t >( n ) * 3U;
    GUCEF::vector< Float64 > tmpPos( sz, 0.0 );
    GUCEF::vector< Float64 > k1a( sz, 0.0 );
    GUCEF::vector< Float64 > k2a( sz, 0.0 );
    GUCEF::vector< Float64 > k3a( sz, 0.0 );
    GUCEF::vector< Float64 > k4a( sz, 0.0 );
    GUCEF::vector< Float64 > k2v( sz, 0.0 );
    GUCEF::vector< Float64 > k3v( sz, 0.0 );
    GUCEF::vector< Float64 > k4v( sz, 0.0 );

    ComputeAccelerationsForState( m_pos, k1a );

    const Float64 halfDt = 0.5 * dt;
    for ( UInt32 i = 0U; i < n; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 scale = m_fixed[ i ] ? 0.0 : 1.0;
        k2v[ b ]      = m_vel[ b ]      + k1a[ b ]      * ( halfDt * scale );
        k2v[ b + 1U ] = m_vel[ b + 1U ] + k1a[ b + 1U ] * ( halfDt * scale );
        k2v[ b + 2U ] = m_vel[ b + 2U ] + k1a[ b + 2U ] * ( halfDt * scale );
        tmpPos[ b ]      = m_pos[ b ]      + m_vel[ b ]      * ( halfDt * scale );
        tmpPos[ b + 1U ] = m_pos[ b + 1U ] + m_vel[ b + 1U ] * ( halfDt * scale );
        tmpPos[ b + 2U ] = m_pos[ b + 2U ] + m_vel[ b + 2U ] * ( halfDt * scale );
    }
    ComputeAccelerationsForState( tmpPos, k2a );

    for ( UInt32 i = 0U; i < n; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 scale = m_fixed[ i ] ? 0.0 : 1.0;
        k3v[ b ]      = m_vel[ b ]      + k2a[ b ]      * ( halfDt * scale );
        k3v[ b + 1U ] = m_vel[ b + 1U ] + k2a[ b + 1U ] * ( halfDt * scale );
        k3v[ b + 2U ] = m_vel[ b + 2U ] + k2a[ b + 2U ] * ( halfDt * scale );
        tmpPos[ b ]      = m_pos[ b ]      + k2v[ b ]      * ( halfDt * scale );
        tmpPos[ b + 1U ] = m_pos[ b + 1U ] + k2v[ b + 1U ] * ( halfDt * scale );
        tmpPos[ b + 2U ] = m_pos[ b + 2U ] + k2v[ b + 2U ] * ( halfDt * scale );
    }
    ComputeAccelerationsForState( tmpPos, k3a );

    for ( UInt32 i = 0U; i < n; ++i )
    {
        const size_t b = static_cast< size_t >( i ) * 3U;
        const Float64 scale = m_fixed[ i ] ? 0.0 : 1.0;
        k4v[ b ]      = m_vel[ b ]      + k3a[ b ]      * ( dt * scale );
        k4v[ b + 1U ] = m_vel[ b + 1U ] + k3a[ b + 1U ] * ( dt * scale );
        k4v[ b + 2U ] = m_vel[ b + 2U ] + k3a[ b + 2U ] * ( dt * scale );
        tmpPos[ b ]      = m_pos[ b ]      + k3v[ b ]      * ( dt * scale );
        tmpPos[ b + 1U ] = m_pos[ b + 1U ] + k3v[ b + 1U ] * ( dt * scale );
        tmpPos[ b + 2U ] = m_pos[ b + 2U ] + k3v[ b + 2U ] * ( dt * scale );
    }
    ComputeAccelerationsForState( tmpPos, k4a );

    const Float64 dt6 = dt / 6.0;
    for ( UInt32 i = 0U; i < n; ++i )
    {
        if ( m_fixed[ i ] )
            continue;
        const size_t b = static_cast< size_t >( i ) * 3U;
        m_pos[ b ]      += dt6 * ( m_vel[ b ]      + 2.0 * k2v[ b ]      + 2.0 * k3v[ b ]      + k4v[ b ] );
        m_pos[ b + 1U ] += dt6 * ( m_vel[ b + 1U ] + 2.0 * k2v[ b + 1U ] + 2.0 * k3v[ b + 1U ] + k4v[ b + 1U ] );
        m_pos[ b + 2U ] += dt6 * ( m_vel[ b + 2U ] + 2.0 * k2v[ b + 2U ] + 2.0 * k3v[ b + 2U ] + k4v[ b + 2U ] );
        m_vel[ b ]      += dt6 * ( k1a[ b ]      + 2.0 * k2a[ b ]      + 2.0 * k3a[ b ]      + k4a[ b ] );
        m_vel[ b + 1U ] += dt6 * ( k1a[ b + 1U ] + 2.0 * k2a[ b + 1U ] + 2.0 * k3a[ b + 1U ] + k4a[ b + 1U ] );
        m_vel[ b + 2U ] += dt6 * ( k1a[ b + 2U ] + 2.0 * k2a[ b + 2U ] + 2.0 * k3a[ b + 2U ] + k4a[ b + 2U ] );
    }
    ComputeAccelerationsForState( m_pos, m_acc );
}

/*-------------------------------------------------------------------------*/

void
CNBodySpaceSimulator::Step( Float64 dtSeconds, UInt32 subSteps )
{
    if ( subSteps == 0U || fabs( dtSeconds ) < 1e-18 || m_mass.empty() )
        return;

    const Float64 h = dtSeconds / static_cast< Float64 >( subSteps );
    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        switch ( m_integrator )
        {
            case NBODYINTEGRATOR_YOSHIDA4:
                StepYoshida4( h );
                break;
            case NBODYINTEGRATOR_RK4:
                StepRK4( h );
                break;
            case NBODYINTEGRATOR_VELOCITY_VERLET:
            default:
                StepVelocityVerlet( h );
                break;
        }
    }
}

/*-------------------------------------------------------------------------*/

SNBodyEnergyMetrics
CNBodySpaceSimulator::ComputeEnergyAndMomentum( void ) const
{
    SNBodyEnergyMetrics metrics;
    const UInt32 n = static_cast< UInt32 >( m_mass.size() );
    if ( n == 0U )
        return metrics;

    const Float64 epsSq = m_softeningLength * m_softeningLength;
    Float64 totalMass = 0.0;
    TVec3 comAccum( 0.0, 0.0, 0.0 );
    TVec3 lAccum( 0.0, 0.0, 0.0 );

    for ( UInt32 i = 0U; i < n; ++i )
    {
        const size_t bi = static_cast< size_t >( i ) * 3U;
        const Float64 mi = m_mass[ i ];
        const TVec3 ri( m_pos[ bi ], m_pos[ bi + 1U ], m_pos[ bi + 2U ] );
        const TVec3 vi( m_vel[ bi ], m_vel[ bi + 1U ], m_vel[ bi + 2U ] );

        metrics.kineticEnergy += 0.5 * mi * ( vi.x * vi.x + vi.y * vi.y + vi.z * vi.z );
        const TVec3 rCrossV = ri.Cross( vi );
        lAccum.x += mi * rCrossV.x;
        lAccum.y += mi * rCrossV.y;
        lAccum.z += mi * rCrossV.z;

        comAccum.x += mi * ri.x;
        comAccum.y += mi * ri.y;
        comAccum.z += mi * ri.z;
        totalMass += mi;

        for ( UInt32 j = i + 1U; j < n; ++j )
        {
            const size_t bj = static_cast< size_t >( j ) * 3U;
            const Float64 dx = m_pos[ bj ]      - ri.x;
            const Float64 dy = m_pos[ bj + 1U ] - ri.y;
            const Float64 dz = m_pos[ bj + 2U ] - ri.z;
            const Float64 dist = sqrt( dx * dx + dy * dy + dz * dz + epsSq );
            if ( dist > 0.0 )
            {
                metrics.potentialEnergy -= ( m_gravitationalConstant * mi * m_mass[ j ] ) / dist;
            }
        }
    }

    metrics.totalEnergy = metrics.kineticEnergy + metrics.potentialEnergy;
    metrics.totalAngularMomentum = lAccum;
    if ( totalMass > 0.0 )
    {
        metrics.centerOfMass = TVec3( comAccum.x / totalMass, comAccum.y / totalMass, comAccum.z / totalMass );
    }
    return metrics;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CRocketTrajectorySimulator                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

CRocketTrajectorySimulator::CRocketTrajectorySimulator( void )
    : m_desc()
    , m_state()
    , m_telemetry()
{
}

/*-------------------------------------------------------------------------*/

CRocketTrajectorySimulator::~CRocketTrajectorySimulator()
{
}

/*-------------------------------------------------------------------------*/

Float64
CRocketTrajectorySimulator::ComputeCarriedMassAboveStage( UInt32 stageIdx ) const
{
    Float64 mass = m_desc.payloadMassKg;
    const UInt32 n = static_cast< UInt32 >( m_desc.stages.size() );
    for ( UInt32 i = stageIdx + 1U; i < n; ++i )
    {
        const SRocketStageSpec& st = m_desc.stages[ i ];
        const Float64 dry = ( st.dryMassKg > 0.0 ) ? st.dryMassKg : st.structuralMassKg;
        mass += dry + st.propellantMassKg;
    }
    return mass;
}

/*-------------------------------------------------------------------------*/

void
CRocketTrajectorySimulator::Initialize( const SRocketFlightVehicleDesc& desc, const TVec3& initialPos, const TVec3& initialVel )
{
    m_desc = desc;
    m_state = SRocketFlightState();
    m_telemetry = SRocketFlightTelemetry();

    m_state.position = initialPos;
    m_state.velocity = initialVel;
    m_state.timeS = 0.0;

    if ( m_desc.stages.empty() )
    {
        m_state.currentStageIndex = 0U;
        m_state.propellantRemainingKg = 0.0;
        m_state.currentMassKg = m_desc.payloadMassKg;
        m_state.burnoutReached = true;
    }
    else
    {
        m_state.currentStageIndex = 0U;
        const SRocketStageSpec& st0 = m_desc.stages[ 0 ];
        const Float64 dry0 = ( st0.dryMassKg > 0.0 ) ? st0.dryMassKg : st0.structuralMassKg;
        m_state.propellantRemainingKg = st0.propellantMassKg;
        m_state.currentMassKg = ComputeCarriedMassAboveStage( 0U ) + dry0 + st0.propellantMassKg;
        m_state.burnoutReached = ( st0.propellantMassKg <= 0.0 );
    }

    UpdateTelemetry( 0.0, 0.0, 0.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

SAtmosphereSample
CRocketTrajectorySimulator::SampleAtmosphere( Float64 altitudeM ) const
{
    if ( m_desc.useUS76Atmosphere )
    {
        return CPlanetaryAtmosphere::EvaluateUSStandard1976( altitudeM );
    }
    if ( m_desc.useExponentialAtmosphere && m_desc.planet.atmosphereScaleHeightM > 0.0 )
    {
        SExponentialAtmosphereDesc expDesc;
        expDesc.surfacePressurePa = m_desc.planet.surfacePressurePa;
        expDesc.surfaceTempK = ( m_desc.planet.surfaceTempK > 0.0 ) ? m_desc.planet.surfaceTempK : 288.15;
        expDesc.surfaceDensityKgM3 = ( m_desc.planet.id == CELESTIALBODY_MARS ) ? 0.020 : 1.225;
        expDesc.scaleHeightM = m_desc.planet.atmosphereScaleHeightM;
        expDesc.gamma = 1.4;
        expDesc.specificGasConstantR = 287.05287;
        expDesc.planetRadiusM = m_desc.planet.equatorialRadiusM;
        return CPlanetaryAtmosphere::EvaluateExponential( expDesc, altitudeM );
    }
    return SAtmosphereSample();
}

/*-------------------------------------------------------------------------*/

CRocketTrajectorySimulator::TVec3
CRocketTrajectorySimulator::ComputeThrustDirection( const TVec3& pos, const TVec3& vel, Float64 altitudeM ) const
{
    const Float64 r = sqrt( pos.x * pos.x + pos.y * pos.y + pos.z * pos.z );
    const TVec3 up = ( r > 1e-9 ) ? TVec3( pos.x / r, pos.y / r, pos.z / r ) : TVec3( 1.0, 0.0, 0.0 );

    /* Build orthonormal local horizontal downrange direction */
    const Float64 azDotUp = m_desc.azimuthUnitDir.x * up.x + m_desc.azimuthUnitDir.y * up.y + m_desc.azimuthUnitDir.z * up.z;
    TVec3 horiz(
        m_desc.azimuthUnitDir.x - azDotUp * up.x,
        m_desc.azimuthUnitDir.y - azDotUp * up.y,
        m_desc.azimuthUnitDir.z - azDotUp * up.z );
    const Float64 hLen = sqrt( horiz.x * horiz.x + horiz.y * horiz.y + horiz.z * horiz.z );
    if ( hLen > 1e-9 )
    {
        horiz.x /= hLen;
        horiz.y /= hLen;
        horiz.z /= hLen;
    }
    else
    {
        /* Fallback perpendicular to up */
        TVec3 ref( 0.0, 1.0, 0.0 );
        if ( fabs( up.y ) > 0.9 )
            ref = TVec3( 0.0, 0.0, 1.0 );
        horiz = up.Cross( ref );
        const Float64 l = sqrt( horiz.x * horiz.x + horiz.y * horiz.y + horiz.z * horiz.z );
        if ( l > 1e-9 ) { horiz.x /= l; horiz.y /= l; horiz.z /= l; }
    }

    (void) vel;

    if ( altitudeM <= m_desc.gravityTurnStartAltitudeM )
        return up;

    const Float64 halfPi = 0.5 * CAstroConstants::Pi();
    Float64 pitch = m_desc.targetPitchAtEndRad;
    if ( altitudeM < m_desc.gravityTurnEndAltitudeM && m_desc.gravityTurnEndAltitudeM > m_desc.gravityTurnStartAltitudeM )
    {
        const Float64 t = ( altitudeM - m_desc.gravityTurnStartAltitudeM ) /
                          ( m_desc.gravityTurnEndAltitudeM - m_desc.gravityTurnStartAltitudeM );
        pitch = halfPi + ( m_desc.targetPitchAtEndRad - halfPi ) * t;
    }

    const Float64 sinP = sin( pitch );
    const Float64 cosP = cos( pitch );
    TVec3 dir( up.x * sinP + horiz.x * cosP, up.y * sinP + horiz.y * cosP, up.z * sinP + horiz.z * cosP );
    const Float64 dLen = sqrt( dir.x * dir.x + dir.y * dir.y + dir.z * dir.z );
    if ( dLen > 1e-9 ) { dir.x /= dLen; dir.y /= dLen; dir.z /= dLen; }
    return dir;
}

/*-------------------------------------------------------------------------*/

void
CRocketTrajectorySimulator::EvaluateDerivatives(
    const TVec3& pos,
    const TVec3& vel,
    Float64 massKg,
    UInt32 stageIdx,
    bool burning,
    TVec3& outDPos,
    TVec3& outDVel,
    Float64& outDMass,
    Float64& outThrustAccelMag,
    Float64& outDragAccelMag,
    Float64& outGravLossRate ) const
{
    outDPos = vel;
    outDMass = 0.0;
    outThrustAccelMag = 0.0;
    outDragAccelMag = 0.0;
    outGravLossRate = 0.0;

    const Float64 rSq = pos.x * pos.x + pos.y * pos.y + pos.z * pos.z;
    const Float64 r = sqrt( rSq );
    if ( r <= 1e-6 || massKg <= 1e-6 )
    {
        outDVel = TVec3( 0.0, 0.0, 0.0 );
        return;
    }

    const Float64 invR3 = -m_desc.planet.mu / ( rSq * r );
    TVec3 acc( pos.x * invR3, pos.y * invR3, pos.z * invR3 );

    if ( m_desc.enableJ2 && m_desc.planet.j2 != 0.0 )
    {
        const TVec3 j2Acc = COrbitalMechanics::ComputeJ2Acceleration( pos, m_desc.planet.mu, m_desc.planet.equatorialRadiusM, m_desc.planet.j2 );
        acc.x += j2Acc.x;
        acc.y += j2Acc.y;
        acc.z += j2Acc.z;
    }

    const Float64 altitudeM = r - m_desc.planet.equatorialRadiusM;
    const SAtmosphereSample atmo = SampleAtmosphere( altitudeM );

    /* Atmospheric drag (relative to still atmosphere in inertial launch frame) */
    if ( atmo.densityKgM3 > 0.0 && m_desc.dragCoeff > 0.0 && m_desc.refAreaM2 > 0.0 )
    {
        const TVec3 dragF = CPlanetaryAtmosphere::ComputeDragForce( atmo.densityKgM3, vel, m_desc.dragCoeff, m_desc.refAreaM2 );
        const TVec3 dragA( dragF.x / massKg, dragF.y / massKg, dragF.z / massKg );
        acc.x += dragA.x;
        acc.y += dragA.y;
        acc.z += dragA.z;
        outDragAccelMag = sqrt( dragA.x * dragA.x + dragA.y * dragA.y + dragA.z * dragA.z );
    }

    /* Propulsion */
    if ( burning && stageIdx < static_cast< UInt32 >( m_desc.stages.size() ) )
    {
        const SRocketStageSpec& st = m_desc.stages[ stageIdx ];
        const Float64 g0 = CAstroConstants::StandardGravity();
        const Float64 veVac = st.ispVacuumS * g0;
        if ( st.thrustVacuumN > 0.0 && veVac > 0.0 )
        {
            const Float64 mdot = st.thrustVacuumN / veVac;
            Float64 pRatio = atmo.pressurePa / 101325.0;
            if ( pRatio < 0.0 ) pRatio = 0.0;
            if ( pRatio > 1.0 ) pRatio = 1.0;

            Float64 thrustN = st.thrustVacuumN;
            if ( st.nozzleExitAreaM2 > 0.0 )
            {
                thrustN = st.thrustVacuumN - atmo.pressurePa * st.nozzleExitAreaM2;
            }
            else if ( st.ispSeaLevelS > 0.0 )
            {
                const Float64 ispEff = st.ispVacuumS + ( st.ispSeaLevelS - st.ispVacuumS ) * pRatio;
                thrustN = mdot * ispEff * g0;
            }
            if ( thrustN < 0.0 ) thrustN = 0.0;

            const TVec3 tDir = ComputeThrustDirection( pos, vel, altitudeM );
            const Float64 tAccMag = thrustN / massKg;
            acc.x += tDir.x * tAccMag;
            acc.y += tDir.y * tAccMag;
            acc.z += tDir.z * tAccMag;
            outDMass = -mdot;
            outThrustAccelMag = tAccMag;

            const Float64 gLocal = m_desc.planet.mu / rSq;
            const Float64 upDotT = ( pos.x * tDir.x + pos.y * tDir.y + pos.z * tDir.z ) / r;
            if ( upDotT > 0.0 )
                outGravLossRate = gLocal * upDotT;
        }
    }

    outDVel = acc;
}

/*-------------------------------------------------------------------------*/

void
CRocketTrajectorySimulator::UpdateTelemetry( Float64 lastDragAccel, Float64 lastGravLossRate, Float64 lastThrustAccel, Float64 dt )
{
    const Float64 r = sqrt( m_state.position.x * m_state.position.x +
                            m_state.position.y * m_state.position.y +
                            m_state.position.z * m_state.position.z );
    const Float64 v = sqrt( m_state.velocity.x * m_state.velocity.x +
                            m_state.velocity.y * m_state.velocity.y +
                            m_state.velocity.z * m_state.velocity.z );
    const Float64 alt = r - m_desc.planet.equatorialRadiusM;
    const SAtmosphereSample atmo = SampleAtmosphere( alt );

    m_telemetry.altitudeM = alt;
    m_telemetry.speedMS = v;
    m_telemetry.machNumber = CPlanetaryAtmosphere::ComputeMachNumber( v, atmo.speedOfSoundMS );
    m_telemetry.dynamicPressurePa = CRocketPropulsion::ComputeDynamicPressure( atmo.densityKgM3, v );
    if ( m_telemetry.dynamicPressurePa > m_telemetry.maxQPa )
        m_telemetry.maxQPa = m_telemetry.dynamicPressurePa;

    const Float64 gLoad = ( lastThrustAccel + lastDragAccel ) / CAstroConstants::StandardGravity();
    if ( gLoad > m_telemetry.peakGLoad )
        m_telemetry.peakGLoad = gLoad;

    if ( dt > 0.0 )
    {
        m_telemetry.dragLossMS += lastDragAccel * dt;
        m_telemetry.gravityLossMS += lastGravLossRate * dt;
        m_telemetry.totalDeltaVAppliedMS += lastThrustAccel * dt;
    }

    const SOrbitalElements el = COrbitalMechanics::StateVectorToElements(
        SOrbitalStateVector( m_state.position, m_state.velocity ), m_desc.planet.mu );
    if ( el.semiMajorAxis > 0.0 && el.eccentricity < 1.0 )
    {
        m_telemetry.apoapsisAltitudeM = COrbitalMechanics::ComputeApoapsisRadius( el.semiMajorAxis, el.eccentricity ) - m_desc.planet.equatorialRadiusM;
        m_telemetry.periapsisAltitudeM = COrbitalMechanics::ComputePeriapsisRadius( el.semiMajorAxis, el.eccentricity ) - m_desc.planet.equatorialRadiusM;
    }
    else
    {
        m_telemetry.apoapsisAltitudeM = alt;
        m_telemetry.periapsisAltitudeM = ( el.semiMajorAxis != 0.0 )
            ? ( COrbitalMechanics::ComputePeriapsisRadius( el.semiMajorAxis, el.eccentricity ) - m_desc.planet.equatorialRadiusM )
            : alt;
    }

    m_telemetry.currentStageIndex = m_state.currentStageIndex;
    m_telemetry.propellantRemainingKg = m_state.propellantRemainingKg;
    m_telemetry.burnoutReached = m_state.burnoutReached;
}

/*-------------------------------------------------------------------------*/

void
CRocketTrajectorySimulator::Step( Float64 dtSeconds, UInt32 subSteps )
{
    if ( subSteps == 0U || dtSeconds <= 0.0 )
        return;

    const Float64 h = dtSeconds / static_cast< Float64 >( subSteps );
    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        /* Auto-stage if current stage propellant is depleted */
        while ( !m_state.burnoutReached && m_state.propellantRemainingKg <= 1e-9 )
        {
            if ( m_state.currentStageIndex + 1U < static_cast< UInt32 >( m_desc.stages.size() ) )
            {
                ++m_state.currentStageIndex;
                const SRocketStageSpec& next = m_desc.stages[ m_state.currentStageIndex ];
                const Float64 dryNext = ( next.dryMassKg > 0.0 ) ? next.dryMassKg : next.structuralMassKg;
                m_state.propellantRemainingKg = next.propellantMassKg;
                m_state.currentMassKg = ComputeCarriedMassAboveStage( m_state.currentStageIndex ) + dryNext + next.propellantMassKg;
            }
            else
            {
                m_state.propellantRemainingKg = 0.0;
                m_state.burnoutReached = true;
            }
        }

        const bool burning = !m_state.burnoutReached;
        const UInt32 stageIdx = m_state.currentStageIndex;

        TVec3 k1p, k1v, k2p, k2v, k3p, k3v, k4p, k4v;
        Float64 k1m, k2m, k3m, k4m;
        Float64 tAcc1, dAcc1, gLoss1;
        Float64 tmpT, tmpD, tmpG;

        EvaluateDerivatives( m_state.position, m_state.velocity, m_state.currentMassKg, stageIdx, burning, k1p, k1v, k1m, tAcc1, dAcc1, gLoss1 );

        const Float64 h2 = 0.5 * h;
        const Float64 m2 = m_state.currentMassKg + k1m * h2;
        EvaluateDerivatives(
            TVec3( m_state.position.x + k1p.x * h2, m_state.position.y + k1p.y * h2, m_state.position.z + k1p.z * h2 ),
            TVec3( m_state.velocity.x + k1v.x * h2, m_state.velocity.y + k1v.y * h2, m_state.velocity.z + k1v.z * h2 ),
            ( m2 > 1e-6 ) ? m2 : m_state.currentMassKg, stageIdx, burning, k2p, k2v, k2m, tmpT, tmpD, tmpG );

        const Float64 m3 = m_state.currentMassKg + k2m * h2;
        EvaluateDerivatives(
            TVec3( m_state.position.x + k2p.x * h2, m_state.position.y + k2p.y * h2, m_state.position.z + k2p.z * h2 ),
            TVec3( m_state.velocity.x + k2v.x * h2, m_state.velocity.y + k2v.y * h2, m_state.velocity.z + k2v.z * h2 ),
            ( m3 > 1e-6 ) ? m3 : m_state.currentMassKg, stageIdx, burning, k3p, k3v, k3m, tmpT, tmpD, tmpG );

        const Float64 m4 = m_state.currentMassKg + k3m * h;
        EvaluateDerivatives(
            TVec3( m_state.position.x + k3p.x * h, m_state.position.y + k3p.y * h, m_state.position.z + k3p.z * h ),
            TVec3( m_state.velocity.x + k3v.x * h, m_state.velocity.y + k3v.y * h, m_state.velocity.z + k3v.z * h ),
            ( m4 > 1e-6 ) ? m4 : m_state.currentMassKg, stageIdx, burning, k4p, k4v, k4m, tmpT, tmpD, tmpG );

        const Float64 h6 = h / 6.0;
        m_state.position.x += h6 * ( k1p.x + 2.0 * k2p.x + 2.0 * k3p.x + k4p.x );
        m_state.position.y += h6 * ( k1p.y + 2.0 * k2p.y + 2.0 * k3p.y + k4p.y );
        m_state.position.z += h6 * ( k1p.z + 2.0 * k2p.z + 2.0 * k3p.z + k4p.z );
        m_state.velocity.x += h6 * ( k1v.x + 2.0 * k2v.x + 2.0 * k3v.x + k4v.x );
        m_state.velocity.y += h6 * ( k1v.y + 2.0 * k2v.y + 2.0 * k3v.y + k4v.y );
        m_state.velocity.z += h6 * ( k1v.z + 2.0 * k2v.z + 2.0 * k3v.z + k4v.z );

        const Float64 dm = h6 * ( k1m + 2.0 * k2m + 2.0 * k3m + k4m );
        if ( burning )
        {
            Float64 used = -dm;
            if ( used > m_state.propellantRemainingKg )
                used = m_state.propellantRemainingKg;
            m_state.propellantRemainingKg -= used;
            m_state.currentMassKg -= used;
        }
        m_state.timeS += h;

        UpdateTelemetry( dAcc1, gLoss1, tAcc1, h );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
