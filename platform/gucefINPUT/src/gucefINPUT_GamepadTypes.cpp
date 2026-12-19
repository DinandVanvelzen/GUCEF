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

#include "gucefINPUT_GamepadTypes.h"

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

namespace {

const char* const GamepadButtonNames[ GAMEPADBUTTON_COUNT ] =
{
    "FaceSouth", "FaceEast", "FaceWest", "FaceNorth", "ShoulderLeft", "ShoulderRight", "TriggerLeft", "TriggerRight",
    "StickLeft", "StickRight", "DPadUp", "DPadDown", "DPadLeft", "DPadRight", "Back", "Start", "Guide", "Misc1",
    "Paddle1", "Paddle2", "Paddle3", "Paddle4"
};

const char* const GamepadAxisNames[ GAMEPADAXIS_COUNT ] =
{
    "LeftX", "LeftY", "RightX", "RightY", "TriggerLeft", "TriggerRight"
};

const char* const GamepadStickNames[ GAMEPADSTICK_COUNT ] =
{
    "Left", "Right"
};

const char* const GamepadFamilyNames[ GAMEPADFAMILY_COUNT ] =
{
    "generic", "xbox-style", "playstation-style", "nintendo-style", "handheld-pc", "virtual-steam"
};

/*-------------------------------------------------------------------------*/

bool
FindName( const char* const* names, UInt32 count, const CString& name, UInt32& index )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        if ( name.Equals( names[ i ], false ) )
        {
            index = i;
            return true;
        }
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
GamepadButtonToString( EGamepadButton button )
{GUCEF_TRACE;

    if ( (UInt32) button < (UInt32) GAMEPADBUTTON_COUNT )
        return GamepadButtonNames[ button ];
    return "";
}

/*-------------------------------------------------------------------------*/

bool
StringToGamepadButton( const CString& name, EGamepadButton& button )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( GamepadButtonNames, GAMEPADBUTTON_COUNT, name, index ) )
        return false;
    button = (EGamepadButton) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
GamepadAxisToString( EGamepadAxis axis )
{GUCEF_TRACE;

    if ( (UInt32) axis < (UInt32) GAMEPADAXIS_COUNT )
        return GamepadAxisNames[ axis ];
    return "";
}

/*-------------------------------------------------------------------------*/

bool
StringToGamepadAxis( const CString& name, EGamepadAxis& axis )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( GamepadAxisNames, GAMEPADAXIS_COUNT, name, index ) )
        return false;
    axis = (EGamepadAxis) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
GamepadStickToString( EGamepadStick stick )
{GUCEF_TRACE;

    if ( (UInt32) stick < (UInt32) GAMEPADSTICK_COUNT )
        return GamepadStickNames[ stick ];
    return "";
}

/*-------------------------------------------------------------------------*/

bool
StringToGamepadStick( const CString& name, EGamepadStick& stick )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( GamepadStickNames, GAMEPADSTICK_COUNT, name, index ) )
        return false;
    stick = (EGamepadStick) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
GamepadFamilyToString( EGamepadFamily family )
{GUCEF_TRACE;

    if ( (UInt32) family < (UInt32) GAMEPADFAMILY_COUNT )
        return GamepadFamilyNames[ family ];
    return GamepadFamilyNames[ GAMEPADFAMILY_GENERIC ];
}

/*-------------------------------------------------------------------------*/

bool
StringToGamepadFamily( const CString& name, EGamepadFamily& family )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( GamepadFamilyNames, GAMEPADFAMILY_COUNT, name, index ) )
        return false;
    family = (EGamepadFamily) index;
    return true;
}

/*-------------------------------------------------------------------------*/

void
GetGamepadStickAxes( EGamepadStick stick, EGamepadAxis& xAxis, EGamepadAxis& yAxis )
{GUCEF_TRACE;

    if ( GAMEPADSTICK_RIGHT == stick )
    {
        xAxis = GAMEPADAXIS_RIGHT_X;
        yAxis = GAMEPADAXIS_RIGHT_Y;
    }
    else
    {
        xAxis = GAMEPADAXIS_LEFT_X;
        yAxis = GAMEPADAXIS_LEFT_Y;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsGamepadTriggerAxis( EGamepadAxis axis )
{GUCEF_TRACE;

    return GAMEPADAXIS_TRIGGER_LEFT == axis || GAMEPADAXIS_TRIGGER_RIGHT == axis;
}

/*-------------------------------------------------------------------------*/

EGamepadFamily
GetGamepadFamilyOfVendor( UInt16 vendorId )
{GUCEF_TRACE;

    switch ( vendorId )
    {
        case 0x045E : return GAMEPADFAMILY_XBOX_STYLE;          // Microsoft
        case 0x054C : return GAMEPADFAMILY_PLAYSTATION_STYLE;   // Sony
        case 0x057E : return GAMEPADFAMILY_NINTENDO_STYLE;      // Nintendo
        case 0x28DE : return GAMEPADFAMILY_VIRTUAL_STEAM;       // Valve
        default : return GAMEPADFAMILY_GENERIC;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
