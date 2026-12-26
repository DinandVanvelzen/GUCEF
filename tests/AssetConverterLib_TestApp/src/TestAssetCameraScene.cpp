/*
 *  AssetConverterLib_TestApp: Tests of the cameras of the scene: serialisation, sidecar, normaliser, summary and clone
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
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetNormaliser.h"
#include "AssetConverterLib_CAssetSceneSummary.h"
#include "AssetConverterLib_CConversionSidecar.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "TestAssetConverterSupport.h"

#include "TestAssetCameraScene.h"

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

namespace {

CAssetCamera
MakePhysicalCamera( void )
{
    CAssetCamera camera;
    camera.name = "Shot";
    camera.projection = CAssetCamera::PROJECTION_PERSPECTIVE;
    camera.horizontalFov = 1.2f;
    camera.aspectRatio = 2.35f;
    camera.constrainAspectRatio = true;
    camera.nearClip = 0.25f;
    camera.farClip = 800.0f;
    camera.orthoWidth = 4.0f;
    camera.focalLength = 35.0f;
    camera.sensorWidth = 36.0f;
    camera.sensorHeight = 24.0f;
    camera.aperture = 2.8f;
    camera.focusDistance = 6.5f;
    camera.extras.SetAttribute( "source", CORE::CString( "synthetic" ) );
    return camera;
}

bool
SameCamera( const CAssetCamera& a, const CAssetCamera& b )
{
    return a.name == b.name && a.projection == b.projection && Near( a.horizontalFov, b.horizontalFov ) && Near( a.aspectRatio, b.aspectRatio ) &&
           a.constrainAspectRatio == b.constrainAspectRatio && Near( a.nearClip, b.nearClip ) && Near( a.farClip, b.farClip, 1e-3f ) &&
           Near( a.orthoWidth, b.orthoWidth ) && Near( a.focalLength, b.focalLength ) && Near( a.sensorWidth, b.sensorWidth ) &&
           Near( a.sensorHeight, b.sensorHeight ) && Near( a.aperture, b.aperture ) && Near( a.focusDistance, b.focusDistance ) &&
           a.extras.GetAttributeValueOrChildValueByName( "source" ).AsString() == b.extras.GetAttributeValueOrChildValueByName( "source" ).AsString();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetCameraSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.CameraScene" );

    GUCEF_TESTFW_TESTCASE( "Camera: Serialize and Deserialize keep every field, also for an orthographic camera" )
    try
    {
        const CAssetCamera perspective = MakePhysicalCamera();
        CORE::CDataNode node( "camera", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( perspective.Serialize( node ) );
        CAssetCamera back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( SameCamera( perspective, back ) );

        CAssetCamera ortho = MakePhysicalCamera();
        ortho.projection = CAssetCamera::PROJECTION_ORTHOGRAPHIC;
        ortho.farClip = 0.0f;
        CORE::CDataNode orthoNode( "camera", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( ortho.Serialize( orthoNode ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( orthoNode ), parsed ) );
        CAssetCamera orthoBack;
        ASSERT_TRUE( orthoBack.Deserialize( parsed ) );
        ASSERT_TRUE( SameCamera( ortho, orthoBack ) && CAssetCamera::PROJECTION_ORTHOGRAPHIC == orthoBack.projection );

        // a camera with none of the optional facts writes only what it has
        CAssetCamera plain;
        CORE::CDataNode plainNode( "camera", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) );
        ASSERT_FALSE( plainNode.IsAttribute( "focalLength" ) || plainNode.IsAttribute( "aperture" ) || GUCEF_NULL != plainNode.FindChild( "extras" ) );

        // an unknown projection is refused
        plainNode.SetAttribute( "projection", CORE::CString( "fisheye" ) );
        CAssetCamera refused;
        ASSERT_FALSE( refused.Deserialize( plainNode ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Camera: the fields of view convert between horizontal, vertical and the focal length" )
    try
    {
        // 16:9, horizontal 90 degrees: vertical 2 atan( 1 / 1.777778 )
        const Float32 vertical = 1.02478f;
        ASSERT_TRUE( Near( 1.57079633f, CAssetCamera::GetHorizontalFovFromVertical( vertical, 1.777778f ), 1e-3f ) );
        // a 36 mm sensor behind a 18 mm lens covers 90 degrees
        ASSERT_TRUE( Near( 1.57079633f, CAssetCamera::GetFovFromFocalLength( 18.0f, 36.0f ), 1e-4f ) );
        ASSERT_TRUE( 0.0f == CAssetCamera::GetFovFromFocalLength( 0.0f, 36.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Camera: the sidecar lists the cameras with the node that carries them, a scene without cameras writes no list, the summary counts them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 holder = scene.AddNode( "Holder", 0 );
        scene.m_cameras.push_back( MakePhysicalCamera() );
        CAssetCamera second;
        second.name = "Spare";
        scene.m_cameras.push_back( second );
        scene.m_nodes[ holder ].camera = 0;

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        GUCEF::vector< CAssetCamera > cameras;
        ASSERT_TRUE( CConversionSidecar::ReadCameras( parsed, cameras ) && 2 == cameras.size() );
        ASSERT_TRUE( SameCamera( scene.m_cameras[ 0 ], cameras[ 0 ] ) && "Spare" == cameras[ 1 ].name );
        const CORE::CDataNode* list = parsed.FindChild( "cameras" );
        ASSERT_TRUE( GUCEF_NULL != list && GUCEF_NULL != list->GetFirstChild() );
        ASSERT_TRUE( "Holder" == list->GetFirstChild()->GetAttributeValueOrChildValueByName( "node" ).AsString() );
        ASSERT_TRUE( (Int32) holder == list->GetFirstChild()->GetAttributeValueOrChildValueByName( "nodeIndex" ).AsInt32( -2 ) );

        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 2 == summary.cameraCount );
        CORE::CDataNode summaryNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( summary.Serialize( summaryNode ) && 2 == summaryNode.GetAttributeValueOrChildValueByName( "cameras" ).AsInt32( 0 ) );

        CAssetScene none;
        none.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( none, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "cameras" ) );
        GUCEF::vector< CAssetCamera > noCameras;
        ASSERT_TRUE( CConversionSidecar::ReadCameras( plainSidecar, noCameras ) && noCameras.empty() );
        CAssetSceneSummary plainSummary;
        plainSummary.Compute( none );
        CORE::CDataNode plainSummaryNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plainSummary.Serialize( plainSummaryNode ) && !plainSummaryNode.IsAttribute( "cameras" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Camera: the normaliser scales the clip distances, the orthographic width and the focus distance" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
        scene.AddNode( "Root" );
        CAssetCamera camera = MakePhysicalCamera();
        camera.nearClip = 10.0f;
        camera.farClip = 100000.0f;
        camera.orthoWidth = 400.0f;
        camera.focusDistance = 500.0f;
        scene.m_cameras.push_back( camera );
        scene.m_nodes[ 0 ].camera = 0;
        CConversionReport report;
        report.SelectAsset( "camera.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( Near( 0.1f, scene.m_cameras[ 0 ].nearClip ) && Near( 1000.0f, scene.m_cameras[ 0 ].farClip, 1e-2f ) );
        ASSERT_TRUE( Near( 4.0f, scene.m_cameras[ 0 ].orthoWidth ) && Near( 5.0f, scene.m_cameras[ 0 ].focusDistance ) );
        // the angles and the millimetre values are not distances of the scene
        ASSERT_TRUE( Near( 1.2f, scene.m_cameras[ 0 ].horizontalFov ) && Near( 35.0f, scene.m_cameras[ 0 ].focalLength ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Camera: a clone of a node that carries a camera shares the camera" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 holder = scene.AddNode( "Holder", 0 );
        scene.AddNode( "Empty", 0 );
        scene.m_cameras.push_back( MakePhysicalCamera() );
        scene.m_nodes[ holder ].camera = 0;
        UInt32 copy = 0;
        ASSERT_TRUE( scene.CloneSubtree( holder, 0, copy ) );
        ASSERT_TRUE( 0 == scene.m_nodes[ copy ].camera && 1 == scene.m_cameras.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
