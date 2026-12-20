/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker plugin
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

#include "AssetConverterLib_CCanonicalJson.h"
#include "pluginglueOGRE_CSceneLoaderHooks.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookRuntimeVirtualTexture.h"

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

typedef PLUGINGLUE::OGRE::CSceneLoaderHooks THooks;

const CORE::CString LevelFolder = "pack/Fx/Level/";

/** The data of the n-th user data property "rvt" of a scene text; empty when there is none */
CORE::CString
GetRvtText( const CORE::CString& sceneText, UInt32 index )
{
    const CORE::CString key = "name=\"rvt\" data=\"";
    Int32 at = 0;
    for ( UInt32 i=0; i<=index; ++i )
    {
        at = sceneText.HasSubstr( key, 0 == i ? 0 : at + (Int32) key.Length(), true );
        if ( at < 0 )
            return CORE::CString::Empty;
    }
    const UInt32 begin = (UInt32) at + key.Length();
    const Int32 end = sceneText.HasChar( '"', begin, true );
    return end < 0 ? CORE::CString::Empty : sceneText.SubstrFromRange( begin, (UInt32) end );
}

/** A world node (rotated a quarter turn about Y, scaled), a terrain node and the volume nodes below the world node */
void
BuildScene( CAssetScene& scene )
{
    const UInt32 world = scene.AddNode( "World" );
    scene.rootNodes.push_back( world );
    scene.nodes[ world ].transform = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( 100.0f, 0.0f, 0.0f ), MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.70710678f, 0.0f, 0.70710678f ), MATH::TFloat32Vector3D( 2.0f, 2.0f, 2.0f ) );
    const UInt32 terrain = scene.AddNode( "Terrain", (Int32) world );
    scene.AddNode( "Volume", (Int32) world );
    scene.nodes[ 2 ].transform = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( 10.0f, 5.0f, 0.0f ), MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 1.0f ), MATH::TFloat32Vector3D( 1.0f, 3.0f, 1.0f ) );
    CAssetRuntimeVirtualTextureVolume volume;
    volume.name = "RVT_Main";
    volume.node = 2;
    volume.size[ 0 ] = 50.0f; volume.size[ 1 ] = 10.0f; volume.size[ 2 ] = 25.0f;
    volume.kind = CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE;
    volume.terrainNode = (Int32) terrain;
    volume.levels = 5;
    volume.resolution = 2048;
    volume.mipCount = 3;
    volume.firstLevelSide = 12.5f;
    scene.runtimeVirtualTextureVolumes.push_back( volume );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookRuntimeVirtualTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.RuntimeVirtualTexture" );

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: a volume is cooked as the user data rvt of a corner node that the scene loader hooks parse back to the same name, size, terrain and settings" )
    try
    {
        MakeWorkFolder( "rvt" );
        CAssetScene scene;
        BuildScene( scene );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "rvt", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "rvt", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "rvt" ) + "/" + LevelFolder + "Level.scene" );
        const CORE::CString text = GetRvtText( sceneText, 0 );
        ASSERT_FALSE( text.IsNULLOrEmpty() );
        ASSERT_TRUE( GetRvtText( sceneText, 1 ).IsNULLOrEmpty() );
        ASSERT_TRUE( sceneText.HasSubstr( "<node name=\"Volume.rvt\">" ) >= 0 );

        // the scene loader hooks read the text: the size is the size of the volume times the world scale of its node (2 * 1, 2 * 3, 2 * 1)
        THooks::SVolumeSpec spec;
        CORE::CString problem;
        ASSERT_TRUE( THooks::ParseVolumeSpec( text, spec, problem ) );
        ASSERT_TRUE( "RVT_Main" == spec.name && "Terrain" == spec.terrainNode );
        ASSERT_TRUE( spec.hasWorldHeight && spec.hasSurface );
        ASSERT_TRUE( 5 == spec.levels && 2048 == spec.resolution && 3 == spec.mips );
        ASSERT_TRUE( fabs( spec.firstLevelSide - 12.5f ) < 1.0e-4f );
        ASSERT_TRUE( fabs( spec.size[ 0 ] - 100.0f ) < 1.0e-3f && fabs( spec.size[ 1 ] - 60.0f ) < 1.0e-3f && fabs( spec.size[ 2 ] - 50.0f ) < 1.0e-3f );

        // the corner node lies at minus half the size along the local axes of the volume node, the scale of the node and its parents applies on top
        ASSERT_TRUE( sceneText.HasSubstr( "<position x=\"-25\" y=\"-5\" z=\"-12.5\" />" ) >= 0 );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "runtime virtual texture volume worldHeight+surface" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: a surface volume holds no terrain, a world height volume without terrain node is left out of its kind, the others are left out by name" )
    try
    {
        MakeWorkFolder( "rvtkinds" );
        CAssetScene scene;
        BuildScene( scene );
        scene.runtimeVirtualTextureVolumes[ 0 ].name = "RVT_Surface";
        scene.runtimeVirtualTextureVolumes[ 0 ].kind = CAssetRuntimeVirtualTextureVolume::KIND_SURFACE;
        scene.runtimeVirtualTextureVolumes[ 0 ].terrainNode = -1;
        scene.runtimeVirtualTextureVolumes[ 0 ].levels = 0;
        scene.runtimeVirtualTextureVolumes[ 0 ].resolution = 0;
        scene.runtimeVirtualTextureVolumes[ 0 ].firstLevelSide = 0.0f;

        CAssetRuntimeVirtualTextureVolume lost = scene.runtimeVirtualTextureVolumes[ 0 ];
        lost.name = "RVT_Lost";
        lost.kind = CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE;      // no terrain node: only the surface is left
        scene.runtimeVirtualTextureVolumes.push_back( lost );
        CAssetRuntimeVirtualTextureVolume onlyHeight = scene.runtimeVirtualTextureVolumes[ 0 ];
        onlyHeight.name = "RVT_Height";
        onlyHeight.kind = CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT;            // no terrain node: nothing is left
        scene.runtimeVirtualTextureVolumes.push_back( onlyHeight );
        CAssetRuntimeVirtualTextureVolume spaced = scene.runtimeVirtualTextureVolumes[ 0 ];
        spaced.name = "RVT Spaced";
        scene.runtimeVirtualTextureVolumes.push_back( spaced );
        CAssetRuntimeVirtualTextureVolume duplicate = scene.runtimeVirtualTextureVolumes[ 0 ];
        scene.runtimeVirtualTextureVolumes.push_back( duplicate );
        CAssetRuntimeVirtualTextureVolume flat = scene.runtimeVirtualTextureVolumes[ 0 ];
        flat.name = "RVT_Flat";
        flat.size[ 1 ] = 0.0f;
        scene.runtimeVirtualTextureVolumes.push_back( flat );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "rvtkinds", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "rvtkinds", settings, report ) );
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "rvtkinds" ) + "/" + LevelFolder + "Level.scene" );

        THooks::SVolumeSpec spec;
        CORE::CString problem;
        ASSERT_TRUE( THooks::ParseVolumeSpec( GetRvtText( sceneText, 0 ), spec, problem ) );
        ASSERT_TRUE( "RVT_Surface" == spec.name && !spec.hasWorldHeight && spec.hasSurface && spec.terrainNode.IsNULLOrEmpty() && 0 == spec.levels && 0 == spec.resolution && !( spec.firstLevelSide > 0.0f ) );
        ASSERT_TRUE( THooks::ParseVolumeSpec( GetRvtText( sceneText, 1 ), spec, problem ) );
        ASSERT_TRUE( "RVT_Lost" == spec.name && !spec.hasWorldHeight && spec.hasSurface );
        ASSERT_TRUE( GetRvtText( sceneText, 2 ).IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the world height of the volume is left out: it has no terrain node in the scene file" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the volume is left out: nothing is left of what it holds" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the volume is left out: its name is empty or holds a space, a comma or '='" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the volume is left out: an earlier volume has the same name" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the volume is left out: its size is not above 0 along every axis" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
