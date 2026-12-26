/*
 *  pluginglueOGRENEXT_TestApp: tests of the surfaces with layers and those that flow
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

#include <OgreCamera.h>
#include <OgreImage2.h>
#include <OgreLight.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorShadowNodeDef.h>
#include <OgreRenderSystem.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextDefinedTerrain.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#include "OgreNextPlugin_GucefTerrain_CTerrainLevelGrid.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#include "pluginglueOGRENEXT_COgreNextTerrainFactories.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H ? */

#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextTerrain.h"
#include "common/TestTerrainReference.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GRAPHTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

#define END_OF_RENDERER_TESTCASE \
        catch ( const Ogre::Exception& e ) \
        { \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Terrain tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE; \
        } \
        catch ( ... ) \
        { \
            ERRORHERE; \
        } \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::CIOgreNextTerrain             TTerrain;
typedef PLUGINGLUE::OGRENEXT::COgreNextDefinedTerrain       TDefinedTerrain;
typedef PLUGINGLUE::OGRENEXT::COgreNextTerrainFactories     TFactories;
typedef PLUGINGLUE::OGRENEXT::CTerrainCell                  TCell;
typedef PLUGINGLUE::OGRENEXT::CTerrainDefinition            TDefinition;
typedef PLUGINGLUE::OGRENEXT::CTerrainHeightField           TField;
typedef PLUGINGLUE::OGRENEXT::CTerrainLevelGrid             TGrid;
typedef GUCEF_OGRELINE_TEST_NAMESPACE::CTerrainReference                     TReference;
typedef Ogre::Vector3                                       TVector;

const char* const SceneNode = "Hills";
const char* const GraphFile = "layer.gupmatgraph.json";
const char* const TextureGraphFile = "textured.gupmatgraph.json";
const UInt32 PictureSize = TReference::PictureSize;

/** The resource group with the files of the reference terrain */
class CTerrainFiles
{
    public:

    CContentGroup group;

    CTerrainFiles( void )
        : group()
    {GUCEF_TRACE;

        const CORE::CString directory = MakeCleanTestDir( "terrainfiles" );
        if ( !TReference::WriteFiles( directory ) )
            return;
        // the group lists its files when one is added
        CORE::CString::StringSet filters;
        const char* const files[] = { "reference.r16", "reference_low.dds", "reference_high.dds", "reference_holes.dds" };
        for ( UInt32 f=0; f<4; ++f )
            Copy( directory, files[ f ] );
        for ( UInt32 l=0; l<4; ++l )
        {
            Copy( directory, "reference_colour" + CORE::ToString( l ) + ".dds" );
            for ( UInt32 p=0; p<4 && l>0; ++p )
                Copy( directory, "reference_weight" + CORE::ToString( l ) + "_" + CORE::ToString( p % 2 ) + "_" + CORE::ToString( p / 2 ) + ".dds" );
        }
    }

    /** A terrain of 512 by 512 quads with hills and ridges, which has several levels of detail */
    void AddWide( TDefinition& definition ) const
    {GUCEF_TRACE;

        CORE::CDynamicBuffer heights;
        heights.SetDataSize( 513 * 513 * 2 );
        for ( UInt32 z=0; z<513; ++z )
            for ( UInt32 x=0; x<513; ++x )
            {
                const Float32 column = (Float32) x, row = (Float32) z;
                const Float32 share = 0.5f + 0.25f * sinf( column * 0.021f ) * cosf( row * 0.017f ) + 0.12f * fabsf( sinf( column * 0.09f + row * 0.05f ) ) + 0.03f * sinf( column * 0.7f ) * sinf( row * 0.6f );
                const UInt32 value = (UInt32) ( share * 65535.0f );
                heights.AsType< UInt8 >( ( z * 513 + x ) * 2 ) = (UInt8) value;
                heights.AsType< UInt8 >( ( z * 513 + x ) * 2 + 1 ) = (UInt8) ( value >> 8 );
            }
        group.AddFile( "wide.r16", heights );
        TReference::GetDefinition( definition );
        definition.name = "wide";
        definition.heightFile = "wide.r16";
        definition.pageQuads = 512;
        definition.pagesX = definition.pagesZ = 1;
        definition.columns = definition.rows = 513;
        definition.heightScale = 60.0f / 65535.0f;
        definition.layers.resize( 1 );
        definition.pages.resize( 1 );
        definition.pages[ 0 ].GetLayers().assign( 1, 0 );
        definition.pages[ 0 ].GetBlend().clear();
        definition.pages[ 0 ].SetHoles( "" );
    }

    private:

    void Copy( const CORE::CString& directory, const CORE::CString& name )
    {GUCEF_TRACE;

        CORE::CDynamicBuffer content;
        CORE::CString path = directory;
        CORE::AppendToPath( path, name );
        if ( content.LoadContentFromFile( path ) )
            group.AddFile( name.C_String(), content );
    }
};

/** Looks at the terrain as the reference picture does */
void
PlaceCamera( Ogre::Camera& camera )
{GUCEF_TRACE;

    camera.setFarClipDistance( 1000.0f );
    camera.setPosition( TReference::Eye[ 0 ], TReference::Eye[ 1 ], TReference::Eye[ 2 ] );
    camera.lookAt( TReference::Target[ 0 ], TReference::Target[ 1 ], TReference::Target[ 2 ] );
}

/** White light from everywhere, so that a surface has its colour */
void
SetWhiteLight( CMaterialTestScene& scene )
{GUCEF_TRACE;

    // a surface sends the share 1 / pi of it to the eye
    const Ogre::ColourValue light = Ogre::ColourValue::White * Ogre::Math::PI;
    scene.GetSceneManager()->setAmbientLight( light, light, TVector::UNIT_Y );
}

/** Nothing that the terrain of Ogre 1.x does not have */
void
MakePlain( TDefinedTerrain& terrain )
{GUCEF_TRACE;

    terrain.GetTerrain().GetMaterial().SetVariation( 0.0f, 1.0f );
    terrain.GetTerrain().GetMaterial().SetFarPictures( 0.0f, 1.0f, 1.0f );
    terrain.GetTerrain().GetMaterial().SetSteepPictures( 0.0f, 0.0f );
    terrain.GetTerrain().GetMaterial().SetSpecular( 0.0f );
    terrain.GetTerrain().GetMaterial().Apply();
}

CORE::CString
GetKinds( const Ogre::Image2& picture )
{GUCEF_TRACE;

    CORE::CString kinds;
    for ( UInt32 y=0; y<PictureSize; ++y )
        for ( UInt32 x=0; x<PictureSize; ++x )
        {
            const UInt8* const texel = static_cast< const UInt8* >( picture.getData( 0 ).at( x, y, 0 ) );
            const Int32 colour[ 3 ] = { texel[ 0 ], texel[ 1 ], texel[ 2 ] };
            kinds += TReference::GetKind( colour );
        }
    return kinds;
}

UInt32
CountKind( const CORE::CString& kinds, char kind )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 p=0; p<kinds.Length(); ++p )
        count += kind == kinds.C_String()[ p ] ? 1 : 0;
    return count;
}

/** The mean of the channels of a picture */
Float32
GetBrightness( const Ogre::Image2& picture )
{GUCEF_TRACE;

    Float32 sum = 0.0f;
    for ( UInt32 y=0; y<picture.getHeight(); ++y )
        for ( UInt32 x=0; x<picture.getWidth(); ++x )
            for ( UInt32 c=0; c<3; ++c )
                sum += (Float32) static_cast< const UInt8* >( picture.getData( 0 ).at( x, y, 0 ) )[ c ];
    return sum / (Float32) ( picture.getWidth() * picture.getHeight() * 3 );
}

/** Writes a graph into the group */
bool
AddGraph( const CContentGroup& group, const char* name, const TGraph& graph )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !graph.Serialize( document ) || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( &buffer, false );
    if ( !codec->StoreDataTree( &document, &access ) )
        return false;
    group.AddFile( name, buffer );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestLevelGrid( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the cells of the levels of detail cover each quad once and neighbours are one level apart" )
        try
        {
            const UInt32 columns = 700, rows = 300;
            TGrid grid;
            grid.SetSize( columns, rows );
            const Float32 places[][ 3 ] = { { 350.0f, 150.0f, 2.0f }, { 0.3f, 0.2f, 0.0f }, { 699.0f, 10.5f, 30.0f }, { -90.0f, 400.0f, 5.0f }, { 333.3f, 222.2f, 900.0f } };
            for ( UInt32 p=0; p<5; ++p )
            {
                TGrid::TCellVector cells;
                grid.Select( places[ p ][ 0 ], places[ p ][ 1 ], places[ p ][ 2 ], cells );
                GUCEF::vector< Int32 > levels( (size_t) columns * rows, -1 );
                bool isCoveredOnce = !cells.empty();
                for ( size_t c=0; c<cells.size(); ++c )
                {
                    const Int32 size = (Int32) TGrid::GetCellSize( cells[ c ].GetLevel() );
                    for ( Int32 z=(Int32) cells[ c ].GetZ(); z<(Int32) cells[ c ].GetZ()+size; ++z )
                        for ( Int32 x=(Int32) cells[ c ].GetX(); x<(Int32) cells[ c ].GetX()+size; ++x )
                        {
                            if ( x < 0 || z < 0 || x >= (Int32) columns || z >= (Int32) rows )
                                continue;
                            Int32& level = levels[ (size_t) z * columns + x ];
                            isCoveredOnce = isCoveredOnce && level < 0;
                            level = (Int32) cells[ c ].GetLevel();
                        }
                }
                bool isEven = true;
                for ( UInt32 z=0; z<rows; ++z )
                    for ( UInt32 x=0; x<columns; ++x )
                    {
                        const Int32 level = levels[ (size_t) z * columns + x ];
                        isCoveredOnce = isCoveredOnce && level >= 0;
                        isEven = isEven && ( 0 == x || abs( level - levels[ (size_t) z * columns + x - 1 ] ) <= 1 ) && ( 0 == z || abs( level - levels[ (size_t) ( z - 1 ) * columns + x ] ) <= 1 );
                    }
                ASSERT_TRUE( isCoveredOnce );
                ASSERT_TRUE( isEven );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestHeightField( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the heights, normals and bounds of a height field" )
        try
        {
            // a slope of 1 metre along x for each quad of 2 metres
            TField field;
            TField::THeightVector heights;
            for ( UInt32 z=0; z<33; ++z )
                for ( UInt32 x=0; x<65; ++x )
                    heights.push_back( (UInt16) ( x * 1000 ) );
            ASSERT_TRUE( field.Set( 65, 33, heights ) );
            ASSERT_FALSE( TField().Set( 65, 33, heights ) );
            field.SetPlace( 10.0f, 5.0f, 20.0f, 65.535f, 2.0f );
            ASSERT_TRUE( fabsf( field.GetHeightAt( 10.0f + 13.0f, 30.0f ) - 11.5f ) < 0.001f );
            ASSERT_TRUE( field.IsInside( 137.9f, 83.9f ) && !field.IsInside( 138.1f, 30.0f ) && !field.IsInside( 9.0f, 30.0f ) );
            Float32 normal[ 3 ], low = 0.0f, high = 0.0f;
            field.GetNormal( 20, 10, normal );
            ASSERT_TRUE( fabsf( normal[ 0 ] / normal[ 1 ] + 0.5f ) < 0.001f && fabsf( normal[ 2 ] ) < 0.001f );
            field.GetBounds( low, high );
            ASSERT_TRUE( fabsf( low - 5.0f ) < 0.001f && fabsf( high - 69.0f ) < 0.001f );
            field.Clear();
            ASSERT_TRUE( field.IsEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestReference( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the hills, layers, blends and holes are where the terrain of Ogre 1.x has them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            {
                CMaterialTestScene scene( false, GUCEF_NULL, PictureSize );
                PlaceCamera( *scene.GetCamera() );
                SetWhiteLight( scene );
                TDefinition definition;
                TReference::GetDefinition( definition );
                CORE::CString problem;
                TDefinedTerrain terrain;
                const bool isCreated = terrain.Create( *scene.GetSceneManager(), definition, CContentGroup::GetName(), TVector::ZERO, problem );
                if ( !isCreated )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": " << problem );
                ASSERT_TRUE( isCreated && terrain.GetProblems().empty() && terrain.GetName() == "reference" );
                MakePlain( terrain );
                terrain.Update( *scene.GetCamera() );
                scene.Draw();
                SaveMaterialTestPicture( CORE::CString( "Terrain_reference_" ) + renderer, scene.GetPicture() );
                const CORE::CString kinds = GetKinds( scene.GetPicture() );
                Float32 mixed = 0.0f;
                const Float32 different = TReference::Compare( kinds, mixed );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": the share " << different << " of the reference picture is different, " << mixed << " is mixed:" << TReference::GetRows( kinds ) );
                ASSERT_TRUE( different < 0.015f && mixed < 0.35f );

                // the heights of the vertices, and the hole and the borders
                Float32 height = 0.0f;
                ASSERT_TRUE( terrain.GetHeight( 20.0f, 41.0f, height ) && fabsf( height - TReference::GetHeight( 20, 41 ) ) < 0.01f );
                ASSERT_TRUE( !terrain.GetHeight( 32.0f + 13.5f, 32.0f + 11.5f, height ) && !terrain.GetHeight( -1.0f, 10.0f, height ) && !terrain.GetHeight( 10.0f, 65.0f, height ) );
                TVector lowest, highest;
                terrain.GetBounds( lowest, highest );
                ASSERT_TRUE( lowest.x == 0.0f && highest.z == 64.0f && lowest.y >= 0.0f && highest.y <= 24.0f && highest.y > lowest.y + 10.0f );

                terrain.SetVisible( false );
                scene.Draw();
                ASSERT_TRUE( PictureSize * PictureSize == CountKind( GetKinds( scene.GetPicture() ), '.' ) );
                terrain.SetVisible( true );
                terrain.Update( *scene.GetCamera() );

                ASSERT_TRUE( CountKind( kinds, '.' ) > 0 );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefTerrainWeights" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestGraphLayers( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: material graphs make layers, with textures, places in the terrain and parameter collections, beside layers with pictures" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            ASSERT_TRUE( LoadJsonCodec() );
            {
                // green where the terrain has x < 32, blue beyond: the second set of coordinates is the place in metres
                TGraph graph;
                graph.name = "layer";
                const Int32 share = Op( graph, "saturate", Op( graph, "sub", Swizzle( graph, Input( graph, "texCoord", "set", "1" ), "x" ), Constant( graph, 32.0f ) ) );
                graph.outputs[ "baseColor" ] = Op( graph, "lerp", Constant( graph, 0.0f, 0.6f, 0.0f ), Constant( graph, 0.0f, 0.0f, 0.8f ), share );
                graph.outputs[ "roughness" ] = Constant( graph, 1.0f );
                ASSERT_TRUE( AddGraph( files.group, GraphFile, graph ) );
                TGraph textured;
                textured.name = "textured";
                textured.AddTexture( "Red", "2d", true );
                CORE::CDataNode* const texture = textured.textures.GetLastChild();
                ASSERT_TRUE( GUCEF_NULL != texture );
                texture->SetAttribute( "default", "reference_colour0.dds" );
                textured.outputs[ "baseColor" ] = Swizzle( textured, Op( textured, "sample2d", textured.AddTextureNode( "Red" ), Input( textured, "texCoord", "set", "0" ) ), "xyz" );
                textured.outputs[ "roughness" ] = Constant( textured, 1.0f );
                ASSERT_TRUE( AddGraph( files.group, TextureGraphFile, textured ) );

                CMaterialTestScene scene( false, GUCEF_NULL, PictureSize );
                scene.GetCamera()->setFarClipDistance( 1000.0f );
                scene.GetCamera()->setPosition( 32.0f, 70.0f, 32.0f );
                scene.GetCamera()->lookAt( 32.0f, 0.0f, 31.9f );
                SetWhiteLight( scene );
                for ( UInt32 way=0; way<3; ++way )
                {
                    // all layers with one graph, one layer with a texture beside pictures, and a graph that is not there
                    TDefinition definition;
                    TReference::GetDefinition( definition );
                    for ( size_t p=0; p<definition.pages.size(); ++p )
                    {
                        definition.pages[ p ].SetHoles( "" );
                        definition.pages[ p ].GetLayers().assign( 1, 0 );
                        definition.pages[ p ].GetBlend().clear();
                    }
                    definition.layers.resize( 1 == way ? 2 : 1 );
                    definition.layers[ 0 ].SetMaterialGraph( 0 == way ? GraphFile : ( 1 == way ? TextureGraphFile : "gone.gupmatgraph.json" ) );
                    if ( 1 == way )
                        definition.pages[ 0 ].GetLayers()[ 0 ] = 1;
                    CORE::CString problem;
                    TDefinedTerrain terrain;
                    const bool isCreated = terrain.Create( *scene.GetSceneManager(), definition, CContentGroup::GetName(), TVector::ZERO, problem );
                    for ( size_t p=0; p<terrain.GetProblems().size(); ++p )
                        problem += " " + terrain.GetProblems()[ p ];
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": way " << way << " of the graphs: " << problem );
                    ASSERT_TRUE( isCreated && ( 2 == way ? 1 : 0 ) == terrain.GetProblems().size() && ( 2 == way ? 0 : 1 ) == terrain.GetGraphCount() );
                    if ( !isCreated )
                        continue;
                    MakePlain( terrain );
                    terrain.Update( *scene.GetCamera() );
                    Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
                    scene.Draw();
                    SaveMaterialTestPicture( CORE::CString( "Terrain_graph" ) + CORE::ToString( way ) + "_" + renderer, scene.GetPicture() );
                    const UInt8* const left = static_cast< const UInt8* >( scene.GetPicture().getData( 0 ).at( 20, 20, 0 ) );
                    const UInt8* const right = static_cast< const UInt8* >( scene.GetPicture().getData( 0 ).at( 44, 20, 0 ) );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": way " << way << " of the graphs: " << (UInt32) left[ 0 ] << " " << (UInt32) left[ 1 ] << " " << (UInt32) left[ 2 ] << ", " <<
                                                      (UInt32) right[ 0 ] << " " << (UInt32) right[ 1 ] << " " << (UInt32) right[ 2 ] );
                    if ( 0 == way )
                        ASSERT_TRUE( abs( left[ 1 ] - 153 ) <= 6 && left[ 2 ] < 4 && right[ 1 ] < 4 && abs( right[ 2 ] - 204 ) <= 6 );
                    if ( 1 == way )
                        ASSERT_TRUE( left[ 0 ] < 10 && left[ 1 ] > 100 && right[ 0 ] > 150 && right[ 1 ] < 10 );
                    if ( 2 == way )
                        ASSERT_TRUE( left[ 0 ] > 150 && right[ 0 ] > 150 );
                }
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefTerrainGraphLayer" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestGroundShadow( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the ground shadows itself and what stands in its shadow, as long as the light is there" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            {
                CMaterialTestScene scene( false, GUCEF_NULL, PictureSize );
                PlaceCamera( *scene.GetCamera() );
                Ogre::Light* const light = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 1.0f, -0.25f, 0.2f ), Ogre::Math::PI * 2.0f );
                TDefinition definition;
                TReference::GetDefinition( definition );
                definition.castShadows = true;
                for ( size_t p=0; p<definition.pages.size(); ++p )
                    definition.pages[ p ].SetHoles( "" );
                CORE::CString problem;
                TDefinedTerrain terrain;
                ASSERT_TRUE( terrain.Create( *scene.GetSceneManager(), definition, CContentGroup::GetName(), TVector::ZERO, problem ) );
                MakePlain( terrain );
                if ( !terrain.GetShadow().IsCreated() )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": there is no shadow of the ground on this system" );
                }
                else
                {
                    terrain.Update( *scene.GetCamera() );
                    scene.Draw();
                    SaveMaterialTestPicture( CORE::CString( "Terrain_shadow_" ) + renderer, scene.GetPicture() );
                    const Float32 shadowed = GetBrightness( scene.GetPicture() );
                    terrain.GetShadow().SetActive( false );
                    scene.Draw();
                    const Float32 lit = GetBrightness( scene.GetPicture() );
                    // a light from above has no shadows here
                    terrain.GetShadow().SetActive( true );
                    light->setDirection( TVector::NEGATIVE_UNIT_Y );
                    terrain.Update( *scene.GetCamera() );
                    scene.Draw();
                    const Float32 above = GetBrightness( scene.GetPicture() );
                    terrain.GetShadow().SetActive( false );
                    scene.Draw();
                    const Float32 aboveLit = GetBrightness( scene.GetPicture() );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": the brightness with the shadow of the ground is " << shadowed << ", without it " << lit << ", with light from above " << above << " and " << aboveLit );
                    ASSERT_TRUE( shadowed < lit * 0.9f && shadowed > lit * 0.2f && fabsf( above - aboveLit ) < aboveLit * 0.02f );
                    terrain.GetShadow().SetActive( true );
                    scene.Draw();
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestShadowMapOffset( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the shadow maps are read at an offset along the normals of the ground" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            {
                CMaterialTestScene scene( true, GUCEF_NULL, PictureSize );
                PlaceCamera( *scene.GetCamera() );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 1.0f, -0.25f, 0.2f ), Ogre::Math::PI * 2.0f );
                TDefinition definition;
                TReference::GetDefinition( definition );
                definition.castShadows = true;
                CORE::CString problem;
                TDefinedTerrain terrain;
                ASSERT_TRUE( terrain.Create( *scene.GetSceneManager(), definition, CContentGroup::GetName(), TVector::ZERO, problem ) );
                MakePlain( terrain );
                if ( terrain.GetShadow().IsCreated() )
                    terrain.GetShadow().SetActive( false );
                terrain.GetTerrain().SetCastShadows( true );
                terrain.Update( *scene.GetCamera() );
                Ogre::CompositorShadowNodeDef* const node = Ogre::Root::getSingleton().getCompositorManager2()->getShadowNodeDefinitionNonConst( "pluginglueOGRENEXT_TestApp/MaterialShadowNode" );
                Ogre::ShadowTextureDefinition* const map = node->getShadowTextureDefinitionNonConst( 0 );
                const float usual = map->normalOffsetBias;
                Float32 brightness[ 3 ];
                // the shadow map fits around what the frame before has seen
                scene.Draw();
                for ( UInt32 i=0; i<3; ++i )
                {
                    map->normalOffsetBias = 1 == i ? usual * 40.0f : 0.0f;
                    scene.Draw();
                    SaveMaterialTestPicture( CORE::CString( 1 == i ? "Terrain_offset_" : "Terrain_no_offset_" ) + renderer, scene.GetPicture() );
                    brightness[ i ] = GetBrightness( scene.GetPicture() );
                }
                map->normalOffsetBias = usual;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": the brightness without an offset of the shadow maps is " << brightness[ 0 ] << " and " << brightness[ 2 ] << ", with a large one " << brightness[ 1 ] );
                ASSERT_TRUE( fabsf( brightness[ 0 ] - brightness[ 2 ] ) < 0.01f );
                ASSERT_TRUE( fabsf( brightness[ 1 ] - brightness[ 0 ] ) > 1.0f );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestNoSteps( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the ground has no cracks, and does not jump when the levels of detail move with the camera" )
        try
        {
            CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            {
                CMaterialTestScene scene( false, GUCEF_NULL, PictureSize );
                Ogre::Camera& camera = *scene.GetCamera();
                camera.setFarClipDistance( 2000.0f );
                SetWhiteLight( scene );
                TDefinition definition;
                files.AddWide( definition );
                CORE::CString problem;
                TDefinedTerrain terrain;
                const bool isCreated = terrain.Create( *scene.GetSceneManager(), definition, CContentGroup::GetName(), TVector::ZERO, problem );
                if ( !isCreated )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": " << problem );
                ASSERT_TRUE( isCreated );
                terrain.GetTerrain().SetRingFactor( 1 );
                MakePlain( terrain );

                // from above there is ground at each pixel, whichever cells are there
                UInt32 cracks = 0, mostCells = 0;
                for ( UInt32 p=0; p<24; ++p )
                {
                    camera.setPosition( TVector( 130.0f + 11.3f * (Ogre::Real) p, 200.0f, 380.0f - 9.7f * (Ogre::Real) p ) );
                    camera.setDirection( TVector( 0.001f, -1.0f, 0.001f ) );
                    terrain.Update( camera );
                    scene.Draw();
                    cracks += CountKind( GetKinds( scene.GetPicture() ), '.' );
                    mostCells = terrain.GetTerrain().GetCellCount() > mostCells ? terrain.GetTerrain().GetCellCount() : mostCells;
                }

                // the levels follow another camera than the one that draws, step by step over some cells
                scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue::Black, Ogre::ColourValue::Black, TVector::UNIT_Y );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.6f, -0.6f, 0.2f ), Ogre::Math::PI * 2.0f );
                camera.setPosition( TVector( 256.0f, 110.0f, 400.0f ) );
                camera.lookAt( TVector( 256.0f, 20.0f, 200.0f ) );
                Ogre::Camera* const other = scene.GetSceneManager()->createCamera( "TerrainTestLevels" );
                Ogre::Image2 before;
                Float32 largest = 0.0f, sum = 0.0f;
                const UInt32 steps = 60;
                for ( UInt32 s=0; s<steps; ++s )
                {
                    other->setPosition( TVector( 200.0f + 2.0f * (Ogre::Real) s, 60.0f, 250.0f ) );
                    terrain.Update( *other );
                    scene.Draw();
                    Float32 mean = 0.0f;
                    if ( s > 0 )
                    {
                        CompareMaterialTestPictures( before, scene.GetPicture(), 8, mean );
                        largest = mean > largest ? mean : largest;
                        sum += mean;
                    }
                    else
                        SaveMaterialTestPicture( CORE::CString( "Terrain_wide_" ) + renderer, scene.GetPicture() );
                    before = scene.GetPicture();
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Terrain tests on " << renderer << ": " << cracks << " pixels without ground from above, up to " << mostCells << " cells, a step of the levels changes the channels by " <<
                                                  largest << " at most in the mean and by " << sum / (Float32) ( steps - 1 ) << " in the mean" );
                ASSERT_TRUE( 0 == cracks && mostCells > 8 && sum > 0.0f && largest < 1.0f );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTerrainOfScene( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Terrain: the scene binder makes the terrains that nodes name, and tells what it leaves out" )
        try
        {
            CMaterialTestPbs::Register( true );
            CTerrainFiles files;
            ASSERT_TRUE( LoadJsonCodec() );
            files.group.AddText( "hills.scene.gucef.json", "{ \"version\" : 1, \"nodes\" : { \"Hills\" : { \"userData\" : { \"terrain\" : \"hills.gupterrain.json\", \"terrainOffsetX\" : -4 } }, "
                                                           "\"Lost\" : { \"userData\" : { \"terrain\" : \"gone.gupterrain.json\" } } } }" );
            TDefinition definition;
            TReference::GetDefinition( definition );
            CORE::CDynamicBuffer buffer;
            {
                CORE::CDataNode document;
                CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
                CORE::CDynamicBufferAccess access( &buffer, false );
                ASSERT_TRUE( definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && codec->StoreDataTree( &document, &access ) );
            }
            files.group.AddFile( "hills.gupterrain.json", buffer );
            {
                CMaterialTestScene scene( false, GUCEF_NULL, PictureSize );
                PlaceCamera( *scene.GetCamera() );
                scene.GetCamera()->setPosition( scene.GetCamera()->getPosition() + TVector( 6.0f, 1.0f, 0.0f ) );
                SetWhiteLight( scene );
                Ogre::SceneNode& root = *scene.GetSceneManager()->getRootSceneNode();
                root.createChildSceneNode( Ogre::SCENE_DYNAMIC, TVector( 10.0f, 1.0f, 0.0f ) )->setName( SceneNode );
                root.createChildSceneNode( Ogre::SCENE_DYNAMIC )->setName( "Lost" );
                ASSERT_TRUE( GUCEF_NULL != TFactories::Get() );
                PLUGINGLUE::OGRENEXT::COgreNextSceneBinder binder;
                ASSERT_TRUE( binder.Load( "hills.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                binder.Apply( *scene.GetSceneManager(), root, GUCEF_NULL, GUCEF_NULL );
                ASSERT_TRUE( 1 == binder.GetTerrainCount() && 1 == binder.GetTerrainProblems().size() && 1 == binder.GetProblems().size() );
                TTerrain* const terrain = binder.GetTerrain( 0 );
                Float32 height = 0.0f;
                ASSERT_TRUE( GUCEF_NULL != terrain && GUCEF_NULL == binder.GetTerrain( 1 ) && terrain->GetHeight( 6.0f + 20.0f, 41.0f, height ) && fabsf( height - 1.0f - TReference::GetHeight( 20, 41 ) ) < 0.01f );
                ASSERT_TRUE( GUCEF_NULL != binder.GetTerrainNode( 0 ) && SceneNode == binder.GetTerrainNode( 0 )->getName() );
                binder.Update( scene.GetCamera(), 0.1f );
                scene.Draw();
                const CORE::CString kinds = GetKinds( scene.GetPicture() );
                ASSERT_TRUE( CountKind( kinds, 'R' ) > 200 && CountKind( kinds, 'G' ) > 200 );
                binder.Clear();
                scene.Draw();
                ASSERT_TRUE( 0 == binder.GetTerrainCount() && PictureSize * PictureSize == CountKind( GetKinds( scene.GetPicture() ), '.' ) );

                binder.Enable( PLUGINGLUE::OGRENEXT::COgreNextSceneBinder::FEATURE_TERRAINS, false );
                ASSERT_TRUE( binder.Load( "hills.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                binder.Apply( *scene.GetSceneManager(), root, GUCEF_NULL, GUCEF_NULL );
                ASSERT_TRUE( 0 == binder.GetTerrainCount() && binder.GetProblems().empty() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTerrainOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestReference( renderer );
    TestGraphLayers( renderer );
    TestGroundShadow( renderer );
    TestShadowMapOffset( renderer );
    TestNoSteps( renderer );
    TestTerrainOfScene( renderer );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextTerrainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Terrain" );
    TestLevelGrid();
    TestHeightField();
    RunOnMaterialTestRenderers( "Terrain tests", TestTerrainOnRenderer );
}

/*-------------------------------------------------------------------------*/
