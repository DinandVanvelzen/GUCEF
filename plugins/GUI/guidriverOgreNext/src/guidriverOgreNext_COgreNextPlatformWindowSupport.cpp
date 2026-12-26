/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#include <OgreStringConverter.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextPlatformWindowSupport::XWinGLBackend = "XWinGL";
const CORE::CString COgreNextPlatformWindowSupport::WaylandBackend = "Wayland";
const CORE::CString COgreNextPlatformWindowSupport::Win32Backend = "Win32";
const CORE::CString COgreNextPlatformWindowSupport::AndroidGLESBackend = "AndroidGLES";
const CORE::CString COgreNextPlatformWindowSupport::EmscriptenBackend = "Emscripten";
const CORE::CString COgreNextPlatformWindowSupport::CocoaBackend = "Cocoa";
const CORE::CString COgreNextPlatformWindowSupport::OffscreenBackend = "Offscreen";
const CORE::CString COgreNextPlatformWindowSupport::PlatformBackendParameterName = "PlatformBackend";

/** How much earlier than its time a frame is drawn, as pulses come at whole milliseconds */
static const Float64 FrameSlackInMs = 0.5;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
COgreNextPlatformWindowSupport::GetDefaultPlatformBackendForPlatform( UInt32 gucefPlatform )
{GUCEF_TRACE;

    switch ( gucefPlatform )
    {
        case GUCEF_PLATFORM_LINUX: return XWinGLBackend;
        case GUCEF_PLATFORM_MSWIN: return Win32Backend;
        case GUCEF_PLATFORM_ANDROID: return AndroidGLESBackend;
        default: return OffscreenBackend;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextPlatformWindowSupport::GetDefaultPlatformBackend( void )
{GUCEF_TRACE;

    return GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextPlatformWindowSupport::SelectPlatformBackend( const CORE::CValueList* params      ,
                                                       const CORE::CString& defaultBackend )
{GUCEF_TRACE;

    if ( GUCEF_NULL == params || !params->HasKey( PlatformBackendParameterName ) )
        return defaultBackend;
    const CORE::CString asked = params->GetValueAlways( PlatformBackendParameterName ).AsString( CORE::CString::Empty, true ).Trim( true ).Trim( false );
    if ( asked.IsNULLOrEmpty() )
        return defaultBackend;

    const CORE::CString* known[] = { &XWinGLBackend, &WaylandBackend, &Win32Backend, &AndroidGLESBackend, &EmscriptenBackend, &CocoaBackend, &OffscreenBackend };
    for ( UInt32 i=0; i<sizeof( known ) / sizeof( known[ 0 ] ); ++i )
        if ( asked.Equals( *known[ i ], false ) )
            return *known[ i ];
    return asked;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::IsKnownPlatformBackend( const CORE::CString& backendName )
{GUCEF_TRACE;

    return XWinGLBackend == backendName || WaylandBackend == backendName || Win32Backend == backendName ||
           AndroidGLESBackend == backendName || EmscriptenBackend == backendName || CocoaBackend == backendName || OffscreenBackend == backendName;
}

/*-------------------------------------------------------------------------*/

COgreNextPlatformWindowSupport::ERenderSystemKind
COgreNextPlatformWindowSupport::GetRenderSystemKind( const CORE::CString& name )
{GUCEF_TRACE;

    // a table of C strings that is only read, filled by aggregate initialisation
    struct SKindName { const char* name; ERenderSystemKind kind; };
    static const SKindName names[] =
    {
        { "OpenGL 3+ Rendering Subsystem", RENDERSYSTEMKIND_GL3PLUS }, { "OpenGL", RENDERSYSTEMKIND_GL3PLUS }, { "GL3Plus", RENDERSYSTEMKIND_GL3PLUS },
        { "Vulkan Rendering Subsystem", RENDERSYSTEMKIND_VULKAN }, { "Vulkan", RENDERSYSTEMKIND_VULKAN },
        { "Direct3D11 Rendering Subsystem", RENDERSYSTEMKIND_D3D11 }, { "Direct3D 11", RENDERSYSTEMKIND_D3D11 }, { "Direct3D11", RENDERSYSTEMKIND_D3D11 }, { "D3D11", RENDERSYSTEMKIND_D3D11 },
        { "Metal Rendering Subsystem", RENDERSYSTEMKIND_METAL }, { "Metal", RENDERSYSTEMKIND_METAL },
        { "NULL Rendering Subsystem", RENDERSYSTEMKIND_NULL }, { "Null", RENDERSYSTEMKIND_NULL }
    };

    const CORE::CString trimmed = name.Trim( true ).Trim( false );
    for ( UInt32 i=0; i<(UInt32)( sizeof( names ) / sizeof( names[ 0 ] ) ); ++i )
        if ( trimmed.Equals( names[ i ].name, false ) )
            return names[ i ].kind;
    return RENDERSYSTEMKIND_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::IsPlatformBackendSupportedOnPlatform( UInt32 gucefPlatform             ,
                                                                      const CORE::CString& backendName ,
                                                                      CORE::CString& reason            )
{GUCEF_TRACE;

    if ( !IsKnownPlatformBackend( backendName ) )
    {
        reason = "OgreNext windows on windows of the platform backend \"" + backendName + "\" are not supported";
        return false;
    }
    if ( WaylandBackend == backendName )
    {
        reason = "OgreNext has no Wayland window: under a Wayland session use the platform backend XWinGL, which runs on XWayland";
        return false;
    }
    if ( EmscriptenBackend == backendName )
    {
        reason = "OgreNext has no web port: windows on the web use the Ogre backend";
        return false;
    }
    if ( GUCEF_PLATFORM_APPLE_MACOS == gucefPlatform && OffscreenBackend != backendName && CocoaBackend != backendName )
    {
        reason = "OgreNext windows on macOS are drawn on windows of the platform backends Cocoa and Offscreen, not on those of \"" + backendName + "\"";
        return false;
    }
    if ( GUCEF_PLATFORM_APPLE_MACOS != gucefPlatform && CocoaBackend == backendName )
    {
        reason = "the platform backend Cocoa is for macOS";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::IsPlatformBackendSupported( const CORE::CString& backendName ,
                                                            CORE::CString& reason            )
{GUCEF_TRACE;

    return IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM, backendName, reason );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::IsRenderSystemSupported( const CORE::CString& backendName ,
                                                         ERenderSystemKind renderSystem   ,
                                                         CORE::CString& reason            )
{GUCEF_TRACE;

    if ( RENDERSYSTEMKIND_UNKNOWN == renderSystem )
    {
        reason = "the render system is not one that OgreNext windows are made for";
        return false;
    }
    if ( RENDERSYSTEMKIND_NULL == renderSystem )
        return true;

    bool supported = false;
    if ( XWinGLBackend == backendName )
        supported = RENDERSYSTEMKIND_GL3PLUS == renderSystem || RENDERSYSTEMKIND_VULKAN == renderSystem;
    else
    if ( OffscreenBackend == backendName )
        supported = RENDERSYSTEMKIND_GL3PLUS == renderSystem || RENDERSYSTEMKIND_VULKAN == renderSystem || RENDERSYSTEMKIND_METAL == renderSystem;
    else
    if ( CocoaBackend == backendName )
        supported = RENDERSYSTEMKIND_METAL == renderSystem;
    else
    if ( Win32Backend == backendName )
        supported = RENDERSYSTEMKIND_GL3PLUS == renderSystem || RENDERSYSTEMKIND_VULKAN == renderSystem || RENDERSYSTEMKIND_D3D11 == renderSystem;
    else
    if ( AndroidGLESBackend == backendName )
        supported = RENDERSYSTEMKIND_VULKAN == renderSystem;     // OgreNext on Android is Vulkan only

    if ( !supported )
        reason = "the render system cannot draw on windows of the platform backend \"" + backendName + "\"";
    return supported;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::DoesPlatformPaceFrames( const CORE::CString& backendName )
{GUCEF_TRACE;

    return OffscreenBackend != backendName;
}

/*-------------------------------------------------------------------------*/

COgreNextPlatformWindowSupport::EResizeMethod
COgreNextPlatformWindowSupport::GetResizeMethod( const CORE::CString& backendName ,
                                                 ERenderSystemKind renderSystem   )
{GUCEF_TRACE;

    // OgreNext owns the GLX child window and the offscreen surface; it was given the HWND, the ANativeWindow, the
    // NSView and the X11 window of Vulkan, whose size the platform window has already set
    if ( Win32Backend == backendName || AndroidGLESBackend == backendName || CocoaBackend == backendName )
        return RESIZEMETHOD_FROM_NATIVE;
    if ( XWinGLBackend == backendName && RENDERSYSTEMKIND_VULKAN == renderSystem )
        return RESIZEMETHOD_FROM_NATIVE;
    return RESIZEMETHOD_REQUEST_RESOLUTION;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::CanResizeOffscreenWindow( ERenderSystemKind renderSystem )
{GUCEF_TRACE;

    return RENDERSYSTEMKIND_GL3PLUS == renderSystem || RENDERSYSTEMKIND_METAL == renderSystem;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::CanLoseSurface( const CORE::CString& backendName )
{GUCEF_TRACE;

    return AndroidGLESBackend == backendName;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextPlatformWindowSupport::GetPulseIntervalInMs( UInt32 frequency )
{GUCEF_TRACE;

    if ( 0 == frequency )
        return 0;
    return frequency < 1000 ? 1000 / frequency : 1;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::IsFrameDue( UInt32 frequency, Float64 nowInMs, Float64& nextFrameInMs )
{GUCEF_TRACE;

    if ( 0 == frequency )
        return true;

    // a time that is further away than a period is that of a lower frequency
    const Float64 interval = 1000.0 / (Float64) frequency;
    if ( nowInMs + FrameSlackInMs < nextFrameInMs && nextFrameInMs <= nowInMs + interval + FrameSlackInMs )
        return false;

    // a frame that is somewhat late does not delay those after it, frames that were missed are not made up for
    const Float64 difference = nowInMs - nextFrameInMs;
    const bool isInStep = difference < interval && difference > -interval;
    nextFrameInMs = ( isInStep ? nextFrameInMs : nowInMs ) + interval;
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::String
COgreNextPlatformWindowSupport::PointerPropertyToHandle( const CORE::CString& pointerProperty )
{GUCEF_TRACE;

    void* pointer = CORE::StringToPointer( pointerProperty );
    return Ogre::StringConverter::toString( (size_t) pointer );
}

/*-------------------------------------------------------------------------*/

void
COgreNextPlatformWindowSupport::AddVideoSettingParams( const GUI::CVideoSettings& videoSettings ,
                                                       const CORE::CString& title               ,
                                                       Ogre::NameValuePairList& miscParams      )
{GUCEF_TRACE;

    miscParams[ "title" ] = title.C_String();
    miscParams[ "vsync" ] = videoSettings.GetVSyncState() ? "true" : "false";
    if ( videoSettings.GetAntiAliasingFactor() > 1 )
        miscParams[ "FSAA" ] = Ogre::StringConverter::toString( videoSettings.GetAntiAliasingFactor() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::GetOffscreenInterfaceOption( ERenderSystemKind renderSystem ,
                                                             CORE::CString& optionName      ,
                                                             CORE::CString& optionValue     )
{GUCEF_TRACE;

    if ( RENDERSYSTEMKIND_GL3PLUS != renderSystem )
        return false;
    optionName = "Interface";
    optionValue = "Headless EGL / PBuffer";
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextPlatformWindowSupport::AddOffscreenWindowParams( ERenderSystemKind renderSystem ,
                                                          Ogre::NameValuePairList& miscParams )
{GUCEF_TRACE;

    // where OgreNext has no surface without a window (Windows) it makes a window of its own: that one is never shown
    miscParams[ "hidden" ] = "true";
    if ( RENDERSYSTEMKIND_VULKAN == renderSystem )
        miscParams[ "windowType" ] = "null";
    else
    if ( RENDERSYSTEMKIND_METAL == renderSystem )
    {
        miscParams[ "hidden" ] = "true";
        miscParams[ "gamma" ] = "false";
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::AddNativeWindowParams( const CORE::CString& backendName          ,
                                                       ERenderSystemKind renderSystem            ,
                                                       const GUI::CWindowContext& platformWindow ,
                                                       SOgreNextX11WindowHandles& x11Handles     ,
                                                       Ogre::NameValuePairList& miscParams       ,
                                                       CORE::CString& problem                    )
{GUCEF_TRACE;

    return AddNativeWindowParamsOnPlatform( GUCEF_PLATFORM, backendName, renderSystem, platformWindow, x11Handles, miscParams, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPlatformWindowSupport::AddNativeWindowParamsOnPlatform( UInt32 gucefPlatform                    ,
                                                                 const CORE::CString& backendName          ,
                                                                 ERenderSystemKind renderSystem            ,
                                                                 const GUI::CWindowContext& platformWindow ,
                                                                 SOgreNextX11WindowHandles& x11Handles     ,
                                                                 Ogre::NameValuePairList& miscParams       ,
                                                                 CORE::CString& problem                    )
{GUCEF_TRACE;

    if ( !IsPlatformBackendSupportedOnPlatform( gucefPlatform, backendName, problem ) )
        return false;
    if ( !IsRenderSystemSupported( backendName, renderSystem, problem ) )
        return false;

    // a window without a surface needs no handle
    if ( RENDERSYSTEMKIND_NULL == renderSystem )
        return true;

    if ( XWinGLBackend == backendName )
    {
        const UInt32 window = CORE::StringToUInt32( platformWindow.GetProperty( "WINDOW" ), 0 );
        if ( 0 == window )
        {
            problem = "the XWinGL window has no X11 window";
            return false;
        }
        if ( RENDERSYSTEMKIND_GL3PLUS == renderSystem )
        {
            miscParams[ "parentWindowHandle" ] = Ogre::StringConverter::toString( window );
            return true;
        }

        // Vulkan draws on the X11 window itself, on the display the platform window was made on
        void* display = CORE::StringToPointer( platformWindow.GetProperty( "DISPLAY" ) );
        if ( GUCEF_NULL == display )
        {
            problem = "the XWinGL window has no X11 display";
            return false;
        }
        x11Handles.display = display;
        x11Handles.window = window;
        miscParams[ "SDL2x11" ] = Ogre::StringConverter::toString( (size_t) &x11Handles );
        return true;
    }
    if ( Win32Backend == backendName || CocoaBackend == backendName )
    {
        const CORE::CString window = platformWindow.GetProperty( "WINDOW" );
        if ( GUCEF_NULL == CORE::StringToPointer( window ) )
        {
            problem = Win32Backend == backendName ? "the Win32 window has no HWND" : "the Cocoa window has no NSView or NSWindow";
            return false;
        }
        miscParams[ "externalWindowHandle" ] = PointerPropertyToHandle( window );
        if ( RENDERSYSTEMKIND_METAL == renderSystem )
            miscParams[ "gamma" ] = "false";
        return true;
    }
    if ( AndroidGLESBackend == backendName )
    {
        const CORE::CString window = platformWindow.GetProperty( "WINDOW" );
        if ( GUCEF_NULL == CORE::StringToPointer( window ) )
        {
            problem = "the Android window has no native window (the app has no window while it is in the background)";
            return false;
        }
        miscParams[ "ANativeWindow" ] = PointerPropertyToHandle( window );
        return true;
    }
    if ( OffscreenBackend == backendName )
    {
        AddOffscreenWindowParams( renderSystem, miscParams );
        return true;
    }

    problem = "OgreNext windows on windows of the platform backend \"" + backendName + "\" are not supported";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
