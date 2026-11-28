/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#define GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#endif /* GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#include "gucefPRODMANGUI_CProductStatusBarForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H ? */

#include "gucefPRODMANGUI_CUpdateQueueModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef PRODMAN::CProductStatus TStatus;

/*-------------------------------------------------------------------------*/

CUpdateQueueModel::SRow::SRow( void )
    : status()
    , state( TRANSFERSTATE_QUEUED )
    , stateText()
    , message()
    , kind()
    , folder()
    , ended( false )
    , cancelled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateQueueModel::CUpdateQueueModel( void )
    : GUI::CITransferQueueModel()
    , m_manager( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_managerSink()
    , m_rows()
    , m_dismissed()
    , m_folders()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateQueueModel::~CUpdateQueueModel()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
    m_sink = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    m_managerSink.SetManager( manager );
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback statusCallback( this, &CUpdateQueueModel::OnProductStatusChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, statusCallback );
        TEventCallback listCallback( this, &CUpdateQueueModel::OnProductListChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, listCallback );

        TStatus::TVector statuses;
        m_manager->GetAllStatus( statuses );
        SetStatuses( statuses );
    }
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CUpdateQueueModel::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::SetActionSink( CIProductActionSink* sink )
{GUCEF_TRACE;

    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

CIProductActionSink*
CUpdateQueueModel::GetActionSink( void ) const
{GUCEF_TRACE;

    return m_sink;
}

/*-------------------------------------------------------------------------*/

CIProductActionSink*
CUpdateQueueModel::GetEffectiveSink( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sink )
        return m_sink;
    if ( GUCEF_NULL != m_manager )
        return &m_managerSink;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::NotifyChanged( void )
{GUCEF_TRACE;

    NotifyObservers( EntriesChangedEvent );
}

/*-------------------------------------------------------------------------*/

Int32
CUpdateQueueModel::FindRow( const CORE::CString& productId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_rows.size(); ++i )
        if ( m_rows[ i ].status.GetProductId() == productId )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::RefreshFolder( SRow& row ) const
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator known = m_folders.find( row.status.GetProductId() );
    if ( known != m_folders.end() )
    {
        row.folder = (*known).second;
        return;
    }
    if ( GUCEF_NULL == m_manager )
        return;
    PRODMAN::CInstalledProduct record;
    if ( m_manager->GetInstalledProduct( row.status.GetProductId(), record ) )
        row.folder = record.GetNativePath();
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::SetProductFolder( const CORE::CString& productId, const CORE::CString& folder )
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
        m_folders.erase( productId );
    else
        m_folders[ productId ] = folder;
    const Int32 index = FindRow( productId );
    if ( index >= 0 )
    {
        m_rows[ index ].folder.Clear();
        RefreshFolder( m_rows[ index ] );
        NotifyChanged();
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::Classify( SRow& row, bool active ) const
{GUCEF_TRACE;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    const TStatus& status = row.status;
    row.stateText.Clear();
    row.message.Clear();

    if ( row.cancelled )
    {
        row.state = TRANSFERSTATE_CANCELLED;
        row.message = texts.Get( CProductTexts::TEXT_QUEUE_CANCELLED );
        row.ended = true;
        return;
    }
    if ( !active )
    {
        row.ended = true;
        if ( TStatus::PRODUCTSTATE_FAILED == status.GetState() )
        {
            row.state = TRANSFERSTATE_FAILED;
            row.message = status.GetLastError().IsNULLOrEmpty() ? texts.Get( CProductTexts::TEXT_MSG_FAILED_PLAIN ) : status.GetLastError();
        }
        else
        if ( TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() && !status.IsPaused() )
        {
            row.state = TRANSFERSTATE_CANCELLED;
            row.message = texts.Get( CProductTexts::TEXT_QUEUE_CANCELLED );
        }
        else
        {
            row.state = TRANSFERSTATE_DONE;
            row.message = texts.Get( CProductTexts::TEXT_QUEUE_FINISHED );
        }
        return;
    }

    row.ended = false;
    switch ( status.GetState() )
    {
        case TStatus::PRODUCTSTATE_QUEUED:
        {
            row.state = TRANSFERSTATE_QUEUED;
            break;
        }
        case TStatus::PRODUCTSTATE_DOWNLOADING:
        {
            row.state = TRANSFERSTATE_RUNNING;
            break;
        }
        case TStatus::PRODUCTSTATE_VERIFYING:
        {
            row.state = TRANSFERSTATE_FINISHING;
            row.stateText = texts.Get( CProductTexts::TEXT_VERIFYING );
            break;
        }
        case TStatus::PRODUCTSTATE_APPLYING:
        {
            row.state = TRANSFERSTATE_FINISHING;
            row.stateText = texts.Get( CProductTexts::TEXT_APPLYING );
            break;
        }
        case TStatus::PRODUCTSTATE_REPAIRING:
        {
            row.state = TRANSFERSTATE_RUNNING;
            row.stateText = texts.Get( CProductTexts::TEXT_REPAIRING );
            break;
        }
        case TStatus::PRODUCTSTATE_UNAVAILABLE:
        {
            row.state = TRANSFERSTATE_QUEUED;
            row.stateText = texts.Get( CProductTexts::TEXT_MSG_WAITING_SOURCE );
            row.message = CProductStatusBarForm::ComposeMessage( status, texts );
            break;
        }
        default:
        {
            row.state = TRANSFERSTATE_PAUSED;
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::ApplyStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    const CORE::CString& id = status.GetProductId();
    if ( id.IsNULLOrEmpty() )
        return false;

    const TStatus::TProductState state = status.GetState();
    const bool failed = TStatus::PRODUCTSTATE_FAILED == state;

    // a failure the player removed stays away until the product has been something else
    if ( m_dismissed.find( id ) != m_dismissed.end() )
    {
        if ( failed )
            return false;
        m_dismissed.erase( id );
    }

    Int32 index = FindRow( id );
    const bool hasRow = index >= 0;
    const bool busy = TStatus::IsBusyState( state );
    const bool pausedWork = status.IsPaused() && ( TStatus::PRODUCTSTATE_NOT_INSTALLED == state || TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == state ) &&
                            ( hasRow || status.GetBytesTotal() > 0 );
    const bool waiting = TStatus::PRODUCTSTATE_UNAVAILABLE == state && hasRow && !m_rows[ index ].ended;
    const bool active = busy || pausedWork || waiting;
    if ( !hasRow && !active && !failed )
        return false;

    bool created = false;
    if ( !hasRow )
    {
        m_rows.push_back( SRow() );
        index = (Int32) m_rows.size() - 1;
        created = true;
    }
    SRow& row = m_rows[ index ];
    const TStatus before = row.status;
    const ETransferState stateBefore = row.state;
    const bool endedBefore = row.ended;

    // what the player cancelled stays cancelled for as long as the product stays paused
    if ( row.cancelled && ( !status.IsPaused() || busy ) )
        row.cancelled = false;

    row.status = status;
    Classify( row, active );
    if ( created || ( endedBefore && !row.ended ) || TStatus::PRODUCTSTATE_REPAIRING == state )
    {
        // what the work is stays what it was started as: an install that is done is not an update
        const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
        if ( TStatus::PRODUCTSTATE_REPAIRING == state )
            row.kind = texts.Get( CProductTexts::TEXT_QUEUE_REPAIRING );
        else
            row.kind = texts.Get( 0 == status.GetInstalledSequence() && status.GetInstalledVersion().IsNULLOrEmpty() ? CProductTexts::TEXT_QUEUE_INSTALLING : CProductTexts::TEXT_QUEUE_UPDATING );
    }
    if ( created || ( row.ended && !endedBefore ) )
        RefreshFolder( row );

    return created || row.state != stateBefore || row.ended != endedBefore || !( before == status );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::UpdateStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    if ( !ApplyStatus( status ) )
        return false;
    NotifyChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::SetStatuses( const PRODMAN::CProductStatus::TVector& statuses )
{GUCEF_TRACE;

    bool changed = false;

    // the entries of products that are no longer there go
    for ( Int32 i = (Int32) m_rows.size() - 1; i >= 0; --i )
    {
        bool found = false;
        for ( UInt32 s=0; s<(UInt32) statuses.size() && !found; ++s )
            found = statuses[ s ].GetProductId() == m_rows[ i ].status.GetProductId();
        if ( !found )
        {
            m_rows.erase( m_rows.begin() + i );
            changed = true;
        }
    }
    m_dismissed.clear();
    for ( UInt32 s=0; s<(UInt32) statuses.size(); ++s )
        changed = ApplyStatus( statuses[ s ] ) || changed;
    if ( changed )
        NotifyChanged();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::RemoveProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindRow( productId );
    if ( index < 0 )
        return false;
    m_rows.erase( m_rows.begin() + index );
    NotifyChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateQueueModel::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::HasEntry( const CORE::CString& productId ) const
{GUCEF_TRACE;

    return FindRow( productId ) >= 0;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::BuildEntry( const SRow& row, TEntry& entry ) const
{GUCEF_TRACE;

    const TStatus& status = row.status;

    entry = TEntry();
    entry.id = status.GetProductId();
    entry.name = status.GetName().IsNULLOrEmpty() ? status.GetProductId() : status.GetName();
    entry.kind = row.kind;

    entry.detail = status.GetAvailableVersion().IsNULLOrEmpty() ? status.GetInstalledVersion() : status.GetAvailableVersion();
    if ( !status.GetChannel().IsNULLOrEmpty() )
    {
        if ( !entry.detail.IsNULLOrEmpty() )
            entry.detail += " ";
        entry.detail += "(" + status.GetChannel() + ")";
    }

    entry.totalBytes = status.GetBytesTotal();
    entry.doneBytes = status.GetBytesDone();
    entry.fraction = -1.0f;
    entry.bytesPerSecond = status.GetBytesPerSecond() >= 1.0 ? (UInt64) status.GetBytesPerSecond() : 0;
    entry.secondsLeft = status.GetEtaMs() > 0 ? (UInt64) ( ( status.GetEtaMs() + 999 ) / 1000 ) : 0;
    entry.state = row.state;
    entry.stateText = row.stateText;
    entry.message = row.message;
    entry.folder = row.folder;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::GetEntries( TEntryVector& entries ) const
{GUCEF_TRACE;

    entries.clear();
    entries.reserve( m_rows.size() );
    for ( UInt32 i=0; i<(UInt32) m_rows.size(); ++i )
    {
        TEntry entry;
        BuildEntry( m_rows[ i ], entry );
        entries.push_back( entry );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::IsActionAvailable( const TEntry& entry, ETransferAction action ) const
{GUCEF_TRACE;

    const Int32 index = FindRow( entry.id );
    if ( index < 0 )
        return false;
    const SRow& row = m_rows[ index ];
    const TStatus& status = row.status;
    switch ( action )
    {
        case TRANSFERACTION_PAUSE:
            return !row.cancelled && ( TRANSFERSTATE_RUNNING == row.state || TRANSFERSTATE_QUEUED == row.state || TRANSFERSTATE_FINISHING == row.state ) && status.HasAction( TStatus::PRODUCTACTION_PAUSE );
        case TRANSFERACTION_RESUME:
            return TRANSFERSTATE_PAUSED == row.state && status.HasAction( TStatus::PRODUCTACTION_RESUME );
        case TRANSFERACTION_CANCEL:
            return !row.ended && ( TRANSFERSTATE_PAUSED == row.state || status.HasAction( TStatus::PRODUCTACTION_PAUSE ) );
        case TRANSFERACTION_RETRY:
            return ( TRANSFERSTATE_FAILED == row.state && status.HasAction( TStatus::PRODUCTACTION_RETRY ) ) ||
                   ( TRANSFERSTATE_CANCELLED == row.state && status.HasAction( TStatus::PRODUCTACTION_RESUME ) ) ||
                   ( TRANSFERSTATE_QUEUED == row.state && TStatus::PRODUCTSTATE_UNAVAILABLE == status.GetState() && status.HasAction( TStatus::PRODUCTACTION_RETRY ) );
        case TRANSFERACTION_REMOVE:
            return row.ended;
        case TRANSFERACTION_OPEN_FOLDER:
            return !row.folder.IsNULLOrEmpty();
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateQueueModel::PerformAction( const CORE::CString& entryId, ETransferAction action )
{GUCEF_TRACE;

    Int32 index = FindRow( entryId );
    if ( index < 0 )
        return false;
    TEntry entry;
    BuildEntry( m_rows[ index ], entry );
    if ( !IsActionAvailable( entry, action ) )
        return false;

    // copies: the sink may make the manager raise events that change the entries
    const CORE::CString productId = entry.id;
    const bool wasCancelled = m_rows[ index ].cancelled;
    const ETransferState state = m_rows[ index ].state;
    const CORE::CString folder = m_rows[ index ].folder;
    const TStatus status = m_rows[ index ].status;

    if ( TRANSFERACTION_REMOVE == action )
    {
        if ( TStatus::PRODUCTSTATE_FAILED == status.GetState() )
            m_dismissed.insert( productId );
        m_rows.erase( m_rows.begin() + index );
        NotifyChanged();
        return true;
    }

    CIProductActionSink* sink = GetEffectiveSink();
    CORE::CString reason;
    bool done = false;
    switch ( action )
    {
        case TRANSFERACTION_PAUSE:
        {
            done = GUCEF_NULL != sink && sink->Invoke( productId, TStatus::PRODUCTACTION_PAUSE, reason );
            break;
        }
        case TRANSFERACTION_RESUME:
        {
            done = GUCEF_NULL != sink && sink->Invoke( productId, TStatus::PRODUCTACTION_RESUME, reason );
            break;
        }
        case TRANSFERACTION_CANCEL:
        {
            // the manager stops work with a pause; a transfer that is paused already needs no call
            done = TRANSFERSTATE_PAUSED == state || ( GUCEF_NULL != sink && sink->Invoke( productId, TStatus::PRODUCTACTION_PAUSE, reason ) );
            if ( done )
            {
                index = FindRow( productId );
                if ( index >= 0 )
                {
                    m_rows[ index ].cancelled = true;
                    Classify( m_rows[ index ], false );
                    RefreshFolder( m_rows[ index ] );
                    NotifyChanged();
                }
            }
            break;
        }
        case TRANSFERACTION_RETRY:
        {
            done = GUCEF_NULL != sink && sink->Invoke( productId, wasCancelled ? TStatus::PRODUCTACTION_RESUME : TStatus::PRODUCTACTION_RETRY, reason );
            break;
        }
        case TRANSFERACTION_OPEN_FOLDER:
        {
            // showing a folder needs no manager: without a sink of the application the sink of the manager shows it
            done = ( GUCEF_NULL != sink ? sink : &m_managerSink )->OpenFolder( productId, folder, reason );
            break;
        }
        default:
            break;
    }
    if ( !done )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CUpdateQueueModel: The action " << (UInt32) action << " on product \"" << productId << "\" was not carried out: " << reason );
    return done;
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::OnProductStatusChanged( CORE::CNotifier* notifier    ,
                                           const CORE::CEvent& eventId  ,
                                           CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager || GUCEF_NULL == eventData )
        return;
    const CORE::CString id = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    if ( id.IsNULLOrEmpty() )
        return;
    TStatus status;
    if ( m_manager->GetStatus( id, status ) )
        UpdateStatus( status );
    else
        RemoveProduct( id );
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::OnProductListChanged( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
        return;
    TStatus::TVector statuses;
    m_manager->GetAllStatus( statuses );
    SetStatuses( statuses );
}

/*-------------------------------------------------------------------------*/

void
CUpdateQueueModel::OnNotify( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_manager )
    {
        m_manager = GUCEF_NULL;
        m_managerSink.SetManager( GUCEF_NULL );
        return;
    }
    GUI::CITransferQueueModel::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateQueueModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMANGUI::CUpdateQueueModel";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
