/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CSERVICEHEALTHREGISTRY_H
#include "gucefCORE_CServiceHealthRegistry.h"
#define GUCEF_CORE_CSERVICEHEALTHREGISTRY_H
#endif /* GUCEF_CORE_CSERVICEHEALTHREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H
#include "gucefWEB_CServiceHealthHttpEndpoints.h"
#define GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H
#endif /* GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H ? */

#ifndef GUCEF_WEB_CIHTTPREQUESTTAKEOVERHANDLER_H
#include "gucefWEB_CIHttpRequestTakeoverHandler.h"
#define GUCEF_WEB_CIHTTPREQUESTTAKEOVERHANDLER_H
#endif /* GUCEF_WEB_CIHTTPREQUESTTAKEOVERHANDLER_H ? */

#include "GUPPatchingService_CHttpHealthProbe.h"
#include "GUPPatchingService_CHttpHealthProbeFactory.h"

#include "TestHttpHealthProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUPPATCHINGSERVICE;

namespace {

typedef PATCHER::IUpdateHealthProbe TProbe;

/*-------------------------------------------------------------------------*/

/** A check of the registry whose state the test sets */
class CSettableCheck : public CORE::CIServiceHealthCheck
{
    public:

    CORE::TServiceHealthState state;

    CSettableCheck( void ) : CORE::CIServiceHealthCheck(), state( CORE::HEALTH_PASS ), m_name( "product" ) {}
    virtual const CORE::CString& GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }
    virtual CORE::TServiceHealthState Check( CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE { detail = "set by the test"; return state; }

    private:

    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

/** Takes over a path and never answers: a product that accepts the connection and hangs */
class CSilentHandler : public WEB::CIHttpRequestTakeoverHandler
{
    public:

    UInt32 requests;

    CSilentHandler( void ) : WEB::CIHttpRequestTakeoverHandler(), requests( 0 ) {}

    virtual EHeaderDecision OnHttpRequestHeaders( WEB::CHTTPServer&, const WEB::CHttpRequestData&, const WEB::CHttpServerExchange&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE
    {
        return TAKEOVER_CONTINUE;
    }

    virtual void OnHttpRequest( WEB::CHTTPServer&, const WEB::CHttpRequestData&, WEB::CHttpServerExchange& ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++requests;
    }

    virtual void OnHttpExchangeClosed( WEB::CHTTPServer&, WEB::CHttpServerExchange& ) GUCEF_VIRTUAL_OVERRIDE
    {
    }
};

/*-------------------------------------------------------------------------*/

/** The product: a server on the loopback interface with health endpoints of its own and a path that hangs */
class CProductServer
{
    public:

    CORE::PulseGeneratorPtr registryPulse;
    CORE::CServiceHealthRegistry registry;
    CSettableCheck check;
    CSilentHandler silent;
    WEB::CHTTPServer* server;
    WEB::CServiceHealthHttpEndpoints* endpoints;

    CProductServer( void )
        : registryPulse( CORE::CPulseGenerator::CreateSharedObj() ), registry( registryPulse ), check(), silent(), server( GUCEF_NULL ), endpoints( GUCEF_NULL )
    {
        WEB::CHttpServerSettings settings;
        settings.bindAddress = "127.0.0.1";
        server = GUCEF_NEW WEB::CHTTPServer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, &settings );
        endpoints = GUCEF_NEW WEB::CServiceHealthHttpEndpoints( registry );
        registry.RegisterReadinessCheck( &check );
        registry.SetStarted( true );
        registry.SetStalenessInMs( 0 );
        registry.EvaluateChecks();
    }

    ~CProductServer()
    {
        endpoints->Unregister();
        server->UnregisterRequestTakeoverHandler( "/hang" );
        server->Close();
        GUCEF_DELETE endpoints;
        GUCEF_DELETE server;
        registry.UnregisterReadinessCheck( &check );
    }

    bool Start( void )
    {
        return endpoints->RegisterWith( *server ) && server->RegisterRequestTakeoverHandler( "/hang", &silent, 1024 ) && server->ListenOnPort( 0 );
    }

    CORE::CString Url( const CORE::CString& path ) const
    {
        return "http://127.0.0.1:" + CORE::ToString( (UInt32) server->GetBoundPort() ) + path;
    }

    void SetState( CORE::TServiceHealthState state )
    {
        check.state = state;
        registry.EvaluateChecks();
    }
};

/*-------------------------------------------------------------------------*/

UInt64
NowMs( void )
{
    return MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() );
}

/*-------------------------------------------------------------------------*/

/**
 *  Asks the probe until it answers something other than pending, pumping the pulse of the server in between; every
 *  look must return at once. False at the time out
 */
bool
AskUntilDecided( TProbe& probe, TProbe::THealth& health, CORE::CString& detail, UInt32 timeoutMs, UInt32* pendingAnswers = GUCEF_NULL, UInt64* slowestLookMs = GUCEF_NULL )
{
    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    const UInt64 start = NowMs();
    UInt32 pending = 0;
    UInt64 slowest = 0;
    while ( NowMs() - start < timeoutMs )
    {
        const UInt64 before = NowMs();
        health = probe.Check( before, detail );
        const UInt64 took = NowMs() - before;
        if ( took > slowest )
            slowest = took;
        if ( TProbe::HEALTH_PENDING != health )
        {
            if ( GUCEF_NULL != pendingAnswers )
                *pendingAnswers = pending;
            if ( GUCEF_NULL != slowestLookMs )
                *slowestLookMs = slowest;
            return true;
        }
        ++pending;
        pulse->ForceDirectPulse();
        MT::PrecisionDelay( 2 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateTargetSettings
ExternalTarget( const CORE::CString& url )
{
    PRODMAN::CUpdateTargetSettings target;
    target.id = "web";
    target.healthType = PRODMAN::CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
    if ( !url.IsNULLOrEmpty() )
        target.healthParams[ "url" ] = url;
    return target;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHttpHealthProbeTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService HTTP health probe TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "HttpHealthProbe" );

    GUCEF_TESTFW_TESTCASE( "HttpHealthProbe: pending without waiting until the answer, then healthy for the expected status" )
    try
    {
        CProductServer product;
        ASSERT_TRUE( product.Start() );
        CHttpHealthProbe probe( product.Url( "/health/ready" ), 200, 5000 );

        TProbe::THealth health = TProbe::HEALTH_PENDING;
        CORE::CString detail;
        UInt32 pending = 0;
        UInt64 slowest = 0;
        ASSERT_TRUE( AskUntilDecided( probe, health, detail, 10000, &pending, &slowest ) );
        ASSERT_TRUE( TProbe::HEALTH_HEALTHY == health );
        // the first look starts the request and answers pending; no look waited for the network
        ASSERT_TRUE( pending >= 1 );
        ASSERT_TRUE( slowest < 250 );
        ASSERT_TRUE( 1 == probe.GetRequestCount() );

        // the next look asks again
        ASSERT_TRUE( AskUntilDecided( probe, health, detail, 10000 ) && TProbe::HEALTH_HEALTHY == health );
        ASSERT_TRUE( 2 == probe.GetRequestCount() );

        // the product fails: 503
        product.SetState( CORE::HEALTH_FAIL );
        ASSERT_TRUE( AskUntilDecided( probe, health, detail, 10000 ) && TProbe::HEALTH_UNHEALTHY == health );
        ASSERT_TRUE( detail.HasSubstr( "503" ) >= 0 );

        // another expected status: a path that is not there answers 404, which is healthy when expected
        CHttpHealthProbe missing( product.Url( "/nothing/here" ), 404, 5000 );
        ASSERT_TRUE( AskUntilDecided( missing, health, detail, 10000 ) && TProbe::HEALTH_HEALTHY == health );
        CHttpHealthProbe wrong( product.Url( "/nothing/here" ), 200, 5000 );
        ASSERT_TRUE( AskUntilDecided( wrong, health, detail, 10000 ) && TProbe::HEALTH_UNHEALTHY == health );
        ASSERT_TRUE( detail.HasSubstr( "404" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HttpHealthProbe: no server, a server that does not answer in time, and a reset, all without waiting" )
    try
    {
        TProbe::THealth health = TProbe::HEALTH_PENDING;
        CORE::CString detail;
        CORE::CString closedUrl;
        {
            CProductServer gone;
            ASSERT_TRUE( gone.Start() );
            closedUrl = gone.Url( "/health/ready" );
        }
        CHttpHealthProbe refused( closedUrl, 200, 3000 );
        UInt64 slowest = 0;
        ASSERT_TRUE( AskUntilDecided( refused, health, detail, 10000, GUCEF_NULL, &slowest ) && TProbe::HEALTH_UNHEALTHY == health );
        ASSERT_TRUE( slowest < 250 );

        CProductServer product;
        ASSERT_TRUE( product.Start() );
        CHttpHealthProbe hanging( product.Url( "/hang" ), 200, 500 );
        UInt32 pending = 0;
        const UInt64 start = NowMs();
        ASSERT_TRUE( AskUntilDecided( hanging, health, detail, 10000, &pending, &slowest ) && TProbe::HEALTH_UNHEALTHY == health );
        ASSERT_TRUE( NowMs() - start >= 400 );
        ASSERT_TRUE( pending > 10 && slowest < 250 );
        ASSERT_TRUE( product.silent.requests >= 1 );

        // a reset cancels the request in flight; the next look starts a new one
        CHttpHealthProbe reset( product.Url( "/hang" ), 200, 5000 );
        ASSERT_TRUE( TProbe::HEALTH_PENDING == reset.Check( NowMs(), detail ) );
        reset.Reset();
        ASSERT_TRUE( TProbe::HEALTH_PENDING == reset.Check( NowMs(), detail ) );
        ASSERT_TRUE( 2 == reset.GetRequestCount() );
        // the destructor cancels the one in flight
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HttpHealthProbeFactory: the parameters url, expectedStatus and timeout, and the probes it owns" )
    try
    {
        CORE::CString error;
        ASSERT_FALSE( CHttpHealthProbeFactory::AreParametersValid( ExternalTarget( CORE::CString::Empty ), error ) );
        ASSERT_TRUE( error.HasSubstr( "url" ) >= 0 );
        ASSERT_FALSE( CHttpHealthProbeFactory::AreParametersValid( ExternalTarget( "ftp://x/" ), error ) );
        PRODMAN::CUpdateTargetSettings target = ExternalTarget( "http://127.0.0.1:1/health" );
        ASSERT_TRUE( CHttpHealthProbeFactory::AreParametersValid( target, error ) );
        target.healthParams[ "expectedStatus" ] = "99";
        ASSERT_FALSE( CHttpHealthProbeFactory::AreParametersValid( target, error ) );
        target.healthParams[ "expectedStatus" ] = "204";
        target.healthParams[ "timeout" ] = "0";
        ASSERT_FALSE( CHttpHealthProbeFactory::AreParametersValid( target, error ) );
        target.healthParams[ "timeout" ] = "750";
        ASSERT_TRUE( CHttpHealthProbeFactory::AreParametersValid( target, error ) );

        CHttpHealthProbeFactory factory;
        PATCHER::IUpdateHealthProbe* made = factory.CreateHealthProbe( target, 0, error );
        ASSERT_TRUE( GUCEF_NULL != made && 1 == factory.GetLiveProbeCount() );
        CHttpHealthProbe* probe = static_cast< CHttpHealthProbe* >( made );
        ASSERT_TRUE( 204 == probe->GetExpectedStatus() && 750 == probe->GetTimeoutMs() && probe->GetUrl() == "http://127.0.0.1:1/health" );
        target.healthParams.erase( "timeout" );
        target.healthParams[ "timeoutMs" ] = "1234";
        PATCHER::IUpdateHealthProbe* second = factory.CreateHealthProbe( target, 0, error );
        ASSERT_TRUE( GUCEF_NULL != second && 1234 == static_cast< CHttpHealthProbe* >( second )->GetTimeoutMs() );
        ASSERT_TRUE( 2 == factory.GetLiveProbeCount() );
        factory.DestroyHealthProbe( made );
        ASSERT_TRUE( 1 == factory.GetLiveProbeCount() );
        // one that is not the factory's is left alone; the rest goes with the factory
        factory.DestroyHealthProbe( GUCEF_NULL );
        ASSERT_TRUE( 1 == factory.GetLiveProbeCount() );
        ASSERT_TRUE( GUCEF_NULL == factory.CreateHealthProbe( ExternalTarget( CORE::CString::Empty ), 0, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
