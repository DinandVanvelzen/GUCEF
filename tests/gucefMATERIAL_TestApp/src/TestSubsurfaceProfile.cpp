/*
 *  gucefMATERIAL_TestApp: Tests of the subsurface profile and its place in the material graph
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestSubsurfaceProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool Near( double a, double b, double tolerance ) { return fabs( a - b ) <= tolerance; }

CSubsurfaceProfile
MakeSkin( void )
{GUCEF_TRACE;

    CSubsurfaceProfile profile;
    profile.name = "skin";
    profile.source = "unreal";
    profile.surfaceAlbedo[ 0 ] = 0.9f; profile.surfaceAlbedo[ 1 ] = 0.6f; profile.surfaceAlbedo[ 2 ] = 0.4f;
    profile.meanFreePath[ 0 ] = 0.0036f; profile.meanFreePath[ 1 ] = 0.0014f; profile.meanFreePath[ 2 ] = 0.0009f;
    profile.tint[ 0 ] = 1.0f; profile.tint[ 1 ] = 0.9f; profile.tint[ 2 ] = 0.8f;
    profile.transmissionTint[ 0 ] = 0.9f; profile.transmissionTint[ 1 ] = 0.3f; profile.transmissionTint[ 2 ] = 0.2f;
    profile.thicknessRemap[ 0 ] = 0.001f; profile.thicknessRemap[ 1 ] = 0.01f;
    profile.ior = 1.38f; profile.roughness0 = 0.6f; profile.roughness1 = 1.4f; profile.lobeMix = 0.7f;
    profile.extinctionScale = 2.0f; profile.normalScale = 0.8f;
    profile.transmissionMode = "thin";
    return profile;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSubsurfaceProfileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SubsurfaceProfile" );

    GUCEF_TESTFW_TESTCASE( "SubsurfaceProfile: Serialize and Deserialize keep every value, a default profile is valid, an invalid one names the problem" )
    try
    {
        CORE::CString problem;
        const CSubsurfaceProfile skin = MakeSkin();
        ASSERT_TRUE( skin.IsValid( problem ) );
        CORE::CDataNode node;
        ASSERT_TRUE( skin.Serialize( node ) );
        ASSERT_TRUE( "gupsss" == node.GetAttributeValueOrChildValueByName( "format" ).AsString( "" ) );
        CSubsurfaceProfile back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( back.HasSameValues( skin ) && "skin" == back.name && "unreal" == back.source );
        ASSERT_TRUE( 0.8f == back.normalScale && "thin" == back.transmissionMode && 2.0f == back.extinctionScale );

        CSubsurfaceProfile bad = skin;
        bad.model = "gaussian";
        ASSERT_FALSE( bad.IsValid( problem ) && problem.HasSubstr( "gaussian" ) >= 0 );
        bad = skin; bad.meanFreePath[ 1 ] = -1.0f;
        ASSERT_FALSE( bad.IsValid( problem ) );
        bad = skin; bad.ior = 1.0f;
        ASSERT_FALSE( bad.IsValid( problem ) );
        bad = skin; bad.extinctionScale = 0.0f;
        ASSERT_FALSE( bad.IsValid( problem ) );
        bad = skin; bad.thicknessRemap[ 0 ] = 0.02f;
        ASSERT_FALSE( bad.IsValid( problem ) );

        // the controls the runtime does not have are named
        CSubsurfaceProfile controls = skin;
        ASSERT_TRUE( controls.GetUnsupportedControls().IsNULLOrEmpty() );
        controls.scatteringDistribution = 0.3f;
        controls.boundaryColorBleed[ 2 ] = 0.5f;
        const CORE::CString named = controls.GetUnsupportedControls();
        ASSERT_TRUE( named.HasSubstr( "scatteringDistribution" ) >= 0 && named.HasSubstr( "boundaryColorBleed" ) >= 0 );
        // each control comes with the definition that is missing
        const CORE::CString reasons = controls.GetUnsupportedControlReasons();
        ASSERT_TRUE( reasons.HasSubstr( "scatteringDistribution (missing: " ) >= 0 && reasons.HasSubstr( "; boundaryColorBleed (missing: " ) >= 0 );
        ASSERT_TRUE( reasons.HasSubstr( "Christensen" ) >= 0 && reasons.HasSubstr( "Jimenez" ) >= 0 );
        ASSERT_TRUE( skin.GetUnsupportedControlReasons().IsNULLOrEmpty() );
        CSubsurfaceProfile onlyBleed = skin;
        onlyBleed.boundaryColorBleed[ 0 ] = 0.2f;
        const CORE::CString bleedReason = onlyBleed.GetUnsupportedControlReasons();
        ASSERT_TRUE( bleedReason.HasSubstr( "boundaryColorBleed (missing: " ) == 0 && bleedReason.HasSubstr( "scatteringDistribution" ) < 0 );
        ASSERT_TRUE( Near( skin.GetSpecularF0(), 0.0254, 1e-4 ) );     // ( 0.38 / 2.38 )^2
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubsurfaceProfile: the Burley profile integrates to 1, has the radial variance 14 d^2, the CDF, its inverse and the transmission agree" )
    try
    {
        const double d = 0.003;
        // the integral of 2 pi r R( r ) dr by the midpoint rule on r = d u^2 (the profile has a 1 / r singularity that 2 pi r removes)
        double integral = 0.0, second = 0.0;
        const UInt32 steps = 200000;
        const double top = 60.0 * d;
        for ( UInt32 i=0; i<steps; ++i )
        {
            const double r = ( (double) i + 0.5 ) / steps * top;
            const double weight = 2.0 * 3.14159265358979323846 * r * CSubsurfaceProfile::BurleyProfile( (Float32) r, (Float32) d ) * ( top / steps );
            integral += weight;
            second += weight * r * r;
        }
        ASSERT_TRUE( Near( integral, 1.0, 2e-3 ) );
        ASSERT_TRUE( Near( second / ( d * d ), 14.0, 0.05 ) );
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyCdf( (Float32) ( 5.0 * d ), (Float32) d ), 1.0 - 0.25 * exp( -5.0 ) - 0.75 * exp( -5.0 / 3.0 ), 1e-5 ) );
        const Float32 radius = CSubsurfaceProfile::BurleyRadius( 0.9f, (Float32) d );
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyCdf( radius, (Float32) d ), 0.9, 1e-4 ) );
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyTransmission( 0.004f, (Float32) d ) + CSubsurfaceProfile::BurleyCdf( 0.004f, (Float32) d ), 1.0, 1e-6 ) );
        ASSERT_TRUE( 1.0f == CSubsurfaceProfile::BurleyTransmission( 0.0f, 0.003f ) && 0.0f == CSubsurfaceProfile::BurleyProfile( 0.1f, 0.0f ) );
        // s( A ) = 1.85 - A + 7 | A - 0.8 |^3: 1.05 at A = 0.8, 0.85 + 7 at A = 0 is 1.85 + 3.584
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyShapeFactor( 0.8f ), 1.05, 1e-6 ) );
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyShapeFactor( 0.0f ), 1.85 + 7.0 * 0.512, 1e-5 ) );
        // the scale of a colour channel: l / ( extinctionScale s( A ) )
        Float32 scales[ 3 ];
        MakeSkin().GetBurleyScales( scales );
        ASSERT_TRUE( Near( scales[ 0 ], 0.0036 / ( 2.0 * CSubsurfaceProfile::BurleyShapeFactor( 0.9f ) ), 1e-7 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubsurfaceProfile: the marginal of the Burley profile integrates to 1 over the line and the separable kernel adds up to 1 per channel, is symmetric and has the variance 7 d^2 of the marginal" )
    try
    {
        const Float32 d = 0.002f;
        // the strips of the marginal add up to the whole plane
        const Float32 reach = CSubsurfaceProfile::BurleyRadius( 0.999999f, d );
        ASSERT_TRUE( Near( 2.0 * CSubsurfaceProfile::BurleyMarginalIntegral( 0.0f, reach, d ), 1.0, 2e-3 ) );
        // the marginal against a direct integration of the plane profile at x = 2 d: the integral of R( sqrt( x^2 + y^2 ) ) over y
        double direct = 0.0;
        const double x = 2.0 * d;
        const UInt32 steps = 400000;
        const double yTop = 60.0 * d;
        for ( UInt32 i=0; i<steps; ++i )
        {
            const double y = ( (double) i + 0.5 ) / steps * yTop;
            direct += 2.0 * CSubsurfaceProfile::BurleyProfile( (Float32) sqrt( x * x + y * y ), d ) * ( yTop / steps );
        }
        ASSERT_TRUE( Near( CSubsurfaceProfile::BurleyMarginal( (Float32) x, d ) / direct, 1.0, 2e-3 ) );

        CSubsurfaceProfile profile = MakeSkin();
        profile.extinctionScale = 1.0f;
        const UInt32 taps = 11;
        GUCEF::vector< Float32 > offsets( 2 * taps - 1 ), weights( 3 * ( 2 * taps - 1 ) );
        ASSERT_TRUE( profile.BuildSeparableKernel( taps, 0.9999f, &offsets[ 0 ], &weights[ 0 ] ) );
        Float32 scales[ 3 ];
        profile.GetBurleyScales( scales );
        for ( UInt32 c=0; c<3; ++c )
        {
            double sum = 0.0, variance = 0.0;
            for ( UInt32 k=0; k<2*taps-1; ++k )
            {
                sum += weights[ 3 * k + c ];
                variance += (double) weights[ 3 * k + c ] * offsets[ k ] * offsets[ k ];
            }
            ASSERT_TRUE( Near( sum, 1.0, 1e-5 ) );
            // the variance of the marginal is 7 d^2; the kernel is truncated at the range and sampled at 21 taps
            ASSERT_TRUE( Near( variance / ( 7.0 * scales[ c ] * scales[ c ] ), 1.0, 0.25 ) );
            for ( UInt32 k=1; k<taps; ++k )
                ASSERT_TRUE( weights[ 3 * k + c ] == weights[ 3 * ( taps - 1 + k ) + c ] && offsets[ k ] == -offsets[ taps - 1 + k ] );
            // the centre has the largest weight
            for ( UInt32 k=1; k<2*taps-1; ++k )
                ASSERT_TRUE( weights[ c ] >= weights[ 3 * k + c ] );
        }
        ASSERT_TRUE( 0.0f == offsets[ 0 ] && offsets[ 1 ] > 0.0f && offsets[ taps - 1 ] > offsets[ taps - 2 ] );
        // a wider channel puts weight further out: the red (longer mean free path) has less in the centre than the blue
        ASSERT_TRUE( weights[ 0 ] < weights[ 2 ] );
        ASSERT_FALSE( profile.BuildSeparableKernel( 1, 0.99f, &offsets[ 0 ], &weights[ 0 ] ) );
        ASSERT_FALSE( profile.BuildSeparableKernel( taps, 1.0f, &offsets[ 0 ], &weights[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubsurfaceProfile: a material graph holds the resource of its profile through Serialize, Deserialize and Validate" )
    try
    {
        CORE::CString problem;
        CMaterialGraph graph;
        graph.name = "skinMaterial";
        const Float32 one = 1.0f;
        graph.outputs[ "roughness" ] = graph.AddConstant( &one, 1 );
        graph.shadingModel = "subsurfaceProfile";
        ASSERT_FALSE( graph.Validate( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "subsurface profile" ) >= 0 );
        graph.subsurfaceProfile = "skin.gupsss.json";
        ASSERT_TRUE( graph.Validate( problem ) );
        CORE::CDataNode node;
        ASSERT_TRUE( graph.Serialize( node ) );
        CMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( node ) && back.subsurfaceProfile == "skin.gupsss.json" && back.shadingModel == "subsurfaceProfile" );
        ASSERT_TRUE( back.Validate( problem ) );
        // another model with a profile is refused by name
        back.shadingModel = "defaultLit";
        ASSERT_FALSE( back.Validate( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "skin.gupsss.json" ) >= 0 );
        // a graph without a profile writes no member
        CMaterialGraph plain;
        CORE::CDataNode plainNode;
        ASSERT_TRUE( plain.Serialize( plainNode ) && !plainNode.GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).IsInitialized() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
