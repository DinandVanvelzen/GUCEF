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

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#include "OgreLineFixtureOgre_CFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const EnginePluginGroup = "ogrelinefixtureogre";
const char* const WindowPluginGroup = "ogrelinefixtureogregui";

/** Pulses the application until the window has the width, about two seconds at most */
bool
PulseUntilWidth( CWindowSlot& slot, UInt32 width )
{GUCEF_TRACE;

    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    for ( UInt32 i=0; i<200; ++i )
    {
        pulseGenerator->ForceDirectPulse();
        GUIDRIVEROGRE::COgreWindowContext* context = slot.GetWindowContext();
        if ( GUCEF_NULL != context && GUCEF_NULL != context->GetOgreRenderWindow() && context->GetOgreRenderWindow()->getWidth() == width )
            return true;
        MT::PrecisionDelay( 10 );
    }
    return false;
}

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName, bool loadFailAllowed )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFixture::CFixture( void )
    : m_renderer()
    , m_started( false )
    , m_lastWindowId( 0 )
    , m_windows()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFixture::~CFixture()
{GUCEF_TRACE;

    StopLine();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFixture::GetLineName( void ) const
{GUCEF_TRACE;

    return "Ogre";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFixture::GetRenderer( void ) const
{GUCEF_TRACE;

    return m_renderer;
}

/*-------------------------------------------------------------------------*/

bool
CFixture::StartLine( const CORE::CString& renderer, CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_started )
    {
        reason = "the line is started already";
        return false;
    }
    PLUGINGLUE::OGRE::COgreGlobal* global = PLUGINGLUE::OGRE::COgreGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        reason = "the support library of Ogre 1.x did not start";
        return false;
    }
    const bool isVulkan = renderer.Equals( "Vulkan", false );
    const bool isD3D11 = renderer.Equals( "Direct3D 11", false );
    if ( !isVulkan && !isD3D11 && !renderer.Equals( "OpenGL", false ) )
    {
        reason = "the renderer " + renderer + " is not one the fixture uses";
        return false;
    }
    m_started = true;
    m_renderer = renderer;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", EnginePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, isVulkan ? "OgreRenderSystem_Vulkan" : ( isD3D11 ? "OgreRenderSystem_Direct3D11" : "OgreRenderSystem_GL3Plus" ), true );
    if ( isVulkan )
        AddPluginEntry( *group, "OgrePlugin_GLSLangProgramManager", true );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS", true );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE", true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& rootSetup = global->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( isVulkan ? "Vulkan Rendering Subsystem" : ( isD3D11 ? "Direct3D11 Rendering Subsystem" : "OpenGL 3+ Rendering Subsystem" ) );
    rootSetup.SetRenderSystems( renderSystems );
    if ( !rootSetup.CreateRoot() )
    {
        reason = "no Ogre 1.x Root";
        return false;
    }
    CORE::CString::StringVector available;
    rootSetup.GetAvailableRenderers( available );
    bool found = false;
    for ( size_t i=0; i<available.size(); ++i )
        found = found || available[ i ].Equals( renderer, false );
    if ( !found )
    {
        reason = "the renderer " + renderer + " is not available to Ogre 1.x on this system";
        return false;
    }

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/guidriverOgre", WindowPluginGroup, true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/guidriverOgre_d", WindowPluginGroup, true );
    if ( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" ).IsNULL() )
    {
        reason = "the window backend Ogre is not there";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFixture::StopLine( void )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    m_started = false;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    TWindowMap::iterator i = m_windows.begin();
    while ( i != m_windows.end() )
    {
        (*i).second->Destroy( backend );
        delete (*i).second;
        ++i;
    }
    m_windows.clear();
    backend.Unlink();

    {
        PLUGINGLUE::OGRE::COgreRenderContextScope scope;
        TTextureMap::iterator t = m_textures.begin();
        while ( t != m_textures.end() )
        {
            if ( GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
                Ogre::TextureManager::getSingleton().remove( (*t).second );
            (*t).second.reset();
            ++t;
        }
        m_textures.clear();
    }

    // the order of an application: the GUI and window plugins, the Root, the render system plugins
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( WindowPluginGroup );
    pluginControl.ClearMetaDataFromGroup( WindowPluginGroup );
    if ( GUCEF_NULL != PLUGINGLUE::OGRE::COgreGlobal::Instance() )
        PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    pluginControl.UnloadPluginGroup( EnginePluginGroup );
    pluginControl.ClearMetaDataFromGroup( EnginePluginGroup );
    m_renderer.Clear();
}

/*-------------------------------------------------------------------------*/

CWindowSlot*
CFixture::GetSlot( UInt32 windowId ) const
{GUCEF_TRACE;

    TWindowMap::const_iterator i = m_windows.find( windowId );
    return i == m_windows.end() ? GUCEF_NULL : (*i).second;
}

/*-------------------------------------------------------------------------*/

UInt32
CFixture::MakeWindow( UInt32 width, UInt32 height, const CORE::CString& platformBackend )
{GUCEF_TRACE;

    if ( !m_started )
        return 0;
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    if ( backend.IsNULL() )
        return 0;
    CWindowSlot* slot = new CWindowSlot();
    const UInt32 windowId = ++m_lastWindowId;
    if ( !slot->Create( backend, windowId, width, height, m_renderer, platformBackend ) )
    {
        delete slot;
        return 0;
    }
    m_windows[ windowId ] = slot;
    return windowId;
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
CFixture::GetWindowContext( UInt32 windowId )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    if ( GUCEF_NULL == slot )
        return GUI::TWindowContextPtr();
    return slot->GetWindowPointer();
}

/*-------------------------------------------------------------------------*/

bool
CFixture::CloseWindow( UInt32 windowId )
{GUCEF_TRACE;

    TWindowMap::iterator i = m_windows.find( windowId );
    if ( i == m_windows.end() )
        return false;
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    (*i).second->Destroy( backend );
    delete (*i).second;
    m_windows.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFixture::ResizeWindow( UInt32 windowId, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    if ( GUCEF_NULL == slot || backend.IsNULL() || GUCEF_NULL == slot->GetWindowContext() )
        return false;
    GUI::CVideoSettings settings = slot->GetWindowContext()->GetVideoSettings();
    settings.SetResolution( width, height, 32 );
    if ( !backend->ApplyVideoSettings( slot->GetWindowPointer(), settings ) )
        return false;
    return PulseUntilWidth( *slot, width );
}

/*-------------------------------------------------------------------------*/

bool
CFixture::SetClearColour( UInt32 windowId, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    return GUCEF_NULL != slot && slot->SetClearColour( r, g, b );
}

/*-------------------------------------------------------------------------*/

bool
CFixture::SetQuad( UInt32 windowId, Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    if ( GUCEF_NULL == slot )
        return false;
    PLUGINGLUE::OGRE::COgreRenderContextScope scope;
    return slot->GetOverlay().SetFlatQuad( x, y, width, height, r, g, b );
}

/*-------------------------------------------------------------------------*/

bool
CFixture::MakeTexture( const CORE::CString& textureName, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    if ( !m_started )
        return false;
    PLUGINGLUE::OGRE::COgreRenderContextScope scope;
    try
    {
        DropTexture( textureName );
        GUCEF::vector< UInt8 > pixels( (size_t) width * height * 4 );
        for ( size_t i=0; i<pixels.size(); i+=4 )
        {
            pixels[ i ] = r;
            pixels[ i+1 ] = g;
            pixels[ i+2 ] = b;
            pixels[ i+3 ] = 255;
        }
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName.C_String(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                                      width, height, 0, Ogre::PF_BYTE_RGBA );
        texture->getBuffer()->blitFromMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
        m_textures[ textureName ] = texture;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CFixture: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFixture::DropTexture( const CORE::CString& textureName )
{GUCEF_TRACE;

    TTextureMap::iterator i = m_textures.find( textureName );
    if ( i == m_textures.end() )
        return false;
    PLUGINGLUE::OGRE::COgreRenderContextScope scope;
    try
    {
        Ogre::TextureManager::getSingleton().remove( (*i).second );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CFixture: " << e.getFullDescription() );
    }
    (*i).second.reset();
    m_textures.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFixture::SetTextureQuad( UInt32 windowId, const CORE::CString& textureName, Int32 x, Int32 y, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    if ( GUCEF_NULL == slot )
        return false;
    PLUGINGLUE::OGRE::COgreRenderContextScope scope;
    if ( textureName.IsNULLOrEmpty() )
        return slot->GetOverlay().SetTexturedQuad( Ogre::TexturePtr(), 0, 0, 0, 0 );
    TTextureMap::const_iterator i = m_textures.find( textureName );
    if ( i == m_textures.end() )
        return false;
    return slot->GetOverlay().SetTexturedQuad( (*i).second, x, y, width, height );
}

/*-------------------------------------------------------------------------*/

bool
CFixture::RenderFrame( UInt32 windowId, COgreLineFixturePixels* pixels )
{GUCEF_TRACE;

    CWindowSlot* slot = GetSlot( windowId );
    if ( GUCEF_NULL == slot || GUCEF_NULL == slot->GetWindowContext() )
        return false;
    if ( GUCEF_NULL == pixels )
        return slot->GetWindowContext()->RenderFrame( GUCEF_NULL );
    IMAGE::TPixelMapPtr capture;
    if ( !slot->GetWindowContext()->RenderFrame( &capture ) || capture.IsNULL() )
        return false;
    pixels->Assign( capture->GetWidthInPixels(), capture->GetHeightInPixels(), capture->GetDataPtr() );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */
