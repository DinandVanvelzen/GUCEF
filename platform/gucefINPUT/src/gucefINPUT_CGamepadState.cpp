/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include <math.h>
#include <string.h>

#include "gucefINPUT_CGamepadState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadState::CGamepadState( void )
    : CORE::CICloneable()
    , m_deviceId( -1 )
    , m_sequenceNumber( 0 )
    , m_timestamp( 0 )
{GUCEF_TRACE;

    Reset();
}

/*-------------------------------------------------------------------------*/

CGamepadState::CGamepadState( const CGamepadState& src )
    : CORE::CICloneable( src )
    , m_deviceId( src.m_deviceId )
    , m_sequenceNumber( src.m_sequenceNumber )
    , m_timestamp( src.m_timestamp )
{GUCEF_TRACE;

    memcpy( m_buttons, src.m_buttons, sizeof( m_buttons ) );
    memcpy( m_axes, src.m_axes, sizeof( m_axes ) );
}

/*-------------------------------------------------------------------------*/

CGamepadState::~CGamepadState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGamepadState&
CGamepadState::operator=( const CGamepadState& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_deviceId = src.m_deviceId;
        memcpy( m_buttons, src.m_buttons, sizeof( m_buttons ) );
        memcpy( m_axes, src.m_axes, sizeof( m_axes ) );
        m_sequenceNumber = src.m_sequenceNumber;
        m_timestamp = src.m_timestamp;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

Int32 CGamepadState::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
void CGamepadState::SetDeviceId( Int32 deviceId ) {GUCEF_TRACE; m_deviceId = deviceId; }
UInt64 CGamepadState::GetSequenceNumber( void ) const {GUCEF_TRACE; return m_sequenceNumber; }
void CGamepadState::SetSequenceNumber( UInt64 sequenceNumber ) {GUCEF_TRACE; m_sequenceNumber = sequenceNumber; }
UInt64 CGamepadState::GetTimestampInMicroseconds( void ) const {GUCEF_TRACE; return m_timestamp; }
void CGamepadState::SetTimestampInMicroseconds( UInt64 timestamp ) {GUCEF_TRACE; m_timestamp = timestamp; }

/*-------------------------------------------------------------------------*/

bool
CGamepadState::IsButtonPressed( EGamepadButton button ) const
{GUCEF_TRACE;

    if ( (UInt32) button >= (UInt32) GAMEPADBUTTON_COUNT )
        return false;
    return m_buttons[ button ];
}

/*-------------------------------------------------------------------------*/

void
CGamepadState::SetButtonPressed( EGamepadButton button, bool pressed )
{GUCEF_TRACE;

    if ( (UInt32) button < (UInt32) GAMEPADBUTTON_COUNT )
        m_buttons[ button ] = pressed;
}

/*-------------------------------------------------------------------------*/

Float32
CGamepadState::GetAxis( EGamepadAxis axis ) const
{GUCEF_TRACE;

    if ( (UInt32) axis >= (UInt32) GAMEPADAXIS_COUNT )
        return 0.0f;
    return m_axes[ axis ];
}

/*-------------------------------------------------------------------------*/

void
CGamepadState::SetAxis( EGamepadAxis axis, Float32 value )
{GUCEF_TRACE;

    if ( (UInt32) axis >= (UInt32) GAMEPADAXIS_COUNT )
        return;
    const Float32 low = IsGamepadTriggerAxis( axis ) ? 0.0f : -1.0f;
    if ( value < low )
        value = low;
    if ( value > 1.0f )
        value = 1.0f;
    m_axes[ axis ] = value;
}

/*-------------------------------------------------------------------------*/

void
CGamepadState::Reset( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)GAMEPADBUTTON_COUNT; ++i )
        m_buttons[ i ] = false;
    for ( UInt32 i=0; i<(UInt32)GAMEPADAXIS_COUNT; ++i )
        m_axes[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadState::IsAtRest( Float32 tolerance ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)GAMEPADBUTTON_COUNT; ++i )
        if ( m_buttons[ i ] )
            return false;
    for ( UInt32 i=0; i<(UInt32)GAMEPADAXIS_COUNT; ++i )
        if ( fabs( m_axes[ i ] ) > tolerance )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGamepadState::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGamepadState( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
