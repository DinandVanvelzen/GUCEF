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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_AUTH_CFILECREDENTIALSTORE_H
#include "gucefAUTH_CFileCredentialStore.h"
#define GUCEF_AUTH_CFILECREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CFILECREDENTIALSTORE_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#include "gucefPRODMAN_CFleetCoordinator.h"
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#include "gucefPRODMAN_CFleetHubServiceHost.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H
#include "gucefPRODMAN_CReleaseShareProvider.h"
#define GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H
#endif /* GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CRELEASESHAREDECISION_H
#include "gucefPRODMAN_CReleaseShareDecision.h"
#define GUCEF_PRODMAN_CRELEASESHAREDECISION_H
#endif /* GUCEF_PRODMAN_CRELEASESHAREDECISION_H ? */

#include "gucefLabLink_CiRegistryFile.h"
#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_Registry.h"
#include "gucefLabLink_FleetRequests.h"
#include "gucefLabLink_FleetEnrollment.h"
#include "gucefLabLink_FleetHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetHub::ShareName = "releases";
const char* CFleetHub::OrdersFile = "orders.json";
const char* CFleetHub::ShareMountName = "gucefLabLink-fleet-releases";
const char* CFleetHub::ShareMountPoint = "fleet-releases";

/** Who acted, in the registry and the log, when an operator command of the command line did */
static const char* OperatorName = "gucefLabLink command line";

/** Requests carried out per look, so a flood of files cannot hold up the main loop */
static const UInt32 MaxRequestsPerLook = 16;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

static void
Fail( CORE::CDataNode& answer, const CORE::CString& error )
{GUCEF_TRACE;

    answer.SetAttribute( "ok", false );
    answer.SetAttribute( "error", error );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AddOrderResultToString( PRODMAN::TFleetAddOrderResult result )
{GUCEF_TRACE;

    switch ( result )
    {
        case PRODMAN::FLEETADDORDER_ACCEPTED: return "accepted";
        case PRODMAN::FLEETADDORDER_REFUSED_INVALID: return "refused: the order is not valid";
        case PRODMAN::FLEETADDORDER_REFUSED_DUPLICATE_ID: return "refused: an order with this id is held already";
        case PRODMAN::FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE: return "refused: an open order for this product, channel and sequence exists";
        case PRODMAN::FLEETADDORDER_REFUSED_EXPIRED: return "refused: the deadline has passed";
        default: return "refused";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHub::CFleetHub( const SSettings& settings, CStore& store, const CORE::PulseGeneratorPtr& pulseGenerator )
    : m_settings( settings )
    , m_store( store )
    , m_pulse( pulseGenerator )
    , m_keys( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_coordinator( GUCEF_NULL )
    , m_machineNames( GUCEF_NULL )
    , m_enrollment( settings.enroll.grant ? GUCEF_NEW CFleetEnrollment( settings, store ) : GUCEF_NULL )
    , m_coordinatorLock()
    , m_fleet( GUCEF_NULL )
    , m_shareDecision( GUCEF_NULL )
    , m_shareProvider( GUCEF_NULL )
    , m_stateMountName()
    , m_stateMountPoint()
    , m_savedOrders()
    , m_running( false )
    , m_shared( false )
    , m_shareMounted( false )
    , m_nextRequestsMs( 0 )
    , m_nextSaveMs( 0 )
    , m_nextStartMs( 0 )
    , m_nextSweepMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetHub::~CFleetHub()
{GUCEF_TRACE;

    Stop();
    GUCEF_DELETE m_enrollment;
    m_enrollment = GUCEF_NULL;
    GUCEF_DELETE m_keys;
    m_keys = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetHub::Enroll( COMCORE::CRpcServerCall& call, const CORE::CString& peerAddress )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_enrollment )
    {
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNIMPLEMENTED, "this hub does not enroll the update service of machines" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }
    return m_enrollment->Request( call, peerAddress );
}

/*-------------------------------------------------------------------------*/

CFleetEnrollment*
CFleetHub::GetEnrollment( void ) const
{GUCEF_TRACE;

    return m_enrollment;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::IsRunning( void ) const
{GUCEF_TRACE;

    return m_running;
}

/*-------------------------------------------------------------------------*/

UInt16
CFleetHub::GetSessionPort( void ) const
{GUCEF_TRACE;

    return m_running ? m_host->GetSessionPort() : 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CFleetHub::GetPairingPort( void ) const
{GUCEF_TRACE;

    return m_running ? m_host->GetPairingPort() : 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHub::GetKeyHex( void ) const
{GUCEF_TRACE;

    return m_running ? m_host->GetStaticPublicKeyHex() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHub::GetKeyFingerprint( void ) const
{GUCEF_TRACE;

    return m_running ? DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( m_host->GetStaticPublicKeyHex() ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::IsRepositoryShared( void ) const
{GUCEF_TRACE;

    return m_running && m_shared && m_host->IsShareServed( ShareName );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::GetShareCounters( UInt64& reads, UInt64& knownDigests ) const
{GUCEF_TRACE;

    reads = GUCEF_NULL != m_shareDecision ? m_shareDecision->GetReadCount() : 0;
    knownDigests = GUCEF_NULL != m_shareProvider ? m_shareProvider->GetKnownDigestCount() : 0;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CRemoteServiceHost*
CFleetHub::GetHost( void ) const
{GUCEF_TRACE;

    return m_running ? m_host : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::MountStateDir( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_stateMountName.IsNULLOrEmpty() )
        return true;
    if ( !m_store.MakeStateDir( "fleet", problem ) || !m_store.MakeStateDir( "fleet/devices", problem ) )
        return false;
    // one mount for every hub: a process can have several, as the tests do
    static UInt32 mountCounter = 0;
    ++mountCounter;
    const CORE::CString name = "gucefLabLinkFleet" + CORE::ToString( mountCounter );
    const CORE::CString mountPoint = "lablink-fleet-" + CORE::ToString( mountCounter );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_store.GetPath( "fleet" ), name, true, false, mountPoint ) )
    {
        problem = "the directory " + m_store.GetPath( "fleet" ) + " cannot be mounted";
        return false;
    }
    m_stateMountName = name;
    m_stateMountPoint = mountPoint;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::LoadOrders( CORE::CString& problem )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = m_stateMountPoint + "/" + OrdersFile;
    CORE::CDataNode document;
    switch ( PATCHER::CVfsDocumentFile::LoadNode( vfs, path, "json", document ) )
    {
        case PATCHER::CVfsDocumentFile::LOAD_MISSING:
        {
            return true;
        }
        case PATCHER::CVfsDocumentFile::LOAD_OK:
        {
            MT::CScopeMutex lock( m_coordinatorLock );
            if ( m_coordinator->Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
            {
                CFleetRequests::ToJson( document, m_savedOrders );
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The fleet knows " << m_coordinator->GetNodeCount() << " nodes and holds " <<
                                  m_coordinator->GetOrderCount() << " orders from before" );
                return true;
            }
            // what could be read is kept; the rest is in the file that is put aside below
            problem = "parts of the orders cannot be read";
            break;
        }
        default:
        {
            problem = "the orders cannot be read (is dstorepluginJSONPARSER there?)";
            break;
        }
    }
    // the file stays for the administrator, the hub starts with what it could read
    const CORE::CString aside = CORE::CString( "fleet/" ) + OrdersFile + ".unreadable";
    if ( m_store.MoveStateFile( CORE::CString( "fleet/" ) + OrdersFile, aside ) )
        problem += "; the file is kept as " + m_store.GetPath( aside.C_String() );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::SaveOrders( bool force )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_coordinator || m_stateMountPoint.IsNULLOrEmpty() )
        return;
    CORE::CDataNode document;
    {
        MT::CScopeMutex lock( m_coordinatorLock );
        if ( !m_coordinator->Serialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The state of the fleet cannot be made into a document" );
            return;
        }
    }
    CORE::CString json;
    if ( !CFleetRequests::ToJson( document, json ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The state of the fleet cannot be written as JSON (is dstorepluginJSONPARSER there?)" );
        return;
    }
    if ( !force && json == m_savedOrders )
        return;
    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( json.ByteSize() - 1, json.C_String() );
    if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( VFS::CVfsGlobal::Instance()->GetVfs(), m_stateMountPoint + "/" + OrdersFile, bytes ) )
    {
        // tried again at the next interval: m_savedOrders still differs
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The orders cannot be written to " << m_store.GetPath( "fleet" ) );
        return;
    }
    m_savedOrders = json;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::ShareRepository( CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString& directory = m_settings.patch.repositoryDir;
    if ( directory.IsNULLOrEmpty() )
        return true;
    if ( !CORE::DirExists( directory ) )
    {
        problem = "the repository " + directory + " is not a directory";
        return false;
    }
    if ( GUCEF_NULL == m_shareDecision )
        m_shareDecision = GUCEF_NEW PRODMAN::CReleaseShareDecision();

    // the repository is read through the VFS, from a mount of its own that is read only
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.AddRoot( directory, ShareMountName, false, false, ShareMountPoint ) )
    {
        problem = "the repository " + directory + " cannot be mounted in the VFS";
        return false;
    }
    m_shareMounted = true;
    m_shareProvider = GUCEF_NEW PRODMAN::CReleaseShareProvider( CORE::CString( ShareMountPoint ) );
    DRN::CIDRNResourceProviderPtr provider( m_shareProvider );
    CORE::CString::StringSet roles;
    roles.insert( PRODMAN::CFleetHubLink::FleetNodeRole );
    if ( !m_host->RegisterShare( ShareName, provider, roles, m_shareDecision, problem ) )
    {
        problem = "the repository cannot be shared: " + problem;
        return false;
    }
    m_shared = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_host )
    {
        m_host->Stop();
        if ( m_shared )
            m_host->UnregisterShare( ShareName );
    }
    m_shared = false;
    m_shareProvider = GUCEF_NULL;
    if ( m_shareMounted )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ShareMountName );
        m_shareMounted = false;
    }
    GUCEF_DELETE m_fleet;
    m_fleet = GUCEF_NULL;
    GUCEF_DELETE m_host;
    m_host = GUCEF_NULL;
    GUCEF_DELETE m_shareDecision;
    m_shareDecision = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_coordinatorLock );
        GUCEF_DELETE m_coordinator;
        m_coordinator = GUCEF_NULL;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !m_stateMountName.IsNULLOrEmpty() )
        vfs.UnmountArchiveByName( m_stateMountName );
    m_stateMountName.Clear();
    m_stateMountPoint.Clear();
    m_savedOrders.Clear();
    m_running = false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::Start( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_running )
        return true;
    m_nextStartMs = NowInMs() + m_settings.patch.retryStartMs;

    // the orders, the requests of the command line and their answers are JSON: without the codec the orders that are
    // kept would be taken for unreadable and put aside. Loaded from the directory of the program, as the CI registry does
    if ( !CCiRegistryFile::IsJsonCodecAvailable() )
    {
        problem = "the plugin dstorepluginJSONPARSER cannot be loaded: the orders and the requests of the fleet are JSON";
        return false;
    }

    if ( !MountStateDir( problem ) || !m_store.MakeStateDir( "fleet/keys", problem ) )
    {
        Release();
        return false;
    }
    if ( GUCEF_NULL == m_keys )
        m_keys = GUCEF_NEW AUTH::CFileCredentialStore( m_store.GetPath( "fleet/keys" ) );

    // the coordinator with what it knew before
    {
        MT::CScopeMutex lock( m_coordinatorLock );
        m_coordinator = GUCEF_NEW PRODMAN::CFleetCoordinator();
        m_coordinator->SetCommandRetryIntervalMs( m_settings.patch.commandRetryIntervalMs );
    }
    CORE::CString ordersProblem;
    if ( !LoadOrders( ordersProblem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: The orders of the fleet from before: " << ordersProblem );

    // the host: its own ports beside the lab endpoint, the endpoints the nodes are told, the announcement
    const SPatchSettings& patch = m_settings.patch;
    DRNUTILS::CRemoteServiceHostSettings hostSettings;
    hostSettings.serviceName = PRODMAN::CUpdateServiceSettings::DefaultHubService;
    hostSettings.drnSessionName = PRODMAN::CUpdateServiceSettings::DefaultHubSession;
    hostSettings.sessionPort = patch.port;
    hostSettings.pairingPort = patch.pairingPort;
    hostSettings.bindAddress = patch.listenAddress;
    hostSettings.plan.machinery = patch.machinery;
    hostSettings.allowedAddressRanges = m_settings.allowedRanges.GetTexts();       // the ranges of --allow, as on the lab endpoint
    const CORE::CString host = patch.host.IsNULLOrEmpty() ? m_settings.clusterName : patch.host;
    if ( !host.IsNULLOrEmpty() && 0 != patch.port )
        hostSettings.sessionEndpoints.push_back( "tcp://" + host + ":" + CORE::ToString( patch.port ) );
    if ( !host.IsNULLOrEmpty() && 0 != patch.pairingPort )
        hostSettings.pairingEndpoints.push_back( "tcp://" + host + ":" + CORE::ToString( patch.pairingPort ) );
    hostSettings.linkTimeoutMs = patch.linkTimeoutMs;
    hostSettings.echoIntervalMs = patch.echoIntervalMs;
    hostSettings.tickIntervalMs = patch.tickIntervalMs;
    hostSettings.drainSeconds = patch.drainSeconds;
    hostSettings.lanDiscovery = patch.lanDiscovery;
    hostSettings.lanDiscoveryAdvertiser.serviceType = PRODMAN::CUpdateServiceSettings::DefaultHubDiscoveryServiceType;
    hostSettings.lanDiscoveryAdvertiser.displayName = m_settings.clusterName;
    m_host = GUCEF_NEW DRNUTILS::CRemoteServiceHost( m_pulse, hostSettings );
    m_host->SetStateDirectory( m_store.GetPath( "fleet/devices" ) );
    m_host->SetCredentialStore( m_keys );

    // the fleet on it: the Fleet service for the role fleet-node, the dispatcher that pushes to the nodes
    m_fleet = GUCEF_NEW PRODMAN::CFleetHubServiceHost( *m_host, *m_coordinator, m_coordinatorLock );
    PRODMAN::CFleetHubServiceHost::SDispatcherTimes times;
    times.callTimeoutMs = patch.callTimeoutMs;
    times.busyRetryMs = patch.busyRetryMs;
    times.parkTimeoutMs = patch.parkTimeoutMs;
    times.bindWaitMs = patch.bindWaitMs;
    m_fleet->SetDispatcherTimes( times );
    m_fleet->SetPollIntervalSecs( patch.pollIntervalSecs );
    CORE::CString error;
    if ( !m_fleet->Attach( error ) )
    {
        problem = "the fleet cannot be served: " + error;
        Release();
        return false;
    }
    if ( !ShareRepository( problem ) )
    {
        Release();
        return false;
    }
    if ( !m_host->Start( error ) )
    {
        problem = "the patch endpoint cannot start: " + error;
        Release();
        return false;
    }
    m_running = true;
    m_nextSaveMs = NowInMs() + patch.saveIntervalMs;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The patch endpoint listens on port " << m_host->GetSessionPort() << " (pairing " <<
                      patch.pairingPort << ", key " << GetKeyFingerprint() << ")" << ( m_shared ? ", sharing the repository " + patch.repositoryDir : CORE::CString::Empty ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::Stop( void )
{GUCEF_TRACE;

    if ( m_running )
    {
        SaveOrders( true );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The patch endpoint stops" );
    }
    Release();
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::Update( void )
{GUCEF_TRACE;

    const UInt64 now = NowInMs();
    if ( !m_running && m_settings.patch.enabled && now >= m_nextStartMs )
    {
        CORE::CString problem;
        if ( !Start( problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The patch endpoint does not start, it is tried again in " <<
                               ( m_settings.patch.retryStartMs / 1000 ) << " seconds: " << problem );
    }
    if ( m_running )
        m_fleet->Pump( NowUtcMs() );
    if ( GUCEF_NULL != m_enrollment )
        m_enrollment->Update( now, m_running ? m_host : GUCEF_NULL, m_running ? m_fleet : GUCEF_NULL );

    // the commands of the command line are answered whether the endpoint runs or not
    if ( now >= m_nextRequestsMs )
    {
        m_nextRequestsMs = now + m_settings.patch.requestIntervalMs;
        HandleRequests();
    }
    if ( now >= m_nextSweepMs )
    {
        m_nextSweepMs = now + 60000;
        CFleetRequests::Sweep( m_store, 600 );
    }
    if ( m_running && now >= m_nextSaveMs )
    {
        m_nextSaveMs = now + m_settings.patch.saveIntervalMs;
        SaveOrders( false );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::HandleRequests( void )
{GUCEF_TRACE;

    CFleetRequests::TRequestVector requests;
    CFleetRequests::Take( m_store, MaxRequestsPerLook, requests );
    for ( size_t i=0; i<requests.size(); ++i )
    {
        CORE::CDataNode answer( "answer", GUCEF_DATATYPE_OBJECT );
        if ( requests[ i ].readable )
            HandleRequest( requests[ i ].document, answer );
        else
            Fail( answer, "the request is not a JSON document" );
        CORE::CString problem;
        if ( !CFleetRequests::Answer( m_store, requests[ i ].id, answer, problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The answer to the request " << requests[ i ].id << " cannot be written: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::HandleRequest( const CORE::CDataNode& request, CORE::CDataNode& answer )
{GUCEF_TRACE;

    answer.SetAttribute( "ok", true );
    const CORE::CString command = request.GetAttributeValueOrChildValueByName( "command" ).AsString( CORE::CString::Empty, true );
    const CORE::CString argument = request.GetAttributeValueOrChildValueByName( "argument" ).AsString( CORE::CString::Empty, true );
    if ( command == "nodes" )
    {
        CORE::CDataNode fleet;
        GetFleetDocument( fleet );
        fleet.SetName( "fleet" );
        answer.AddChild( fleet );
        return;
    }
    if ( !m_running )
    {
        Fail( answer, m_settings.patch.enabled ? "the patch endpoint of the hub does not run (see the log of the hub)" : "the patch endpoint of the hub is switched off (--no-patch)" );
        return;
    }
    if ( command == "pair" )
        OpenPairing( request, answer );
    else if ( command == "devices" )
        ListDevices( answer );
    else if ( command == "revoke" )
        Revoke( argument, answer );
    else if ( command == "order" )
        TakeOrder( request, request.GetAttributeValueOrChildValueByName( "dryRun" ).AsBool( false, true ), answer );
    else if ( command == "status" )
        OrderStatus( argument, answer );
    else if ( command == "halt" || command == "resume" || command == "cancel" )
        ControlOrder( command, argument, answer );
    else
        Fail( answer, "the hub does not know the command \"" + command + "\"" );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::OpenPairing( const CORE::CDataNode& request, CORE::CDataNode& answer )
{GUCEF_TRACE;

    const UInt32 seconds = request.GetAttributeValueOrChildValueByName( "seconds" ).AsUInt32( 0, true );
    CORE::CString windowId;
    CORE::CString code;
    UInt64 expiresUtcMs = 0;
    CORE::CString error;
    if ( !m_host->OpenPairingWindow( m_fleet->MakePairingWindowRequest( seconds ), DRNUTILS::CRemoteServiceHost::LocalAdmin, windowId, code, expiresUtcMs, error ) )
    {
        Fail( answer, "no pairing window: " + error );
        return;
    }
    // the code is the secret of the window: in the answer only, which is for the administrators, never in the log
    answer.SetAttribute( "code", code );
    answer.SetAttribute( "windowId", windowId );
    answer.SetAttribute( "expiresUtcMs", expiresUtcMs );
    answer.SetAttribute( "keyFingerprint", GetKeyFingerprint() );
    answer.SetValuesOfChildByName( "pairingEndpoints", m_host->GetPairingEndpoints() );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: A pairing window for a fleet node is open on port " << m_host->GetPairingPort() <<
                      " for " << ( ( expiresUtcMs > NowUtcMs() ? expiresUtcMs - NowUtcMs() : 0 ) / 1000 ) << " seconds, opened by the " << OperatorName );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::ListDevices( CORE::CDataNode& answer )
{GUCEF_TRACE;

    CORE::CDataNode devices;
    m_host->GetDevicesDocument( devices );
    answer.AddChild( devices );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::Revoke( const CORE::CString& who, CORE::CDataNode& answer )
{GUCEF_TRACE;

    DRNUTILS::CDeviceRegistry::TDeviceRecordVector records;
    m_host->GetDeviceRegistry().GetAll( records );
    CORE::CString::StringVector matches;
    for ( size_t i=0; i<records.size(); ++i )
    {
        if ( records[ i ].deviceId == who )
        {
            matches.clear();
            matches.push_back( records[ i ].deviceId );
            break;
        }
        if ( records[ i ].name == who )
            matches.push_back( records[ i ].deviceId );
    }
    if ( matches.empty() )
    {
        Fail( answer, "no device \"" + who + "\" paired with the hub (see --fleet-devices)" );
        return;
    }
    if ( matches.size() > 1 )
    {
        Fail( answer, CORE::ToString( (UInt32) matches.size() ) + " devices are called \"" + who + "\": revoke one by its device id (see --fleet-devices)" );
        return;
    }
    CORE::CString error;
    if ( !m_host->RevokeDevice( matches[ 0 ], "revoked on the hub", OperatorName, error ) )
    {
        Fail( answer, "the device cannot be revoked: " + error );
        return;
    }
    m_host->SaveRegistry();
    answer.SetAttribute( "deviceId", matches[ 0 ] );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The fleet device " << matches[ 0 ] << " is revoked by the " << OperatorName );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::OrderFromDocument( const CORE::CDataNode& document, UInt64 nowUtcMs, PRODMAN::CFleetOrder& order, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode filled( document );
    if ( filled.GetAttributeValueOrChildValueByName( "version" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
        filled.SetAttribute( "version", (UInt32) PRODMAN::CFleetOrder::CurrentVersion );
    filled.SetAttribute( "createdUtcMs", nowUtcMs );
    if ( filled.GetAttributeValueOrChildValueByName( "orderId" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
        filled.SetAttribute( "orderId", "order-" + CORE::ToString( nowUtcMs ) );
    const UInt64 deadlineMinutes = filled.GetAttributeValueOrChildValueByName( "deadlineMinutes" ).AsUInt64( 0, true );
    if ( deadlineMinutes > 0 )
        filled.SetAttribute( "deadlineUtcMs", nowUtcMs + deadlineMinutes * 60000 );
    if ( !order.Deserialize( filled, CORE::CDataNodeSerializableSettings() ) )
    {
        reason = "the order document has a version, kind, mode or strategy that is not known";
        return false;
    }
    return order.IsValid( reason );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::TakeOrder( const CORE::CDataNode& request, bool dryRun, CORE::CDataNode& answer )
{GUCEF_TRACE;

    const CORE::CDataNode* document = request.FindChild( "order" );
    PRODMAN::CFleetOrder order;
    CORE::CString reason;
    const UInt64 now = NowUtcMs();
    if ( GUCEF_NULL == document )
    {
        Fail( answer, "the request holds no order" );
        return;
    }
    if ( !OrderFromDocument( *document, now, order, reason ) )
    {
        Fail( answer, "the order is not valid: " + reason );
        return;
    }
    answer.SetAttribute( "orderId", order.orderId );
    if ( dryRun )
    {
        PRODMAN::CFleetOrderState preview;
        bool previewed = false;
        {
            MT::CScopeMutex lock( m_coordinatorLock );
            previewed = m_coordinator->PreviewOrder( order, now, preview, &reason );
        }
        if ( !previewed )
        {
            Fail( answer, "the order is not valid: " + reason );
            return;
        }
        CORE::CDataNode* node = answer.AddChild( "preview", GUCEF_DATATYPE_OBJECT );
        preview.Serialize( *node, CORE::CDataNodeSerializableSettings() );
        return;
    }
    const PRODMAN::TFleetAddOrderResult result = AddOrder( order, reason );
    answer.SetAttribute( "result", AddOrderResultToString( result ) );
    if ( PRODMAN::FLEETADDORDER_ACCEPTED != result )
    {
        Fail( answer, AddOrderResultToString( result ) + ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason ) );
        return;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The order " << order.orderId << " (" << PRODMAN::FleetOrderKindToString( order.kind ) << " " <<
                      order.product << " " << order.channel << " " << order.sequence << ", " << PRODMAN::FleetOrderModeToString( order.mode ) << ", " << PRODMAN::FleetOrderStrategyToString( order.strategy ) <<
                      ") is taken on from the " << OperatorName );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::OrderStatus( const CORE::CString& orderId, CORE::CDataNode& answer )
{GUCEF_TRACE;

    CORE::CDataNode* orders = answer.AddChild( "orders", GUCEF_DATATYPE_ARRAY );
    MT::CScopeMutex lock( m_coordinatorLock );
    CORE::CString::StringVector ids;
    if ( orderId.IsNULLOrEmpty() )
        m_coordinator->GetOrderIds( ids );
    else
        ids.push_back( orderId );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        PRODMAN::CFleetOrderState state;
        if ( !m_coordinator->GetOrderState( ids[ i ], state ) )
        {
            Fail( answer, "the hub holds no order \"" + ids[ i ] + "\"" );
            return;
        }
        state.Serialize( *orders->AddChild( "order", GUCEF_DATATYPE_OBJECT ), CORE::CDataNodeSerializableSettings() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::ControlOrder( const CORE::CString& command, const CORE::CString& orderId, CORE::CDataNode& answer )
{GUCEF_TRACE;

    PRODMAN::TFleetControlResult result = PRODMAN::FLEETCONTROL_UNKNOWN_ORDER;
    PRODMAN::CFleetOrderState state;
    {
        MT::CScopeMutex lock( m_coordinatorLock );
        const UInt64 now = NowUtcMs();
        if ( command == "halt" )
            result = m_coordinator->HaltOrder( orderId, now );
        else if ( command == "resume" )
            result = m_coordinator->ResumeOrder( orderId, now );
        else
            result = m_coordinator->CancelOrder( orderId, now );
        m_coordinator->GetOrderState( orderId, state );
    }
    switch ( result )
    {
        case PRODMAN::FLEETCONTROL_DONE:
        {
            answer.SetAttribute( "orderId", orderId );
            answer.SetAttribute( "status", PRODMAN::FleetOrderStatusToString( state.status ) );
            SaveOrders( true );
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The order " << orderId << ": " << command << " by the " << OperatorName );
            break;
        }
        case PRODMAN::FLEETCONTROL_NOT_ALLOWED:
        {
            Fail( answer, "the order \"" + orderId + "\" is " + PRODMAN::FleetOrderStatusToString( state.status ) + ": " + command + " is not possible" );
            break;
        }
        default:
        {
            Fail( answer, "the hub holds no order \"" + orderId + "\"" );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

PRODMAN::TFleetAddOrderResult
CFleetHub::AddOrder( const PRODMAN::CFleetOrder& order, CORE::CString& reason )
{GUCEF_TRACE;

    PRODMAN::TFleetAddOrderResult result = PRODMAN::FLEETADDORDER_REFUSED_INVALID;
    {
        MT::CScopeMutex lock( m_coordinatorLock );
        if ( GUCEF_NULL == m_coordinator )
        {
            reason = "the patch endpoint does not run";
            return result;
        }
        result = m_coordinator->AddOrder( order, NowUtcMs(), &reason );
    }
    // an order that was taken on survives a restart of the hub right after
    if ( PRODMAN::FLEETADDORDER_ACCEPTED == result )
        SaveOrders( true );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::GetOrderState( const CORE::CString& orderId, PRODMAN::CFleetOrderState& state ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_coordinatorLock );
    return GUCEF_NULL != m_coordinator && m_coordinator->GetOrderState( orderId, state );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::GetNodeInfo( const CORE::CString& machineId, PRODMAN::CFleetNodeInfo& node ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_coordinatorLock );
    return GUCEF_NULL != m_coordinator && m_coordinator->GetNodeInfo( machineId, node );
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::SetMachineNames( const CNodeRegistry* registry )
{GUCEF_TRACE;

    m_machineNames = registry;
}

/*-------------------------------------------------------------------------*/

void
CFleetHub::GetFleetDocument( CORE::CDataNode& fleet ) const
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings serializable;
    fleet.Clear();
    fleet.SetName( "fleet" );
    fleet.SetNodeType( GUCEF_DATATYPE_OBJECT );
    fleet.SetAttribute( "hub", m_settings.clusterName );
    fleet.SetAttribute( "hubTimeUtcMs", NowUtcMs() );
    fleet.SetAttribute( "served", m_running );
    fleet.SetAttribute( "sessionPort", (UInt32) GetSessionPort() );
    fleet.SetAttribute( "pairingPort", (UInt32) GetPairingPort() );
    fleet.SetAttribute( "keyFingerprint", GetKeyFingerprint() );
    fleet.SetAttribute( "repositoryShared", IsRepositoryShared() );
    CORE::CDataNode* nodes = fleet.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* orders = fleet.AddChild( "orders", GUCEF_DATATYPE_ARRAY );
    if ( !m_running )
        return;

    DRNUTILS::CDeviceRegistry::TDeviceRecordVector records;
    m_host->GetDeviceRegistry().GetAll( records );

    MT::CScopeMutex lock( m_coordinatorLock );
    CORE::CString::StringVector orderIds;
    m_coordinator->GetOrderIds( orderIds );
    GUCEF::vector< PRODMAN::CFleetOrderState > states( orderIds.size() );
    for ( size_t o=0; o<orderIds.size(); ++o )
    {
        m_coordinator->GetOrderState( orderIds[ o ], states[ o ] );
        states[ o ].Serialize( *orders->AddChild( "order", GUCEF_DATATYPE_OBJECT ), serializable );
    }

    // the paired devices, with what they announced: the device id is the machine id the node announces; a node that
    // announced without a device record of its own (it can only be a record that is gone) follows them
    CORE::CString::StringVector announcedIds;
    m_coordinator->GetNodeIds( announcedIds );
    CORE::CString::StringSet paired;
    for ( size_t i=0; i<records.size(); ++i )
        paired.insert( records[ i ].deviceId );
    for ( size_t i=0; i<announcedIds.size(); ++i )
    {
        if ( paired.find( announcedIds[ i ] ) == paired.end() )
        {
            DRNUTILS::CDeviceRecord unpaired;
            unpaired.deviceId = announcedIds[ i ];
            records.push_back( unpaired );
        }
    }

    for ( size_t i=0; i<records.size(); ++i )
    {
        const DRNUTILS::CDeviceRecord& record = records[ i ];
        CORE::CDataNode* node = nodes->AddChild( "node", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "deviceId", record.deviceId );
        node->SetAttribute( "deviceName", record.name );
        node->SetAttribute( "kind", record.kind );
        const bool isPaired = paired.find( record.deviceId ) != paired.end();
        node->SetAttribute( "status", isPaired ? CORE::CString( DRNUTILS::DeviceStatusToString( record.status ) ) : CORE::CString( "unpaired" ) );
        node->SetAttribute( "roles", record.GetRolesText() );
        node->SetAttribute( "pairedUtcMs", record.pairedUtcMs );
        node->SetAttribute( "lastSeenUtcMs", record.lastSeenUtcMs );
        node->SetAttribute( "lastAddress", record.lastAddress );
        node->SetAttribute( "paired", isPaired );

        PRODMAN::CFleetNodeInfo info;
        const bool announced = m_coordinator->GetNodeInfo( record.deviceId, info );
        node->SetAttribute( "announced", announced );
        node->SetAttribute( "connected", announced && info.connected );
        if ( announced )
        {
            node->SetAttribute( "name", info.name );
            node->SetAttribute( "os", info.os );
            node->SetAttribute( "arch", info.arch );
            node->SetValuesOfChildByName( "capabilities", info.capabilities );
            // the kinds of order the node announced; a node that announced none is an older one that knows updates only
            CORE::CString::StringVector orderKinds;
            for ( UInt32 k=0; k<(UInt32) PRODMAN::FLEETORDERKIND_COUNT; ++k )
                if ( info.SupportsOrderKind( (PRODMAN::TFleetOrderKind) k ) )
                    orderKinds.push_back( PRODMAN::FleetOrderKindToString( (PRODMAN::TFleetOrderKind) k ) );
            node->SetValuesOfChildByName( "orderKinds", orderKinds );
        }

        // the machine of the lab this node is: the name the node announces, else the name of the device
        CORE::CString labMachineId;
        if ( GUCEF_NULL != m_machineNames )
        {
            if ( !( announced && m_machineNames->FindIdByName( info.name, labMachineId ) ) )
                m_machineNames->FindIdByName( record.name, labMachineId );
        }
        node->SetAttribute( "labMachineId", labMachineId );

        CORE::CDataNode* targets = node->AddChild( "targets", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<info.targets.size(); ++t )
            info.targets[ t ].Serialize( *targets->AddChild( "target", GUCEF_DATATYPE_OBJECT ), serializable );
        CORE::CDataNode* inOrders = node->AddChild( "orders", GUCEF_DATATYPE_ARRAY );
        for ( size_t o=0; o<states.size(); ++o )
        {
            const PRODMAN::CFleetNodeOrderState* member = states[ o ].FindNode( record.deviceId );
            if ( GUCEF_NULL == member )
                continue;
            CORE::CDataNode* entry = inOrders->AddChild( "order", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "orderId", orderIds[ o ] );
            entry->SetAttribute( "kind", PRODMAN::FleetOrderKindToString( states[ o ].order.kind ) );
            entry->SetAttribute( "orderStatus", PRODMAN::FleetOrderStatusToString( states[ o ].status ) );
            entry->SetAttribute( "state", PRODMAN::FleetNodeStateToString( member->GetDisplayState() ) );
            entry->SetAttribute( "detail", member->detail );
            entry->SetAttribute( "wave", member->wave );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetHub::GetFleetJson( CORE::CString& json ) const
{GUCEF_TRACE;

    CORE::CDataNode fleet;
    GetFleetDocument( fleet );
    return CFleetRequests::ToJson( fleet, json );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
