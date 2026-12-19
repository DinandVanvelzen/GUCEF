/*
 *  OgreLineFixtureOgreNext: fixture plugin of the coexistence test, drives OgreNext without OgreNext types in its interface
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

#include <OgreWindow.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorWorkspace.h>

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#include "OgreLineFixtureOgreNext_CWindowSlot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWindowSlot::CWindowSlot( void )
    : m_name()
    , m_window()
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_hasWorkspaceDefinition( false )
    , m_overlay()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWindowSlot::~CWindowSlot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr&
CWindowSlot::GetWindowPointer( void )
{GUCEF_TRACE;

    return m_window;
}

/*-------------------------------------------------------------------------*/

GUIDRIVEROGRENEXT::COgreNextWindowContext*
CWindowSlot::GetWindowContext( void ) const
{GUCEF_TRACE;

    if ( m_window.IsNULL() || GUIDRIVEROGRENEXT::COgreNextWindowContext::ClassTypeName != m_window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< GUIDRIVEROGRENEXT::COgreNextWindowContext* >( const_cast< GUI::CWindowContext* >( m_window.GetPointerAlways() ) );
}

/*-------------------------------------------------------------------------*/

CQuadOverlay&
CWindowSlot::GetOverlay( void )
{GUCEF_TRACE;

    return m_overlay;
}

/*-------------------------------------------------------------------------*/

bool
CWindowSlot::Create( GUI::TWindowManagerBackendPtr& backend, UInt32 windowId, UInt32 width, UInt32 height,
                     const CORE::CString& renderer, const CORE::CString& platformBackend )
{GUCEF_TRACE;

    GUI::CVideoSettings settings;
    settings.SetResolution( width, height, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( renderer );
    // the frames are drawn by the test, not paced by the platform window
    settings.SetFrequency( 0 );
    CORE::CValueList params;
    params.Set( "PlatformBackend", platformBackend );
    m_window = backend->CreateWindowContext( "OgreLineFixtureOgreNext", settings, &params );
    GUIDRIVEROGRENEXT::COgreNextWindowContext* context = GetWindowContext();
    if ( GUCEF_NULL == context || GUCEF_NULL == context->GetOgreNextWindow() )
    {
        Destroy( backend );
        return false;
    }

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
    try
    {
        m_name = "OgreLineFixtureOgreNext/" + CORE::UInt32ToString( windowId );
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root )
        {
            Destroy( backend );
            return false;
        }
        m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, m_name.C_String() );
        m_camera = m_sceneManager->createCamera( m_name.C_String() );
        if ( !m_overlay.Initialize( root->getRenderSystem() ) || !SetClearColour( 0, 0, 0 ) )
        {
            Destroy( backend );
            return false;
        }
        context->RegisterOverlay( &m_overlay );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWindowSlot: " << e.getFullDescription() );
    }
    Destroy( backend );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWindowSlot::RemoveWorkspace( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    GUIDRIVEROGRENEXT::COgreNextWindowContext* context = GetWindowContext();
    if ( GUCEF_NULL == root )
        return;
    Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
    if ( GUCEF_NULL != m_workspace )
    {
        if ( GUCEF_NULL != context )
            context->RemoveFrameWorkspace( m_workspace );
        compositorManager->removeWorkspace( m_workspace );
    }
    m_workspace = GUCEF_NULL;
    if ( m_hasWorkspaceDefinition )
    {
        // the definition of the workspace and the node that createBasicWorkspaceDef() made for it under a name of its own
        compositorManager->removeWorkspaceDefinition( m_name.C_String() );
        const CORE::CString nodeSource = m_name + "/Node";
        const std::string nodeName = "AutoGen " + Ogre::IdString( nodeSource.C_String() ).getReleaseText();
        compositorManager->removeNodeDefinition( Ogre::IdString( nodeName ) );
    }
    m_hasWorkspaceDefinition = false;
}

/*-------------------------------------------------------------------------*/

void
CWindowSlot::Destroy( GUI::TWindowManagerBackendPtr& backend )
{GUCEF_TRACE;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* context = GetWindowContext();
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        try
        {
            if ( GUCEF_NULL != context )
                context->UnregisterOverlay( &m_overlay );
            RemoveWorkspace();
            m_overlay.Release();
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            if ( GUCEF_NULL != root && GUCEF_NULL != m_sceneManager )
            {
                m_sceneManager->destroyCamera( m_camera );
                root->destroySceneManager( m_sceneManager );
            }
            m_camera = GUCEF_NULL;
            m_sceneManager = GUCEF_NULL;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWindowSlot: " << e.getFullDescription() );
        }
    }
    if ( !m_window.IsNULL() )
        backend->DestroyWindowContext( m_window );
    m_window.Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CWindowSlot::SetClearColour( UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* context = GetWindowContext();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == context || GUCEF_NULL == root || GUCEF_NULL == m_sceneManager || GUCEF_NULL == context->GetOgreNextWindow() )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
    try
    {
        RemoveWorkspace();
        Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
        compositorManager->createBasicWorkspaceDef( m_name.C_String(), Ogre::ColourValue( r / 255.0f, g / 255.0f, b / 255.0f, 1.0f ) );
        m_hasWorkspaceDefinition = true;
        m_workspace = compositorManager->addWorkspace( m_sceneManager, context->GetOgreNextWindow()->getTexture(), m_camera, m_name.C_String(), true );
        if ( GUCEF_NULL == m_workspace )
            return false;
        context->AddFrameWorkspace( m_workspace );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWindowSlot: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRENEXT */
}; /* namespace GUCEF */
