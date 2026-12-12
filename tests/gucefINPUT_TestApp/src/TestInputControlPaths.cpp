/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestInputControlPaths.h"
#include "TestInputSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInputControlPathTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.ControlPaths" );

    GUCEF_TESTFW_TESTCASE( "ControlPath: keys, case, and the canonical form" )
    try
    {
        INPUT::CInputControlPath w( "keyboard/W" );
        ASSERT_TRUE( w.IsValid() );
        ASSERT_TRUE( "keyboard/w" == w.GetPath() );
        ASSERT_TRUE( "keyboard" == w.GetDevice() );
        ASSERT_TRUE( "w" == w.GetControl() );
        ASSERT_TRUE( 1 == w.GetValueDimension() );
        ASSERT_TRUE( w.IsKnownControl() );
        ASSERT_FALSE( w.IsDeltaControl() );
        ASSERT_FALSE( w.IsComponent() );

        ASSERT_TRUE( "keyboard/leftShift" == INPUT::CInputControlPath( "KEYBOARD/LEFTSHIFT" ).GetPath() );
        ASSERT_TRUE( INPUT::CInputControlPath( "keyboard/space" ) == INPUT::CInputControlPath( "keyboard/Space" ) );
        ASSERT_TRUE( INPUT::CInputControlPath( "keyboard/a" ) < INPUT::CInputControlPath( "keyboard/b" ) );
        ASSERT_TRUE( "keyboard/enter" == INPUT::CInputControlPath( "keyboard/return" ).GetPath() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlPath: dimensions, components and delta controls" )
    try
    {
        INPUT::CInputControlPath delta( "mouse/delta" );
        ASSERT_TRUE( 2 == delta.GetValueDimension() && delta.IsDeltaControl() && !delta.IsComponent() );

        INPUT::CInputControlPath deltaX( "mouse/delta/x" );
        ASSERT_TRUE( deltaX.IsComponent() && INPUT::INPUTCONTROLCOMPONENT_X == deltaX.GetComponent() );
        ASSERT_TRUE( 1 == deltaX.GetValueDimension() && 2 == deltaX.GetBaseValueDimension() );
        ASSERT_TRUE( deltaX.IsDeltaControl() );
        ASSERT_TRUE( delta == deltaX.GetBasePath() );

        // the names of the Unity layouts and of the older spelling both reach the same control
        ASSERT_TRUE( "mouse/delta/x" == INPUT::CInputControlPath( "mouse/x" ).GetPath() );
        ASSERT_TRUE( "mouse/delta/y" == INPUT::CInputControlPath( "mouse/y" ).GetPath() );
        ASSERT_TRUE( "mouse/scroll/y" == INPUT::CInputControlPath( "mouse/wheel" ).GetPath() );
        ASSERT_TRUE( 2 == INPUT::CInputControlPath( "mouse/scroll" ).GetValueDimension() );
        ASSERT_TRUE( 2 == INPUT::CInputControlPath( "mouse/position" ).GetValueDimension() );
        ASSERT_FALSE( INPUT::CInputControlPath( "mouse/position" ).IsDeltaControl() );

        INPUT::CInputControlPath stickUp( "Gamepad/LeftStick/UP" );
        ASSERT_TRUE( "gamepad/leftStick/up" == stickUp.GetPath() );
        ASSERT_TRUE( INPUT::INPUTCONTROLCOMPONENT_UP == stickUp.GetComponent() && 2 == stickUp.GetBaseValueDimension() );
        ASSERT_TRUE( 2 == INPUT::CInputControlPath( "gamepad/dpad" ).GetValueDimension() );
        ASSERT_TRUE( 1 == INPUT::CInputControlPath( "gamepad/leftTrigger" ).GetValueDimension() );

        ASSERT_TRUE( 2 == INPUT::CInputControlPath( "touch/0/position" ).GetValueDimension() );
        ASSERT_TRUE( INPUT::CInputControlPath( "touch/1/delta" ).IsDeltaControl() );
        ASSERT_TRUE( 2 == INPUT::CInputControlPath( "xr/right/thumbstick" ).GetValueDimension() );
        ASSERT_TRUE( 1 == INPUT::CInputControlPath( "xr/right/trigger" ).GetValueDimension() );
        ASSERT_TRUE( 3 == INPUT::CInputControlPath( "sensor/accelerometer" ).GetValueDimension() );
        INPUT::CInputControlPath accelerometerZ( "sensor/accelerometer/z" );
        ASSERT_TRUE( INPUT::INPUTCONTROLCOMPONENT_Z == accelerometerZ.GetComponent() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlPath: aliases, unknown controls and invalid text" )
    try
    {
        ASSERT_TRUE( "mouse/leftButton" == INPUT::CInputControlPath( "mouse/left" ).GetPath() );
        ASSERT_TRUE( "mouse/backButton" == INPUT::CInputControlPath( "mouse/back" ).GetPath() );
        ASSERT_TRUE( "gamepad/buttonSouth" == INPUT::CInputControlPath( "gamepad/a" ).GetPath() );
        ASSERT_TRUE( "gamepad/buttonNorth" == INPUT::CInputControlPath( "gamepad/Y" ).GetPath() );
        ASSERT_TRUE( "gamepad/select" == INPUT::CInputControlPath( "gamepad/back" ).GetPath() );

        // controls of other devices are kept as they are written
        INPUT::CInputControlPath other( "unreal/Gamepad_Special_Left" );
        ASSERT_TRUE( other.IsValid() && !other.IsKnownControl() );
        ASSERT_TRUE( "unreal/Gamepad_Special_Left" == other.GetPath() );
        ASSERT_TRUE( 1 == other.GetValueDimension() );

        ASSERT_FALSE( INPUT::CInputControlPath( "" ).IsValid() );
        ASSERT_FALSE( INPUT::CInputControlPath( "keyboard" ).IsValid() );
        ASSERT_FALSE( INPUT::CInputControlPath( "//" ).IsValid() );
        INPUT::CInputControlPath again( "keyboard/w" );
        ASSERT_FALSE( again.Parse( "" ) );
        ASSERT_FALSE( again.IsValid() );

        // x on a one dimensional control is no component
        ASSERT_FALSE( INPUT::CInputControlPath( "keyboard/leftShift" ).IsComponent() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlPath: key codes and mouse buttons convert both ways" )
    try
    {
        UInt32 converted = 0;
        for ( UInt32 code = INPUT::KEYCODE_UNASSIGNED + 1; code < INPUT::KEYCODE_MAX; ++code )
        {
            INPUT::CInputControlPath path;
            if ( !INPUT::CInputControlPath::FromKeyCode( (INPUT::KeyCode) code, path ) )
                continue;
            ++converted;
            ASSERT_TRUE( path.IsValid() && "keyboard" == path.GetDevice() );

            INPUT::KeyCode back = INPUT::KEYCODE_UNASSIGNED;
            ASSERT_TRUE( path.ToKeyCode( back ) );
            INPUT::CInputControlPath backPath;
            ASSERT_TRUE( INPUT::CInputControlPath::FromKeyCode( back, backPath ) );
            ASSERT_TRUE( path == backPath );
        }
        ASSERT_TRUE( converted > 90 );

        INPUT::CInputControlPath space;
        ASSERT_TRUE( INPUT::CInputControlPath::FromKeyCode( INPUT::KEYCODE_SPACE, space ) );
        ASSERT_TRUE( "keyboard/space" == space.GetPath() );
        INPUT::KeyCode code = INPUT::KEYCODE_UNASSIGNED;
        ASSERT_TRUE( INPUT::CInputControlPath( "keyboard/upArrow" ).ToKeyCode( code ) && INPUT::KEYCODE_UP == code );
        ASSERT_FALSE( INPUT::CInputControlPath( "mouse/leftButton" ).ToKeyCode( code ) );
        ASSERT_FALSE( INPUT::CInputControlPath( "keyboard/noSuchKey" ).ToKeyCode( code ) );
        INPUT::CInputControlPath none;
        ASSERT_FALSE( INPUT::CInputControlPath::FromKeyCode( INPUT::KEYCODE_UNASSIGNED, none ) );

        ASSERT_TRUE( "mouse/leftButton" == INPUT::CInputControlPath::FromMouseButton( 0 ).GetPath() );
        ASSERT_TRUE( "mouse/rightButton" == INPUT::CInputControlPath::FromMouseButton( 1 ).GetPath() );
        ASSERT_TRUE( "mouse/middleButton" == INPUT::CInputControlPath::FromMouseButton( 2 ).GetPath() );
        ASSERT_TRUE( "mouse/backButton" == INPUT::CInputControlPath::FromMouseButton( 3 ).GetPath() );
        ASSERT_TRUE( "mouse/forwardButton" == INPUT::CInputControlPath::FromMouseButton( 4 ).GetPath() );
        ASSERT_TRUE( INPUT::CInputControlPath::FromMouseButton( 7 ).IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GamepadLayout: the default layout maps buttons and ranges to the standard gamepad" )
    try
    {
        const INPUT::CGamepadLayout layout = INPUT::CGamepadLayout::CreateDefault();
        INPUT::TGamepadControl control = INPUT::GAMEPADCONTROL_NONE;
        ASSERT_TRUE( layout.MapButton( 0, control ) && INPUT::GAMEPADCONTROL_BUTTON_SOUTH == control );
        ASSERT_TRUE( layout.MapButton( 7, control ) && INPUT::GAMEPADCONTROL_START == control );
        ASSERT_TRUE( layout.MapButton( 13, control ) && INPUT::GAMEPADCONTROL_DPAD_RIGHT == control );
        ASSERT_FALSE( layout.MapButton( 14, control ) );

        Float32 value = 0.0f;
        // the stick reports y growing downwards: the lowest raw value is full up
        ASSERT_TRUE( layout.MapAxis( 1, -32768.0f, control, value ) );
        ASSERT_TRUE( INPUT::GAMEPADCONTROL_LEFT_STICK_Y == control && Near( 1.0f, value ) );
        ASSERT_TRUE( layout.MapAxis( 1, 32767.0f, control, value ) && Near( -1.0f, value ) );
        ASSERT_TRUE( layout.MapAxis( 0, 32767.0f, control, value ) && INPUT::GAMEPADCONTROL_LEFT_STICK_X == control && Near( 1.0f, value ) );
        ASSERT_TRUE( layout.MapAxis( 0, 0.0f, control, value ) && Near( 0.0f, value, 0.001f ) );
        // triggers go from 0 to 1
        ASSERT_TRUE( layout.MapAxis( 4, 0.0f, control, value ) && INPUT::GAMEPADCONTROL_LEFT_TRIGGER == control && Near( 0.0f, value ) );
        ASSERT_TRUE( layout.MapAxis( 5, 32767.0f, control, value ) && INPUT::GAMEPADCONTROL_RIGHT_TRIGGER == control && Near( 1.0f, value ) );
        // outside of the raw range is clamped
        ASSERT_TRUE( layout.MapAxis( 5, 99999.0f, control, value ) && Near( 1.0f, value ) );
        ASSERT_FALSE( layout.MapAxis( 6, 0.0f, control, value ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GamepadLayout: custom layouts and the names and paths of the controls" )
    try
    {
        INPUT::CGamepadLayout layout;
        layout.SetButtonMapping( 3, INPUT::GAMEPADCONTROL_START );
        layout.SetAxisMapping( 9, INPUT::GAMEPADCONTROL_RIGHT_STICK_X, 0.0f, 255.0f, false );
        INPUT::TGamepadControl control = INPUT::GAMEPADCONTROL_NONE;
        ASSERT_TRUE( layout.MapButton( 3, control ) && INPUT::GAMEPADCONTROL_START == control );
        Float32 value = 0.0f;
        ASSERT_TRUE( layout.MapAxis( 9, 255.0f, control, value ) && Near( 1.0f, value ) );
        ASSERT_TRUE( layout.MapAxis( 9, 0.0f, control, value ) && Near( -1.0f, value ) );
        layout.SetButtonMapping( 3, INPUT::GAMEPADCONTROL_NONE );
        ASSERT_FALSE( layout.MapButton( 3, control ) );
        layout.Clear();
        ASSERT_TRUE( layout.GetAxisMap().empty() && layout.GetButtonMap().empty() );

        for ( UInt32 i = INPUT::GAMEPADCONTROL_NONE + 1; i < INPUT::GAMEPADCONTROL_COUNT; ++i )
        {
            const INPUT::TGamepadControl c = (INPUT::TGamepadControl) i;
            const INPUT::CInputControlPath path = INPUT::CGamepadLayout::GetControlPath( c );
            ASSERT_TRUE( path.IsValid() && "gamepad" == path.GetDevice() );
            ASSERT_TRUE( path.GetPath() == INPUT::CInputControlPath( path.GetPath() ).GetPath() );
            ASSERT_TRUE( c == INPUT::CGamepadLayout::GetControlByName( INPUT::CGamepadLayout::GetControlName( c ) ) );
        }
        ASSERT_TRUE( "gamepad/leftStick/x" == INPUT::CGamepadLayout::GetControlPath( INPUT::GAMEPADCONTROL_LEFT_STICK_X ).GetPath() );
        ASSERT_TRUE( "gamepad/dpad/up" == INPUT::CGamepadLayout::GetControlPath( INPUT::GAMEPADCONTROL_DPAD_UP ).GetPath() );
        ASSERT_FALSE( INPUT::CGamepadLayout::GetControlPath( INPUT::GAMEPADCONTROL_NONE ).IsValid() );
        ASSERT_TRUE( INPUT::GAMEPADCONTROL_NONE == INPUT::CGamepadLayout::GetControlByName( "noSuchControl" ) );
        ASSERT_TRUE( INPUT::CGamepadLayout::IsTriggerControl( INPUT::GAMEPADCONTROL_LEFT_TRIGGER ) && !INPUT::CGamepadLayout::IsTriggerControl( INPUT::GAMEPADCONTROL_LEFT_STICK_X ) );
        ASSERT_TRUE( INPUT::CGamepadLayout::IsAnalogControl( INPUT::GAMEPADCONTROL_RIGHT_STICK_Y ) && !INPUT::CGamepadLayout::IsAnalogControl( INPUT::GAMEPADCONTROL_START ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformInputControlPathTests( void )
{
    GUCEF::PerformInputControlPathTests();
}
