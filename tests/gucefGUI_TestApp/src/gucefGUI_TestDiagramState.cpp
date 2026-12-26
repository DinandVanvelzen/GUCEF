/*
 *  gucefGUI_TestApp: Tests of the live state on the diagram canvas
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

#include "gucefGUI_TestDiagramCanvas.h"

#include "gucefVECTORGFX_CBoardElementState.h"

#include "gucefVECTORGFX_CBoardMark.h"

#include "gucefVECTORGFX_CBoardMarkType.h"

#include "gucefVECTORGFX_CBoardOverlayState.h"

#include "gucefVECTORGFX_CBoardStateType.h"

#include "gucefVECTORGFX_CSceneHitTester.h"

#include "gucefMT_CTAtomic.h"

#include "gucefCORE_CThreadPool.h"

#include "gucefGUI_TestDiagramState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

namespace {

/** Reports 1,000 states per round from its own thread until it is told to stop */
class CTestStateReporter : public CORE::CTaskConsumer
{
    public:

    CTestStateReporter( void ) : CORE::CTaskConsumer(), overlay( GUCEF_NULL ), ids(), rounds( 0 ), stop( 0 ) {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "gucefGUI.test.states"; }
    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Int32 round = rounds.FetchAdd( 1 );
        for ( size_t i=0; i<1000; ++i )
        {
            CBoardElementState state;
            state.SetElementId( ids[ i % ids.size() ] );
            state.SetStateId( round % 2 ? "running" : "done" );
            state.SetText( CORE::ToString( round ) );
            state.SetProgress( ( round % 10 ) * 0.1f );
            overlay->SetState( state );
        }
        return 0 != stop.Load();
    }
    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE {}

    CBoardOverlayState* overlay;
    GUCEF::vector< UInt64 > ids;
    MT::CTAtomic< Int32 > rounds;
    MT::CTAtomic< Int32 > stop;
};

/*-------------------------------------------------------------------------*/

void
RegisterStates( CDiagramRig& rig )
{
    CBoardStateType running;
    running.SetId( "running" );
    running.SetName( "Running" );
    running.SetSymbol( ">" );
    running.SetColour( "#40a0ff" );
    running.SetPriority( 2 );
    running.SetIsActive( true );
    rig.context.GetStateTypes().Register( running );
    CBoardStateType done;
    done.SetId( "done" );
    done.SetName( "Done" );
    done.SetSymbol( "+" );
    done.SetColour( "#40c060" );
    done.SetPriority( 1 );
    rig.context.GetStateTypes().Register( done );
    CBoardMarkType pause;
    pause.SetId( "pause" );
    pause.SetName( "Pause" );
    pause.SetSymbol( "!" );
    pause.SetColour( "#ff0000" );
    rig.context.GetMarkTypes().push_back( pause );
}

/*-------------------------------------------------------------------------*/

class CDiagramStateScene : public GUITEST::CFormScene
{
    public:

    CDiagramStateScene( void ) : GUITEST::CFormScene(), rig() {}

    CDiagramRig rig;
};

GUITEST::CFormScene*
BuildStateScene( GUI::CGUIContext* context )
{
    CDiagramStateScene* scene = GUCEF_NEW CDiagramStateScene();
    CDiagramRig& rig = scene->rig;
    RegisterStates( rig );
    rig.AddSample();
    if ( !rig.ShowCanvas( context ) )
    {
        GUCEF_DELETE scene;
        return GUCEF_NULL;
    }
    CBoardElementState state;
    state.SetElementId( rig.second );
    state.SetStateId( "running" );
    state.SetText( "3 of 8" );
    rig.board->GetOverlay().SetState( state );
    state.SetElementId( rig.row );
    state.SetStateId( "done" );
    state.SetText( "" );
    rig.board->GetOverlay().SetState( state );
    state.SetElementId( rig.fourth );
    rig.board->GetOverlay().SetState( state );
    state.SetElementId( rig.toThird );
    state.SetStateId( "running" );
    state.SetIsActiveConnection( true );
    rig.board->GetOverlay().SetState( state );
    TBoardMarkVector marks;
    CBoardMark mark;
    mark.SetElementId( rig.fifth );
    mark.SetTypeId( "pause" );
    marks.push_back( mark );
    rig.board->GetOverlay().SetMarks( marks );
    rig.board->SetShowOrderArrows( true );
    return scene;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiDiagramStateTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.DiagramState" );

    RunFormRenderTests( "diagram states", &BuildStateScene, 60 );

    GUCEF_TESTFW_TESTCASE( "Diagram state: 1,000 updates per frame of another thread are shown, without another picture of the elements or a route" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        RegisterStates( rig );
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.Frames( 5 );
        const UInt32 paints = rig.canvas->GetPaintCount();
        const UInt32 overlays = rig.canvas->GetOverlayPaintCount();
        const UInt64 routes = rig.board->GetRoutes().GetComputedCount();
        const UInt64 revision = rig.document.GetRevision();
        const UInt64 boardRevision = rig.board->GetRevision();

        CORE::CTSharedPtr< CTestStateReporter, MT::CMutex > reporter( GUCEF_NEW CTestStateReporter() );
        reporter->overlay = &rig.board->GetOverlay();
        rig.document.GetElementIds( reporter->ids );
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "gucefGUI.test.states", true );
        CORE::CTaskConsumerPtr consumer;
        consumer = reporter;
        ASSERT_FALSE( pool.IsNULL() || pool->StartTaskWithConsumer( consumer ).HasNoFuture() );
        for ( UInt32 i=0; i<400 && ( i < 60 || reporter->rounds.Load() < 60 ); ++i )
        {
            rig.Frames( 1 );
            MT::PrecisionDelay( 2 );
        }
        reporter->stop.Store( 1 );
        reporter->WaitForTaskToFinish( 5000 );
        rig.Frames( 2 );
        pool->RequestAllThreadsToStop( true, false, 10000 );
        ASSERT_TRUE( reporter->rounds.Load() >= 60 && rig.canvas->GetOverlayPaintCount() > overlays + 5 );
        ASSERT_TRUE( rig.canvas->GetPaintCount() == paints && rig.board->GetRoutes().GetComputedCount() == routes );
        ASSERT_TRUE( rig.document.GetRevision() == revision && rig.board->GetRevision() == boardRevision );
        const CBoardElementState* state = rig.board->GetOverlay().FindState( rig.first );
        ASSERT_TRUE( GUCEF_NULL != state && !state->GetStateId().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram state: A state fades, and then nothing is drawn any more" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        RegisterStates( rig );
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.Frames( 5 );
        const UInt32 paints = rig.canvas->GetPaintCount();
        const UInt32 before = rig.canvas->GetOverlayPaintCount();
        CBoardElementState state;
        state.SetElementId( rig.fourth );
        state.SetStateId( "done" );
        state.SetActivityTimeInMs( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() );
        rig.board->GetOverlay().SetState( state );
        rig.Frames( 5 );
        ASSERT_TRUE( rig.canvas->GetOverlayPaintCount() >= before + 4 );
        MT::PrecisionDelay( CBoardOverlayState::FadeTimeInMs + 100 );
        rig.Frames( 3 );
        const UInt32 after = rig.canvas->GetOverlayPaintCount();
        rig.Frames( 30 );
        ASSERT_TRUE( rig.canvas->GetOverlayPaintCount() == after && rig.canvas->GetPaintCount() == paints );
        rig.board->GetOverlay().SetState( state );
        rig.Frames( 5 );
        ASSERT_TRUE( rig.canvas->GetOverlayPaintCount() == after );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram state: A click on a mark is reported, the active element is followed, and a folded node shows the state below it" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        RegisterStates( rig );
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        TBoardMarkVector marks;
        CBoardMark mark;
        mark.SetElementId( rig.fifth );
        mark.SetTypeId( "pause" );
        marks.push_back( mark );
        rig.board->GetOverlay().SetMarks( marks );
        rig.Frames( 3 );
        GUITEST::CEventRecorder activated( rig.canvas, GUI::CDiagramCanvas::PlaceActivatedEvent );
        CSceneRect rect;
        ASSERT_TRUE( CSceneHitTester::GetSymbolRect( *rig.board, rig.fifth, BOARDPLACEKIND_MARK, 0, rect ) );
        rig.Click( rig.canvas->GetRect().left + (Int32) ( rect.GetX() + rect.GetWidth() * 0.5 ), rig.canvas->GetRect().top + (Int32) ( rect.GetY() + rect.GetHeight() * 0.5 ) );
        ASSERT_TRUE( 1 == activated.count && BOARDPLACEKIND_MARK == rig.canvas->GetActivatedPlace().GetKind() && rig.canvas->GetActivatedPlace().GetMarkType() == "pause" );
        ASSERT_TRUE( activated.Last< CORE::TCloneableUInt64 >()->GetData() == rig.fifth );

        rig.board->GetView().GetViewport().SetOrigin( 3000.0, 3000.0 );
        rig.canvas->SetFollowActive( true );
        CBoardElementState state;
        state.SetElementId( rig.fourth );
        state.SetStateId( "running" );
        rig.board->GetOverlay().SetState( state );
        rig.Frames( 2 );
        CSceneRect bounds;
        rig.board->GetMeasure().GetBounds( rig.context, rig.fourth, bounds );
        const CSceneRect visible = rig.board->GetView().GetViewport().GetVisibleRect();
        ASSERT_TRUE( bounds.GetX() >= visible.GetX() && bounds.GetY() >= visible.GetY() && bounds.GetX() + bounds.GetWidth() <= visible.GetX() + visible.GetWidth() && bounds.GetY() + bounds.GetHeight() <= visible.GetY() + visible.GetHeight() );

        rig.board->SetFolded( rig.second, true );
        rig.Frames( 2 );
        UInt32 count = 0;
        bool hasProblem = false;
        EBoardProblemSeverity severity = BOARDPROBLEMSEVERITY_NOTE;
        CORE::CString stateId;
        ASSERT_TRUE( rig.board->GetFoldSummary( rig.second, count, hasProblem, severity, stateId ) && 2 == count && stateId == "running" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
