/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#include "EvdevCallbackRecorder.h"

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

CEvdevCallbackRecorder::CEvdevCallbackRecorder( void )
    : m_gamepadAttachCount( 0 )
    , m_gamepadDetachCount( 0 )
    , m_lastAttachedGamepad( -1 )
    , m_gamepads()
    , m_buttons()
    , m_axes()
    , m_buttonReportCount( 0 )
    , m_axisReportCount( 0 )
    , m_lastTime( 0 )
    , m_rawAttachCount( 0 )
    , m_rawDetachCount( 0 )
    , m_rawDevices()
    , m_rawButtons()
    , m_rawVariables()
{GUCEF_TRACE;

    memset( &m_callbacks, 0, sizeof( m_callbacks ) );
    memset( &m_lastDescriptor, 0, sizeof( m_lastDescriptor ) );
    m_callbacks.userData = this;
    m_callbacks.onGamepadAttached = OnGamepadAttached;
    m_callbacks.onGamepadDetached = OnGamepadDetached;
    m_callbacks.onGamepadButton = OnGamepadButton;
    m_callbacks.onGamepadAxis = OnGamepadAxis;
    m_callbacks.onDeviceAttached = OnDeviceAttached;
    m_callbacks.onDeviceDetached = OnDeviceDetached;
    m_callbacks.onDeviceBooleanOn = OnDeviceBooleanOn;
    m_callbacks.onDeviceBooleanOff = OnDeviceBooleanOff;
    m_callbacks.onDeviceVarChanged = OnDeviceVarChanged;
}

/*-------------------------------------------------------------------------*/

const INPUT::TInputCallbacks&
CEvdevCallbackRecorder::GetCallbacks( void ) const
{GUCEF_TRACE;

    return m_callbacks;
}

/*-------------------------------------------------------------------------*/

void
CEvdevCallbackRecorder::Clear( void )
{GUCEF_TRACE;

    m_gamepadAttachCount = 0;
    m_gamepadDetachCount = 0;
    m_lastAttachedGamepad = -1;
    memset( &m_lastDescriptor, 0, sizeof( m_lastDescriptor ) );
    m_gamepads.clear();
    m_buttons.clear();
    m_axes.clear();
    m_buttonReportCount = 0;
    m_axisReportCount = 0;
    m_lastTime = 0;
    m_rawAttachCount = 0;
    m_rawDetachCount = 0;
    m_rawDevices.clear();
    m_rawButtons.clear();
    m_rawVariables.clear();
}

/*-------------------------------------------------------------------------*/

UInt64
CEvdevCallbackRecorder::MakeKey( Int32 deviceId, UInt32 index )
{GUCEF_TRACE;

    return ( ( (UInt64) (UInt32) deviceId ) << 32 ) | (UInt64) index;
}

/*-------------------------------------------------------------------------*/

CEvdevCallbackRecorder*
CEvdevCallbackRecorder::Of( void* userData )
{GUCEF_TRACE;

    return static_cast< CEvdevCallbackRecorder* >( userData );
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetGamepadAttachCount( void ) const
{GUCEF_TRACE;

    return m_gamepadAttachCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetGamepadDetachCount( void ) const
{GUCEF_TRACE;

    return m_gamepadDetachCount;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevCallbackRecorder::IsGamepadAttached( Int32 deviceId ) const
{GUCEF_TRACE;

    return m_gamepads.find( deviceId ) != m_gamepads.end();
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevCallbackRecorder::GetLastAttachedGamepad( void ) const
{GUCEF_TRACE;

    return m_lastAttachedGamepad;
}

/*-------------------------------------------------------------------------*/

const INPUT::TGamepadDescriptorC&
CEvdevCallbackRecorder::GetLastDescriptor( void ) const
{GUCEF_TRACE;

    return m_lastDescriptor;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevCallbackRecorder::IsButtonPressed( Int32 deviceId, INPUT::EGamepadButton button ) const
{GUCEF_TRACE;

    TBoolMap::const_iterator i = m_buttons.find( MakeKey( deviceId, (UInt32) button ) );
    return i != m_buttons.end() && (*i).second;
}

/*-------------------------------------------------------------------------*/

Float32
CEvdevCallbackRecorder::GetAxis( Int32 deviceId, INPUT::EGamepadAxis axis ) const
{GUCEF_TRACE;

    TFloatMap::const_iterator i = m_axes.find( MakeKey( deviceId, (UInt32) axis ) );
    return i != m_axes.end() ? (*i).second : 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetButtonReportCount( void ) const
{GUCEF_TRACE;

    return m_buttonReportCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetAxisReportCount( void ) const
{GUCEF_TRACE;

    return m_axisReportCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CEvdevCallbackRecorder::GetLastTime( void ) const
{GUCEF_TRACE;

    return m_lastTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetRawAttachCount( void ) const
{GUCEF_TRACE;

    return m_rawAttachCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevCallbackRecorder::GetRawDetachCount( void ) const
{GUCEF_TRACE;

    return m_rawDetachCount;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevCallbackRecorder::IsRawDeviceAttached( Int32 deviceId ) const
{GUCEF_TRACE;

    return m_rawDevices.find( deviceId ) != m_rawDevices.end();
}

/*-------------------------------------------------------------------------*/

bool
CEvdevCallbackRecorder::IsRawButtonOn( Int32 deviceId, UInt32 index ) const
{GUCEF_TRACE;

    TBoolMap::const_iterator i = m_rawButtons.find( MakeKey( deviceId, index ) );
    return i != m_rawButtons.end() && (*i).second;
}

/*-------------------------------------------------------------------------*/

Float32
CEvdevCallbackRecorder::GetRawVariable( Int32 deviceId, UInt32 index ) const
{GUCEF_TRACE;

    TFloatMap::const_iterator i = m_rawVariables.find( MakeKey( deviceId, index ) );
    return i != m_rawVariables.end() ? (*i).second : 0.0f;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnGamepadAttached( void* userData, const Int32 deviceID, const INPUT::TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    ++recorder->m_gamepadAttachCount;
    recorder->m_lastAttachedGamepad = deviceID;
    recorder->m_gamepads.insert( deviceID );
    if ( GUCEF_NULL != descriptor )
        recorder->m_lastDescriptor = *descriptor;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnGamepadDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    ++recorder->m_gamepadDetachCount;
    recorder->m_gamepads.erase( deviceID );
    // the input controller releases what a gamepad holds when it goes
    for ( UInt32 b=0; b<(UInt32)INPUT::GAMEPADBUTTON_COUNT; ++b )
        recorder->m_buttons.erase( MakeKey( deviceID, b ) );
    for ( UInt32 a=0; a<(UInt32)INPUT::GAMEPADAXIS_COUNT; ++a )
        recorder->m_axes.erase( MakeKey( deviceID, a ) );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnGamepadButton( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    recorder->m_buttons[ MakeKey( deviceID, button ) ] = 0 != pressed;
    ++recorder->m_buttonReportCount;
    recorder->m_lastTime = timeUs;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnGamepadAxis( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    recorder->m_axes[ MakeKey( deviceID, axis ) ] = value;
    ++recorder->m_axisReportCount;
    recorder->m_lastTime = timeUs;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnDeviceAttached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    ++recorder->m_rawAttachCount;
    recorder->m_rawDevices.insert( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnDeviceDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevCallbackRecorder* recorder = Of( userData );
    ++recorder->m_rawDetachCount;
    recorder->m_rawDevices.erase( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnDeviceBooleanOn( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    Of( userData )->m_rawButtons[ MakeKey( deviceID, stateindex ) ] = true;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnDeviceBooleanOff( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    Of( userData )->m_rawButtons[ MakeKey( deviceID, stateindex ) ] = false;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CEvdevCallbackRecorder::OnDeviceVarChanged( void* userData, const Int32 deviceID, const UInt32 stateindex, const Float32 value ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    Of( userData )->m_rawVariables[ MakeKey( deviceID, stateindex ) ] = value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
