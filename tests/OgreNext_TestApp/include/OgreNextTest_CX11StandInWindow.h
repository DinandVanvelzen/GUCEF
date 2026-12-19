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


#ifndef GUCEF_OGRENEXT_TESTAPP_CX11STANDINWINDOW_H
#define GUCEF_OGRENEXT_TESTAPP_CX11STANDINWINDOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#ifndef GUCEF_CORE_CX11WINDOW_H
#include "gucefCORE_CX11Window.h"
#define GUCEF_CORE_CX11WINDOW_H
#endif /* GUCEF_CORE_CX11WINDOW_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  A native X11 window that is made the way the XWinGL window backend makes a window that has no graphics API: a top
 *  level window on the display of the CX11EventDispatcher, the default visual, the event mask of that backend, handed to
 *  a CX11Window that turns the X events of the window into resize, paint and close events. The window offers the native
 *  handles as the properties "WINDOW" and "DISPLAY" the backend offers. OgreNext windows are made on top of it.
 *  The pixels of the window are read back over a connection to the X server of the class itself.
 */
class CX11StandInWindow : public GUCEF::CORE::CObservingNotifier
{
    public:

    CX11StandInWindow( void );

    virtual ~CX11StandInWindow();

    /** Makes the window and shows it. False when there is no X server to connect to */
    bool Create( const GUCEF::CORE::CString& title, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32 width, GUCEF::UInt32 height );

    void Destroy( void );

    ::Display* GetDisplay( void ) const;

    ::Window GetWindow( void ) const;

    /** "WINDOW" is the window id and "DISPLAY" the address of the Display, as texts like those of the backend */
    GUCEF::CORE::CString GetProperty( const GUCEF::CORE::CString& propertyName ) const;

    /** The size of the client area as the X server reports it */
    bool GetClientSize( GUCEF::UInt32& width, GUCEF::UInt32& height ) const;

    /** Asks the X server for a new size of the window, as the backend does for video settings */
    void RequestSize( GUCEF::UInt32 width, GUCEF::UInt32 height );

    /** Number of resize events that the CX11Window made from the X events of the window */
    GUCEF::UInt32 GetResizeEventCount( void ) const;

    /** Pulses the application until nothing new arrives: this delivers the X events to the observers of the dispatcher */
    void PumpEvents( GUCEF::UInt32 pulses = 5, GUCEF::UInt32 delayInMs = 10 );

    /**
     *  The colour of one pixel of a window of the X server (this window or a window of OgreNext inside it), as 0xRRGGBB.
     *  The read goes over a separate connection and includes the child windows that cover the pixel.
     */
    bool ReadPixel( ::Window window, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32& rgb );

    /** The size of any window of the X server as the server reports it */
    bool GetWindowSize( ::Window window, GUCEF::UInt32& width, GUCEF::UInt32& height );

    /** True while the X server knows the window */
    bool WindowExists( ::Window window );

    /** The number of windows the X server lists as children of the window */
    GUCEF::UInt32 GetChildCount( ::Window window );

    private:

    CX11StandInWindow( const CX11StandInWindow& src );
    CX11StandInWindow& operator=( const CX11StandInWindow& src );

    typedef GUCEF::CORE::CTEventHandlerFunctor< CX11StandInWindow > TEventCallback;

    void OnWindowResize( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );

    private:

    GUCEF::CORE::CX11Window m_window;
    ::Display* m_readDisplay;
    GUCEF::UInt32 m_resizeEvents;
    bool m_madeWindow;
};

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CX11STANDINWINDOW_H ? */
