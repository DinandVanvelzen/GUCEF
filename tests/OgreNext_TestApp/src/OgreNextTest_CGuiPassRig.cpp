/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreException.h"
#include "OgreTextureGpu.h"
#include "OgreTextureBox.h"
#include "OgreRenderPassDescriptor.h"
#include "Compositor/OgreCompositorNode.h"
#include "Compositor/Pass/OgreCompositorPass.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorWorkspaceDef.h"
#include "Compositor/Pass/PassClear/OgreCompositorPassClearDef.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "OgreNextTest_CGuiPass.h"
#include "OgreNextTest_CGuiPassRig.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiPassRig::CGuiPassRig( void )
    : Ogre::FrameListener()
    , m_fixture()
    , m_material()
    , m_provider( &m_material )
    , m_language()
    , m_window( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_guiPassDef( GUCEF_NULL )
    , m_nodeDefinitions()
    , m_workspaceDefinitions()
    , m_commands( GUCEF_NULL )
    , m_numCommands( 0 )
    , m_image()
    , m_capturing( false )
    , m_captured( false )
    , m_frameListenerAdded( false )
    , m_definitionCounter( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiPassRig::~CGuiPassRig()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

CWindowFixture&
CGuiPassRig::GetFixture( void )
{GUCEF_TRACE;

    return m_fixture;
}

/*-------------------------------------------------------------------------*/

CGuiMaterial&
CGuiPassRig::GetMaterial( void )
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

Ogre::Window*
CGuiPassRig::GetWindow( void ) const
{GUCEF_TRACE;

    return m_window;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiPassRig::GetGuiPassExecuteCount( void ) const
{GUCEF_TRACE;

    return m_material.GetDrawnFrameCount();
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::Setup( const GUCEF::CORE::CString& pluginPath ,
                    const Ogre::String& renderSystemName   ,
                    const GUCEF::CORE::CString& language   ,
                    GUCEF::CORE::CString& failure          )
{GUCEF_TRACE;

    m_language = language;
    return m_fixture.Setup( pluginPath, renderSystemName, Ogre::NameValuePairList(), failure );
}

/*-------------------------------------------------------------------------*/

Ogre::Window*
CGuiPassRig::CreateWindow( const Ogre::String& name, GUCEF::UInt32 width, GUCEF::UInt32 height, const Ogre::NameValuePairList& parameters, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    try
    {
        return m_fixture.GetRoot()->createRenderWindow( name, width, height, false, &parameters );
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::Start( Ogre::Window* window, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    m_window = window;
    Ogre::Root* root = m_fixture.GetRoot();
    try
    {
        if ( !m_material.Initialize( m_fixture.GetRenderSystem(), m_language, failure ) )
            return false;

        m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, "OgreNextTestGuiPass" );
        m_camera = m_sceneManager->createCamera( "OgreNextTestGuiPassCamera" );
        root->getCompositorManager2()->setCompositorPassProvider( &m_provider );
        root->addFrameListener( this );
        m_frameListenerAdded = true;

        m_window->setWantsToDownload( true );
        if ( !m_window->canDownloadData() )
        {
            failure = "the colour target of the window cannot be downloaded";
            return false;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiPassRig::RemoveWorkspace( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_fixture.GetRoot();
    if ( GUCEF_NULL == root )
        return;

    Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
    if ( GUCEF_NULL == compositorManager )
        return;

    if ( GUCEF_NULL != m_workspace )
    {
        compositorManager->removeWorkspace( m_workspace );
        m_workspace = GUCEF_NULL;
    }
    m_guiPassDef = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::SetWorkspaceKind( EGuiWorkspaceKind kind, const Ogre::ColourValue& clearColour, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    Ogre::Root* root = m_fixture.GetRoot();
    try
    {
        RemoveWorkspace();

        Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
        const Ogre::String suffix = GUCEF::CORE::UInt32ToString( m_definitionCounter++ ).C_String();
        const Ogre::String nodeName = "OgreNextTestGuiPassNode" + suffix;
        const Ogre::String workspaceName = "OgreNextTestGuiPassWorkspace" + suffix;

        Ogre::CompositorNodeDef* nodeDef = compositorManager->addNodeDefinition( nodeName );
        m_nodeDefinitions.push_back( nodeName );
        nodeDef->addTextureSourceName( "WindowRT", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
        nodeDef->setNumTargetPass( 1 );
        Ogre::CompositorTargetDef* targetDef = nodeDef->addTargetPass( "WindowRT" );

        if ( GUIWORKSPACEKIND_LOAD == kind )
        {
            targetDef->setNumPasses( 3 );

            // colour, depth and stencil are cleared; the stencil gets a value that the next pass must remove
            Ogre::CompositorPassClearDef* clearAll = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
            clearAll->setAllClearColours( clearColour );
            clearAll->mClearStencil = 5;

            // the stencil is cleared to 0 and nothing else
            Ogre::CompositorPassClearDef* clearStencil = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
            clearStencil->setBuffersToClear( Ogre::RenderPassDescriptor::Stencil );
            clearStencil->mClearStencil = 0;

            m_guiPassDef = static_cast< CGuiPassDef* >( targetDef->addPass( Ogre::PASS_CUSTOM, CGuiPassProvider::GetCustomId() ) );
        }
        else
        if ( GUIWORKSPACEKIND_LOAD_ONE_CLEAR == kind )
        {
            targetDef->setNumPasses( 2 );

            Ogre::CompositorPassClearDef* clearAll = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
            clearAll->setAllClearColours( clearColour );
            clearAll->mClearStencil = 0;

            m_guiPassDef = static_cast< CGuiPassDef* >( targetDef->addPass( Ogre::PASS_CUSTOM, CGuiPassProvider::GetCustomId() ) );
        }
        else
        if ( GUIWORKSPACEKIND_LOAD_STENCIL_CLEAR == kind )
        {
            targetDef->setNumPasses( 2 );

            Ogre::CompositorPassClearDef* clearPass = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
            clearPass->setAllClearColours( clearColour );
            clearPass->setBuffersToClear( Ogre::RenderPassDescriptor::Colour0 | Ogre::RenderPassDescriptor::Depth );

            m_guiPassDef = static_cast< CGuiPassDef* >( targetDef->addPass( Ogre::PASS_CUSTOM, CGuiPassProvider::GetCustomId() ) );
            m_guiPassDef->setAllLoadActions( Ogre::LoadAction::Load );
            m_guiPassDef->mLoadActionStencil = Ogre::LoadAction::Clear;
            m_guiPassDef->mClearStencil = 0;
        }
        else
        {
            targetDef->setNumPasses( 1 );
            m_guiPassDef = static_cast< CGuiPassDef* >( targetDef->addPass( Ogre::PASS_CUSTOM, CGuiPassProvider::GetCustomId() ) );
            m_guiPassDef->setAllLoadActions( Ogre::LoadAction::Clear );
            m_guiPassDef->setAllClearColours( clearColour );
            m_guiPassDef->mClearStencil = 0;
        }
        m_guiPassDef->SetCommands( m_commands, m_numCommands );

        Ogre::CompositorWorkspaceDef* workspaceDef = compositorManager->addWorkspaceDefinition( workspaceName );
        m_workspaceDefinitions.push_back( workspaceName );
        workspaceDef->connectExternal( 0, nodeDef->getName(), 0 );

        m_workspace = compositorManager->addWorkspace( m_sceneManager, m_window->getTexture(), m_camera, workspaceName, true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiPassRig::SetCommands( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands )
{GUCEF_TRACE;

    m_commands = commands;
    m_numCommands = numCommands;
    if ( GUCEF_NULL != m_guiPassDef )
        m_guiPassDef->SetCommands( commands, numCommands );
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::RenderFrame( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_fixture.GetRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == m_window )
        return false;

    m_capturing = true;
    m_captured = false;
    bool result = false;
    try
    {
        if ( root->_fireFrameStarted() )
        {
            m_sceneManager->updateSceneGraph();
            if ( root->_updateAllRenderTargets() )
            {
                m_sceneManager->clearFrameData();
                result = root->_fireFrameEnded();
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CGuiPassRig::RenderFrame: " << e.getFullDescription().c_str() );
    }
    m_capturing = false;
    return result && m_captured;
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::frameRenderingQueued( const Ogre::FrameEvent& evt )
{GUCEF_TRACE;

    if ( m_capturing && GUCEF_NULL != m_window )
    {
        m_image.convertFromTexture( m_window->getTexture(), 0, 0 );
        m_captured = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::PassesShareDepthStencil( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_workspace )
        return false;

    const Ogre::CompositorNodeVec& nodes = m_workspace->getNodeSequence();
    if ( nodes.empty() )
        return false;

    const Ogre::CompositorPassVec& passes = nodes[ 0 ]->_getPasses();
    Ogre::TextureGpu* depth = GUCEF_NULL;
    Ogre::TextureGpu* stencil = GUCEF_NULL;
    for ( size_t i=0; i<passes.size(); ++i )
    {
        const Ogre::RenderPassDescriptor* descriptor = passes[ i ]->getRenderPassDesc();
        if ( 0 == i )
        {
            depth = descriptor->mDepth.texture;
            stencil = descriptor->mStencil.texture;
        }
        else
        if ( descriptor->mDepth.texture != depth || descriptor->mStencil.texture != stencil )
            return false;
    }
    return GUCEF_NULL != depth;
}

/*-------------------------------------------------------------------------*/

bool
CGuiPassRig::GetPixel( GUCEF::UInt32 x, GUCEF::UInt32 y, Ogre::ColourValue& colour ) const
{GUCEF_TRACE;

    if ( x >= m_image.getWidth() || y >= m_image.getHeight() )
        return false;
    const Ogre::TextureBox box = m_image.getData( 0 );
    colour = box.getColourAt( x, y, 0, m_image.getPixelFormat() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGuiPassRig::Shutdown( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_fixture.GetRoot();
    if ( GUCEF_NULL == root )
        return;

    try
    {
        if ( m_frameListenerAdded )
        {
            root->removeFrameListener( this );
            m_frameListenerAdded = false;
        }

        RemoveWorkspace();
        Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
        if ( GUCEF_NULL != compositorManager )
        {
            for ( size_t i=0; i<m_workspaceDefinitions.size(); ++i )
                compositorManager->removeWorkspaceDefinition( m_workspaceDefinitions[ i ] );
            for ( size_t i=0; i<m_nodeDefinitions.size(); ++i )
                compositorManager->removeNodeDefinition( m_nodeDefinitions[ i ] );
            compositorManager->setCompositorPassProvider( GUCEF_NULL );
        }
        m_workspaceDefinitions.clear();
        m_nodeDefinitions.clear();

        m_material.Shutdown();

        if ( GUCEF_NULL != m_sceneManager )
        {
            m_sceneManager->destroyCamera( m_camera );
            root->destroySceneManager( m_sceneManager );
            m_sceneManager = GUCEF_NULL;
            m_camera = GUCEF_NULL;
        }

        if ( GUCEF_NULL != m_window )
        {
            m_fixture.DestroyWindow( m_window );
            m_window = GUCEF_NULL;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CGuiPassRig::Shutdown: " << e.getFullDescription().c_str() );
    }
    m_fixture.Shutdown();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
