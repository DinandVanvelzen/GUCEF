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

#include "OgreImage2.h"
#include "OgreTextureGpu.h"
#include "OgreTextureBox.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "OgreNextTest_CWindowFixture.h"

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

CWindowFixture::CWindowFixture( void )
    : Ogre::FrameListener()
    , m_environment()
    , m_renderSystem( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_workspaces()
    , m_workspaceDefinitions()
    , m_captureWindow( GUCEF_NULL )
    , m_captureX( 0 )
    , m_captureY( 0 )
    , m_captureColour()
    , m_captureImage( GUCEF_NULL )
    , m_captured( false )
    , m_frameListenerAdded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWindowFixture::~CWindowFixture()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CWindowFixture::Setup( const GUCEF::CORE::CString& pluginPath       ,
                       const Ogre::String& renderSystemName         ,
                       const Ogre::NameValuePairList& configOptions ,
                       GUCEF::CORE::CString& failure                )
{GUCEF_TRACE;

    try
    {
        m_environment.SetThreadListener();
        m_environment.CreateLogManager();
        m_environment.CreateRoot();
        Ogre::Root* root = m_environment.GetRoot();

        // an optional plug-in: a failure is logged and not thrown
        root->loadPlugin( pluginPath.C_String(), true, GUCEF_NULL );
        m_renderSystem = root->getRenderSystemByName( renderSystemName );
        if ( GUCEF_NULL == m_renderSystem )
        {
            failure = "the render system " + GUCEF::CORE::CString( renderSystemName.c_str() ) + " did not register from " + pluginPath;
            return false;
        }

        for ( Ogre::NameValuePairList::const_iterator i = configOptions.begin(); i != configOptions.end(); ++i )
            m_renderSystem->setConfigOption( (*i).first, (*i).second );
        root->setRenderSystem( m_renderSystem );
        root->initialise( false );

        root->addFrameListener( this );
        m_frameListenerAdded = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::Window*
CWindowFixture::CreateWindow( const Ogre::String& name                  ,
                              GUCEF::UInt32 width                       ,
                              GUCEF::UInt32 height                      ,
                              const Ogre::NameValuePairList& parameters ,
                              const Ogre::ColourValue& clearColour      ,
                              GUCEF::CORE::CString& failure             )
{GUCEF_TRACE;

    Ogre::Root* root = m_environment.GetRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == m_renderSystem )
        return GUCEF_NULL;

    Ogre::Window* window = GUCEF_NULL;
    try
    {
        window = root->createRenderWindow( name, width, height, false, &parameters );
        if ( GUCEF_NULL == window )
            return GUCEF_NULL;

        if ( GUCEF_NULL == m_sceneManager )
        {
            m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, "OgreNextTestWindows" );
            m_camera = m_sceneManager->createCamera( "OgreNextTestWindowsCamera" );
        }

        // one workspace definition for each window: its clear colour is part of the definition
        const Ogre::String definitionName = "OgreNextTestClear" + name;
        Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
        compositorManager->createBasicWorkspaceDef( definitionName, clearColour );
        m_workspaceDefinitions.push_back( definitionName );
        m_workspaces[ window ] = compositorManager->addWorkspace( m_sceneManager, window->getTexture(), m_camera, definitionName, true );
        return window;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    if ( GUCEF_NULL != window )
        DestroyWindow( window );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWindowFixture::DestroyWindow( Ogre::Window* window )
{GUCEF_TRACE;

    Ogre::Root* root = m_environment.GetRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == window )
        return;

    TWorkspaceMap::iterator i = m_workspaces.find( window );
    if ( i != m_workspaces.end() )
    {
        root->getCompositorManager2()->removeWorkspace( (*i).second );
        m_workspaces.erase( i );
    }
    m_renderSystem->destroyRenderWindow( window );
}

/*-------------------------------------------------------------------------*/

bool
CWindowFixture::RenderFrame( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_environment.GetRoot();
    if ( GUCEF_NULL == root )
        return false;

    try
    {
        if ( !root->_fireFrameStarted() )
            return false;
        if ( GUCEF_NULL != m_sceneManager )
            m_sceneManager->updateSceneGraph();
        if ( !root->_updateAllRenderTargets() )
            return false;
        if ( GUCEF_NULL != m_sceneManager )
            m_sceneManager->clearFrameData();
        return root->_fireFrameEnded();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CWindowFixture::RenderFrame: " << e.getFullDescription().c_str() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWindowFixture::CapturePixel( Ogre::Window* window, GUCEF::UInt32 x, GUCEF::UInt32 y, Ogre::ColourValue& colour )
{GUCEF_TRACE;

    if ( GUCEF_NULL == window )
        return false;

    window->setWantsToDownload( true );
    if ( !window->canDownloadData() )
        return false;

    m_captureWindow = window;
    m_captureX = x;
    m_captureY = y;
    m_captured = false;
    const bool rendered = RenderFrame();
    m_captureWindow = GUCEF_NULL;
    if ( rendered && m_captured )
    {
        colour = m_captureColour;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWindowFixture::CaptureImage( Ogre::Window* window, Ogre::Image2& image )
{GUCEF_TRACE;

    if ( GUCEF_NULL == window )
        return false;

    window->setWantsToDownload( true );
    if ( !window->canDownloadData() )
        return false;

    m_captureWindow = window;
    m_captureImage = &image;
    m_captured = false;
    const bool rendered = RenderFrame();
    m_captureWindow = GUCEF_NULL;
    m_captureImage = GUCEF_NULL;
    return rendered && m_captured;
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
CWindowFixture::DescribeWindow( Ogre::Window* window ) const
{GUCEF_TRACE;

    GUCEF::CORE::CString text;
    if ( GUCEF_NULL == window || GUCEF_NULL == window->getTexture() )
        return "no window";

    Ogre::TextureGpu* colour = window->getTexture();
    text = GUCEF::CORE::CString( "size=" ) + GUCEF::CORE::UInt32ToString( colour->getWidth() ) + "x" + GUCEF::CORE::UInt32ToString( colour->getHeight() ) +
           " colour=" + Ogre::PixelFormatGpuUtils::toString( colour->getPixelFormat() ) +
           " msaa=" + GUCEF::CORE::UInt32ToString( colour->getSampleDescription().getColourSamples() );
    Ogre::TextureGpu* depth = window->getDepthBuffer();
    if ( GUCEF_NULL != depth )
        text += GUCEF::CORE::CString( " depth=" ) + Ogre::PixelFormatGpuUtils::toString( depth->getPixelFormat() ) +
                " depthHasStencil=" + ( Ogre::PixelFormatGpuUtils::isStencil( depth->getPixelFormat() ) ? "yes" : "no" );
    else
        text += " depth=none";
    text += GUCEF::CORE::CString( " stencilTarget=" ) + ( GUCEF_NULL != window->getStencilBuffer() ? "yes" : "no" );
    return text;
}

/*-------------------------------------------------------------------------*/

void
CWindowFixture::Shutdown( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_environment.GetRoot();
    if ( GUCEF_NULL == root )
        return;

    try
    {
        if ( m_frameListenerAdded )
        {
            root->removeFrameListener( this );
            m_frameListenerAdded = false;
        }

        Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
        if ( GUCEF_NULL != compositorManager )
        {
            for ( TWorkspaceMap::iterator i = m_workspaces.begin(); i != m_workspaces.end(); ++i )
                compositorManager->removeWorkspace( (*i).second );
            for ( size_t n=0; n<m_workspaceDefinitions.size(); ++n )
                compositorManager->removeWorkspaceDefinition( m_workspaceDefinitions[ n ] );
        }
        m_workspaces.clear();
        m_workspaceDefinitions.clear();

        if ( GUCEF_NULL != m_sceneManager )
        {
            m_sceneManager->destroyCamera( m_camera );
            root->destroySceneManager( m_sceneManager );
            m_sceneManager = GUCEF_NULL;
            m_camera = GUCEF_NULL;
        }

        // the windows go with the render system; the Root is deleted by the environment with the plug-in still installed
        root->shutdown();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CWindowFixture::Shutdown: " << e.getFullDescription().c_str() );
    }

    m_renderSystem = GUCEF_NULL;
    m_environment.DestroyRoot();
    m_environment.DestroyLogManager();
    m_environment.ClearThreadListener();
}

/*-------------------------------------------------------------------------*/

Ogre::Root*
CWindowFixture::GetRoot( void )
{GUCEF_TRACE;

    return m_environment.GetRoot();
}

/*-------------------------------------------------------------------------*/

Ogre::RenderSystem*
CWindowFixture::GetRenderSystem( void )
{GUCEF_TRACE;

    return m_renderSystem;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
CWindowFixture::GetSceneManager( void )
{GUCEF_TRACE;

    return m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
CWindowFixture::GetCamera( void )
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

CEnvironment&
CWindowFixture::GetEnvironment( void )
{GUCEF_TRACE;

    return m_environment;
}

/*-------------------------------------------------------------------------*/

bool
CWindowFixture::frameRenderingQueued( const Ogre::FrameEvent& evt )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_captureWindow )
    {
        Ogre::TextureGpu* texture = m_captureWindow->getTexture();
        if ( GUCEF_NULL != m_captureImage )
        {
            m_captureImage->convertFromTexture( texture, 0, 0 );
            m_captured = true;
            return true;
        }
        Ogre::Image2 image;
        image.convertFromTexture( texture, 0, 0 );
        const Ogre::TextureBox box = image.getData( 0 );
        if ( m_captureX < image.getWidth() && m_captureY < image.getHeight() )
        {
            m_captureColour = box.getColourAt( m_captureX, m_captureY, 0, image.getPixelFormat() );
            m_captured = true;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
