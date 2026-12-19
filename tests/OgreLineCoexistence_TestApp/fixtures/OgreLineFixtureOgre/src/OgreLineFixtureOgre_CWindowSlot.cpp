/*
 *  OgreLineFixtureOgre: fixture plugin of the coexistence test, drives Ogre 1.x without Ogre types in its interface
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

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#include "OgreLineFixtureOgre_CWindowSlot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWindowSlot::CWindowSlot( void )
    : m_name()
    , m_window()
    , m_sceneManager( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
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

GUIDRIVEROGRE::COgreWindowContext*
CWindowSlot::GetWindowContext( void ) const
{GUCEF_TRACE;

    if ( m_window.IsNULL() || GUIDRIVEROGRE::COgreWindowContext::ClassTypeName != m_window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< GUIDRIVEROGRE::COgreWindowContext* >( const_cast< GUI::CWindowContext* >( m_window.GetPointerAlways() ) );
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
    params.Set( GUIDRIVEROGRE::COgreWindowContext::PlatformBackendParameterName, platformBackend );
    m_window = backend->CreateWindowContext( "OgreLineFixtureOgre", settings, &params );
    GUIDRIVEROGRE::COgreWindowContext* context = GetWindowContext();
    if ( GUCEF_NULL == context || GUCEF_NULL == context->GetOgreRenderWindow() )
    {
        Destroy( backend );
        return false;
    }

    PLUGINGLUE::OGRE::COgreRenderContextScope scope;
    try
    {
        m_name = "OgreLineFixtureOgre/" + CORE::UInt32ToString( windowId );
        Ogre::Root& root = Ogre::Root::getSingleton();
        m_sceneManager = root.createSceneManager( "DefaultSceneManager", m_name );
        Ogre::Camera* camera = m_sceneManager->createCamera( m_name );
        m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( camera );
        m_viewport = context->GetOgreRenderWindow()->addViewport( camera );
        m_viewport->setBackgroundColour( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1.0f ) );
        m_viewport->setOverlaysEnabled( false );
        if ( !m_overlay.Initialize() )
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
CWindowSlot::Destroy( GUI::TWindowManagerBackendPtr& backend )
{GUCEF_TRACE;

    GUIDRIVEROGRE::COgreWindowContext* context = GetWindowContext();
    {
        PLUGINGLUE::OGRE::COgreRenderContextScope scope;
        try
        {
            if ( GUCEF_NULL != context )
                context->UnregisterOverlay( &m_overlay );
            m_overlay.Release();
            if ( GUCEF_NULL != context && GUCEF_NULL != context->GetOgreRenderWindow() && GUCEF_NULL != m_viewport )
                context->GetOgreRenderWindow()->removeViewport( m_viewport->getZOrder() );
            m_viewport = GUCEF_NULL;
            if ( GUCEF_NULL != m_sceneManager )
                Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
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

    if ( GUCEF_NULL == m_viewport )
        return false;
    m_viewport->setBackgroundColour( Ogre::ColourValue( r / 255.0f, g / 255.0f, b / 255.0f, 1.0f ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */
