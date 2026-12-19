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

#include "TestInputControllerBridge.h"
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

static INPUT::CInputControlPath
Path( const char* text )
{
    return INPUT::CInputControlPath( text );
}

/*-------------------------------------------------------------------------*/

/** Keeps the controls a bridge reports as used */
class CTestControlListener : public INPUT::CIInputControlListener
{
    public:

    virtual void OnInputControlUsed( const INPUT::CInputControlPath& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        used.push_back( control.GetPath() );
    }

    GUCEF::vector< CORE::CString > used;
};

/*-------------------------------------------------------------------------*/

void
PerformInputControllerBridgeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.ControllerBridge" );

    const Int32 mouseId = 9101;
    const Int32 secondMouseId = 9103;
    const Int32 keyboardId = 9102;
    const Int32 secondKeyboardId = 9104;

    INPUT::CInputController& controller = INPUT::CInputGlobal::Instance()->GetInputController();

    GUCEF_TESTFW_TESTCASE( "Keyboard: keys of an attached keyboard set and clear their controls" )
    try
    {
        CTestInputDriver driver;
        driver.Keyboard( keyboardId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        ASSERT_FALSE( bridge.IsAttached() );
        bridge.Attach();
        ASSERT_TRUE( bridge.IsAttached() );

        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/s" ) ).GetX() ) );
        driver.Key( keyboardId, INPUT::KEYCODE_W, false );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );

        // the bridge drives actions: a key press is a trigger of an action that is mapped to it
        evaluator.AddAction( INPUT::CInputActionDefinition( "Jump" ) );
        INPUT::CInputMappingContext context( "Character" );
        context.AddMapping( "Jump", Path( "keyboard/space" ) );
        evaluator.AddContext( context );
        driver.Key( keyboardId, INPUT::KEYCODE_SPACE, true );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );
        driver.Key( keyboardId, INPUT::KEYCODE_SPACE, false );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );

        bridge.Detach();
        ASSERT_FALSE( bridge.IsAttached() );
        driver.NoKeyboard( keyboardId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keyboard: a key stays down while any keyboard holds it" )
    try
    {
        CTestInputDriver driver;
        driver.Keyboard( keyboardId );
        driver.Keyboard( secondKeyboardId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();

        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        driver.Key( secondKeyboardId, INPUT::KEYCODE_W, true );
        driver.Key( keyboardId, INPUT::KEYCODE_W, false );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );
        driver.Key( secondKeyboardId, INPUT::KEYCODE_W, false );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );

        // a keyboard that goes away lets go of what it held, the other keyboard keeps what it holds
        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        driver.Key( secondKeyboardId, INPUT::KEYCODE_A, true );
        driver.NoKeyboard( keyboardId );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "keyboard/a" ) ).GetX() ) );

        bridge.Detach();
        driver.NoKeyboard( secondKeyboardId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keyboard: a keyboard that is attached after the bridge is followed too" )
    try
    {
        CTestInputDriver driver;
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();

        driver.Keyboard( keyboardId );
        driver.Key( keyboardId, INPUT::KEYCODE_D, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "keyboard/d" ) ).GetX() ) );

        bridge.Detach();
        driver.NoKeyboard( keyboardId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Detach: what is held is let go and later input is not followed" )
    try
    {
        CTestInputDriver driver;
        driver.Keyboard( keyboardId );
        driver.Mouse( mouseId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();
        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        driver.Button( mouseId, 0, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );

        bridge.Detach();
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/w" ) ).GetX() ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );
        driver.Key( keyboardId, INPUT::KEYCODE_S, true );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "keyboard/s" ) ).GetX() ) );
        driver.Key( keyboardId, INPUT::KEYCODE_S, false );

        // attaching again follows again
        bridge.Attach();
        driver.Key( keyboardId, INPUT::KEYCODE_S, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "keyboard/s" ) ).GetX() ) );

        bridge.Detach();
        driver.NoKeyboard( keyboardId );
        driver.NoMouse( mouseId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mouse: buttons, the move delta with y pointing up, the position and the wheels" )
    try
    {
        CTestInputDriver driver;
        driver.Mouse( mouseId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();

        driver.Button( mouseId, 0, true );
        driver.Button( mouseId, 1, true );
        driver.Button( mouseId, 2, true );
        driver.Button( mouseId, 7, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/rightButton" ) ).GetX() ) );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/middleButton" ) ).GetX() ) );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/button7" ) ).GetX() ) );
        driver.Button( mouseId, 0, false );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );

        // the delta is what moved since the last update, the screen y goes down and the control y goes up
        driver.Move( mouseId, 100, 100 );
        evaluator.Update( 0.1 );
        driver.Move( mouseId, 110, 95 );
        driver.Move( mouseId, 112, 90 );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/delta" ) ), 12.0f, 10.0f ) );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/position" ) ), 112.0f, 90.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/delta" ) ), 0.0f, 0.0f ) );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/position" ) ), 112.0f, 90.0f ) );

        // the wheels add up in the scroll control until the next update
        driver.Wheel( mouseId, INPUT::CMouse::MOUSEVARIABLE_WHEEL, 1, 1 );
        driver.Wheel( mouseId, INPUT::CMouse::MOUSEVARIABLE_WHEEL, 3, 2 );
        driver.Wheel( mouseId, INPUT::CMouse::MOUSEVARIABLE_HORIZONTAL_WHEEL, -1, -1 );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/scroll" ) ), -1.0f, 3.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "mouse/scroll" ) ), 0.0f, 0.0f ) );

        bridge.Detach();
        driver.NoMouse( mouseId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mouse: a button is down while any mouse holds it" )
    try
    {
        CTestInputDriver driver;
        driver.Mouse( mouseId );
        driver.Mouse( secondMouseId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();

        driver.Button( mouseId, 0, true );
        driver.Button( secondMouseId, 0, true );
        driver.Button( mouseId, 0, false );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );
        driver.NoMouse( secondMouseId );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "mouse/leftButton" ) ).GetX() ) );

        bridge.Detach();
        driver.NoMouse( mouseId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gamepad: a layout maps the buttons and variables of a device type" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );

        INPUT::CGamepadLayout layout;
        layout.SetButtonMapping( 3, INPUT::GAMEPADCONTROL_BUTTON_SOUTH );
        layout.SetButtonMapping( 5, INPUT::GAMEPADCONTROL_DPAD_UP );
        // raw range 0 to 255 with 128 as center and y pointing down on the device
        layout.SetAxisMapping( 0, INPUT::GAMEPADCONTROL_LEFT_STICK_X, 0.0f, 255.0f, false );
        layout.SetAxisMapping( 1, INPUT::GAMEPADCONTROL_LEFT_STICK_Y, 0.0f, 255.0f, true );
        layout.SetAxisMapping( 2, INPUT::GAMEPADCONTROL_RIGHT_TRIGGER, 0.0f, 255.0f, false );
        bridge.SetGamepadLayout( "TestPad", layout );

        bridge.OnDeviceButton( "TestPad", 1, 3, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/buttonSouth" ) ).GetX() ) );
        bridge.OnDeviceButton( "TestPad", 1, 5, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/dpad/up" ) ).GetX() ) );
        // a button that is not in the layout does nothing
        bridge.OnDeviceButton( "TestPad", 1, 9, true );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "gamepad/buttonEast" ) ).GetX() ) );
        bridge.OnDeviceButton( "TestPad", 1, 3, false );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "gamepad/buttonSouth" ) ).GetX() ) );

        bridge.OnDeviceVariable( "TestPad", 1, 0, 255.0f );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/leftStick/x" ) ).GetX() ) );
        bridge.OnDeviceVariable( "TestPad", 1, 0, 0.0f );
        ASSERT_TRUE( Near( -1.0f, evaluator.GetControlValue( Path( "gamepad/leftStick/x" ) ).GetX() ) );
        bridge.OnDeviceVariable( "TestPad", 1, 1, 0.0f );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/leftStick/y" ) ).GetX() ) );
        bridge.OnDeviceVariable( "TestPad", 1, 2, 255.0f );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/rightTrigger" ) ).GetX() ) );
        bridge.OnDeviceVariable( "TestPad", 1, 2, 0.0f );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "gamepad/rightTrigger" ) ).GetX() ) );
        // a variable that is not in the layout does nothing
        bridge.OnDeviceVariable( "TestPad", 1, 7, 255.0f );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "gamepad/rightStick" ) ), 0.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gamepad: a device type without a layout uses the default layout, which can be replaced" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );

        INPUT::CGamepadLayout defaults = INPUT::CGamepadLayout::CreateDefault();
        ASSERT_TRUE( bridge.GetGamepadLayout( "NoLayoutPad" ).GetButtonMap().size() == defaults.GetButtonMap().size() );
        ASSERT_TRUE( bridge.GetGamepadLayout( "NoLayoutPad" ).GetAxisMap().size() == defaults.GetAxisMap().size() );
        ASSERT_TRUE( defaults.GetButtonMap().size() > 0 && defaults.GetAxisMap().size() > 0 );

        // the first button of the default layout drives the control the layout maps it to
        INPUT::TGamepadControl control = INPUT::GAMEPADCONTROL_NONE;
        ASSERT_TRUE( defaults.MapButton( defaults.GetButtonMap().begin()->first, control ) );
        bridge.OnDeviceButton( "NoLayoutPad", 4, defaults.GetButtonMap().begin()->first, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( INPUT::CGamepadLayout::GetControlPath( control ) ).GetX() ) );

        // the default is replaced when the layout is set without a type name
        INPUT::CGamepadLayout replaced;
        replaced.SetButtonMapping( 40, INPUT::GAMEPADCONTROL_START );
        bridge.SetGamepadLayout( "", replaced );
        ASSERT_TRUE( 1 == bridge.GetGamepadLayout( "NoLayoutPad" ).GetButtonMap().size() );
        bridge.OnDeviceButton( "NoLayoutPad", 4, 40, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/start" ) ).GetX() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gamepad: a button is down while any device of the type holds it, and detaching lets go" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        INPUT::CGamepadLayout layout;
        layout.SetButtonMapping( 0, INPUT::GAMEPADCONTROL_BUTTON_SOUTH );
        bridge.SetGamepadLayout( "TestPad", layout );
        bridge.Attach();

        bridge.OnDeviceButton( "TestPad", 1, 0, true );
        bridge.OnDeviceButton( "TestPad", 2, 0, true );
        bridge.OnDeviceButton( "TestPad", 1, 0, false );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/buttonSouth" ) ).GetX() ) );
        bridge.OnDeviceButton( "TestPad", 2, 0, false );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "gamepad/buttonSouth" ) ).GetX() ) );

        bridge.OnDeviceButton( "TestPad", 1, 0, true );
        bridge.Detach();
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "gamepad/buttonSouth" ) ).GetX() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Listener: a control is reported once per use, from a key or a button of a generic device" )
    try
    {
        CTestInputDriver driver;
        driver.Keyboard( keyboardId );
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        CTestControlListener listener;
        ASSERT_TRUE( GUCEF_NULL == bridge.GetControlListener() );
        bridge.SetControlListener( &listener );
        ASSERT_TRUE( &listener == bridge.GetControlListener() );
        bridge.Attach();

        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        driver.Key( keyboardId, INPUT::KEYCODE_W, false );
        driver.Key( keyboardId, INPUT::KEYCODE_W, true );
        ASSERT_TRUE( 2 == listener.used.size() );
        ASSERT_TRUE( listener.used[ 0 ] == "keyboard/w" );
        driver.Key( keyboardId, INPUT::KEYCODE_W, false );

        listener.used.clear();
        bridge.OnDeviceButton( "TestPad", 1, 0, true );
        ASSERT_TRUE( 1 == listener.used.size() );
        ASSERT_TRUE( listener.used[ 0 ] == "gamepad/buttonSouth" );
        bridge.OnDeviceButton( "TestPad", 1, 0, false );
        ASSERT_TRUE( 1 == listener.used.size() );

        // without a listener nothing is reported
        bridge.SetControlListener( GUCEF_NULL );
        driver.Key( keyboardId, INPUT::KEYCODE_S, true );
        ASSERT_TRUE( 1 == listener.used.size() );
        driver.Key( keyboardId, INPUT::KEYCODE_S, false );
        bridge.Detach();
        driver.NoKeyboard( keyboardId );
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
PerformInputControllerBridgeTests( void )
{
    GUCEF::PerformInputControllerBridgeTests();
}
