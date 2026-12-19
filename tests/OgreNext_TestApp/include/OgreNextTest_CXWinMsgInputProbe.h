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


#ifndef GUCEF_OGRENEXT_TESTAPP_CXWINMSGINPUTPROBE_H
#define GUCEF_OGRENEXT_TESTAPP_CXWINMSGINPUTPROBE_H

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

#include "inputdriverpluginstructs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  Runs the X11 input driver plug-in (inputdriverXWINMSG) on a native window through its plug-in interface, the way the
 *  input module does, and counts the events the driver reports through its callbacks. The driver gets its events from
 *  the X event dispatcher of the core module, which the application pulses.
 */
class CXWinMsgInputProbe
{
    public:

    CXWinMsgInputProbe( void );

    ~CXWinMsgInputProbe();

    /** Loads the plug-in library and starts the driver. False with the reason in the log when that fails */
    bool Load( const GUCEF::CORE::CString& pluginPath );

    /** Makes the input context of the driver for a window: the driver selects the input events of the window */
    bool Attach( unsigned long window );

    void Detach( void );

    void Unload( void );

    GUCEF::UInt32 GetMouseMoveCount( void ) const;

    GUCEF::UInt32 GetMouseButtonDownCount( void ) const;

    GUCEF::UInt32 GetMouseButtonUpCount( void ) const;

    GUCEF::UInt32 GetKeyDownCount( void ) const;

    GUCEF::UInt32 GetKeyUpCount( void ) const;

    /** The pointer position the last move report carried, in the coordinates of the window */
    GUCEF::Int32 GetLastMouseX( void ) const;

    GUCEF::Int32 GetLastMouseY( void ) const;

    private:

    CXWinMsgInputProbe( const CXWinMsgInputProbe& src );
    CXWinMsgInputProbe& operator=( const CXWinMsgInputProbe& src );

    typedef GUCEF::UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TInitFunc )( void**, const int, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    typedef GUCEF::UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TShutdownFunc )( void* ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    typedef GUCEF::UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TCreateContextFunc )( void*, void**, int, const char**, const GUCEF::INPUT::TInputCallbacks* ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    typedef GUCEF::UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TDestroyContextFunc )( void*, void* ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnMouseButtonDown( void* userData, const GUCEF::Int32 deviceID, const GUCEF::UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnMouseButtonUp( void* userData, const GUCEF::Int32 deviceID, const GUCEF::UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnMouseMove( void* userData, const GUCEF::Int32 deviceID, const GUCEF::Int32 xPos, const GUCEF::Int32 yPos, const GUCEF::Int32 xDelta, const GUCEF::Int32 yDelta ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnKeyDown( void* userData, const GUCEF::Int32 deviceID, const GUCEF::INPUT::KeyCode keyCode, const GUCEF::UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnKeyUp( void* userData, const GUCEF::Int32 deviceID, const GUCEF::INPUT::KeyCode keyCode, const GUCEF::UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceChange( void* userData, const GUCEF::Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

    private:

    void* m_module;
    void* m_driverData;
    void* m_context;
    TInitFunc m_init;
    TShutdownFunc m_shutdown;
    TCreateContextFunc m_createContext;
    TDestroyContextFunc m_destroyContext;
    GUCEF::INPUT::TInputCallbacks m_callbacks;    // a table of C function pointers: the plug-in interface of the input drivers
    GUCEF::UInt32 m_mouseMoves;
    GUCEF::UInt32 m_buttonDowns;
    GUCEF::UInt32 m_buttonUps;
    GUCEF::UInt32 m_keyDowns;
    GUCEF::UInt32 m_keyUps;
    GUCEF::Int32 m_lastMouseX;
    GUCEF::Int32 m_lastMouseY;
};

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CXWINMSGINPUTPROBE_H ? */
