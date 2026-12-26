/*
 *  gucefVECTORGFX_TestApp: Tests of the tools and the controller of a board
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

#include "TestBoardTools.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardToolTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardTools" );

    GUCEF_TESTFW_TESTCASE( "Board: selecting by click, with Ctrl, with Shift and with a box" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 100, 100 );
        const UInt64 b = rig.Add( "step", 400, 100 );
        const UInt64 c = rig.Add( "step", 100, 400 );
        const CBoardSelection& selection = rig.board->GetView().GetSelection();
        const UInt64 revision = rig.document.GetRevision();
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Click( x, y );
        ASSERT_TRUE( 1 == selection.GetIds().size() && selection.Contains( a ) );
        rig.control = true;
        rig.GetPixel( b, 0.5, 0.5, x, y );
        rig.Click( x, y );
        ASSERT_TRUE( 2 == selection.GetIds().size() );
        rig.Click( x, y );
        ASSERT_TRUE( 1 == selection.GetIds().size() && selection.Contains( a ) );
        rig.control = false;
        rig.shift = true;
        rig.Click( x, y );
        rig.shift = false;
        ASSERT_TRUE( 2 == selection.GetIds().size() );
        rig.Click( 900, 900 );
        ASSERT_TRUE( selection.GetIds().empty() );
        rig.Drag( 50, 50, 350, 600 );
        ASSERT_TRUE( 2 == selection.GetIds().size() && selection.Contains( a ) && selection.Contains( c ) );
        ASSERT_TRUE( rig.Key( "A", true ) && 3 == selection.GetIds().size() );
        ASSERT_TRUE( rig.Key( "Escape" ) && selection.GetIds().empty() && rig.document.GetRevision() == revision );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a drag moves on the grid in one step, and Escape puts everything back" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 96, 96 );
        const UInt64 b = rig.Add( "step", 400, 99 );
        const UInt64 ab = rig.Connect( a, b );
        const CORE::CString orders = rig.GetOrders();
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Drag( x, y, x + 51, y + 22 );
        ASSERT_TRUE( rig.HasPosition( a, 144, 120 ) && rig.HasPosition( b, 400, 99 ) && orders == rig.GetOrders() );
        ASSERT_TRUE( rig.board->GetView().GetSelection().Contains( a ) );
        const CBoardConnectorRoute* route = rig.board->GetRoutes().FindRoute( ab );
        CSceneRect bounds;
        rig.board->GetMeasure().GetBounds( rig.context, a, bounds );
        ASSERT_TRUE( GUCEF_NULL != route && route->GetPoints()[ 0 ].x == bounds.GetX() + bounds.GetWidth() );
        ASSERT_TRUE( rig.board->Undo() && rig.HasPosition( a, 96, 96 ) && rig.board->Redo() && rig.HasPosition( a, 144, 120 ) );
        // while it goes on, the document is what it was, and the view shows the new place
        const UInt64 revision = rig.document.GetRevision();
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_DOWN, x, y );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_MOVE, x + 80, y );
        rig.board->GetMeasure().GetBounds( rig.context, a, bounds );
        CSceneOperation preview;
        ASSERT_TRUE( 224.0 == bounds.GetX() && revision == rig.document.GetRevision() && rig.board->GetActiveTool()->GetPreview( preview ) && 1 == preview.GetOperations().size() );
        ASSERT_TRUE( rig.Key( "Escape" ) );
        rig.board->GetMeasure().GetBounds( rig.context, a, bounds );
        ASSERT_TRUE( 144.0 == bounds.GetX() && revision == rig.document.GetRevision() && !rig.board->GetActiveTool()->IsBusy() );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_UP, x + 80, y );
        ASSERT_TRUE( revision == rig.document.GetRevision() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: moving with everything below leaves a node that is reached from outside" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "step", 104, 104 );
        const UInt64 child = rig.Add( "step", 104, 304 );
        const UInt64 grandchild = rig.Add( "step", 104, 504 );
        const UInt64 shared = rig.Add( "step", 404, 504 );
        const UInt64 outside = rig.Add( "step", 404, 104 );
        rig.Connect( root, child );
        rig.Connect( child, grandchild );
        rig.Connect( child, shared );
        rig.Connect( outside, shared );
        const UInt64 note = rig.Add( "note", 700, 504, "follows" );
        ASSERT_TRUE( rig.Set( note, CSceneProperties::TiedTo, CSceneValue::FromText( CSceneId::ToText( grandchild ) ) ) );
        const CORE::CString orders = rig.GetOrders();
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( root, 0.5, 0.5, x, y );
        rig.shift = true;
        rig.Drag( x, y, x + 80, y );
        ASSERT_TRUE( rig.HasPosition( root, 184, 104 ) && rig.HasPosition( child, 184, 304 ) && rig.HasPosition( grandchild, 184, 504 ) );
        ASSERT_TRUE( rig.HasPosition( shared, 404, 504 ) && rig.HasPosition( outside, 404, 104 ) && rig.HasPosition( note, 780, 504 ) && orders == rig.GetOrders() );
        ASSERT_TRUE( rig.board->Undo() && rig.HasPosition( grandchild, 104, 504 ) && rig.HasPosition( note, 700, 504 ) );
        // by keyboard, and the setting that turns it round
        rig.board->GetView().GetSelection().Set( root );
        ASSERT_TRUE( rig.Key( "Right" ) && rig.HasPosition( root, 112, 104 ) && rig.HasPosition( child, 112, 304 ) );
        rig.shift = false;
        ASSERT_TRUE( rig.Key( "Down" ) && rig.HasPosition( root, 112, 112 ) && rig.HasPosition( child, 112, 304 ) );
        rig.context.SetMovesEverythingBelow( true );
        ASSERT_TRUE( rig.Key( "Down" ) && rig.HasPosition( root, 112, 120 ) && rig.HasPosition( child, 112, 312 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a drag from a port connects, and one of an end connects again" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 100, 100 );
        const UInt64 b = rig.Add( "step", 400, 100 );
        const UInt64 c = rig.Add( "step", 400, 300 );
        const UInt64 s = rig.Add( "source", 100, 500 );
        Float64 x = 0.0;
        Float64 y = 0.0;
        Float64 toX = 0.0;
        Float64 toY = 0.0;
        ASSERT_TRUE( rig.GetPortPixel( a, "out", x, y ) && rig.GetPortPixel( b, "in", toX, toY ) );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_DOWN, x, y );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_MOVE, x + 50, y );
        ASSERT_TRUE( GUCEF_NULL != rig.board->GetPreviewRoute() && 2 == rig.board->GetAllowedPreviewEnds().size() );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_MOVE, toX, toY );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_UP, toX, toY );
        ASSERT_TRUE( 1 == rig.CountOf( CBoardElementType::Connector ) && GUCEF_NULL == rig.board->GetPreviewRoute() );
        const UInt64 connection = rig.board->GetView().GetSelection().GetPrimary();
        CBoardConnector connector;
        ASSERT_TRUE( CBoardConnector::FromElement( *rig.Find( connection ), connector ) && connector.GetSource().GetElementId() == a && connector.GetTarget().GetElementId() == b && connector.GetTarget().GetPortId() == "in" );

        // the end of the selected connection, dropped on the middle of another node
        rig.GetPixel( c, 0.5, 0.5, x, y );
        rig.Drag( toX, toY, x, y );
        ASSERT_TRUE( 1 == rig.CountOf( CBoardElementType::Connector ) && CBoardConnector::FromElement( *rig.Find( connection ), connector ) && connector.GetTarget().GetElementId() == c );
        ASSERT_TRUE( rig.board->Undo() && CBoardConnector::FromElement( *rig.Find( connection ), connector ) && connector.GetTarget().GetElementId() == b );

        // Escape puts it back
        const UInt64 revision = rig.document.GetRevision();
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_DOWN, toX, toY );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_MOVE, x, y );
        rig.Key( "Escape" );
        rig.Pointer( BOARDINPUTEVENTTYPE_POINTER_UP, x, y );
        ASSERT_TRUE( revision == rig.document.GetRevision() );

        // what does not fit says why
        rig.board->GetView().GetSelection().Clear();
        rig.GetPortPixel( s, "out", x, y );
        rig.GetPortPixel( c, "in", toX, toY );
        rig.Drag( x, y, toX, toY );
        ASSERT_TRUE( revision == rig.document.GetRevision() && !rig.board->GetMessage().IsNULLOrEmpty() );

        // empty space offers nodes that fit
        rig.GetPortPixel( b, "out", x, y );
        rig.Drag( x, y, 900, 300 );
        CBoardPlace place;
        CBoardConnectorEnd end;
        bool isSource = false;
        ASSERT_TRUE( rig.board->TakeSearchRequest( place, end, isSource ) && isSource && end.GetElementId() == b && 900.0 == place.GetX() && !rig.board->TakeSearchRequest( place, end, isSource ) );
        CORE::CString::StringVector types;
        CORE::CString::StringVector ports;
        rig.board->GetFittingTypes( end, true, "", types, ports );
        ASSERT_TRUE( types.end() != std::find( types.begin(), types.end(), CORE::CString( "step" ) ) && types.end() == std::find( types.begin(), types.end(), CORE::CString( "source" ) ) );
        CSceneOperation batch;
        UInt64 made = 0;
        ASSERT_TRUE( CBoardCommands::MakeCreateConnected( *rig.board, "step", place, end, true, made, batch ) && rig.Propose( batch ) && 2 == rig.CountOf( CBoardElementType::Connector ) );
        ASSERT_TRUE( rig.board->Undo() && 1 == rig.CountOf( CBoardElementType::Connector ) && GUCEF_NULL == rig.Find( made ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: everything about connections works by keyboard" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 100, 300 );
        const UInt64 first = rig.Add( "step", 500, 500 );
        const UInt64 second = rig.Add( "step", 500, 300 );
        const UInt64 third = rig.Add( "step", 500, 100 );
        CBoardSelection& selection = rig.board->GetView().GetSelection();
        const UInt64 targets[ 3 ] = { first, second, third };
        for ( UInt32 i=0; i<3; ++i )
        {
            selection.Set( root );
            ASSERT_TRUE( rig.Key( "L" ) );
            CBoardConnectTool* tool = static_cast< CBoardConnectTool* >( rig.board->FindTool( CBoardConnectTool::ToolId ) );
            CBoardConnectorEnd end;
            for ( UInt32 n=0; n<4 && tool->GetChosenEnd( end ) && end.GetElementId() != targets[ i ]; ++n )
                rig.Key( "Down" );
            ASSERT_TRUE( rig.Key( "Enter" ) && i + 1 == rig.CountOf( CBoardElementType::Connector ) );
        }
        // walking goes in the order of the connections, which is not that of the places
        selection.Set( root );
        rig.alt = true;
        ASSERT_TRUE( rig.Key( "Right" ) && first == selection.GetPrimary() );
        ASSERT_TRUE( rig.Key( "Down" ) && second == selection.GetPrimary() && rig.Key( "Down" ) && third == selection.GetPrimary() );
        ASSERT_TRUE( rig.Key( "Up" ) && second == selection.GetPrimary() && rig.Key( "Left" ) && root == selection.GetPrimary() );
        rig.alt = false;
        // plain arrows walk where nothing can be moved
        rig.context.GetRights().SetCanMove( false );
        ASSERT_TRUE( rig.Key( "Right" ) && first == selection.GetPrimary() && rig.HasPosition( root, 100, 300 ) );
        rig.context.GetRights().SetCanMove( true );

        // earlier, later and a number that is typed, on the target
        const CORE::CString places = rig.GetPlaces();
        const UInt64 connection = CBoardCommands::FindNumberedConnection( *rig.board, first );
        ASSERT_TRUE( 1 == rig.board->GetOrderNumber( connection ) && rig.Key( "PageDown" ) && 2 == rig.board->GetOrderNumber( connection ) );
        ASSERT_TRUE( rig.Key( "PageUp" ) && 1 == rig.board->GetOrderNumber( connection ) );
        ASSERT_TRUE( rig.Key( "3" ) );
        CBoardTextTool* text = static_cast< CBoardTextTool* >( rig.board->FindTool( CBoardTextTool::ToolId ) );
        ASSERT_TRUE( text->IsEditing() && text->GetText() == "3" && text->Commit( *rig.board, "3" ) && 3 == rig.board->GetOrderNumber( connection ) );
        ASSERT_TRUE( 1 == rig.board->GetOrderNumber( CBoardCommands::FindNumberedConnection( *rig.board, second ) ) && places == rig.GetPlaces() );
        ASSERT_TRUE( rig.board->Undo() && 1 == rig.board->GetOrderNumber( connection ) );

        // another target for a connection
        const UInt64 fourth = rig.Add( "step", 800, 100 );
        selection.Set( connection );
        ASSERT_TRUE( rig.Key( "T" ) );
        CBoardConnectorEnd end;
        CBoardConnectTool* tool = static_cast< CBoardConnectTool* >( rig.board->FindTool( CBoardConnectTool::ToolId ) );
        for ( UInt32 n=0; n<6 && tool->GetChosenEnd( end ) && end.GetElementId() != fourth; ++n )
            rig.Key( "Down" );
        CBoardConnector connector;
        ASSERT_TRUE( rig.Key( "Enter" ) && CBoardConnector::FromElement( *rig.Find( connection ), connector ) && connector.GetTarget().GetElementId() == fourth && 1 == rig.board->GetOrderNumber( connection ) );

        // folding, all elements, deleting
        selection.Set( root );
        ASSERT_TRUE( rig.Key( "Minus" ) && !rig.board->IsVisible( second ) && rig.Key( "Plus" ) && rig.board->IsVisible( second ) );
        GUCEF::set< UInt64 > reached;
        for ( UInt32 i=0; i<8; ++i )
        {
            ASSERT_TRUE( rig.Key( "Tab" ) );
            reached.insert( selection.GetPrimary() );
        }
        ASSERT_TRUE( 8 == reached.size() );
        selection.Set( second );
        ASSERT_TRUE( rig.Key( "Delete" ) && 2 == rig.CountOf( CBoardElementType::Connector ) && rig.Key( "Z", true ) && 3 == rig.CountOf( CBoardElementType::Connector ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a number that is dragged onto another takes its place" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 100, 300 );
        GUCEF::vector< UInt64 > connections;
        for ( UInt32 i=0; i<3; ++i )
            connections.push_back( rig.Connect( root, rig.Add( "step", 700, 100 + 200 * i ) ) );
        CSceneRect from;
        CSceneRect to;
        ASSERT_TRUE( CSceneHitTester::GetOrderLabelRect( *rig.board, connections[ 2 ], from ) && CSceneHitTester::GetOrderLabelRect( *rig.board, connections[ 0 ], to ) );
        rig.Drag( from.GetX() + 10, from.GetY() + 10, to.GetX() + 10, to.GetY() + 10 );
        ASSERT_TRUE( 1 == rig.board->GetOrderNumber( connections[ 2 ] ) && 2 == rig.board->GetOrderNumber( connections[ 0 ] ) && 3 == rig.board->GetOrderNumber( connections[ 1 ] ) );
        ASSERT_TRUE( rig.board->Undo() && 1 == rig.board->GetOrderNumber( connections[ 0 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: shapes, sizes, pan, wheel, search and text" )
    try
    {
        CTestBoard rig;
        ASSERT_TRUE( rig.board->StartCreate( CBoardElementType::ShapeEllipse ) );
        rig.Drag( 100, 100, 300, 220 );
        const UInt64 shape = rig.board->GetView().GetSelection().GetPrimary();
        Float64 width = 0.0;
        Float64 height = 0.0;
        ASSERT_TRUE( GUCEF_NULL != rig.Find( shape ) && rig.Find( shape )->GetTypeId() == CBoardElementType::ShapeEllipse && rig.Find( shape )->FindProperty( CSceneProperties::Size )->GetPair( width, height ) && 200.0 == width && 120.0 == height );
        ASSERT_TRUE( rig.board->GetActiveTool()->GetId() == CBoardSelectTool::ToolId );
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( shape, 1.0, 1.0, x, y );
        rig.Drag( x, y, x + 40, y + 16 );
        ASSERT_TRUE( rig.Find( shape )->FindProperty( CSceneProperties::Size )->GetPair( width, height ) && 248.0 >= width && width >= 232.0 && height >= 128.0 );
        rig.GetPixel( shape, 0.0, 0.0, x, y );
        rig.Drag( x, y, x - 40, y );
        ASSERT_TRUE( rig.HasPosition( shape, 64, 104 ) || rig.HasPosition( shape, 56, 104 ) );

        const Float64 originX = rig.board->GetView().GetViewport().GetOriginX();
        rig.Key( "Space" );
        rig.Drag( 500, 500, 450, 500 );
        CBoardInputEvent event;
        event.SetType( BOARDINPUTEVENTTYPE_KEY_UP );
        event.SetKey( "Space" );
        rig.board->HandleEvent( event );
        ASSERT_TRUE( originX + 50.0 == rig.board->GetView().GetViewport().GetOriginX() );
        event = CBoardInputEvent();
        event.SetType( BOARDINPUTEVENTTYPE_WHEEL );
        event.SetX( 200 );
        event.SetY( 200 );
        event.SetWheel( 1.0 );
        ASSERT_TRUE( rig.board->HandleEvent( event ) && rig.board->GetView().GetViewport().GetZoom() == CSceneViewport::GetZoomStep( 1 ) );

        CBoardPlace place;
        CBoardConnectorEnd end;
        bool isSource = false;
        rig.Pointer( BOARDINPUTEVENTTYPE_DOUBLE_CLICK, 1500, 1100 );
        ASSERT_TRUE( rig.board->TakeSearchRequest( place, end, isSource ) && 0 == end.GetElementId() );
        rig.GetPixel( shape, 0.5, 0.5, x, y );
        rig.Pointer( BOARDINPUTEVENTTYPE_DOUBLE_CLICK, x, y );
        CBoardTextTool* text = static_cast< CBoardTextTool* >( rig.board->FindTool( CBoardTextTool::ToolId ) );
        CSceneRect rect;
        ASSERT_TRUE( text->IsEditing() && text->GetElementId() == shape && text->GetEditRect( *rig.board, rect ) && text->Commit( *rig.board, "new text" ) && !text->IsEditing() );
        ASSERT_TRUE( rig.Find( shape )->FindProperty( CSceneProperties::Text )->GetText() == "new text" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: rows are selected, edited and moved between zones and nodes" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 100, 100 );
        const UInt64 b = rig.Add( "step", 500, 100 );
        const UInt64 one = rig.AddRow( "check", a, "above", "one" );
        const UInt64 two = rig.AddRow( "check", a, "above", "two" );
        rig.AddRow( "tag", b, "below", "tag" );
        CBoardSelection& selection = rig.board->GetView().GetSelection();
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( two, 0.5, 0.5, x, y );
        rig.Click( x, y );
        ASSERT_TRUE( two == selection.GetPrimary() );
        rig.Pointer( BOARDINPUTEVENTTYPE_DOUBLE_CLICK, x, y );
        CBoardTextTool* text = static_cast< CBoardTextTool* >( rig.board->FindTool( CBoardTextTool::ToolId ) );
        ASSERT_TRUE( text->IsEditing() && text->GetProperty() == "level" && !text->Commit( *rig.board, "99" ) && text->IsEditing() && text->Commit( *rig.board, "7" ) );
        ASSERT_TRUE( 7.0 == rig.Find( two )->FindProperty( "level" )->GetNumber() );
        // above the other one
        Float64 toX = 0.0;
        Float64 toY = 0.0;
        rig.GetPixel( one, 0.5, 0.2, toX, toY );
        rig.Drag( x, y, toX, toY );
        CBoardMeasuredElement measured;
        rig.board->GetMeasure().Measure( rig.context, a, measured );
        ASSERT_TRUE( two == measured.GetAttachments()[ 0 ].GetElementId() && one == measured.GetAttachments()[ 1 ].GetElementId() );
        // to the other node, where the upper zone is empty
        rig.GetPixel( one, 0.5, 0.5, x, y );
        rig.GetPixel( b, 0.5, 0.1, toX, toY );
        rig.Drag( x, y, toX, toY );
        ASSERT_TRUE( rig.Find( one )->GetParentId() == b && rig.Find( one )->FindProperty( CSceneProperties::Zone )->GetText() == "above" );
        ASSERT_TRUE( rig.board->Undo() && rig.Find( one )->GetParentId() == a );
        // Enter goes in, Escape back
        selection.Set( a );
        ASSERT_TRUE( rig.Key( "Enter" ) && two == selection.GetPrimary() && rig.Key( "Down" ) && one == selection.GetPrimary() && rig.Key( "Escape" ) && a == selection.GetPrimary() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a click on a fold mark, a badge and a mark" )
    try
    {
        CTestBoard rig;
        CBoardElementType strict = *rig.context.GetElementTypes().Find( "step" );
        strict.SetId( "strict" );
        strict.GetPorts()[ 0 ].SetIsRequired( true );
        rig.context.GetElementTypes().Register( strict );
        const UInt64 a = rig.Add( "step", 100, 100 );
        const UInt64 b = rig.Add( "strict", 500, 300 );
        const UInt64 c = rig.Add( "strict", 500, 600 );
        rig.Connect( a, b );
        EBoardProblemSeverity severity = BOARDPROBLEMSEVERITY_NOTE;
        ASSERT_TRUE( !rig.board->GetProblemSeverity( b, severity ) && rig.board->GetProblemSeverity( c, severity ) && BOARDPROBLEMSEVERITY_ERROR == severity );
        ASSERT_TRUE( 1 == rig.board->GetProblems().size() && rig.board->GetProblems()[ 0 ].GetCode() == "required" );
        CSceneRect rect;
        ASSERT_TRUE( CSceneHitTester::GetSymbolRect( *rig.board, a, BOARDPLACEKIND_FOLD_MARK, 0, rect ) );
        rig.Click( rect.GetX() + 10, rect.GetY() + 10 );
        ASSERT_FALSE( rig.board->IsVisible( b ) );
        rig.Click( rect.GetX() + 10, rect.GetY() + 10 );
        ASSERT_TRUE( rig.board->IsVisible( b ) );
        TBoardMarkVector marks( 1 );
        marks[ 0 ].SetElementId( a );
        marks[ 0 ].SetTypeId( "break" );
        rig.board->GetOverlay().SetMarks( marks );
        CBoardPlace place;
        CSceneHitTester::GetSymbolRect( *rig.board, a, BOARDPLACEKIND_MARK, 0, rect );
        rig.Click( rect.GetX() + 10, rect.GetY() + 10 );
        ASSERT_TRUE( rig.board->TakeActivation( place ) && BOARDPLACEKIND_MARK == place.GetKind() && place.GetMarkType() == "break" && a == place.GetElementId() );
        CSceneHitTester::GetSymbolRect( *rig.board, c, BOARDPLACEKIND_BADGE, 0, rect );
        rig.Click( rect.GetX() + 10, rect.GetY() + 10 );
        ASSERT_TRUE( rig.board->TakeActivation( place ) && BOARDPLACEKIND_BADGE == place.GetKind() && c == place.GetElementId() && !rig.board->TakeActivation( place ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: handles and ports are 24 pixels at any zoom" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 1000, 1000 );
        const Float64 zooms[] = { 0.25, 1.0, 4.0 };
        for ( UInt32 i=0; i<3; ++i )
        {
            rig.board->GetView().GetViewport().SetZoom( zooms[ i ] );
            rig.board->GetView().GetViewport().KeepInPlace( 1000, 1000, 600, 500 );
            Float64 x = 0.0;
            Float64 y = 0.0;
            CBoardPlace place;
            rig.GetPortPixel( a, "in", x, y );
            ASSERT_TRUE( rig.board->HitTest( x - 11.0, y, place ) && BOARDPLACEKIND_PORT == place.GetKind() && place.GetPortId() == "in" );
            ASSERT_TRUE( rig.board->HitTest( x - 14.0, y, place ) && BOARDPLACEKIND_EMPTY == place.GetKind() );
            // the middle is the node, however small it is
            rig.GetPixel( a, 0.5, 0.5, x, y );
            ASSERT_TRUE( rig.board->HitTest( x, y, place ) && BOARDPLACEKIND_ELEMENT == place.GetKind() && a == place.GetElementId() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
