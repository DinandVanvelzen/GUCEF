/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#include "inputdriverEVDEV_CEvdevControlIndex.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace EVDEV {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevControlIndex::CEvdevControlIndex( void )
    : m_buttonCount( 0 )
    , m_axisCount( 0 )
    , m_hatCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<KEY_CNT; ++i )
        m_buttonIndexOfCode[ i ] = -1;
    for ( UInt32 i=0; i<ABS_CNT; ++i )
        m_axisIndexOfCode[ i ] = -1;
    for ( UInt32 i=0; i<MaximumHatCount; ++i )
        m_hatIndexOfPair[ i ] = -1;
}

/*-------------------------------------------------------------------------*/

void
CEvdevControlIndex::Build( const CEvdevDeviceCapabilities& capabilities )
{GUCEF_TRACE;

    *this = CEvdevControlIndex();

    for ( UInt32 code=BTN_JOYSTICK; code<KEY_CNT && m_buttonCount<MaximumButtonCount; ++code )
        if ( capabilities.HasKey( code ) )
            m_buttonIndexOfCode[ code ] = (Int16) m_buttonCount++;
    for ( UInt32 code=0; code<BTN_JOYSTICK && m_buttonCount<MaximumButtonCount; ++code )
        if ( capabilities.HasKey( code ) )
            m_buttonIndexOfCode[ code ] = (Int16) m_buttonCount++;

    for ( UInt32 code=0; code<ABS_CNT; ++code )
    {
        if ( code >= ABS_HAT0X && code <= ABS_HAT3Y )
            continue;
        if ( capabilities.HasAbs( code ) )
            m_axisIndexOfCode[ code ] = (Int16) m_axisCount++;
    }

    for ( UInt32 pair=0; pair<MaximumHatCount; ++pair )
    {
        const UInt32 code = ABS_HAT0X + 2 * pair;
        if ( capabilities.HasAbs( code ) || capabilities.HasAbs( code + 1 ) )
            m_hatIndexOfPair[ pair ] = (Int32) m_hatCount++;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevControlIndex::GetButtonIndex( const UInt32 code ) const
{GUCEF_TRACE;

    return code < KEY_CNT ? m_buttonIndexOfCode[ code ] : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevControlIndex::GetAxisIndex( const UInt32 code ) const
{GUCEF_TRACE;

    return code < ABS_CNT ? m_axisIndexOfCode[ code ] : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevControlIndex::GetHatIndex( const UInt32 code ) const
{GUCEF_TRACE;

    if ( code < ABS_HAT0X || code > ABS_HAT3Y )
        return -1;
    return m_hatIndexOfPair[ ( code - ABS_HAT0X ) / 2 ];
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevControlIndex::GetButtonCount( void ) const
{GUCEF_TRACE;

    return m_buttonCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevControlIndex::GetAxisCount( void ) const
{GUCEF_TRACE;

    return m_axisCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevControlIndex::GetHatCount( void ) const
{GUCEF_TRACE;

    return m_hatCount;
}

/*-------------------------------------------------------------------------*/

void
CEvdevControlIndex::AddButton( CGamepadMapping& mapping, const UInt32 code, const EGamepadButton button ) const
{GUCEF_TRACE;

    const Int32 index = GetButtonIndex( code );
    if ( index < 0 )
        return;
    CGamepadMappingElement element;
    element.SetTarget( CGamepadMappingElement::TARGETKIND_BUTTON, (UInt32) button, CGamepadMappingElement::RANGE_FULL );
    element.SetSource( CGamepadMappingElement::SOURCEKIND_BUTTON, (UInt32) index, CGamepadMappingElement::RANGE_FULL, false, 0 );
    mapping.AddElement( element );
}

/*-------------------------------------------------------------------------*/

void
CEvdevControlIndex::AddAxis( CGamepadMapping& mapping, const UInt32 code, const EGamepadAxis axis ) const
{GUCEF_TRACE;

    const Int32 index = GetAxisIndex( code );
    if ( index < 0 )
        return;
    CGamepadMappingElement element;
    element.SetTarget( CGamepadMappingElement::TARGETKIND_AXIS, (UInt32) axis, CGamepadMappingElement::RANGE_FULL );
    element.SetSource( CGamepadMappingElement::SOURCEKIND_AXIS, (UInt32) index, CGamepadMappingElement::RANGE_FULL, false, 0 );
    mapping.AddElement( element );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevControlIndex::BuildKernelGamepadMapping( const CEvdevDeviceCapabilities& capabilities, const CString& guid, CGamepadMapping& mapping ) const
{GUCEF_TRACE;

    if ( !capabilities.IsKernelGamepad() )
        return false;

    mapping = CGamepadMapping();
    mapping.SetGuid( guid );
    mapping.SetName( capabilities.GetName().IsNULLOrEmpty() ? CString( "Gamepad" ) : capabilities.GetName() );
    mapping.SetPlatform( "Linux" );

    AddButton( mapping, BTN_SOUTH, GAMEPADBUTTON_FACE_SOUTH );
    AddButton( mapping, BTN_EAST, GAMEPADBUTTON_FACE_EAST );
    AddButton( mapping, BTN_NORTH, GAMEPADBUTTON_FACE_NORTH );
    AddButton( mapping, BTN_WEST, GAMEPADBUTTON_FACE_WEST );
    AddButton( mapping, BTN_TL, GAMEPADBUTTON_SHOULDER_LEFT );
    AddButton( mapping, BTN_TR, GAMEPADBUTTON_SHOULDER_RIGHT );
    AddButton( mapping, BTN_SELECT, GAMEPADBUTTON_BACK );
    AddButton( mapping, BTN_START, GAMEPADBUTTON_START );
    AddButton( mapping, BTN_MODE, GAMEPADBUTTON_GUIDE );
    AddButton( mapping, BTN_THUMBL, GAMEPADBUTTON_STICK_LEFT );
    AddButton( mapping, BTN_THUMBR, GAMEPADBUTTON_STICK_RIGHT );
    AddButton( mapping, BTN_DPAD_UP, GAMEPADBUTTON_DPAD_UP );
    AddButton( mapping, BTN_DPAD_DOWN, GAMEPADBUTTON_DPAD_DOWN );
    AddButton( mapping, BTN_DPAD_LEFT, GAMEPADBUTTON_DPAD_LEFT );
    AddButton( mapping, BTN_DPAD_RIGHT, GAMEPADBUTTON_DPAD_RIGHT );
    #ifdef BTN_GRIPL
    AddButton( mapping, BTN_GRIPR, GAMEPADBUTTON_PADDLE1 );
    AddButton( mapping, BTN_GRIPL, GAMEPADBUTTON_PADDLE2 );
    AddButton( mapping, BTN_GRIPR2, GAMEPADBUTTON_PADDLE3 );
    AddButton( mapping, BTN_GRIPL2, GAMEPADBUTTON_PADDLE4 );
    #endif

    AddAxis( mapping, ABS_X, GAMEPADAXIS_LEFT_X );
    AddAxis( mapping, ABS_Y, GAMEPADAXIS_LEFT_Y );
    AddAxis( mapping, ABS_RX, GAMEPADAXIS_RIGHT_X );
    AddAxis( mapping, ABS_RY, GAMEPADAXIS_RIGHT_Y );

    // analog triggers, else the digital ones as a trigger that is fully pressed or not at all
    if ( capabilities.HasAbs( ABS_Z ) )
        AddAxis( mapping, ABS_Z, GAMEPADAXIS_TRIGGER_LEFT );
    else
    if ( GetButtonIndex( BTN_TL2 ) >= 0 )
    {
        CGamepadMappingElement element;
        element.SetTarget( CGamepadMappingElement::TARGETKIND_AXIS, GAMEPADAXIS_TRIGGER_LEFT, CGamepadMappingElement::RANGE_FULL );
        element.SetSource( CGamepadMappingElement::SOURCEKIND_BUTTON, (UInt32) GetButtonIndex( BTN_TL2 ), CGamepadMappingElement::RANGE_FULL, false, 0 );
        mapping.AddElement( element );
    }
    if ( capabilities.HasAbs( ABS_RZ ) )
        AddAxis( mapping, ABS_RZ, GAMEPADAXIS_TRIGGER_RIGHT );
    else
    if ( GetButtonIndex( BTN_TR2 ) >= 0 )
    {
        CGamepadMappingElement element;
        element.SetTarget( CGamepadMappingElement::TARGETKIND_AXIS, GAMEPADAXIS_TRIGGER_RIGHT, CGamepadMappingElement::RANGE_FULL );
        element.SetSource( CGamepadMappingElement::SOURCEKIND_BUTTON, (UInt32) GetButtonIndex( BTN_TR2 ), CGamepadMappingElement::RANGE_FULL, false, 0 );
        mapping.AddElement( element );
    }

    // the D-pad as the first hat when there are no D-pad buttons
    const Int32 hat = GetHatIndex( ABS_HAT0X );
    if ( hat >= 0 && GetButtonIndex( BTN_DPAD_UP ) < 0 )
    {
        const EGamepadButton buttons[ 4 ] = { GAMEPADBUTTON_DPAD_UP, GAMEPADBUTTON_DPAD_RIGHT, GAMEPADBUTTON_DPAD_DOWN, GAMEPADBUTTON_DPAD_LEFT };
        for ( UInt32 i=0; i<4; ++i )
        {
            CGamepadMappingElement element;
            element.SetTarget( CGamepadMappingElement::TARGETKIND_BUTTON, (UInt32) buttons[ i ], CGamepadMappingElement::RANGE_FULL );
            element.SetSource( CGamepadMappingElement::SOURCEKIND_HAT, (UInt32) hat, CGamepadMappingElement::RANGE_FULL, false, 1u << i );
            mapping.AddElement( element );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
