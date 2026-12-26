/*
 *  AssetWorkbenchLib: the History tab of the asset inspector: the revisions of a store asset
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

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

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#include "gucefASSETSTORE_CAssetPackIndexLoader.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CChangesPanelForm.h"
#include "AssetWorkbenchLib_CWorkbenchJobsForm.h"
#include "AssetWorkbenchLib_CAssetHistoryForm.h"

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

const CORE::CEvent CAssetHistoryForm::OpenRequestedEvent = "GUCEF::ASSETWORKBENCH::CAssetHistoryForm::OpenRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_columnTitles[] = { "Rev", "State", "Author", "Notes" };
const Int32 g_columnWidths[] = { 5, 13, 8, 20 };

/** The bytes of a text file of a revision that the details show */
const UInt32 ShownTextBytes = 4096;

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

CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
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

/** Whether the viewer of the workbench shows a file of this kind: models, pictures and material scripts */
bool
IsViewable( const CORE::CString& path )
{
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path ).Lowercase();
    static const char* const viewable[] = { "gltf", "glb", "fbx", "obj", "mesh", "png", "jpg", "jpeg", "tga", "dds", "ktx", "bmp", "material" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( viewable ) / sizeof( viewable[ 0 ] ) ); ++i )
        if ( extension == viewable[ i ] )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAssetHistoryForm::RegisterEvents( void )
{GUCEF_TRACE;

    OpenRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CAssetHistoryForm::CAssetHistoryForm( void )
    : GUI::CFormEx()
    , m_controller( GUCEF_NULL )
    , m_fetchFolder()
    , m_assetId()
    , m_title()
    , m_servicePath()
    , m_assetPath()
    , m_placedServicePath()
    , m_placedAssetPath()
    , m_noAssetReason( "Select an asset of the store to see its revisions" )
    , m_resolveFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_resolving( false )
    , m_requested( false )
    , m_history()
    , m_hasHistory( false )
    , m_rowRevisions()
    , m_selected( -1 )
    , m_confirming( false )
    , m_confirmRevision( -1 )
    , m_outcome()
    , m_fetchedText()
    , m_fetchedRevision( -1 )
    , m_comparisonText()
    , m_comparedRevision( -1 )
    , m_confirmingEdit( false )
    , m_editRevision( -1 )
    , m_updatingWidgets( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAssetHistoryForm::~CAssetHistoryForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::Build( GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == host )
        return false;
    SetContext( host->GetContext() );
    SetParent( host );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "AssetHistory", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* summary = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Summary", "0,8 0,4", "1,-16 0,46" );
    Set( summary, GUI::EWidgetProperty_WordWrap, "true" );
    Set( summary, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( summary, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Revisions", "0,8 0,54", "1,-16 0.35,-56" );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The revisions of the asset, newest first; select one for its notes and files" );
    CORE::CDataNode* details = GUI::CFormLayout::AddWidgetNode( *root, "Textbox", "Details", "0,8 0.35,2", "1,-16 0.65,-146" );
    Set( details, GUI::EWidgetProperty_WordWrap, "true" );
    Set( details, GUI::EWidgetProperty_Tooltip, "The selected revision: its notes as they were written, the author, the date, the files and the comparison with the current revision" );
    CORE::CDataNode* notes = GUI::CFormLayout::AddWidgetNode( *root, "TextEditor", "MakeCurrentNotes", "0,8 1,-140", "1,-16 0,64" );
    Set( notes, GUI::EWidgetProperty_MaxLength, "1000" );
    Set( notes, GUI::EWidgetProperty_Tooltip, "The notes for making the selected revision current again: why (required, several lines allowed)" );
    Set( notes, GUI::EWidgetProperty_EmptyText, "Notes for Make current: why this revision again" );
    AddButton( *root, "Open", "Open", "0,8 1,-72", "0.5,-12 0,30", "Fetches the files of the selected revision and shows them, read only" );
    AddButton( *root, "Compare", "Compare with current", "0.5,4 1,-72", "0.5,-12 0,30", "Shows per file what differs between the selected revision and the current revision" );
    AddButton( *root, "MakeCurrent", "Make current...", "0,8 1,-36", "0.5,-12 0,30", "Makes the selected revision current again as a new revision, with the notes above; asks first" );
    AddButton( *root, "EditFrom", "Edit from this revision...", "0.5,4 1,-36", "0.5,-12 0,30",
               "Puts the files of the selected revision into the working copy of the asset, based on the current revision; publishing it makes a new revision. Asks first when the copy has changes" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CAssetHistoryForm::OnButtonActivated );
    const char* const buttons[] = { "Open", "Compare", "MakeCurrent", "EditFrom" };
    for ( UInt32 i=0; i<4; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CWidget* notes = GetWidget( "MakeCurrentNotes" );
    if ( GUCEF_NULL != notes )
    {
        TEventCallback notesCallback( this, &CAssetHistoryForm::OnNotesChanged );
        SubscribeTo( notes, GUI::CTextEditor::TextChangedEvent, notesCallback );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Revisions" );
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
        TEventCallback selectCallback( this, &CAssetHistoryForm::OnRowSelected );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
    ShowHistory();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetController( CWorkbenchChangesController* controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_controller )
        UnsubscribeFrom( m_controller );
    m_controller = controller;
    if ( GUCEF_NULL != m_controller )
    {
        TEventCallback callback( this, &CAssetHistoryForm::OnControllerEvent );
        SubscribeTo( m_controller, CWorkbenchChangesController::HistoryEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::MakeCurrentEndedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::RevisionFetchedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::PublishEndedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::ComparedEvent, callback );
        SubscribeTo( m_controller, CWorkbenchChangesController::EditStartedEvent, callback );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetFetchFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_fetchFolder = vfsFolder;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetAsset( const CORE::CString& assetId, const CORE::CString& title )
{GUCEF_TRACE;

    if ( assetId == m_assetId && m_servicePath.IsNULLOrEmpty() && !assetId.IsNULLOrEmpty() )
        return;
    m_assetId = assetId;
    m_title = title;
    m_servicePath.Clear();
    m_assetPath.Clear();
    m_placedServicePath.Clear();
    m_placedAssetPath.Clear();
    m_noAssetReason = assetId.IsNULLOrEmpty() ? CORE::CString( "Select an asset of the store to see its revisions" ) : CORE::CString::Empty;
    m_resolving = false;
    m_resolveFuture = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    m_requested = false;
    m_hasHistory = false;
    m_history.Clear();
    m_selected = -1;
    m_confirming = false;
    m_outcome.Clear();
    m_fetchedText.Clear();
    m_fetchedRevision = -1;
    m_comparisonText.Clear();
    m_comparedRevision = -1;
    m_confirmingEdit = false;
    m_editRevision = -1;
    ShowHistory();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetAssetPath( const CORE::CString& servicePath, const CORE::CString& assetPath, const CORE::CString& title )
{GUCEF_TRACE;

    if ( servicePath == m_servicePath && !servicePath.IsNULLOrEmpty() )
        return;
    SetAsset( CORE::CString::Empty, title );
    m_servicePath = servicePath;
    m_assetPath = assetPath;
    m_noAssetReason.Clear();
    ShowHistory();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetNoAsset( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_assetId.IsNULLOrEmpty() && m_servicePath.IsNULLOrEmpty() && reason == m_noAssetReason )
        return;
    SetAsset( CORE::CString::Empty, CORE::CString::Empty );
    m_noAssetReason = reason;
    ShowHistory();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetHistoryForm::GetAssetId( void ) const
{GUCEF_TRACE;

    return m_assetId;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::IsVisibleNow( void )
{GUCEF_TRACE;

    GUI::CWidget* root = GetRootWidget();
    return GUCEF_NULL != root && root->IsEffectivelyVisible();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::TakeResolve( void )
{GUCEF_TRACE;

    if ( !m_resolving || !m_resolveFuture.IsReady() )
        return;
    m_resolving = false;
    const CORE::CFutureResult answered = m_resolveFuture;
    m_resolveFuture = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    ASSETSTORE::CAssetPackRecord pack;
    if ( !ASSETSTORE::CIAssetStoreService::TryGetFutureResult( answered, pack ) || pack.m_packId.IsNULLOrEmpty() )
    {
        m_noAssetReason = "The service knows no pack of " + m_assetPath + ": it has no revisions";
        m_servicePath.Clear();
        ShowHistory();
        return;
    }
    m_assetId = ASSETSTORE::CAssetPackIndexLoader::MakeResourceId( pack.m_packId, m_assetPath );
    m_requested = false;
    ShowHistory();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::Update( void )
{GUCEF_TRACE;

    TakeResolve();
    if ( GUCEF_NULL == m_controller || m_controller->GetService().IsNULL() || !IsVisibleNow() )
        return;
    // only while the tab is seen: an asset named by its path is resolved, its history read
    if ( m_assetId.IsNULLOrEmpty() && !m_servicePath.IsNULLOrEmpty() && !m_resolving )
    {
        ASSETSTORE::TAssetStoreServicePtr service = m_controller->GetService();
        m_resolveFuture = service->FindPackOfPathAsync( m_servicePath );
        m_resolving = true;
        ShowHistory();
        return;
    }
    // the answers of another service were let go (the controller forgets them when its service changes): asked again
    if ( !m_assetId.IsNULLOrEmpty() && m_requested && !m_controller->IsHistoryPending() && GUCEF_NULL == m_controller->GetHistory( m_assetId ) &&
         m_controller->GetHistoryProblem( m_assetId ).IsNULLOrEmpty() )
        m_requested = false;
    if ( !m_assetId.IsNULLOrEmpty() && !m_requested )
    {
        m_requested = m_controller->RequestHistory( m_assetId );
        ShowHistory();
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller || m_assetId.IsNULLOrEmpty() )
        return false;
    m_requested = m_controller->RequestHistory( m_assetId );
    return m_requested;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::DescribeAuthor( const CORE::CDataNode& revision )
{GUCEF_TRACE;

    const CORE::CString kind = Text( revision, "authorKind" );
    const CORE::CString client = Text( revision, "authorClient" );
    const CORE::CString device = Text( revision, "authorDevice" );
    CORE::CString author;
    if ( "agent" == kind )
        author = client.IsNULLOrEmpty() ? CORE::CString( "an agent" ) : client;
    else
    if ( "owner" == kind || kind.IsNULLOrEmpty() )
        author = "you";
    else
        author = kind;
    if ( !device.IsNULLOrEmpty() )
        author += " (" + device + ")";
    return author;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CAssetHistoryForm::FindRevision( Int64 revision ) const
{GUCEF_TRACE;

    const CORE::CDataNode* list = m_hasHistory ? m_history.FindChild( "revisions" ) : GUCEF_NULL;
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator r = list->ConstBegin(); r != list->ConstEnd(); ++r )
        if ( (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true ) == revision )
            return *r;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetHistoryForm::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rowRevisions.size();
}

/*-------------------------------------------------------------------------*/

Int64
CAssetHistoryForm::GetRowRevision( UInt32 row ) const
{GUCEF_TRACE;

    return row < m_rowRevisions.size() ? m_rowRevisions[ row ] : -1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::GetCellText( UInt32 row, EColumn column ) const
{GUCEF_TRACE;

    if ( row >= m_rowRevisions.size() )
        return CORE::CString::Empty;
    const Int64 number = m_rowRevisions[ row ];
    const CORE::CDataNode* revision = FindRevision( number );
    const Int64 current = m_history.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
    switch ( column )
    {
        case COLUMN_REVISION: return "r" + CORE::Int64ToString( number );
        case COLUMN_STATE:
        {
            if ( GUCEF_NULL == revision )
                return 0 == current ? "current" : "earlier";
            return Text( *revision, "state" );
        }
        case COLUMN_AUTHOR: return GUCEF_NULL == revision ? CORE::CString( "-" ) : DescribeAuthor( *revision );
        case COLUMN_NOTES:
        {
            if ( GUCEF_NULL == revision )
                return "the plain conversion of the original";
            // the first line of the notes; they are shown, never followed
            const CORE::CString notes = Text( *revision, "notes" );
            const Int32 end = notes.HasChar( '\n' );
            return end >= 0 ? notes.SubstrToIndex( (UInt32) end, true ) : notes;
        }
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::GetSummaryText( void ) const
{GUCEF_TRACE;

    if ( m_assetId.IsNULLOrEmpty() )
    {
        if ( m_resolving || !m_servicePath.IsNULLOrEmpty() )
            return "Looking up " + m_title + " in the store...";
        return m_noAssetReason;
    }
    if ( GUCEF_NULL != m_controller && !m_controller->GetHistoryProblem( m_assetId ).IsNULLOrEmpty() )
        return m_title + ": the revisions cannot be read. " + m_controller->GetHistoryProblem( m_assetId );
    if ( !m_hasHistory )
        return m_title + ": reading the revisions...";
    const Int64 current = m_history.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
    const bool adjusted = m_history.GetAttributeValueOrChildValueByName( "adjusted" ).AsBool( false, true );
    const bool review = m_history.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( false, true );
    const UInt32 total = m_history.GetAttributeValueOrChildValueByName( "total" ).AsUInt32( 0, true );
    CORE::CString text = m_title + ": " + ( adjusted ? "adjusted r" + CORE::Int64ToString( current ) :
                                            ( current > 0 ? "r" + CORE::Int64ToString( current ) + ", not adjusted" : CORE::CString( "not adjusted (the plain conversion)" ) ) );
    if ( review )
        text += ", needs review";
    text += "; " + CORE::UInt32ToString( total ) + ( 1 == total ? " revision" : " revisions" );
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::GetDetailsText( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    if ( !m_outcome.IsNULLOrEmpty() )
        text += m_outcome + "\n\n";
    if ( m_selected < 0 )
        return text;
    // the comparison first: it is what was asked for last
    if ( m_comparedRevision == m_selected && !m_comparisonText.IsNULLOrEmpty() )
        text += m_comparisonText + "\n\n";
    const CORE::CDataNode* revision = FindRevision( m_selected );
    if ( GUCEF_NULL == revision )
    {
        text += "Revision 0 is the plain conversion of the original: it has no files of its own.";
        return text;
    }
    text += "Revision " + CORE::Int64ToString( m_selected ) + ", " + Text( *revision, "state" );
    const Int64 revertsTo = revision->GetAttributeValueOrChildValueByName( "revertsTo" ).AsInt64( -1, true );
    if ( revertsTo >= 0 )
        text += ", made revision " + CORE::Int64ToString( revertsTo ) + " current again";
    text += "\nBy " + DescribeAuthor( *revision ) + " at " + CWorkbenchJobsForm::FormatUnixEpochMilliseconds( revision->GetAttributeValueOrChildValueByName( "createdMs" ).AsInt64( 0, true ) ) + " UTC";
    text += "\nChange set " + Text( *revision, "setId" ) + "\n\nNotes:\n" + Text( *revision, "notes" ) + "\n\nFiles:";
    CORE::CString::StringVector entries;
    revision->GetValuesOfChildByName( "entries", entries );
    for ( size_t e=0; e<entries.size(); ++e )
        text += "\n  " + entries[ e ];
    if ( entries.empty() )
        text += " none";
    if ( m_fetchedRevision == m_selected && !m_fetchedText.IsNULLOrEmpty() )
        text += "\n\n" + m_fetchedText;
    return text;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::ShowHistory( void )
{GUCEF_TRACE;

    m_rowRevisions.clear();
    if ( m_hasHistory )
    {
        const CORE::CDataNode* list = m_history.FindChild( "revisions" );
        bool hasZero = false;
        for ( CORE::CDataNode::const_iterator r = GUCEF_NULL == list ? m_history.ConstEnd() : list->ConstBegin(); GUCEF_NULL != list && r != list->ConstEnd(); ++r )
        {
            const Int64 number = (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true );
            m_rowRevisions.push_back( number );
            hasZero = hasZero || 0 == number;
        }
        // revision 0, the plain conversion, is always there and can be made current again
        if ( !hasZero )
            m_rowRevisions.push_back( 0 );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Revisions" );
    if ( GUCEF_NULL != grid )
    {
        GUI::CGridView::TRowVector rows;
        Int32 selected = -1;
        for ( UInt32 r=0; r<(UInt32) m_rowRevisions.size(); ++r )
        {
            GUI::CGridView::TStringVector cells;
            for ( UInt32 c=0; c<(UInt32) COLUMN_COUNT; ++c )
                cells.push_back( GetCellText( r, (EColumn) c ) );
            rows.push_back( cells );
            if ( m_rowRevisions[ r ] == m_selected )
                selected = (Int32) r;
        }
        m_updatingWidgets = true;
        grid->SetRows( rows );
        if ( selected >= 0 )
            grid->SetSelectedRow( selected );
        m_updatingWidgets = false;
    }
    ShowState();
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::IsActionEnabled( const CORE::CString& buttonName ) const
{GUCEF_TRACE;

    const bool selected = m_selected >= 0 && !m_assetId.IsNULLOrEmpty() && m_hasHistory;
    const Int64 current = m_history.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
    if ( "Open" == buttonName )
        return m_confirming || m_confirmingEdit || ( selected && m_selected > 0 && GUCEF_NULL != m_controller && !m_controller->IsFetching() );
    if ( "Compare" == buttonName )
        return !m_confirming && !m_confirmingEdit && selected && GUCEF_NULL != m_controller && !m_controller->IsComparing() && !m_fetchFolder.IsNULLOrEmpty();
    if ( "EditFrom" == buttonName )
    {
        if ( m_confirmingEdit )
            return GUCEF_NULL != m_controller && !m_controller->IsStartingEdit();
        return !m_confirming && selected && GUCEF_NULL != m_controller && !m_controller->IsStartingEdit() && !m_assetId.IsNULLOrEmpty();
    }
    if ( "MakeCurrent" == buttonName )
    {
        if ( m_confirmingEdit )
            return false;
        if ( m_confirming )
            return GUCEF_NULL != m_controller && !m_controller->IsMakingCurrent();
        CORE::CString notes;
        GUI::CWidget* edit = const_cast< CAssetHistoryForm* >( this )->GetWidget( "MakeCurrentNotes" );
        if ( GUCEF_NULL != edit )
            notes = edit->GetProperty( GUI::EWidgetProperty_Text );
        return selected && m_selected != current && HasText( notes ) && GUCEF_NULL != m_controller && !m_controller->IsMakingCurrent();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::ShowState( void )
{GUCEF_TRACE;

    const CORE::CString summaryText = GetSummaryText();
    GUI::CWidget* summary = GetWidget( "Summary" );
    if ( GUCEF_NULL != summary )
    {
        summary->SetProperty( GUI::EWidgetProperty_Text, summaryText );
        summary->SetProperty( GUI::EWidgetProperty_Tooltip, summaryText );
    }
    GUI::CWidget* details = GetWidget( "Details" );
    if ( GUCEF_NULL != details )
    {
        CORE::CString text;
        if ( m_confirming )
            text = "Make revision " + CORE::Int64ToString( m_confirmRevision ) + " of " + m_title +
                   " current again? A new revision is published with its files and the notes; the history keeps every revision. Confirm to go ahead.";
        else
        if ( m_confirmingEdit )
        {
            const UInt32 pending = CountPendingChanges();
            text = "The working copy of " + m_title + " has " + CORE::UInt32ToString( pending ) + ( 1 == pending ? " change that is" : " changes that are" ) +
                   " not published. Editing from revision " + CORE::Int64ToString( m_editRevision ) + " replaces " + ( 1 == pending ? "it" : "them" ) +
                   " with the files of that revision, based on the current revision. Confirm to go ahead, or Cancel to keep " + ( 1 == pending ? "it." : "them." );
        }
        else
            text = GetDetailsText();
        if ( details->GetProperty( GUI::EWidgetProperty_Text ) != text )
            details->SetProperty( GUI::EWidgetProperty_Text, text );
    }
    GUI::CWidget* open = GetWidget( "Open" );
    if ( GUCEF_NULL != open )
    {
        open->SetProperty( GUI::EWidgetProperty_Text, m_confirming || m_confirmingEdit ? "Cancel" : "Open" );
        open->SetEnabled( IsActionEnabled( "Open" ) );
    }
    GUI::CWidget* compare = GetWidget( "Compare" );
    if ( GUCEF_NULL != compare )
        compare->SetEnabled( IsActionEnabled( "Compare" ) );
    GUI::CWidget* makeCurrent = GetWidget( "MakeCurrent" );
    if ( GUCEF_NULL != makeCurrent )
    {
        makeCurrent->SetProperty( GUI::EWidgetProperty_Text, m_confirming ? "Confirm" : "Make current..." );
        makeCurrent->SetEnabled( IsActionEnabled( "MakeCurrent" ) );
    }
    GUI::CWidget* editFrom = GetWidget( "EditFrom" );
    if ( GUCEF_NULL != editFrom )
    {
        editFrom->SetProperty( GUI::EWidgetProperty_Text, m_confirmingEdit ? "Confirm" : "Edit from this revision..." );
        editFrom->SetEnabled( IsActionEnabled( "EditFrom" ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::SelectRevision( Int64 revision )
{GUCEF_TRACE;

    for ( size_t r=0; r<m_rowRevisions.size(); ++r )
    {
        if ( m_rowRevisions[ r ] != revision )
            continue;
        m_selected = revision;
        m_confirming = false;
        m_confirmingEdit = false;
        ShowHistory();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Int64
CAssetHistoryForm::GetSelectedRevision( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::SetMakeCurrentNotes( const CORE::CString& notes )
{GUCEF_TRACE;

    GUI::CWidget* edit = GetWidget( "MakeCurrentNotes" );
    if ( GUCEF_NULL != edit )
        edit->SetProperty( GUI::EWidgetProperty_Text, notes );
    ShowState();
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::OpenSelected( void )
{GUCEF_TRACE;

    if ( !IsActionEnabled( "Open" ) || m_confirming || m_fetchFolder.IsNULLOrEmpty() )
        return false;
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( m_fetchFolder, ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( m_assetId ) ),
                                                                  "r" + CORE::Int64ToString( m_selected ) );
    CORE::CString problem;
    if ( !m_controller->FetchRevision( m_assetId, m_selected, folder, problem ) )
    {
        m_outcome = "The files of revision " + CORE::Int64ToString( m_selected ) + " cannot be fetched: " + problem;
        ShowState();
        return false;
    }
    m_fetchedRevision = m_selected;
    m_fetchedText = "Fetching the files...";
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::RequestMakeCurrent( void )
{GUCEF_TRACE;

    if ( m_confirming || !IsActionEnabled( "MakeCurrent" ) )
        return false;
    m_confirming = true;
    m_confirmRevision = m_selected;
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::IsConfirming( void ) const
{GUCEF_TRACE;

    return m_confirming;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::ConfirmMakeCurrent( void )
{GUCEF_TRACE;

    if ( !m_confirming || GUCEF_NULL == m_controller )
        return false;
    m_confirming = false;
    CORE::CString notes;
    GUI::CWidget* edit = GetWidget( "MakeCurrentNotes" );
    if ( GUCEF_NULL != edit )
        notes = edit->GetProperty( GUI::EWidgetProperty_Text );
    CORE::CString problem;
    if ( !m_controller->MakeCurrent( m_assetId, m_confirmRevision, notes, problem ) )
    {
        m_outcome = "Revision " + CORE::Int64ToString( m_confirmRevision ) + " cannot be made current: " + problem;
        ShowState();
        return false;
    }
    m_outcome = "Making revision " + CORE::Int64ToString( m_confirmRevision ) + " current again...";
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::CancelMakeCurrent( void )
{GUCEF_TRACE;

    m_confirming = false;
    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::CancelConfirmation( void )
{GUCEF_TRACE;

    m_confirming = false;
    m_confirmingEdit = false;
    ShowState();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::MakeComparisonFolder( const CORE::CString& fetchFolder, const CORE::CString& assetId )
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( fetchFolder, ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( assetId ) ), "compare" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::CompareSelected( void )
{GUCEF_TRACE;

    if ( !IsActionEnabled( "Compare" ) )
        return false;
    CORE::CString problem;
    if ( !m_controller->CompareWithCurrent( m_assetId, m_selected, MakeComparisonFolder( m_fetchFolder, m_assetId ), problem ) )
    {
        m_outcome = "Revision " + CORE::Int64ToString( m_selected ) + " cannot be compared: " + problem;
        ShowState();
        return false;
    }
    m_outcome.Clear();
    m_comparedRevision = m_selected;
    m_comparisonText = "Fetching revision " + CORE::Int64ToString( m_selected ) + " and the current revision to compare them...";
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetHistoryForm::GetComparisonText( void ) const
{GUCEF_TRACE;

    return m_comparisonText;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetHistoryForm::DescribeComparison( const CWorkbenchChangesController::SRevisionComparison& comparison )
{GUCEF_TRACE;

    if ( !comparison.problem.IsNULLOrEmpty() )
        return "Revision " + CORE::Int64ToString( comparison.revision ) + " cannot be compared with the current revision: " + comparison.problem;
    const CORE::CString leftName = "r" + CORE::Int64ToString( comparison.revision );
    const CORE::CString rightName = "r" + CORE::Int64ToString( comparison.currentRevision );
    CORE::CString text = "Revision " + CORE::Int64ToString( comparison.revision ) + " compared with the current revision " + CORE::Int64ToString( comparison.currentRevision ) + ":";
    if ( comparison.revision == comparison.currentRevision )
        return text + "\nThis is the current revision: nothing differs.";

    // the entry keys of both sides, in order, each once
    const CORE::CString leftFolder = ASSETCONVERTER::CVfsPaths::Join( comparison.vfsFolder, leftName ) + "/";
    const CORE::CString rightFolder = ASSETCONVERTER::CVfsPaths::Join( comparison.vfsFolder, "current" ) + "/";
    CORE::CString::StringSet keys;
    CORE::CString::StringMap leftPaths, rightPaths;
    for ( size_t f=0; f<comparison.revisionFiles.size(); ++f )
    {
        const CORE::CString& path = comparison.revisionFiles[ f ];
        const CORE::CString key = 0 == path.HasSubstr( leftFolder, true ) ? path.CutChars( leftFolder.Length(), true ) : path;
        keys.insert( key );
        leftPaths[ key ] = path;
    }
    for ( size_t f=0; f<comparison.currentFiles.size(); ++f )
    {
        const CORE::CString& path = comparison.currentFiles[ f ];
        const CORE::CString key = 0 == path.HasSubstr( rightFolder, true ) ? path.CutChars( rightFolder.Length(), true ) : path;
        keys.insert( key );
        rightPaths[ key ] = path;
    }
    if ( keys.empty() )
        return text + "\nNeither revision has files of its own: both are the plain conversion of the original.";

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    UInt32 differing = 0;
    CORE::CString files;
    for ( CORE::CString::StringSet::const_iterator k = keys.begin(); k != keys.end(); ++k )
    {
        CORE::CDynamicBuffer left, right;
        CORE::CString::StringMap::const_iterator l = leftPaths.find( *k );
        CORE::CString::StringMap::const_iterator r = rightPaths.find( *k );
        const bool hasLeft = l != leftPaths.end() && vfs.LoadFile( left, (*l).second, "rb" );
        const bool hasRight = r != rightPaths.end() && vfs.LoadFile( right, (*r).second, "rb" );
        const bool same = hasLeft && hasRight && left.GetDataSize() == right.GetDataSize() &&
                          CAssetWorkingCopyStore::Sha256Of( left ) == CAssetWorkingCopyStore::Sha256Of( right );
        CORE::CString state;
        if ( same )
            state = "the same in both";
        else
        if ( hasLeft && hasRight )
            state = "differs";
        else
            state = hasLeft ? "only in revision " + CORE::Int64ToString( comparison.revision ) : "only in the current revision";
        if ( !same )
            ++differing;
        files += "\n\n== " + *k + ": " + state;
        if ( same )
            continue;
        CChangesPanelForm::SDiffSide leftSide;
        leftSide.name = leftName + "/" + *k;
        leftSide.title = "Revision " + CORE::Int64ToString( comparison.revision );
        leftSide.missing = "Revision " + CORE::Int64ToString( comparison.revision ) + ": none (the file is not in this revision)";
        leftSide.exists = hasLeft;
        leftSide.content = &left;
        CChangesPanelForm::SDiffSide rightSide;
        rightSide.name = rightName + "/" + *k;
        rightSide.title = "Current revision " + CORE::Int64ToString( comparison.currentRevision );
        rightSide.missing = "Current revision " + CORE::Int64ToString( comparison.currentRevision ) + ": none (the file is not in the current revision)";
        rightSide.exists = hasRight;
        rightSide.content = &right;
        files += "\n" + CChangesPanelForm::MakeComparisonText( *k, leftSide, rightSide, "The file is the same in both revisions" );
    }
    text += " " + CORE::UInt32ToString( differing ) + " of " + CORE::UInt32ToString( (UInt32) keys.size() ) + ( 1 == keys.size() ? " file differs." : " files differ." );
    return text + files;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetHistoryForm::CountPendingChanges( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_controller || m_controller->GetChangeSet().IsNULL() )
        return 0;
    TWorkbenchChangeSetPtr changes = m_controller->GetChangeSet();
    CAssetWorkingCopy copy;
    CORE::CString servicePath, assetPath;
    if ( !m_assetId.IsNULLOrEmpty() && changes->FindCopyOfAsset( m_assetId, copy ) )
        return changes->CountChanges( copy.serviceKey, copy.servicePath );
    if ( GetEditPlace( servicePath, assetPath ) )
        return changes->CountChanges( changes->GetServiceKey(), servicePath );
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::GetEditPlace( CORE::CString& servicePath, CORE::CString& assetPath ) const
{GUCEF_TRACE;

    servicePath.Clear();
    assetPath.Clear();
    if ( m_assetId.IsNULLOrEmpty() )
        return false;
    // the asset shown: its path in the store is known
    if ( !m_servicePath.IsNULLOrEmpty() && !m_assetPath.IsNULLOrEmpty() )
    {
        servicePath = m_servicePath;
        assetPath = m_assetPath;
        return true;
    }
    // the place an edit from a revision found for an asset chosen by its id
    if ( !m_placedServicePath.IsNULLOrEmpty() )
    {
        servicePath = m_placedServicePath;
        assetPath = m_placedAssetPath;
        return true;
    }
    // an asset chosen by its id: the working copy it has already
    if ( GUCEF_NULL == m_controller || m_controller->GetChangeSet().IsNULL() )
        return false;
    CAssetWorkingCopy copy;
    if ( !m_controller->GetChangeSet()->FindCopyOfAsset( m_assetId, copy ) || copy.servicePath.IsNULLOrEmpty() || copy.assetPath.IsNULLOrEmpty() )
        return false;
    servicePath = copy.servicePath;
    assetPath = copy.assetPath;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::RequestEditFromRevision( void )
{GUCEF_TRACE;

    if ( m_confirmingEdit || m_confirming || !IsActionEnabled( "EditFrom" ) )
        return false;
    m_editRevision = m_selected;
    CORE::CString servicePath, assetPath;
    const bool placed = GetEditPlace( servicePath, assetPath );
    if ( CountPendingChanges() > 0 )
    {
        m_confirmingEdit = true;
        ShowState();
        return true;
    }
    // an asset known by its id only: its place is asked on the pool, and changes found there are asked about first
    return StartEditFromRevision( placed );
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::IsConfirmingEdit( void ) const
{GUCEF_TRACE;

    return m_confirmingEdit;
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::ConfirmEditFromRevision( void )
{GUCEF_TRACE;

    if ( !m_confirmingEdit )
        return false;
    m_confirmingEdit = false;
    return StartEditFromRevision( true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetHistoryForm::StartEditFromRevision( bool replacePending )
{GUCEF_TRACE;

    CORE::CString servicePath, assetPath, problem;
    if ( !GetEditPlace( servicePath, assetPath ) )
    {
        servicePath.Clear();
        assetPath.Clear();
    }
    if ( GUCEF_NULL == m_controller || !m_controller->EditFromRevision( servicePath, assetPath, m_assetId, m_editRevision, problem, replacePending ) )
    {
        m_outcome = "Revision " + CORE::Int64ToString( m_editRevision ) + " cannot be edited: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "the asset is not known by its place in the store" ) : problem );
        ShowState();
        return false;
    }
    m_outcome = "Putting the files of revision " + CORE::Int64ToString( m_editRevision ) + " into the working copy...";
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetHistoryForm::GetOutcome( void ) const
{GUCEF_TRACE;

    return m_outcome;
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::OnControllerEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* assetId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( CWorkbenchChangesController::PublishEndedEvent == eventId )
    {
        // a publication of this asset adds a revision once its job ran: read again on the next look
        m_requested = false;
        return;
    }
    if ( GUCEF_NULL == assetId || assetId->GetData() != m_assetId || m_assetId.IsNULLOrEmpty() )
        return;
    if ( CWorkbenchChangesController::ComparedEvent == eventId )
    {
        const CWorkbenchChangesController::SRevisionComparison& comparison = m_controller->GetComparison();
        m_comparedRevision = comparison.revision;
        m_comparisonText = DescribeComparison( comparison );
        // the service has moved on since the history was read: it is read again
        if ( comparison.problem.IsNULLOrEmpty() && comparison.currentRevision != m_history.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true ) )
            Refresh();
        // the revision in the viewer, where it has a file the viewer shows
        CORE::CString viewable;
        for ( size_t f=0; f<comparison.revisionFiles.size() && viewable.IsNULLOrEmpty() && comparison.problem.IsNULLOrEmpty(); ++f )
            if ( IsViewable( comparison.revisionFiles[ f ] ) )
                viewable = comparison.revisionFiles[ f ];
        if ( !viewable.IsNULLOrEmpty() )
            m_comparisonText += "\n\nThe viewer shows " + viewable + " of revision " + CORE::Int64ToString( comparison.revision ) + ".";
        ShowState();
        if ( !viewable.IsNULLOrEmpty() )
        {
            CORE::TCloneableString path( viewable );
            NotifyObservers( OpenRequestedEvent, &path );
        }
        return;
    }
    if ( CWorkbenchChangesController::EditStartedEvent == eventId )
    {
        const CWorkbenchChangesController::SEditOutcome& outcome = m_controller->GetEditOutcome();
        if ( !outcome.succeeded && outcome.pendingChanges > 0 )
        {
            // found where the asset is: asked as for a working copy that was known before
            m_placedServicePath = outcome.servicePath;
            m_placedAssetPath = outcome.assetPath;
            m_editRevision = outcome.revision;
            m_confirmingEdit = true;
            m_outcome.Clear();
            ShowState();
            return;
        }
        if ( !outcome.succeeded )
            m_outcome = "Revision " + CORE::Int64ToString( outcome.revision ) + " could not be put into the working copy: " + outcome.problem;
        else
        if ( outcome.revision == outcome.baseRevision )
            m_outcome = "Revision " + CORE::Int64ToString( outcome.revision ) + " is the current revision: the working copy of " + m_title + " has no changes.";
        else
            m_outcome = "The working copy of " + m_title + " holds the files of revision " + CORE::Int64ToString( outcome.revision ) + ", based on the current revision " +
                        CORE::Int64ToString( outcome.baseRevision ) + ". Change them or publish them as they are from the Changes page: a new revision is made.";
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetHistoryForm: " << m_outcome );
        ShowState();
        return;
    }
    if ( CWorkbenchChangesController::HistoryEvent == eventId )
    {
        const CORE::CDataNode* history = m_controller->GetHistory( m_assetId );
        m_hasHistory = GUCEF_NULL != history;
        if ( m_hasHistory )
            m_history = *history;
        else
            m_history.Clear();
        ShowHistory();
        return;
    }
    if ( CWorkbenchChangesController::MakeCurrentEndedEvent == eventId )
    {
        const CWorkbenchChangeSet::SPackPublication& outcome = m_controller->GetMakeCurrentOutcome();
        if ( CWorkbenchChangeSet::ResultOk == outcome.code )
            m_outcome = "Revision " + CORE::Int64ToString( m_confirmRevision ) + " is made current again as change set " + outcome.setId + "; its job makes the new revision";
        else
        if ( CWorkbenchChangeSet::ResultConflict == outcome.code )
            m_outcome = "Another revision became current meanwhile: the history is read again; choose again. " + outcome.message;
        else
            m_outcome = "Revision " + CORE::Int64ToString( m_confirmRevision ) + " was not made current (" + outcome.code + "): " + outcome.message;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetHistoryForm: " << m_outcome );
        Refresh();
        ShowState();
        return;
    }
    if ( CWorkbenchChangesController::RevisionFetchedEvent == eventId )
    {
        const CORE::CString::StringVector& files = m_controller->GetFetchedFiles();
        if ( !m_controller->GetFetchProblem().IsNULLOrEmpty() )
        {
            m_fetchedText = "The files could not be fetched: " + m_controller->GetFetchProblem();
            ShowState();
            return;
        }
        m_fetchedText = "Fetched into " + ASSETCONVERTER::CVfsPaths::FolderOf( files.empty() ? m_fetchFolder : files[ 0 ] ) + " (read only):";
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CString viewable;
        for ( size_t f=0; f<files.size(); ++f )
        {
            m_fetchedText += "\n" + files[ f ];
            if ( viewable.IsNULLOrEmpty() && IsViewable( files[ f ] ) )
                viewable = files[ f ];
            CORE::CDynamicBuffer content;
            if ( !IsViewable( files[ f ] ) && vfs.LoadFile( content, files[ f ], "rb" ) && CChangesPanelForm::IsText( content ) )
            {
                const UInt32 shown = content.GetDataSize() < ShownTextBytes ? content.GetDataSize() : ShownTextBytes;
                m_fetchedText += ":\n" + CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), shown );
                if ( shown < content.GetDataSize() )
                    m_fetchedText += "\n(the first " + CORE::UInt32ToString( ShownTextBytes ) + " bytes of " + CORE::UInt32ToString( content.GetDataSize() ) + ")";
            }
        }
        ShowState();
        if ( !viewable.IsNULLOrEmpty() )
        {
            CORE::TCloneableString path( viewable );
            NotifyObservers( OpenRequestedEvent, &path );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Revisions" );
    if ( GUCEF_NULL == grid )
        return;
    const Int32 row = grid->GetSelectedRow();
    if ( row >= 0 && row < (Int32) m_rowRevisions.size() )
    {
        m_selected = m_rowRevisions[ row ];
        m_confirming = false;
        m_confirmingEdit = false;
        ShowState();
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::OnNotesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ShowState();
}

/*-------------------------------------------------------------------------*/

void
CAssetHistoryForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CWidget* widget = static_cast< const GUI::CWidget* >( notifier );
    if ( GUCEF_NULL == widget )
        return;
    const CORE::CString name = widget->GetName();
    if ( "Open" == name )
    {
        if ( m_confirming || m_confirmingEdit )
            CancelConfirmation();
        else
            OpenSelected();
    }
    else
    if ( "Compare" == name )
    {
        CompareSelected();
    }
    else
    if ( "EditFrom" == name )
    {
        if ( m_confirmingEdit )
            ConfirmEditFromRevision();
        else
            RequestEditFromRevision();
    }
    else
    if ( "MakeCurrent" == name )
    {
        if ( m_confirming )
            ConfirmMakeCurrent();
        else
            RequestMakeCurrent();
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetHistoryForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAssetHistoryForm";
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
