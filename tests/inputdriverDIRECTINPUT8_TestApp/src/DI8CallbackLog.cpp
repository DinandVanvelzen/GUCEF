/*
 *  inputdriverDIRECTINPUT8_TestApp: GUCEF test application for the DirectInput 8 and XInput input driver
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

#include "DI8CallbackLog.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDI8CallbackLog::CDI8CallbackLog( void )
{GUCEF_TRACE;

    memset( &m_callbacks, 0, sizeof( m_callbacks ) );
    m_callbacks.userData = this;
    m_callbacks.onGamepadAttached = OnGamepadAttached;
    m_callbacks.onGamepadDetached = OnGamepadDetached;
    m_callbacks.onGamepadButton = OnGamepadButton;
    m_callbacks.onGamepadAxis = OnGamepadAxis;
    Clear();
}

/*-------------------------------------------------------------------------*/

const INPUT::TInputCallbacks&
CDI8CallbackLog::GetCallbacks( void ) const
{GUCEF_TRACE;

    return m_callbacks;
}

/*-------------------------------------------------------------------------*/

void
CDI8CallbackLog::Clear( void )
{GUCEF_TRACE;

    m_attachCount = 0;
    m_detachCount = 0;
    m_lastDeviceId = -1;
    m_reportCount = 0;
    memset( &m_descriptor, 0, sizeof( m_descriptor ) );
    memset( m_buttons, 0, sizeof( m_buttons ) );
    memset( m_axes, 0, sizeof( m_axes ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CDI8CallbackLog::GetAttachCount( void ) const
{GUCEF_TRACE;

    return m_attachCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDI8CallbackLog::GetDetachCount( void ) const
{GUCEF_TRACE;

    return m_detachCount;
}

/*-------------------------------------------------------------------------*/

Int32
CDI8CallbackLog::GetLastDeviceId( void ) const
{GUCEF_TRACE;

    return m_lastDeviceId;
}

/*-------------------------------------------------------------------------*/

const INPUT::TGamepadDescriptorC&
CDI8CallbackLog::GetDescriptor( void ) const
{GUCEF_TRACE;

    return m_descriptor;
}

/*-------------------------------------------------------------------------*/

bool
CDI8CallbackLog::IsPressed( INPUT::EGamepadButton button ) const
{GUCEF_TRACE;

    return m_buttons[ button ];
}

/*-------------------------------------------------------------------------*/

Float32
CDI8CallbackLog::GetAxis( INPUT::EGamepadAxis axis ) const
{GUCEF_TRACE;

    return m_axes[ axis ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDI8CallbackLog::GetReportCount( void ) const
{GUCEF_TRACE;

    return m_reportCount;
}

/*-------------------------------------------------------------------------*/

CDI8CallbackLog*
CDI8CallbackLog::Of( void* userData )
{GUCEF_TRACE;

    return static_cast< CDI8CallbackLog* >( userData );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CDI8CallbackLog::OnGamepadAttached( void* userData, const Int32 deviceID, const INPUT::TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CDI8CallbackLog* log = Of( userData );
    ++log->m_attachCount;
    log->m_lastDeviceId = deviceID;
    if ( GUCEF_NULL != descriptor )
        log->m_descriptor = *descriptor;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CDI8CallbackLog::OnGamepadDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CDI8CallbackLog* log = Of( userData );
    ++log->m_detachCount;
    log->m_lastDeviceId = deviceID;
    memset( log->m_buttons, 0, sizeof( log->m_buttons ) );
    memset( log->m_axes, 0, sizeof( log->m_axes ) );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CDI8CallbackLog::OnGamepadButton( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CDI8CallbackLog* log = Of( userData );
    if ( button < (UInt32) INPUT::GAMEPADBUTTON_COUNT )
        log->m_buttons[ button ] = 0 != pressed;
    ++log->m_reportCount;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CDI8CallbackLog::OnGamepadAxis( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CDI8CallbackLog* log = Of( userData );
    if ( axis < (UInt32) INPUT::GAMEPADAXIS_COUNT )
        log->m_axes[ axis ] = value;
    ++log->m_reportCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
