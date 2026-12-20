/*
 *  AssetWorkbenchLib: converting one model of a pack for Ogre as a job of the asset store service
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#include "AssetWorkbenchLib_CWorkbenchModelConversion.h"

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

const CORE::CEvent CWorkbenchModelConversion::ConversionEndedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchModelConversion::ConversionEndedEvent";

/** How many jobs that ended before the client knew their id are kept */
static const size_t MaxEndedJobs = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::RegisterEvents( void )
{GUCEF_TRACE;

    ConversionEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion::SOutcome::SOutcome( void )
    : phase( PHASE_NONE )
    , jobId()
    , message()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion::SConversion::SConversion( void )
    : outcome()
    , servicePath()
    , startFuture( CORE::TASKSTATUS_UNDEFINED )
    , waitingForStart( false )
    , activityId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion::CWorkbenchModelConversion( GUI::CActivityService* activity )
    : CORE::CObservingNotifier()
    , m_activity( activity )
    , m_service( GUCEF_NULL )
    , m_conversions()
    , m_endedJobs()
    , m_commandCounter( 0 )
    , m_startCount( 0 )
    , m_cookTarget( ASSETSTORE::CAssetTargetTable::DefaultTargetId )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion::~CWorkbenchModelConversion()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_activity )
        for ( TConversionMap::iterator i = m_conversions.begin(); i != m_conversions.end(); ++i )
            if ( 0 != (*i).second.activityId )
                m_activity->End( (*i).second.activityId );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::SetCookTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( !cookTarget.IsNULLOrEmpty() )
        m_cookTarget = cookTarget;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier )
    {
        if ( notifier == m_service )
            m_service = GUCEF_NULL;
        if ( notifier == m_activity )
        {
            m_activity = GUCEF_NULL;
            for ( TConversionMap::iterator i = m_conversions.begin(); i != m_conversions.end(); ++i )
                (*i).second.activityId = 0;
        }
    }
    CORE::CObservingNotifier::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchModelConversion::Begin( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& clientPath, const CORE::CString& servicePath )
{GUCEF_TRACE;

    if ( clientPath.IsNULLOrEmpty() || servicePath.IsNULLOrEmpty() || IsBusy( clientPath ) )
        return false;
    if ( &service != m_service )
    {
        if ( GUCEF_NULL != m_service )
            UnsubscribeFrom( m_service );
        m_service = &service;
        TEventCallback changed( this, &CWorkbenchModelConversion::OnJobChanged );
        SubscribeTo( m_service, ASSETSTORE::CIAssetStoreService::JobChangedEvent, changed );
    }

    SConversion& conversion = m_conversions[ clientPath ];
    conversion = SConversion();
    conversion.servicePath = servicePath;
    conversion.outcome.phase = PHASE_STARTING;
    ++m_startCount;
    if ( GUCEF_NULL != m_activity )
    {
        const Int32 slash = clientPath.HasChar( '/', false );
        const CORE::CString name = slash < 0 ? clientPath : clientPath.SubstrFromRange( (UInt32) slash + 1, clientPath.Length() );
        conversion.activityId = m_activity->Begin( "Converting " + name + " for " + CCookedOutputResolver::GetCookTargetEngineName( m_cookTarget ) + ( service.IsInProcess() ? "" : " on the server" ) );
    }
    StartNow( clientPath );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::StartNow( const CORE::CString& clientPath )
{GUCEF_TRACE;

    TConversionMap::iterator found = m_conversions.find( clientPath );
    if ( found == m_conversions.end() || GUCEF_NULL == m_service )
        return;
    SConversion& conversion = (*found).second;
    ASSETSTORE::CIAssetStoreService& service = *m_service;
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::ConvertFile;
    request.sourcePath = conversion.servicePath;
    const CORE::CString commandId = "model-" + CORE::UInt64ToString( MT::PrecisionTickCount() ) + "-" + CORE::UInt32ToString( ++m_commandCounter );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchModelConversion: Converting " << conversion.servicePath << " for " << CCookedOutputResolver::GetCookTargetEngineName( m_cookTarget ) );

    if ( !service.IsInProcess() )
    {
        conversion.startFuture = service.StartPipelineJobAsync( commandId, request );
        if ( conversion.startFuture.HasNoFuture() )
        {
            Finish( clientPath, conversion, PHASE_FAILED, "the request to convert it could not be sent to the service" );
            return;
        }
        conversion.waitingForStart = true;
        return;
    }
    ASSETSTORE::CAssetServiceResult result;
    const ASSETSTORE::TAssetStoreStatus status = service.StartPipelineJob( commandId, request, result );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        Finish( clientPath, conversion, PHASE_FAILED, result.message.IsNULLOrEmpty() ? CORE::CString( "the service refused the conversion: " ) + ASSETSTORE::AssetStoreStatusToString( status ) : result.message );
        return;
    }
    TakeJobId( clientPath, result.id );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::TakeJobId( const CORE::CString& clientPath, const CORE::CString& jobId )
{GUCEF_TRACE;

    TConversionMap::iterator found = m_conversions.find( clientPath );
    if ( found == m_conversions.end() )
        return;
    SConversion& conversion = (*found).second;
    conversion.outcome.jobId = jobId;
    conversion.outcome.phase = PHASE_RUNNING;
    // a job that was over before its id was known
    GUCEF::map< CORE::CString, ASSETSTORE::CAssetJobEntry >::iterator ended = m_endedJobs.find( jobId );
    if ( ended != m_endedJobs.end() )
    {
        const ASSETSTORE::CAssetJobEntry job = (*ended).second;
        m_endedJobs.erase( ended );
        TakeJobState( clientPath, job );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::TakeJobState( const CORE::CString& clientPath, const ASSETSTORE::CAssetJobEntry& job )
{GUCEF_TRACE;

    TConversionMap::iterator found = m_conversions.find( clientPath );
    if ( found == m_conversions.end() || !job.IsEnded() )
        return;
    SConversion& conversion = (*found).second;
    if ( ASSETSTORE::ASSETJOB_STATE_DONE == job.state )
    {
        Finish( clientPath, conversion, PHASE_DONE, job.resultText );
        return;
    }
    CORE::CString why = job.message.IsNULLOrEmpty() ? job.resultText : job.message;
    if ( why.IsNULLOrEmpty() )
        why = ASSETSTORE::ASSETJOB_STATE_CANCELLED == job.state ? CORE::CString( "the conversion was cancelled" ) : CORE::CString( "the conversion failed" );
    Finish( clientPath, conversion, PHASE_FAILED, why );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::Finish( const CORE::CString& clientPath, SConversion& conversion, TPhase phase, const CORE::CString& message )
{GUCEF_TRACE;

    conversion.outcome.phase = phase;
    conversion.outcome.message = message;
    conversion.waitingForStart = false;
    if ( 0 != conversion.activityId && GUCEF_NULL != m_activity )
        m_activity->End( conversion.activityId );
    conversion.activityId = 0;
    if ( PHASE_FAILED == phase )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchModelConversion: The conversion of " << conversion.servicePath << " failed: " << message );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchModelConversion: The conversion of " << conversion.servicePath << " is done" );
    }
    CORE::TCloneableString eventData( clientPath );
    NotifyObservers( ConversionEndedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::Update( void )
{GUCEF_TRACE;

    CORE::CString::StringVector ready;
    for ( TConversionMap::const_iterator i = m_conversions.begin(); i != m_conversions.end(); ++i )
        if ( (*i).second.waitingForStart && ( (*i).second.startFuture.IsReady() || (*i).second.startFuture.HasNoFuture() ) )
            ready.push_back( (*i).first );
    for ( size_t r=0; r<ready.size(); ++r )
    {
        TConversionMap::iterator found = m_conversions.find( ready[ r ] );
        if ( found == m_conversions.end() )
            continue;
        SConversion& conversion = (*found).second;
        conversion.waitingForStart = false;
        ASSETSTORE::CAssetServiceResult result;
        if ( ASSETSTORE::CIAssetStoreService::TryGetFutureResult( conversion.startFuture, result ) && !result.id.IsNULLOrEmpty() )
            TakeJobId( ready[ r ], result.id );
        else
        {
            const CORE::CString message = ASSETSTORE::CIAssetStoreService::GetMessageOfFuture( conversion.startFuture );
            Finish( ready[ r ], conversion, PHASE_FAILED, message.IsNULLOrEmpty() ? CORE::CString( "the service did not start the conversion" ) : message );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::OnJobChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const ASSETSTORE::CAssetJobEntry* job = CORE::CICloneable::CloneableAs< ASSETSTORE::CAssetJobEntry >( eventData );
    if ( GUCEF_NULL == job || !job->IsEnded() )
        return;
    for ( TConversionMap::iterator i = m_conversions.begin(); i != m_conversions.end(); ++i )
    {
        const SConversion& conversion = (*i).second;
        if ( PHASE_RUNNING == conversion.outcome.phase && conversion.outcome.jobId == job->jobId )
        {
            TakeJobState( (*i).first, *job );
            return;
        }
    }
    // not one of those that are running (yet): the job may be the one whose id is on its way
    if ( m_endedJobs.size() >= MaxEndedJobs )
        m_endedJobs.clear();
    m_endedJobs[ job->jobId ] = *job;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchModelConversion::IsBusy( const CORE::CString& clientPath ) const
{GUCEF_TRACE;

    TConversionMap::const_iterator found = m_conversions.find( clientPath );
    return found != m_conversions.end() && ( PHASE_STARTING == (*found).second.outcome.phase || PHASE_RUNNING == (*found).second.outcome.phase );
}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion::SOutcome
CWorkbenchModelConversion::GetOutcome( const CORE::CString& clientPath ) const
{GUCEF_TRACE;

    TConversionMap::const_iterator found = m_conversions.find( clientPath );
    return found == m_conversions.end() ? SOutcome() : (*found).second.outcome;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchModelConversion::Forget( const CORE::CString& clientPath )
{GUCEF_TRACE;

    if ( !IsBusy( clientPath ) )
        m_conversions.erase( clientPath );
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchModelConversion::GetStartCount( void ) const
{GUCEF_TRACE;

    return m_startCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchModelConversion::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchModelConversion";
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
