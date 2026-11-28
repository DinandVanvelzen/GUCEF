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

#ifndef LAUNCHER_CLAUNCHERGUISETUP_H
#define LAUNCHER_CLAUNCHERGUISETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIINPUTADAPTER_H
#include "gucefGUI_CGUIInputAdapter.h"
#define GUCEF_GUI_CGUIINPUTADAPTER_H
#endif /* GUCEF_GUI_CGUIINPUTADAPTER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace INPUT { class CInputContext; } }

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the launcher is shown: a GUI context of gucefGUI at the real size of its window (no fixed aspect), in a window of the
 *  platform with RmlUi on OpenGL and the input of the window, or without a screen for captures and tests: the Null driver
 *  (gucefGUI's software reference renderer draws the captures) or RmlUi in an offscreen EGL window. The drivers are plugins
 *  the application loads with its bootstrap config; this class only checks that they are registered.
 */
class  CLauncherGuiSetup
{
    public:

    /** The frames a second a window of the launcher draws at most */
    static const GUCEF::UInt32 FramesPerSecond;

    CLauncherGuiSetup( void );
    ~CLauncherGuiSetup();

    /** The window and input drivers of the platform ("XWinGL" and "XWINMSG" on Linux, "Win32GL" and "MSWINMSG" on Windows) */
    static void GetPlatformDrivers( GUCEF::CORE::CString& windowDriver, GUCEF::CORE::CString& inputDriver );

    /** Whether the drivers for a GUI driver ("Null", "RmlUi") with or without a window are registered; 'missing' names the others */
    static bool CheckDrivers( const GUCEF::CORE::CString& guiDriver, bool windowed, GUCEF::CORE::CString& missing );

    /** A window of the platform of the given size with RmlUi and its input */
    bool CreateWindowed( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error );

    /** The same, its frame at x, y of the screen when the window driver can place it and the point is on the screen */
    bool CreateWindowed( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::CORE::CString& error );

    /** The size of the window and where its frame is on the screen; false without a window. 'hasPosition' false when the driver cannot tell */
    bool GetWindowGeometry( GUCEF::UInt32& width, GUCEF::UInt32& height, GUCEF::Int32& x, GUCEF::Int32& y, bool& hasPosition ) const;

    /** No window: "Null" (software renderer) or "RmlUi" (in an offscreen EGL window); the logical resolution is the given size */
    bool CreateHeadless( const GUCEF::CORE::CString& guiDriver, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error );

    GUCEF::GUI::CGUIContext* GetContext( void ) const;
    GUCEF::GUI::TWindowContextPtr GetWindow( void ) const { return m_window; }
    const GUCEF::CORE::CString& GetGuiDriver( void ) const { return m_guiDriver; }

    /**
     *  A second GUI over the first, for the settings window and the dialogs: a layer above it in the same window with
     *  its input (or, without a window, a context of the same driver at the same size). Made once; GUCEF_NULL with the reason
     */
    GUCEF::GUI::CGUIContext* CreateOverlay( GUCEF::CORE::CString& error );

    GUCEF::GUI::CGUIContext* GetOverlay( void ) const;

    /** The shared pointers of the GUI and of the overlay (for whom keeps them weakly, as the user action log) */
    const GUCEF::GUI::TGuiContextPtr& GetContextPtr( void ) const { return m_context; }
    const GUCEF::GUI::TGuiContextPtr& GetOverlayPtr( void ) const { return m_overlay; }

    /** The video settings a window is made with (full screen, vsync; the size is given to CreateWindowed()) */
    void SetVideoSettings( const GUCEF::GUI::CVideoSettings& settings );

    /** The video settings of the window: those it was made with and those applied since */
    const GUCEF::GUI::CVideoSettings& GetVideoSettings( void ) const;

    /** Applies size, full screen and vsync to the window through its window driver; false without a window or when the driver refuses */
    bool ApplyVideoSettings( const GUCEF::GUI::CVideoSettings& settings );

    bool SetFullscreen( bool fullscreen );
    bool IsFullscreen( void ) const;

    /**
     *  The frames a second the window draws at most (FramesPerSecond by default, 5 to 240); a window that is open draws at the new
     *  rate from the next pulse: the window drivers ask the pulse generator for their frame interval with the window as requestor
     */
    void SetFramesPerSecond( GUCEF::UInt32 framesPerSecond );
    GUCEF::UInt32 GetFramesPerSecond( void ) const { return m_framesPerSecond; }

    /** The id of the gucefINPUT context of the window, -1 without a window */
    GUCEF::Int32 GetInputContextId( void ) const;

    /** The window driver ("XWinGL", "EGL"), empty without a window */
    const GUCEF::CORE::CString& GetWindowDriver( void ) const { return m_windowDriver; }

    /** Draws a frame of the context and writes it as PNG; false with the problem */
    bool CaptureToPng( const GUCEF::CORE::CString& path, GUCEF::CORE::CString& problem );

    /** Lets go of the GUI, the input and the window */
    void Destroy( void );

    private:

    CLauncherGuiSetup( const CLauncherGuiSetup& src );              /**< not implemented */
    CLauncherGuiSetup& operator=( const CLauncherGuiSetup& src );   /**< not implemented */

    bool CreateContext( const GUCEF::CORE::CString& guiDriver, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::CORE::CString& error );
    bool MakeWindow( const GUCEF::CORE::CString& title, GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::CORE::CValueList* params, GUCEF::CORE::CString& error );

    GUCEF::GUI::TWindowContextPtr m_window;
    GUCEF::GUI::TGuiContextPtr m_context;
    GUCEF::GUI::TGuiContextPtr m_overlay;
    GUCEF::GUI::CGUIInputAdapter* m_overlayInputAdapter;
    GUCEF::GUI::CVideoSettings m_videoSettings;
    GUCEF::UInt32 m_framesPerSecond;
    GUCEF::INPUT::CInputContext* m_input;
    GUCEF::GUI::CGUIInputAdapter* m_inputAdapter;
    GUCEF::CORE::CString m_guiDriver;
    GUCEF::CORE::CString m_windowDriver;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERGUISETUP_H ? */
