/*
 *  gucefGUI_TestApp: Tests of the editing of a graph on the diagram canvas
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

#include "gucefVECTORGFX_CBoardChangeOutcome.h"

#include "gucefVECTORGFX_CBoardCommands.h"

#include "gucefVECTORGFX_CSceneHitTester.h"

#include "gucefVECTORGFX_CSceneProperties.h"

#include "gucefVECTORGFX_CIBoardDropHandler.h"

#include "gucefGUI_CSecretInput.h"

#include "gucefGUI_CTextEditor.h"

#include "gucefGUI_TestDiagramEditing.h"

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

CORE::CString TestClipboard;

bool
ReadTestClipboard( char* dest, UInt32 size, UInt32* written )
{
    const UInt32 length = TestClipboard.ByteSize() - 1;
    if ( GUCEF_NULL != written )
        *written = length + 1;
    if ( 0 == length || size < length + 1 )
        return false;
    memcpy( dest, TestClipboard.C_String(), length + 1 );
    return true;
}

bool
WriteTestClipboard( const char* text )
{
    TestClipboard = text;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Makes a step for everything of the kind "step" */
class CTestStepDrop : public CIBoardDropHandler
{
    public:

    CTestStepDrop( CDiagramRig& forRig ) : CIBoardDropHandler(), rig( forRig ) {}

    virtual bool CanDrop( const CBoardContext& context, const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE
    {
        reason = "Only steps can be dropped";
        return kind == "step";
    }
    virtual bool Drop( const CBoardContext& context, const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CSceneOperation& batch ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt64 id = 0;
        return CBoardCommands::MakeCreate( *rig.board, "step", place, id, batch );
    }

    CDiagramRig& rig;

    private:

    CTestStepDrop( const CTestStepDrop& src );
    CTestStepDrop& operator=( const CTestStepDrop& src );
};

/*-------------------------------------------------------------------------*/

/** A canvas with the sample in a context of its own */
class CEditingScene
{
    public:

    CEditingScene( void )
        : contextPtr( GUITEST::CreateFormContext() ), rig(), isReady( false )
    {
        rig.AddSample();
        isReady = !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() );
        if ( isReady )
            rig.Frames();
        GUI::CSecretInput::SetClipboardReader( &ReadTestClipboard );
        GUI::CSecretInput::SetClipboardWriter( &WriteTestClipboard );
    }

    ~CEditingScene()
    {
        GUI::CSecretInput::SetClipboardReader( GUCEF_NULL );
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
    }

    void Type( const char* text )
    {
        rig.gui->InjectText( text );
        rig.Frames( 1 );
    }

    GUI::TGuiContextPtr contextPtr;
    CDiagramRig rig;
    bool isReady;

    private:

    CEditingScene( const CEditingScene& src );
    CEditingScene& operator=( const CEditingScene& src );
};

/*-------------------------------------------------------------------------*/

/** The properties that hold an order, of every element, as one text */
CORE::CString
GetOrderKeys( const CDiagramRig& rig )
{
    GUCEF::vector< UInt64 > ids;
    rig.document.GetElementIds( ids );
    CORE::CString keys;
    for ( size_t i=0; i<ids.size(); ++i )
        keys += CORE::UInt64ToString( ids[ i ] ) + "=" + rig.GetText( ids[ i ], CSceneProperties::ConnectionOrder ) + ";";
    return keys;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiDiagramEditingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.DiagramEditing" );

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Dragging moves the selection, with Shift what is below as well, and with Alt a copy" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        Float64 x = 0.0, y = 0.0, childX = 0.0, childY = 0.0;
        rig.document.FindElement( rig.second )->GetPosition( x, y );
        rig.document.FindElement( rig.fourth )->GetPosition( childX, childY );
        const CORE::CString keys = GetOrderKeys( rig );
        Int32 fromX = 0;
        Int32 fromY = 0;
        rig.GetPixel( rig.second, 0.5, 0.15, fromX, fromY );
        rig.Drag( fromX, fromY, fromX, fromY + 160 );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y + 160.0 ) && rig.HasPosition( rig.fourth, childX, childY ) );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y ) );
        rig.Drag( fromX, fromY, fromX, fromY + 80, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y + 80.0 ) && rig.HasPosition( rig.fourth, childX, childY + 80.0 ) );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y ) && rig.HasPosition( rig.fourth, childX, childY ) );
        rig.Drag( fromX, fromY, fromX + 80, fromY + 160, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( 6 == rig.CountOf( "step" ) && rig.HasPosition( rig.second, x, y ) );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 5 == rig.CountOf( "step" ) );

        // by the keyboard, and Escape while the button is down
        rig.board->GetView().GetSelection().Set( rig.second );
        rig.Key( INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y + 8.0 ) && rig.HasPosition( rig.fourth, childX, childY ) );
        rig.Key( INPUT::KEYCODE_UP, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y ) && rig.HasPosition( rig.fourth, childX, childY - 8.0 ) );
        rig.gui->InjectMouseMove( fromX, fromY );
        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        rig.gui->InjectMouseMove( fromX + 50, fromY + 90 );
        rig.Key( INPUT::KEYCODE_ESCAPE );
        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( rig.HasPosition( rig.second, x, y ) );
        ASSERT_TRUE( GetOrderKeys( rig ) == keys );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Elements are selected by a click, a box, all of them and along the connections" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        const CBoardSelection& selection = rig.board->GetView().GetSelection();
        GUITEST::CEventRecorder selected( rig.canvas, GUI::CDiagramCanvas::SelectionChangedEvent );
        rig.ClickOn( rig.first );
        ASSERT_TRUE( 1 == selection.GetIds().size() && selection.Contains( rig.first ) && 1 == selected.count );
        rig.gui->InjectKey( INPUT::KEYCODE_LCONTROL, true, INPUT::KEYMOD_CTRL );
        rig.ClickOn( rig.fifth );
        ASSERT_TRUE( 2 == selection.GetIds().size() );
        rig.ClickOn( rig.fifth );
        rig.gui->InjectKey( INPUT::KEYCODE_LCONTROL, false, 0 );
        ASSERT_TRUE( 1 == selection.GetIds().size() );
        rig.Drag( 485, 20, 635, 250 );
        ASSERT_TRUE( 2 == selection.GetIds().size() && selection.Contains( rig.fourth ) && selection.Contains( rig.fifth ) );
        rig.Key( INPUT::KEYCODE_A, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( selection.GetIds().size() >= 9 );
        rig.Key( INPUT::KEYCODE_ESCAPE );
        ASSERT_TRUE( selection.GetIds().empty() );

        rig.ClickOn( rig.first );
        rig.Key( INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( selection.GetPrimary() == rig.second );
        rig.Key( INPUT::KEYCODE_DOWN, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( selection.GetPrimary() == rig.third );
        rig.Key( INPUT::KEYCODE_LEFT, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( selection.GetPrimary() == rig.first );
        rig.Key( INPUT::KEYCODE_TAB );
        ASSERT_TRUE( selection.GetPrimary() != rig.first && rig.canvas->HasFocus() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Connections are drawn from port to port, refused with a reason, and dropped for the search" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        const UInt64 added = rig.Add( "step", 504.0, 264.0, "New" );
        rig.Frames( 1 );
        const UInt32 connections = rig.CountOf( "connector" );
        Int32 fromX = 0, fromY = 0, toX = 0, toY = 0;
        ASSERT_TRUE( rig.GetPortPixel( rig.third, "out", fromX, fromY ) && rig.GetPortPixel( added, "in", toX, toY ) );
        rig.Drag( fromX, fromY, toX, toY );
        ASSERT_TRUE( connections + 1 == rig.CountOf( "connector" ) );

        // the input of the second step has one already
        GUITEST::CEventRecorder message( rig.canvas, GUI::CDiagramCanvas::MessageEvent );
        const UInt64 revision = rig.document.GetRevision();
        ASSERT_TRUE( rig.GetPortPixel( rig.second, "in", toX, toY ) );
        rig.Drag( fromX, fromY, toX, toY );
        ASSERT_TRUE( rig.document.GetRevision() == revision && 1 == message.count );
        ASSERT_TRUE( GUCEF_NULL != message.Last< CORE::TCloneableString >() && !message.Last< CORE::TCloneableString >()->GetData().IsNULLOrEmpty() );

        // the new connection is selected: its end would be taken
        rig.Key( INPUT::KEYCODE_ESCAPE );
        GUITEST::CEventRecorder search( rig.canvas, GUI::CDiagramCanvas::SearchRequestedEvent );
        rig.Drag( fromX, fromY, 410, 450 );
        ASSERT_TRUE( 1 == search.count && rig.document.GetRevision() == revision );
        CBoardPlace place;
        CBoardConnectorEnd end;
        bool endIsSource = false;
        rig.canvas->GetSearchRequest( place, end, endIsSource );
        ASSERT_TRUE( end.GetElementId() == rig.third && endIsSource );
        ASSERT_TRUE( rig.canvas->CreateForSearch( "step" ) && 7 == rig.CountOf( "step" ) && connections + 2 == rig.CountOf( "connector" ) );
        ASSERT_TRUE( rig.canvas->RunAction( "undo" ) && 6 == rig.CountOf( "step" ) && connections + 1 == rig.CountOf( "connector" ) );

        // by the keyboard: the ends that are allowed are gone through, and Enter takes one
        const UInt64 other = rig.Add( "step", 40.0, 224.0, "Other" );
        rig.board->GetView().GetSelection().Set( rig.third );
        rig.canvas->SetFocus();
        ASSERT_TRUE( rig.canvas->RunAction( "connect" ) );
        rig.Frames( 1 );
        rig.Key( INPUT::KEYCODE_RETURN );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 0 != other && connections + 2 == rig.CountOf( "connector" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Texts and the number of a connection are edited in place" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        rig.ClickOn( rig.third );
        rig.Key( INPUT::KEYCODE_F2 );
        ASSERT_TRUE( rig.canvas->IsEditingText() && GUCEF_NULL != rig.canvas->GetTextField() && rig.canvas->GetTextField()->HasFocus() && rig.canvas->GetTextField()->GetText() == "Count" );
        scene.Type( "Total" );
        rig.Key( INPUT::KEYCODE_ESCAPE );
        ASSERT_FALSE( rig.canvas->IsEditingText() );
        ASSERT_TRUE( rig.GetText( rig.third, CSceneProperties::Name ) == "Count" && rig.canvas->HasFocus() );
        rig.Key( INPUT::KEYCODE_F2 );
        scene.Type( "Total" );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( !rig.canvas->IsEditingText() && rig.GetText( rig.third, CSceneProperties::Name ) == "Total" );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( rig.GetText( rig.third, CSceneProperties::Name ) == "Count" );

        // a row by a double click, and a click beside it takes the text
        Int32 x = 0;
        Int32 y = 0;
        rig.GetPixel( rig.row, 0.5, 0.5, x, y );
        rig.Click( x, y );
        GUITEST::ClickAt( rig.gui, x, y );
        rig.Frames( 1 );
        ASSERT_TRUE( rig.canvas->IsEditingText() );
        scene.Type( "By date" );
        rig.Click( 30, 440 );
        ASSERT_TRUE( !rig.canvas->IsEditingText() && rig.GetText( rig.row, CSceneProperties::Name ) == "By date" );

        // the number of a connection: the others move on
        CSceneRect label;
        ASSERT_TRUE( CSceneHitTester::GetOrderLabelRect( *rig.board, rig.toThird, label ) && 2 == rig.board->GetOrderNumber( rig.toThird ) );
        x = rig.canvas->GetRect().left + (Int32) ( label.GetX() + label.GetWidth() * 0.5 );
        y = rig.canvas->GetRect().top + (Int32) ( label.GetY() + label.GetHeight() * 0.5 );
        rig.Click( x, y );
        GUITEST::ClickAt( rig.gui, x, y );
        rig.Frames( 1 );
        ASSERT_TRUE( rig.canvas->IsEditingText() );
        scene.Type( "1" );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 1 == rig.board->GetOrderNumber( rig.toThird ) && 2 == rig.board->GetOrderNumber( rig.toSecond ) );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 2 == rig.board->GetOrderNumber( rig.toThird ) && 1 == rig.board->GetOrderNumber( rig.toSecond ) );
        rig.board->GetView().GetSelection().Set( rig.toThird );
        ASSERT_TRUE( rig.canvas->IsActionAvailable( "earlier" ) && rig.canvas->RunAction( "earlier" ) && 1 == rig.board->GetOrderNumber( rig.toThird ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Cut, copy and paste go through the clipboard, and a text that is no diagram is refused" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        TestClipboard = CORE::CString();
        rig.board->GetView().GetSelection().Set( rig.second );
        rig.board->GetView().GetSelection().Add( rig.fourth );
        const UInt32 connections = rig.CountOf( "connector" );
        const UInt32 rows = rig.CountOf( "check" );
        rig.Key( INPUT::KEYCODE_C, INPUT::KEYMOD_CTRL );
        ASSERT_FALSE( TestClipboard.IsNULLOrEmpty() );
        rig.gui->InjectMouseMove( 200, 420 );
        rig.Key( INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 7 == rig.CountOf( "step" ) && connections + 1 == rig.CountOf( "connector" ) && rows + 2 == rig.CountOf( "check" ) );
        rig.Key( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 5 == rig.CountOf( "step" ) && connections == rig.CountOf( "connector" ) && rows == rig.CountOf( "check" ) );
        rig.board->GetView().GetSelection().Set( rig.fifth );
        rig.Key( INPUT::KEYCODE_X, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 4 == rig.CountOf( "step" ) && connections - 1 == rig.CountOf( "connector" ) );
        rig.Key( INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 5 == rig.CountOf( "step" ) );

        GUITEST::CEventRecorder message( rig.canvas, GUI::CDiagramCanvas::MessageEvent );
        const UInt64 revision = rig.document.GetRevision();
        TestClipboard = "a text of another program";
        rig.Key( INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 1 == message.count && rig.document.GetRevision() == revision );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: The menu is asked for with the selection it is about, by the right button and by the key" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        GUITEST::CEventRecorder menu( rig.canvas, GUI::CDiagramCanvas::MenuRequestedEvent );
        Int32 x = 0, y = 0, menuX = 0, menuY = 0;
        rig.GetPixel( rig.fifth, 0.5, 0.2, x, y );
        GUITEST::ClickAt( rig.gui, x, y, GUI::MOUSEBUTTON_RIGHT );
        rig.canvas->GetMenuPosition( menuX, menuY );
        ASSERT_TRUE( 1 == menu.count && rig.board->GetView().GetSelection().GetPrimary() == rig.fifth && menuX == x && menuY == y );
        rig.Key( INPUT::KEYCODE_APPS );
        ASSERT_TRUE( 2 == menu.count );
        GUITEST::ClickAt( rig.gui, 620, 460, GUI::MOUSEBUTTON_RIGHT );
        ASSERT_TRUE( 3 == menu.count && rig.board->GetView().GetSelection().GetIds().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Folding by the mark and by the keys leaves the document as it is" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        const UInt64 revision = rig.document.GetRevision();
        CSceneRect mark;
        ASSERT_TRUE( CSceneHitTester::GetSymbolRect( *rig.board, rig.second, BOARDPLACEKIND_FOLD_MARK, 0, mark ) );
        rig.Click( rig.canvas->GetRect().left + (Int32) ( mark.GetX() + mark.GetWidth() * 0.5 ), rig.canvas->GetRect().top + (Int32) ( mark.GetY() + mark.GetHeight() * 0.5 ) );
        ASSERT_TRUE( rig.board->GetView().GetFolding().IsFolded( rig.second ) && !rig.board->IsVisible( rig.fourth ) && rig.board->IsVisible( rig.third ) );
        rig.board->GetView().GetSelection().Set( rig.second );
        ASSERT_TRUE( rig.canvas->IsActionAvailable( "unfold" ) && !rig.canvas->IsActionAvailable( "fold" ) );
        rig.Key( INPUT::KEYCODE_ADD );
        ASSERT_TRUE( !rig.board->GetView().GetFolding().IsFolded( rig.second ) && rig.board->IsVisible( rig.fourth ) );
        rig.Key( INPUT::KEYCODE_SUBTRACT );
        ASSERT_TRUE( rig.board->GetView().GetFolding().IsFolded( rig.second ) && rig.canvas->RunAction( "unfoldAll" ) && !rig.board->GetView().GetFolding().IsFolded( rig.second ) );
        ASSERT_TRUE( rig.document.GetRevision() == revision );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Actions change the board by name, and no layout or alignment changes an order" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        const CORE::CString keys = GetOrderKeys( rig );
        const char* arrangements[] = { "treeRight", "treeDown", "layoutRight", "layoutDown", "alignLeft", "alignRight", "alignTop", "alignBottom", "alignCenter", "front", "back" };
        for ( size_t i=0; i<sizeof( arrangements ) / sizeof( arrangements[ 0 ] ); ++i )
        {
            CBoardSelection& selection = rig.board->GetView().GetSelection();
            selection.Set( rig.third );
            selection.Add( rig.fourth );
            const UInt64 revision = rig.document.GetRevision();
            ASSERT_TRUE( rig.canvas->IsActionAvailable( arrangements[ i ] ) && rig.canvas->RunAction( arrangements[ i ] ) );
            ASSERT_TRUE( GetOrderKeys( rig ) == keys );
            if ( rig.document.GetRevision() != revision )
                ASSERT_TRUE( rig.canvas->RunAction( "undo" ) );
        }

        // the anchor stays on its pixel
        rig.board->GetView().GetSelection().Set( rig.fifth );
        Int32 x = 0, y = 0, afterX = 0, afterY = 0;
        rig.GetPixel( rig.fifth, 0.0, 0.0, x, y );
        ASSERT_TRUE( rig.canvas->RunAction( "treeDown" ) );
        rig.GetPixel( rig.fifth, 0.0, 0.0, afterX, afterY );
        ASSERT_TRUE( abs( x - afterX ) <= 1 && abs( y - afterY ) <= 1 );
        rig.canvas->RunAction( "undo" );

        rig.board->GetView().GetSelection().Set( rig.fourth );
        rig.board->GetView().GetSelection().Add( rig.fifth );
        ASSERT_TRUE( rig.canvas->RunAction( "group" ) && 1 == rig.CountOf( "group" ) && rig.canvas->RunAction( "ungroup" ) && 0 == rig.CountOf( "group" ) );
        rig.board->GetView().GetSelection().Set( rig.fourth );
        ASSERT_TRUE( rig.canvas->RunAction( "duplicate" ) && 6 == rig.CountOf( "step" ) && rig.canvas->RunAction( "delete" ) && 5 == rig.CountOf( "step" ) );
        ASSERT_TRUE( rig.canvas->RunAction( "zoomIn" ) && rig.canvas->RunAction( "zoomOut" ) && rig.canvas->RunAction( "fitAll" ) && rig.canvas->RunAction( "selectAll" ) && rig.canvas->RunAction( "fitSelection" ) );
        const char* switches[] = { "orderArrows", "follow", "grid" };
        for ( int i=0; i<3; ++i )
        {
            const bool before = rig.canvas->IsActionOn( switches[ i ] );
            ASSERT_TRUE( rig.canvas->RunAction( switches[ i ] ) && rig.canvas->IsActionOn( switches[ i ] ) != before );
        }
        ASSERT_TRUE( rig.canvas->RunAction( "tool:connect" ) && rig.canvas->IsActionOn( "tool:connect" ) && rig.canvas->RunAction( "tool:select" ) );
        ASSERT_FALSE( rig.canvas->RunAction( "tool:other" ) || rig.canvas->RunAction( "other" ) );
        rig.Frames( 3 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Something is dropped at a place, and what the application refuses changes nothing" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        CTestStepDrop handler( rig );
        CORE::CDataNode payload( "Payload" );
        ASSERT_FALSE( rig.canvas->DropAt( "step", payload, 200, 400 ) );
        rig.context.SetDropHandler( &handler );
        GUITEST::CEventRecorder message( rig.canvas, GUI::CDiagramCanvas::MessageEvent );
        const UInt64 revision = rig.document.GetRevision();
        ASSERT_FALSE( rig.canvas->CanDropAt( "picture", payload, 200, 400 ) || rig.canvas->DropAt( "picture", payload, 200, 400 ) );
        ASSERT_TRUE( rig.document.GetRevision() == revision && 1 == message.count && message.Last< CORE::TCloneableString >()->GetData() == "Only steps can be dropped" );
        ASSERT_TRUE( rig.canvas->CanDropAt( "step", payload, 200, 400 ) && rig.canvas->DropAt( "step", payload, 200, 400 ) && 6 == rig.CountOf( "step" ) );
        ASSERT_FALSE( rig.canvas->DropAt( "step", payload, 2000, 400 ) );
        rig.context.SetDropHandler( GUCEF_NULL );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: An element is made at a place: a row on a node, and a node in a connection" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        const UInt32 connections = rig.CountOf( "connector" );
        const UInt32 rows = rig.CountOf( "check" );
        Int32 x = 0;
        Int32 y = 0;
        rig.GetPixel( rig.fifth, 0.5, 0.5, x, y );
        ASSERT_TRUE( rig.canvas->CreateAt( "check", x, y ) && rows + 1 == rig.CountOf( "check" ) );
        ASSERT_FALSE( rig.canvas->CreateAt( "check", 200, 430 ) );
        ASSERT_TRUE( rows + 1 == rig.CountOf( "check" ) );

        // the straight line from the second to the fourth
        Int32 fromX = 0, fromY = 0, toX = 0, toY = 0;
        ASSERT_TRUE( rig.GetPortPixel( rig.second, "out", fromX, fromY ) && rig.GetPortPixel( rig.fourth, "in", toX, toY ) );
        ASSERT_TRUE( rig.canvas->CreateAt( "step", fromX + ( toX - fromX ) * 2 / 5, fromY + ( toY - fromY ) * 2 / 5 ) );
        ASSERT_TRUE( 6 == rig.CountOf( "step" ) && connections + 1 == rig.CountOf( "connector" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: Rights keep the board as it is, and keys that nobody uses go to the application" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady );
        GUITEST::CEventRecorder keys( rig.canvas, GUI::CDiagramCanvas::UnusedKeyEvent );
        rig.Key( INPUT::KEYCODE_F7 );
        ASSERT_TRUE( 1 == keys.count && INPUT::KEYCODE_F7 == keys.Last< GUI::CKeyEventData >()->keyCode );
        rig.Key( INPUT::KEYCODE_TAB );
        ASSERT_TRUE( 1 == keys.count );

        rig.context.SetRights( CBoardRights::MakeReadOnly() );
        const UInt64 revision = rig.document.GetRevision();
        rig.ClickOn( rig.second );
        ASSERT_TRUE( rig.board->GetView().GetSelection().GetPrimary() == rig.second );
        Int32 x = 0;
        Int32 y = 0;
        rig.GetPixel( rig.second, 0.5, 0.15, x, y );
        rig.Drag( x, y, x + 40, y + 80 );
        rig.Key( INPUT::KEYCODE_DELETE );
        rig.Key( INPUT::KEYCODE_F2 );
        rig.Key( INPUT::KEYCODE_D, INPUT::KEYMOD_CTRL );
        rig.canvas->RunAction( "treeDown" );
        rig.canvas->RunAction( "paste" );
        rig.canvas->CreateAt( "step", 200, 430 );
        ASSERT_TRUE( rig.document.GetRevision() == revision && !rig.canvas->IsEditingText() );
        ASSERT_TRUE( rig.canvas->RunAction( "fitAll" ) && rig.canvas->RunAction( "fold" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram editing: The nodes glide to their places after a layout, until there is input" )
    try
    {
        CEditingScene scene;
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.isReady && 0 == rig.canvas->GetLayoutTransition() );
        rig.canvas->SetLayoutTransition( 200 );
        rig.board->GetView().GetSelection().Set( rig.fifth );
        Int32 beforeX = 0, beforeY = 0, x = 0, y = 0, endX = 0, endY = 0;
        rig.GetPixel( rig.first, 0.0, 0.0, beforeX, beforeY );
        ASSERT_TRUE( rig.canvas->RunAction( "treeDown" ) );
        const UInt64 revision = rig.document.GetRevision();
        rig.GetPixel( rig.first, 0.0, 0.0, x, y );
        ASSERT_TRUE( abs( x - beforeX ) <= 1 && abs( y - beforeY ) <= 1 );
        rig.Frames( 5 );
        rig.GetPixel( rig.first, 0.0, 0.0, x, y );
        ASSERT_TRUE( abs( x - beforeX ) > 1 || abs( y - beforeY ) > 1 );
        rig.Frames( 12 );
        rig.GetPixel( rig.first, 0.0, 0.0, endX, endY );
        ASSERT_TRUE( endX != x || endY != y );
        ASSERT_TRUE( rig.board->GetMeasure().GetPreviewOffsets().empty() && rig.document.GetRevision() == revision );
        const UInt32 paints = rig.canvas->GetPaintCount();
        rig.Frames( 10 );
        ASSERT_TRUE( rig.canvas->GetPaintCount() <= paints + 1 );

        ASSERT_TRUE( rig.canvas->RunAction( "treeRight" ) && !rig.board->GetMeasure().GetPreviewOffsets().empty() );
        rig.Key( INPUT::KEYCODE_ESCAPE );
        ASSERT_TRUE( rig.board->GetMeasure().GetPreviewOffsets().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
