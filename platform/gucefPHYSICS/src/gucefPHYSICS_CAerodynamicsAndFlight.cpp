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

#include "gucefPHYSICS_CAerodynamicsAndFlight.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAeroBallisticsHelper
{
    public:

    static MATH::CTVector3D< Float64 > EvalAccel( const MATH::CTVector3D< Float64 >& vel, const MATH::CTVector3D< Float64 >& omega, const SBallisticParams& p )
    {
        typedef MATH::CTVector3D< Float64 > TVec3;
        TVec3 acc( 0.0, p.gravityY, 0.0 );
        if ( p.massKg <= 0.0 )
            return acc;

        const TVec3 rel( vel.x - p.windVelocity.x, vel.y - p.windVelocity.y, vel.z - p.windVelocity.z );
        const Float64 speed = sqrt( rel.x * rel.x + rel.y * rel.y + rel.z * rel.z );

        if ( p.airDensityKgM3 > 0.0 && p.refAreaM2 > 0.0 )
        {
            if ( p.dragCoeff > 0.0 && speed > 0.0 )
            {
                const Float64 k = -0.5 * p.airDensityKgM3 * p.dragCoeff * p.refAreaM2 * speed / p.massKg;
                acc.x += k * rel.x;
                acc.y += k * rel.y;
                acc.z += k * rel.z;
            }
            if ( p.magnusLiftCoeff > 0.0 && p.radiusM > 0.0 )
            {
                const TVec3 fMag = CAerodynamicsAndFlight::ComputeMagnusForce( p.airDensityKgM3, p.refAreaM2, p.radiusM, p.magnusLiftCoeff, omega, rel );
                acc.x += fMag.x / p.massKg;
                acc.y += fMag.y / p.massKg;
                acc.z += fMag.z / p.massKg;
            }
        }

        const TVec3 cor = CAerodynamicsAndFlight::ComputeCoriolisAcceleration( p.earthOmegaVec, vel );
        acc.x += cor.x;
        acc.y += cor.y;
        acc.z += cor.z;
        return acc;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      SUBSONIC & WING THEORY                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeLiftForceN( Float64 densityKgM3, Float64 speedMS, Float64 wingAreaM2, Float64 liftCoeff )
{
    return 0.5 * densityKgM3 * speedMS * speedMS * wingAreaM2 * liftCoeff;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeDragForceN( Float64 densityKgM3, Float64 speedMS, Float64 refAreaM2, Float64 dragCoeff )
{
    return 0.5 * densityKgM3 * speedMS * speedMS * refAreaM2 * dragCoeff;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeThinAirfoilCL( Float64 alphaRad )
{
    return CAstroConstants::TwoPi() * alphaRad;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeInducedDragCoeff( Float64 liftCoeff, Float64 aspectRatio, Float64 oswaldEfficiency )
{
    const Float64 denom = CAstroConstants::Pi() * aspectRatio * oswaldEfficiency;
    if ( denom <= 0.0 ) return 0.0;
    return ( liftCoeff * liftCoeff ) / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeFiniteWingLiftSlope( Float64 a0PerRad, Float64 aspectRatio, Float64 oswaldEfficiency )
{
    const Float64 denom = CAstroConstants::Pi() * oswaldEfficiency * aspectRatio;
    if ( denom <= 0.0 ) return 0.0;
    return a0PerRad / ( 1.0 + a0PerRad / denom );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeMaxLiftToDrag( Float64 cd0, Float64 aspectRatio, Float64 oswaldEfficiency )
{
    if ( cd0 <= 0.0 || aspectRatio <= 0.0 || oswaldEfficiency <= 0.0 ) return 0.0;
    const Float64 k = 1.0 / ( CAstroConstants::Pi() * oswaldEfficiency * aspectRatio );
    return 0.5 / sqrt( cd0 * k );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeStallSpeedMS( Float64 weightN, Float64 densityKgM3, Float64 wingAreaM2, Float64 clMax )
{
    const Float64 denom = densityKgM3 * wingAreaM2 * clMax;
    if ( weightN <= 0.0 || denom <= 0.0 ) return 0.0;
    return sqrt( ( 2.0 * weightN ) / denom );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeBreguetJetRangeM( Float64 cruiseSpeedMS, Float64 tsfcPerS, Float64 liftToDrag, Float64 initialMassKg, Float64 finalMassKg )
{
    if ( cruiseSpeedMS <= 0.0 || tsfcPerS <= 0.0 || liftToDrag <= 0.0 || initialMassKg <= finalMassKg || finalMassKg <= 0.0 )
        return 0.0;
    return ( cruiseSpeedMS / tsfcPerS ) * liftToDrag * log( initialMassKg / finalMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeBreguetPropRangeM( Float64 propEfficiency, Float64 sfcKgPerJ, Float64 liftToDrag, Float64 initialMassKg, Float64 finalMassKg )
{
    if ( propEfficiency <= 0.0 || sfcKgPerJ <= 0.0 || liftToDrag <= 0.0 || initialMassKg <= finalMassKg || finalMassKg <= 0.0 )
        return 0.0;
    return ( propEfficiency / ( sfcKgPerJ * CAstroConstants::StandardGravity() ) ) * liftToDrag * log( initialMassKg / finalMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputePrandtlGlauertFactor( Float64 mach )
{
    const Float64 m = fabs( mach );
    if ( m >= 1.0 ) return 0.0;
    return 1.0 / sqrt( 1.0 - m * m );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SUPERSONIC & COMPRESSIBLE FLOW                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeMachConeAngleRad( Float64 mach )
{
    if ( mach < 1.0 ) return 0.0;
    return asin( 1.0 / mach );
}

/*-------------------------------------------------------------------------*/

SNormalShockResult
CAerodynamicsAndFlight::ComputeNormalShock( Float64 m1, Float64 gamma )
{
    SNormalShockResult res;
    if ( m1 < 1.0 || gamma <= 1.0 )
        return res;

    const Float64 m1Sq = m1 * m1;
    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;

    res.m2 = sqrt( ( 1.0 + 0.5 * gm1 * m1Sq ) / ( gamma * m1Sq - 0.5 * gm1 ) );
    res.pressureRatio = 1.0 + ( 2.0 * gamma / gp1 ) * ( m1Sq - 1.0 );
    res.densityRatio = ( gp1 * m1Sq ) / ( 2.0 + gm1 * m1Sq );
    res.tempRatio = res.pressureRatio / res.densityRatio;

    const Float64 t1 = pow( res.densityRatio, gamma / gm1 );
    const Float64 t2 = pow( res.pressureRatio, -1.0 / gm1 );
    res.stagnationPressureRatio = t1 * t2;
    res.valid = true;
    return res;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeObliqueShockDeflectionRad( Float64 m1, Float64 shockBetaRad, Float64 gamma )
{
    if ( m1 <= 1.0 || gamma <= 1.0 || shockBetaRad <= 0.0 || shockBetaRad >= 0.5 * CAstroConstants::Pi() )
        return 0.0;

    const Float64 sB = sin( shockBetaRad );
    const Float64 m1Sq = m1 * m1;
    const Float64 num = 2.0 * ( m1Sq * sB * sB - 1.0 );
    const Float64 den = tan( shockBetaRad ) * ( m1Sq * ( gamma + cos( 2.0 * shockBetaRad ) ) + 2.0 );
    if ( num <= 0.0 || den <= 0.0 )
        return 0.0;
    return atan( num / den );
}

/*-------------------------------------------------------------------------*/

SObliqueShockResult
CAerodynamicsAndFlight::SolveWeakObliqueShock( Float64 m1, Float64 deflectionThetaRad, Float64 gamma )
{
    SObliqueShockResult res;
    if ( m1 <= 1.0 || deflectionThetaRad <= 0.0 || gamma <= 1.0 )
        return res;

    const Float64 mu = ComputeMachConeAngleRad( m1 );
    const Float64 halfPi = 0.5 * CAstroConstants::Pi();

    /* Find theta_max via coarse scan on [mu, pi/2] to bracket the weak branch */
    const UInt32 scanSteps = 200U;
    Float64 betaMax = mu;
    Float64 thetaMax = 0.0;
    for ( UInt32 i = 1U; i < scanSteps; ++i )
    {
        const Float64 b = mu + ( halfPi - mu ) * ( static_cast< Float64 >( i ) / static_cast< Float64 >( scanSteps ) );
        const Float64 t = ComputeObliqueShockDeflectionRad( m1, b, gamma );
        if ( t > thetaMax )
        {
            thetaMax = t;
            betaMax = b;
        }
    }

    if ( deflectionThetaRad >= thetaMax )
        return res;

    /* Bisection on weak branch [mu, betaMax] */
    Float64 lo = mu;
    Float64 hi = betaMax;
    for ( UInt32 iter = 0U; iter < 80U; ++iter )
    {
        const Float64 mid = 0.5 * ( lo + hi );
        const Float64 t = ComputeObliqueShockDeflectionRad( m1, mid, gamma );
        if ( fabs( t - deflectionThetaRad ) < 1e-13 )
        {
            lo = hi = mid;
            break;
        }
        if ( t < deflectionThetaRad )
            lo = mid;
        else
            hi = mid;
    }

    const Float64 beta = 0.5 * ( lo + hi );
    const Float64 mn1 = m1 * sin( beta );
    const SNormalShockResult ns = ComputeNormalShock( mn1, gamma );
    if ( !ns.valid )
        return res;

    const Float64 sinDiff = sin( beta - deflectionThetaRad );
    if ( fabs( sinDiff ) <= 1e-12 )
        return res;

    res.shockAngleBetaRad = beta;
    res.m2 = ns.m2 / sinDiff;
    res.pressureRatio = ns.pressureRatio;
    res.densityRatio = ns.densityRatio;
    res.tempRatio = ns.tempRatio;
    res.valid = true;
    return res;
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputePrandtlMeyerAngleRad( Float64 mach, Float64 gamma )
{
    if ( mach <= 1.0 || gamma <= 1.0 ) return 0.0;
    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;
    const Float64 c = sqrt( gp1 / gm1 );
    const Float64 m2m1 = mach * mach - 1.0;
    return c * atan( sqrt( ( gm1 / gp1 ) * m2m1 ) ) - atan( sqrt( m2m1 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::InvertPrandtlMeyerMach( Float64 nuRad, Float64 gamma )
{
    if ( nuRad <= 0.0 || gamma <= 1.0 ) return 1.0;
    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;
    const Float64 nuMax = 0.5 * CAstroConstants::Pi() * ( sqrt( gp1 / gm1 ) - 1.0 );
    if ( nuRad >= nuMax ) return 0.0;

    Float64 lo = 1.0;
    Float64 hi = 2.0;
    while ( ComputePrandtlMeyerAngleRad( hi, gamma ) < nuRad && hi < 200.0 )
        hi *= 2.0;

    for ( UInt32 iter = 0U; iter < 90U; ++iter )
    {
        const Float64 mid = 0.5 * ( lo + hi );
        const Float64 f = ComputePrandtlMeyerAngleRad( mid, gamma ) - nuRad;
        if ( fabs( f ) < 1e-13 )
            return mid;
        if ( f < 0.0 ) lo = mid; else hi = mid;
    }
    return 0.5 * ( lo + hi );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      ROTORCRAFT & EXTERNAL BALLISTICS                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeActuatorDiskInducedVelocityMS( Float64 thrustN, Float64 densityKgM3, Float64 diskAreaM2 )
{
    const Float64 denom = 2.0 * densityKgM3 * diskAreaM2;
    if ( thrustN <= 0.0 || denom <= 0.0 ) return 0.0;
    return sqrt( thrustN / denom );
}

/*-------------------------------------------------------------------------*/

Float64
CAerodynamicsAndFlight::ComputeIdealHoverPowerW( Float64 thrustN, Float64 densityKgM3, Float64 diskAreaM2 )
{
    return thrustN * ComputeActuatorDiskInducedVelocityMS( thrustN, densityKgM3, diskAreaM2 );
}

/*-------------------------------------------------------------------------*/

CAerodynamicsAndFlight::TVec3
CAerodynamicsAndFlight::ComputeMagnusForce( Float64 densityKgM3, Float64 refAreaM2, Float64 radiusM, Float64 magnusCoeff, const TVec3& angularVelRadS, const TVec3& relVelMS )
{
    const TVec3 cross = angularVelRadS.Cross( relVelMS );
    const Float64 scale = 0.5 * densityKgM3 * refAreaM2 * radiusM * magnusCoeff;
    return TVec3( scale * cross.x, scale * cross.y, scale * cross.z );
}

/*-------------------------------------------------------------------------*/

CAerodynamicsAndFlight::TVec3
CAerodynamicsAndFlight::ComputeCoriolisAcceleration( const TVec3& earthOmegaRadS, const TVec3& velocityMS )
{
    const TVec3 cross = earthOmegaRadS.Cross( velocityMS );
    return TVec3( -2.0 * cross.x, -2.0 * cross.y, -2.0 * cross.z );
}

/*-------------------------------------------------------------------------*/

void
CAerodynamicsAndFlight::StepBallisticTrajectoryRK4( SBallisticState3D& state, const SBallisticParams& params, Float64 dtS, UInt32 subSteps )
{
    if ( subSteps == 0U || dtS <= 0.0 )
        return;

    const Float64 h = dtS / static_cast< Float64 >( subSteps );
    const Float64 h2 = 0.5 * h;
    const Float64 h6 = h / 6.0;

    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        const TVec3 k1v = CAeroBallisticsHelper::EvalAccel( state.velocity, state.angularVelocity, params );
        const TVec3 k1p = state.velocity;

        const TVec3 v2( state.velocity.x + h2 * k1v.x, state.velocity.y + h2 * k1v.y, state.velocity.z + h2 * k1v.z );
        const TVec3 k2v = CAeroBallisticsHelper::EvalAccel( v2, state.angularVelocity, params );
        const TVec3 k2p = v2;

        const TVec3 v3( state.velocity.x + h2 * k2v.x, state.velocity.y + h2 * k2v.y, state.velocity.z + h2 * k2v.z );
        const TVec3 k3v = CAeroBallisticsHelper::EvalAccel( v3, state.angularVelocity, params );
        const TVec3 k3p = v3;

        const TVec3 v4( state.velocity.x + h * k3v.x, state.velocity.y + h * k3v.y, state.velocity.z + h * k3v.z );
        const TVec3 k4v = CAeroBallisticsHelper::EvalAccel( v4, state.angularVelocity, params );
        const TVec3 k4p = v4;

        state.position.x += h6 * ( k1p.x + 2.0 * k2p.x + 2.0 * k3p.x + k4p.x );
        state.position.y += h6 * ( k1p.y + 2.0 * k2p.y + 2.0 * k3p.y + k4p.y );
        state.position.z += h6 * ( k1p.z + 2.0 * k2p.z + 2.0 * k3p.z + k4p.z );
        state.velocity.x += h6 * ( k1v.x + 2.0 * k2v.x + 2.0 * k3v.x + k4v.x );
        state.velocity.y += h6 * ( k1v.y + 2.0 * k2v.y + 2.0 * k3v.y + k4v.y );
        state.velocity.z += h6 * ( k1v.z + 2.0 * k2v.z + 2.0 * k3v.z + k4v.z );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
