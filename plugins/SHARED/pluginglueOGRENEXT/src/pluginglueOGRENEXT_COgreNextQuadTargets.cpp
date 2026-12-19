/*
 *  pluginglueOGRENEXT: full screen quads into faces and levels of textures, outside of the frame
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

#include "OgreResourceTransition.h"
#include "OgreCamera.h"
#include "OgreDepthBuffer.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorWorkspace.h"
#include "Compositor/OgreCompositorWorkspaceDef.h"
#include "Compositor/Pass/OgreCompositorPass.h"
#include "Compositor/Pass/PassQuad/OgreCompositorPassQuadDef.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#include "pluginglueOGRENEXT_COgreNextQuadTargets.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 FirstPassIdentifier = 0x47510000;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextQuadTargets::COgreNextQuadTargets( void )
    : Ogre::CompositorWorkspaceListener()
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_name()
    , m_quads()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextQuadTargets::~COgreNextQuadTargets()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextQuadTargets::MakeTexture( const CORE::CString& name, Ogre::TextureTypes::TextureTypes type, UInt32 width, UInt32 height, UInt32 levels, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, type );
    texture->setResolution( width, height, Ogre::TextureTypes::TypeCube == type ? 6 : 1 );
    texture->setNumMipmaps( (Ogre::uint8) levels );
    texture->setPixelFormat( format );
    texture->_setDepthBufferDefaults( Ogre::DepthBuffer::POOL_NO_DEPTH, false, Ogre::PFG_UNKNOWN );
    texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadTargets::RemoveTexture( Ogre::TextureGpu*& texture )
{GUCEF_TRACE;

    if ( GUCEF_NULL != texture )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( texture );
    texture = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadTargets::Add( const Ogre::MaterialPtr& material, Ogre::TextureGpu* target, UInt32 slice, UInt32 level, const Ogre::Vector4& passParams )
{GUCEF_TRACE;

    CQuad quad;
    quad.material = material;
    quad.target = target;
    quad.slice = slice;
    quad.level = level;
    quad.passParams = passParams;
    m_quads.push_back( quad );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextQuadTargets::Create( Ogre::SceneManager* sceneManager, CORE::CString& problem )
{GUCEF_TRACE;

    if ( IsCreated() || GUCEF_NULL == sceneManager || m_quads.empty() )
    {
        problem = "the quads exist already, or there is no scene manager or no quad";
        return false;
    }
    static UInt32 counter = 0;
    m_name = "GucefQuadTargets" + CORE::ToString( ++counter );
    m_sceneManager = sceneManager;
    try
    {
        Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
        Ogre::CompositorNodeDef* node = compositor->addNodeDefinition( ( m_name + "/Node" ).STL_String() );
        node->setNumTargetPass( m_quads.size() );
        for ( size_t i=0; i<m_quads.size(); ++i )
        {
            const CQuad& quad = m_quads[ i ];
            size_t channel = 0;
            while ( channel < m_textures.size() && m_textures[ channel ] != quad.target )
                ++channel;
            const CORE::CString textureName = "T" + CORE::ToString( (UInt32) channel );
            if ( channel == m_textures.size() )
            {
                m_textures.push_back( quad.target );
                node->addTextureSourceName( textureName.STL_String(), channel, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
            }

            const CORE::CString viewName = "V" + CORE::ToString( (UInt32) i );
            Ogre::RenderTargetViewDef* view = node->addRenderTextureView( viewName.STL_String() );
            Ogre::RenderTargetViewEntry entry;
            entry.textureName = textureName.STL_String();
            entry.mipLevel = (Ogre::uint8) quad.level;
            entry.slice = (Ogre::uint16) quad.slice;
            view->colourAttachments.push_back( entry );
            view->depthBufferId = Ogre::DepthBuffer::POOL_NO_DEPTH;

            Ogre::CompositorTargetDef* target = node->addTargetPass( viewName.STL_String() );
            target->setNumPasses( 1 );
            Ogre::CompositorPassQuadDef* pass = static_cast< Ogre::CompositorPassQuadDef* >( target->addPass( Ogre::PASS_QUAD ) );
            pass->setAllLoadActions( Ogre::LoadAction::DontCare );
            pass->mMaterialName = quad.material->getName();
            pass->mAnalyzeAllTextureLayouts = true;
            pass->mIdentifier = FirstPassIdentifier + (UInt32) i;
        }

        Ogre::CompositorWorkspaceDef* definition = compositor->addWorkspaceDefinition( m_name.STL_String() );
        Ogre::CompositorChannelVec channels;
        for ( size_t i=0; i<m_textures.size(); ++i )
        {
            definition->connectExternal( (Ogre::uint32) i, node->getName(), (Ogre::uint32) i );
            channels.push_back( m_textures[ i ] );
        }
        m_camera = sceneManager->createCamera( m_name.STL_String() );
        m_workspace = compositor->addWorkspace( sceneManager, channels, m_camera, m_name.STL_String(), false );
        m_workspace->addListener( this );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextQuadTargets::Draw( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsCreated() )
    {
        problem = "the quads are not created";
        return false;
    }
    try
    {
        Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
        renderSystem->_beginFrameOnce();
        m_workspace->_beginUpdate( true );
        m_workspace->_update();
        Ogre::ResourceTransitionArray transitions;
        for ( size_t i=0; i<m_textures.size(); ++i )
            renderSystem->getBarrierSolver().resolveTransition( transitions, m_textures[ i ], Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, 1u << Ogre::PixelShader );
        renderSystem->endRenderPassDescriptor();
        renderSystem->executeResourceTransition( transitions );
        m_workspace->_endUpdate( true );
        renderSystem->_update();
        renderSystem->_endFrameOnce();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadTargets::passPreExecute( Ogre::CompositorPass* pass )
{GUCEF_TRACE;

    const UInt32 index = pass->getDefinition()->mIdentifier - FirstPassIdentifier;
    if ( index < m_quads.size() )
        COgreNextQuadPass::GetParameters( m_quads[ index ].material )->setNamedConstant( "passParams", m_quads[ index ].passParams );
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadTargets::Destroy( void )
{GUCEF_TRACE;

    if ( IsCreated() )
    {
        Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
        if ( GUCEF_NULL != m_workspace )
        {
            m_workspace->removeListener( this );
            compositor->removeWorkspace( m_workspace );
        }
        if ( compositor->hasWorkspaceDefinition( m_name.STL_String() ) )
            compositor->removeWorkspaceDefinition( m_name.STL_String() );
        if ( compositor->hasNodeDefinition( ( m_name + "/Node" ).STL_String() ) )
            compositor->removeNodeDefinition( ( m_name + "/Node" ).STL_String() );
        if ( GUCEF_NULL != m_camera )
            m_sceneManager->destroyCamera( m_camera );
    }
    m_workspace = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_name.Clear();
    m_quads.clear();
    m_textures.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextQuadTargets::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
