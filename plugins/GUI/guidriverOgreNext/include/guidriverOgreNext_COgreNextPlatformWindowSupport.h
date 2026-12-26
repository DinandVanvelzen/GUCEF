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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreCommon.h>
#include <ogrestd/map.h>   /* OgreCommon.h only declares the map type of Ogre::NameValuePairList */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

#ifndef GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H
#include "guidriverOgreNext_SOgreNextX11WindowHandles.h"
#define GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H
#endif /* GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an OgreNext window on a window of a platform window backend depends on per platform and per render system, as
 *  functions without state, so that the choices of every platform can be checked on any build platform.
 *
 *  The platform backend of a window is the window parameter "PlatformBackend" when it is given, else the backend of the
 *  build platform: XWinGL on Linux, Win32 on Windows, AndroidGLES on Android, Offscreen elsewhere. The backends Wayland
 *  and Emscripten are refused (OgreNext has no Wayland window and no web port; under a Wayland session the application
 *  uses XWayland through XWinGL). On macOS the backends are Offscreen and Cocoa: gucefGUI has no window backend for
 *  macOS, so an application that wants a window on the screen registers its own under the name Cocoa.
 *
 *  The parameters of Root::createRenderWindow() come from the properties of the platform window and the render system:
 *
 *      XWinGL + GL3Plus   parentWindowHandle = WINDOW (OgreNext makes a child window in the X11 window)
 *      XWinGL + Vulkan    SDL2x11 = the address of a record of the Display and the X11 window of the platform window
 *                         (SOgreNextX11WindowHandles, owned by the window context): Vulkan draws on that window itself
 *      Win32              externalWindowHandle = WINDOW (the HWND) for D3D11, GL3Plus and Vulkan
 *      AndroidGLES        ANativeWindow = WINDOW (the address of the ANativeWindow), Vulkan only
 *      Cocoa              externalWindowHandle = WINDOW (the address of the NSView or NSWindow), Metal only
 *      Offscreen          GL3Plus: no parameter, the render system is set to its headless EGL interface
 *                         (GetOffscreenInterfaceOption()); Vulkan: windowType = null; Metal: hidden = true, a layer
 *                         that is in no window
 *
 *  with gamma = false for Metal, whose windows encode sRGB themselves otherwise, which those of the other render systems do not
 *
 *  and from the video settings: title, vsync and FSAA (sample count above 1). The window is never full screen in
 *  OgreNext's sense: full screen is the platform window's.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextPlatformWindowSupport
{
    public:

    static const CORE::CString XWinGLBackend;           /**< "XWinGL" */
    static const CORE::CString WaylandBackend;          /**< "Wayland" */
    static const CORE::CString Win32Backend;            /**< "Win32" */
    static const CORE::CString AndroidGLESBackend;      /**< "AndroidGLES" */
    static const CORE::CString EmscriptenBackend;       /**< "Emscripten" */
    static const CORE::CString CocoaBackend;            /**< "Cocoa": a window of macOS */
    static const CORE::CString OffscreenBackend;        /**< "Offscreen": no platform window */
    static const CORE::CString PlatformBackendParameterName;   /**< "PlatformBackend" */

    /** The render systems of OgreNext that windows are made for */
    enum ERenderSystemKind
    {
        RENDERSYSTEMKIND_UNKNOWN = 0,   /**< no render system named, or one this support does not know */
        RENDERSYSTEMKIND_GL3PLUS,       /**< "OpenGL 3+ Rendering Subsystem", renderer "OpenGL" */
        RENDERSYSTEMKIND_VULKAN,        /**< "Vulkan Rendering Subsystem", renderer "Vulkan" */
        RENDERSYSTEMKIND_D3D11,         /**< "Direct3D11 Rendering Subsystem", renderer "Direct3D 11" */
        RENDERSYSTEMKIND_METAL,         /**< "Metal Rendering Subsystem", renderer "Metal" */
        RENDERSYSTEMKIND_NULL           /**< "NULL Rendering Subsystem", renderer "Null": no pixels */
    };

    /** How the window follows a new size of the platform window */
    enum EResizeMethod
    {
        RESIZEMETHOD_REQUEST_RESOLUTION = 0,    /**< Window::requestResolution() with the size of the platform window: OgreNext sizes what it owns (the GLX child window, an offscreen surface) */
        RESIZEMETHOD_FROM_NATIVE                /**< Window::windowMovedOrResized(): OgreNext reads the size of the native window it was given (HWND, ANativeWindow, NSView, the X11 window of Vulkan) */
    };

    /** The platform backend of the build platform */
    static CORE::CString GetDefaultPlatformBackend( void );

    /** The platform backend of a platform, by its GUCEF_PLATFORM_* number */
    static CORE::CString GetDefaultPlatformBackendForPlatform( UInt32 gucefPlatform );

    /**
     *  The platform backend the window parameters ask for, written as the backend names itself when it is one of the
     *  known ones in any letter case, as it is given otherwise; 'defaultBackend' when the parameters name none
     */
    static CORE::CString SelectPlatformBackend( const CORE::CValueList* params      ,
                                                const CORE::CString& defaultBackend );

    /** Whether the backend is one that gucefGUI has, supported by OgreNext or not, or Cocoa */
    static bool IsKnownPlatformBackend( const CORE::CString& backendName );

    /**
     *  The render system a name stands for: the name of the render system, the name of its renderer (as the support
     *  library lists them) or its short name (GL3Plus, D3D11), in any letter case
     */
    static ERenderSystemKind GetRenderSystemKind( const CORE::CString& name );

    /** Whether OgreNext windows can be made on windows of the backend on the build platform; the reason when not */
    static bool IsPlatformBackendSupported( const CORE::CString& backendName ,
                                            CORE::CString& reason            );

    /** The same for a platform by its GUCEF_PLATFORM_* number */
    static bool IsPlatformBackendSupportedOnPlatform( UInt32 gucefPlatform           ,
                                                      const CORE::CString& backendName ,
                                                      CORE::CString& reason            );

    /** Whether the render system can draw on windows of the backend; the reason when not */
    static bool IsRenderSystemSupported( const CORE::CString& backendName ,
                                         ERenderSystemKind renderSystem   ,
                                         CORE::CString& reason            );

    /** Whether the platform window paces the frames (true for every backend but Offscreen) */
    static bool DoesPlatformPaceFrames( const CORE::CString& backendName );

    static EResizeMethod GetResizeMethod( const CORE::CString& backendName ,
                                          ERenderSystemKind renderSystem   );

    /** Whether a window without a platform window can change its size after it was made (the headless EGL window of GL3Plus and the layer of Metal can, the Vulkan null window cannot) */
    static bool CanResizeOffscreenWindow( ERenderSystemKind renderSystem );

    /** Whether the backend can lose the native surface while the window stays (AndroidGLES): the window is told, it is kept */
    static bool CanLoseSurface( const CORE::CString& backendName );

    /** The period of the pulses of a window that paces itself, 0 for no pulses (frequency 0) */
    static UInt32 GetPulseIntervalInMs( UInt32 frequency );

    /**
     *  Whether a window that is asked to draw at 'nowInMs' has to: not more often than its frequency on average. The pulses
     *  that drive a window come at the common divider of all periods that are asked of the pulse generator, which is more
     *  often than the window itself asks for. Always for frequency 0.
     *
     *  @param nextFrameInMs    when the next frame is due, kept by the caller; 0 before the first frame
     */
    static bool IsFrameDue( UInt32 frequency, Float64 nowInMs, Float64& nextFrameInMs );

    /** The parameters of the video settings: title, vsync, FSAA */
    static void AddVideoSettingParams( const GUI::CVideoSettings& videoSettings ,
                                       const CORE::CString& title               ,
                                       Ogre::NameValuePairList& miscParams      );

    /**
     *  The parameters of the native handles, from the properties of the platform window. 'x11Handles' is filled for
     *  XWinGL with Vulkan and has to live until the window is made. False with the reason in 'problem' when the backend
     *  or the combination is not supported or a handle is missing
     */
    static bool AddNativeWindowParams( const CORE::CString& backendName          ,
                                       ERenderSystemKind renderSystem            ,
                                       const GUI::CWindowContext& platformWindow ,
                                       SOgreNextX11WindowHandles& x11Handles     ,
                                       Ogre::NameValuePairList& miscParams       ,
                                       CORE::CString& problem                    );

    /** As AddNativeWindowParams(), for the platform gucefPlatform (GUCEF_PLATFORM_...) instead of the one this is built for */
    static bool AddNativeWindowParamsOnPlatform( UInt32 gucefPlatform                    ,
                                                 const CORE::CString& backendName          ,
                                                 ERenderSystemKind renderSystem            ,
                                                 const GUI::CWindowContext& platformWindow ,
                                                 SOgreNextX11WindowHandles& x11Handles     ,
                                                 Ogre::NameValuePairList& miscParams       ,
                                                 CORE::CString& problem                    );

    /** The parameters of a window without a platform window: hidden, the Vulkan null window type, and gamma = false for Metal */
    static void AddOffscreenWindowParams( ERenderSystemKind renderSystem ,
                                          Ogre::NameValuePairList& miscParams );

    /**
     *  The option of the render system that has to be set before its first window when the windows are Offscreen, as
     *  name and value; false when the render system needs none (Vulkan chooses per window, NULL has no surface)
     */
    static bool GetOffscreenInterfaceOption( ERenderSystemKind renderSystem ,
                                             CORE::CString& optionName      ,
                                             CORE::CString& optionValue     );

    /** OgreNext takes window handles as decimal numbers in a string; a pointer property is converted, NULL gives "0" */
    static Ogre::String PointerPropertyToHandle( const CORE::CString& pointerProperty );

    private:

    COgreNextPlatformWindowSupport( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */
