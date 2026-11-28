/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CHTTPREQUESTDATA_H
#include "gucefWEB_CHttpRequestData.h"
#define GUCEF_WEB_CHTTPREQUESTDATA_H
#endif /* GUCEF_WEB_CHTTPREQUESTDATA_H ? */

#include "GUPPatchingService_CHttpHealthProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 CHttpHealthProbe::DefaultExpectedStatus;
const UInt32 CHttpHealthProbe::DefaultTimeoutMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHttpHealthProbe::CHttpHealthProbe( const CORE::CString& url, Int32 expectedStatus, UInt32 timeoutMs )
    : PATCHER::IUpdateHealthProbe()
    , m_url( url )
    , m_expectedStatus( expectedStatus )
    , m_timeoutMs( 0 == timeoutMs ? DefaultTimeoutMs : timeoutMs )
    , m_client()
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_inFlight( false )
    , m_requests( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHttpHealthProbe::~CHttpHealthProbe()
{GUCEF_TRACE;

    CancelInFlight();
}

/*-------------------------------------------------------------------------*/

void
CHttpHealthProbe::CancelInFlight( void )
{GUCEF_TRACE;

    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_inFlight )
            return;
        future = m_future;
        m_inFlight = false;
        m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    }
    future.RequestCancellation();

    // polled: the request ends soon after a cancellation, the client options bound it anyway
    UInt32 waitedMs = 0;
    while ( !future.IsReady() && waitedMs < m_timeoutMs + 1000 )
    {
        MT::PrecisionDelay( 5 );
        waitedMs += 5;
    }
}

/*-------------------------------------------------------------------------*/

void
CHttpHealthProbe::Reset( void )
{GUCEF_TRACE;

    CancelInFlight();
}

/*-------------------------------------------------------------------------*/

PATCHER::IUpdateHealthProbe::THealth
CHttpHealthProbe::Check( UInt64 nowMs, CORE::CString& detail )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_inFlight )
    {
        WEB::CHttpRequestData request;
        if ( !request.SetUrl( m_url ) )
        {
            detail = "the health URL \"" + m_url + "\" is not a URL";
            return HEALTH_UNHEALTHY;
        }
        request.requestType = "GET";
        request.keepConnectionsAlive = false;
        WEB::CHttpClientRequestOptions options = m_client.GetDefaultOptions();
        options.connectTimeoutInMs = m_timeoutMs;
        options.totalTimeoutInMs = m_timeoutMs;
        options.followRedirects = false;
        options.maxResponseBodySize = 1024 * 1024;
        m_future = m_client.ExecuteAsync( request, options );
        m_inFlight = true;
        ++m_requests;
        detail = "asked " + m_url;
        return HEALTH_PENDING;
    }

    if ( !m_future.IsReady() )
    {
        detail = "waiting for the answer of " + m_url;
        return HEALTH_PENDING;
    }

    // the request ended: its outcome, and the next look asks again
    m_inFlight = false;
    CORE::CTaskPtr task = m_future.GetResult( 0 );
    m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    WEB::CHttpClientRequestTaskData* data = task.IsNULL() ? GUCEF_NULL : WEB::CHTTPClient::GetRequestTaskData( task );
    if ( GUCEF_NULL == data )
    {
        detail = "the request to " + m_url + " could not be made";
        return HEALTH_UNHEALTHY;
    }
    if ( !data->transferInfo.success )
    {
        if ( data->transferInfo.timedOut )
            detail = m_url + " did not answer within " + CORE::ToString( m_timeoutMs ) + " ms";
        else
            detail = m_url + " cannot be reached: " + data->transferInfo.errorDescription;
        return HEALTH_UNHEALTHY;
    }
    if ( data->response.statusCode != m_expectedStatus )
    {
        detail = m_url + " answered " + CORE::ToString( (Int32) data->response.statusCode ) + " instead of " + CORE::ToString( m_expectedStatus );
        return HEALTH_UNHEALTHY;
    }
    detail = m_url + " answered " + CORE::ToString( m_expectedStatus );
    return HEALTH_HEALTHY;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHttpHealthProbe::GetUrl( void ) const
{GUCEF_TRACE;

    return m_url;
}

/*-------------------------------------------------------------------------*/

Int32
CHttpHealthProbe::GetExpectedStatus( void ) const
{GUCEF_TRACE;

    return m_expectedStatus;
}

/*-------------------------------------------------------------------------*/

UInt32
CHttpHealthProbe::GetTimeoutMs( void ) const
{GUCEF_TRACE;

    return m_timeoutMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CHttpHealthProbe::GetRequestCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_requests;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
