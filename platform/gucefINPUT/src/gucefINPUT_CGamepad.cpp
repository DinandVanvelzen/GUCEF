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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#include "gucefINPUT_CGamepad.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CGamepad::GamepadButtonEvent = "GUCEF::INPUT::CGamepad::GamepadButtonEvent";
const CORE::CEvent CGamepad::GamepadAxisEvent = "GUCEF::INPUT::CGamepad::GamepadAxisEvent";
const CORE::CEvent CGamepad::GamepadStateEvent = "GUCEF::INPUT::CGamepad::GamepadStateEvent";
const char* CGamepad::DeviceType = "GUCEF::INPUT::CGamepad";

namespace {

/** A stick axis reporting within this distance of its centre first is taken as resting there */
const Float32 RestOffsetCaptureLimit = 0.25f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CGamepad::RegisterEvents( void )
{GUCEF_TRACE;

    GamepadButtonEvent.Initialize();
    GamepadAxisEvent.Initialize();
    GamepadStateEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CGamepad::CGamepad( CInputDriver& inputDriver, const CGamepadDescriptor& descriptor )
    : CAbstractInputDevice()
    , m_inputDriver( &inputDriver )
    , m_descriptor( descriptor )
    , m_state()
    , m_lastFlushedSequence( 0 )
    , m_triggerPressThreshold( 0.5f )
    , m_triggerReleaseThreshold( 0.35f )
{GUCEF_TRACE;

    RegisterEvents();
    m_state.SetDeviceId( descriptor.GetDeviceId() );
    ResetCalibration();
}

/*-------------------------------------------------------------------------*/

CGamepad::~CGamepad()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CGamepad::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CGamepad";
    return typeName;
}

/*-------------------------------------------------------------------------*/

Int32 CGamepad::GetDeviceId( void ) const {GUCEF_TRACE; return m_descriptor.GetDeviceId(); }
const CGamepadDescriptor& CGamepad::GetDescriptor( void ) const {GUCEF_TRACE; return m_descriptor; }
Int32 CGamepad::GetPlayerIndex( void ) const {GUCEF_TRACE; return m_descriptor.GetPlayerIndex(); }
const CGamepadState& CGamepad::GetState( void ) const {GUCEF_TRACE; return m_state; }
bool CGamepad::IsButtonPressed( EGamepadButton button ) const {GUCEF_TRACE; return m_state.IsButtonPressed( button ); }
Float32 CGamepad::GetAxis( EGamepadAxis axis ) const {GUCEF_TRACE; return m_state.GetAxis( axis ); }
CInputDriver* CGamepad::GetInputDriver( void ) {GUCEF_TRACE; return m_inputDriver; }
void CGamepad::SetPlayerIndex( Int32 playerIndex ) {GUCEF_TRACE; m_descriptor.SetPlayerIndex( playerIndex ); }

/*-------------------------------------------------------------------------*/

Float32
CGamepad::GetCalibratedAxis( EGamepadAxis axis ) const
{GUCEF_TRACE;

    if ( (UInt32) axis >= (UInt32) GAMEPADAXIS_COUNT )
        return 0.0f;
    Float32 value = m_state.GetAxis( axis ) - m_restOffsets[ axis ];
    const Float32 low = IsGamepadTriggerAxis( axis ) ? 0.0f : -1.0f;
    if ( value < low )
        value = low;
    if ( value > 1.0f )
        value = 1.0f;
    return value;
}

/*-------------------------------------------------------------------------*/

Float32
CGamepad::GetRestOffset( EGamepadAxis axis ) const
{GUCEF_TRACE;

    if ( (UInt32) axis >= (UInt32) GAMEPADAXIS_COUNT )
        return 0.0f;
    return m_restOffsets[ axis ];
}

/*-------------------------------------------------------------------------*/

void
CGamepad::ResetCalibration( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)GAMEPADAXIS_COUNT; ++i )
    {
        m_restOffsets[ i ] = 0.0f;
        // triggers rest at 0 by definition
        m_restOffsetTaken[ i ] = IsGamepadTriggerAxis( (EGamepadAxis) i );
    }
}

/*-------------------------------------------------------------------------*/

void
CGamepad::SetTriggerButtonThresholds( Float32 press, Float32 release )
{GUCEF_TRACE;

    if ( release > press )
        release = press;
    m_triggerPressThreshold = press;
    m_triggerReleaseThreshold = release;
}

/*-------------------------------------------------------------------------*/

bool
CGamepad::SetRumble( Float32 lowFrequency, Float32 highFrequency, Float32 leftTrigger, Float32 rightTrigger, UInt32 durationInMilliseconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inputDriver )
        return false;
    return m_inputDriver->SetGamepadRumble( GetDeviceId(), lowFrequency, highFrequency, leftTrigger, rightTrigger, durationInMilliseconds );
}

/*-------------------------------------------------------------------------*/

void
CGamepad::SetButton( EGamepadButton button, bool pressed, UInt64 timestamp )
{GUCEF_TRACE;

    if ( (UInt32) button >= (UInt32) GAMEPADBUTTON_COUNT || m_state.IsButtonPressed( button ) == pressed )
        return;
    m_state.SetButtonPressed( button, pressed );
    m_state.SetSequenceNumber( m_state.GetSequenceNumber() + 1 );
    m_state.SetTimestampInMicroseconds( timestamp );

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "Gamepad " << GetDeviceId() << ": button " << GamepadButtonToString( button ) << ( pressed ? " down" : " up" ) );
    CGamepadButtonEventData eData( GetDeviceId(), button, pressed, timestamp );
    NotifyObservers( GamepadButtonEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CGamepad::SetAxis( EGamepadAxis axis, Float32 value, UInt64 timestamp )
{GUCEF_TRACE;

    if ( (UInt32) axis >= (UInt32) GAMEPADAXIS_COUNT )
        return;
    const Float32 before = m_state.GetAxis( axis );
    m_state.SetAxis( axis, value );
    const Float32 after = m_state.GetAxis( axis );
    if ( !m_restOffsetTaken[ axis ] && fabs( after ) <= RestOffsetCaptureLimit )
    {
        m_restOffsets[ axis ] = after;
        m_restOffsetTaken[ axis ] = true;
    }
    if ( before != after )
    {
        m_state.SetSequenceNumber( m_state.GetSequenceNumber() + 1 );
        m_state.SetTimestampInMicroseconds( timestamp );
        CGamepadAxisEventData eData( GetDeviceId(), axis, after, timestamp );
        NotifyObservers( GamepadAxisEvent, &eData );
    }

    // an analog trigger is also a button past its threshold
    if ( IsGamepadTriggerAxis( axis ) && m_descriptor.HasCapability( GAMEPADCAPABILITY_ANALOG_TRIGGERS ) )
    {
        const EGamepadButton button = GAMEPADAXIS_TRIGGER_LEFT == axis ? GAMEPADBUTTON_TRIGGER_LEFT : GAMEPADBUTTON_TRIGGER_RIGHT;
        const bool down = m_state.IsButtonPressed( button );
        if ( !down && after >= m_triggerPressThreshold )
            SetButton( button, true, timestamp );
        else
        if ( down && after < m_triggerReleaseThreshold )
            SetButton( button, false, timestamp );
    }
}

/*-------------------------------------------------------------------------*/

void
CGamepad::ReleaseAll( UInt64 timestamp )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)GAMEPADBUTTON_COUNT; ++i )
        SetButton( (EGamepadButton) i, false, timestamp );
    for ( UInt32 i=0; i<(UInt32)GAMEPADAXIS_COUNT; ++i )
        SetAxis( (EGamepadAxis) i, 0.0f, timestamp );
    FlushStateEvent();
}

/*-------------------------------------------------------------------------*/

void
CGamepad::FlushStateEvent( void )
{GUCEF_TRACE;

    if ( m_state.GetSequenceNumber() == m_lastFlushedSequence )
        return;
    m_lastFlushedSequence = m_state.GetSequenceNumber();
    CGamepadState eData( m_state );
    NotifyObservers( GamepadStateEvent, &eData );
}

/*-------------------------------------------------------------------------*/

const char*
CGamepad::GetDeviceType( void ) const
{GUCEF_TRACE;

    return DeviceType;
}

/*-------------------------------------------------------------------------*/

bool
CGamepad::IsDeviceType( const char* deviceType ) const
{GUCEF_TRACE;

    return GUCEF_NULL != deviceType && 0 == strcmp( deviceType, DeviceType );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
