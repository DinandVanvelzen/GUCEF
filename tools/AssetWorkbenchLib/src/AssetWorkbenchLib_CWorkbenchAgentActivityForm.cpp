/*
 *  AssetWorkbenchLib: the page Agent of the drawer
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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CCHECKBOX_H
#include "gucefGUI_CCheckbox.h"
#define GUCEF_GUI_CCHECKBOX_H
#endif /* GUCEF_GUI_CCHECKBOX_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#include "AssetWorkbenchLib_CWorkbenchAgentAccess.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentActivityForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CEvent CWorkbenchAgentActivityForm::SettingsRequestedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentActivityForm::SettingsRequestedEvent";

/*-------------------------------------------------------------------------*/

namespace {

const char* const g_columnTitles[] = { "Time (UTC)", "Agent", "Tool", "Arguments", "Outcome", "ms" };
const Int32 g_columnWidths[] = { 11, 14, 17, 30, 21, 7 };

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
TimeText( const CORE::CDateTime& time )
{
    CORE::CString text;
    const Int32 parts[] = { (Int32) time.GetHours(), (Int32) time.GetMinutes(), (Int32) time.GetSeconds() };
    for ( UInt32 p=0; p<3; ++p )
        text += CORE::CString( p > 0 ? ":" : "" ) + ( parts[ p ] < 10 ? "0" : "" ) + CORE::Int32ToString( parts[ p ] );
    return text;
}

/** The pause state, the seat and the state of the access as one number: the buttons follow it */
UInt32
StateKey( const CWorkbenchAgentAccess& access )
{
    return (UInt32) access.GetState() | ( access.IsPaused() ? 0x10 : 0 ) | ( access.IsDrivingView() ? 0x20 : 0 ) |
           ( access.GetSeatHolder().IsNULLOrEmpty() ? 0 : 0x40 ) | ( access.GetPendingConfirmationCount() > 0 ? 0x80 : 0 );
}

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::RegisterEvents( void )
{GUCEF_TRACE;

    SettingsRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityForm::CWorkbenchAgentActivityForm( void )
    : GUI::CFormEx()
    , m_access( GUCEF_NULL )
    , m_shownRevision( 0xFFFFFFFF )
    , m_shownState( 0xFFFFFFFF )
    , m_selectedSerial( 0 )
    , m_message()
    , m_details()
    , m_updatingWidgets( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityForm::~CWorkbenchAgentActivityForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityForm::GetColumnTitle( EColumn column )
{GUCEF_TRACE;

    return (UInt32) column < (UInt32) COLUMN_COUNT ? CORE::CString( g_columnTitles[ column ] ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityForm::Build( GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == host )
        return false;
    SetContext( host->GetContext() );
    SetParent( host );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "AgentPanel", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    AddButton( *root, "Pause", "Pause agent", "0,8 0,4", "0,120 0,28", "Holds every change an agent asks for; reading goes on" );
    CORE::CDataNode* drive = GUI::CFormLayout::AddWidgetNode( *root, "Checkbox", "DriveView", "0,136 0,4", "0,240 0,28" );
    Set( drive, GUI::EWidgetProperty_Text, "Agent may switch modes" );
    Set( drive, GUI::EWidgetProperty_Tooltip, "While off, an agent cannot change the mode while you work in another one" );
    Set( drive, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    AddButton( *root, "ReleaseSeat", "Release seat", "0,384 0,4", "0,128 0,28", "Frees the seat: another agent may take it with its next change" );
    AddButton( *root, "Settings", "Settings...", "0,520 0,4", "0,112 0,28", "Agent access in the general settings" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,644 0,4", "1,-652 0,28" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Center" );

    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Calls", "0,8 0,36", "0.66,-12 1,-40" );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The calls of agents, newest first; select one to see its change" );
    AddButton( *root, "Show", "Show", "0.66,0 0,36", "0,84 0,28", "Switches to where the call worked and selects the bone or clip it touched" );
    AddButton( *root, "UndoTo", "Undo to here", "0.66,92 0,36", "0,128 0,28", "Undoes the change of this line and every step made after it, step by step as Ctrl+Z does" );
    CORE::CDataNode* details = GUI::CFormLayout::AddWidgetNode( *root, "Textbox", "Details", "0.66,0 0,68", "0.34,-8 1,-72" );
    Set( details, GUI::EWidgetProperty_WordWrap, "true" );
    Set( details, GUI::EWidgetProperty_ReadOnly, "true" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CWorkbenchAgentActivityForm::OnButtonActivated );
    const char* const buttons[] = { "Pause", "ReleaseSeat", "Settings", "Show", "UndoTo" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CWidget* drive = GetWidget( "DriveView" );
    if ( GUCEF_NULL != drive )
    {
        SubscribeTo( drive, GUI::CCheckbox::BoxCheckedEvent, buttonCallback );
        SubscribeTo( drive, GUI::CCheckbox::BoxUncheckedEvent, buttonCallback );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Calls" );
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
        TEventCallback selectCallback( this, &CWorkbenchAgentActivityForm::OnSelectionChanged );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::SetAccess( CWorkbenchAgentAccess* access )
{GUCEF_TRACE;

    m_access = access;
    m_shownRevision = 0xFFFFFFFF;
    m_shownState = 0xFFFFFFFF;
    m_selectedSerial = 0;
    m_message.Clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::Update( bool always )
{GUCEF_TRACE;

    GUI::CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == m_access || GUCEF_NULL == root || ( !always && !root->IsEffectivelyVisible() ) )
        return;
    // nothing is made unless something changed: this runs every frame
    const bool rows = m_access->GetActivity().GetRevision() != m_shownRevision;
    const bool state = StateKey( *m_access ) != m_shownState;
    if ( rows )
    {
        m_shownRevision = m_access->GetActivity().GetRevision();
        ShowRows();
    }
    if ( rows || state )
    {
        m_shownState = StateKey( *m_access );
        ShowState();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAgentActivityForm::GetRowCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_access ? 0 : m_access->GetActivity().GetCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAgentActivityForm::GetRowSerial( UInt32 row ) const
{GUCEF_TRACE;

    return row < GetRowCount() ? m_access->GetActivity().GetAt( row ).serial : 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityForm::GetCellText( UInt32 row, EColumn column ) const
{GUCEF_TRACE;

    if ( row >= GetRowCount() )
        return CORE::CString::Empty;
    const CWorkbenchAgentActivityLog::SEntry& entry = m_access->GetActivity().GetAt( row );
    switch ( column )
    {
        case COLUMN_TIME: return TimeText( entry.timeUtc );
        case COLUMN_CLIENT: return entry.clientName;
        case COLUMN_TOOL: return entry.tool;
        case COLUMN_ARGUMENTS: return entry.arguments;
        case COLUMN_OUTCOME: return entry.outcome;
        case COLUMN_DURATION: return entry.running || entry.tool.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::UInt64ToString( entry.durationMs );
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityForm::SelectRow( UInt32 row )
{GUCEF_TRACE;

    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Calls" );
    const UInt32 serial = GetRowSerial( row );
    if ( GUCEF_NULL == grid || 0 == serial )
        return false;
    m_selectedSerial = serial;
    m_message.Clear();
    m_updatingWidgets = true;
    grid->SetSelectedRow( (Int32) row );
    m_updatingWidgets = false;
    ShowState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::ShowRows( void )
{GUCEF_TRACE;

    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Calls" );
    if ( GUCEF_NULL == grid )
        return;
    GUI::CGridView::TRowVector rows;
    const UInt32 count = GetRowCount();
    rows.reserve( count );
    Int32 selected = -1;
    for ( UInt32 r=0; r<count; ++r )
    {
        GUI::CGridView::TStringVector cells;
        for ( UInt32 c=0; c<(UInt32) COLUMN_COUNT; ++c )
            cells.push_back( GetCellText( r, (EColumn) c ) );
        rows.push_back( cells );
        if ( GetRowSerial( r ) == m_selectedSerial )
            selected = (Int32) r;
    }
    m_updatingWidgets = true;
    grid->SetRows( rows );
    grid->SetSelectedRow( selected );
    m_updatingWidgets = false;
    if ( selected < 0 )
        m_selectedSerial = 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::ShowState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_access || GUCEF_NULL == GetRootWidget() )
        return;
    GUI::CWidget* status = GetWidget( "Status" );
    if ( GUCEF_NULL != status )
    {
        const CORE::CString text = GetStatusText();
        status->SetProperty( GUI::EWidgetProperty_Text, text );
        status->SetProperty( GUI::EWidgetProperty_Tooltip, text );
    }
    GUI::CWidget* pause = GetWidget( "Pause" );
    if ( GUCEF_NULL != pause )
    {
        pause->SetProperty( GUI::EWidgetProperty_Text, m_access->IsPaused() ? "Resume agent" : "Pause agent" );
        pause->SetEnabled( IsActionEnabled( "Pause" ) );
    }
    GUI::CWidget* drive = GetWidget( "DriveView" );
    if ( GUCEF_NULL != drive )
    {
        m_updatingWidgets = true;
        drive->SetProperty( GUI::EWidgetProperty_Checked, CORE::BoolToString( m_access->IsDrivingView() ) );
        m_updatingWidgets = false;
        drive->SetEnabled( IsActionEnabled( "DriveView" ) );
    }
    const char* const buttons[] = { "ReleaseSeat", "Show", "UndoTo" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            widget->SetEnabled( IsActionEnabled( buttons[ i ] ) );
    }

    const CWorkbenchAgentActivityLog::SEntry* entry = m_access->GetActivity().FindSerial( m_selectedSerial );
    if ( GUCEF_NULL != entry )
    {
        m_details = entry->tool.IsNULLOrEmpty() ? entry->outcome : entry->tool + " by " + entry->clientName;
        if ( !entry->change.IsNULLOrEmpty() )
            m_details += "\n\nChange: " + entry->change;
        if ( !entry->assetPath.IsNULLOrEmpty() )
            m_details += "\nAsset: " + entry->assetPath;
        if ( !entry->tool.IsNULLOrEmpty() )
            m_details += "\nOutcome: " + entry->outcome;
        if ( !entry->arguments.IsNULLOrEmpty() )
            m_details += "\n\nArguments: " + entry->arguments;
    }
    else
    if ( CWorkbenchAgentAccess::STATE_OFF == m_access->GetState() )
        m_details = "Agent access is off. Turn it on in the general settings (Settings..., group Agent access).";
    else
    if ( 0 == m_access->GetActivity().GetCount() )
        m_details = "No agent has called yet. The general settings give the command that connects one (Copy connection command).";
    else
        m_details = "Select a line to see its change.";
    if ( !m_message.IsNULLOrEmpty() )
        m_details = m_message + "\n\n" + m_details;
    GUI::CWidget* details = GetWidget( "Details" );
    if ( GUCEF_NULL != details && details->GetProperty( GUI::EWidgetProperty_Text ) != m_details )
        details->SetProperty( GUI::EWidgetProperty_Text, m_details );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityForm::GetDetailsText( void ) const
{GUCEF_TRACE;

    return m_details;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityForm::GetStatusText( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_access ? CORE::CString::Empty : m_access->DescribeState();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityForm::IsActionEnabled( const CORE::CString& buttonName ) const
{GUCEF_TRACE;

    if ( "Settings" == buttonName )
        return true;
    if ( GUCEF_NULL == m_access )
        return false;
    const bool on = CWorkbenchAgentAccess::STATE_OFF != m_access->GetState() && CWorkbenchAgentAccess::STATE_FAILED != m_access->GetState();
    if ( "Pause" == buttonName || "DriveView" == buttonName )
        return on;
    if ( "ReleaseSeat" == buttonName )
        return on && !m_access->GetSeatHolder().IsNULLOrEmpty();
    const CWorkbenchAgentActivityLog::SEntry* entry = m_access->GetActivity().FindSerial( m_selectedSerial );
    if ( "Show" == buttonName )
        return GUCEF_NULL != entry && entry->CanShow();
    if ( "UndoTo" == buttonName )
        return GUCEF_NULL != entry && m_access->CanUndoToActivityEntry( entry->serial );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityForm::Press( const CORE::CString& buttonName )
{GUCEF_TRACE;

    if ( !IsActionEnabled( buttonName ) )
        return false;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent page: " << buttonName );
    if ( "Settings" == buttonName )
    {
        NotifyObservers( SettingsRequestedEvent );
        return true;
    }
    bool done = true;
    m_message.Clear();
    if ( "Pause" == buttonName )
        m_access->SetPaused( !m_access->IsPaused() );
    else
    if ( "DriveView" == buttonName )
        m_access->SetDriveView( !m_access->IsDrivingView() );
    else
    if ( "ReleaseSeat" == buttonName )
        done = m_access->ReleaseSeat();
    else
    if ( "Show" == buttonName )
        done = m_access->ShowActivityEntry( m_selectedSerial, m_message );
    else
    if ( "UndoTo" == buttonName )
        done = m_access->UndoToActivityEntry( m_selectedSerial, m_message );
    Update( true );
    ShowState();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    const GUI::CWidget* drive = GetWidget( "DriveView" );
    if ( notifier == static_cast< const CORE::CNotifier* >( drive ) )
    {
        if ( GUCEF_NULL != m_access && ( GUI::CCheckbox::BoxCheckedEvent == eventId || GUI::CCheckbox::BoxUncheckedEvent == eventId ) )
        {
            m_access->SetDriveView( GUI::CCheckbox::BoxCheckedEvent == eventId );
            ShowState();
        }
        return;
    }
    const char* const buttons[] = { "Pause", "ReleaseSeat", "Settings", "Show", "UndoTo" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
    {
        if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( buttons[ i ] ) ) )
        {
            Press( buttons[ i ] );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityForm::OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Calls" );
    if ( GUCEF_NULL == grid )
        return;
    const Int32 row = grid->GetSelectedRow();
    m_selectedSerial = row < 0 ? 0 : GetRowSerial( (UInt32) row );
    m_message.Clear();
    ShowState();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAgentActivityForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentActivityForm";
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
