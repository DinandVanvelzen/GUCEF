/*
 *  AssetWorkbenchLib_TestApp: Tests of the flow diagram of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#include "AssetConverterLib_CPackBuildPlanView.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#include "gucefVECTORGFX_CBoardChangeOutcome.h"
#define GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#endif /* GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#include "gucefVECTORGFX_CBoardConnectionAnswer.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#include "gucefVECTORGFX_CBoardConnectionRequest.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#include "gucefVECTORGFX_CBoardElementType.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H
#include "AssetWorkbenchLib_CPackFlowDiagram.h"
#define ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H
#endif /* ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H ? */

#include "TestPackProjectSession.h"
#include "TestPackFlowDiagram.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::VECTORGFX;

static UInt32
CountElements( const CSceneDocument& document, const CORE::CString& typeId )
{GUCEF_TRACE;

    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    UInt32 count = 0;
    for ( size_t i=0; i<ids.size(); ++i )
        if ( typeId == document.FindElement( ids[ i ] )->GetTypeId() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ReadElementText( const CSceneElement& element, const char* property )
{GUCEF_TRACE;

    const CSceneValue* value = element.FindProperty( property );
    return GUCEF_NULL != value ? value->GetText() : CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The element of the original of an item */
static UInt64
FindSource( const CPackSessionBench& bench, const CPackFlowDiagram& diagram, const char* itemId )
{GUCEF_TRACE;

    CORE::CDataNode flow;
    if ( !CPackBuildPlanView::DescribeFlow( bench.session.GetProject(), bench.session.GetPlan(), itemId, flow ) )
        return 0;
    const CORE::CDataNode* nodes = flow.FindChild( "nodes" );
    for ( CORE::CDataNode::const_iterator n = nodes->ConstBegin(); n != nodes->ConstEnd(); ++n )
        if ( "source" == CPackProject::ReadText( *(*n), "kind" ) )
            return diagram.FindElement( CPackProject::ReadText( *(*n), "id" ) );
    return 0;
}

/*-------------------------------------------------------------------------*/

static CSceneOperation
MakeMove( UInt64 elementId, Float64 x, Float64 y )
{GUCEF_TRACE;

    CSceneOperation batch = CSceneOperation::MakeBatch( "Move" );
    batch.GetOperations().push_back( CSceneOperation::MakeSet( elementId, CSceneProperties::Position, CSceneValue::FromPair( x, y ) ) );
    return batch;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackFlowDiagramTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PackFlowDiagram" );

    GUCEF_TESTFW_TESTCASE( "The nodes are the steps of the plan with their states in words, a frame goes around each branch when all variants are shown, and the board finds no problem" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "flow_states" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackFlowDiagram diagram( bench.session );
            REQUIRE( diagram.Show( "cube", CORE::CString() ) );
            REQUIRE( !diagram.Show( "cube", CORE::CString() ) );
            CORE::CDataNode flow;
            REQUIRE( CPackBuildPlanView::DescribeFlow( bench.session.GetProject(), bench.session.GetPlan(), "cube", flow ) );
            const CORE::CDataNode* nodes = flow.FindChild( "nodes" );
            REQUIRE( GUCEF_NULL != nodes );
            UInt32 count = 0;
            for ( CORE::CDataNode::const_iterator n = nodes->ConstBegin(); n != nodes->ConstEnd(); ++n, ++count )
            {
                const CSceneElement* element = diagram.GetDocument().FindElement( diagram.FindElement( CPackProject::ReadText( *(*n), "id" ) ) );
                REQUIRE( GUCEF_NULL != element );
                REQUIRE( 0 == ReadElementText( *element, "state" ).HasSubstr( CPackBuildPlanView::GetStateText( CPackProject::ReadText( *(*n), "state" ) ), true ) );
                REQUIRE( ReadElementText( *element, "state" ).HasSubstr( CPackProject::ReadText( *(*n), "reason" ) ) >= 0 || CPackProject::ReadText( *(*n), "reason" ).IsNULLOrEmpty() );
            }
            REQUIRE( count > 4 && count == CountElements( diagram.GetDocument(), CPackFlowDiagram::NodeTypeId ) );
            REQUIRE( count == CountElements( diagram.GetDocument(), CBoardElementType::Connector ) + 1 );
            REQUIRE( 2 == CountElements( diagram.GetDocument(), CBoardElementType::Frame ) );
            REQUIRE( diagram.GetBoard().GetProblems().empty() );

            REQUIRE( diagram.Show( "cube", "desktop/modern" ) );
            REQUIRE( 0 == CountElements( diagram.GetDocument(), CBoardElementType::Frame ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Nodes and connections cannot be made or removed, and the reason is told" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "flow_refused" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackFlowDiagram diagram( bench.session );
            REQUIRE( diagram.Show( "cube", CORE::CString() ) );
            const CORE::CString before = bench.GetText();
            const UInt64 source = FindSource( bench, diagram, "cube" );
            REQUIRE( 0 != source );
            GUCEF::vector< UInt64 > ids;
            diagram.GetDocument().GetElementIds( ids );

            CBoardChangeOutcome outcome;
            CSceneOperation add = CSceneOperation::MakeBatch( "Add" );
            add.GetOperations().push_back( CSceneOperation::MakeCreate( CSceneElement( 900001, CPackFlowDiagram::NodeTypeId ) ) );
            REQUIRE( !diagram.GetBoard().Propose( add, outcome ) && !outcome.GetText().IsNULLOrEmpty() );
            CSceneOperation remove = CSceneOperation::MakeBatch( "Remove" );
            remove.GetOperations().push_back( CSceneOperation::MakeDelete( source ) );
            REQUIRE( !diagram.GetBoard().Propose( remove, outcome ) );
            CBoardConnectionRequest request;
            request.SetDocument( &diagram.GetDocument() );
            request.SetSource( CBoardConnectorEnd::AtPort( source, "out" ) );
            request.SetTarget( CBoardConnectorEnd::AtPort( source, "in" ) );
            const CBoardConnectionAnswer answer = diagram.GetBoard().CheckConnection( request );
            REQUIRE( !answer.IsAllowed() && !answer.GetText().IsNULLOrEmpty() );

            GUCEF::vector< UInt64 > after;
            diagram.GetDocument().GetElementIds( after );
            REQUIRE( ids == after && !diagram.StoreAdditions() && before == bench.GetText() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A moved node and a note are kept in the project by an operation, stay when the plan changes, and can be undone from the board; Arrange puts the node back" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "flow_moved" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackFlowDiagram diagram( bench.session );
            REQUIRE( diagram.Show( "checker", CORE::CString() ) );
            const CORE::CString before = bench.GetText();
            const UInt64 source = FindSource( bench, diagram, "checker" );
            CBoardChangeOutcome outcome;
            REQUIRE( diagram.GetBoard().Propose( MakeMove( source, -300.0, 77.0 ), outcome ) );
            REQUIRE( diagram.StoreAdditions() && !diagram.StoreAdditions() );
            REQUIRE( 0 != source );
            REQUIRE( before != bench.GetText() && bench.session.CanUndo() );
            REQUIRE( GUCEF_NULL != bench.session.GetProject().GetDiagrams().FindChild( "checker" ) );

            // another format, so other steps: the node stays where it is, with its id
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"checker\",\"item\":{\"placements\":[{\"pack\":\"base\",\"path\":\"pictures/checker.png\",\"format\":\"copy\"}]}}" ) );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) && diagram.Show( "checker", CORE::CString() ) );
            Float64 x = 0.0;
            Float64 y = 0.0;
            REQUIRE( source == FindSource( bench, diagram, "checker" ) );
            REQUIRE( diagram.GetDocument().FindElement( source )->GetPosition( x, y ) && -300.0 == x && 77.0 == y );

            REQUIRE( diagram.AddNote( "why this one" ) && diagram.StoreAdditions() );
            // read again by another board, as after opening the project
            {
                CPackFlowDiagram other( bench.session );
                REQUIRE( other.Show( "checker", CORE::CString() ) );
                REQUIRE( 1 == CountElements( other.GetDocument(), CBoardElementType::Note ) );
                REQUIRE( other.GetDocument().FindElement( FindSource( bench, other, "checker" ) )->GetPosition( x, y ) && -300.0 == x && 77.0 == y );
            }
            REQUIRE( diagram.CanUndo() && diagram.GetBoard().Undo() );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) );
            diagram.Show( "checker", CORE::CString() );
            REQUIRE( 0 == CountElements( diagram.GetDocument(), CBoardElementType::Note ) );

            REQUIRE( diagram.Arrange() && diagram.StoreAdditions() );
            REQUIRE( GUCEF_NULL == bench.session.GetProject().GetDiagrams().FindChild( "checker" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The states follow a build that runs, and the plan after it shows the results as there" )
        try
        {
            REQUIRE( CPackSessionBench::LoadBuildPlugins() );
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "flow_build" ) );
            // the model needs a cooker, which this program has none of
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"cube\"}" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackFlowDiagram diagram( bench.session );
            REQUIRE( diagram.Show( "checker", CORE::CString() ) && !diagram.ShowBuildStates() );

            CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
            CORE::CString reason;
            REQUIRE( bench.session.BeginBuild( arguments, reason ) );
            UInt32 changes = 0;
            for ( UInt32 i=0; i<120000 && bench.session.IsBuilding(); ++i )
            {
                bench.session.Update();
                if ( diagram.ShowBuildStates() )
                    ++changes;
                MT::ThreadDelay( 1 );
            }
            REQUIRE( changes > 0 && bench.session.GetBuildResult().IsSuccess() );
            diagram.ShowBuildStates();
            diagram.GetBoard().PollStates();
            CORE::CString::StringVector steps;
            bench.session.GetBuildSteps( steps );
            UInt32 onBoard = 0;
            for ( size_t s=0; s<steps.size(); ++s )
            {
                const UInt64 elementId = diagram.FindElement( steps[ s ] );
                if ( 0 == elementId )
                    continue;
                ++onBoard;
                EPackBuildStepState state;
                CORE::CString text;
                REQUIRE( bench.session.GetBuildStepState( steps[ s ], state, text ) );
                const CBoardElementState* shown = diagram.GetBoard().GetOverlay().FindState( elementId );
                REQUIRE( GUCEF_NULL != shown && PackBuildStepStateToString( state ) == shown->GetStateId() );
                REQUIRE( PACKBUILDSTEPSTATE_RUNNING != state && !shown->GetText().IsNULLOrEmpty() );
            }
            REQUIRE( onBoard > 0 );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) && diagram.Show( "checker", CORE::CString() ) );
            CORE::CDataNode flow;
            REQUIRE( CPackBuildPlanView::DescribeFlow( bench.session.GetProject(), bench.session.GetPlan(), "checker", flow ) );
            for ( CORE::CDataNode::const_iterator n = flow.FindChild( "nodes" )->ConstBegin(); n != flow.FindChild( "nodes" )->ConstEnd(); ++n )
                REQUIRE( ( "place" == CPackProject::ReadText( *(*n), "kind" ) ? "ready" : "exists" ) == CPackProject::ReadText( *(*n), "state" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
