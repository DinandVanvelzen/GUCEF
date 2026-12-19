/*
 *  assetpluginGLTF_TestApp: Tests of the cameras of the intermediate through the glTF exporter and importer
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

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfCameras.h"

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

/** Exports the scene into the folder and reads it back; false when a step fails or the report holds errors */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    CAssetPluginRegistry& registry = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    if ( !registry.TryGetImporter( "gltf", importer ) || !registry.TryGetExporter( "gltf", exporter ) )
        return false;
    if ( !exporter->Export( source, folder, report ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, folder, folder + "/inter" ) )
        return false;
    result.name = source.name;
    return importer->Import( folder + "/" + source.name + ".gltf", context, result, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfCameraTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Camera: perspective and orthographic cameras survive the glTF with their node, clip planes, physical values and extras" )
    try
    {
        MakeWorkFolder( "cameras" );
        CAssetScene source;
        BuildTriangleScene( source, "cams" );
        const UInt32 perspectiveNode = source.AddNode( "Perspective" );
        const UInt32 orthoNode = source.AddNode( "Ortho" );
        CAssetCamera perspective;
        perspective.name = "PerspectiveCamera";
        perspective.horizontalFov = 1.3f;
        perspective.aspectRatio = 2.0f;
        perspective.constrainAspectRatio = true;
        perspective.nearClip = 0.2f;
        perspective.farClip = 300.0f;
        perspective.focalLength = 50.0f;
        perspective.sensorWidth = 36.0f;
        perspective.sensorHeight = 24.0f;
        perspective.aperture = 4.0f;
        perspective.focusDistance = 7.0f;
        perspective.extras.SetAttribute( "origin", CORE::CString( "synthetic" ) );
        source.cameras.push_back( perspective );
        CAssetCamera ortho;
        ortho.name = "OrthoCamera";
        ortho.projection = CAssetCamera::PROJECTION_ORTHOGRAPHIC;
        ortho.orthoWidth = 8.0f;
        ortho.aspectRatio = 2.0f;
        ortho.nearClip = 0.5f;
        ortho.farClip = 0.0f;
        source.cameras.push_back( ortho );
        source.nodes[ perspectiveNode ].camera = 0;
        source.nodes[ orthoNode ].camera = 1;

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/cameras/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "cameras/out/cams.gltf" ), problem ) );

        ASSERT_TRUE( 2 == result.cameras.size() );
        ASSERT_TRUE( 0 == result.nodes[ result.FindNode( "Perspective" ) ].camera && 1 == result.nodes[ result.FindNode( "Ortho" ) ].camera );
        const CAssetCamera& p = result.cameras[ 0 ];
        ASSERT_TRUE( "PerspectiveCamera" == p.name && CAssetCamera::PROJECTION_PERSPECTIVE == p.projection );
        ASSERT_TRUE( Near( 1.3f, p.horizontalFov, 1e-4f ) && Near( 2.0f, p.aspectRatio, 1e-4f ) && p.constrainAspectRatio );
        ASSERT_TRUE( Near( 0.2f, p.nearClip ) && Near( 300.0f, p.farClip, 1e-3f ) );
        ASSERT_TRUE( Near( 50.0f, p.focalLength ) && Near( 36.0f, p.sensorWidth ) && Near( 24.0f, p.sensorHeight ) );
        ASSERT_TRUE( Near( 4.0f, p.aperture ) && Near( 7.0f, p.focusDistance ) );
        ASSERT_TRUE( "synthetic" == p.extras.GetAttributeValueOrChildValueByName( "origin" ).AsString() );
        const CAssetCamera& o = result.cameras[ 1 ];
        ASSERT_TRUE( "OrthoCamera" == o.name && CAssetCamera::PROJECTION_ORTHOGRAPHIC == o.projection );
        ASSERT_TRUE( Near( 8.0f, o.orthoWidth, 1e-4f ) && Near( 2.0f, o.aspectRatio, 1e-4f ) && Near( 0.5f, o.nearClip ) );
        // an infinite far plane is not allowed by glTF for an orthographic camera and is restored as infinite
        ASSERT_TRUE( 0.0f == o.farClip );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Camera: an unconstrained perspective camera without a far plane is written with the default aspect ratio and read back with the same field of view" )
    try
    {
        MakeWorkFolder( "cameraplain" );
        CAssetScene source;
        BuildTriangleScene( source, "plain" );
        const UInt32 node = source.AddNode( "View" );
        CAssetCamera camera;
        camera.horizontalFov = 1.57079633f;
        source.cameras.push_back( camera );
        source.nodes[ node ].camera = 0;
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/cameraplain/out", result, report ) );
        ASSERT_TRUE( 1 == result.cameras.size() && !result.cameras[ 0 ].constrainAspectRatio );
        ASSERT_TRUE( Near( 1.57079633f, result.cameras[ 0 ].horizontalFov, 1e-4f ) && 0.0f == result.cameras[ 0 ].farClip );

        // the glTF holds the vertical field of view of a 16:9 viewport
        const CORE::CString text = ReadVfsText( "work/cameraplain/out/plain.gltf" );
        ASSERT_TRUE( text.HasSubstr( "\"yfov\"" ) >= 0 && text.HasSubstr( "\"aspectRatio\"" ) < 0 && text.HasSubstr( "\"zfar\"" ) < 0 );
        ASSERT_TRUE( 1 == source.cameras.size() && Near( 1.02478f, source.cameras[ 0 ].GetVerticalFov( 1.777778f ), 1e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
