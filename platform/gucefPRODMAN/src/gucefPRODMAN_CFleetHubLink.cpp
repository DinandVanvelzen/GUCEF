/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_COMCORE_CSERVICEFINDER_H
#include "gucefCOMCORE_CServiceFinder.h"
#define GUCEF_COMCORE_CSERVICEFINDER_H
#endif /* GUCEF_COMCORE_CSERVICEFINDER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#include "gucefPRODMAN_CFleetHubLink.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CFleetHubLink::ConnectionStartedEvent = "GUCEF::PRODMAN::CFleetHubLink::ConnectionStartedEvent";
const CORE::CEvent CFleetHubLink::ConnectionEndingEvent = "GUCEF::PRODMAN::CFleetHubLink::ConnectionEndingEvent";
const char* CFleetHubLink::FleetNodeRole = "fleet-node";
const char* CFleetHubLink::ClientKind = "fleet-node";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** "tcp://host:port" of a "host:port" */
CORE::CString
TcpEndpointOf( const CORE::CString& hostAndPort )
{GUCEF_TRACE;

    return hostAndPort.HasSubstr( "://" ) >= 0 ? hostAndPort : "tcp://" + hostAndPort;
}

/*-------------------------------------------------------------------------*/

void
AddUnique( CORE::CString::StringVector& list, const CORE::CString& item )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == item )
            return;
    list.push_back( item );
}

/*-------------------------------------------------------------------------*/

/** The look for the paired hub on the local network: its service type, its key fingerprint and its service id */
COMCORE::CServiceFinderSettings
MakeFinderSettings( const CUpdateServiceSettings::SHub& settings, const CORE::CString& keyHex, const CORE::CString& serviceId )
{GUCEF_TRACE;

    COMCORE::CServiceFinderSettings finder;
    finder.serviceType = settings.discoveryServiceType;
    finder.findTimeoutMs = 3000;
    finder.findMinCandidates = 1;
    if ( !keyHex.IsNULLOrEmpty() )
        finder.filter.keyFingerprint = DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( keyHex );
    if ( !serviceId.IsNULLOrEmpty() )
        finder.filter.instanceId = serviceId;
    return finder;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHubLink::SPairRequest::SPairRequest( void )
    : hub()
    , code()
    , deviceName()
    , platform()
    , appVersion()
    , connectTimeoutMs( DefaultPairingTimeoutMs )
    , confirmationTimeoutMs( 300000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CFleetHubLink::LinkStateToString( TLinkState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case LINKSTATE_STOPPED: return "stopped";
        case LINKSTATE_UNPAIRED: return "unpaired";
        case LINKSTATE_DISCOVERING: return "discovering";
        case LINKSTATE_CONNECTING: return "connecting";
        case LINKSTATE_ANNOUNCING: return "announcing";
        case LINKSTATE_LINKED: return "linked";
        case LINKSTATE_RECONNECTING: return "reconnecting";
        case LINKSTATE_UNSUPPORTED: return "unsupported";
        case LINKSTATE_REFUSED: return "refused";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

CFleetHubLink::CFleetHubLink( const CORE::PulseGeneratorPtr& pulseGenerator   ,
                              CUpdateCoordinator& coordinator                 ,
                              CUpdateCoordinatorFleetHandler& handler         )
    : CORE::CNotifier()
    , CIFleetHubVerifier()
    , m_pulse( pulseGenerator )
    , m_coordinator( coordinator )
    , m_handler( handler )
    , m_settings()
    , m_store( GUCEF_NULL )
    , m_nodeLink( handler )
    , m_nodeService( handler, this )
    , m_contract()
    , m_connection( GUCEF_NULL )
    , m_credentials()
    , m_os( CORE::GetPlatformName() )
    , m_arch( CORE::GetArchitectureName() )
    , m_capabilities()
    , m_agentVersion( "gucefPRODMAN fleet node" )
    , m_foundEndpoints()
    , m_discovery( CORE::TASKSTATUS_UNDEFINED )
    , m_discovering( false )
    , m_lastDiscoveryMs( 0 )
    , m_running( false )
    , m_shareOnly( false )
    , m_paired( false )
    , m_nextCredentialsCheckMs( 0 )
    , m_credentialsCheckIntervalMs( CredentialsCheckIntervalMs )
    , m_nextAttemptMs( 0 )
    , m_waitForAttempt( false )
    , m_lock()
    , m_state( LINKSTATE_STOPPED )
    , m_lastError()
    , m_deviceId()
    , m_hubKeyHex()
    , m_connectionStarts( 0 )
    , m_refusals( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::RegisterEvents( void )
{GUCEF_TRACE;

    ConnectionStartedEvent.Initialize();
    ConnectionEndingEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CFleetHubLink::~CFleetHubLink()
{GUCEF_TRACE;

    Stop( 0 );
    if ( m_discovering )
    {
        // the look ends by itself within its find time; its result is not wanted any more
        m_discovery.Await( 10000 );
        m_discovering = false;
    }
    m_credentials.Wipe();
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::SetSettings( const CUpdateServiceSettings::SHub& settings, CORE::CString& error )
{GUCEF_TRACE;

    if ( !settings.IsValid( error ) )
        return false;
    m_settings = settings;
    return true;
}

/*-------------------------------------------------------------------------*/

const CUpdateServiceSettings::SHub&
CFleetHubLink::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetCredentialStore( AUTH::ICredentialStore* store )
{GUCEF_TRACE;

    m_store = store;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetNodeIdentity( const CORE::CString& os, const CORE::CString& arch, const CORE::CString::StringVector& capabilities )
{GUCEF_TRACE;

    m_os = os;
    m_arch = arch;
    m_capabilities = capabilities;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetAgentVersion( const CORE::CString& agentVersion )
{GUCEF_TRACE;

    m_agentVersion = agentVersion;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetCredentialsCheckIntervalMs( UInt32 intervalMs )
{GUCEF_TRACE;

    m_credentialsCheckIntervalMs = intervalMs;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubLink::GetDefaultNodeName( const CUpdateServiceSettings::SHub& settings )
{GUCEF_TRACE;

    if ( !settings.name.IsNULLOrEmpty() )
        return settings.name;
    CORE::CString name = CORE::GetEnv( "HOSTNAME" );
    if ( name.IsNULLOrEmpty() )
        name = CORE::GetEnv( "COMPUTERNAME" );
    return name.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::LoadCredentials( const CUpdateServiceSettings::SHub& settings  ,
                                AUTH::ICredentialStore& store                 ,
                                DRNUTILS::CDeviceCredentials& credentials     ,
                                CORE::CString& error                          )
{GUCEF_TRACE;

    DRNUTILS::CDeviceCredentials loaded;
    CORE::CString why;
    if ( !loaded.LoadFromStore( store, settings.credentials, why ) )
    {
        error = "the node is not paired with a hub (no credentials in the slot \"" + settings.credentials + "\")";
        return false;
    }
    if ( !loaded.IsComplete() )
    {
        loaded.Wipe();
        error = "the credentials in the slot \"" + settings.credentials + "\" are not complete: pair again";
        return false;
    }
    if ( !settings.key.IsNULLOrEmpty() && !settings.key.Equals( loaded.serverStaticKeyHex, false ) )
    {
        loaded.Wipe();
        error = "the credentials in the slot \"" + settings.credentials + "\" are of another hub than the key of the settings: pair again";
        return false;
    }
    credentials = loaded;
    loaded.Wipe();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::Pair( const CUpdateServiceSettings::SHub& settings                      ,
                     AUTH::ICredentialStore& store                                     ,
                     const SPairRequest& request                                       ,
                     DRNUTILS::CDeviceCredentials& credentials                         ,
                     CORE::CString& error                                              ,
                     DRNUTILS::CDevicePairingClient::TPairingFailure* failure          )
{GUCEF_TRACE;

    if ( GUCEF_NULL != failure )
        *failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
    // what the pairing uses of the settings; the link's own values (the addresses of an enabled link) do not matter here
    CUpdateServiceSettings::SHub forPairing( settings );
    forPairing.enabled = false;
    if ( !forPairing.IsValid( error ) )
    {
        if ( GUCEF_NULL != failure )
            *failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_BAD_REQUEST;
        return false;
    }

    DRNUTILS::CDevicePairingClient::SRequest pairing;
    const bool discover = request.hub.IsNULLOrEmpty() || request.hub.Equals( "discover", false );
    pairing.pairingEndpoint = discover ? CORE::CString::Empty : TcpEndpointOf( request.hub );
    pairing.lanDiscovery = discover;
    pairing.lanDiscoveryFinder = MakeFinderSettings( settings, settings.key, CORE::CString::Empty );
    pairing.lanDiscoveryFinder.findMinCandidates = 0;
    pairing.code = request.code;
    pairing.serviceName = settings.service;
    pairing.drnSessionName = settings.session;
    pairing.clientKind = ClientKind;
    pairing.deviceName = request.deviceName.IsNULLOrEmpty() ? GetDefaultNodeName( settings ) : request.deviceName;
    if ( pairing.deviceName.IsNULLOrEmpty() )
        pairing.deviceName = "fleet node";
    pairing.platform = request.platform;
    pairing.appVersion = request.appVersion;
    pairing.connectTimeoutMs = request.connectTimeoutMs;
    pairing.confirmationTimeoutMs = request.confirmationTimeoutMs;
    pairing.expectedServerKeyHex = settings.key;
    if ( discover )
        COM::CComGlobal::Instance();    // the discovery clients are registered by gucefCOM

    // a pulse generator of its own: the pairing is blocking and nothing else waits for it
    DRNUTILS::CDevicePairingClient client;
    DRNUTILS::CDeviceCredentials paired;
    const bool done = client.Pair( pairing, paired, error );
    pairing.code.Clear();
    if ( !done )
    {
        if ( GUCEF_NULL != failure )
            *failure = client.GetLastFailure();
        return false;
    }
    if ( !settings.key.IsNULLOrEmpty() && !settings.key.Equals( paired.serverStaticKeyHex, false ) )
    {
        paired.Wipe();
        error = "the hub proved another static key than the one the settings pin: nothing is kept";
        if ( GUCEF_NULL != failure )
            *failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_SERVER_PROOF;
        return false;
    }
    if ( !paired.SaveToStore( store, settings.credentials, error ) )
    {
        paired.Wipe();
        error = "the credential store did not keep the credentials: " + error;
        if ( GUCEF_NULL != failure )
            *failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_STORE;
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubLink: paired as the device " << paired.deviceId << " with the hub of key " <<
               DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( paired.serverStaticKeyHex ) << "; kept in the slot \"" << settings.credentials << "\"" );
    credentials = paired;
    paired.Wipe();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetShareOnly( bool shareOnly )
{GUCEF_TRACE;

    if ( !m_running )
        m_shareOnly = shareOnly;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::IsShareOnly( void ) const
{GUCEF_TRACE;

    return m_shareOnly;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::Start( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_running )
        return true;
    if ( GUCEF_NULL == m_store )
    {
        error = "the hub link has no credential store";
        return false;
    }
    m_contract = CFleetContract::BuildFleetContract( error );
    if ( m_contract.IsNULL() )
    {
        error = "the contract " + CORE::CString( CFleetContract::ContractName ) + " cannot be built: " + error;
        return false;
    }
    m_nodeLink.PollPendingOrders( m_settings.pollIntervalMs );
    m_nodeLink.SetUnsupportedBackoffMs( m_settings.unsupportedRetryMs );
    if ( !m_shareOnly )
        m_handler.SetLink( &m_nodeLink );
    m_running = true;
    m_waitForAttempt = false;
    m_nextCredentialsCheckMs = 0;
    SetState( LINKSTATE_UNPAIRED, CORE::CString::Empty );
    if ( TryLoadCredentials() )
        BeginConnect( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::Stop( UInt32 timeoutMs )
{GUCEF_TRACE;

    if ( !m_running )
        return;
    m_running = false;
    EndConnection( true, timeoutMs );
    if ( !m_shareOnly )
        m_handler.SetLink( GUCEF_NULL );
    SetState( LINKSTATE_STOPPED, "stopped" );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::TryLoadCredentials( void )
{GUCEF_TRACE;

    DRNUTILS::CDeviceCredentials credentials;
    CORE::CString error;
    if ( !LoadCredentials( m_settings, *m_store, credentials, error ) )
    {
        if ( m_paired || GetLastError() != error )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubLink: " << error << "; the targets follow their own policies" );
        m_paired = false;
        m_credentials.Wipe();
        {
            MT::CScopeMutex lock( m_lock );
            m_deviceId.Clear();
            m_hubKeyHex.Clear();
        }
        SetError( error );
        return false;
    }
    m_credentials = credentials;
    credentials.Wipe();
    m_paired = true;
    {
        MT::CScopeMutex lock( m_lock );
        m_deviceId = m_credentials.deviceId;
        m_hubKeyHex = m_credentials.serverStaticKeyHex.Lowercase();
    }

    // what the node announces: the device id is the machine id the hub verifies
    CFleetNodeInfo node;
    node.machineId = m_credentials.deviceId;
    node.name = GetDefaultNodeName( m_settings );
    if ( node.name.IsNULLOrEmpty() )
        node.name = m_credentials.deviceId;
    node.os = m_os;
    node.arch = m_arch;
    node.capabilities = m_capabilities;
    // the handler of this node (CUpdateCoordinatorFleetHandler) carries out every kind of order this build knows
    node.orderKindMask = GetAllFleetOrderKindsMask();
    m_coordinator.GetFleetTargets( node.targets );
    m_nodeLink.SetNodeInfo( node, m_agentVersion );
    return true;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CDeviceCredentials
CFleetHubLink::MakeConnectCredentials( CORE::CString& hostOverride ) const
{GUCEF_TRACE;

    // the addresses of the settings first, then those of the pairing, then those found on the local network
    DRNUTILS::CDeviceCredentials credentials( m_credentials );
    hostOverride.Clear();
    CORE::CString::StringVector endpoints;
    for ( size_t i=0; i<m_settings.addresses.size(); ++i )
    {
        if ( 0 == i )
            hostOverride = m_settings.addresses[ i ];
        else
            AddUnique( endpoints, TcpEndpointOf( m_settings.addresses[ i ] ) );
    }
    for ( size_t i=0; i<m_credentials.sessionEndpoints.size(); ++i )
        AddUnique( endpoints, m_credentials.sessionEndpoints[ i ] );
    for ( size_t i=0; i<m_foundEndpoints.size(); ++i )
        AddUnique( endpoints, m_foundEndpoints[ i ] );
    if ( endpoints.empty() && !hostOverride.IsNULLOrEmpty() )
        endpoints.push_back( TcpEndpointOf( hostOverride ) );
    credentials.sessionEndpoints = endpoints;
    return credentials;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CRemoteServiceConnectionSettings
CFleetHubLink::MakeConnectionSettings( void ) const
{GUCEF_TRACE;

    DRNUTILS::CRemoteServiceConnectionSettings settings;
    settings.clientKind = ClientKind;
    settings.clientVersion = m_agentVersion;
    settings.reconnectBaseMs = m_settings.reconnectBaseMs;
    settings.reconnectMaxMs = m_settings.reconnectMaxMs;
    if ( settings.reconnectFirstMaxMs > settings.reconnectMaxMs )
        settings.reconnectFirstMaxMs = settings.reconnectMaxMs;
    settings.autoReconnect = true;
    settings.plan = m_settings.plan;
    settings.lanDiscovery = false;      // the link looks on the local network itself, in the background
    // asked for in the HELLO, so a hub with fleet support offers gucef.patch; one without it is connected all the same
    settings.optionalContracts.push_back( CFleetContract::ContractName );
    return settings;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::BeginConnect( UInt64 nowMs )
{GUCEF_TRACE;

    EndConnection( false, 0 );
    m_waitForAttempt = false;

    CORE::CString hostOverride;
    DRNUTILS::CDeviceCredentials credentials = MakeConnectCredentials( hostOverride );
    if ( credentials.sessionEndpoints.empty() )
    {
        credentials.Wipe();
        if ( m_settings.discovery.Equals( "mdns", false ) )
        {
            SetState( LINKSTATE_DISCOVERING, "no endpoint of the hub is known: looking on the local network" );
            StartDiscovery( nowMs );
        }
        else
        {
            SetError( "no endpoint of the hub is known: the settings name no address and the pairing gave none" );
            SetState( LINKSTATE_RECONNECTING, GetLastError() );
        }
        m_waitForAttempt = true;
        m_nextAttemptMs = nowMs + m_settings.reconnectMaxMs;
        return;
    }

    DRNUTILS::CRemoteServiceConnectionSettings settings = MakeConnectionSettings();
    settings.hostOverride = hostOverride;
    m_connection = GUCEF_NEW DRNUTILS::CRemoteServiceConnection( m_pulse, settings );

    // offered before the first RPC session starts: its HELLO offers gucef.patch.Node to the hub
    if ( !m_shareOnly && !m_connection->RegisterService( m_contract, CFleetContract::NodeServiceName, &m_nodeService, COMCORE::RPC_EXECUTION_CALLING_THREAD ) )
    {
        credentials.Wipe();
        GUCEF_DELETE m_connection;
        m_connection = GUCEF_NULL;
        SetError( "the node service cannot be offered on the connection" );
        SetState( LINKSTATE_RECONNECTING, GetLastError() );
        m_waitForAttempt = true;
        m_nextAttemptMs = nowMs + m_settings.reconnectMaxMs;
        return;
    }
    // a renewed token or changed endpoints are kept for the next start
    m_connection->SetCredentialStore( m_store, m_settings.credentials );
    {
        MT::CScopeMutex lock( m_lock );
        ++m_connectionStarts;
    }
    CORE::CString error;
    const bool started = m_connection->StartConnect( credentials, error );
    credentials.Wipe();
    if ( !started )
    {
        EndConnection( false, 0 );
        SetError( "the link to the hub cannot start: " + error );
        SetState( LINKSTATE_RECONNECTING, GetLastError() );
        m_waitForAttempt = true;
        m_nextAttemptMs = nowMs + m_settings.reconnectMaxMs;
        return;
    }
    SetState( LINKSTATE_CONNECTING, CORE::CString::Empty );
    NotifyObservers( ConnectionStartedEvent );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::EndConnection( bool goodbye, UInt32 timeoutMs )
{GUCEF_TRACE;

    m_nodeLink.SetEndpoint( COMCORE::CRpcEndpointPtr() );
    if ( GUCEF_NULL == m_connection )
        return;
    // what works over the session of the connection lets go of it first
    NotifyObservers( ConnectionEndingEvent );
    if ( goodbye && DRNUTILS::REMOTECONNECTION_CONNECTED == m_connection->GetState() && timeoutMs > 0 )
        m_connection->Close( true, timeoutMs );
    else
        m_connection->Close( false, 0 );
    m_connection->UnregisterAllServices();
    GUCEF_DELETE m_connection;
    m_connection = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::StartDiscovery( UInt64 nowMs )
{GUCEF_TRACE;

    if ( m_discovering || !m_settings.discovery.Equals( "mdns", false ) )
        return;
    if ( 0 != m_lastDiscoveryMs && nowMs - m_lastDiscoveryMs < m_settings.discoveryIntervalMs )
        return;
    m_lastDiscoveryMs = nowMs;
    COM::CComGlobal::Instance();    // the discovery clients are registered by gucefCOM
    m_discovery = COMCORE::CServiceFinder::FindOnceAsync( MakeFinderSettings( m_settings, m_credentials.serverStaticKeyHex, m_credentials.serviceId ) );
    m_discovering = true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::CollectDiscovery( UInt64 nowMs )
{GUCEF_TRACE;

    if ( !m_discovering || !m_discovery.IsReady() )
        return;
    m_discovering = false;
    COMCORE::CServiceFinder::TServiceCandidateVector candidates;
    bool found = false;
    if ( !COMCORE::CServiceFinder::GetFindOnceResult( m_discovery, candidates, found ) || candidates.empty() )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubLink: the hub was not found on the local network" );
        return;
    }
    DRNUTILS::CDeviceCredentials holder;
    holder.sessionEndpoints = m_foundEndpoints;
    const UInt32 added = DRNUTILS::CRemoteServiceConnection::AddCandidateEndpoints( holder, candidates );
    if ( 0 == added )
        return;
    m_foundEndpoints = holder.sessionEndpoints;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubLink: found the hub on the local network, " << added << " endpoints more to try" );

    // a connection that does not reach the hub tries again with what was found
    if ( m_paired && ( GUCEF_NULL == m_connection || DRNUTILS::REMOTECONNECTION_CONNECTED != m_connection->GetState() ) &&
         LINKSTATE_REFUSED != GetState() )
    {
        BeginConnect( nowMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::UpdateConnection( UInt64 nowMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_connection )
    {
        if ( m_waitForAttempt && nowMs < m_nextAttemptMs )
            return;
        // after a refusal the device may have been paired again meanwhile
        if ( TryLoadCredentials() )
            BeginConnect( nowMs );
        return;
    }

    switch ( m_connection->GetState() )
    {
        case DRNUTILS::REMOTECONNECTION_FAILED:
        {
            // permanent: the hub refused the device (revoked, banned, another key or policy, a token not accepted)
            const CORE::CString why = m_connection->GetLastError();
            EndConnection( false, 0 );
            {
                MT::CScopeMutex lock( m_lock );
                ++m_refusals;
            }
            SetError( "the hub refused the device: " + why );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetHubLink: " << GetLastError() << "; trying again in " << ( m_settings.refusedRetryMs / 1000 ) <<
                               " seconds, the targets follow their own policies meanwhile" );
            m_waitForAttempt = true;
            m_nextAttemptMs = nowMs + m_settings.refusedRetryMs;
            SetState( LINKSTATE_REFUSED, GetLastError() );
            return;
        }
        case DRNUTILS::REMOTECONNECTION_CONNECTED:
        {
            // a new RPC session (case B or D) is a new endpoint: the node link follows it and announces again
            if ( !m_shareOnly )
            {
                COMCORE::CRpcEndpointPtr endpoint = m_connection->GetEndpoint( 0 );
                if ( endpoint.GetPointerAlways() != m_nodeLink.GetEndpoint().GetPointerAlways() )
                    m_nodeLink.SetEndpoint( endpoint );
            }
            break;
        }
        case DRNUTILS::REMOTECONNECTION_RECONNECTING:
        {
            if ( !m_connection->GetLastError().IsNULLOrEmpty() )
                SetError( m_connection->GetLastError() );
            StartDiscovery( nowMs );
            break;
        }
        default:
        {
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::DeriveState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_connection )
        return;     // unpaired, discovering, refused or waiting: set where it happened
    switch ( m_connection->GetState() )
    {
        case DRNUTILS::REMOTECONNECTION_CONNECTED:
        {
            if ( m_shareOnly )
            {
                SetState( LINKSTATE_LINKED, CORE::CString::Empty );
                break;
            }
            switch ( m_nodeLink.GetState() )
            {
                case CFleetNodeLink::STATE_LINKED: SetState( LINKSTATE_LINKED, CORE::CString::Empty ); break;
                case CFleetNodeLink::STATE_UNSUPPORTED: SetState( LINKSTATE_UNSUPPORTED, m_nodeLink.GetLastOutcome() ); break;
                default: SetState( LINKSTATE_ANNOUNCING, CORE::CString::Empty ); break;
            }
            break;
        }
        case DRNUTILS::REMOTECONNECTION_RECONNECTING:
        {
            SetState( LINKSTATE_RECONNECTING, m_connection->GetLastError() );
            break;
        }
        default:
        {
            if ( LINKSTATE_RECONNECTING != GetState() )
                SetState( LINKSTATE_CONNECTING, CORE::CString::Empty );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::Update( UInt64 nowMs )
{GUCEF_TRACE;

    if ( !m_running )
        return;
    CollectDiscovery( nowMs );
    if ( !m_paired )
    {
        if ( nowMs >= m_nextCredentialsCheckMs )
        {
            m_nextCredentialsCheckMs = nowMs + m_credentialsCheckIntervalMs;
            if ( TryLoadCredentials() )
                BeginConnect( nowMs );
        }
        if ( !m_paired )
            SetState( LINKSTATE_UNPAIRED, GetLastError() );
    }
    else
    {
        UpdateConnection( nowMs );
    }
    if ( !m_shareOnly )
        m_nodeLink.Update( nowMs );
    DeriveState();
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetState( TLinkState state, const CORE::CString& why )
{GUCEF_TRACE;

    TLinkState previous;
    {
        MT::CScopeMutex lock( m_lock );
        previous = m_state;
        m_state = state;
        if ( LINKSTATE_LINKED == state )
            m_lastError.Clear();
    }
    if ( previous != state )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubLink: " << LinkStateToString( previous ) << " -> " << LinkStateToString( state ) <<
                   ( why.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + why ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::SetError( const CORE::CString& error )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_lastError = error;
}

/*-------------------------------------------------------------------------*/

CFleetHubLink::TLinkState
CFleetHubLink::GetState( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_state;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubLink::GetLastError( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastError;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::IsRunning( void ) const
{GUCEF_TRACE;

    return m_running;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::IsPaired( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_deviceId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubLink::GetDeviceId( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_deviceId;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubLink::GetHubKeyHex( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hubKeyHex;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubLink::GetConnectionStartCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_connectionStarts;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubLink::GetRefusalCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_refusals;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubLink::GetReconnectAttemptCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_connection ? m_connection->GetReconnectAttemptCount() : 0;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubLink::GetStatus( CORE::CDataNode& status ) const
{GUCEF_TRACE;

    status.SetAttribute( "enabled", m_settings.enabled );
    status.SetAttribute( "state", LinkStateToString( GetState() ) );
    status.SetAttribute( "paired", IsPaired() );
    status.SetAttribute( "deviceId", GetDeviceId() );
    const CORE::CString key = GetHubKeyHex();
    status.SetAttribute( "hubKeyFingerprint", key.IsNULLOrEmpty() ? CORE::CString::Empty : DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( key ) );
    status.SetAttribute( "lastError", GetLastError() );
    status.SetAttribute( "nodeLink", m_nodeLink.GetLastOutcome() );
    status.SetAttribute( "connectionStarts", GetConnectionStartCount() );
}

/*-------------------------------------------------------------------------*/

CFleetNodeLink&
CFleetHubLink::GetNodeLink( void )
{GUCEF_TRACE;

    return m_nodeLink;
}

/*-------------------------------------------------------------------------*/

const CFleetNodeService&
CFleetHubLink::GetNodeService( void ) const
{GUCEF_TRACE;

    return m_nodeService;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CRemoteServiceConnection*
CFleetHubLink::GetConnection( void ) const
{GUCEF_TRACE;

    return m_connection;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubLink::IsExpectedHub( const COMCORE::CRpcPrincipal& principal ) const
{GUCEF_TRACE;

    // the transport authenticated the peer by the key the pairing pinned; it must also be that key
    if ( !principal.isAuthenticated )
        return false;
    CORE::CVariant value;
    if ( !principal.attributes.TryGetValue( "drn.publicKey", value ) )
        return false;
    const CORE::CString peerKey = value.AsString();
    MT::CScopeMutex lock( m_lock );
    return !m_hubKeyHex.IsNULLOrEmpty() && m_hubKeyHex.Equals( peerKey, false );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetHubLink::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetHubLink";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
