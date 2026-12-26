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
        TDefinition::CLayer layer;
        layer.SetName( CORE::CString( "Layer" ) + CORE::UInt32ToString( l ) );
        layer.SetAlbedoSpecular( layer.GetName() + "_as.png" );
        layer.SetNormalHeight( layer.GetName() + "_nh.png" );
        layer.SetRepeat( 4.0f + (Float32) l );
        d.layers.push_back( layer );
    }
    TDefinition::CPage first;
    first.SetX( 0 ); first.SetZ( 0 );
    first.GetLayers().push_back( 0 ); first.GetLayers().push_back( 2 ); first.GetLayers().push_back( 1 );
    first.GetBlend().push_back( "hills_0_0_1.png" ); first.GetBlend().push_back( "hills_0_0_2.png" );
    d.pages.push_back( first );
    TDefinition::CPage second;
    second.SetX( 1 ); second.SetZ( 0 );
    second.GetLayers().push_back( 1 );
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
    d.layers[ 0 ].SetRepeatZ( 6.5f );
    d.layers[ 0 ].SetOffset( 0, 0.25f );
    d.layers[ 0 ].SetOffset( 1, -1.5f );
    d.layers[ 0 ].SetRotation( 0.75f );
    d.layers[ 0 ].SetSurface( "Layer0_surface.png" );
    d.layers[ 0 ].SetAlbedoSpecularSlice( "Layer0_albedo_slice.dds" );
    d.layers[ 0 ].SetNormalHeightSlice( "Layer0_normal_slice.dds" );
    d.layers[ 0 ].SetSurfaceSlice( "Layer0_surface_slice.dds" );
    d.layers[ 1 ].SetBlend( TDefinition::BlendHeight );
    d.layers[ 2 ].SetBlend( TDefinition::BlendHeightTransition );
    d.layers[ 2 ].SetHeightTransition( 0.3f );
    d.pages[ 1 ].SetHoles( "hills_1_0_holes.png" );
    TDefinition::CDetail detail;
    detail.SetName( "Grass0" );
    detail.SetGrassType( "Meadow" );
    detail.SetDensity( "hills_detail_0.png" );
    detail.SetResolution( 32 );
    detail.SetMode( TDefinition::DensityCoverage );
    detail.SetDensityScale( 0.5f );
    detail.SetExtent( 0, 128.0f );
    detail.SetExtent( 1, 64.0f );
    detail.SetVisibleTo( 80.0f );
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
        const TDefinition::CLayer& x = a.layers[ l ];
        const TDefinition::CLayer& y = b.layers[ l ];
        if ( x.GetName() != y.GetName() || x.GetAlbedoSpecular() != y.GetAlbedoSpecular() || x.GetNormalHeight() != y.GetNormalHeight() || x.GetRepeat() != y.GetRepeat() ||
             x.GetRepeatZ() != y.GetRepeatZ() || x.GetOffset( 0 ) != y.GetOffset( 0 ) || x.GetOffset( 1 ) != y.GetOffset( 1 ) || x.GetRotation() != y.GetRotation() ||
             x.GetAlbedoSpecularSlice() != y.GetAlbedoSpecularSlice() || x.GetNormalHeightSlice() != y.GetNormalHeightSlice() || x.GetSurfaceSlice() != y.GetSurfaceSlice() ||
             x.GetSurface() != y.GetSurface() || x.GetBlend() != y.GetBlend() || x.GetHeightTransition() != y.GetHeightTransition() )
            return false;
    }
    for ( size_t p=0; p<a.pages.size(); ++p )
        if ( a.pages[ p ].GetX() != b.pages[ p ].GetX() || a.pages[ p ].GetZ() != b.pages[ p ].GetZ() || a.pages[ p ].GetLayers() != b.pages[ p ].GetLayers() ||
             a.pages[ p ].GetBlend() != b.pages[ p ].GetBlend() || a.pages[ p ].GetHoles() != b.pages[ p ].GetHoles() )
            return false;
    for ( size_t d=0; d<a.details.size(); ++d )
    {
        const TDefinition::CDetail& x = a.details[ d ];
        const TDefinition::CDetail& y = b.details[ d ];
        if ( x.GetName() != y.GetName() || x.GetGrassType() != y.GetGrassType() || x.GetDensity() != y.GetDensity() || x.GetResolution() != y.GetResolution() || x.GetMode() != y.GetMode() ||
             x.GetDensityScale() != y.GetDensityScale() || x.GetExtent( 0 ) != y.GetExtent( 0 ) || x.GetExtent( 1 ) != y.GetExtent( 1 ) || x.GetVisibleTo() != y.GetVisibleTo() )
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
            ASSERT_TRUE( 1 == back.pages[ 1 ].GetLayers().size() && back.pages[ 1 ].GetBlend().empty() );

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
            d.pages[ 0 ].GetLayers()[ 1 ] = 7;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "layer 7" ) >= 0 );

            d = MakeTerrain();
            d.pages[ 0 ].GetBlend().pop_back();
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "blend images" ) >= 0 );

            d = MakeTerrain();
            d.columns = 128;
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.pages.pop_back();
            ASSERT_FALSE( d.Validate( problem ) );
            d = MakeTerrain();
            d.pages[ 1 ].SetX( 0 );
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
            invalid.layers[ 0 ].SetBlend( "overlay" );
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
                const TDefinition::CLayer& layer = loaded.layers[ l ];
                ASSERT_TRUE( layer.GetBlend() == TDefinition::BlendWeight );
                ASSERT_TRUE( 0.0f == layer.GetRepeatZ() && 0.0f == layer.GetOffset( 0 ) && 0.0f == layer.GetOffset( 1 ) && 0.0f == layer.GetRotation() );
                ASSERT_TRUE( layer.GetSurface().IsNULLOrEmpty() );
                ASSERT_TRUE( 0.1f == layer.GetHeightTransition() );
            }
            ASSERT_TRUE( loaded.pages[ 0 ].GetHoles().IsNULLOrEmpty() );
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
            d.layers[ 1 ].SetBlend( "overlay" );
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "overlay" ) >= 0 );

            d = MakeTerrainV2();
            d.layers[ 2 ].SetHeightTransition( -0.1f );
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.layers[ 0 ].SetRepeatZ( -1.0f );
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.foliageFile = CORE::CString::Empty;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "foliage file" ) >= 0 );

            d = MakeTerrainV2();
            d.details[ 0 ].SetResolution( 0 );
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "resolution" ) >= 0 );

            d = MakeTerrainV2();
            d.details[ 0 ].SetGrassType( CORE::CString::Empty );
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.details[ 0 ].SetMode( "painted" );
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeTerrainV2();
            d.details[ 0 ].SetExtent( 1, 0.0f );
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
            d.pages[ 1 ].SetX( 2 );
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
            TDefinition::CGrassLink link;
            link.SetFoliage( "level/grass.gupfoliage.json" );
            link.SetGrassType( "GT_Meadow" );
            source.layers[ 0 ].GetGrass().push_back( link );
            TDefinition::CGrassMap map;
            map.SetGrass( link );
            map.GetPages().push_back( "level.terrain_grass_0.png" );
            map.GetPages().push_back( "layer:1" );
            map.GetPages().push_back( CORE::CString() );
            source.grassMaps.push_back( map );
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );

            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( 1 == back.layers[ 0 ].GetGrass().size() && link.GetFoliage() == back.layers[ 0 ].GetGrass()[ 0 ].GetFoliage() && link.GetGrassType() == back.layers[ 0 ].GetGrass()[ 0 ].GetGrassType() );
            ASSERT_TRUE( back.layers[ 1 ].GetGrass().empty() );
            ASSERT_TRUE( 1 == back.grassMaps.size() && link.GetGrassType() == back.grassMaps[ 0 ].GetGrass().GetGrassType() && link.GetFoliage() == back.grassMaps[ 0 ].GetGrass().GetFoliage() );
            ASSERT_TRUE( TDefinition::GrassModeWeight == back.grassMaps[ 0 ].GetMode() );
            ASSERT_TRUE( 3 == back.grassMaps[ 0 ].GetPages().size() && "layer:1" == back.grassMaps[ 0 ].GetPages()[ 1 ] && back.grassMaps[ 0 ].GetPages()[ 2 ].IsNULLOrEmpty() );
            ASSERT_TRUE( "level.terrain_grass_0.png" == back.grassMaps[ 0 ].GetPages()[ 0 ] );

            // the copy and the clone keep them
            CORE::CICloneable* clone = source.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone && 1 == static_cast< TDefinition* >( clone )->grassMaps.size() && 1 == static_cast< TDefinition* >( clone )->layers[ 0 ].GetGrass().size() );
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
            source.pages[ 0 ].SetComposite( "hills_0_0_composite.png" );
            source.layers[ 0 ].GetGrassTypes().clear();
            source.layers[ 0 ].GetGrassTypes().push_back( "Meadow" );
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );
            const CORE::CDataNodeSerializableSettings settings;
            CORE::CDataNode document( "terrain", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( source.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( 0.4f == back.lod0ScreenSize && 1.5f == back.lod0Distribution && 2.5f == back.lodDistribution );
            ASSERT_TRUE( 2 == back.compositeTexelsPerQuad && "hills_0_0_composite.png" == back.pages[ 0 ].GetComposite() && back.pages[ 1 ].GetComposite().IsNULLOrEmpty() );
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
            ASSERT_TRUE( 1 == loaded.formatVersion && 3 == loaded.layers.size() && loaded.layers[ 0 ].GetBlend() == TDefinition::BlendWeight && loaded.details.empty() );
            ASSERT_TRUE( 0.0f == loaded.lod0ScreenSize && 0 == loaded.compositeTexelsPerQuad && loaded.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
            // the foliage file and the grass type names of the layers are version 1 members
            ASSERT_TRUE( "hills.gupfoliage.json" == loaded.foliageFile && 1 == loaded.layers[ 0 ].GetGrassTypes().size() && "Meadow" == loaded.layers[ 0 ].GetGrassTypes()[ 0 ] );
            features.clear();
            TDefinition onlyV1 = MakeTerrain();
            onlyV1.foliageFile = "hills.gupfoliage.json";
            onlyV1.layers[ 0 ].GetGrassTypes().push_back( "Meadow" );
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
