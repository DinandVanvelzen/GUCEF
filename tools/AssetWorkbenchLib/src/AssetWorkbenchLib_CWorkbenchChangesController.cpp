/*
 *  AssetWorkbenchLib: the asynchronous work on the working copies and the revisions of store assets for the interface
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskData.h"
#include "AssetWorkbenchLib_CWorkbenchChangesController.h"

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

const CORE::CEvent CWorkbenchChangesController::ChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::ChangedEvent";
const CORE::CEvent CWorkbenchChangesController::PublishEndedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::PublishEndedEvent";
const CORE::CEvent CWorkbenchChangesController::RebaseEndedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::RebaseEndedEvent";
const CORE::CEvent CWorkbenchChangesController::HistoryEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::HistoryEvent";
const CORE::CEvent CWorkbenchChangesController::MakeCurrentEndedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::MakeCurrentEndedEvent";
const CORE::CEvent CWorkbenchChangesController::RevisionFetchedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::RevisionFetchedEvent";
const CORE::CEvent CWorkbenchChangesController::ComparedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::ComparedEvent";
const CORE::CEvent CWorkbenchChangesController::EditStartedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController::EditStartedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
    PublishEndedEvent.Initialize();
    RebaseEndedEvent.Initialize();
    HistoryEvent.Initialize();
    MakeCurrentEndedEvent.Initialize();
    RevisionFetchedEvent.Initialize();
    ComparedEvent.Initialize();
    EditStartedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangesController::CWorkbenchChangesController( void )
    : CORE::CObservingNotifier()
    , m_changes()
    , m_service()
    , m_copies()
    , m_changeCount( 0 )
    , m_unresolvedCount( 0 )
    , m_copiesDirty( true )
    , m_infoFuture()
    , m_serviceChecked( false )
    , m_serviceCode( CWorkbenchChangeSet::ResultUnavailable )
    , m_serviceMessage( "No asset store service is connected" )
    , m_serviceWaitMs( 0 )
    , m_publishFuture()
    , m_publishApply( false )
    , m_hasPublication( false )
    , m_lastApply( false )
    , m_lastPublication()
    , m_rebaseFuture()
    , m_rebasePath()
    , m_rebaseProblem()
    , m_resolveFuture()
    , m_resolveWaitMs( 0 )
    , m_resolveFailed( false )
    , m_refreshFuture()
    , m_refreshWaitMs( 0 )
    , m_historyFuture()
    , m_historyAssetId()
    , m_histories()
    , m_historyProblems()
    , m_makeCurrentFuture()
    , m_makeCurrentAssetId()
    , m_makeCurrentOutcome()
    , m_fetchFuture()
    , m_fetchAssetId()
    , m_fetched()
    , m_fetchProblem()
    , m_compareFuture()
    , m_comparison()
    , m_editFuture()
    , m_editOutcome()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangesController::~CWorkbenchChangesController()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangesController::SSlot::SSlot( void )
    : future( CORE::TASKSTATUS_UNDEFINED )
    , armed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::SSlot::Arm( const CORE::CFutureResult& started )
{GUCEF_TRACE;

    future = started;
    armed = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::SSlot::Clear( void )
{GUCEF_TRACE;

    future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    armed = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::SSlot::IsRunning( void ) const
{GUCEF_TRACE;

    return armed && !future.IsReady();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::SSlot::IsDone( void ) const
{GUCEF_TRACE;

    return armed && future.IsReady();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    // the tasks keep the change set and the service while they run: they end before both are let go here
    SSlot* futures[] = { &m_infoFuture, &m_publishFuture, &m_rebaseFuture, &m_resolveFuture, &m_refreshFuture,
                                       &m_historyFuture, &m_makeCurrentFuture, &m_fetchFuture, &m_compareFuture, &m_editFuture };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( futures ) / sizeof( futures[ 0 ] ) ); ++i )
    {
        if ( futures[ i ]->IsRunning() )
        {
            try
            {
                futures[ i ]->future.Await( (Int32) ShutdownWaitInMs );
            }
            catch ( ... )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchChangesController: A task on the working copies did not end within " << (UInt32) ShutdownWaitInMs << " ms" );
            }
        }
        futures[ i ]->Clear();
    }
    m_changes.Unlink();
    m_service.Unlink();
    m_copies.clear();
    m_changeCount = 0;
    m_unresolvedCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::SetChangeSet( const TWorkbenchChangeSetPtr& changes )
{GUCEF_TRACE;

    if ( !m_changes.IsNULL() )
        UnsubscribeFrom( m_changes.GetPointerAlways() );
    m_changes = changes;
    if ( !m_changes.IsNULL() )
    {
        TEventCallback callback( this, &CWorkbenchChangesController::OnChangeSetEvent );
        SubscribeTo( m_changes.GetPointerAlways(), CWorkbenchChangeSet::ChangedEvent, callback );
        SubscribeTo( m_changes.GetPointerAlways(), CWorkbenchChangeSet::PublishProgressEvent, callback );
    }
    m_copiesDirty = true;
}

/*-------------------------------------------------------------------------*/

TWorkbenchChangeSetPtr
CWorkbenchChangesController::GetChangeSet( void ) const
{GUCEF_TRACE;

    return m_changes;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::SetService( const ASSETSTORE::TAssetStoreServicePtr& service )
{GUCEF_TRACE;

    if ( service.GetPointerAlways() == m_service.GetPointerAlways() )
        return;
    m_service = service;
    m_serviceChecked = false;
    m_serviceWaitMs = 0;
    m_infoFuture.Clear();
    m_serviceCode = CWorkbenchChangeSet::ResultUnavailable;
    m_serviceMessage = m_service.IsNULL() ? CORE::CString( "No asset store service is connected" ) : CORE::CString( "Asking the service what it offers" );
    m_resolveFailed = false;
    m_resolveWaitMs = 0;
    m_histories.clear();
    m_historyProblems.clear();
    if ( !m_service.IsNULL() )
        m_infoFuture.Arm( m_service->GetServiceInfoAsync() );
    m_copiesDirty = true;
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

const ASSETSTORE::TAssetStoreServicePtr&
CWorkbenchChangesController::GetService( void ) const
{GUCEF_TRACE;

    return m_service;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::OnChangeSetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CWorkbenchChangeSet::ChangedEvent == eventId )
    {
        m_copiesDirty = true;
        return;
    }
    // the progress of the publication
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::ReadCopies( void )
{GUCEF_TRACE;

    m_copiesDirty = false;
    m_copies.clear();
    m_changeCount = 0;
    m_unresolvedCount = 0;
    if ( m_changes.IsNULL() || !m_changes->IsOpen() )
        return;
    m_changes->List( m_copies, true );
    for ( size_t i=0; i<m_copies.size(); ++i )
    {
        CAssetWorkingCopy::TChangeVector changes;
        m_copies[ i ].GetChanges( changes );
        m_changeCount += (UInt32) changes.size();
        if ( m_copies[ i ].baseRevision < 0 || m_copies[ i ].assetId.IsNULLOrEmpty() )
            ++m_unresolvedCount;
    }
}

/*-------------------------------------------------------------------------*/

const TAssetWorkingCopyVector& CWorkbenchChangesController::GetCopies( void ) const { return m_copies; }
UInt32 CWorkbenchChangesController::GetChangeCount( void ) const { return m_changeCount; }
UInt32 CWorkbenchChangesController::GetUnresolvedCount( void ) const { return m_unresolvedCount; }
bool CWorkbenchChangesController::IsResolving( void ) const { return m_resolveFuture.IsRunning(); }
bool CWorkbenchChangesController::IsRefreshing( void ) const { return m_refreshFuture.IsRunning(); }
bool CWorkbenchChangesController::IsServiceChecked( void ) const { return m_serviceChecked; }
bool CWorkbenchChangesController::CanPublish( void ) const { return m_serviceChecked && CWorkbenchChangeSet::ResultOk == m_serviceCode; }
const CORE::CString& CWorkbenchChangesController::GetServiceCode( void ) const { return m_serviceCode; }
const CORE::CString& CWorkbenchChangesController::GetServiceMessage( void ) const { return m_serviceMessage; }
bool CWorkbenchChangesController::IsPublishing( void ) const { return m_publishFuture.IsRunning(); }
bool CWorkbenchChangesController::HasPublication( void ) const { return m_hasPublication; }
const CWorkbenchChangeSet::SPublishResult& CWorkbenchChangesController::GetLastPublication( void ) const { return m_lastPublication; }
bool CWorkbenchChangesController::WasLastApply( void ) const { return m_lastApply; }
bool CWorkbenchChangesController::IsRebasing( void ) const { return m_rebaseFuture.IsRunning(); }
const CORE::CString& CWorkbenchChangesController::GetRebaseProblem( void ) const { return m_rebaseProblem; }
bool CWorkbenchChangesController::IsHistoryPending( void ) const { return m_historyFuture.IsRunning(); }
bool CWorkbenchChangesController::IsMakingCurrent( void ) const { return m_makeCurrentFuture.IsRunning(); }
const CWorkbenchChangeSet::SPackPublication& CWorkbenchChangesController::GetMakeCurrentOutcome( void ) const { return m_makeCurrentOutcome; }
bool CWorkbenchChangesController::IsFetching( void ) const { return m_fetchFuture.IsRunning(); }
const CORE::CString::StringVector& CWorkbenchChangesController::GetFetchedFiles( void ) const { return m_fetched; }
const CORE::CString& CWorkbenchChangesController::GetFetchProblem( void ) const { return m_fetchProblem; }

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangesController::GetProgress( void ) const
{GUCEF_TRACE;

    return IsPublishing() && !m_changes.IsNULL() ? m_changes->GetPublishProgress() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::CheckServiceAgain( void )
{GUCEF_TRACE;

    if ( m_service.IsNULL() || m_infoFuture.IsRunning() )
        return;
    m_infoFuture.Arm( m_service->GetServiceInfoAsync() );
    m_serviceWaitMs = 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::SetOwnerAuthor( CWorkbenchChangeSet::SPublishRequest& request )
{GUCEF_TRACE;

    request.caller = "workbench";
    request.machine = false;
    request.authorClient = "AssetWorkbench";
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::Publish( const CWorkbenchChangeSet::SPublishRequest& request, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_changes.IsNULL() || !m_changes->IsOpen() )
    {
        problem = "This workbench keeps no working copies";
        return false;
    }
    if ( m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsPublishing() )
    {
        problem = "A publication is under way already";
        return false;
    }
    m_publishFuture.Arm( CWorkbenchChangeSet::PublishAsync( m_changes, m_service, request ) );
    if ( m_publishFuture.future.HasNoFuture() )
    {
        m_publishFuture.Clear();
        problem = "The publication cannot be started";
        return false;
    }
    m_publishApply = request.apply;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangesController: " << ( request.apply ? "Publication" : "Preview" ) << " of " <<
               ( request.servicePaths.empty() ? CORE::CString( "every working copy with changes" ) : CORE::UInt32ToString( (UInt32) request.servicePaths.size() ) + " working copies" ) << " started" );
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::Rebase( const CORE::CString& servicePath, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_changes.IsNULL() || m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsRebasing() )
    {
        problem = "A rebase is under way already";
        return false;
    }
    m_rebasePath = servicePath;
    m_rebaseProblem.Clear();
    m_rebaseFuture.Arm( CWorkbenchChangeSet::RebaseAsync( m_changes, m_service, m_changes->GetServiceKey(), servicePath ) );
    if ( m_rebaseFuture.future.HasNoFuture() )
    {
        m_rebaseFuture.Clear();
        problem = "The rebase cannot be started";
        return false;
    }
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::Discard( const CORE::CString& servicePath, const CORE::CString::StringVector& entryKeys, CORE::CString::StringVector& discarded, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_changes.IsNULL() )
    {
        problem = "This workbench keeps no working copies";
        return false;
    }
    const bool done = m_changes->Discard( m_changes->GetServiceKey(), servicePath, entryKeys, discarded, problem );
    ReadCopies();
    NotifyObservers( ChangedEvent );
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::RequestHistory( const CORE::CString& assetId )
{GUCEF_TRACE;

    if ( m_service.IsNULL() || assetId.IsNULLOrEmpty() )
        return false;
    if ( IsHistoryPending() )
    {
        if ( m_historyAssetId == assetId )
            return true;
        // the answer of another asset is not waited for: the newest request wins
        m_historyFuture.Clear();
    }
    m_historyAssetId = assetId;
    m_historyFuture.Arm( m_service->GetAssetRevisionsAsync( assetId, 0, MaxHistoryEntries ) );
    return m_historyFuture.armed;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CWorkbenchChangesController::GetHistory( const CORE::CString& assetId ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, CORE::CDataNode >::const_iterator i = m_histories.find( assetId );
    return i == m_histories.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangesController::GetHistoryProblem( const CORE::CString& assetId ) const
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = m_historyProblems.find( assetId );
    return i == m_historyProblems.end() ? CORE::CString::Empty : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::MakeCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& notes, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsMakingCurrent() )
    {
        problem = "A revision is being made current already";
        return false;
    }
    CWorkbenchChangeSet::SPublishRequest request;
    SetOwnerAuthor( request );
    request.notes = notes;
    m_makeCurrentAssetId = assetId;
    m_makeCurrentOutcome = CWorkbenchChangeSet::SPackPublication();
    m_makeCurrentFuture.Arm( CWorkbenchChangeSet::MakeCurrentAsync( m_service, assetId, revision, request ) );
    if ( m_makeCurrentFuture.future.HasNoFuture() )
    {
        m_makeCurrentFuture.Clear();
        problem = "The request cannot be started";
        return false;
    }
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::FetchRevision( const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsFetching() )
    {
        problem = "A revision is being fetched already";
        return false;
    }
    m_fetchAssetId = assetId;
    m_fetched.clear();
    m_fetchProblem.Clear();
    m_fetchFuture.Arm( CWorkbenchChangeSet::FetchRevisionAsync( m_service, assetId, revision, vfsFolder ) );
    if ( m_fetchFuture.future.HasNoFuture() )
    {
        m_fetchFuture.Clear();
        problem = "The revision cannot be fetched";
        return false;
    }
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangesController::SRevisionComparison::SRevisionComparison( void )
    : assetId()
    , revision( -1 )
    , currentRevision( -1 )
    , vfsFolder()
    , revisionFiles()
    , currentFiles()
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangesController::SEditOutcome::SEditOutcome( void )
    : assetId()
    , servicePath()
    , assetPath()
    , revision( -1 )
    , baseRevision( -1 )
    , pendingChanges( 0 )
    , succeeded( false )
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::CompareWithCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsComparing() )
    {
        problem = "A comparison is being made already";
        return false;
    }
    if ( assetId.IsNULLOrEmpty() || revision < 0 || vfsFolder.IsNULLOrEmpty() )
    {
        problem = "An asset, a revision of 0 or more and a folder are needed";
        return false;
    }
    m_comparison = SRevisionComparison();
    m_comparison.assetId = assetId;
    m_comparison.revision = revision;
    m_comparison.vfsFolder = vfsFolder;
    m_compareFuture.Arm( CWorkbenchChangeSet::FetchComparisonAsync( m_service, assetId, revision, vfsFolder ) );
    if ( m_compareFuture.future.HasNoFuture() )
    {
        m_compareFuture.Clear();
        problem = "The comparison cannot be started";
        return false;
    }
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool CWorkbenchChangesController::IsComparing( void ) const { return m_compareFuture.IsRunning(); }
const CWorkbenchChangesController::SRevisionComparison& CWorkbenchChangesController::GetComparison( void ) const { return m_comparison; }
bool CWorkbenchChangesController::IsStartingEdit( void ) const { return m_editFuture.IsRunning(); }
const CWorkbenchChangesController::SEditOutcome& CWorkbenchChangesController::GetEditOutcome( void ) const { return m_editOutcome; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangesController::EditFromRevision( const CORE::CString& servicePath, const CORE::CString& assetPath, const CORE::CString& assetId, Int64 revision, CORE::CString& problem,
                                               bool replacePending )
{GUCEF_TRACE;

    if ( m_changes.IsNULL() || !m_changes->IsOpen() )
    {
        problem = "This workbench keeps no working copies";
        return false;
    }
    if ( m_service.IsNULL() )
    {
        problem = "No asset store service is connected";
        return false;
    }
    if ( IsStartingEdit() )
    {
        problem = "An edit from a revision is being started already";
        return false;
    }
    if ( assetId.IsNULLOrEmpty() || revision < 0 || servicePath.IsNULLOrEmpty() != assetPath.IsNULLOrEmpty() )
    {
        problem = "Name a store asset and a revision of 0 or more";
        return false;
    }
    m_editOutcome = SEditOutcome();
    m_editOutcome.assetId = assetId;
    m_editOutcome.servicePath = servicePath;
    m_editOutcome.revision = revision;
    m_editOutcome.assetPath = assetPath;
    m_editFuture.Arm( CWorkbenchChangeSet::StartFromRevisionAsync( m_changes, m_service, m_changes->GetServiceKey(), servicePath, assetPath, assetId, revision, replacePending ) );
    if ( m_editFuture.future.HasNoFuture() )
    {
        m_editFuture.Clear();
        problem = "The edit from the revision cannot be started";
        return false;
    }
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeCompare( void )
{GUCEF_TRACE;

    if ( !m_compareFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_compareFuture.future );
    if ( GUCEF_NULL != data && data->done && data->succeeded )
    {
        m_comparison.revisionFiles = data->written;
        m_comparison.currentFiles = data->currentWritten;
        m_comparison.currentRevision = data->currentRevision;
        m_comparison.problem.Clear();
    }
    else
    {
        m_comparison.problem = GUCEF_NULL != data && !data->problem.IsNULLOrEmpty() ? data->problem : CORE::CString( "The revisions could not be fetched" );
    }
    m_compareFuture.Clear();
    CORE::TCloneableString assetId( m_comparison.assetId );
    NotifyObservers( ComparedEvent, &assetId );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeEdit( void )
{GUCEF_TRACE;

    if ( !m_editFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_editFuture.future );
    m_editOutcome.succeeded = GUCEF_NULL != data && data->done && data->succeeded;
    if ( GUCEF_NULL != data )
    {
        m_editOutcome.servicePath = data->servicePath;
        m_editOutcome.assetPath = data->assetPath;
        m_editOutcome.pendingChanges = data->pendingChanges;
    }
    m_editOutcome.baseRevision = m_editOutcome.succeeded ? data->currentRevision : -1;
    m_editOutcome.problem = m_editOutcome.succeeded ? CORE::CString::Empty :
                            ( GUCEF_NULL != data && !data->problem.IsNULLOrEmpty() ? data->problem : CORE::CString( "The edit from the revision did not run to its end" ) );
    m_editFuture.Clear();
    m_copiesDirty = true;
    if ( m_editOutcome.succeeded )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangesController: The edit of " << m_editOutcome.assetId << " from revision " << m_editOutcome.revision <<
                   " started, based on revision " << m_editOutcome.baseRevision );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangesController: The edit of " << m_editOutcome.assetId << " from revision " << m_editOutcome.revision <<
                           " failed: " << m_editOutcome.problem );
    }
    CORE::TCloneableString assetId( m_editOutcome.assetId );
    NotifyObservers( EditStartedEvent, &assetId );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeServiceInfo( void )
{GUCEF_TRACE;

    if ( !m_infoFuture.IsDone() )
        return;
    const CORE::CFutureResult answered = m_infoFuture.future;
    m_infoFuture.Clear();
    ASSETSTORE::CAssetServiceInfo info;
    const ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::CIAssetStoreService::TryGetFutureResult( answered, info ) ?
                                                 ASSETSTORE::ASSETSTORE_STATUS_OK : ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( answered );
    const CORE::CString before = m_serviceCode;
    CWorkbenchChangeSet::CheckServiceInfo( status, info, m_serviceCode, m_serviceMessage );
    m_serviceChecked = true;
    m_serviceWaitMs = 0;
    if ( before != m_serviceCode )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangesController: The service " << ( CanPublish() ? CORE::CString( "publishes revisions" ) : "does not publish revisions: " + m_serviceMessage ) );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakePublication( void )
{GUCEF_TRACE;

    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_publishFuture.future );
    if ( !m_publishFuture.IsDone() )
        return;
    m_lastPublication = CWorkbenchChangeSet::SPublishResult();
    if ( GUCEF_NULL != data && data->done )
    {
        m_lastPublication = data->result;
    }
    else
    {
        m_lastPublication.code = CWorkbenchChangeSet::ResultFailed;
        m_lastPublication.message = "The publication task did not run to its end";
    }
    m_publishFuture.Clear();
    m_hasPublication = true;
    m_lastApply = m_publishApply;
    m_copiesDirty = true;
    // a refusal for the service as a whole changes what the interface offers
    if ( CWorkbenchChangeSet::ResultTooOld == m_lastPublication.code || CWorkbenchChangeSet::ResultUnsupported == m_lastPublication.code ||
         CWorkbenchChangeSet::ResultUnavailable == m_lastPublication.code || CWorkbenchChangeSet::ResultNotSignedIn == m_lastPublication.code )
    {
        m_serviceCode = m_lastPublication.code;
        m_serviceMessage = m_lastPublication.message;
        m_serviceChecked = true;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangesController: The " << ( m_lastApply ? "publication" : "preview" ) << " ended: " << m_lastPublication.code <<
               ( m_lastPublication.message.IsNULLOrEmpty() ? CORE::CString::Empty : ", " + m_lastPublication.message ) );
    NotifyObservers( PublishEndedEvent );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeRebase( void )
{GUCEF_TRACE;

    if ( !m_rebaseFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_rebaseFuture.future );
    m_rebaseProblem = GUCEF_NULL == data || !data->done ? CORE::CString( "The rebase task did not run to its end" ) : ( data->succeeded ? CORE::CString::Empty : data->problem );
    m_rebaseFuture.Clear();
    m_copiesDirty = true;
    CORE::TCloneableString path( m_rebasePath );
    NotifyObservers( RebaseEndedEvent, &path );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeResolve( void )
{GUCEF_TRACE;

    if ( !m_resolveFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_resolveFuture.future );
    m_resolveFailed = GUCEF_NULL == data || !data->succeeded;
    m_resolveWaitMs = 0;
    m_resolveFuture.Clear();
    m_copiesDirty = true;
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeRefresh( void )
{GUCEF_TRACE;

    if ( !m_refreshFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_refreshFuture.future );
    const bool ended = GUCEF_NULL != data && data->ended;
    m_refreshFuture.Clear();
    m_refreshWaitMs = 0;
    if ( ended )
    {
        m_copiesDirty = true;
        NotifyObservers( ChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeHistory( void )
{GUCEF_TRACE;

    if ( !m_historyFuture.IsDone() )
        return;
    const CORE::CFutureResult answered = m_historyFuture.future;
    m_historyFuture.Clear();
    ASSETSTORE::CAssetServiceDocument answer;
    if ( ASSETSTORE::CIAssetStoreService::TryGetFutureResult( answered, answer ) && ASSETSTORE::ASSETSTORE_STATUS_OK == answer.status )
    {
        m_histories[ m_historyAssetId ] = answer.document;
        m_historyProblems.erase( m_historyAssetId );
    }
    else
    {
        const ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( answered );
        CORE::CString message = answer.message.IsNULLOrEmpty() ? ASSETSTORE::CIAssetStoreService::GetMessageOfFuture( answered ) : answer.message;
        if ( ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED == status && m_serviceChecked && CWorkbenchChangeSet::ResultTooOld == m_serviceCode )
            message = m_serviceMessage;
        m_histories.erase( m_historyAssetId );
        m_historyProblems[ m_historyAssetId ] = message.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : message;
    }
    CORE::TCloneableString assetId( m_historyAssetId );
    NotifyObservers( HistoryEvent, &assetId );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeMakeCurrent( void )
{GUCEF_TRACE;

    if ( !m_makeCurrentFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_makeCurrentFuture.future );
    m_makeCurrentOutcome = CWorkbenchChangeSet::SPackPublication();
    if ( GUCEF_NULL != data && data->done && !data->result.packs.empty() )
    {
        m_makeCurrentOutcome = data->result.packs[ 0 ];
    }
    else
    {
        m_makeCurrentOutcome.code = CWorkbenchChangeSet::ResultFailed;
        m_makeCurrentOutcome.message = GUCEF_NULL != data && !data->problem.IsNULLOrEmpty() ? data->problem : CORE::CString( "The request did not run to its end" );
    }
    m_makeCurrentFuture.Clear();
    CORE::TCloneableString assetId( m_makeCurrentAssetId );
    NotifyObservers( MakeCurrentEndedEvent, &assetId );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::TakeFetch( void )
{GUCEF_TRACE;

    if ( !m_fetchFuture.IsDone() )
        return;
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( m_fetchFuture.future );
    if ( GUCEF_NULL != data && data->done && data->succeeded )
    {
        m_fetched = data->written;
        m_fetchProblem.Clear();
    }
    else
    {
        m_fetched.clear();
        m_fetchProblem = GUCEF_NULL != data && !data->problem.IsNULLOrEmpty() ? data->problem : CORE::CString( "The revision could not be fetched" );
    }
    m_fetchFuture.Clear();
    CORE::TCloneableString assetId( m_fetchAssetId );
    NotifyObservers( RevisionFetchedEvent, &assetId );
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::StartDueWork( void )
{GUCEF_TRACE;

    if ( m_changes.IsNULL() || m_service.IsNULL() || !m_changes->IsOpen() )
        return;
    // the base of copies recorded without one: one task at a time, again after a pause when it failed
    if ( m_changes->HasUnresolved() && !m_resolveFuture.IsRunning() && ( !m_resolveFailed || m_resolveWaitMs >= (UInt32) ResolveRetryInMs ) )
    {
        m_resolveFuture.Arm( CWorkbenchChangeSet::ResolveAsync( m_changes, m_service ) );
        m_resolveWaitMs = 0;
        NotifyObservers( ChangedEvent );
    }
    // the publications under way: asked about every RefreshIntervalInMs, one task at a time
    bool publishing = false;
    for ( size_t i=0; i<m_copies.size() && !publishing; ++i )
        publishing = CAssetWorkingCopy::StatePublishing == m_copies[ i ].state;
    if ( publishing && !m_refreshFuture.IsRunning() && m_refreshWaitMs >= (UInt32) RefreshIntervalInMs )
    {
        m_refreshFuture.Arm( CWorkbenchChangeSet::RefreshAsync( m_changes, m_service ) );
        m_refreshWaitMs = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangesController::Update( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( !m_changes.IsNULL() )
        m_changes->Update();
    m_resolveWaitMs += deltaInMs;
    m_refreshWaitMs += deltaInMs;
    m_serviceWaitMs += deltaInMs;
    TakeServiceInfo();
    TakePublication();
    TakeRebase();
    TakeResolve();
    TakeRefresh();
    TakeHistory();
    TakeMakeCurrent();
    TakeFetch();
    TakeCompare();
    TakeEdit();
    // a service that could not be asked is asked again after a pause
    if ( m_serviceChecked && CWorkbenchChangeSet::ResultUnavailable == m_serviceCode && !m_service.IsNULL() && m_serviceWaitMs >= (UInt32) ServiceRetryInMs )
        CheckServiceAgain();
    if ( m_copiesDirty )
    {
        ReadCopies();
        NotifyObservers( ChangedEvent );
    }
    StartDueWork();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchChangesController::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchChangesController";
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
