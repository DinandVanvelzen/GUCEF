/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#include "TestOgreNextCookSupport.h"
#include "TestOgreNextTerrains.h"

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

typedef PLUGINGLUE::OGRENEXT::CTerrainDefinition TDefinition;

const char* const TerrainPluginGroup = "assetcookerOGRENEXT_TestApp_Terrains";
const UInt32 Samples = 9;

/**
 *  A scene whose node "Land" holds a terrain of 9 x 9 samples, 2 metres apart, whose height in metres is the column. Every layer has a
 *  material with pictures and the weight 200 - 10 * layer everywhere. The columns of a mirrored terrain go along -x
 */
bool
BuildTerrain( CAssetScene& scene, const CORE::CString& folder, UInt32 layerCount, bool isMirrored )
{GUCEF_TRACE;

    const UInt32 root = scene.AddNode( "Land" );
    scene.rootNodes.push_back( root );
    scene.nodes[ root ].terrain = 0;
    const CORE::CString data = "work/" + folder + "/data/";
    GUCEF::vector< UInt16 > samples;
    for ( UInt32 s=0; s<Samples*Samples; ++s )
        samples.push_back( (UInt16) ( 32768 + 100 * ( s % Samples ) ) );
    CAssetTerrain terrain;
    terrain.name = "Land";
    terrain.columns = terrain.rows = Samples;
    terrain.heightFile = data + "land.r16";
    terrain.heightScale = 0.01f;
    terrain.heightBias = -327.68f;
    terrain.spacing[ 0 ] = terrain.spacing[ 1 ] = 2.0f;
    terrain.columnAxis[ 0 ] = isMirrored ? -1.0f : 1.0f;
    terrain.columnAxis[ 1 ] = terrain.columnAxis[ 2 ] = 0.0f;
    terrain.rowAxis[ 0 ] = terrain.rowAxis[ 1 ] = 0.0f;
    terrain.rowAxis[ 2 ] = 1.0f;
    terrain.upAxis[ 0 ] = terrain.upAxis[ 2 ] = 0.0f;
    terrain.upAxis[ 1 ] = 1.0f;
    if ( !CAssetTerrain::WriteHeights( terrain.heightFile, samples ) )
        return false;
    for ( UInt32 l=0; l<layerCount; ++l )
    {
        const CORE::CString index = CORE::UInt32ToString( l );
        const UInt8 weight = (UInt8) ( 200 - 10 * l );
        const GUCEF::vector< UInt8 > texels( Samples * Samples, weight );
        const IMAGE::CPixelMap picture( &texels[ 0 ], Samples, Samples, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 );
        if ( !CTextureBaker::SavePng( data + "weights" + index + ".png", picture ) || !WriteTestPicture( data + "colour" + index + ".png", (UInt8) ( 20 * l + 20 ), 100, 150, 255 ) )
            return false;
        CAssetTexture colour;
        colour.name = "colour" + index;
        colour.sources.push_back( data + "colour" + index + ".png" );
        CAssetMaterial material;
        material.name = "Layer" + index;
        material.baseColorTexture = CAssetTextureReference( (Int32) scene.textures.size() );
        scene.textures.push_back( colour );
        CAssetTerrainLayer layer;
        layer.name = "L" + index;
        layer.repeatLength[ 0 ] = layer.repeatLength[ 1 ] = 4.0f;
        layer.weights.name = layer.name + " weights";
        layer.weights.sources.push_back( data + "weights" + index + ".png" );
        layer.weights.usage = TEXTUREUSAGE_MASK;
        layer.material = (Int32) scene.materials.size();
        scene.materials.push_back( material );
        terrain.layers.push_back( layer );
    }
    scene.terrains.push_back( terrain );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Cooks the terrain as levels/<folder>.fbx to work/<folder>/out and reads the definition and the user data of the node "Land" */
bool
CookTerrain( const CORE::CString& folder, UInt32 layerCount, bool isMirrored, TDefinition& definition, CORE::CDataNode& userData, CConversionReport& report )
{GUCEF_TRACE;

    CAssetScene scene;
    CCookSettings settings;
    const CORE::CString root = "work/" + folder + "/out/";
    if ( !BuildTerrain( scene, folder, layerCount, isMirrored ) || !WriteCookTestAsset( scene, folder, "levels/" + folder + ".fbx", settings ) || !CookTestAssets( "ogrenext", folder, "out", settings, report ) )
        return false;
    CORE::CDataNode extras;
    if ( !CCanonicalJson::Load( root + FindCookedFile( report, "work/" + folder + "/out", ".scene.gucef.json" ), extras ) )
        return false;
    const CORE::CDataNode* data = extras.Search( "nodes/Land/userData", '/', false );
    if ( GUCEF_NULL == data )
        return false;
    userData = *data;
    CORE::CString problem;
    if ( !TDefinition::Load( root + userData.GetAttributeValueOrChildValueByName( "terrain" ).AsString(), definition, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The cooked terrain cannot be read: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestTerrainOfScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext terrains: the scene names a definition whose files are all cooked, and nothing is reported as left out" )
    try
    {
        TDefinition definition;
        CORE::CDataNode userData;
        CConversionReport report;
        ASSERT_TRUE( CookTerrain( "land", 3, false, definition, userData, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_SKIPPED, "terrain" ) );
        ASSERT_TRUE( 3 == definition.layers.size() && 1 == definition.pages.size() && 3 == definition.pages[ 0 ].GetLayers().size() && 2 == definition.pages[ 0 ].GetBlend().size() );
        ASSERT_TRUE( IsNearValue( 2.0f, definition.spacing ) && Samples == definition.columns && Samples == definition.rows );
        CORE::CString problem;
        ASSERT_TRUE( definition.Validate( problem ) );
        GUCEF::vector< UInt16 > samples;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( "work/land/out/" + definition.heightFile, Samples, Samples, samples ) );
        ASSERT_TRUE( IsNearValue( 5.0f, samples[ 5 ] * definition.heightScale + definition.heightBias, 0.02f ) );
        GUCEF::VFS::CVFS& vfs = GUCEF::VFS::CVfsGlobal::Instance()->GetVfs();
        for ( size_t l=0; l<definition.layers.size(); ++l )
            ASSERT_TRUE( vfs.FileExists( "work/land/out/" + definition.layers[ l ].GetAlbedoSpecular() ) && vfs.FileExists( "work/land/out/" + definition.layers[ l ].GetNormalHeight() ) );
        for ( size_t b=0; b<definition.pages[ 0 ].GetBlend().size(); ++b )
            ASSERT_TRUE( vfs.FileExists( "work/land/out/" + definition.pages[ 0 ].GetBlend()[ b ] ) );
        // the picture of a whole page belongs to the terrain of Ogre
        ASSERT_TRUE( definition.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
        ASSERT_TRUE( userData.GetAttributeValueOrChildValueByName( "terrainOffsetX" ).AsString().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestMirroredTerrain( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext terrains: a terrain whose columns go along -x is written along +x with the offset of its first column" )
    try
    {
        TDefinition definition;
        CORE::CDataNode userData;
        CConversionReport report;
        ASSERT_TRUE( CookTerrain( "mirrored", 2, true, definition, userData, report ) );
        ASSERT_TRUE( IsNearValue( -16.0f, userData.GetAttributeValueOrChildValueByName( "terrainOffsetX" ).AsFloat32( 0.0f ) ) );
        GUCEF::vector< UInt16 > samples;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( "work/mirrored/out/" + definition.heightFile, Samples, Samples, samples ) );
        ASSERT_TRUE( IsNearValue( 8.0f, samples[ 0 ] * definition.heightScale + definition.heightBias, 0.02f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestManyLayers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext terrains: a page keeps the eight layers with the most weight and the report names the rest" )
    try
    {
        TDefinition definition;
        CORE::CDataNode userData;
        CConversionReport report;
        ASSERT_TRUE( CookTerrain( "manylayers", 10, false, definition, userData, report ) );
        ASSERT_TRUE( 1 == definition.pages.size() && 8 == definition.pages[ 0 ].GetLayers().size() );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_WARNING, "layer" ) || ReportHasItem( report, REPORTITEM_APPROXIMATION, "layer" ) || ReportHasItem( report, REPORTITEM_SKIPPED, "layer" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextTerrainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Terrains" );
    LoadCookTestPlugin( "assetcookerOGRENEXT", TerrainPluginGroup );
    TestTerrainOfScene();
    TestMirroredTerrain();
    TestManyLayers();
    UnloadCookTestPlugins( TerrainPluginGroup );
}

/*-------------------------------------------------------------------------*/
