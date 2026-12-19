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

#include <string.h>

#include "gucefINPUT_CRawJoystickReporter.h"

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

CRawJoystickReporter::CRawJoystickReporter( void )
    : m_deviceId( -1 )
    , m_buttonCount( 0 )
    , m_axisCount( 0 )
    , m_hatCount( 0 )
    , m_isGamepad( false )
    , m_mapping()
    , m_state()
    , m_reportedState()
{GUCEF_TRACE;

    memset( &m_descriptor, 0, sizeof( m_descriptor ) );
    ResetControls();
    ForgetReported();
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::SetDevice( Int32 deviceId, UInt32 buttonCount, UInt32 axisCount, UInt32 hatCount )
{GUCEF_TRACE;

    m_deviceId = deviceId;
    m_buttonCount = buttonCount < MaximumButtonCount ? buttonCount : MaximumButtonCount;
    m_axisCount = axisCount < MaximumAxisCount ? axisCount : MaximumAxisCount;
    m_hatCount = hatCount < MaximumHatCount ? hatCount : MaximumHatCount;
    m_state.SetDeviceId( deviceId );
    m_reportedState.SetDeviceId( deviceId );
}

/*-------------------------------------------------------------------------*/

Int32
CRawJoystickReporter::GetDeviceId( void ) const
{GUCEF_TRACE;

    return m_deviceId;
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::GetButtonCount( void ) const
{GUCEF_TRACE;

    return m_buttonCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::GetAxisCount( void ) const
{GUCEF_TRACE;

    return m_axisCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::GetHatCount( void ) const
{GUCEF_TRACE;

    return m_hatCount;
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::SetMapping( const CGamepadMapping& mapping, const TGamepadDescriptorC& descriptor )
{GUCEF_TRACE;

    m_mapping = mapping;
    m_descriptor = descriptor;
    m_isGamepad = true;
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::ClearMapping( void )
{GUCEF_TRACE;

    m_mapping = CGamepadMapping();
    memset( &m_descriptor, 0, sizeof( m_descriptor ) );
    m_isGamepad = false;
}

/*-------------------------------------------------------------------------*/

bool
CRawJoystickReporter::IsGamepad( void ) const
{GUCEF_TRACE;

    return m_isGamepad;
}

/*-------------------------------------------------------------------------*/

const CGamepadMapping&
CRawJoystickReporter::GetMapping( void ) const
{GUCEF_TRACE;

    return m_mapping;
}

/*-------------------------------------------------------------------------*/

const TGamepadDescriptorC&
CRawJoystickReporter::GetDescriptor( void ) const
{GUCEF_TRACE;

    return m_descriptor;
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::SetButton( UInt32 index, bool pressed )
{GUCEF_TRACE;

    if ( index < m_buttonCount )
        m_buttons[ index ] = pressed;
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::SetAxis( UInt32 index, Float32 value )
{GUCEF_TRACE;

    if ( index < m_axisCount )
        m_axes[ index ] = value < -1.0f ? -1.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::SetHat( UInt32 index, UInt32 directionMask )
{GUCEF_TRACE;

    if ( index < m_hatCount )
        m_hats[ index ] = directionMask & 0x0F;
}

/*-------------------------------------------------------------------------*/

bool
CRawJoystickReporter::IsButtonPressed( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_buttonCount && m_buttons[ index ];
}

/*-------------------------------------------------------------------------*/

Float32
CRawJoystickReporter::GetAxis( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_axisCount ? m_axes[ index ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::GetHat( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_hatCount ? m_hats[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::ResetControls( void )
{GUCEF_TRACE;

    memset( m_buttons, 0, sizeof( m_buttons ) );
    memset( m_axes, 0, sizeof( m_axes ) );
    memset( m_hats, 0, sizeof( m_hats ) );
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::ForgetReported( void )
{GUCEF_TRACE;

    memset( m_reportedButtons, 0, sizeof( m_reportedButtons ) );
    memset( m_reportedVariables, 0, sizeof( m_reportedVariables ) );
    m_reportedState.Reset();
    m_reportedState.SetDeviceId( m_deviceId );
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::Attach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    ForgetReported();
    if ( m_isGamepad )
    {
        if ( GUCEF_NULL != callbacks.onGamepadAttached )
            callbacks.onGamepadAttached( callbacks.userData, m_deviceId, &m_descriptor );
    }
    else
    {
        if ( GUCEF_NULL != callbacks.onDeviceAttached )
            callbacks.onDeviceAttached( callbacks.userData, m_deviceId );
    }
    Report( callbacks, 0 );
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::Detach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    if ( m_isGamepad )
    {
        if ( GUCEF_NULL != callbacks.onGamepadDetached )
            callbacks.onGamepadDetached( callbacks.userData, m_deviceId );
    }
    else
    {
        for ( UInt32 b=0; b<m_buttonCount; ++b )
            if ( m_reportedButtons[ b ] && GUCEF_NULL != callbacks.onDeviceBooleanOff )
                callbacks.onDeviceBooleanOff( callbacks.userData, m_deviceId, b );
        if ( GUCEF_NULL != callbacks.onDeviceDetached )
            callbacks.onDeviceDetached( callbacks.userData, m_deviceId );
    }
    ForgetReported();
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::Report( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    if ( m_isGamepad )
        ReportGamepad( callbacks, timeInMicroseconds );
    else
        ReportRaw( callbacks );
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::ReportGamepad( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    m_mapping.Apply( m_buttons, m_buttonCount, m_axes, m_axisCount, m_hats, m_hatCount, m_state );
    for ( UInt32 b=0; b<(UInt32)GAMEPADBUTTON_COUNT; ++b )
    {
        const EGamepadButton button = (EGamepadButton) b;
        const bool pressed = m_state.IsButtonPressed( button );
        if ( pressed == m_reportedState.IsButtonPressed( button ) )
            continue;
        m_reportedState.SetButtonPressed( button, pressed );
        if ( GUCEF_NULL != callbacks.onGamepadButton )
            callbacks.onGamepadButton( callbacks.userData, m_deviceId, b, pressed ? 1 : 0, timeInMicroseconds );
    }
    for ( UInt32 a=0; a<(UInt32)GAMEPADAXIS_COUNT; ++a )
    {
        const EGamepadAxis axis = (EGamepadAxis) a;
        const Float32 value = m_state.GetAxis( axis );
        if ( value == m_reportedState.GetAxis( axis ) )
            continue;
        m_reportedState.SetAxis( axis, value );
        if ( GUCEF_NULL != callbacks.onGamepadAxis )
            callbacks.onGamepadAxis( callbacks.userData, m_deviceId, a, value, timeInMicroseconds );
    }
}

/*-------------------------------------------------------------------------*/

void
CRawJoystickReporter::ReportRaw( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    for ( UInt32 b=0; b<m_buttonCount; ++b )
    {
        if ( m_buttons[ b ] == m_reportedButtons[ b ] )
            continue;
        m_reportedButtons[ b ] = m_buttons[ b ];
        if ( m_buttons[ b ] )
        {
            if ( GUCEF_NULL != callbacks.onDeviceBooleanOn )
                callbacks.onDeviceBooleanOn( callbacks.userData, m_deviceId, b );
        }
        else
        {
            if ( GUCEF_NULL != callbacks.onDeviceBooleanOff )
                callbacks.onDeviceBooleanOff( callbacks.userData, m_deviceId, b );
        }
    }

    UInt32 variable = 0;
    for ( UInt32 a=0; a<m_axisCount; ++a, ++variable )
    {
        if ( m_axes[ a ] == m_reportedVariables[ variable ] )
            continue;
        m_reportedVariables[ variable ] = m_axes[ a ];
        if ( GUCEF_NULL != callbacks.onDeviceVarChanged )
            callbacks.onDeviceVarChanged( callbacks.userData, m_deviceId, variable, m_axes[ a ] );
    }
    for ( UInt32 h=0; h<m_hatCount; ++h )
    {
        const UInt32 mask = m_hats[ h ];
        const Float32 x = ( 0 != ( mask & 2 ) ) ? 1.0f : ( ( 0 != ( mask & 8 ) ) ? -1.0f : 0.0f );
        const Float32 y = ( 0 != ( mask & 4 ) ) ? 1.0f : ( ( 0 != ( mask & 1 ) ) ? -1.0f : 0.0f );
        for ( UInt32 c=0; c<2; ++c, ++variable )
        {
            const Float32 value = 0 == c ? x : y;
            if ( value == m_reportedVariables[ variable ] )
                continue;
            m_reportedVariables[ variable ] = value;
            if ( GUCEF_NULL != callbacks.onDeviceVarChanged )
                callbacks.onDeviceVarChanged( callbacks.userData, m_deviceId, variable, value );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::HatMaskFromXY( Int32 x, Int32 y )
{GUCEF_TRACE;

    UInt32 mask = 0;
    if ( y < 0 )
        mask |= 1;
    if ( x > 0 )
        mask |= 2;
    if ( y > 0 )
        mask |= 4;
    if ( x < 0 )
        mask |= 8;
    return mask;
}

/*-------------------------------------------------------------------------*/

UInt32
CRawJoystickReporter::HatMaskFromAngle( Int32 hundredthsOfDegrees )
{GUCEF_TRACE;

    if ( hundredthsOfDegrees < 0 || hundredthsOfDegrees >= 36000 )
        return 0;

    // eight sectors of 45 degrees centred on the directions: up, up right, right, ...
    static const UInt32 masks[ 8 ] = { 1, 1|2, 2, 2|4, 4, 4|8, 8, 8|1 };
    const UInt32 sector = (UInt32) ( ( hundredthsOfDegrees + 2250 ) / 4500 ) % 8;
    return masks[ sector ];
}

/*-------------------------------------------------------------------------*/

Float32
CRawJoystickReporter::NormaliseAxis( Int32 value, Int32 minimum, Int32 maximum )
{GUCEF_TRACE;

    if ( maximum <= minimum )
        return 0.0f;
    const Float32 normalised = 2.0f * (Float32) ( (Float64) value - (Float64) minimum ) / (Float32) ( (Float64) maximum - (Float64) minimum ) - 1.0f;
    return normalised < -1.0f ? -1.0f : ( normalised > 1.0f ? 1.0f : normalised );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
