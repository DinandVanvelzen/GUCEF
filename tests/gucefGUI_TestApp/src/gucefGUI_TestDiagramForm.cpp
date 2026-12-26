/*
 *  gucefGUI_TestApp: Tests of the diagram form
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

#include "gucefVECTORGFX_CSceneLayer.h"

#include "gucefVECTORGFX_CSceneProperties.h"

#include "gucefGUI_CDiagramForm.h"

#include "gucefGUI_CDiagramNodeSearchForm.h"

#include "gucefGUI_TestDiagramForm.h"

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

/** The form with the sample */
class CDiagramFormScene : public GUITEST::CFormScene
{
    public:

    CDiagramFormScene( void ) : GUITEST::CFormScene(), rig(), form( GUCEF_NULL ) {}

    virtual ~CDiagramFormScene()
    {
        GUCEF_DELETE form;
        rig.canvas = GUCEF_NULL;
    }

    bool Show( GUI::CGUIContext* context, const GUI::CDiagramFormOptions& options )
    {
        rig.gui = context;
        rig.AddSample();
        form = GUCEF_NEW GUI::CDiagramForm( context );
        form->SetOptions( options );
        form->SetDocumentTitle( "Sample" );
        if ( rig.context.GetFont().IsNULL() || !form->Build( GUITEST::MakeScreen( context ) ) )
            return false;
        form->SetBoard( rig.board );
        rig.canvas = form->GetCanvas();
        rig.Frames();
        return GUCEF_NULL != rig.canvas;
    }

    GUI::CListbox* List( const char* name ) { return form->GetWidgetAs< GUI::CListbox >( name ); }

    CORE::CString Text( const char* name )
    {
        GUI::CWidget* widget = form->GetWidget( name );
        return GUCEF_NULL != widget ? widget->GetProperty( "Text" ) : CORE::CString();
    }

    /** The pixel at a row of a list; false for a text that is not there */
    bool RowAt( const char* name, const CORE::CString& text, Int32& x, Int32& y )
    {
        GUI::CListbox* list = List( name );
        if ( GUCEF_NULL == list )
            return false;
        const GUI::CListbox::TStringVector items = list->GetItems();
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( items[ i ].HasSubstr( text ) < 0 )
                continue;
            list->ScrollToRow( (Int32) i );
            rig.Frames( 1 );
            const Int32 scrolled = list->GetIntProperty( "ScrollPosition" );
            x = list->GetRect().left + 20;
            y = list->GetRect().top + ( (Int32) i - scrolled ) * list->GetRowHeight() + list->GetRowHeight() / 2;
            return true;
        }
        return false;
    }

    void ClickButton( const char* name )
    {
        rig.gui->RenderFrame( 600 );
        GUITEST::ClickWidget( rig.gui, form->GetWidget( name ) );
        rig.Frames( 1 );
    }

    /** Down, up and Enter until the item of the open menu is taken */
    bool ChooseFromMenu( const char* text )
    {
        GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( rig.gui->GetPopup() );
        if ( GUCEF_NULL == menu )
            return false;
        rig.gui->FlushChanges();
        const GUI::CPopupMenu::TStringVector items = menu->GetItems();
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( items[ i ].HasSubstr( text ) != 0 || !menu->IsItemSelectable( (Int32) i ) )
                continue;
            for ( Int32 y=0; y<menu->GetRect().height; ++y )
            {
                if ( menu->GetRowAt( y ) == (Int32) i )
                {
                    rig.Click( menu->GetRect().left + 8, menu->GetRect().top + y + 2 );
                    return true;
                }
            }
        }
        return false;
    }

    CDiagramRig rig;
    GUI::CDiagramForm* form;
};

/*-------------------------------------------------------------------------*/

GUITEST::CFormScene*
BuildDiagramFormScene( GUI::CGUIContext* context )
{
    CDiagramFormScene* scene = GUCEF_NEW CDiagramFormScene();
    if ( scene->Show( context, GUI::CDiagramFormOptions() ) )
    {
        scene->rig.canvas->FitAll();
        scene->rig.board->GetView().GetSelection().Set( scene->rig.second );
        return scene;
    }
    GUCEF_DELETE scene;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** A context with room for all parts */
GUI::TGuiContextPtr
CreateLargeContext( void )
{
    GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
    if ( !contextPtr.IsNULL() )
        contextPtr->AsGUIContext()->SetLogicalResolution( 1400, 900 );
    return contextPtr;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiDiagramFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.DiagramForm" );

    RunFormRenderTests( "diagram form", &BuildDiagramFormScene, 100 );

    GUCEF_TESTFW_TESTCASE( "Diagram form: Every part can be left out, and the canvas is always there" )
    try
    {
        const char* parts[] = { "ToolBar", "Palette", "Layers", "InspectorHolder", "Problems" };
        for ( UInt32 mask=0; mask<32; ++mask )
        {
            GUI::TGuiContextPtr contextPtr = CreateLargeContext();
            ASSERT_FALSE( contextPtr.IsNULL() );
            GUI::CDiagramFormOptions options;
            options.SetHasToolBar( 0 != ( mask & 1 ) );
            options.SetHasPalette( 0 != ( mask & 2 ) );
            options.SetHasLayerList( 0 != ( mask & 4 ) );
            options.SetHasInspector( 0 != ( mask & 8 ) );
            options.SetHasProblemList( 0 != ( mask & 16 ) );
            CDiagramFormScene scene;
            ASSERT_TRUE( scene.Show( contextPtr->AsGUIContext(), options ) );
            for ( UInt32 i=0; i<5; ++i )
                ASSERT_TRUE( ( GUCEF_NULL != scene.form->GetWidget( parts[ i ] ) ) == ( 0 != ( mask & ( 1u << i ) ) ) );
            ASSERT_TRUE( scene.rig.canvas->GetRect().width > 400 && scene.rig.canvas->GetRect().height > 400 && scene.rig.canvas->GetPaintCount() > 0 );
            ASSERT_TRUE( 0 == mask || 0 != ( mask & 1 ) || scene.Text( "DocumentTitle" ).IsNULLOrEmpty() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: Elements are drawn where the pointer finds them" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        const UInt64 note = rig.Add( "note", 32.0, 40.0, "" );
        rig.board->GetView().GetViewport().SetOrigin( 0.0, 0.0 );
        rig.Frames( 3 );
        ASSERT_TRUE( rig.canvas->GetRect().left > 50 && rig.canvas->GetRect().top > 20 );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( rig.gui->CaptureFrame( pixels ) && !pixels.IsNULL() );
        for ( int i=0; i<2; ++i )
        {
            // the note is light, and the board beside it is dark
            Int32 x = 0;
            Int32 y = 0;
            rig.GetPixel( note, 0 == i ? 0.05 : -0.05, 0.9, x, y );
            const UInt8* pixel = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( y * (Int32) pixels->GetWidthInPixels() + x ) * (Int32) pixels->GetSizeOfPixelInBytes();
            ASSERT_TRUE( ( pixel[ 0 ] > 200 ) == ( 0 == i ) );
        }
        Int32 x = 0;
        Int32 y = 0;
        rig.GetPixel( note, 0.05, 0.9, x, y );
        rig.Click( x, y );
        ASSERT_TRUE( rig.board->GetView().GetSelection().GetPrimary() == note );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: The tool bar and the menus run the actions of the canvas" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.Text( "DocumentTitle" ) == "Sample" );
        ASSERT_FALSE( scene.form->GetWidget( "Redo" )->IsEffectivelyEnabled() || scene.form->GetWidget( "Delete" )->IsEffectivelyEnabled() );
        rig.ClickOn( rig.fifth );
        rig.Frames( 2 );
        ASSERT_TRUE( scene.form->GetWidget( "Delete" )->IsEffectivelyEnabled() );
        scene.ClickButton( "Delete" );
        ASSERT_TRUE( 4 == rig.CountOf( "step" ) && rig.canvas->HasFocus() );
        rig.Frames( 2 );
        scene.ClickButton( "Undo" );
        ASSERT_TRUE( 5 == rig.CountOf( "step" ) );
        rig.Frames( 2 );
        scene.ClickButton( "Redo" );
        ASSERT_TRUE( 4 == rig.CountOf( "step" ) );
        scene.ClickButton( "ToolConnect" );
        ASSERT_TRUE( rig.canvas->IsActionOn( "tool:connect" ) );
        scene.ClickButton( "ToolSelect" );
        ASSERT_TRUE( rig.canvas->IsActionOn( "tool:select" ) );

        rig.ClickOn( rig.fourth );
        scene.ClickButton( "Edit" );
        ASSERT_TRUE( scene.ChooseFromMenu( "Duplicate" ) && 5 == rig.CountOf( "step" ) );
        const bool grid = rig.canvas->IsGridVisible();
        scene.ClickButton( "View" );
        ASSERT_TRUE( scene.ChooseFromMenu( "Grid" ) && rig.canvas->IsGridVisible() != grid );
        scene.ClickButton( "Arrange" );
        ASSERT_FALSE( scene.ChooseFromMenu( "Ungroup" ) );
        ASSERT_TRUE( scene.ChooseFromMenu( "Tree to the right" ) );

        // the menu of the right button
        rig.canvas->RunAction( "fitAll" );
        Int32 x = 0;
        Int32 y = 0;
        rig.GetPixel( rig.second, 0.5, 0.15, x, y );
        rig.gui->RenderFrame( 600 );
        GUITEST::ClickAt( rig.gui, x, y, GUI::MOUSEBUTTON_RIGHT );
        ASSERT_TRUE( scene.ChooseFromMenu( "Fold" ) && rig.board->GetView().GetFolding().IsFolded( rig.second ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: The palette is searched, and its types are made by a click, a drag and Enter" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        Int32 x = 0;
        Int32 y = 0;
        ASSERT_TRUE( scene.RowAt( "Palette", "Ellipse", x, y ) && scene.RowAt( "Palette", "Step", x, y ) );
        GUITEST::TypeInto( rig.gui, scene.form->GetWidget( "PaletteWords" ), "action", false );
        rig.Frames( 1 );
        ASSERT_TRUE( !scene.RowAt( "Palette", "Ellipse", x, y ) && scene.RowAt( "Palette", "Step", x, y ) );

        // the row, then a place on the canvas
        rig.Click( x, y );
        ASSERT_TRUE( rig.canvas->IsActionOn( "tool:shape" ) );
        const GUI::CRect area = rig.canvas->GetRect();
        rig.Click( area.left + 200, area.top + 480 );
        ASSERT_TRUE( 6 == rig.CountOf( "step" ) );
        rig.canvas->RunAction( "tool:select" );
        rig.Drag( x, y, area.left + 420, area.top + 480 );
        ASSERT_TRUE( 7 == rig.CountOf( "step" ) && rig.canvas->HasFocus() );
        rig.Drag( x, y, x + 4, area.top + area.height + 60 );
        ASSERT_TRUE( 7 == rig.CountOf( "step" ) );
        rig.gui->SetFocus( scene.form->GetWidget( "Palette" ) );
        scene.List( "Palette" )->SetSelectedIndex( 1 );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 8 == rig.CountOf( "step" ) );

        // a row goes to the node it is dropped on
        scene.form->SetPaletteWords( "check" );
        ASSERT_TRUE( scene.RowAt( "Palette", "Check", x, y ) );
        const UInt32 rows = rig.CountOf( "check" );
        Int32 nodeX = 0;
        Int32 nodeY = 0;
        rig.GetPixel( rig.fourth, 0.5, 0.5, nodeX, nodeY );
        rig.Drag( x, y, nodeX, nodeY );
        ASSERT_TRUE( rows + 1 == rig.CountOf( "check" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: The search makes a node at the pointer, with the connection it was opened for" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        GUI::CDiagramFormOptions options;
        options.SetHasPalette( false );
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), options ) );
        CDiagramRig& rig = scene.rig;
        GUI::CDiagramNodeSearchForm* search = scene.form->GetNodeSearch();
        ASSERT_TRUE( GUCEF_NULL != search && !search->IsOpen() );
        const GUI::CRect area = rig.canvas->GetRect();
        rig.Click( area.left + 300, area.top + 500 );
        GUITEST::ClickAt( rig.gui, area.left + 300, area.top + 500 );
        rig.Frames( 1 );
        ASSERT_TRUE( search->IsOpen() && search->GetTypeIds().size() > 5 && search->GetWidget( "Words" )->HasFocus() );
        rig.gui->InjectText( "circle" );
        rig.Frames( 1 );
        ASSERT_TRUE( 1 == search->GetTypeIds().size() && search->GetTypeIds()[ 0 ] == CBoardElementType::ShapeEllipse );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( !search->IsOpen() && 2 == rig.CountOf( CBoardElementType::ShapeEllipse.C_String() ) && rig.canvas->HasFocus() );

        // Escape, and a click on the canvas, close it without a change
        const UInt64 revision = rig.document.GetRevision();
        ASSERT_TRUE( rig.canvas->RunAction( "search" ) );
        rig.Frames( 1 );
        ASSERT_TRUE( search->IsOpen() );
        rig.Key( INPUT::KEYCODE_ESCAPE );
        ASSERT_TRUE( !search->IsOpen() && rig.canvas->HasFocus() );
        rig.canvas->RunAction( "search" );
        rig.Frames( 1 );
        rig.Click( area.left + 20, area.top + 20 );
        ASSERT_TRUE( !search->IsOpen() && rig.document.GetRevision() == revision );

        // for a connection only what fits it, chosen by a click
        const UInt32 connections = rig.CountOf( "connector" );
        Int32 x = 0;
        Int32 y = 0;
        ASSERT_TRUE( rig.GetPortPixel( rig.third, "out", x, y ) );
        rig.Drag( x, y, area.left + 480, area.top + 470 );
        ASSERT_TRUE( search->IsOpen() && 1 == search->GetTypeIds().size() && search->GetTypeIds()[ 0 ] == "step" );
        const GUI::CRect& list = search->GetWidget( "Types" )->GetRect();
        rig.Click( list.left + 20, list.top + 5 );
        ASSERT_TRUE( 6 == rig.CountOf( "step" ) && connections + 1 == rig.CountOf( "connector" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: The inspector shows the selected element and changes it, or says why not" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        GUI::CPropertyInspectorForm* inspector = scene.form->GetInspector();
        ASSERT_TRUE( GUCEF_NULL != inspector && 0 == inspector->GetRowCount() );
        rig.ClickOn( rig.fourth );
        rig.Frames( 2 );
        ASSERT_TRUE( scene.Text( "InspectorTitle" ) == "Step" && inspector->GetValue( "@name" ) == "Write" && inspector->GetValue( "@level" ) == "1" );
        ASSERT_TRUE( inspector->SetValue( "@name", "Store" ) && rig.GetText( rig.fourth, CSceneProperties::Name ) == "Store" );
        ASSERT_TRUE( rig.canvas->RunAction( "undo" ) );
        rig.Frames( 2 );
        ASSERT_TRUE( inspector->GetValue( "@name" ) == "Write" );
        ASSERT_FALSE( inspector->SetValue( "@level", "11" ) );

        // the place follows the element, and a typed one moves it
        rig.Key( INPUT::KEYCODE_DOWN );
        rig.Frames( 2 );
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.document.FindElement( rig.fourth )->GetPosition( x, y );
        ASSERT_TRUE( inspector->GetValue( "@position" ).HasSubstr( CORE::ToString( (Int32) y ) ) > 0 );
        ASSERT_TRUE( inspector->SetValue( "@position", "600, 40" ) && rig.HasPosition( rig.fourth, 600.0, 40.0 ) );

        // one value for all that are selected, as one step
        rig.board->GetView().GetSelection().Add( rig.fifth );
        rig.Frames( 2 );
        ASSERT_TRUE( inspector->SetValue( "@level", "7" ) && rig.GetText( rig.fourth, "level" ) == "7" && rig.GetText( rig.fifth, "level" ) == "7" );
        ASSERT_TRUE( rig.canvas->RunAction( "undo" ) && rig.GetText( rig.fourth, "level" ) != "7" && rig.GetText( rig.fifth, "level" ) != "7" );

        // the rights hold here as well
        rig.context.SetRights( CBoardRights::MakeReadOnly() );
        rig.board->GetView().GetSelection().Set( rig.first );
        rig.Frames( 2 );
        const UInt64 revision = rig.document.GetRevision();
        ASSERT_FALSE( inspector->SetValue( "@name", "Other" ) );
        ASSERT_TRUE( rig.document.GetRevision() == revision );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: Layers are made, hidden, locked, filled and removed" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( 0 == scene.List( "Layers" )->GetItems().size() );
        scene.ClickButton( "LayerAdd" );
        ASSERT_TRUE( 1 == rig.CountOf( "layer" ) && 1 == scene.List( "Layers" )->GetItems().size() && 0 == scene.List( "Layers" )->GetSelectedIndex() );
        ASSERT_TRUE( scene.form->GetInspector()->GetValue( "@name" ) == "Layer 1" && scene.form->GetInspector()->SetValue( "@name", "Back" ) );
        ASSERT_TRUE( scene.List( "Layers" )->GetItems()[ 0 ] == "Back" );
        rig.ClickOn( rig.fourth );
        rig.Frames( 2 );
        scene.ClickButton( "LayerAssign" );
        ASSERT_FALSE( rig.GetText( rig.fourth, CSceneProperties::Layer ).IsNULLOrEmpty() );
        scene.ClickButton( "LayerShow" );
        ASSERT_TRUE( !rig.board->IsVisible( rig.fourth ) && rig.board->IsVisible( rig.fifth ) && scene.List( "Layers" )->GetItems()[ 0 ].HasSubstr( "hidden" ) > 0 );
        scene.ClickButton( "LayerShow" );
        ASSERT_TRUE( rig.board->IsVisible( rig.fourth ) );
        scene.ClickButton( "LayerLock" );
        ASSERT_TRUE( rig.context.IsLocked( *rig.document.FindElement( rig.fourth ) ) );
        scene.ClickButton( "LayerLock" );
        ASSERT_FALSE( rig.context.IsLocked( *rig.document.FindElement( rig.fourth ) ) );
        scene.ClickButton( "LayerRemove" );
        ASSERT_TRUE( 0 == rig.CountOf( "layer" ) && GUCEF_NULL != rig.document.FindElement( rig.fourth ) && rig.GetText( rig.fourth, CSceneProperties::Layer ).IsNULLOrEmpty() );
        ASSERT_TRUE( rig.canvas->RunAction( "undo" ) && 1 == rig.CountOf( "layer" ) && !rig.GetText( rig.fourth, CSceneProperties::Layer ).IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: Problems are listed and gone to, and a refused change is explained" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        CDiagramRig& rig = scene.rig;
        ASSERT_TRUE( scene.List( "Problems" )->GetItems().empty() );
        CSceneElement unknown( rig.document.MakeElementId(), "a type of another version" );
        unknown.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( 4000.0, 100.0 ) );
        CORE::CString reason;
        ASSERT_TRUE( rig.board->ApplyFromApplication( CSceneOperation::MakeCreate( unknown ), reason ) );
        rig.Frames( 2 );
        ASSERT_TRUE( 1 == scene.List( "Problems" )->GetItems().size() );
        rig.gui->SetFocus( scene.form->GetWidget( "Problems" ) );
        scene.List( "Problems" )->SetSelectedIndex( 0 );
        rig.Key( INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( rig.board->GetView().GetSelection().GetPrimary() == unknown.GetId() && rig.board->GetView().GetViewport().GetVisibleRect().Contains( 4000.0, 100.0 ) );

        rig.canvas->GoTo( rig.third );
        rig.canvas->FitAll();
        rig.Frames( 2 );
        Int32 fromX = 0, fromY = 0, toX = 0, toY = 0;
        ASSERT_TRUE( rig.GetPortPixel( rig.third, "out", fromX, fromY ) && rig.GetPortPixel( rig.second, "in", toX, toY ) );
        rig.Drag( fromX, fromY, toX, toY );
        ASSERT_FALSE( scene.Text( "Message" ).IsNULLOrEmpty() );
        rig.Click( rig.canvas->GetRect().left + 5, rig.canvas->GetRect().top + 5 );
        ASSERT_TRUE( scene.Text( "Message" ).IsNULLOrEmpty() );

        // nothing is drawn while nothing changes, with all parts there
        rig.Frames( 5 );
        const UInt32 paints = rig.canvas->GetPaintCount();
        rig.Frames( 30 );
        ASSERT_TRUE( rig.canvas->GetPaintCount() == paints );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram form: Another board can be shown, and none" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLargeContext();
        CDiagramRig other;
        CDiagramFormScene scene;
        ASSERT_TRUE( !contextPtr.IsNULL() && scene.Show( contextPtr->AsGUIContext(), GUI::CDiagramFormOptions() ) );
        scene.rig.ClickOn( scene.rig.first );
        scene.form->SetBoard( &*other.board );
        scene.rig.Frames( 3 );
        ASSERT_TRUE( scene.rig.canvas->GetBoard() == other.board && 0 == scene.form->GetInspector()->GetRowCount() );
        scene.form->SetBoard( GUCEF_NULL );
        scene.rig.Frames( 3 );
        ASSERT_TRUE( scene.List( "Palette" )->GetItems().empty() && !scene.form->GetWidget( "Undo" )->IsEffectivelyEnabled() );
        scene.form->SetBoard( scene.rig.board );
        scene.rig.Frames( 3 );
        ASSERT_TRUE( 5 == scene.rig.CountOf( "step" ) && scene.rig.canvas->GetBoard() == scene.rig.board );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
