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

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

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
SetUpRenderOgre( void )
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
