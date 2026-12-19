/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#include "TestSceneBuilders.h"
#include "TestProbeBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;
using namespace SceneBuilders;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Adds a solid box of edge 2 * half centred on the origin: the quads face outwards */
static void
AddSolidBox( CBakeScene& scene, Float32 half, UInt32 material )
{
    const Float32 h = half;
    // the winding of the quads of AddRoom reversed
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( -h, -h, h ), TVector3( -h, h, h ), TVector3( -h, h, -h ), material, false ) );
    scene.AddMesh( MakeQuad( TVector3( h, -h, -h ), TVector3( h, h, -h ), TVector3( h, h, h ), TVector3( h, -h, h ), material, false ) );
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( h, -h, -h ), TVector3( h, -h, h ), TVector3( -h, -h, h ), material, false ) );
    scene.AddMesh( MakeQuad( TVector3( -h, h, -h ), TVector3( -h, h, h ), TVector3( h, h, h ), TVector3( h, h, -h ), material, false ) );
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( -h, h, -h ), TVector3( h, h, -h ), TVector3( h, -h, -h ), material, false ) );
    scene.AddMesh( MakeQuad( TVector3( -h, -h, h ), TVector3( h, -h, h ), TVector3( h, h, h ), TVector3( -h, h, h ), material, false ) );
}

/*-------------------------------------------------------------------------*/

void
PerformProbeBakerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ProbeBaker" );

    GUCEF_TESTFW_TESTCASE( "ProbeBaker: a probe in an open constant sky has the sky radiance as its irradiance in every direction" )
    try
    {
        CBakeScene scene;
        const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        scene.AddMesh( MakeFarTriangle( material ) );
        CBakeSky sky;
        sky.SetConstant( TVector3( 0.5f, 0.25f, 1.0f ) );
        scene.SetSky( sky );

        CBakeSettings settings;
        settings.SetProbeSamples( 1024 );
        CBakeGeometry geometry;
        ASSERT_TRUE( geometry.Build( scene ) );
        CPathTracer tracer( geometry, settings );
        CProbeBaker baker( tracer );

        MATH::CSphericalHarmonicsL2 harmonics;
        baker.BakeProbe( TVector3( 0.0f, 0.0f, 0.0f ), 0, harmonics );
        const Float32 normals[ 3 ][ 3 ] = { { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.3f, -0.4f, 0.8f } };
        for ( UInt32 i=0; i<3; ++i )
        {
            Float32 rgb[ 3 ];
            harmonics.EvaluateIrradiance( normals[ i ][ 0 ], normals[ i ][ 1 ], normals[ i ][ 2 ], rgb );
            ASSERT_TRUE( IsNear( rgb[ 0 ], 0.5, 2.0e-2, 1.0e-3 ) && IsNear( rgb[ 1 ], 0.25, 2.0e-2, 1.0e-3 ) && IsNear( rgb[ 2 ], 1.0, 2.0e-2, 1.0e-3 ) );
        }
        ASSERT_FALSE( baker.IsInsideGeometry( TVector3( 0.0f, 0.0f, 0.0f ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProbeBaker: a probe next to a red wall in a white sky has red light toward the wall and white light away from it" )
    try
    {
        CBakeScene scene;
        const UInt32 red = scene.AddMaterial( MakeDiffuse( 0.8f, 0.1f, 0.1f ) );
        // a wall at x = 3 facing -x, 20 x 20 m
        scene.AddMesh( MakeQuad( TVector3( 3.0f, -10.0f, -10.0f ), TVector3( 3.0f, -10.0f, 10.0f ), TVector3( 3.0f, 10.0f, 10.0f ), TVector3( 3.0f, 10.0f, -10.0f ), red, false ) );
        CBakeSky sky;
        sky.SetConstant( TVector3( 1.0f, 1.0f, 1.0f ) );
        scene.SetSky( sky );

        CBakeSettings settings;
        settings.SetProbeSamples( 1024 );
        settings.SetBounces( 2 );
        CBakeGeometry geometry;
        ASSERT_TRUE( geometry.Build( scene ) );
        CPathTracer tracer( geometry, settings );
        CProbeBaker baker( tracer );

        MATH::CSphericalHarmonicsL2 harmonics;
        baker.BakeProbe( TVector3( 2.0f, 0.0f, 0.0f ), 0, harmonics );
        Float32 toward[ 3 ], away[ 3 ];
        harmonics.EvaluateRadiance( 1.0f, 0.0f, 0.0f, toward );
        harmonics.EvaluateRadiance( -1.0f, 0.0f, 0.0f, away );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProbeBaker: toward the wall rgb=" << toward[ 0 ] << " " << toward[ 1 ] << " " << toward[ 2 ] << " away rgb=" << away[ 0 ] << " " << away[ 1 ] << " " << away[ 2 ] );
        ASSERT_TRUE( toward[ 0 ] > 2.0f * toward[ 1 ] );
        ASSERT_TRUE( toward[ 0 ] > 2.0f * toward[ 2 ] );
        ASSERT_TRUE( toward[ 0 ] > 0.3f );
        // away from the wall the sky is white: all channels about the same
        ASSERT_TRUE( IsNear( away[ 0 ], away[ 1 ], 0.2, 0.05 ) && IsNear( away[ 1 ], away[ 2 ], 0.2, 0.05 ) );
        ASSERT_TRUE( away[ 1 ] > 0.5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProbeBaker: positions inside a closed solid are recognised and the cells there of a baked field are dropped" )
    try
    {
        CBakeScene scene;
        const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        AddSolidBox( scene, 1.0f, material );
        // a floor 4 m below keeps the field larger than the box
        scene.AddMesh( MakeQuad( TVector3( -1.0f, -5.0f, -1.0f ), TVector3( -1.0f, -5.0f, 1.0f ), TVector3( 1.0f, -5.0f, 1.0f ), TVector3( 1.0f, -5.0f, -1.0f ), material, false ) );
        CBakeSky sky;
        sky.SetConstant( TVector3( 1.0f, 1.0f, 1.0f ) );
        scene.SetSky( sky );

        CBakeSettings settings;
        settings.SetProbeSamples( 32 );
        settings.SetProbeSpacing( 0.9f );
        CBakeGeometry geometry;
        ASSERT_TRUE( geometry.Build( scene ) );
        CPathTracer tracer( geometry, settings );
        CProbeBaker baker( tracer );
        ASSERT_TRUE( baker.IsInsideGeometry( TVector3( 0.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( baker.IsInsideGeometry( TVector3( 0.5f, -0.4f, 0.3f ) ) );
        ASSERT_FALSE( baker.IsInsideGeometry( TVector3( 0.0f, -2.0f, 0.0f ) ) );
        ASSERT_FALSE( baker.IsInsideGeometry( TVector3( 3.0f, 0.0f, 0.0f ) ) );

        CLightBaker lightBaker( scene, settings );
        CBakedProbeField field;
        ASSERT_TRUE( lightBaker.BakeProbes( field ) );
        ASSERT_TRUE( 3 == field.GetCountX() && 3 == field.GetCountZ() && 7 == field.GetCountY() );
        ASSERT_TRUE( field.GetCellCount() == 3 * 7 * 3 );
        ASSERT_TRUE( field.GetValidCellCount() > 0 );
        ASSERT_TRUE( field.GetValidCellCount() < field.GetCellCount() );
        // x, z at -0.1 or 0.8 and y at -0.5 or 0.4 are inside the box
        for ( UInt32 cell=0; cell<field.GetCellCount(); ++cell )
        {
            const TVector3 p = field.GetCellPosition( cell );
            const bool isInside = p.x > -0.9f && p.x < 0.9f && p.y > -0.9f && p.y < 0.9f && p.z > -0.9f && p.z < 0.9f;
            if ( isInside )
                ASSERT_FALSE( field.IsCellValid( cell ) );
            if ( p.y < -2.0f && p.y > -4.9f )
                ASSERT_TRUE( field.IsCellValid( cell ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
