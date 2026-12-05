/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CSTOPWATCH_H
#include "gucefCORE_CStopwatch.h"
#define GUCEF_CORE_CSTOPWATCH_H
#endif /* GUCEF_CORE_CSTOPWATCH_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#include "gucefGUI_CWorkspaceManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkspaceManager::WorkspaceChangingEvent = "GUCEF::GUI::CWorkspaceManager::WorkspaceChangingEvent";
const CORE::CEvent CWorkspaceManager::WorkspaceChangedEvent = "GUCEF::GUI::CWorkspaceManager::WorkspaceChangedEvent";
const CORE::CEvent CWorkspaceManager::SwitchCancelledEvent = "GUCEF::GUI::CWorkspaceManager::SwitchCancelledEvent";
const CORE::CEvent CWorkspaceManager::WorkspacesChangedEvent = "GUCEF::GUI::CWorkspaceManager::WorkspacesChangedEvent";
const CORE::CEvent CWorkspaceManager::LayoutChangedEvent = "GUCEF::GUI::CWorkspaceManager::LayoutChangedEvent";

const CString CWorkspaceManager::BackActionId = "workspace.back";
const CString CWorkspaceManager::ForwardActionId = "workspace.forward";
const CString CWorkspaceManager::SwitchActionPrefix = "workspace.switch.";

namespace {

const char* const ResolutionClassNames[ CWorkspaceManager::RESOLUTIONCLASS_COUNT ] = { "Compact", "Standard", "Wide" };

/** Collects the names of the splitters and foldable panels below a widget, counting each */
void
CollectLayoutNames( const CWidget& widget, GUCEF::map< CString, UInt32 >& names )
{
    if ( widget.IsRegisteredAs( "Splitter" ) || widget.IsRegisteredAs( "FoldablePanel" ) )
        ++names[ widget.GetName() ];
    const CWidget::TWidgetVector& children = widget.GetChildren();
    for ( UInt32 i=0; i<(UInt32) children.size(); ++i )
        CollectLayoutNames( *children[ i ], names );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkspaceManager::SRecord::SRecord( void )
    : presets()
    , state()
    , hasState( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) RESOLUTIONCLASS_COUNT; ++i )
        userLayout[ i ] = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::RegisterEvents( void )
{GUCEF_TRACE;

    WorkspaceChangingEvent.Initialize();
    WorkspaceChangedEvent.Initialize();
    SwitchCancelledEvent.Initialize();
    WorkspacesChangedEvent.Initialize();
    LayoutChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager::EResolutionClass
CWorkspaceManager::GetResolutionClass( UInt32 width )
{GUCEF_TRACE;

    if ( width < (UInt32) CompactBelowWidth )
        return RESOLUTIONCLASS_COMPACT;
    if ( width < (UInt32) WideFromWidth )
        return RESOLUTIONCLASS_STANDARD;
    return RESOLUTIONCLASS_WIDE;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceManager::ResolutionClassToString( EResolutionClass resolutionClass )
{GUCEF_TRACE;

    if ( resolutionClass < 0 || resolutionClass >= RESOLUTIONCLASS_COUNT )
        return CString::Empty;
    return ResolutionClassNames[ resolutionClass ];
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::StringToResolutionClass( const CString& text, EResolutionClass& resolutionClass )
{GUCEF_TRACE;

    const CString lower = text.Lowercase();
    for ( UInt32 i=0; i<(UInt32) RESOLUTIONCLASS_COUNT; ++i )
    {
        if ( lower == CString( ResolutionClassNames[ i ] ).Lowercase() )
        {
            resolutionClass = (EResolutionClass) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceManager::GetSwitchActionId( const CString& workspaceId )
{GUCEF_TRACE;

    return SwitchActionPrefix + workspaceId;
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager::CWorkspaceManager( void )
    : CORE::CObservingNotifier()
    , m_context( GUCEF_NULL )
    , m_deckHost( GUCEF_NULL )
    , m_entries()
    , m_records()
    , m_active( GUCEF_NULL )
    , m_history()
    , m_switchShortcuts()
    , m_switchPending( false )
    , m_pendingId()
    , m_pendingArgument()
    , m_pendingHistoryIndex( -1 )
    , m_pendingLocation()
    , m_askingLeave( false )
    , m_immediateAnswer( -1 )
    , m_navigating( false )
    , m_shownHistoryIndex( -1 )
    , m_ownHistoryMoves( 0 )
    , m_viewWidth( 0 )
    , m_viewHeight( 0 )
    , m_appliedClass( RESOLUTIONCLASS_STANDARD )
    , m_appliedWidth( 0 )
    , m_appliedHeight( 0 )
    , m_applyingLayout( false )
    , m_lastBuildTimeInMs( 0 )
    , m_loadedActiveId()
{GUCEF_TRACE;

    RegisterEvents();
    m_switchShortcuts.Bind( BackActionId, INPUT::KEYCODE_LEFT, INPUT::KEYMOD_ALT );
    m_switchShortcuts.Bind( ForwardActionId, INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_ALT );

    TEventCallback callback( this, &CWorkspaceManager::OnHistoryNavigated );
    SubscribeTo( &m_history, CNavigationHistory::NavigatedEvent, callback );
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager::~CWorkspaceManager()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
    {
        m_entries[ i ].workspace->m_manager = GUCEF_NULL;
        GUCEF_DELETE m_entries[ i ].layoutManager;
    }
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Attach( CGUIContext& context, CWidget& deckHost )
{GUCEF_TRACE;

    Detach();
    m_context = &context;
    m_deckHost = &deckHost;
    TEventCallback callback( this, &CWorkspaceManager::OnFrameRendered );
    SubscribeTo( m_context, CGUIContext::FrameRenderedEvent, callback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_context )
        UnsubscribeFrom( m_context );
    m_context = GUCEF_NULL;
    m_deckHost = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CGUIContext*
CWorkspaceManager::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

CWidget*
CWorkspaceManager::GetDeckHost( void ) const
{GUCEF_TRACE;

    return m_deckHost;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkspaceManager::FindEntry( const CString& id ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
        if ( m_entries[ i ].id == id )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkspaceManager::FindEntry( const CORE::CNotifier* notifier ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
        if ( static_cast< const CORE::CNotifier* >( m_entries[ i ].workspace ) == notifier )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkspaceManager::FindEntryOfLayoutManager( const CORE::CNotifier* notifier ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
        if ( static_cast< const CORE::CNotifier* >( m_entries[ i ].layoutManager ) == notifier )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Add( CWorkspace& workspace )
{GUCEF_TRACE;

    const CString& id = workspace.GetId();
    if ( id.IsNULLOrEmpty() || id.HasChar( ':' ) >= 0 || FindEntry( id ) >= 0 ||
         ( GUCEF_NULL != workspace.m_manager && this != workspace.m_manager ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: cannot add the workspace \"" << id << "\": the id is empty, has a ':', is there already or the workspace has another manager" );
        return false;
    }

    SEntry entry;
    entry.id = id;
    entry.workspace = &workspace;
    entry.layoutManager = GUCEF_NEW CLayoutManager();
    workspace.m_manager = this;

    TEventCallback badgeCallback( this, &CWorkspaceManager::OnWorkspaceBadgeChanged );
    SubscribeTo( &workspace, CWorkspace::BadgeChangedEvent, badgeCallback );
    TEventCallback leaveCallback( this, &CWorkspaceManager::OnWorkspaceLeaveAnswered );
    SubscribeTo( &workspace, CWorkspace::LeaveAnsweredEvent, leaveCallback );
    TEventCallback locationCallback( this, &CWorkspaceManager::OnWorkspaceLocationChanged );
    SubscribeTo( &workspace, CWorkspace::LocationChangedEvent, locationCallback );
    TEventCallback layoutCallback( this, &CWorkspaceManager::OnLayoutChanged );
    SubscribeTo( entry.layoutManager, CLayoutManager::LayoutChangedEvent, layoutCallback );
    SubscribeTo( entry.layoutManager, CLayoutManager::PresetAppliedEvent, layoutCallback );

    // a workspace that was built under another manager before keeps its root
    if ( GUCEF_NULL != workspace.GetRoot() )
    {
        entry.layoutManager->Attach( workspace.GetRoot() );
        entry.layoutManager->CaptureState( entry.baseline );
    }

    m_entries.push_back( entry );
    const UInt32 index = (UInt32) m_entries.size() - 1;

    // Ctrl+1 .. Ctrl+9 in the order of adding, unless the chord or the action has another chord already
    if ( index < (UInt32) SwitchChordCount )
    {
        const CString actionId = GetSwitchActionId( id );
        INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
        UInt32 modifiers = 0;
        const INPUT::KeyCode digit = (INPUT::KeyCode) ( (UInt32) INPUT::KEYCODE_1 + index );
        if ( !m_switchShortcuts.GetChord( actionId, key, modifiers ) && m_switchShortcuts.FindAction( digit, INPUT::KEYMOD_CTRL ).IsNULLOrEmpty() )
            m_switchShortcuts.Bind( actionId, digit, INPUT::KEYMOD_CTRL );
    }

    GiveLoadedRecord( m_entries[ index ] );
    NotifyObservers( WorkspacesChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::GiveLoadedRecord( SEntry& entry )
{GUCEF_TRACE;

    TRecordMap::iterator i = m_records.find( entry.id );
    if ( i == m_records.end() )
        return;
    SRecord& record = i->second;
    for ( UInt32 p=0; p<(UInt32) record.presets.size(); ++p )
        entry.layoutManager->AddPreset( record.presets[ p ].name, record.presets[ p ].state, false );
    record.presets.clear();
    if ( record.hasState )
    {
        entry.workspace->LoadState( record.state );
        // the workspace keeps its state from here on and writes it again on Save()
        record.state.Clear();
        record.hasState = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::ForgetEntry( UInt32 index, bool workspaceAlive )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_entries.size() )
        return;
    SEntry entry = m_entries[ index ];

    // a switch to it, or one that waits for its answer, cannot happen any more
    if ( m_switchPending && ( m_pendingId == entry.id || m_active == entry.workspace ) )
        CancelSwitch();

    if ( workspaceAlive )
    {
        UnsubscribeFrom( entry.workspace );
        if ( m_active == entry.workspace )
            entry.workspace->OnLeave();
        if ( GUCEF_NULL != entry.workspace->GetRoot() )
            entry.workspace->GetRoot()->SetVisibility( false );
        entry.workspace->m_manager = GUCEF_NULL;
    }
    if ( m_active == entry.workspace )
        m_active = GUCEF_NULL;

    // the presets of the user stay with the record, so that they are saved and given back when it is added again
    CLayoutManager::TStringVector names = entry.layoutManager->GetPresetNames();
    SRecord& record = m_records[ entry.id ];
    for ( UInt32 p=0; p<(UInt32) names.size(); ++p )
    {
        if ( entry.layoutManager->IsPresetBuiltIn( names[ p ] ) )
            continue;
        SPreset preset;
        preset.name = names[ p ];
        entry.layoutManager->GetPreset( names[ p ], preset.state );
        record.presets.push_back( preset );
    }

    UnsubscribeFrom( entry.layoutManager );
    entry.layoutManager->Detach();
    GUCEF_DELETE entry.layoutManager;
    m_switchShortcuts.Unbind( GetSwitchActionId( entry.id ) );
    m_entries.erase( m_entries.begin() + index );
    NotifyObservers( WorkspacesChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Remove( const CString& id )
{GUCEF_TRACE;

    const Int32 index = FindEntry( id );
    if ( index < 0 )
        return false;
    ForgetEntry( (UInt32) index, true );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkspaceManager::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

CWorkspace*
CWorkspaceManager::GetAt( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_entries.size() ? m_entries[ index ].workspace : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWorkspace*
CWorkspaceManager::Find( const CString& id ) const
{GUCEF_TRACE;

    const Int32 index = FindEntry( id );
    return index >= 0 ? m_entries[ (UInt32) index ].workspace : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkspaceManager::GetIndexOf( const CString& id ) const
{GUCEF_TRACE;

    return FindEntry( id );
}

/*-------------------------------------------------------------------------*/

CWorkspace*
CWorkspaceManager::GetActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceManager::GetActiveId( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_active ? m_active->GetId() : CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceManager::MakeLocation( const CString& id, const CString& location )
{GUCEF_TRACE;

    return id + ":" + location;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::SplitLocation( const CString& historyLocation, CString& id, CString& location )
{GUCEF_TRACE;

    const Int32 colon = historyLocation.HasChar( ':' );
    if ( colon < 0 )
    {
        id = historyLocation;
        location.Clear();
        return;
    }
    id = historyLocation.SubstrToIndex( (UInt32) colon, true );
    location = historyLocation.CutChars( (UInt32) colon + 1, true );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::SwitchTo( const CString& id, const CString& argument )
{GUCEF_TRACE;

    return BeginSwitch( id, argument, -1, CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::BeginSwitch( const CString& id, const CString& argument, Int32 historyIndex, const CString& location )
{GUCEF_TRACE;

    if ( m_switchPending )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: no switch to \"" << id << "\" while the switch to \"" << m_pendingId << "\" waits for an answer" );
        return false;
    }
    CWorkspace* target = Find( id );
    if ( GUCEF_NULL == target )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: there is no workspace \"" << id << "\"" );
        return false;
    }
    if ( GUCEF_NULL == m_context || GUCEF_NULL == m_deckHost )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: no switch to \"" << id << "\" before Attach()" );
        return false;
    }

    if ( target == m_active )
    {
        if ( historyIndex >= 0 )
        {
            // a place within the workspace shown
            m_navigating = true;
            MoveHistory( historyIndex );
            target->RestoreLocation( location );
            m_navigating = false;
            m_shownHistoryIndex = m_history.GetCurrentIndex();
            return true;
        }
        if ( !argument.IsNULLOrEmpty() )
        {
            target->OnEnter( id, argument );
            VisitHistory( *target );
        }
        return true;
    }

    m_switchPending = true;
    m_pendingId = id;
    m_pendingArgument = argument;
    m_pendingHistoryIndex = historyIndex;
    m_pendingLocation = location;

    if ( GUCEF_NULL != m_active )
    {
        m_askingLeave = true;
        m_immediateAnswer = -1;
        CWorkspace::ELeaveAnswer answer = m_active->OnLeaveRequested( id );
        m_askingLeave = false;
        if ( m_immediateAnswer >= 0 )
            answer = 1 == m_immediateAnswer ? CWorkspace::LEAVE_NOW : CWorkspace::LEAVE_REFUSED;
        m_immediateAnswer = -1;
        if ( CWorkspace::LEAVE_REFUSED == answer )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: \"" << m_active->GetId() << "\" refused to be left for \"" << id << "\"" );
            CancelSwitch();
            return false;
        }
        if ( CWorkspace::LEAVE_ASKING == answer )
            return true;
    }
    return CompleteSwitch();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::ClearPending( void )
{GUCEF_TRACE;

    m_switchPending = false;
    m_pendingId.Clear();
    m_pendingArgument.Clear();
    m_pendingHistoryIndex = -1;
    m_pendingLocation.Clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::CancelSwitch( void )
{GUCEF_TRACE;

    const CString id = m_pendingId;
    ClearPending();
    CORE::TCloneableString eventData( id );
    NotifyObservers( SwitchCancelledEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::CancelPendingSwitch( void )
{GUCEF_TRACE;

    if ( !m_switchPending )
        return false;
    CancelSwitch();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::IsSwitchPending( void ) const
{GUCEF_TRACE;

    return m_switchPending;
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspaceManager::GetPendingId( void ) const
{GUCEF_TRACE;

    return m_pendingId;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::BuildWorkspace( SEntry& entry )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context || GUCEF_NULL == m_deckHost )
        return false;
    CWidget* root = m_context->CreateWidget( "Panel", entry.id + ".Root", m_deckHost );
    if ( GUCEF_NULL == root )
        return false;
    root->SetProperty( EWidgetProperty_Position, "0,0 0,0" );
    root->SetProperty( EWidgetProperty_Size, "1,0 1,0" );
    root->SetVisibility( false );

    CORE::CStopwatch stopwatch( true );
    entry.workspace->m_root = root;
    const bool built = entry.workspace->Build( *m_context, *root );
    m_lastBuildTimeInMs = (UInt32) stopwatch.GetElapsedMilliseconds();
    if ( !built )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: the workspace \"" << entry.id << "\" could not be built" );
        entry.workspace->m_root = GUCEF_NULL;
        m_context->DestroyWidget( root );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CWorkspaceManager: built the workspace \"" << entry.id << "\" in " << m_lastBuildTimeInMs << " ms" );

    entry.layoutManager->Attach( root );
    entry.layoutManager->CaptureState( entry.baseline );

    CString duplicates;
    if ( !CheckUniqueLayoutNames( duplicates ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkspaceManager: the layout names are not unique in the window (name them \"<id>.<panel>\"):\n" << duplicates );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::CompleteSwitch( void )
{GUCEF_TRACE;

    const Int32 index = FindEntry( m_pendingId );
    if ( index < 0 )
    {
        CancelSwitch();
        return false;
    }
    SEntry& entry = m_entries[ (UInt32) index ];
    CWorkspace* target = entry.workspace;
    if ( !target->IsBuilt() && !BuildWorkspace( entry ) )
    {
        CancelSwitch();
        return false;
    }

    const CString id = m_pendingId;
    const CString argument = m_pendingArgument;
    const Int32 historyIndex = m_pendingHistoryIndex;
    const CString location = m_pendingLocation;
    ClearPending();

    CORE::TCloneableString changingData( id );
    NotifyObservers( WorkspaceChangingEvent, &changingData );

    // the history steps once, after the workspaces had their say: what they do on the way is no step of its own
    m_navigating = true;
    CWorkspace* previous = m_active;
    const CString previousId = GUCEF_NULL != previous ? previous->GetId() : CString::Empty;
    if ( GUCEF_NULL != previous )
    {
        previous->OnLeave();
        if ( GUCEF_NULL != previous->GetRoot() )
            previous->GetRoot()->SetVisibility( false );
    }
    m_active = target;
    target->GetRoot()->SetVisibility( true );
    ApplyLayout( entry );
    target->OnEnter( previousId, argument );
    if ( historyIndex >= 0 )
    {
        MoveHistory( historyIndex );
        target->RestoreLocation( location );
    }
    m_navigating = false;
    if ( historyIndex < 0 )
        VisitHistory( *target );
    m_shownHistoryIndex = m_history.GetCurrentIndex();

    CORE::TCloneableString changedData( id );
    NotifyObservers( WorkspaceChangedEvent, &changedData );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::VisitHistory( CWorkspace& workspace )
{GUCEF_TRACE;

    m_navigating = true;
    m_history.Visit( MakeLocation( workspace.GetId(), workspace.GetLocation() ), workspace.GetTitle() );
    m_navigating = false;
    m_shownHistoryIndex = m_history.GetCurrentIndex();
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::NavigateToIndex( Int32 index )
{GUCEF_TRACE;

    if ( index < 0 || index >= (Int32) m_history.GetCount() || index == m_history.GetCurrentIndex() )
        return false;
    CString id, location;
    SplitLocation( m_history.GetEntry( (UInt32) index ).location, id, location );
    if ( GUCEF_NULL == Find( id ) )
        return false;
    return BeginSwitch( id, CString::Empty, index, location );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Back( void )
{GUCEF_TRACE;

    return m_history.CanGoBack() && NavigateToIndex( m_history.GetCurrentIndex() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Forward( void )
{GUCEF_TRACE;

    return m_history.CanGoForward() && NavigateToIndex( m_history.GetCurrentIndex() + 1 );
}

/*-------------------------------------------------------------------------*/

CNavigationHistory&
CWorkspaceManager::GetHistory( void )
{GUCEF_TRACE;

    return m_history;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkspaceManager::GetLastBuildTimeInMs( void ) const
{GUCEF_TRACE;

    return m_lastBuildTimeInMs;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::SetViewSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_viewWidth = width;
    m_viewHeight = height;
    CheckViewSize();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::ResolveViewSize( UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    if ( m_viewWidth > 0 && m_viewHeight > 0 )
    {
        width = m_viewWidth;
        height = m_viewHeight;
        return;
    }
    if ( GUCEF_NULL != m_deckHost && m_deckHost->GetRect().width > 0 && m_deckHost->GetRect().height > 0 )
    {
        width = (UInt32) m_deckHost->GetRect().width;
        height = (UInt32) m_deckHost->GetRect().height;
        return;
    }
    width = GUCEF_NULL != m_context ? m_context->GetLogicalWidth() : 0;
    height = GUCEF_NULL != m_context ? m_context->GetLogicalHeight() : 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::GetViewSize( UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    ResolveViewSize( width, height );
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager::EResolutionClass
CWorkspaceManager::GetCurrentResolutionClass( void ) const
{GUCEF_TRACE;

    UInt32 width = 0, height = 0;
    ResolveViewSize( width, height );
    return GetResolutionClass( width );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::CheckViewSize( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_active )
        return;
    UInt32 width = 0, height = 0;
    ResolveViewSize( width, height );
    const EResolutionClass resolutionClass = GetResolutionClass( width );
    if ( resolutionClass == m_appliedClass && width == m_appliedWidth && height == m_appliedHeight )
        return;
    const Int32 index = FindEntry( m_active->GetId() );
    if ( index < 0 )
        return;
    SEntry& entry = m_entries[ (UInt32) index ];
    if ( resolutionClass == m_appliedClass )
    {
        // the same class at another size: only the default follows the size, a layout the user shaped stays as it is
        m_appliedWidth = width;
        m_appliedHeight = height;
        TRecordMap::const_iterator record = m_records.find( entry.id );
        const bool shaped = record != m_records.end() && (*record).second.userLayout[ resolutionClass ];
        if ( shaped || !entry.workspace->HasLayoutPerResolutionClass() )
            return;
    }
    ApplyLayout( entry );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::ApplyLayout( SEntry& entry, bool reset )
{GUCEF_TRACE;

    if ( !entry.workspace->IsBuilt() )
        return;
    UInt32 width = 0, height = 0;
    ResolveViewSize( width, height );
    const EResolutionClass resolutionClass = GetResolutionClass( width );

    if ( !entry.workspace->HasLayoutPerResolutionClass() )
    {
        // one layout for every size: what the user shaped stays; a reset puts the layout as built back
        if ( reset )
        {
            m_applyingLayout = true;
            entry.layoutManager->ApplyState( entry.baseline );
            m_applyingLayout = false;
        }
        if ( entry.workspace == m_active )
        {
            m_appliedClass = resolutionClass;
            m_appliedWidth = width;
            m_appliedHeight = height;
        }
        return;
    }
    SRecord& record = m_records[ entry.id ];

    // the layout as built first, so that what another class or the user changed does not stay behind
    m_applyingLayout = true;
    entry.layoutManager->ApplyState( entry.baseline );
    if ( record.userLayout[ resolutionClass ] )
        entry.layoutManager->ApplyState( record.layouts[ resolutionClass ] );
    else
    {
        CLayoutState defaults;
        entry.workspace->GetDefaultLayout( width, height, defaults );
        if ( !defaults.IsEmpty() )
            entry.layoutManager->ApplyState( defaults );
    }
    m_applyingLayout = false;
    if ( entry.workspace == m_active )
    {
        m_appliedClass = resolutionClass;
        m_appliedWidth = width;
        m_appliedHeight = height;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::CaptureUserLayout( SEntry& entry )
{GUCEF_TRACE;

    if ( !entry.workspace->IsBuilt() )
        return;
    const EResolutionClass resolutionClass = GetCurrentResolutionClass();
    SRecord& record = m_records[ entry.id ];
    entry.layoutManager->CaptureState( record.layouts[ resolutionClass ] );
    record.userLayout[ resolutionClass ] = true;
}

/*-------------------------------------------------------------------------*/

CLayoutManager*
CWorkspaceManager::GetLayoutManager( const CString& id )
{GUCEF_TRACE;

    const Int32 index = FindEntry( id );
    return index >= 0 ? m_entries[ (UInt32) index ].layoutManager : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::ResetLayout( const CString& id )
{GUCEF_TRACE;

    const Int32 index = FindEntry( id );
    if ( index < 0 )
        return false;
    const EResolutionClass resolutionClass = GetCurrentResolutionClass();
    SRecord& record = m_records[ id ];
    record.userLayout[ resolutionClass ] = false;
    record.layouts[ resolutionClass ].Clear();
    ApplyLayout( m_entries[ (UInt32) index ], true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::HasUserLayout( const CString& id, EResolutionClass resolutionClass ) const
{GUCEF_TRACE;

    if ( resolutionClass < 0 || resolutionClass >= RESOLUTIONCLASS_COUNT )
        return false;
    TRecordMap::const_iterator i = m_records.find( id );
    return i != m_records.end() && i->second.userLayout[ resolutionClass ];
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::GetUserLayout( const CString& id, EResolutionClass resolutionClass, CLayoutState& layout ) const
{GUCEF_TRACE;

    if ( !HasUserLayout( id, resolutionClass ) )
        return false;
    layout = m_records.find( id )->second.layouts[ resolutionClass ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::CheckUniqueLayoutNames( CString& duplicates ) const
{GUCEF_TRACE;

    GUCEF::map< CString, UInt32 > names;
    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
        if ( GUCEF_NULL != m_entries[ i ].workspace->GetRoot() )
            CollectLayoutNames( *m_entries[ i ].workspace->GetRoot(), names );
    duplicates.Clear();
    for ( GUCEF::map< CString, UInt32 >::const_iterator n=names.begin(); n!=names.end(); ++n )
        if ( n->second > 1 )
            duplicates += n->first + "\n";
    return duplicates.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap&
CWorkspaceManager::GetSwitchShortcuts( void )
{GUCEF_TRACE;

    return m_switchShortcuts;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    const UInt32 normalized = CKeyboardShortcutMap::NormalizeModifiers( modifiers );
    const CString own = m_switchShortcuts.FindAction( keyCode, normalized );
    if ( !own.IsNULLOrEmpty() )
    {
        HandleAction( own );
        return true;
    }
    if ( GUCEF_NULL == m_active )
        return false;
    // a key that types (no Ctrl or Alt, no function key) belongs to the text field that has the focus, not to the workspace
    if ( IsTypingKey( keyCode, normalized ) && IsTextEntryFocused() )
        return false;
    CKeyboardShortcutMap& shortcuts = m_active->GetShortcuts();
    const CString actionId = shortcuts.FindAction( keyCode, normalized );
    if ( actionId.IsNULLOrEmpty() )
        return false;
    // the workspace does it, else whoever observes its map
    if ( !m_active->HandleAction( actionId ) )
        shortcuts.HandleKey( keyCode, normalized );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::IsTypingKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    if ( 0 != ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT ) ) )
        return false;
    const bool functionKey = ( keyCode >= INPUT::KEYCODE_F1 && keyCode <= INPUT::KEYCODE_F10 ) || INPUT::KEYCODE_F11 == keyCode || INPUT::KEYCODE_F12 == keyCode ||
                             INPUT::KEYCODE_F13 == keyCode || INPUT::KEYCODE_F14 == keyCode || INPUT::KEYCODE_F15 == keyCode;
    return !functionKey && INPUT::KEYCODE_ESCAPE != keyCode;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::IsTextEntryFocused( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return false;
    const CEditbox* editbox = CWidget::As< CEditbox >( m_context->GetFocus() );
    return GUCEF_NULL != editbox && editbox->IsEffectivelyVisible() && !editbox->GetBoolProperty( EWidgetProperty_ReadOnly );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::HandleAction( const CString& actionId )
{GUCEF_TRACE;

    if ( actionId == BackActionId )
        return Back();
    if ( actionId == ForwardActionId )
        return Forward();
    if ( 0 == actionId.HasSubstr( SwitchActionPrefix, true ) )
        return SwitchTo( actionId.CutChars( SwitchActionPrefix.Length(), true ) );
    return GUCEF_NULL != m_active && m_active->HandleAction( actionId );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Save( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    const CString active = GUCEF_NULL != m_active ? m_active->GetId() : m_loadedActiveId;
    section.SetAttribute( "Active", active );

    // the records of every workspace: those that are added and those that were only loaded
    GUCEF::set< CString > ids;
    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
        ids.insert( m_entries[ i ].id );
    for ( TRecordMap::const_iterator r=m_records.begin(); r!=m_records.end(); ++r )
        ids.insert( r->first );

    for ( GUCEF::set< CString >::const_iterator i=ids.begin(); i!=ids.end(); ++i )
    {
        const CString& id = (*i);
        section.DelChild( id );
        CORE::CDataNode* node = section.AddChild( id );
        if ( GUCEF_NULL == node )
            return false;
        TRecordMap::const_iterator r = m_records.find( id );
        const Int32 index = FindEntry( id );

        CORE::CDataNode* layoutNode = node->AddChild( "Layout" );
        if ( GUCEF_NULL == layoutNode )
            return false;
        if ( r != m_records.end() )
        {
            for ( UInt32 c=0; c<(UInt32) RESOLUTIONCLASS_COUNT; ++c )
            {
                if ( !r->second.userLayout[ c ] )
                    continue;
                CORE::CDataNode* classNode = layoutNode->AddChild( ResolutionClassNames[ c ] );
                if ( GUCEF_NULL == classNode || !r->second.layouts[ c ].Save( *classNode ) )
                    return false;
            }
        }

        CORE::CDataNode* presetsNode = node->AddChild( "Presets" );
        if ( GUCEF_NULL == presetsNode )
            return false;
        TPresetVector presets;
        if ( index >= 0 )
        {
            const CLayoutManager& layoutManager = *m_entries[ (UInt32) index ].layoutManager;
            const CLayoutManager::TStringVector names = layoutManager.GetPresetNames();
            for ( UInt32 p=0; p<(UInt32) names.size(); ++p )
            {
                if ( layoutManager.IsPresetBuiltIn( names[ p ] ) )
                    continue;
                SPreset preset;
                preset.name = names[ p ];
                layoutManager.GetPreset( names[ p ], preset.state );
                presets.push_back( preset );
            }
        }
        else
        if ( r != m_records.end() )
            presets = r->second.presets;
        for ( UInt32 p=0; p<(UInt32) presets.size(); ++p )
        {
            CORE::CDataNode* presetNode = presetsNode->AddChild( "Preset" );
            if ( GUCEF_NULL == presetNode )
                return false;
            presetNode->SetAttribute( "name", presets[ p ].name );
            if ( !presets[ p ].state.Save( *presetNode ) )
                return false;
        }

        if ( index >= 0 )
        {
            CORE::CDataNode* stateNode = node->AddChild( "State" );
            if ( GUCEF_NULL != stateNode && !m_entries[ (UInt32) index ].workspace->SaveState( *stateNode ) )
                node->DelChild( "State" );
        }
        else
        if ( r != m_records.end() && r->second.hasState )
        {
            CORE::CDataNode* stateNode = node->AddChild( r->second.state );
            if ( GUCEF_NULL != stateNode )
                stateNode->SetName( "State" );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceManager::Load( const CORE::CDataNode& section )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* activeAttribute = section.GetAttribute( "Active" );
    m_loadedActiveId = GUCEF_NULL != activeAttribute ? activeAttribute->second.AsString( CString::Empty, true ) : CString::Empty;

    bool readAny = GUCEF_NULL != activeAttribute;
    CORE::CDataNode::const_iterator i = section.ConstBegin();
    while ( i != section.ConstEnd() )
    {
        const CORE::CDataNode* node = (*i);
        ++i;
        const CString id = node->GetName();
        if ( id.IsNULLOrEmpty() )
            continue;
        readAny = true;

        SRecord record;
        const CORE::CDataNode* layoutNode = node->FindChild( "Layout" );
        if ( GUCEF_NULL != layoutNode )
        {
            for ( UInt32 c=0; c<(UInt32) RESOLUTIONCLASS_COUNT; ++c )
            {
                const CORE::CDataNode* classNode = layoutNode->FindChild( ResolutionClassNames[ c ] );
                if ( GUCEF_NULL != classNode && record.layouts[ c ].Load( *classNode ) )
                    record.userLayout[ c ] = true;
            }
        }
        const CORE::CDataNode* presetsNode = node->FindChild( "Presets" );
        if ( GUCEF_NULL != presetsNode )
        {
            CORE::CDataNode::const_iterator p = presetsNode->ConstBegin();
            while ( p != presetsNode->ConstEnd() )
            {
                const CORE::CDataNode* presetNode = (*p);
                ++p;
                const CORE::CDataNode::TKeyValuePair* nameAttribute = presetNode->GetAttribute( "name" );
                if ( presetNode->GetName() != "Preset" || GUCEF_NULL == nameAttribute )
                    continue;
                SPreset preset;
                preset.name = nameAttribute->second.AsString( CString::Empty, true );
                if ( !preset.name.IsNULLOrEmpty() && preset.state.Load( *presetNode ) )
                    record.presets.push_back( preset );
            }
        }
        const CORE::CDataNode* stateNode = node->FindChild( "State" );
        if ( GUCEF_NULL != stateNode )
        {
            record.state = *stateNode;
            record.hasState = true;
        }
        m_records[ id ] = record;

        // a workspace that is there gets it at once
        const Int32 index = FindEntry( id );
        if ( index >= 0 )
        {
            GiveLoadedRecord( m_entries[ (UInt32) index ] );
            if ( m_entries[ (UInt32) index ].workspace == m_active )
                ApplyLayout( m_entries[ (UInt32) index ] );
        }
    }
    return readAny;
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspaceManager::GetLoadedActiveId( void ) const
{GUCEF_TRACE;

    return m_loadedActiveId;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnNotify( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier )
    {
        const Int32 index = FindEntry( notifier );
        if ( index >= 0 )
        {
            // the workspace is going: nothing of it may be asked any more
            ForgetEntry( (UInt32) index, false );
            return;
        }
        if ( notifier == m_context )
        {
            m_context = GUCEF_NULL;
            m_deckHost = GUCEF_NULL;
            return;
        }
    }
    CORE::CObservingNotifier::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnWorkspaceBadgeChanged( CORE::CNotifier* notifier    ,
                                            const CORE::CEvent& eventId  ,
                                            CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( WorkspacesChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnWorkspaceLeaveAnswered( CORE::CNotifier* notifier    ,
                                             const CORE::CEvent& eventId  ,
                                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // only the answer of the workspace that was asked counts, and only while the switch waits for it
    if ( !m_switchPending || GUCEF_NULL == m_active || notifier != static_cast< CORE::CNotifier* >( m_active ) || GUCEF_NULL == eventData )
        return;
    const bool leave = static_cast< CORE::TCloneableBool* >( eventData )->GetData();
    if ( m_askingLeave )
    {
        m_immediateAnswer = leave ? 1 : 0;
        return;
    }
    if ( leave )
        CompleteSwitch();
    else
        CancelSwitch();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnWorkspaceLocationChanged( CORE::CNotifier* notifier    ,
                                               const CORE::CEvent& eventId  ,
                                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_navigating || GUCEF_NULL == m_active || notifier != static_cast< CORE::CNotifier* >( m_active ) )
        return;
    VisitHistory( *m_active );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnLayoutChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_applyingLayout )
        return;
    const Int32 index = FindEntryOfLayoutManager( notifier );
    if ( index < 0 )
        return;
    CaptureUserLayout( m_entries[ (UInt32) index ] );
    CORE::TCloneableString changed( m_entries[ (UInt32) index ].id );
    NotifyObservers( LayoutChangedEvent, &changed );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnHistoryNavigated( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a move of the manager itself, told now or late (a notification within a notification is queued)
    if ( m_ownHistoryMoves > 0 )
    {
        --m_ownHistoryMoves;
        return;
    }
    if ( GUCEF_NULL == eventData )
        return;
    // someone else moved the history (a menu of it): it goes back until the switch to that place happens
    const Int32 wanted = static_cast< CNavigationHistory::TNavigatedEventData* >( eventData )->GetData().index;
    MoveHistory( m_shownHistoryIndex );
    NavigateToIndex( wanted );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::MoveHistory( Int32 index )
{GUCEF_TRACE;

    if ( index < 0 || index >= (Int32) m_history.GetCount() || index == m_history.GetCurrentIndex() )
        return;
    // counted first: the event may come at once
    ++m_ownHistoryMoves;
    if ( !m_history.GoToIndex( (UInt32) index ) )
        --m_ownHistoryMoves;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceManager::OnFrameRendered( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CheckViewSize();
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspaceManager::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CWorkspaceManager";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
