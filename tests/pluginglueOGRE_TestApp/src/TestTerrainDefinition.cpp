/*
 *  pluginglueOGRE_TestApp: Tests of the terrain definition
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#include "TestSupport.h"
#include "TestTerrainDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CTerrainDefinition TDefinition;

/** A terrain of 2 x 1 pages of 64 quads: the first page with three layers, the second with one */
TDefinition
MakeTerrain( void )
{GUCEF_TRACE;

    TDefinition d;
    d.name = "Hills";
    d.heightFile = "hills.r16";
    d.columns = 129;
    d.rows = 65;
    d.heightScale = 0.00390625f;
    d.heightBias = -128.0f;
    d.spacing = 1.0f;
    d.pageQuads = 64;
    d.pagesX = 2;
    d.pagesZ = 1;
    for ( UInt32 l=0; l<3; ++l )
    {
        TDefinition::SLayer layer;
        layer.name = CORE::CString( "Layer" ) + CORE::UInt32ToString( l );
        layer.albedoSpecular = layer.name + "_as.png";
        layer.normalHeight = layer.name + "_nh.png";
        layer.repeat = 4.0f + (Float32) l;
        d.layers.push_back( layer );
    }
    TDefinition::SPage first;
    first.x = 0; first.z = 0;
    first.layers.push_back( 0 ); first.layers.push_back( 2 ); first.layers.push_back( 1 );
    first.blend.push_back( "hills_0_0_1.png" ); first.blend.push_back( "hills_0_0_2.png" );
    d.pages.push_back( first );
    TDefinition::SPage second;
    second.x = 1; second.z = 0;
    second.layers.push_back( 1 );
    d.pages.push_back( second );
    d.approximations.push_back( "the terrain extends 3 quads beyond the landscape on the far edges" );
    return d;
}

/** The terrain of MakeTerrain() with every member of version 2 set to a value that is not its default */
TDefinition
MakeTerrainV2( void )
{GUCEF_TRACE;

    TDefinition d = MakeTerrain();
    d.foliageFile = "hills.gupfoliage.json";
    d.holesPerQuad = true;
    d.holeThreshold = 0.7f;
    d.castShadows = false;
    d.maxPixelError = 5.0f;
    d.compositeMapDistance = 1000.0f;
    d.layers[ 0 ].repeatZ = 6.5f;
    d.layers[ 0 ].offset[ 0 ] = 0.25f;
    d.layers[ 0 ].offset[ 1 ] = -1.5f;
    d.layers[ 0 ].rotation = 0.75f;
    d.layers[ 0 ].surface = "Layer0_surface.png";
    d.layers[ 0 ].albedoSpecularSlice = "Layer0_albedo_slice.dds";
    d.layers[ 0 ].normalHeightSlice = "Layer0_normal_slice.dds";
    d.layers[ 0 ].surfaceSlice = "Layer0_surface_slice.dds";
    d.layers[ 1 ].blend = TDefinition::BlendHeight;
    d.layers[ 2 ].blend = TDefinition::BlendHeightTransition;
    d.layers[ 2 ].heightTransition = 0.3f;
    d.pages[ 1 ].holes = "hills_1_0_holes.png";
    TDefinition::SDetail detail;
    detail.name = "Grass0";
    detail.grassType = "Meadow";
    detail.density = "hills_detail_0.png";
    detail.resolution = 32;
    detail.mode = TDefinition::DensityCoverage;
    detail.densityScale = 0.5f;
    detail.extent[ 0 ] = 128.0f;
    detail.extent[ 1 ] = 64.0f;
    detail.visibleTo = 80.0f;
    d.details.push_back( detail );
    return d;
}

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

bool
Same( const TDefinition& a, const TDefinition& b )
{GUCEF_TRACE;

    if ( a.name != b.name || a.heightFile != b.heightFile || a.columns != b.columns || a.rows != b.rows || a.heightScale != b.heightScale ||
         a.heightBias != b.heightBias || a.spacing != b.spacing || a.pageQuads != b.pageQuads || a.pagesX != b.pagesX || a.pagesZ != b.pagesZ ||
         a.layers.size() != b.layers.size() || a.pages.size() != b.pages.size() || a.approximations != b.approximations )
        return false;
    if ( a.foliageFile != b.foliageFile || a.holesPerQuad != b.holesPerQuad || a.holeThreshold != b.holeThreshold || a.castShadows != b.castShadows || a.maxPixelError != b.maxPixelError ||
         a.compositeMapDistance != b.compositeMapDistance || a.details.size() != b.details.size() )
        return false;
    for ( size_t l=0; l<a.layers.size(); ++l )
    {
        const TDefinition::SLayer& x = a.layers[ l ];
        const TDefinition::SLayer& y = b.layers[ l ];
        if ( x.name != y.name || x.albedoSpecular != y.albedoSpecular || x.normalHeight != y.normalHeight || x.repeat != y.repeat ||
             x.repeatZ != y.repeatZ || x.offset[ 0 ] != y.offset[ 0 ] || x.offset[ 1 ] != y.offset[ 1 ] || x.rotation != y.rotation ||
             x.albedoSpecularSlice != y.albedoSpecularSlice || x.normalHeightSlice != y.normalHeightSlice || x.surfaceSlice != y.surfaceSlice ||
             x.surface != y.surface || x.blend != y.blend || x.heightTransition != y.heightTransition )
            return false;
    }
    for ( size_t p=0; p<a.pages.size(); ++p )
        if ( a.pages[ p ].x != b.pages[ p ].x || a.pages[ p ].z != b.pages[ p ].z || a.pages[ p ].layers != b.pages[ p ].layers ||
             a.pages[ p ].blend != b.pages[ p ].blend || a.pages[ p ].holes != b.pages[ p ].holes )
            return false;
    for ( size_t d=0; d<a.details.size(); ++d )
    {
        const TDefinition::SDetail& x = a.details[ d ];
        const TDefinition::SDetail& y = b.details[ d ];
        if ( x.name != y.name || x.grassType != y.grassType || x.density != y.density || x.resolution != y.resolution || x.mode != y.mode ||
             x.densityScale != y.densityScale || x.extent[ 0 ] != y.extent[ 0 ] || x.extent[ 1 ] != y.extent[ 1 ] || x.visibleTo != y.visibleTo )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTerrainDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.TerrainDefinition" );

    GUCEF_TESTFW_TESTCASE( "Terrain definition: serialisation round trip" )
        try
        {
            const TDefinition source = MakeTerrain();
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );

            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            ASSERT_TRUE( CORE::CString( "gupterrain" ) == document.GetAttributeValueOrChildValueByName( "format" ).AsString() );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( Same( source, back ) );
            ASSERT_TRUE( 1 == back.pages[ 1 ].layers.size() && back.pages[ 1 ].blend.empty() );

            // the clone is the same
            CORE::CICloneable* clone = source.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone && Same( source, *static_cast< TDefinition* >( clone ) ) );
            delete clone;

            // another format is refused
            CORE::CDataNode other( "terrain", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( source.Serialize( other, settings ) );
            other.SetAttribute( "format", CORE::CString( "gupafx" ) );
            TDefinition refused;
            ASSERT_FALSE( refused.Deserialize( other, settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: Validate rejects a page size that is no power of two, a layer index out of range and a blend count mismatch" )
        try
        {
            CORE::CString problem;
            TDefinition d = MakeTerrain();
            d.pageQuads = 100;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "power of two" ) >= 0 );

            d = MakeTerrain();
            d.pages[ 0 ].layers[ 1 ] = 7;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "layer 7" ) >= 0 );

            d = MakeTerrain();
            d.pages[ 0 ].blend.pop_back();
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "blend images" ) >= 0 );

            d = MakeTerrain();
            d.columns = 128;
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.pages.pop_back();
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.pages[ 1 ].x = 0;
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.spacing = 0.0f;
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.heightFile = CORE::CString::Empty;
            ASSERT_FALSE( d.Validate( problem ) );

            // an invalid definition is not written
            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            d = MakeTerrain();
            d.pageQuads = 100;
            ASSERT_FALSE( d.Serialize( document, settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: Load reads a .gupterrain file of the VFS and reports a file that is none" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "terrain_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_terrain", true, false, "/terrain" ) );

            const TDefinition source = MakeTerrain();
            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            ASSERT_TRUE( vfs.StoreAsFile( "/terrain/hills.gupterrain", document, "json", true ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupterrain", "this is not json" ) );

            TDefinition loaded;
            CORE::CString problem;
            ASSERT_TRUE( TDefinition::Load( "/terrain/hills.gupterrain", loaded, problem ) );
            ASSERT_TRUE( Same( source, loaded ) );
            ASSERT_FALSE( TDefinition::Load( "/terrain/broken.gupterrain", loaded, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( TDefinition::Load( "/terrain/missing.gupterrain", loaded, problem ) );

            // the same files through an access
            {
                CORE::CFileAccess good( dir + "/hills.gupterrain", "rb" );
                TDefinition fromAccess;
                ASSERT_TRUE( good.IsValid() && TDefinition::Load( good, fromAccess, problem ) );
                ASSERT_TRUE( Same( source, fromAccess ) );
                CORE::CFileAccess bad( dir + "/broken.gupterrain", "rb" );
                ASSERT_TRUE( bad.IsValid() );
                problem.Clear();
                ASSERT_FALSE( TDefinition::Load( bad, fromAccess, problem ) );
                ASSERT_FALSE( problem.IsNULLOrEmpty() );
            }
            vfs.UnmountArchiveByName( "ogre_test_terrain" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: version 2 round trip of every new member, through a .gupterrain.json file too" )
        try
        {
            const TDefinition source = MakeTerrainV2();
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );

            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            ASSERT_TRUE( 2 == document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( Same( source, back ) );

            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "terrain_v2" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_terrain_v2", true, false, "/terrainv2" ) );
            ASSERT_TRUE( TDefinition::Save( "/terrainv2/hills.gupterrain.json", source, problem ) );
            TDefinition loaded;
            ASSERT_TRUE( TDefinition::Load( "/terrainv2/hills.gupterrain.json", loaded, problem ) );
            ASSERT_TRUE( Same( source, loaded ) );
            {
                CORE::CFileAccess file( dir + "/hills.gupterrain.json", "rb" );
                TDefinition fromAccess;
                ASSERT_TRUE( file.IsValid() && TDefinition::Load( file, "hills.gupterrain.json", fromAccess, problem ) );
                ASSERT_TRUE( Same( source, fromAccess ) );
            }

            // an invalid definition is not saved
            TDefinition invalid = source;
            invalid.layers[ 0 ].blend = "overlay";
            ASSERT_FALSE( TDefinition::Save( "/terrainv2/invalid.gupterrain.json", invalid, problem ) );
            vfs.UnmountArchiveByName( "ogre_test_terrain_v2" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: a version 1 document loads with the defaults of the version 2 members" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "terrain_v1" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_terrain_v1", true, false, "/terrainv1" ) );
            const char* const text =
                "{ \"format\": \"gupterrain\", \"version\": 1, \"name\": \"Old\", \"spacing\": 2, \"pageQuads\": 2, \"pagesX\": 1, \"pagesZ\": 1,\n"
                "  \"heights\": { \"file\": \"old.r16\", \"columns\": 3, \"rows\": 3, \"scale\": 1, \"bias\": 0 },\n"
                "  \"layers\": [ { \"name\": \"Base\", \"albedoSpecular\": \"base_as.png\", \"normalHeight\": \"base_nh.png\", \"repeat\": 4 },\n"
                "                { \"name\": \"Top\", \"albedoSpecular\": \"top_as.png\", \"normalHeight\": \"top_nh.png\", \"repeat\": 8 } ],\n"
                "  \"pages\": [ { \"x\": 0, \"z\": 0, \"layers\": [ 0, 1 ], \"blend\": [ \"old_0_0_1.png\" ] } ] }\n";
            ASSERT_TRUE( WriteTestFile( dir + "/old.gupterrain", text ) );

            TDefinition loaded;
            CORE::CString problem;
            ASSERT_TRUE( TDefinition::Load( "/terrainv1/old.gupterrain", loaded, problem ) );
            ASSERT_TRUE( 2 == loaded.layers.size() && 1 == loaded.pages.size() );
            for ( size_t l=0; l<loaded.layers.size(); ++l )
            {
                const TDefinition::SLayer& layer = loaded.layers[ l ];
                ASSERT_TRUE( layer.blend == TDefinition::BlendWeight );
                ASSERT_TRUE( 0.0f == layer.repeatZ && 0.0f == layer.offset[ 0 ] && 0.0f == layer.offset[ 1 ] && 0.0f == layer.rotation );
                ASSERT_TRUE( layer.surface.IsNULLOrEmpty() );
                ASSERT_TRUE( 0.1f == layer.heightTransition );
            }
            ASSERT_TRUE( loaded.pages[ 0 ].holes.IsNULLOrEmpty() );
            ASSERT_TRUE( loaded.details.empty() );
            ASSERT_FALSE( loaded.holesPerQuad );
            ASSERT_TRUE( 0.5f == loaded.holeThreshold );
            ASSERT_TRUE( loaded.castShadows );
            ASSERT_TRUE( 0.0f == loaded.maxPixelError && 0.0f == loaded.compositeMapDistance );
            vfs.UnmountArchiveByName( "ogre_test_terrain_v1" );

            // the codec of a name is its last extension; the single extension form is JSON
            ASSERT_TRUE( CORE::CString( "json" ) == TDefinition::GetCodecOfFileName( "a/hills.gupterrain" ) );
            ASSERT_TRUE( CORE::CString( "json" ) == TDefinition::GetCodecOfFileName( "a/hills.gupterrain.json" ) );
            ASSERT_TRUE( CORE::CString( "xml" ) == TDefinition::GetCodecOfFileName( "a/hills.gupterrain.xml" ) );
            ASSERT_TRUE( CORE::CString( "json" ) == TDefinition::GetCodecOfFileName( "hills" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: Validate refuses an unknown blend, details without a foliage file or with a resolution of 0, holes on a page outside the grid" )
        try
        {
            CORE::CString problem;
            TDefinition d = MakeTerrainV2();
            d.layers[ 1 ].blend = "overlay";
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "overlay" ) >= 0 );

            d = MakeTerrainV2();
            d.layers[ 2 ].heightTransition = -0.1f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.layers[ 0 ].repeatZ = -1.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.foliageFile = CORE::CString::Empty;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "foliage file" ) >= 0 );

            d = MakeTerrainV2();
            d.details[ 0 ].resolution = 0;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "resolution" ) >= 0 );

            d = MakeTerrainV2();
            d.details[ 0 ].grassType = CORE::CString::Empty;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.details[ 0 ].mode = "painted";
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.details[ 0 ].extent[ 1 ] = 0.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.maxPixelError = -1.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.holeThreshold = 0.0f;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "hole threshold" ) >= 0 );
            d.holeThreshold = 1.5f;
            ASSERT_FALSE( d.Validate( problem ) );
            d.holeThreshold = 1.0f;
            ASSERT_TRUE( d.Validate( problem ) );

            // a page with holes outside the page grid
            d = MakeTerrainV2();
            d.pages[ 1 ].x = 2;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "outside" ) >= 0 );

            d = MakeTerrainV2();
            ASSERT_TRUE( d.Validate( problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: the grass links of a layer and the grass maps survive serialisation, empty page entries included" )
        try
        {
            TDefinition source = MakeTerrain();
            TDefinition::SGrassLink link;
            link.foliage = "level/grass.gupfoliage.json";
            link.grassType = "GT_Meadow";
            source.layers[ 0 ].grass.push_back( link );
            TDefinition::SGrassMap map;
            map.grass = link;
            map.pages.push_back( "level.terrain_grass_0.png" );
            map.pages.push_back( "layer:1" );
            map.pages.push_back( CORE::CString() );
            source.grassMaps.push_back( map );
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );

            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( 1 == back.layers[ 0 ].grass.size() && link.foliage == back.layers[ 0 ].grass[ 0 ].foliage && link.grassType == back.layers[ 0 ].grass[ 0 ].grassType );
            ASSERT_TRUE( back.layers[ 1 ].grass.empty() );
            ASSERT_TRUE( 1 == back.grassMaps.size() && link.grassType == back.grassMaps[ 0 ].grass.grassType && link.foliage == back.grassMaps[ 0 ].grass.foliage );
            ASSERT_TRUE( TDefinition::GrassModeWeight == back.grassMaps[ 0 ].mode );
            ASSERT_TRUE( 3 == back.grassMaps[ 0 ].pages.size() && "layer:1" == back.grassMaps[ 0 ].pages[ 1 ] && back.grassMaps[ 0 ].pages[ 2 ].IsNULLOrEmpty() );
            ASSERT_TRUE( "level.terrain_grass_0.png" == back.grassMaps[ 0 ].pages[ 0 ] );

            // the copy and the clone keep them
            CORE::CICloneable* clone = source.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone && 1 == static_cast< TDefinition* >( clone )->grassMaps.size() && 1 == static_cast< TDefinition* >( clone )->layers[ 0 ].grass.size() );
            delete clone;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: the level of detail values, the composite pictures and the format version round trip; version 1 keeps the version 1 members and GetVersion2Features names the rest" )
        try
        {
            TDefinition source = MakeTerrainV2();
            source.lod0ScreenSize = 0.4f;
            source.lod0Distribution = 1.5f;
            source.lodDistribution = 2.5f;
            source.compositeTexelsPerQuad = 2;
            source.pages[ 0 ].composite = "hills_0_0_composite.png";
            source.layers[ 0 ].grassTypes.clear();
            source.layers[ 0 ].grassTypes.push_back( "Meadow" );
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );
            const CORE::CDataNodeSerializableSettings settings;
            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( source.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( 0.4f == back.lod0ScreenSize && 1.5f == back.lod0Distribution && 2.5f == back.lodDistribution );
            ASSERT_TRUE( 2 == back.compositeTexelsPerQuad && "hills_0_0_composite.png" == back.pages[ 0 ].composite && back.pages[ 1 ].composite.IsNULLOrEmpty() );
            ASSERT_TRUE( 2 == back.formatVersion );

            // a composite picture without texels per quad, an unknown version and a negative level of detail value are invalid
            TDefinition invalid = source;
            invalid.compositeTexelsPerQuad = 0;
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = source;
            invalid.formatVersion = 3;
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = source;
            invalid.lodDistribution = -1.0f;
            ASSERT_FALSE( invalid.Validate( problem ) );

            // version 1: the heights, the layers with textures and repeat, the pages with blend images
            CORE::CString::StringVector features;
            source.GetVersion2Features( features );
            ASSERT_TRUE( features.size() >= 8 );
            TDefinition old = source;
            old.formatVersion = 1;
            CORE::CDataNode v1( "terrain", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( old.Serialize( v1, settings ) );
            ASSERT_TRUE( 1 == v1.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
            ASSERT_TRUE( GUCEF_NULL == v1.FindChild( "lod" ) && GUCEF_NULL == v1.FindChild( "details" ) && GUCEF_NULL == v1.FindChild( "grassMaps" ) );
            ASSERT_TRUE( !v1.IsAttribute( "holeThreshold" ) && v1.IsAttribute( "foliage" ) && !v1.IsAttribute( "compositeTexelsPerQuad" ) );
            const CORE::CDataNode* layers = v1.FindChild( "layers" );
            ASSERT_TRUE( GUCEF_NULL != layers && GUCEF_NULL != layers->GetFirstChild() );
            const CORE::CDataNode* layer = layers->GetFirstChild();
            ASSERT_TRUE( layer->IsAttribute( "repeat" ) && !layer->IsAttribute( "rotation" ) && !layer->IsAttribute( "blend" ) && !layer->IsAttribute( "surface" ) );
            const CORE::CDataNode* pages = v1.FindChild( "pages" );
            ASSERT_TRUE( GUCEF_NULL != pages && GUCEF_NULL != pages->GetFirstChild() && !pages->GetFirstChild()->IsAttribute( "holes" ) && !pages->GetFirstChild()->IsAttribute( "composite" ) );
            TDefinition loaded;
            ASSERT_TRUE( loaded.Deserialize( v1, settings ) );
            ASSERT_TRUE( 1 == loaded.formatVersion && 3 == loaded.layers.size() && loaded.layers[ 0 ].blend == TDefinition::BlendWeight && loaded.details.empty() );
            ASSERT_TRUE( 0.0f == loaded.lod0ScreenSize && 0 == loaded.compositeTexelsPerQuad && loaded.pages[ 0 ].composite.IsNULLOrEmpty() );
            // the foliage file and the grass type names of the layers are version 1 members
            ASSERT_TRUE( "hills.gupfoliage.json" == loaded.foliageFile && 1 == loaded.layers[ 0 ].grassTypes.size() && "Meadow" == loaded.layers[ 0 ].grassTypes[ 0 ] );
            features.clear();
            TDefinition onlyV1 = MakeTerrain();
            onlyV1.foliageFile = "hills.gupfoliage.json";
            onlyV1.layers[ 0 ].grassTypes.push_back( "Meadow" );
            onlyV1.GetVersion2Features( features );
            ASSERT_TRUE( features.empty() );

            // a plain definition holds nothing of version 2
            const TDefinition plain = MakeTerrain();
            plain.GetVersion2Features( features );
            ASSERT_TRUE( features.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain definition: the smallest hole value of a threshold is the first byte at or above threshold * 255" )
        try
        {
            ASSERT_TRUE( 128 == TDefinition::GetHoleMinimum( 0.5f ) );
            ASSERT_TRUE( 255 == TDefinition::GetHoleMinimum( 1.0f ) );
            ASSERT_TRUE( 1 == TDefinition::GetHoleMinimum( 0.001f ) );
            ASSERT_TRUE( 230 == TDefinition::GetHoleMinimum( 0.9f ) );
            TDefinition d = MakeTerrain();
            d.holeThreshold = 0.25f;
            ASSERT_TRUE( 64 == d.GetHoleMinimum() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
