/*
 *  pluginglueOGRE_TestApp: Tests of the terrain as meshes: tile indices, skirts, levels of detail, composite pages and the built tiles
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

#include <stdlib.h>
#include <math.h>
#include <exception>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreException.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
#include "pluginglueOGRE_CTerrainMeshBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H ? */

#include "TestTerrainMeshBuilder.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef PLUGINGLUE::OGRE::CTerrainMeshBuilder   TBuilder;
typedef PLUGINGLUE::OGRE::CTerrainDefinition    TDefinition;

const char* const OgrePluginGroup = "ogremeshterraintests";
const char* const MeshGroup = "pluginglueOGRE_TestApp.MeshTerrainTests";
const char* const QuadMaterial = "pluginglueOGRE_TestApp/MeshTerrainQuad";
const char* const QuadMesh = "pluginglueOGRE_TestApp/MeshTerrainQuad.mesh";

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-4f )
{
    return fabsf( a - b ) <= tolerance;
}

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/** 2 x 1 pages of 8 quads of 2 metres (16 metres a page); two layers: the first page blends none of the second layer, the second page all of it */
TDefinition
MakeTerrain( void )
{GUCEF_TRACE;

    TDefinition d;
    d.name = "MeshHill";
    d.heightFile = "mesh.r16";
    d.columns = 17;
    d.rows = 9;
    d.heightScale = 0.5f;
    d.heightBias = 3.0f;
    d.spacing = 2.0f;
    d.pageQuads = 8;
    d.pagesX = 2;
    d.pagesZ = 1;
    const char* names[ 2 ] = { "red", "green" };
    for ( UInt32 l=0; l<2; ++l )
    {
        TDefinition::CLayer layer;
        layer.SetName( names[ l ] );
        layer.SetAlbedoSpecular( CORE::CString( names[ l ] ) + "_as.png" );
        layer.SetNormalHeight( CORE::CString( names[ l ] ) + "_nh.png" );
        layer.SetRepeat( 4.0f );
        d.layers.push_back( layer );
    }
    for ( UInt32 x=0; x<2; ++x )
    {
        TDefinition::CPage page;
        page.SetX( x );
        page.SetZ( 0 );
        page.GetLayers().push_back( 0 );
        page.GetLayers().push_back( 1 );
        page.GetBlend().push_back( 0 == x ? "none.png" : "all.png" );
        d.pages.push_back( page );
    }
    return d;
}

/** red_as.png is (200, 0, 0), green_as.png is (0, 120, 0), the normal pictures have no height */
bool
ReadColour( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem )
{GUCEF_TRACE;

    if ( "composite.png" == name || "composite_small.png" == name )
    {
        // a cooked composite picture of a page of 8 quads: 2 texels a quad, or 1 (too small for 2)
        width = height = "composite.png" == name ? 16 : 8;
        rgba.assign( (size_t) width * height * 4, 0 );
        for ( size_t i=0; i<(size_t) width * height; ++i )
        {
            rgba[ i * 4 + 2 ] = 200;
            rgba[ i * 4 + 3 ] = 255;
        }
        return true;
    }
    width = height = 4;
    rgba.assign( 4 * 4 * 4, 0 );
    for ( UInt32 i=0; i<16; ++i )
    {
        rgba[ i * 4 + 3 ] = 255;
        if ( "red_as.png" == name )
            rgba[ i * 4 ] = 200;
        else if ( "green_as.png" == name )
            rgba[ i * 4 + 1 ] = 120;
        else if ( "red_nh.png" != name && "green_nh.png" != name )
        {
            problem = "no such picture " + name;
            return false;
        }
    }
    return true;
}

bool
ReadGrey( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    size = 9;
    if ( "none.png" == name )
        bytes.assign( 81, 0 );
    else if ( "all.png" == name )
        bytes.assign( 81, 255 );
    else if ( "faint.png" == name )
    {
        bytes.assign( 81, 0 );
        bytes[ 0 ] = bytes[ 1 ] = bytes[ 9 ] = bytes[ 10 ] = 200;
    }
    else if ( "holes.png" == name )
    {
        bytes.assign( 81, 0 );
        bytes[ 0 ] = bytes[ 1 ] = bytes[ 9 ] = bytes[ 10 ] = 255;
    }
    else
    {
        problem = "no such picture " + name;
        return false;
    }
    return true;
}

TBuilder::SOptions
MakeOptions( void )
{
    TBuilder::SOptions options;
    options.tileQuads = 4;
    options.lodCount = 3;
    options.colourReader = &ReadColour;
    options.greyReader = &ReadGrey;
    options.lighting = false;
    return options;
}

GUCEF::vector< UInt16 >
Ramp( const TDefinition& d )
{
    GUCEF::vector< UInt16 > samples( (size_t) d.columns * d.rows );
    for ( UInt32 r=0; r<d.rows; ++r )
        for ( UInt32 c=0; c<d.columns; ++c )
            samples[ r * d.columns + c ] = (UInt16) ( c * 3 + r );
    return samples;
}

/*-------------------------------------------------------------------------*/

void
TestIndices( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: the triangles of a tile at its levels of detail, with holes and with the skirt" )
        try
        {
            GUCEF::vector< UInt32 > indices;
            TBuilder::BuildTileIndices( 4, 1, GUCEF_NULL, indices );
            ASSERT_TRUE( 32 * 3 == indices.size() );
            TBuilder::BuildTileIndices( 4, 2, GUCEF_NULL, indices );
            ASSERT_TRUE( 8 * 3 == indices.size() );
            TBuilder::BuildTileIndices( 4, 4, GUCEF_NULL, indices );
            ASSERT_TRUE( 2 * 3 == indices.size() );
            TBuilder::BuildTileIndices( 4, 8, GUCEF_NULL, indices );     // clamped to the tile
            ASSERT_TRUE( 2 * 3 == indices.size() );
            // the faces point up: the first triangle of the first quad, (0,0) (0,1) (1,0)
            TBuilder::BuildTileIndices( 4, 1, GUCEF_NULL, indices );
            ASSERT_TRUE( 0 == indices[ 0 ] && 5 == indices[ 1 ] && 1 == indices[ 2 ] );

            // a hole at the 4 corners of one quad removes 2 triangles, at 3 corners none
            GUCEF::vector< UInt8 > holes( 25, 0 );
            holes[ 0 ] = holes[ 1 ] = holes[ 5 ] = holes[ 6 ] = 1;
            TBuilder::BuildTileIndices( 4, 1, &holes[ 0 ], indices );
            ASSERT_TRUE( 30 * 3 == indices.size() );
            holes[ 6 ] = 0;
            TBuilder::BuildTileIndices( 4, 1, &holes[ 0 ], indices );
            ASSERT_TRUE( 32 * 3 == indices.size() );
            GUCEF::vector< UInt8 > quads( 16, 0 );
            quads[ 0 ] = quads[ 1 ] = quads[ 4 ] = quads[ 5 ] = 1;
            TBuilder::BuildTileIndicesPerQuad( 4, 1, &quads[ 0 ], indices );
            ASSERT_TRUE( 24 * 3 == indices.size() );
            TBuilder::BuildTileIndicesPerQuad( 4, 2, &quads[ 0 ], indices );        // the coarse quad (0,0) is all hole
            ASSERT_TRUE( 6 * 3 == indices.size() );

            // the skirt: 2 triangles per border quad, on the vertices 25 .. 44
            GUCEF::vector< UInt32 > skirt;
            TBuilder::BuildSkirtIndices( 4, 1, skirt );
            ASSERT_TRUE( 4 * 4 * 2 * 3 == skirt.size() );
            TBuilder::BuildSkirtIndices( 4, 2, skirt );
            ASSERT_TRUE( 4 * 2 * 2 * 3 == skirt.size() );
            for ( size_t i=0; i<skirt.size(); ++i )
                ASSERT_TRUE( skirt[ i ] < 25 + 4 * 5 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestVerticesAndLod( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: the vertices of a tile hold the heights of the samples with scale and bias, the skirt hangs below the border, the level of detail never rises with a falling size" )
        try
        {
            const TDefinition d = MakeTerrain();
            const GUCEF::vector< UInt16 > samples = Ramp( d );
            GUCEF::vector< Float32 > vertices;
            // the tile (1, 0) of the page (1, 0): columns 12 .. 16, rows 0 .. 4
            TBuilder::BuildTileVertices( d, samples, 1, 0, 1, 0, 4, 2.0f, vertices );
            ASSERT_TRUE( ( 25 + 4 * 5 ) * 8 == vertices.size() );
            for ( UInt32 j=0; j<5; ++j )
                for ( UInt32 i=0; i<5; ++i )
                {
                    const Float32* v = &vertices[ ( j * 5 + i ) * 8 ];
                    ASSERT_TRUE( Near( v[ 0 ], (Float32) ( 12 + i ) * 2.0f ) && Near( v[ 2 ], (Float32) j * 2.0f ) );
                    ASSERT_TRUE( Near( v[ 1 ], 3.0f + 0.5f * (Float32) ( ( 12 + i ) * 3 + j ) ) );
                    ASSERT_TRUE( Near( v[ 6 ], (Float32) ( 4 + i ) / 8.0f ) && Near( v[ 7 ], (Float32) j / 8.0f ) );
                }
            // the first skirt vertex is the vertex 0 two metres lower
            ASSERT_TRUE( Near( vertices[ 25 * 8 + 1 ], vertices[ 1 ] - 2.0f ) && Near( vertices[ 25 * 8 ], vertices[ 0 ] ) );
            // the normal of a plane that rises 0.75 per metre along x and 0.25 along z
            ASSERT_TRUE( Near( vertices[ 12 * 8 + 3 ], -0.75f / sqrtf( 0.75f * 0.75f + 0.25f * 0.25f + 1.0f ), 1e-3f ) );

            Float32 plane[ 25 ];
            for ( UInt32 i=0; i<25; ++i )
                plane[ i ] = (Float32) ( i % 5 ) + 2.0f * (Float32) ( i / 5 );
            ASSERT_TRUE( Near( TBuilder::TileLodError( plane, 4, 2 ), 0.0f ) && Near( TBuilder::TileLodError( plane, 4, 1 ), 0.0f ) );
            plane[ 6 ] += 3.0f;
            ASSERT_TRUE( Near( TBuilder::TileLodError( plane, 4, 2 ), 3.0f ) && Near( TBuilder::TileLodError( plane, 4, 1 ), 0.0f ) );

            UInt32 previous = 0;
            for ( Float32 size=2.0f; size>0.0001f; size*=0.7f )
            {
                const UInt32 lod = TBuilder::SelectTileLod( size, 4, 0.5f, 1.25f, 3.0f );
                ASSERT_TRUE( lod >= previous && lod < 4 );
                previous = lod;
            }
            ASSERT_TRUE( 0 == TBuilder::SelectTileLod( 10.0f, 4, 0.5f, 1.25f, 3.0f ) && 3 == TBuilder::SelectTileLod( 0.0001f, 4, 0.5f, 1.25f, 3.0f ) );
            ASSERT_TRUE( 0 == TBuilder::SelectTileLod( 0.0001f, 1, 0.5f, 1.25f, 3.0f ) && 0 == TBuilder::SelectTileLod( 0.0001f, 4, 0.5f, 0.0f, 3.0f ) );
            ASSERT_TRUE( Near( TBuilder::GetScreenSize( 2.0f, 10.0f, 2.0f ), 0.4f ) && TBuilder::GetScreenSize( 2.0f, 0.0f, 2.0f ) > 1e20f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestComposite( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: the composite texture of a page is the blend of its layers by the surface weight rules: the page without blend is the base colour, the page with full blend the second layer" )
        try
        {
            const TDefinition d = MakeTerrain();
            TBuilder builder;
            builder.SetOptions( MakeOptions() );
            GUCEF::vector< UInt8 > rgba;
            UInt32 size = 0;
            CORE::CString problem;
            ASSERT_TRUE( builder.ComposePage( d, 0, "", rgba, size, problem ) );
            ASSERT_TRUE( 16 == size && 16 * 16 * 4 == rgba.size() );
            for ( size_t i=0; i<(size_t) size * size; ++i )
                ASSERT_TRUE( 200 == rgba[ i * 4 ] && 0 == rgba[ i * 4 + 1 ] && 0 == rgba[ i * 4 + 2 ] && 255 == rgba[ i * 4 + 3 ] );
            ASSERT_TRUE( builder.ComposePage( d, 1, "", rgba, size, problem ) );
            for ( size_t i=0; i<(size_t) size * size; ++i )
                ASSERT_TRUE( 0 == rgba[ i * 4 ] && 120 == rgba[ i * 4 + 1 ] && 0 == rgba[ i * 4 + 2 ] );

            // a blend of 128 / 255 of the second layer
            TDefinition half = d;
            half.pages[ 0 ].GetBlend()[ 0 ] = "all.png";
            TBuilder::SOptions options = MakeOptions();
            options.compositeTexelsPerQuad = 1;
            builder.SetOptions( options );
            ASSERT_TRUE( builder.ComposePage( half, 0, "", rgba, size, problem ) && 8 == size );
            ASSERT_TRUE( 0 == rgba[ 0 ] && 120 == rgba[ 1 ] );

            // a picture that cannot be read is named
            half.layers[ 1 ].SetAlbedoSpecular( "nothing.png" );
            ASSERT_FALSE( builder.ComposePage( half, 0, "", rgba, size, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "nothing.png" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_MeshTerrain", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( MeshGroup );
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( QuadMaterial, MeshGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );

    // a red quad of 2 by 2 metres standing in the xy plane
    Ogre::ManualObject quad( "grassquad" );
    quad.begin( QuadMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, MeshGroup );
    const float corners[ 4 ][ 2 ] = { { -1, 0 }, { 1, 0 }, { 1, 2 }, { -1, 2 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.colour( 1.0f, 0.0f, 0.0f, 1.0f );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    quad.convertToMesh( QuadMesh, MeshGroup );
    return true;
}

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() && Ogre::MeshManager::getSingleton().resourceExists( QuadMesh, MeshGroup ) )
        Ogre::MeshManager::getSingleton().remove( QuadMesh, MeshGroup );
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( QuadMaterial, MeshGroup ) )
        Ogre::MaterialManager::getSingleton().remove( QuadMaterial, MeshGroup );
    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( MeshGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( MeshGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}


/** A scene with a perspective camera for the levels of detail, and an orthographic one that looks straight down onto the terrain into a texture */
class CMeshScene
{
    public:

    Ogre::SceneManager* sceneManager;
    Ogre::SceneNode* terrainNode;
    Ogre::Camera* perspective;
    UInt32 width;
    UInt32 height;
    GUCEF::vector< UInt8 > pixels;

    CMeshScene( void )
        : sceneManager( GUCEF_NULL ), terrainNode( GUCEF_NULL ), perspective( GUCEF_NULL ), width( 320 ), height( 160 ), pixels( (size_t) 320 * 160 * 4 ), m_texture(), m_target( GUCEF_NULL )
    {
        sceneManager = Ogre::Root::getSingleton().createSceneManager();
        perspective = sceneManager->createCamera( "perspective" );
        perspective->setFOVy( Ogre::Radian( 0.78539816339f ) );
        Ogre::SceneNode* perspectiveNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        perspectiveNode->attachObject( perspective );
        Ogre::Camera* camera = sceneManager->createCamera( "top" );
        camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        camera->setOrthoWindow( 40.0f, 20.0f );
        camera->setNearClipDistance( 1.0f );
        camera->setFarClipDistance( 200.0f );
        camera->setAspectRatio( 2.0f );
        Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 16, 100, 8 );
        cameraNode->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
        cameraNode->attachObject( camera );
        terrainNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        m_texture = Ogre::TextureManager::getSingleton().createManual( "pluginglueOGRE_TestApp/MeshTerrainView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, width, height, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CMeshScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    void Draw( void )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    }

    /** The pixel at a place of the terrain: the window covers x -4 .. 36 and z -2 .. 18 */
    const UInt8* PixelAt( Float32 x, Float32 z ) const
    {
        const UInt32 px = (UInt32) ( ( ( x + 4.0f ) / 40.0f ) * (Float32) width );
        const UInt32 py = (UInt32) ( ( ( z + 2.0f ) / 20.0f ) * (Float32) height );
        return &pixels[ ( (size_t) py * width + px ) * 4 ];
    }

    private:

    CMeshScene( const CMeshScene& src );
    CMeshScene& operator=( const CMeshScene& src );

    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

}

/*-------------------------------------------------------------------------*/

void
PerformTerrainMeshBuilderDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.TerrainMeshBuilder" );

    TestIndices();
    TestVerticesAndLod();
    TestComposite();
}

/*-------------------------------------------------------------------------*/

void
PerformTerrainMeshBuilderRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.TerrainMeshBuilderRender" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainMeshBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() || !ready )
        return;

    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: 2 pages of 2 x 2 tiles with 3 levels each are made, the levels follow the camera, the pages are drawn in the colours of their composites, holes show the background, Destroy() leaves nothing" )
        try
        {
            CMeshScene scene;
            TDefinition d = MakeTerrain();
            d.pages[ 1 ].SetHoles( "holes.png" );
            const GUCEF::vector< UInt16 > samples = Ramp( d );
            TBuilder builder;
            builder.SetOptions( MakeOptions() );
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) );
            ASSERT_TRUE( 2 == builder.GetPageCount() && 8 == builder.GetTileCount() && 3 == builder.GetTileLodCount() );
            ASSERT_FALSE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) );
            UInt32 grid = 0, skirt = 0;
            ASSERT_TRUE( builder.GetTileTriangleCounts( 0, 0, grid, skirt ) && 32 == grid && 32 == skirt );
            ASSERT_TRUE( builder.GetTileTriangleCounts( 0, 2, grid, skirt ) && 2 == grid && 8 == skirt );
            // the tile (0, 0) of the second page has the 4 vertices of its first quad as holes
            ASSERT_TRUE( builder.GetTileTriangleCounts( 4, 0, grid, skirt ) && 30 == grid );
            ASSERT_FALSE( builder.GetTileTriangleCounts( 8, 0, grid, skirt ) );
            ASSERT_TRUE( GUCEF_NULL != builder.GetTileEntity( 0 ) && GUCEF_NULL == builder.GetTileEntity( 8 ) );

            // a camera right above the terrain shows the most detailed level of every tile, one far away the coarsest
            scene.perspective->getParentSceneNode()->setPosition( 16, 20, 8 );
            builder.Update( *scene.perspective );
            for ( UInt32 t=0; t<8; ++t )
                ASSERT_TRUE( 0 == builder.GetTileLod( t ) );
            scene.perspective->getParentSceneNode()->setPosition( 16, 5000, 8 );
            builder.Update( *scene.perspective );
            for ( UInt32 t=0; t<8; ++t )
                ASSERT_TRUE( 2 == builder.GetTileLod( t ) );

            // the page centres have the colour of their composite: red on the first page, green on the second, and the corner hole of the second page is not drawn
            scene.Draw();
            const UInt8* red = scene.PixelAt( 8.0f, 8.0f );
            ASSERT_TRUE( red[ 0 ] >= 196 && red[ 1 ] <= 4 && red[ 2 ] <= 4 );
            const UInt8* green = scene.PixelAt( 24.0f, 8.0f );
            ASSERT_TRUE( green[ 0 ] <= 4 && green[ 1 ] >= 116 && green[ 1 ] <= 124 && green[ 2 ] <= 4 );
            builder.Destroy();
            ASSERT_TRUE( 0 == builder.GetTileCount() && 0 == builder.GetPageCount() );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.PixelAt( 8.0f, 8.0f )[ 0 ] );
            ASSERT_FALSE( Ogre::TextureManager::getSingleton().resourceExists( "MeshHill/mesh/p0_0/composite", MeshGroup ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainMeshBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainMeshBuilder: the cooked composite picture of a page is drawn instead of the blend, one of the wrong size is refused by name, the level of detail values and the hole threshold of the definition take effect" )
        try
        {
            CMeshScene scene;
            TDefinition d = MakeTerrain();
            d.compositeTexelsPerQuad = 2;
            d.pages[ 0 ].SetComposite( "composite.png" );
            d.pages[ 1 ].SetHoles( "faint.png" );
            d.holeThreshold = 0.9f;
            d.lod0ScreenSize = 1000.0f;
            const GUCEF::vector< UInt16 > samples = Ramp( d );
            TBuilder builder;
            TBuilder::SOptions options = MakeOptions();
            options.compositeTexelsPerQuad = 4;
            builder.SetOptions( options );
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) );

            // the faint holes of 200 are no holes at the threshold 0.9: all 32 triangles of the tile
            UInt32 grid = 0, skirt = 0;
            ASSERT_TRUE( builder.GetTileTriangleCounts( 4, 0, grid, skirt ) && 32 == grid );

            // the first page is the blue of its cooked picture, the second page is blended from its layers: green
            scene.Draw();
            const UInt8* blue = scene.PixelAt( 8.0f, 8.0f );
            ASSERT_TRUE( blue[ 0 ] <= 4 && blue[ 1 ] <= 4 && blue[ 2 ] >= 196 );
            const UInt8* green = scene.PixelAt( 24.0f, 8.0f );
            ASSERT_TRUE( green[ 0 ] <= 4 && green[ 1 ] >= 116 && green[ 1 ] <= 124 );

            // the first step of the level of detail of the definition is at a screen size that every tile is below: the coarsest level in front of the terrain
            scene.perspective->getParentSceneNode()->setPosition( 16, 20, 8 );
            builder.Update( *scene.perspective );
            for ( UInt32 t=0; t<8; ++t )
                ASSERT_TRUE( 2 == builder.GetTileLod( t ) );
            builder.Destroy();

            // the same terrain at the threshold 0.5: the faint holes are holes
            d.holeThreshold = 0.5f;
            d.lod0ScreenSize = 0.0f;
            ASSERT_TRUE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) );
            ASSERT_TRUE( builder.GetTileTriangleCounts( 4, 0, grid, skirt ) && 30 == grid );
            builder.Update( *scene.perspective );
            for ( UInt32 t=0; t<8; ++t )
                ASSERT_TRUE( 0 == builder.GetTileLod( t ) );
            builder.Destroy();

            // a cooked picture of the second page that is not 8 quads * 2 texels square: refused by name, what the first page made is taken back and the builder can build again
            d.pages[ 1 ].SetComposite( "composite_small.png" );
            ASSERT_FALSE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "composite_small.png" ) >= 0 && 0 == builder.GetTileCount() && 0 == builder.GetPageCount() );
            ASSERT_FALSE( Ogre::TextureManager::getSingleton().resourceExists( "MeshHill/mesh/p0_0/composite", MeshGroup ) );
            d.pages[ 1 ].SetComposite( "" );
            ASSERT_TRUE( builder.Build( d, samples, MeshGroup, *scene.sceneManager, *scene.terrainNode, problem ) && 8 == builder.GetTileCount() );
            builder.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainMeshBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    TearDownOgre();
}
