/*
 *  gucefVECTORGFX_TestApp: Tests of the editing of a graph on a board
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

#include "TestPixelHelpers.h"

#include "TestBoardEditing.h"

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

/** Gives the answer it was told to give */
class CTestChangeRule : public CIBoardChangeRule
{
    public:

    CTestChangeRule( void ) : CIBoardChangeRule(), kind( BOARDANSWERKIND_ACCEPT ), asked( 0 ), board( GUCEF_NULL ), answersAtOnce( false ), addition(), last() {}

    virtual void CheckChange( const CBoardContext& context, const CSceneOperation& batch, CBoardChangeAnswer& answer ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++asked;
        last = batch;
        answer.SetKind( kind );
        if ( BOARDANSWERKIND_EXTEND == kind )
            answer.GetAdditions().push_back( addition );
        if ( BOARDANSWERKIND_REFUSE == kind )
        {
            answer.SetCode( "own" );
            answer.SetText( "not here" );
        }
        CORE::CString reason;
        if ( BOARDANSWERKIND_TAKEN_OVER == kind && answersAtOnce )
            board->ApplyFromApplication( batch, reason );
    }

    EBoardAnswerKind kind;
    UInt32 asked;
    CBoardController* board;
    bool answersAtOnce;
    CSceneOperation addition;
    CSceneOperation last;
};

/*-------------------------------------------------------------------------*/

/** The history of an application, which has the operations from the document */
class CTestUndoSource : public CIBoardUndoSource , public CISceneDocumentListener
{
    public:

    CTestUndoSource( CTestBoard& theRig ) : CIBoardUndoSource(), CISceneDocumentListener(), rig( &theRig ), steps(), isUndoing( false ) { rig->document.AddListener( this ); }
    virtual ~CTestUndoSource() GUCEF_VIRTUAL_OVERRIDE { rig->document.RemoveListener( this ); }

    virtual bool CanUndo( void ) const GUCEF_VIRTUAL_OVERRIDE { return !steps.empty(); }
    virtual bool CanRedo( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual CORE::CString GetUndoText( void ) const GUCEF_VIRTUAL_OVERRIDE { return "of the application"; }
    virtual CORE::CString GetRedoText( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::CString(); }
    virtual bool Redo( void ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Undo( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( steps.empty() )
            return false;
        CSceneOperation inverse;
        CORE::CString reason;
        CSceneDocument::MakeInverse( steps.back(), inverse );
        steps.pop_back();
        isUndoing = true;
        const bool done = rig->board->ApplyFromApplication( inverse, reason );
        isUndoing = false;
        return done;
    }
    virtual void OnOperationApplied( CSceneDocument& document, const CSceneOperation& operation, bool isUndo ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !isUndoing )
            steps.push_back( operation );
    }
    virtual void OnDocumentReset( CSceneDocument& document ) GUCEF_VIRTUAL_OVERRIDE {}

    CTestBoard* rig;
    TSceneOperationVector steps;
    bool isUndoing;
};

/*-------------------------------------------------------------------------*/

/** Takes the kind "step" on empty space and on connections and remembers the places it was asked about */
class CTestDropHandler : public CIBoardDropHandler
{
    public:

    CTestDropHandler( void ) : CIBoardDropHandler(), rig( GUCEF_NULL ), kinds() {}

    virtual bool CanDrop( const CBoardContext& context, const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE
    {
        kinds.push_back( place.GetKind() );
        reason = "only a step";
        return kind == "step";
    }
    virtual bool Drop( const CBoardContext& context, const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CSceneOperation& batch ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt64 id = 0;
        if ( BOARDPLACEKIND_CONNECTOR != place.GetKind() )
            return CBoardCommands::MakeCreate( *rig->board, "step", place, id, batch );
        CSceneOperation created;
        CBoardPlace empty( place );
        empty.SetKind( BOARDPLACEKIND_EMPTY );
        empty.SetElementId( 0 );
        return CBoardCommands::MakeCreate( *rig->board, "step", empty, id, created ) && CBoardCommands::MakeInsertIntoConnection( *rig->board, place.GetElementId(), created.GetOperations().front().GetElements()[ 0 ], batch );
    }

    CTestBoard* rig;
    mutable GUCEF::vector< EBoardPlaceKind > kinds;
};

/*-------------------------------------------------------------------------*/

/** A text of its own instead of that of the board */
class CTestClipboard : public CIBoardClipboard
{
    public:

    virtual bool CopyToText( const CBoardContext& context, const GUCEF::set< UInt64 >& elementIds, CORE::CString& text ) const GUCEF_VIRTUAL_OVERRIDE
    {
        text = "own:" + CORE::ToString( (UInt32) elementIds.size() );
        return true;
    }
    virtual bool PasteFromText( const CBoardContext& context, const CORE::CString& text, const CBoardPlace& place, CSceneOperation& batch, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( text.HasSubstr( "own:" ) != 0 )
        {
            reason = "not my text";
            return false;
        }
        CSceneElement element( context.GetDocument()->MakeElementId(), "step" );
        element.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( place.GetX(), place.GetY() ) );
        batch.GetOperations().push_back( CSceneOperation::MakeCreate( element ) );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Every end of every connection names a port that is there, and ordered ports have keys */
bool
IsWhole( const CTestBoard& rig )
{
    GUCEF::vector< UInt64 > ids;
    rig.document.GetElementIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        CBoardConnector connector;
        if ( !CBoardConnector::FromElement( *rig.Find( ids[ i ] ), connector ) )
            continue;
        CBoardPort port;
        if ( !rig.context.FindPort( rig.document, connector.GetSource().GetElementId(), connector.GetSource().GetPortId(), port ) || !rig.context.FindPort( rig.document, connector.GetTarget().GetElementId(), connector.GetTarget().GetPortId(), port ) ||
             rig.context.IsOrderedPort( rig.document, connector.GetSource().GetElementId(), connector.GetSource().GetPortId() ) != CSceneOrderKey::IsValid( connector.GetOrder() ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardEditingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardEditing" );

    GUCEF_TESTFW_TESTCASE( "Board: accept, extend and refuse" )
    try
    {
        CTestBoard rig;
        CTestChangeRule rule;
        const UInt64 a = rig.Add( "step", 0, 0, "a" );
        const UInt64 b = rig.Add( "step", 300, 0, "b" );
        rig.context.SetChangeRule( &rule );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Name, CSceneValue::FromText( "accepted" ) ) && rig.outcome.IsApplied() && 1 == rule.asked );
        rule.kind = BOARDANSWERKIND_REFUSE;
        CSceneDocument before;
        before.CopyFrom( rig.document );
        ASSERT_TRUE( !rig.Set( a, CSceneProperties::Name, CSceneValue::FromText( "refused" ) ) && !rig.outcome.IsApplied() && rig.outcome.GetCode() == "own" && rig.board->GetMessage() == "not here" && before.IsEqual( rig.document ) );
        rule.kind = BOARDANSWERKIND_EXTEND;
        rule.addition = CSceneOperation::MakeSet( b, CSceneProperties::Name, CSceneValue::FromText( "added" ) );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 8, 8 ) ) && rig.Find( b )->FindProperty( CSceneProperties::Name )->GetText() == "added" && rig.HasPosition( a, 8, 8 ) );
        // one step
        ASSERT_TRUE( rig.board->Undo() && before.IsEqual( rig.document ) );
        // what the application sends is not put to it again
        const UInt32 asked = rule.asked;
        CORE::CString reason;
        ASSERT_TRUE( rig.board->ApplyFromApplication( CSceneOperation::MakeSet( a, CSceneProperties::Name, CSceneValue::FromText( "sent" ) ), reason ) && asked == rule.asked );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: taken over and answered at once, later or never" )
    try
    {
        CTestBoard rig;
        CTestChangeRule rule;
        rule.board = rig.board;
        rule.kind = BOARDANSWERKIND_TAKEN_OVER;
        const UInt64 a = rig.Add( "step", 96, 96 );
        rig.context.SetChangeRule( &rule );
        rule.answersAtOnce = true;
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 200, 200 ) ) && BOARDANSWERKIND_TAKEN_OVER == rig.outcome.GetAnswer() && !rig.outcome.IsApplied() && rig.HasPosition( a, 200, 200 ) );
        rule.answersAtOnce = false;
        // never: the view goes back to what the document has
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Drag( x, y, x + 80, y );
        CSceneRect bounds;
        rig.board->GetMeasure().GetBounds( rig.context, a, bounds );
        ASSERT_TRUE( rig.HasPosition( a, 200, 200 ) && 200.0 == bounds.GetX() && !rig.board->GetActiveTool()->IsBusy() && 1 == rule.last.GetOperations().size() );
        // later
        CORE::CString reason;
        ASSERT_TRUE( rig.board->ApplyFromApplication( rule.last, reason ) && rig.HasPosition( a, 280, 200 ) );
        // the anchor of a layout that is answered later
        const UInt64 b = rig.Add( "step", 500, 500 );
        rule.answersAtOnce = true;
        rig.Connect( a, b );
        rule.answersAtOnce = false;
        CBoardLayoutRequest request;
        request.SetAnchorElementId( b );
        Float64 toX = 0.0;
        Float64 toY = 0.0;
        rig.GetPixel( b, 0, 0, x, y );
        ASSERT_TRUE( rig.board->Layout( request, rig.outcome ) && !rig.outcome.IsApplied() && rig.HasPosition( b, 500, 500 ) );
        ASSERT_TRUE( rig.board->ApplyFromApplication( rule.last, reason ) && !rig.HasPosition( b, 500, 500 ) );
        rig.GetPixel( b, 0, 0, toX, toY );
        ASSERT_TRUE( fabs( x - toX ) < 1e-6 && fabs( y - toY ) < 1e-6 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: there is one history, that of the application when it has one" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        ASSERT_TRUE( rig.board->CanUndo() );
        CTestBoard other;
        const UInt64 b = 0;
        CTestUndoSource source( other );
        other.context.SetUndoSource( &source );
        const UInt64 c = other.Add( "step", 0, 0 );
        ASSERT_TRUE( 0 != a && 0 == b && other.Set( c, CSceneProperties::Name, CSceneValue::FromText( "x" ) ) && 2 == source.steps.size() && other.board->GetUndoText() == "of the application" );
        ASSERT_TRUE( other.board->Undo() && 1 == source.steps.size() && GUCEF_NULL == other.Find( c )->FindProperty( CSceneProperties::Name ) );
        // without the source the board has nothing: it did not keep a second history
        other.context.SetUndoSource( GUCEF_NULL );
        ASSERT_TRUE( !other.board->CanUndo() && !other.board->CanRedo() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: rights of the board and of an element" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 300, 0 );
        rig.context.SetRights( CBoardRights::MakeReadOnly() );
        rig.context.GetRights().SetCanMove( true );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 1, 1 ) ) && !rig.Set( a, CSceneProperties::Name, CSceneValue::FromText( "x" ) ) && rig.outcome.GetCode() == "rights" && 0 == rig.Connect( a, b ) );
        rig.board->GetView().GetSelection().Set( a );
        CSceneOperation batch;
        ASSERT_TRUE( CBoardCommands::MakeDelete( *rig.board, batch ) && !rig.Propose( batch ) );
        rig.context.SetRights( CBoardRights() );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Locked, CSceneValue::FromBoolean( true ) ) && !rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 2, 2 ) ) );
        ASSERT_TRUE( !CBoardCommands::MakeMove( *rig.board, 8, 8, false, batch ) );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Locked, CSceneValue() ) && rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 2, 2 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: deleting, reconnecting, inserting and a port that goes are one step each" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0 );
        const UInt64 a = rig.Add( "step", 300, 0 );
        const UInt64 b = rig.Add( "step", 300, 300 );
        const UInt64 other = rig.Add( "choice", 0, 600 );
        rig.Connect( root, a );
        const UInt64 second = rig.Connect( root, b );
        rig.Connect( other, a );
        const UInt64 note = rig.Add( "note", 500, 0 );
        ASSERT_TRUE( rig.Set( note, CSceneProperties::TiedTo, CSceneValue::FromText( CSceneId::ToText( a ) ) ) );
        CSceneDocument before;
        before.CopyFrom( rig.document );
        CSceneOperation batch;

        rig.board->GetView().GetSelection().Set( a );
        ASSERT_TRUE( CBoardCommands::MakeDelete( *rig.board, batch ) && rig.Propose( batch ) && GUCEF_NULL == rig.Find( a ) && GUCEF_NULL == rig.Find( note ) && 1 == rig.CountOf( CBoardElementType::Connector ) );
        ASSERT_TRUE( 0 == rig.board->GetOrderNumber( second ) && rig.board->Undo() && before.IsEqual( rig.document ) );
        // the bare operation of a script leaves nothing behind either
        rig.context.SetDeletesTiedNotes( false );
        ASSERT_TRUE( rig.Propose( CSceneOperation::MakeDelete( a ) ) && 1 == rig.CountOf( CBoardElementType::Connector ) && GUCEF_NULL == rig.Find( note )->FindProperty( CSceneProperties::TiedTo ) );
        ASSERT_TRUE( rig.board->Undo() && before.IsEqual( rig.document ) );

        // another source: the last number there
        ASSERT_TRUE( CBoardCommands::MakeReconnect( *rig.board, second, true, CBoardConnectorEnd::AtPort( other, "out" ), batch ) && rig.Propose( batch ) && 2 == rig.board->GetOrderNumber( second ) );
        ASSERT_TRUE( rig.board->Undo() && before.IsEqual( rig.document ) );

        // a node in a connection takes its number over
        const UInt64 first = CBoardCommands::FindNumberedConnection( *rig.board, b );
        ASSERT_TRUE( first == second );
        CSceneElement node( rig.document.MakeElementId(), "step" );
        node.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( 150, 150 ) );
        ASSERT_TRUE( CBoardCommands::MakeInsertIntoConnection( *rig.board, second, node, batch ) && rig.Propose( batch ) );
        GUCEF::vector< UInt64 > targets;
        CBoardGraphQuery( rig.document ).GetTargets( root, targets );
        ASSERT_TRUE( 2 == targets.size() && node.GetId() == targets[ 1 ] && 2 == rig.board->GetOrderNumber( second ) );
        CBoardGraphQuery( rig.document ).GetTargets( node.GetId(), targets );
        ASSERT_TRUE( 1 == targets.size() && b == targets[ 0 ] && rig.board->Undo() && before.IsEqual( rig.document ) );

        // a port that follows from a property goes with its connections
        ASSERT_TRUE( rig.Set( root, "hasExtra", CSceneValue::FromBoolean( true ) ) );
        const UInt64 extra = rig.Connect( root, b, "extra" );
        ASSERT_TRUE( 0 != extra && rig.Set( root, "hasExtra", CSceneValue::FromBoolean( false ) ) && GUCEF_NULL == rig.Find( extra ) );
        ASSERT_TRUE( rig.board->Undo() && GUCEF_NULL != rig.Find( extra ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: copies keep the connections among themselves and get new ids" )
    if ( !LoadJsonCodec() )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0 );
        const UInt64 a = rig.Add( "step", 300, 0, "a" );
        const UInt64 b = rig.Add( "step", 300, 300, "b" );
        const UInt64 outside = rig.Add( "step", 600, 0 );
        rig.AddRow( "check", a, "above", "row" );
        rig.Connect( root, a );
        rig.Connect( root, b );
        rig.Connect( a, outside );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::ApplicationKey, CSceneValue::FromText( "key" ) ) );
        CSceneDocument before;
        before.CopyFrom( rig.document );
        CBoardSelection& selection = rig.board->GetView().GetSelection();
        selection.Set( root );
        selection.Add( b );
        selection.Add( a );
        CORE::CString text;
        CORE::CString reason;
        CBoardPlace place;
        place.SetKind( BOARDPLACEKIND_EMPTY );
        place.SetX( 1000 );
        place.SetY( 2000 );
        CSceneOperation batch;
        ASSERT_TRUE( CBoardCommands::Copy( *rig.board, text ) && CBoardCommands::MakePaste( *rig.board, text, place, batch, reason ) && rig.board->ProposeAndSelect( batch, rig.outcome ) );
        ASSERT_TRUE( 3 == selection.GetIds().size() && 5 == rig.CountOf( CBoardElementType::Connector ) && 2 == rig.CountOf( "check" ) && 5 == rig.CountOf( "step" ) );
        UInt64 copiedRoot = 0;
        for ( GUCEF::set< UInt64 >::const_iterator i = selection.GetIds().begin(); i != selection.GetIds().end(); ++i )
        {
            ASSERT_TRUE( GUCEF_NULL == rig.Find( *i )->FindProperty( CSceneProperties::ApplicationKey ) && GUCEF_NULL == before.FindElement( *i ) );
            copiedRoot = rig.Find( *i )->GetTypeId() == "choice" ? *i : copiedRoot;
        }
        GUCEF::vector< UInt64 > targets;
        CBoardGraphQuery( rig.document ).GetTargets( copiedRoot, targets );
        ASSERT_TRUE( rig.HasPosition( copiedRoot, 1000, 2000 ) && 2 == targets.size() && rig.Find( targets[ 0 ] )->FindProperty( CSceneProperties::Name )->GetText() == "a" && rig.HasPosition( targets[ 1 ], 1304, 2304 ) == false && rig.HasPosition( targets[ 1 ], 1300, 2300 ) );
        ASSERT_TRUE( rig.board->Undo() && before.IsEqual( rig.document ) );
        // into another document
        CTestBoard second;
        ASSERT_TRUE( CBoardCommands::MakePaste( *second.board, text, place, batch, reason ) && second.Propose( batch ) && 2 == second.CountOf( CBoardElementType::Connector ) );
        ASSERT_TRUE( !CBoardCommands::MakePaste( *second.board, "{\"a\":1}", place, batch, reason ) && !reason.IsNULLOrEmpty() );
        // duplicates, and an Alt drag
        selection.Set( a );
        ASSERT_TRUE( rig.Key( "D", true ) && rig.HasPosition( selection.GetPrimary(), 316, 16 ) && rig.board->Undo() && before.IsEqual( rig.document ) );
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( outside, 0.5, 0.5, x, y );
        rig.alt = true;
        rig.Drag( x, y, x + 80, y + 80 );
        rig.alt = false;
        ASSERT_TRUE( rig.HasPosition( outside, 600, 0 ) && rig.HasPosition( selection.GetPrimary(), 680, 80 ) && rig.board->Undo() && before.IsEqual( rig.document ) );
        // the text form of the application
        CTestClipboard clipboard;
        rig.context.SetClipboard( &clipboard );
        selection.Set( a );
        ASSERT_TRUE( CBoardCommands::Copy( *rig.board, text ) && text.HasSubstr( "own:" ) == 0 && !CBoardCommands::MakePaste( *rig.board, "x", place, batch, reason ) );
        ASSERT_TRUE( CBoardCommands::MakePaste( *rig.board, text, place, batch, reason ) && rig.Propose( batch ) && 4 == rig.CountOf( "step" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: moving, aligning, folding and arranging leave the order; a new order leaves the places" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 500, 0 );
        GUCEF::vector< UInt64 > ids;
        GUCEF::vector< UInt64 > connections;
        for ( UInt32 i=0; i<4; ++i )
        {
            // against the order
            ids.push_back( rig.Add( "step", 1200.0 - 300.0 * i, 300 + 10 * i ) );
            connections.push_back( rig.Connect( root, ids.back() ) );
        }
        const CORE::CString orders = rig.GetOrders();
        CBoardSelection& selection = rig.board->GetView().GetSelection();
        selection.Clear();
        for ( size_t i=0; i<ids.size(); ++i )
            selection.Add( ids[ i ] );
        CSceneOperation batch;
        const EBoardSide sides[] = { BOARDSIDE_TOP, BOARDSIDE_LEFT, BOARDSIDE_BOTTOM, BOARDSIDE_RIGHT, BOARDSIDE_CENTER };
        ASSERT_TRUE( CBoardCommands::MakeMove( *rig.board, -700, 30, false, batch ) && rig.Propose( batch ) && orders == rig.GetOrders() );
        for ( UInt32 i=0; i<5; ++i )
            if ( CBoardCommands::MakeAlign( *rig.board, sides[ i ], batch ) )
                ASSERT_TRUE( rig.Propose( batch ) && orders == rig.GetOrders() );
        CSceneRect first;
        CSceneRect last;
        rig.board->GetMeasure().GetBounds( rig.context, ids[ 0 ], first );
        rig.board->GetMeasure().GetBounds( rig.context, ids[ 3 ], last );
        ASSERT_TRUE( first.GetX() == last.GetX() && first.GetY() + first.GetHeight() == last.GetY() + last.GetHeight() );
        rig.board->SetFolded( root, true );
        rig.board->SetFolded( root, false );
        CBoardLayoutRequest request;
        ASSERT_TRUE( rig.board->Layout( request, rig.outcome ) && orders == rig.GetOrders() );
        const CORE::CString places = rig.GetPlaces();
        batch = CSceneOperation::MakeBatch( "order" );
        ASSERT_TRUE( CBoardConnectionOrder::MakeMoveTo( rig.document, connections[ 0 ], 4, batch ) && rig.Propose( batch ) && places == rig.GetPlaces() && orders != rig.GetOrders() );
        // no edit starts a layout
        rig.Connect( root, rig.Add( "step", 0, 0 ) );
        CORE::CString after = rig.GetPlaces();
        ASSERT_TRUE( after.HasSubstr( places.CutChars( 1, false ) ) >= 0 || after.Length() > places.Length() );
        for ( size_t i=0; i<ids.size(); ++i )
        {
            CSceneRect rect;
            rig.board->GetMeasure().GetBounds( rig.context, ids[ i ], rect );
            ASSERT_TRUE( places.HasSubstr( CSceneId::ToText( ids[ i ] ) + "=" + CSceneValue::FromPair( rect.GetX(), rect.GetY() ).ToText() ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: groups and frames" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 104, 104 );
        const UInt64 b = rig.Add( "step", 304, 204 );
        CBoardSelection& selection = rig.board->GetView().GetSelection();
        CSceneDocument before;
        before.CopyFrom( rig.document );
        selection.Set( a );
        selection.Add( b );
        ASSERT_TRUE( rig.Key( "G", true ) && 1 == selection.GetIds().size() );
        const UInt64 group = selection.GetPrimary();
        ASSERT_TRUE( rig.Find( a )->GetParentId() == group && rig.HasPosition( b, 304, 204 ) );
        // a click selects the group, and a drag moves both
        selection.Clear();
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Drag( x, y, x + 80, y );
        ASSERT_TRUE( selection.Contains( group ) && rig.HasPosition( a, 184, 104 ) && rig.HasPosition( b, 384, 204 ) );
        rig.board->Undo();
        rig.shift = true;
        ASSERT_TRUE( rig.Key( "G", true ) && GUCEF_NULL == rig.Find( group ) && rig.HasPosition( b, 304, 204 ) && 0 == rig.Find( b )->GetParentId() );
        rig.shift = false;
        // into a frame and out again
        const UInt64 frame = rig.Add( "frame", 600, 600 );
        ASSERT_TRUE( rig.Set( frame, CSceneProperties::Size, CSceneValue::FromPair( 500, 400 ) ) );
        selection.Clear();
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Drag( x, y, x + 640, y + 640 );
        ASSERT_TRUE( rig.Find( a )->GetParentId() == frame && rig.HasPosition( a, 744, 744 ) );
        rig.Click( 602, 800 );
        ASSERT_TRUE( selection.Contains( frame ) );
        rig.Drag( 602, 800, 642, 800 );
        ASSERT_TRUE( rig.HasPosition( frame, 640, 600 ) && rig.HasPosition( a, 784, 744 ) );
        rig.GetPixel( a, 0.5, 0.5, x, y );
        rig.Drag( x, y, 100, 1000 );
        ASSERT_TRUE( 0 == rig.Find( a )->GetParentId() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a drop reports each kind of place, and a refused one changes nothing" )
    try
    {
        CTestBoard rig;
        CTestDropHandler handler;
        handler.rig = &rig;
        rig.context.SetDropHandler( &handler );
        const UInt64 a = rig.Add( "step", 100, 100 );
        const UInt64 b = rig.Add( "step", 700, 100 );
        const UInt64 connection = rig.Connect( a, b );
        CSceneDocument before;
        before.CopyFrom( rig.document );
        const CORE::CDataNode payload( "payload" );
        CBoardPlace place;
        CORE::CString reason;
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( a, 0.5, 0.9, x, y );
        ASSERT_TRUE( rig.board->HitTestDrop( "tag", x, y, place ) && BOARDPLACEKIND_ZONE == place.GetKind() && place.GetZoneId() == "below" && a == place.GetElementId() );
        rig.board->CanDrop( "tag", payload, place, reason );
        ASSERT_TRUE( rig.board->HitTestDrop( "step", x, y, place ) && BOARDPLACEKIND_ELEMENT == place.GetKind() );
        rig.board->CanDrop( "step", payload, place, reason );
        rig.GetPortPixel( a, "in", x, y );
        ASSERT_TRUE( rig.board->HitTestDrop( "step", x, y, place ) && BOARDPLACEKIND_PORT == place.GetKind() && place.GetPortId() == "in" );
        rig.board->CanDrop( "step", payload, place, reason );
        ASSERT_TRUE( rig.board->HitTestDrop( "step", 1200, 900, place ) && BOARDPLACEKIND_EMPTY == place.GetKind() );
        ASSERT_TRUE( !rig.board->Drop( "other", payload, place, rig.outcome ) && rig.outcome.GetText() == "only a step" && before.IsEqual( rig.document ) );
        ASSERT_TRUE( rig.board->Drop( "step", payload, place, rig.outcome ) && 3 == rig.CountOf( "step" ) && rig.board->Undo() );
        const CBoardConnectorRoute* route = rig.board->GetRoutes().FindRoute( connection );
        ASSERT_TRUE( GUCEF_NULL != route && rig.board->HitTestDrop( "step", route->GetLabelPosition().x, route->GetLabelPosition().y, place ) && BOARDPLACEKIND_CONNECTOR == place.GetKind() && connection == place.GetElementId() );
        ASSERT_TRUE( rig.board->Drop( "step", payload, place, rig.outcome ) && 2 == rig.CountOf( CBoardElementType::Connector ) && rig.board->Undo() && before.IsEqual( rig.document ) );
        const EBoardPlaceKind kinds[] = { BOARDPLACEKIND_ZONE, BOARDPLACEKIND_ELEMENT, BOARDPLACEKIND_PORT, BOARDPLACEKIND_EMPTY, BOARDPLACEKIND_CONNECTOR };
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( handler.kinds.end() != std::find( handler.kinds.begin(), handler.kinds.end(), kinds[ i ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: no sequence of edits leaves a connection without its port" )
    try
    {
        for ( UInt32 seed=1; seed<=6; ++seed )
        {
            CTestBoard rig;
            TestPixels::CRandom random( seed * 31 );
            CBoardSelection& selection = rig.board->GetView().GetSelection();
            for ( UInt32 step=0; step<250; ++step )
            {
                GUCEF::vector< UInt64 > nodes;
                GUCEF::vector< UInt64 > connectors;
                GUCEF::vector< UInt64 > ids;
                rig.document.GetElementIds( ids );
                for ( size_t i=0; i<ids.size(); ++i )
                    ( CBoardContext::IsConnector( *rig.Find( ids[ i ] ) ) ? connectors : nodes ).push_back( ids[ i ] );
                const UInt32 kind = random.Next() % 12;
                const UInt64 node = nodes.empty() ? 0 : nodes[ random.Next() % nodes.size() ];
                const UInt64 other = nodes.empty() ? 0 : nodes[ random.Next() % nodes.size() ];
                const UInt64 connector = connectors.empty() ? 0 : connectors[ random.Next() % connectors.size() ];
                const char* const outputs[] = { "out", "extra" };
                const char* const output = outputs[ random.Next() % 2 ];
                CSceneOperation batch;
                if ( kind < 3 || 0 == node )
                    rig.Add( random.Next() % 2 ? "step" : "choice", random.Next() % 900, random.Next() % 900 );
                else
                if ( kind < 6 )
                    rig.Connect( node, other, output );
                else
                if ( 6 == kind )
                    rig.Set( node, "hasExtra", CSceneValue::FromBoolean( random.Next() % 2 == 0 ) );
                else
                if ( 7 == kind )
                {
                    selection.Set( random.Next() % 2 && 0 != connector ? connector : node );
                    if ( CBoardCommands::MakeDelete( *rig.board, batch ) )
                        rig.Propose( batch );
                }
                else
                if ( 8 == kind && 0 != connector )
                {
                    const bool source = random.Next() % 2 == 0;
                    if ( CBoardCommands::MakeReconnect( *rig.board, connector, source, CBoardConnectorEnd::AtPort( node, source ? output : "in" ), batch ) )
                        rig.Propose( batch );
                }
                else
                if ( 9 == kind )
                {
                    selection.Set( node );
                    selection.Add( other );
                    if ( CBoardCommands::MakeDuplicate( *rig.board, 16, 16, batch ) )
                        rig.Propose( batch );
                }
                else
                if ( 10 == kind )
                    random.Next() % 3 ? rig.board->Undo() : rig.board->Redo();
                else
                if ( 0 != connector )
                {
                    batch = CSceneOperation::MakeBatch( "order" );
                    if ( CBoardConnectionOrder::MakeMoveTo( rig.document, connector, 1 + random.Next() % 4, batch ) )
                        rig.Propose( batch );
                }
                ASSERT_TRUE( IsWhole( rig ) );
            }
            // the routes that were kept up to date are those of a new board
            CBoardController fresh( rig.context );
            GUCEF::vector< UInt64 > ids;
            rig.document.GetElementIds( ids );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                const CBoardConnectorRoute* kept = rig.board->GetRoutes().FindRoute( ids[ i ] );
                const CBoardConnectorRoute* made = fresh.GetRoutes().FindRoute( ids[ i ] );
                ASSERT_TRUE( ( GUCEF_NULL == kept ) == ( GUCEF_NULL == made ) );
                if ( GUCEF_NULL != kept && GUCEF_NULL != made )
                {
                    ASSERT_TRUE( kept->GetPoints().size() == made->GetPoints().size() );
                    for ( size_t n=0; n<kept->GetPoints().size(); ++n )
                        ASSERT_TRUE( kept->GetPoints()[ n ].x == made->GetPoints()[ n ].x && kept->GetPoints()[ n ].y == made->GetPoints()[ n ].y );
                }
            }
            ASSERT_TRUE( fresh.GetIndex().GetCount() == rig.board->GetIndex().GetCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
