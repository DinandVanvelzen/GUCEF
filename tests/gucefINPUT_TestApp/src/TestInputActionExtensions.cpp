/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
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

#include "TestInputActionExtensions.h"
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

static INPUT::CInputControlPath
ControlPath( const char* text )
{GUCEF_TRACE;

    return INPUT::CInputControlPath( text );
}

/*-------------------------------------------------------------------------*/

/** One action with one trigger mapped to one control in a context "test" */
static void
SetUpSingle( INPUT::CInputActionEvaluator& evaluator, const char* control, const INPUT::CInputTriggerDefinition& trigger,
             const INPUT::TInputValueType valueType = INPUT::INPUTVALUETYPE_BOOL )
{GUCEF_TRACE;

    INPUT::CInputActionDefinition action( "test.action", valueType );
    action.triggers.push_back( trigger );
    evaluator.AddAction( action );
    INPUT::CInputMappingContext context( "test" );
    context.AddMapping( "test.action", ControlPath( control ) );
    evaluator.AddContext( context );
}

/*-------------------------------------------------------------------------*/

/** Records hold progress values of ongoing events and removes an action from within an event */
class CExtensionRecorder : public CORE::CObserver
{
    public:

    Float32 lastHoldProgress;
    UInt32 ongoingEvents;
    UInt32 triggeredEvents;
    CORE::CString removeOnTrigger;
    bool clearOnTrigger;

    CExtensionRecorder( void )
        : CORE::CObserver(), lastHoldProgress( -2.0f ), ongoingEvents( 0 ), triggeredEvents( 0 ), removeOnTrigger(), clearOnTrigger( false )
    {GUCEF_TRACE;

    }

    virtual ~CExtensionRecorder()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == eventData )
            return;
        const INPUT::CInputActionEventData* data = static_cast< const INPUT::CInputActionEventData* >( eventData );
        if ( INPUT::CInputActionEvaluator::ActionOngoingEvent == eventId )
        {
            ++ongoingEvents;
            lastHoldProgress = data->GetHoldProgress();
        }
        else
        if ( INPUT::CInputActionEvaluator::ActionTriggeredEvent == eventId )
        {
            ++triggeredEvents;
            INPUT::CInputActionEvaluator* evaluator = static_cast< INPUT::CInputActionEvaluator* >( notifier );
            if ( !removeOnTrigger.IsNULLOrEmpty() )
                evaluator->RemoveAction( removeOnTrigger );
            if ( clearOnTrigger )
                evaluator->Clear();
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInputActionExtensionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.ActionExtensions" );

    INPUT::CInputController& controller = INPUT::CInputGlobal::Instance()->GetInputController();

    GUCEF_TESTFW_TESTCASE( "Stick response modifier: radial dead zone, rescale and snap back suppression" )
    try
    {
        INPUT::CInputModifierDefinition modifier( INPUT::INPUTMODIFIER_STICK_RESPONSE );
        ASSERT_TRUE( Near( 0.12f, modifier.lowerThreshold ) && Near( 0.95f, modifier.upperThreshold ) );

        INPUT::CInputModifierDefinition::SState state;
        INPUT::CInputValue value = modifier.Apply( INPUT::CInputValue( 0.1f, 0.0f ), 0.008f, 90.0f, state );
        ASSERT_TRUE( NearValue( value, 0.0f, 0.0f ) );
        value = modifier.Apply( INPUT::CInputValue( 0.0f, 0.9f ), 0.008f, 90.0f, state );
        ASSERT_TRUE( value.GetY() > 0.9f );
        value = modifier.Apply( INPUT::CInputValue( 0.0f, -0.3f ), 0.008f, 90.0f, state );
        ASSERT_TRUE( NearValue( value, 0.0f, 0.0f ) );

        // the parameters round trip through a data node
        modifier.lowerThreshold = 0.2f;
        modifier.releaseSpeed = 4.0f;
        CORE::CDataNode node;
        ASSERT_TRUE( modifier.Serialize( node ) );
        INPUT::CInputModifierDefinition read;
        ASSERT_TRUE( read.Deserialize( node ) );
        ASSERT_TRUE( read == modifier );
        ASSERT_TRUE( INPUT::INPUTMODIFIER_STICK_RESPONSE == read.type );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Release threshold: an analog trigger stays pressed down to the release threshold" )
    try
    {
        INPUT::CInputTriggerDefinition trigger( INPUT::INPUTTRIGGER_DOWN );
        trigger.actuationThreshold = 0.5f;
        trigger.releaseThreshold = 0.35f;
        INPUT::CInputActionEvaluator evaluator;
        SetUpSingle( evaluator, "gamepad/leftTrigger", trigger, INPUT::INPUTVALUETYPE_AXIS1D );

        evaluator.SetControlValue( ControlPath( "gamepad/leftTrigger" ), INPUT::CInputValue( 0.45f ) );
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.SetControlValue( ControlPath( "gamepad/leftTrigger" ), INPUT::CInputValue( 0.6f ) );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.SetControlValue( ControlPath( "gamepad/leftTrigger" ), INPUT::CInputValue( 0.4f ) );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.SetControlValue( ControlPath( "gamepad/leftTrigger" ), INPUT::CInputValue( 0.3f ) );
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.action" ) );

        CORE::CDataNode node;
        ASSERT_TRUE( trigger.Serialize( node ) );
        INPUT::CInputTriggerDefinition read;
        ASSERT_TRUE( read.Deserialize( node ) && read == trigger );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Double press: two presses within the time trigger, a late second press starts a new pair" )
    try
    {
        INPUT::CInputTriggerDefinition trigger( INPUT::INPUTTRIGGER_DOUBLE_PRESS );
        trigger.doublePressTime = 0.3f;
        INPUT::CInputActionEvaluator evaluator;
        SetUpSingle( evaluator, "keyboard/e", trigger );
        const INPUT::CInputControlPath key = ControlPath( "keyboard/e" );

        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.05 );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == evaluator.GetActionState( "test.action" ) );
        evaluator.SetControlValue( key, INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.05 );
        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.05 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.SetControlValue( key, INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.05 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.action" ) );

        // too slow: the second press is the first of a new pair
        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.05 );
        evaluator.SetControlValue( key, INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.2 );
        evaluator.Update( 0.2 );
        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.05 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.action" ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == evaluator.GetActionState( "test.action" ) );
        evaluator.SetControlValue( key, INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.05 );
        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.05 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hold: progress on the ongoing events, and press twice in place of the hold" )
    try
    {
        INPUT::CInputTriggerDefinition hold( INPUT::INPUTTRIGGER_HOLD );
        hold.holdTimeThreshold = 0.5f;
        INPUT::CInputActionEvaluator evaluator;
        SetUpSingle( evaluator, "gamepad/buttonWest", hold );
        CExtensionRecorder recorder;
        recorder.SubscribeTo( &evaluator );
        const INPUT::CInputControlPath button = ControlPath( "gamepad/buttonWest" );

        evaluator.SetControlValue( button, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.25 );
        evaluator.Update( 0.125 );
        ASSERT_TRUE( recorder.ongoingEvents >= 1 );
        ASSERT_TRUE( Near( 0.75f, recorder.lastHoldProgress, 0.01f ) );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.SetControlValue( button, INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.05 );
        recorder.UnsubscribeAllFromObserver();

        INPUT::CInputTriggerDefinition twice( INPUT::INPUTTRIGGER_HOLD );
        twice.pressTwiceInsteadOfHold = true;
        twice.pressTwiceTime = 1.5f;
        INPUT::CInputActionEvaluator second;
        SetUpSingle( second, "gamepad/buttonWest", twice );
        second.SetControlValue( button, INPUT::CInputValue( 1.0f ) );
        second.Update( 0.05 );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == second.GetActionState( "test.action" ) );
        second.SetControlValue( button, INPUT::CInputValue( 0.0f ) );
        second.Update( 1.0 );
        ASSERT_FALSE( second.IsActionTriggered( "test.action" ) );
        second.SetControlValue( button, INPUT::CInputValue( 1.0f ) );
        second.Update( 0.05 );
        ASSERT_TRUE( second.IsActionTriggered( "test.action" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sub-update presses: a press and release between two updates is seen once" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        SetUpSingle( evaluator, "keyboard/space", INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        const INPUT::CInputControlPath key = ControlPath( "keyboard/space" );

        evaluator.SetControlValue( key, INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( key, INPUT::CInputValue( 0.0f ) );
        // the caller sees what it set
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( key ).GetX() ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.action" ) );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.action" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text entry: keyboard mappings are suspended except chords and marked contexts" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "test.move" ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "test.pad" ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "test.console" ) );
        INPUT::CInputMappingContext context( "test" );
        context.AddMapping( "test.move", ControlPath( "keyboard/w" ) );
        context.AddMapping( "test.pad", ControlPath( "gamepad/buttonSouth" ) );
        evaluator.AddContext( context );
        INPUT::CInputMappingContext console( "console" );
        console.AddMapping( "test.console", ControlPath( "keyboard/backquote" ) );
        evaluator.AddContext( console );
        evaluator.SetContextActiveDuringTextEntry( "console", true );

        evaluator.SetTextEntryActive( true );
        ASSERT_TRUE( evaluator.IsTextEntryActive() );
        evaluator.SetControlValue( ControlPath( "keyboard/w" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( ControlPath( "gamepad/buttonSouth" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( ControlPath( "keyboard/backquote" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.move" ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.pad" ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.console" ) );

        evaluator.SetTextEntryActive( false );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.move" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Event handlers may remove actions and clear the evaluator while events are raised" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "test.first" ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "test.second" ) );
        INPUT::CInputMappingContext context( "test" );
        context.AddMapping( "test.first", ControlPath( "keyboard/a" ) );
        context.AddMapping( "test.second", ControlPath( "keyboard/a" ) );
        evaluator.AddContext( context );

        CExtensionRecorder recorder;
        recorder.removeOnTrigger = "test.second";
        recorder.SubscribeTo( &evaluator );
        evaluator.SetControlValue( ControlPath( "keyboard/a" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.HasAction( "test.second" ) );
        ASSERT_TRUE( evaluator.HasAction( "test.first" ) );

        recorder.removeOnTrigger.Clear();
        recorder.clearOnTrigger = true;
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.HasAction( "test.first" ) );
        ASSERT_TRUE( 0 == evaluator.GetContextCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Action definition: remappable, consequential and hidden round trip" )
    try
    {
        INPUT::CInputActionDefinition action( "test.quit" );
        ASSERT_TRUE( action.isRemappable && !action.isConsequential && !action.isHidden );
        action.isConsequential = true;
        action.isHidden = true;
        action.isRemappable = false;
        CORE::CDataNode node;
        ASSERT_TRUE( action.Serialize( node ) );
        INPUT::CInputActionDefinition read;
        ASSERT_TRUE( read.Deserialize( node ) && read == action );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bridge: gamepad buttons, D-pad, sticks with y up and triggers, filtered by player" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        INPUT::CGamepadDescriptor descriptor;
        descriptor.SetDisplayName( "Bridge pad" );
        descriptor.SetProductId( 21 );
        descriptor.SetFamily( INPUT::GAMEPADFAMILY_PLAYSTATION_STYLE );
        const Int32 pad = driver.CreateGamepad( descriptor );
        const Int32 player = controller.GetGamepad( pad )->GetPlayerIndex();

        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.Attach();

        driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_FACE_SOUTH, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( ControlPath( "gamepad/buttonSouth" ) ).GetX() ) );
        driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_DPAD_UP, true );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( ControlPath( "gamepad/dpad" ) ), 0.0f, 1.0f ) );
        driver.SendGamepadAxis( pad, INPUT::GAMEPADAXIS_LEFT_Y, -0.8f );
        ASSERT_TRUE( Near( 0.8f, evaluator.GetControlValue( ControlPath( "gamepad/leftStick" ) ).GetY() ) );
        driver.SendGamepadAxis( pad, INPUT::GAMEPADAXIS_TRIGGER_RIGHT, 0.7f );
        ASSERT_TRUE( Near( 0.7f, evaluator.GetControlValue( ControlPath( "gamepad/rightTrigger" ) ).GetX() ) );
        ASSERT_TRUE( INPUT::INPUTBRIDGEDEVICECLASS_GAMEPAD == bridge.GetLastActiveDeviceClass() );
        ASSERT_TRUE( INPUT::GAMEPADFAMILY_PLAYSTATION_STYLE == bridge.GetLastActiveGamepadFamily() );

        // a bridge of another player does not follow this pad
        INPUT::CInputActionEvaluator otherEvaluator;
        INPUT::CInputControllerBridge otherBridge( otherEvaluator, controller );
        otherBridge.SetGamepadPlayerIndex( player + 1 );
        otherBridge.Attach();
        driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_FACE_EAST, true );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( ControlPath( "gamepad/buttonEast" ) ).GetX() ) );
        ASSERT_TRUE( Near( 0.0f, otherEvaluator.GetControlValue( ControlPath( "gamepad/buttonEast" ) ).GetX() ) );

        // without the gamepad class nothing of the pad arrives
        otherBridge.SetGamepadPlayerIndex( -1 );
        otherBridge.SetDeviceClasses( INPUT::INPUTBRIDGEDEVICECLASS_KEYBOARD );
        driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_FACE_NORTH, true );
        ASSERT_TRUE( Near( 0.0f, otherEvaluator.GetControlValue( ControlPath( "gamepad/buttonNorth" ) ).GetX() ) );
        otherBridge.Detach();

        // a pad that goes lets go of what it held
        driver.DestroyGamepad( pad );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( ControlPath( "gamepad/buttonSouth" ) ).GetX() ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( ControlPath( "gamepad/rightTrigger" ) ).GetX() ) );
        bridge.Detach();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bridge: touch contacts take slots, and the evaluator can run on the input frame" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputActionDefinition tap( "test.touch" );
        evaluator.AddAction( tap );
        INPUT::CInputMappingContext context( "test" );
        context.AddMapping( "test.touch", ControlPath( "touch/0/press" ) );
        evaluator.AddContext( context );

        INPUT::CInputControllerBridge bridge( evaluator, controller );
        bridge.SetUpdateOnInputFrame( true );
        bridge.Attach();
        const Int32 surface = driver.CreateTouchSurface( 0 );

        INPUT::CTouchPoint point;
        point.SetTouchId( 77 );
        point.SetPhase( INPUT::TOUCHPHASE_BEGAN );
        point.SetPosition( 100.0f, 200.0f );
        driver.SendTouchPoint( surface, point );
        driver.SendTouchFrameEnd( surface );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( ControlPath( "touch/0/press" ) ).GetX() ) );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( ControlPath( "touch/0/position" ) ), 100.0f, 200.0f ) );
        ASSERT_TRUE( INPUT::INPUTBRIDGEDEVICECLASS_TOUCH == bridge.GetLastActiveDeviceClass() );

        controller.UpdateDevices();
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.touch" ) );

        point.SetPhase( INPUT::TOUCHPHASE_ENDED );
        driver.SendTouchPoint( surface, point );
        driver.SendTouchFrameEnd( surface );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( ControlPath( "touch/0/press" ) ).GetX() ) );
        controller.UpdateDevices();
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.touch" ) );

        bridge.Detach();
        driver.DestroyTouchSurface( surface );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Axis sample builder: raw and processed vectors with y down, dead zones and the release" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputActionDefinition stick( "test.stick", INPUT::INPUTVALUETYPE_AXIS2D );
        stick.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_STICK_RESPONSE ) );
        evaluator.AddAction( stick );
        INPUT::CInputMappingContext context( "test" );
        context.AddMapping( "test.stick", ControlPath( "gamepad/rightStick" ) );
        evaluator.AddContext( context );

        const INPUT::CInputControlPath path = ControlPath( "gamepad/rightStick" );
        INPUT::CInputAxisSampleBuilder builder;
        INPUT::CInputAxisSample sample;

        // at rest from the start: nothing to deliver
        evaluator.Update( 0.01 );
        ASSERT_FALSE( builder.Build( evaluator, "test.stick", path, 10000, 1, sample ) );

        evaluator.SetControlValue( path, INPUT::CInputValue( 0.0f, 0.9f ) );
        evaluator.Update( 0.01 );
        ASSERT_TRUE( builder.Build( evaluator, "test.stick", path, 20000, 2, sample ) );
        ASSERT_TRUE( Near( -0.9f, sample.GetRawY() ) );
        ASSERT_TRUE( sample.GetProcessedY() < -0.9f );
        ASSERT_TRUE( Near( 0.12f, sample.GetInnerDeadZone() ) && Near( 0.95f, sample.GetOuterDeadZone() ) );
        ASSERT_FALSE( sample.IsReleasing() );

        // let go: the raw magnitude falls fast
        evaluator.SetControlValue( path, INPUT::CInputValue( 0.0f, 0.05f ) );
        evaluator.Update( 0.01 );
        ASSERT_TRUE( builder.Build( evaluator, "test.stick", path, 30000, 3, sample ) );
        ASSERT_TRUE( sample.IsReleasing() );

        // the first sample at rest is delivered, the next ones are not
        evaluator.SetControlValue( path, INPUT::CInputValue( 0.0f, 0.0f ) );
        evaluator.Update( 0.01 );
        ASSERT_TRUE( builder.Build( evaluator, "test.stick", path, 40000, 4, sample ) );
        ASSERT_FALSE( sample.IsReleasing() );
        evaluator.Update( 0.01 );
        ASSERT_FALSE( builder.Build( evaluator, "test.stick", path, 50000, 5, sample ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "Benchmark: 200 actions in 4 contexts with 4 pads of input per update" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        const char* const controls[ 8 ] = { "gamepad/buttonSouth", "gamepad/buttonEast", "gamepad/buttonWest", "gamepad/buttonNorth",
                                            "gamepad/leftShoulder", "gamepad/rightShoulder", "gamepad/leftTrigger", "gamepad/rightTrigger" };
        for ( UInt32 c=0; c<4; ++c )
        {
            INPUT::CInputMappingContext context( "context" + CORE::UInt32ToString( c ), (Int32) c );
            for ( UInt32 a=0; a<50; ++a )
            {
                const CORE::CString name = "action" + CORE::UInt32ToString( c * 50 + a );
                INPUT::CInputActionDefinition action( name );
                if ( 0 == a % 5 )
                    action.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_HOLD ) );
                evaluator.AddAction( action );
                context.AddMapping( name, ControlPath( controls[ a % 8 ] ) );
            }
            evaluator.AddContext( context );
        }

        const UInt32 updates = 2000;
        const INPUT::CInputSystemClock clock;
        const UInt64 start = clock.GetTimeInMicroseconds();
        for ( UInt32 u=0; u<updates; ++u )
        {
            for ( UInt32 p=0; p<4; ++p )
                evaluator.SetControlValue( ControlPath( controls[ ( u + p ) % 8 ] ), INPUT::CInputValue( 0 == ( u / 3 ) % 2 ? 1.0f : 0.0f ) );
            evaluator.Update( 0.004 );
        }
        const UInt64 elapsed = clock.GetTimeInMicroseconds() - start;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Benchmark: " << updates << " updates of 200 actions took " << elapsed << " us, " <<
                   ( (Float64) elapsed / updates ) << " us per update" );
        // a generous bound: the point is that an update stays far below a frame
        ASSERT_TRUE( elapsed / updates < 4000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformInputActionExtensionTests( void )
{GUCEF_TRACE;

    GUCEF::PerformInputActionExtensionTests();
}
