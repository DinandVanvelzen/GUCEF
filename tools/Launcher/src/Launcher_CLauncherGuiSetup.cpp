/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUIMANAGER_H
#include "gucefGUI_CGUIManager.h"
#define GUCEF_GUI_CGUIMANAGER_H
#endif /* GUCEF_GUI_CGUIMANAGER_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTEXT_H
#include "CInputContext.h"
#define GUCEF_INPUT_CINPUTCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTCONTEXT_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#include "gucefGUI_CVideoSettings.h"

#include "Launcher_CLauncherGuiSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const GUCEF::UInt32 CLauncherGuiSetup::FramesPerSecond = 60;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The GUI drivers hand out the generic context; the drivers of the launcher derive their contexts from CGUIContext */
GUCEF::GUI::CGUIContext*
AsGuiContext( GUCEF::GUI::CIGUIContext* context )
{GUCEF_TRACE;

    return GUCEF_NULL != context ? context->AsGUIContext() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
AddMissing( GUCEF::CORE::CString& missing, const char* what )
{GUCEF_TRACE;

    if ( !missing.IsNULLOrEmpty() )
        missing += ", ";
    missing += what;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherGuiSetup::CLauncherGuiSetup( void )
    : m_window()
    , m_context()
    , m_overlay()
    , m_overlayInputAdapter( GUCEF_NULL )
    , m_videoSettings()
    , m_framesPerSecond( FramesPerSecond )
    , m_input( GUCEF_NULL )
    , m_inputAdapter( GUCEF_NULL )
    , m_guiDriver()
    , m_windowDriver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherGuiSetup::~CLauncherGuiSetup()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CLauncherGuiSetup::GetPlatformDrivers( GUCEF::CORE::CString& windowDriver, GUCEF::CORE::CString& inputDriver )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    windowDriver = "XWinGL";
    inputDriver = "XWINMSG";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    windowDriver = "Win32GL";
    inputDriver = "MSWINMSG";
    #else
    windowDriver.Clear();
    inputDriver.Clear();
    #endif
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CheckDrivers( const GUCEF::CORE::CString& guiDriver, bool windowed, GUCEF::CORE::CString& missing )
{GUCEF_TRACE;

    missing.Clear();
    GUCEF::GUI::CGuiGlobal* gui = GUCEF::GUI::CGuiGlobal::Instance();
    if ( GUCEF_NULL == gui->GetGuiManager().GetGuiDriver( guiDriver ) )
        AddMissing( missing, "Null" == guiDriver ? "guidriverNull" : "guidriverRmlUIOpenGL" );
    if ( windowed )
    {
        GUCEF::CORE::CString windowDriver;
        GUCEF::CORE::CString inputDriver;
        GetPlatformDrivers( windowDriver, inputDriver );
        if ( windowDriver.IsNULLOrEmpty() || gui->GetWindowManager().GetBackend( windowDriver ).IsNULL() )
            AddMissing( missing, "the window driver of the platform" );
        if ( inputDriver.IsNULLOrEmpty() || GUCEF::INPUT::CInputGlobal::Instance()->GetInputController().GetDriverByName( inputDriver ).IsNULL() )
            AddMissing( missing, "the input driver of the platform" );
    }
    else
    if ( "RmlUi" == guiDriver && gui->GetWindowManager().GetBackend( "EGL" ).IsNULL() )
    {
        AddMissing( missing, "guidriverEGL" );
    }
    return missing.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CreateContext( const GUCEF::CORE::CString& guiDriver, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    m_context = GUCEF::GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( guiDriver, m_window );
    GUCEF::GUI::CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
    {
        error = "the GUI driver \"" + guiDriver + "\" could not make a GUI";
        return false;
    }
    m_guiDriver = guiDriver;
    // the real size of the window: the layouts follow it (no fixed aspect)
    if ( m_window.IsNULL() )
        context->SetLogicalResolution( width, height );
    else
        context->SetLogicalResolution( 0, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CreateWindowed( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    return MakeWindow( title, width, height, GUCEF_NULL, error );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CreateWindowed( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    GUCEF::CORE::CValueList params;
    params.Set( "X", GUCEF::CORE::ToString( x ) );
    params.Set( "Y", GUCEF::CORE::ToString( y ) );
    return MakeWindow( title, width, height, &params, error );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::GetWindowGeometry( GUCEF::UInt32& width, GUCEF::UInt32& height, GUCEF::Int32& x, GUCEF::Int32& y, bool& hasPosition ) const
{GUCEF_TRACE;

    hasPosition = false;
    if ( m_window.IsNULL() )
        return false;
    width = m_window->GetWidth();
    height = m_window->GetHeight();
    const GUCEF::CORE::CString position = m_window->GetProperty( "POSITION" );
    const GUCEF::Int32 comma = position.HasChar( ',' );
    if ( comma > 0 )
    {
        x = GUCEF::CORE::StringToInt32( position.SubstrFromRange( 0, (GUCEF::UInt32) comma ) );
        y = GUCEF::CORE::StringToInt32( position.SubstrFromRange( (GUCEF::UInt32) comma + 1, position.Length() ) );
        hasPosition = true;
    }
    return width > 0 && height > 0;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::MakeWindow( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::CORE::CValueList* params, GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    Destroy();
    GUCEF::CORE::CString inputDriver;
    GetPlatformDrivers( m_windowDriver, inputDriver );
    GUCEF::GUI::TWindowManagerBackendPtr backend = GUCEF::GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_windowDriver );
    if ( backend.IsNULL() )
    {
        error = "there is no window driver for this platform";
        return false;
    }
    // the launcher draws at most GetFramesPerSecond() frames a second (60 by default): a frame holds the notification lock of the
    // pulse generator that the work on the pools needs now and then
    // full screen and vsync as the video settings say, at the size asked for
    GUCEF::GUI::CVideoSettings videoSettings( m_videoSettings );
    videoSettings.SetResolution( width, height, 24 );
    videoSettings.SetFrequency( m_framesPerSecond );
    m_window = backend->CreateWindowContext( title, videoSettings, params );
    if ( m_window.IsNULL() )
    {
        error = "the window could not be made";
        return false;
    }
    m_videoSettings = videoSettings;
    if ( !CreateContext( "RmlUi", width, height, error ) )
        return false;
    GUCEF::CORE::CValueList inputParams;
    inputParams.Set( "WINDOW", m_window->GetProperty( "WINDOW" ) );
    m_input = GUCEF::INPUT::CInputGlobal::Instance()->GetInputController().CreateContext( inputDriver, inputParams );
    if ( GUCEF_NULL == m_input )
    {
        error = "the input of the window could not be read";
        return false;
    }
    m_inputAdapter = GUCEF_NEW GUCEF::GUI::CGUIInputAdapter( *GetContext(), (GUCEF::Int32) m_input->GetID() );
    m_inputAdapter->Attach();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CreateHeadless( const GUCEF::CORE::CString& guiDriver, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    Destroy();
    if ( "RmlUi" == guiDriver )
    {
        GUCEF::GUI::TWindowManagerBackendPtr backend = GUCEF::GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "EGL" );
        if ( backend.IsNULL() )
        {
            error = "there is no offscreen window driver (guidriverEGL)";
            return false;
        }
        m_window = backend->CreateWindowContext( "Launcher", width, height, false );
        if ( m_window.IsNULL() )
        {
            error = "the offscreen window could not be made";
            return false;
        }
        m_windowDriver = "EGL";
    }
    return CreateContext( guiDriver, width, height, error );
}

/*-------------------------------------------------------------------------*/

GUCEF::GUI::CGUIContext*
CLauncherGuiSetup::GetContext( void ) const
{GUCEF_TRACE;

    return AsGuiContext( const_cast< GUCEF::GUI::TGuiContextPtr& >( m_context ).GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

GUCEF::GUI::CGUIContext*
CLauncherGuiSetup::CreateOverlay( GUCEF::CORE::CString& error )
{GUCEF_TRACE;

    if ( GUCEF_NULL != GetOverlay() )
        return GetOverlay();
    GUCEF::GUI::CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
    {
        error = "there is no GUI to put it over";
        return GUCEF_NULL;
    }
    m_overlay = GUCEF::GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( m_guiDriver, m_window );
    GUCEF::GUI::CGUIContext* overlay = GetOverlay();
    if ( GUCEF_NULL == overlay )
    {
        error = "the GUI driver \"" + m_guiDriver + "\" could not make a second GUI";
        return GUCEF_NULL;
    }
    if ( m_window.IsNULL() )
        overlay->SetLogicalResolution( context->GetLogicalWidth(), context->GetLogicalHeight() );
    else
        overlay->SetLogicalResolution( 0, 0 );
    overlay->SetLayer( 1 );
    if ( GUCEF_NULL != m_input )
    {
        m_overlayInputAdapter = GUCEF_NEW GUCEF::GUI::CGUIInputAdapter( *overlay, (GUCEF::Int32) m_input->GetID() );
        m_overlayInputAdapter->Attach();
    }
    return overlay;
}

/*-------------------------------------------------------------------------*/

GUCEF::GUI::CGUIContext*
CLauncherGuiSetup::GetOverlay( void ) const
{GUCEF_TRACE;

    return AsGuiContext( const_cast< GUCEF::GUI::TGuiContextPtr& >( m_overlay ).GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

void
CLauncherGuiSetup::SetVideoSettings( const GUCEF::GUI::CVideoSettings& settings )
{GUCEF_TRACE;

    m_videoSettings = settings;
}

/*-------------------------------------------------------------------------*/

const GUCEF::GUI::CVideoSettings&
CLauncherGuiSetup::GetVideoSettings( void ) const
{GUCEF_TRACE;

    return m_videoSettings;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::ApplyVideoSettings( const GUCEF::GUI::CVideoSettings& settings )
{GUCEF_TRACE;

    if ( m_window.IsNULL() || m_windowDriver.IsNULLOrEmpty() )
        return false;
    GUCEF::GUI::TWindowManagerBackendPtr backend = GUCEF::GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_windowDriver );
    if ( backend.IsNULL() || !backend->ApplyVideoSettings( m_window, settings ) )
        return false;
    m_videoSettings = settings;
    m_videoSettings.SetFrequency( m_framesPerSecond );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::SetFullscreen( bool fullscreen )
{GUCEF_TRACE;

    GUCEF::GUI::CVideoSettings settings( m_videoSettings );
    settings.SetFullscreenState( fullscreen );
    return ApplyVideoSettings( settings );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::IsFullscreen( void ) const
{GUCEF_TRACE;

    return m_videoSettings.GetFullscreenState();
}

/*-------------------------------------------------------------------------*/

void
CLauncherGuiSetup::SetFramesPerSecond( GUCEF::UInt32 framesPerSecond )
{GUCEF_TRACE;

    if ( framesPerSecond < 5 )
        framesPerSecond = 5;
    if ( framesPerSecond > 240 )
        framesPerSecond = 240;
    m_framesPerSecond = framesPerSecond;
    m_videoSettings.SetFrequency( framesPerSecond );
    if ( !m_window.IsNULL() )
    {
        // the window asked for its pulses with itself as the requestor: the same request with another interval replaces it
        GUCEF::CORE::CCoreGlobal::Instance()->GetPulseGenerator()->RequestPeriodicPulses( static_cast< void* >( m_window.GetPointerAlways() ), 1000 / framesPerSecond );
    }
}

/*-------------------------------------------------------------------------*/

GUCEF::Int32
CLauncherGuiSetup::GetInputContextId( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input ? (GUCEF::Int32) m_input->GetID() : -1;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherGuiSetup::CaptureToPng( const GUCEF::CORE::CString& path, GUCEF::CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF::GUI::CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
    {
        problem = "there is no GUI to capture";
        return false;
    }
    context->RenderFrame( 0 );
    GUCEF::IMAGE::TPixelMapPtr pixels;
    if ( !context->CaptureFrame( pixels ) || pixels.IsNULL() )
    {
        problem = "the GUI driver \"" + m_guiDriver + "\" could not capture a frame";
        return false;
    }
    return GUCEF::IMAGE::CPngImageCodec::WritePixelMapToFile( *pixels, path, problem );
}

/*-------------------------------------------------------------------------*/

void
CLauncherGuiSetup::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_overlayInputAdapter )
    {
        m_overlayInputAdapter->Detach();
        GUCEF_DELETE m_overlayInputAdapter;
        m_overlayInputAdapter = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_inputAdapter )
    {
        m_inputAdapter->Detach();
        GUCEF_DELETE m_inputAdapter;
        m_inputAdapter = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_input )
    {
        GUCEF::INPUT::CInputGlobal::Instance()->GetInputController().DestroyContext( m_input );
        m_input = GUCEF_NULL;
    }
    // the GUI goes before the window it draws in, the overlay first
    m_overlay.Unlink();
    m_context.Unlink();
    m_guiDriver.Clear();
    if ( !m_window.IsNULL() && !m_windowDriver.IsNULLOrEmpty() )
    {
        GUCEF::GUI::TWindowManagerBackendPtr backend = GUCEF::GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_windowDriver );
        if ( !backend.IsNULL() )
            backend->DestroyWindowContext( m_window );
    }
    m_window.Unlink();
    m_windowDriver.Clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
