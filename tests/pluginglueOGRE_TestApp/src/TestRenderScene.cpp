/*
 *  pluginglueOGRE_TestApp: the Ogre systems and a scene drawn into a texture for the rendering tests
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

#include <stdlib.h>
#include <math.h>
#include <algorithm>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreSceneNode.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreCompositorInstance.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreScriptCompiler.h"
#include "OgreDataStream.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#include "TestRenderScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const RenderTestGroup = "pluginglueOGRE_TestApp/SceneLook";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OgrePluginGroup = "scenelookrendertests";

/*-------------------------------------------------------------------------*/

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

}

/*-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------*/

bool
SetUpRenderOgre( const CORE::CString& shaderCachePath, bool programCache )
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
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.LoadConfig( config );

    // the pictures of the tests are PNG files, which gucefIMAGE itself only writes
    CORE::CPluginMetaData imagePlugin;
    imagePlugin.SetPluginType( "GucefImageCodecPlugin" );
    imagePlugin.SetFullModulePath( "$MODULEDIR$" );
    imagePlugin.SetModuleFilename( "imgpluginFreeImage" );
    imagePlugin.SetAltModuleFilename( "imgpluginFreeImage_d" );
    imagePlugin.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    if ( !pluginControl.AddPluginMetaData( imagePlugin, OgrePluginGroup, true, true ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "The render tests have no codec that reads PNG" );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !shaderCachePath.IsNULLOrEmpty() )
        setup.SetShaderCachePath( shaderCachePath );
    setup.SetProgramCacheEnabled( programCache );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_SceneLook", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;
    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( RenderTestGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownRenderOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( RenderTestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( RenderTestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

bool
MakePbrMaterial( const CORE::CString& name, const CORE::CString& group, Float32 linearAlbedo, Float32 roughness )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, group );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    const Ogre::Real encoded = (Ogre::Real) ::pow( (Float64) linearAlbedo, 1.0 / 2.2 );
    pass->setLightingEnabled( true );
    pass->setDiffuse( encoded, encoded, encoded, 1.0f );
    pass->setAmbient( 0.0f, 0.0f, 0.0f );
    pass->setSelfIllumination( 0.0f, 0.0f, 0.0f );
    pass->setSpecular( (Ogre::Real) ::pow( (Float64) roughness, 1.0 / 2.2 ), 0.0f, 0.0f, 1.0f );
    pass->setCullingMode( Ogre::CULL_NONE );
    material->load();

    Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    if ( !generator.createShaderBasedTechnique( *material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, scheme ) )
        return false;
    Ogre::RTShader::RenderState* renderState = generator.getRenderState( scheme, *material, 0 );
    if ( GUCEF_NULL == renderState )
        return false;
    renderState->addTemplateSubRenderState( generator.createSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Puts 'graph' in the material graph library under 'name' and makes the material of that name with the graph state and the lighting model 'model' */
static bool
AddGraphScriptMaterial( const CORE::CString& name, const CORE::CString& group, const CORE::CString& model, const MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    CORE::CString problem;
    PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name.C_String() );
    if ( !library.Add( name.C_String(), graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AddGraphScriptMaterial: the graph " << name << " is refused: " << problem );
        return false;
    }
    const Ogre::String materialName = name.C_String();
    const Ogre::String script = "material " + materialName + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   ambient 0 0 0 1\n   diffuse 1 1 1 1\n   cull_hardware none\n"
                                "   rtshader_system\n   {\n    gucef_transform graph \"" + materialName + "\"\n    gucef_material_graph \"" + materialName + "\"\n    gucef_lighting " + model.C_String() + "\n   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, group.C_String() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
MakeGraphPbrMaterial( const CORE::CString& name, const CORE::CString& group, const CORE::CString& model, const Float32 baseColour[ 3 ],
                      Float32 metallic, Float32 roughness, Float32 clearCoat, Float32 clearCoatRoughness, Float32 anisotropy, const Float32 tangent[ 3 ] )
{GUCEF_TRACE;

    MATERIAL::CMaterialGraph graph;
    graph.shadingModel = model.C_String();
    graph.outputs[ "baseColor" ] = graph.AddConstant( baseColour, 3 );
    graph.outputs[ "metallic" ] = graph.AddConstant( &metallic, 1 );
    graph.outputs[ "roughness" ] = graph.AddConstant( &roughness, 1 );
    if ( "clearCoat" == model )
    {
        graph.outputs[ "clearCoat" ] = graph.AddConstant( &clearCoat, 1 );
        graph.outputs[ "clearCoatRoughness" ] = graph.AddConstant( &clearCoatRoughness, 1 );
    }
    if ( 0.0f != anisotropy )
    {
        graph.outputs[ "anisotropy" ] = graph.AddConstant( &anisotropy, 1 );
        graph.outputs[ "tangent" ] = graph.AddConstant( tangent, 3 );
    }
    return AddGraphScriptMaterial( name, group, model, graph );
}

/*-------------------------------------------------------------------------*/

bool
MakeGraphUnlitMaterial( const CORE::CString& name, const CORE::CString& group, const Float32 emissive[ 3 ] )
{GUCEF_TRACE;

    MATERIAL::CMaterialGraph graph;
    graph.shadingModel = "unlit";
    graph.outputs[ "emissive" ] = graph.AddConstant( emissive, 3 );
    return AddGraphScriptMaterial( name, group, "unlit", graph );
}

/*-------------------------------------------------------------------------*/

void
MakeVertexColourMaterial( const CORE::CString& name, const CORE::CString& group )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, group );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );
}

/*-------------------------------------------------------------------------*/

bool
CDfgTable::Load( void )
{GUCEF_TRACE;

    try
    {
        m_image.load( PLUGINGLUE::OGRE::CSkyReflectionSubRenderState::GetDfgTableName(), Ogre::RGN_INTERNAL );
        return 0 < m_image.getWidth() && 0 < m_image.getHeight();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "CDfgTable: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDfgTable::Sample( Float64 noV, Float64 perceptualRoughness, Float64 dfg[ 2 ] ) const
{GUCEF_TRACE;

    const Int32 width = (Int32) m_image.getWidth(), height = (Int32) m_image.getHeight();
    const Float64 u = noV * width - 0.5, v = ( 1.0 - perceptualRoughness ) * height - 0.5;
    const Int32 x0 = (Int32) ::floor( u ), y0 = (Int32) ::floor( v );
    const Float64 fx = u - x0, fy = v - y0;
    dfg[ 0 ] = dfg[ 1 ] = 0.0;
    for ( Int32 j=0; j<2; ++j )
    {
        for ( Int32 i=0; i<2; ++i )
        {
            const Int32 x = std::min( std::max( x0 + i, 0 ), width - 1 ), y = std::min( std::max( y0 + j, 0 ), height - 1 );
            const Ogre::ColourValue texel = m_image.getColourAt( x, y, 0 );
            const Float64 w = ( i ? fx : 1.0 - fx ) * ( j ? fy : 1.0 - fy );
            dfg[ 0 ] += w * texel.r;
            dfg[ 1 ] += w * texel.g;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float64
ClearCoatFresnel( Float64 noV )
{GUCEF_TRACE;

    const Float64 m = 1.0 - std::min( std::max( noV, 0.0 ), 1.0 );
    return 0.04 + 0.96 * m * m * m * m * m;
}

/*-------------------------------------------------------------------------*/

Float64
F0ClearCoatToSurface( Float64 f0 )
{GUCEF_TRACE;

    const Float64 s = ::sqrt( f0 );
    const Float64 r = ( 1.0 - 5.0 * s ) / ( 5.0 - s );
    return std::min( std::max( r * r, 0.0 ), 1.0 );
}

/*-------------------------------------------------------------------------*/

CLookTestScene::CLookTestScene( const char* textureName )
    : sceneManager( GUCEF_NULL ), camera( GUCEF_NULL ), cameraNode( GUCEF_NULL ), viewport( GUCEF_NULL ), pixels( (size_t) RenderTargetSize * RenderTargetSize * 4 )
    , hdr( (size_t) RenderTargetSize * RenderTargetSize * 4 ), m_texture(), m_target( GUCEF_NULL ), m_objectCount( 0 )
{GUCEF_TRACE;

    sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0, 0, 0, 1 ) );
    camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.1f );
    camera->setFarClipDistance( 200.0f );
    camera->setFOVy( Ogre::Radian( RenderFieldOfView ) );
    camera->setAspectRatio( 1.0f );
    cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    cameraNode->setPosition( 0, 0, 5.0f );
    cameraNode->attachObject( camera );

    m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, RenderTestGroup, Ogre::TEX_TYPE_2D, RenderTargetSize, RenderTargetSize, 0,
                                                                   Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    m_target = m_texture->getBuffer()->getRenderTarget();
    m_target->setAutoUpdated( false );
    viewport = m_target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
}

/*-------------------------------------------------------------------------*/

CLookTestScene::~CLookTestScene()
{GUCEF_TRACE;

    m_target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( m_texture );
    m_texture.reset();
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

void
CLookTestScene::AddSquare( const CORE::CString& material, const CORE::CString& group, Float32 size, Float32 x, Float32 y, const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    AddOrientedSquare( material, group, size, Ogre::Vector3( x, y, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, colour );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CLookTestScene::AddOrientedSquare( const CORE::CString& material, const CORE::CString& group, Float32 size, const Ogre::Vector3& centre,
                                   const Ogre::Vector3& right, const Ogre::Vector3& up, const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    Ogre::ManualObject* square = sceneManager->createManualObject( "square" + CORE::ToString( ++m_objectCount ) );
    square->begin( material, Ogre::RenderOperation::OT_TRIANGLE_LIST, group );
    const Float32 corners[ 4 ][ 2 ] = { { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f }, { -0.5f, 0.5f } };
    const Ogre::Vector3 normal = right.crossProduct( up ).normalisedCopy();
    for ( UInt32 i=0; i<4; ++i )
    {
        square->position( centre + right * ( corners[ i ][ 0 ] * size ) + up * ( corners[ i ][ 1 ] * size ) );
        square->normal( normal );
        square->tangent( right.normalisedCopy() );
        square->textureCoord( corners[ i ][ 0 ] + 0.5f, 0.5f - corners[ i ][ 1 ] );
        square->colour( colour[ 0 ], colour[ 1 ], colour[ 2 ], 1.0f );
    }
    square->triangle( 0, 1, 2 );
    square->triangle( 0, 2, 3 );
    square->end();
    Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
    node->attachObject( square );
    return node;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
CLookTestScene::AddLight( Ogre::Light::LightTypes type, Float32 powerScale, const Ogre::Vector3& position )
{GUCEF_TRACE;

    Ogre::Light* light = sceneManager->createLight( "light" + CORE::ToString( ++m_objectCount ), type );
    light->setDiffuseColour( 1.0f, 1.0f, 1.0f );
    light->setSpecularColour( 1.0f, 1.0f, 1.0f );
    light->setPowerScale( powerScale );
    light->setAttenuation( 1000.0f, 0.0001f, 0.0f, 1.0f );
    Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode( "lightNode" + CORE::ToString( m_objectCount ) );
    node->setPosition( position );
    node->attachObject( light );
    return light;
}

/*-------------------------------------------------------------------------*/

void
CLookTestScene::Draw( PLUGINGLUE::OGRE::CSceneLook* look )
{GUCEF_TRACE;

    if ( GUCEF_NULL != look )
        look->Update( RenderFrameSeconds, camera );
    Ogre::Root::getSingleton()._fireFrameStarted();
    m_target->update();
    m_target->copyContentsToMemory( Ogre::Box( 0, 0, RenderTargetSize, RenderTargetSize ), Ogre::PixelBox( RenderTargetSize, RenderTargetSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );

    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    if ( compositors.hasCompositorChain( viewport ) )
    {
        Ogre::CompositorInstance* instance = compositors.getCompositorChain( viewport )->getCompositor( PLUGINGLUE::OGRE::CSceneLook::CompositorName );
        if ( GUCEF_NULL != instance )
        {
            Ogre::TexturePtr scene = instance->getTextureInstance( "scene", 0 );
            if ( scene && RenderTargetSize == scene->getWidth() && RenderTargetSize == scene->getHeight() )
                scene->getBuffer()->blitToMemory( Ogre::PixelBox( RenderTargetSize, RenderTargetSize, 1, Ogre::PF_FLOAT32_RGBA, &hdr[ 0 ] ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

Int32
CLookTestScene::Byte( UInt32 x, UInt32 y, UInt32 channel ) const
{GUCEF_TRACE;

    return pixels[ ( (size_t) y * RenderTargetSize + x ) * 4 + channel ];
}

/*-------------------------------------------------------------------------*/

Float32
CLookTestScene::Hdr( UInt32 x, UInt32 y, UInt32 channel ) const
{GUCEF_TRACE;

    return hdr[ ( (size_t) y * RenderTargetSize + x ) * 4 + channel ];
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CLookTestScene::PixelRay( UInt32 x, UInt32 y ) const
{GUCEF_TRACE;

    const Ogre::Ray ray = camera->getCameraToViewportRay( ( (Ogre::Real) x + 0.5f ) / (Ogre::Real) RenderTargetSize,
                                                         ( (Ogre::Real) y + 0.5f ) / (Ogre::Real) RenderTargetSize );
    return ray.getDirection().normalisedCopy();
}

/*-------------------------------------------------------------------------*/
