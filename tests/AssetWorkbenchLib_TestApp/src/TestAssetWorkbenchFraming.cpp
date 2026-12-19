/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetWorkbenchLib.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchFraming.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

/** True when every pixel of an RGBA picture has alpha 255 */
bool
IsOpaque( const IMAGE::TPixelMapPtr& pixels )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() );
    for ( size_t i=0; i<(size_t) pixels->GetPixelCount(); ++i )
        if ( 255 != data[ i*4+3 ] )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------*/

static void
TestParticleFraming( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Framing: a particle thrown far from a grid of particles inside of the unit sphere does not move the centre or grow the radius" )
    try
    {
        CParticleFraming framing;
        UInt32 inside = 0;
        for ( Int32 ix=-5; ix<=5; ++ix )
            for ( Int32 iy=-5; iy<=5; ++iy )
                for ( Int32 iz=-5; iz<=5; ++iz )
                {
                    const Float32 x = (Float32) ix * 0.2f, y = (Float32) iy * 0.2f, z = (Float32) iz * 0.2f;
                    if ( x*x + y*y + z*z <= 1.0f )
                    {
                        framing.Add( x, y, z, 0.1f );
                        ++inside;
                    }
                }
        ASSERT_TRUE( inside > 90 );
        framing.Add( 1000.0f, 0.0f, 0.0f, 0.1f );
        ASSERT_TRUE( inside + 1 == framing.GetParticleCount() );
        Float32 cx = -1.0f, cy = -1.0f, cz = -1.0f, radius = 0.0f;
        ASSERT_TRUE( framing.Compute( cx, cy, cz, radius ) );
        ASSERT_TRUE( fabsf( cx ) < 0.1f && fabsf( cy ) < 0.1f && fabsf( cz ) < 0.1f );
        ASSERT_TRUE( radius > 0.5f && radius < 2.0f );

        // without the clear the particles stay; with it the framing is empty again
        framing.Clear();
        ASSERT_TRUE( 0 == framing.GetParticleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Framing: one particle is framed by its own size, none is not framed, and the radius is at least 0.1" )
    try
    {
        CParticleFraming framing;
        Float32 cx = 0.0f, cy = 0.0f, cz = 0.0f, radius = 0.0f;
        ASSERT_FALSE( framing.Compute( cx, cy, cz, radius ) );

        framing.Add( 3.0f, 4.0f, 0.0f, 2.0f );
        ASSERT_TRUE( framing.Compute( cx, cy, cz, radius ) );
        ASSERT_TRUE( fabsf( cx - 3.0f ) < 0.0001f && fabsf( cy - 4.0f ) < 0.0001f && fabsf( cz ) < 0.0001f );
        ASSERT_TRUE( fabsf( radius - 1.0f ) < 0.0001f );

        framing.Clear();
        framing.Add( 0.0f, 0.0f, 0.0f, 0.001f );
        ASSERT_TRUE( framing.Compute( cx, cy, cz, radius ) );
        ASSERT_TRUE( fabsf( radius - 0.1f ) < 0.0001f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOpaqueCaptures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capture: a picture with transparent pixels is made opaque and keeps its colours" )
    try
    {
        IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 8, 8, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
        for ( size_t i=0; i<64; ++i )
        {
            data[ i*4 ] = (UInt8) i;
            data[ i*4+1 ] = 7;
            data[ i*4+2 ] = 9;
            data[ i*4+3 ] = (UInt8) ( i * 4 );
        }
        ASSERT_FALSE( IsOpaque( pixels ) );
        CAssetCapture::MakeOpaque( pixels );
        ASSERT_TRUE( IsOpaque( pixels ) );
        ASSERT_TRUE( 5 == data[ 5*4 ] && 7 == data[ 5*4+1 ] && 9 == data[ 5*4+2 ] );

        IMAGE::TPixelMapPtr none;
        CAssetCapture::MakeOpaque( none );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Capture: the four views and the one picture of an empty stage have alpha 255 in every pixel" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureViewsOf( GUCEF_NULL, controller, sheet ) );
        ASSERT_TRUE( !sheet.IsNULL() && IsOpaque( sheet ) );
        IMAGE::TPixelMapPtr fourViews;
        ASSERT_TRUE( capture.CaptureFourViewsOf( GUCEF_NULL, controller, fourViews ) );
        ASSERT_TRUE( !fourViews.IsNULL() && IsOpaque( fourViews ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchFramingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Framing" );
    TestParticleFraming();
    TestOpaqueCaptures();
}

/*-------------------------------------------------------------------------*/
