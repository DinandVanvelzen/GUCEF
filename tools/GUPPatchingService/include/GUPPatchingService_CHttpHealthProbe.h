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

#ifndef GUPPATCHINGSERVICE_CHTTPHEALTHPROBE_H
#define GUPPATCHINGSERVICE_CHTTPHEALTHPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The health of an updated product as an HTTP endpoint answers it: a GET of the URL that answers the expected status
 *  is HEALTHY; another status, no answer within the timeout, or no connection is UNHEALTHY.
 *
 *  The probe never waits (PATCHER::IUpdateHealthProbe): a Check() without a request in flight starts one with
 *  CHTTPClient::ExecuteAsync() on the thread pool of the client and answers PENDING; the Check() calls that follow
 *  answer PENDING until its future is ready, and then the outcome of that request. The next Check() after an outcome
 *  asks again, so the settle time of the health gate sees a fresh answer each time. Reset() and the destructor cancel
 *  a request in flight.
 *
 *  The client needs the web module (gucefWEB): http works with its native backend, https with a TLS provider or an
 *  HTTP client plugin (see the README of the tool).
 *
 *  Threading: Check() and Reset() come from the thread of the update job; the object is made and destroyed on the
 *  thread of the coordinator's owner. The state is under a lock.
 */
class CHttpHealthProbe : public PATCHER::IUpdateHealthProbe
{
    public:

    static const Int32 DefaultExpectedStatus = 200;
    static const UInt32 DefaultTimeoutMs = 5000;

    CHttpHealthProbe( const CORE::CString& url, Int32 expectedStatus = DefaultExpectedStatus, UInt32 timeoutMs = DefaultTimeoutMs );

    /** Cancels a request in flight and waits for it a short while */
    virtual ~CHttpHealthProbe() GUCEF_VIRTUAL_OVERRIDE;

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetUrl( void ) const;

    Int32 GetExpectedStatus( void ) const;

    UInt32 GetTimeoutMs( void ) const;

    /** Diagnostics: the requests started so far */
    UInt32 GetRequestCount( void ) const;

    private:

    CHttpHealthProbe( const CHttpHealthProbe& src );              /**< not implemented */
    CHttpHealthProbe& operator=( const CHttpHealthProbe& src );   /**< not implemented */

    void CancelInFlight( void );

    CORE::CString m_url;
    Int32 m_expectedStatus;
    UInt32 m_timeoutMs;
    WEB::CHTTPClient m_client;
    CORE::CFutureResult m_future;
    bool m_inFlight;
    UInt32 m_requests;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CHTTPHEALTHPROBE_H ? */
