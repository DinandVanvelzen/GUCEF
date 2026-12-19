/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#include "inputdriverDIRECTINPUT8_CXInputGamepads.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The raw buttons are the bits of the XInput button word (d-pad up 0x0001 is b0, start 0x0010 is b4, A 0x1000 is b12);
 *  the raw axes are the sticks with y turned to point down and the triggers over their full range.
 */
const char* CXInputGamepads::XInputMappingText = "78696e70757401000000000000000000,XInput Controller,a:b12,b:b13,x:b14,y:b15,"
                                                 "back:b5,start:b4,guide:b10,leftstick:b6,rightstick:b7,leftshoulder:b8,"
                                                 "rightshoulder:b9,dpup:b0,dpdown:b1,dpleft:b2,dpright:b3,leftx:a0,lefty:a1,"
                                                 "rightx:a2,righty:a3,lefttrigger:a4,righttrigger:a5,";
const char* CXInputGamepads::XInputMappingGuid = "78696e70757401000000000000000000";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
NextDue( UInt64 now, UInt32 interval )
{GUCEF_TRACE;

    return now + (UInt64) interval;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CXInputGamepads::CXInputGamepads( void )
    : m_hasFunctions( false )
    , m_emptySlotInterval( DefaultEmptySlotIntervalInMilliseconds )
    , m_mapping()
    , m_nextEmptySlot( 0 )
{GUCEF_TRACE;

    memset( &m_functions, 0, sizeof( m_functions ) );
    CString problem;
    if ( !m_mapping.Parse( XInputMappingText, &problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The XInput layout cannot be read: " << problem );
    }

    for ( UInt32 slot=0; slot<SlotCount; ++slot )
    {
        m_connected[ slot ] = false;
        m_lastPacket[ slot ] = 0;
        m_nextEmptyCheck[ slot ] = 0;
        m_rumbleEnd[ slot ] = 0;
        m_isRumbling[ slot ] = false;

        // sixteen bits of buttons, four stick axes and two triggers
        m_reporters[ slot ].SetDevice( FirstDeviceId + (Int32) slot, 16, 6, 0 );
        TGamepadDescriptorC descriptor;
        memset( &descriptor, 0, sizeof( descriptor ) );
        descriptor.structSize = sizeof( TGamepadDescriptorC );
        descriptor.bus = (UInt16) GAMEPADBUS_UNKNOWN;
        descriptor.family = (UInt32) GAMEPADFAMILY_XBOX_STYLE;
        descriptor.layoutSource = (UInt32) GAMEPADLAYOUTSOURCE_DRIVER;
        descriptor.capabilities = GAMEPADCAPABILITY_ANALOG_TRIGGERS | GAMEPADCAPABILITY_RUMBLE;
        const char* name = "XInput Controller";
        memcpy( descriptor.displayName, name, strlen( name ) );
        memcpy( descriptor.mappingGuid, XInputMappingGuid, 32 );
        m_reporters[ slot ].SetMapping( m_mapping, descriptor );
    }
}

/*-------------------------------------------------------------------------*/

CXInputGamepads::~CXInputGamepads()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::SetFunctions( const TXInputFunctions& functions )
{GUCEF_TRACE;

    m_functions = functions;
    m_hasFunctions = GUCEF_NULL != functions.getState;
}

/*-------------------------------------------------------------------------*/

bool
CXInputGamepads::HasFunctions( void ) const
{GUCEF_TRACE;

    return m_hasFunctions;
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::SetEmptySlotInterval( UInt32 milliseconds )
{GUCEF_TRACE;

    m_emptySlotInterval = milliseconds;
}

/*-------------------------------------------------------------------------*/

bool
CXInputGamepads::IsConnected( UInt32 slot ) const
{GUCEF_TRACE;

    return slot < SlotCount && m_connected[ slot ];
}

/*-------------------------------------------------------------------------*/

UInt32
CXInputGamepads::GetConnectedCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 slot=0; slot<SlotCount; ++slot )
        if ( m_connected[ slot ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CXInputGamepads::IsDeviceOfThese( Int32 deviceId ) const
{GUCEF_TRACE;

    return deviceId >= FirstDeviceId && deviceId < FirstDeviceId + (Int32) SlotCount;
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::ApplyState( UInt32 slot, const TXInputStateLayout& state )
{GUCEF_TRACE;

    CRawJoystickReporter& reporter = m_reporters[ slot ];
    for ( UInt32 bit=0; bit<16; ++bit )
        reporter.SetButton( bit, 0 != ( state.gamepad.buttons & ( 1 << bit ) ) );
    reporter.SetAxis( 0, CRawJoystickReporter::NormaliseAxis( state.gamepad.thumbLX, -32768, 32767 ) );
    reporter.SetAxis( 1, -CRawJoystickReporter::NormaliseAxis( state.gamepad.thumbLY, -32768, 32767 ) );
    reporter.SetAxis( 2, CRawJoystickReporter::NormaliseAxis( state.gamepad.thumbRX, -32768, 32767 ) );
    reporter.SetAxis( 3, -CRawJoystickReporter::NormaliseAxis( state.gamepad.thumbRY, -32768, 32767 ) );
    reporter.SetAxis( 4, CRawJoystickReporter::NormaliseAxis( state.gamepad.leftTrigger, 0, 255 ) );
    reporter.SetAxis( 5, CRawJoystickReporter::NormaliseAxis( state.gamepad.rightTrigger, 0, 255 ) );
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::Connect( UInt32 slot, const TInputCallbacks* callbacks )
{GUCEF_TRACE;

    m_connected[ slot ] = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: XInput pad in slot " << slot << " is device " << m_reporters[ slot ].GetDeviceId() );
    if ( GUCEF_NULL != callbacks )
        m_reporters[ slot ].Attach( *callbacks );
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::Disconnect( UInt32 slot, const TInputCallbacks* callbacks )
{GUCEF_TRACE;

    m_connected[ slot ] = false;
    m_isRumbling[ slot ] = false;
    m_lastPacket[ slot ] = 0;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: XInput pad in slot " << slot << " is gone" );
    if ( GUCEF_NULL != callbacks )
        m_reporters[ slot ].Detach( *callbacks );
    m_reporters[ slot ].ResetControls();
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::ReadSlot( UInt32 slot, const TInputCallbacks* callbacks, UInt64 nowInMilliseconds, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    TXInputStateLayout state;
    memset( &state, 0, sizeof( state ) );
    const UInt32 result = m_functions.getState( m_functions.userData, slot, &state );
    if ( 0 != result )
    {
        if ( m_connected[ slot ] )
            Disconnect( slot, callbacks );
        m_nextEmptyCheck[ slot ] = NextDue( nowInMilliseconds, m_emptySlotInterval );
        return;
    }

    const bool isNew = !m_connected[ slot ];
    if ( isNew || state.packetNumber != m_lastPacket[ slot ] )
    {
        m_lastPacket[ slot ] = state.packetNumber;
        ApplyState( slot, state );
    }
    if ( isNew )
        Connect( slot, callbacks );
    else
    if ( GUCEF_NULL != callbacks )
        m_reporters[ slot ].Report( *callbacks, timeInMicroseconds );
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::Update( const TInputCallbacks* callbacks, UInt64 nowInMilliseconds, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    if ( !m_hasFunctions )
        return;

    for ( UInt32 slot=0; slot<SlotCount; ++slot )
    {
        if ( m_connected[ slot ] )
        {
            ReadSlot( slot, callbacks, nowInMilliseconds, timeInMicroseconds );
            if ( m_isRumbling[ slot ] && nowInMilliseconds >= m_rumbleEnd[ slot ] && GUCEF_NULL != m_functions.setState )
            {
                m_functions.setState( m_functions.userData, slot, 0, 0 );
                m_isRumbling[ slot ] = false;
            }
        }
    }

    // one empty slot per update, and each no sooner than its interval
    for ( UInt32 n=0; n<SlotCount; ++n )
    {
        const UInt32 slot = ( m_nextEmptySlot + n ) % SlotCount;
        if ( m_connected[ slot ] || nowInMilliseconds < m_nextEmptyCheck[ slot ] )
            continue;
        m_nextEmptySlot = ( slot + 1 ) % SlotCount;
        ReadSlot( slot, callbacks, nowInMilliseconds, timeInMicroseconds );
        break;
    }
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::AttachAll( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    for ( UInt32 slot=0; slot<SlotCount; ++slot )
        if ( m_connected[ slot ] )
            m_reporters[ slot ].Attach( callbacks );
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::DetachAll( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    for ( UInt32 slot=0; slot<SlotCount; ++slot )
        if ( m_connected[ slot ] )
            m_reporters[ slot ].Detach( callbacks );
}

/*-------------------------------------------------------------------------*/

bool
CXInputGamepads::SetRumble( Int32 deviceId, Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds, UInt64 nowInMilliseconds )
{GUCEF_TRACE;

    if ( !IsDeviceOfThese( deviceId ) || GUCEF_NULL == m_functions.setState )
        return false;
    const UInt32 slot = (UInt32) ( deviceId - FirstDeviceId );
    if ( !m_connected[ slot ] )
        return false;

    const bool stop = ( lowFrequency <= 0.0f && highFrequency <= 0.0f ) || 0 == durationInMilliseconds;
    const Float32 low = stop ? 0.0f : ( lowFrequency > 1.0f ? 1.0f : ( lowFrequency < 0.0f ? 0.0f : lowFrequency ) );
    const Float32 high = stop ? 0.0f : ( highFrequency > 1.0f ? 1.0f : ( highFrequency < 0.0f ? 0.0f : highFrequency ) );

    // the left motor is the low frequency one, the right motor the high frequency one
    const UInt32 result = m_functions.setState( m_functions.userData, slot, (UInt16) ( low * 65535.0f ), (UInt16) ( high * 65535.0f ) );
    m_isRumbling[ slot ] = !stop && 0 == result;
    m_rumbleEnd[ slot ] = nowInMilliseconds + durationInMilliseconds;
    return 0 == result;
}

/*-------------------------------------------------------------------------*/

void
CXInputGamepads::StopAllRumble( void )
{GUCEF_TRACE;

    for ( UInt32 slot=0; slot<SlotCount; ++slot )
    {
        if ( m_isRumbling[ slot ] && GUCEF_NULL != m_functions.setState )
            m_functions.setState( m_functions.userData, slot, 0, 0 );
        m_isRumbling[ slot ] = false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
