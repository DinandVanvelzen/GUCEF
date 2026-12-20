/*
 *  pluginglueOGRE: the scene textures of a viewport: the opaque scene and its depth for translucent surfaces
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreCompositorManager.h"
#include "OgreCompositor.h"
#include "OgreCompositionTechnique.h"
#include "OgreCompositionTargetPass.h"
#include "OgreCompositionPass.h"
#include "OgreCompositorChain.h"
#include "OgreMaterialManager.h"
#include "OgreRenderQueue.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CSceneTextureCompositor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const CompositorName = "GucefSceneTexture";
const char* const ColourTextureName = "colour";
const char* const DepthTextureName = "depth";
const char* const CopyMaterialName = "GucefSceneTexture/Copy";
volatile bool g_hasSceneTextureMaterials = false;

/** The settings of the ambient occlusion that the surfaces read: radius, falloff range, final power, intensity */
Float32 SharedOcclusion[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.0f };

}

/*-------------------------------------------------------------------------*/

const char*
CSceneTextureCompositor::GetCompositorName( void )
{GUCEF_TRACE;

    return CompositorName;
}

/*-------------------------------------------------------------------------*/

const char*
CSceneTextureCompositor::GetColourTextureName( void )
{GUCEF_TRACE;

    return ColourTextureName;
}

/*-------------------------------------------------------------------------*/

const char*
CSceneTextureCompositor::GetDepthTextureName( void )
{GUCEF_TRACE;

    return DepthTextureName;
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::IsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;
    const Ogre::RenderSystemCapabilities* capabilities = root->getRenderSystem()->getCapabilities();
    if ( GUCEF_NULL == capabilities || !capabilities->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) )
        return false;
    return GUCEF_NULL != Ogre::CompositorManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( CopyMaterialName );
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::NoteSceneTextureMaterial( void )
{GUCEF_TRACE;

    g_hasSceneTextureMaterials = true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::HasSceneTextureMaterials( void )
{GUCEF_TRACE;

    return g_hasSceneTextureMaterials;
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::SetSharedOcclusion( Float32 radius, Float32 falloffRange, Float32 finalPower, Float32 intensity )
{GUCEF_TRACE;

    SharedOcclusion[ 0 ] = radius;
    SharedOcclusion[ 1 ] = falloffRange;
    SharedOcclusion[ 2 ] = finalPower;
    SharedOcclusion[ 3 ] = radius > 0.0f ? intensity : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::GetSharedOcclusion( Float32 values[ 4 ] )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<4; ++k )
        values[ k ] = SharedOcclusion[ k ];
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::ForgetSceneTextureMaterials( void )
{GUCEF_TRACE;

    g_hasSceneTextureMaterials = false;
}

/*-------------------------------------------------------------------------*/

CSceneTextureCompositor::CSceneTextureCompositor( void )
    : m_viewport( GUCEF_NULL )
    , m_instance( GUCEF_NULL )
    , m_isEnabled( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneTextureCompositor::~CSceneTextureCompositor()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::Create( Ogre::Viewport* viewport, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == viewport )
    {
        problem = "CSceneTextureCompositor::Create: a viewport is needed";
        return false;
    }
    if ( !IsSupported() )
    {
        problem = "CSceneTextureCompositor::Create: the render system has no float textures or the data of the copy pass is not loaded";
        return false;
    }
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        if ( !compositors.resourceExists( CompositorName, resourceGroup.STL_String() ) )
        {
            Ogre::CompositorPtr compositor = compositors.create( CompositorName, resourceGroup.STL_String() );
            Ogre::CompositionTechnique* technique = compositor->createTechnique();

            Ogre::CompositionTechnique::TextureDefinition* scene = technique->createTextureDefinition( "scene" );
            scene->width = 0;
            scene->height = 0;
            scene->formatList.push_back( Ogre::PF_FLOAT16_RGBA );
            Ogre::CompositionTechnique::TextureDefinition* colour = technique->createTextureDefinition( ColourTextureName );
            colour->width = 0;
            colour->height = 0;
            colour->formatList.push_back( Ogre::PF_FLOAT16_RGBA );
            Ogre::CompositionTechnique::TextureDefinition* depth = technique->createTextureDefinition( DepthTextureName );
            depth->width = 0;
            depth->height = 0;
            depth->formatList.push_back( Ogre::PF_DEPTH32 );

            // 1. the opaque scene
            Ogre::CompositionTargetPass* target = technique->createTargetPass();
            target->setOutputName( "scene" );
            target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
            Ogre::CompositionPass* pass = target->createPass( Ogre::CompositionPass::PT_CLEAR );
            pass->setClearBuffers( Ogre::FBT_COLOUR | Ogre::FBT_DEPTH | Ogre::FBT_STENCIL );
            pass->setAutomaticColour( true );
            pass = target->createPass( Ogre::CompositionPass::PT_RENDERSCENE );
            pass->setFirstRenderQueue( Ogre::RENDER_QUEUE_BACKGROUND );
            pass->setLastRenderQueue( Ogre::RENDER_QUEUE_TRANSPARENTS - 1 );

            // 2. the depth of the opaque scene; the shadow maps of the draw above serve
            target = technique->createTargetPass();
            target->setOutputName( DepthTextureName );
            target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
            target->setShadowsEnabled( false );
            pass = target->createPass( Ogre::CompositionPass::PT_CLEAR );
            pass->setClearBuffers( Ogre::FBT_DEPTH );
            pass = target->createPass( Ogre::CompositionPass::PT_RENDERSCENE );
            pass->setFirstRenderQueue( Ogre::RENDER_QUEUE_BACKGROUND );
            pass->setLastRenderQueue( Ogre::RENDER_QUEUE_TRANSPARENTS - 1 );

            // 3. the colour of the opaque scene
            target = technique->createTargetPass();
            target->setOutputName( ColourTextureName );
            target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
            pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
            pass->setMaterialName( CopyMaterialName );
            pass->setInput( 0, "scene", 0 );

            // 4. the translucent surfaces over the opaque scene
            target = technique->createTargetPass();
            target->setOutputName( "scene" );
            target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
            target->setShadowsEnabled( false );
            pass = target->createPass( Ogre::CompositionPass::PT_RENDERSCENE );
            pass->setFirstRenderQueue( Ogre::RENDER_QUEUE_TRANSPARENTS );
            pass->setLastRenderQueue( Ogre::RENDER_QUEUE_MAX );

            // 5. the output
            target = technique->getOutputTargetPass();
            target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
            pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
            pass->setMaterialName( CopyMaterialName );
            pass->setInput( 0, "scene", 0 );
        }
        m_viewport = viewport;
        m_instance = compositors.addCompositor( viewport, CompositorName, 0 );
        if ( GUCEF_NULL == m_instance || GUCEF_NULL == m_instance->getTechnique() )
        {
            problem = "CSceneTextureCompositor::Create: the render system does not support the targets of the scene textures";
            Destroy();
            return false;
        }
        m_instance->setEnabled( m_isEnabled && HasSceneTextureMaterials() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSceneTextureCompositor::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::Destroy( void )
{GUCEF_TRACE;

    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    m_instance = GUCEF_NULL;
    if ( GUCEF_NULL != compositors && GUCEF_NULL != m_viewport )
    {
        try
        {
            if ( compositors->hasCompositorChain( m_viewport ) )
            {
                Ogre::CompositorChain* chain = compositors->getCompositorChain( m_viewport );
                const size_t position = chain->getCompositorPosition( CompositorName );
                if ( Ogre::CompositorChain::NPOS != position )
                    chain->removeCompositor( position );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneTextureCompositor: the compositor is not removed from the chain: " << e.getFullDescription() );
        }
    }
    m_viewport = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance;
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::SetEnabled( bool enabled )
{GUCEF_TRACE;

    m_isEnabled = enabled;
    Update();
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_isEnabled;
}

/*-------------------------------------------------------------------------*/

void
CSceneTextureCompositor::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance )
        return;
    const bool running = m_isEnabled && HasSceneTextureMaterials();
    if ( m_instance->getEnabled() != running )
        m_instance->setEnabled( running );
}

/*-------------------------------------------------------------------------*/

bool
CSceneTextureCompositor::IsRunning( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance && m_instance->getEnabled();
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorInstance*
CSceneTextureCompositor::GetInstance( void ) const
{GUCEF_TRACE;

    return m_instance;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
