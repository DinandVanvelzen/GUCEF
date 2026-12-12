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

#include "TestInputActions.h"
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

static INPUT::CInputModifierDefinition
Swizzle( void )
{
    return INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SWIZZLE_AXIS );
}

/*-------------------------------------------------------------------------*/

static INPUT::CInputModifierDefinition
NegateAxes( const bool x, const bool y, const bool z )
{
    INPUT::CInputModifierDefinition negate( INPUT::INPUTMODIFIER_NEGATE );
    negate.negateX = x;
    negate.negateY = y;
    negate.negateZ = z;
    return negate;
}

/*-------------------------------------------------------------------------*/

/** The move of a character as the stock controls of such a character have it */
static void
AddMoveBindings( INPUT::CInputActionEvaluator& evaluator, const INPUT::TInputAccumulationBehavior accumulation = INPUT::INPUTACCUMULATION_HIGHEST_ABSOLUTE )
{
    INPUT::CInputActionDefinition move( "Move", INPUT::INPUTVALUETYPE_AXIS2D );
    move.accumulation = accumulation;
    evaluator.AddAction( move );

    INPUT::CInputMappingContext context( "Character" );
    INPUT::CInputMapping w( "Move", Path( "keyboard/w" ) );
    w.modifiers.push_back( Swizzle() );
    INPUT::CInputMapping s( "Move", Path( "keyboard/s" ) );
    s.modifiers.push_back( Swizzle() );
    s.modifiers.push_back( NegateAxes( false, true, false ) );
    INPUT::CInputMapping a( "Move", Path( "keyboard/a" ) );
    a.modifiers.push_back( NegateAxes( true, false, false ) );
    INPUT::CInputMapping d( "Move", Path( "keyboard/d" ) );
    context.AddMapping( w );
    context.AddMapping( s );
    context.AddMapping( a );
    context.AddMapping( d );
    evaluator.AddContext( context );
}

/*-------------------------------------------------------------------------*/

void
PerformInputActionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.Actions" );

    GUCEF_TESTFW_TESTCASE( "Move: WASD with swizzle and negate gives the move vector and its events" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        CActionRecorder recorder;
        recorder.SubscribeTo( &evaluator );
        AddMoveBindings( evaluator );

        ASSERT_TRUE( 1 == evaluator.GetContextCount() && evaluator.HasContext( "Character" ) && evaluator.HasAction( "Move" ) );

        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), 0.0f, 0.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == evaluator.GetActionState( "Move" ) );
        ASSERT_TRUE( recorder.Take().IsNULLOrEmpty() );

        evaluator.SetControlValue( Path( "keyboard/w" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), 0.0f, 1.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == evaluator.GetActionState( "Move" ) );
        ASSERT_TRUE( "Move:started Move:triggered" == recorder.Take() );

        // forward and right: the axes combine, each axis on its own
        evaluator.SetControlValue( Path( "keyboard/d" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), 1.0f, 1.0f ) );
        ASSERT_TRUE( "Move:triggered" == recorder.Take() );

        evaluator.SetControlValue( Path( "keyboard/w" ), INPUT::CInputValue( 0.0f ) );
        evaluator.SetControlValue( Path( "keyboard/d" ), INPUT::CInputValue( 0.0f ) );
        evaluator.SetControlValue( Path( "keyboard/s" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), 0.0f, -1.0f ) );

        evaluator.SetControlValue( Path( "keyboard/s" ), INPUT::CInputValue( 0.0f ) );
        evaluator.SetControlValue( Path( "keyboard/a" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), -1.0f, 0.0f ) );
        recorder.Take();

        evaluator.SetControlValue( Path( "keyboard/a" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Move" ), 0.0f, 0.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == evaluator.GetActionState( "Move" ) );
        ASSERT_TRUE( "Move:completed" == recorder.Take() );
        ASSERT_TRUE( INPUT::INPUTTRIGGEREVENT_COMPLETED == evaluator.GetActionEvent( "Move" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Accumulation: the highest absolute value per axis, or the sum" )
    try
    {
        INPUT::CInputActionEvaluator highest;
        AddMoveBindings( highest, INPUT::INPUTACCUMULATION_HIGHEST_ABSOLUTE );
        highest.SetControlValue( Path( "keyboard/w" ), INPUT::CInputValue( 1.0f ) );
        highest.SetControlValue( Path( "keyboard/s" ), INPUT::CInputValue( 1.0f ) );
        highest.SetControlValue( Path( "keyboard/d" ), INPUT::CInputValue( 1.0f ) );
        highest.Update( 0.1 );
        // forward and back do not add, the first mapping keeps its value
        ASSERT_TRUE( Near( 1.0f, highest.GetActionValue( "Move" ).GetX() ) && Near( 1.0f, fabsf( highest.GetActionValue( "Move" ).GetY() ) ) );

        INPUT::CInputActionEvaluator cumulative;
        AddMoveBindings( cumulative, INPUT::INPUTACCUMULATION_CUMULATIVE );
        cumulative.SetControlValue( Path( "keyboard/w" ), INPUT::CInputValue( 1.0f ) );
        cumulative.SetControlValue( Path( "keyboard/s" ), INPUT::CInputValue( 1.0f ) );
        cumulative.Update( 0.1 );
        ASSERT_TRUE( NearValue( cumulative.GetActionValue( "Move" ), 0.0f, 0.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == cumulative.GetActionState( "Move" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Triggers on an action: Pressed gives one trigger per press" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        CActionRecorder recorder;
        recorder.SubscribeTo( &evaluator );

        INPUT::CInputActionDefinition jump( "Jump" );
        jump.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        evaluator.AddAction( jump );
        INPUT::CInputMappingContext context( "Character" );
        context.AddMapping( "Jump", Path( "keyboard/space" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Jump:started Jump:triggered" == recorder.Take() );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetActionValue( "Jump" ).GetX() ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Jump:completed" == recorder.Take() );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( recorder.Take().IsNULLOrEmpty() );
        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.1 );
        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Jump:started Jump:triggered" == recorder.Take() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Triggers on an action: Hold goes started, ongoing, triggered, completed or canceled" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        CActionRecorder recorder;
        recorder.SubscribeTo( &evaluator );

        INPUT::CInputActionDefinition charge( "Charge" );
        charge.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_HOLD ) );
        evaluator.AddAction( charge );
        INPUT::CInputMappingContext context( "Character" );
        context.AddMapping( "Charge", Path( "mouse/leftButton" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "mouse/leftButton" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.5 );
        ASSERT_TRUE( "Charge:started" == recorder.Take() );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == evaluator.GetActionState( "Charge" ) );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( "Charge:ongoing" == recorder.Take() );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( "Charge:triggered" == recorder.Take() );
        ASSERT_TRUE( Near( 1.0f, (Float32) evaluator.GetActionElapsedSeconds( "Charge" ) ) );
        ASSERT_TRUE( Near( 0.25f, (Float32) evaluator.GetActionTriggeredSeconds( "Charge" ) ) );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( "Charge:triggered" == recorder.Take() );
        evaluator.SetControlValue( Path( "mouse/leftButton" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( "Charge:completed" == recorder.Take() );
        ASSERT_TRUE( Near( 0.0f, (Float32) evaluator.GetActionElapsedSeconds( "Charge" ) ) );

        // released early: canceled
        evaluator.SetControlValue( Path( "mouse/leftButton" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.25 );
        evaluator.SetControlValue( Path( "mouse/leftButton" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.25 );
        ASSERT_TRUE( "Charge:started Charge:canceled" == recorder.Take() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Triggers on a mapping: the mapping triggers decide for the action" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        CActionRecorder recorder;
        recorder.SubscribeTo( &evaluator );

        evaluator.AddAction( INPUT::CInputActionDefinition( "Interact" ) );
        INPUT::CInputMappingContext context( "Character" );
        INPUT::CInputMapping tapMapping( "Interact", Path( "keyboard/e" ) );
        tapMapping.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        context.AddMapping( tapMapping );
        // a mapping without triggers on the same action is triggered while its value is not zero
        context.AddMapping( "Interact", Path( "gamepad/buttonSouth" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "keyboard/e" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Interact:started Interact:triggered" == recorder.Take() );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Interact:completed" == recorder.Take() );

        evaluator.SetControlValue( Path( "gamepad/buttonSouth" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Interact:started Interact:triggered" == recorder.Take() );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( "Interact:triggered" == recorder.Take() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contexts: priority and consume decide which action gets a control" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "Fire" ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Jump" ) );

        INPUT::CInputMappingContext weapon( "Weapon", 10 );
        weapon.AddMapping( "Fire", Path( "keyboard/space" ) );
        INPUT::CInputMappingContext character( "Character", 0 );
        character.AddMapping( "Jump", Path( "keyboard/space" ) );
        // the lower priority context is added first: the order of adding does not decide
        evaluator.AddContext( character );
        evaluator.AddContext( weapon );

        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Fire" ) );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );

        // switching the higher context off hands the control to the lower one
        ASSERT_TRUE( evaluator.RemoveContext( "Weapon" ) );
        ASSERT_FALSE( evaluator.RemoveContext( "Weapon" ) );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Fire" ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );

        // an action that does not consume lets the control through
        INPUT::CInputActionDefinition passive( "Fire" );
        passive.consumeInput = false;
        evaluator.AddAction( passive );
        evaluator.AddContext( weapon );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Fire" ) && evaluator.IsActionTriggered( "Jump" ) );

        // a priority given when adding wins over the one of the context
        evaluator.AddAction( INPUT::CInputActionDefinition( "Fire" ) );
        evaluator.AddContext( weapon, -5 );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Fire" ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );
        ASSERT_TRUE( 2 == evaluator.GetContextCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contexts: a control that is not actuated is not consumed, unless the action reserves all mappings" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "Fire" ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Jump" ) );
        INPUT::CInputMappingContext weapon( "Weapon", 10 );
        weapon.AddMapping( "Fire", Path( "keyboard/space" ) );
        INPUT::CInputMappingContext character( "Character", 0 );
        character.AddMapping( "Jump", Path( "keyboard/space" ) );
        evaluator.AddContext( weapon );
        evaluator.AddContext( character );

        // the weapon context is not holding anything: the control goes to the next context in the same update it has a value
        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );

        INPUT::CInputActionDefinition reserve( "Fire" );
        reserve.reserveAllMappings = true;
        reserve.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        evaluator.AddAction( reserve );
        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Fire" ) );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );
        // the press is over but the control is still reserved and still held by the key
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Components and sticks: a mapping can use a part of a control" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputActionDefinition look( "Look", INPUT::INPUTVALUETYPE_AXIS2D );
        look.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_DEADZONE ) );
        evaluator.AddAction( look );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Throttle", INPUT::INPUTVALUETYPE_AXIS1D ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Pad", INPUT::INPUTVALUETYPE_AXIS2D ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Brake", INPUT::INPUTVALUETYPE_AXIS1D ) );

        INPUT::CInputMappingContext context( "Vehicle" );
        context.AddMapping( "Look", Path( "gamepad/rightStick" ) );
        context.AddMapping( "Throttle", Path( "gamepad/leftStick/up" ) );
        context.AddMapping( "Brake", Path( "gamepad/leftStick/down" ) );
        context.AddMapping( "Pad", Path( "gamepad/dpad" ) );
        evaluator.AddContext( context );

        // the dead zone of the action removes a small stick deflection
        evaluator.SetControlValue( Path( "gamepad/rightStick" ), INPUT::CInputValue( 0.1f, 0.1f ) );
        evaluator.SetControlValue( Path( "gamepad/leftStick/y" ), INPUT::CInputValue( 0.75f ) );
        evaluator.SetControlValue( Path( "gamepad/dpad/up" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( Path( "gamepad/dpad/left" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Look" ), 0.0f, 0.0f ) );
        ASSERT_TRUE( Near( 0.75f, evaluator.GetActionValue( "Throttle" ).GetX() ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetActionValue( "Brake" ).GetX() ) );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Pad" ), -1.0f, 1.0f ) );

        evaluator.SetControlValue( Path( "gamepad/rightStick" ), INPUT::CInputValue( 1.0f, 0.0f ) );
        evaluator.SetControlValue( Path( "gamepad/leftStick/y" ), INPUT::CInputValue( -0.5f ) );
        evaluator.SetControlValue( Path( "gamepad/dpad/up" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Look" ), 1.0f, 0.0f ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetActionValue( "Throttle" ).GetX() ) );
        ASSERT_TRUE( Near( 0.5f, evaluator.GetActionValue( "Brake" ).GetX() ) );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Pad" ), -1.0f, 0.0f ) );

        // reading a part of a control
        ASSERT_TRUE( Near( 1.0f, evaluator.GetControlValue( Path( "gamepad/rightStick/right" ) ).GetX() ) );
        ASSERT_TRUE( Near( 0.5f, evaluator.GetControlValue( Path( "gamepad/leftStick/down" ) ).GetX() ) );
        ASSERT_TRUE( Near( -0.5f, evaluator.GetControlValue( Path( "gamepad/leftStick" ) ).GetY() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Delta controls: what was added since the last update, then zero" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "Look", INPUT::INPUTVALUETYPE_AXIS2D ) );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Zoom", INPUT::INPUTVALUETYPE_AXIS1D ) );
        INPUT::CInputMappingContext context( "Camera" );
        context.AddMapping( "Look", Path( "mouse/delta" ) );
        context.AddMapping( "Zoom", Path( "mouse/scroll/y" ) );
        evaluator.AddContext( context );

        evaluator.AddControlDelta( Path( "mouse/delta" ), INPUT::CInputValue( 3.0f, -1.0f ) );
        evaluator.AddControlDelta( Path( "mouse/delta" ), INPUT::CInputValue( 3.0f, -1.0f ) );
        evaluator.AddControlDelta( Path( "mouse/scroll" ), INPUT::CInputValue( 0.0f, 2.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Look" ), 6.0f, -2.0f ) );
        ASSERT_TRUE( Near( 2.0f, evaluator.GetActionValue( "Zoom" ).GetX() ) );

        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Look" ), 0.0f, 0.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == evaluator.GetActionState( "Look" ) );
        ASSERT_TRUE( Near( 0.0f, evaluator.GetControlValue( Path( "mouse/delta/x" ) ).GetX() ) );

        // a component of a delta control adds to that part only
        evaluator.AddControlDelta( Path( "mouse/delta/x" ), INPUT::CInputValue( 4.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Look" ), 4.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChordAction: a mapping that needs another action, whatever the order the actions were added in" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        CActionRecorder recorder;
        recorder.SubscribeTo( &evaluator );

        INPUT::CInputActionDefinition save( "Save" );
        INPUT::CInputTriggerDefinition chord( INPUT::INPUTTRIGGER_CHORD_ACTION );
        chord.chordAction = "Modifier";
        save.triggers.push_back( chord );
        evaluator.AddAction( save );
        evaluator.AddAction( INPUT::CInputActionDefinition( "Modifier" ) );

        INPUT::CInputMappingContext context( "Editor" );
        context.AddMapping( "Save", Path( "keyboard/s" ) );
        context.AddMapping( "Modifier", Path( "keyboard/leftCtrl" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "keyboard/s" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Save" ) );

        // the chord action is triggered in the same update as the action that needs it
        evaluator.SetControlValue( Path( "keyboard/leftCtrl" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Save" ) && evaluator.IsActionTriggered( "Modifier" ) );
        ASSERT_TRUE( "Modifier:started Modifier:triggered Save:started Save:triggered" == recorder.Take() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Combo: the actions of the steps come first, then the own input" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        INPUT::CInputActionDefinition special( "Special" );
        INPUT::CInputTriggerDefinition combo( INPUT::INPUTTRIGGER_COMBO );
        combo.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "Light", 0.5f ) );
        combo.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "Heavy", 0.5f ) );
        special.triggers.push_back( combo );
        evaluator.AddAction( special );
        INPUT::CInputActionDefinition light( "Light" );
        light.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        evaluator.AddAction( light );
        INPUT::CInputActionDefinition heavy( "Heavy" );
        heavy.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        evaluator.AddAction( heavy );

        INPUT::CInputMappingContext context( "Fighting" );
        context.AddMapping( "Light", Path( "keyboard/j" ) );
        context.AddMapping( "Heavy", Path( "keyboard/k" ) );
        context.AddMapping( "Special", Path( "keyboard/l" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "keyboard/j" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        evaluator.SetControlValue( Path( "keyboard/j" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == evaluator.GetActionState( "Special" ) );
        evaluator.SetControlValue( Path( "keyboard/k" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        evaluator.SetControlValue( Path( "keyboard/k" ), INPUT::CInputValue( 0.0f ) );
        evaluator.SetControlValue( Path( "keyboard/l" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Special" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pause: actions see no controls while paused unless they trigger when paused" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddAction( INPUT::CInputActionDefinition( "Jump" ) );
        INPUT::CInputActionDefinition menu( "Menu" );
        menu.triggerWhenPaused = true;
        evaluator.AddAction( menu );
        INPUT::CInputMappingContext context( "All" );
        context.AddMapping( "Jump", Path( "keyboard/space" ) );
        context.AddMapping( "Menu", Path( "keyboard/escape" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( Path( "keyboard/escape" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetPaused( true );
        ASSERT_TRUE( evaluator.IsPaused() );
        evaluator.Update( 0.1 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "Jump" ) );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Menu" ) );
        evaluator.SetPaused( false );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Actions: value types, action modifiers, unknown names and removal" )
    try
    {
        INPUT::CInputActionEvaluator evaluator;

        // a bool takes any value that is not zero as on
        evaluator.AddAction( INPUT::CInputActionDefinition( "Flag", INPUT::INPUTVALUETYPE_BOOL ) );
        // a one dimensional action keeps x of a two dimensional control
        evaluator.AddAction( INPUT::CInputActionDefinition( "Horizontal", INPUT::INPUTVALUETYPE_AXIS1D ) );
        // an action that scales with the field of view
        INPUT::CInputActionDefinition aim( "Aim", INPUT::INPUTVALUETYPE_AXIS1D );
        INPUT::CInputModifierDefinition fov( INPUT::INPUTMODIFIER_FOV_SCALING );
        aim.modifiers.push_back( fov );
        evaluator.AddAction( aim );

        INPUT::CInputMappingContext context( "Test" );
        context.AddMapping( "Flag", Path( "mouse/position" ) );
        context.AddMapping( "Horizontal", Path( "mouse/position" ) );
        context.AddMapping( "Aim", Path( "keyboard/q" ) );
        context.AddMapping( "NoSuchAction", Path( "keyboard/z" ) );
        evaluator.AddContext( context );

        evaluator.SetControlValue( Path( "mouse/position" ), INPUT::CInputValue( 0.25f, 9.0f ) );
        evaluator.SetControlValue( Path( "keyboard/q" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetControlValue( Path( "keyboard/z" ), INPUT::CInputValue( 1.0f ) );
        evaluator.SetFieldOfView( 45.0f );
        ASSERT_TRUE( Near( 45.0f, evaluator.GetFieldOfView() ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( Near( 1.0f, evaluator.GetActionValue( "Flag" ).GetX() ) );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Horizontal" ), 0.25f, 0.0f ) );
        ASSERT_TRUE( Near( 0.5f, evaluator.GetActionValue( "Aim" ).GetX() ) );

        // unknown actions give nothing and the mapping to them is ignored
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "NoSuchAction" ), 0.0f ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == evaluator.GetActionState( "NoSuchAction" ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGEREVENT_NONE == evaluator.GetActionEvent( "NoSuchAction" ) );
        ASSERT_FALSE( evaluator.HasAction( "NoSuchAction" ) );

        ASSERT_TRUE( evaluator.RemoveAction( "Flag" ) );
        ASSERT_FALSE( evaluator.RemoveAction( "Flag" ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( NearValue( evaluator.GetActionValue( "Flag" ), 0.0f ) );

        // controls that were never set read as zero, invalid paths are ignored
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( Path( "keyboard/x" ) ), 0.0f ) );
        evaluator.SetControlValue( INPUT::CInputControlPath( "" ), INPUT::CInputValue( 1.0f ) );
        ASSERT_TRUE( NearValue( evaluator.GetControlValue( INPUT::CInputControlPath( "" ) ), 0.0f ) );

        evaluator.Clear();
        ASSERT_TRUE( 0 == evaluator.GetContextCount() && !evaluator.HasAction( "Aim" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Binding set: the actions and contexts of a set drive an evaluator" )
    try
    {
        INPUT::CInputBindingSet set;
        INPUT::CInputActionDefinition jump( "Jump" );
        jump.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
        set.AddAction( jump );
        INPUT::CInputMappingContext context( "Character", 3 );
        context.AddMapping( "Jump", Path( "keyboard/space" ) );
        set.AddContext( context );

        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddBindingSet( set, false );
        ASSERT_TRUE( evaluator.HasAction( "Jump" ) && !evaluator.HasContext( "Character" ) );
        evaluator.AddBindingSet( set, true );
        ASSERT_TRUE( evaluator.HasContext( "Character" ) );

        evaluator.SetControlValue( Path( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.1 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "Jump" ) );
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
PerformInputActionTests( void )
{
    GUCEF::PerformInputActionTests();
}
