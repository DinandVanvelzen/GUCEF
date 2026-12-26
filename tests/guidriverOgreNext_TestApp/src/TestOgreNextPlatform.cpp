/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#include <string.h>

#include <OgreCommon.h>
#include <OgreStringConverter.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H
#include "guidriverOgreNext_COgreNextSurfaceState.h"
#define GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H ? */

#include "TestOgreNextPlatform.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUIDRIVEROGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef COgreNextPlatformWindowSupport  TSupport;

/** A platform window that is only its properties: what a window of a platform driver offers, on any build platform */
class CTestPlatformWindow : public GUI::CWindowContext
{
    public:

    CTestPlatformWindow( void ) : GUI::CWindowContext(), m_properties(), m_guiContext() {}

    void Set( const char* name, const CORE::CString& value ) { m_properties[ name ] = value; }

    virtual GUI::UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 640; }
    virtual GUI::UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 480; }
    virtual GUI::UInt32 GetID( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual GUI::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestPlatformWindow"; }
    virtual void SetGuiContext( GUI::TGuiContextPtr& context ) GUCEF_VIRTUAL_OVERRIDE { m_guiContext = context; }
    virtual GUI::TGuiContextPtr GetGuiContext( void ) GUCEF_VIRTUAL_OVERRIDE { return m_guiContext; }

    virtual GUI::CString GetProperty( const GUI::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString::StringMap::const_iterator i = m_properties.find( propertyName );
        return i != m_properties.end() ? (*i).second : GUI::CString::Empty;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CTestPlatformWindow";
        return classTypeName;
    }

    private:

    CORE::CString::StringMap m_properties;
    GUI::TGuiContextPtr m_guiContext;
};

/*-------------------------------------------------------------------------*/

bool
HasParam( const Ogre::NameValuePairList& params, const char* name, const Ogre::String& value )
{
    Ogre::NameValuePairList::const_iterator i = params.find( name );
    return i != params.end() && (*i).second == value;
}

/*-------------------------------------------------------------------------*/

bool
HasParam( const Ogre::NameValuePairList& params, const char* name )
{
    return params.end() != params.find( name );
}

/*-------------------------------------------------------------------------*/

GUI::CVideoSettings
MakeSettings( bool vsync, UInt32 antiAliasing )
{
    GUI::CVideoSettings settings;
    settings.SetResolution( 640, 480, 32 );
    settings.SetVSyncState( vsync );
    settings.SetAntiAliasingFactor( antiAliasing );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** Window parameters with only PlatformBackend; CValueList::Set() adds a value to a key that has one, so every case has its own list */
CORE::CValueList
MakeBackendParams( const char* backend )
{
    CORE::CValueList params;
    params.Set( TSupport::PlatformBackendParameterName, backend );
    return params;
}

/*-------------------------------------------------------------------------*/

/** A pointer as the properties of the window drivers give it (CORE::PointerToString), and as OgreNext takes it (decimal) */
Ogre::String
AsOgreHandle( const void* pointer )
{
    return Ogre::StringConverter::toString( (size_t) pointer );
}

/*-------------------------------------------------------------------------*/

/** The platform the backend is for: every platform is tested on every host; Offscreen and the backends no platform has are those of the host */
UInt32
PlatformOfBackend( const char* backend )
{
    const CORE::CString name( backend );
    if ( name == "XWinGL" ) return GUCEF_PLATFORM_LINUX;
    if ( name == "Win32" ) return GUCEF_PLATFORM_MSWIN;
    if ( name == "AndroidGLES" ) return GUCEF_PLATFORM_ANDROID;
    if ( name == "Cocoa" ) return GUCEF_PLATFORM_APPLE_MACOS;
    return GUCEF_PLATFORM;
}

/*-------------------------------------------------------------------------*/

bool
GetParams( const char* backend, TSupport::ERenderSystemKind renderSystem, const CTestPlatformWindow& window, SOgreNextX11WindowHandles& x11Handles, Ogre::NameValuePairList& params )
{
    CORE::CString problem;
    return TSupport::AddNativeWindowParamsOnPlatform( PlatformOfBackend( backend ), backend, renderSystem, window, x11Handles, params, problem );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextPlatformTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextPlatform" );

    GUCEF_TESTFW_TESTCASE( "Platform backend: the build platform chooses it, the window parameter PlatformBackend overrides it in any letter case" )
        try
        {
            ASSERT_TRUE( "XWinGL" == TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM_LINUX ) );
            ASSERT_TRUE( "Win32" == TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM_MSWIN ) );
            ASSERT_TRUE( "AndroidGLES" == TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM_ANDROID ) );
            ASSERT_TRUE( "Offscreen" == TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM_APPLE_MACOS ) );
            ASSERT_TRUE( "Offscreen" == TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM_WASM_EMSCRIPTEN ) );
            ASSERT_TRUE( TSupport::GetDefaultPlatformBackendForPlatform( GUCEF_PLATFORM ) == TSupport::GetDefaultPlatformBackend() );

            // no parameter, no value: the default
            ASSERT_TRUE( "Win32" == TSupport::SelectPlatformBackend( GUCEF_NULL, "Win32" ) );
            CORE::CValueList params;
            ASSERT_TRUE( "XWinGL" == TSupport::SelectPlatformBackend( &params, "XWinGL" ) );
            CORE::CValueList blank = MakeBackendParams( "  " );
            ASSERT_TRUE( "XWinGL" == TSupport::SelectPlatformBackend( &blank, "XWinGL" ) );

            // the known names as the backends write them
            CORE::CValueList wayland = MakeBackendParams( "wayland" );
            ASSERT_TRUE( "Wayland" == TSupport::SelectPlatformBackend( &wayland, "XWinGL" ) );
            CORE::CValueList offscreen = MakeBackendParams( "OFFSCREEN" );
            ASSERT_TRUE( "Offscreen" == TSupport::SelectPlatformBackend( &offscreen, "XWinGL" ) );
            CORE::CValueList android = MakeBackendParams( "androidgles" );
            ASSERT_TRUE( "AndroidGLES" == TSupport::SelectPlatformBackend( &android, "XWinGL" ) );

            CORE::CValueList cocoa = MakeBackendParams( "cocoa" );
            ASSERT_TRUE( "Cocoa" == TSupport::SelectPlatformBackend( &cocoa, "XWinGL" ) );
            ASSERT_TRUE( TSupport::IsKnownPlatformBackend( "Cocoa" ) );

            // an unknown name stays as it is given and is not known
            CORE::CValueList unknown = MakeBackendParams( "NoSuchBackend" );
            ASSERT_TRUE( "NoSuchBackend" == TSupport::SelectPlatformBackend( &unknown, "XWinGL" ) );
            ASSERT_FALSE( TSupport::IsKnownPlatformBackend( "NoSuchBackend" ) );
            ASSERT_FALSE( TSupport::IsKnownPlatformBackend( "wayland" ) );
            ASSERT_TRUE( TSupport::IsKnownPlatformBackend( "Wayland" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refusals: Wayland, Emscripten, unknown backends and the backends of other platforms on macOS are refused with a reason" )
        try
        {
            CORE::CString reason;
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "Wayland", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "Emscripten", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "Cocoa", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "NoSuchBackend", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_APPLE_MACOS, "XWinGL", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_FALSE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_APPLE_MACOS, "Win32", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );

            // the backends OgreNext can draw on, on the platforms that have them
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "XWinGL", reason ) );
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_LINUX, "Offscreen", reason ) );
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_MSWIN, "Win32", reason ) );
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_ANDROID, "AndroidGLES", reason ) );
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_APPLE_MACOS, "Offscreen", reason ) );
            ASSERT_TRUE( TSupport::IsPlatformBackendSupportedOnPlatform( GUCEF_PLATFORM_APPLE_MACOS, "Cocoa", reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render systems: names of the render system and of its renderer give the kind, and a platform backend takes the render systems OgreNext has windows for on it" )
        try
        {
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_GL3PLUS == TSupport::GetRenderSystemKind( "OpenGL 3+ Rendering Subsystem" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_GL3PLUS == TSupport::GetRenderSystemKind( "opengl" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_GL3PLUS == TSupport::GetRenderSystemKind( " GL3Plus " ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_VULKAN == TSupport::GetRenderSystemKind( "Vulkan Rendering Subsystem" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_VULKAN == TSupport::GetRenderSystemKind( "Vulkan" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_D3D11 == TSupport::GetRenderSystemKind( "Direct3D11 Rendering Subsystem" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_D3D11 == TSupport::GetRenderSystemKind( "Direct3D 11" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_METAL == TSupport::GetRenderSystemKind( "Metal" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_NULL == TSupport::GetRenderSystemKind( "NULL Rendering Subsystem" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_NULL == TSupport::GetRenderSystemKind( "Null" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_UNKNOWN == TSupport::GetRenderSystemKind( "" ) );
            ASSERT_TRUE( TSupport::RENDERSYSTEMKIND_UNKNOWN == TSupport::GetRenderSystemKind( "OpenGL ES 2.x Rendering Subsystem" ) );

            CORE::CString reason;
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "XWinGL", TSupport::RENDERSYSTEMKIND_GL3PLUS, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "XWinGL", TSupport::RENDERSYSTEMKIND_VULKAN, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Win32", TSupport::RENDERSYSTEMKIND_D3D11, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Win32", TSupport::RENDERSYSTEMKIND_GL3PLUS, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Win32", TSupport::RENDERSYSTEMKIND_VULKAN, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "AndroidGLES", TSupport::RENDERSYSTEMKIND_VULKAN, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Offscreen", TSupport::RENDERSYSTEMKIND_GL3PLUS, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Offscreen", TSupport::RENDERSYSTEMKIND_VULKAN, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Offscreen", TSupport::RENDERSYSTEMKIND_NULL, reason ) );

            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Offscreen", TSupport::RENDERSYSTEMKIND_METAL, reason ) );
            ASSERT_TRUE( TSupport::IsRenderSystemSupported( "Cocoa", TSupport::RENDERSYSTEMKIND_METAL, reason ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_FROM_NATIVE == TSupport::GetResizeMethod( "Cocoa", TSupport::RENDERSYSTEMKIND_METAL ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_REQUEST_RESOLUTION == TSupport::GetResizeMethod( "Offscreen", TSupport::RENDERSYSTEMKIND_METAL ) );
            ASSERT_TRUE( TSupport::CanResizeOffscreenWindow( TSupport::RENDERSYSTEMKIND_METAL ) );

            // OgreNext on Android is Vulkan only, Direct3D 11 is Windows only, Metal is macOS only and the only one on its windows
            const char* refusedBackends[] = { "AndroidGLES", "XWinGL", "Offscreen", "XWinGL", "Cocoa", "Cocoa", "Win32" };
            const TSupport::ERenderSystemKind refusedSystems[] = { TSupport::RENDERSYSTEMKIND_GL3PLUS, TSupport::RENDERSYSTEMKIND_D3D11,
                                                                   TSupport::RENDERSYSTEMKIND_D3D11, TSupport::RENDERSYSTEMKIND_METAL,
                                                                   TSupport::RENDERSYSTEMKIND_GL3PLUS, TSupport::RENDERSYSTEMKIND_VULKAN, TSupport::RENDERSYSTEMKIND_METAL };
            for ( UInt32 i=0; i<sizeof( refusedBackends ) / sizeof( refusedBackends[ 0 ] ); ++i )
            {
                reason.Clear();
                ASSERT_FALSE( TSupport::IsRenderSystemSupported( refusedBackends[ i ], refusedSystems[ i ], reason ) );
                ASSERT_FALSE( reason.IsNULLOrEmpty() );
            }
            reason.Clear();
            ASSERT_FALSE( TSupport::IsRenderSystemSupported( "XWinGL", TSupport::RENDERSYSTEMKIND_UNKNOWN, reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parameters: the video settings give title, vsync and FSAA" )
        try
        {
            Ogre::NameValuePairList params;
            TSupport::AddVideoSettingParams( MakeSettings( true, 4 ), "Game", params );
            ASSERT_TRUE( HasParam( params, "title", "Game" ) );
            ASSERT_TRUE( HasParam( params, "vsync", "true" ) );
            ASSERT_TRUE( HasParam( params, "FSAA", "4" ) );
            ASSERT_TRUE( 3 == params.size() );

            Ogre::NameValuePairList plain;
            TSupport::AddVideoSettingParams( MakeSettings( false, 1 ), "Game", plain );
            ASSERT_TRUE( HasParam( plain, "vsync", "false" ) );
            ASSERT_FALSE( HasParam( plain, "FSAA" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parameters: the native handles of every platform window and render system, from the properties of the platform window" )
        try
        {
            int dummy[ 4 ] = { 0, 0, 0, 0 };
            SOgreNextX11WindowHandles x11Handles = { GUCEF_NULL, 0 };

            // X11 with GL3Plus: OgreNext makes a GLX child window in the X11 window
            CTestPlatformWindow x11;
            x11.Set( "WINDOW", "4194310" );
            x11.Set( "DISPLAY", CORE::PointerToString( &dummy[ 0 ] ) );
            Ogre::NameValuePairList glParams;
            ASSERT_TRUE( GetParams( "XWinGL", TSupport::RENDERSYSTEMKIND_GL3PLUS, x11, x11Handles, glParams ) );
            ASSERT_TRUE( HasParam( glParams, "parentWindowHandle", "4194310" ) );
            ASSERT_FALSE( HasParam( glParams, "externalWindowHandle" ) );
            ASSERT_FALSE( HasParam( glParams, "SDL2x11" ) );
            ASSERT_TRUE( 1 == glParams.size() );
            ASSERT_TRUE( GUCEF_NULL == x11Handles.display );

            // X11 with Vulkan: the address of the record of the display and the window, which the caller keeps
            Ogre::NameValuePairList vkParams;
            ASSERT_TRUE( GetParams( "XWinGL", TSupport::RENDERSYSTEMKIND_VULKAN, x11, x11Handles, vkParams ) );
            ASSERT_TRUE( HasParam( vkParams, "SDL2x11", AsOgreHandle( &x11Handles ) ) );
            ASSERT_TRUE( 1 == vkParams.size() );
            ASSERT_TRUE( &dummy[ 0 ] == x11Handles.display );
            ASSERT_TRUE( 4194310 == x11Handles.window );

            // Win32: the HWND, for all three render systems
            CTestPlatformWindow win32;
            win32.Set( "WINDOW", CORE::PointerToString( &dummy[ 2 ] ) );
            const TSupport::ERenderSystemKind win32Systems[] = { TSupport::RENDERSYSTEMKIND_D3D11, TSupport::RENDERSYSTEMKIND_GL3PLUS, TSupport::RENDERSYSTEMKIND_VULKAN };
            for ( UInt32 i=0; i<sizeof( win32Systems ) / sizeof( win32Systems[ 0 ] ); ++i )
            {
                Ogre::NameValuePairList win32Params;
                ASSERT_TRUE( GetParams( "Win32", win32Systems[ i ], win32, x11Handles, win32Params ) );
                ASSERT_TRUE( HasParam( win32Params, "externalWindowHandle", AsOgreHandle( &dummy[ 2 ] ) ) );
                ASSERT_TRUE( 1 == win32Params.size() );
            }

            // Android: the address of the ANativeWindow, and none of the 1.x parameters
            CTestPlatformWindow android;
            android.Set( "WINDOW", CORE::PointerToString( &dummy[ 3 ] ) );
            android.Set( "ANDROID_CONFIG", CORE::PointerToString( &dummy[ 0 ] ) );
            Ogre::NameValuePairList androidParams;
            ASSERT_TRUE( GetParams( "AndroidGLES", TSupport::RENDERSYSTEMKIND_VULKAN, android, x11Handles, androidParams ) );
            ASSERT_TRUE( HasParam( androidParams, "ANativeWindow", AsOgreHandle( &dummy[ 3 ] ) ) );
            ASSERT_FALSE( HasParam( androidParams, "androidConfig" ) );
            ASSERT_FALSE( HasParam( androidParams, "preserveContext" ) );
            ASSERT_TRUE( 1 == androidParams.size() );

            // macOS: the NSView or NSWindow, for Metal, with the gamma of the surface off, and for nothing else
            CTestPlatformWindow cocoa;
            cocoa.Set( "WINDOW", CORE::PointerToString( &dummy[ 1 ] ) );
            Ogre::NameValuePairList cocoaParams;
            ASSERT_TRUE( GetParams( "Cocoa", TSupport::RENDERSYSTEMKIND_METAL, cocoa, x11Handles, cocoaParams ) );
            ASSERT_TRUE( HasParam( cocoaParams, "externalWindowHandle", AsOgreHandle( &dummy[ 1 ] ) ) );
            ASSERT_TRUE( HasParam( cocoaParams, "gamma", "false" ) );
            ASSERT_TRUE( 2 == cocoaParams.size() );
            Ogre::NameValuePairList cocoaGl;
            ASSERT_FALSE( GetParams( "Cocoa", TSupport::RENDERSYSTEMKIND_GL3PLUS, cocoa, x11Handles, cocoaGl ) );
            ASSERT_TRUE( cocoaGl.empty() );

            // offscreen: nothing native for GL3Plus (the interface of the render system is an option), a null window for Vulkan;
            // a window OgreNext makes itself is never shown
            CTestPlatformWindow none;
            Ogre::NameValuePairList offscreenGl;
            ASSERT_TRUE( GetParams( "Offscreen", TSupport::RENDERSYSTEMKIND_GL3PLUS, none, x11Handles, offscreenGl ) );
            ASSERT_TRUE( HasParam( offscreenGl, "hidden", "true" ) );
            ASSERT_TRUE( 1 == offscreenGl.size() );
            Ogre::NameValuePairList offscreenVk;
            ASSERT_TRUE( GetParams( "Offscreen", TSupport::RENDERSYSTEMKIND_VULKAN, none, x11Handles, offscreenVk ) );
            ASSERT_TRUE( HasParam( offscreenVk, "windowType", "null" ) );
            ASSERT_TRUE( HasParam( offscreenVk, "hidden", "true" ) );
            ASSERT_TRUE( 2 == offscreenVk.size() );
            Ogre::NameValuePairList offscreenMetal;
            ASSERT_TRUE( GetParams( "Offscreen", TSupport::RENDERSYSTEMKIND_METAL, none, x11Handles, offscreenMetal ) );
            ASSERT_TRUE( HasParam( offscreenMetal, "hidden", "true" ) );
            ASSERT_TRUE( HasParam( offscreenMetal, "gamma", "false" ) );
            ASSERT_TRUE( 2 == offscreenMetal.size() );

            // the NULL render system has no surface: no handle is needed or given
            Ogre::NameValuePairList nullParams;
            ASSERT_TRUE( GetParams( "XWinGL", TSupport::RENDERSYSTEMKIND_NULL, none, x11Handles, nullParams ) );
            ASSERT_TRUE( nullParams.empty() );

            CORE::CString name;
            CORE::CString value;
            ASSERT_TRUE( TSupport::GetOffscreenInterfaceOption( TSupport::RENDERSYSTEMKIND_GL3PLUS, name, value ) );
            ASSERT_TRUE( "Interface" == name );
            ASSERT_TRUE( "Headless EGL / PBuffer" == value );
            ASSERT_FALSE( TSupport::GetOffscreenInterfaceOption( TSupport::RENDERSYSTEMKIND_VULKAN, name, value ) );
            ASSERT_FALSE( TSupport::GetOffscreenInterfaceOption( TSupport::RENDERSYSTEMKIND_NULL, name, value ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parameters: a platform window without its native handle, a refused backend or a render system the backend cannot use gives no parameters and a reason" )
        try
        {
            SOgreNextX11WindowHandles x11Handles = { GUCEF_NULL, 0 };
            CTestPlatformWindow empty;
            const char* backends[] = { "XWinGL", "Win32", "AndroidGLES", "Wayland", "Emscripten", "Cocoa" };
            for ( UInt32 i=0; i<sizeof( backends ) / sizeof( backends[ 0 ] ); ++i )
            {
                CORE::CString problem;
                Ogre::NameValuePairList params;
                ASSERT_FALSE( TSupport::AddNativeWindowParamsOnPlatform( PlatformOfBackend( backends[ i ] ), backends[ i ], TSupport::RENDERSYSTEMKIND_VULKAN, empty, x11Handles, params, problem ) );
                ASSERT_FALSE( problem.IsNULLOrEmpty() );
                ASSERT_TRUE( params.empty() );
            }

            // X11 with Vulkan needs the display as well as the window
            int dummy = 0;
            CTestPlatformWindow noDisplay;
            noDisplay.Set( "WINDOW", "77" );
            CORE::CString problem;
            Ogre::NameValuePairList params;
            ASSERT_FALSE( TSupport::AddNativeWindowParamsOnPlatform( GUCEF_PLATFORM_LINUX, "XWinGL", TSupport::RENDERSYSTEMKIND_VULKAN, noDisplay, x11Handles, params, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( GUCEF_NULL == x11Handles.display );

            // an Android app in the background has no native window (WINDOW is empty)
            CTestPlatformWindow paused;
            paused.Set( "ANDROID_CONFIG", CORE::PointerToString( &dummy ) );
            problem.Clear();
            ASSERT_FALSE( TSupport::AddNativeWindowParamsOnPlatform( GUCEF_PLATFORM_ANDROID, "AndroidGLES", TSupport::RENDERSYSTEMKIND_VULKAN, paused, x11Handles, params, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( "0" == TSupport::PointerPropertyToHandle( "" ) );

            // Direct3D 11 draws on no window of Linux, OpenGL on none of Android
            CTestPlatformWindow x11;
            x11.Set( "WINDOW", "77" );
            x11.Set( "DISPLAY", CORE::PointerToString( &dummy ) );
            problem.Clear();
            ASSERT_FALSE( TSupport::AddNativeWindowParamsOnPlatform( GUCEF_PLATFORM_LINUX, "XWinGL", TSupport::RENDERSYSTEMKIND_D3D11, x11, x11Handles, params, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            CTestPlatformWindow android;
            android.Set( "WINDOW", CORE::PointerToString( &dummy ) );
            problem.Clear();
            ASSERT_FALSE( TSupport::AddNativeWindowParamsOnPlatform( GUCEF_PLATFORM_ANDROID, "AndroidGLES", TSupport::RENDERSYSTEMKIND_GL3PLUS, android, x11Handles, params, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( params.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Resize and pacing: OgreNext sizes what it owns and reads what it was given; the platform window paces, offscreen windows pace themselves" )
        try
        {
            ASSERT_TRUE( TSupport::RESIZEMETHOD_REQUEST_RESOLUTION == TSupport::GetResizeMethod( "XWinGL", TSupport::RENDERSYSTEMKIND_GL3PLUS ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_FROM_NATIVE == TSupport::GetResizeMethod( "XWinGL", TSupport::RENDERSYSTEMKIND_VULKAN ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_REQUEST_RESOLUTION == TSupport::GetResizeMethod( "Offscreen", TSupport::RENDERSYSTEMKIND_GL3PLUS ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_REQUEST_RESOLUTION == TSupport::GetResizeMethod( "Offscreen", TSupport::RENDERSYSTEMKIND_VULKAN ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_FROM_NATIVE == TSupport::GetResizeMethod( "Win32", TSupport::RENDERSYSTEMKIND_D3D11 ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_FROM_NATIVE == TSupport::GetResizeMethod( "Win32", TSupport::RENDERSYSTEMKIND_GL3PLUS ) );
            ASSERT_TRUE( TSupport::RESIZEMETHOD_FROM_NATIVE == TSupport::GetResizeMethod( "AndroidGLES", TSupport::RENDERSYSTEMKIND_VULKAN ) );

            ASSERT_TRUE( TSupport::DoesPlatformPaceFrames( "XWinGL" ) );
            ASSERT_TRUE( TSupport::DoesPlatformPaceFrames( "Win32" ) );
            ASSERT_FALSE( TSupport::DoesPlatformPaceFrames( "Offscreen" ) );

            ASSERT_TRUE( 0 == TSupport::GetPulseIntervalInMs( 0 ) );
            ASSERT_TRUE( 16 == TSupport::GetPulseIntervalInMs( 60 ) );
            ASSERT_TRUE( 1 == TSupport::GetPulseIntervalInMs( 1000 ) );
            ASSERT_TRUE( 1 == TSupport::GetPulseIntervalInMs( 5000 ) );

            // ten seconds of pulses every 2 ms
            const UInt32 frequencies[ 4 ] = { 30, 60, 144, 500 };
            for ( UInt32 f=0; f<4; ++f )
            {
                Float64 nextFrame = 0.0;
                UInt32 frames = 0;
                for ( UInt32 p=0; p<5000; ++p )
                    if ( TSupport::IsFrameDue( frequencies[ f ], 1000000.0 + 2.0 * p, nextFrame ) )
                        ++frames;
                ASSERT_TRUE( frames >= 10 * frequencies[ f ] - 2 && frames <= 10 * frequencies[ f ] + 2 );
            }
            // a pause is not made up for, a higher frequency counts at once, and 0 has no limit
            Float64 nextFrame = 0.0;
            ASSERT_TRUE( TSupport::IsFrameDue( 60, 1000.0, nextFrame ) );
            ASSERT_FALSE( TSupport::IsFrameDue( 60, 1010.0, nextFrame ) );
            ASSERT_TRUE( TSupport::IsFrameDue( 60, 5000.0, nextFrame ) );
            ASSERT_FALSE( TSupport::IsFrameDue( 60, 5002.0, nextFrame ) );
            ASSERT_TRUE( TSupport::IsFrameDue( 200, 5006.0, nextFrame ) );
            ASSERT_TRUE( TSupport::IsFrameDue( 0, 5006.0, nextFrame ) && TSupport::IsFrameDue( 0, 5006.0, nextFrame ) );

            ASSERT_TRUE( TSupport::CanResizeOffscreenWindow( TSupport::RENDERSYSTEMKIND_GL3PLUS ) );
            ASSERT_FALSE( TSupport::CanResizeOffscreenWindow( TSupport::RENDERSYSTEMKIND_VULKAN ) );

            ASSERT_TRUE( TSupport::CanLoseSurface( "AndroidGLES" ) );
            ASSERT_FALSE( TSupport::CanLoseSurface( "XWinGL" ) );
            ASSERT_FALSE( TSupport::CanLoseSurface( "Win32" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Surface: lost and back again keeps the window; nothing is drawn in between, and stray events change nothing" )
        try
        {
            COgreNextSurfaceState state;
            ASSERT_TRUE( COgreNextSurfaceState::SURFACESTATE_NO_WINDOW == state.GetState() );
            ASSERT_FALSE( state.CanDraw() );

            // a loss without a window is not OgreNext's business
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceLost() );
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceRestored( true ) );

            state.OnWindowCreated();
            ASSERT_TRUE( state.CanDraw() );
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceRestored( true ) );    // nothing was lost

            // pause: OgreNext lets go of the surface once
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_RELEASE_SURFACE == state.OnSurfaceLost() );
            ASSERT_FALSE( state.CanDraw() );
            ASSERT_TRUE( COgreNextSurfaceState::SURFACESTATE_LOST == state.GetState() );
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceLost() );
            ASSERT_TRUE( 1 == state.GetLossCount() );

            // a restore that names no native window waits for one that does
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceRestored( false ) );
            ASSERT_FALSE( state.CanDraw() );

            // resume: OgreNext gets the new native window
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_ADOPT_SURFACE == state.OnSurfaceRestored( true ) );
            ASSERT_TRUE( state.CanDraw() );
            ASSERT_TRUE( 1 == state.GetRestoreCount() );

            // again, then the window goes while the surface is away
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_RELEASE_SURFACE == state.OnSurfaceLost() );
            ASSERT_TRUE( 2 == state.GetLossCount() );
            state.OnWindowDestroyed();
            ASSERT_TRUE( COgreNextSurfaceState::SURFACESTATE_NO_WINDOW == state.GetState() );
            ASSERT_TRUE( COgreNextSurfaceState::SURFACEACTION_NONE == state.OnSurfaceRestored( true ) );
            ASSERT_TRUE( 0 == strcmp( "NoWindow", COgreNextSurfaceState::ToString( state.GetState() ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
