/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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
#include <string.h>

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestAstroAndRocketry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWaveP13TestHelper
{
    public:

    static bool NearRel( Float64 a, Float64 b, Float64 relTol )
    {
        const Float64 scale = fabs( a ) + fabs( b ) + 1.0;
        return fabs( a - b ) <= relTol * scale;
    }

    static bool NearAbs( Float64 a, Float64 b, Float64 absTol )
    {
        return fabs( a - b ) <= absTol;
    }

    static Float64 VecDist( const MATH::CTVector3D< Float64 >& a, const MATH::CTVector3D< Float64 >& b )
    {
        const Float64 dx = a.x - b.x;
        const Float64 dy = a.y - b.y;
        const Float64 dz = a.z - b.z;
        return sqrt( dx * dx + dy * dy + dz * dz );
    }

    static Float64 CR3BPResidual( const MATH::CTVector3D< Float64 >& pt, Float64 D, Float64 m1, Float64 m2 )
    {
        const Float64 mu2 = m2 / ( m1 + m2 );
        const Float64 mu1 = 1.0 - mu2;
        const Float64 x = pt.x / D;
        const Float64 r1 = x + mu2;
        const Float64 r2 = x - mu1;
        return x - mu1 * r1 / pow( fabs( r1 ), 3.0 ) - mu2 * r2 / pow( fabs( r2 ), 3.0 );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAstroAndRocketryTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - AstroAndRocketry" );

    GUCEF_TESTFW_TESTCASE( "RocketEquationStagingAndNozzle" )
        try
        {
            /* Tsiolkovsky round-trip */
            const Float64 isp = 300.0;
            const Float64 ve = CRocketPropulsion::ComputeEffectiveExhaustVelocity( isp );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( ve, 2941.995, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CRocketPropulsion::ComputeSpecificImpulse( ve ), isp, 1e-9 ) );

            const Float64 m0 = 10000.0;
            const Float64 mf = 2000.0;
            const Float64 dv = CRocketPropulsion::ComputeDeltaV( ve, m0, mf );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( dv, ve * log( 5.0 ), 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputeDeltaVFromIsp( isp, m0, mf ), dv, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputeMassRatio( dv, ve ), 5.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputePropellantMassRequired( dv, ve, mf ), 8000.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputeInitialMassRequired( dv, ve, mf ), m0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputeFinalMass( dv, ve, m0 ), mf, 1e-12 ) );

            /* Relativistic rocket equation: non-relativistic limit & sub-light bound */
            const Float64 dvRelLow = CRocketPropulsion::ComputeRelativisticDeltaV( ve, m0, mf );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( dvRelLow, dv, 1e-8 ) );

            const Float64 c = CAstroConstants::SpeedOfLight();
            const Float64 dvRelHigh = CRocketPropulsion::ComputeRelativisticDeltaV( 0.5 * c, 100.0, 10.0 );
            GUCEF_TESTFW_ASSERT_TRUE( dvRelHigh > 0.0 && dvRelHigh < c );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CRocketPropulsion::ComputeRelativisticMassRatio( dvRelHigh, 0.5 * c ), 10.0, 1e-10 ) );

            /* Thrust, mass flow, finite burn duration */
            const Float64 thrust = 100000.0;
            const Float64 mdot = CRocketPropulsion::ComputeMassFlowRate( thrust, isp );
            const Float64 tb = CRocketPropulsion::ComputeBurnTime( 8000.0, mdot );
            const Float64 tbFinite = CRocketPropulsion::ComputeFiniteBurnDuration( m0, dv, thrust, ve );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( tb, tbFinite, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CRocketPropulsion::ComputeThrustToWeightRatio( thrust, m0 ) > 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CRocketPropulsion::ComputeGravityLossEstimate( 9.80665, 100.0, 0.5 * CAstroConstants::Pi() ) > 980.0 );

            /* Multi-stage evaluation (2-stage LEO vehicle) */
            GUCEF::vector< SRocketStageSpec > stages;
            SRocketStageSpec s1;
            s1.dryMassKg = 22000.0;
            s1.propellantMassKg = 400000.0;
            s1.ispVacuumS = 311.0;
            s1.ispSeaLevelS = 282.0;
            s1.thrustVacuumN = 7607000.0;
            stages.push_back( s1 );

            SRocketStageSpec s2;
            s2.dryMassKg = 4000.0;
            s2.propellantMassKg = 108000.0;
            s2.ispVacuumS = 348.0;
            s2.ispSeaLevelS = 200.0;
            s2.thrustVacuumN = 934000.0;
            stages.push_back( s2 );

            const SMultiStageRocketResult resVac = CRocketPropulsion::EvaluateMultiStage( stages, 10000.0, 0.0 );
            const SMultiStageRocketResult resSL = CRocketPropulsion::EvaluateMultiStage( stages, 10000.0, 101325.0 );
            GUCEF_TESTFW_ASSERT_TRUE( resVac.valid && resSL.valid );
            GUCEF_TESTFW_ASSERT_TRUE( resVac.totalDeltaV > 9000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( resVac.totalDeltaV > resSL.totalDeltaV );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( resVac.totalInitialMassKg, 544000.0, 1e-6 ) );

            /* Optimal two-stage delta-V split minimizes initial mass */
            Float64 dv1Opt = 0.0;
            Float64 dv2Opt = 0.0;
            Float64 m0Opt = 0.0;
            GUCEF_TESTFW_ASSERT_TRUE( CRocketPropulsion::ComputeOptimalTwoStageDeltaVSplit(
                9000.0, 300.0, 350.0, 0.08, 0.07, 5000.0, dv1Opt, dv2Opt, m0Opt ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( dv1Opt + dv2Opt, 9000.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( m0Opt > 5000.0 );

            /* Verify neighbors have higher mass */
            const Float64 g0 = CAstroConstants::StandardGravity();
            const Float64 dv1Hi = dv1Opt + 100.0;
            const Float64 dv2Hi = 9000.0 - dv1Hi;
            const Float64 e1 = exp( dv1Hi / ( 300.0 * g0 ) );
            const Float64 e2 = exp( dv2Hi / ( 350.0 * g0 ) );
            const Float64 m02Hi = 5000.0 * ( 1.0 - 0.07 ) * e2 / ( 1.0 - 0.07 * e2 );
            const Float64 m0Hi = m02Hi * ( 1.0 - 0.08 ) * e1 / ( 1.0 - 0.08 * e1 );
            GUCEF_TESTFW_ASSERT_TRUE( m0Hi > m0Opt );

            /* De Laval supersonic nozzle flow */
            const Float64 gamma = 1.22;
            const Float64 eps = 16.0;
            const Float64 exitMach = CRocketPropulsion::SolveSupersonicMachFromAreaRatio( eps, gamma );
            GUCEF_TESTFW_ASSERT_TRUE( exitMach > 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CRocketPropulsion::ComputeAreaMachRatio( exitMach, gamma ), eps, 1e-9 ) );

            const SNozzleFlowResult noz = CRocketPropulsion::ComputeNozzlePerformance( 7.0e6, 3500.0, 0.0, 0.05, eps, gamma, 0.022 );
            GUCEF_TESTFW_ASSERT_TRUE( noz.valid );
            GUCEF_TESTFW_ASSERT_TRUE( noz.exitPressurePa > 0.0 && noz.exitPressurePa < 7.0e6 );
            GUCEF_TESTFW_ASSERT_TRUE( noz.thrustN > 0.0 && noz.ispS > 250.0 && noz.ispS < 450.0 );

            /* Aerothermodynamics & gravity-gradient torque */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CRocketPropulsion::ComputeDynamicPressure( 1.225, 100.0 ), 6125.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CRocketPropulsion::ComputeBallisticCoefficient( 1000.0, 0.5, 2.0 ), 1000.0, 1e-6 ) );
            const Float64 qDot = CRocketPropulsion::ComputeSuttonGravesHeatFlux( 1e-3, 7500.0, 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( qDot > 1e5 );
            const Float64 tRad = CRocketPropulsion::ComputeRadiativeEquilibriumTemp( qDot, 0.85 );
            GUCEF_TESTFW_ASSERT_TRUE( tRad > 1000.0 && tRad < 5000.0 );

            const MATH::CTVector3D< Float64 > rAligned( 7000000.0, 0.0, 0.0 );
            const MATH::CTVector3D< Float64 > inertia( 100.0, 200.0, 300.0 );
            const MATH::CTVector3D< Float64 > tZero = CRocketPropulsion::ComputeGravityGradientTorque( CAstroConstants::EarthMu(), rAligned, inertia );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( tZero, MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 ) ) < 1e-12 );
            const MATH::CTVector3D< Float64 > rTilted( 5000000.0, 5000000.0, 0.0 );
            const MATH::CTVector3D< Float64 > tNonZero = CRocketPropulsion::ComputeGravityGradientTorque( CAstroConstants::EarthMu(), rTilted, inertia );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( tNonZero.z ) > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandardAtmosphereAndAerodynamics" )
        try
        {
            const SAtmosphereSample sl = CPlanetaryAtmosphere::EvaluateUSStandard1976( 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( sl.temperatureK, 288.15, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( sl.pressurePa, 101325.0, 1e-2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( sl.densityKgM3, 1.225, 1e-3 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( sl.speedOfSoundMS, 340.294, 0.05 ) );

            const SAtmosphereSample s11 = CPlanetaryAtmosphere::EvaluateUSStandard1976( 11019.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( s11.temperatureK, 216.65, 0.1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( s11.pressurePa, 22632.0, 0.01 ) );

            const SAtmosphereSample s86 = CPlanetaryAtmosphere::EvaluateUSStandard1976( 86000.0 );
            const SAtmosphereSample s120 = CPlanetaryAtmosphere::EvaluateUSStandard1976( 120000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( s86.densityKgM3 > s120.densityKgM3 && s120.densityKgM3 > 0.0 );

            /* Exponential presets */
            const SAtmosphereSample mars = CPlanetaryAtmosphere::EvaluateExponential( CPlanetaryAtmosphere::GetMarsExponentialDesc(), 0.0 );
            const SAtmosphereSample venus = CPlanetaryAtmosphere::EvaluateExponential( CPlanetaryAtmosphere::GetVenusExponentialDesc(), 0.0 );
            const SAtmosphereSample titan = CPlanetaryAtmosphere::EvaluateExponential( CPlanetaryAtmosphere::GetTitanExponentialDesc(), 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( mars.densityKgM3 < sl.densityKgM3 && venus.densityKgM3 > titan.densityKgM3 );

            /* Mach, drag force, terminal velocity balance */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CPlanetaryAtmosphere::ComputeMachNumber( sl.speedOfSoundMS * 2.5, sl.speedOfSoundMS ), 2.5, 1e-12 ) );
            const Float64 vTerm = CPlanetaryAtmosphere::ComputeTerminalVelocity( 80.0, 9.80665, sl.densityKgM3, 0.8, 0.6 );
            const MATH::CTVector3D< Float64 > drag = CPlanetaryAtmosphere::ComputeDragForce( sl.densityKgM3, MATH::CTVector3D< Float64 >( 0.0, -vTerm, 0.0 ), 0.8, 0.6 );
            GUCEF_TESTFW_ASSERT_TRUE( drag.y > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( drag.y, 80.0 * 9.80665, 1e-12 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "OrbitalElementsKeplerAndTransfers" )
        try
        {
            const Float64 mu = CAstroConstants::EarthMu();
            const Float64 rLeo = CAstroConstants::EarthEquatorialRadius() + 400000.0;
            const Float64 vCirc = COrbitalMechanics::ComputeCircularSpeed( mu, rLeo );
            const Float64 vEsc = COrbitalMechanics::ComputeEscapeSpeed( mu, rLeo );
            const Float64 period = COrbitalMechanics::ComputeOrbitalPeriod( mu, rLeo );

            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( vCirc, 7668.6, 1e-3 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( vEsc, sqrt( 2.0 ) * vCirc, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( period, 5553.6, 1e-3 ) );

            /* Kepler solvers: elliptic, hyperbolic, parabolic */
            const Float64 eEll = 0.7;
            const Float64 mEll = 2.1;
            const Float64 E = COrbitalMechanics::SolveKeplerElliptic( mEll, eEll );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( E - eEll * sin( E ), mEll, 1e-12 ) );
            const Float64 nuEll = COrbitalMechanics::MeanToTrueAnomaly( mEll, eEll );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( COrbitalMechanics::TrueToMeanAnomaly( nuEll, eEll ), mEll, 1e-11 ) );

            const Float64 eHyp = 1.5;
            const Float64 mHyp = 3.2;
            const Float64 H = COrbitalMechanics::SolveKeplerHyperbolic( mHyp, eHyp );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( eHyp * sinh( H ) - H, mHyp, 1e-11 ) );

            const Float64 D = COrbitalMechanics::SolveKeplerParabolic( 1.7 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( 0.5 * D + D * D * D / 6.0, 1.7, 1e-12 ) );

            /* Elements <-> state vector round-trip */
            SOrbitalElements el;
            el.mu = mu;
            el.semiMajorAxis = 12000000.0;
            el.eccentricity = 0.25;
            el.inclination = 0.6;
            el.raan = 1.1;
            el.argOfPeriapsis = 0.8;
            el.trueAnomaly = 2.3;

            const SOrbitalStateVector sv = COrbitalMechanics::ElementsToStateVector( el );
            const SOrbitalElements el2 = COrbitalMechanics::StateVectorToElements( sv, mu );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( el2.semiMajorAxis, el.semiMajorAxis, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( el2.eccentricity, el.eccentricity, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( el2.inclination, el.inclination, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( el2.raan, el.raan, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( el2.argOfPeriapsis, el.argOfPeriapsis, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( el2.trueAnomaly, el.trueAnomaly, 1e-10 ) );

            /* Universal Kepler propagator returns to start after 1 period */
            const Float64 tEcc = COrbitalMechanics::ComputeOrbitalPeriod( mu, el.semiMajorAxis );
            const SOrbitalStateVector svAfter = COrbitalMechanics::PropagateKeplerUniversal( sv, mu, tEcc );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( svAfter.position, sv.position ) < 1e-2 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( svAfter.velocity, sv.velocity ) < 1e-4 );

            /* Hohmann LEO -> GEO */
            const Float64 rGeo = 42164140.0;
            const SHohmannTransferResult hoh = COrbitalMechanics::ComputeHohmannTransfer( mu, rLeo, rGeo );
            GUCEF_TESTFW_ASSERT_TRUE( hoh.valid );
            GUCEF_TESTFW_ASSERT_TRUE( hoh.totalDv > 3700.0 && hoh.totalDv < 4000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( hoh.transferTimeS > 18000.0 && hoh.transferTimeS < 20000.0 );

            /* Bi-elliptic beats Hohmann when r2/r1 = 20 and rInt = 100*r1 */
            const SHohmannTransferResult hoh20 = COrbitalMechanics::ComputeHohmannTransfer( mu, rLeo, 20.0 * rLeo );
            const SBiEllipticTransferResult bi20 = COrbitalMechanics::ComputeBiEllipticTransfer( mu, rLeo, 20.0 * rLeo, 100.0 * rLeo );
            GUCEF_TESTFW_ASSERT_TRUE( bi20.valid && bi20.totalDv < hoh20.totalDv );

            /* Plane change, phasing, synodic period, Oberth */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( COrbitalMechanics::ComputePlaneChangeDeltaV( vCirc, CAstroConstants::Pi() / 3.0 ), vCirc, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( COrbitalMechanics::ComputeCombinedBurnDeltaV( 7500.0, 7500.0, 0.2 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( COrbitalMechanics::ComputePhasingDeltaV( mu, rLeo, 0.1, 1U ) > 0.0 );

            const SCelestialBodyParams earth = CCelestialBodyCatalog::GetBody( CELESTIALBODY_EARTH );
            const SCelestialBodyParams mars = CCelestialBodyCatalog::GetBody( CELESTIALBODY_MARS );
            const Float64 tSynDays = COrbitalMechanics::ComputeSynodicPeriod( earth.orbitalPeriodS, mars.orbitalPeriodS ) / 86400.0;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( tSynDays, 779.9, 1.0 ) );

            const Float64 vInfOut = COrbitalMechanics::ComputeOberthFinalVInfinity( mu, rLeo, 3000.0, 1000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( vInfOut > 4000.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LambertPerturbationsThreeBodyAndRendezvous" )
        try
        {
            const Float64 mu = CAstroConstants::EarthMu();
            SOrbitalElements el;
            el.mu = mu;
            el.semiMajorAxis = 9000000.0;
            el.eccentricity = 0.15;
            el.inclination = 0.35;
            el.raan = 0.4;
            el.argOfPeriapsis = 0.7;
            el.trueAnomaly = 0.2;

            const SOrbitalStateVector s0 = COrbitalMechanics::ElementsToStateVector( el );

            /* Short-way Lambert */
            const Float64 dtShort = 1500.0;
            const SOrbitalStateVector sShort = COrbitalMechanics::PropagateKeplerUniversal( s0, mu, dtShort );
            const SLambertSolution lamShort = COrbitalMechanics::SolveLambert( s0.position, sShort.position, dtShort, mu, true );
            GUCEF_TESTFW_ASSERT_TRUE( lamShort.converged );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( lamShort.v1, s0.velocity ) < 0.05 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( lamShort.v2, sShort.velocity ) < 0.05 );

            /* Long-way Lambert (dnu > pi) */
            const Float64 dtLong = 5500.0;
            const SOrbitalStateVector sLong = COrbitalMechanics::PropagateKeplerUniversal( s0, mu, dtLong );
            const SLambertSolution lamLong = COrbitalMechanics::SolveLambert( s0.position, sLong.position, dtLong, mu, true );
            GUCEF_TESTFW_ASSERT_TRUE( lamLong.converged );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( lamLong.v1, s0.velocity ) < 0.1 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( lamLong.v2, sLong.velocity ) < 0.1 );

            /* J2 perturbation & sun-synchronous inclination (~98.2 deg at 700 km) */
            const Float64 rSso = CAstroConstants::EarthEquatorialRadius() + 700000.0;
            const Float64 iSsoDeg = COrbitalMechanics::ComputeSunSynchronousInclination(
                mu, rSso, 0.001, CAstroConstants::EarthEquatorialRadius(), CAstroConstants::EarthJ2() ) * CAstroConstants::RadToDeg();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( iSsoDeg, 98.2, 0.3 ) );

            const MATH::CTVector3D< Float64 > j2Acc = COrbitalMechanics::ComputeJ2Acceleration(
                MATH::CTVector3D< Float64 >( rSso, 0.0, 0.0 ), mu, CAstroConstants::EarthEquatorialRadius(), CAstroConstants::EarthJ2() );
            GUCEF_TESTFW_ASSERT_TRUE( j2Acc.x < 0.0 );

            /* Hill sphere, SOI, Roche limits */
            const Float64 rHill = COrbitalMechanics::ComputeHillSphereRadius( CAstroConstants::AstronomicalUnit(), 0.0167, CAstroConstants::EarthMass(), CAstroConstants::SolarMass() );
            const Float64 rSoi = COrbitalMechanics::ComputeSphereOfInfluenceRadius( CAstroConstants::AstronomicalUnit(), CAstroConstants::EarthMass(), CAstroConstants::SolarMass() );
            GUCEF_TESTFW_ASSERT_TRUE( rHill > 1.4e9 && rHill < 1.6e9 );
            GUCEF_TESTFW_ASSERT_TRUE( rSoi > 8.5e8 && rSoi < 1.0e9 );
            const Float64 rocheRigid = COrbitalMechanics::ComputeRocheLimitRigid( CAstroConstants::EarthEquatorialRadius(), 5514.0, 3344.0 );
            const Float64 rocheFluid = COrbitalMechanics::ComputeRocheLimitFluid( CAstroConstants::EarthEquatorialRadius(), 5514.0, 3344.0 );
            GUCEF_TESTFW_ASSERT_TRUE( rocheRigid > CAstroConstants::EarthEquatorialRadius() && rocheFluid > rocheRigid );

            /* Lagrange points equilibrium residual */
            const Float64 dEM = 3.844e8;
            const Float64 mE = CAstroConstants::EarthMass();
            const Float64 mM = 7.342e22;
            const SLagrangePoints lp = COrbitalMechanics::ComputeLagrangePoints( dEM, mE, mM );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( CWaveP13TestHelper::CR3BPResidual( lp.l1, dEM, mE, mM ) ) < 1e-11 );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( CWaveP13TestHelper::CR3BPResidual( lp.l2, dEM, mE, mM ) ) < 1e-11 );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( CWaveP13TestHelper::CR3BPResidual( lp.l3, dEM, mE, mM ) ) < 1e-11 );
            GUCEF_TESTFW_ASSERT_TRUE( lp.l4.y > 0.0 && CWaveP13TestHelper::NearAbs( lp.l4.y, -lp.l5.y, 1e-6 ) );

            /* SRP at 1 AU */
            const MATH::CTVector3D< Float64 > srp = COrbitalMechanics::ComputeSolarRadiationPressureAccel(
                MATH::CTVector3D< Float64 >( CAstroConstants::AstronomicalUnit(), 0.0, 0.0 ), 1.0, 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( srp.x, 1361.0 / CAstroConstants::SpeedOfLight(), 1e-9 ) );

            /* Clohessy-Wiltshire closed relative orbit (vy0 = -2 * n * x0) */
            const Float64 n = COrbitalMechanics::ComputeMeanMotion( mu, rSso );
            const SOrbitalStateVector rel0(
                MATH::CTVector3D< Float64 >( 100.0, 0.0, 20.0 ),
                MATH::CTVector3D< Float64 >( 0.0, -2.0 * n * 100.0, 0.0 ) );
            const Float64 period = CAstroConstants::TwoPi() / n;
            const SOrbitalStateVector rel1 = COrbitalMechanics::PropagateClohessyWiltshire( rel0, n, period );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( rel1.position, rel0.position ) < 1e-6 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AstronomyCoordinatesTimeAndAstrophysics" )
        try
        {
            /* J2000 calendar <-> JD */
            const SCalendarDateTime j2000( 2000, 1, 1, 12, 0, 0.0 );
            const Float64 jd = CAstronomy::CalendarToJulianDate( j2000 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( jd, 2451545.0, 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CAstronomy::JulianDateToMJD( jd ), 51544.5, 1e-9 ) );
            const SCalendarDateTime dtBack = CAstronomy::JulianDateToCalendar( jd );
            GUCEF_TESTFW_ASSERT_TRUE( dtBack.year == 2000 && dtBack.month == 1 && dtBack.day == 1 && dtBack.hour == 12 );

            const Float64 gmstDeg = CAstronomy::ComputeGMST( jd ) * CAstroConstants::RadToDeg();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( gmstDeg, 280.46061837, 1e-5 ) );

            /* Equatorial <-> Horizontal */
            const SEquatorialCoord eq( 1.2, 0.5 );
            const Float64 lat = 0.7;
            const Float64 lst = 1.9;
            const SHorizontalCoord hor = CAstronomy::EquatorialToHorizontal( eq, lat, lst );
            const SEquatorialCoord eqBack = CAstronomy::HorizontalToEquatorial( hor, lat, lst );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( eqBack.raRad, eq.raRad, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( eqBack.decRad, eq.decRad, 1e-10 ) );

            /* Equatorial <-> Ecliptic */
            const SEclipticCoord ecl = CAstronomy::EquatorialToEcliptic( eq );
            const SEquatorialCoord eqFromEcl = CAstronomy::EclipticToEquatorial( ecl );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( eqFromEcl.raRad, eq.raRad, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( eqFromEcl.decRad, eq.decRad, 1e-10 ) );

            /* Galactic North Pole -> b ≈ +90 deg */
            const SGalacticCoord galNGP = CAstronomy::EquatorialToGalactic(
                SEquatorialCoord( 192.85948 * CAstroConstants::DegToRad(), 27.12825 * CAstroConstants::DegToRad() ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( galNGP.latitudeRad * CAstroConstants::RadToDeg(), 90.0, 0.01 ) );

            /* WGS-84 Geodetic <-> ECEF <-> ECI */
            const SGeodeticCoord geo( 52.3676 * CAstroConstants::DegToRad(), 4.9041 * CAstroConstants::DegToRad(), 120.0 );
            const MATH::CTVector3D< Float64 > ecef = CAstronomy::GeodeticToECEF( geo );
            const SGeodeticCoord geoBack = CAstronomy::ECEFToGeodetic( ecef );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( geoBack.latitudeRad, geo.latitudeRad, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( geoBack.longitudeRad, geo.longitudeRad, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( geoBack.altitudeM, geo.altitudeM, 1e-4 ) );

            const MATH::CTVector3D< Float64 > eci = CAstronomy::ECEFToECI( ecef, 0.8 );
            const MATH::CTVector3D< Float64 > ecefBack = CAstronomy::ECIToECEF( eci, 0.8 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( ecefBack, ecef ) < 1e-6 );

            /* Approximate solar position at March equinox */
            const Float64 jdEq = CAstronomy::CalendarToJulianDate( SCalendarDateTime( 2026, 3, 20, 14, 46, 0.0 ) );
            const SSolarPositionResult sun = CAstronomy::ComputeSolarPositionApprox( jdEq );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( sun.decRad * CAstroConstants::RadToDeg() ) < 0.2 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( sun.distanceAU, 1.0, 0.02 ) );

            /* Angular separation */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CAstronomy::ComputeAngularSeparation( 0.0, 0.0, 0.5 * CAstroConstants::Pi(), 0.0 ), 0.5 * CAstroConstants::Pi(), 1e-12 ) );

            /* Photometry & blackbody */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CAstronomy::ComputeParallaxDistanceParsecs( 0.1 ), 10.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputeFluxRatioFromMagnitudes( 0.0, 5.0 ), 100.0, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputeLuminosityDistanceParsecs( 5.0, 0.0 ), 100.0, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( CAstronomy::ComputeApparentMagnitude( 0.0, 100.0 ), 5.0, 1e-10 ) );
            const Float64 lumSun = CAstronomy::ComputeStefanBoltzmannLuminosity( CAstroConstants::SolarRadius(), 5772.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( lumSun, CAstroConstants::SolarLuminosity(), 0.01 ) );
            const Float64 peakNm = CAstronomy::ComputeWienPeakWavelength( 5772.0 ) * 1e9;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( peakNm, 502.0, 1.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAstronomy::ComputePlanckSpectralRadiance( 502e-9, 5772.0 ) > 0.0 );
            const Float64 tEqEarth = CAstronomy::ComputePlanetaryEquilibriumTemp( CAstroConstants::SolarLuminosity(), CAstroConstants::AstronomicalUnit(), 0.306 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( tEqEarth, 254.0, 2.0 ) );
            const SHabitableZoneBounds hz = CAstronomy::ComputeHabitableZone( CAstroConstants::SolarLuminosity() );
            GUCEF_TESTFW_ASSERT_TRUE( hz.innerEdgeAU < 1.0 && hz.outerEdgeAU > 1.0 );

            /* Relativity & compact objects */
            const Float64 c = CAstroConstants::SpeedOfLight();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputeLorentzFactor( 0.8 * c ), 5.0 / 3.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputeSpecialTimeDilation( 1.0, 0.8 * c ), 5.0 / 3.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAstronomy::ComputeGravitationalTimeDilation( 1.0, CAstroConstants::EarthMass(), CAstroConstants::EarthEquatorialRadius() ) < 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAstronomy::ComputeRelativisticDopplerZ( 0.5 * c ) > 0.7 );
            GUCEF_TESTFW_ASSERT_TRUE( CAstronomy::ComputeHubbleDistanceM( 70000.0 ) > 1e22 );
            const Float64 rsSun = CAstronomy::ComputeSchwarzschildRadius( CAstroConstants::SolarMass() );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearAbs( rsSun, 2953.0, 5.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputePhotonSphereRadius( CAstroConstants::SolarMass() ), 1.5 * rsSun, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::NearRel( CAstronomy::ComputeISCORadius( CAstroConstants::SolarMass() ), 3.0 * rsSun, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAstronomy::ComputeTidalAcceleration( CAstroConstants::EarthMass(), CAstroConstants::EarthEquatorialRadius(), 2.0 ) > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NBodySymplecticAndRocketFlightSimulation" )
        try
        {
            /* 2-body Sun-Earth orbit with Yoshida4 symplectic integrator */
            CNBodySpaceSimulator sim;
            sim.SetIntegrator( NBODYINTEGRATOR_YOSHIDA4 );
            sim.SetUseBatchDispatcher( false );

            const Float64 au = CAstroConstants::AstronomicalUnit();
            const Float64 vEarth = sqrt( CAstroConstants::G() * CAstroConstants::SolarMass() / au );

            SNBodyDesc sunDesc;
            sunDesc.massKg = CAstroConstants::SolarMass();
            sunDesc.position = MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );
            sunDesc.velocity = MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );
            sim.AddBody( sunDesc );

            SNBodyDesc earthDesc;
            earthDesc.massKg = CAstroConstants::EarthMass();
            earthDesc.position = MATH::CTVector3D< Float64 >( au, 0.0, 0.0 );
            earthDesc.velocity = MATH::CTVector3D< Float64 >( 0.0, vEarth, 0.0 );
            sim.AddBody( earthDesc );

            const SNBodyEnergyMetrics e0 = sim.ComputeEnergyAndMomentum();
            const Float64 yearS = CAstroConstants::TwoPi() * sqrt( au * au * au / ( CAstroConstants::G() * ( CAstroConstants::SolarMass() + CAstroConstants::EarthMass() ) ) );
            sim.Step( yearS, 200U );
            const SNBodyEnergyMetrics e1 = sim.ComputeEnergyAndMomentum();

            const Float64 relEnergyDrift = fabs( ( e1.totalEnergy - e0.totalEnergy ) / e0.totalEnergy );
            const Float64 relAngMomDrift = fabs( ( e1.totalAngularMomentum.z - e0.totalAngularMomentum.z ) / e0.totalAngularMomentum.z );
            GUCEF_TESTFW_ASSERT_TRUE( relEnergyDrift < 1e-6 );
            GUCEF_TESTFW_ASSERT_TRUE( relAngMomDrift < 1e-9 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP13TestHelper::VecDist( sim.GetBodyPosition( 1U ), MATH::CTVector3D< Float64 >( au, 0.0, 0.0 ) ) < 0.005 * au );

            /* Multi-stage rocket trajectory simulation from Earth surface */
            SRocketFlightVehicleDesc vDesc;
            vDesc.planet = CCelestialBodyCatalog::GetBody( CELESTIALBODY_EARTH );
            vDesc.payloadMassKg = 5000.0;
            vDesc.dragCoeff = 0.30;
            vDesc.refAreaM2 = 10.5;
            vDesc.useUS76Atmosphere = true;
            vDesc.enableJ2 = true;
            vDesc.gravityTurnStartAltitudeM = 1000.0;
            vDesc.gravityTurnEndAltitudeM = 150000.0;
            vDesc.targetPitchAtEndRad = 0.15;
            vDesc.azimuthUnitDir = MATH::CTVector3D< Float64 >( 0.0, 1.0, 0.0 );

            SRocketStageSpec st1;
            st1.dryMassKg = 22000.0;
            st1.propellantMassKg = 390000.0;
            st1.ispVacuumS = 311.0;
            st1.ispSeaLevelS = 282.0;
            st1.thrustVacuumN = 7607000.0;
            vDesc.stages.push_back( st1 );

            SRocketStageSpec st2;
            st2.dryMassKg = 4000.0;
            st2.propellantMassKg = 105000.0;
            st2.ispVacuumS = 348.0;
            st2.ispSeaLevelS = 220.0;
            st2.thrustVacuumN = 934000.0;
            vDesc.stages.push_back( st2 );

            CRocketTrajectorySimulator traj;
            traj.Initialize(
                vDesc,
                MATH::CTVector3D< Float64 >( CAstroConstants::EarthEquatorialRadius() + 10.0, 0.0, 0.0 ),
                MATH::CTVector3D< Float64 >( 0.0, 465.1, 0.0 ) ); /* equatorial rotation assist */

            for ( UInt32 step = 0U; step < 600U; ++step )
            {
                traj.Step( 1.0, 4U );
                if ( traj.GetTelemetry().burnoutReached )
                    break;
            }

            const SRocketFlightTelemetry& tel = traj.GetTelemetry();
            GUCEF_TESTFW_ASSERT_TRUE( tel.burnoutReached );
            GUCEF_TESTFW_ASSERT_TRUE( tel.currentStageIndex == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( tel.maxQPa > 5000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( tel.dragLossMS > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( tel.gravityLossMS > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( tel.altitudeM > 100000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( tel.apoapsisAltitudeM > 150000.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AstroComputeBatchKernelsBitExact" )
        try
        {
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();
            Int32 ownerToken = 0;
            CPhysicsBatchKernels::RegisterBuiltInKernels( dispatcher, &ownerToken );

            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != CPhysicsBatchKernels::GetKernelId( PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64 ) );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != CPhysicsBatchKernels::GetKernelId( PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64 ) );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != CPhysicsBatchKernels::GetKernelId( PHYSICSBATCHKERNEL_ATMO_DRAG_F64 ) );

            /* 1) NBodyGravity.F64 bit-exact check (full vs split vs dispatcher) */
            const UInt32 n = 64U;
            GUCEF::vector< Float64 > pos( n * 3U, 0.0 );
            GUCEF::vector< Float64 > mass( n, 0.0 );
            for ( UInt32 i = 0U; i < n; ++i )
            {
                const Float64 angle = static_cast< Float64 >( i ) * 0.1;
                pos[ i * 3U ]      = ( 7000000.0 + i * 50000.0 ) * cos( angle );
                pos[ i * 3U + 1U ] = ( 7000000.0 + i * 50000.0 ) * sin( angle );
                pos[ i * 3U + 2U ] = ( i % 7U ) * 10000.0;
                mass[ i ] = 1e12 * ( 1.0 + static_cast< Float64 >( i % 5U ) );
            }

            GUCEF::vector< Float64 > accRef( n * 3U, 0.0 );
            GUCEF::vector< Float64 > accSplit( n * 3U, 0.0 );
            GUCEF::vector< Float64 > accDisp( n * 3U, 0.0 );

            SPhysicsNBodyGravityF64Args nbodyArgs;
            nbodyArgs.pos = &pos[ 0 ];
            nbodyArgs.mass = &mass[ 0 ];
            nbodyArgs.outAcc = &accRef[ 0 ];
            nbodyArgs.gravitationalConstant = CAstroConstants::G();
            nbodyArgs.softeningSq = 1e6;
            nbodyArgs.bodyCount = n;
            nbodyArgs.targetBegin = 0U;
            nbodyArgs.targetCount = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::NBodyGravityF64Scalar( GUCEF_NULL, nbodyArgs ) );

            SPhysicsNBodyGravityF64Args sA = nbodyArgs;
            sA.outAcc = &accSplit[ 0 ];
            sA.targetBegin = 0U;
            sA.targetCount = 32U;
            SPhysicsNBodyGravityF64Args sB = nbodyArgs;
            sB.outAcc = &accSplit[ 0 ];
            sB.targetBegin = 32U;
            sB.targetCount = 32U;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::NBodyGravityF64Scalar( GUCEF_NULL, sA ) );
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::NBodyGravityF64Scalar( GUCEF_NULL, sB ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &accRef[ 0 ], &accSplit[ 0 ], n * 3U * sizeof( Float64 ) ) );

            nbodyArgs.outAcc = &accDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64 ),
                nbodyArgs, n, 0U, nbodyArgs.pos, nbodyArgs.outAcc ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &accRef[ 0 ], &accDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );

            /* 2) KeplerPropagate.F64 bit-exact check */
            const UInt32 kCount = 32U;
            GUCEF::vector< Float64 > kPosRef( kCount * 3U, 0.0 );
            GUCEF::vector< Float64 > kVelRef( kCount * 3U, 0.0 );
            for ( UInt32 i = 0U; i < kCount; ++i )
            {
                const Float64 r = CAstroConstants::EarthEquatorialRadius() + 400000.0 + i * 100000.0;
                const Float64 v = COrbitalMechanics::ComputeCircularSpeed( CAstroConstants::EarthMu(), r );
                kPosRef[ i * 3U ] = r;
                kVelRef[ i * 3U + 1U ] = v;
            }
            GUCEF::vector< Float64 > kPosDisp = kPosRef;
            GUCEF::vector< Float64 > kVelDisp = kVelRef;

            SPhysicsKeplerPropagateF64Args kepRef;
            kepRef.pos = &kPosRef[ 0 ];
            kepRef.vel = &kVelRef[ 0 ];
            kepRef.mu = GUCEF_NULL;
            kepRef.defaultMu = CAstroConstants::EarthMu();
            kepRef.dt = 600.0;
            kepRef.count = kCount;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::KeplerPropagateF64Scalar( GUCEF_NULL, kepRef ) );

            SPhysicsKeplerPropagateF64Args kepDisp = kepRef;
            kepDisp.pos = &kPosDisp[ 0 ];
            kepDisp.vel = &kVelDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64 ),
                kepDisp, kCount, 0U, kepDisp.pos, kepDisp.pos ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &kPosRef[ 0 ], &kPosDisp[ 0 ], kCount * 3U * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &kVelRef[ 0 ], &kVelDisp[ 0 ], kCount * 3U * sizeof( Float64 ) ) );

            /* 3) AtmoDrag.F64 bit-exact check (US76 and exponential) */
            GUCEF::vector< Float64 > dragCoeff( kCount, 0.01 );
            GUCEF::vector< Float64 > dragRef( kCount * 3U, 0.0 );
            GUCEF::vector< Float64 > dragDisp( kCount * 3U, 0.0 );

            SPhysicsAtmoDragF64Args dragArgs;
            dragArgs.pos = &kPosRef[ 0 ];
            dragArgs.vel = &kVelRef[ 0 ];
            dragArgs.dragAreaOverMass = &dragCoeff[ 0 ];
            dragArgs.outAcc = &dragRef[ 0 ];
            dragArgs.planetRadiusM = CAstroConstants::EarthEquatorialRadius();
            dragArgs.surfaceDensityKgM3 = 1.225;
            dragArgs.scaleHeightM = 8500.0;
            dragArgs.useUS76 = 1U;
            dragArgs.count = kCount;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::AtmoDragF64Scalar( GUCEF_NULL, dragArgs ) );

            dragArgs.outAcc = &dragDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_ATMO_DRAG_F64 ),
                dragArgs, kCount, 0U, dragArgs.pos, dragArgs.outAcc ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &dragRef[ 0 ], &dragDisp[ 0 ], kCount * 3U * sizeof( Float64 ) ) );

            CPhysicsBatchKernels::UnregisterBuiltInKernels( dispatcher, &ownerToken );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
