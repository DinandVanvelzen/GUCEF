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

#include <math.h>

#include <string.h>

#include "OgreCamera.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreHlms.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsManager.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorWorkspace.h"
#include "OgreRenderSystem.h"
#include "OgreWindow.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexBufferPacked.h"
#include "OgreWindowEventUtilities.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreStringConverter.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include "OgreNextTest_CX11StandInWindow.h"
#include "OgreNextTest_CXTestInjector.h"
#include "OgreNextTest_CXWinMsgInputProbe.h"
#endif

#include "OgreNextTest_ChildProcess.h"
#include "OgreNextTest_CWindowFixture.h"
#include "TestOgreNextHlms.h"
#include "TestOgreNextWindows.h"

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

static const char* const GlPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_GL3PLUS_PLUGIN";
static const char* const VulkanPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_VULKAN_PLUGIN";
static const char* const InputPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_XWINMSG_PLUGIN";
static const char* const GlRenderSystemName = "OpenGL 3+ Rendering Subsystem";
static const char* const VulkanRenderSystemName = "Vulkan Rendering Subsystem";
static const char* const HeadlessEglInterface = "Headless EGL / PBuffer";
static const char* const HelperPrefix = "window-";
static const int HelperExitPass = 0;
static const int HelperExitFail = 3;
static const int HelperExitSkip = 6;

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE HELPER PROCESS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

static GUCEF::UInt32 g_failedChecks = 0;
static GUCEF::CORE::CString g_skipReason;

/*-------------------------------------------------------------------------*/

/** Records the result of one check in the log of the helper, which the case reads */
static void
Check( const char* id, bool passed, const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    if ( !passed )
        ++g_failedChecks;
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CHECK " << id << ( passed ? " PASS " : " FAIL " ) << text );
}

/*-------------------------------------------------------------------------*/

/** Records something that was found out and that is not a pass or a fail */
static void
Fact( const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "FACT " << text );
}

/*-------------------------------------------------------------------------*/

static int
Skip( const GUCEF::CORE::CString& reason )
{GUCEF_TRACE;

    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SKIP " << reason );
    return HelperExitSkip;
}

/*-------------------------------------------------------------------------*/

static GUCEF::CORE::CString
ColourText( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    return GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.r * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.g * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.b * 255.0f + 0.5f ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsColour( const Ogre::ColourValue& colour, float r, float g, float b )
{GUCEF_TRACE;

    return fabsf( colour.r - r ) < 0.02f && fabsf( colour.g - g ) < 0.02f && fabsf( colour.b - b ) < 0.02f;
}

/*-------------------------------------------------------------------------*/

/** Whether a size is the one of the window texture */
static bool
HasSize( Ogre::Window* window, GUCEF::UInt32 width, GUCEF::UInt32 height )
{GUCEF_TRACE;

    return GUCEF_NULL != window && GUCEF_NULL != window->getTexture() &&
           window->getTexture()->getWidth() == width && window->getTexture()->getHeight() == height;
}

/*-------------------------------------------------------------------------*/

static GUCEF::CORE::CString
SizeText( Ogre::Window* window )
{GUCEF_TRACE;

    if ( GUCEF_NULL == window || GUCEF_NULL == window->getTexture() )
        return "none";
    return GUCEF::CORE::UInt32ToString( window->getTexture()->getWidth() ) + "x" + GUCEF::CORE::UInt32ToString( window->getTexture()->getHeight() );
}

/*-------------------------------------------------------------------------*/

static bool
HasStencil( Ogre::Window* window )
{GUCEF_TRACE;

    return GUCEF_NULL != window->getDepthBuffer() && Ogre::PixelFormatGpuUtils::isStencil( window->getDepthBuffer()->getPixelFormat() );
}

/*-------------------------------------------------------------------------*/

/** Makes a few frames so that the swap chains and buffers are used more than once */
static bool
RenderFrames( CWindowFixture& fixture, GUCEF::UInt32 count )
{GUCEF_TRACE;

    for ( GUCEF::UInt32 i=0; i<count; ++i )
    {
        if ( !fixture.RenderFrame() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Starts the GL3Plus render system with the interface that the options name, none for the default interface (GLX on Linux) */
static bool
SetupGl3Plus( CWindowFixture& fixture, const Ogre::NameValuePairList& options, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    const GUCEF::CORE::CString pluginPath = GUCEF::CORE::GetEnv( GlPluginEnvironmentVariable );
    if ( pluginPath.IsNULLOrEmpty() )
    {
        failure = "the GL3Plus render system library is not built";
        return false;
    }
    return fixture.Setup( pluginPath, GlRenderSystemName, options, failure );
}

/*-------------------------------------------------------------------------*/

static bool
SetupVulkan( CWindowFixture& fixture, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    const GUCEF::CORE::CString pluginPath = GUCEF::CORE::GetEnv( VulkanPluginEnvironmentVariable );
    if ( pluginPath.IsNULLOrEmpty() )
    {
        failure = "the Vulkan render system library is not built";
        return false;
    }
    return fixture.Setup( pluginPath, VulkanRenderSystemName, Ogre::NameValuePairList(), failure );
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

static const GUCEF::UInt32 StandInX = 100;
static const GUCEF::UInt32 StandInY = 100;
static const GUCEF::UInt32 StandInWidth = 320;
static const GUCEF::UInt32 StandInHeight = 240;

/*-------------------------------------------------------------------------*/

/** The native handles the way a window context of the XWinGL backend offers them */
static bool
GetNativeHandles( CX11StandInWindow& standIn, ::Display*& display, ::Window& window )
{GUCEF_TRACE;

    display = (::Display*) GUCEF::CORE::StringToPointer( standIn.GetProperty( "DISPLAY" ) );
    window = (::Window) GUCEF::CORE::StringToUInt32( standIn.GetProperty( "WINDOW" ), 0 );
    return GUCEF_NULL != display && 0 != window;
}

/*-------------------------------------------------------------------------*/

/**
 *  Pointer and key events through the input driver on the native window, with a render window of OgreNext on it.
 *  The ids are 'idPrefix' followed by .1 to .4
 */
static void
RunInputChecks( CX11StandInWindow& standIn, const GUCEF::CORE::CString& inputPluginPath, const char* idPrefix )
{GUCEF_TRACE;

    const GUCEF::CORE::CString id( idPrefix );

    CXTestInjector injector;
    if ( !injector.Open() )
    {
        Fact( "the XTEST extension or its client library is not available, the input events are not checked" );
        g_skipReason = "the XTEST extension of the X server or libXtst is not available";
        return;
    }

    CXWinMsgInputProbe probe;
    if ( !probe.Load( inputPluginPath ) || !probe.Attach( standIn.GetWindow() ) )
    {
        Check( ( id + ".0" ).C_String(), false, "the input driver plug-in loads and makes a context for the native window" );
        return;
    }

    // the pointer over the render window, which covers the native window; the window manager is absent: the window under the pointer gets the keys
    injector.MovePointer( (GUCEF::Int32) StandInX + 30, (GUCEF::Int32) StandInY + 40 );
    injector.Flush();
    standIn.PumpEvents();
    injector.MovePointer( (GUCEF::Int32) StandInX + 70, (GUCEF::Int32) StandInY + 80 );
    injector.Flush();
    standIn.PumpEvents();
    const GUCEF::UInt32 moves = probe.GetMouseMoveCount();
    Check( ( id + ".1" ).C_String(), moves > 0 && abs( probe.GetLastMouseX() - 70 ) <= 1 && abs( probe.GetLastMouseY() - 80 ) <= 1,
           "pointer moves reach the input driver of the native window with window coordinates: " + GUCEF::CORE::UInt32ToString( moves ) +
           " moves, last at " + GUCEF::CORE::Int32ToString( probe.GetLastMouseX() ) + "," + GUCEF::CORE::Int32ToString( probe.GetLastMouseY() ) );

    injector.Button( 1, true );
    injector.Flush();
    standIn.PumpEvents();
    injector.Button( 1, false );
    injector.Flush();
    standIn.PumpEvents();
    Check( ( id + ".2" ).C_String(), probe.GetMouseButtonDownCount() > 0 && probe.GetMouseButtonUpCount() > 0,
           "button press and release reach the input driver: " + GUCEF::CORE::UInt32ToString( probe.GetMouseButtonDownCount() ) + " down, " +
           GUCEF::CORE::UInt32ToString( probe.GetMouseButtonUpCount() ) + " up" );

    injector.Key( XK_a, true );
    injector.Flush();
    standIn.PumpEvents();
    injector.Key( XK_a, false );
    injector.Flush();
    standIn.PumpEvents();
    Check( ( id + ".3" ).C_String(), probe.GetKeyDownCount() > 0 && probe.GetKeyUpCount() > 0,
           "key press and release reach the input driver: " + GUCEF::CORE::UInt32ToString( probe.GetKeyDownCount() ) + " down, " +
           GUCEF::CORE::UInt32ToString( probe.GetKeyUpCount() ) + " up" );

    probe.Detach();
    probe.Unload();
}

/*-------------------------------------------------------------------------*/

/** GL1: the GLX child window of a native window */
static int
RunGlxHelper( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupGl3Plus( fixture, Ogre::NameValuePairList(), failure ) )
        return Skip( "GL3Plus does not start on this X server: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    Ogre::NameValuePairList parameters;
    parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) nativeWindow );
    parameters[ "title" ] = "OgreNextTestGlx";
    parameters[ "vsync" ] = "false";
    Ogre::Window* window = fixture.CreateWindow( "glx", StandInWidth, StandInHeight, parameters, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), failure );
    Check( "GL1.1", GUCEF_NULL != window, "a GLX window is made with parentWindowHandle set to the native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "glx window: " + fixture.DescribeWindow( window ) );
    Check( "GL1.2", HasSize( window, StandInWidth, StandInHeight ), "the render target has the requested size: " + SizeText( window ) );

    // own connection to the X server, a child of the native window
    ::Display* glxDisplay = GUCEF_NULL;
    ::Window glxWindow = 0;
    window->getCustomAttribute( "XDISPLAY", &glxDisplay );
    window->getCustomAttribute( "WINDOW", &glxWindow );
    Check( "GL1.3", GUCEF_NULL != glxDisplay && glxDisplay != nativeDisplay && 0 != glxWindow && glxWindow != nativeWindow &&
                    1 == standIn.GetChildCount( nativeWindow ),
           "the window is a child of the native window on a connection of its own: native window " + GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) nativeWindow ) +
           ", child " + GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) glxWindow ) + ", children of the native window " + GUCEF::CORE::UInt32ToString( standIn.GetChildCount( nativeWindow ) ) );
    GUCEF::UInt32 childWidth = 0, childHeight = 0;
    standIn.GetWindowSize( glxWindow, childWidth, childHeight );
    Fact( "the child window is " + GUCEF::CORE::UInt32ToString( childWidth ) + "x" + GUCEF::CORE::UInt32ToString( childHeight ) + " inside the native window of " +
          GUCEF::CORE::UInt32ToString( StandInWidth ) + "x" + GUCEF::CORE::UInt32ToString( StandInHeight ) );

    // a frame: the colour in the render target before the swap and in the X window after it
    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, 10, 10, colour );
    Check( "GL1.4", captured && IsColour( colour, 1.0f, 0.0f, 0.0f ), "the clear colour is in the render target: " + ColourText( colour ) );
    RenderFrames( fixture, 3 );
    standIn.PumpEvents();
    GUCEF::UInt32 rgb = 0;
    const bool read = standIn.ReadPixel( glxWindow, 10, 10, rgb );
    Check( "GL1.5", read && 0xFF0000 == rgb, "the swapped frame is in the X window: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );

    // the formats the GUI needs: a stencil target
    Check( "GL1.6", HasStencil( window ), "the window has a depth target with a stencil: " + fixture.DescribeWindow( window ) );

    // the render window goes and the native window stays
    fixture.DestroyWindow( window );
    standIn.PumpEvents();
    Check( "GL1.7", standIn.WindowExists( nativeWindow ) && 0 == standIn.GetChildCount( nativeWindow ),
           "the native window is still there and the child window is gone: children " + GUCEF::CORE::UInt32ToString( standIn.GetChildCount( nativeWindow ) ) );

    fixture.Shutdown();
    Check( "GL1.8", standIn.WindowExists( nativeWindow ), "the native window outlives the Root" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL2: input events through the GLX child that covers the native window */
static int
RunGlxInputHelper( void )
{GUCEF_TRACE;

    const GUCEF::CORE::CString inputPlugin = GUCEF::CORE::GetEnv( InputPluginEnvironmentVariable );
    if ( inputPlugin.IsNULLOrEmpty() )
        return Skip( "the input driver plug-in inputdriverXWINMSG is not built" );

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupGl3Plus( fixture, Ogre::NameValuePairList(), failure ) )
        return Skip( "GL3Plus does not start on this X server: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    Ogre::NameValuePairList parameters;
    parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) nativeWindow );
    parameters[ "vsync" ] = "false";
    Ogre::Window* window = fixture.CreateWindow( "glxinput", StandInWidth, StandInHeight, parameters, Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), failure );
    Check( "GL2.0", GUCEF_NULL != window, "a GLX window is made on the native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    RenderFrames( fixture, 2 );

    RunInputChecks( standIn, GUCEF::CORE::GetEnv( InputPluginEnvironmentVariable ), "GL2" );
    if ( !g_skipReason.IsNULLOrEmpty() )
        return Skip( g_skipReason );

    // frames keep running while events come in
    Check( "GL2.4", RenderFrames( fixture, 2 ), "frames are made after the events" );

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL3: the native window is resized */
static int
RunGlxResizeHelper( void )
{GUCEF_TRACE;

    static const GUCEF::UInt32 newWidth = 480;
    static const GUCEF::UInt32 newHeight = 360;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupGl3Plus( fixture, Ogre::NameValuePairList(), failure ) )
        return Skip( "GL3Plus does not start on this X server: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    Ogre::NameValuePairList parameters;
    parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) nativeWindow );
    parameters[ "vsync" ] = "false";
    Ogre::Window* window = fixture.CreateWindow( "glxresize", StandInWidth, StandInHeight, parameters, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), failure );
    Check( "GL3.0", GUCEF_NULL != window, "a GLX window is made on the native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    RenderFrames( fixture, 2 );

    ::Display* glxDisplay = GUCEF_NULL;
    ::Window glxWindow = 0;
    window->getCustomAttribute( "XDISPLAY", &glxDisplay );
    window->getCustomAttribute( "WINDOW", &glxWindow );

    // the native window is resized: the application of the plug-in set learns it from the resize event of its window context
    const GUCEF::UInt32 resizeEventsBefore = standIn.GetResizeEventCount();
    standIn.RequestSize( newWidth, newHeight );
    standIn.PumpEvents();
    GUCEF::UInt32 nativeWidth = 0, nativeHeight = 0;
    standIn.GetClientSize( nativeWidth, nativeHeight );
    Check( "GL3.1", standIn.GetResizeEventCount() > resizeEventsBefore && newWidth == nativeWidth && newHeight == nativeHeight,
           "the resize of the native window reaches its window events: " + GUCEF::CORE::UInt32ToString( standIn.GetResizeEventCount() - resizeEventsBefore ) +
           " events, size " + GUCEF::CORE::UInt32ToString( nativeWidth ) + "x" + GUCEF::CORE::UInt32ToString( nativeHeight ) );

    // the window context asks the render window for the new size
    GUCEF::UInt32 childWidth = 0, childHeight = 0;
    window->requestResolution( newWidth, newHeight );
    ::XSync( glxDisplay, False );
    standIn.GetWindowSize( glxWindow, childWidth, childHeight );
    Check( "GL3.2", newWidth == childWidth && newHeight == childHeight, "requestResolution resizes the child X window: " + GUCEF::CORE::UInt32ToString( childWidth ) + "x" + GUCEF::CORE::UInt32ToString( childHeight ) );
    Check( "GL3.3", HasSize( window, StandInWidth, StandInHeight ),
           "the render target keeps the old size until OgreNext learns of the X resize event: " + SizeText( window ) );

    // the X events of the child are queued on the connection of OgreNext until its window event pump reads them
    const int queuedBefore = ::XEventsQueued( glxDisplay, QueuedAfterFlush );
    Ogre::WindowEventUtilities::messagePump();
    const int queuedAfter = ::XEventsQueued( glxDisplay, QueuedAlready );
    Fact( "events queued on the connection of the GLX window: " + GUCEF::CORE::Int32ToString( queuedBefore ) + " before the pump, " + GUCEF::CORE::Int32ToString( queuedAfter ) + " after it" );
    Check( "GL3.4", queuedBefore > 0 && HasSize( window, newWidth, newHeight ),
           "the window event pump of OgreNext resizes the render target from the X resize event: " + SizeText( window ) );

    // a frame of the new size
    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, newWidth - 5, newHeight - 5, colour );
    Check( "GL3.5", captured && IsColour( colour, 1.0f, 0.0f, 0.0f ), "the clear colour is in the render target at the new size: " + ColourText( colour ) );
    RenderFrames( fixture, 2 );
    standIn.PumpEvents();
    GUCEF::UInt32 rgb = 0;
    const bool read = standIn.ReadPixel( glxWindow, newWidth - 5, newHeight - 5, rgb );
    Check( "GL3.6", read && 0xFF0000 == rgb, "the swapped frame fills the X window at the new size: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );

    // software Mesa takes the size of a window when it is first used after a swap, such as here where it is made current
    window->setVSync( false, 1u );

    // without the event pump: windowMovedOrResized() right after requestResolution() reads the size of the child from the server on the same connection
    window->requestResolution( newWidth + 40, newHeight + 30 );
    window->windowMovedOrResized();
    Check( "GL3.7", HasSize( window, newWidth + 40, newHeight + 30 ),
           "windowMovedOrResized() called right after requestResolution() takes the new size without the window event pump: " + SizeText( window ) );
    colour = Ogre::ColourValue::Black;
    const bool capturedFirst = fixture.CapturePixel( window, newWidth + 35, 5, colour );
    Check( "GL3.8", capturedFirst && IsColour( colour, 1.0f, 0.0f, 0.0f ),
           "the first frame after the resize fills the part that the window grew by: " + ColourText( colour ) );
    Ogre::WindowEventUtilities::messagePump();

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL4: GL3Plus without a display: the GLX interface is not available, the headless EGL interface is the only one left */
static int
RunGlNoDisplayHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    const bool started = SetupGl3Plus( fixture, Ogre::NameValuePairList(), failure );
    Fact( "GL3Plus with the default interface and no display: started " + GUCEF::CORE::CString( started ? "yes" : "no" ) + ( started ? "" : ", " + failure ) );
    Check( "GL4.1", started, "GL3Plus starts without a display, the exception of the GLX interface is caught inside the render system: " + failure );
    if ( !started )
        return HelperExitFail;

    // the interface that is left is the headless EGL one
    Ogre::String selected;
    Ogre::StringVector possible;
    const Ogre::ConfigOptionMap& options = fixture.GetRenderSystem()->getConfigOptions();
    Ogre::ConfigOptionMap::const_iterator it = options.find( "Interface" );
    if ( it != options.end() )
    {
        selected = it->second.currentValue;
        possible = it->second.possibleValues;
    }
    GUCEF::CORE::CString offered;
    for ( size_t i = 0; i < possible.size(); ++i )
        offered += "'" + GUCEF::CORE::CString( possible[ i ].c_str() ) + "' ";
    Fact( "interface selected without a display: '" + GUCEF::CORE::CString( selected.c_str() ) + "', offered: " + offered );
    Check( "GL4.2", 1 == possible.size() && selected == HeadlessEglInterface,
           "the only interface offered without a display is the headless EGL one and it is the selected one" );

    // a window made on it needs no native window
    Ogre::NameValuePairList parameters;
    Ogre::Window* window = fixture.CreateWindow( "nodisplay", 64, 64, parameters, Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), failure );
    Check( "GL4.3", GUCEF_NULL != window, "a window is made without a display and without a native window: " + failure );
    if ( GUCEF_NULL != window )
        fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

/** GL5: the headless EGL interface of GL3Plus */
static int
RunEglHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    Ogre::NameValuePairList options;
    options[ "Interface" ] = HeadlessEglInterface;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "the headless EGL interface of GL3Plus does not start here: " + failure );

    Ogre::NameValuePairList parameters;
    Ogre::Window* window = fixture.CreateWindow( "egl", 256, 128, parameters, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), failure );
    Check( "GL5.1", GUCEF_NULL != window, "a window is made on the headless EGL interface without any native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "egl window: " + fixture.DescribeWindow( window ) );
    Check( "GL5.2", HasSize( window, 256, 128 ), "the render target has the requested size: " + SizeText( window ) );

    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, 10, 10, colour );
    Check( "GL5.3", captured && IsColour( colour, 0.0f, 1.0f, 0.0f ), "the clear colour is in the render target: " + ColourText( colour ) );
    Check( "GL5.4", HasStencil( window ), "the window has a depth target with a stencil: " + fixture.DescribeWindow( window ) );

    // a resize through requestResolution changes the size that the window reports at once
    window->requestResolution( 320, 200 );
    RenderFrames( fixture, 1 );
    Check( "GL5.5", HasSize( window, 320, 200 ), "requestResolution changes the size of the render target at once: " + SizeText( window ) );
    Ogre::ColourValue insideOld, outsideOld;
    const bool capturedInside = fixture.CapturePixel( window, 10, 10, insideOld );
    const bool capturedOutside = fixture.CapturePixel( window, 315, 195, outsideOld );
    Fact( "headless EGL window after requestResolution( 320, 200 ): pixel inside the old extent " + ColourText( insideOld ) + ( capturedInside ? "" : " (not captured)" ) +
          ", pixel outside the old extent " + ColourText( outsideOld ) + ( capturedOutside ? "" : " (not captured)" ) );

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/**
 *  The struct that the Vulkan X11 window reads its native handles from. It is only read while the window is made, so
 *  it is overwritten when that call is done.
 */
class CNativeHandles
{
    public:

    ::Display* display;
    ::Window window;
};

/*-------------------------------------------------------------------------*/

/** A Vulkan window on the native window; the handle struct is overwritten when the window exists */
static Ogre::Window*
CreateVulkanXcbWindow( CWindowFixture& fixture, ::Display* display, ::Window nativeWindow, const Ogre::String& name, GUCEF::UInt32 width, GUCEF::UInt32 height,
                       const Ogre::ColourValue& colour, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    CNativeHandles* handles = new CNativeHandles();
    handles->display = display;
    handles->window = nativeWindow;

    Ogre::NameValuePairList parameters;
    parameters[ "SDL2x11" ] = Ogre::StringConverter::toString( (unsigned long) handles );
    parameters[ "title" ] = name;
    parameters[ "vsync" ] = "false";
    Ogre::Window* window = fixture.CreateWindow( name, width, height, parameters, colour, failure );

    // the memory of the struct is released: the window must not read it again
    memset( handles, 0xAB, sizeof( CNativeHandles ) );
    delete handles;
    return window;
}

/*-------------------------------------------------------------------------*/

/** VK1: the Vulkan window on the native window */
static int
RunVulkanXcbHelper( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    Ogre::Window* window = CreateVulkanXcbWindow( fixture, nativeDisplay, nativeWindow, "vkxcb", StandInWidth, StandInHeight, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), failure );
    Check( "VK1.1", GUCEF_NULL != window, "a Vulkan window is made from SDL2x11, the Display and Window of the native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "vulkan xcb window: " + fixture.DescribeWindow( window ) );
    Check( "VK1.2", HasSize( window, StandInWidth, StandInHeight ), "the render target has the requested size: " + SizeText( window ) );

    // no child window: the swap chain is made on the native window itself
    unsigned int xcbWindow = 0;
    window->getCustomAttribute( "xcb_window_t", &xcbWindow );
    Check( "VK1.3", (unsigned int) nativeWindow == xcbWindow && 0 == standIn.GetChildCount( nativeWindow ),
           "the Vulkan window is the native window and has no child window: xcb window " + GUCEF::CORE::UInt32ToString( xcbWindow ) +
           ", children " + GUCEF::CORE::UInt32ToString( standIn.GetChildCount( nativeWindow ) ) );

    // frames with the handle struct gone
    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, 10, 10, colour );
    Check( "VK1.4", captured && IsColour( colour, 1.0f, 0.0f, 0.0f ), "the clear colour is in the render target (the handle struct is overwritten): " + ColourText( colour ) );
    RenderFrames( fixture, 3 );
    standIn.PumpEvents();
    GUCEF::UInt32 rgb = 0;
    const bool read = standIn.ReadPixel( nativeWindow, 10, 10, rgb );
    Check( "VK1.5", read && 0xFF0000 == rgb, "the presented frame is in the native window: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );
    Check( "VK1.6", HasStencil( window ), "the window has a depth target with a stencil: " + fixture.DescribeWindow( window ) );

    // resize: the native window changes size and the render window is told
    static const GUCEF::UInt32 newWidth = 480;
    static const GUCEF::UInt32 newHeight = 360;
    standIn.RequestSize( newWidth, newHeight );
    standIn.PumpEvents();
    window->windowMovedOrResized();
    Check( "VK1.7", HasSize( window, newWidth, newHeight ), "windowMovedOrResized takes the new size from the native window: " + SizeText( window ) );
    const bool capturedResized = fixture.CapturePixel( window, newWidth - 5, newHeight - 5, colour );
    Check( "VK1.8", capturedResized && IsColour( colour, 1.0f, 0.0f, 0.0f ), "the clear colour is in the render target at the new size: " + ColourText( colour ) );
    RenderFrames( fixture, 2 );
    standIn.PumpEvents();
    const bool readResized = standIn.ReadPixel( nativeWindow, newWidth - 5, newHeight - 5, rgb );
    Check( "VK1.9", readResized && 0xFF0000 == rgb, "the presented frame fills the native window at the new size: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );

    // OgreNext does not destroy a window that it was given
    fixture.DestroyWindow( window );
    standIn.PumpEvents();
    Check( "VK1.10", standIn.WindowExists( nativeWindow ), "the native window is still there after the render window is gone" );
    fixture.Shutdown();
    Check( "VK1.11", standIn.WindowExists( nativeWindow ), "the native window outlives the Root" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** VK2: input events through the Vulkan window on the native window */
static int
RunVulkanXcbInputHelper( void )
{GUCEF_TRACE;

    const GUCEF::CORE::CString inputPlugin = GUCEF::CORE::GetEnv( InputPluginEnvironmentVariable );
    if ( inputPlugin.IsNULLOrEmpty() )
        return Skip( "the input driver plug-in inputdriverXWINMSG is not built" );

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );
    Ogre::Window* window = CreateVulkanXcbWindow( fixture, nativeDisplay, nativeWindow, "vkxcbinput", StandInWidth, StandInHeight, Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), failure );
    Check( "VK2.0", GUCEF_NULL != window, "a Vulkan window is made on the native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    RenderFrames( fixture, 2 );

    RunInputChecks( standIn, inputPlugin, "VK2" );
    if ( !g_skipReason.IsNULLOrEmpty() )
        return Skip( g_skipReason );
    Check( "VK2.4", RenderFrames( fixture, 2 ), "frames are made after the events" );

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** VK3: the requested size differs from the size of the native window */
static int
RunVulkanXcbSizeHelper( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    // the window is made with the size the window context reported earlier, and the native window has changed since
    static const GUCEF::UInt32 requestedWidth = 400;
    static const GUCEF::UInt32 requestedHeight = 300;
    Ogre::Window* window = CreateVulkanXcbWindow( fixture, nativeDisplay, nativeWindow, "vkxcbsize", requestedWidth, requestedHeight, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), failure );
    Fact( "the Vulkan window made for 400x300 on a native window of 320x240: " + GUCEF::CORE::CString( GUCEF_NULL != window ? "made, " + fixture.DescribeWindow( window ) : "refused, " + failure ) );
    if ( GUCEF_NULL == window )
    {
        Check( "VK3.1", false, "a Vulkan window is made when the requested size differs from the size of the native window: " + failure );
        return HelperExitFail;
    }

    // whatever size the swap chain got, the application of the plug-in set calls windowMovedOrResized() once after the creation
    window->windowMovedOrResized();
    Check( "VK3.1", HasSize( window, StandInWidth, StandInHeight ), "windowMovedOrResized after the creation takes the size of the native window: " + SizeText( window ) );
    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, StandInWidth - 5, StandInHeight - 5, colour );
    Check( "VK3.2", captured && IsColour( colour, 1.0f, 0.0f, 0.0f ), "a frame fills the native window: " + ColourText( colour ) );
    RenderFrames( fixture, 2 );
    standIn.PumpEvents();
    GUCEF::UInt32 rgb = 0;
    const bool read = standIn.ReadPixel( nativeWindow, StandInWidth - 5, StandInHeight - 5, rgb );
    Check( "VK3.3", read && 0xFF0000 == rgb, "the presented frame is in the native window: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

/** VK4: the Vulkan null window, no display */
static int
RunVulkanNullHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    Ogre::NameValuePairList parameters;
    parameters[ "windowType" ] = "null";
    Ogre::Window* window = fixture.CreateWindow( "vknull", 256, 128, parameters, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), failure );
    Check( "VK4.1", GUCEF_NULL != window, "a null window is made by the parameter windowType with no display and no native window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "vulkan null window: " + fixture.DescribeWindow( window ) );
    Check( "VK4.2", HasSize( window, 256, 128 ), "the render target has the requested size: " + SizeText( window ) );

    Ogre::ColourValue colour;
    const bool captured = fixture.CapturePixel( window, 10, 10, colour );
    Check( "VK4.3", captured && IsColour( colour, 0.0f, 1.0f, 0.0f ), "the clear colour is in the render target: " + ColourText( colour ) );
    Check( "VK4.4", HasStencil( window ), "the window has a depth target with a stencil: " + fixture.DescribeWindow( window ) );

    // the null window class of the Vulkan render system does not override requestResolution: the size stays what it was made with
    window->requestResolution( 320, 200 );
    RenderFrames( fixture, 1 );
    Check( "VK4.5", HasSize( window, 256, 128 ), "requestResolution does not change the size of a null window: " + SizeText( window ) );
    fixture.DestroyWindow( window );

    // a null window that is made for the new size is filled
    window = fixture.CreateWindow( "vknull2", 320, 200, parameters, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), failure );
    Check( "VK4.6", GUCEF_NULL != window && HasSize( window, 320, 200 ), "a null window made for the new size has that size: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    const bool capturedNew = fixture.CapturePixel( window, 315, 195, colour );
    Check( "VK4.7", capturedNew && IsColour( colour, 0.0f, 1.0f, 0.0f ), "a frame fills the null window that was made for the new size: " + ColourText( colour ) );
    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** VK5: a null window and an xcb window in one Root */
static int
RunVulkanMixedHelper( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", StandInX, StandInY, StandInWidth, StandInHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    GetNativeHandles( standIn, nativeDisplay, nativeWindow );

    // the null window is the first window of the Root: the one that makes the instance and the device
    Ogre::NameValuePairList nullParameters;
    nullParameters[ "windowType" ] = "null";
    Ogre::Window* nullWindow = fixture.CreateWindow( "vkmixednull", 256, 128, nullParameters, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), failure );
    Check( "VK5.1", GUCEF_NULL != nullWindow, "a null window is made first: " + failure );
    if ( GUCEF_NULL == nullWindow )
        return HelperExitFail;

    Ogre::Window* xcbWindow = CreateVulkanXcbWindow( fixture, nativeDisplay, nativeWindow, "vkmixedxcb", StandInWidth, StandInHeight, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), failure );
    Check( "VK5.2", GUCEF_NULL != xcbWindow, "an xcb window on the native window is made beside it in the same Root: " + failure );
    if ( GUCEF_NULL == xcbWindow )
        return HelperExitFail;

    Ogre::ColourValue nullColour, xcbColour;
    const bool capturedNull = fixture.CapturePixel( nullWindow, 10, 10, nullColour );
    const bool capturedXcb = fixture.CapturePixel( xcbWindow, 10, 10, xcbColour );
    Check( "VK5.3", capturedNull && IsColour( nullColour, 0.0f, 1.0f, 0.0f ) && capturedXcb && IsColour( xcbColour, 1.0f, 0.0f, 0.0f ),
           "each window has the clear colour of its own workspace: null " + ColourText( nullColour ) + ", xcb " + ColourText( xcbColour ) );
    RenderFrames( fixture, 3 );
    standIn.PumpEvents();
    GUCEF::UInt32 rgb = 0;
    const bool read = standIn.ReadPixel( nativeWindow, 10, 10, rgb );
    Check( "VK5.4", read && 0xFF0000 == rgb, "the xcb window is presented in the native window: 0x" + GUCEF::CORE::UInt32ToString( rgb ) + " (decimal)" );
    Fact( "mixed windows: null " + fixture.DescribeWindow( nullWindow ) + "; xcb " + fixture.DescribeWindow( xcbWindow ) );

    // the xcb window goes first, the null window keeps running
    fixture.DestroyWindow( xcbWindow );
    standIn.PumpEvents();
    Check( "VK5.5", RenderFrames( fixture, 2 ) && fixture.CapturePixel( nullWindow, 10, 10, nullColour ) && IsColour( nullColour, 0.0f, 1.0f, 0.0f ),
           "the null window renders after the xcb window is destroyed" );
    fixture.DestroyWindow( nullWindow );
    fixture.Shutdown();
    Check( "VK5.6", standIn.WindowExists( nativeWindow ), "the native window outlives the Root" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

/** A plane of the PBS that faces the camera or, turned, a wall: 'z' is the height above the floor */
static Ogre::Item*
AddShadowPlane( Ogre::SceneManager* scene, float x, float z, float size, bool castShadows )
{GUCEF_TRACE;

    Ogre::Item* item = scene->createItem( "GucefTestShadowPlane", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    item->setCastShadows( castShadows );
    Ogre::SceneNode* node = scene->getRootSceneNode()->createChildSceneNode();
    node->setPosition( x, 0.0f, z );
    node->setScale( size, size, 1.0f );
    node->attachObject( item );
    return item;
}

/*-------------------------------------------------------------------------*/

static Ogre::Light*
AddShadowLight( Ogre::SceneManager* scene, Ogre::Light::LightTypes type, const Ogre::Vector3& position, const Ogre::Vector3& direction )
{GUCEF_TRACE;

    Ogre::Light* light = scene->createLight();
    Ogre::SceneNode* node = scene->getRootSceneNode()->createChildSceneNode();
    node->setPosition( position );
    node->attachObject( light );
    light->setType( type );
    light->setDirection( direction.normalisedCopy() );
    light->setPowerScale( Ogre::Math::PI );
    light->setCastShadows( true );
    if ( Ogre::Light::LT_SPOTLIGHT == type )
    {
        light->setSpotlightRange( Ogre::Degree( 60.0f ), Ogre::Degree( 80.0f ) );
        light->setAttenuation( 200.0f, 1.0f, 0.0f, 0.0f );
    }
    return light;
}

/*-------------------------------------------------------------------------*/

/** VK6: a shadow node with two atlases of which both, one and none are drawn */
static int
RunVulkanShadowAtlasHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupVulkan( fixture, failure ) )
        return Skip( "Vulkan does not start here: " + failure );

    Ogre::NameValuePairList parameters;
    parameters[ "windowType" ] = "null";
    Ogre::Window* window = fixture.CreateWindow( "vkatlas", 16, 16, parameters, Ogre::ColourValue::Black, failure );
    const bool ready = GUCEF_NULL != window && RegisterHlmsFromVfs( fixture.GetEnvironment(), failure );
    Check( "VK6.1", ready, "a null window and the HLMS are made: " + failure );
    if ( !ready )
        return HelperExitFail;

    // a floor of 100x100 and a small plane above it at x=-30, seen from above
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    Ogre::v1::MeshPtr planeV1 = Ogre::v1::MeshManager::getSingleton().createPlane( "GucefTestShadowPlaneV1", group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ),
                                                                                    1.0f, 1.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
    Ogre::MeshManager::getSingleton().createByImportingV1( "GucefTestShadowPlane", group, planeV1.get(), false, false, false )->load();
    planeV1.reset();
    Ogre::SceneManager* scene = fixture.GetSceneManager();
    Ogre::Camera* camera = fixture.GetCamera();
    camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
    camera->setOrthoWindow( 100.0f, 100.0f );
    camera->setNearClipDistance( 1.0f );
    camera->setFarClipDistance( 200.0f );
    camera->setPosition( 0.0f, 0.0f, 60.0f );
    camera->lookAt( 0.0f, 0.0f, 0.0f );
    AddShadowPlane( scene, 0.0f, 0.0f, 100.0f, false );
    AddShadowPlane( scene, -30.0f, 20.0f, 12.0f, true );
    scene->setShadowDirectionalLightExtrusionDistance( 200.0f );
    scene->setShadowFarDistance( 200.0f );

    // two shadow maps, each in an atlas of its own
    Ogre::ShadowNodeHelper::ShadowParamVec shadowParams;
    for ( Ogre::uint8 i=0; i<2; ++i )
    {
        Ogre::ShadowNodeHelper::ShadowParam param;
        param.supportedLightTypes = 0;
        param.technique = Ogre::SHADOWMAP_FOCUSED;
        param.numPssmSplits = 1;
        param.atlasId = i;
        param.resolution[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 512u, 512u );
        param.atlasStart[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 0u, 0u );
        param.addLightType( Ogre::Light::LT_DIRECTIONAL );
        param.addLightType( Ogre::Light::LT_SPOTLIGHT );
        shadowParams.push_back( param );
    }
    Ogre::CompositorManager2* compositorManager = fixture.GetRoot()->getCompositorManager2();
    Ogre::ShadowNodeHelper::createShadowNodeWithSettings( compositorManager, fixture.GetRenderSystem()->getCapabilities(), "GucefTestShadowNode", shadowParams, false );
    compositorManager->createBasicWorkspaceDef( "GucefTestShadowWorkspace", Ogre::ColourValue::Black, "GucefTestShadowNode" );
    Ogre::TextureGpuManager* textures = fixture.GetRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* target = textures->createTexture( "GucefTestShadowTarget", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    target->setResolution( 100, 100 );
    target->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    target->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    Ogre::CompositorWorkspace* workspace = compositorManager->addWorkspace( scene, target, camera, "GucefTestShadowWorkspace", true );

    // the lights come from the left: the shadow of the plane is right of it. The spot light is far lower and its shadow is further right
    Ogre::Light* sun = AddShadowLight( scene, Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 1.0f, 0.0f, -1.0f ) );
    Ogre::Light* spot = AddShadowLight( scene, Ogre::Light::LT_SPOTLIGHT, Ogre::Vector3( -45.0f, 0.0f, 30.0f ), Ogre::Vector3( 1.0f, 0.0f, -1.0f ) );

    static const struct { const char* id; bool sun; bool spot; const char* text; } steps[] = {
        { "VK6.2", true , true , "both atlases are drawn" },
        { "VK6.3", true , false, "the second atlas has no light" },
        { "VK6.4", false, true , "the second atlas has no light, the first one has another light than before" },
        { "VK6.5", false, false, "no atlas has a light" },
        { "VK6.6", true , true , "both atlases are drawn again" } };
    for ( size_t i=0; i<sizeof(steps)/sizeof(steps[0]); ++i )
    {
        sun->setVisible( steps[ i ].sun );
        spot->setVisible( steps[ i ].spot );
        const bool rendered = RenderFrames( fixture, 3 );
        Ogre::Image2 image;
        image.convertFromTexture( target, 0, 0 );
        // the floor beside the shadows, the shadow of the directional light at x=-10 and the one of the spot light at x=0
        const float open = image.getColourAt( 35, 72, 0 ).r;
        const float inSunShadow = image.getColourAt( 42, 50, 0 ).r;
        const float inSpotShadow = image.getColourAt( 50, 50, 0 ).r;
        bool passed = rendered;
        if ( steps[ i ].sun || steps[ i ].spot )
            passed = passed && open > 0.1f;
        else
            passed = passed && open < 0.01f;
        if ( steps[ i ].sun && !steps[ i ].spot )
            passed = passed && inSunShadow < 0.01f && inSpotShadow > 0.1f;
        if ( !steps[ i ].sun && steps[ i ].spot )
            passed = passed && inSpotShadow < 0.01f;
        Check( steps[ i ].id, passed, GUCEF::CORE::CString( steps[ i ].text ) + ( rendered ? ": open floor " : ": the frame failed, open floor " ) +
               GUCEF::CORE::FloatToString( open ) + ", shadow of the directional light " + GUCEF::CORE::FloatToString( inSunShadow ) +
               ", shadow of the spot light " + GUCEF::CORE::FloatToString( inSpotShadow ) );
    }

    compositorManager->removeWorkspace( workspace );
    textures->destroyTexture( target );
    scene->destroyAllItems();
    scene->destroyAllLights();
    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** Whether what the preprocessor makes of a vertex program has the text that is to be there and not the one that is not */
static bool
KeepsTakenBranchOnly( const char* name, const char* body )
{GUCEF_TRACE;

    Ogre::HighLevelGpuProgramPtr program = Ogre::HighLevelGpuProgramManager::getSingleton().createProgram(
        name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, "glsl", Ogre::GPT_VERTEX_PROGRAM );
    program->setSource( Ogre::String( "#version 330 core\n" ) + body + "\nvoid main() { gl_Position = vec4( 0.0 ); }\n" );
    program->load();
    const Ogre::String& source = program->getSource();
    const bool result = program->isLoaded() && Ogre::String::npos != source.find( "isTaken" ) && Ogre::String::npos == source.find( "isNotTaken" );
    Ogre::HighLevelGpuProgramManager::getSingleton().remove( program );
    return result;
}

/*-------------------------------------------------------------------------*/

/** GL6: the branches of #if, #elif and #else that the GLSL preprocessor takes */
static int
RunGlslPreprocessorHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    Ogre::NameValuePairList options;
    options[ "Interface" ] = HeadlessEglInterface;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "the headless EGL interface of GL3Plus does not start here: " + failure );
    Ogre::Window* window = fixture.CreateWindow( "glsl", 16, 16, Ogre::NameValuePairList(), Ogre::ColourValue::Black, failure );
    Check( "GL6.1", GUCEF_NULL != window, "a window is made: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;

    #define TAKEN "const float isTaken = 1.0;\n"
    #define NOT_TAKEN "const float isNotTaken = 1.0;\n"
    Check( "GL6.2", KeepsTakenBranchOnly( "GL6.2", "#if 1\n" TAKEN "#elif 0\n" NOT_TAKEN "#else\n" NOT_TAKEN "#endif\n" ),
           "true #if, false #elif, #else: the #if branch only" );
    Check( "GL6.3", KeepsTakenBranchOnly( "GL6.3", "#if 1\n" TAKEN "#elif 1\n" NOT_TAKEN "#else\n" NOT_TAKEN "#endif\n" ),
           "true #if, true #elif, #else: the #if branch only" );
    Check( "GL6.4", KeepsTakenBranchOnly( "GL6.4", "#if 0\n" NOT_TAKEN "#elif 1\n" TAKEN "#elif 1\n" NOT_TAKEN "#else\n" NOT_TAKEN "#endif\n" ),
           "false #if, two true #elif, #else: the first #elif branch only" );
    Check( "GL6.5", KeepsTakenBranchOnly( "GL6.5", "#if 0\n" NOT_TAKEN "#elif 0\n" NOT_TAKEN "#else\n" TAKEN "#endif\n" ),
           "false #if, false #elif, #else: the #else branch" );
    Check( "GL6.6", KeepsTakenBranchOnly( "GL6.6", "#define THERE 1\n#ifndef THERE\n" NOT_TAKEN "#elif 1\n" TAKEN "#else\n" NOT_TAKEN "#endif\n" ),
           "false #ifndef, true #elif, #else: the #elif branch only" );
    Check( "GL6.7", KeepsTakenBranchOnly( "GL6.7", "#if 1\n#if 0\n" NOT_TAKEN "#elif 1\n" TAKEN "#endif\n#elif 0\n" NOT_TAKEN "#else\n" NOT_TAKEN "#endif\n" ),
           "a level inside a taken branch keeps the state of the level around it" );
    Check( "GL6.8", !KeepsTakenBranchOnly( "GL6.8", "#if 1\n" NOT_TAKEN "#endif\n" ),
           "the text of a taken branch is found" );
    #undef TAKEN
    #undef NOT_TAKEN

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** Whether 16 bit values with a sign that go into a texture of the format come back from it as they went in */
static bool
KeepsSignedValues( CWindowFixture& fixture, const char* name, Ogre::PixelFormatGpu format, GUCEF::CORE::CString& problem )
{GUCEF_TRACE;

    static const GUCEF::Int16 values[] = { -32767, -16384, -1, 0, 1, 255, 16384, 32767 };
    const GUCEF::UInt32 size = 4;
    const GUCEF::UInt32 channels = Ogre::PixelFormatGpuUtils::getNumberOfComponents( format );
    Ogre::Image2 before;
    before.createEmptyImage( size, size, 1, Ogre::TextureTypes::Type2D, format );
    for ( GUCEF::UInt32 y=0; y<size; ++y )
    {
        GUCEF::Int16* const row = reinterpret_cast< GUCEF::Int16* >( before.getData( 0 ).at( 0, y, 0 ) );
        for ( GUCEF::UInt32 i=0; i<size*channels; ++i )
            row[ i ] = values[ ( y * 3 + i ) % 8 ];
    }

    Ogre::TextureGpuManager* const textures = fixture.GetRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* const texture = textures->createTexture( name, Ogre::GpuPageOutStrategy::Discard, 0, Ogre::TextureTypes::Type2D );
    bool isSame = true;
    try
    {
        texture->setResolution( size, size );
        texture->setPixelFormat( format );
        texture->_transitionTo( Ogre::GpuResidency::Resident, (Ogre::uint8*) GUCEF_NULL );
        before.uploadTo( texture, 0, 0 );
        texture->notifyDataIsReady();
        Ogre::Image2 after;
        after.convertFromTexture( texture, 0, 0 );
        for ( GUCEF::UInt32 y=0; y<size && isSame; ++y )
            isSame = 0 == memcmp( before.getData( 0 ).at( 0, y, 0 ), after.getData( 0 ).at( 0, y, 0 ), size * channels * sizeof(GUCEF::Int16) );
        if ( !isSame )
            problem = "the values that come back are others";
    }
    catch ( const Ogre::Exception& e )
    {
        isSame = false;
        problem = e.getFullDescription().c_str();
    }
    textures->destroyTexture( texture );
    return isSame;
}

/*-------------------------------------------------------------------------*/

/** GL9: textures of 16 bits with a sign */
static int
RunSignedFormatsHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    Ogre::NameValuePairList options;
    options[ "Interface" ] = HeadlessEglInterface;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "the headless EGL interface of GL3Plus does not start here: " + failure );
    Ogre::Window* window = fixture.CreateWindow( "formats", 16, 16, Ogre::NameValuePairList(), Ogre::ColourValue::Black, failure );
    Check( "GL9.1", GUCEF_NULL != window, "a window is made: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;

    static const struct { const char* id; Ogre::PixelFormatGpu format; } formats[] = {
        { "GL9.2", Ogre::PFG_R16_SNORM },
        { "GL9.3", Ogre::PFG_RG16_SNORM },
        { "GL9.4", Ogre::PFG_RG16_SINT },
        { "GL9.5", Ogre::PFG_RGBA16_SNORM } };
    for ( size_t i=0; i<sizeof(formats)/sizeof(formats[0]); ++i )
    {
        GUCEF::CORE::CString problem;
        const bool isSame = KeepsSignedValues( fixture, formats[ i ].id, formats[ i ].format, problem );
        Check( formats[ i ].id, isSame, GUCEF::CORE::CString( Ogre::PixelFormatGpuUtils::toString( formats[ i ].format ) ) + " keeps what is uploaded " + problem );
    }

    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL10: an item that is given no datablock */
static int
RunNoDatablockHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    Ogre::NameValuePairList options;
    options[ "Interface" ] = HeadlessEglInterface;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "the headless EGL interface of GL3Plus does not start here: " + failure );
    Ogre::Window* window = fixture.CreateWindow( "datablock", 16, 16, Ogre::NameValuePairList(), Ogre::ColourValue::Black, failure );
    const bool ready = GUCEF_NULL != window && RegisterHlmsFromVfs( fixture.GetEnvironment(), failure );
    Check( "GL10.1", ready, "a window and the HLMS are made: " + failure );
    if ( !ready )
        return HelperExitFail;

    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    Ogre::v1::MeshPtr planeV1 = Ogre::v1::MeshManager::getSingleton().createPlane( "GucefTestShadowPlaneV1", group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ),
                                                                                    1.0f, 1.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
    Ogre::MeshManager::getSingleton().createByImportingV1( "GucefTestShadowPlane", group, planeV1.get(), false, false, false )->load();
    planeV1.reset();
    Ogre::Item* const item = AddShadowPlane( fixture.GetSceneManager(), 0.0f, 0.0f, 1.0f, false );
    Ogre::HlmsManager* const manager = fixture.GetRoot()->getHlmsManager();
    Ogre::HlmsDatablock* const own = manager->getHlms( Ogre::HLMS_PBS )->createDatablock( "GucefTestOwnBlock", "GucefTestOwnBlock", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() );
    Ogre::SubItem* const part = item->getSubItem( 0 );
    part->setDatablock( own );
    Check( "GL10.2", own == part->getDatablock() && 1 == own->getLinkedRenderables().size(), "the item has the datablock it is given" );
    part->setDatablock( static_cast< Ogre::HlmsDatablock* >( GUCEF_NULL ) );
    Check( "GL10.3", manager->getDefaultDatablock() == part->getDatablock() && own->getLinkedRenderables().empty(), "without a datablock it has the default one" );
    Check( "GL10.4", RenderFrames( fixture, 2 ), "frames are made with it" );
    part->_setNullDatablock();
    part->setDatablock( static_cast< Ogre::HlmsDatablock* >( GUCEF_NULL ) );
    Check( "GL10.5", manager->getDefaultDatablock() == part->getDatablock(), "it has the default one after its datablock was taken away too" );

    fixture.GetSceneManager()->destroyAllItems();
    fixture.DestroyWindow( window );
    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL11: fences while no context is current */
static int
RunNoCurrentContextHelper( void )
{GUCEF_TRACE;

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    Ogre::NameValuePairList options;
    options[ "Interface" ] = HeadlessEglInterface;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "the headless EGL interface of GL3Plus does not start here: " + failure );
    Ogre::Window* window = fixture.CreateWindow( "context", 16, 16, Ogre::NameValuePairList(), Ogre::ColourValue::Black, failure );
    Check( "GL11.1", GUCEF_NULL != window && RenderFrames( fixture, 5 ), "frames are made in a window: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;

    // more than a quarter of a staging buffer, so that the staging buffer has a fence until the end of the root
    const size_t vertexCount = 512 * 1024;
    Ogre::RenderSystem* const renderSystem = fixture.GetRenderSystem();
    Ogre::VaoManager* const vaoManager = renderSystem->getVaoManager();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT4, Ogre::VES_POSITION ) );
    GUCEF::vector< GUCEF::Float32 > vertices( vertexCount * 4, 1.0f );
    Ogre::VertexBufferPacked* const buffer = vaoManager->createVertexBuffer( elements, vertexCount, Ogre::BT_DEFAULT, GUCEF_NULL, false );
    buffer->upload( &vertices[ 0 ], 0, vertexCount );

    renderSystem->preExtraThreadsStarted();
    vaoManager->waitForTailFrameToFinish();
    Check( "GL11.2", true, "waiting for a frame ends without a current context" );

    // the context is not made current again before the end
    fixture.Shutdown();
    Check( "GL11.3", GUCEF_NULL == Ogre::Root::getSingletonPtr(), "the root ends without a current context" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** GL7 and GL8: windows that are made after the last window was closed and beside another window */
static int
RunWindowSequenceHelper( const Ogre::NameValuePairList& options, const char* idPrefix )
{GUCEF_TRACE;

    const GUCEF::CORE::CString id( idPrefix );
    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !SetupGl3Plus( fixture, options, failure ) )
        return Skip( "GL3Plus does not start here: " + failure );

    Ogre::NameValuePairList parameters;
    parameters[ "vsync" ] = "false";
    const Ogre::ColourValue red( 1.0f, 0.0f, 0.0f, 1.0f ), green( 0.0f, 1.0f, 0.0f, 1.0f ), blue( 0.0f, 0.0f, 1.0f, 1.0f );
    Ogre::ColourValue colour;

    Ogre::Window* first = fixture.CreateWindow( "first", 64, 48, parameters, red, failure );
    bool passed = GUCEF_NULL != first && RenderFrames( fixture, 3 ) && fixture.CapturePixel( first, 5, 5, colour ) && IsColour( colour, 1.0f, 0.0f, 0.0f );
    Check( ( id + ".1" ).C_String(), passed,
           "the first window renders: " + ColourText( colour ) + " " + failure );
    if ( GUCEF_NULL == first )
        return HelperExitFail;

    // a texture made while the first window is there has to survive it
    Ogre::TextureGpuManager* textures = fixture.GetRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textures->createTexture( "GucefTestSurvivor", Ogre::GpuPageOutStrategy::Discard, 0, Ogre::TextureTypes::Type2D );
    texture->setResolution( 4, 4 );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->_transitionTo( Ogre::GpuResidency::Resident, (Ogre::uint8*) GUCEF_NULL );
    Ogre::Image2 pixels;
    pixels.createEmptyImage( 4, 4, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_RGBA8_UNORM );
    for ( GUCEF::UInt32 y=0; y<4; ++y )
        for ( GUCEF::UInt32 x=0; x<4; ++x )
            pixels.setColourAt( green, x, y, 0 );
    pixels.uploadTo( texture, 0, 0 );
    texture->notifyDataIsReady();

    fixture.DestroyWindow( first );
    Ogre::Window* second = fixture.CreateWindow( "second", 80, 60, parameters, green, failure );
    passed = GUCEF_NULL != second && HasSize( second, 80, 60 ) && RenderFrames( fixture, 3 ) &&
             fixture.CapturePixel( second, 5, 5, colour ) && IsColour( colour, 0.0f, 1.0f, 0.0f );
    Check( ( id + ".2" ).C_String(), passed,
           "a window made after the last one was closed renders: " + ColourText( colour ) + " " + failure );
    if ( GUCEF_NULL == second )
        return HelperExitFail;

    Ogre::Image2 readBack;
    readBack.convertFromTexture( texture, 0, 0 );
    colour = readBack.getColourAt( 2, 2, 0 );
    Check( ( id + ".3" ).C_String(), IsColour( colour, 0.0f, 1.0f, 0.0f ), "a texture made before the last window was closed still has its pixels: " + ColourText( colour ) );
    textures->destroyTexture( texture );

    // not over the second window: the pixels of a window that are covered by another one are undefined
    parameters[ "left" ] = "400";
    parameters[ "top" ] = "400";
    Ogre::Window* third = fixture.CreateWindow( "third", 32, 32, parameters, blue, failure );
    Ogre::ColourValue secondColour;
    passed = GUCEF_NULL != third && RenderFrames( fixture, 6 ) && fixture.CapturePixel( third, 5, 5, colour ) && IsColour( colour, 0.0f, 0.0f, 1.0f ) &&
             fixture.CapturePixel( second, 5, 5, secondColour ) && IsColour( secondColour, 0.0f, 1.0f, 0.0f );
    Check( ( id + ".4" ).C_String(), passed,
           "two windows beside each other render their own frame: " + ColourText( secondColour ) + " and " + ColourText( colour ) + " " + failure );

    // the older window goes first, then the last one, a frame without a window, and a window again
    fixture.DestroyWindow( second );
    passed = RenderFrames( fixture, 2 ) && fixture.CapturePixel( third, 5, 5, colour ) && IsColour( colour, 0.0f, 0.0f, 1.0f );
    Check( ( id + ".5" ).C_String(), passed,
           "the window that is left renders after the older one was closed: " + ColourText( colour ) );
    fixture.DestroyWindow( third );
    Ogre::Window* fourth = fixture.CreateWindow( "fourth", 16, 16, parameters, red, failure );
    passed = GUCEF_NULL != fourth && RenderFrames( fixture, 2 ) && fixture.CapturePixel( fourth, 5, 5, colour ) && IsColour( colour, 1.0f, 0.0f, 0.0f );
    Check( ( id + ".6" ).C_String(), passed,
           "a window made after the last one was closed for the second time renders: " + ColourText( colour ) + " " + failure );

    // the shutdown with no window left
    fixture.DestroyWindow( fourth );
    fixture.Shutdown();
    Check( ( id + ".7" ).C_String(), true, "the Root goes with no window left" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

int
RunWindowHelper( const GUCEF::CORE::CString& mode )
{GUCEF_TRACE;

    int result = HelperExitFail;
    try
    {
        // what the helper logs goes to the file the case reads
        const GUCEF::CORE::CString logPath = GUCEF::CORE::GetEnv( HelperLogEnvironmentVariable );
        GUCEF::CORE::CFileAccess logFileAccess( logPath, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        if ( !logPath.IsNULLOrEmpty() )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::VFS::CVfsGlobal::Instance();

        const GUCEF::CORE::CString name = mode.SubstrToIndex( (GUCEF::UInt32) strlen( HelperPrefix ), false );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        if ( "gl-glx" == name )
            result = RunGlxHelper();
        else
        if ( "gl-glx-input" == name )
            result = RunGlxInputHelper();
        else
        if ( "gl-glx-resize" == name )
            result = RunGlxResizeHelper();
        else
        if ( "gl-nodisplay" == name )
            result = RunGlNoDisplayHelper();
        else
        if ( "gl-glx-sequence" == name )
            result = RunWindowSequenceHelper( Ogre::NameValuePairList(), "GL8" );
        else
        #endif
        if ( "gl-egl" == name )
            result = RunEglHelper();
        else
        if ( "gl-glsl" == name )
            result = RunGlslPreprocessorHelper();
        else
        if ( "gl-signed-formats" == name )
            result = RunSignedFormatsHelper();
        else
        if ( "gl-no-datablock" == name )
            result = RunNoDatablockHelper();
        else
        if ( "gl-no-current-context" == name )
            result = RunNoCurrentContextHelper();
        else
        if ( "gl-egl-sequence" == name )
        {
            Ogre::NameValuePairList options;
            options[ "Interface" ] = HeadlessEglInterface;
            result = RunWindowSequenceHelper( options, "GL7" );
        }
        else
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        if ( "vk-xcb" == name )
            result = RunVulkanXcbHelper();
        else
        if ( "vk-xcb-input" == name )
            result = RunVulkanXcbInputHelper();
        else
        if ( "vk-xcb-size" == name )
            result = RunVulkanXcbSizeHelper();
        else
        if ( "vk-mixed" == name )
            result = RunVulkanMixedHelper();
        else
        #endif
        if ( "vk-null" == name )
            result = RunVulkanNullHelper();
        else
        if ( "vk-atlas" == name )
            result = RunVulkanShadowAtlasHelper();
        else
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Unknown window helper: " << mode );
            result = Skip( "this platform has no such window helper: " + mode );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": " << e.getFullDescription().c_str() );
        result = HelperExitFail;
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": unknown exception" );
        result = HelperExitFail;
    }
    GUCEF::CORE::CLogStreamScope::FlushLogs();
    GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE CASES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The driver manifest of the lavapipe software driver, empty when it is not installed */
static GUCEF::CORE::CString
FindLavapipeDriver( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    static const char* const directories[] = { "/usr/share/vulkan/icd.d", "/etc/vulkan/icd.d", "/usr/local/share/vulkan/icd.d" };
    for ( size_t i=0; i<sizeof( directories ) / sizeof( directories[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( directories[ i ], "lvp_icd.json" );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #endif
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The EGL vendor manifest of Mesa, empty when it is not installed: the headless case runs on the software rasteriser of Mesa when it is */
static GUCEF::CORE::CString
FindMesaEglVendor( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    static const char* const directories[] = { "/usr/share/glvnd/egl_vendor.d", "/etc/glvnd/egl_vendor.d", "/usr/local/share/glvnd/egl_vendor.d" };
    for ( size_t i=0; i<sizeof( directories ) / sizeof( directories[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( directories[ i ], "50_mesa.json" );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #endif
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** Why no window can be rendered here, empty when it can */
static GUCEF::CORE::CString
WhyNoRendering( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX )
    return "the cases of the native windows of OgreNext run on Linux only";
    #else
    if ( GUCEF::CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    return GUCEF::CORE::CString();
    #endif
}

/*-------------------------------------------------------------------------*/

/** Why no window can be made on an X server, empty when it can: only a server for tests, never a desktop by surprise */
static GUCEF::CORE::CString
WhyNoX11Windows( void )
{GUCEF_TRACE;

    const GUCEF::CORE::CString renderingReason = WhyNoRendering();
    if ( !renderingReason.IsNULLOrEmpty() )
        return renderingReason;
    if ( GUCEF::CORE::GetEnv( "GUCEF_TEST_X11_WINDOWS" ) != "1" || GUCEF::CORE::GetEnv( "DISPLAY" ).IsNULLOrEmpty() )
        return "windows on the X server of DISPLAY are made only with GUCEF_TEST_X11_WINDOWS=1 (a server for tests such as Xvfb)";
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The part of the log after "SKIP " on the line that has it, empty when there is none */
static GUCEF::CORE::CString
GetSkipReason( const GUCEF::CORE::CString& log )
{GUCEF_TRACE;

    const GUCEF::Int32 at = log.HasSubstr( "SKIP " );
    if ( at < 0 )
        return GUCEF::CORE::CString();
    GUCEF::CORE::CString rest = log.SubstrToIndex( (GUCEF::UInt32) at + 5, false );
    const GUCEF::Int32 lineEnd = rest.HasSubstr( "\n" );
    return lineEnd >= 0 ? rest.SubstrToIndex( (GUCEF::UInt32) lineEnd, true ) : rest;
}

/*-------------------------------------------------------------------------*/

/**
 *  Runs a helper and reads its log. Returns false when the helper could not run or did not end in time.
 *  The environment of the helper: the plug-in libraries, the log file, and what 'extra' sets.
 */
static bool
RunWindowHelperProcess( const GUCEF::CORE::CString& name                        ,
                        const GUCEF::CORE::CProcess::TStringMap& extraEnvironment ,
                        GUCEF::Int32& exitCode                                  ,
                        GUCEF::CORE::CString& log                               ,
                        GUCEF::CORE::CString& output                            )
{GUCEF_TRACE;

    const GUCEF::CORE::CString exePath = GetTestAppPath();
    const GUCEF::CORE::CString workDir = GetTestWorkDir( "W_" + name );
    const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );

    GUCEF::CORE::CProcess::TStringMap environment = extraEnvironment;
    environment[ HelperEnvironmentVariable ] = HelperPrefix + name;
    environment[ HelperLogEnvironmentVariable ] = logPath;
    environment[ GlPluginEnvironmentVariable ] = FindBuiltPlugin( "OgreNextRenderSystem_GL3Plus" );
    environment[ VulkanPluginEnvironmentVariable ] = FindBuiltPlugin( "OgreNextRenderSystem_Vulkan" );
    environment[ InputPluginEnvironmentVariable ] = FindBuiltPlugin( "inputdriverXWINMSG" );
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";

    const bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 240000 );
    log = ReadTextFile( logPath );
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "window helper " << name << ": exit code " << exitCode << ", log:\n" << log << "\noutput: " << output );
    RemoveTestWorkDir( "W_" + name );
    return ran;
}

/*-------------------------------------------------------------------------*/

/** The environment of a helper that makes windows on the X server of the test run */
static GUCEF::CORE::CProcess::TStringMap
MakeX11Environment( void )
{GUCEF_TRACE;

    GUCEF::CORE::CProcess::TStringMap environment;
    // the GL client software renders: the result does not depend on the video card of the machine
    environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
    return environment;
}

/*-------------------------------------------------------------------------*/

/** The environment of a helper that uses the lavapipe Vulkan driver, with an X server or without */
static GUCEF::CORE::CProcess::TStringMap
MakeVulkanEnvironment( const GUCEF::CORE::CString& lavapipe, bool withDisplay )
{GUCEF_TRACE;

    GUCEF::CORE::CProcess::TStringMap environment;
    environment[ "VK_DRIVER_FILES" ] = lavapipe;
    environment[ "VK_ICD_FILENAMES" ] = lavapipe;
    if ( !withDisplay )
    {
        environment[ "DISPLAY" ] = "";
        environment[ "WAYLAND_DISPLAY" ] = "";
    }
    return environment;
}

/*-------------------------------------------------------------------------*/

/** True when the log has the line of a check that passed */
static bool
HasPassedCheck( const GUCEF::CORE::CString& log, const char* id )
{GUCEF_TRACE;

    return log.HasSubstr( GUCEF::CORE::CString( "CHECK " ) + id + " PASS " ) > -1;
}

/*-------------------------------------------------------------------------*/

/**
 *  Asserts what every case asserts of its helper: it ran, it ended with a pass, and the checks that are named passed.
 *  When the helper skipped itself, 'skipReason' tells why and nothing else is asserted.
 */
static void
AssertHelperChecks( const char* caseName               ,
                    bool ran                           ,
                    GUCEF::Int32 exitCode              ,
                    const GUCEF::CORE::CString& log    ,
                    const char* const* checkIds        ,
                    GUCEF::CORE::CString& skipReason   )
{GUCEF_TRACE;

    GUCEF_TESTFW_ASSERT_TRUE( ran );
    if ( !ran )
        return;

    if ( HelperExitSkip == exitCode )
    {
        skipReason = GetSkipReason( log );
        if ( skipReason.IsNULLOrEmpty() )
            skipReason = "the helper skipped the case";
        return;
    }

    GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );
    for ( size_t i=0; GUCEF_NULL != checkIds[ i ]; ++i )
    {
        const bool passed = HasPassedCheck( log, checkIds[ i ] );
        if ( !passed )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, caseName << ": check " << checkIds[ i ] << " did not pass" );
        }
        GUCEF_TESTFW_ASSERT_TRUE( passed );
    }
}

/*-------------------------------------------------------------------------*/

void
PerformWindowTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Windows" );

    const GUCEF::CORE::CString noRendering = WhyNoRendering();
    const GUCEF::CORE::CString noX11 = WhyNoX11Windows();
    const GUCEF::CORE::CString lavapipe = FindLavapipeDriver();
    const GUCEF::CORE::CString glPlugin = FindBuiltPlugin( "OgreNextRenderSystem_GL3Plus" );
    const GUCEF::CORE::CString vulkanPlugin = FindBuiltPlugin( "OgreNextRenderSystem_Vulkan" );
    const GUCEF::CORE::CString inputPlugin = FindBuiltPlugin( "inputdriverXWINMSG" );
    const GUCEF::CORE::CString exePath = GetTestAppPath();

    static const char* const glxChecks[] = { "GL1.1", "GL1.2", "GL1.3", "GL1.4", "GL1.5", "GL1.6", "GL1.7", "GL1.8", GUCEF_NULL };
    static const char* const glxInputChecks[] = { "GL2.0", "GL2.1", "GL2.2", "GL2.3", "GL2.4", GUCEF_NULL };
    static const char* const glxResizeChecks[] = { "GL3.0", "GL3.1", "GL3.2", "GL3.3", "GL3.4", "GL3.5", "GL3.6", "GL3.7", "GL3.8", GUCEF_NULL };
    static const char* const noDisplayChecks[] = { "GL4.1", "GL4.2", "GL4.3", GUCEF_NULL };
    static const char* const eglChecks[] = { "GL5.1", "GL5.2", "GL5.3", "GL5.4", "GL5.5", GUCEF_NULL };
    static const char* const glslChecks[] = { "GL6.1", "GL6.2", "GL6.3", "GL6.4", "GL6.5", "GL6.6", "GL6.7", "GL6.8", GUCEF_NULL };
    static const char* const eglSequenceChecks[] = { "GL7.1", "GL7.2", "GL7.3", "GL7.4", "GL7.5", "GL7.6", "GL7.7", GUCEF_NULL };
    static const char* const glxSequenceChecks[] = { "GL8.1", "GL8.2", "GL8.3", "GL8.4", "GL8.5", "GL8.6", "GL8.7", GUCEF_NULL };
    static const char* const signedFormatChecks[] = { "GL9.1", "GL9.2", "GL9.3", "GL9.4", "GL9.5", GUCEF_NULL };
    static const char* const noDatablockChecks[] = { "GL10.1", "GL10.2", "GL10.3", "GL10.4", "GL10.5", GUCEF_NULL };
    static const char* const noContextChecks[] = { "GL11.1", "GL11.2", "GL11.3", GUCEF_NULL };
    static const char* const vulkanChecks[] = { "VK1.1", "VK1.2", "VK1.3", "VK1.4", "VK1.5", "VK1.6", "VK1.7", "VK1.8", "VK1.9", "VK1.10", "VK1.11", GUCEF_NULL };
    static const char* const vulkanInputChecks[] = { "VK2.0", "VK2.1", "VK2.2", "VK2.3", "VK2.4", GUCEF_NULL };
    static const char* const vulkanSizeChecks[] = { "VK3.1", "VK3.2", "VK3.3", GUCEF_NULL };
    static const char* const vulkanNullChecks[] = { "VK4.1", "VK4.2", "VK4.3", "VK4.4", "VK4.5", "VK4.6", "VK4.7", GUCEF_NULL };
    static const char* const vulkanMixedChecks[] = { "VK5.1", "VK5.2", "VK5.3", "VK5.4", "VK5.5", "VK5.6", GUCEF_NULL };
    static const char* const vulkanAtlasChecks[] = { "VK6.1", "VK6.2", "VK6.3", "VK6.4", "VK6.5", "VK6.6", GUCEF_NULL };

    GUCEF_TESTFW_TESTCASE( "GL1: GL3Plus makes a GLX child window of a native X window (parentWindowHandle), a frame is cleared and presented, the render window has a stencil, the native window outlives it" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-glx", MakeX11Environment(), exitCode, log, output );
            AssertHelperChecks( "GL1", ran, exitCode, log, glxChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL2: pointer and key events made through XTEST reach the input driver of the native X window through the GLX child that covers it" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( inputPlugin.IsNULLOrEmpty(), "the input driver plug-in inputdriverXWINMSG is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-glx-input", MakeX11Environment(), exitCode, log, output );
            AssertHelperChecks( "GL2", ran, exitCode, log, glxInputChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL3: a resize of the native window is followed by the GLX child through requestResolution and by the render target through the window event pump of OgreNext" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-glx-resize", MakeX11Environment(), exitCode, log, output );
            AssertHelperChecks( "GL3", ran, exitCode, log, glxResizeChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL4: GL3Plus with its default interface and no display falls back to the headless EGL interface and makes a window without a native window" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-nodisplay", environment, exitCode, log, output );
            AssertHelperChecks( "GL4", ran, exitCode, log, noDisplayChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL5: GL3Plus with the headless EGL interface makes a window without a display or a native window and renders a frame into it" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-egl", environment, exitCode, log, output );
            AssertHelperChecks( "GL5", ran, exitCode, log, eglChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL6: the GLSL preprocessor of GL3Plus takes one branch of #if, #elif and #else" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-glsl", environment, exitCode, log, output );
            AssertHelperChecks( "GL6", ran, exitCode, log, glslChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL7: GL3Plus on the headless EGL interface makes windows after the last one was closed and beside another one" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-egl-sequence", environment, exitCode, log, output );
            AssertHelperChecks( "GL7", ran, exitCode, log, eglSequenceChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL8: GL3Plus on GLX makes windows after the last one was closed and beside another one" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-glx-sequence", MakeX11Environment(), exitCode, log, output );
            AssertHelperChecks( "GL8", ran, exitCode, log, glxSequenceChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL9: textures of 16 bits with a sign keep the values that are uploaded with GL3Plus" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-signed-formats", environment, exitCode, log, output );
            AssertHelperChecks( "GL9", ran, exitCode, log, signedFormatChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL10: a renderable that is given no datablock has the default one" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-no-datablock", environment, exitCode, log, output );
            AssertHelperChecks( "GL10", ran, exitCode, log, noDatablockChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GL11: waiting for the graphics card and the end of the root do not hang while no context is current" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            const GUCEF::CORE::CString mesaVendor = FindMesaEglVendor();
            if ( !mesaVendor.IsNULLOrEmpty() )
                environment[ "__EGL_VENDOR_LIBRARY_FILENAMES" ] = mesaVendor;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "gl-no-current-context", environment, exitCode, log, output );
            AssertHelperChecks( "GL11", ran, exitCode, log, noContextChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK1: Vulkan makes a window on a native X window from SDL2x11 without a child window, presents a frame in it, does not read the handle struct again, follows a resize through windowMovedOrResized and leaves the native window alive" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-xcb", MakeVulkanEnvironment( lavapipe, true ), exitCode, log, output );
            AssertHelperChecks( "VK1", ran, exitCode, log, vulkanChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK2: pointer and key events made through XTEST reach the input driver of the native X window that carries a Vulkan window" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF_TESTFW_SKIP_IF( inputPlugin.IsNULLOrEmpty(), "the input driver plug-in inputdriverXWINMSG is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-xcb-input", MakeVulkanEnvironment( lavapipe, true ), exitCode, log, output );
            AssertHelperChecks( "VK2", ran, exitCode, log, vulkanInputChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK3: a Vulkan window made for a size that differs from the size of its native window takes the size of the native window through windowMovedOrResized" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-xcb-size", MakeVulkanEnvironment( lavapipe, true ), exitCode, log, output );
            AssertHelperChecks( "VK3", ran, exitCode, log, vulkanSizeChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK4: Vulkan makes a null window (windowType) without a display, renders a frame into it and keeps the size it was made with" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-null", MakeVulkanEnvironment( lavapipe, false ), exitCode, log, output );
            AssertHelperChecks( "VK4", ran, exitCode, log, vulkanNullChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK5: a Vulkan null window and a Vulkan window on a native X window live in one Root, each with its own frame" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-mixed", MakeVulkanEnvironment( lavapipe, true ), exitCode, log, output );
            AssertHelperChecks( "VK5", ran, exitCode, log, vulkanMixedChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK6: a shadow node with two atlases draws the scene when one or none of its atlases has a light" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunWindowHelperProcess( "vk-atlas", MakeVulkanEnvironment( lavapipe, false ), exitCode, log, output );
            AssertHelperChecks( "VK6", ran, exitCode, log, vulkanAtlasChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
