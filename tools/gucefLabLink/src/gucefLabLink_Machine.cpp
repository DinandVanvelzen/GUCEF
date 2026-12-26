/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <unistd.h>
  #include <pwd.h>
  #include <sys/utsname.h>
#endif

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CDISCOVERYMANAGER_H
#include "gucefCOMCORE_CDiscoveryManager.h"
#define GUCEF_COMCORE_CDISCOVERYMANAGER_H
#endif /* GUCEF_COMCORE_CDISCOVERYMANAGER_H ? */

#ifndef GUCEF_COMCORE_CIDISCOVERYCLIENT_H
#include "gucefCOMCORE_CIDiscoveryClient.h"
#define GUCEF_COMCORE_CIDISCOVERYCLIENT_H
#endif /* GUCEF_COMCORE_CIDISCOVERYCLIENT_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_COMCORE_CRPCENDPOINT_H
#endif /* GUCEF_COMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#include "gucefCOMCORE_CRpcContractRegistry.h"
#define GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#endif /* GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H ? */

#ifndef GUCEF_COMCORE_CRPCCALLRESULT_H
#include "gucefCOMCORE_CRpcCallResult.h"
#define GUCEF_COMCORE_CRPCCALLRESULT_H
#endif /* GUCEF_COMCORE_CRPCCALLRESULT_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNRPCTRANSPORT_H
#include "gucefDRN_CDRNRpcTransport.h"
#define GUCEF_DRN_CDRNRPCTRANSPORT_H
#endif /* GUCEF_DRN_CDRNRPCTRANSPORT_H ? */

#ifndef GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#include "gucefDRN_CDRNTokenAuthenticator.h"
#define GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#include "gucefLabLink_Cluster.h"
#include "gucefLabLink_Machine.h"
#include "gucefLabLink_Probes.h"
#include "gucefLabLink_Reporter.h"
#include "gucefLabLink_PatchEnroller.h"
#include "gucefLabLink_GrantHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 LinkTimeoutInMs = 15000;
static const UInt32 CallTimeoutInMs = 90000;
static const UInt32 JoinTimeoutInMs = 45 * 60 * 1000;
static const char* ProfileMarker = "# gucef-lab";
static const UInt64 CiUnsupportedRetryInMs = 3600 * 1000;
static const UInt64 EnrollUnsupportedRetryInMs = 3600 * 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt64
NowInMs( void )
{GUCEF_TRACE;

    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

/*-------------------------------------------------------------------------*/

static TLinkWaitPump g_linkWaitPump = GUCEF_NULL;
static void* g_linkWaitPumpData = GUCEF_NULL;

/*-------------------------------------------------------------------------*/

void
SetLinkWaitPump( TLinkWaitPump pump, void* userData )
{GUCEF_TRACE;

    g_linkWaitPump = pump;
    g_linkWaitPumpData = userData;
}

/*-------------------------------------------------------------------------*/

/** One pulse of the application, and of the node when it has a pulse generator of its own */
static void
PumpOnce( DRN::CDRNNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_linkWaitPump )
        g_linkWaitPump( g_linkWaitPumpData );
    CORE::PulseGeneratorPtr global = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    global->ForceDirectPulse();
    if ( GUCEF_NULL != node )
    {
        CORE::PulseGeneratorPtr own = node->GetPulseGenerator();
        if ( !own.IsNULL() && own.GetPointerAlways() != global.GetPointerAlways() )
            own->ForceDirectPulse();
    }
    MT::ThreadDelay( 1 );
}

/*-------------------------------------------------------------------------*/

/** A link to one endpoint of the cluster, with an RPC client for its contract; closed by its destructor */
class CRpcLink
{
    public:

    CRpcLink( void ) : m_node( GUCEF_NULL ), m_session( GUCEF_NULL ), m_registry(), m_endpoint() {}

    ~CRpcLink() { Close(); }

    bool Open( const CORE::CString& nodeName, const CORE::CString& address, UInt16 port, const CORE::CString& pinnedKey,
               const CORE::CString& sessionName, const DRN::CDRNAuthSettings& credentials, const COMCORE::CRpcContractPtr& contract,
               CORE::CString& problem )
    {
        DRN::CDRNNodeSettings nodeSettings;
        nodeSettings.serviceName = "gucef-lab";
        nodeSettings.securityPolicy.requireEncryption = true;
        nodeSettings.auth = credentials;
        m_node = GUCEF_NEW DRN::CDRNNode();
        if ( !m_node->SetSettings( nodeSettings ) || !m_node->Start() )
        {
            problem = "the DRN node cannot start (is codecspluginMONOCYPHER there?)";
            return false;
        }

        DRN::CDRNEndpoint endpoint( "tcp://" + address + ":" + CORE::ToString( port ) );
        if ( !pinnedKey.IsNULLOrEmpty() )
            endpoint.GetParams().Set( "key", CORE::CVariant( pinnedKey ) );
        DRN::CDRNSessionSettings joinSettings;
        joinSettings.sessionName = sessionName;
        m_session = m_node->CreateSession();
        if ( GUCEF_NULL == m_session || !m_session->Join( DRN::CDRNEndpointList( endpoint ), joinSettings, &credentials ) )
        {
            problem = "cannot start to link to " + endpoint.ToString();
            return false;
        }
        const UInt64 deadline = NowInMs() + LinkTimeoutInMs;
        while ( !IsActive() && NowInMs() < deadline )
            PumpOnce( m_node );
        if ( !IsActive() )
        {
            problem = "the cluster at " + address + ":" + CORE::ToString( port ) + " did not take the link: not reachable, or it refused the token or the address";
            return false;
        }

        UInt32 hostPeerId = 0;
        {
            MT::CScopeMutex lock( m_node->GetLock() );
            hostPeerId = m_session->GetSequencerPeerId();
        }
        CORE::CTSharedPtr< DRN::CDRNRpcTransport, MT::CMutex > drnTransport( GUCEF_NEW DRN::CDRNRpcTransport( *m_session, hostPeerId ) );
        COMCORE::CIRpcTransportPtr transport;
        transport = drnTransport;
        m_registry.Register( contract, COMCORE::CRpcContractRegistry::CONTRACTSOURCE_FILE );
        COMCORE::CRpcEndpointSettings settings;
        settings.nodeName = nodeName;
        settings.contractRegistry = &m_registry;
        settings.requireSecureTransport = true;
        m_endpoint = COMCORE::CRpcEndpoint::Create( m_node->GetPulseGenerator(), settings );
        m_endpoint->AddWantedContract( contract->GetName(), 1 );
        if ( !transport->Connect( CORE::CUri() ) || !m_endpoint->Start( transport, true ) )
        {
            problem = "the RPC session with the cluster cannot start";
            return false;
        }
        while ( !m_endpoint->IsContractBound( contract->GetName(), 1 ) && NowInMs() < deadline + LinkTimeoutInMs )
            PumpOnce( m_node );
        if ( !m_endpoint->IsContractBound( contract->GetName(), 1 ) )
        {
            problem = "the cluster does not offer " + contract->GetName();
            return false;
        }
        return true;
    }

    COMCORE::CRpcMessage NewRequest( const char* path )
    {
        COMCORE::CRpcMethodRef ref;
        COMCORE::CRpcStatus status;
        m_endpoint->ResolveMethod( path, ref, status );
        return m_endpoint->NewRequest( ref );
    }

    /** @param code    when given: the status of the answer, RPC_STATUS_DEADLINE_EXCEEDED when there was none */
    bool Call( const char* path, const COMCORE::CRpcMessage& request, COMCORE::CRpcMessage& response, CORE::CString& problem,
               COMCORE::TRpcStatusCode* code = GUCEF_NULL )
    {
        if ( GUCEF_NULL != code )
            *code = COMCORE::RPC_STATUS_DEADLINE_EXCEEDED;
        CORE::CFutureResult future = m_endpoint->CallAsync( path, request );
        const UInt64 deadline = NowInMs() + CallTimeoutInMs;
        while ( !future.IsReady() && NowInMs() < deadline )
            PumpOnce( m_node );
        COMCORE::CRpcCallResult result;
        if ( !future.IsReady() || !COMCORE::CRpcEndpoint::TryGetCallResult( future, result ) )
        {
            problem = CORE::CString( path ) + " was not answered";
            return false;
        }
        if ( GUCEF_NULL != code )
            *code = result.status.code;
        if ( !result.status.IsOk() )
        {
            problem = CORE::CString( path ) + ": " + result.status.ToString();
            return false;
        }
        response = result.response;
        return true;
    }

    void Close( void )
    {
        if ( !m_endpoint.IsNULL() )
        {
            m_endpoint->Close( false );
            for ( int i=0; i<20; ++i )
                PumpOnce( m_node );
            m_endpoint.Unlink();
        }
        if ( GUCEF_NULL != m_node )
        {
            if ( GUCEF_NULL != m_session )
            {
                m_session->Leave();
                for ( int i=0; i<20; ++i )
                    PumpOnce( m_node );
                m_node->DestroySession( m_session );
                m_session = GUCEF_NULL;
            }
            m_node->Stop();
            GUCEF_DELETE m_node;
            m_node = GUCEF_NULL;
        }
    }

    private:

    bool IsActive( void )
    {
        MT::CScopeMutex lock( m_node->GetLock() );
        return m_session->IsActive();
    }

    DRN::CDRNNode* m_node;
    DRN::CDRNSession* m_session;
    COMCORE::CRpcContractRegistry m_registry;
    COMCORE::CRpcEndpointPtr m_endpoint;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMachineRole::CMachineRole( const SSettings& settings, CStore& store )
    : CORE::CObserver()
    , m_settings( settings )
    , m_store( store )
    , m_identity()
    , m_secret()
    , m_sighting()
    , m_haveSighting( false )
    , m_nextVisitInMs( 0 )
    , m_lastAnswers()
    , m_lastOutcome()
    , m_discoveryClients()
    , m_claudeMissingReported( false )
    , m_reporter( GUCEF_NULL )
    , m_linkedSighting()
    , m_linked( false )
    , m_ciFiles( CORE::CombinePath( settings.mcpDir, "ci" ), settings.claudeUser )
    , m_ciUnsupportedUntilInMs( 0 )
    , m_ciOutcome()
    , m_grantFiles( settings.mcpDir, settings.claudeUser )
    , m_runnerUnsupportedUntilInMs( 0 )
    , m_llmUnsupportedUntilInMs( 0 )
    , m_runnerOutcome()
    , m_llmOutcome()
    , m_enroller( GUCEF_NULL )
    , m_enrollUnsupportedUntilInMs( 0 )
    , m_enrollOutcome()
    , m_enrollMissingReported( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMachineRole::~CMachineRole()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMachineRole::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEFLabLink::CMachineRole";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const SClusterAnswers& CMachineRole::GetLastAnswers( void ) const { return m_lastAnswers; }
const CORE::CString& CMachineRole::GetLastOutcome( void ) const { return m_lastOutcome; }
const CNodeReporter* CMachineRole::GetReporter( void ) const { return m_reporter; }
const CORE::CString& CMachineRole::GetCiOutcome( void ) const { return m_ciOutcome; }
const CORE::CString& CMachineRole::GetRunnerOutcome( void ) const { return m_runnerOutcome; }
const CORE::CString& CMachineRole::GetLlmOutcome( void ) const { return m_llmOutcome; }
const CORE::CString& CMachineRole::GetEnrollOutcome( void ) const { return m_enrollOutcome; }
const CPatchEnroller* CMachineRole::GetEnroller( void ) const { return m_enroller; }

/*-------------------------------------------------------------------------*/

bool
CMachineRole::Start( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_store.LoadIdentity( m_identity, problem ) )
        return false;
    CORE::CString noSecret;
    if ( !m_store.ReadSecret( m_secret, noSecret ) )
        m_secret.Clear();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Machine " << MachineName( m_settings ) << " (" << m_identity.machineId << ") looks for its cluster in " <<
                      m_settings.allowedRanges.Describe() << ( m_secret.IsNULLOrEmpty() ? CORE::CString( ", without the lab secret" ) : CORE::CString( ", with the lab secret" ) ) );

    COMCORE::CDiscoveryManager& manager = COMCORE::CComCoreGlobal::Instance()->GetDiscoveryManager();
    if ( !AddDiscoveryClients( m_settings, "gucef-lablink", m_discoveryClients ) )
    {
        problem = "no discovery is available";
        return false;
    }
    SubscribeTo( &manager );
    manager.Browse( ServiceType );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::Stop( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_reporter;
    m_reporter = GUCEF_NULL;
    GUCEF_DELETE m_enroller;
    m_enroller = GUCEF_NULL;
    COMCORE::CDiscoveryManager& manager = COMCORE::CComCoreGlobal::Instance()->GetDiscoveryManager();
    if ( !m_discoveryClients.empty() )
    {
        manager.StopBrowse( ServiceType );
        for ( size_t i=0; i<m_discoveryClients.size(); ++i )
            manager.UnregisterDiscoveryClient( m_discoveryClients[ i ] );
        m_discoveryClients.clear();
    }
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const bool found = COMCORE::CIDiscoveryClient::EntryDiscoveredEvent == eventId || COMCORE::CIDiscoveryClient::EntryUpdatedEvent == eventId;
    if ( !found || GUCEF_NULL == eventData )
        return;
    COMCORE::CIDiscoveryEntryPtr entry = *static_cast< COMCORE::CDiscoveryEntryEventData* >( eventData );
    if ( entry.IsNULL() || entry->GetServiceType() != ServiceType )
        return;

    COMCORE::CHostAddress host;
    entry->GetHost( host );
    SClusterSighting sighting;
    sighting.address = host.GetFirstAddressAsString();
    const CORE::CValueList& attributes = entry->GetAttributes();
    CORE::CValueList copy = attributes;
    CORE::CVariant value;
    if ( copy.TryGetValue( AttributeCluster, value ) ) sighting.name = value.AsString();
    if ( copy.TryGetValue( AttributeKey, value ) ) sighting.key = value.AsString();
    if ( copy.TryGetValue( AttributeLabPort, value ) ) sighting.labPort = (UInt16) CORE::StringToUInt32( value.AsString() );
    if ( copy.TryGetValue( AttributeAccessPort, value ) ) sighting.accessPort = (UInt16) CORE::StringToUInt32( value.AsString() );
    if ( sighting.address.IsNULLOrEmpty() || sighting.key.IsNULLOrEmpty() || 0 == sighting.labPort )
        return;
    if ( !m_settings.allowedRanges.Allows( sighting.address ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Cluster " << sighting.name << " at " << sighting.address << " is outside the allowed ranges" );
        return;
    }

    // a cluster that is seen anew, or at another address or with another key, is visited at once
    const bool changed = !m_haveSighting || m_sighting.address != sighting.address || m_sighting.key != sighting.key;
    m_sighting = sighting;
    m_haveSighting = true;
    if ( changed )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Found cluster " << sighting.name << " at " << sighting.address );
        m_nextVisitInMs = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::Update( void )
{GUCEF_TRACE;

    // the reports to the cluster: only to a cluster a visit has linked to, and it never waits
    if ( GUCEF_NULL != m_reporter )
    {
        if ( m_linked && m_reporter->WantsToConnect( NowInMs() ) )
        {
            CORE::CString token;
            if ( GetReportToken( m_linkedSighting, token ) )
                m_reporter->Connect( m_linkedSighting, m_secret, token );
        }
        m_reporter->Update();
    }
    UpdateEnrollment();

    if ( !m_haveSighting || NowInMs() < m_nextVisitInMs )
        return;
    const bool linked = Visit( m_sighting );
    m_nextVisitInMs = NowInMs() + 1000 * (UInt64) ( linked ? m_settings.refreshIntervalInSecs : m_settings.retryIntervalInSecs );
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::GetReportToken( const SClusterSighting& cluster, CORE::CString& token )
{GUCEF_TRACE;

    if ( !m_secret.IsNULLOrEmpty() )
    {
        token = DRN::CDRNTokenAuthenticator::IssueToken( DeriveTokenKey( m_secret ), LabSessionName, m_identity.machineId, RoleLab,
                                                         DRN::CDRNTokenAuthenticator::GetUnixTimeNow() + LabTokenLifetimeInSecs );
        return !token.IsNULLOrEmpty();
    }
    // the token of the approval is only used for the cluster that gave it
    if ( !m_identity.token.IsNULLOrEmpty() && m_identity.clusterKey == cluster.key )
    {
        token = m_identity.token;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::AskForAccess( const SClusterSighting& cluster, CORE::CString& token )
{GUCEF_TRACE;

    CORE::CString error;
    COMCORE::CRpcContractPtr contract = BuildAccessContract( error );
    DRN::CDRNAuthSettings anonymous;
    anonymous.authenticatorType = "anonymous";
    CRpcLink link;
    CORE::CString problem;
    if ( contract.IsNULL() || !link.Open( MachineName( m_settings ), cluster.address, cluster.accessPort, CORE::CString::Empty, AccessSessionName, anonymous, contract, problem ) )
    {
        m_lastOutcome = "cannot ask " + cluster.name + " for access: " + problem;
        return false;
    }
    COMCORE::CRpcMessage request = link.NewRequest( RequestAccessPath );
    request.SetString( 1, m_identity.machineId );
    request.SetString( 2, MachineName( m_settings ) );
    request.SetString( 3, OsName() );
    COMCORE::CRpcMessage response;
    if ( !link.Call( RequestAccessPath, request, response, problem ) )
    {
        m_lastOutcome = "asking " + cluster.name + " for access failed: " + problem;
        return false;
    }

    const CORE::CString state = response.GetString( 1 );
    if ( state == AccessApproved )
    {
        // the approval holds for the cluster whose lab endpoint has the key it names: the one that was found
        if ( response.GetString( 3 ) != cluster.key || response.GetString( 2 ).IsNULLOrEmpty() )
        {
            m_lastOutcome = "the approval of " + cluster.name + " is for another key than the cluster that was found: ignored";
            return false;
        }
        m_identity.token = response.GetString( 2 );
        m_identity.clusterKey = cluster.key;
        m_identity.cluster = cluster.name;
        if ( !m_store.SaveIdentity( m_identity, problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Approved by cluster " << cluster.name );
        token = m_identity.token;
        return true;
    }
    m_lastOutcome = state == AccessRefused ? "cluster " + cluster.name + " refused access"
                                           : "waiting for approval by cluster " + cluster.name + ": on it run gucefLabLink --approve " + MachineName( m_settings );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::GetToken( const SClusterSighting& cluster, CORE::CString& token )
{GUCEF_TRACE;

    if ( !m_secret.IsNULLOrEmpty() )
    {
        token = DRN::CDRNTokenAuthenticator::IssueToken( DeriveTokenKey( m_secret ), LabSessionName, m_identity.machineId, RoleLab,
                                                         DRN::CDRNTokenAuthenticator::GetUnixTimeNow() + LabTokenLifetimeInSecs );
        return !token.IsNULLOrEmpty();
    }
    if ( !m_identity.token.IsNULLOrEmpty() )
    {
        if ( m_identity.clusterKey == cluster.key )
        {
            token = m_identity.token;
            return true;
        }
        m_lastOutcome = "cluster " + cluster.name + " at " + cluster.address + " has another key than the cluster that approved this machine: not used";
        return false;
    }
    if ( 0 == cluster.accessPort )
    {
        m_lastOutcome = "cluster " + cluster.name + " takes no access requests and this machine has no lab secret";
        return false;
    }
    return AskForAccess( cluster, token );
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::TalkToLab( const SClusterSighting& cluster, const CORE::CString& token, SClusterAnswers& answers )
{GUCEF_TRACE;

    CORE::CString error;
    COMCORE::CRpcContractPtr contract = BuildLabContract( error );
    DRN::CDRNAuthSettings credentials;
    credentials.authenticatorType = "token";
    credentials.SetSetting( "token", CORE::CVariant( token ) );
    CRpcLink link;
    CORE::CString problem;
    // the link only comes up with the cluster that has the key of the discovery entry
    if ( contract.IsNULL() || !link.Open( MachineName( m_settings ), cluster.address, cluster.labPort, cluster.key, LabSessionName, credentials, contract, problem ) )
    {
        m_lastOutcome = problem;
        return false;
    }

    COMCORE::CRpcMessage response;
    if ( !link.Call( HelloPath, link.NewRequest( HelloPath ), response, problem ) )
    {
        m_lastOutcome = problem;
        return false;
    }
    // with the lab secret the cluster proves it has it too, over the key of this link
    if ( !m_secret.IsNULLOrEmpty() && !EqualInConstantTime( response.GetString( 3 ), MakeClusterProof( m_secret, cluster.key ) ) )
    {
        m_lastOutcome = "the cluster at " + cluster.address + " does not prove it has the lab secret: not used";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: " << m_lastOutcome );
        return false;
    }
    answers.cluster = response.GetString( 1 );
    answers.k3sVersion = response.GetString( 2 );

    if ( !link.Call( ClientConfigPath, link.NewRequest( ClientConfigPath ), response, problem ) )
    {
        m_lastOutcome = problem;
        return false;
    }
    answers.caCertificate = response.GetString( 1 );
    answers.mcpToken = response.GetString( 2 );
    for ( UInt32 i=0; i<response.GetCount( 3 ); ++i )
    {
        CORE::CVariant node;
        if ( response.GetAt( 3, i, node ) )
            answers.nodes.push_back( node.AsString() );
    }

    // the CI configuration, for a machine with an approval; a cluster of an older minor answers that it does not know it
    if ( WantsCiConfig( token ) )
    {
        COMCORE::TRpcStatusCode code = COMCORE::RPC_STATUS_OK;
        CORE::CString ciProblem;
        answers.ciAsked = true;
        if ( link.Call( CiConfigPath, link.NewRequest( CiConfigPath ), response, ciProblem, &code ) )
        {
            answers.ciRegistry = response.GetString( 1 );
            answers.ciGatewayToken = response.GetString( 2 );
            answers.ciCaCertificate = response.GetString( 3 );
            answers.ciGatewayUrl = response.GetString( 4 );
        }
        answers.ciStatus = (Int32) code;
        answers.ciStatusText = ciProblem;
    }

    // the runner configuration and the LLM servers, also for a machine with an approval only
    if ( WantsRunnerConfig( token ) )
    {
        COMCORE::TRpcStatusCode code = COMCORE::RPC_STATUS_OK;
        CORE::CString runnerProblem;
        answers.runnerAsked = true;
        // the machine says what it is: the hub makes the labels of a runner from it
        COMCORE::CRpcMessage runnerRequest = link.NewRequest( RunnerConfigPath );
        runnerRequest.SetString( 1, OsName() );
        runnerRequest.SetString( 2, ArchName() );
        if ( link.Call( RunnerConfigPath, runnerRequest, response, runnerProblem, &code ) )
        {
            for ( UInt32 r=0; r<response.GetCount( 1 ); ++r )
            {
                const COMCORE::CRpcMessage* item = response.GetMessageAt( 1, r );
                if ( GUCEF_NULL == item )
                    continue;
                SRunnerEntry entry;
                entry.name = item->GetString( 1 );
                entry.url = item->GetString( 2 );
                entry.registrationToken = item->GetString( 3 );
                for ( UInt32 i=0; i<item->GetCount( 4 ); ++i )
                {
                    CORE::CVariant label;
                    if ( item->GetAt( 4, i, label ) )
                        entry.labels.push_back( label.AsString() );
                }
                entry.caCertificate = item->GetString( 5 );
                answers.runnerEntries.push_back( entry );
            }
        }
        answers.runnerStatus = (Int32) code;
        answers.runnerStatusText = runnerProblem;
    }
    if ( WantsLlmConfig( token ) )
    {
        COMCORE::TRpcStatusCode code = COMCORE::RPC_STATUS_OK;
        CORE::CString llmProblem;
        answers.llmAsked = true;
        if ( link.Call( LlmConfigPath, link.NewRequest( LlmConfigPath ), response, llmProblem, &code ) )
        {
            answers.llmEndpoints = response.GetString( 1 );
            answers.llmApiKey = response.GetString( 2 );
        }
        answers.llmStatus = (Int32) code;
        answers.llmStatusText = llmProblem;
    }

    const bool isNode = m_settings.nodeMarkerFile.IsNULLOrEmpty() || CORE::FileExists( m_settings.nodeMarkerFile );
    if ( m_settings.join && !isNode && !m_settings.joinScript.IsNULLOrEmpty() )
    {
        COMCORE::CRpcMessage request = link.NewRequest( JoinPath );
        request.SetString( 1, MachineName( m_settings ) );
        request.SetString( 2, OsName() );
        request.SetString( 3, ArchName() );
        request.SetBool( 4, m_settings.ephemeral );
        if ( link.Call( JoinPath, request, response, problem ) )
        {
            answers.joinGiven = true;
            answers.joinServer = response.GetString( 1 );
            answers.joinVersion = response.GetString( 2 );
            answers.joinToken = response.GetString( 3 );
            answers.joinEphemeral = response.GetBool( 4 );
        }
        else
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Joining is not possible now: " << problem );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::RunJoin( const SClusterAnswers& answers )
{GUCEF_TRACE;

    CORE::CProcess::TStringVector args;
    args.push_back( "--server" ); args.push_back( answers.joinServer );
    args.push_back( "--version" ); args.push_back( answers.joinVersion );
    args.push_back( "--token" ); args.push_back( answers.joinToken );
    if ( answers.joinEphemeral )
        args.push_back( "--ephemeral" );
    // join.sh installs the MCP service as the user that ran sudo
    CORE::CProcess::TStringMap environment;
    if ( !m_settings.claudeUser.IsNULLOrEmpty() )
        environment[ "SUDO_USER" ] = m_settings.claudeUser;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Joining cluster " << answers.cluster << " (k3s " << answers.joinVersion << ")" <<
                      ( answers.joinEphemeral ? " as an ephemeral node" : "" ) );
    std::string output;
    Int32 exitCode = -1;
    if ( !RunProgram( m_settings.joinScript, args, environment, JoinTimeoutInMs, output, exitCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: " << m_settings.joinScript << " cannot be run" );
        return;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_settings.joinScript << " ended with " << exitCode << ":\n" << output.c_str() );
    if ( 10 == exitCode )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: The machine needs a reboot (NVIDIA driver); joining continues after it" );
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::RunClaude( const CORE::CProcess::TStringVector& args, std::string& output )
{GUCEF_TRACE;

    Int32 exitCode = -1;
    CORE::CProcess::TStringVector all;
    CORE::CString exe = m_settings.claudeCommand;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    const bool asOtherUser = 0 == ::geteuid() && m_settings.claudeUser != "root";
    if ( exe.IsNULLOrEmpty() )
    {
        // where the claude of the user is: in its login shell, or where its installers put it (a PATH that only
        // ~/.bashrc sets, as with nvm, is not in a login shell)
        CORE::CProcess::TStringVector lookup;
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        const char* const loginShell = "zsh";           // the login shell of macOS; ~/.zprofile sets the PATH of the user
        #else
        const char* const loginShell = "bash";
        #endif
        if ( asOtherUser ) { lookup.push_back( "-u" ); lookup.push_back( m_settings.claudeUser ); lookup.push_back( "-H" ); lookup.push_back( loginShell ); }
        lookup.push_back( "-lc" );
        lookup.push_back( "command -v claude && exit 0; for f in \"$HOME/.local/bin/claude\" \"$HOME/.claude/local/claude\" \"$HOME/.npm-global/bin/claude\" "
                          "\"$HOME\"/.nvm/versions/node/*/bin/claude /usr/local/bin/claude /opt/homebrew/bin/claude /usr/bin/claude; do [ -x \"$f\" ] && { echo \"$f\"; exit 0; }; done; exit 1" );
        std::string found;
        if ( !RunProgram( asOtherUser ? "sudo" : loginShell, lookup, CORE::CProcess::TStringMap(), 30000, found, exitCode ) || 0 != exitCode )
        {
            output = ( "Claude Code (claude) is not installed for " + m_settings.claudeUser ).STL_String();
            return false;
        }
        exe = StripText( CORE::CString( found.c_str() ) );
        CORE::CString::StringVector lines = exe.ParseElements( '\n', false );
        if ( lines.empty() )
        {
            output = ( "Claude Code (claude) is not installed for " + m_settings.claudeUser ).STL_String();
            return false;
        }
        exe = StripText( lines.back() );
    }
    if ( asOtherUser )
    {
        all.push_back( "-u" ); all.push_back( m_settings.claudeUser ); all.push_back( "-H" ); all.push_back( exe );
        exe = "sudo";
    }
    #endif
    if ( exe.IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<args.size(); ++i )
        all.push_back( args[ i ] );
    return RunProgram( exe, all, CORE::CProcess::TStringMap(), 60000, output, exitCode ) && 0 == exitCode;
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::ConfigureClaude( const SClusterAnswers& answers )
{GUCEF_TRACE;

    if ( m_settings.claudeUser.IsNULLOrEmpty() )
        return;

    CORE::CString home = m_settings.claudeHome;
    Int32 uid = -1, gid = -1;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    struct passwd* user = ::getpwnam( m_settings.claudeUser.C_String() );
    if ( GUCEF_NULL != user )
    {
        if ( home.IsNULLOrEmpty() )
            home = user->pw_dir;
        uid = (Int32) user->pw_uid;
        gid = (Int32) user->pw_gid;
    }
    #endif
    if ( home.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The home of " << m_settings.claudeUser << " is not known" );
        return;
    }

    // the authority of the MCP services, for Node.js and so Claude Code
    const CORE::CString caDir = CORE::CombinePath( home, ".config/gucef-lab" );
    const CORE::CString caFile = CORE::CombinePath( caDir, "ca.crt" );
    if ( !answers.caCertificate.IsNULLOrEmpty() )
    {
        CORE::CreateDirs( caDir );
        CORE::WriteFileAtomically( caFile, answers.caCertificate.C_String(), ( answers.caCertificate.ByteSize() > 0 ? answers.caCertificate.ByteSize() - 1 : 0 ) );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        if ( uid >= 0 && 0 == ::geteuid() )
        {
            if ( 0 != ::chown( caDir.C_String(), (uid_t) uid, (gid_t) gid ) || 0 != ::chown( caFile.C_String(), (uid_t) uid, (gid_t) gid ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: cannot give " << caFile << " to " << m_settings.claudeUser );
        }
        #endif

        // NODE_EXTRA_CA_CERTS in the profile, read when the user logs in
        // the file the login shell of the user reads: zsh is the login shell of macOS and does not read ~/.profile
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        const CORE::CString profile = CORE::CombinePath( home, ".zprofile" );
        #else
        const CORE::CString profile = CORE::CombinePath( home, ".profile" );
        #endif
        const CORE::CString line = "export NODE_EXTRA_CA_CERTS=\"" + caFile + "\"  " + ProfileMarker;
        CORE::CDynamicBuffer content;
        CORE::CString text;
        if ( CORE::FileExists( profile ) && content.LoadContentFromFile( profile ) )
            text = ( 0 == content.GetDataSize() ? CORE::CString::Empty : CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ) );
        if ( text.HasSubstr( line ) < 0 )
        {
            CORE::CString::StringVector lines = text.ParseElements( '\n', true );
            CORE::CString updated;
            for ( size_t i=0; i<lines.size(); ++i )
            {
                if ( lines[ i ].HasSubstr( ProfileMarker ) >= 0 )
                    continue;
                if ( i + 1 < lines.size() || !lines[ i ].IsNULLOrEmpty() )
                    updated += lines[ i ] + "\n";
            }
            updated += line + "\n";
            const bool existed = CORE::FileExists( profile );
            CORE::WriteFileAtomically( profile, updated.C_String(), ( updated.ByteSize() > 0 ? updated.ByteSize() - 1 : 0 ) );
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
            if ( !existed && uid >= 0 && 0 == ::geteuid() && 0 != ::chown( profile.C_String(), (uid_t) uid, (gid_t) gid ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: cannot give " << profile << " to " << m_settings.claudeUser );
            #endif
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << profile << " sets NODE_EXTRA_CA_CERTS: new logins of " << m_settings.claudeUser << " trust the MCP services" );
        }
    }

    if ( answers.mcpToken.IsNULLOrEmpty() )
        return;

    // the registrations wanted: every node by its HTTPS endpoint, this machine's own service locally
    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;
    TStringMap wanted;
    for ( size_t i=0; i<answers.nodes.size(); ++i )
    {
        CORE::CString::StringVector parts = answers.nodes[ i ].ParseElements( ' ', false );
        if ( parts.size() < 2 )
            continue;
        if ( parts[ 0 ] == m_settings.localMcpNode )
            wanted[ "local-llm" ] = "http://127.0.0.1:8790/mcp";
        else
            wanted[ parts[ 0 ] + "-llm" ] = parts[ 1 ];
    }

    // what was registered: "name url token-hash" lines of the state directory
    UInt8 digest[ 32 ];
    DRN::CDRNCrypto::Sha256( answers.mcpToken.C_String(), ( answers.mcpToken.ByteSize() > 0 ? answers.mcpToken.ByteSize() - 1 : 0 ), digest );
    const CORE::CString tokenHash = CORE::ConvertBytesToLowerHexString( digest, 8 );
    const CORE::CString recordFile = m_store.GetPath( "claude-registrations" );
    TStringMap registered;
    CORE::CDynamicBuffer record;
    if ( CORE::FileExists( recordFile ) && record.LoadContentFromFile( recordFile ) )
    {
        CORE::CString::StringVector lines = ( 0 == record.GetDataSize() ? CORE::CString::Empty : CORE::CString( static_cast< const char* >( record.GetConstBufferPtr() ), record.GetDataSize() ) ).ParseElements( '\n', false );
        for ( size_t i=0; i<lines.size(); ++i )
        {
            CORE::CString::StringVector parts = lines[ i ].ParseElements( ' ', false );
            if ( parts.size() == 3 )
                registered[ parts[ 0 ] ] = parts[ 1 ] + " " + parts[ 2 ];
        }
    }

    CORE::CString newRecord;
    std::string output;
    for ( TStringMap::iterator i = wanted.begin(); i != wanted.end(); ++i )
    {
        const CORE::CString state = (*i).second + " " + tokenHash;
        if ( registered[ (*i).first ] != state )
        {
            CORE::CProcess::TStringVector remove;
            remove.push_back( "mcp" ); remove.push_back( "remove" ); remove.push_back( (*i).first ); remove.push_back( "--scope" ); remove.push_back( "user" );
            RunClaude( remove, output );
            CORE::CProcess::TStringVector add;
            add.push_back( "mcp" ); add.push_back( "add" ); add.push_back( "--transport" ); add.push_back( "http" ); add.push_back( (*i).first );
            add.push_back( (*i).second ); add.push_back( "--scope" ); add.push_back( "user" );
            add.push_back( "--header" ); add.push_back( "Authorization: Bearer " + answers.mcpToken );
            output.clear();
            if ( !RunClaude( add, output ) )
            {
                // without Claude Code there is nothing to register: said once, tried again at every visit
                if ( 0 == output.find( "Claude Code (claude) is not installed" ) )
                {
                    if ( !m_claudeMissingReported )
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << output.c_str() << ": the MCP services are registered once it is" );
                    m_claudeMissingReported = true;
                    break;
                }
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Registering " << (*i).first << " with Claude Code failed: " << output.c_str() );
                continue;
            }
            m_claudeMissingReported = false;
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Registered " << (*i).first << " (" << (*i).second << ") with Claude Code of " << m_settings.claudeUser );
        }
        newRecord += (*i).first + " " + state + "\n";
    }
    // nodes that are gone
    for ( TStringMap::iterator i = registered.begin(); i != registered.end(); ++i )
    {
        if ( wanted.find( (*i).first ) != wanted.end() || (*i).second.IsNULLOrEmpty() )
            continue;
        CORE::CProcess::TStringVector remove;
        remove.push_back( "mcp" ); remove.push_back( "remove" ); remove.push_back( (*i).first ); remove.push_back( "--scope" ); remove.push_back( "user" );
        RunClaude( remove, output );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Removed " << (*i).first << " from Claude Code of " << m_settings.claudeUser );
    }
    CORE::CString problem;
    if ( !CORE::WriteFileAtomically( recordFile, newRecord.C_String(), ( newRecord.ByteSize() > 0 ? newRecord.ByteSize() - 1 : 0 ) ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: cannot write " << recordFile );
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::AskEnrollment( const SClusterSighting& cluster, bool paired, const CORE::CString& fingerprint, CEnrollGrant& grant,
                             Int32& code, CORE::CString& problem )
{GUCEF_TRACE;

    code = (Int32) COMCORE::RPC_STATUS_UNAVAILABLE;

    // the token of the approval, whatever this machine links with otherwise: a token of the lab secret gets no code. A machine
    // that has none yet asks for access, so that its approval is one command on the hub
    CORE::CString token;
    if ( m_identity.token.IsNULLOrEmpty() || m_identity.clusterKey != cluster.key )
    {
        if ( 0 == cluster.accessPort )
        {
            problem = "the hub takes no access requests, and the update service is only enrolled for an approved machine";
            return false;
        }
        const CORE::CString outcome = m_lastOutcome;
        const bool approved = AskForAccess( cluster, token );
        problem = m_lastOutcome;
        m_lastOutcome = outcome;
        code = (Int32) COMCORE::RPC_STATUS_PERMISSION_DENIED;
        if ( !approved )
            return false;
    }
    else
        token = m_identity.token;
    return RequestEnrollment( cluster, token, paired, fingerprint, grant, code, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::RequestEnrollment( const SClusterSighting& cluster, const CORE::CString& token, bool paired, const CORE::CString& fingerprint,
                                 CEnrollGrant& grant, Int32& code, CORE::CString& problem )
{GUCEF_TRACE;

    code = (Int32) COMCORE::RPC_STATUS_UNAVAILABLE;
    CORE::CString error;
    COMCORE::CRpcContractPtr contract = BuildLabContract( error );
    DRN::CDRNAuthSettings credentials;
    credentials.authenticatorType = "token";
    credentials.SetSetting( "token", CORE::CVariant( token ) );
    CRpcLink link;
    if ( contract.IsNULL() || !link.Open( MachineName( m_settings ), cluster.address, cluster.labPort, cluster.key, LabSessionName, credentials, contract, problem ) )
        return false;

    COMCORE::CRpcMessage request = link.NewRequest( PatchEnrollmentPath );
    request.SetBool( 1, paired );
    request.SetString( 2, fingerprint );
    COMCORE::CRpcMessage response;
    COMCORE::TRpcStatusCode status = COMCORE::RPC_STATUS_OK;
    if ( !link.Call( PatchEnrollmentPath, request, response, problem, &status ) )
    {
        code = (Int32) status;
        return false;
    }
    code = (Int32) COMCORE::RPC_STATUS_OK;
    grant.state = response.GetString( 1 );
    grant.code = response.GetString( 2 );
    grant.hubKey = response.GetString( 3 );
    grant.pairingPort = (UInt16) response.GetUInt32( 4 );
    grant.sessionPort = (UInt16) response.GetUInt32( 5 );
    grant.seconds = response.GetUInt32( 6 );
    grant.deviceName = response.GetString( 7 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::UpdateEnrollment( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_enroller && m_settings.enroll.enabled )
        m_enroller = GUCEF_NEW CPatchEnroller( m_settings.enroll );
    if ( GUCEF_NULL == m_enroller )
        return;
    const UInt64 now = NowInMs();
    m_enroller->Poll( now );

    // a pairing that ended: the update service says by itself what went wrong, and never shows the code
    bool pairedNow = false;
    CORE::CString detail;
    if ( m_enroller->TakePairResult( pairedNow, detail ) )
    {
        if ( pairedNow )
        {
            m_enrollOutcome = "the update service is enrolled";
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The update service of this machine is paired with the hub: " << StripText( detail ) );
            // the running update service reads the section Hub of its settings (the address and the key) at its start
            if ( !m_enroller->StartRestart( now ) )
                m_enroller->ScheduleWait( now, 5 );     // looked at again soon: the status confirms it and the hub binds the device
        }
        else
        {
            m_enrollOutcome = "the update service could not be paired: " + StripText( detail );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_enrollOutcome );
            m_enroller->ScheduleRetry( now );
        }
        return;
    }
    bool restarted = false;
    if ( m_enroller->TakeRestartResult( restarted, detail ) )
    {
        if ( restarted )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The update service is restarted to read its pairing" );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The update service could not be restarted: " << StripText( detail ) << "; it reads its pairing at its next start" );
        }
        m_enroller->ScheduleWait( now, 5 );
        return;
    }
    if ( !m_linked || !m_enroller->IsDue( now ) || now < m_enrollUnsupportedUntilInMs )
        return;

    CORE::CString reason;
    if ( !m_enroller->IsServiceInstalled( reason ) )
    {
        m_enrollOutcome = reason;
        if ( !m_enrollMissingReported )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No enrollment of the update service: " << reason );
        m_enrollMissingReported = true;
        m_enroller->ScheduleCheck( now );
        return;
    }
    m_enrollMissingReported = false;

    // what the update service holds: the program answers on a thread of the pool, the next pulse goes on from there
    if ( !m_enroller->HasStatus() )
    {
        m_enroller->StartStatus( now );
        return;
    }

    CEnrollGrant grant;
    Int32 code = 0;
    CORE::CString problem;
    const SClusterSighting cluster = m_linkedSighting;
    if ( !AskEnrollment( cluster, m_enroller->IsPaired(), m_enroller->GetHubFingerprint(), grant, code, problem ) )
    {
        m_enrollOutcome = "no pairing code from the hub: " + problem;
        if ( (Int32) COMCORE::RPC_STATUS_UNIMPLEMENTED == code )
        {
            // a hub of the version before the enrollment: nothing is wrong, the update service is paired by hand there
            m_enrollUnsupportedUntilInMs = now + EnrollUnsupportedRetryInMs;
            m_enrollOutcome = "the hub does not enroll update services; asked again in an hour";
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Cluster " << cluster.name << " does not enroll update services; asked again in an hour" );
            m_enroller->ScheduleCheck( now );
        }
        else
        if ( (Int32) COMCORE::RPC_STATUS_PERMISSION_DENIED == code )
        {
            // waiting for the approval on the hub: nothing to do here until then
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_enrollOutcome );
            m_enroller->ScheduleWait( now, m_settings.retryIntervalInSecs < 60 ? 60 : m_settings.retryIntervalInSecs );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_enrollOutcome );
            m_enroller->ScheduleRetry( now );
        }
        return;
    }

    if ( grant.state == CEnrollGrant::StateEnrolled )
    {
        m_enrollOutcome = "enrolled";
        m_enroller->ScheduleCheck( now );
    }
    else
    if ( grant.state == CEnrollGrant::StateCode )
    {
        m_enrollOutcome = "pairing the update service";
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The hub gave this machine a pairing code for its update service: pairing as " << grant.deviceName );
        if ( !m_enroller->StartPair( grant, cluster.address, now ) )
            m_enrollOutcome = "the update service cannot be paired now";
    }
    else
    if ( grant.state == CEnrollGrant::StateBusy || grant.state == CEnrollGrant::StateUnavailable )
    {
        m_enrollOutcome = "the hub asks to wait: " + grant.state;
        m_enroller->ScheduleWait( now, grant.seconds );
    }
    else
    {
        m_enrollOutcome = "the hub answered an enrollment state this machine does not know: " + grant.state;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_enrollOutcome );
        m_enroller->ScheduleRetry( now );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::WantsCiConfig( const CORE::CString& token ) const
{GUCEF_TRACE;

    // a token of the lab secret is made by this machine itself: the cluster gives it no CI configuration
    return m_settings.ci && m_secret.IsNULLOrEmpty() && !m_identity.token.IsNULLOrEmpty() && token == m_identity.token &&
           NowInMs() >= m_ciUnsupportedUntilInMs;
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::WantsRunnerConfig( const CORE::CString& token ) const
{GUCEF_TRACE;

    return m_settings.runner && m_secret.IsNULLOrEmpty() && !m_identity.token.IsNULLOrEmpty() && token == m_identity.token &&
           NowInMs() >= m_runnerUnsupportedUntilInMs;
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::WantsLlmConfig( const CORE::CString& token ) const
{GUCEF_TRACE;

    return m_settings.llm && m_secret.IsNULLOrEmpty() && !m_identity.token.IsNULLOrEmpty() && token == m_identity.token &&
           NowInMs() >= m_llmUnsupportedUntilInMs;
}

/*-------------------------------------------------------------------------*/

/** A gateway token as the cluster makes it: 64 hex digits */
static bool
IsGatewayToken( const CORE::CString& token )
{
    if ( 64 != token.Length() )
        return false;
    for ( UInt32 i=0; i<token.Length(); ++i )
    {
        const UInt32 c = token[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) || ( c >= 'A' && c <= 'F' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::ApplyCiConfig( const SClusterAnswers& answers )
{GUCEF_TRACE;

    if ( !m_settings.ci )
    {
        m_ciOutcome = "switched off";
        return;
    }
    if ( !answers.ciAsked )
    {
        if ( !m_secret.IsNULLOrEmpty() || m_identity.token.IsNULLOrEmpty() )
            m_ciOutcome = "not asked: only a machine with an approval gets the CI configuration";
        else
            m_ciOutcome = "not asked: the cluster does not hand out the CI configuration";
        return;
    }

    CORE::CString problem;
    switch ( (COMCORE::TRpcStatusCode) answers.ciStatus )
    {
        case COMCORE::RPC_STATUS_OK:
        {
            const CORE::CString registry = StripText( answers.ciRegistry );
            if ( registry.IsNULLOrEmpty() || '{' != registry[ 0 ] || !IsGatewayToken( StripText( answers.ciGatewayToken ) ) )
            {
                m_ciOutcome = "kept: the CI configuration of the cluster is not complete";
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The CI configuration of cluster " << answers.cluster << " is not complete: not used" );
                return;
            }
            bool changed = false;
            if ( !m_ciFiles.Write( answers.ciRegistry, answers.ciGatewayToken, answers.ciCaCertificate, changed, problem ) )
            {
                m_ciOutcome = "the CI files cannot be written: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_ciOutcome );
                return;
            }
            m_ciOutcome = changed ? "written" : "unchanged";
            if ( changed )
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The CI configuration of cluster " << answers.cluster << " (gateway " <<
                                  answers.ciGatewayUrl << ") is in " << m_ciFiles.GetDirectory() );
            return;
        }
        case COMCORE::RPC_STATUS_UNIMPLEMENTED:
        {
            // a cluster of the version before the CI configuration: nothing is wrong, the files stay as they are
            m_ciUnsupportedUntilInMs = NowInMs() + CiUnsupportedRetryInMs;
            m_ciOutcome = "kept: the cluster does not hand out the CI configuration";
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Cluster " << answers.cluster << " does not hand out the CI configuration; asked again in an hour" );
            return;
        }
        case COMCORE::RPC_STATUS_NOT_FOUND:
        case COMCORE::RPC_STATUS_PERMISSION_DENIED:
        {
            // no CI on the cluster, or none for this machine: what it had is no longer valid
            bool removed = false;
            if ( !m_ciFiles.Remove( removed, problem ) )
            {
                m_ciOutcome = "the CI files cannot be removed: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_ciOutcome );
                return;
            }
            m_ciOutcome = "removed: " + answers.ciStatusText;
            if ( removed )
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The CI files in " << m_ciFiles.GetDirectory() << " are removed: " << answers.ciStatusText );
            return;
        }
        default:
        {
            m_ciOutcome = "kept: " + answers.ciStatusText;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No CI configuration from cluster " << answers.cluster << " now: " << answers.ciStatusText );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::ApplyRunnerConfig( const SClusterAnswers& answers )
{GUCEF_TRACE;

    if ( !m_settings.runner )
    {
        m_runnerOutcome = "switched off";
        return;
    }
    if ( !answers.runnerAsked )
    {
        m_runnerOutcome = ( !m_secret.IsNULLOrEmpty() || m_identity.token.IsNULLOrEmpty() ) ?
                          "not asked: only a machine with an approval gets the runner configuration" :
                          "not asked: the cluster does not hand out the runner configuration";
        return;
    }
    CORE::CString problem;
    switch ( (COMCORE::TRpcStatusCode) answers.runnerStatus )
    {
        case COMCORE::RPC_STATUS_OK:
        {
            // a solution that is not complete is left out and the others are used
            GUCEF::vector< SRunnerEntry > usable;
            CORE::CString::StringSet seen;
            for ( size_t r=0; r<answers.runnerEntries.size(); ++r )
            {
                SRunnerEntry entry = answers.runnerEntries[ r ];
                entry.url = StripText( entry.url );
                entry.registrationToken = StripText( entry.registrationToken );
                bool labelsOk = !entry.labels.empty();
                for ( size_t i=0; i<entry.labels.size(); ++i )
                    labelsOk = labelsOk && CGrantHub::IsRunnerLabel( entry.labels[ i ] );
                if ( !CGrantHub::IsRunnerName( entry.name ) || !seen.insert( entry.name ).second || !CGrantHub::IsInstanceUrl( entry.url ) ||
                     !CGrantHub::IsRegistrationToken( entry.registrationToken ) || !labelsOk )
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: A runner configuration of cluster " << answers.cluster << " is not complete: not used" );
                    continue;
                }
                usable.push_back( entry );
            }
            if ( usable.empty() )
            {
                m_runnerOutcome = "kept: the runner configuration of the cluster is not complete";
                return;
            }
            bool changed = false;
            if ( !m_grantFiles.WriteRunners( usable, changed, problem ) )
            {
                m_runnerOutcome = "the runner files cannot be written: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_runnerOutcome );
                return;
            }
            m_runnerOutcome = changed ? "written" : "unchanged";
            if ( changed )
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The runner configuration of cluster " << answers.cluster << " (" << (UInt32) usable.size() <<
                                  " solution(s)) is in " << m_grantFiles.GetRunnerDirectory() );
            return;
        }
        case COMCORE::RPC_STATUS_UNIMPLEMENTED:
        {
            m_runnerUnsupportedUntilInMs = NowInMs() + CiUnsupportedRetryInMs;
            m_runnerOutcome = "kept: the cluster does not hand out the runner configuration";
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Cluster " << answers.cluster << " does not hand out the runner configuration; asked again in an hour" );
            return;
        }
        case COMCORE::RPC_STATUS_NOT_FOUND:
        case COMCORE::RPC_STATUS_PERMISSION_DENIED:
        {
            // none for this machine: what it had is no longer valid
            bool removed = false;
            if ( !m_grantFiles.RemoveRunners( removed, problem ) )
            {
                m_runnerOutcome = "the runner files cannot be removed: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_runnerOutcome );
                return;
            }
            m_runnerOutcome = "removed: " + answers.runnerStatusText;
            if ( removed )
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The runner files in " << m_grantFiles.GetRunnerDirectory() << " are removed: " << answers.runnerStatusText );
            return;
        }
        default:
        {
            m_runnerOutcome = "kept: " + answers.runnerStatusText;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No runner configuration from cluster " << answers.cluster << " now: " << answers.runnerStatusText );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMachineRole::ApplyLlmConfig( const SClusterAnswers& answers )
{GUCEF_TRACE;

    if ( !m_settings.llm )
    {
        m_llmOutcome = "switched off";
        return;
    }
    if ( !answers.llmAsked )
    {
        m_llmOutcome = ( !m_secret.IsNULLOrEmpty() || m_identity.token.IsNULLOrEmpty() ) ?
                       "not asked: only a machine with an approval gets the LLM servers" :
                       "not asked: the cluster does not hand out the LLM servers";
        return;
    }
    CORE::CString problem;
    switch ( (COMCORE::TRpcStatusCode) answers.llmStatus )
    {
        case COMCORE::RPC_STATUS_OK:
        {
            bool changed = false;
            const CORE::CString key = StripText( answers.llmApiKey );
            if ( StripText( answers.llmEndpoints ).IsNULLOrEmpty() )
            {
                m_llmOutcome = "kept: the LLM servers of the cluster are not complete";
                return;
            }
            if ( !m_grantFiles.WriteLlm( answers.llmEndpoints, key, changed, problem ) )
            {
                m_llmOutcome = "the LLM files cannot be written: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_llmOutcome );
                return;
            }
            m_llmOutcome = changed ? "written" : "unchanged";
            if ( changed )
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The LLM servers of cluster " << answers.cluster << " are in " << m_grantFiles.GetLlmDirectory() );
            return;
        }
        case COMCORE::RPC_STATUS_UNIMPLEMENTED:
        {
            m_llmUnsupportedUntilInMs = NowInMs() + CiUnsupportedRetryInMs;
            m_llmOutcome = "kept: the cluster does not hand out the LLM servers";
            return;
        }
        case COMCORE::RPC_STATUS_NOT_FOUND:
        case COMCORE::RPC_STATUS_PERMISSION_DENIED:
        {
            bool removed = false;
            if ( !m_grantFiles.RemoveLlm( removed, problem ) )
            {
                m_llmOutcome = "the LLM files cannot be removed: " + problem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_llmOutcome );
                return;
            }
            m_llmOutcome = "removed: " + answers.llmStatusText;
            return;
        }
        default:
        {
            m_llmOutcome = "kept: " + answers.llmStatusText;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CMachineRole::Visit( const SClusterSighting& cluster )
{GUCEF_TRACE;

    m_lastOutcome.Clear();
    if ( !m_settings.allowedRanges.Allows( cluster.address ) )
    {
        m_lastOutcome = "cluster " + cluster.name + " at " + cluster.address + " is outside the allowed ranges";
        return false;
    }
    if ( m_identity.machineId.IsNULLOrEmpty() )
    {
        CORE::CString problem;
        if ( !m_store.LoadIdentity( m_identity, problem ) )
        {
            m_lastOutcome = problem;
            return false;
        }
        if ( !m_store.ReadSecret( m_secret, problem ) )
            m_secret.Clear();
    }

    CORE::CString token;
    SClusterAnswers answers;
    if ( !GetToken( cluster, token ) || !TalkToLab( cluster, token, answers ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_lastOutcome );
        return false;
    }
    m_lastAnswers = answers;
    // the reports go to the cluster this visit proved; another cluster, or another key, closes the old link
    if ( m_linked && GUCEF_NULL != m_reporter && ( m_linkedSighting.address != cluster.address || m_linkedSighting.key != cluster.key || m_linkedSighting.labPort != cluster.labPort ) )
        m_reporter->Disconnect();
    m_linkedSighting = cluster;
    m_linked = true;
    if ( m_settings.report && GUCEF_NULL == m_reporter )
        m_reporter = GUCEF_NEW CNodeReporter( m_settings, m_identity );
    ConfigureClaude( answers );
    ApplyCiConfig( answers );
    ApplyRunnerConfig( answers );
    ApplyLlmConfig( answers );
    if ( answers.joinGiven )
        RunJoin( answers );
    m_lastOutcome = "linked to cluster " + answers.cluster;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Linked to cluster " << answers.cluster << " (k3s " << answers.k3sVersion << ", " <<
               (UInt32) answers.nodes.size() << " MCP services)" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
