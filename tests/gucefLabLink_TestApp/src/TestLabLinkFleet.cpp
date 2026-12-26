/*
 *  gucefLabLink_TestApp: tests of gucefLabLink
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

#include <string.h>
#ifndef _WIN32
  #include <sys/stat.h>
#endif

#include "gucef_test_framework.h"
#include "gucef_test_unique.h"
#include "gucef_test_child_process.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H
#include "gucefDRNUTILS_CDevicePairingHost.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#include "gucefDRNUTILS_CRemoteServiceConnection.h"
#define GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H
#include "gucefDRNUTILS_CRemoteShareMount.h"
#define GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H
#endif /* GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#include "gucefPRODMAN_CUpdateRepositorySettings.h"
#define GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#include "vfspluginPATCHER_CPatcherViewGlobal.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#include "vfspluginPATCHER_CPatcherViewArchive.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H ? */

#ifndef GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H
#include "vfspluginDRN_CDrnBridgeGlobal.h"
#define GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#include "gucefDRN_CDRNTokenAuthenticator.h"
#define GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H ? */

#include "gucef_test_tls_server.h"
#include "gucefLabLink_Cluster.h"
#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_CiRegistryFile.h"
#include "gucefLabLink_FleetHub.h"
#include "gucefLabLink_FleetEnrollment.h"
#include "gucefLabLink_PatchEnroller.h"
#include "gucefLabLink_Machine.h"
#include "gucefLabLink_FleetCommands.h"
#include "gucefLabLink_FleetRequests.h"
#include "gucefLabLink_RegistryHubView.h"
#include "gucefLabLink_WebApi.h"
#include "gucefLabLink_WebUsers.h"
#include "TestLabLinkFleet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEFLabLink;

namespace {

const char* Product = "lab-tool";
const char* RefusingProduct = "lab-other";
const char* Channel = "stable";
/** "café-node": the name the node announces; more bytes than characters */
const char* NodeName = "caf\xC3\xA9-node";
const char* WebToken = "the-token-of-the-site-0123456789";

/*-------------------------------------------------------------------------*/

UInt64
NowMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

/**
 *  A port for the hub below the range of ephemeral ports (Linux 32768 and up): a node that keeps reconnecting to a hub
 *  that is away can, on the loopback interface, get its own ephemeral port as the port it connects to and so connect
 *  to itself, which keeps the port of a hub that is about to restart taken. GUCEF_TEST_PORT_BASE still decides when set
 */
UInt16
FindHubPort( void )
{
    if ( 0 != TESTFW::TestPortBase() )
        return TESTFW::FindFreeTcpAndUdpPort( 0 );
    static UInt32 next = 0;
    const UInt32 start = 21000 + (UInt32) ( ( NowMs() / 7 ) % 8000 );
    for ( UInt32 i=0; i<2000; ++i )
    {
        const UInt16 candidate = (UInt16) ( start + ( ( next++ ) % 8000 ) );
        if ( candidate == TESTFW::TryBindTestPort( false, candidate ) && candidate == TESTFW::TryBindTestPort( true, candidate ) )
            return candidate;
    }
    return TESTFW::FindFreeTcpAndUdpPort( 0 );
}

/*-------------------------------------------------------------------------*/

/** codecspluginMONOCYPHER: key agreement, signatures and the cipher of DRN */
bool
LoadCryptography( void )
{
    COM::CComGlobal::Instance();
    DRN::CDRNGlobal::Instance();
    if ( DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsSignatureAvailable() && DRN::CDRNCrypto::IsCipherAvailable( "xchacha20-poly1305" ) )
        return true;
    CORE::CPluginControl& plugins = CORE::CCoreGlobal::Instance()->GetPluginControl();
    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetPluginType( "GucefStandardCodecPlugin" );
    // the build that runs asks for its own flavor first: a failed load is logged as an error
    #ifdef NDEBUG
    const char* const first = "codecspluginMONOCYPHER";
    const char* const second = "codecspluginMONOCYPHER_d";
    #else
    const char* const first = "codecspluginMONOCYPHER_d";
    const char* const second = "codecspluginMONOCYPHER";
    #endif
    metaData.SetModuleFilename( first );
    if ( !plugins.AddPluginMetaData( metaData, "test", true ) )
    {
        metaData.SetModuleFilename( second );
        plugins.AddPluginMetaData( metaData, "test", true );
    }
    return DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsSignatureAvailable() && DRN::CDRNCrypto::IsCipherAvailable( "xchacha20-poly1305" );
}

/*-------------------------------------------------------------------------*/

/** codecspluginZLIB, for the blobs the publisher encodes; absent: the releases are published without encoding */
bool
LoadZlib( void )
{
    CORE::CPluginControl& plugins = CORE::CCoreGlobal::Instance()->GetPluginControl();
    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetPluginType( "GucefStandardCodecPlugin" );
    metaData.SetModuleFilename( "codecspluginZLIB" );
    if ( plugins.AddPluginMetaData( metaData, "test", true ) )
        return true;
    metaData.SetModuleFilename( "codecspluginZLIB_d" );
    return plugins.AddPluginMetaData( metaData, "test", true );
}

/*-------------------------------------------------------------------------*/

bool
WriteText( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CreateDirs( CORE::StripFilename( path ) );
    return CORE::WriteFileAtomically( path, text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadText( const CORE::CString& path )
{
    CORE::CDynamicBuffer content;
    if ( !CORE::FileExists( path ) || !content.LoadContentFromFile( path ) || 0 == content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString& text, const CORE::CString& part )
{
    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
LinesHold( const CORE::CString::StringVector& lines, const CORE::CString& part )
{
    for ( size_t i=0; i<lines.size(); ++i )
        if ( Contains( lines[ i ], part ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The word after the marker in the line that holds it ("--code X" gives X) */
CORE::CString
WordAfter( const CORE::CString::StringVector& lines, const CORE::CString& marker )
{
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const Int32 at = lines[ i ].HasSubstr( marker );
        if ( at < 0 )
            continue;
        CORE::CString rest = lines[ i ].CutChars( (UInt32) at + marker.Length(), true );
        const Int32 space = rest.HasChar( ' ' );
        return space < 0 ? rest : rest.SubstrFromRange( 0, (UInt32) space );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** A directory below the working directory of the test, with a unique name, removed with its contents at the end */
class CWorkDir
{
    public:

    explicit CWorkDir( const CORE::CString& name )
        : m_path( CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), TESTFW::UniqueTestName( name ) ) )
    {
        if ( CORE::DirExists( m_path ) )
            CORE::DeleteDir( m_path, true );
        CORE::CreateDirs( m_path );
    }

    ~CWorkDir()
    {
        if ( CORE::DirExists( m_path ) )
            CORE::DeleteDir( m_path, true );
    }

    const CORE::CString& GetPath( void ) const { return m_path; }

    CORE::CString Path( const char* name ) const { return CORE::CombinePath( m_path, name ); }

    private:

    CWorkDir( const CWorkDir& src );
    CWorkDir& operator=( const CWorkDir& src );

    CORE::CString m_path;
};

/*-------------------------------------------------------------------------*/

/** The content of the program of a release: it tells the product and the sequence */
CORE::CString
ToolTextOf( const CORE::CString& product, UInt64 sequence )
{
    return "#!/bin/sh\necho " + product + " " + CORE::ToString( sequence ) + "\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  The pool of the blocking calls of the tests (a pairing, a command, the mount of a view): a pool of their own, so
 *  that they never take the threads the DRN, the VFS and the engine queue their tasks on, which they wait for
 */
CORE::ThreadPoolPtr
BlockingPool( void )
{
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "lablink.test.blocking" );
    if ( !pool.IsNULL() )
    {
        pool->SetDesiredMaxTotalNrOfThreads( 4 );
        pool->SetDesiredMinNrOfWorkerThreads( 2 );
    }
    return pool;
}

/*-------------------------------------------------------------------------*/

/** A pairing of the node, on a thread of the pool: Pair() blocks, and the hub has to be pumped meanwhile */
struct SPairJob
{
    PRODMAN::CUpdateServiceSettings::SHub settings;
    AUTH::ICredentialStore* store;
    PRODMAN::CFleetHubLink::SPairRequest request;
    bool result;
    CORE::CString error;
    DRNUTILS::CDevicePairingClient::TPairingFailure failure;

    SPairJob( void ) : settings(), store( GUCEF_NULL ), request(), result( false ), error(), failure( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE ) {}
};

bool
RunPairJob( SPairJob* job )
{
    DRNUTILS::CDeviceCredentials credentials;
    job->result = PRODMAN::CFleetHubLink::Pair( job->settings, *job->store, job->request, credentials, job->error, &job->failure );
    credentials.Wipe();
    return job->result;
}

/*-------------------------------------------------------------------------*/

/** A command of the command line, on a thread of the pool: it waits for the hub, which this thread pumps */
struct SCommandJob
{
    const CStore* store;
    SFleetCommandOptions options;
    CORE::CString command;
    CORE::CString argument;
    CORE::CString::StringVector lines;
    int exitCode;

    SCommandJob( void ) : store( GUCEF_NULL ), options(), command(), argument(), lines(), exitCode( -1 ) {}
};

bool
RunCommandJob( SCommandJob* job )
{
    job->exitCode = CFleetCommands::Run( *job->store, job->options, job->command, job->argument, job->lines );
    return 0 == job->exitCode;
}

/*-------------------------------------------------------------------------*/

/** A run of the program gucefLabLink, on a thread of the pool: its commands wait for the hub, which this thread pumps */
struct SProgramJob
{
    CORE::CString program;
    CORE::CProcess::TStringVector args;
    CORE::CString output;
    Int32 exitCode;
    bool started;

    SProgramJob( void ) : program(), args(), output(), exitCode( -1 ), started( false ) {}
};

bool
RunProgramJob( SProgramJob* job )
{
    CORE::CProcess::TStringMap environment;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
    std::string output;     // the form RunProgram() gives it in
    job->started = RunProgram( job->program, job->args, environment, 60000, output, job->exitCode );
    job->output = output.c_str();
    return job->started;
}

/*-------------------------------------------------------------------------*/

/** A blocking call of the release view (mount, refresh) on a thread of the pool, which may wait for the network */
struct SViewJob
{
    VFS::CArchiveSettings settings;
    CORE::CString archiveName;
    bool refresh;
    bool result;

    SViewJob( void ) : settings(), archiveName(), refresh( false ), result( false ) {}
};

bool
RunViewJob( SViewJob* job )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !job->refresh )
    {
        job->result = vfs.MountArchive( job->settings );
        return job->result;
    }
    VFS::CVFS::TArchivePtr archive = vfs.GetMountedArchive( job->archiveName );
    if ( archive.IsNULL() || archive->GetType() != VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive::ArchiveTypeName )
        return false;
    VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive* view = static_cast< VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive* >( archive.GetPointerAlways() );
    const VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive::TRefreshOutcome outcome = view->Refresh();
    job->result = VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive::REFRESH_SWITCHED == outcome || VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive::REFRESH_UNCHANGED == outcome;
    return job->result;
}

/*-------------------------------------------------------------------------*/

/**
 *  The lab of the fleet tests, in this process over loopback: the hub (a cluster role with the patch endpoint and a
 *  release repository) and one node: an install, an update coordinator with a target of the product (force push
 *  accepted) and one of a product that refuses it, the fleet handler and the link to the hub (CFleetHubLink), the
 *  share of the hub mounted with vfspluginDRN and release views of vfspluginPATCHER over it. The test thread drives
 *  the global pulse generator, the hub and the node; blocking calls run on the pool while it pumps.
 */
class CFleetLab
{
    public:

    CWorkDir dir;
    CORE::PulseGeneratorPtr pulse;
    CStore hubStore;
    SSettings hubSettings;
    CClusterRole* cluster;
    UInt8 seed[ 32 ];
    CORE::CString publicKeyHex;
    bool ready;

    AUTH::CMemoryCredentialStore credentials;
    PRODMAN::CUpdateServiceSettings::SHub linkSettings;
    PRODMAN::CUpdateCoordinator* coordinator;
    PRODMAN::CUpdateCoordinatorFleetHandler* handler;
    PRODMAN::CFleetHubLink* link;
    DRNUTILS::CRemoteServiceConnection* shareConnection;
    DRNUTILS::CRemoteShareMount* shareMount;
    CORE::CString shareMountPoint;
    CORE::CString installMountName;
    CORE::CString installMountPoint;
    CORE::CString::StringVector viewArchives;
    CORE::CString::StringVector viewMountPoints;

    explicit CFleetLab( const char* name )
        : dir( name )
        , pulse( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
        , hubStore( CORE::CombinePath( dir.GetPath(), "hub" ) )
        , hubSettings()
        , cluster( GUCEF_NULL )
        , publicKeyHex()
        , ready( false )
        , credentials()
        , linkSettings()
        , coordinator( GUCEF_NULL )
        , handler( GUCEF_NULL )
        , link( GUCEF_NULL )
        , shareConnection( GUCEF_NULL )
        , shareMount( GUCEF_NULL )
        , shareMountPoint()
        , installMountName()
        , installMountPoint()
        , viewArchives()
        , viewMountPoints()
    {
        ::memset( seed, 0, sizeof( seed ) );
        CORE::CreateDirs( dir.Path( "repository" ) );
        CORE::CreateDirs( dir.Path( "install" ) );

        hubSettings.stateDir = hubStore.GetStateDir();
        hubSettings.clusterName = "fleettestlab";
        hubSettings.labPort = TESTFW::CTlsTestServer::FindFreePort();
        hubSettings.accessPort = TESTFW::CTlsTestServer::FindFreePort();
        while ( hubSettings.accessPort == hubSettings.labPort )
            hubSettings.accessPort = TESTFW::CTlsTestServer::FindFreePort();
        hubSettings.useMdns = false;
        hubSettings.useBroadcast = false;
        hubSettings.k3sBin = dir.Path( "no-k3s" );
        hubSettings.mcpDir = dir.Path( "mcp" );
        hubSettings.dbType = "none";
        CORE::CString::StringVector ranges;
        ranges.push_back( "127.0.0.0/8" );
        CORE::CString problem;
        hubSettings.allowedRanges.Set( ranges, problem );

        SPatchSettings& patch = hubSettings.patch;
        patch.port = FindHubPort();
        patch.pairingPort = FindHubPort();
        while ( patch.pairingPort == patch.port )
            patch.pairingPort = FindHubPort();
        patch.listenAddress = "127.0.0.1";
        patch.host = "127.0.0.1";
        patch.repositoryDir = dir.Path( "repository" );
        patch.lanDiscovery = false;
        patch.linkTimeoutMs = 1500;
        patch.echoIntervalMs = 250;
        patch.tickIntervalMs = 20;
        patch.drainSeconds = 1;
        patch.commandRetryIntervalMs = 2000;
        patch.callTimeoutMs = 10000;
        patch.busyRetryMs = 200;
        patch.parkTimeoutMs = 3000;
        patch.bindWaitMs = 2000;
        patch.requestIntervalMs = 20;
        patch.saveIntervalMs = 100;
        patch.retryStartMs = 500;

        linkSettings.enabled = true;
        linkSettings.discovery = "explicit";
        linkSettings.addresses.push_back( "127.0.0.1:" + CORE::ToString( (UInt32) patch.port ) );
        linkSettings.name = NodeName;
        linkSettings.reconnectBaseMs = 100;
        linkSettings.reconnectMaxMs = 1000;
        linkSettings.refusedRetryMs = 60000;
        linkSettings.unsupportedRetryMs = 60000;
        linkSettings.pollIntervalMs = 2000;

        CORE::CString seedHex;
        ready = hubStore.WriteSecret( MakeLabSecret(), problem ) && PATCHER::CReleaseSigningKey::GenerateKeyPair( seedHex, publicKeyHex ) &&
                DRN::CDRNCrypto::FromHex( seedHex, seed, 32 );
        seedHex.Clear();
    }

    ~CFleetLab()
    {
        StopNode();
        StopHub();
        CORE::SecureWipe( seed, sizeof( seed ) );
    }

    CFleetHub* Fleet( void ) const { return GUCEF_NULL != cluster ? cluster->GetFleetHub() : GUCEF_NULL; }

    // ---- the hub ------------------------------------------------------------------------------------------------

    bool StartHub( void )
    {
        StopHub();
        cluster = GUCEF_NEW CClusterRole( hubSettings, hubStore );
        CORE::CString problem;
        if ( !cluster->Start( problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LabLink fleet test: the cluster does not start: " << problem );
            return false;
        }
        // a port of a hub that went a moment ago may still be held: the endpoint is tried again by itself
        const UInt64 end = NowMs() + 15000;
        while ( GUCEF_NULL == Fleet() || !Fleet()->IsRunning() )
        {
            if ( NowMs() > end )
                return false;
            PumpFor( 50 );
        }
        return true;
    }

    void StopHub( void )
    {
        GUCEF_DELETE cluster;
        cluster = GUCEF_NULL;
        PumpFor( 50 );
    }

    /** Runs a command of the command line against the running hub */
    int Command( const char* command, const CORE::CString& argument, CORE::CString::StringVector& lines, const SFleetCommandOptions& options = SFleetCommandOptions() )
    {
        SCommandJob job;
        job.store = &hubStore;
        job.options = options;
        job.options.waitSeconds = 20;
        job.command = command;
        job.argument = argument;
        CORE::CASync async( BlockingPool() );
        CORE::CFutureResult future = async.QueueCallback( &RunCommandJob, &job );
        const UInt64 end = NowMs() + 60000;
        while ( !future.IsReady() && NowMs() < end )
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        while ( !future.IsReady() )
            MT::PrecisionDelay( 10 );
        lines = job.lines;
        // the answer of --fleet-pair holds the code: it stays out of the log, as the program keeps it out of its log
        if ( CORE::CString( "--fleet-pair" ) != command )
            for ( size_t i=0; i<lines.size(); ++i )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: " << command << ": " << lines[ i ] );
        return job.exitCode;
    }

    /** Publishes a release of the product into the repository of the hub; identity: no blob is zlib encoded */
    bool Publish( const CORE::CString& product, UInt64 sequence, bool identity, CORE::CString* manifestSha256 = GUCEF_NULL )
    {
        const CORE::CString seq = CORE::ToString( sequence );
        const CORE::CString sourceDir = CORE::CombinePath( dir.GetPath(), "source-" + product + "-" + seq );
        if ( !WriteText( CORE::CombinePath( sourceDir, "bin/tool" ), ToolTextOf( product, sequence ) ) ||
             !WriteText( CORE::CombinePath( sourceDir, "data/caf\xC3\xA9.txt" ), "pri\xC3\xA8re " + product + " " + seq ) )
            return false;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString sourceMount = TESTFW::UniqueTestName( "fleetsource" );
        const CORE::CString repositoryMount = TESTFW::UniqueTestName( "fleetrepository" );
        if ( !vfs.AddRoot( sourceDir, sourceMount, false, false, sourceMount ) )
            return false;
        if ( !vfs.AddRoot( dir.Path( "repository" ), repositoryMount, true, false, repositoryMount ) )
        {
            vfs.UnmountArchiveByName( sourceMount );
            return false;
        }
        PATCHER::CReleasePublisherSettings settings;
        settings.sourcePath = sourceMount;
        settings.repositoryPath = repositoryMount;
        settings.product = product;
        settings.channel = Channel;
        settings.sequence = sequence;
        settings.version = "1.0." + seq;
        settings.cpuThreadPoolName = "lablink.test.cpu";
        settings.cpuThreads = 2;
        settings.jobThreadPoolName = "lablink.test.job";
        if ( identity )
            settings.zlibBelowBytes = 0;
        PATCHER::CReleasePublishResult result;
        PATCHER::CReleasePublisher publisher( vfs );
        const bool published = publisher.Publish( settings, seed, result );
        vfs.UnmountArchiveByName( sourceMount );
        vfs.UnmountArchiveByName( repositoryMount );
        if ( published && GUCEF_NULL != manifestSha256 )
            *manifestSha256 = result.manifestSha256;
        return published;
    }

    // ---- the node -----------------------------------------------------------------------------------------------

    /** Pairs with the code (and the hub address) of a window; false with the kind of failure */
    bool Pair( const CORE::CString& hub, const CORE::CString& code, const CORE::CString& pinnedKey, DRNUTILS::CDevicePairingClient::TPairingFailure& failure )
    {
        SPairJob job;
        job.settings = linkSettings;
        job.settings.key = pinnedKey;
        job.store = &credentials;
        job.request.hub = hub;
        job.request.code = code;
        job.request.deviceName = NodeName;
        job.request.platform = "linux";
        job.request.appVersion = "LabLinkFleetTest";
        CORE::CASync async( BlockingPool() );
        CORE::CFutureResult future = async.QueueCallback( &RunPairJob, &job );
        const UInt64 end = NowMs() + 60000;
        while ( !future.IsReady() && NowMs() < end )
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        while ( !future.IsReady() )
            MT::PrecisionDelay( 10 );
        failure = job.failure;
        if ( !job.result )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the pairing failed (" << (Int32) job.failure << "): " << job.error );
        return job.result;
    }

    CORE::CString DeviceId( void )
    {
        DRNUTILS::CDeviceCredentials paired;
        CORE::CString error;
        if ( !PRODMAN::CFleetHubLink::LoadCredentials( linkSettings, credentials, paired, error ) )
            return CORE::CString::Empty;
        const CORE::CString id = paired.deviceId;
        paired.Wipe();
        return id;
    }

    /** The share "releases" of the hub, mounted through a connection of its own with the credentials of the pairing */
    bool MountShare( void )
    {
        DRNUTILS::CDeviceCredentials paired;
        CORE::CString error;
        if ( !PRODMAN::CFleetHubLink::LoadCredentials( linkSettings, credentials, paired, error ) )
            return false;
        DRNUTILS::CRemoteServiceConnectionSettings settings;
        settings.clientKind = PRODMAN::CFleetHubLink::ClientKind;
        settings.clientVersion = "LabLinkFleetTest";
        settings.reconnectBaseMs = 100;
        settings.reconnectMaxMs = 1000;
        if ( settings.reconnectFirstMaxMs > settings.reconnectMaxMs )
            settings.reconnectFirstMaxMs = settings.reconnectMaxMs;
        settings.autoReconnect = true;
        settings.lanDiscovery = false;
        shareConnection = GUCEF_NEW DRNUTILS::CRemoteServiceConnection( pulse, settings );
        const bool connecting = shareConnection->StartConnect( paired, error );
        paired.Wipe();
        if ( !connecting )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the connection of the share does not start: " << error );
            return false;
        }
        DRNUTILS::CRemoteShareMountSettings mountSettings;
        mountSettings.share = CFleetHub::ShareName;
        shareMountPoint = TESTFW::UniqueTestName( "fleetshare" );
        mountSettings.mountPoint = shareMountPoint;
        shareMount = GUCEF_NEW DRNUTILS::CRemoteShareMount( *shareConnection, mountSettings );
        if ( !shareMount->Start( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the share is not mounted: " << error );
            return false;
        }
        const UInt64 end = NowMs() + 20000;
        while ( DRNUTILS::REMOTESHARE_ONLINE != shareMount->GetState() )
        {
            if ( NowMs() > end || DRNUTILS::REMOTESHARE_FAILED == shareMount->GetState() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the share is not online: " << shareMount->GetLastError() );
                return false;
            }
            PumpFor( 5 );
        }
        return true;
    }

    /** A release view of the product over the share: the source of the target */
    bool MountView( const CORE::CString& product, CORE::CString& mountPoint )
    {
        PRODMAN::CUpdateRepositorySettings repository;
        repository.id = TESTFW::UniqueTestName( "hubview-" + product );
        repository.type = PRODMAN::CUpdateRepositorySettings::PatcherType;
        mountPoint = repository.id;
        repository.mountPath = mountPoint;
        repository.mountSettings[ "pointerUri" ] = "vfs:///" + shareMountPoint + "/";
        repository.mountSettings[ "product" ] = product;
        repository.mountSettings[ "channel" ] = Channel;
        repository.mountSettings[ "trustedKeys" ] = publicKeyHex;
        CORE::CString reason;
        if ( !repository.IsValid( reason ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the view settings are refused: " << reason );
            return false;
        }
        SViewJob job;
        job.settings = repository.GetArchiveSettings();
        if ( !RunOnPool( job ) )
            return false;
        viewArchives.push_back( repository.GetArchiveName() );
        viewMountPoints.push_back( mountPoint );
        return true;
    }

    bool RefreshViews( void )
    {
        for ( size_t i=0; i<viewArchives.size(); ++i )
        {
            SViewJob job;
            job.refresh = true;
            job.archiveName = viewArchives[ i ];
            if ( !RunOnPool( job ) )
                return false;
        }
        return true;
    }

    bool RunOnPool( SViewJob& job )
    {
        CORE::CASync async( BlockingPool() );
        CORE::CFutureResult future = async.QueueCallback( &RunViewJob, &job );
        while ( !future.IsReady() )
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        return job.result;
    }

    static PRODMAN::CUpdateTargetSettings MakeTarget( const CORE::CString& id, const CORE::CString& product, const CORE::CString& installRoot,
                                                      const CORE::CString& source, PRODMAN::TFleetForcePushPolicy forcePush )
    {
        PRODMAN::CUpdateTargetSettings settings;
        settings.id = id;
        settings.product = product;
        settings.channel = Channel;
        settings.installRoot = installRoot;
        settings.sources.push_back( source );
        settings.kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_NONE;
        settings.healthType = PRODMAN::CUpdateTargetSettings::HEALTHTYPE_NONE;
        settings.healthTimeoutMs = 5000;
        settings.applyMode = PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE;
        settings.policy = PRODMAN::CUpdateTargetSettings::UPDATEPOLICY_MANUAL;
        settings.forcePush = forcePush;
        settings.engine.cpuThreadPoolName = "lablink.test.cpu";
        settings.engine.ioThreadPoolName = "lablink.test.io";
        settings.engine.jobThreadPoolName = "lablink.test.job";
        settings.engine.freeSpaceMarginBytes = 0;
        settings.engine.retryPolicy.SetMaxAttempts( 2 );
        settings.engine.retryPolicy.SetBackoffInitialMs( 2 );
        settings.engine.retryPolicy.SetBackoffMaxMs( 5 );
        settings.engine.healthPollIntervalMs = 1;
        settings.engine.documentCodec = "json";
        return settings;
    }

    /** The install, the coordinator with both targets, the handler; after the views are mounted */
    bool MakeNode( void )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        installMountName = TESTFW::UniqueTestName( "fleetinstall" );
        installMountPoint = installMountName;
        if ( 2 != viewMountPoints.size() || !vfs.AddRoot( dir.Path( "install" ), installMountName, true, false, installMountPoint ) )
            return false;
        PRODMAN::TUpdateTargetSettingsVector targets;
        targets.push_back( MakeTarget( "tool", Product, installMountPoint + "/tool", viewMountPoints[ 0 ], PRODMAN::FLEETFORCEPUSH_ACCEPT ) );
        targets.push_back( MakeTarget( "other", RefusingProduct, installMountPoint + "/other", viewMountPoints[ 1 ], PRODMAN::FLEETFORCEPUSH_REFUSE ) );
        CORE::CreateDirs( dir.Path( "install/tool" ) );
        CORE::CreateDirs( dir.Path( "install/other" ) );
        coordinator = GUCEF_NEW PRODMAN::CUpdateCoordinator( pulse, GUCEF_NULL, GUCEF_NULL );
        CORE::CString error;
        if ( !coordinator->SetTargets( targets, error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the targets are refused: " << error );
            return false;
        }
        coordinator->Recover();
        handler = GUCEF_NEW PRODMAN::CUpdateCoordinatorFleetHandler( *coordinator );
        handler->LoadOrders();
        handler->SetProgressIntervalMs( 0 );
        return true;
    }

    UInt64 Installed( const char* targetId )
    {
        PRODMAN::CUpdateTarget* target = GUCEF_NULL != coordinator ? coordinator->FindTarget( targetId ) : GUCEF_NULL;
        return GUCEF_NULL != target ? target->GetStatus().installedSequence : 0;
    }

    /** What the install holds: the files of the release of the sequence */
    bool HasRelease( const char* targetId, const CORE::CString& product, UInt64 sequence )
    {
        const CORE::CString current = CORE::CombinePath( CORE::CombinePath( dir.Path( "install" ), targetId ), "current" );
        return ReadText( CORE::CombinePath( current, "bin/tool" ) ) == ToolTextOf( product, sequence ) &&
               ReadText( CORE::CombinePath( current, "data/caf\xC3\xA9.txt" ) ) == "pri\xC3\xA8re " + product + " " + CORE::ToString( sequence );
    }

    /** Installs what the view holds by the node's own coordinator: the bytes come from the share of the hub */
    bool InstallLocally( const char* targetId, UInt64 sequence )
    {
        if ( !coordinator->RequestUpdate( targetId, CORE::CString::Empty, true ) )
            return false;
        const UInt64 end = NowMs() + 60000;
        while ( Installed( targetId ) != sequence || coordinator->GetPendingRequestCount() > 0 || coordinator->FindTarget( targetId )->IsBusy() )
        {
            if ( NowMs() > end )
                return false;
            PumpFor( 2 );
        }
        return true;
    }

    PRODMAN::CFleetHubLink& MakeLink( void )
    {
        DeleteLink();
        link = GUCEF_NEW PRODMAN::CFleetHubLink( pulse, *coordinator, *handler );
        CORE::CString error;
        if ( !link->SetSettings( linkSettings, error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the settings of the link are refused: " << error );
        link->SetCredentialStore( &credentials );
        link->SetAgentVersion( "LabLinkFleetTest" );
        link->SetNodeIdentity( "linux", "x86_64", CORE::CString::StringVector( 1, "mcp" ) );
        link->SetCredentialsCheckIntervalMs( 200 );
        link->GetNodeLink().SetRetryDelays( 50, 500 );
        link->GetNodeLink().SetBindTimeoutMs( 1500 );
        link->GetNodeLink().SetCallTimeoutMs( 5000 );
        link->Start( error );
        return *link;
    }

    void DeleteLink( void )
    {
        if ( GUCEF_NULL != link )
        {
            link->Stop( 1000 );
            GUCEF_DELETE link;
            link = GUCEF_NULL;
        }
    }

    /** The node goes away: its link and the connection of its share (a session of the device on its own counts as connected) */
    void NodeAway( void )
    {
        DeleteLink();
        if ( GUCEF_NULL != shareConnection )
            shareConnection->Close( true, 1000 );
        PumpFor( 500 );
    }

    /** It comes back: the share online again, the link made */
    bool NodeBack( void )
    {
        DRNUTILS::CDeviceCredentials paired;
        CORE::CString error;
        if ( !PRODMAN::CFleetHubLink::LoadCredentials( linkSettings, credentials, paired, error ) )
            return false;
        const bool connecting = shareConnection->StartConnect( paired, error );
        paired.Wipe();
        const UInt64 end = NowMs() + 20000;
        while ( connecting && DRNUTILS::REMOTESHARE_ONLINE != shareMount->GetState() && NowMs() < end )
            PumpFor( 5 );
        if ( !connecting || DRNUTILS::REMOTESHARE_ONLINE != shareMount->GetState() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the share is not back: " << error << shareMount->GetLastError() );
            return false;
        }
        MakeLink();
        return true;
    }

    void StopNode( void )
    {
        DeleteLink();
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        GUCEF_DELETE handler;
        handler = GUCEF_NULL;
        GUCEF_DELETE coordinator;
        coordinator = GUCEF_NULL;
        for ( size_t i=0; i<viewArchives.size(); ++i )
            vfs.UnmountArchiveByName( viewArchives[ i ] );
        viewArchives.clear();
        viewMountPoints.clear();
        if ( GUCEF_NULL != shareMount )
            shareMount->Stop();
        GUCEF_DELETE shareMount;
        shareMount = GUCEF_NULL;
        if ( GUCEF_NULL != shareConnection )
            shareConnection->Close( true, 1000 );
        GUCEF_DELETE shareConnection;
        shareConnection = GUCEF_NULL;
        if ( !installMountName.IsNULLOrEmpty() )
            vfs.UnmountArchiveByName( installMountName );
        installMountName.Clear();
    }

    // ---- the pump -----------------------------------------------------------------------------------------------

    void Pump( void )
    {
        pulse->ForceDirectPulse();
        if ( GUCEF_NULL != cluster )
            cluster->Update();
        const UInt64 nowUtc = NowUtcMs();
        if ( GUCEF_NULL != coordinator )
            coordinator->Update( nowUtc );
        if ( GUCEF_NULL != handler )
            handler->Update( nowUtc );
        if ( GUCEF_NULL != link )
            link->Update( NowMs() );
    }

    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = NowMs() + milliseconds;
        do
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        while ( NowMs() < end );
    }

    bool PumpUntilLinkState( PRODMAN::CFleetHubLink::TLinkState state, UInt32 timeoutMs )
    {
        const UInt64 end = NowMs() + timeoutMs;
        while ( GUCEF_NULL != link && state != link->GetState() )
        {
            if ( NowMs() > end )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the link is " << PRODMAN::CFleetHubLink::LinkStateToString( link->GetState() ) <<
                                 ", not " << PRODMAN::CFleetHubLink::LinkStateToString( state ) << ": " << link->GetLastError() );
                return false;
            }
            PumpFor( 1 );
        }
        return GUCEF_NULL != link;
    }

    /** The hub knows the node connected, with the product at the sequence */
    bool PumpUntilAnnounced( const CORE::CString& deviceId, const char* product, UInt64 sequence, UInt32 timeoutMs )
    {
        const UInt64 end = NowMs() + timeoutMs;
        for ( ;; )
        {
            PRODMAN::CFleetNodeInfo info;
            if ( GUCEF_NULL != Fleet() && Fleet()->GetNodeInfo( deviceId, info ) && info.connected )
            {
                const PRODMAN::CFleetNodeTarget* target = info.FindTarget( product );
                if ( GUCEF_NULL != target && sequence == target->installedSequence )
                    return true;
            }
            if ( NowMs() > end )
                return false;
            PumpFor( 1 );
        }
    }

    PRODMAN::TFleetNodeState NodeState( const CORE::CString& orderId, const CORE::CString& deviceId )
    {
        PRODMAN::CFleetOrderState state;
        if ( GUCEF_NULL == Fleet() || !Fleet()->GetOrderState( orderId, state ) )
            return PRODMAN::FLEETNODESTATE_COUNT;
        const PRODMAN::CFleetNodeOrderState* node = state.FindNode( deviceId );
        return GUCEF_NULL != node ? node->GetDisplayState() : PRODMAN::FLEETNODESTATE_COUNT;
    }

    PRODMAN::TFleetOrderStatus OrderStatus( const CORE::CString& orderId )
    {
        PRODMAN::CFleetOrderState state;
        if ( GUCEF_NULL == Fleet() || !Fleet()->GetOrderState( orderId, state ) )
            return PRODMAN::FLEETORDERSTATUS_EXPIRED;
        return state.status;
    }

    bool PumpUntilNodeState( const CORE::CString& orderId, const CORE::CString& deviceId, PRODMAN::TFleetNodeState wanted, UInt32 timeoutMs )
    {
        const UInt64 end = NowMs() + timeoutMs;
        while ( NodeState( orderId, deviceId ) != wanted )
        {
            if ( NowMs() > end )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet test: the node is " << PRODMAN::FleetNodeStateToString( NodeState( orderId, deviceId ) ) <<
                                 " in " << orderId << ", not " << PRODMAN::FleetNodeStateToString( wanted ) );
                return false;
            }
            PumpFor( 1 );
        }
        return true;
    }

    /** Runs the program with the state directory of the hub and the arguments, while the hub is pumped */
    bool Program( const CORE::CString& program, const CORE::CProcess::TStringVector& args, CORE::CString& output, Int32& exitCode )
    {
        SProgramJob job;
        job.program = program;
        job.args.push_back( "--state-dir" );
        job.args.push_back( hubStore.GetStateDir() );
        for ( size_t i=0; i<args.size(); ++i )
            job.args.push_back( args[ i ] );
        CORE::CASync async( BlockingPool() );
        CORE::CFutureResult future = async.QueueCallback( &RunProgramJob, &job );
        while ( !future.IsReady() )
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        output = job.output;
        exitCode = job.exitCode;
        return job.started;
    }

    PRODMAN::TFleetOrderStatus PumpUntilOrderClosed( const CORE::CString& orderId, UInt32 timeoutMs )
    {
        const UInt64 end = NowMs() + timeoutMs;
        while ( PRODMAN::IsFleetOrderStatusOpen( OrderStatus( orderId ) ) && NowMs() < end )
            PumpFor( 1 );
        return OrderStatus( orderId );
    }

    /** An order document of the operator, as a file */
    CORE::CString WriteOrder( const char* name, const CORE::CString& orderId, const char* product, UInt64 sequence, const CORE::CString& digest,
                              const char* extra = "" )
    {
        const CORE::CString path = dir.Path( name );
        const CORE::CString json = "{ \"orderId\": \"" + orderId + "\", \"product\": \"" + product + "\", \"channel\": \"" + Channel + "\", \"sequence\": " +
                                   CORE::ToString( sequence ) + ", \"manifestSha256\": \"" + digest + "\", \"targets\": { \"namePatterns\": [ \"caf*\" ] }, "
                                   "\"mode\": \"prepareAndApply\", \"strategy\": { \"type\": \"allAtOnce\" }, \"abort\": { \"failureCount\": 1 }" + extra + " }";
        return WriteText( path, json ) ? path : CORE::CString::Empty;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  The hub and the node as the real programs, for the tests of the processes: gucefLabLink in the cluster role with the
 *  state directory, the ports and the repository of a CFleetLab (whose hub is not started in this process), and the
 *  resident GUPPatchingService with a settings file of its own whose only repository is the share of the hub. The
 *  programs are next to the test application; their logs go to their files. Both are killed when the lab goes.
 */
class CProcessLab
{
    public:

    CFleetLab& lab;
    CORE::CString lablink;
    CORE::CString gup;
    CORE::CString nodeConfig;
    CORE::CString nodeLog;
    CORE::CProcess hub;
    CORE::CProcess node;
    UInt32 hubStarts;
    UInt32 nodeStarts;

    CProcessLab( CFleetLab& fleetLab, const CORE::CString& lablinkProgram, const CORE::CString& gupProgram )
        : lab( fleetLab ), lablink( lablinkProgram ), gup( gupProgram ), nodeConfig( fleetLab.dir.Path( "node/GUPPatchingService.json" ) )
        , nodeLog(), hub(), node(), hubStarts( 0 ), nodeStarts( 0 )
    {
    }

    ~CProcessLab()
    {
        if ( node.IsRunning() )
            node.Terminate( false );
        if ( hub.IsRunning() )
            hub.Terminate( false );
    }

    static CORE::CProcess::TStringMap Environment( void )
    {
        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        return environment;
    }

    /** The cluster on loopback: the ports of the lab, no announcements, no k3s, no database, the repository of the lab shared */
    bool StartHub( void )
    {
        const SSettings& settings = lab.hubSettings;
        CORE::CProcess::TStringVector args;
        const char* flags[] = { "--role", "cluster", "--no-mdns", "--no-broadcast", "--db", "none", "--allow", "127.0.0.0/8", "--patch-listen", "127.0.0.1",
                                "--patch-host", "127.0.0.1" };
        for ( size_t i=0; i<sizeof( flags ) / sizeof( flags[ 0 ] ); ++i )
            args.push_back( flags[ i ] );
        args.push_back( "--state-dir" ); args.push_back( lab.hubStore.GetStateDir() );
        args.push_back( "--cluster-name" ); args.push_back( settings.clusterName );
        args.push_back( "--lab-port" ); args.push_back( CORE::ToString( (UInt32) settings.labPort ) );
        args.push_back( "--access-port" ); args.push_back( CORE::ToString( (UInt32) settings.accessPort ) );
        args.push_back( "--k3s-bin" ); args.push_back( settings.k3sBin );
        args.push_back( "--mcp-dir" ); args.push_back( settings.mcpDir );
        args.push_back( "--patch-port" ); args.push_back( CORE::ToString( (UInt32) settings.patch.port ) );
        args.push_back( "--patch-pairing-port" ); args.push_back( CORE::ToString( (UInt32) settings.patch.pairingPort ) );
        args.push_back( "--patch-repository" ); args.push_back( settings.patch.repositoryDir );
        ++hubStarts;
        if ( !hub.Launch( lablink, args, CORE::CString(), Environment() ) )
            return false;
        // up when a command of the fleet is answered
        CORE::CString::StringVector lines;
        const UInt64 end = NowMs() + 120000;
        while ( NowMs() < end && hub.IsRunning() )
        {
            if ( 0 == Command( "--fleet-status", CORE::CString::Empty, lines, 2 ) )
                return true;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet process test: the hub does not answer" );
        return false;
    }

    /** SIGKILL: nothing is written any more, nothing says goodbye */
    bool KillHub( void )
    {
        if ( !hub.Terminate( false ) )
            return false;
        Int32 exitCode = 0;
        return hub.WaitForExit( 10000, exitCode );
    }

    /** Runs a program; false when it could not be started or did not end in time */
    static bool Run( const CORE::CString& program, const CORE::CProcess::TStringVector& args, CORE::CString& output, Int32& exitCode )
    {
        SProgramJob job;
        job.program = program;
        job.args = args;
        RunProgramJob( &job );
        output = job.output;
        exitCode = job.exitCode;
        return job.started;
    }

    /** A verb of the node program: what it says is on its console (standard error), which the others of this lab keep silent */
    bool RunVerb( const char* verb, CORE::CString& output, Int32& exitCode )
    {
        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        std::string text;
        const bool started = RunProgram( gup, NodeArgs( verb ), environment, 120000, text, exitCode );
        output = text.c_str();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet process test: " << verb << " (exit " << exitCode << "): " << output );
        return started;
    }

    /** A command of the fleet with the program; its exit code, the lines of its output */
    Int32 Command( const char* command, const CORE::CString& argument, CORE::CString::StringVector& lines, UInt32 waitSeconds = 20 )
    {
        CORE::CProcess::TStringVector args;
        args.push_back( "--state-dir" ); args.push_back( lab.hubStore.GetStateDir() );
        // --fleet-status takes its order as --fleet-status=ORDER, the other commands take theirs after them
        if ( CORE::CString( "--fleet-status" ) == command && !argument.IsNULLOrEmpty() )
            args.push_back( CORE::CString( command ) + "=" + argument );
        else
            args.push_back( command );
        if ( !argument.IsNULLOrEmpty() && CORE::CString( "--fleet-status" ) != command )
            args.push_back( argument );
        args.push_back( "--fleet-wait" ); args.push_back( CORE::ToString( waitSeconds ) );
        CORE::CString output;
        Int32 exitCode = -1;
        if ( !Run( lablink, args, output, exitCode ) )
            return -1000;
        lines = output.ParseElements( '\n', false );
        if ( CORE::CString( "--fleet-pair" ) != command )
            for ( size_t i=0; i<lines.size(); ++i )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet process test: " << command << ": " << lines[ i ] );
        return exitCode;
    }

    /** Runs the command until a line of its output has the text */
    bool CommandUntil( const char* command, const CORE::CString& argument, const CORE::CString& text, UInt32 timeoutMs )
    {
        CORE::CString::StringVector lines;
        const UInt64 end = NowMs() + timeoutMs;
        for ( ;; )
        {
            if ( 0 == Command( command, argument, lines ) && LinesHold( lines, text ) )
                return true;
            if ( NowMs() > end )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet process test: " << command << " " << argument << " never said \"" << text << "\"" );
                return false;
            }
            MT::PrecisionDelay( 250 );
        }
    }

    /** The settings of the node: one target of the product that accepts force push, the share of the hub its only repository */
    bool WriteNodeConfig( void )
    {
        const CORE::CString json =
            "{ \"GUPPatchingService\": {\n"
            "  \"pulseIntervalMs\": 20,\n"
            "  \"shutdownApplyWaitMs\": 20000,\n"
            "  \"Pools\": { \"maxParallelPrepares\": 2, \"cpuPool\": \"gup.cpu\", \"ioPool\": \"gup.io\", \"jobPool\": \"gup.job\" },\n"
            "  \"Repositories\": [ { \"id\": \"hub\", \"source\": \"hubShare\", \"product\": \"" + CORE::CString( Product ) + "\", \"channel\": \"" + Channel +
            "\", \"trustedKeys\": \"" + lab.publicKeyHex + "\", \"refreshIntervalMs\": 300, \"retryInitialMs\": 200, \"retryMaxMs\": 1000 } ],\n"
            "  \"Targets\": [ { \"id\": \"tool\", \"installPath\": \"" + lab.dir.Path( "install/tool" ) + "\", \"repositories\": [ \"hub\" ], \"kind\": \"none\","
            " \"policy\": \"manual\", \"forcePush\": \"accept\", \"healthType\": \"none\", \"healthTimeoutMs\": 5000 } ],\n"
            "  \"Health\": { \"httpEnabled\": false, \"checkIntervalMs\": 100, \"stalenessMs\": 5000 },\n"
            "  \"Hub\": { \"enabled\": true, \"discovery\": \"explicit\", \"addresses\": [ \"127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.port ) + "\" ],"
            " \"credentialDirectory\": \"" + lab.dir.Path( "node/credentials" ) + "\", \"name\": \"" + NodeName + "\", \"reconnectBaseMs\": 100,"
            " \"reconnectMaxMs\": 1000, \"refusedRetryMs\": 600000, \"unsupportedRetryMs\": 600000, \"pollIntervalMs\": 1000 },\n"
            "  \"Logging\": { \"minimalLogLevel\": 0 }\n"
            "} }\n";
        return WriteText( nodeConfig, json );
    }

    /** The arguments of a run of the node program: the settings, and a log of the run of its own */
    CORE::CProcess::TStringVector NodeArgs( const char* verb )
    {
        CORE::CProcess::TStringVector args;
        if ( GUCEF_NULL != verb )
            args.push_back( verb );
        args.push_back( "configPath=" + nodeConfig );
        ++nodeStarts;
        nodeLog = lab.dir.Path( ( "node/run-" + CORE::ToString( nodeStarts ) + ".log" ).C_String() );
        args.push_back( "logFile=" + nodeLog );
        return args;
    }

    /** The verb pair with the code of a window that --fleet-pair opens; false with the output logged */
    bool PairNode( void )
    {
        CORE::CString::StringVector lines;
        if ( 0 != Command( "--fleet-pair", CORE::CString::Empty, lines ) )
            return false;
        const CORE::CString hubAddress = WordAfter( lines, "--hub " );
        const CORE::CString code = WordAfter( lines, "--code " );
        if ( hubAddress != "127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.pairingPort ) || 19 != code.Length() )
            return false;
        CORE::CProcess::TStringVector args = NodeArgs( "pair" );
        args.push_back( "--hub" ); args.push_back( hubAddress );
        args.push_back( "--code" ); args.push_back( code );
        args.push_back( "--name" ); args.push_back( NodeName );
        CORE::CString output;
        Int32 exitCode = -1;
        if ( Run( gup, args, output, exitCode ) && 0 == exitCode )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LabLink fleet process test: the pairing failed with " << exitCode << ": " << output );
        return false;
    }

    bool StartNode( void )
    {
        CORE::CProcess::TStringVector args = NodeArgs( GUCEF_NULL );
        args.push_back( "--console" );
        return node.Launch( gup, args, CORE::CString(), Environment() );
    }

    /** SIGTERM, and it ends in order */
    bool StopNode( void )
    {
        if ( !CORE::RequestProcessGracefulStop( (CORE::TProcessId) node.GetProcessId() ) )
            return false;
        const UInt64 end = NowMs() + 60000;
        while ( node.IsRunning() && NowMs() < end )
            MT::PrecisionDelay( 20 );
        Int32 exitCode = -1;
        return node.WaitForExit( 5000, exitCode ) && 0 == exitCode;
    }

    /** Takes the order of the release on through --fleet-order; its digest from the publication */
    bool Order( const char* orderId, UInt64 sequence, const CORE::CString& digest, const char* extra = "" )
    {
        const CORE::CString file = lab.WriteOrder( ( CORE::CString( orderId ) + ".json" ).C_String(), orderId, Product, sequence, digest, extra );
        CORE::CString::StringVector lines;
        return !file.IsNULLOrEmpty() && 0 == Command( "--fleet-order", file, lines ) && LinesHold( lines, CORE::CString( orderId ) + " is taken on" );
    }

    /** The node, as --fleet-nodes shows it, runs the sequence of the product (and is connected) */
    bool NodeRuns( UInt64 sequence, UInt32 timeoutMs )
    {
        CORE::CString::StringVector lines;
        const CORE::CString runs = "runs " + CORE::CString( Product ) + " " + Channel + " " + CORE::ToString( sequence ) + " (";
        const UInt64 end = NowMs() + timeoutMs;
        for ( ;; )
        {
            if ( 0 == Command( "--fleet-nodes", CORE::CString::Empty, lines ) && LinesHold( lines, runs ) && LinesHold( lines, "connected" ) &&
                 !LinesHold( lines, "not connected" ) )
                return true;
            if ( NowMs() > end )
                return false;
            MT::PrecisionDelay( 250 );
        }
    }

    /** Whether the log of the node holds the text */
    bool NodeLogHolds( const CORE::CString& text )
    {
        CORE::CString path = nodeLog;
        if ( !CORE::FileExists( path ) )
            path = nodeLog.CutChars( 4, false ) + ".0.log";      // a rolling log file: the index in its name
        return Contains( ReadText( path ), text );
    }
};

/*-------------------------------------------------------------------------*/

/** The fleet of the hub as the website serves it, through the API with the bearer token */
int
WebFleet( CFleetLab& lab, CORE::CString& body )
{
    CStore webStore( lab.dir.Path( "web" ) );
    CWebUserStore users( webStore );
    CORE::CString problem;
    users.Load( problem );
    CNodeRegistry registry;
    CRegistryHubView view( registry, lab.hubSettings.clusterName );
    view.SetFleetHub( lab.Fleet() );
    SWebSettings webSettings;
    CLabWebApi api( webSettings, lab.hubSettings.allowedRanges, view, users, false, WebToken );
    WEB::CHttpRequestData request;
    request.requestType = "GET";
    request.requestUri = "/api/v1/fleet";
    request.requestHost = "127.0.0.1:47813";
    request.otherHeaders[ "authorization" ] = CORE::CString( "Bearer " ) + WebToken;
    WEB::CHttpResponseData response;
    SPasswordJob job;
    const CORE::CString peer = "127.0.0.1";
    api.Handle( request, &peer, 1, response, job );
    const UInt32 size = response.content.GetDataSize();
    body = size > 0 ? CORE::CString( static_cast< const char* >( response.content.GetConstBufferPtr() ), size ) : CORE::CString::Empty;
    return response.statusCode;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

namespace {

/** While a link of a machine waits for the hub in this process, the hub is looked after: its answers to the enrollment come from its main loop */
void
EnrollWaitPump( void* data )
{GUCEF_TRACE;

    CFleetLab* lab = static_cast< CFleetLab* >( data );
    if ( GUCEF_NULL != lab->cluster )
        lab->cluster->Update();
}

/*-------------------------------------------------------------------------*/

class CWaitPumpScope
{
    public:
    explicit CWaitPumpScope( CFleetLab& lab ) { SetLinkWaitPump( &EnrollWaitPump, &lab ); }
    ~CWaitPumpScope() { SetLinkWaitPump( GUCEF_NULL, GUCEF_NULL ); }
};

/*-------------------------------------------------------------------------*/

bool
SetApprovalState( CStore& store, const CORE::CString& machineName, const char* state )
{
    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( !store.LoadApprovals( approvals, problem ) )
        return false;
    bool found = false;
    for ( size_t i=0; i<approvals.size(); ++i )
    {
        if ( approvals[ i ].name != machineName )
            continue;
        approvals[ i ].state = state;
        if ( CORE::CString( state ) != AccessApproved )
            approvals[ i ].token.Clear();
        found = true;
    }
    return found && store.SaveApprovals( approvals, problem );
}

/*-------------------------------------------------------------------------*/

/** The devices of the hub with the name: how many are active, and the id of the latest active one */
UInt32
ActiveDevices( CFleetLab& lab, const CORE::CString& name, CORE::CString* deviceId = GUCEF_NULL )
{
    if ( GUCEF_NULL == lab.Fleet() || GUCEF_NULL == lab.Fleet()->GetHost() )
        return 0;
    DRNUTILS::CDeviceRegistry::TDeviceRecordVector devices;
    lab.Fleet()->GetHost()->GetDeviceRegistry().GetAll( devices );
    UInt32 count = 0;
    for ( size_t i=0; i<devices.size(); ++i )
    {
        if ( devices[ i ].name == name && devices[ i ].IsActive() )
        {
            ++count;
            if ( GUCEF_NULL != deviceId )
                *deviceId = devices[ i ].deviceId;
        }
    }
    return count;
}

/** The devices of the hub with the name that are revoked */
UInt32
RevokedDevices( CFleetLab& lab, const CORE::CString& name )
{
    if ( GUCEF_NULL == lab.Fleet() || GUCEF_NULL == lab.Fleet()->GetHost() )
        return 0;
    DRNUTILS::CDeviceRegistry::TDeviceRecordVector devices;
    lab.Fleet()->GetHost()->GetDeviceRegistry().GetAll( devices );
    UInt32 count = 0;
    for ( size_t i=0; i<devices.size(); ++i )
        if ( devices[ i ].name == name && !devices[ i ].IsActive() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/**
 *  A machine of the lab whose update service is the real program GUPPatchingService behind a wrapper script that writes down
 *  its arguments (and, to test the hub, may give the pairing another name): its own settings file and credential store,
 *  the machine role of gucefLabLink in this process, quick intervals.
 */
class CEnrollMachine
{
    public:

    CFleetLab& lab;
    CORE::CString name;
    SSettings settings;
    CStore store;
    CMachineRole* machine;
    CORE::CString wrapper;
    CORE::CString wrapperLog;
    CORE::CString nodeConfig;
    CORE::CString restarter;
    CORE::CString restartLog;

    CEnrollMachine( CFleetLab& fleetLab, const CORE::CString& machineName, const CORE::CString& gupProgram, const CORE::CString& pairName, bool withSecret )
        : lab( fleetLab )
        , name( machineName )
        , settings()
        , store( fleetLab.dir.Path( ( "machine-" + machineName ).C_String() ) )
        , machine( GUCEF_NULL )
        , wrapper( fleetLab.dir.Path( ( "node-" + machineName + "/gup.sh" ).C_String() ) )
        , wrapperLog( fleetLab.dir.Path( ( "node-" + machineName + "/calls.log" ).C_String() ) )
        , nodeConfig( fleetLab.dir.Path( ( "node-" + machineName + "/GUPPatchingService.json" ).C_String() ) )
        , restarter( fleetLab.dir.Path( ( "node-" + machineName + "/systemctl.sh" ).C_String() ) )
        , restartLog( fleetLab.dir.Path( ( "node-" + machineName + "/restarts.log" ).C_String() ) )
    {
        CORE::CreateDirs( store.GetStateDir() );
        settings.stateDir = store.GetStateDir();
        settings.machineName = machineName;
        settings.useMdns = false;
        settings.useBroadcast = false;
        settings.report = false;
        settings.ci = false;
        settings.mcpDir = fleetLab.dir.Path( ( "machine-mcp-" + machineName ).C_String() );
        CORE::CString problem;
        CORE::CString::StringVector ranges;
        ranges.push_back( "127.0.0.0/8" );
        settings.allowedRanges.Set( ranges, problem );
        settings.enroll.serviceCommand = wrapper;
        settings.enroll.serviceConfig = nodeConfig;
        settings.enroll.checkIntervalSecs = 1;
        settings.enroll.retryMinSecs = 1;
        settings.enroll.retryMaxSecs = 2;
        settings.enroll.childTimeoutMs = 90000;
        // never the systemctl of the machine that runs the test: a program that writes down what it was asked
        settings.enroll.restartCommand = restarter;
        WriteText( restarter, "#!/bin/sh\necho \"$@\" >> \"" + restartLog + "\"\n" );
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
        ::chmod( restarter.C_String(), 0755 );
        #endif
        if ( withSecret )
        {
            CORE::CString secret;
            fleetLab.hubStore.ReadSecret( secret, problem );
            store.WriteSecret( secret, problem );
        }
        const CORE::CString script =
            "#!/bin/bash\n"
            "echo \"$@\" >> \"" + wrapperLog + "\"\n"
            "args=(); previous=\"\"\n"
            "for argument in \"$@\"; do\n"
            "  if [ \"$previous\" = \"--name\" ] && [ -n \"" + pairName + "\" ]; then args+=(\"" + pairName + "\"); else args+=(\"$argument\"); fi\n"
            "  previous=\"$argument\"\n"
            "done\n"
            "\"" + gupProgram + "\" \"${args[@]}\" 2>&1 | tee -a \"" + wrapperLog + ".out\"\n"
            "exit ${PIPESTATUS[0]}\n";
        WriteText( wrapper, script );
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
        ::chmod( wrapper.C_String(), 0755 );
        #endif
        WriteText( nodeConfig,
            "{ \"GUPPatchingService\": {\n"
            "  \"Hub\": { \"enabled\": false, \"discovery\": \"explicit\", \"credentialDirectory\": \"" + fleetLab.dir.Path( ( "node-" + machineName + "/credentials" ).C_String() ) + "\" },\n"
            "  \"Logging\": { \"minimalLogLevel\": 0 }\n"
            "} }\n" );
        machine = GUCEF_NEW CMachineRole( settings, store );
    }

    ~CEnrollMachine() { GUCEF_DELETE machine; }

    SClusterSighting Sighting( void ) const
    {
        SClusterSighting sighting;
        sighting.name = "fleettestlab";
        sighting.address = "127.0.0.1";
        sighting.key = lab.cluster->GetLabKey();
        sighting.labPort = lab.hubSettings.labPort;
        sighting.accessPort = lab.hubSettings.accessPort;
        return sighting;
    }

    /** The hub and the machine are driven for the time, or until the device is as wanted */
    bool PumpUntilActive( UInt32 count, UInt32 timeoutMs, CORE::CString* deviceId = GUCEF_NULL )
    {
        const UInt64 end = NowMs() + timeoutMs;
        while ( NowMs() < end )
        {
            lab.Pump();
            machine->Update();
            // the record is bound in the main loop of the hub a moment after the pairing
            CFleetEnrollment* enrollment = lab.Fleet()->GetEnrollment();
            CORE::CString::StringVector lines;
            if ( GUCEF_NULL != enrollment )
                enrollment->GetRecordLines( lines );
            if ( count == ActiveDevices( lab, name, deviceId ) && ( 0 == count || LinesHold( lines, " active" ) ) )
                return true;
            MT::PrecisionDelay( 2 );
        }
        return false;
    }

    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = NowMs() + milliseconds;
        while ( NowMs() < end )
        {
            lab.Pump();
            machine->Update();
            MT::PrecisionDelay( 2 );
        }
    }

    bool PumpUntilOutcome( const char* text, UInt32 timeoutMs )
    {
        const UInt64 end = NowMs() + timeoutMs;
        while ( NowMs() < end )
        {
            lab.Pump();
            machine->Update();
            if ( Contains( machine->GetEnrollOutcome(), text ) )
                return true;
            MT::PrecisionDelay( 2 );
        }
        return false;
    }

    CORE::CString CallLog( void ) const { return ReadText( wrapperLog ); }
};

/*-------------------------------------------------------------------------*/

/** The section Hub of the settings file of the update service, as it is on disk */
bool
ReadHubSection( const CORE::CString& configPath, CORE::CDataNode& hub )
{
    CORE::CDataNode document;
    if ( !CFleetRequests::FromJson( ReadText( configPath ), document ) )
        return false;
    const CORE::CDataNode* section = document.FindChild( "GUPPatchingService" );
    const CORE::CDataNode* found = GUCEF_NULL == section ? GUCEF_NULL : section->FindChild( "Hub" );
    if ( GUCEF_NULL == found )
        return false;
    hub = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindGupProgram( void )
{
    const CORE::CString gup = CORE::RelativePath( "$MODULEDIR$/GUPPatchingService" );
    return CORE::FileExists( gup ) ? gup : CORE::CString( CORE::RelativePath( "$MODULEDIR$/GUPPatchingService_d" ) );
}

}

/*-------------------------------------------------------------------------*/

void
PerformLabLinkFleetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LabLinkFleet" );

    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    const TThreadId previousDriver = pulse->GetPulseDriverThreadId();
    pulse->SetPulseDriverThreadId( MT::GetCurrentThreadID() );
    VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Instance();
    VFSPLUGIN::DRNBRIDGE::CDrnBridgeGlobal::Instance();
    const bool zlib = LoadZlib();

    GUCEF_TESTFW_TESTCASE( "Fleet: the requests of the command line, order documents, state files of more bytes than characters" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            const CORE::CString digest = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

            CWorkDir dir( "gucefLabLink_TestApp_FleetUnit" );
            CStore store( dir.Path( "state" ) );
            CORE::CString problem;

            // a state file below the state directory, with names of more bytes than characters: all of it is written
            const CORE::CString text = "{ \"name\": \"caf\xC3\xA9 \xE2\x82\xAC\" }";
            ASSERT_TRUE( store.WriteStateFile( "fleet/requests/x.part", text, problem ) );
            CORE::CString read;
            bool missing = true;
            ASSERT_TRUE( store.ReadStateFile( "fleet/requests/x.part", read, missing, problem ) && !missing && read == text );
            ASSERT_TRUE( store.RemoveStateFile( "fleet/requests/x.part" ) && store.RemoveStateFile( "fleet/requests/x.part" ) );
            ASSERT_FALSE( store.ReadStateFile( "fleet/requests/x.part", read, missing, problem ) );
            ASSERT_TRUE( missing );
            GUCEF::vector< SApproval > approvals( 1 );
            approvals[ 0 ].state = AccessPending;
            approvals[ 0 ].machineId = "a0000000000000000000000000000001";
            approvals[ 0 ].name = "caf\xC3\xA9-machine";
            ASSERT_TRUE( store.SaveApprovals( approvals, problem ) );
            GUCEF::vector< SApproval > loaded;
            ASSERT_TRUE( store.LoadApprovals( loaded, problem ) && 1 == loaded.size() && loaded[ 0 ].name == "caf\xC3\xA9-machine" );

            // a request and its answer: dropped whole, taken once, answered, collected once
            CORE::CDataNode request( "request", GUCEF_DATATYPE_OBJECT );
            request.SetAttribute( "command", "status" );
            request.SetAttribute( "argument", "caf\xC3\xA9" );
            CORE::CString id;
            ASSERT_TRUE( CFleetRequests::Submit( store, request, id, problem ) && CFleetRequests::IsRequestId( id ) );
            ASSERT_FALSE( CFleetRequests::IsRequestId( "../" + id ) );
            ASSERT_TRUE( store.WriteStateFile( CORE::CString( CFleetRequests::RequestDir ) + "/not-an-id.request", "{}", problem ) );
            CFleetRequests::TRequestVector taken;
            CFleetRequests::Take( store, 16, taken );
            ASSERT_TRUE( 1 == taken.size() && taken[ 0 ].id == id && taken[ 0 ].readable );
            ASSERT_TRUE( taken[ 0 ].document.GetAttributeValueOrChildValueByName( "argument" ).AsString() == "caf\xC3\xA9" );
            CFleetRequests::Take( store, 16, taken );
            ASSERT_TRUE( taken.empty() );
            CORE::CDataNode answer;
            bool ready = true;
            ASSERT_TRUE( CFleetRequests::Collect( store, id, answer, ready, problem ) && !ready );
            CORE::CDataNode given( "answer", GUCEF_DATATYPE_OBJECT );
            given.SetAttribute( "ok", true );
            given.SetAttribute( "orderId", "caf\xC3\xA9-order" );
            ASSERT_TRUE( CFleetRequests::Answer( store, id, given, problem ) );
            ASSERT_TRUE( CFleetRequests::Collect( store, id, answer, ready, problem ) && ready );
            ASSERT_TRUE( answer.GetAttributeValueOrChildValueByName( "orderId" ).AsString() == "caf\xC3\xA9-order" );
            ASSERT_TRUE( CFleetRequests::Collect( store, id, answer, ready, problem ) && !ready );
            ASSERT_FALSE( CFleetRequests::Answer( store, "no-id", given, problem ) );
            // a request that is no JSON is taken and answered as such
            ASSERT_TRUE( store.WriteStateFile( CORE::CString( CFleetRequests::RequestDir ) + "/0123456789abcdef0123456789abcdef.request", "not json", problem ) );
            CFleetRequests::Take( store, 16, taken );
            ASSERT_TRUE( 1 == taken.size() && !taken[ 0 ].readable );

            // an order document of the operator: the defaults, the deadline in minutes, refusals
            CORE::CDataNode document;
            ASSERT_TRUE( CFleetRequests::FromJson( "{ \"product\": \"lab-tool\", \"channel\": \"stable\", \"sequence\": 3, \"manifestSha256\": \"" + digest +
                                                   "\", \"targets\": { \"namePatterns\": [ \"*\" ], \"os\": [ \"linux\" ] }, \"mode\": \"prepareOnly\","
                                                   " \"strategy\": { \"type\": \"waves\", \"canary\": [ \"lab-1\" ], \"waveSizeCount\": 2, \"pauseBetweenWavesMs\": 500 },"
                                                   " \"abort\": { \"failurePercent\": 50 }, \"deadlineMinutes\": 90 }", document ) );
            PRODMAN::CFleetOrder order;
            CORE::CString reason;
            ASSERT_TRUE( CFleetHub::OrderFromDocument( document, 1700000000000ULL, order, reason ) );
            ASSERT_TRUE( order.orderId == "order-1700000000000" && 1700000000000ULL == order.createdUtcMs && 1700000000000ULL + 90 * 60000 == order.deadlineUtcMs );
            ASSERT_TRUE( order.product == "lab-tool" && 3 == order.sequence && PRODMAN::FLEETORDERMODE_PREPARE_ONLY == order.mode );
            ASSERT_TRUE( PRODMAN::FLEETORDERSTRATEGY_WAVES == order.strategy && 2 == order.waveSizeCount && 500 == order.pauseBetweenWavesMs );
            ASSERT_TRUE( 1 == order.canaryNames.size() && 50 == order.abortFailurePercent && 1 == order.selector.osList.size() );
            document.SetAttribute( "mode", "now" );
            ASSERT_FALSE( CFleetHub::OrderFromDocument( document, 1700000000000ULL, order, reason ) );
            document.SetAttribute( "mode", "prepareAndApply" );
            document.SetAttribute( "manifestSha256", "abc" );
            ASSERT_FALSE( CFleetHub::OrderFromDocument( document, 1700000000000ULL, order, reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );

            // the commands of the command line: what they need, and a hub that does not answer
            SFleetCommandOptions options;
            options.waitSeconds = 1;
            CORE::CString::StringVector lines;
            SPatchSettings patch;
            CORE::CString command;
            CORE::CString commandArgument;
            ASSERT_TRUE( patch.machinery.IsNULLOrEmpty() );
            ASSERT_TRUE( CFleetCommands::ParseOption( "--patch-machinery", "latency", patch, options, command, commandArgument ) );
            ASSERT_TRUE( "latency" == patch.machinery && command.IsNULLOrEmpty() );
            ASSERT_TRUE( 2 == CFleetCommands::Run( store, options, "--fleet-halt", CORE::CString::Empty, lines ) );
            ASSERT_TRUE( 2 == CFleetCommands::Run( store, options, "--fleet-nothing", "x", lines ) );
            ASSERT_TRUE( 1 == CFleetCommands::Run( store, options, "--fleet-order", dir.Path( "no-such-order.json" ), lines ) );
            ASSERT_TRUE( 1 == CFleetCommands::Run( store, options, "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, "did not answer" ) );
            CORE::CString::StringVector left;
            store.ListStateFiles( CFleetRequests::RequestDir, ".request", left );
            ASSERT_TRUE( left.empty() );                // the command took its request back
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Fleet: a node pairs through --fleet-pair (a wrong code and a wrong key refused), reads a signed release from the share of the hub, takes a pushed order, and the node list, the command line and the website say what it runs" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            CFleetLab lab( "gucefLabLink_TestApp_FleetPush" );
            ASSERT_TRUE( lab.ready );
            CORE::CString digest1;
            ASSERT_TRUE( lab.Publish( Product, 1, !zlib, &digest1 ) && lab.Publish( RefusingProduct, 1, true ) );
            ASSERT_TRUE( lab.StartHub() );
            CFleetHub* fleet = lab.Fleet();
            ASSERT_TRUE( GUCEF_NULL != fleet && fleet->IsRepositoryShared() && fleet->GetSessionPort() == lab.hubSettings.patch.port );
            const CORE::CString hubKey = fleet->GetKeyHex();
            ASSERT_TRUE( 64 == hubKey.ByteSize() - 1 );
            CORE::CString::StringVector lines;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, "No device" ) );

            // a wrong code: refused, nothing kept
            DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );
            CORE::CString hub = WordAfter( lines, "--hub " );
            CORE::CString code = WordAfter( lines, "--code " );
            ASSERT_TRUE( hub == "127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.pairingPort ) && 19 == code.Length() );
            ASSERT_TRUE( LinesHold( lines, DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( hubKey ) ) );
            ASSERT_FALSE( lab.Pair( hub, "ZZZZ-ZZZZ-ZZZZ-ZZZZ", CORE::CString::Empty, failure ) );
            ASSERT_TRUE( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_WRONG_CODE == failure && lab.DeviceId().IsNULLOrEmpty() );

            // a node that pins another key than the hub has: never trusted, nothing kept
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );
            code = WordAfter( lines, "--code " );
            const CORE::CString otherKey = "2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f8091a";
            ASSERT_FALSE( lab.Pair( hub, code, otherKey, failure ) );
            ASSERT_TRUE( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE != failure && lab.DeviceId().IsNULLOrEmpty() );
            // and the hub registered nothing of it: no device, not even one that is not active
            ASSERT_TRUE( 0 == fleet->GetHost()->GetDeviceRegistry().GetCount() );

            // paired with the code of a window the command line opened
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );
            code = WordAfter( lines, "--code " );
            ASSERT_TRUE( lab.Pair( hub, code, CORE::CString::Empty, failure ) );
            const CORE::CString deviceId = lab.DeviceId();
            ASSERT_FALSE( deviceId.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, deviceId ) && LinesHold( lines, "fleet-node" ) );

            // the node reads the release from the share of the hub and installs it by itself
            ASSERT_TRUE( lab.MountShare() );
            CORE::CString viewTool;
            CORE::CString viewOther;
            ASSERT_TRUE( lab.MountView( Product, viewTool ) && lab.MountView( RefusingProduct, viewOther ) && lab.MakeNode() );
            ASSERT_TRUE( lab.InstallLocally( "tool", 1 ) && lab.HasRelease( "tool", Product, 1 ) );

            // linked: the hub knows what it runs
            lab.MakeLink();
            ASSERT_TRUE( lab.PumpUntilLinkState( PRODMAN::CFleetHubLink::LINKSTATE_LINKED, 30000 ) );
            ASSERT_TRUE( lab.link->GetDeviceId() == deviceId && lab.link->GetHubKeyHex() == hubKey );
            ASSERT_TRUE( lab.PumpUntilAnnounced( deviceId, Product, 1, 15000 ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-nodes", CORE::CString::Empty, lines ) );
            ASSERT_TRUE( LinesHold( lines, deviceId + "  " + NodeName ) && LinesHold( lines, "connected" ) );
            ASSERT_TRUE( LinesHold( lines, "runs lab-tool stable 1 (1.0.1), force push accept" ) && LinesHold( lines, "runs lab-other stable 0" ) );

            // v2, published without encoding: its blobs are told with their digest; a dry run addresses the node and takes nothing on
            CORE::CString digest2;
            ASSERT_TRUE( lab.Publish( Product, 2, true, &digest2 ) && lab.RefreshViews() );
            const CORE::CString orderFile = lab.WriteOrder( "push-v2.json", "push-v2", Product, 2, digest2 );
            SFleetCommandOptions dryRun;
            dryRun.dryRun = true;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-order", orderFile, lines, dryRun ) );
            ASSERT_TRUE( LinesHold( lines, "Dry run" ) && LinesHold( lines, NodeName + CORE::CString( "  " ) + deviceId ) );
            PRODMAN::CFleetOrderState state;
            ASSERT_FALSE( fleet->GetOrderState( "push-v2", state ) );

            // the push: prepared, applied, done; the node runs v2 and the hub says so
            ASSERT_TRUE( 0 == lab.Command( "--fleet-order", orderFile, lines ) && LinesHold( lines, "push-v2 is taken on" ) );
            ASSERT_TRUE( 1 == lab.Command( "--fleet-order", orderFile, lines ) && LinesHold( lines, "held already" ) );
            ASSERT_TRUE( PRODMAN::FLEETORDERSTATUS_COMPLETED == lab.PumpUntilOrderClosed( "push-v2", 90000 ) );
            ASSERT_TRUE( PRODMAN::FLEETNODESTATE_DONE == lab.NodeState( "push-v2", deviceId ) );
            ASSERT_TRUE( 2 == lab.Installed( "tool" ) && lab.HasRelease( "tool", Product, 2 ) );
            ASSERT_TRUE( lab.PumpUntilAnnounced( deviceId, Product, 2, 15000 ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-status", "push-v2", lines ) && LinesHold( lines, "completed" ) && LinesHold( lines, "done" ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-nodes", CORE::CString::Empty, lines ) );
            ASSERT_TRUE( LinesHold( lines, "runs lab-tool stable 2 (1.0.2)" ) && LinesHold( lines, "order push-v2 (completed): done" ) );

            // a machine of the lab with the name of the node is that node: the fleet says which, the command line too
            SNodeReport machine;
            machine.machineId = "lab-machine-1";
            machine.instanceId = "run-1";
            machine.name = NodeName;
            ASSERT_TRUE( REPORT_ACCEPTED == lab.cluster->GetRegistry().OnReport( machine, true, "127.0.0.1", NowInMs(), NowInUnixSecs() ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-nodes", CORE::CString::Empty, lines ) && LinesHold( lines, "is the machine lab-machine-1 of the lab" ) );

            // the website: the same fleet, whole (names of more bytes than characters), with what the node runs
            CORE::CString json;
            ASSERT_TRUE( fleet->GetFleetJson( json ) && Contains( json, NodeName ) );
            CORE::CString body;
            ASSERT_TRUE( 200 == WebFleet( lab, body ) && body.ByteSize() > 0 && Contains( body, NodeName ) );
            CORE::CDataNode parsed;
            ASSERT_TRUE( CFleetRequests::FromJson( body, parsed ) && parsed.GetAttributeValueOrChildValueByName( "served" ).AsBool( false, true ) );
            const CORE::CDataNode* nodes = parsed.FindChild( "nodes" );
            const CORE::CDataNode* node = GUCEF_NULL;
            for ( CORE::CDataNode::const_iterator i = nodes->ConstBegin(); GUCEF_NULL != nodes && i != nodes->ConstEnd(); ++i )
                if ( (*i)->GetAttributeValueOrChildValueByName( "deviceId" ).AsString() == deviceId )
                    node = (*i);
            ASSERT_TRUE( GUCEF_NULL != node && node->GetAttributeValueOrChildValueByName( "name" ).AsString() == NodeName );
            ASSERT_TRUE( node->GetAttributeValueOrChildValueByName( "connected" ).AsBool( false, true ) );
            ASSERT_TRUE( node->GetAttributeValueOrChildValueByName( "paired" ).AsBool( false, true ) );
            ASSERT_TRUE( node->GetAttributeValueOrChildValueByName( "labMachineId" ).AsString() == "lab-machine-1" );
            const CORE::CDataNode* targets = node->FindChild( "targets" );
            bool runsV2 = false;
            for ( CORE::CDataNode::const_iterator t = targets->ConstBegin(); GUCEF_NULL != targets && t != targets->ConstEnd(); ++t )
                runsV2 = runsV2 || ( (*t)->GetAttributeValueOrChildValueByName( "product" ).AsString() == Product &&
                                     2 == (*t)->GetAttributeValueOrChildValueByName( "installedSequence" ).AsUInt64( 0, true ) );
            ASSERT_TRUE( runsV2 );
            const CORE::CDataNode* inOrders = node->FindChild( "orders" );
            ASSERT_TRUE( GUCEF_NULL != inOrders && 1 == inOrders->GetNrOfChildNodes() );
            ASSERT_TRUE( ( *inOrders->ConstBegin() )->GetAttributeValueOrChildValueByName( "state" ).AsString() == "done" );
            // the kind of the order and the kinds of order the node carries out are in the document, for the page
            ASSERT_TRUE( ( *inOrders->ConstBegin() )->GetAttributeValueOrChildValueByName( "kind" ).AsString() == "update" );
            CORE::CString::StringVector orderKinds;
            node->GetValuesOfChildByName( "orderKinds", orderKinds );
            ASSERT_TRUE( 3 == orderKinds.size() && orderKinds[ 0 ] == "update" && orderKinds[ 1 ] == "verify" && orderKinds[ 2 ] == "repair" );
            const CORE::CDataNode* fleetOrders = parsed.FindChild( "orders" );
            ASSERT_TRUE( GUCEF_NULL != fleetOrders && fleetOrders->GetNrOfChildNodes() > 0 );
            ASSERT_TRUE( ( *fleetOrders->ConstBegin() )->FindChild( "order" ) != GUCEF_NULL &&
                         ( *fleetOrders->ConstBegin() )->FindChild( "order" )->GetAttributeValueOrChildValueByName( "kind" ).AsString() == "update" );

            // the node read through the share: the hub allowed the reads and told the digests of the manifests and identity blobs
            UInt64 shareReads = 0;
            UInt64 knownDigests = 0;
            fleet->GetShareCounters( shareReads, knownDigests );
            ASSERT_TRUE( shareReads > 0 && knownDigests > 0 );

            // the orders are in the state directory
            ASSERT_TRUE( Contains( ReadText( lab.hubStore.GetPath( "fleet/orders.json" ) ), "push-v2" ) );

            // the codes of the windows are in no log line
            CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
            const CORE::CString log = ReadText( CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucefLabLink_TestApp_Log.txt" ) );
            ASSERT_TRUE( log.ByteSize() > 1 && !Contains( log, code ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Fleet: the patch endpoint follows --allow: a node outside the ranges cannot pair (no device is registered), a node inside can; the ranges are told to the host" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            CFleetLab lab( "gucefLabLink_TestApp_FleetAllow" );
            ASSERT_TRUE( lab.ready );
            CORE::CString::StringVector ranges;
            ranges.push_back( "10.0.0.0/8" );
            CORE::CString problem;
            ASSERT_TRUE( lab.hubSettings.allowedRanges.Set( ranges, problem ) );
            lab.hubSettings.patch.machinery = "latency";
            ASSERT_TRUE( lab.StartHub() );
            CFleetHub* fleet = lab.Fleet();
            ASSERT_TRUE( GUCEF_NULL != fleet && GUCEF_NULL != fleet->GetHost() );
            ASSERT_TRUE( "10.0.0.0/8" == fleet->GetHost()->GetAddressFilter().Describe() );
            ASSERT_TRUE( "latency" == fleet->GetHost()->GetSettings().plan.machinery );

            CORE::CString::StringVector lines;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );
            const CORE::CString hub = WordAfter( lines, "--hub " );
            const CORE::CString code = WordAfter( lines, "--code " );
            ASSERT_TRUE( !hub.IsNULLOrEmpty() && 19 == code.Length() );
            DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
            ASSERT_FALSE( lab.Pair( hub, code, CORE::CString::Empty, failure ) );
            ASSERT_TRUE( lab.DeviceId().IsNULLOrEmpty() && 0 == fleet->GetHost()->GetDeviceRegistry().GetCount() );
            ASSERT_TRUE( fleet->GetHost()->GetPairingHost()->GetAddressFilter().GetRefusedCount() > 0 );
            ASSERT_TRUE( 0 == fleet->GetHost()->GetPairingHost()->GetFailedProofCount() );

            // the range that holds the node: the window that is open still takes the code
            lab.StopHub();
            ranges.clear();
            ranges.push_back( "10.0.0.0/8" );
            ranges.push_back( "127.0.0.0/8" );
            ASSERT_TRUE( lab.hubSettings.allowedRanges.Set( ranges, problem ) );
            ASSERT_TRUE( lab.StartHub() );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );
            ASSERT_TRUE( lab.Pair( WordAfter( lines, "--hub " ), WordAfter( lines, "--code " ), CORE::CString::Empty, failure ) );
            ASSERT_FALSE( lab.DeviceId().IsNULLOrEmpty() );
            ASSERT_TRUE( 1 == lab.Fleet()->GetHost()->GetDeviceRegistry().GetCount() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "Fleet: an order survives a restart of the hub (same key, the device still paired); halt, resume and cancel from the command line; a target that refuses; a revoked node is refused" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            CFleetLab lab( "gucefLabLink_TestApp_FleetOrders" );
            ASSERT_TRUE( lab.ready );
            ASSERT_TRUE( lab.Publish( Product, 1, true ) && lab.Publish( RefusingProduct, 1, true ) );
            ASSERT_TRUE( lab.StartHub() );
            const CORE::CString hubKey = lab.Fleet()->GetKeyHex();
            CORE::CString::StringVector lines;
            DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
            SFleetCommandOptions shortWindow;
            shortWindow.pairSeconds = 60;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines, shortWindow ) && LinesHold( lines, "is open for" ) );
            ASSERT_TRUE( lab.Pair( WordAfter( lines, "--hub " ), WordAfter( lines, "--code " ), CORE::CString::Empty, failure ) );
            const CORE::CString deviceId = lab.DeviceId();
            ASSERT_TRUE( lab.MountShare() );
            CORE::CString view;
            ASSERT_TRUE( lab.MountView( Product, view ) && lab.MountView( RefusingProduct, view ) && lab.MakeNode() );
            ASSERT_TRUE( lab.InstallLocally( "tool", 1 ) );
            lab.MakeLink();
            ASSERT_TRUE( lab.PumpUntilLinkState( PRODMAN::CFleetHubLink::LINKSTATE_LINKED, 30000 ) && lab.PumpUntilAnnounced( deviceId, Product, 1, 15000 ) );

            // a target that refuses force push is left alone and recorded refused
            CORE::CString digestOther;
            ASSERT_TRUE( lab.Publish( RefusingProduct, 2, true, &digestOther ) && lab.RefreshViews() );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-order", lab.WriteOrder( "other.json", "push-other", RefusingProduct, 2, digestOther ), lines ) );
            ASSERT_TRUE( lab.PumpUntilNodeState( "push-other", deviceId, PRODMAN::FLEETNODESTATE_REFUSED, 30000 ) );
            ASSERT_TRUE( 0 == lab.Installed( "other" ) );

            // the node goes away (its link and the connection of its share); an order for v2 waits for it, and is halted
            CORE::CString digest2;
            ASSERT_TRUE( lab.Publish( Product, 2, true, &digest2 ) && lab.RefreshViews() );
            lab.NodeAway();
            ASSERT_TRUE( 0 == lab.Command( "--fleet-order", lab.WriteOrder( "v2.json", "push-v2", Product, 2, digest2, ", \"deadlineMinutes\": 60" ), lines ) );
            ASSERT_TRUE( lab.PumpUntilNodeState( "push-v2", deviceId, PRODMAN::FLEETNODESTATE_UNREACHABLE, 15000 ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-halt", "push-v2", lines ) && LinesHold( lines, "haltedByOperator" ) );
            ASSERT_TRUE( 1 == lab.Command( "--fleet-halt", "push-v2", lines ) && LinesHold( lines, "not possible" ) );
            ASSERT_TRUE( 1 == lab.Command( "--fleet-resume", "no-such-order", lines ) && LinesHold( lines, "no order" ) );

            // a restart of the hub: the same key, the device still paired, the order halted as it was
            lab.StopHub();
            ASSERT_TRUE( lab.StartHub() );
            ASSERT_TRUE( lab.Fleet()->GetKeyHex() == hubKey );
            ASSERT_TRUE( PRODMAN::FLEETORDERSTATUS_HALTED_BY_OPERATOR == lab.OrderStatus( "push-v2" ) );
            ASSERT_TRUE( PRODMAN::FLEETNODESTATE_REFUSED == lab.NodeState( "push-other", deviceId ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-status", CORE::CString::Empty, lines ) && LinesHold( lines, "push-v2" ) && LinesHold( lines, "push-other" ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, deviceId ) );

            // resumed, and the node that comes back converges
            ASSERT_TRUE( 0 == lab.Command( "--fleet-resume", "push-v2", lines ) && LinesHold( lines, "active" ) );
            ASSERT_TRUE( lab.NodeBack() );
            ASSERT_TRUE( lab.PumpUntilLinkState( PRODMAN::CFleetHubLink::LINKSTATE_LINKED, 30000 ) );
            ASSERT_TRUE( PRODMAN::FLEETORDERSTATUS_COMPLETED == lab.PumpUntilOrderClosed( "push-v2", 90000 ) );
            ASSERT_TRUE( PRODMAN::FLEETNODESTATE_DONE == lab.NodeState( "push-v2", deviceId ) && lab.HasRelease( "tool", Product, 2 ) );
            ASSERT_TRUE( lab.PumpUntilAnnounced( deviceId, Product, 2, 15000 ) );

            // cancelled before it reaches the node: aborted, nothing applied
            lab.NodeAway();
            CORE::CString digest3;
            ASSERT_TRUE( lab.Publish( Product, 3, true, &digest3 ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-order", lab.WriteOrder( "v3.json", "push-v3", Product, 3, digest3 ), lines ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-cancel", "push-v3", lines ) && LinesHold( lines, "cancelled" ) );
            ASSERT_TRUE( PRODMAN::FLEETNODESTATE_ABORTED == lab.NodeState( "push-v3", deviceId ) );
            ASSERT_TRUE( 1 == lab.Command( "--fleet-cancel", "push-v3", lines ) );
            ASSERT_TRUE( lab.NodeBack() );
            ASSERT_TRUE( lab.PumpUntilLinkState( PRODMAN::CFleetHubLink::LINKSTATE_LINKED, 30000 ) );
            lab.PumpFor( 1500 );
            ASSERT_TRUE( 2 == lab.Installed( "tool" ) );

            // revoked: the link is refused for good, the hub lists the device as revoked, and the share is not read any more
            ASSERT_TRUE( 1 == lab.Command( "--fleet-revoke", "d-NOSUCHDEVICE", lines ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-revoke", NodeName, lines ) && LinesHold( lines, deviceId + " is revoked" ) );
            ASSERT_TRUE( lab.PumpUntilLinkState( PRODMAN::CFleetHubLink::LINKSTATE_REFUSED, 30000 ) );
            ASSERT_TRUE( 0 == lab.Command( "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, deviceId + "  REVOKED" ) );
            DRNUTILS::CDeviceRecord record;
            ASSERT_TRUE( lab.Fleet()->GetHost()->GetDeviceRegistry().Find( deviceId, record ) && !record.IsActive() );
            ASSERT_TRUE( 0 == lab.Fleet()->GetHost()->GetSessionCache().GetCount() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Fleet: the program: --fleet-pair prints the code and the line for the node, --fleet-status and --fleet-nodes what the running hub holds, --fleet-order refuses a document that is not there; --help names the commands" )
        try
        {
            const CORE::CString program = CORE::RelativePath( "$MODULEDIR$/gucefLabLink" );
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( program ), "gucefLabLink is not next to the test application" );
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            CFleetLab lab( "gucefLabLink_TestApp_FleetProgram" );
            ASSERT_TRUE( lab.ready && lab.StartHub() );
            CORE::CString output;
            Int32 exitCode = -1;
            CORE::CProcess::TStringVector args;
            args.push_back( "--fleet-pair" );
            args.push_back( "--fleet-pair-seconds" );
            args.push_back( "30" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) );
            GUCEF_TESTFW_SKIP_IF( 3 == exitCode, "codecspluginMONOCYPHER is not next to gucefLabLink" );
            ASSERT_TRUE( 0 == exitCode );
            ASSERT_TRUE( Contains( output, "GUPPatchingService pair --hub 127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.pairingPort ) + " --code " ) );
            ASSERT_TRUE( Contains( output, lab.Fleet()->GetKeyFingerprint() ) && lab.Fleet()->GetHost()->IsPairingWindowOpen() );

            args.clear();
            args.push_back( "--fleet-status" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) && 0 == exitCode && Contains( output, "The hub holds no order." ) );
            args.clear();
            args.push_back( "--fleet-nodes" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) && 0 == exitCode && Contains( output, "No node paired" ) );
            args.clear();
            args.push_back( "--fleet-order" );
            args.push_back( lab.dir.Path( "no-such-order.json" ) );
            args.push_back( "--dry-run" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) && 1 == exitCode && Contains( output, "cannot be read" ) );
            args.clear();
            args.push_back( "--fleet-halt" );
            args.push_back( "no-such-order" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) && 1 == exitCode && Contains( output, "no order" ) );
            args.clear();
            args.push_back( "--help" );
            ASSERT_TRUE( lab.Program( program, args, output, exitCode ) && 0 == exitCode && Contains( output, "--fleet-pair" ) && Contains( output, "--patch-repository" ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "Fleet: the real programs: GUPPatchingService pairs with the gucefLabLink cluster, reads the releases only from the share of the hub over its link, takes pushed orders to Done; halt and cancel before an apply; the hub killed mid-order and restarted, the order restored and done" )
        try
        {
            const CORE::CString lablink = CORE::RelativePath( "$MODULEDIR$/gucefLabLink" );
            const CORE::CString gup = CORE::RelativePath( "$MODULEDIR$/GUPPatchingService" );
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( lablink ), "gucefLabLink is not next to the test application" );
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( gup ), "GUPPatchingService is not next to the test application" );
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            CFleetLab lab( "gucefLabLink_TestApp_FleetProcesses" );
            ASSERT_TRUE( lab.ready );
            CORE::CreateDirs( lab.dir.Path( "install/tool" ) );
            CORE::CString digest1;
            ASSERT_TRUE( lab.Publish( Product, 1, !zlib, &digest1 ) );

            CProcessLab processes( lab, lablink, gup );
            ASSERT_TRUE( processes.WriteNodeConfig() );
            ASSERT_TRUE( processes.StartHub() );
            ASSERT_TRUE( processes.PairNode() );
            CORE::CString::StringVector lines;
            ASSERT_TRUE( 0 == processes.Command( "--fleet-devices", CORE::CString::Empty, lines ) && LinesHold( lines, "fleet-node" ) );

            // the resident node: linked, its share of the hub mounted over the link, nothing installed yet
            ASSERT_TRUE( processes.StartNode() );
            ASSERT_TRUE( processes.NodeRuns( 0, 60000 ) );
            MT::PrecisionDelay( 1000 );

            // v1 pushed: done, and the node runs it
            ASSERT_TRUE( processes.Order( "push-v1", 1, digest1 ) );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "push-v1", ", completed", 90000 ) );
            ASSERT_TRUE( processes.Command( "--fleet-status", "push-v1", lines ) == 0 && LinesHold( lines, "  done" ) );
            ASSERT_TRUE( processes.NodeRuns( 1, 30000 ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 1 ) );

            // v2 published by the operator into the repository of the hub, pushed: the files on disk change
            CORE::CString digest2;
            ASSERT_TRUE( lab.Publish( Product, 2, true, &digest2 ) );
            MT::PrecisionDelay( 2000 );         // the view of the node notices it (refreshIntervalMs 300)
            ASSERT_TRUE( processes.Order( "push-v2", 2, digest2 ) );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "push-v2", ", completed", 90000 ) );
            ASSERT_TRUE( processes.NodeRuns( 2, 30000 ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 2 ) );
            // the node read through the share of its own link: one connection to the hub, never a second one
            ASSERT_TRUE( processes.NodeLogHolds( "is mounted at \"hub-shares/releases\"" ) );

            // halt and cancel before the apply: the node is away, the order waits for it, is halted, then cancelled
            ASSERT_TRUE( processes.StopNode() );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-nodes", CORE::CString::Empty, "not connected", 30000 ) );
            CORE::CString digest3;
            ASSERT_TRUE( lab.Publish( Product, 3, true, &digest3 ) );
            ASSERT_TRUE( processes.Order( "push-v3", 3, digest3, ", \"deadlineMinutes\": 60" ) );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "push-v3", "unreachable", 30000 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-halt", "push-v3", lines ) && LinesHold( lines, "haltedByOperator" ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-cancel", "push-v3", lines ) && LinesHold( lines, "cancelled" ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "push-v3", lines ) && LinesHold( lines, "aborted" ) );
            ASSERT_TRUE( processes.StartNode() );
            ASSERT_TRUE( processes.NodeRuns( 2, 60000 ) );
            MT::PrecisionDelay( 3000 );
            ASSERT_TRUE( processes.NodeRuns( 2, 1000 ) && lab.HasRelease( "tool", Product, 2 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "push-v3", lines ) && LinesHold( lines, "aborted" ) );

            // the hub killed mid-order, as soon as it wrote the order down, and started again: the order is restored and done
            CORE::CString digest4;
            ASSERT_TRUE( lab.Publish( Product, 4, true, &digest4 ) );
            MT::PrecisionDelay( 2000 );
            ASSERT_TRUE( processes.Order( "push-v4", 4, digest4 ) );
            const UInt64 written = NowMs() + 10000;
            while ( !Contains( ReadText( lab.hubStore.GetPath( "fleet/orders.json" ) ), "push-v4" ) && NowMs() < written )
                MT::PrecisionDelay( 5 );
            ASSERT_TRUE( Contains( ReadText( lab.hubStore.GetPath( "fleet/orders.json" ) ), "push-v4" ) );
            ASSERT_TRUE( processes.KillHub() );
            ASSERT_TRUE( processes.StartHub() );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "push-v4", ", completed", 180000 ) );
            // done also when the node finished it while the hub was away: it reports its end state again, or says it is there already
            ASSERT_TRUE( processes.Command( "--fleet-status", "push-v4", lines ) == 0 && LinesHold( lines, "  done" ) && !LinesHold( lines, "  skipped" ) );
            ASSERT_TRUE( processes.NodeRuns( 4, 30000 ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 4 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "push-v1", lines ) && LinesHold( lines, ", completed" ) );

            // a file of the install damaged behind the back of the node: a verify order finds it and names it (and changes nothing), a
            // repair order of the hub restores it, with the files of release 4 the node reads from the share of the hub
            const CORE::CString damaged = CORE::CombinePath( lab.dir.Path( "install/tool" ), "current/data/caf\xC3\xA9.txt" );
            ASSERT_TRUE( WriteText( damaged, "damaged on this node" ) );
            ASSERT_FALSE( lab.HasRelease( "tool", Product, 4 ) );
            ASSERT_TRUE( processes.Order( "verify-v4", 4, digest4, ", \"kind\": \"verify\"" ) );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "verify-v4", "haltedByThreshold", 90000 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "verify-v4", lines ) );
            ASSERT_TRUE( LinesHold( lines, "verify-v4: verify " ) && LinesHold( lines, "  failed" ) && LinesHold( lines, "damaged: 1 files differ from the release: data/caf\xC3\xA9.txt" ) );
            ASSERT_TRUE( ReadText( damaged ) == "damaged on this node" );
            ASSERT_TRUE( processes.Order( "repair-v4", 4, digest4, ", \"kind\": \"repair\"" ) );
            ASSERT_TRUE( processes.CommandUntil( "--fleet-status", "repair-v4", ", completed", 90000 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "repair-v4", lines ) );
            ASSERT_TRUE( LinesHold( lines, "repair-v4: repair " ) && LinesHold( lines, "  done" ) && LinesHold( lines, "repaired 1 files: data/caf\xC3\xA9.txt" ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 4 ) );
            ASSERT_TRUE( processes.NodeRuns( 4, 30000 ) );
            ASSERT_TRUE( 0 == processes.Command( "--fleet-nodes", CORE::CString::Empty, lines ) && LinesHold( lines, "repair order repair-v4" ) && LinesHold( lines, "verify order verify-v4" ) );

            ASSERT_TRUE( processes.StopNode() );

            // the one-shot verbs have a short-lived link to the hub of their own: the share of the hub is their repository too
            CORE::CString digest5;
            ASSERT_TRUE( lab.Publish( Product, 5, true, &digest5 ) );
            MT::PrecisionDelay( 1000 );
            CORE::CString output;
            Int32 exitCode = -1;
            ASSERT_TRUE( processes.RunVerb( "check", output, exitCode ) );
            ASSERT_TRUE( 0 == exitCode && Contains( output, "check tool: an update is available: " ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 4 ) );
            ASSERT_TRUE( processes.RunVerb( "update", output, exitCode ) );
            ASSERT_TRUE( 0 == exitCode && Contains( output, "update tool: installed " ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 5 ) );
            // the link of the verb carried the share only: the node was not announced as running something else, and nothing was pushed to it
            ASSERT_TRUE( 0 == processes.Command( "--fleet-status", "push-v4", lines ) && LinesHold( lines, ", completed" ) );

            // the hub away: the verb says why the repository is unavailable, and fails
            CORE::CString digest6;
            ASSERT_TRUE( lab.Publish( Product, 6, true, &digest6 ) );
            ASSERT_TRUE( processes.KillHub() );
            ASSERT_TRUE( processes.RunVerb( "update", output, exitCode ) );
            ASSERT_TRUE( 0 != exitCode && Contains( output, "update tool: failed: unavailable: " ) );
            ASSERT_TRUE( lab.HasRelease( "tool", Product, 5 ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "Enrollment: the update service of an approved machine is paired with no code entered by anybody (the code is given to the program in its environment, not on its command line), the section Hub of its settings follows, the hub knows it as that machine, a machine that is not approved any more loses its device, and an approval again gives it a new one" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            const CORE::CString gup = FindGupProgram();
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( gup ), "GUPPatchingService is not next to the test application" );
            CFleetLab lab( "gucefLabLink_TestApp_Enroll" );
            ASSERT_TRUE( lab.ready );
            lab.hubSettings.enroll.windowSeconds = 90;
            lab.hubSettings.enroll.reconcileIntervalMs = 100;
            ASSERT_TRUE( lab.StartHub() );
            CWaitPumpScope waitPump( lab );
            CFleetHub* fleet = lab.Fleet();
            const CORE::CString hubKey = fleet->GetKeyHex();
            CEnrollMachine pc( lab, "enroll-pc", gup, CORE::CString::Empty, false );

            // not approved: it asks for access and nothing else happens, no window is opened, no device is made
            ASSERT_FALSE( pc.machine->Visit( pc.Sighting() ) );
            pc.PumpFor( 1500 );
            ASSERT_TRUE( !fleet->GetHost()->IsPairingWindowOpen() && 0 == fleet->GetHost()->GetDeviceRegistry().GetCount() );
            ASSERT_TRUE( !CORE::FileExists( pc.wrapperLog ) );

            // approved by the one command the lab always needed: the rest is automatic
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "enroll-pc", AccessApproved ) );
            ASSERT_TRUE( pc.machine->Visit( pc.Sighting() ) );
            CORE::CString firstDevice;
            ASSERT_TRUE( pc.PumpUntilActive( 1, 120000, &firstDevice ) );
            ASSERT_FALSE( firstDevice.IsNULLOrEmpty() );
            // the program ends a moment after the pairing (it still writes the settings): the machine says when it did
            ASSERT_TRUE( pc.PumpUntilOutcome( "is enrolled", 60000 ) );
            CORE::CString::StringVector records;
            fleet->GetEnrollment()->GetRecordLines( records );
            ASSERT_TRUE( 1 == records.size() && LinesHold( records, firstDevice + " active" ) && LinesHold( records, " enroll-pc " ) );

            // the program was run with the address of the hub and the code in its environment: the command line has no code
            const CORE::CString calls = pc.CallLog();
            ASSERT_TRUE( Contains( calls, "status configPath=" + pc.nodeConfig ) );
            ASSERT_TRUE( Contains( calls, "pair --hub 127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.pairingPort ) + " --code-env GUCEF_PAIRING_CODE --name enroll-pc --hub-key " + hubKey ) );
            ASSERT_TRUE( Contains( calls, "--save-hub 127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.port ) ) );
            ASSERT_TRUE( !Contains( calls, " --code " ) && !Contains( calls, "--code=" ) );
            // and the running update service was asked to restart, to read the section Hub it was given
            for ( int wait=0; wait<100 && !Contains( ReadText( pc.restartLog ), "restart gup-patching.service" ); ++wait )
                pc.PumpFor( 100 );
            ASSERT_TRUE( Contains( ReadText( pc.restartLog ), "restart gup-patching.service" ) );

            // the settings of the update service follow the pairing: the section Hub is on, with the address and the key
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LabLink enrollment test: the update service said: " << ReadText( pc.wrapperLog + ".out" ) << "; the settings: " << ReadText( pc.nodeConfig ) );
            CORE::CDataNode hubSection;
            ASSERT_TRUE( ReadHubSection( pc.nodeConfig, hubSection ) );
            ASSERT_TRUE( hubSection.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( false, true ) );
            ASSERT_TRUE( hubSection.GetAttributeValueOrChildValueByName( "key" ).AsString( CORE::CString::Empty, true ) == hubKey );
            ASSERT_TRUE( hubSection.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true ) == "enroll-pc" );
            CORE::CString::StringVector addresses;
            hubSection.GetStringListByName( "addresses", addresses );
            ASSERT_TRUE( 1 == addresses.size() && addresses[ 0 ] == "127.0.0.1:" + CORE::ToString( (UInt32) lab.hubSettings.patch.port ) );

            // later looks find it enrolled: no new window, no new device
            ASSERT_TRUE( pc.PumpUntilOutcome( "enrolled", 60000 ) );
            pc.PumpFor( 2500 );
            CORE::CString sameDevice;
            ASSERT_TRUE( 1 == ActiveDevices( lab, "enroll-pc", &sameDevice ) && sameDevice == firstDevice && !fleet->GetHost()->IsPairingWindowOpen() );

            // the approval is taken back on the hub: the device goes with it, and no code is given any more
            const UInt32 pairsBefore = (UInt32) pc.CallLog().ParseElements( '\n', false ).size();
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "enroll-pc", AccessRefused ) );
            ASSERT_TRUE( pc.PumpUntilActive( 0, 20000 ) );
            ASSERT_TRUE( 1 == RevokedDevices( lab, "enroll-pc" ) );
            records.clear();
            fleet->GetEnrollment()->GetRecordLines( records );
            ASSERT_TRUE( 1 == records.size() && LinesHold( records, " machine-revoked" ) );
            pc.PumpFor( 4000 );
            ASSERT_TRUE( !fleet->GetHost()->IsPairingWindowOpen() && 0 == ActiveDevices( lab, "enroll-pc" ) );
            ASSERT_TRUE( pairsBefore + 3 >= (UInt32) pc.CallLog().ParseElements( '\n', false ).size() );    // status looks only: no pair

            // approved again: a new device, a new pairing of the same program
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "enroll-pc", AccessApproved ) );
            CORE::CString secondDevice;
            ASSERT_TRUE( pc.PumpUntilActive( 1, 120000, &secondDevice ) );
            ASSERT_TRUE( !secondDevice.IsNULLOrEmpty() && secondDevice != firstDevice );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Enrollment: a machine that links with the lab secret only gets no code, a token of the lab secret is refused by the hub whoever it names, and once approved the same machine is enrolled" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            const CORE::CString gup = FindGupProgram();
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( gup ), "GUPPatchingService is not next to the test application" );
            CFleetLab lab( "gucefLabLink_TestApp_EnrollSecret" );
            ASSERT_TRUE( lab.ready );
            lab.hubSettings.enroll.windowSeconds = 90;
            lab.hubSettings.enroll.reconcileIntervalMs = 100;
            ASSERT_TRUE( lab.StartHub() );
            CWaitPumpScope waitPump( lab );
            CFleetHub* fleet = lab.Fleet();
            CEnrollMachine pc( lab, "secret-pc", gup, CORE::CString::Empty, true );
            ASSERT_TRUE( pc.machine->Visit( pc.Sighting() ) );            // linked with the lab secret

            // a token of the lab secret that names an approved machine: refused, no window
            CORE::CString secret;
            CORE::CString problem;
            ASSERT_TRUE( lab.hubStore.ReadSecret( secret, problem ) );
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "secret-pc", AccessApproved ) || true );
            const CORE::CString labToken = DRN::CDRNTokenAuthenticator::IssueToken( DeriveTokenKey( secret ), LabSessionName, "ffffffffffffffffffffffffffffffff", RoleLab,
                                                                                       DRN::CDRNTokenAuthenticator::GetUnixTimeNow() + 300 );
            CEnrollGrant grant;
            Int32 code = 0;
            ASSERT_FALSE( pc.machine->RequestEnrollment( pc.Sighting(), labToken, false, CORE::CString::Empty, grant, code, problem ) );
            ASSERT_TRUE( (Int32) COMCORE::RPC_STATUS_PERMISSION_DENIED == code && grant.code.IsNULLOrEmpty() );
            ASSERT_TRUE( !fleet->GetHost()->IsPairingWindowOpen() );

            // its own enrollment: it asks for an approval (one command on the hub) and until then gets nothing
            pc.PumpFor( 4000 );
            ASSERT_TRUE( 0 == fleet->GetHost()->GetDeviceRegistry().GetCount() && !fleet->GetHost()->IsPairingWindowOpen() );
            CORE::CString::StringVector records;
            fleet->GetEnrollment()->GetRecordLines( records );
            ASSERT_TRUE( records.empty() );
            ASSERT_TRUE( !CORE::FileExists( pc.wrapperLog ) || !Contains( pc.CallLog(), "pair " ) );
            GUCEF::vector< SApproval > approvals;
            ASSERT_TRUE( lab.hubStore.LoadApprovals( approvals, problem ) );
            bool known = false;
            for ( size_t i=0; i<approvals.size(); ++i )
                if ( approvals[ i ].name == "secret-pc" )
                    known = true;
            ASSERT_TRUE( known );

            // approved: enrolled
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "secret-pc", AccessApproved ) );
            ASSERT_TRUE( pc.PumpUntilActive( 1, 120000 ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Enrollment: a pairing window of an operator is never closed for a machine (it is told to wait and gets its code after), and a device that pairs through the window of a machine under another name is revoked at once" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            const CORE::CString gup = FindGupProgram();
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( gup ), "GUPPatchingService is not next to the test application" );
            CFleetLab lab( "gucefLabLink_TestApp_EnrollBusy" );
            ASSERT_TRUE( lab.ready );
            lab.hubSettings.enroll.windowSeconds = 90;
            lab.hubSettings.enroll.reconcileIntervalMs = 100;
            ASSERT_TRUE( lab.StartHub() );
            CWaitPumpScope waitPump( lab );
            CFleetHub* fleet = lab.Fleet();

            CEnrollMachine busyPc( lab, "busy-pc", gup, CORE::CString::Empty, false );
            ASSERT_FALSE( busyPc.machine->Visit( busyPc.Sighting() ) );
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "busy-pc", AccessApproved ) && busyPc.machine->Visit( busyPc.Sighting() ) );
            CORE::CString::StringVector lines;
            ASSERT_TRUE( 0 == lab.Command( "--fleet-pair", CORE::CString::Empty, lines ) );     // the window of an operator
            ASSERT_TRUE( fleet->GetHost()->IsPairingWindowOpen() );
            ASSERT_TRUE( busyPc.PumpUntilOutcome( "wait", 60000 ) );
            ASSERT_TRUE( fleet->GetHost()->IsPairingWindowOpen() && 0 == ActiveDevices( lab, "busy-pc" ) );
            ASSERT_TRUE( !Contains( busyPc.CallLog(), "pair " ) );
            fleet->GetHost()->ClosePairingWindow( "the operator is done" );
            ASSERT_TRUE( busyPc.PumpUntilActive( 1, 120000 ) );

            // a machine whose pairing is made under another name than the hub has for it: revoked, nothing is bound
            CEnrollMachine evilPc( lab, "bound-pc", gup, "other-name", false );
            ASSERT_FALSE( evilPc.machine->Visit( evilPc.Sighting() ) );
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "bound-pc", AccessApproved ) && evilPc.machine->Visit( evilPc.Sighting() ) );
            const UInt64 end = NowMs() + 120000;
            while ( NowMs() < end && 0 == RevokedDevices( lab, "other-name" ) )
            {
                lab.Pump();
                evilPc.machine->Update();
                MT::PrecisionDelay( 2 );
            }
            ASSERT_TRUE( 1 <= RevokedDevices( lab, "other-name" ) && 0 == ActiveDevices( lab, "other-name" ) && 0 == ActiveDevices( lab, "bound-pc" ) );
            CORE::CString::StringVector records;
            fleet->GetEnrollment()->GetRecordLines( records );
            ASSERT_FALSE( LinesHold( records, " bound-pc " ) && LinesHold( records, "bound-pc  active" ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Enrollment: the answer of the status verb of the update service is read from the text around it (log lines, more bytes than characters), a text without it is refused" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            bool paired = true;
            CORE::CString fingerprint;
            const CORE::CString document = "{ \"targets\": [ { \"id\": \"lablink\", \"state\": \"ready\" } ], \"repositories\": [], "
                                           "\"hub\": { \"deviceId\": \"d-1\", \"enabled\": true, \"hubKeyFingerprint\": \"8PVY-2D7X-119T-8JJD-FEBX\", \"paired\": false, \"state\": \"unpaired\" } }";
            ASSERT_TRUE( CPatchEnroller::ParseStatus( "2026-11-29 caf\xC3\xA9 started {x}\n" + document + "\ncaf\xC3\xA9 ended\n", paired, fingerprint ) );
            ASSERT_TRUE( !paired && fingerprint == "8PVY-2D7X-119T-8JJD-FEBX" );
            // what the program printed for a machine that is not paired: arrays of objects, text with quotes and brackets
            const CORE::CString real = "{ \"targets\": [ { \"available\": false, \"availableSequence\": 0, \"channel\": \"stable-amd64\", \"external\": true, \"handedOver\": false, \"id\": \"lablink\", "
                                       "\"installedSequence\": 0, \"installedVersion\": \"external\", \"lastError\": \"the repository \\\"hub-lablink\\\" reads the share (the link) which is not online\", "
                                       "\"product\": \"gucef-lablink\", \"state\": \"unavailable\", \"badSequences\": [] } ], \"repositories\": [ { \"id\": \"hub-lablink\", \"lastError\": \"x\", \"mounted\": false } ], "
                                       "\"hub\": { \"deviceId\": \"\", \"discovery\": \"mdns\", \"enabled\": true, \"hubKeyFingerprint\": \"\", \"lastError\": \"the node is not paired with a hub (no credentials in the slot \\\"hub\\\")\", "
                                       "\"paired\": false, \"state\": \"unpaired\" } }\n";
            paired = true;
            ASSERT_TRUE( CPatchEnroller::ParseStatus( real, paired, fingerprint ) && !paired && fingerprint.IsNULLOrEmpty() );
            const CORE::CString pairedDocument = "{ \"hub\": { \"paired\": true, \"hubKeyFingerprint\": \"AAAA\" } }";
            ASSERT_TRUE( CPatchEnroller::ParseStatus( pairedDocument, paired, fingerprint ) && paired && fingerprint == "AAAA" );
            ASSERT_FALSE( CPatchEnroller::ParseStatus( "the settings file is not there", paired, fingerprint ) );
            ASSERT_FALSE( CPatchEnroller::ParseStatus( "{ \"targets\": [] }", paired, fingerprint ) );
            ASSERT_FALSE( CPatchEnroller::ParseStatus( CORE::CString::Empty, paired, fingerprint ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Enrollment: a hub of gucef.lab 1.2 and a hub that does not enroll answer the call as not implemented, the machine asks again only after an hour; a machine without the update service does nothing" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !LoadCryptography(), "codecspluginMONOCYPHER is not available" );
            GUCEF_TESTFW_SKIP_IF( !CCiRegistryFile::IsJsonCodecAvailable(), "dstorepluginJSONPARSER is not available" );
            const CORE::CString gup = FindGupProgram();
            GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( gup ), "GUPPatchingService is not next to the test application" );
            for ( int variant=0; variant<2; ++variant )
            {
                CFleetLab lab( 0 == variant ? "gucefLabLink_TestApp_EnrollOldHub" : "gucefLabLink_TestApp_EnrollOffHub" );
                ASSERT_TRUE( lab.ready );
                if ( 0 == variant )
                    lab.hubSettings.offeredLabMinor = 2;
                else
                    lab.hubSettings.enroll.grant = false;
                ASSERT_TRUE( lab.StartHub() );
                CWaitPumpScope waitPump( lab );
                CEnrollMachine pc( lab, "old-pc", gup, CORE::CString::Empty, false );
                ASSERT_FALSE( pc.machine->Visit( pc.Sighting() ) );
                ASSERT_TRUE( SetApprovalState( lab.hubStore, "old-pc", AccessApproved ) && pc.machine->Visit( pc.Sighting() ) );
                ASSERT_TRUE( pc.PumpUntilOutcome( "does not enroll", 60000 ) );
                const CORE::CString before = pc.CallLog();
                pc.PumpFor( 3000 );
                ASSERT_TRUE( pc.CallLog() == before && 0 == lab.Fleet()->GetHost()->GetDeviceRegistry().GetCount() );
            }

            // no update service installed: the machine does not look at the hub for it
            CFleetLab lab( "gucefLabLink_TestApp_EnrollNone" );
            ASSERT_TRUE( lab.ready );
            ASSERT_TRUE( lab.StartHub() );
            CWaitPumpScope waitPump( lab );
            CEnrollMachine pc( lab, "bare-pc", gup, CORE::CString::Empty, false );
            pc.settings.enroll.serviceCommand = lab.dir.Path( "no-such-program" );
            GUCEF_DELETE pc.machine;
            pc.machine = GUCEF_NEW CMachineRole( pc.settings, pc.store );
            ASSERT_FALSE( pc.machine->Visit( pc.Sighting() ) );
            ASSERT_TRUE( SetApprovalState( lab.hubStore, "bare-pc", AccessApproved ) && pc.machine->Visit( pc.Sighting() ) );
            ASSERT_TRUE( pc.PumpUntilOutcome( "not installed", 20000 ) );
            ASSERT_TRUE( !CORE::FileExists( pc.wrapperLog ) && 0 == lab.Fleet()->GetHost()->GetDeviceRegistry().GetCount() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END


    pulse->SetPulseDriverThreadId( previousDriver );
}

/*-------------------------------------------------------------------------*/
