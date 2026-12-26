/*
 *  guidriverWin32GL: module implementing GL based window management for Win32
 *  Copyright (C) 2002 - 2011.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <windows.h>
#include <GL/GL.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#include "gucefGUI_CWindowManagerBackend.h"
#define GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#endif /* GUCEF_GUI_CWINDOWMANAGERBACKEND_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "guidriverWin32GL_CWin32GLWindowContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERWIN32GL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** wglGetProcAddress, falling back to opengl32.dll for OpenGL 1.1 entry points */
static void*
GetGlProcAddress( const char* name )
{
    if ( GUCEF_NULL == name )
        return GUCEF_NULL;
    void* proc = (void*) ::wglGetProcAddress( name );
    if ( GUCEF_NULL == proc ||
         (void*) 0x1 == proc ||
         (void*) 0x2 == proc ||
         (void*) 0x3 == proc ||
         (void*) -1 == proc )
    {
        static HMODULE openglModule = ::GetModuleHandleW( L"opengl32.dll" );
        if ( GUCEF_NULL != openglModule )
            proc = (void*) ::GetProcAddress( openglModule, name );
        else
            proc = GUCEF_NULL;
    }
    return proc;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CWin32GLWindowContext::CWin32GLWindowContext( void )
    : CWindowContext()         ,
      m_guiContext()           ,
      m_id()                   ,
      m_name()                 ,
      m_window()               ,
      m_renderContext( GUCEF_NULL )  ,
      m_deviceContext( GUCEF_NULL )  ,
      m_normalWidth( 0 )       ,
      m_normalHeight( 0 )
{GUCEF_TRACE;

    SubscribeTo( &m_window );
}

/*-------------------------------------------------------------------------*/

CWin32GLWindowContext::~CWin32GLWindowContext()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CWin32GLWindowContext::SetGuiContext( GUI::TGuiContextPtr& context )
{GUCEF_TRACE;

    m_guiContext = context;
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CWin32GLWindowContext::GetGuiContext( void )
{GUCEF_TRACE;

    return m_guiContext;
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
CWin32GLWindowContext::GetID( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::IsActive( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

GUI::CString
CWin32GLWindowContext::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CWin32GLWindowContext::Shutdown( void )
{GUCEF_TRACE;

	CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    pulseGenerator->RequestStopOfPeriodicUpdates( this );
    UnsubscribeFrom( pulseGenerator.GetPointerAlways() );
    
    if ( GUCEF_NULL != m_renderContext )
	{
        // the window is no owner from here on; it releases its context when it is the active owner of this thread. The
        // context can also be current without the arbiter
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().UnregisterOwner( this );
        ReleaseThreadCurrentContext();
		wglDeleteContext( m_renderContext );
		m_renderContext = GUCEF_NULL;
	}

	if ( GUCEF_NULL != m_deviceContext )
	{
		ReleaseDC( m_window.GetHwnd(), m_deviceContext );
		m_deviceContext = GUCEF_NULL;
	}

    if ( GUCEF_NULL != m_window.GetHwnd() )
    {
        CORE::CMsWin32Window::UnregisterWindowClass( m_window.GetText() );
        m_window.WindowDestroy();
    }
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
CWin32GLWindowContext::GetWidth( void ) const
{GUCEF_TRACE;

    int dummy;
    int width;
    if ( m_window.GetClientArea( dummy, dummy, width, dummy ) )
    {
        return (GUI::UInt32) width;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
CWin32GLWindowContext::GetHeight( void ) const
{GUCEF_TRACE;
    
    int dummy;
    int height;
    if ( m_window.GetClientArea( dummy, dummy, dummy, height ) )
    {
        return (GUI::UInt32) height;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

GUI::CString
CWin32GLWindowContext::GetProperty( const GUI::CString& propertyName ) const
{GUCEF_TRACE;

    if ( propertyName == "WINDOW" )
    {
        return CORE::PointerToString( m_window.GetHwnd() );
    }
    if ( propertyName == "GRAPHICS_API" )
    {
        return GUI::CWindowManagerBackend::GraphicsApiGL;
    }
    if ( propertyName == "GL_GETPROCADDRESS" )
    {
        return CORE::PointerToString( (const void*) &GetGlProcAddress );
    }
    if ( propertyName == "GL_FRAMEBUFFER" )
    {
        return "0";
    }
    if ( propertyName == "GL_API" )
    {
        return "GL";
    }
    if ( propertyName == "GL_VERSION" )
    {
        return "3.3";
    }
    if ( propertyName == "MAXIMIZED" )
    {
        return m_window.IsMaximized() ? "true" : "false";
    }
    if ( propertyName == "BORDERLESS" )
    {
        return m_window.GetBorderlessStatus() ? "true" : "false";
    }
    if ( propertyName == "NORMAL_SIZE" )
    {
        if ( m_normalWidth > 0 && m_normalHeight > 0 )
            return CORE::UInt32ToString( m_normalWidth ) + "x" + CORE::UInt32ToString( m_normalHeight );
        return GUI::CString();
    }
    return GUI::CString(); 
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::SetSystemCursorVisible( bool visible )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_window.GetHwnd() )
        return false;
    m_window.SetCursorVisible( visible );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::SetSystemCursorShape( GUI::TCursorShape shape )
{GUCEF_TRACE;

    HWND window = m_window.GetHwnd();
    if ( GUCEF_NULL == window )
        return false;

    LPCTSTR resource = IDC_ARROW;
    switch ( shape )
    {
        case GUI::CURSORSHAPE_ARROW: resource = IDC_ARROW; break;
        case GUI::CURSORSHAPE_TEXT: resource = IDC_IBEAM; break;
        case GUI::CURSORSHAPE_RESIZE_ALL: resource = IDC_SIZEALL; break;
        case GUI::CURSORSHAPE_RESIZE_NS: resource = IDC_SIZENS; break;
        case GUI::CURSORSHAPE_RESIZE_EW: resource = IDC_SIZEWE; break;
        case GUI::CURSORSHAPE_RESIZE_NESW: resource = IDC_SIZENESW; break;
        case GUI::CURSORSHAPE_RESIZE_NWSE: resource = IDC_SIZENWSE; break;
        case GUI::CURSORSHAPE_HAND: resource = IDC_HAND; break;
        case GUI::CURSORSHAPE_WAIT: resource = IDC_WAIT; break;
        case GUI::CURSORSHAPE_PROGRESS: resource = IDC_APPSTARTING; break;
        case GUI::CURSORSHAPE_NOT_ALLOWED: resource = IDC_NO; break;
        default: break;
    }

    // the cursor of the window class is what Windows puts back whenever the pointer moves, so it is the class that is changed
    HCURSOR cursor = ::LoadCursor( GUCEF_NULL, resource );
    if ( GUCEF_NULL == cursor )
        return false;
    ::SetClassLongPtr( window, GCLP_HCURSOR, (LONG_PTR) cursor );
    m_window.SetCursorHandle( cursor );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::Initialize( const GUI::CString& title                ,
                                   const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    // Do not initialize twice
    Shutdown();

    if ( !CORE::CMsWin32Window::RegisterWindowClass( GetClassTypeName() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Could not register window class" );
        return false;
    }

    // First create a regular Win32 window
    if ( m_window.WindowCreate( GetClassTypeName()                          ,
                                title                                       ,
                                0                                           ,
                                0                                           ,
                                videoSettings.GetResolutionWidthInPixels()  ,
                                videoSettings.GetResolutionHeightInPixels() ) )
    {
        // Display the new window
        m_window.Show();
        m_window.SendToForegound();
        m_window.GrabFocus();

	    // Now proceed with setting up the OpenGL specifics
        m_deviceContext = GetDC( m_window.GetHwnd() );
	    if ( GUCEF_NULL == m_deviceContext )
	    {
		    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Could not obtain window device context" );
            Shutdown();
		    return false;
	    }

	    PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	    memset( &pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor) );
	    pixelFormatDescriptor.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	    pixelFormatDescriptor.nVersion = 1;
	    pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	    pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	    pixelFormatDescriptor.cColorBits = 32;
	    pixelFormatDescriptor.cRedBits = 8;
	    pixelFormatDescriptor.cGreenBits = 8;
	    pixelFormatDescriptor.cBlueBits = 8;
	    pixelFormatDescriptor.cAlphaBits = 8;
	    pixelFormatDescriptor.cDepthBits = 24;
	    pixelFormatDescriptor.cStencilBits = 8;

	    int pixelFormat = ChoosePixelFormat( m_deviceContext, &pixelFormatDescriptor );
	    if ( 0 == pixelFormat )
	    {
		    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Failed to get the desired pixel format" );
		    Shutdown();
            return false;
	    }

	    if ( FALSE == SetPixelFormat( m_deviceContext, pixelFormat, &pixelFormatDescriptor ) )
	    {
		    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Could not set pixel format" );
		    Shutdown();
            return false;
	    }

	    m_renderContext = wglCreateContext( m_deviceContext );
	    if ( GUCEF_NULL == m_renderContext )
	    { 
		    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Could not create OpenGL rendering context" );
		    Shutdown();
            return false;
	    }
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().RegisterOwner( this );

        if ( !MakeGraphicsContextCurrent() )
	    {
		    Shutdown();
            return false;
	    }

        // Set up the GL state.
        glClearColor(0, 0, 0, 1);
        //glEnableClientState(GL_VERTEX_ARRAY);
        //glEnableClientState(GL_COLOR_ARRAY);
        glViewport( 0, 0, videoSettings.GetResolutionWidthInPixels(), videoSettings.GetResolutionHeightInPixels() );

        //glEnable(GL_BLEND);
        //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, GetWidth(), GetHeight(), 0, -1, 1);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

        ApplySwapInterval( videoSettings.GetVSyncState() );
        m_normalWidth = videoSettings.GetResolutionWidthInPixels();
        m_normalHeight = videoSettings.GetResolutionHeightInPixels();
        if ( videoSettings.GetBorderlessState() )
            m_window.SetBorderlessStatus( true );
        else if ( videoSettings.GetFullscreenState() )
            m_window.SetFullscreenStatus( true );
        else if ( videoSettings.GetMaximizedState() )
        {
            m_window.Maximize();
            const GUI::UInt32 w = GetWidth();
            const GUI::UInt32 h = GetHeight();
            if ( w > 0 && h > 0 )
            {
                glViewport( 0, 0, w, h );
                glMatrixMode( GL_PROJECTION );
                glLoadIdentity();
                glOrtho( 0, w, h, 0, -1, 1 );
                glMatrixMode( GL_MODELVIEW );
                glLoadIdentity();
            }
        }

        // Grab the main app pulse generator and set the update interval for the context to the desired refresh rate
        // (no frequency in the settings: the usual 60 frames a second)
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator(); 
        pulseGenerator->RequestPeriodicPulses( this, 1000 / ( videoSettings.GetFrequency() > 0 ? videoSettings.GetFrequency() : 60 ) );
        SubscribeTo( pulseGenerator.GetPointerAlways() );

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Succesfully created OpenGL rendering context" );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::MakeGraphicsContextCurrent( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderContext )
        return false;
    // the arbiter lets the owner that is active on this thread release its context first; code that knows no arbiter can
    // have made another context current since this window was activated
    CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().Activate( this );
    return IsContextCurrent() || BindContext();
}

/*-------------------------------------------------------------------------*/

void
CWin32GLWindowContext::ReleaseThreadCurrentContext( void )
{GUCEF_TRACE;

    if ( IsContextCurrent() )
        ::wglMakeCurrent( GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CWin32GLWindowContext::RestoreThreadCurrentContext( void )
{GUCEF_TRACE;

    BindContext();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWin32GLWindowContext::GetThreadCurrentContextOwnerName( void ) const
{GUCEF_TRACE;

    static const CORE::CString ownerName = "Win32GL window";
    return ownerName;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::IsContextCurrent( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_renderContext && ::wglGetCurrentContext() == m_renderContext && ::wglGetCurrentDC() == m_deviceContext;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::BindContext( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderContext || GUCEF_NULL == m_deviceContext )
        return false;
    if ( FALSE == ::wglMakeCurrent( m_deviceContext, m_renderContext ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Win32GLWindowContext: Could not make OpenGL rendering context current" );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "Win32GLWindowContext: Made context " << CORE::PointerToString( m_renderContext ) << " active for device context " << CORE::PointerToString( m_deviceContext ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::ApplySwapInterval( bool vsync )
{GUCEF_TRACE;

    typedef BOOL ( WINAPI *TSwapIntervalEXT )( int );
    TSwapIntervalEXT swapIntervalEXT = (TSwapIntervalEXT) wglGetProcAddress( "wglSwapIntervalEXT" );
    if ( GUCEF_NULL == swapIntervalEXT )
        return false;
    return FALSE != swapIntervalEXT( vsync ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CWin32GLWindowContext::ApplyVideoSettings( const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_window.GetHwnd() || GUCEF_NULL == m_renderContext )
        return false;
    if ( !MakeGraphicsContextCurrent() )
        return false;
    ApplySwapInterval( videoSettings.GetVSyncState() );
    if ( videoSettings.GetBorderlessState() )
    {
        m_window.SetBorderlessStatus( true );
    }
    else if ( videoSettings.GetFullscreenState() )
    {
        m_window.SetFullscreenStatus( true );
    }
    else
    {
        m_window.SetBorderlessStatus( false );
        m_window.SetFullscreenStatus( false );
        if ( videoSettings.GetMaximizedState() )
        {
            m_window.Maximize();
        }
        else
        {
            if ( m_window.IsMaximized() )
                m_window.Restore();
            if ( videoSettings.GetResolutionWidthInPixels() > 0 && videoSettings.GetResolutionHeightInPixels() > 0 )
            {
                m_window.ClientAreaResize( (int) videoSettings.GetResolutionWidthInPixels(), (int) videoSettings.GetResolutionHeightInPixels() );
                m_normalWidth = videoSettings.GetResolutionWidthInPixels();
                m_normalHeight = videoSettings.GetResolutionHeightInPixels();
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWin32GLWindowContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static CORE::CString classTypeName = "GUCEF::GUIDRIVERWIN32GL::CWin32GLWindowContext";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CWin32GLWindowContext::OnNotify( CORE::CNotifier* notifier   ,
                                 const CORE::CEvent& eventID ,
                                 CORE::CICloneable* evenData )
{GUCEF_TRACE;

    if ( ( eventID == CORE::CPulseGenerator::PulseEvent )      ||
         ( eventID == CORE::CMsWin32Window::WindowPaintEvent ) )
    {
        // Make sure this context is the current context
        if ( MakeGraphicsContextCurrent() )
        {
            // Clear the screen in preparation for the redraw
            glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
            glViewport( 0, 0, GetWidth(), GetHeight() );

            // Notify that we are going to redraw the window
            NotifyObservers( WindowContextRedrawEvent );        
            
            // Swap our front and back buffers
            ::SwapBuffers( m_deviceContext );
        }
    }
    else
    if ( eventID == CORE::CMsWin32Window::WindowResizeEvent )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Window resize event received" );
        const GUI::UInt32 w = GetWidth();
        const GUI::UInt32 h = GetHeight();
        if ( !m_window.GetFullscreenStatus() && !m_window.GetBorderlessStatus() && !m_window.IsMaximized() && w > 0 && h > 0 )
        {
            m_normalWidth = w;
            m_normalHeight = h;
        }
        if ( MakeGraphicsContextCurrent() )
            glViewport( 0, 0, w, h );
        NotifyObservers( WindowContextSizeEvent );
    }
    else
    if ( eventID == CORE::CMsWin32Window::WindowActivationEvent )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Window activation event received" );
        MakeGraphicsContextCurrent();
        NotifyObservers( WindowContextActivateEvent );
    }
    else
    if ( eventID == CORE::CMsWin32Window::WindowCloseEvent )
    {
        // CMsWin32Window destroys the window right after this: notify observers before tearing down the context
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Window close event received" );
        NotifyObservers( WindowContextCloseRequestEvent );
        Shutdown();
    }
    else
    if ( eventID == CORE::CMsWin32Window::WindowDestroyEvent )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Win32GLWindowContext: Window destroy event received" );
        Shutdown();
    }
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUIDRIVERWIN32GL */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
