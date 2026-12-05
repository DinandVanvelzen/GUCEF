/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_REMOTESERVICETYPES_H
#include "gucefDRNUTILS_RemoteServiceTypes.h"
#define GUCEF_DRNUTILS_REMOTESERVICETYPES_H
#endif /* GUCEF_DRNUTILS_REMOTESERVICETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H
#include "gucefASSETSTORE_CAssetServiceNotice.h"
#define GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#include "gucefASSETSTORE_CAssetStoreServiceKeeper.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetStoreServiceKeeper::CAssetStoreServiceKeeper( const TAssetStoreServicePtr& service, const CORE::PulseGeneratorPtr& pulseGenerator, UInt32 retryBaseMs, UInt32 retryMaxMs )
    : CORE::CObserver()
    , m_service( service )
    , m_timer( pulseGenerator, 100 )
    , m_retryBaseMs( retryBaseMs > 0 ? retryBaseMs : 500 )
    , m_retryMaxMs( retryMaxMs > retryBaseMs ? retryMaxMs : ( retryBaseMs > 0 ? retryBaseMs : 500 ) )
    , m_delayMs( 0 )
    , m_nextAttemptMs( 0 )
    , m_attempts( 0 )
    , m_failed( false )
    , m_attempting( false )
    , m_closeFirst( false )
    , m_attemptStatus( ASSETSTORE_STATUS_OK )
    , m_attemptFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_started( false )
    , m_lastProblem()
{GUCEF_TRACE;

    m_delayMs = m_retryBaseMs;
}

/*-------------------------------------------------------------------------*/

CAssetStoreServiceKeeper::~CAssetStoreServiceKeeper()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::Start( void )
{GUCEF_TRACE;

    if ( m_started || m_service.IsNULL() )
        return;
    m_started = true;
    m_nextAttemptMs = 0;
    TEventCallback onTimer( this, &CAssetStoreServiceKeeper::OnTimer );
    SubscribeTo( &m_timer, CORE::CTimer::TimerUpdateEvent, onTimer );
    TEventCallback onState( this, &CAssetStoreServiceKeeper::OnConnectionState );
    SubscribeTo( m_service.GetPointerAlways(), CIAssetStoreService::ConnectionStateChangedEvent, onState );
    m_timer.SetEnabled( true );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::Stop( void )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    m_started = false;
    m_timer.SetEnabled( false );
    UnsubscribeAllFromObserver();
    if ( m_attempting && m_attemptFuture.HasAFuture() )
        m_attemptFuture.Await();
    m_attempting = false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStoreServiceKeeper::IsUsable( void ) const
{GUCEF_TRACE;

    return !m_service.IsNULL() && m_service->IsOpen() && !m_failed;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetStoreServiceKeeper::GetAttemptCount( void ) const
{GUCEF_TRACE;

    return m_attempts;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetStoreServiceKeeper::GetRetryDelayMs( void ) const
{GUCEF_TRACE;

    return m_delayMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CAssetStoreServiceKeeper::NowMs( void )
{GUCEF_TRACE;

    return DRNUTILS::CRemoteServiceHost::NowMs();
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::Report( const CORE::CString& problem )
{GUCEF_TRACE;

    if ( problem == m_lastProblem )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "AssetStoreServiceKeeper: still not usable: " << problem << "; next attempt in " << m_delayMs << " ms" );
        return;
    }
    m_lastProblem = problem;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreServiceKeeper: the asset store service is not usable: " << problem << "; it is tried again, first in " << m_delayMs << " ms" );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::ScheduleRetry( void )
{GUCEF_TRACE;

    m_nextAttemptMs = NowMs() + m_delayMs;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::Attempt( void )
{GUCEF_TRACE;

    // a connection that failed for good is not used again: a new one, with the credentials as they are now
    m_closeFirst = m_failed || m_service->IsOpen();
    m_failed = false;
    m_attempting = true;
    ++m_attempts;
    CORE::CASync async;
    m_attemptFuture = async.QueueMemberCallback( this, &CAssetStoreServiceKeeper::RunAttempt );
    if ( m_attemptFuture.HasNoFuture() )
    {
        m_attempting = false;
        ScheduleRetry();
        Report( "no task could be queued for the attempt" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetStoreServiceKeeper::RunAttempt( void )
{GUCEF_TRACE;

    if ( m_closeFirst )
        m_service->Close();
    m_attemptStatus = m_service->Open();
    return ASSETSTORE_STATUS_OK == m_attemptStatus;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::FinishAttempt( void )
{GUCEF_TRACE;

    m_attempting = false;
    m_attemptFuture = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    if ( m_service->IsOpen() && !m_failed )
    {
        // open; a connection that is not there yet keeps trying by itself, its CONNECTED ends the backoff
        if ( ASSETSTORE_STATUS_OK == m_attemptStatus )
        {
            if ( !m_lastProblem.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreServiceKeeper: the asset store service is usable again" );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreServiceKeeper: the asset store service is open" );
            }
            m_lastProblem.Clear();
            m_delayMs = m_retryBaseMs;
        }
        return;
    }
    const CORE::CString problem = m_service->GetStatusMessage();
    ScheduleRetry();
    Report( problem.IsNULLOrEmpty() ? CORE::CString( AssetStoreStatusToString( m_attemptStatus ) ) : problem );
    m_delayMs = m_delayMs * 2 > m_retryMaxMs ? m_retryMaxMs : m_delayMs * 2;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::OnTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_service.IsNULL() )
        return;
    if ( m_attempting )
    {
        if ( m_attemptFuture.IsReady() || !m_attemptFuture.HasAFuture() )
            FinishAttempt();
        return;
    }
    if ( IsUsable() )
        return;
    if ( NowMs() < m_nextAttemptMs )
        return;
    Attempt();
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreServiceKeeper::OnConnectionState( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetServiceNotice* notice = CORE::CICloneable::CloneableAs< CAssetServiceNotice >( eventData );
    if ( GUCEF_NULL == notice )
        return;
    if ( DRNUTILS::RemoteConnectionStateToString( DRNUTILS::REMOTECONNECTION_CONNECTED ) == notice->code )
    {
        if ( !m_lastProblem.IsNULLOrEmpty() )
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreServiceKeeper: the asset store service is connected again" );
        m_failed = false;
        m_delayMs = m_retryBaseMs;
        m_lastProblem.Clear();
        return;
    }
    if ( DRNUTILS::RemoteConnectionStateToString( DRNUTILS::REMOTECONNECTION_FAILED ) != notice->code || m_failed )
        return;
    m_failed = true;
    if ( !m_attempting )
    {
        ScheduleRetry();
        Report( notice->text.IsNULLOrEmpty() ? CORE::CString( "the connection failed" ) : notice->text );
        m_delayMs = m_delayMs * 2 > m_retryMaxMs ? m_retryMaxMs : m_delayMs * 2;
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStoreServiceKeeper::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStoreServiceKeeper";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
