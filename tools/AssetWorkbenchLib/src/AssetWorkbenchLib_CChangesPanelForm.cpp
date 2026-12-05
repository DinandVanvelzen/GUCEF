/*
 *  AssetWorkbenchLib: the page Changes of the drawer: the changes of the working copies of store assets that are not published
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CTRANSFERQUEUEFORM_H
#include "gucefGUI_CTransferQueueForm.h"
#define GUCEF_GUI_CTRANSFERQUEUEFORM_H
#endif /* GUCEF_GUI_CTRANSFERQUEUEFORM_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CTEXTLINEDIFF_H
#include "AssetStoreConverterHook_CTextLineDiff.h"
#define ASSETSTORECONVERTERHOOK_CTEXTLINEDIFF_H
#endif /* ASSETSTORECONVERTERHOOK_CTEXTLINEDIFF_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CChangesPanelForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CChangesPanelForm::PublishRequestedEvent = "GUCEF::ASSETWORKBENCH::CChangesPanelForm::PublishRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_columnTitles[] = { "Asset", "Pack", "Base", "Kind", "Tier", "Change", "Size", "State" };
const Int32 g_columnWidths[] = { 20, 13, 6, 11, 15, 10, 9, 16 };

const UInt32 ToolbarHeight = 28;
const UInt32 ListTop = 36;
const UInt32 ConfirmHeight = 32;
const UInt32 TextProbeBytes = 8192;

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const char* name, const char* text, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    Set( button, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return button;
}

CORE::CString
TextOf( const CORE::CDynamicBuffer& buffer )
{
    return CORE::CString( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
}

CORE::CString
Pixels( UInt32 value )
{
    return CORE::UInt32ToString( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CChangesPanelForm::SRow::SRow( void )
    : servicePath()
    , entryKey()
    , baseRevision( -1 )
    , publishing( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::RegisterEvents( void )
{GUCEF_TRACE;

    PublishRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CChangesPanelForm::CChangesPanelForm( void )
    : GUI::CFormEx()
    , m_controller( GUCEF_NULL )
    , m_rows()
    , m_selectedPath()
    , m_selectedEntry()
    , m_diffText()
    , m_outcome()
    , m_confirming( false )
    , m_confirmWholeAsset( false )
    , m_confirmPath()
    , m_confirmEntry()
    , m_updatingWidgets( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CChangesPanelForm::~CChangesPanelForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::GetColumnTitle( EColumn column )
{GUCEF_TRACE;

    return (UInt32) column < (UInt32) COLUMN_COUNT ? CORE::CString( g_columnTitles[ column ] ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::Build( GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == host )
        return false;
    SetContext( host->GetContext() );
    SetParent( host );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ChangesPanel", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    const CORE::CString row = "0," + Pixels( ToolbarHeight );
    AddButton( *root, "ViewDiff", "View diff", "0,8 0,4", "0,96 " + row, "Shows what changed in the selected file against the revision the working copy is based on" );
    AddButton( *root, "DiscardFile", "Discard file...", "0,112 0,4", "0,124 " + row, "Puts the selected file back as it is in the base revision; asks first" );
    AddButton( *root, "DiscardAsset", "Discard asset...", "0,244 0,4", "0,136 " + row, "Puts every changed file of the asset of the selected row back as it is in the base revision; asks first" );
    AddButton( *root, "Rebase", "Rebase", "0,388 0,4", "0,84 " + row, "Takes the current revision of the service as the base of the asset and keeps the changed files" );
    AddButton( *root, "Publish", "Publish revision...", "0,480 0,4", "0,160 " + row, "Opens the dialog that publishes the changes as new revisions, with notes" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,652 0,4", "1,-660 " + row );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Center" );

    CORE::CDataNode* confirmBar = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ConfirmBar", "0,0 0," + Pixels( ListTop ), "1,0 0," + Pixels( ConfirmHeight ) );
    Set( confirmBar, GUI::EWidgetProperty_BackgroundColour, "70,50,30,255" );
    Set( confirmBar, GUI::EWidgetProperty_Visible, "false" );
    CORE::CDataNode* confirmText = GUI::CFormLayout::AddWidgetNode( *confirmBar, "Label", "ConfirmText", "0,8 0,2", "1,-236 0,28" );
    Set( confirmText, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( confirmText, GUI::EWidgetProperty_VTextAlign, "Center" );
    AddButton( *confirmBar, "Confirm", "Discard", "1,-220 0,2", "0,100 0,28", "Discards the changes named at the left; they cannot be brought back" );
    AddButton( *confirmBar, "CancelConfirm", "Keep", "1,-112 0,2", "0,100 0,28", "Keeps the changes" );

    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Changes", "0,8 0," + Pixels( ListTop ), "0.62,-12 1,-" + Pixels( ListTop + 4 ) );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The changed files of the working copies: published as new revisions of their assets, or discarded" );
    CORE::CDataNode* diff = GUI::CFormLayout::AddWidgetNode( *root, "Textbox", "Diff", "0.62,0 0," + Pixels( ListTop ), "0.38,-8 1,-" + Pixels( ListTop + 4 ) );
    Set( diff, GUI::EWidgetProperty_WordWrap, "false" );
    Set( diff, GUI::EWidgetProperty_Tooltip, "What changed in the selected file against its base revision" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CChangesPanelForm::OnButtonActivated );
    const char* const buttons[] = { "ViewDiff", "DiscardFile", "DiscardAsset", "Rebase", "Publish", "Confirm", "CancelConfirm" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Changes" );
    if ( GUCEF_NULL != grid )
    {
        CORE::CString titles;
        GUCEF::vector< Int32 > widths;
        for ( UInt32 c=0; c<(UInt32) COLUMN_COUNT; ++c )
        {
            titles += ( c > 0 ? "\n" : "" ) + CORE::CString( g_columnTitles[ c ] );
            widths.push_back( g_columnWidths[ c ] );
        }
        grid->SetProperty( GUI::EWidgetProperty_Columns, titles );
        grid->SetIntListProperty( GUI::EWidgetProperty_ColumnWidths, widths );
        TEventCallback selectCallback( this, &CChangesPanelForm::OnSelectionChanged );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::SetController( CWorkbenchChangesController* controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_controller )
        UnsubscribeFrom( m_controller );
    m_controller = controller;
    if ( GUCEF_NULL != m_controller )
    {
        TEventCallback callback( this, &CChangesPanelForm::OnControllerChanged );
        SubscribeTo( m_controller, CWorkbenchChangesController::ChangedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::RebaseEndedEvent, callback );
    }
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::OnControllerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CWorkbenchChangesController::RebaseEndedEvent == eventId && GUCEF_NULL != m_controller )
    {
        const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
        const CORE::CString asset = GUCEF_NULL == path ? CORE::CString::Empty : ASSETCONVERTER::CVfsPaths::NameOf( path->GetData() );
        m_outcome = m_controller->GetRebaseProblem().IsNULLOrEmpty() ? "Rebased " + asset + " on the current revision" :
                                                                       "The rebase of " + asset + " did not work: " + m_controller->GetRebaseProblem();
    }
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::Refresh( void )
{GUCEF_TRACE;

    m_rows.clear();
    if ( GUCEF_NULL != m_controller )
    {
        const TAssetWorkingCopyVector& copies = m_controller->GetCopies();
        for ( size_t i=0; i<copies.size(); ++i )
        {
            const CAssetWorkingCopy& copy = copies[ i ];
            const bool publishing = CAssetWorkingCopy::StatePublishing == copy.state;
            const bool unresolved = copy.baseRevision < 0 || copy.assetId.IsNULLOrEmpty();
            CORE::CString state = publishing ? CORE::CString( "publishing" ) :
                                  ( unresolved ? CORE::CString( m_controller->IsResolving() ? "resolving the base" : "base not known yet" ) :
                                  ( copy.problem.IsNULLOrEmpty() ? CORE::CString( "not published" ) : "failed: " + copy.problem ) );
            CAssetWorkingCopy::TChangeVector changes;
            copy.GetChanges( changes );
            for ( size_t c=0; c<changes.size(); ++c )
            {
                const CAssetWorkingCopy::SChange& change = changes[ c ];
                SRow row;
                row.servicePath = copy.servicePath;
                row.entryKey = change.entryKey;
                row.baseRevision = copy.baseRevision;
                row.publishing = publishing;
                row.cells[ COLUMN_ASSET ] = ASSETCONVERTER::CVfsPaths::NameOf( copy.assetPath );
                row.cells[ COLUMN_PACK ] = copy.packId.IsNULLOrEmpty() ? CORE::CString( "-" ) : copy.packId;
                row.cells[ COLUMN_BASE ] = unresolved ? CORE::CString( "?" ) : "r" + CORE::Int64ToString( copy.baseRevision );
                row.cells[ COLUMN_KIND ] = change.kind;
                row.cells[ COLUMN_TIER ] = change.targetId.IsNULLOrEmpty() ? change.tier : change.tier + " " + change.targetId;
                row.cells[ COLUMN_CHANGE ] = change.change;
                row.cells[ COLUMN_SIZE ] = CAssetWorkingCopy::ChangeRemoved == change.change ? CORE::CString( "-" ) : GUI::CTransferQueueForm::FormatSize( change.sizeBytes );
                row.cells[ COLUMN_STATE ] = state;
                m_rows.push_back( row );
            }
            // a copy that is publishing with no change left still shows, so its state can be seen
            if ( changes.empty() && publishing )
            {
                SRow row;
                row.servicePath = copy.servicePath;
                row.baseRevision = copy.baseRevision;
                row.publishing = true;
                row.cells[ COLUMN_ASSET ] = ASSETCONVERTER::CVfsPaths::NameOf( copy.assetPath );
                row.cells[ COLUMN_PACK ] = copy.packId;
                row.cells[ COLUMN_BASE ] = "r" + CORE::Int64ToString( copy.baseRevision );
                row.cells[ COLUMN_CHANGE ] = "-";
                row.cells[ COLUMN_SIZE ] = "-";
                row.cells[ COLUMN_STATE ] = state;
                m_rows.push_back( row );
            }
        }
    }
    ShowRows();
    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::ShowRows( void )
{GUCEF_TRACE;

    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Changes" );
    if ( GUCEF_NULL == grid )
        return;
    GUI::CGridView::TRowVector rows;
    Int32 selected = -1;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        GUI::CGridView::TStringVector cells;
        for ( UInt32 c=0; c<(UInt32) COLUMN_COUNT; ++c )
            cells.push_back( m_rows[ r ].cells[ c ] );
        rows.push_back( cells );
        if ( m_rows[ r ].servicePath == m_selectedPath && m_rows[ r ].entryKey == m_selectedEntry )
            selected = (Int32) r;
    }
    m_updatingWidgets = true;
    grid->SetRows( rows );
    if ( selected >= 0 )
        grid->SetSelectedRow( selected );
    m_updatingWidgets = false;
    if ( selected < 0 )
    {
        m_selectedPath.Clear();
        m_selectedEntry.Clear();
        m_diffText.Clear();
        GUI::CWidget* diff = GetWidget( "Diff" );
        if ( GUCEF_NULL != diff )
            diff->SetProperty( GUI::EWidgetProperty_Text, CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::GetStatusText( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller )
        return "No working copies are kept";
    CORE::CString text;
    const UInt32 count = m_controller->GetChangeCount();
    const UInt32 assets = (UInt32) m_controller->GetCopies().size();
    if ( 0 == count && 0 == assets )
        text = "No changes: edits of store assets are kept here until they are published";
    else
        text = CORE::UInt32ToString( count ) + ( 1 == count ? " change in " : " changes in " ) + CORE::UInt32ToString( assets ) + ( 1 == assets ? " asset" : " assets" );
    if ( m_controller->GetUnresolvedCount() > 0 )
        text += m_controller->IsResolving() ? "; resolving the base revisions" : "; the base revisions are resolved when the service can be asked";
    if ( m_controller->IsPublishing() )
        text += "; " + m_controller->GetProgress();
    if ( m_controller->IsServiceChecked() && !m_controller->CanPublish() )
        text += ". " + m_controller->GetServiceMessage();
    if ( !m_outcome.IsNULLOrEmpty() )
        text += " | " + m_outcome;
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::IsActionEnabled( const CORE::CString& buttonName ) const
{GUCEF_TRACE;

    const bool selected = !m_selectedPath.IsNULLOrEmpty();
    const SRow* row = GUCEF_NULL;
    for ( size_t r=0; r<m_rows.size() && GUCEF_NULL == row; ++r )
        if ( m_rows[ r ].servicePath == m_selectedPath && m_rows[ r ].entryKey == m_selectedEntry )
            row = &m_rows[ r ];
    const bool publishing = GUCEF_NULL != row && row->publishing;
    if ( "ViewDiff" == buttonName )
        return selected && !m_selectedEntry.IsNULLOrEmpty();
    if ( "DiscardFile" == buttonName )
        return selected && !m_selectedEntry.IsNULLOrEmpty() && !publishing && !m_confirming;
    if ( "DiscardAsset" == buttonName )
        return selected && !publishing && !m_confirming;
    if ( "Rebase" == buttonName )
        return selected && !publishing && GUCEF_NULL != m_controller && !m_controller->IsRebasing() && m_controller->CanPublish();
    if ( "Publish" == buttonName )
        return GUCEF_NULL != m_controller && m_controller->GetChangeCount() > 0 && !m_controller->IsPublishing();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::ShowState( void )
{GUCEF_TRACE;

    const CORE::CString statusText = GetStatusText();
    GUI::CWidget* status = GetWidget( "Status" );
    if ( GUCEF_NULL != status )
    {
        status->SetProperty( GUI::EWidgetProperty_Text, statusText );
        status->SetProperty( GUI::EWidgetProperty_Tooltip, statusText );
    }
    const char* const buttons[] = { "ViewDiff", "DiscardFile", "DiscardAsset", "Rebase", "Publish" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
            button->SetEnabled( IsActionEnabled( buttons[ i ] ) );
    }
    GUI::CWidget* publish = GetWidget( "Publish" );
    if ( GUCEF_NULL != publish && GUCEF_NULL != m_controller && m_controller->IsServiceChecked() && !m_controller->CanPublish() )
        publish->SetProperty( GUI::EWidgetProperty_Tooltip, m_controller->GetServiceMessage() );
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::ShowConfirmBar( bool shown )
{GUCEF_TRACE;

    GUI::CWidget* bar = GetWidget( "ConfirmBar" );
    if ( GUCEF_NULL != bar )
        bar->SetVisibility( shown );
    const UInt32 top = shown ? ListTop + ConfirmHeight + 4 : ListTop;
    const char* const lists[] = { "Changes", "Diff" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* widget = GetWidget( lists[ i ] );
        if ( GUCEF_NULL == widget )
            continue;
        widget->SetProperty( GUI::EWidgetProperty_Position, ( 0 == i ? CORE::CString( "0,8 0," ) : CORE::CString( "0.62,0 0," ) ) + Pixels( top ) );
        widget->SetProperty( GUI::EWidgetProperty_Size, ( 0 == i ? CORE::CString( "0.62,-12 1,-" ) : CORE::CString( "0.38,-8 1,-" ) ) + Pixels( top + 4 ) );
    }
    GUI::CWidget* text = GetWidget( "ConfirmText" );
    if ( GUCEF_NULL != text )
    {
        text->SetProperty( GUI::EWidgetProperty_Text, GetConfirmText() );
        text->SetProperty( GUI::EWidgetProperty_Tooltip, GetConfirmText() );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CChangesPanelForm::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::GetCellText( UInt32 row, EColumn column ) const
{GUCEF_TRACE;

    if ( row >= m_rows.size() || (UInt32) column >= (UInt32) COLUMN_COUNT )
        return CORE::CString::Empty;
    return m_rows[ row ].cells[ column ];
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::GetRowEntry( UInt32 row, CORE::CString& servicePath, CORE::CString& entryKey ) const
{GUCEF_TRACE;

    if ( row >= m_rows.size() )
        return false;
    servicePath = m_rows[ row ].servicePath;
    entryKey = m_rows[ row ].entryKey;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::SelectRow( UInt32 row )
{GUCEF_TRACE;

    if ( row >= m_rows.size() )
        return false;
    m_selectedPath = m_rows[ row ].servicePath;
    m_selectedEntry = m_rows[ row ].entryKey;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Changes" );
    if ( GUCEF_NULL != grid )
    {
        m_updatingWidgets = true;
        grid->SetSelectedRow( (Int32) row );
        m_updatingWidgets = false;
    }
    ViewDiff();
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CChangesPanelForm::GetSelectedRow( void ) const
{GUCEF_TRACE;

    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( m_rows[ r ].servicePath == m_selectedPath && m_rows[ r ].entryKey == m_selectedEntry )
            return (Int32) r;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Changes" );
    if ( GUCEF_NULL == grid )
        return;
    const Int32 row = grid->GetSelectedRow();
    if ( row >= 0 )
        SelectRow( (UInt32) row );
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::IsText( const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    const unsigned char* bytes = static_cast< const unsigned char* >( content.GetConstBufferPtr() );
    const UInt32 size = content.GetDataSize() < TextProbeBytes ? content.GetDataSize() : TextProbeBytes;
    for ( UInt32 i=0; GUCEF_NULL != bytes && i<size; ++i )
        if ( bytes[ i ] < 0x20 && '\t' != bytes[ i ] && '\n' != bytes[ i ] && '\r' != bytes[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::MakeDiffText( const CORE::CString& entryKey     ,
                                 Int64 baseRevision                ,
                                 bool hasBase                      ,
                                 const CORE::CDynamicBuffer& base  ,
                                 bool hasWorking                   ,
                                 const CORE::CDynamicBuffer& working )
{GUCEF_TRACE;

    SDiffSide left;
    left.name = ( baseRevision >= 0 ? "r" + CORE::Int64ToString( baseRevision ) : CORE::CString( "base" ) ) + "/" + entryKey;
    left.title = "Base";
    left.missing = "Base: none (a new file)";
    left.exists = hasBase;
    left.content = &base;
    SDiffSide right;
    right.name = "working/" + entryKey;
    right.title = "Working copy";
    right.missing = "Working copy: none (the file is removed)";
    right.exists = hasWorking;
    right.content = &working;
    return MakeComparisonText( entryKey, left, right, "The file is the same as in the base revision" );
}

/*-------------------------------------------------------------------------*/

CChangesPanelForm::SDiffSide::SDiffSide( void )
    : name()
    , title()
    , missing()
    , exists( false )
    , content( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::MakeComparisonText( const CORE::CString& entryKey, const SDiffSide& left, const SDiffSide& right, const CORE::CString& sameText )
{GUCEF_TRACE;

    static const CORE::CDynamicBuffer empty;
    const CORE::CDynamicBuffer& leftContent = GUCEF_NULL != left.content ? *left.content : empty;
    const CORE::CDynamicBuffer& rightContent = GUCEF_NULL != right.content ? *right.content : empty;
    const bool hasLeft = left.exists && GUCEF_NULL != left.content;
    const bool hasRight = right.exists && GUCEF_NULL != right.content;
    if ( ( !hasLeft || IsText( leftContent ) ) && ( !hasRight || IsText( rightContent ) ) )
    {
        bool truncated = false;
        CORE::CString text = ASSETSTORECONVERTER::CTextLineDiff::Unified( hasLeft ? TextOf( leftContent ) : CORE::CString::Empty, hasRight ? TextOf( rightContent ) : CORE::CString::Empty,
                                                                              hasLeft ? left.name : CORE::CString( "/dev/null" ), hasRight ? right.name : CORE::CString( "/dev/null" ),
                                                                              MaxDiffLines, truncated );
        if ( text.IsNULLOrEmpty() )
            text = sameText;
        if ( truncated )
            text += "\n(the diff is longer than " + CORE::UInt32ToString( MaxDiffLines ) + " lines: the rest is left out)";
        return text;
    }
    // content that is not text: what can be compared without showing it
    CORE::CString text = "Binary content of " + entryKey + "\n";
    text += hasLeft ? left.title + " (" + left.name + "): " + CORE::UInt32ToString( leftContent.GetDataSize() ) + " bytes, SHA-256 " + CAssetWorkingCopyStore::Sha256Of( leftContent ) + "\n"
                    : left.missing + "\n";
    text += hasRight ? right.title + ": " + CORE::UInt32ToString( rightContent.GetDataSize() ) + " bytes, SHA-256 " + CAssetWorkingCopyStore::Sha256Of( rightContent ) + "\n"
                     : right.missing + "\n";
    if ( hasLeft && hasRight )
    {
        const Int64 delta = (Int64) rightContent.GetDataSize() - (Int64) leftContent.GetDataSize();
        text += "Size change: " + ( delta >= 0 ? CORE::CString( "+" ) : CORE::CString::Empty ) + CORE::Int64ToString( delta ) + " bytes";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::ViewDiff( void )
{GUCEF_TRACE;

    m_diffText.Clear();
    if ( GUCEF_NULL == m_controller || m_selectedPath.IsNULLOrEmpty() || m_selectedEntry.IsNULLOrEmpty() )
        return false;
    TWorkbenchChangeSetPtr changes = m_controller->GetChangeSet();
    if ( changes.IsNULL() )
        return false;
    Int64 baseRevision = -1;
    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( m_rows[ r ].servicePath == m_selectedPath && m_rows[ r ].entryKey == m_selectedEntry )
            baseRevision = m_rows[ r ].baseRevision;
    const CORE::CString key = changes->GetServiceKey();
    CORE::CDynamicBuffer base;
    CORE::CDynamicBuffer working;
    const bool hasBase = changes->GetEntryContent( key, m_selectedPath, m_selectedEntry, true, base );
    const bool hasWorking = changes->GetEntryContent( key, m_selectedPath, m_selectedEntry, false, working );
    m_diffText = MakeDiffText( m_selectedEntry, baseRevision, hasBase, base, hasWorking, working );
    GUI::CWidget* diff = GetWidget( "Diff" );
    if ( GUCEF_NULL != diff )
    {
        diff->SetProperty( GUI::EWidgetProperty_Text, m_diffText );
        diff->SetProperty( GUI::EWidgetProperty_ScrollPosition, "0" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CChangesPanelForm::GetDiffText( void ) const
{GUCEF_TRACE;

    return m_diffText;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::RequestDiscard( bool wholeAsset )
{GUCEF_TRACE;

    if ( !IsActionEnabled( wholeAsset ? "DiscardAsset" : "DiscardFile" ) )
        return false;
    m_confirming = true;
    m_confirmWholeAsset = wholeAsset;
    m_confirmPath = m_selectedPath;
    m_confirmEntry = wholeAsset ? CORE::CString::Empty : m_selectedEntry;
    ShowConfirmBar( true );
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::IsConfirming( void ) const
{GUCEF_TRACE;

    return m_confirming;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChangesPanelForm::GetConfirmText( void ) const
{GUCEF_TRACE;

    if ( !m_confirming )
        return CORE::CString::Empty;
    const CORE::CString asset = ASSETCONVERTER::CVfsPaths::NameOf( m_confirmPath );
    if ( m_confirmWholeAsset )
        return "Discard every change of " + asset + "? The files go back to the base revision; the edits are lost.";
    return "Discard the change of " + m_confirmEntry + " of " + asset + "? The file goes back to the base revision; the edit is lost.";
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::ConfirmDiscard( void )
{GUCEF_TRACE;

    if ( !m_confirming || GUCEF_NULL == m_controller )
        return false;
    m_confirming = false;
    ShowConfirmBar( false );
    CORE::CString::StringVector entries;
    if ( !m_confirmWholeAsset )
        entries.push_back( m_confirmEntry );
    CORE::CString::StringVector discarded;
    CORE::CString problem;
    const bool done = m_controller->Discard( m_confirmPath, entries, discarded, problem );
    m_outcome = done ? "Discarded " + CORE::UInt32ToString( (UInt32) discarded.size() ) + ( 1 == discarded.size() ? " change of " : " changes of " ) +
                       ASSETCONVERTER::CVfsPaths::NameOf( m_confirmPath )
                     : "Nothing was discarded: " + problem;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CChangesPanelForm: " << m_outcome );
    Refresh();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::CancelConfirm( void )
{GUCEF_TRACE;

    m_confirming = false;
    ShowConfirmBar( false );
    ShowState();
}

/*-------------------------------------------------------------------------*/

bool
CChangesPanelForm::Rebase( void )
{GUCEF_TRACE;

    if ( !IsActionEnabled( "Rebase" ) )
        return false;
    CORE::CString problem;
    if ( !m_controller->Rebase( m_selectedPath, problem ) )
    {
        m_outcome = "The rebase cannot start: " + problem;
        ShowState();
        return false;
    }
    m_outcome = "Rebasing " + ASSETCONVERTER::CVfsPaths::NameOf( m_selectedPath ) + " on the current revision";
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::RequestPublish( void )
{GUCEF_TRACE;

    NotifyObservers( PublishRequestedEvent );
}

/*-------------------------------------------------------------------------*/

void
CChangesPanelForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CWidget* widget = static_cast< const GUI::CWidget* >( notifier );
    if ( GUCEF_NULL == widget )
        return;
    const CORE::CString name = widget->GetName();
    if ( "ViewDiff" == name )
        ViewDiff();
    else
    if ( "DiscardFile" == name )
        RequestDiscard( false );
    else
    if ( "DiscardAsset" == name )
        RequestDiscard( true );
    else
    if ( "Rebase" == name )
        Rebase();
    else
    if ( "Publish" == name )
        RequestPublish();
    else
    if ( "Confirm" == name )
        ConfirmDiscard();
    else
    if ( "CancelConfirm" == name )
        CancelConfirm();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CChangesPanelForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CChangesPanelForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
