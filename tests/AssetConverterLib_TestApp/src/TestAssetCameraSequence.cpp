/*
 *  AssetConverterLib_TestApp: Tests of the camera and the sequence of the intermediate model (placeholders of the sub work package WS22g)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetCamera.h"
#include "AssetConverterLib_CAssetSequence.h"
#include "TestAssetConverterSupport.h"

#include "TestAssetCameraSequence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetCameraSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.CameraSequence" );

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the camera has its defaults, the vertical field of view follows the viewport aspect and the distances scale" )
    try
    {
        CAssetCamera camera;
        ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection );
        ASSERT_FALSE( camera.constrainAspectRatio );
        camera.horizontalFov = 1.57079633f;
        const Float32 vertical = camera.GetVerticalFov( 16.0f / 9.0f );
        ASSERT_TRUE( vertical > 1.02470f && vertical < 1.02480f );
        ASSERT_TRUE( camera.GetVerticalFov( 0.0f ) == camera.horizontalFov );
        camera.nearClip = 10.0f;
        camera.focusDistance = 500.0f;
        camera.ScaleDistances( 0.01f );
        ASSERT_TRUE( camera.nearClip > 0.0999f && camera.nearClip < 0.1001f );
        ASSERT_TRUE( camera.focusDistance > 4.999f && camera.focusDistance < 5.001f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the sequence has its defaults and the serialisation of the scaffolding fails" )
    try
    {
        CAssetSequence sequence;
        ASSERT_TRUE( -1 == sequence.node && -1 == sequence.animation );
        ASSERT_TRUE( 1.0f == sequence.playRate && 0 == sequence.loopCount );
        ASSERT_FALSE( sequence.autoPlay );
        ASSERT_TRUE( sequence.properties.empty() && sequence.cameraCuts.empty() && sequence.events.empty() );
        ASSERT_TRUE( sequence.audio.empty() && sequence.clips.empty() && sequence.subSequences.empty() );
        CORE::CDataNode node( "sequence", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( sequence.Serialize( node ) );
        ASSERT_FALSE( sequence.Deserialize( node ) );
        CAssetCamera camera;
        ASSERT_FALSE( camera.Serialize( node ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
