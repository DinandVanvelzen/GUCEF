/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestChoreography.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiChoreographyTests( void )
{GUCEF_TRACE;

    {
    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Choreography" );

    GUCEF_TESTFW_TESTCASE( "C1: Target locator key parsing and anchor clamping" )
    try
    {
        GUI::CGuiTarget target = GUI::CGuiTarget::FromLocatorKey( "item:12", -0.5f, 1.5f );
        ASSERT_TRUE( target.GetKind() == GUI::CGuiTarget::TARGETKIND_LOCATOR_KEY );
        ASSERT_TRUE( target.GetScheme() == "item" );
        ASSERT_TRUE( target.GetKey() == "12" );
        ASSERT_TRUE( target.GetLocatorKey() == "item:12" );
        ASSERT_TRUE( target.GetAnchorX() == 0.0f );
        ASSERT_TRUE( target.GetAnchorY() == 1.0f );

        GUI::CGuiTarget pathTarget = GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton", 0.25f, 0.75f );
        ASSERT_TRUE( pathTarget.GetKind() == GUI::CGuiTarget::TARGETKIND_WIDGET_PATH );
        ASSERT_TRUE( pathTarget.GetWidgetPath() == "Panel/ConfirmButton" );

        GUI::CGuiTarget pointTarget = GUI::CGuiTarget::FromPoint( 120, 240 );
        ASSERT_TRUE( pointTarget.GetKind() == GUI::CGuiTarget::TARGETKIND_POINT );
        ASSERT_TRUE( pointTarget.GetPointX() == 120 );
        ASSERT_TRUE( pointTarget.GetPointY() == 240 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C1: DataNode round-trip preserves all 13 choreography step types" )
    try
    {
        GUI::CGuiChoreography original;
        original.SetName( "AllStepsTest" );
        original.SetSeed( 424242u );
        original.GetMetadata().Set( "author", "suite" );
        original.GetMetadata().Set( "version", "1" );

        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_MOVE_TO );
            s.SetTarget( GUI::CGuiTarget::FromPoint( 10, 20 ) );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_CLICK );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton", 0.5f, 0.5f ) );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_DOUBLE_CLICK );
            s.SetTarget( GUI::CGuiTarget::FromLocatorKey( "item:12", 0.3f, 0.7f ) );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_RIGHT_CLICK );
            s.SetTarget( GUI::CGuiTarget::FromLocatorKey( "entry:details" ) );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_DRAG );
            s.SetTarget( GUI::CGuiTarget::FromPoint( 30, 40 ) );
            s.SetSecondaryTarget( GUI::CGuiTarget::FromPoint( 230, 140 ) );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_WHEEL );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ScrollArea" ) );
            s.SetDelta( -3 );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_TYPE_TEXT );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/InputField" ) );
            s.SetText( "hello world" );
            s.SetReplaceExisting( true );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_SET_VALUE );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/CountSpinner" ) );
            s.SetValue( "42" );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_KEY_PRESS );
            s.SetKeyCode( INPUT::KEYCODE_RETURN );
            s.SetModifiers( INPUT::KEYMOD_CTRL );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_WAIT_FOR );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton" ) );
            s.SetConditionKind( GUI::CGuiChoreographyStep::WAITCOND_FORM_OPEN );
            s.SetConditionParam( "DialogRoot" );
            s.SetTimeoutMs( 1500 );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_PAUSE );
            s.SetDurationMs( 250 );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_ANNOTATE );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton" ) );
            s.SetText( "Select to confirm" );
            s.SetDurationMs( 800 );
            original.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_INVOKE );
            s.SetCallbackId( "custom_action" );
            original.AddStep( s );
        }

        ASSERT_TRUE( original.GetStepCount() == 13 );

        CORE::CDataNode node;
        CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( original.Serialize( node, settings ) );

        GUI::CGuiChoreography restored;
        ASSERT_TRUE( restored.Deserialize( node, settings ) );
        ASSERT_TRUE( restored.GetStepCount() == 13 );
        ASSERT_TRUE( restored == original );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C2: FittsBezier motion model determinism, law scaling, speed, and skip mode" )
    try
    {
        GUI::CFittsBezierMotionModel model;
        GUI::CPointerMotionModel::TMotionSampleVector runA;
        GUI::CPointerMotionModel::TMotionSampleVector runB;
        GUI::CPointerMotionModel::TMotionSampleVector runOtherSeed;

        model.PlanPath( 0, 0, 320, 180, 40, 12345u, 1.0f, false, runA );
        model.PlanPath( 0, 0, 320, 180, 40, 12345u, 1.0f, false, runB );
        model.PlanPath( 0, 0, 320, 180, 40, 54321u, 1.0f, false, runOtherSeed );

        ASSERT_TRUE( runA.size() > 2 );
        ASSERT_TRUE( runA.size() == runB.size() );
        for ( UInt32 i = 0; i < (UInt32) runA.size(); ++i )
        {
            ASSERT_TRUE( runA[ i ] == runB[ i ] );
        }
        ASSERT_TRUE( runA.back().x == 320 && runA.back().y == 180 );
        ASSERT_TRUE( runA != runOtherSeed );

        const UInt32 shortDur = model.ComputeDurationMs( 0, 0, 60, 0, 40, 1.0f, false );
        const UInt32 longDur = model.ComputeDurationMs( 0, 0, 400, 0, 40, 1.0f, false );
        ASSERT_TRUE( longDur > shortDur );

        const UInt32 narrowDur = model.ComputeDurationMs( 0, 0, 200, 0, 20, 1.0f, false );
        const UInt32 wideDur = model.ComputeDurationMs( 0, 0, 200, 0, 200, 1.0f, false );
        ASSERT_TRUE( narrowDur > wideDur );

        const UInt32 speed1Dur = model.ComputeDurationMs( 0, 0, 300, 100, 50, 1.0f, false );
        const UInt32 speed2Dur = model.ComputeDurationMs( 0, 0, 300, 100, 50, 2.0f, false );
        ASSERT_TRUE( speed2Dur * 2 + 2 >= speed1Dur && speed2Dur * 2 <= speed1Dur + 2 );

        GUI::CPointerMotionModel::TMotionSampleVector fastSamples;
        model.PlanPath( 0, 0, 320, 180, 40, 12345u, 8.0f, false, fastSamples );
        ASSERT_TRUE( fastSamples.size() < runA.size() );
        ASSERT_TRUE( fastSamples.back().x == 320 && fastSamples.back().y == 180 );

        GUI::CPointerMotionModel::TMotionSampleVector skipSamples;
        ASSERT_TRUE( model.ComputeDurationMs( 0, 0, 320, 180, 40, 1.0f, true ) == 0 );
        model.PlanPath( 0, 0, 320, 180, 40, 12345u, 1.0f, true, skipSamples );
        ASSERT_TRUE( skipSamples.size() == 1 );
        ASSERT_TRUE( skipSamples[ 0 ].x == 320 && skipSamples[ 0 ].y == 180 && skipSamples[ 0 ].timeMs == 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C2: Linear motion model and dynamic speed change on CSyntheticPointer" )
    try
    {
        GUI::CLinearMotionModel linear;
        const UInt32 d1 = linear.ComputeDurationMs( 0, 0, 400, 0, 40, 1.0f, false );
        const UInt32 d2 = linear.ComputeDurationMs( 0, 0, 400, 0, 40, 2.0f, false );
        ASSERT_TRUE( d2 * 2 + 2 >= d1 && d2 * 2 <= d1 + 2 );
        ASSERT_TRUE( linear.ComputeDurationMs( 0, 0, 400, 0, 40, 1.0f, true ) == 0 );

        GUI::CPointerMotionModel::TMotionSampleVector skipSamples;
        linear.PlanPath( 10, 20, 210, 120, 40, 1u, 1.0f, true, skipSamples );
        ASSERT_TRUE( skipSamples.size() == 1 );
        ASSERT_TRUE( skipSamples[ 0 ].x == 210 && skipSamples[ 0 ].y == 120 && skipSamples[ 0 ].timeMs == 0 );

        GUI::CSyntheticPointer pointer;
        pointer.SetMotionModel( &linear );
        pointer.SetPosition( 0, 0 );
        pointer.PlanMoveTo( 400, 0, 40, 1u, 1.0f, false );
        ASSERT_TRUE( pointer.IsMoving() );

        Int32 outX = 0, outY = 0;
        const bool movedAtHighSpeed = pointer.Advance( d1 / 2 + 10, 2.0f, false, outX, outY );
        ASSERT_TRUE( movedAtHighSpeed );
        ASSERT_FALSE( pointer.IsMoving() );
        ASSERT_TRUE( pointer.GetX() == 400 && pointer.GetY() == 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C2: CSyntheticTyping determinism, rate, speed scaling, and skip mode" )
    try
    {
        GUI::CSyntheticTyping typing;
        GUI::CSyntheticTyping::TTypingSampleVector a;
        GUI::CSyntheticTyping::TTypingSampleVector b;
        GUI::CSyntheticTyping::TTypingSampleVector faster;
        GUI::CSyntheticTyping::TTypingSampleVector skipped;

        const CORE::CString sampleText = "abcdefghij";
        typing.PlanTyping( sampleText, 777u, 1.0f, false, false, a );
        typing.PlanTyping( sampleText, 777u, 1.0f, false, false, b );
        typing.PlanTyping( sampleText, 777u, 2.0f, false, false, faster );
        typing.PlanTyping( sampleText, 777u, 1.0f, true, false, skipped );

        ASSERT_TRUE( a.size() == 10 );
        ASSERT_TRUE( a.size() == b.size() );
        for ( UInt32 i = 0; i < (UInt32) a.size(); ++i )
        {
            ASSERT_TRUE( a[ i ] == b[ i ] );
        }

        const UInt32 total1x = a.back().timeMs;
        const UInt32 total2x = faster.back().timeMs;
        ASSERT_TRUE( total1x >= 400 && total1x <= 800 );
        ASSERT_TRUE( total2x < total1x );

        ASSERT_TRUE( skipped.size() == 1 );
        ASSERT_TRUE( skipped[ 0 ].text == sampleText );
        ASSERT_TRUE( skipped[ 0 ].timeMs == 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    }
}

/*-------------------------------------------------------------------------*/
