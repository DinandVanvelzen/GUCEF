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

#include <string.h>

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

#include "OgreNextTest_CXWinMsgInputProbe.h"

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

CXWinMsgInputProbe::CXWinMsgInputProbe( void )
    : m_module( GUCEF_NULL )
    , m_driverData( GUCEF_NULL )
    , m_context( GUCEF_NULL )
    , m_init( GUCEF_NULL )
    , m_shutdown( GUCEF_NULL )
    , m_createContext( GUCEF_NULL )
    , m_destroyContext( GUCEF_NULL )
    , m_mouseMoves( 0 )
    , m_buttonDowns( 0 )
    , m_buttonUps( 0 )
    , m_keyDowns( 0 )
    , m_keyUps( 0 )
    , m_lastMouseX( 0 )
    , m_lastMouseY( 0 )
{GUCEF_TRACE;

    memset( &m_callbacks, 0, sizeof( m_callbacks ) );
    m_callbacks.onMouseButtonDown = &CXWinMsgInputProbe::OnMouseButtonDown;
    m_callbacks.onMouseButtonUp = &CXWinMsgInputProbe::OnMouseButtonUp;
    m_callbacks.onMouseMove = &CXWinMsgInputProbe::OnMouseMove;
    m_callbacks.onKeyboardKeyDown = &CXWinMsgInputProbe::OnKeyDown;
    m_callbacks.onKeyboardKeyUp = &CXWinMsgInputProbe::OnKeyUp;
    // the driver calls the attach and detach callbacks without a check
    m_callbacks.onMouseAttached = &CXWinMsgInputProbe::OnDeviceChange;
    m_callbacks.onKeyboardAttached = &CXWinMsgInputProbe::OnDeviceChange;
    m_callbacks.onMouseDetached = &CXWinMsgInputProbe::OnDeviceChange;
    m_callbacks.onKeyboardDetached = &CXWinMsgInputProbe::OnDeviceChange;
    m_callbacks.userData = this;
}

/*-------------------------------------------------------------------------*/

CXWinMsgInputProbe::~CXWinMsgInputProbe()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

bool
CXWinMsgInputProbe::Load( const GUCEF::CORE::CString& pluginPath )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        return true;
    if ( pluginPath.IsNULLOrEmpty() )
        return false;

    GUCEF::CORE::CString failure;
    m_module = GUCEF::CORE::LoadModuleDynamicly( pluginPath, failure );
    if ( GUCEF_NULL == m_module )
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CXWinMsgInputProbe: " << pluginPath << " did not load: " << failure );
        return false;
    }

    m_init = reinterpret_cast< TInitFunc >( GUCEF::CORE::GetFunctionAddress( m_module, "INPUTDRIVERPLUG_Init", 0 ).funcPtr );
    m_shutdown = reinterpret_cast< TShutdownFunc >( GUCEF::CORE::GetFunctionAddress( m_module, "INPUTDRIVERPLUG_Shutdown", 0 ).funcPtr );
    m_createContext = reinterpret_cast< TCreateContextFunc >( GUCEF::CORE::GetFunctionAddress( m_module, "INPUTDRIVERPLUG_CreateContext", 0 ).funcPtr );
    m_destroyContext = reinterpret_cast< TDestroyContextFunc >( GUCEF::CORE::GetFunctionAddress( m_module, "INPUTDRIVERPLUG_DestroyContext", 0 ).funcPtr );
    if ( GUCEF_NULL == m_init || GUCEF_NULL == m_shutdown || GUCEF_NULL == m_createContext || GUCEF_NULL == m_destroyContext )
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CXWinMsgInputProbe: " << pluginPath << " has no input driver interface" );
        Unload();
        return false;
    }
    if ( 0 == m_init( &m_driverData, 0, GUCEF_NULL ) )
    {
        Unload();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CXWinMsgInputProbe::Attach( unsigned long window )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_driverData || GUCEF_NULL != m_context )
        return false;

    const GUCEF::CORE::CString windowText = GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) window );
    const char* args[ 2 ] = { "-WINDOW", windowText.C_String() };
    return 0 != m_createContext( m_driverData, &m_context, 2, args, &m_callbacks ) && GUCEF_NULL != m_context;
}

/*-------------------------------------------------------------------------*/

void
CXWinMsgInputProbe::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_context && GUCEF_NULL != m_destroyContext )
        m_destroyContext( m_driverData, m_context );
    m_context = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CXWinMsgInputProbe::Unload( void )
{GUCEF_TRACE;

    Detach();
    if ( GUCEF_NULL != m_driverData && GUCEF_NULL != m_shutdown )
        m_shutdown( m_driverData );
    m_driverData = GUCEF_NULL;
    if ( GUCEF_NULL != m_module )
    {
        GUCEF::CORE::UnloadModuleDynamicly( m_module );
        m_module = GUCEF_NULL;
    }
    m_init = GUCEF_NULL;
    m_shutdown = GUCEF_NULL;
    m_createContext = GUCEF_NULL;
    m_destroyContext = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CXWinMsgInputProbe::GetMouseMoveCount( void ) const
{GUCEF_TRACE;

    return m_mouseMoves;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CXWinMsgInputProbe::GetMouseButtonDownCount( void ) const
{GUCEF_TRACE;

    return m_buttonDowns;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CXWinMsgInputProbe::GetMouseButtonUpCount( void ) const
{GUCEF_TRACE;

    return m_buttonUps;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CXWinMsgInputProbe::GetKeyDownCount( void ) const
{GUCEF_TRACE;

    return m_keyDowns;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CXWinMsgInputProbe::GetKeyUpCount( void ) const
{GUCEF_TRACE;

    return m_keyUps;
}

/*-------------------------------------------------------------------------*/

GUCEF::Int32
CXWinMsgInputProbe::GetLastMouseX( void ) const
{GUCEF_TRACE;

    return m_lastMouseX;
}

/*-------------------------------------------------------------------------*/

GUCEF::Int32
CXWinMsgInputProbe::GetLastMouseY( void ) const
{GUCEF_TRACE;

    return m_lastMouseY;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnMouseButtonDown( void* userData, const GUCEF::Int32 deviceID, const GUCEF::UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    ++static_cast< CXWinMsgInputProbe* >( userData )->m_buttonDowns;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnMouseButtonUp( void* userData, const GUCEF::Int32 deviceID, const GUCEF::UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    ++static_cast< CXWinMsgInputProbe* >( userData )->m_buttonUps;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnMouseMove( void* userData, const GUCEF::Int32 deviceID, const GUCEF::Int32 xPos, const GUCEF::Int32 yPos, const GUCEF::Int32 xDelta, const GUCEF::Int32 yDelta ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CXWinMsgInputProbe* probe = static_cast< CXWinMsgInputProbe* >( userData );
    ++probe->m_mouseMoves;
    probe->m_lastMouseX = xPos;
    probe->m_lastMouseY = yPos;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnKeyDown( void* userData, const GUCEF::Int32 deviceID, const GUCEF::INPUT::KeyCode keyCode, const GUCEF::UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    ++static_cast< CXWinMsgInputProbe* >( userData )->m_keyDowns;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnKeyUp( void* userData, const GUCEF::Int32 deviceID, const GUCEF::INPUT::KeyCode keyCode, const GUCEF::UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    ++static_cast< CXWinMsgInputProbe* >( userData )->m_keyUps;
}

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CXWinMsgInputProbe::OnDeviceChange( void* userData, const GUCEF::Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/
