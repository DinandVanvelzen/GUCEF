/*
 *  gucefVECTORGFX_TestApp: Tests of the live state and the marks of a board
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

#include "TestBoardModel.h"

#include "gucefMT_CTAtomic.h"

#include "gucefCORE_CTaskManager.h"

#include "gucefCORE_CThreadPool.h"

#include "TestBoardState.h"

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

/** Reports states from its own thread until it is told to stop */
class CStateReporter : public CORE::CTaskConsumer
{
    public:

    CStateReporter( void ) : CORE::CTaskConsumer(), overlay( GUCEF_NULL ), ids(), rounds( 0 ), stop( 0 ) {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "gucefVECTORGFX.test.states"; }
    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Int32 round = rounds.FetchAdd( 1 );
        for ( size_t i=0; i<1000; ++i )
        {
            CBoardElementState state;
            state.SetElementId( ids[ i % ids.size() ] );
            state.SetStateId( round % 2 ? "running" : "done" );
            state.SetText( CORE::ToString( round ) );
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

/** Gives one state once */
class CTestStateSource : public CIBoardStateSource
{
    public:

    CTestStateSource( void ) : CIBoardStateSource(), next() {}

    virtual bool Poll( TBoardElementStateVector& changes ) GUCEF_VIRTUAL_OVERRIDE
    {
        changes.swap( next );
        next.clear();
        return !changes.empty();
    }

    TBoardElementStateVector next;
};

/*-------------------------------------------------------------------------*/

void
RegisterStates( CTestBoard& rig )
{
    CBoardStateType type;
    type.SetId( "running" );
    type.SetName( "Running" );
    type.SetSymbol( ">" );
    type.SetPriority( 2 );
    type.SetIsActive( true );
    rig.context.GetStateTypes().Register( type );
    type.SetId( "done" );
    type.SetName( "Done" );
    type.SetSymbol( "" );
    type.SetPriority( 1 );
    type.SetIsActive( false );
    rig.context.GetStateTypes().Register( type );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardStateTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardState" );

    GUCEF_TESTFW_TESTCASE( "State: 1000 reports per frame from another thread leave the document and the routes alone" )
    try
    {
        CTestBoard rig;
        RegisterStates( rig );
        GUCEF::vector< UInt64 > ids;
        for ( UInt32 i=0; i<250; ++i )
        {
            ids.push_back( rig.Add( "step", 200.0 * ( i % 20 ), 200.0 * ( i / 20 ) ) );
            if ( i > 0 )
                rig.Connect( ids[ i-1 ], ids[ i ] );
        }
        rig.board->GetView().GetSelection().Clear();
        GUCEF::vector< UInt64 > shown;
        rig.board->GetElementsIn( CSceneRect::Make( -1000, -1000, 9000, 9000 ), shown );
        CSceneDocument before;
        before.CopyFrom( rig.document );
        const UInt64 documentRevision = rig.document.GetRevision();
        const UInt64 routes = rig.board->GetRoutes().GetComputedCount();
        const UInt64 revision = rig.board->GetRevision();

        CStateReporter* reporter = GUCEF_NEW CStateReporter();
        CORE::CTSharedPtr< CStateReporter, MT::CMutex > owner( reporter );
        reporter->overlay = &rig.board->GetOverlay();
        reporter->ids = shown;
        CORE::CTaskConsumerPtr consumer;
        consumer = owner;
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "gucefVECTORGFX.test.states", true );
        ASSERT_FALSE( pool.IsNULL() || pool->StartTaskWithConsumer( consumer ).HasNoFuture() );
        UInt32 changedFrames = 0;
        CBoardDrawingBuilder::TSymbolVector symbols;
        for ( UInt32 frame=0; frame<200; ++frame )
        {
            changedFrames += rig.board->PollStates() ? 1 : 0;
            CBoardDrawingBuilder::GetSymbols( *rig.board, shown, CBoardDrawingOptions(), 0, symbols );
            MT::PrecisionDelay( 1 );
        }
        reporter->stop.Store( 1 );
        reporter->WaitForTaskToFinish( 5000 );
        rig.board->PollStates();
        ASSERT_TRUE( changedFrames > 10 && reporter->rounds.Load() > 10 && GUCEF_NULL != rig.board->GetOverlay().FindState( ids[ 0 ] ) );
        ASSERT_TRUE( before.IsEqual( rig.document ) && documentRevision == rig.document.GetRevision() );
        ASSERT_TRUE( routes == rig.board->GetRoutes().GetComputedCount() && revision == rig.board->GetRevision() && !symbols.empty() );
        pool->RequestAllThreadsToStop( true, false, 10000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "State: an unchanged state costs nothing, and a cleared one is gone" )
    try
    {
        CBoardOverlayState overlay;
        GUCEF::vector< UInt64 > changed;
        CBoardElementState state;
        state.SetElementId( 5 );
        state.SetStateId( "running" );
        overlay.SetState( state );
        ASSERT_TRUE( overlay.HasPending() && 1 == overlay.Apply( changed ) && 5 == changed[ 0 ] && !overlay.HasPending() );
        const UInt64 revision = overlay.GetRevision();
        overlay.SetState( state );
        ASSERT_TRUE( 0 == overlay.Apply( changed ) && revision == overlay.GetRevision() );
        state.SetActivityTimeInMs( 1000 );
        overlay.SetState( state );
        ASSERT_TRUE( 1 == overlay.Apply( changed ) && overlay.IsFading( 1001 ) && !overlay.IsFading( 1000 + CBoardOverlayState::FadeTimeInMs ) );
        ASSERT_TRUE( 1.0f == CBoardOverlayState::GetActivity( state, 1000 ) && 0.0f == CBoardOverlayState::GetActivity( state, 9000 ) && CBoardOverlayState::GetActivity( state, 1500 ) < 1.0f );
        overlay.ClearStates();
        ASSERT_TRUE( 1 == overlay.Apply( changed ) && GUCEF_NULL == overlay.FindState( 5 ) && 0 == overlay.Apply( changed ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "State: a source is asked, the active node comes into view, and a folded node tells what matters most" )
    try
    {
        CTestBoard rig;
        RegisterStates( rig );
        CTestStateSource source;
        rig.context.SetStateSource( &source );
        const UInt64 root = rig.Add( "step", 0, 0 );
        const UInt64 a = rig.Add( "step", 9000, 0 );
        const UInt64 b = rig.Add( "step", 300, 300 );
        rig.Connect( root, a );
        rig.Connect( root, b );
        CBoardElementState state;
        state.SetElementId( a );
        state.SetStateId( "running" );
        source.next.push_back( state );
        ASSERT_TRUE( rig.board->PollStates() && !rig.board->PollStates() && 0.0 == rig.board->GetView().GetViewport().GetOriginX() );
        rig.board->SetFollowing( true );
        state.SetText( "again" );
        source.next.push_back( state );
        CSceneRect bounds;
        rig.board->GetMeasure().GetBounds( rig.context, a, bounds );
        ASSERT_TRUE( rig.board->PollStates() && rig.board->GetView().GetViewport().GetVisibleRect().Contains( bounds ) );
        state.SetElementId( b );
        state.SetStateId( "done" );
        rig.board->GetOverlay().SetState( state );
        rig.board->PollStates();
        rig.board->SetFolded( root, true );
        UInt32 count = 0;
        bool hasProblem = true;
        EBoardProblemSeverity severity = BOARDPROBLEMSEVERITY_NOTE;
        CORE::CString stateId;
        ASSERT_TRUE( rig.board->GetFoldSummary( root, count, hasProblem, severity, stateId ) && 2 == count && !hasProblem && stateId == "running" );
        GUCEF::vector< UInt64 > ids( 1, root );
        CBoardDrawingBuilder::TSymbolVector symbols;
        CBoardDrawingBuilder::GetSymbols( *rig.board, ids, CBoardDrawingOptions(), 0, symbols );
        bool hasCount = false;
        bool hasWord = false;
        for ( size_t i=0; i<symbols.size(); ++i )
        {
            hasCount = hasCount || symbols[ i ].GetText() == "+2";
            hasWord = hasWord || symbols[ i ].GetText().HasSubstr( "Running" ) >= 0;
        }
        ASSERT_TRUE( hasCount && hasWord );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
