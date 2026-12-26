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

#include "TestAdvancedPhysicsDomains.h"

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

class CWaveP15TestHelper
{
    public:

    static bool NearAbs( Float64 a, Float64 b, Float64 tol )
    {
        return fabs( a - b ) <= tol;
    }

    static bool NearFrac( Float64 a, Float64 b, Float64 fracTol )
    {
        const Float64 scale = ( fabs( b ) > 0.0 ) ? fabs( b ) : 1.0;
        return fabs( a - b ) <= fracTol * scale;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAdvancedPhysicsDomainsTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - AdvancedPhysicsDomains" );

    GUCEF_TESTFW_TESTCASE( "AerodynamicsSupersonicShocksAndBallistics" )
        try
        {
            /* Wing theory & Breguet range */
            const Float64 lift = CAerodynamicsAndFlight::ComputeLiftForceN( 1.225, 100.0, 20.0, 0.5 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( lift, 61250.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAerodynamicsAndFlight::ComputeInducedDragCoeff( 0.5, 8.0, 0.85 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAerodynamicsAndFlight::ComputeMaxLiftToDrag( 0.02, 10.0, 0.85 ) > 15.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAerodynamicsAndFlight::ComputeBreguetJetRangeM( 250.0, 1.5e-4, 15.0, 100000.0, 60000.0 ) > 1.0e7 );

            /* Mach cone: M = 2 -> mu = 30 deg */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAerodynamicsAndFlight::ComputeMachConeAngleRad( 2.0 ) * CAstroConstants::RadToDeg(), 30.0, 1e-9 ) );

            /* Normal shock at M = 2, gamma = 1.4: M2 = 0.57735, P2/P1 = 4.5, rho2/rho1 = 2.6667 */
            const SNormalShockResult ns = CAerodynamicsAndFlight::ComputeNormalShock( 2.0, 1.4 );
            GUCEF_TESTFW_ASSERT_TRUE( ns.valid );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( ns.m2, 0.57735027, 1e-5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( ns.pressureRatio, 4.5, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( ns.densityRatio, 8.0 / 3.0, 1e-5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( ns.stagnationPressureRatio < 1.0 && ns.stagnationPressureRatio > 0.7 );

            /* Weak oblique shock round-trip: M = 2.5, theta = 15 deg */
            const Float64 theta = 15.0 * CAstroConstants::DegToRad();
            const SObliqueShockResult ob = CAerodynamicsAndFlight::SolveWeakObliqueShock( 2.5, theta, 1.4 );
            GUCEF_TESTFW_ASSERT_TRUE( ob.valid );
            const Float64 thetaBack = CAerodynamicsAndFlight::ComputeObliqueShockDeflectionRad( 2.5, ob.shockAngleBetaRad, 1.4 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( thetaBack, theta, 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( ob.m2 > 1.0 && ob.pressureRatio > 1.0 );

            /* Prandtl-Meyer round-trip */
            const Float64 nu = CAerodynamicsAndFlight::ComputePrandtlMeyerAngleRad( 3.0, 1.4 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( nu * CAstroConstants::RadToDeg(), 49.7573, 0.01 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAerodynamicsAndFlight::InvertPrandtlMeyerMach( nu, 1.4 ), 3.0, 1e-9 ) );

            /* Rotorcraft hover */
            GUCEF_TESTFW_ASSERT_TRUE( CAerodynamicsAndFlight::ComputeIdealHoverPowerW( 10000.0, 1.225, 25.0 ) > 1e5 );

            /* External ballistics with Magnus spin curves sideways in Z */
            SBallisticState3D bState;
            bState.velocity = MATH::CTVector3D< Float64 >( 30.0, 10.0, 0.0 );
            bState.angularVelocity = MATH::CTVector3D< Float64 >( 0.0, 50.0, 0.0 );
            SBallisticParams bParams;
            bParams.massKg = 0.43;
            bParams.dragCoeff = 0.25;
            bParams.magnusLiftCoeff = 0.2;
            bParams.refAreaM2 = 0.038;
            bParams.radiusM = 0.11;
            CAerodynamicsAndFlight::StepBallisticTrajectoryRK4( bState, bParams, 1.0, 50U );
            GUCEF_TESTFW_ASSERT_TRUE( bState.position.x > 0.0 && fabs( bState.position.z ) > 0.01 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AcousticsOpticsAndWaveHeatPDEs" )
        try
        {
            /* Acoustics */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeSoundPressureLevelDB( 2.0e-5 ), 0.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeSoundPressureLevelDB( 2.0 ), 100.0, 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeAcousticReflectionCoeff( 100.0, 300.0 ) + CAcousticsAndWaves::ComputeAcousticTransmissionCoeff( 100.0, 300.0 ), 1.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::ComputeSabineRT60( 1000.0, 100.0 ) > 1.5 );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::ComputeEyringRT60( 1000.0, 500.0, 0.2 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::ComputeAcousticDopplerFreqHz( 440.0, 343.0, 0.0, 34.3 ) > 480.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::ComputeHelmholtzResonanceHz( 343.0, 0.001, 0.001, 0.05 ) > 100.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::ComputeStringHarmonicFreqHz( 2U, 1.0, 100.0, 0.01 ) == 100.0 );

            /* Optics */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeThinLensImageDistanceM( 0.1, 0.2 ), 0.2, 1e-12 ) );
            const SFresnelReflectance fr = CAcousticsAndWaves::ComputeFresnelReflectance( 1.0, 1.5, 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( !fr.totalInternalReflection && CWaveP15TestHelper::NearAbs( fr.rUnpolarized, 0.04, 1e-12 ) );
            const SFresnelReflectance frTir = CAcousticsAndWaves::ComputeFresnelReflectance( 1.5, 1.0, 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( frTir.totalInternalReflection && frTir.rs == 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeSingleSlitDiffractionIntensity( 1.0, 1e-5, 500e-9, 0.0 ), 1.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CAcousticsAndWaves::ComputeFabryPerotTransmission( 0.9, 0.0 ), 1.0, 1e-12 ) );
            const Float64 zR = CAcousticsAndWaves::ComputeGaussianBeamRayleighRangeM( 1e-3, 632.8e-9 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CAcousticsAndWaves::ComputeGaussianBeamRadiusM( 1e-3, zR, zR ), sqrt( 2.0 ) * 1e-3, 1e-12 ) );

            /* 1D Wave equation rejects unstable CFL > 1, runs stably for CFL = 0.5 */
            GUCEF::vector< Float64 > uPrev( 65U, 0.0 ), uCurr( 65U, 0.0 ), uNext( 65U, 0.0 );
            for ( size_t i = 1U; i < 64U; ++i )
                uCurr[ i ] = uPrev[ i ] = sin( CAstroConstants::Pi() * static_cast< Float64 >( i ) / 64.0 );
            GUCEF_TESTFW_ASSERT_TRUE( !CAcousticsAndWaves::StepWaveEquation1D( uPrev, uCurr, uNext, 2.0, 1.0, 1.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::StepWaveEquation1D( uPrev, uCurr, uNext, 1.0, 1.0, 0.5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( uNext[ 32 ] ) <= 1.0 + 1e-12 );

            /* 1D Crank-Nicolson heat equation diffuses peak monotonically toward 0 */
            GUCEF::vector< Float64 > temp( 65U, 0.0 );
            temp[ 32 ] = 100.0;
            for ( UInt32 s = 0U; s < 20U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( CAcousticsAndWaves::StepHeatEquation1DCrankNicolson( temp, 1.0, 1.0, 2.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( temp[ 32 ] < 100.0 && temp[ 32 ] > temp[ 20 ] && temp[ 20 ] > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CosmologyFLRWAndAstrophysicalLimits" )
        try
        {
            const SCosmologyParams planck = SCosmologyParams::GetPlanck2018();
            const Float64 ageGyr = CCosmology::ComputeUniverseAgeAtRedshiftS( 0.0, planck ) / ( 1.0e9 * CAstroConstants::JulianYearSeconds() );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( ageGyr, 13.8, 0.15 ) );

            /* Etherington distance duality: D_L = (1+z)^2 * D_A */
            const Float64 z = 1.5;
            const Float64 dL = CCosmology::ComputeLuminosityDistanceM( z, planck );
            const Float64 dA = CCosmology::ComputeAngularDiameterDistanceM( z, planck );
            GUCEF_TESTFW_ASSERT_TRUE( dL > 0.0 && CWaveP15TestHelper::NearFrac( dL, ( 1.0 + z ) * ( 1.0 + z ) * dA, 1e-9 ) );

            /* Lookback time at z=10 is close to age of universe */
            const Float64 tLbGyr = CCosmology::ComputeLookbackTimeS( 10.0, planck ) / ( 1.0e9 * CAstroConstants::JulianYearSeconds() );
            GUCEF_TESTFW_ASSERT_TRUE( tLbGyr > 13.0 && tLbGyr < ageGyr );

            /* CMB temperature scales linearly with (1+z); present universe accelerates (q0 < 0) */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CCosmology::ComputeCMBTemperatureAtRedshiftK( 1100.0, planck ), 3000.7755, 0.1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CCosmology::ComputeDecelerationParameter( 0.0, planck ) < -0.4 );
            GUCEF_TESTFW_ASSERT_TRUE( CCosmology::ComputeCriticalDensityKgM3( 0.0, planck ) > 8.0e-27 && CCosmology::ComputeCriticalDensityKgM3( 0.0, planck ) < 1.0e-26 );

            /* Jeans mass & Chandrasekhar limit (~1.44 M_sun) */
            GUCEF_TESTFW_ASSERT_TRUE( CCosmology::ComputeJeansMassKg( 10.0, 1.0e-18, 2.3 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CCosmology::ComputeChandrasekharMassKg(), 1.44 * CAstroConstants::SolarMass(), 1e-12 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StructuralMechanicsBeamsPressureVesselsAndPotentials" )
        try
        {
            /* Elasticity */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CStructuralAndMaterials::ComputeShearModulusFromEY( 200e9, 0.25 ), 80e9, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CStructuralAndMaterials::ComputeBulkModulusFromEY( 200e9, 0.25 ), 400e9 / 3.0, 1e-12 ) );

            /* Pure shear stress: sxy = 100 MPa -> principals (100, 0, -100), Tresca = 200, von Mises = 100*sqrt(3) */
            SSymmetricStressTensor3D st;
            st.sxy = 100.0e6;
            Float64 s1 = 0.0, s2 = 0.0, s3 = 0.0;
            CStructuralAndMaterials::ComputePrincipalStresses( st, s1, s2, s3 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( s1, 100.0e6, 1.0 ) && CWaveP15TestHelper::NearAbs( s2, 0.0, 1.0 ) && CWaveP15TestHelper::NearAbs( s3, -100.0e6, 1.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( CStructuralAndMaterials::ComputeTrescaStress( st ), 200.0e6, 1.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CStructuralAndMaterials::ComputeVonMisesStress( st ), 100.0e6 * sqrt( 3.0 ), 1e-9 ) );

            /* Beam deflection, Euler buckling, pressure vessels */
            const Float64 iRect = CStructuralAndMaterials::ComputeRectSecondMomentOfArea( 0.1, 0.2 );
            GUCEF_TESTFW_ASSERT_TRUE( CStructuralAndMaterials::ComputeCantileverTipDeflection( 1000.0, 2.0, 200e9, iRect ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CStructuralAndMaterials::ComputeEulerBucklingLoadN( 200e9, iRect, 4.0 ) > 1e6 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( CStructuralAndMaterials::ComputeThinCylinderHoopStress( 1e6, 1.0, 0.01 ), 2.0 * CStructuralAndMaterials::ComputeThinCylinderAxialStress( 1e6, 1.0, 0.01 ), 1e-12 ) );

            /* Fracture & thermal */
            GUCEF_TESTFW_ASSERT_TRUE( CStructuralAndMaterials::ComputeGriffithCriticalStress( 70e9, 1.0, 1e-3 ) > 1e6 );
            GUCEF_TESTFW_ASSERT_TRUE( CStructuralAndMaterials::ComputeConstrainedThermalStress( 200e9, 12e-6, 100.0 ) < 0.0 );

            /* Lennard-Jones equilibrium at r = 2^(1/6) * sigma: E = -epsilon, F = 0 */
            const Float64 rMin = pow( 2.0, 1.0 / 6.0 ) * 3.4e-10;
            const SPotentialEval lj = CStructuralAndMaterials::EvaluateLennardJones126( rMin, 1.65e-21, 3.4e-10 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( lj.energyJ, -1.65e-21, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( lj.forceMagN ) < 1e-22 );

            /* Morse equilibrium at r = rE: E = -dE, F = 0 */
            const SPotentialEval morse = CStructuralAndMaterials::EvaluateMorsePotential( 1.0e-10, 5.0e-19, 2.0e10, 1.0e-10 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearFrac( morse.energyJ, -5.0e-19, 1e-12 ) && fabs( morse.forceMagN ) < 1e-22 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MultiQubitQuantumCircuitEntanglementAndQFT" )
        try
        {
            /* Bell state (|00> + |11>) / sqrt(2): purity = 0.5, entropy = 1 bit */
            CQuantumCircuit bell( 2U );
            bell.ApplyH( 0U );
            bell.ApplyCNOT( 0U, 1U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.ComputeNormSquared(), 1.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.GetBasisProbability( 0U ), 0.5, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.GetBasisProbability( 3U ), 0.5, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.ComputeReducedDensityPurity( 0U ), 0.5, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.ComputeEntanglementEntropyBits( 0U ), 1.0, 1e-12 ) );

            /* Projective measurement collapses Bell state consistently */
            const UInt32 m0 = bell.MeasureQubit( 0U, 0.9 ); /* outcome 1 */
            const UInt32 m1 = bell.MeasureQubit( 1U, 0.1 ); /* must also be 1 */
            GUCEF_TESTFW_ASSERT_TRUE( m0 == 1U && m1 == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( bell.ComputeNormSquared(), 1.0, 1e-12 ) );

            /* Toffoli gate flips target only when both controls are 1 */
            CQuantumCircuit tof( 3U );
            tof.SetBasisState( 3U ); /* q0=1, q1=1, q2=0 */
            tof.ApplyToffoli( 0U, 1U, 2U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( tof.GetBasisProbability( 7U ), 1.0, 1e-12 ) );

            /* 3-qubit QFT followed by Inverse QFT recovers basis state |5> exactly */
            CQuantumCircuit qft( 3U );
            qft.SetBasisState( 5U );
            qft.ApplyQFT();
            /* QFT of computational basis state has uniform probability 1/8 on all 8 states */
            for ( UInt32 i = 0U; i < 8U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( qft.GetBasisProbability( i ), 0.125, 1e-12 ) );
            qft.ApplyInverseQFT();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP15TestHelper::NearAbs( qft.GetBasisProbability( 5U ), 1.0, 1e-12 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WaveP15ComputeBatchKernelsBitExact" )
        try
        {
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();
            Int32 ownerToken = 0;
            CPhysicsBatchKernels::RegisterBuiltInKernels( dispatcher, &ownerToken );

            const UInt32 n = 32U;
            GUCEF::vector< Float64 > pos( n * 3U, 0.0 ), mass( n, 1.0e-25 ), charge( n, 1.0e-19 );
            for ( UInt32 i = 0U; i < n; ++i )
                pos[ i * 3U ] = static_cast< Float64 >( i ) * 4.0e-10;

            /* 1) LennardJonesNBody.F64 */
            GUCEF::vector< Float64 > ljRef( n * 3U, 0.0 ), ljDisp( n * 3U, 0.0 );
            SPhysicsLennardJonesNBodyF64Args ljArgs;
            ljArgs.pos = &pos[ 0 ];
            ljArgs.massKg = &mass[ 0 ];
            ljArgs.outAcc = &ljRef[ 0 ];
            ljArgs.epsilon = 1.65e-21;
            ljArgs.sigma = 3.4e-10;
            ljArgs.cutoffRadius = 1.2e-9;
            ljArgs.bodyCount = n;
            ljArgs.targetBegin = 0U;
            ljArgs.targetCount = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::LennardJonesNBodyF64Scalar( GUCEF_NULL, ljArgs ) );
            ljArgs.outAcc = &ljDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64 ),
                ljArgs, n, 0U, ljArgs.pos, ljArgs.outAcc ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &ljRef[ 0 ], &ljDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );

            /* 2) YukawaScreenedNBody.F64 */
            GUCEF::vector< Float64 > ykRef( n * 3U, 0.0 ), ykDisp( n * 3U, 0.0 );
            SPhysicsYukawaScreenedNBodyF64Args ykArgs;
            ykArgs.pos = &pos[ 0 ];
            ykArgs.charge = &charge[ 0 ];
            ykArgs.massKg = &mass[ 0 ];
            ykArgs.outAcc = &ykRef[ 0 ];
            ykArgs.couplingG = CQuantumConstants::CoulombConstantK();
            ykArgs.screeningKappa = 1.0e9;
            ykArgs.softeningSq = 1.0e-22;
            ykArgs.bodyCount = n;
            ykArgs.targetBegin = 0U;
            ykArgs.targetCount = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::YukawaScreenedNBodyF64Scalar( GUCEF_NULL, ykArgs ) );
            ykArgs.outAcc = &ykDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64 ),
                ykArgs, n, 0U, ykArgs.pos, ykArgs.outAcc ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &ykRef[ 0 ], &ykDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );

            /* 3) AerodynamicLiftDrag.F64 */
            GUCEF::vector< Float64 > rho( n, 1.225 ), spd( n, 100.0 ), area( n, 20.0 ), cl( n, 0.5 ), cd( n, 0.05 );
            GUCEF::vector< Float64 > lRef( n, 0.0 ), dRef( n, 0.0 ), lDisp( n, 0.0 ), dDisp( n, 0.0 );
            SPhysicsAerodynamicLiftDragF64Args adArgs;
            adArgs.densityKgM3 = &rho[ 0 ]; adArgs.speedMS = &spd[ 0 ]; adArgs.refAreaM2 = &area[ 0 ];
            adArgs.cl = &cl[ 0 ]; adArgs.cd = &cd[ 0 ];
            adArgs.outLiftN = &lRef[ 0 ]; adArgs.outDragN = &dRef[ 0 ];
            adArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::AerodynamicLiftDragF64Scalar( GUCEF_NULL, adArgs ) );
            adArgs.outLiftN = &lDisp[ 0 ]; adArgs.outDragN = &dDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64 ),
                adArgs, n, 0U, adArgs.densityKgM3, adArgs.outLiftN ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &lRef[ 0 ], &lDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &dRef[ 0 ], &dDisp[ 0 ], n * sizeof( Float64 ) ) );

            /* 4) Wave1DStep.F64 */
            const UInt32 gN = n + 2U;
            GUCEF::vector< Float64 > uPrev( gN, 0.0 ), uCurr( gN, 0.0 ), uRef( gN, 0.0 ), uDisp( gN, 0.0 );
            for ( UInt32 i = 1U; i < gN - 1U; ++i )
                uPrev[ i ] = uCurr[ i ] = sin( CAstroConstants::Pi() * static_cast< Float64 >( i ) / static_cast< Float64 >( gN - 1U ) );
            SPhysicsWave1DStepF64Args wArgs;
            wArgs.uPrev = &uPrev[ 0 ]; wArgs.uCurr = &uCurr[ 0 ]; wArgs.uNext = &uRef[ 0 ];
            wArgs.cflSq = 0.25; wArgs.gridBegin = 1U; wArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::Wave1DStepF64Scalar( GUCEF_NULL, wArgs ) );
            wArgs.uNext = &uDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_WAVE1D_STEP_F64 ),
                wArgs, n, 0U, wArgs.uCurr, wArgs.uNext ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &uRef[ 0 ], &uDisp[ 0 ], gN * sizeof( Float64 ) ) );

            CPhysicsBatchKernels::UnregisterBuiltInKernels( dispatcher, &ownerToken );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
