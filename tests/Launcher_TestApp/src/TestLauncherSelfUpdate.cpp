/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "gucefMT_dvmtoswrap.h"
#include "gucefCORE_CDateTime.h"
#include "gucefCORE_CIMonotonicClock.h"
#include "gucefCORE_CProcess.h"
#include "CFileAccess.h"
#include "dvcppfileutils.h"
#include "dvcppstringutils.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefPATCHER_CProductUpdater.h"
#include "gucefPATCHER_CVfsDocumentFile.h"
#include "gucefPATCHER_CChannelPointer.h"
#include "gucefPATCHER_CRepositoryLayout.h"
#include "gucefPATCHER_CReleaseComponent.h"
#include "gucefPRODMAN_CUpdateTargetBuilder.h"
#include "gucefPRODMAN_CProductDefinition.h"
#include "gucefPRODMAN_CInstalledProduct.h"
#include "gucefPRODMAN_CStoreDetection.h"
#include "Launcher_TestCommon.h"
#include "Launcher_CLauncherSelfUpdate.h"
#include "TestLauncherSelfUpdate.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const JsonCodecName = "json";

bool
EnsureJson( void )
{
    static bool done = false;
    static bool ok = false;
    if ( !done )
    {
        done = true;
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        ok = ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( JsonCodecName, codec, false ) && !codec.IsNULL() ) || LoadTestPlugin( "dstorepluginJSONPARSER", "test" );
    }
    return ok;
}

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

UInt64
NowMonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

UInt32
ByteLength( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

bool
WriteNativeFile( const CORE::CString& path, const CORE::CString& content )
{
    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    CORE::CFileAccess file;
    if ( !file.Open( path, "wb" ) )
        return false;
    const UInt32 size = ByteLength( content );
    if ( size > 0 && size != file.Write( content.C_String(), 1, size ) )
        return false;
    file.Close();
    return true;
}

CORE::CString
ReadNativeFile( const CORE::CString& path )
{
    CORE::CString content;
    if ( !CORE::FileExists( path ) || !CORE::LoadTextFileAsString( path, content ) )
        return CORE::CString::Empty;
    return content.Trim( true ).Trim( false );
}

CORE::CString
Sha256OfText( const CORE::CString& text )
{
    CORE::CDynamicBuffer bytes;
    const UInt32 size = ByteLength( text );
    if ( size > 0 )
        bytes.Append( text.C_String(), size );
    return PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
}

/** A file of a release */
class CReleaseFile
{
    public:

    CORE::CString path;
    CORE::CString content;
    bool executable;

    CReleaseFile( void ) : path(), content(), executable( false ) {}
    CReleaseFile( const CORE::CString& p, const CORE::CString& c, bool x ) : path( p ), content( c ), executable( x ) {}
};
typedef GUCEF::vector< CReleaseFile > TReleaseFiles;

/** A release of the launcher: a program that runs for a few seconds, or ends at once, and a file that tells the sequence */
TReleaseFiles
MakeRelease( UInt64 sequence, bool programWorks )
{
    TReleaseFiles files;
    files.push_back( CReleaseFile( "run.sh", programWorks ? "#!/bin/sh\nexec sleep 3\n" : "#!/bin/sh\nexit 1\n", true ) );
    files.push_back( CReleaseFile( "version.txt", "release " + CORE::ToString( sequence ), false ) );
    return files;
}

/**
 *  The repository of the tests: a directory of the file system, mounted writeable in the VFS, in which releases are
 *  published as the publisher does: the documents of the release and its files
 */
class CRepositoryDir
{
    public:

    CRepositoryDir( const CORE::CString& name )
        : m_dir( "Launcher_" + name )
        , m_archive( TESTFW::UniqueTestName( "LauncherRepoDir" ) )
        , m_root( TESTFW::UniqueTestName( "launcherrepo" ) )
        , m_mounted( false )
    {
        m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir.GetPath(), m_archive, true, false, m_root );
    }

    ~CRepositoryDir()
    {
        if ( m_mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archive );
    }

    bool IsMounted( void ) const { return m_mounted; }

    const CORE::CString& GetNativePath( void ) const { return m_dir.GetPath(); }

    bool Publish( UInt64 sequence, const TReleaseFiles& files )
    {
        PATCHER::CReleaseManifest manifest;
        manifest.product = "launcher";
        manifest.channel = "stable";
        manifest.sequence = sequence;
        manifest.version = "1.0." + CORE::ToString( sequence );
        manifest.createdUtc = 1764000000000ULL + sequence;
        manifest.expiresUtc = 0;

        PATCHER::CReleaseComponent component;
        component.name = "main";
        component.ownership = PATCHER::CReleaseComponent::OwnershipLauncher;
        for ( size_t i=0; i<files.size(); ++i )
        {
            if ( !WriteNativeFile( CORE::CombinePath( m_dir.GetPath(), files[ i ].path.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) ), files[ i ].content ) )
                return false;
            PATCHER::CReleaseFileEntry entry;
            entry.path = files[ i ].path;
            entry.size = ByteLength( files[ i ].content );
            entry.sha256 = Sha256OfText( files[ i ].content );
            entry.merkleRoot = Sha256OfText( "merkle:" + files[ i ].content );
            entry.blob = entry.sha256;
            entry.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
            entry.storedSize = entry.size;
            entry.executable = files[ i ].executable;
            component.files.push_back( entry );
        }
        manifest.components.push_back( component );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString documents = m_root + '/' + PATCHER::CProductUpdater::ReleaseDocumentDir;
        if ( !vfs.DirExists( documents ) && !vfs.CreateDir( documents ) )
            return false;
        CORE::CDynamicBuffer bytes;
        if ( !PATCHER::CVfsDocumentFile::ToBytes( manifest, JsonCodecName, bytes ) )
            return false;
        const CORE::CString sha = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );

        // the pointer first goes, then the manifest is replaced and the pointer written for it: a reader sees one release
        vfs.DeleteFile( documents + '/' + PATCHER::CProductUpdater::PointerFileName, true );
        if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::ManifestFileName, bytes ) )
            return false;
        PATCHER::CChannelPointer pointer;
        pointer.product = "launcher";
        pointer.channel = "stable";
        pointer.sequence = sequence;
        pointer.manifestSha256 = sha;
        PATCHER::CRepositoryLayout::GetManifestName( sequence, sha, pointer.manifestName );
        pointer.createdUtc = manifest.createdUtc;
        return PATCHER::CVfsDocumentFile::StoreAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::PointerFileName, pointer, JsonCodecName );
    }

    private:

    CRepositoryDir( const CRepositoryDir& src );
    CRepositoryDir& operator=( const CRepositoryDir& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archive;
    CORE::CString m_root;
    bool m_mounted;
};

/** The settings of the tests: the launcher installed in 'installDir', its releases in the repository directory 'repositoryDir' */
LAUNCHER::CLauncherSettings
MakeSettings( const CORE::CString& installDir, const CORE::CString& repositoryDir, UInt32 minimumRunningMs = 700 )
{
    LAUNCHER::CLauncherSettings settings;
    PRODMAN::CUpdateRepositorySettings repository;
    repository.id = "main";
    repository.type = VFS::CVFS::FileSystemArchiveTypeName;
    repository.mountSettings[ "uri" ] = repositoryDir;
    repository.mountPath = TESTFW::UniqueTestName( "launcherselfrepo" );
    repository.refreshIntervalMs = 0;
    settings.AddRepository( repository );
    settings.SetSelfUpdateEnabled( true );
    settings.SetSelfUpdateInstallPath( installDir );
    settings.SetSelfUpdateRepository( "main" );
    settings.SetSelfUpdateProduct( "launcher" );
    settings.SetSelfUpdateChannel( "stable" );
    settings.SetSelfUpdateLaunchExecutable( "run.sh" );
    settings.SetSelfUpdateHealthMinimumRunningMs( minimumRunningMs );
    return settings;
}

/** What the hand over to the helper is: nothing is started, the call is recorded */
class CRecordingHelperLauncher : public PRODMAN::ISelfUpdateLauncher
{
    public:

    CORE::CString::StringVector targets;
    bool answer;

    CRecordingHelperLauncher( void ) : PRODMAN::ISelfUpdateLauncher(), targets(), answer( true ) {}

    virtual bool LaunchSelfUpdate( const PRODMAN::CUpdateTargetSettings& target, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        targets.push_back( target.id );
        if ( !answer )
            error = "no helper";
        return answer;
    }
};

/** Pumps the pulse and the coordinator until the condition holds, false on the time out */
template< typename TPredicate >
bool
PumpUntil( PRODMAN::CUpdateCoordinator& coordinator, TPredicate& condition, UInt32 timeoutMs = 30000 )
{
    const UInt64 end = NowMonotonicMs() + timeoutMs;
    for ( ;; )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        coordinator.Update( NowUtcMs() );
        if ( condition() )
            return true;
        if ( NowMonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 2 );
    }
}

class CStateIs
{
    public:

    CStateIs( const LAUNCHER::CLauncherSelfUpdate& update, LAUNCHER::CLauncherSelfUpdate::TState state ) : m_update( update ), m_state( state ) {}
    bool operator()( void ) const { return m_state == m_update.GetState(); }

    private:

    const LAUNCHER::CLauncherSelfUpdate& m_update;
    LAUNCHER::CLauncherSelfUpdate::TState m_state;
};

/** Mounts the repository of the settings as the application does before the self update starts */
bool
MountRepository( const LAUNCHER::CLauncherSettings& settings )
{
    PRODMAN::TUpdateRepositorySettingsVector repositories;
    settings.GetEffectiveRepositories( repositories );
    return !repositories.empty() && VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( repositories[ 0 ].GetArchiveSettings() );
}

void
UnmountRepository( const LAUNCHER::CLauncherSettings& settings )
{
    PRODMAN::TUpdateRepositorySettingsVector repositories;
    settings.GetEffectiveRepositories( repositories );
    if ( !repositories.empty() )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( repositories[ 0 ].GetArchiveName() );
}

}

void
PerformLauncherSelfUpdateTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.LauncherSelfUpdate" );

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the launcher does not update itself in a store-managed install" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfStore" );
        CRepositoryDir repository( "SelfStore" );
        ASSERT_TRUE( repository.IsMounted() );
        const LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );

        PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, GUCEF_NULL );
        {
            LAUNCHER::CLauncherSelfUpdate update( coordinator, VFS::CVfsGlobal::Instance()->GetVfs() );
            update.SetSettings( settings );
            update.SetStoreManaged( true, "somestore" );
            CORE::CString reason;
            ASSERT_FALSE( update.Start( reason ) );
            ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_REFUSED_STORE_MANAGED == update.GetState() );
            ASSERT_TRUE( reason.HasSubstr( "somestore" ) >= 0 && reason.HasSubstr( "updates it" ) >= 0 && reason == update.GetStateReason() );
            ASSERT_FALSE( update.IsStarted() );
            ASSERT_TRUE( 0 == coordinator.GetTargetCount() );
            ASSERT_FALSE( update.CheckNow( reason ) || update.PrepareNow( reason ) || update.ApplyNow( reason ) );
            ASSERT_TRUE( update.GetAvailableVersion().IsNULLOrEmpty() );
        }

        // the engine refuses the same when the product manager builds a target with selfUpdate for such an install
        PRODMAN::CProductDefinition product;
        product.SetId( "launcher" );
        product.SetName( "Launcher" );
        product.AddChannel( PRODMAN::CProductCatalogueChannel( "stable", "Stable", true ) );
        PRODMAN::CInstalledProduct record;
        record.SetProductId( "launcher" );
        record.SetInstallRoot( "installs/launcher" );
        record.SetChannel( "stable" );
        record.SetStoreManaged( true );
        record.SetContentRoot( "content/launcher" );
        PRODMAN::CStoreDetection managed;
        managed.SetManaged( true );
        managed.SetStoreId( "somestore" );
        PRODMAN::CUpdateServiceSettings serviceSettings;
        CORE::CString reason;
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::BuildServiceSettings( settings, serviceSettings, reason ) );
        PRODMAN::CUpdateTargetSettings selfUpdating;
        ASSERT_TRUE( serviceSettings.GetCoordinatorTarget( LAUNCHER::CLauncherSelfUpdate::TargetId, selfUpdating ) );
        selfUpdating.selfUpdate = true;
        CORE::CString::StringVector sources;
        sources.push_back( "repositories/main" );
        PRODMAN::CUpdateTargetSettings built;
        ASSERT_TRUE( PRODMAN::CUpdateTargetBuilder::BUILD_SELF_UPDATE_REFUSED == PRODMAN::CUpdateTargetBuilder::Build( product, record, managed, sources, selfUpdating, built, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: switched off, not an installed launcher, no repository: the state says why and nothing is added" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfOff" );
        CRepositoryDir repository( "SelfOff" );
        PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, GUCEF_NULL );
        LAUNCHER::CLauncherSelfUpdate update( coordinator, VFS::CVfsGlobal::Instance()->GetVfs() );
        CORE::CString reason;

        // the default settings: no install path
        update.SetSettings( LAUNCHER::CLauncherSettings() );
        ASSERT_FALSE( update.Start( reason ) );
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_DISABLED == update.GetState() && reason.HasSubstr( "installPath" ) >= 0 );

        LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        settings.SetSelfUpdateEnabled( false );
        update.SetSettings( settings );
        ASSERT_FALSE( update.Start( reason ) );
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_DISABLED == update.GetState() && reason.HasSubstr( "switched off" ) >= 0 );

        // --no-gui-update puts the setting off
        settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString::StringVector arguments;
        arguments.push_back( "--no-gui-update" );
        ASSERT_TRUE( line.Parse( arguments, reason ) );
        settings.ApplyCommandLine( line );
        update.SetSettings( settings );
        ASSERT_FALSE( settings.GetGuiUpdate() );
        ASSERT_TRUE( 0 == coordinator.GetTargetCount() );

        // a self update that names a repository that is not there
        settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        settings.SetSelfUpdateRepository( "nowhere" );
        update.SetSettings( settings );
        ASSERT_FALSE( update.Start( reason ) );
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_DISABLED == update.GetState() && reason.HasSubstr( "nowhere" ) >= 0 );
        ASSERT_TRUE( 0 == coordinator.GetTargetCount() && !update.IsStarted() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the service settings of the self update: the target of the kind process with a health check of the type external" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfBuild" );
        const LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), "/nowhere", 1234 );
        PRODMAN::CUpdateServiceSettings serviceSettings;
        CORE::CString reason;
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::BuildServiceSettings( settings, serviceSettings, reason ) );
        ASSERT_TRUE( 1 == serviceSettings.repositories.size() && 1 == serviceSettings.targets.size() );
        PRODMAN::CUpdateTargetSettings target;
        ASSERT_TRUE( serviceSettings.GetCoordinatorTarget( "launcher", target ) );
        ASSERT_TRUE( "launcher" == target.id && "launcher" == target.product && "stable" == target.channel && !target.selfUpdate );
        ASSERT_TRUE( PRODMAN::CUpdateTargetSettings::TARGETKIND_PROCESS == target.kind && PRODMAN::CUpdateTargetSettings::HEALTHTYPE_EXTERNAL == target.healthType );
        ASSERT_TRUE( "run.sh" == target.launch.executable && "1234" == target.healthParams[ "minimumRunningMs" ] && 1 == target.sources.size() );
        ASSERT_TRUE( PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE == target.applyMode && PRODMAN::CUpdateTargetSettings::UPDATEPOLICY_MANUAL == target.policy );
        ASSERT_FALSE( target.installLockPath.IsNULLOrEmpty() );

        // the program of the release is needed
        LAUNCHER::CLauncherSettings noProgram( settings );
        noProgram.SetSelfUpdateLaunchExecutable( CORE::CString::Empty );
        ASSERT_FALSE( LAUNCHER::CLauncherSelfUpdate::BuildServiceSettings( noProgram, serviceSettings, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the helper mode installs, updates and switches back a release that does not run" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfHelper" );
        CRepositoryDir repository( "SelfHelper" );
        ASSERT_TRUE( repository.IsMounted() );
        const LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        const CORE::CString version = CORE::CombinePath( CORE::CombinePath( install.GetPath(), "current" ), "version.txt" );
        CORE::CString report;

        // release 1 is installed and its program is started and runs: kept
        ASSERT_TRUE( repository.Publish( 1, MakeRelease( 1, true ) ) );
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( "release 1" == ReadNativeFile( version ) );
        ASSERT_TRUE( report.HasSubstr( "release 1" ) >= 0 );

        // release 2 replaces it
        ASSERT_TRUE( repository.Publish( 2, MakeRelease( 2, true ) ) );
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( "release 2" == ReadNativeFile( version ) );

        // nothing newer: done, still release 2
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( "release 2" == ReadNativeFile( version ) );

        // release 3 is a launcher that ends at once: the engine switches back to release 2
        ASSERT_TRUE( repository.Publish( 3, MakeRelease( 3, false ) ) );
        ASSERT_TRUE( 1 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( report.HasSubstr( "failed" ) >= 0 );
        ASSERT_TRUE( "release 2" == ReadNativeFile( version ) );

        // the target is the launcher's and no other; a self update that is not set up is a usage error
        ASSERT_TRUE( 2 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "someproduct", report, 1000 ) );
        ASSERT_TRUE( 2 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( LAUNCHER::CLauncherSettings(), "launcher", report, 1000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "SelfUpdate: a newer release is found, staged, and the apply is handed to the helper, then the launcher is asked to close" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfStage" );
        CRepositoryDir repository( "SelfStage" );
        ASSERT_TRUE( repository.IsMounted() );
        const LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        CORE::CString report;
        ASSERT_TRUE( repository.Publish( 1, MakeRelease( 1, true ) ) );
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( repository.Publish( 2, MakeRelease( 2, true ) ) );

        ASSERT_TRUE( MountRepository( settings ) );
        PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, GUCEF_NULL );
        {
            CRecordingHelperLauncher helper;
            LAUNCHER::CLauncherSelfUpdate update( coordinator, VFS::CVfsGlobal::Instance()->GetVfs() );
            update.SetSettings( settings );
            update.SetHelperLauncher( &helper );
            update.SetHandOverTimeoutMs( 1500 );
            update.SetRunningVersion( "1.0.1" );
            CEventCount changes( &update, LAUNCHER::CLauncherSelfUpdate::StateChangedEvent );
            CEventCount closes( &update, LAUNCHER::CLauncherSelfUpdate::CloseRequestedEvent );

            // apply with nothing known: refused
            CORE::CString reason;
            ASSERT_FALSE( update.ApplyNow( reason ) );
            ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_DISABLED == update.GetState() );

            ASSERT_TRUE( update.Start( reason ) );
            ASSERT_TRUE( update.IsStarted() && 1 == coordinator.GetTargetCount() );
            // the check finds release 2 and the release is fetched and staged while the launcher runs
            CStateIs staged( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_STAGED );
            ASSERT_TRUE( PumpUntil( coordinator, staged ) );
            ASSERT_TRUE( "1.0.2" == update.GetAvailableVersion() && "1.0.1" == update.GetRunningVersion() );
            ASSERT_TRUE( changes.count > 0 && 0 == closes.count && helper.targets.empty() );
            // nothing of the install is switched yet
            ASSERT_TRUE( "release 1" == ReadNativeFile( CORE::CombinePath( CORE::CombinePath( install.GetPath(), "current" ), "version.txt" ) ) );

            ASSERT_TRUE( update.ApplyNow( reason ) );
            CStateIs handedOver( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_HANDED_OVER );
            ASSERT_TRUE( PumpUntil( coordinator, handedOver ) );
            ASSERT_TRUE( 1 == helper.targets.size() && "launcher" == helper.targets[ 0 ] );
            ASSERT_TRUE( 1 == closes.count );
            // pumping on does not ask again
            for ( UInt32 i=0; i<20; ++i )
            {
                CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
                coordinator.Update( NowUtcMs() );
                MT::ThreadDelay( 2 );
            }
            ASSERT_TRUE( 1 == closes.count && 1 == helper.targets.size() && update.IsHandedOver() );
            update.Stop();
            ASSERT_FALSE( update.IsStarted() );
        }
        coordinator.Shutdown( 0 );
        UnmountRepository( settings );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "SelfUpdate: without a helper that starts the apply is refused with its reason, and an up to date launcher has nothing to apply" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfNoHelper" );
        CRepositoryDir repository( "SelfNoHelper" );
        const LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        CORE::CString report;
        ASSERT_TRUE( repository.Publish( 1, MakeRelease( 1, true ) ) );
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( MountRepository( settings ) );
        PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, GUCEF_NULL );
        {
            LAUNCHER::CLauncherSelfUpdate update( coordinator, VFS::CVfsGlobal::Instance()->GetVfs() );
            update.SetSettings( settings );
            CORE::CString reason;
            ASSERT_TRUE( update.Start( reason ) );
            // the check finds release 1, which is installed: up to date
            CStateIs idle( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_IDLE );
            const UInt64 end = NowMonotonicMs() + 3000;
            while ( NowMonotonicMs() < end )
            {
                CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
                coordinator.Update( NowUtcMs() );
                MT::ThreadDelay( 2 );
            }
            ASSERT_TRUE( idle() );
            ASSERT_TRUE( update.GetAvailableVersion().IsNULLOrEmpty() );
            ASSERT_FALSE( update.ApplyNow( reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            // a newer release appears: a new check finds it
            ASSERT_TRUE( repository.Publish( 2, MakeRelease( 2, true ) ) );
            update.SetAutoStage( false );
            ASSERT_TRUE( update.CheckNow( reason ) );
            CStateIs available( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_AVAILABLE );
            ASSERT_TRUE( PumpUntil( coordinator, available ) );
            ASSERT_TRUE( "1.0.2" == update.GetAvailableVersion() );
            update.Stop();
        }
        coordinator.Shutdown( 0 );
        UnmountRepository( settings );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_LONG_TESTCASE( "SelfUpdate: the helper is started with --apply-self-update, the target and the files of this run" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir install( "LauncherSelfArgs" );
        TESTFW::CScopedTestDir scratch( "LauncherSelfArgsScratch" );
        CRepositoryDir repository( "SelfArgs" );
        LAUNCHER::CLauncherSettings settings = MakeSettings( install.GetPath(), repository.GetNativePath() );
        CORE::CString report;
        ASSERT_TRUE( repository.Publish( 1, MakeRelease( 1, true ) ) );
        ASSERT_TRUE( 0 == LAUNCHER::CLauncherSelfUpdate::RunApplyHelper( settings, "launcher", report, 60000 ) );
        ASSERT_TRUE( repository.Publish( 2, MakeRelease( 2, true ) ) );

        // a stand-in for the launch command: it writes the arguments it gets to a file
        const CORE::CString recorded = CORE::CombinePath( scratch.GetPath(), "arguments.txt" );
        const CORE::CString standIn = CORE::CombinePath( scratch.GetPath(), "standin.sh" );
        ASSERT_TRUE( WriteNativeFile( standIn, "#!/bin/sh\nfor a in \"$@\"; do echo \"$a\"; done > \"" + recorded + "\"\n" ) );
        CORE::CProcess chmod;
        CORE::CProcess::TStringVector chmodArguments;
        chmodArguments.push_back( "+x" );
        chmodArguments.push_back( standIn );
        Int32 exitCode = -1;
        ASSERT_TRUE( chmod.Launch( "chmod", chmodArguments ) && chmod.WaitForExit( 5000, exitCode ) && 0 == exitCode );

        settings.SetSelfUpdateLaunchCommand( standIn );
        ASSERT_TRUE( MountRepository( settings ) );
        PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, GUCEF_NULL );
        {
            LAUNCHER::CLauncherSelfUpdate update( coordinator, VFS::CVfsGlobal::Instance()->GetVfs() );
            update.SetSettings( settings );
            update.SetHandOverTimeoutMs( 1500 );
            update.SetHelperContext( "/etc/launcher/Launcher.json", "/etc/launcher/Launcher_bootstrap.ini", "/var/log/launcher-helper.txt" );
            CEventCount closes( &update, LAUNCHER::CLauncherSelfUpdate::CloseRequestedEvent );
            CORE::CString reason;
            ASSERT_TRUE( update.Start( reason ) );
            CStateIs staged( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_STAGED );
            ASSERT_TRUE( PumpUntil( coordinator, staged ) );
            ASSERT_TRUE( update.ApplyNow( reason ) );
            CStateIs handedOver( update, LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_HANDED_OVER );
            ASSERT_TRUE( PumpUntil( coordinator, handedOver ) );
            ASSERT_TRUE( 1 == closes.count );

            // the stand-in is a child that writes and ends: wait for its file
            const UInt64 end = NowMonotonicMs() + 10000;
            while ( !CORE::FileExists( recorded ) && NowMonotonicMs() < end )
                MT::ThreadDelay( 10 );
            MT::ThreadDelay( 100 );
            const CORE::CString content = ReadNativeFile( recorded );
            ASSERT_TRUE( content.HasSubstr( "--apply-self-update" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "--unit=" ) >= 0 && content.HasSubstr( "--collect" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "--apply-self-update\nlauncher\n" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "configPath=/etc/launcher/Launcher.json" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "bootstrapConfigPath=/etc/launcher/Launcher_bootstrap.ini" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "logFile=/var/log/launcher-helper.txt" ) >= 0 );
            update.Stop();
        }
        coordinator.Shutdown( 0 );
        UnmountRepository( settings );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    #endif
}
