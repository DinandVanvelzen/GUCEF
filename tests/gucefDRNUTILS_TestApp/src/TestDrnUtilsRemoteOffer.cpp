/*
 *  gucefDRNUTILS_TestApp: GUCEF test application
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

#include "TestDrnUtilsRemoteOffer.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_COMCORE_CIRPCACCESSPOLICY_H
#include "gucefCOMCORE_CIRpcAccessPolicy.h"
#define GUCEF_COMCORE_CIRPCACCESSPOLICY_H
#endif /* GUCEF_COMCORE_CIRPCACCESSPOLICY_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVERCALL_H
#include "gucefCOMCORE_CRpcServerCall.h"
#define GUCEF_COMCORE_CRPCSERVERCALL_H
#endif /* GUCEF_COMCORE_CRPCSERVERCALL_H ? */

#ifndef GUCEF_COMCORE_TESTAPP_TESTRPCSUPPORT_H
#include "TestRpcSupport.h"
#define GUCEF_COMCORE_TESTAPP_TESTRPCSUPPORT_H
#endif /* GUCEF_COMCORE_TESTAPP_TESTRPCSUPPORT_H ? */

#ifndef GUCEF_TESTDRNUTILSREMOTEWORLD_H
#include "TestDrnUtilsRemoteWorld.h"
#define GUCEF_TESTDRNUTILSREMOTEWORLD_H
#endif /* GUCEF_TESTDRNUTILSREMOTEWORLD_H ? */

using namespace GUCEF;
using namespace DRNUTILSTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OfferContractName = "gucef.drnutils.test.offer";
const char* const NodePingPath = "gucef.drnutils.test.offer.Node/Ping";
const char* const HubHelloPath = "gucef.drnutils.test.offer.Hub/Hello";
const char* const OfferRole = "fleet-node";

/**
 *  The contract of the tests, gucef.drnutils.test.offer 1.0, in the shape of a contract both sides host a service of
 *  (as gucef.patch): Hub (hosted by the host, called by the devices) and Node (offered by a client, called by the host)
 */
COMCORE::CRpcContractPtr
OfferContract( void )
{
    COMCORE::CRpcContractRegistry& registry = COMCORE::CComCoreGlobal::Instance()->GetRpcContractRegistry();
    COMCORE::CRpcContractPtr contract = registry.FindLatest( OfferContractName, 1 );
    if ( !contract.IsNULL() )
        return contract;
    COMCORE::CRpcContractBuilder builder( OfferContractName, 1, 0 );
    builder.AddType( "Text" );
    builder.AddField( "Text", 1, "text", "string" );
    builder.AddType( "Answer" );
    builder.AddField( "Answer", 1, "text", "string" );
    builder.AddField( "Answer", 2, "count", "uint32" );
    builder.AddService( "Hub", 1 );
    builder.AddMethod( "Hub", 1, "Hello", COMCORE::RPC_METHODKIND_UNARY, "Text", "Answer", 0, 30000 );
    builder.AddService( "Node", 2 );
    builder.AddMethod( "Node", 1, "Ping", COMCORE::RPC_METHODKIND_UNARY, "Text", "Answer", 0, 30000 );
    CORE::CString error;
    contract = builder.Build( error );
    if ( contract.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OfferContract: " << error );
        return contract;
    }
    registry.Register( contract, COMCORE::CRpcContractRegistry::CONTRACTSOURCE_BUILTIN );
    return contract;
}

/*-------------------------------------------------------------------------*/

/** The client's side: Node/Ping answers with a count and keeps the principal of the caller */
class COfferedNode
{
    public:

    COMCORE::CRpcServiceImpl service;
    UInt32 calls;
    COMCORE::CRpcPrincipal lastCaller;

    COfferedNode( void ) : service(), calls( 0 ), lastCaller()
    {
        typedef COMCORE::CTRpcMethodHandler< COfferedNode > THandler;
        service.BindMethod( "Ping", GUCEF_NEW THandler( this, &COfferedNode::OnPing ) );
    }

    private:

    COMCORE::TRpcHandlerResult OnPing( COMCORE::CRpcServerCall& call )
    {
        ++calls;
        lastCaller = call.GetPrincipal();
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, "pong:" + call.GetRequest().GetString( 1 ) );
        response.SetUInt32( 2, calls );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }
};

/*-------------------------------------------------------------------------*/

/** The host's side: Hub/Hello answers with the device of the caller; registered again at every start of the host */
class CHubSide : public CORE::CObserver
{
    public:

    DRNUTILS::CRemoteServiceHost* host;
    COMCORE::CRpcServiceImpl service;
    UInt32 started;
    UInt32 stopping;
    bool hadRpcHostAtStopping;

    CHubSide( void ) : CORE::CObserver(), host( GUCEF_NULL ), service(), started( 0 ), stopping( 0 ), hadRpcHostAtStopping( false )
    {
        typedef COMCORE::CTRpcMethodHandler< CHubSide > THandler;
        service.BindMethod( "Hello", GUCEF_NEW THandler( this, &CHubSide::OnHello ) );
    }

    virtual ~CHubSide() { SignalUpcomingObserverDestruction(); }

    /** Follows the host and registers the service and its rule now when it runs */
    void Attach( DRNUTILS::CRemoteServiceHost& serviceHost )
    {
        host = &serviceHost;
        serviceHost.Subscribe( this );
        serviceHost.GetAccessRules().AddRule( "gucef.drnutils.test.offer.Hub/*", OfferRole, "" );
        if ( serviceHost.IsRunning() )
            serviceHost.RegisterService( OfferContract(), "Hub", &service );
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRNUTILS::CRemoteServiceHost::RpcHostStartedEvent == eventId )
        {
            ++started;
            host->RegisterService( OfferContract(), "Hub", &service );
        }
        else
        if ( DRNUTILS::CRemoteServiceHost::RpcHostStoppingEvent == eventId )
        {
            ++stopping;
            hadRpcHostAtStopping = GUCEF_NULL != host->GetRpcHost();
        }
    }

    private:

    COMCORE::TRpcHandlerResult OnHello( COMCORE::CRpcServerCall& call )
    {
        DRNUTILS::CRemoteServicePrincipal principal;
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, host->GetCallPrincipal( call, principal ) ? principal.deviceId : CORE::CString( "unknown" ) );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }
};

/*-------------------------------------------------------------------------*/

/** Refuses every call of the offered services (and lets the contract be bound) */
class CRefuseAllPolicy : public COMCORE::CIRpcAccessPolicy
{
    public:

    mutable UInt32 refused;

    CRefuseAllPolicy( void ) : COMCORE::CIRpcAccessPolicy(), refused( 0 ) {}

    virtual bool MayBindContract( const COMCORE::CRpcPrincipal&, const COMCORE::CRpcContract& ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual COMCORE::TRpcAccessDecision AuthorizeCall( const COMCORE::CRpcPrincipal&, const COMCORE::CRpcContract&, const COMCORE::CRpcServiceDescriptor&,
                                                       const COMCORE::CRpcMethodDescriptor&, const COMCORE::CRpcMetadata&, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE
    {
        ++refused;
        reason = "refused by the test";
        return COMCORE::RPC_ACCESS_DENY;
    }
    virtual bool MayQueryRequest( const COMCORE::CRpcPrincipal&, const CORE::CString&, const COMCORE::CRpcRequestId& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/*-------------------------------------------------------------------------*/

/**
 *  A client of the world that wants nothing of the test service, and the contract of the tests as an optional one: the
 *  HELLO asks for it (the host offers it to a device whose role may call it), the connection does not wait for it
 */
DRNUTILS::CRemoteServiceConnectionSettings
OfferClientSettings( const CRemoteWorld& world )
{
    DRNUTILS::CRemoteServiceConnectionSettings settings = world.ClientSettings();
    settings.wantedContracts.clear();
    settings.bulkContracts.clear();
    settings.optionalContracts.push_back( OfferContractName );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** The established RPC session of the host whose peer is the device, NULL for none */
COMCORE::CRpcEndpointPtr
FindDeviceEndpoint( DRNUTILS::CRemoteServiceHost& host, const CORE::CString& deviceId )
{
    COMCORE::CRpcHost* rpcHost = host.GetRpcHost();
    if ( GUCEF_NULL == rpcHost )
        return COMCORE::CRpcEndpointPtr();
    GUCEF::vector< COMCORE::CRpcEndpointPtr > endpoints;
    rpcHost->GetEndpoints( endpoints );
    COMCORE::CRpcEndpointPtr found;
    for ( size_t i=0; i<endpoints.size(); ++i )
    {
        if ( COMCORE::RPC_SESSIONSTATE_ESTABLISHED == endpoints[ i ]->GetState() &&
             DRNUTILS::CDeviceAccessRules::DeviceIdOfPrincipal( endpoints[ i ]->GetPeerPrincipal() ) == deviceId )
            found = endpoints[ i ];
    }
    return found;
}

/*-------------------------------------------------------------------------*/

class CDeviceEndpointThere : public CCondition
{
    public:
    DRNUTILS::CRemoteServiceHost& host;
    CORE::CString deviceId;
    CDeviceEndpointThere( DRNUTILS::CRemoteServiceHost& h, const CORE::CString& d ) : host( h ), deviceId( d ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return !FindDeviceEndpoint( host, deviceId ).IsNULL(); }
};

/*-------------------------------------------------------------------------*/

class CContractBound : public CCondition
{
    public:
    COMCORE::CRpcEndpointPtr endpoint;
    explicit CContractBound( const COMCORE::CRpcEndpointPtr& e ) : endpoint( e ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return endpoint->IsContractBound( OfferContractName, 1 ); }
};

/*-------------------------------------------------------------------------*/

/** The host asks for the contract on the device's session and calls Node/Ping over it; the status of the call */
COMCORE::CRpcCallResult
HostPings( DRNUTILS::CRemoteServiceHost& host, const CORE::CString& deviceId, const CORE::CString& text, UInt32 bindWaitMs = 5000 )
{
    COMCORE::CRpcCallResult result;
    CDeviceEndpointThere there( host, deviceId );
    if ( !PumpUntil( there, 10000 ) )
    {
        result.status.Set( COMCORE::RPC_STATUS_UNAVAILABLE, "the device has no session with the host" );
        return result;
    }
    COMCORE::CRpcEndpointPtr endpoint = FindDeviceEndpoint( host, deviceId );
    endpoint->AddWantedContract( OfferContractName, 1 );
    CContractBound bound( endpoint );
    if ( !PumpUntil( bound, bindWaitMs ) )
    {
        result.status.Set( COMCORE::RPC_STATUS_NOT_FOUND, "the device does not offer the contract" );
        return result;
    }
    COMCORE::CRpcMethodRef ref;
    COMCORE::CRpcStatus status;
    if ( !endpoint->ResolveMethod( NodePingPath, ref, status ) )
    {
        result.status = status;
        return result;
    }
    COMCORE::CRpcMessage request = endpoint->NewRequest( ref );
    request.SetString( 1, text );
    CORE::CFutureResult future = endpoint->CallAsync( ref, request );
    CFutureReady ready( future );
    if ( !PumpUntil( ready, 10000 ) )
    {
        result.status.Set( COMCORE::RPC_STATUS_DEADLINE_EXCEEDED, "test timeout" );
        return result;
    }
    COMCORE::CRpcEndpoint::TryGetCallResult( future, result );
    return result;
}

/*-------------------------------------------------------------------------*/

/** The device calls Hub/Hello over its connection: the device id the host saw, empty on a failure */
CORE::CString
DeviceSaysHello( DRNUTILS::CRemoteServiceConnection& connection, COMCORE::CRpcStatus& status )
{
    COMCORE::CRpcEndpointPtr endpoint = connection.GetEndpoint( 0 );
    if ( endpoint.IsNULL() )
        return CORE::CString::Empty;
    endpoint->AddWantedContract( OfferContractName, 1 );
    CContractBound bound( endpoint );
    PumpUntil( bound, 3000 );
    COMCORE::CRpcMethodRef ref;
    if ( !endpoint->ResolveMethod( HubHelloPath, ref, status ) )
        return CORE::CString::Empty;
    COMCORE::CRpcMessage request = endpoint->NewRequest( ref );
    request.SetString( 1, "hello" );
    CORE::CFutureResult future = endpoint->CallAsync( ref, request );
    CFutureReady ready( future );
    if ( !PumpUntil( ready, 10000 ) )
    {
        status.Set( COMCORE::RPC_STATUS_DEADLINE_EXCEEDED, "test timeout" );
        return CORE::CString::Empty;
    }
    COMCORE::CRpcCallResult result;
    COMCORE::CRpcEndpoint::TryGetCallResult( future, result );
    status = result.status;
    return result.status.IsOk() ? result.response.GetString( 1 ) : CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDrnUtilsRemoteOfferTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "DrnUtilsRemoteOffer" );

    GUCEF_TESTFW_TESTCASE( "the optional contracts of the connection settings are saved and loaded with the other lists" )
    try
    {
        DRNUTILS::CRemoteServiceConnectionSettings settings;
        settings.optionalContracts.push_back( OfferContractName );
        settings.optionalContracts.push_back( "gucef.patch" );
        CORE::CDataNode config;
        REQUIRE_TRUE( settings.SaveConfig( config ) );
        DRNUTILS::CRemoteServiceConnectionSettings loaded;
        REQUIRE_TRUE( loaded.LoadConfig( config ) );
        ASSERT_TRUE( loaded.optionalContracts == settings.optionalContracts );
        ASSERT_TRUE( loaded.wantedContracts.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "a service the client offers: in the HELLO of its control channel, bound and called by the host over the session the client opened; the caller is the pinned host; the device calls the host's service by its role" )
    try
    {
        CRemoteWorld world( "o1" );
        REQUIRE_TRUE( world.StartHost() );
        REQUIRE_TRUE( !OfferContract().IsNULL() );
        CHubSide hub;
        hub.Attach( *world.host );
        DRNUTILS::CDeviceCredentials node;
        DRNUTILS::CDeviceCredentials viewer;
        CORE::CString error;
        REQUIRE_TRUE( world.Pair( "node", OfferRole, node, error ) );
        REQUIRE_TRUE( world.Pair( "viewer", "viewer", viewer, error ) );

        COfferedNode offered;
        DRNUTILS::CRemoteServiceConnection client( world.pulse, OfferClientSettings( world ) );
        REQUIRE_TRUE( client.RegisterService( OfferContract(), "Node", &offered.service ) );
        ASSERT_TRUE( 1 == client.GetRegisteredServiceCount() );
        ASSERT_TRUE( !client.RegisterService( OfferContract(), "NoSuchService", &offered.service ) );
        ASSERT_TRUE( 1 == client.GetRegisteredServiceCount() );
        REQUIRE_TRUE( client.Connect( node, error ) );

        // the host finds the device's session and calls it back
        COMCORE::CRpcCallResult result = HostPings( *world.host, node.deviceId, "caf\xC3\xA9" );
        if ( !result.status.IsOk() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "offered service: " << result.status.ToString() );
        REQUIRE_TRUE( result.status.IsOk() );
        ASSERT_TRUE( result.response.GetString( 1 ) == "pong:caf\xC3\xA9" );
        ASSERT_TRUE( 1 == result.response.GetUInt32( 2 ) && 1 == offered.calls );

        // the caller is the host whose key the device pinned
        ASSERT_TRUE( offered.lastCaller.isAuthenticated );
        ASSERT_TRUE( offered.lastCaller.subject.StartsWith( "drn-node:" ) );
        CORE::CVariant key;
        ASSERT_TRUE( offered.lastCaller.attributes.TryGetValue( "drn.publicKey", key ) && key.AsString().Equals( world.host->GetStaticPublicKeyHex(), false ) );

        // the device calls the service of the host its role allows
        COMCORE::CRpcStatus status;
        ASSERT_TRUE( DeviceSaysHello( client, status ) == node.deviceId );

        // a viewer neither gets the contract offered nor may call it: as an optional contract it does not hold the connection
        DRNUTILS::CRemoteServiceConnection other( world.pulse, OfferClientSettings( world ) );
        REQUIRE_TRUE( other.Connect( viewer, error ) );
        ASSERT_TRUE( DRNUTILS::REMOTECONNECTION_CONNECTED == other.GetState() );
        ASSERT_TRUE( !other.GetEndpoint( 0 )->IsContractBound( OfferContractName, 1 ) );
        ASSERT_TRUE( DeviceSaysHello( other, status ).IsNULLOrEmpty() );
        ASSERT_TRUE( !status.IsOk() );
        // and offers nothing: the host cannot bind the contract on its session
        ASSERT_TRUE( COMCORE::RPC_STATUS_NOT_FOUND == HostPings( *world.host, viewer.deviceId, "x", 1000 ).status.code );

        other.Close( true );
        client.Close( true );
        PumpFor( 50 );
    }
    catch ( ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the offer is kept over a cut link (case A, the same RPC session) and made again by every new RPC session (a restart of the host, case D); RpcHostStartedEvent and RpcHostStoppingEvent follow the RPC host" )
    try
    {
        CRemoteWorld world( "o2" );
        REQUIRE_TRUE( world.StartHost() );
        CHubSide hub;
        hub.Attach( *world.host );
        DRNUTILS::CDeviceCredentials node;
        CORE::CString error;
        REQUIRE_TRUE( world.Pair( "node", OfferRole, node, error ) );
        COfferedNode offered;
        DRNUTILS::CRemoteServiceConnection client( world.pulse, OfferClientSettings( world ) );
        REQUIRE_TRUE( client.RegisterService( OfferContract(), "Node", &offered.service ) );
        REQUIRE_TRUE( client.Connect( node, error ) );
        REQUIRE_TRUE( HostPings( *world.host, node.deviceId, "first" ).status.IsOk() );
        COMCORE::CRpcEndpointPtr before = client.GetEndpoint( 0 );

        // case A: the link is cut, the RPC session resumes over a new link, the binding stays
        world.proxy.Cut();
        PumpFor( 100 );
        ASSERT_TRUE( world.WaitFor( client, DRNUTILS::REMOTECONNECTION_CONNECTED, 15000 ) );
        ASSERT_TRUE( HostPings( *world.host, node.deviceId, "after a cut" ).status.IsOk() );
        ASSERT_TRUE( 2 == offered.calls );

        // case D: the host restarts; the RPC host is a new one, its events tell the product, the new session offers again
        world.host->Stop();
        ASSERT_TRUE( 1 == hub.stopping && hub.hadRpcHostAtStopping );
        ASSERT_TRUE( GUCEF_NULL == world.host->GetRpcHost() );
        PumpFor( 300 );
        REQUIRE_TRUE( world.host->Start( error ) );
        ASSERT_TRUE( 1 == hub.started );
        ASSERT_TRUE( world.WaitFor( client, DRNUTILS::REMOTECONNECTION_CONNECTED, 20000 ) );
        COMCORE::CRpcCallResult result = HostPings( *world.host, node.deviceId, "after a restart" );
        if ( !result.status.IsOk() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "offer over a cut link: " << result.status.ToString() );
        ASSERT_TRUE( result.status.IsOk() );
        ASSERT_TRUE( 3 == offered.calls );
        COMCORE::CRpcStatus status;
        ASSERT_TRUE( DeviceSaysHello( client, status ) == node.deviceId );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "the endpoint of the client " << ( before.GetPointerAlways() == client.GetEndpoint( 0 ).GetPointerAlways() ? "is" : "is not" ) << " the one of before the restart" );
        client.Close( true );
        PumpFor( 50 );
    }
    catch ( ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an unregistered service is not offered by the next RPC session and refused on the current one; the destructor unregisters; an access policy of the offered services refuses the host's calls" )
    try
    {
        CRemoteWorld world( "o3" );
        REQUIRE_TRUE( world.StartHost() );
        CHubSide hub;
        hub.Attach( *world.host );
        DRNUTILS::CDeviceCredentials node;
        CORE::CString error;
        REQUIRE_TRUE( world.Pair( "node", OfferRole, node, error ) );
        COfferedNode offered;
        DRNUTILS::CRemoteServiceConnection* client = GUCEF_NEW DRNUTILS::CRemoteServiceConnection( world.pulse, OfferClientSettings( world ) );
        try
        {
            REQUIRE_TRUE( client->RegisterService( OfferContract(), "Node", &offered.service ) );
            REQUIRE_TRUE( client->Connect( node, error ) );
            REQUIRE_TRUE( HostPings( *world.host, node.deviceId, "one" ).status.IsOk() );

            // taken away: the current RPC session refuses it
            ASSERT_TRUE( client->UnregisterService( OfferContract(), "Node" ) );
            ASSERT_TRUE( !client->UnregisterService( OfferContract(), "Node" ) );
            ASSERT_TRUE( 0 == client->GetRegisteredServiceCount() && 0 == client->GetOfferedServiceSet()->GetServiceCount() );
            COMCORE::CRpcCallResult result = HostPings( *world.host, node.deviceId, "two" );
            ASSERT_TRUE( !result.status.IsOk() );
            ASSERT_TRUE( 1 == offered.calls );

            // the next RPC session does not offer it: the host closes the client session, the client opens a new one
            REQUIRE_TRUE( world.host->CloseSession( client->GetSessionId(), "test", error ) );
            PumpFor( 200 );
            ASSERT_TRUE( world.WaitFor( *client, DRNUTILS::REMOTECONNECTION_CONNECTED, 15000 ) );
            ASSERT_TRUE( COMCORE::RPC_STATUS_NOT_FOUND == HostPings( *world.host, node.deviceId, "three", 1000 ).status.code );
            ASSERT_TRUE( 1 == offered.calls );

            // offered again, then the connection goes: its destructor unregisters, so the implementation may go after it
            REQUIRE_TRUE( client->RegisterService( OfferContract(), "Node", &offered.service ) );
            COMCORE::CRpcServiceSetPtr set = client->GetOfferedServiceSet();
            ASSERT_TRUE( 1 == set->GetServiceCount() );
            client->Close( true );
            PumpFor( 50 );
            GUCEF_DELETE client;
            client = GUCEF_NULL;
            ASSERT_TRUE( 0 == set->GetServiceCount() );
        }
        catch ( ... )
        {
            GUCEF_DELETE client;
            throw;
        }

        // a policy of the offered services: the host's calls are refused before the handler
        CRefuseAllPolicy* refuseAll = GUCEF_NEW CRefuseAllPolicy();
        COMCORE::CIRpcAccessPolicyPtr policy( refuseAll );
        DRNUTILS::CRemoteServiceConnection guarded( world.pulse, OfferClientSettings( world ) );
        guarded.SetOfferedServiceAccessPolicy( policy );
        ASSERT_TRUE( !guarded.GetOfferedServiceAccessPolicy().IsNULL() );
        REQUIRE_TRUE( guarded.RegisterService( OfferContract(), "Node", &offered.service ) );
        REQUIRE_TRUE( guarded.Connect( node, error ) );
        COMCORE::CRpcCallResult refused = HostPings( *world.host, node.deviceId, "four" );
        ASSERT_TRUE( COMCORE::RPC_STATUS_PERMISSION_DENIED == refused.status.code );
        ASSERT_TRUE( 1 == offered.calls && refuseAll->refused >= 1 );
        guarded.Close( true );
        PumpFor( 50 );
    }
    catch ( ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
