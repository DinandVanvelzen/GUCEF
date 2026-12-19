/*
 *  AssetWorkbenchLib: the dialog that publishes the changes of working copies of store assets as new revisions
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

#ifndef GUCEF_GUI_CTEXTEDITOR_H
#include "gucefGUI_CTextEditor.h"
#define GUCEF_GUI_CTEXTEDITOR_H
#endif /* GUCEF_GUI_CTEXTEDITOR_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef GUCEF_GUI_CTRANSFERQUEUEFORM_H
#include "gucefGUI_CTransferQueueForm.h"
#define GUCEF_GUI_CTRANSFERQUEUEFORM_H
#endif /* GUCEF_GUI_CTRANSFERQUEUEFORM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CPublishRevisionForm.h"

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

const CORE::CEvent CPublishRevisionForm::ClosedEvent = "GUCEF::ASSETWORKBENCH::CPublishRevisionForm::ClosedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_columnTitles[] = { "Publish", "Asset", "Pack", "Base", "Changes", "State" };
const Int32 g_columnWidths[] = { 9, 30, 20, 8, 10, 23 };

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const char* name, const char* text, const char* position, const char* size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    Set( button, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return button;
}

CORE::CDataNode*
AddLabel( CORE::CDataNode& parent, const char* name, const CORE::CString& text, const char* position, const char* size )
{
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( parent, "Label", name, position, size );
    Set( label, GUI::EWidgetProperty_Text, text );
    Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( label, GUI::EWidgetProperty_VTextAlign, "Center" );
    return label;
}

bool
HasText( const CORE::CString& text )
{
    const char* bytes = text.C_String();
    for ( UInt32 i=0; GUCEF_NULL != bytes && i+1<text.ByteSize(); ++i )
        if ( ' ' != bytes[ i ] && '\t' != bytes[ i ] && '\r' != bytes[ i ] && '\n' != bytes[ i ] )
            return true;
    return false;
}

CORE::CString
SizeText( UInt64 bytes )
{
    return GUI::CTransferQueueForm::FormatSize( bytes );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPublishRevisionForm::SRow::SRow( void )
    : servicePath()
    , assetPath()
    , assetId()
    , packId()
    , baseRevision( -1 )
    , changes( 0 )
    , included( true )
    , publishing( false )
    , outcome()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::RegisterEvents( void )
{GUCEF_TRACE;

    ClosedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CPublishRevisionForm::CPublishRevisionForm( void )
    : GUI::CFormEx()
    , m_controller( GUCEF_NULL )
    , m_rows()
    , m_state( STATE_EDITING )
    , m_resultText()
    , m_message()
    , m_previewDigests()
    , m_applyRefused()
    , m_published()
    , m_rebaseQueue()
    , m_selected( -1 )
    , m_open( false )
    , m_confirmingDiscard( false )
    , m_updatingWidgets( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CPublishRevisionForm::CPublishRevisionForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_controller( GUCEF_NULL )
    , m_rows()
    , m_state( STATE_EDITING )
    , m_resultText()
    , m_message()
    , m_previewDigests()
    , m_applyRefused()
    , m_published()
    , m_rebaseQueue()
    , m_selected( -1 )
    , m_open( false )
    , m_confirmingDiscard( false )
    , m_updatingWidgets( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CPublishRevisionForm::~CPublishRevisionForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const char*
CPublishRevisionForm::GetStateName( EState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case STATE_EDITING: return "editing";
        case STATE_PREVIEWING: return "previewing";
        case STATE_PREVIEWED: return "previewed";
        case STATE_PUBLISHING: return "publishing";
        case STATE_WAITING: return "waiting";
        case STATE_PUBLISHED: return "published";
        case STATE_CONFLICT: return "conflict";
        case STATE_REBASING: return "rebasing";
        case STATE_TOO_OLD: return "too-old";
        case STATE_LICENCE_REFUSED: return "licence-refused";
        case STATE_UNAVAILABLE: return "unavailable";
        case STATE_NO_CHANGES: return "no-changes";
        case STATE_FAILED: return "failed";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* window = GUI::CFormLayout::AddWidgetNode( layout, "Window", "PublishRevisionForm", "0.5,-450 0.08,0", "0,900 0.84,0" );
    Set( window, GUI::EWidgetProperty_Title, "Publish revision" );
    Set( window, GUI::EWidgetProperty_TitleHeight, "28" );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *window, "Panel", "Content", "0,0 0,28", "1,0 1,-28" );
    Set( content, GUI::EWidgetProperty_BackgroundColour, "30,32,40,255" );

    AddLabel( *content, "AssetsLabel", "The assets with changes: each becomes a new revision of its asset, one change set per pack", "0,8 0,8", "1,-16 0,26" );
    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *content, "GridView", "Assets", "0,8 0,36", "1,-16 0,140" );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The working copies with changes; select a row to leave its asset out of this publication or to take it in again" );
    AddButton( *content, "Include", "Include", "0,8 0,182", "0,150 0,28", "Takes the asset of the selected row into the publication" );
    AddButton( *content, "LeaveOut", "Leave out", "0,166 0,182", "0,150 0,28", "Leaves the asset of the selected row out of this publication; its changes stay in the working copy" );

    AddLabel( *content, "NotesLabel", "Notes (required): what changed and why; the first line is the summary in the history", "0,8 0,218", "1,-16 0,26" );
    CORE::CDataNode* notes = GUI::CFormLayout::AddWidgetNode( *content, "TextEditor", "Notes", "0,8 0,246", "1,-16 0,124" );
    Set( notes, GUI::EWidgetProperty_MaxLength, CORE::UInt32ToString( ASSETSTORE::CAssetRevisionSet::MaxNotesBytes ) );
    Set( notes, GUI::EWidgetProperty_Tooltip, "The notes of the new revisions: the first line says what changed, the lines after it why and what to look at" );
    Set( notes, GUI::EWidgetProperty_EmptyText, "What changed, on the first line\nWhy, and what to look at, on the lines after it" );

    AddButton( *content, "Preview", "Preview", "0,8 0,380", "0,110 0,30", "Asks the service what it would do: the new revisions, the files, the job and the bytes to send. Nothing is published" );
    AddButton( *content, "Publish", "Publish", "0,126 0,380", "0,110 0,30", "Publishes the included assets as new revisions with the notes" );
    AddButton( *content, "Rebase", "Rebase", "0,244 0,380", "0,110 0,30", "Takes the current revisions of the service as the bases of the assets in conflict; the changed files stay. Preview again afterwards" );
    AddButton( *content, "Discard", "Discard...", "0,362 0,380", "0,130 0,30", "Discards every change of the included assets; asks first" );
    AddButton( *content, "Close", "Close", "1,-118 0,380", "0,110 0,30", "Closes the dialog; the changes stay in the working copies and a publication under way goes on" );

    CORE::CDataNode* state = GUI::CFormLayout::AddWidgetNode( *content, "Label", "State", "0,8 0,418", "1,-16 0,48" );
    Set( state, GUI::EWidgetProperty_WordWrap, "true" );
    Set( state, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( state, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* result = GUI::CFormLayout::AddWidgetNode( *content, "Textbox", "Result", "0,8 0,472", "1,-16 1,-480" );
    Set( result, GUI::EWidgetProperty_WordWrap, "true" );
    Set( result, GUI::EWidgetProperty_Tooltip, "The plan of the service, the progress of the publication and its result" );
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::Build( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout );
    if ( !LoadLayout( layout ) )
        return false;
    Hide();
    m_open = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CPublishRevisionForm::OnButtonActivated );
    const char* const buttons[] = { "Include", "LeaveOut", "Preview", "Publish", "Rebase", "Discard", "Close" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    TEventCallback notesCallback( this, &CPublishRevisionForm::OnNotesChanged );
    GUI::CWidget* notes = GetWidget( "Notes" );
    if ( GUCEF_NULL != notes )
        SubscribeTo( notes, GUI::CTextEditor::TextChangedEvent, notesCallback );
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Assets" );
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
        TEventCallback selectCallback( this, &CPublishRevisionForm::OnRowSelected );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::SetController( CWorkbenchChangesController* controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_controller )
        UnsubscribeFrom( m_controller );
    m_controller = controller;
    if ( GUCEF_NULL != m_controller )
    {
        TEventCallback callback( this, &CPublishRevisionForm::OnControllerEvent );
        SubscribeTo( m_controller, CWorkbenchChangesController::ChangedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::PublishEndedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::RebaseEndedEvent, callback );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::Open( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() && !Build() )
        return false;
    m_state = STATE_EDITING;
    m_resultText.Clear();
    m_message.Clear();
    m_previewDigests.clear();
    m_applyRefused.Clear();
    m_published.clear();
    m_rebaseQueue.clear();
    m_selected = -1;
    m_confirmingDiscard = false;
    SetNotes( CORE::CString::Empty );
    // a new publication: the choices and outcomes of the one before are not kept
    m_rows.clear();
    ReadRows();
    if ( GUCEF_NULL != m_controller && m_controller->IsServiceChecked() && !m_controller->CanPublish() )
    {
        m_state = StateOfCode( m_controller->GetServiceCode() );
        m_message = m_controller->GetServiceMessage();
    }
    else
    if ( m_rows.empty() )
    {
        m_state = STATE_NO_CHANGES;
    }
    if ( !Show() )
        return false;
    m_open = true;
    ShowRows();
    ShowState();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPublishRevisionForm: Opened with " << (UInt32) m_rows.size() << " assets with changes, state " << GetStateName( m_state ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::Close( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    Hide();
    m_open = false;
    NotifyObservers( ClosedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::ReadRows( void )
{GUCEF_TRACE;

    // the choices of the person survive a new read of the copies
    CORE::CString::StringSet leftOut;
    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( !m_rows[ r ].included )
            leftOut.insert( m_rows[ r ].servicePath );
    TRowVector previous = m_rows;
    m_rows.clear();
    if ( GUCEF_NULL == m_controller )
        return;
    const TAssetWorkingCopyVector& copies = m_controller->GetCopies();
    for ( size_t i=0; i<copies.size(); ++i )
    {
        SRow row;
        row.servicePath = copies[ i ].servicePath;
        row.assetPath = copies[ i ].assetPath;
        row.assetId = copies[ i ].assetId;
        row.packId = copies[ i ].packId;
        row.baseRevision = copies[ i ].baseRevision;
        CAssetWorkingCopy::TChangeVector changes;
        copies[ i ].GetChanges( changes );
        row.changes = (UInt32) changes.size();
        row.publishing = CAssetWorkingCopy::StatePublishing == copies[ i ].state;
        row.included = leftOut.end() == leftOut.find( row.servicePath ) && !row.publishing;
        for ( size_t p=0; p<previous.size(); ++p )
            if ( previous[ p ].servicePath == row.servicePath )
                row.outcome = previous[ p ].outcome;
        m_rows.push_back( row );
    }
    // assets whose publication ended are no longer copies with changes: they keep their row with the outcome
    for ( size_t p=0; p<previous.size(); ++p )
    {
        bool listed = false;
        for ( size_t r=0; r<m_rows.size() && !listed; ++r )
            listed = m_rows[ r ].servicePath == previous[ p ].servicePath;
        bool published = false;
        for ( size_t q=0; q<m_published.size() && !published; ++q )
            published = m_published[ q ] == previous[ p ].servicePath;
        if ( !listed && published )
        {
            SRow kept = previous[ p ];
            kept.changes = 0;
            kept.included = false;
            m_rows.push_back( kept );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::ShowRows( void )
{GUCEF_TRACE;

    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Assets" );
    if ( GUCEF_NULL == grid )
        return;
    GUI::CGridView::TRowVector rows;
    for ( UInt32 r=0; r<(UInt32) m_rows.size(); ++r )
    {
        GUI::CGridView::TStringVector cells;
        for ( UInt32 c=0; c<(UInt32) COLUMN_COUNT; ++c )
            cells.push_back( GetCellText( r, (EColumn) c ) );
        rows.push_back( cells );
    }
    m_updatingWidgets = true;
    grid->SetRows( rows );
    if ( m_selected >= 0 && m_selected < (Int32) m_rows.size() )
        grid->SetSelectedRow( m_selected );
    m_updatingWidgets = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CPublishRevisionForm::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPublishRevisionForm::GetCellText( UInt32 row, EColumn column ) const
{GUCEF_TRACE;

    if ( row >= m_rows.size() )
        return CORE::CString::Empty;
    const SRow& r = m_rows[ row ];
    switch ( column )
    {
        case COLUMN_PUBLISH: return r.included ? "yes" : "no";
        case COLUMN_ASSET: return ASSETCONVERTER::CVfsPaths::NameOf( r.assetPath );
        case COLUMN_PACK: return r.packId.IsNULLOrEmpty() ? CORE::CString( "-" ) : r.packId;
        case COLUMN_BASE: return r.baseRevision < 0 ? CORE::CString( "?" ) : "r" + CORE::Int64ToString( r.baseRevision );
        case COLUMN_CHANGES: return CORE::UInt32ToString( r.changes );
        case COLUMN_STATE:
        {
            if ( !r.outcome.IsNULLOrEmpty() )
                return r.outcome;
            if ( r.publishing )
                return "publishing";
            return r.included ? "to publish" : "left out";
        }
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::SetNotes( const CORE::CString& notes )
{GUCEF_TRACE;

    m_updatingWidgets = true;
    GUI::CTextEditor* editor = GetWidgetAs< GUI::CTextEditor >( "Notes" );
    if ( GUCEF_NULL != editor )
        editor->SetText( notes );
    m_updatingWidgets = false;
    ShowState();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPublishRevisionForm::GetNotes( void ) const
{GUCEF_TRACE;

    const GUI::CTextEditor* editor = const_cast< CPublishRevisionForm* >( this )->GetWidgetAs< GUI::CTextEditor >( "Notes" );
    if ( GUCEF_NULL == editor )
        return CORE::CString::Empty;
    // the lines without text at the end are not part of the notes
    CORE::CString::StringVector lines = editor->GetText().ParseElements( '\n', true );
    while ( !lines.empty() && !HasText( lines.back() ) )
        lines.pop_back();
    CORE::CString notes;
    for ( size_t l=0; l<lines.size(); ++l )
        notes += ( 0 == l ? CORE::CString::Empty : CORE::CString( "\n" ) ) + lines[ l ];
    return notes;
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::AreNotesTooLong( void ) const
{GUCEF_TRACE;

    // the service counts the bytes of the UTF-8 text
    const CORE::CString notes = GetNotes();
    return !notes.IsNULLOrEmpty() && notes.ByteSize() - 1 > ASSETSTORE::CAssetRevisionSet::MaxNotesBytes;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CPublishRevisionForm::GetIncludedPaths( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( m_rows[ r ].included && m_rows[ r ].changes > 0 && !m_rows[ r ].publishing )
            paths.push_back( m_rows[ r ].servicePath );
    return paths;
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::SetIncluded( UInt32 row, bool included )
{GUCEF_TRACE;

    if ( row >= m_rows.size() || m_rows[ row ].publishing || STATE_PUBLISHING == m_state || STATE_WAITING == m_state )
        return false;
    m_rows[ row ].included = included;
    // another choice of assets is another plan
    m_previewDigests.clear();
    m_applyRefused.Clear();
    if ( STATE_PREVIEWED == m_state || STATE_NO_CHANGES == m_state )
        m_state = GetIncludedPaths().empty() ? STATE_NO_CHANGES : STATE_EDITING;
    ShowRows();
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::SelectRow( UInt32 row )
{GUCEF_TRACE;

    if ( row >= m_rows.size() )
        return false;
    m_selected = (Int32) row;
    ShowRows();
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

CPublishRevisionForm::EState
CPublishRevisionForm::StateOfCode( const CORE::CString& code ) const
{GUCEF_TRACE;

    if ( CWorkbenchChangeSet::ResultConflict == code )
        return STATE_CONFLICT;
    if ( CWorkbenchChangeSet::ResultTooOld == code || CWorkbenchChangeSet::ResultUnsupported == code )
        return STATE_TOO_OLD;
    if ( CWorkbenchChangeSet::ResultLicenceRefused == code )
        return STATE_LICENCE_REFUSED;
    if ( CWorkbenchChangeSet::ResultUnavailable == code || CWorkbenchChangeSet::ResultNotSignedIn == code )
        return STATE_UNAVAILABLE;
    if ( CWorkbenchChangeSet::ResultNoChanges == code )
        return STATE_NO_CHANGES;
    if ( CWorkbenchChangeSet::ResultNotesRequired == code || CWorkbenchChangeSet::ResultPreviewStale == code )
        return STATE_EDITING;
    return STATE_FAILED;
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::IsActionEnabled( const CORE::CString& buttonName ) const
{GUCEF_TRACE;

    const bool busy = STATE_PREVIEWING == m_state || STATE_PUBLISHING == m_state || STATE_REBASING == m_state;
    const bool blocked = STATE_TOO_OLD == m_state || STATE_UNAVAILABLE == m_state;
    const bool selected = m_selected >= 0 && m_selected < (Int32) m_rows.size() && !m_rows[ m_selected ].publishing && m_rows[ m_selected ].changes > 0;
    const bool something = !GetIncludedPaths().empty();
    if ( "Include" == buttonName )
        return selected && !busy && STATE_WAITING != m_state && !m_rows[ m_selected ].included;
    if ( "LeaveOut" == buttonName )
        return selected && !busy && STATE_WAITING != m_state && m_rows[ m_selected ].included;
    if ( "Preview" == buttonName )
        return !busy && !blocked && something && HasText( GetNotes() ) && !AreNotesTooLong() && STATE_WAITING != m_state;
    if ( "Publish" == buttonName )
        return !busy && !blocked && something && HasText( GetNotes() ) && !AreNotesTooLong() && STATE_WAITING != m_state && STATE_CONFLICT != m_state && STATE_LICENCE_REFUSED != m_state &&
               m_applyRefused.IsNULLOrEmpty();
    if ( "Rebase" == buttonName )
        return STATE_CONFLICT == m_state && GUCEF_NULL != m_controller && !m_controller->IsRebasing();
    if ( "Discard" == buttonName )
        return !busy && something && STATE_WAITING != m_state;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPublishRevisionForm::GetStateText( void ) const
{GUCEF_TRACE;

    const bool notes = HasText( GetNotes() );
    CORE::CString text;
    switch ( m_state )
    {
        case STATE_EDITING:
            text = notes ? CORE::CString( "Preview to see what the service will do, or publish." ) : CORE::CString( "Write the notes first: what changed and why. Publishing needs them." );
            break;
        case STATE_PREVIEWING: text = "Asking the service what it would do..."; break;
        case STATE_PREVIEWED: text = notes ? CORE::CString( "This is what the service will do. Publish to go ahead." ) : CORE::CString( "Write the notes first: what changed and why." ); break;
        case STATE_PUBLISHING: text = "Publishing: " + ( GUCEF_NULL != m_controller ? m_controller->GetProgress() : CORE::CString::Empty ); break;
        case STATE_WAITING: text = "The service has the change sets; their jobs make the new revisions. The dialog may be closed: the Changes page follows them."; break;
        case STATE_PUBLISHED: text = "Published."; break;
        case STATE_CONFLICT: text = "Another revision became current since the working copy was based on its revision. Rebase takes the current revision as the base and keeps the changed files; preview again afterwards."; break;
        case STATE_REBASING: text = "Rebasing on the current revisions..."; break;
        case STATE_TOO_OLD: text = "Publishing is not available."; break;
        case STATE_LICENCE_REFUSED: text = "The licence of the pack does not allow this change to be published."; break;
        case STATE_UNAVAILABLE: text = "The service cannot take the publication now; the changes stay in the working copies."; break;
        case STATE_NO_CHANGES: text = "There is nothing to publish."; break;
        case STATE_FAILED: text = "The publication did not work; the changes stay in the working copies."; break;
        default: break;
    }
    if ( ( STATE_EDITING == m_state || STATE_PREVIEWED == m_state ) && AreNotesTooLong() )
        text = "The notes are " + CORE::UInt32ToString( GetNotes().ByteSize() - 1 ) + " bytes; the service takes at most " +
               CORE::UInt32ToString( ASSETSTORE::CAssetRevisionSet::MaxNotesBytes ) + ". Shorten them to publish.";
    if ( m_confirmingDiscard )
        text = "Discard every change of the included assets? The edits are lost. Use Discard again to confirm.";
    if ( !m_message.IsNULLOrEmpty() && STATE_PUBLISHING != m_state )
        text += " " + m_message;
    return text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPublishRevisionForm::GetResultText( void ) const
{GUCEF_TRACE;

    return m_resultText;
}

/*-------------------------------------------------------------------------*/

CPublishRevisionForm::EState
CPublishRevisionForm::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::ShowState( void )
{GUCEF_TRACE;

    const CORE::CString stateText = GetStateText();
    GUI::CWidget* state = GetWidget( "State" );
    if ( GUCEF_NULL != state )
    {
        state->SetProperty( GUI::EWidgetProperty_Text, stateText );
        state->SetProperty( GUI::EWidgetProperty_Tooltip, stateText );
    }
    GUI::CWidget* result = GetWidget( "Result" );
    if ( GUCEF_NULL != result && result->GetProperty( GUI::EWidgetProperty_Text ) != m_resultText )
        result->SetProperty( GUI::EWidgetProperty_Text, m_resultText );
    const char* const buttons[] = { "Include", "LeaveOut", "Preview", "Publish", "Rebase", "Discard" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
            button->SetEnabled( IsActionEnabled( buttons[ i ] ) );
    }
    GUI::CWidget* discard = GetWidget( "Discard" );
    if ( GUCEF_NULL != discard )
        discard->SetProperty( GUI::EWidgetProperty_Text, m_confirmingDiscard ? "Confirm discard" : "Discard..." );
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::Start( bool apply )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller || !IsActionEnabled( apply ? "Publish" : "Preview" ) )
        return false;
    CWorkbenchChangeSet::SPublishRequest request;
    CWorkbenchChangesController::SetOwnerAuthor( request );
    request.notes = GetNotes();
    request.apply = apply;
    request.servicePaths = GetIncludedPaths();
    if ( apply )
        request.previewDigests = m_previewDigests;
    CORE::CString problem;
    m_confirmingDiscard = false;
    if ( !m_controller->Publish( request, problem ) )
    {
        m_message = problem;
        ShowState();
        return false;
    }
    m_message.Clear();
    m_state = apply ? STATE_PUBLISHING : STATE_PREVIEWING;
    m_resultText = apply ? CORE::CString( "Sending the change sets to the service..." ) : CORE::CString( "Asking the service for its plan..." );
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool CPublishRevisionForm::Preview( void ) { return Start( false ); }
bool CPublishRevisionForm::Publish( void ) { return Start( true ); }

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::Rebase( void )
{GUCEF_TRACE;

    if ( !IsActionEnabled( "Rebase" ) )
        return false;
    m_rebaseQueue.clear();
    const CWorkbenchChangeSet::SPublishResult& last = m_controller->GetLastPublication();
    for ( size_t p=0; p<last.packs.size(); ++p )
    {
        const CORE::CDataNode& conflicts = last.packs[ p ].conflicts;
        for ( CORE::CDataNode::const_iterator c = conflicts.ConstBegin(); c != conflicts.ConstEnd(); ++c )
        {
            const CORE::CString assetId = (*c)->GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty, true );
            for ( size_t r=0; r<m_rows.size(); ++r )
                if ( m_rows[ r ].assetId == assetId )
                    m_rebaseQueue.push_back( m_rows[ r ].servicePath );
        }
    }
    // a conflict the service did not detail: every included asset follows the current revision
    if ( m_rebaseQueue.empty() )
        m_rebaseQueue = GetIncludedPaths();
    m_state = STATE_REBASING;
    m_previewDigests.clear();
    ContinueRebase();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::ContinueRebase( void )
{GUCEF_TRACE;

    while ( !m_rebaseQueue.empty() )
    {
        const CORE::CString path = m_rebaseQueue.front();
        m_rebaseQueue.erase( m_rebaseQueue.begin() );
        CORE::CString problem;
        if ( m_controller->Rebase( path, problem ) )
        {
            m_resultText = "Rebasing " + ASSETCONVERTER::CVfsPaths::NameOf( path ) + " on the current revision...";
            ShowState();
            return;
        }
        m_message = problem;
    }
    m_state = STATE_EDITING;
    m_resultText = "The working copies are based on the current revisions now. Preview again to see the new plan.";
    ReadRows();
    ShowRows();
    ShowState();
}

/*-------------------------------------------------------------------------*/

bool
CPublishRevisionForm::Discard( void )
{GUCEF_TRACE;

    if ( !IsActionEnabled( "Discard" ) || GUCEF_NULL == m_controller )
        return false;
    if ( !m_confirmingDiscard )
    {
        m_confirmingDiscard = true;
        ShowState();
        return true;
    }
    m_confirmingDiscard = false;
    const CORE::CString::StringVector paths = GetIncludedPaths();
    UInt32 count = 0;
    for ( size_t p=0; p<paths.size(); ++p )
    {
        CORE::CString::StringVector discarded;
        CORE::CString problem;
        if ( m_controller->Discard( paths[ p ], CORE::CString::StringVector(), discarded, problem ) )
            count += (UInt32) discarded.size();
        else
            m_message = problem;
    }
    m_resultText = "Discarded " + CORE::UInt32ToString( count ) + " changes of " + CORE::UInt32ToString( (UInt32) paths.size() ) + " assets.";
    m_previewDigests.clear();
    ReadRows();
    m_state = GetIncludedPaths().empty() ? STATE_NO_CHANGES : STATE_EDITING;
    ShowRows();
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPublishRevisionForm::DescribePublication( const CWorkbenchChangeSet::SPublishResult& result, bool apply )
{GUCEF_TRACE;

    CORE::CString text;
    if ( result.packs.size() > 1 )
        text += "The assets are of " + CORE::UInt32ToString( (UInt32) result.packs.size() ) + " packs: they are published as " +
                CORE::UInt32ToString( (UInt32) result.packs.size() ) + " change sets with the same notes.\n";
    for ( size_t p=0; p<result.packs.size(); ++p )
    {
        const CWorkbenchChangeSet::SPackPublication& pack = result.packs[ p ];
        text += "Pack " + pack.packId + ":";
        if ( CWorkbenchChangeSet::ResultOk != pack.code && !pack.code.IsNULLOrEmpty() )
            text += " refused (" + pack.code + "): " + pack.message;
        text += "\n";
        const CORE::CDataNode* assets = pack.preview.FindChild( "assets" );
        if ( GUCEF_NULL != assets )
        {
            for ( CORE::CDataNode::const_iterator a = assets->ConstBegin(); a != assets->ConstEnd(); ++a )
            {
                const CORE::CDataNode& asset = *(*a);
                text += "  " + asset.GetAttributeValueOrChildValueByName( "assetPath" ).AsString( CORE::CString::Empty, true ) + ": r" +
                        asset.GetAttributeValueOrChildValueByName( "baseRevision" ).AsString( CORE::CString::Empty, true ) + " becomes r" +
                        asset.GetAttributeValueOrChildValueByName( "revision" ).AsString( CORE::CString::Empty, true ) + "\n";
                const CORE::CDataNode* entries = asset.FindChild( "entries" );
                bool overlay = false;
                for ( CORE::CDataNode::const_iterator e = GUCEF_NULL == entries ? asset.ConstEnd() : entries->ConstBegin();
                      GUCEF_NULL != entries && e != entries->ConstEnd(); ++e )
                {
                    const CORE::CString change = (*e)->GetAttributeValueOrChildValueByName( "change" ).AsString( CORE::CString::Empty, true );
                    if ( "unchanged" == change )
                        continue;
                    const CORE::CString targetId = (*e)->GetAttributeValueOrChildValueByName( "targetId" ).AsString( CORE::CString::Empty, true );
                    overlay = overlay || !targetId.IsNULLOrEmpty();
                    text += "    " + change + " " + (*e)->GetAttributeValueOrChildValueByName( "entry" ).AsString( CORE::CString::Empty, true ) + " (" +
                            (*e)->GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) + ", " +
                            SizeText( (*e)->GetAttributeValueOrChildValueByName( "sizeBytes" ).AsUInt64( 0, true ) ) + ")\n";
                    if ( !targetId.IsNULLOrEmpty() )
                        text += "      the " + targetId + " overlay is checked against the cooked base before it applies\n";
                }
            }
        }
        const CORE::CDataNode* plan = pack.preview.FindChild( "plan" );
        if ( GUCEF_NULL != plan )
        {
            CORE::CString::StringVector effects;
            plan->GetValuesOfChildByName( "effects", effects );
            CORE::CString effectText;
            for ( size_t e=0; e<effects.size(); ++e )
                effectText += ( 0 == e ? CORE::CString::Empty : CORE::CString( ", " ) ) + effects[ e ];
            text += "  Job: " + plan->GetAttributeValueOrChildValueByName( "job" ).AsString( CORE::CString::Empty, true ) +
                    ( effectText.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + effectText + ")" ) + "; " + SizeText( pack.uploadBytes ) + " to send of " +
                    SizeText( pack.totalBytes ) + "\n";
        }
        const CORE::CDataNode* licence = pack.preview.FindChild( "licence" );
        if ( GUCEF_NULL != licence )
            text += "  Licence: " + licence->GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty, true ) + ", unchanged by the revision\n";
        for ( CORE::CDataNode::const_iterator c = pack.conflicts.ConstBegin(); c != pack.conflicts.ConstEnd(); ++c )
            text += "  Conflict: " + (*c)->GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty, true ) + " is based on r" +
                    (*c)->GetAttributeValueOrChildValueByName( "baseRevision" ).AsString( CORE::CString::Empty, true ) + ", the service is at r" +
                    (*c)->GetAttributeValueOrChildValueByName( "currentRevision" ).AsString( CORE::CString::Empty, true ) + "\n";
        if ( apply && !pack.setId.IsNULLOrEmpty() )
            text += "  Change set " + pack.setId + " (job " + pack.jobId + ")\n";
    }
    if ( result.packs.empty() && !result.message.IsNULLOrEmpty() )
        text += result.message + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::TakePublication( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller || ( STATE_PREVIEWING != m_state && STATE_PUBLISHING != m_state ) )
        return;
    const CWorkbenchChangeSet::SPublishResult& result = m_controller->GetLastPublication();
    const bool apply = STATE_PUBLISHING == m_state;
    m_resultText = DescribePublication( result, apply );
    m_applyRefused.Clear();
    if ( CWorkbenchChangeSet::ResultOk == result.code )
    {
        if ( !apply )
        {
            m_previewDigests.clear();
            for ( size_t p=0; p<result.packs.size(); ++p )
            {
                m_previewDigests[ result.packs[ p ].packId ] = result.packs[ p ].previewDigest;
                if ( m_applyRefused.IsNULLOrEmpty() )
                    m_applyRefused = result.packs[ p ].applyRefused;
            }
            m_state = STATE_PREVIEWED;
            m_message.Clear();
            if ( !m_applyRefused.IsNULLOrEmpty() )
                m_message = "Publishing would be refused now (" + m_applyRefused + "). Preview again later.";
        }
        else
        {
            m_published.clear();
            for ( size_t p=0; p<result.packs.size(); ++p )
                m_published.insert( m_published.end(), result.packs[ p ].servicePaths.begin(), result.packs[ p ].servicePaths.end() );
            m_state = STATE_WAITING;
            m_message.Clear();
            FollowPublished();
        }
    }
    else
    {
        m_state = StateOfCode( result.code );
        m_message = result.message;
        // the packs published before a refused one are with the service
        if ( apply )
        {
            m_published.clear();
            for ( size_t p=0; p<result.packs.size(); ++p )
                if ( !result.packs[ p ].setId.IsNULLOrEmpty() )
                    m_published.insert( m_published.end(), result.packs[ p ].servicePaths.begin(), result.packs[ p ].servicePaths.end() );
        }
        if ( CWorkbenchChangeSet::ResultPreviewStale == result.code )
            m_previewDigests.clear();
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPublishRevisionForm: The " << ( apply ? "publication" : "preview" ) << " ended in state " << GetStateName( m_state ) );
    ReadRows();
    ShowRows();
    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::FollowPublished( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller || m_published.empty() )
        return;
    TWorkbenchChangeSetPtr changes = m_controller->GetChangeSet();
    if ( changes.IsNULL() )
        return;
    UInt32 ended = 0;
    UInt32 failed = 0;
    CORE::CString lines;
    for ( size_t p=0; p<m_published.size(); ++p )
    {
        CAssetWorkingCopy copy;
        if ( !changes->GetCopy( changes->GetServiceKey(), m_published[ p ], copy ) )
            continue;
        const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( copy.assetPath );
        CORE::CString outcome;
        if ( CAssetWorkingCopy::StatePublishing == copy.state )
            outcome = "publishing (change set " + copy.setId + ")";
        else
        if ( !copy.problem.IsNULLOrEmpty() )
        {
            outcome = "failed: " + copy.problem;
            ++ended;
            ++failed;
        }
        else
        {
            outcome = "adjusted r" + CORE::Int64ToString( copy.publishedRevision );
            ++ended;
        }
        lines += name + ": " + outcome + "\n";
        for ( size_t r=0; r<m_rows.size(); ++r )
            if ( m_rows[ r ].servicePath == m_published[ p ] )
                m_rows[ r ].outcome = outcome;
    }
    if ( ended == (UInt32) m_published.size() && STATE_WAITING == m_state )
    {
        m_state = 0 == failed ? STATE_PUBLISHED : STATE_FAILED;
        if ( failed > 0 )
            m_message = CORE::UInt32ToString( failed ) + " of the change sets failed on the service; their changes stay in the working copies.";
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPublishRevisionForm: The publication ended: " << lines.ReplaceChar( '\n', ';' ) );
    }
    const Int32 at = m_resultText.HasSubstr( "\nResult:\n" );
    m_resultText = ( at >= 0 ? m_resultText.SubstrToIndex( (UInt32) at, true ) : m_resultText ) + "\nResult:\n" + lines;
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::OnControllerEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    if ( CWorkbenchChangesController::PublishEndedEvent == eventId )
    {
        TakePublication();
        return;
    }
    if ( CWorkbenchChangesController::RebaseEndedEvent == eventId )
    {
        if ( STATE_REBASING != m_state )
            return;
        if ( !m_controller->GetRebaseProblem().IsNULLOrEmpty() )
            m_message = m_controller->GetRebaseProblem();
        ContinueRebase();
        return;
    }
    // the copies or the progress changed
    if ( STATE_WAITING == m_state )
        FollowPublished();
    else
    if ( STATE_PUBLISHING != m_state && STATE_PREVIEWING != m_state && STATE_REBASING != m_state )
    {
        ReadRows();
        // a service that was asked meanwhile
        if ( GUCEF_NULL != m_controller && m_controller->IsServiceChecked() && !m_controller->CanPublish() && STATE_PUBLISHED != m_state && STATE_FAILED != m_state )
        {
            m_state = StateOfCode( m_controller->GetServiceCode() );
            m_message = m_controller->GetServiceMessage();
        }
        else
        if ( ( STATE_TOO_OLD == m_state || STATE_UNAVAILABLE == m_state ) && GUCEF_NULL != m_controller && m_controller->CanPublish() )
        {
            m_state = STATE_EDITING;
            m_message.Clear();
        }
    }
    ShowRows();
    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::OnNotesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_updatingWidgets )
        ShowState();
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Assets" );
    if ( GUCEF_NULL != grid && grid->GetSelectedRow() >= 0 )
    {
        m_selected = grid->GetSelectedRow();
        ShowState();
    }
}

/*-------------------------------------------------------------------------*/

void
CPublishRevisionForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CWidget* widget = static_cast< const GUI::CWidget* >( notifier );
    if ( GUCEF_NULL == widget )
        return;
    const CORE::CString name = widget->GetName();
    if ( "Include" == name && m_selected >= 0 )
        SetIncluded( (UInt32) m_selected, true );
    else
    if ( "LeaveOut" == name && m_selected >= 0 )
        SetIncluded( (UInt32) m_selected, false );
    else
    if ( "Preview" == name )
        Preview();
    else
    if ( "Publish" == name )
        Publish();
    else
    if ( "Rebase" == name )
        Rebase();
    else
    if ( "Discard" == name )
        Discard();
    else
    if ( "Close" == name )
        Close();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPublishRevisionForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPublishRevisionForm";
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
