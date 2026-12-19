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

#include "FakeXInputPads.h"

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

CFakeXInputPads::CFakeXInputPads( void )
    : m_setStateCalls( 0 )
{GUCEF_TRACE;

    memset( m_plugged, 0, sizeof( m_plugged ) );
    memset( m_states, 0, sizeof( m_states ) );
    memset( m_getStateCalls, 0, sizeof( m_getStateCalls ) );
    memset( m_leftMotor, 0, sizeof( m_leftMotor ) );
    memset( m_rightMotor, 0, sizeof( m_rightMotor ) );
}

/*-------------------------------------------------------------------------*/

INPUT::DI8::TXInputFunctions
CFakeXInputPads::GetFunctions( void )
{GUCEF_TRACE;

    INPUT::DI8::TXInputFunctions functions;
    functions.userData = this;
    functions.getState = GetState;
    functions.setState = SetState;
    return functions;
}

/*-------------------------------------------------------------------------*/

void
CFakeXInputPads::Plug( UInt32 slot )
{GUCEF_TRACE;

    m_plugged[ slot ] = true;
    memset( &m_states[ slot ], 0, sizeof( m_states[ slot ] ) );
    m_states[ slot ].packetNumber = 1;
}

/*-------------------------------------------------------------------------*/

void
CFakeXInputPads::Unplug( UInt32 slot )
{GUCEF_TRACE;

    m_plugged[ slot ] = false;
}

/*-------------------------------------------------------------------------*/

INPUT::DI8::TXInputGamepadLayout&
CFakeXInputPads::Pad( UInt32 slot )
{GUCEF_TRACE;

    return m_states[ slot ].gamepad;
}

/*-------------------------------------------------------------------------*/

void
CFakeXInputPads::Touch( UInt32 slot )
{GUCEF_TRACE;

    ++m_states[ slot ].packetNumber;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeXInputPads::GetStateCallCount( UInt32 slot ) const
{GUCEF_TRACE;

    return m_getStateCalls[ slot ];
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeXInputPads::GetSetStateCallCount( void ) const
{GUCEF_TRACE;

    return m_setStateCalls;
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeXInputPads::GetLeftMotor( UInt32 slot ) const
{GUCEF_TRACE;

    return m_leftMotor[ slot ];
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeXInputPads::GetRightMotor( UInt32 slot ) const
{GUCEF_TRACE;

    return m_rightMotor[ slot ];
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeXInputPads::GetState( void* userData, UInt32 slot, INPUT::DI8::TXInputStateLayout* state )
{GUCEF_TRACE;

    CFakeXInputPads* pads = static_cast< CFakeXInputPads* >( userData );
    ++pads->m_getStateCalls[ slot ];
    if ( !pads->m_plugged[ slot ] )
        return INPUT::DI8::XInputErrorDeviceNotConnected;
    *state = pads->m_states[ slot ];
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeXInputPads::SetState( void* userData, UInt32 slot, UInt16 leftMotorSpeed, UInt16 rightMotorSpeed )
{GUCEF_TRACE;

    CFakeXInputPads* pads = static_cast< CFakeXInputPads* >( userData );
    ++pads->m_setStateCalls;
    if ( !pads->m_plugged[ slot ] )
        return INPUT::DI8::XInputErrorDeviceNotConnected;
    pads->m_leftMotor[ slot ] = leftMotorSpeed;
    pads->m_rightMotor[ slot ] = rightMotorSpeed;
    return 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
