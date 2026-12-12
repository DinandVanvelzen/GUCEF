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

#include "TestInputTriggers.h"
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

/** Answers the questions of chord and combo triggers from sets the test fills */
class CStubActionStates : public INPUT::CIInputActionStateProvider
{
    public:

    CORE::CString::StringSet triggered;
    CORE::CString::StringSet started;

    virtual bool IsActionTriggered( const CORE::CString& actionName ) const GUCEF_VIRTUAL_OVERRIDE { return triggered.end() != triggered.find( actionName ); }

    virtual bool HasActionStarted( const CORE::CString& actionName ) const GUCEF_VIRTUAL_OVERRIDE { return started.end() != started.find( actionName ); }
};

/*-------------------------------------------------------------------------*/

static char
StateLetter( const INPUT::TInputTriggerState state )
{
    switch ( state )
    {
        case INPUT::INPUTTRIGGERSTATE_TRIGGERED: return 'T';
        case INPUT::INPUTTRIGGERSTATE_ONGOING: return 'O';
        default: return 'N';
    }
}

/*-------------------------------------------------------------------------*/

static Float32
ValueOfLetter( const char letter )
{
    switch ( letter )
    {
        case '1': return 1.0f;
        case 'h': return 0.6f;
        case 'l': return 0.4f;
        case 'a': return 0.05f;
        case 'b': return 0.09f;
        case 'c': return 0.1f;
        case 'z': return 0.001f;
        default: return 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Runs the trigger over values, one per update of deltaSeconds, and gives one letter per update: N none, O ongoing, T triggered.
 *  The values are letters: 0 is 0, 1 is 1, h 0.6, l 0.4, a 0.05, b 0.09, c 0.1, z 0.001
 */
static CORE::CString
Run( const INPUT::CInputTriggerDefinition& trigger, const Float64 deltaSeconds, const char* values )
{
    INPUT::CInputTriggerDefinition::SState state;
    CORE::CString timeline;
    for ( const char* letter = values; 0 != *letter; ++letter )
        timeline += StateLetter( trigger.Update( INPUT::CInputValue( ValueOfLetter( *letter ) ), deltaSeconds, GUCEF_NULL, state ) );
    return timeline;
}

/*-------------------------------------------------------------------------*/

void
PerformInputTriggerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.Triggers" );

    GUCEF_TESTFW_TESTCASE( "Down, Pressed and Released: the state per update" )
    try
    {
        INPUT::CInputTriggerDefinition down( INPUT::INPUTTRIGGER_DOWN );
        ASSERT_TRUE( "NTTN" == Run( down, 0.1, "01hl" ) );   // 0.4 is below the actuation of 0.5

        INPUT::CInputTriggerDefinition pressed( INPUT::INPUTTRIGGER_PRESSED );
        ASSERT_TRUE( "NTNNTN" == Run( pressed, 0.1, "011010" ) );

        INPUT::CInputTriggerDefinition released( INPUT::INPUTTRIGGER_RELEASED );
        ASSERT_TRUE( "NOOTNN" == Run( released, 0.1, "011000" ) );

        // a value that is not actuated does not count
        INPUT::CInputTriggerDefinition low( INPUT::INPUTTRIGGER_PRESSED );
        low.actuationThreshold = 0.1f;
        ASSERT_TRUE( "NNT" == Run( low, 0.1, "abc" ) );

        // a threshold of zero asks for any value that is not zero
        low.actuationThreshold = 0.0f;
        ASSERT_TRUE( "NT" == Run( low, 0.1, "0z" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hold: ongoing until the time is reached, one shot or every update after" )
    try
    {
        INPUT::CInputTriggerDefinition hold( INPUT::INPUTTRIGGER_HOLD );
        ASSERT_TRUE( Near( 1.0f, hold.holdTimeThreshold ) && !hold.isOneShot );
        hold.holdTimeThreshold = 2.0f;
        hold.actuationThreshold = 0.1f;
        hold.isOneShot = true;

        // half a second per update: 0.05 is below the actuation, the hold starts at the next update and triggers at 2.0 seconds
        ASSERT_TRUE( "NOOOTNNN" == Run( hold, 0.5, "a1111110" ) );

        // after a release the hold starts over and may trigger again
        ASSERT_TRUE( "OOOTNNOOOT" == Run( hold, 0.5, "1111101111" ) );

        hold.isOneShot = false;
        ASSERT_TRUE( "OOOTTTN" == Run( hold, 0.5, "1111110" ) );

        // releasing before the time ends the hold without a trigger
        ASSERT_TRUE( "OONOO" == Run( hold, 0.5, "11011" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HoldAndRelease and Tap: triggered at the release" )
    try
    {
        INPUT::CInputTriggerDefinition holdAndRelease( INPUT::INPUTTRIGGER_HOLD_AND_RELEASE );
        ASSERT_TRUE( Near( 0.5f, holdAndRelease.holdTimeThreshold ) );
        // held 0.75 seconds: released after the time
        ASSERT_TRUE( "OOOTN" == Run( holdAndRelease, 0.25, "11100" ) );
        // held 0.25 seconds: released too early
        ASSERT_TRUE( "ONN" == Run( holdAndRelease, 0.25, "100" ) );

        INPUT::CInputTriggerDefinition tap( INPUT::INPUTTRIGGER_TAP );
        ASSERT_TRUE( Near( 0.2f, tap.tapReleaseTimeThreshold ) );
        // held 0.2 seconds, within the tap time
        ASSERT_TRUE( "OOTN" == Run( tap, 0.1, "1100" ) );
        // held 0.3 seconds, too long to be a tap
        ASSERT_TRUE( "OONNN" == Run( tap, 0.1, "11100" ) );
        // a second tap works after the first
        ASSERT_TRUE( "OTNOT" == Run( tap, 0.1, "10010" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pulse: triggers at the interval, with or without the start and within a limit" )
    try
    {
        INPUT::CInputTriggerDefinition pulse( INPUT::INPUTTRIGGER_PULSE );
        ASSERT_TRUE( pulse.triggerOnStart && Near( 1.0f, pulse.interval ) && 0 == pulse.triggerLimit );
        ASSERT_TRUE( "TOTOTON" == Run( pulse, 0.5, "1111110" ) );

        pulse.triggerOnStart = false;
        ASSERT_TRUE( "OTOTN" == Run( pulse, 0.5, "11110" ) );

        pulse.triggerOnStart = true;
        pulse.triggerLimit = 2;
        ASSERT_TRUE( "TOTNNN" == Run( pulse, 0.5, "111111" ) );

        // releasing resets the count and the timer
        ASSERT_TRUE( "TONTO" == Run( pulse, 0.5, "11011" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChordAction: triggers while the other action is triggered and the value is actuated" )
    try
    {
        INPUT::CInputTriggerDefinition chord( INPUT::INPUTTRIGGER_CHORD_ACTION );
        chord.chordAction = "Modifier";
        ASSERT_TRUE( INPUT::INPUTTRIGGERKIND_IMPLICIT == chord.kind );

        CStubActionStates states;
        INPUT::CInputTriggerDefinition::SState state;
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == chord.Update( INPUT::CInputValue( 1.0f ), 0.1, &states, state ) );
        states.triggered.insert( "Modifier" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == chord.Update( INPUT::CInputValue( 1.0f ), 0.1, &states, state ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == chord.Update( INPUT::CInputValue( 0.0f ), 0.1, &states, state ) );
        // without a provider nothing can be known
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == chord.Update( INPUT::CInputValue( 1.0f ), 0.1, GUCEF_NULL, state ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Combo: the steps in order within their times, then the own input; canceled by other actions" )
    try
    {
        INPUT::CInputTriggerDefinition combo( INPUT::INPUTTRIGGER_COMBO );
        combo.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "StepA", 0.5f ) );
        combo.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "StepB", 0.5f ) );
        combo.comboCancelActions.push_back( "Abort" );

        CStubActionStates states;
        INPUT::CInputTriggerDefinition::SState state;
        const INPUT::CInputValue off( 0.0f );
        const INPUT::CInputValue on( 1.0f );

        // nothing happened yet
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( off, 0.25, &states, state ) );
        // step A, then step B, then the own input
        states.started.insert( "StepA" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, state ) );
        states.started.clear();
        states.started.insert( "StepB" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, state ) );
        states.started.clear();
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == combo.Update( on, 0.25, &states, state ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == combo.Update( on, 0.25, &states, state ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, state ) );
        // the own input has to follow within the time of the last step
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, state ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( off, 0.25, &states, state ) );

        // step B too late
        INPUT::CInputTriggerDefinition::SState late;
        states.started.insert( "StepA" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, late ) );
        states.started.clear();
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, late ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, late ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( off, 0.25, &states, late ) );
        states.started.insert( "StepB" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( on, 0.25, &states, late ) );
        states.started.clear();

        // canceled in the middle
        INPUT::CInputTriggerDefinition::SState canceled;
        states.started.insert( "StepA" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_ONGOING == combo.Update( off, 0.25, &states, canceled ) );
        states.started.clear();
        states.started.insert( "Abort" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( off, 0.25, &states, canceled ) );
        states.started.clear();
        states.started.insert( "StepB" );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_NONE == combo.Update( on, 0.25, &states, canceled ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Trigger definitions: type and kind names, data node round trip and unknown types" )
    try
    {
        for ( UInt32 i=0; i<INPUT::INPUTTRIGGER_COUNT; ++i )
        {
            INPUT::CInputTriggerDefinition trigger( (INPUT::TInputTriggerType) i );
            trigger.actuationThreshold = 0.1f;
            switch ( i )
            {
                case INPUT::INPUTTRIGGER_HOLD: trigger.holdTimeThreshold = 2.0f; trigger.isOneShot = true; break;
                case INPUT::INPUTTRIGGER_HOLD_AND_RELEASE: trigger.holdTimeThreshold = 0.75f; break;
                case INPUT::INPUTTRIGGER_TAP: trigger.tapReleaseTimeThreshold = 0.3f; break;
                case INPUT::INPUTTRIGGER_PULSE: trigger.triggerOnStart = false; trigger.interval = 0.25f; trigger.triggerLimit = 3; break;
                case INPUT::INPUTTRIGGER_CHORD_ACTION: trigger.chordAction = "Modifier"; break;
                case INPUT::INPUTTRIGGER_COMBO:
                    trigger.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "StepA", 0.25f ) );
                    trigger.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "StepB", 0.5f ) );
                    trigger.comboCancelActions.push_back( "Abort" );
                    break;
                default: break;
            }

            INPUT::TInputTriggerType parsedType = INPUT::INPUTTRIGGER_COUNT;
            ASSERT_TRUE( INPUT::CInputTriggerDefinition::StringToType( INPUT::CInputTriggerDefinition::TypeToString( trigger.type ), parsedType ) && parsedType == trigger.type );

            CORE::CDataNode node;
            ASSERT_TRUE( trigger.Serialize( node ) );
            INPUT::CInputTriggerDefinition loaded;
            ASSERT_TRUE( loaded.Deserialize( node ) );
            ASSERT_TRUE( loaded == trigger );
        }

        INPUT::CInputTriggerDefinition blocker( INPUT::INPUTTRIGGER_DOWN );
        blocker.kind = INPUT::INPUTTRIGGERKIND_BLOCKER;
        CORE::CDataNode blockerNode;
        ASSERT_TRUE( blocker.Serialize( blockerNode ) );
        INPUT::CInputTriggerDefinition loadedBlocker;
        ASSERT_TRUE( loadedBlocker.Deserialize( blockerNode ) && INPUT::INPUTTRIGGERKIND_BLOCKER == loadedBlocker.kind );

        CORE::CDataNode unknown;
        unknown.SetAttribute( "type", CORE::CString( "noSuchTrigger" ) );
        INPUT::CInputTriggerDefinition target( INPUT::INPUTTRIGGER_TAP );
        ASSERT_FALSE( target.Deserialize( unknown ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGER_TAP == target.type );

        // stock values of the type when the node leaves them out
        CORE::CDataNode bare;
        bare.SetAttribute( "type", CORE::CString( "holdAndRelease" ) );
        INPUT::CInputTriggerDefinition stock;
        ASSERT_TRUE( stock.Deserialize( bare ) && Near( 0.5f, stock.holdTimeThreshold ) && Near( 0.5f, stock.actuationThreshold ) );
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
PerformInputTriggerTests( void )
{
    GUCEF::PerformInputTriggerTests();
}
