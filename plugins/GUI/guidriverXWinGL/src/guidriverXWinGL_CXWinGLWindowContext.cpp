/*
 *  guidriverXWinGL: module implementing GL based window management for X11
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

#include <GL/glx.h>
#include <X11/Xatom.h>
#include <X11/Xutil.h>
#include <X11/cursorfont.h>
#include <limits.h>
#include <unistd.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_CX11EVENTDISPATCHER_H
#include "gucefCORE_CX11EventDispatcher.h"
#define GUCEF_CORE_CX11EVENTDISPATCHER_H
#endif /* GUCEF_CORE_CX11EVENTDISPATCHER_H ? */

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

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

#include "guidriverXWinGL_CXWinGLWindowContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERXWINGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** glXGetProcAddressARB as the GL_GETPROCADDRESS property hands it out */
static void*
GetGlProcAddress( const char* name )
{
    return (void*) glXGetProcAddressARB( (const GLubyte*) name );
}

/** The name of the program: what the startup id of a browser that is launched names as its launcher */
static CORE::CString
ProgramName( void )
{
    char path[ PATH_MAX ];
    const ssize_t length = ::readlink( "/proc/self/exe", path, sizeof( path ) - 1 );
    if ( length <= 0 )
        return "gucef";
    path[ length ] = '\0';
    return CORE::ExtractFilename( CORE::CString( path ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CXWinGLWindowContext::CXWinGLWindowContext( void )
    : CWindowContext()         ,
      m_guiContext()           ,
      m_id()                   ,
      m_name()                 ,
      m_window()               ,
      m_renderContext( GUCEF_NULL )  ,
      m_isCoreProfile( false ) ,
      m_graphicsApiNone( false ) ,
      m_shown( false )         ,
      m_activation( GUCEF_NULL )
{GUCEF_TRACE;

    TEventCallback paint( this, &CXWinGLWindowContext::OnWindowPaint );
    SubscribeTo( &m_window, CORE::CX11Window::WindowPaintEvent, paint );
    TEventCallback resize( this, &CXWinGLWindowContext::OnWindowResize );
    SubscribeTo( &m_window, CORE::CX11Window::WindowResizeEvent, resize );
    TEventCallback close( this, &CXWinGLWindowContext::OnWindowClose );
    SubscribeTo( &m_window, CORE::CX11Window::WindowCloseEvent, close );
    TEventCallback activation( this, &CXWinGLWindowContext::OnWindowActivation );
    SubscribeTo( &m_window, CORE::CX11Window::WindowActivationEvent, activation );
}

/*-------------------------------------------------------------------------*/

CXWinGLWindowContext::~CXWinGLWindowContext()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::SetGuiContext( GUI::TGuiContextPtr& context )
{GUCEF_TRACE;

    m_guiContext = context;
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CXWinGLWindowContext::GetGuiContext( void )
{GUCEF_TRACE;

    return m_guiContext;
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
CXWinGLWindowContext::GetID( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::IsActive( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

GUI::CString
CXWinGLWindowContext::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::Shutdown( void )
{GUCEF_TRACE;

	CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    pulseGenerator->RequestStopOfPeriodicUpdates( this );
    UnsubscribeFrom( pulseGenerator.GetPointerAlways() );

    if ( GUCEF_NULL != m_activation )
    {
        if ( CORE::GetActivationTokenProvider() == m_activation )
            CORE::SetActivationTokenProvider( GUCEF_NULL );
        delete m_activation;
        m_activation = GUCEF_NULL;
    }

    if ( GUCEF_NULL != m_renderContext )
    {
        ::Display* display = CORE::CX11EventDispatcher::Instance()->GetDisplay();
        // the window is no owner from here on; it releases its context when it is the active owner of this thread. The
        // context can also be current without the arbiter
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().UnregisterOwner( this );
        ReleaseThreadCurrentContext();
        if ( GUCEF_NULL != display )
            glXDestroyContext( display, (GLXContext) m_renderContext );
        m_renderContext = GUCEF_NULL;
    }
    if ( 0 != m_window.GetWindow() )
    {
        m_window.WindowDestroy();
    }
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
CXWinGLWindowContext::GetWidth( void ) const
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
CXWinGLWindowContext::GetHeight( void ) const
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
CXWinGLWindowContext::GetProperty( const GUI::CString& propertyName ) const
{GUCEF_TRACE;

    if ( propertyName == "WINDOW" )
    {
        return CORE::UInt32ToString( m_window.GetWindow() );
    }
    if ( propertyName == "DISPLAY" )
    {
        return CORE::PointerToString( m_window.GetDisplay() );
    }
    if ( propertyName == "GRAPHICS_API" )
    {
        return m_graphicsApiNone ? GUI::CWindowManagerBackend::GraphicsApiNone : GUI::CWindowManagerBackend::GraphicsApiGL;
    }
    if ( m_graphicsApiNone && propertyName.StartsWith( "GL_" ) )
    {
        // no GL context: the GL properties are not offered
        return GUI::CString();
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
        return m_isCoreProfile ? "3.3" : "1.x";
    }
    if ( propertyName == "POSITION" )
    {
        // where the frame of the window is on the screen: what Initialize() takes as X and Y to put it there again
        ::Display* display = m_window.GetDisplay();
        if ( GUCEF_NULL == display || 0 == m_window.GetWindow() )
            return GUI::CString();
        int x = 0, y = 0;
        ::Window child = 0;
        if ( !::XTranslateCoordinates( display, m_window.GetWindow(), DefaultRootWindow( display ), 0, 0, &x, &y, &child ) )
            return GUI::CString();
        // the decoration of a window manager that says how large it is (_NET_FRAME_EXTENTS: left, right, top, bottom)
        ::Atom extentsAtom = ::XInternAtom( display, "_NET_FRAME_EXTENTS", True );
        if ( None != extentsAtom )
        {
            ::Atom type = None;
            int format = 0;
            unsigned long count = 0, after = 0;
            unsigned char* data = GUCEF_NULL;
            if ( Success == ::XGetWindowProperty( display, m_window.GetWindow(), extentsAtom, 0, 4, False, XA_CARDINAL, &type, &format, &count, &after, &data ) &&
                 GUCEF_NULL != data && 4 == count && 32 == format )
            {
                const long* extents = (const long*) data;
                x -= (int) extents[ 0 ];
                y -= (int) extents[ 2 ];
            }
            if ( GUCEF_NULL != data )
                ::XFree( data );
        }
        return CORE::Int32ToString( x ) + "," + CORE::Int32ToString( y );
    }
    return GUI::CString();
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::Initialize( const GUI::CString& title                ,
                                  const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    return Initialize( title, videoSettings, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::Initialize( const GUI::CString& title                ,
                                  const GUI::CVideoSettings& videoSettings ,
                                  const CORE::CValueList* params           )
{GUCEF_TRACE;

    // Do not initialize twice
    Shutdown();

    // what draws in the window: the GL context of this driver, or something else that makes its surface from the window
    const GUI::CString graphicsApi = GUI::CWindowManagerBackend::GetRequestedGraphicsApi( params );
    if ( !graphicsApi.IsNULLOrEmpty() && GUI::CWindowManagerBackend::GraphicsApiGL != graphicsApi && GUI::CWindowManagerBackend::GraphicsApiNone != graphicsApi )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: The graphics API \"" << graphicsApi << "\" is not supported, no window is made" );
        return false;
    }
    m_graphicsApiNone = GUI::CWindowManagerBackend::GraphicsApiNone == graphicsApi;

    // First get access to the display
    ::Display* display = CORE::CX11EventDispatcher::Instance()->GetDisplay();
    if ( GUCEF_NULL == display )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Could not open display" );
        return false;
    }

    if ( m_graphicsApiNone )
        return InitializeWindow( title, videoSettings, params, display, GUCEF_NULL );

    // Now proceed with setting up the OpenGL specifics
    int dummy = 0;
    if ( 0 == glXQueryExtension( display, &dummy, &dummy ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: X server has no OpenGL GLX extension" );
        Shutdown();
        return false;
    }

    // a double buffered RGBA configuration with a stencil buffer (the GUI renderers clip with it)
    static const int frameBufferAttributes[] = { GLX_X_RENDERABLE, True, GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT, GLX_RENDER_TYPE, GLX_RGBA_BIT,
                                                 GLX_RED_SIZE, 8, GLX_GREEN_SIZE, 8, GLX_BLUE_SIZE, 8, GLX_ALPHA_SIZE, 8,
                                                 GLX_STENCIL_SIZE, 8, GLX_DOUBLEBUFFER, True, None };
    XVisualInfo* vi = GUCEF_NULL;
    GLXContext cx = GUCEF_NULL;
    int configCount = 0;
    GLXFBConfig* configs = glXChooseFBConfig( display, DefaultScreen( display ), frameBufferAttributes, &configCount );
    if ( GUCEF_NULL != configs && configCount > 0 )
    {
        vi = glXGetVisualFromFBConfig( display, configs[ 0 ] );

        // OpenGL 3.3 core, what the renderers of the GUI drivers draw with
        typedef GLXContext ( *TCreateContextAttribs )( ::Display*, GLXFBConfig, GLXContext, Bool, const int* );
        TCreateContextAttribs createContextAttribs = (TCreateContextAttribs) glXGetProcAddressARB( (const GLubyte*) "glXCreateContextAttribsARB" );
        if ( GUCEF_NULL != createContextAttribs && GUCEF_NULL != vi )
        {
            static const int contextAttributes[] = { GLX_CONTEXT_MAJOR_VERSION_ARB, 3, GLX_CONTEXT_MINOR_VERSION_ARB, 3,
                                                     GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_CORE_PROFILE_BIT_ARB, None };
            cx = createContextAttribs( display, configs[ 0 ], GUCEF_NULL, True, contextAttributes );
        }
        ::XFree( configs );
    }
    m_isCoreProfile = GUCEF_NULL != cx;

    if ( GUCEF_NULL == cx )
    {
        // an older driver: a legacy context on any double buffered RGBA visual
        if ( GUCEF_NULL == vi )
        {
            static int attributes[] = { GLX_RGBA, GLX_DOUBLEBUFFER, None };
            vi = glXChooseVisual( display, DefaultScreen( display ), attributes );
        }
        if ( GUCEF_NULL == vi )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Could not get visual info for display" );
            Shutdown();
            return false;
        }
        cx = glXCreateContext( display, vi, None, GL_TRUE );
    }
    if ( GUCEF_NULL == cx )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Could not create rendering context" );
        XFree( vi );
        Shutdown();
        return false;
    }
    m_renderContext = cx;
    CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().RegisterOwner( this );

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CXWinGLWindowContext: Created " ) + ( m_isCoreProfile ? "an OpenGL 3.3 core" : "a legacy OpenGL" ) + " context using GLX" );

    const bool success = InitializeWindow( title, videoSettings, params, display, vi );
    ::XFree( vi );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::InitializeWindow( const GUI::CString& title                ,
                                        const GUI::CVideoSettings& videoSettings ,
                                        const CORE::CValueList* params           ,
                                        ::Display* display                       ,
                                        void* visualInfo                         )
{GUCEF_TRACE;

    XVisualInfo* vi = static_cast< XVisualInfo* >( visualInfo );

    // without a GL context (GraphicsApi None) the window has the default visual of the screen
    const int screen = GUCEF_NULL != vi ? vi->screen : DefaultScreen( display );
    ::Visual* visual = GUCEF_NULL != vi ? vi->visual : DefaultVisual( display, screen );
    const int depth = GUCEF_NULL != vi ? vi->depth : DefaultDepth( display, screen );
    GLXContext cx = (GLXContext) m_renderContext;

    // create an X colormap since probably not using default visual
    ::Colormap cmap = ::XCreateColormap( display, RootWindow( display, screen ),
                                visual, AllocNone);
    ::XSetWindowAttributes swa;
    swa.colormap = cmap;
    swa.border_pixel = 0;
    swa.event_mask = ExposureMask | EnterWindowMask | StructureNotifyMask | SubstructureNotifyMask;
    // a place asked for, when it is on the screen (a screen that changed since the place was kept leaves the window to the window manager)
    int windowX = 0, windowY = 0;
    bool placed = false;
    if ( GUCEF_NULL != params && params->HasKey( "X" ) && params->HasKey( "Y" ) )
    {
        windowX = params->GetValueAlways( "X" ).AsInt32( 0 );
        windowY = params->GetValueAlways( "Y" ).AsInt32( 0 );
        const int screenWidth = DisplayWidth( display, screen );
        const int screenHeight = DisplayHeight( display, screen );
        placed = windowX >= 0 && windowY >= 0 && windowX + 64 <= screenWidth && windowY + 64 <= screenHeight;
        if ( !placed )
        {
            windowX = 0;
            windowY = 0;
        }
    }
    ::Window glwin = ::XCreateWindow(display, RootWindow(display, screen), windowX, windowY, videoSettings.GetResolutionWidthInPixels(),
                        videoSettings.GetResolutionHeightInPixels(), 0, depth, InputOutput, visual,
                        CWBorderPixel | CWColormap | CWEventMask, &swa);

    if ( 0 == glwin )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Failed to create X11 window" );
        Shutdown();
        return false;
    }

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Created X11 Window" );

    // Hook up our window object to re-use its eventing capabilities
    m_window.SetDisplay( display );
    m_window.SetScreen( screen );
    m_window.SetWindow( glwin );

    if ( GUCEF_NULL != cx )
    {
        if ( !MakeGraphicsContextCurrent() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: The OpenGL context cannot be made current on the window" );
            Shutdown();
            return false;
        }

        // Set up the default GL state.
        glViewport( 0, 0, (GLsizei) videoSettings.GetResolutionWidthInPixels(), (GLsizei) videoSettings.GetResolutionHeightInPixels() );
        glClearColor(0, 0, 0, 1);
    }
    if ( GUCEF_NULL != cx && !m_isCoreProfile )
    {
        // the fixed function pipeline draws in window pixels
        glMatrixMode( GL_PROJECTION );
        glLoadIdentity();
        glOrtho( 0, videoSettings.GetResolutionWidthInPixels(), videoSettings.GetResolutionHeightInPixels(), 0, -1, 1 );
        glMatrixMode( GL_MODELVIEW );
        glLoadIdentity();
    }

    if ( placed )
    {
        // the window manager is told that the place is the user's choice
        ::XSizeHints* hints = ::XAllocSizeHints();
        if ( GUCEF_NULL != hints )
        {
            hints->flags = USPosition | USSize;
            hints->x = windowX;
            hints->y = windowY;
            hints->width = (int) videoSettings.GetResolutionWidthInPixels();
            hints->height = (int) videoSettings.GetResolutionHeightInPixels();
            ::XSetWMNormalHints( display, glwin, hints );
            ::XFree( hints );
        }
    }

    m_window.SetText( title );

    // frames are paced by the pulse generator; waiting for the vertical blank is what the settings ask.
    // (A window the compositor does not show never gets its vertical blank under XWayland: the swap would wait forever)
    if ( GUCEF_NULL != cx )
        ApplySwapInterval( videoSettings.GetVSyncState() );

    // Display the new window
    m_window.Show();
    m_window.SendToForegound();
    ::XFlush( display );
    if ( videoSettings.GetFullscreenState() )
        m_window.SetFullscreenStatus( true );
    //m_window.GrabFocus();

    // Grab the main app pulse generator and set the update interval for the context to the desired refresh rate
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    // (no frequency in the settings: the usual 60 frames a second)
    pulseGenerator->RequestPeriodicPulses( this, 1000 / ( videoSettings.GetFrequency() > 0 ? videoSettings.GetFrequency() : 60 ) );
    TEventCallback pulse( this, &CXWinGLWindowContext::OnPulse );
    SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, pulse );

    // a browser that a login opens gets the time of the last key or button press of the user as its startup id, so it opens in front of the window
    if ( GUCEF_NULL == CORE::GetActivationTokenProvider() )
    {
        m_activation = new CORE::CX11ActivationTokenProvider( ProgramName() );
        CORE::SetActivationTokenProvider( m_activation );
    }

    if ( GUCEF_NULL != cx )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Succesfully created OpenGL rendering context" );
    }
    else
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: Succesfully created a window without a graphics context (GraphicsApi None)" );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::SetSystemCursorVisible( bool visible )
{GUCEF_TRACE;

    if ( 0 == m_window.GetWindow() )
        return false;
    m_window.SetCursorVisible( visible );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::SetSystemCursorShape( GUI::TCursorShape shape )
{GUCEF_TRACE;

    if ( 0 == m_window.GetWindow() || GUCEF_NULL == m_window.GetDisplay() )
        return false;

    unsigned int fontCursor = XC_left_ptr;
    switch ( shape )
    {
        case GUI::CURSORSHAPE_ARROW: fontCursor = XC_left_ptr; break;
        case GUI::CURSORSHAPE_TEXT: fontCursor = XC_xterm; break;
        case GUI::CURSORSHAPE_RESIZE_ALL: fontCursor = XC_fleur; break;
        case GUI::CURSORSHAPE_RESIZE_NS: fontCursor = XC_sb_v_double_arrow; break;
        case GUI::CURSORSHAPE_RESIZE_EW: fontCursor = XC_sb_h_double_arrow; break;
        case GUI::CURSORSHAPE_RESIZE_NESW: fontCursor = XC_bottom_left_corner; break;
        case GUI::CURSORSHAPE_RESIZE_NWSE: fontCursor = XC_bottom_right_corner; break;
        case GUI::CURSORSHAPE_HAND: fontCursor = XC_hand2; break;
        case GUI::CURSORSHAPE_WAIT: fontCursor = XC_watch; break;
        case GUI::CURSORSHAPE_PROGRESS: fontCursor = XC_watch; break;
        case GUI::CURSORSHAPE_NOT_ALLOWED: fontCursor = XC_pirate; break;
        default: break;
    }

    // the server keeps the cursor for as long as the window uses it
    ::Cursor cursor = ::XCreateFontCursor( m_window.GetDisplay(), fontCursor );
    if ( 0 == cursor )
        return false;
    ::XDefineCursor( m_window.GetDisplay(), m_window.GetWindow(), cursor );
    ::XFreeCursor( m_window.GetDisplay(), cursor );
    ::XFlush( m_window.GetDisplay() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::MakeGraphicsContextCurrent( void )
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
CXWinGLWindowContext::ReleaseThreadCurrentContext( void )
{GUCEF_TRACE;

    if ( IsContextCurrent() )
        ::glXMakeCurrent( ::glXGetCurrentDisplay(), None, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::RestoreThreadCurrentContext( void )
{GUCEF_TRACE;

    BindContext();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CXWinGLWindowContext::GetThreadCurrentContextOwnerName( void ) const
{GUCEF_TRACE;

    static const CORE::CString ownerName = "XWinGL window";
    return ownerName;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::IsContextCurrent( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_renderContext && ::glXGetCurrentContext() == (GLXContext) m_renderContext &&
           ::glXGetCurrentDrawable() == m_window.GetWindow();
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::BindContext( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderContext || GUCEF_NULL == m_window.GetDisplay() || 0 == m_window.GetWindow() )
        return false;
    if ( True == ::glXMakeCurrent( m_window.GetDisplay(), m_window.GetWindow(), (GLXContext) m_renderContext ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CXWinGLWindowContext: The OpenGL context cannot be made current" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::ApplySwapInterval( bool vsync )
{GUCEF_TRACE;

    const int swapInterval = vsync ? 1 : 0;
    typedef void ( *TSwapIntervalEXT )( ::Display*, GLXDrawable, int );
    typedef int ( *TSwapInterval )( int );
    TSwapIntervalEXT swapIntervalEXT = (TSwapIntervalEXT) glXGetProcAddressARB( (const GLubyte*) "glXSwapIntervalEXT" );
    TSwapInterval swapIntervalMESA = (TSwapInterval) glXGetProcAddressARB( (const GLubyte*) "glXSwapIntervalMESA" );
    TSwapInterval swapIntervalSGI = (TSwapInterval) glXGetProcAddressARB( (const GLubyte*) "glXSwapIntervalSGI" );
    if ( GUCEF_NULL != swapIntervalEXT )
        swapIntervalEXT( m_window.GetDisplay(), m_window.GetWindow(), swapInterval );
    else
    if ( GUCEF_NULL != swapIntervalMESA )
        swapIntervalMESA( swapInterval );
    else
    if ( GUCEF_NULL != swapIntervalSGI && swapInterval > 0 )
        swapIntervalSGI( swapInterval );
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CXWinGLWindowContext::ApplyVideoSettings( const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    if ( 0 == m_window.GetWindow() )
        return false;
    if ( !m_graphicsApiNone && MakeGraphicsContextCurrent() )
        ApplySwapInterval( videoSettings.GetVSyncState() );
    m_window.SetFullscreenStatus( videoSettings.GetFullscreenState() );
    if ( !videoSettings.GetFullscreenState() && videoSettings.GetResolutionWidthInPixels() > 0 && videoSettings.GetResolutionHeightInPixels() > 0 )
        m_window.ClientAreaResize( (int) videoSettings.GetResolutionWidthInPixels(), (int) videoSettings.GetResolutionHeightInPixels() );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CXWinGLWindowContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static CORE::CString classTypeName = "GUCEF::GUIDRIVERXWINGL::CXWinGLWindowContext";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::Redraw( void )
{GUCEF_TRACE;

    // without a GL context the window is drawn by whoever made its surface, in the redraw event
    if ( m_graphicsApiNone )
    {
        NotifyObservers( WindowContextRedrawEvent );
        return;
    }

    // another window or a rendering engine can have drawn on this thread since the last frame
    if ( !MakeGraphicsContextCurrent() )
        return;

    // Clear the screen in preparation for the redraw
    glClear( GL_COLOR_BUFFER_BIT );

    // Notify that we are going to redraw the window
    NotifyObservers( WindowContextRedrawEvent );

    // Swap our front and back buffers
    ::glXSwapBuffers( m_window.GetDisplay(), m_window.GetWindow() );
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::OnWindowPaint( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // an expose only says the window is shown: the next pulse draws it (OnPulse() draws every pulse). A frame per expose event
    // made a resize, which brings an expose event per step, draw a whole frame per step while the dispatcher drains the X queue,
    // and the frames read the events of the next steps: a drag of the edge of the window kept the event loop drawing until it stopped
    m_shown = true;
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_shown )
        Redraw();
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::OnWindowResize( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    int dummy, width, height;
    if ( !m_graphicsApiNone && m_window.GetClientArea( dummy, dummy, width, height ) && MakeGraphicsContextCurrent() )
    {
        glViewport( 0, 0, width, height );
        if ( !m_isCoreProfile )
        {
            glMatrixMode( GL_PROJECTION );
            glLoadIdentity();
            glOrtho( 0, width, height, 0, -1, 1 );
            glMatrixMode( GL_MODELVIEW );
        }
    }
    NotifyObservers( WindowContextSizeEvent );
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::OnWindowClose( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( WindowContextCloseRequestEvent );
}

/*-------------------------------------------------------------------------*/

void
CXWinGLWindowContext::OnWindowActivation( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_shown = true;
    MakeGraphicsContextCurrent();
    NotifyObservers( WindowContextActivateEvent );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUIDRIVERXWINGL */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
