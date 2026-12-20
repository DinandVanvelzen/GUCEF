/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "gucefGUI_TestAssetFormSupport.h"
#include "gucefGUI_TestGridEditSupport.h"
#include "gucefGUI_TestGridExportSupport.h"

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

namespace {

using namespace GUITEST;

void
FillReport( GUI::CReportViewForm& form )
{
    form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "textures/rock.png", "Converted", "Converted to BC7 in 0.4 s" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "textures/sand.png", "Not a power of two", "The size 100x60 was kept\nMips are made for it" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "meshes/tree.obj", "No normals", "The mesh has no normals and none can be made" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "meshes/rock.obj", "Converted", "" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "textures/moss.png", "Unreadable", "End of file at 1024" );
    form.Refresh();
}

class CReportScene : public CFormScene
{
    public:

    GUI::CReportViewForm form;

    explicit CReportScene( GUI::CGUIContext* context ) : CFormScene(), form( context )
    {
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        FillReport( form );
        form.SelectEntry( 2 );
    }
};

CFormScene*
BuildReportScene( GUI::CGUIContext* context )
{
    return new CReportScene( context );
}

/*-------------------------------------------------------------------------*/

/** A message that no cell of the grid shows whole: commas, quotes, line ends, a tab */
const char* const LongMessage = "Cannot mount \"pack.zip\", the central directory is damaged at offset 1024,\nsee the details\tof the reader; this line is long enough that no column of the report can ever show all of it";
const char* const LongDetails = "reader: end of file\nexpected 22 bytes, got 3 \"PK\"";

void
FillLogReport( GUI::CReportViewForm& form )
{
    form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "a/first.png", "Converted", "" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "b/pack.zip", LongMessage, LongDetails );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "c/sand.png", "Size, odd", "kept" );
    form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "d/rock.obj", "Converted", "0.4 s" );
    form.Refresh();
}

bool
OpenRowMenu( GUI::CGUIContext* context, GUI::CGridView* grid, Int32 row, Int32 column = 2 )
{
    Int32 x = 0, y = 0;
    GUITEST::RowPoint( context, grid, row, column, x, y );
    ClickAt( context, x, y, GUI::MOUSEBUTTON_RIGHT );
    context->RenderFrame( 500 );
    return grid->IsContextMenuOpen();
}

CORE::CString
MenuTexts( const GUI::CGridView* grid )
{
    const GUI::TContextMenuItemVector& items = grid->GetContextMenuItems();
    CORE::CString text;
    for ( UInt32 i=0; i<(UInt32)items.size(); ++i )
    {
        if ( i > 0 )
            text += "|";
        text += items[ i ].separator ? CORE::CString( "-" ) : items[ i ].text + ( items[ i ].enabled ? "" : "(off)" );
    }
    return text;
}

CORE::CString
FileTextOf( const CORE::CString& path )
{
    CORE::CString text;
    if ( !CORE::LoadTextFileAsString( path, text ) )
        return "<no file>";
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiReportViewFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.ReportViewForm" );

    GUCEF_TESTFW_TESTCASE( "Report: The form builds as a window and in the place of a widget, with the entries in a grid and a colour per severity" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build( "Problems" ) && form.IsVisible() );
        ASSERT_TRUE( "Problems" == form.GetRootWidget()->GetProperty( "Title" ) );
        const char* names[] = { "ShowInfo", "ShowWarning", "ShowError", "Filter", "Entries", "Details", "Status" };
        for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
            ASSERT_TRUE( HasWidget( form, names[ i ] ) );
        FillReport( form );

        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
        ASSERT_TRUE( 5 == grid->GetRowCount() && 4 == grid->GetColumnCount() );
        ASSERT_TRUE( "Severity" == grid->GetColumnTitle( 0 ) && "Details" == grid->GetColumnTitle( 3 ) );
        ASSERT_TRUE( "info" == grid->GetText( 0, 0 ) && "textures/sand.png" == grid->GetText( 1, 1 ) && "No normals" == grid->GetText( 2, 2 ) );
        ASSERT_TRUE( "5 of 5 shown, 2 info, 1 warning, 2 error" == form.GetWidget( "Status" )->GetProperty( "Text" ) );

        // the rows have the colour of their severity
        GUI::CColour colour;
        ASSERT_TRUE( grid->GetRowColour( 0, colour ) && colour == form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_INFO ) );
        ASSERT_TRUE( grid->GetRowColour( 1, colour ) && colour == form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_WARNING ) );
        ASSERT_TRUE( grid->GetRowColour( 2, colour ) &&         colour == form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_FAILURE ) );
                ASSERT_TRUE( form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_INFO ) != form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_FAILURE ) );

        // and the painter of the grid draws a marker and the text in that colour
        context->RenderFrame( 16 );
        GUI::CDrawSurface::TCommandVector commands;
        GUI::CWidgetPainter::Paint( *grid, *context, commands );
        bool markerFound = false, textInColour = false;
        const GUI::CColour error = form.GetSeverityColour( GUI::CReportViewForm::SEVERITY_FAILURE );
        for ( size_t i=0; i<commands.size(); ++i )
        {
            if ( GUI::CDrawSurface::COMMAND_FILLRECT == commands[ i ].type && commands[ i ].colour == error && 4 == commands[ i ].rect.width )
                markerFound = true;
            if ( GUI::CDrawSurface::COMMAND_TEXT == commands[ i ].type && commands[ i ].colour == error && "No normals" == commands[ i ].text )
                textInColour = true;
        }
        ASSERT_TRUE( markerFound && textInColour );

        // in the place of a widget of another form
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* placeholder = context->CreateWidget( "Panel", "Place", screen );
        placeholder->SetProperty( "Size", "0,500 0,400" );
        GUI::CReportViewForm inPlace;
        ASSERT_TRUE( inPlace.Build( placeholder ) && placeholder == inPlace.GetRootWidget()->GetParentWidget() );
        inPlace.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "a", "b" );
        inPlace.Refresh();
        ASSERT_TRUE( 1 == inPlace.GetWidgetAs< GUI::CGridView >( "Entries" )->GetRowCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Report: Entries come as a data node list or one by one, and the grid follows at most once every refresh interval while they arrive" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build() );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );

        CORE::CDataNode list( "Report" );
        CORE::CDataNode* a = list.AddChild( "Entry" );
        a->SetAttribute( "severity", "Warning" );
        a->SetAttribute( "asset", "x/y.png" );
        a->SetAttribute( "message", "Odd size" );
        a->SetAttribute( "owner", "the artist" );
        CORE::CDataNode* b = list.AddChild( "Entry" );
        b->SetAttribute( "severity", "2" );
        b->SetAttribute( "asset", "x/z.png" );
        b->SetAttribute( "message", "Missing" );
        b->SetAttribute( "details", "No such file" );
        CORE::CDataNode* c = list.AddChild( "Entry" );
        c->SetAttribute( "severity", "nonsense" );
        c->SetAttribute( "message", "Odd severity" );
        form.SetEntries( list );
        ASSERT_TRUE( 3 == form.GetEntryCount() && 3 == grid->GetRowCount() );
        ASSERT_TRUE( GUI::CReportViewForm::SEVERITY_WARNING == form.GetEntry( 0 ).severity && "the artist" == form.GetEntry( 0 ).GetValue( "owner" ) );
        ASSERT_TRUE( GUI::CReportViewForm::SEVERITY_FAILURE == form.GetEntry( 1 ).severity && "No such file" == form.GetEntry( 1 ).details );
        ASSERT_TRUE( GUI::CReportViewForm::SEVERITY_INFO == form.GetEntry( 2 ).severity );

        // one by one: the counts are up to date at once, the grid after the interval
        form.ClearEntries();
        ASSERT_TRUE( 0 == grid->GetRowCount() );
        for ( UInt32 i=0; i<50; ++i )
            form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "asset" + CORE::UInt32ToString( i ), "message" );
        ASSERT_TRUE( 50 == form.GetEntryCount() && 50 == form.GetShownCount() && 50 == form.GetEntryCount( GUI::CReportViewForm::SEVERITY_INFO ) );
        ASSERT_TRUE( 0 == grid->GetRowCount() );
        form.Update( 40 );
        ASSERT_TRUE( 0 == grid->GetRowCount() );
        form.Update( 70 );
        ASSERT_TRUE( 50 == grid->GetRowCount() );
        form.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "late", "late" );
        ASSERT_TRUE( 50 == grid->GetRowCount() );
        context->RenderFrame( 150 );                  // the frame time of the context does it
        ASSERT_TRUE( 51 == grid->GetRowCount() );
        form.Refresh();
        ASSERT_TRUE( 51 == grid->GetRowCount() && 51 == form.GetEntryCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Report: The severity boxes and the filter line choose the entries, and the details of the selected entry are shown" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build() );
        FillReport( form );
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );

        // a severity box of the user
        ClickWidget( context, form.GetWidget( "ShowInfo" ) );
        ASSERT_FALSE( form.IsSeverityShown( GUI::CReportViewForm::SEVERITY_INFO ) );
        ASSERT_TRUE( 3 == form.GetShownCount() && 3 == grid->GetRowCount() && "warning" == grid->GetText( 0, 0 ) );
        ASSERT_TRUE( 2 == form.GetShownEntryIndex( 1 ) && 4 == form.GetShownEntryIndex( 2 ) );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_WARNING, false );
        ASSERT_FALSE( form.GetWidget( "ShowWarning" )->GetBoolProperty( GUI::EWidgetProperty_Checked ) );
        ASSERT_TRUE( 2 == grid->GetRowCount() );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_INFO, true );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_WARNING, true );
        ASSERT_TRUE( 5 == grid->GetRowCount() );

        // the filter line: any column, any letter case
        TypeInto( context, form.GetWidget( "Filter" ), "ROCK", false );
        ASSERT_TRUE( "ROCK" == form.GetFilter() && 2 == form.GetShownCount() && 2 == grid->GetRowCount() );
        ASSERT_TRUE( 0 == form.GetShownEntryIndex( 0 ) && 3 == form.GetShownEntryIndex( 1 ) );
        form.SetFilter( "end of file" );
        ASSERT_TRUE( 1 == form.GetShownCount() && 4 == form.GetShownEntryIndex( 0 ) );
        ASSERT_TRUE( "end of file" == form.GetWidget( "Filter" )->GetProperty( "Text" ) );
        form.SetFilter( "" );
        ASSERT_TRUE( 5 == form.GetShownCount() );

        // the details of the selected entry
        ASSERT_TRUE( form.SelectEntry( 2 ) && 2 == form.GetSelectedEntry() );
        const CORE::CString details = form.GetWidget( "Details" )->GetProperty( "Text" );
        ASSERT_TRUE( details.HasSubstr( "No normals" ) >= 0 && details.HasSubstr( "meshes/tree.obj" ) >= 0 && details.HasSubstr( "none can be made" ) >= 0 );
        ASSERT_FALSE( form.SelectEntry( 9 ) );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_FAILURE, false );
        ASSERT_TRUE( -1 == form.GetSelectedEntry() );       // the selected entry is not shown any more
        ASSERT_TRUE( form.GetWidget( "Details" )->GetProperty( "Text" ).IsNULLOrEmpty() );

        // a click on a row selects its entry
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_FAILURE, true );
        ClickRow( context, grid, 4 );
        ASSERT_TRUE( 4 == form.GetSelectedEntry() );
        ASSERT_TRUE( form.GetWidget( "Details" )->GetProperty( "Text" ).HasSubstr( "End of file at 1024" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Report: A double click or Enter on an entry notifies EntryActivatedEvent with its index; the keys of the grid move the selection" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build() );
        FillReport( form );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_INFO, false );        // entries 1, 2 and 4 remain
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
        CEventRecorder activated( &form, GUI::CReportViewForm::EntryActivatedEvent );

        DoubleClickRow( context, grid, 1 );
        ASSERT_TRUE( 1 == activated.count && 2 == static_cast< CORE::TCloneableInt32* >( activated.data[ 0 ] )->GetData() );
        context->SetFocus( grid );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 4 == form.GetSelectedEntry() );
        PressKey( context, INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 2 == activated.count && 4 == static_cast< CORE::TCloneableInt32* >( activated.data[ 1 ] )->GetData() );
        PressKey( context, INPUT::KEYCODE_UP );
        PressKey( context, INPUT::KEYCODE_UP );
        ASSERT_TRUE( 1 == form.GetSelectedEntry() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Report: The column set is the application's: keys, titles and relative widths, with values of other attributes" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build() );
        GUI::CReportViewForm::TColumnVector columns;
        columns.push_back( GUI::CReportViewForm::TColumn( "asset", "Name", 3 ) );
        columns.push_back( GUI::CReportViewForm::TColumn( "owner", "Owner", 1 ) );
        form.SetColumns( columns );
        GUI::CReportViewForm::TEntry entry( GUI::CReportViewForm::SEVERITY_WARNING, "a.png", "message" );
        entry.values[ "owner" ] = "Sam";
        form.AddEntry( entry );
        form.Refresh();
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
        ASSERT_TRUE( 2 == grid->GetColumnCount() && "Owner" == grid->GetColumnTitle( 1 ) );
        ASSERT_TRUE( "a.png" == grid->GetText( 0, 0 ) && "Sam" == grid->GetText( 1, 0 ) );
        const GUCEF::vector< Int32 > widths = grid->GetIntListProperty( GUI::EWidgetProperty_ColumnWidths );
        ASSERT_TRUE( 2 == widths.size() && 3 == widths[ 0 ] && 1 == widths[ 1 ] );

        // the filter looks in the columns that are there
        form.SetFilter( "sam" );
        ASSERT_TRUE( 1 == form.GetShownCount() );
        form.SetFilter( "message" );
        ASSERT_TRUE( 0 == form.GetShownCount() );

        // default columns when none are given
        form.SetColumns( GUI::CReportViewForm::TColumnVector() );
        ASSERT_TRUE( 4 == form.GetColumns().size() && "severity" == form.GetColumns()[ 0 ].key );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Report: A layout of the form saves and loads again: the new form shows its entries as the first one does" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CReportViewForm first( context );
        ASSERT_TRUE( first.Build() );
        FillReport( first );
        CORE::CDataNode layout;
        ASSERT_TRUE( first.SaveLayout( layout ) );

        GUI::CReportViewForm second( context );
        ASSERT_TRUE( second.LoadLayout( layout ) && second.Show() );
        second.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "b", "c", "d" );
        second.Refresh();
        GUI::CGridView* grid = second.GetWidgetAs< GUI::CGridView >( "Entries" );
        ASSERT_TRUE( 1 == grid->GetRowCount() && "error" == grid->GetText( 0, 0 ) );
        context->RenderFrame( 16 );
        CEventRecorder activated( &second, GUI::CReportViewForm::EntryActivatedEvent );
        DoubleClickRow( context, grid, 0 );
        ASSERT_TRUE( 1 == activated.count );
        ClickWidget( context, second.GetWidget( "ShowError" ) );
        ASSERT_TRUE( 0 == second.GetShownCount() );

        // the same form loaded again keeps what it has
        ASSERT_TRUE( first.LoadLayout( layout ) );
        ASSERT_TRUE( 5 == first.GetWidgetAs< GUI::CGridView >( "Entries" )->GetRowCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReportView: In a low host the entries keep rows in view and the details take what is left below the status" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLayoutLintContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL == context )
            return;
        // the heights the report row of the asset viewer has at 900 and at 720 high
        const Int32 heights[] = { 234, 187 };
        const Int32 rows[] = { 3, 2 };
        for ( UInt32 h=0; h<2; ++h )
        {
            context->SetLogicalResolution( 992, (UInt32) heights[ h ] );
            GUI::CWidget* screen = MakeScreen( context );
            GUI::CReportViewForm form( context );
            ASSERT_TRUE( form.Build( screen ) );
            for ( UInt32 i=0; i<25; ++i )
                form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "asset" + CORE::UInt32ToString( i ), "a message", "details" );
            form.Refresh();
            context->FlushChanges();
            GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
            GUI::CWidget* status = form.GetWidget( "Status" );
            GUI::CWidget* details = form.GetWidget( "Details" );
            ASSERT_TRUE( GUCEF_NULL != grid && GUCEF_NULL != status && GUCEF_NULL != details );
            if ( GUCEF_NULL == grid || GUCEF_NULL == status || GUCEF_NULL == details )
                return;
            ASSERT_TRUE( grid->GetVisibleRowCount() >= rows[ h ] );
            ASSERT_TRUE( status->GetRect().top >= grid->GetRect().Bottom() && details->GetRect().top >= status->GetRect().Bottom() );
            ASSERT_TRUE( details->GetRect().Bottom() <= heights[ h ] && details->GetRect().height >= GUITEST::LayoutLintLineHeight );

            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *context, GUI::CLayoutLintOptions(), findings );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReportView at 992x" << heights[ h ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
            UInt32 counts[ GUI::LAYOUTLINTRULE_COUNT ] = { 0 };
            GUI::CLayoutLint::CountByRule( findings, GUI::LAYOUTLINTSEVERITY_INFO, counts );
            ASSERT_TRUE( 0 == counts[ GUI::LAYOUTLINTRULE_OVERLAP ] && ( 0 == counts[ GUI::LAYOUTLINTRULE_VIEWPORTTOOSMALL ] || 187 == heights[ h ] ) );
            context->DestroyWidget( screen );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReportView: The menu of the entries copies the whole message of a row, rows and everything shown as the filters have it; Ctrl+C, the menu key and Shift+F10" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GridTest::CFakeClipboard clipboard;
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build( screen ) );
        FillLogReport( form );
        context->FlushChanges();
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
        ASSERT_TRUE( GUCEF_NULL != grid && grid->GetAllowMultiSelect() );
        ASSERT_TRUE( grid->IsCellTextCut( 2, 1 ) );

        // a right click on a row that is not selected selects it and opens the menu
        ASSERT_TRUE( OpenRowMenu( context, grid, 1 ) );
        ASSERT_TRUE( "Copy message|Copy row|Copy selected rows|Copy all shown|-|Export to CSV..." == MenuTexts( grid ) );
        ASSERT_TRUE( 1 == form.GetSelectedEntry() && 1 == form.GetSelectedEntries().size() );

        // Copy message: the whole message and the details, line ends and tab as they are
        const CORE::CString whole = CORE::CString( LongMessage ) + "\n" + LongDetails;
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CReportViewForm::ContextMenuCopyMessageId ) );
        ASSERT_TRUE( whole == GridTest::CFakeClipboard::Text() && 1 == GridTest::CFakeClipboard::Writes() );

        // Copy row: every column, tab separated, cells with tabs or line ends quoted
        ASSERT_TRUE( OpenRowMenu( context, grid, 1 ) );
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CGridView::ContextMenuCopyRowId ) );
        const CORE::CString row1 = CORE::CString( "error\tb/pack.zip\t" ) + GUI::CTabularText::QuoteCell( LongMessage ) + "\t" + GUI::CTabularText::QuoteCell( LongDetails );
        ASSERT_TRUE( row1 == GridTest::CFakeClipboard::Text() );
        GUI::CTabularText::TTable parsed;
        ASSERT_TRUE( GUI::CTabularText::Parse( GridTest::CFakeClipboard::Text(), parsed ) && 1 == parsed.size() && 4 == parsed[ 0 ].size() );
        ASSERT_TRUE( CORE::CString( LongMessage ) == parsed[ 0 ][ 2 ] && CORE::CString( LongDetails ) == parsed[ 0 ][ 3 ] );

        // Ctrl + click adds a row; Ctrl+C and the menu item copy the selected rows
        context->RenderFrame( 500 );
        ClickRow( context, grid, 3, 1, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 2 == form.GetSelectedEntries().size() && 1 == form.GetSelectedEntries()[ 0 ] && 3 == form.GetSelectedEntries()[ 1 ] );
        const CORE::CString row3 = "info\td/rock.obj\tConverted\t0.4 s";
        GridTest::CFakeClipboard::Text().Clear();
        context->SetFocus( grid );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, true, INPUT::KEYMOD_CTRL );
        PressKey( context, INPUT::KEYCODE_C, INPUT::KEYMOD_CTRL );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, false, 0 );
        ASSERT_TRUE( row1 + "\n" + row3 == GridTest::CFakeClipboard::Text() );

        // a right click on a selected row keeps the selection
        GridTest::CFakeClipboard::Text().Clear();
        ASSERT_TRUE( OpenRowMenu( context, grid, 3 ) );
        ASSERT_TRUE( 2 == form.GetSelectedEntries().size() );
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CGridView::ContextMenuCopySelectedId ) );
        ASSERT_TRUE( row1 + "\n" + row3 == GridTest::CFakeClipboard::Text() );

        // the selection stays while entries keep coming, and follows its entries through the filters
        form.AddEntry( GUI::CReportViewForm::SEVERITY_INFO, "e/new.png", "Converted", "" );
        form.Refresh();
        ASSERT_TRUE( 2 == form.GetSelectedEntries().size() && 2 == grid->GetSelectedRows().size() && 3 == grid->GetSelectedRow() );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_FAILURE, false );
        ASSERT_TRUE( 1 == form.GetSelectedEntries().size() && 3 == form.GetSelectedEntries()[ 0 ] );
        ASSERT_TRUE( 1 == grid->GetSelectedRows().size() && 2 == grid->GetSelectedRows()[ 0 ] );

        // Copy all shown: the titles and what the severities and the filter leave, also entries the grid has not shown yet
        form.SetFilter( "png" );
        form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "f/late.png", "Late", "" );
        form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "g/late.obj", "Late", "" );
        ASSERT_TRUE( OpenRowMenu( context, grid, 0 ) );
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CReportViewForm::ContextMenuCopyShownId ) );
        ASSERT_TRUE( "Severity\tAsset\tMessage\tDetails\ninfo\ta/first.png\tConverted\t\nwarning\tc/sand.png\tSize, odd\tkept\ninfo\te/new.png\tConverted\t\nwarning\tf/late.png\tLate\t" == GridTest::CFakeClipboard::Text() );
        form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "h/direct.png", "Direct", "" );
        ASSERT_TRUE( form.CopyShownEntries() );
        ASSERT_TRUE( GridTest::CFakeClipboard::Text().EndsWith( "\nwarning\th/direct.png\tDirect\t" ) );

        // the menu key and Shift+F10 open the menu of the selected row
        form.SetFilter( CORE::CString::Empty );
        ASSERT_TRUE( form.SelectEntry( 2 ) );
        context->SetFocus( grid );
        PressKey( context, INPUT::KEYCODE_APPS );
        ASSERT_TRUE( grid->IsContextMenuOpen() && "Copy message|Copy row|Copy selected rows|Copy all shown|-|Export to CSV..." == MenuTexts( grid ) );
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CReportViewForm::ContextMenuCopyMessageId ) );
        ASSERT_TRUE( "Size, odd\nkept" == GridTest::CFakeClipboard::Text() );
        context->SetFocus( grid );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, true, INPUT::KEYMOD_SHIFT );
        PressKey( context, INPUT::KEYCODE_F10, INPUT::KEYMOD_SHIFT );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, false, 0 );
        ASSERT_TRUE( grid->IsContextMenuOpen() );

        // opened near the bottom right corner of the screen the whole menu is on it
        grid->CloseContextMenu();
        const Int32 screenWidth = (Int32) context->GetLogicalWidth();
        const Int32 screenHeight = (Int32) context->GetLogicalHeight();
        ASSERT_TRUE( grid->OpenContextMenu( 0, 0, screenWidth - 5, screenHeight - 5 ) );
        context->FlushChanges();
        const GUI::CRect corner = context->GetPopup()->GetRect();
        ASSERT_TRUE( corner.width > 50 && corner.Right() <= screenWidth && corner.Bottom() <= screenHeight && corner.left >= 0 && corner.top >= 0 );

        // the open menu passes the layout lint as the form without it does
        GUI::TLayoutLintFindingVector withMenu, without;
        GUI::CLayoutLint lint;
        context->FlushChanges();
        lint.Run( *context, GUI::CLayoutLintOptions(), withMenu );
        grid->CloseContextMenu();
        context->FlushChanges();
        lint.Run( *context, GUI::CLayoutLintOptions(), without );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReportView with the menu open: " << GUI::CLayoutLint::Report( withMenu, 20 ) );
        ASSERT_TRUE( GUI::CLayoutLint::CountAtLeast( withMenu, GUI::LAYOUTLINTSEVERITY_WARNING ) <= GUI::CLayoutLint::CountAtLeast( without, GUI::LAYOUTLINTSEVERITY_WARNING ) );

        // details that are the whole text of a message of several lines are copied once
        grid->CloseContextMenu();
        form.AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, "", "first line", "first line\nsecond line" );
        form.Refresh();
        ASSERT_TRUE( "first line\nsecond line" == form.GetEntryMessageText( (Int32) form.GetEntryCount() - 1 ) );
        ASSERT_FALSE( form.CopyEntryMessage( (Int32) form.GetEntryCount() ) );

        // nothing shown: the menu is there, the copies and the export are not to be chosen
        form.SetFilter( "no such text" );
        context->FlushChanges();
        ASSERT_TRUE( grid->OpenContextMenu( -1, -1, 20, 60 ) );
        ASSERT_TRUE( "Copy selected rows(off)|Copy all shown(off)|-|Export to CSV...(off)" == MenuTexts( grid ) );
        grid->CloseContextMenu();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReportView: Export to CSV writes the whole texts of the entries shown to a file named after the report with date and time; a large report is written on a pool from a copy" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefGUI_TestApp_ReportCsv" ) );
        CORE::DeleteDir( dir, true );
        CORE::CreateDirs( dir );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CReportViewForm form( context );
        ASSERT_TRUE( form.Build( screen ) );
        FillLogReport( form );
        form.SetSeverityShown( GUI::CReportViewForm::SEVERITY_INFO, false );
        context->FlushChanges();
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Entries" );
        GUI::CGridCsvExportController& controller = grid->GetCsvExportController();
        controller.ClearTargets();
        controller.AddTarget( ( GUCEF_NEW GUI::CNativeGridExportTarget( "Scratch", dir ) )->CreateSharedPtr() );
        controller.GetOptions().showResultMessage = false;
        GridExportTest::CReportProbe probe( grid );

        ASSERT_TRUE( "report" == form.GetExportName() );
        form.SetExportName( "workbench-log" );
        ASSERT_TRUE( OpenRowMenu( context, grid, 0 ) );
        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CReportViewForm::ContextMenuExportId ) );
        ASSERT_TRUE( controller.IsDialogOpen() );
        const CORE::CString name = controller.GetDialog()->GetName();
        const CORE::CString year = CORE::UInt32ToString( (UInt32) CORE::CDateTime::NowLocalDateTime().GetDate().GetYear() );
        // workbench-log-YYYYMMDD-HHMMSS.csv
        ASSERT_TRUE( 33 == name.Length() && name.StartsWith( "workbench-log-" + year ) && name.EndsWith( ".csv" ) && '-' == name.C_String()[ 22 ] );
        ASSERT_TRUE( controller.GetDialog()->Accept() );
        const CORE::CString expected =
            "Severity,Asset,Message,Details\r\n"
            "error,b/pack.zip,\"Cannot mount \"\"pack.zip\"\", the central directory is damaged at offset 1024,\nsee the details\tof the reader; this line is long enough that no column of the report can ever show all of it\",\"reader: end of file\nexpected 22 bytes, got 3 \"\"PK\"\"\"\r\n"
            "warning,c/sand.png,\"Size, odd\",kept\r\n";
        ASSERT_TRUE( 1 == probe.count && probe.last.success && 2 == probe.last.rowCount );
        ASSERT_TRUE( expected == FileTextOf( CORE::CombinePath( dir, name ) ) );
        ASSERT_TRUE( GUI::CGridCsvExportController::EXPORTMODE_IMMEDIATE == controller.GetExportMode() );

        // the filter line is respected too
        form.SetFilter( "sand" );
        ASSERT_TRUE( form.ExportShownEntries() );
        controller.GetDialog()->SetName( "filtered.csv" );
        ASSERT_TRUE( controller.GetDialog()->Accept() );
        ASSERT_TRUE( "Severity,Asset,Message,Details\r\nwarning,c/sand.png,\"Size, odd\",kept\r\n" == FileTextOf( CORE::CombinePath( dir, "filtered.csv" ) ) );

        // a large report: on a pool, from the texts of the moment the file was chosen, whatever the report does meanwhile
        form.SetFilter( CORE::CString::Empty );
        for ( UInt32 i=0; i<5000; ++i )
            form.AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "bulk/" + CORE::UInt32ToString( i ), "line one\nline two", "" );
        controller.GetOptions().immediateCellLimit = 1000;
        ASSERT_TRUE( form.ExportShownEntries() );
        controller.GetDialog()->SetName( "large.csv" );
        ASSERT_TRUE( controller.GetDialog()->Accept() );
        ASSERT_TRUE( GUI::CGridCsvExportController::EXPORTMODE_THREADPOOL == controller.GetExportMode() );
        form.ClearEntries();
        UInt32 frames = 0;
        while ( controller.IsExporting() && frames < 6000 )
        {
            context->RenderFrame( 16 );
            MT::ThreadDelay( 1 );
            ++frames;
        }
        ASSERT_TRUE( !controller.IsExporting() && probe.last.success && 5002 == probe.last.rowCount );
        const CORE::CString large = FileTextOf( CORE::CombinePath( dir, "large.csv" ) );
        ASSERT_TRUE( large.HasSubstr( "\r\nwarning,bulk/4999,\"line one\nline two\",\r\n" ) >= 0 );
        CORE::DeleteDir( dir, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormRenderTests( "report view", &BuildReportScene );
    RunFormLintBaseline( "ReportView", &BuildReportScene );
}

/*-------------------------------------------------------------------------*/
