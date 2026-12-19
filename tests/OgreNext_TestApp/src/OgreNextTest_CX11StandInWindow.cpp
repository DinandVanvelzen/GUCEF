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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CX11EVENTDISPATCHER_H
#include "gucefCORE_CX11EventDispatcher.h"
#define GUCEF_CORE_CX11EVENTDISPATCHER_H
#endif /* GUCEF_CORE_CX11EVENTDISPATCHER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "OgreNextTest_CX11StandInWindow.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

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

static bool g_xErrorSeen = false;

/** Records an X protocol error instead of ending the process, for the calls that ask about windows that may be gone */
static int
RecordXError( ::Display* display, ::XErrorEvent* error )
{
    g_xErrorSeen = true;
    return 0;
}

/*-------------------------------------------------------------------------*/

CX11StandInWindow::CX11StandInWindow( void )
    : GUCEF::CORE::CObservingNotifier()
    , m_window()
    , m_readDisplay( GUCEF_NULL )
    , m_resizeEvents( 0 )
    , m_madeWindow( false )
{GUCEF_TRACE;

    TEventCallback resize( this, &CX11StandInWindow::OnWindowResize );
    SubscribeTo( &m_window, GUCEF::CORE::CX11Window::WindowResizeEvent, resize );
}

/*-------------------------------------------------------------------------*/

CX11StandInWindow::~CX11StandInWindow()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Destroy();
    if ( GUCEF_NULL != m_readDisplay )
    {
        ::XCloseDisplay( m_readDisplay );
        m_readDisplay = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CX11StandInWindow::Create( const GUCEF::CORE::CString& title, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32 width, GUCEF::UInt32 height )
{GUCEF_TRACE;

    if ( m_madeWindow )
        return true;

    ::Display* display = GUCEF::CORE::CX11EventDispatcher::Instance()->GetDisplay();
    if ( GUCEF_NULL == display )
        return false;

    m_readDisplay = ::XOpenDisplay( GUCEF_NULL );
    if ( GUCEF_NULL == m_readDisplay )
        return false;

    // what CXWinGLWindowContext::InitializeWindow does without a graphics API: the default visual and its event mask
    const int screen = DefaultScreen( display );
    ::Visual* visual = DefaultVisual( display, screen );
    const int depth = DefaultDepth( display, screen );
    ::Colormap cmap = ::XCreateColormap( display, RootWindow( display, screen ), visual, AllocNone );
    ::XSetWindowAttributes swa;
    swa.colormap = cmap;
    swa.border_pixel = 0;
    swa.event_mask = ExposureMask | EnterWindowMask | StructureNotifyMask | SubstructureNotifyMask;
    ::Window window = ::XCreateWindow( display, RootWindow( display, screen ), (int) x, (int) y, width, height, 0, depth,
                                       InputOutput, visual, CWBorderPixel | CWColormap | CWEventMask, &swa );
    if ( 0 == window )
        return false;

    // the CX11Window turns the X events of the window into events of its own
    m_window.SetDisplay( display );
    m_window.SetScreen( screen );
    m_window.SetWindow( window );
    m_window.SetText( title );
    m_window.Show();
    ::XFlush( display );
    m_madeWindow = true;
    PumpEvents();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CX11StandInWindow::Destroy( void )
{GUCEF_TRACE;

    if ( m_madeWindow )
    {
        m_madeWindow = false;
        m_window.WindowDestroy();
    }
}

/*-------------------------------------------------------------------------*/

::Display*
CX11StandInWindow::GetDisplay( void ) const
{GUCEF_TRACE;

    return m_window.GetDisplay();
}

/*-------------------------------------------------------------------------*/

::Window
CX11StandInWindow::GetWindow( void ) const
{GUCEF_TRACE;

    return m_window.GetWindow();
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
CX11StandInWindow::GetProperty( const GUCEF::CORE::CString& propertyName ) const
{GUCEF_TRACE;

    if ( propertyName == "WINDOW" )
        return GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) m_window.GetWindow() );
    if ( propertyName == "DISPLAY" )
        return GUCEF::CORE::PointerToString( m_window.GetDisplay() );
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
CX11StandInWindow::GetClientSize( GUCEF::UInt32& width, GUCEF::UInt32& height ) const
{GUCEF_TRACE;

    int dummy, w, h;
    if ( m_window.GetClientArea( dummy, dummy, w, h ) )
    {
        width = (GUCEF::UInt32) w;
        height = (GUCEF::UInt32) h;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CX11StandInWindow::RequestSize( GUCEF::UInt32 width, GUCEF::UInt32 height )
{GUCEF_TRACE;

    ::XResizeWindow( m_window.GetDisplay(), m_window.GetWindow(), width, height );
    ::XFlush( m_window.GetDisplay() );
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CX11StandInWindow::GetResizeEventCount( void ) const
{GUCEF_TRACE;

    return m_resizeEvents;
}

/*-------------------------------------------------------------------------*/

void
CX11StandInWindow::PumpEvents( GUCEF::UInt32 pulses, GUCEF::UInt32 delayInMs )
{GUCEF_TRACE;

    GUCEF::CORE::PulseGeneratorPtr pulseGenerator = GUCEF::CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    for ( GUCEF::UInt32 i=0; i<pulses; ++i )
    {
        pulseGenerator->ForceDirectPulse();
        GUCEF::MT::PrecisionDelay( delayInMs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CX11StandInWindow::ReadPixel( ::Window window, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32& rgb )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_readDisplay )
        return false;

    ::XSync( m_readDisplay, False );
    g_xErrorSeen = false;
    ::XErrorHandler previousHandler = ::XSetErrorHandler( &RecordXError );
    ::XImage* image = ::XGetImage( m_readDisplay, window, x, y, 1, 1, AllPlanes, ZPixmap );
    ::XSync( m_readDisplay, False );
    ::XSetErrorHandler( previousHandler );
    if ( GUCEF_NULL == image || g_xErrorSeen )
    {
        if ( GUCEF_NULL != image )
            XDestroyImage( image );
        return false;
    }
    rgb = (GUCEF::UInt32) ( XGetPixel( image, 0, 0 ) & 0xFFFFFF );
    XDestroyImage( image );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CX11StandInWindow::GetWindowSize( ::Window window, GUCEF::UInt32& width, GUCEF::UInt32& height )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_readDisplay )
        return false;

    ::XSync( m_readDisplay, False );
    g_xErrorSeen = false;
    ::XErrorHandler previousHandler = ::XSetErrorHandler( &RecordXError );
    ::XWindowAttributes attributes;
    const bool found = 0 != ::XGetWindowAttributes( m_readDisplay, window, &attributes );
    ::XSync( m_readDisplay, False );
    ::XSetErrorHandler( previousHandler );
    if ( !found || g_xErrorSeen )
        return false;
    width = (GUCEF::UInt32) attributes.width;
    height = (GUCEF::UInt32) attributes.height;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CX11StandInWindow::WindowExists( ::Window window )
{GUCEF_TRACE;

    GUCEF::UInt32 width, height;
    return GetWindowSize( window, width, height );
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CX11StandInWindow::GetChildCount( ::Window window )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_readDisplay )
        return 0;

    ::XSync( m_readDisplay, False );
    ::Window root, parent;
    ::Window* children = GUCEF_NULL;
    unsigned int childCount = 0;
    if ( 0 == ::XQueryTree( m_readDisplay, window, &root, &parent, &children, &childCount ) )
        return 0;
    if ( GUCEF_NULL != children )
        ::XFree( children );
    return (GUCEF::UInt32) childCount;
}

/*-------------------------------------------------------------------------*/

void
CX11StandInWindow::OnWindowResize( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ++m_resizeEvents;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/
