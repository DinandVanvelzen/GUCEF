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
#include "TestReflectionProbeBaker.h"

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

/** The closed room of the probe: the +x wall emits red, the -x wall blue and the other walls are black */
static CBakeScene
MakeTwoColourRoom( void )
{
    CBakeScene scene;
    CBakeMaterial red = MakeDiffuse( 0.0f, 0.0f, 0.0f );
    red.SetEmission( TVector3( 1.0f, 0.0f, 0.0f ) );
    CBakeMaterial blue = MakeDiffuse( 0.0f, 0.0f, 0.0f );
    blue.SetEmission( TVector3( 0.0f, 0.0f, 1.0f ) );
    const UInt32 black = scene.AddMaterial( MakeDiffuse( 0.0f, 0.0f, 0.0f ) );
    const UInt32 materials[ 6 ] = { scene.AddMaterial( blue ), scene.AddMaterial( red ), black, black, black, black };
    AddRoom( scene, 2.0f, materials, 0 );
    return scene;
}

/*-------------------------------------------------------------------------*/

void
PerformReflectionProbeBakerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ReflectionProbeBaker" );

    GUCEF_TESTFW_TESTCASE( "ReflectionProbeBaker: a probe in a room with a red and a blue wall shows red on the +X face and blue on the -X face and has a mip chain" )
    try
    {
        const CBakeScene scene = MakeTwoColourRoom();
        CBakeSettings settings;
        settings.SetReflectionProbeSize( 8 );
        settings.SetReflectionProbeSamples( 4 );

        CLightBaker baker( scene, settings );
        GUCEF::vector< TVector3 > positions;
        positions.push_back( TVector3( 0.0f, 0.0f, 0.0f ) );
        GUCEF::vector< CBakedReflectionProbe > probes;
        ASSERT_TRUE( baker.BakeReflectionProbes( positions, IMAGE::CCubemapPrefilter::CONVENTION_FILAMENT, probes ) );
        ASSERT_TRUE( 1 == probes.size() );

        const CBakedReflectionProbe& probe = probes[ 0 ];
        ASSERT_TRUE( 8 == probe.GetSize() );
        ASSERT_TRUE( IMAGE::CCubemapPrefilter::CONVENTION_FILAMENT == probe.GetConvention() );
        ASSERT_TRUE( IsNear( probe.GetPosition().x, 0.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( probe.GetMipCount() >= 2 );

        // the sharpest mip is the radiance of the room itself
        const IMAGE::CCubemapPrefilter::TLevel& sharp = probe.GetMip( 0 );
        ASSERT_TRUE( 8 == sharp.size );
        const size_t centre = ( (size_t) 4 * 8 + 4 ) * 4;
        ASSERT_TRUE( IsNear( sharp.faces[ 0 ][ centre + 0 ], 1.0, 1.0e-3, 1.0e-3 ) && IsNear( sharp.faces[ 0 ][ centre + 2 ], 0.0, 1.0e-3, 1.0e-3 ) );
        ASSERT_TRUE( IsNear( sharp.faces[ 1 ][ centre + 2 ], 1.0, 1.0e-3, 1.0e-3 ) && IsNear( sharp.faces[ 1 ][ centre + 0 ], 0.0, 1.0e-3, 1.0e-3 ) );
        for ( UInt32 face=2; face<6; ++face )
        {
            for ( size_t i=0; i<sharp.faces[ face ].size(); i+=4 )
            {
                ASSERT_TRUE( sharp.faces[ face ][ i + 0 ] < 1.0e-3f && sharp.faces[ face ][ i + 2 ] < 1.0e-3f );
            }
        }

        // the mips shrink and stay red on the +X face and blue on the -X face
        for ( UInt32 mip=1; mip<probe.GetMipCount(); ++mip )
        {
            const IMAGE::CCubemapPrefilter::TLevel& level = probe.GetMip( mip );
            ASSERT_TRUE( level.size < probe.GetMip( mip - 1 ).size );
            ASSERT_TRUE( level.size >= 1 );
            const size_t middle = ( (size_t) ( level.size / 2 ) * level.size + level.size / 2 ) * 4;
            ASSERT_TRUE( level.faces[ 0 ][ middle + 0 ] > level.faces[ 0 ][ middle + 2 ] );
            ASSERT_TRUE( level.faces[ 1 ][ middle + 2 ] > level.faces[ 1 ][ middle + 0 ] );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReflectionProbeBaker: the convention is passed on, a cancel flag stops the bake and a size of 0 is refused" )
    try
    {
        const CBakeScene scene = MakeTwoColourRoom();
        CBakeSettings settings;
        settings.SetReflectionProbeSize( 4 );
        settings.SetReflectionProbeSamples( 1 );
        CBakeGeometry geometry;
        ASSERT_TRUE( geometry.Build( scene ) );
        CPathTracer tracer( geometry, settings );
        CReflectionProbeBaker baker( tracer );

        CBakedReflectionProbe probe;
        ASSERT_TRUE( baker.Bake( TVector3( 0.0f, 0.0f, 0.0f ), 0, IMAGE::CCubemapPrefilter::CONVENTION_UNREAL, probe, GUCEF_NULL ) );
        ASSERT_TRUE( IMAGE::CCubemapPrefilter::CONVENTION_UNREAL == probe.GetConvention() );
        ASSERT_TRUE( 4 == probe.GetSize() );

        MT::CTAtomic< bool > cancel( true );
        CBakedReflectionProbe cancelled;
        ASSERT_FALSE( baker.Bake( TVector3( 0.0f, 0.0f, 0.0f ), 0, IMAGE::CCubemapPrefilter::CONVENTION_UNREAL, cancelled, &cancel ) );

        CBakeSettings empty;
        empty.SetReflectionProbeSize( 0 );
        CPathTracer emptyTracer( geometry, empty );
        CReflectionProbeBaker emptyBaker( emptyTracer );
        CBakedReflectionProbe none;
        ASSERT_FALSE( emptyBaker.Bake( TVector3( 0.0f, 0.0f, 0.0f ), 0, IMAGE::CCubemapPrefilter::CONVENTION_UNREAL, none, GUCEF_NULL ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
