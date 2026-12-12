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

#include "gucefINPUT_CGamepadLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Indexed by TGamepadControl: the path of the control */
const char* const g_controlPaths[] =
{
    "",
    "gamepad/buttonSouth", "gamepad/buttonEast", "gamepad/buttonWest", "gamepad/buttonNorth",
    "gamepad/leftShoulder", "gamepad/rightShoulder", "gamepad/leftStickPress", "gamepad/rightStickPress",
    "gamepad/select", "gamepad/start",
    "gamepad/dpad/up", "gamepad/dpad/down", "gamepad/dpad/left", "gamepad/dpad/right",
    "gamepad/leftTrigger", "gamepad/rightTrigger",
    "gamepad/leftStick/x", "gamepad/leftStick/y", "gamepad/rightStick/x", "gamepad/rightStick/y"
};

/** Indexed by TGamepadControl: the name of the control */
const char* const g_controlNames[] =
{
    "",
    "buttonSouth", "buttonEast", "buttonWest", "buttonNorth",
    "leftShoulder", "rightShoulder", "leftStickPress", "rightStickPress",
    "select", "start",
    "dpadUp", "dpadDown", "dpadLeft", "dpadRight",
    "leftTrigger", "rightTrigger",
    "leftStickX", "leftStickY", "rightStickX", "rightStickY"
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadLayout::SAxisMapping::SAxisMapping( void )
    : control( GAMEPADCONTROL_NONE )
    , rawMin( -32768.0f )
    , rawMax( 32767.0f )
    , invert( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGamepadLayout::CGamepadLayout( void )
    : m_buttons()
    , m_axes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGamepadLayout
CGamepadLayout::CreateDefault( void )
{GUCEF_TRACE;

    CGamepadLayout layout;

    static const TGamepadControl buttons[] =
    {
        GAMEPADCONTROL_BUTTON_SOUTH, GAMEPADCONTROL_BUTTON_EAST, GAMEPADCONTROL_BUTTON_WEST, GAMEPADCONTROL_BUTTON_NORTH,
        GAMEPADCONTROL_LEFT_SHOULDER, GAMEPADCONTROL_RIGHT_SHOULDER, GAMEPADCONTROL_SELECT, GAMEPADCONTROL_START,
        GAMEPADCONTROL_LEFT_STICK_PRESS, GAMEPADCONTROL_RIGHT_STICK_PRESS,
        GAMEPADCONTROL_DPAD_UP, GAMEPADCONTROL_DPAD_DOWN, GAMEPADCONTROL_DPAD_LEFT, GAMEPADCONTROL_DPAD_RIGHT
    };
    for ( UInt32 i=0; i<sizeof( buttons ) / sizeof( TGamepadControl ); ++i )
        layout.SetButtonMapping( i, buttons[ i ] );

    // stick y reports growing downwards, the control grows upwards
    layout.SetAxisMapping( 0, GAMEPADCONTROL_LEFT_STICK_X, -32768.0f, 32767.0f, false );
    layout.SetAxisMapping( 1, GAMEPADCONTROL_LEFT_STICK_Y, -32768.0f, 32767.0f, true );
    layout.SetAxisMapping( 2, GAMEPADCONTROL_RIGHT_STICK_X, -32768.0f, 32767.0f, false );
    layout.SetAxisMapping( 3, GAMEPADCONTROL_RIGHT_STICK_Y, -32768.0f, 32767.0f, true );
    layout.SetAxisMapping( 4, GAMEPADCONTROL_LEFT_TRIGGER, 0.0f, 32767.0f, false );
    layout.SetAxisMapping( 5, GAMEPADCONTROL_RIGHT_TRIGGER, 0.0f, 32767.0f, false );
    return layout;
}

/*-------------------------------------------------------------------------*/

void
CGamepadLayout::Clear( void )
{GUCEF_TRACE;

    m_buttons.clear();
    m_axes.clear();
}

/*-------------------------------------------------------------------------*/

void
CGamepadLayout::SetButtonMapping( const UInt32 buttonIndex, const TGamepadControl control )
{GUCEF_TRACE;

    if ( GAMEPADCONTROL_NONE == control )
        m_buttons.erase( buttonIndex );
    else
        m_buttons[ buttonIndex ] = control;
}

/*-------------------------------------------------------------------------*/

void
CGamepadLayout::SetAxisMapping( const UInt32 axisIndex, const TGamepadControl control, const Float32 rawMin, const Float32 rawMax, const bool invert )
{GUCEF_TRACE;

    if ( GAMEPADCONTROL_NONE == control )
    {
        m_axes.erase( axisIndex );
        return;
    }
    SAxisMapping& mapping = m_axes[ axisIndex ];
    mapping.control = control;
    mapping.rawMin = rawMin;
    mapping.rawMax = rawMax;
    mapping.invert = invert;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadLayout::MapButton( const UInt32 buttonIndex, TGamepadControl& control ) const
{GUCEF_TRACE;

    TButtonMap::const_iterator i = m_buttons.find( buttonIndex );
    if ( i == m_buttons.end() )
        return false;
    control = i->second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadLayout::MapAxis( const UInt32 axisIndex, const Float32 rawValue, TGamepadControl& control, Float32& value ) const
{GUCEF_TRACE;

    TAxisMap::const_iterator i = m_axes.find( axisIndex );
    if ( i == m_axes.end() )
        return false;

    const SAxisMapping& mapping = i->second;
    control = mapping.control;
    const Float32 range = mapping.rawMax - mapping.rawMin;
    Float32 unit = range != 0.0f ? ( rawValue - mapping.rawMin ) / range : 0.0f;
    if ( unit < 0.0f ) unit = 0.0f;
    if ( unit > 1.0f ) unit = 1.0f;
    if ( mapping.invert )
        unit = 1.0f - unit;
    value = IsTriggerControl( control ) ? unit : unit * 2.0f - 1.0f;
    return true;
}

/*-------------------------------------------------------------------------*/

const CGamepadLayout::TButtonMap&
CGamepadLayout::GetButtonMap( void ) const
{GUCEF_TRACE;

    return m_buttons;
}

/*-------------------------------------------------------------------------*/

const CGamepadLayout::TAxisMap&
CGamepadLayout::GetAxisMap( void ) const
{GUCEF_TRACE;

    return m_axes;
}

/*-------------------------------------------------------------------------*/

CInputControlPath
CGamepadLayout::GetControlPath( const TGamepadControl control )
{GUCEF_TRACE;

    if ( control <= GAMEPADCONTROL_NONE || control >= GAMEPADCONTROL_COUNT )
        return CInputControlPath();
    return CInputControlPath( g_controlPaths[ control ] );
}

/*-------------------------------------------------------------------------*/

CString
CGamepadLayout::GetControlName( const TGamepadControl control )
{GUCEF_TRACE;

    if ( control <= GAMEPADCONTROL_NONE || control >= GAMEPADCONTROL_COUNT )
        return CString::Empty;
    return g_controlNames[ control ];
}

/*-------------------------------------------------------------------------*/

TGamepadControl
CGamepadLayout::GetControlByName( const CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=GAMEPADCONTROL_NONE+1; i<GAMEPADCONTROL_COUNT; ++i )
        if ( name == g_controlNames[ i ] )
            return (TGamepadControl) i;
    return GAMEPADCONTROL_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadLayout::IsAnalogControl( const TGamepadControl control )
{GUCEF_TRACE;

    return control >= GAMEPADCONTROL_LEFT_TRIGGER && control < GAMEPADCONTROL_COUNT;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadLayout::IsTriggerControl( const TGamepadControl control )
{GUCEF_TRACE;

    return GAMEPADCONTROL_LEFT_TRIGGER == control || GAMEPADCONTROL_RIGHT_TRIGGER == control;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
