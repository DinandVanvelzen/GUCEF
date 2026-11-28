/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#include <stdio.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #define EXTERNALINSTALL_POSIX 1
  #include <unistd.h>
  #include <sys/stat.h>
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGET_H
#include "gucefPRODMAN_CUpdateTarget.h"
#define GUCEF_PRODMAN_CUPDATETARGET_H
#endif /* GUCEF_PRODMAN_CUPDATETARGET_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#include "gucefPRODMAN_CInstallUpdateLock.h"
#define GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#endif /* GUCEF_PRODMAN_CINSTALLUPDATELOCK_H ? */

#ifndef GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#include "gucefPRODMAN_CSelfUpdateHelper.h"
#define GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#endif /* GUCEF_PRODMAN_CSELFUPDATEHELPER_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestExternalInstall.h"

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
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

namespace {

const char* Product = "gucef-mcp";
const char* PackageOne = "aaaaaaaaaaaa";
const char* PackageTwo = "bbbbbbbbbbbb";

/*-------------------------------------------------------------------------*/

#ifdef EXTERNALINSTALL_POSIX

bool
IsLink( const CORE::CString& diskPath )
{
    struct stat info;
    return 0 == ::lstat( diskPath.C_String(), &info ) && S_ISLNK( info.st_mode );
}

/** What a link points to; empty when it is none */
CORE::CString
ReadLink( const CORE::CString& diskPath )
{
    char buffer[ 1024 ];
    const ssize_t bytes = ::readlink( diskPath.C_String(), buffer, sizeof( buffer ) - 1 );
    if ( bytes <= 0 )
        return CORE::CString::Empty;
    buffer[ bytes ] = '\0';
    return CORE::CString( buffer );
}

/** What a package does: the link "current" now points to the version directory, atomically */
bool
PointCurrentTo( const CInstallDir& install, const CORE::CString& versionDir )
{
    const CORE::CString fresh = install.DiskPath( "current.new" );
    ::unlink( fresh.C_String() );
    return 0 == ::symlink( versionDir.C_String(), fresh.C_String() ) && 0 == ::rename( fresh.C_String(), install.DiskPath( "current" ).C_String() );
}

bool
MakeExecutable( const CORE::CString& diskPath )
{
    return 0 == ::chmod( diskPath.C_String(), 0755 );
}

/** What a package makes: the files of the release as a version directory, and "current" pointing to it */
bool
MakePackageInstall( CInstallDir& install, const CORE::CString& versionDir, const TReleaseFileVector& files )
{
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !install.WriteFile( versionDir + '/' + files[ i ].path, files[ i ].content ) )
            return false;
        if ( files[ i ].executable && !MakeExecutable( install.DiskPath( versionDir + '/' + files[ i ].path ) ) )
            return false;
    }
    return PointCurrentTo( install, versionDir );
}

/** What a package does to an install of the engine: "current" goes aside, a version directory and the link take its place */
bool
PackageReplacesCurrent( CInstallDir& install, const CORE::CString& versionDir, const TReleaseFileVector& files )
{
    if ( !install.WriteFile( "versions/.keep", "" ) )
        return false;
    if ( !IsLink( install.DiskPath( "current" ) ) &&
         0 != ::rename( install.DiskPath( "current" ).C_String(), install.DiskPath( "versions/package-1" ).C_String() ) )
        return false;
    return MakePackageInstall( install, versionDir, files );
}

#endif

/*-------------------------------------------------------------------------*/

/** The names below versions/ that start with the prefix */
CORE::CString::StringVector
VersionEntries( const CInstallDir& install, const CORE::CString& prefix )
{
    CORE::CString::StringVector found;
    VFS::CVFS::TStringVector entries;
    VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( entries, install.GetRoot() + "/versions", false, false, CORE::CString::Empty );
    for ( VFS::CVFS::TStringVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
    {
        CORE::CString name = (*i).ReplaceChar( '\\', '/' );
        while ( name.Length() > 0 && name.HasChar( '/', false ) == (Int32) ( name.Length() - 1 ) )
            name = name.SubstrFromRange( 0, name.Length() - 1 );
        const Int32 slash = name.HasChar( '/', false );
        if ( slash >= 0 )
            name = name.SubstrFromRange( (UInt32) slash + 1, name.Length() );
        if ( name.StartsWith( prefix ) )
            found.push_back( name );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

/** A standalone target of the product with its install, source and fakes */
class CRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CInstallDir install;
    CReleaseSourceDir source;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateTargetSettings settings;
    CUpdateTarget* target;

    explicit CRig( const CORE::CString& name )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() )
        , install( name )
        , source( name )
        , services()
        , probes()
        , settings( MakeTarget( name, Product, install, source ) )
        , target( GUCEF_NULL )
    {
        settings.id = name;
        settings.serviceName = "svc-" + name;
        services.SetRunning( settings.serviceName, true );
    }

    ~CRig()
    {
        GUCEF_DELETE target;
    }

    CUpdateTarget& Make( void )
    {
        GUCEF_DELETE target;
        target = GUCEF_NEW CUpdateTarget( settings, &services, &probes, pulse );
        return *target;
    }

    bool Publish( UInt64 sequence )
    {
        return source.Publish( Product, "stable", sequence, MakeReleaseFiles( sequence ) );
    }

    bool WaitState( CUpdateTarget::TState state, UInt32 timeoutMs = 60000 )
    {
        CTargetStateIs condition( *target, state );
        if ( PumpTargetUntil( pulse, *target, condition, timeoutMs ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ExternalInstallTest: the target is " << CUpdateTarget::StateToString( target->GetState() ) <<
            ( target->IsBusy() ? " and busy" : "" ) << " instead of " << CUpdateTarget::StateToString( state ) << ": " << target->GetStatus().lastError );
        return false;
    }

    bool WaitIdle( UInt32 timeoutMs = 60000 )
    {
        CTargetIdle condition( *target );
        return PumpTargetUntil( pulse, *target, condition, timeoutMs );
    }

    bool HasRelease( UInt64 sequence )
    {
        CORE::CString difference;
        if ( install.HasRelease( MakeReleaseFiles( sequence ), difference ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ExternalInstallTest: " << difference );
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/** The target is handed over to the helper of a self update */
class CHandedOver : public CCondition
{
    public:
    explicit CHandedOver( CUpdateTarget& target, bool handedOver ) : m_target( target ), m_handedOver( handedOver ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_handedOver == m_target.GetStatus().handedOver; }
    private:
    CUpdateTarget& m_target;
    bool m_handedOver;
};

/** The apply of the target has reached the state */
class CApplyIs : public CCondition
{
    public:
    CApplyIs( CUpdateTarget& target, CUpdateTarget::TState state ) : m_target( target ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_state == m_target.GetState(); }
    private:
    CUpdateTarget& m_target;
    CUpdateTarget::TState m_state;
};

/*-------------------------------------------------------------------------*/

/** A helper that is told what to answer and remembers what it was asked */
class CFakeLauncher : public ISelfUpdateLauncher
{
    public:

    bool succeeds;
    CORE::CString error;
    UInt32 calls;
    CORE::CString lastTarget;

    CFakeLauncher( void ) : ISelfUpdateLauncher(), succeeds( true ), error( "no systemd here" ), calls( 0 ), lastTarget() {}

    virtual bool LaunchSelfUpdate( const CUpdateTargetSettings& target, CORE::CString& launchError ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        lastTarget = target.id;
        if ( !succeeds )
            launchError = error;
        return succeeds;
    }
};

/*-------------------------------------------------------------------------*/

bool
WriteScript( const CORE::CString& diskPath, const CORE::CString& text )
{
    FILE* file = ::fopen( diskPath.C_String(), "wb" );
    if ( GUCEF_NULL == file )
        return false;
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const bool written = bytes == ::fwrite( text.C_String(), 1, bytes, file );
    ::fclose( file );
    #ifdef EXTERNALINSTALL_POSIX
    return written && MakeExecutable( diskPath );
    #else
    return written;
    #endif
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef EXTERNALINSTALL_POSIX

static void
PerformInspectionTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ExternalInstall: a link, a directory, nothing and a file are told apart, and the baseline follows what others do" )
    try
    {
        CInstallDir install( "ExternalInspect" );
        ASSERT_TRUE( install.IsMounted() );
        const CORE::CString current = install.GetRoot() + "/current";

        PATCHER::CExternalInstall::SInspection inspection = PATCHER::CExternalInstall::Inspect( current );
        ASSERT_TRUE( PATCHER::CExternalInstall::KIND_NONE == inspection.kind && inspection.fingerprint.IsNULLOrEmpty() );
        PATCHER::CInstallState state;
        PATCHER::CExternalInstall::TVerdict verdict = PATCHER::CExternalInstall::VERDICT_NO_CHANGE;
        ASSERT_FALSE( PATCHER::CExternalInstall::Reconcile( inspection, state, verdict ) );

        // a package made it: a link to a version directory
        ASSERT_TRUE( MakePackageInstall( install, PackageOne, MakeReleaseFiles( 5 ) ) );
        inspection = PATCHER::CExternalInstall::Inspect( current );
        ASSERT_TRUE( PATCHER::CExternalInstall::KIND_LINK == inspection.kind && 3 == inspection.fileCount && 64 == inspection.fingerprint.Length() );
        ASSERT_TRUE( PATCHER::CExternalInstall::Reconcile( inspection, state, verdict ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::VERDICT_ADOPTED == verdict && state.IsExternal() && 0 == state.sequence && !state.HasInstalledRelease() );
        ASSERT_TRUE( state.externalOrigin == "link" && state.externalFingerprint == inspection.fingerprint && state.GetFiles().empty() );
        ASSERT_TRUE( state.IsValid() );

        // nothing changed: nothing to do
        ASSERT_FALSE( PATCHER::CExternalInstall::Reconcile( PATCHER::CExternalInstall::Inspect( current ), state, verdict ) );

        // the baseline survives the state file
        PATCHER::CInstallStateStore store( install.GetRoot(), JsonCodec );
        ASSERT_TRUE( store.Save( state ) );
        PATCHER::CInstallState loaded = install.LoadState();
        ASSERT_TRUE( loaded.IsExternal() && loaded.externalFingerprint == state.externalFingerprint && loaded == state );

        // another package version: changed by others again
        ASSERT_TRUE( MakePackageInstall( install, PackageTwo, MakeReleaseFiles( 6 ) ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::Reconcile( PATCHER::CExternalInstall::Inspect( current ), state, verdict ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::VERDICT_CHANGED == verdict && state.externalFingerprint != loaded.externalFingerprint );

        // the install of the engine is replaced by a link: the baseline is the link, what the engine accepted stays accepted
        PATCHER::CInstallState owned;
        owned.product = Product;
        owned.channel = "stable";
        owned.sequence = 7;
        owned.version = "7";
        owned.manifestSha256 = Sha256OfText( "manifest" );
        owned.RecordAcceptedSequence( Product, "stable", 7 );
        ASSERT_TRUE( PATCHER::CExternalInstall::Reconcile( PATCHER::CExternalInstall::Inspect( current ), owned, verdict ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::VERDICT_REPLACED == verdict && owned.IsExternal() && !owned.HasInstalledRelease() );
        ASSERT_TRUE( 7 == owned.GetHighestAcceptedSequence( Product, "stable" ) && owned.product.IsNULLOrEmpty() );

        // a directory is what the engine makes: it does not change the state of an install of the engine
        PATCHER::CInstallState engineOwned;
        engineOwned.product = Product;
        engineOwned.channel = "stable";
        engineOwned.sequence = 2;
        engineOwned.version = "2";
        engineOwned.manifestSha256 = Sha256OfText( "manifest" );
        ASSERT_TRUE( 0 == ::unlink( install.DiskPath( "current" ).C_String() ) && install.WriteFile( "current/bin/x", "x" ) );
        inspection = PATCHER::CExternalInstall::Inspect( current );
        ASSERT_TRUE( PATCHER::CExternalInstall::KIND_DIRECTORY == inspection.kind );
        ASSERT_FALSE( PATCHER::CExternalInstall::Reconcile( inspection, engineOwned, verdict ) );
        ASSERT_TRUE( 2 == engineOwned.sequence );

        // a directory nobody installed with this engine is adopted as it is
        PATCHER::CInstallState fresh;
        ASSERT_TRUE( PATCHER::CExternalInstall::Reconcile( inspection, fresh, verdict ) && PATCHER::CExternalInstall::VERDICT_ADOPTED == verdict && fresh.externalOrigin == "directory" );

        // gone: forgotten
        ASSERT_TRUE( 0 == ::rename( install.DiskPath( "current" ).C_String(), install.DiskPath( "away" ).C_String() ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::Reconcile( PATCHER::CExternalInstall::Inspect( current ), fresh, verdict ) );
        ASSERT_TRUE( PATCHER::CExternalInstall::VERDICT_GONE == verdict && !fresh.IsExternal() );

        // a file is left alone
        ASSERT_TRUE( install.WriteFile( "current", "not a release" ) );
        inspection = PATCHER::CExternalInstall::Inspect( current );
        ASSERT_TRUE( PATCHER::CExternalInstall::KIND_FILE == inspection.kind );
        ASSERT_FALSE( PATCHER::CExternalInstall::Reconcile( inspection, fresh, verdict ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformAdoptionTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ExternalInstall: the first update adopts an install of a package, keeps it as the rollback target and deletes nothing of it" )
    try
    {
        CRig rig( "ExternalAdopt" );
        ASSERT_TRUE( rig.install.IsMounted() && rig.source.Dir().IsMounted() );
        ASSERT_TRUE( MakePackageInstall( rig.install, PackageOne, MakeReleaseFiles( 5 ) ) );
        ASSERT_TRUE( rig.Publish( 6 ) );
        CUpdateTarget& target = rig.Make();

        // before any job: the status already says what is there
        CUpdateTarget::SStatus status = target.GetStatus();
        ASSERT_TRUE( status.external && 0 == status.installedSequence && status.installedVersion == "external" );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_READY == status.state );

        ASSERT_TRUE( target.CheckAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE ) );
        // the baseline is stored by the check: an install of others, no release, no file of it owned
        PATCHER::CInstallState state = rig.install.LoadState();
        ASSERT_TRUE( state.IsExternal() && state.GetFiles().empty() && !state.HasInstalledRelease() );

        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 6 == target.GetStatus().installedSequence && !target.GetStatus().external );
        ASSERT_TRUE( rig.HasRelease( 6 ) && !IsLink( rig.install.DiskPath( "current" ) ) );
        ASSERT_TRUE( rig.services.StopsAndStarts() == "stop:svc-ExternalAdopt,start:svc-ExternalAdopt" );

        // the package install is kept where the package put it: its version directory is untouched and nothing of it is copied
        CORE::CString content;
        ASSERT_TRUE( rig.install.ReadFile( CORE::CString( PackageOne ) + "/data/config.txt", content ) && content == "configuration of release 5" );
        ASSERT_TRUE( 0 == VersionEntries( rig.install, "external-" ).size() );
        struct stat packageInfo;
        ASSERT_TRUE( 0 == ::stat( rig.install.DiskPath( CORE::CString( PackageOne ) + "/bin/service" ).C_String(), &packageInfo ) && 0 != ( packageInfo.st_mode & S_IXUSR ) );
        state = rig.install.LoadState();
        ASSERT_TRUE( !state.IsExternal() && 6 == state.sequence && !state.GetFiles().empty() && state.externalFingerprint.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExternalInstall: a release that is not healthy is rolled back to the install of the package: its files are back as current, the version directory is untouched" )
    try
    {
        CRig rig( "ExternalRollback" );
        ASSERT_TRUE( MakePackageInstall( rig.install, PackageOne, MakeReleaseFiles( 5 ) ) );
        ASSERT_TRUE( rig.Publish( 6 ) );
        rig.settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        rig.probes.SetUnhealthy( rig.settings.id, true );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 0 == target.GetStatus().installedSequence && target.GetStatus().external );
        ASSERT_TRUE( IsLink( rig.install.DiskPath( "current" ) ) && ReadLink( rig.install.DiskPath( "current" ) ) == PackageOne );
        CORE::CString current;
        ASSERT_TRUE( rig.install.ReadFile( "current/data/config.txt", current ) && current == "configuration of release 5" );
        ASSERT_TRUE( rig.services.StopsAndStarts() == "stop:svc-ExternalRollback,start:svc-ExternalRollback,stop:svc-ExternalRollback,start:svc-ExternalRollback" );
        ASSERT_TRUE( 0 == VersionEntries( rig.install, "external-" ).size() );
        // the release stays bad, and the baseline of the package stays
        PATCHER::CInstallState state = rig.install.LoadState();
        ASSERT_TRUE( state.IsExternal() && state.IsSequenceBad( Product, "stable", 6 ) );
        CORE::CString content;
        ASSERT_TRUE( rig.install.ReadFile( CORE::CString( PackageOne ) + "/data/config.txt", content ) && content == "configuration of release 5" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExternalInstall: an install of a package that holds the release already is accepted as it is: no stop, no start" )
    try
    {
        CRig rig( "ExternalSame" );
        ASSERT_TRUE( MakePackageInstall( rig.install, PackageOne, MakeReleaseFiles( 8 ) ) );
        ASSERT_TRUE( rig.Publish( 8 ) );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );
        ASSERT_TRUE( IsLink( rig.install.DiskPath( "current" ) ) && 0 == target.GetStatus().installedSequence && target.GetStatus().external );
        ASSERT_TRUE( 8 == rig.install.LoadState().GetHighestAcceptedSequence( Product, "stable" ) );
        ASSERT_TRUE( 0 == VersionEntries( rig.install, "external-" ).size() );

        // asked again, it is up to date; a newer release is installed over it
        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );
        ASSERT_TRUE( rig.Publish( 9 ) && target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 9 == target.GetStatus().installedSequence && rig.HasRelease( 9 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformChangeDetectionTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ExternalInstall: a package upgrade behind the back of the engine is noticed and taken as the baseline, the release is not installed again over it" )
    try
    {
        CRig rig( "ExternalChanged" );
        ASSERT_TRUE( rig.Publish( 1 ) );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence && rig.HasRelease( 1 ) && !target.GetStatus().external );
        rig.services.ClearCalls();

        // the package upgrade: the directory of the engine goes aside, a version directory and the link come
        ASSERT_TRUE( PackageReplacesCurrent( rig.install, PackageTwo, MakeReleaseFiles( 0 ) ) );
        target.Refresh();
        CUpdateTarget::SStatus status = target.GetStatus();
        ASSERT_TRUE( status.external && 0 == status.installedSequence && CUpdateTarget::TARGETSTATE_READY == status.state );

        // nothing newer than what the engine accepted before: asked to update, it does nothing and restarts nothing
        ASSERT_TRUE( target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() && IsLink( rig.install.DiskPath( "current" ) ) );
        PATCHER::CInstallState state = rig.install.LoadState();
        ASSERT_TRUE( state.IsExternal() && 1 == state.GetHighestAcceptedSequence( Product, "stable" ) && !state.HasInstalledRelease() );

        // a newer release is installed over the package, and the package version stays as the rollback
        ASSERT_TRUE( rig.Publish( 2 ) && target.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 2 == target.GetStatus().installedSequence && rig.HasRelease( 2 ) && !IsLink( rig.install.DiskPath( "current" ) ) );
        CORE::CString content;
        ASSERT_TRUE( 0 == VersionEntries( rig.install, "external-" ).size() );
        ASSERT_TRUE( rig.install.ReadFile( CORE::CString( PackageTwo ) + "/data/config.txt", content ) && content == "configuration of release 0" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExternalInstall: a package upgrade between the prepare and the apply is not corrupted: the apply plans again over the new baseline" )
    try
    {
        CRig rig( "ExternalInFlight" );
        ASSERT_TRUE( MakePackageInstall( rig.install, PackageOne, MakeReleaseFiles( 5 ) ) );
        ASSERT_TRUE( rig.Publish( 6 ) );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( target.PrepareAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );

        // the package upgrades while the release waits for its apply
        ASSERT_TRUE( MakePackageInstall( rig.install, PackageTwo, MakeReleaseFiles( 7 ) ) );
        ASSERT_TRUE( target.ApplyAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 6 == target.GetStatus().installedSequence && rig.HasRelease( 6 ) );
        CORE::CString content;
        ASSERT_TRUE( 0 == VersionEntries( rig.install, "external-" ).size() );
        ASSERT_TRUE( rig.install.ReadFile( CORE::CString( PackageOne ) + "/data/config.txt", content ) && content == "configuration of release 5" );
        ASSERT_TRUE( rig.install.ReadFile( CORE::CString( PackageTwo ) + "/data/config.txt", content ) && content == "configuration of release 7" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformLockTests( void )
{
    GUCEF_TESTFW_TESTCASE( "InstallUpdateLock: whoever holds the lock keeps the other out, and the lock goes with its holder" )
    try
    {
        CInstallDir install( "LockBasic" );
        const CORE::CString path = CInstallUpdateLock::GetLockFilePath( install.DiskPath() );
        ASSERT_TRUE( path.EndsWith( ".update.lock" ) && CInstallUpdateLock::IsSupported() );
        {
            CInstallUpdateLock first;
            CInstallUpdateLock second;
            ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == first.TryAcquire( path ) && first.IsHeld() );
            ASSERT_TRUE( CInstallUpdateLock::OUTCOME_BUSY == second.TryAcquire( path, 30 ) && !second.IsHeld() );
            first.Release();
            ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == second.TryAcquire( path ) );
        }
        // the holder is gone: the lock is free
        CInstallUpdateLock third;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == third.TryAcquire( path ) );
        // a directory that is not there: no lock file can be made
        CInstallUpdateLock fourth;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_UNAVAILABLE == fourth.TryAcquire( install.DiskPath( "no/such/dir/.update.lock" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstallUpdateLock: an apply waits while an install script has the install, then goes on; the lock is held for the apply and let go after it" )
    try
    {
        CRig rig( "LockApply" );
        ASSERT_TRUE( rig.Publish( 1 ) );
        rig.settings.installLockPath = CInstallUpdateLock::GetLockFilePath( rig.install.DiskPath() );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( target.PrepareAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );

        // the preparation does not need the lock; the apply refuses while a script holds it
        CInstallUpdateLock script;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == script.TryAcquire( rig.settings.installLockPath ) );
        CORE::CString reason;
        ASSERT_FALSE( target.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "update lock" ) >= 0 && reason.HasSubstr( rig.settings.id ) >= 0 );
        ASSERT_TRUE( !target.IsBusy() && rig.services.StopsAndStarts().IsNULLOrEmpty() && CUpdateTarget::TARGETSTATE_PREPARED == target.GetState() );
        // a recovery with no apply to finish needs no lock
        ASSERT_TRUE( target.Recover( &reason ) );

        // the script is done: the apply goes on, and holds the lock while it runs
        script.Release();
        rig.services.SetCallDelayMs( 300 );
        ASSERT_TRUE( target.ApplyAsync() );
        CApplyIs applying( target, CUpdateTarget::TARGETSTATE_APPLYING );
        ASSERT_TRUE( PumpTargetUntil( rig.pulse, target, applying, 20000 ) );
        CInstallUpdateLock other;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_BUSY == other.TryAcquire( rig.settings.installLockPath, 20 ) );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence && rig.HasRelease( 1 ) );
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == other.TryAcquire( rig.settings.installLockPath ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstallUpdateLock: an automatic apply waits for the script by itself and goes on when it is done; a rolled back apply lets go of the lock" )
    try
    {
        CRig rig( "LockAuto" );
        ASSERT_TRUE( rig.Publish( 1 ) );
        rig.settings.installLockPath = CInstallUpdateLock::GetLockFilePath( rig.install.DiskPath() );
        CUpdateTarget& target = rig.Make();
        CInstallUpdateLock script;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == script.TryAcquire( rig.settings.installLockPath ) );
        ASSERT_TRUE( target.UpdateAsync() );
        // prepared, and held back
        CApplyIs prepared( target, CUpdateTarget::TARGETSTATE_PREPARED );
        ASSERT_TRUE( PumpTargetUntil( rig.pulse, target, prepared, 20000, NowUtcMs() ) );
        MT::PrecisionDelay( 100 );
        for ( UInt32 i=0; i<5; ++i )
        {
            target.Update( NowUtcMs() );
            MT::PrecisionDelay( 20 );
        }
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_PREPARED == target.GetState() && target.IsApplyPending() && rig.services.StopsAndStarts().IsNULLOrEmpty() );
        script.Release();
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) && 1 == target.GetStatus().installedSequence );

        // not healthy: rolled back, and the lock is free again
        ASSERT_TRUE( rig.Publish( 2 ) );
        rig.probes.SetUnhealthy( rig.settings.id, true );
        rig.settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        CUpdateTarget& second = rig.Make();
        ASSERT_TRUE( second.UpdateAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 1 == second.GetStatus().installedSequence );
        CInstallUpdateLock after;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == after.TryAcquire( rig.settings.installLockPath ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformSelfUpdateTests( void )
{
    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the apply of the update service is handed to the helper, the target waits in the state applying and reads the install again when the helper does not come" )
    try
    {
        CRig rig( "SelfHandOver" );
        ASSERT_TRUE( rig.Publish( 1 ) );
        rig.settings.selfUpdate = true;
        CUpdateTarget& target = rig.Make();

        // without a helper there is no apply
        CORE::CString reason;
        ASSERT_TRUE( target.PrepareAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );
        ASSERT_FALSE( target.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no helper" ) >= 0 );

        // a helper that cannot start: nothing changed, the reason is told
        CFakeLauncher launcher;
        launcher.succeeds = false;
        target.SetSelfUpdateLauncher( &launcher );
        ASSERT_FALSE( target.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no systemd here" ) >= 0 && 1 == launcher.calls && !target.IsBusy() && !target.GetStatus().handedOver );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_PREPARED == target.GetState() && rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // a helper that starts: the apply is its, this process only waits to be stopped
        launcher.succeeds = true;
        target.SetSelfUpdateHandOverTimeoutMs( 400 );
        ASSERT_TRUE( target.ApplyAsync( "order-1" ) );
        ASSERT_TRUE( 2 == launcher.calls && launcher.lastTarget == rig.settings.id );
        CUpdateTarget::SStatus status = target.GetStatus();
        ASSERT_TRUE( status.handedOver && status.busy && CUpdateTarget::TARGETSTATE_APPLYING == status.state && target.IsBusy() );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );
        ASSERT_FALSE( target.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "helper" ) >= 0 && 2 == launcher.calls );

        // the helper never stops this process: after the time the install is read again
        CHandedOver notHandedOver( target, false );
        ASSERT_TRUE( PumpTargetUntil( rig.pulse, target, notHandedOver, 20000 ) );
        status = target.GetStatus();
        ASSERT_TRUE( !status.busy && status.lastError.HasSubstr( "helper" ) >= 0 && !target.IsBusy() );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == status.state || CUpdateTarget::TARGETSTATE_PREPARED == status.state );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: an install script that has the install holds the hand over back" )
    try
    {
        CRig rig( "SelfLocked" );
        ASSERT_TRUE( rig.Publish( 1 ) );
        rig.settings.selfUpdate = true;
        rig.settings.installLockPath = CInstallUpdateLock::GetLockFilePath( rig.install.DiskPath() );
        CUpdateTarget& target = rig.Make();
        CFakeLauncher launcher;
        target.SetSelfUpdateLauncher( &launcher );
        ASSERT_TRUE( target.PrepareAsync() && rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );
        CInstallUpdateLock script;
        ASSERT_TRUE( CInstallUpdateLock::OUTCOME_TAKEN == script.TryAcquire( rig.settings.installLockPath ) );
        CORE::CString reason;
        ASSERT_FALSE( target.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "update lock" ) >= 0 && 0 == launcher.calls );
        script.Release();
        ASSERT_TRUE( target.ApplyAsync() && 1 == launcher.calls && target.GetStatus().handedOver );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the helper runs from a copy of the tree of the running executable, which the update can then replace" )
    try
    {
        CInstallDir install( "SelfStage" );
        ASSERT_TRUE( install.WriteFile( "current/bin/service", "#!/bin/sh\necho running\n" ) && MakeExecutable( install.DiskPath( "current/bin/service" ) ) );
        ASSERT_TRUE( install.WriteFile( "current/lib/libx.so", "library" ) && install.WriteFile( "current/bin/service_bootstrap.ini", "plugins" ) );
        CUpdateTargetSettings target;
        target.id = "self";
        target.installRoot = install.GetRoot();
        CSelfUpdateHelper::SSettings settings;
        settings.executablePath = install.DiskPath( "current/bin/service" );
        settings.keepCopies = 1;
        CSelfUpdateHelper helper( settings );

        CORE::CString exe;
        CORE::CString error;
        ASSERT_TRUE( helper.StageHelper( target, exe, error ) );
        ASSERT_TRUE( exe.HasSubstr( ".patch/helper/" ) >= 0 && exe.EndsWith( "/current/bin/service" ) && exe != settings.executablePath );
        ASSERT_TRUE( CORE::FileExists( exe ) );
        struct stat info;
        ASSERT_TRUE( 0 == ::stat( exe.C_String(), &info ) && 0 != ( info.st_mode & S_IXUSR ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::StripFilename( CORE::StripFilename( exe ) ), "lib/libx.so" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::StripFilename( exe ), "service_bootstrap.ini" ) ) );

        // the copies do not pile up: the newest one stays besides the new one
        MT::PrecisionDelay( 5 );
        ASSERT_TRUE( helper.StageHelper( target, exe, error ) );
        MT::PrecisionDelay( 5 );
        ASSERT_TRUE( helper.StageHelper( target, exe, error ) );
        VFS::CVFS::TStringVector copies;
        VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( copies, install.GetRoot() + "/.patch/helper", false, false, CORE::CString::Empty );
        ASSERT_TRUE( 2 == copies.size() );

        // an executable that is not below the install is the helper itself
        CSelfUpdateHelper::SSettings outside;
        outside.executablePath = "/bin/sh";
        CSelfUpdateHelper elsewhere( outside );
        ASSERT_TRUE( elsewhere.StageHelper( target, exe, error ) && exe == "/bin/sh" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SelfUpdate: the helper is started outside the control group through the launch command, with its arguments; a launch that fails is told" )
    try
    {
        CInstallDir install( "SelfLaunch" );
        ASSERT_TRUE( install.WriteFile( "current/bin/service", "binary" ) && MakeExecutable( install.DiskPath( "current/bin/service" ) ) );
        const CORE::CString record = install.DiskPath( "argv.txt" );
        ASSERT_TRUE( WriteScript( install.DiskPath( "fake-systemd-run" ), "#!/bin/sh\nfor a in \"$@\"; do echo \"$a\" >> \"" + record + "\"; done\nexit 0\n" ) );
        ASSERT_TRUE( WriteScript( install.DiskPath( "failing-systemd-run" ), "#!/bin/sh\necho no >&2\nexit 3\n" ) );
        CUpdateTargetSettings target;
        target.id = "self";
        target.installRoot = install.GetRoot();

        CSelfUpdateHelper::SSettings settings;
        settings.executablePath = install.DiskPath( "current/bin/service" );
        settings.launchCommand = install.DiskPath( "fake-systemd-run" );
        settings.launchOptions.push_back( "--user" );
        settings.arguments.push_back( "apply-self-update" );
        settings.arguments.push_back( "{target}" );
        settings.arguments.push_back( "configPath=/etc/gup/settings.json" );
        CSelfUpdateHelper helper( settings );
        CORE::CString error;
        ASSERT_TRUE( helper.LaunchSelfUpdate( target, error ) );

        FILE* file = ::fopen( record.C_String(), "rb" );
        ASSERT_TRUE( GUCEF_NULL != file );
        char buffer[ 4096 ];
        const size_t bytes = ::fread( buffer, 1, sizeof( buffer ) - 1, file );
        ::fclose( file );
        buffer[ bytes ] = '\0';
        const CORE::CString::StringVector lines = CORE::CString( buffer ).ParseElements( '\n', false );
        ASSERT_TRUE( lines.size() >= 9 );
        ASSERT_TRUE( lines[ 0 ] == "--collect" && lines[ 1 ] == "--quiet" && lines[ 2 ].StartsWith( "--unit=gup-self-update-" ) && lines[ 3 ] == "--user" && lines[ 4 ] == "--" );
        ASSERT_TRUE( lines[ 5 ].HasSubstr( ".patch/helper/" ) >= 0 && lines[ 5 ].EndsWith( "/current/bin/service" ) );
        ASSERT_TRUE( lines[ 6 ] == "apply-self-update" && lines[ 7 ] == "self" && lines[ 8 ] == "configPath=/etc/gup/settings.json" );

        settings.launchCommand = install.DiskPath( "failing-systemd-run" );
        helper.SetSettings( settings );
        ASSERT_FALSE( helper.LaunchSelfUpdate( target, error ) );
        ASSERT_TRUE( error.HasSubstr( "exit code 3" ) >= 0 );

        settings.launchCommand = install.DiskPath( "no-such-command" );
        helper.SetSettings( settings );
        ASSERT_FALSE( helper.LaunchSelfUpdate( target, error ) );
        ASSERT_TRUE( error.HasSubstr( "cannot be started" ) >= 0 );

        // no launch command: the helper itself is started, detached
        const CORE::CString direct = install.DiskPath( "direct.txt" );
        ASSERT_TRUE( WriteScript( install.DiskPath( "current/bin/direct" ), "#!/bin/sh\necho \"$1 $2\" > \"" + direct + "\"\n" ) );
        settings.launchCommand.Clear();
        settings.launchOptions.clear();
        settings.copyToHelperDirectory = false;
        settings.executablePath = install.DiskPath( "current/bin/direct" );
        helper.SetSettings( settings );
        ASSERT_TRUE( helper.LaunchSelfUpdate( target, error ) );
        UInt32 waited = 0;
        while ( !CORE::FileExists( direct ) && waited < 5000 )
        {
            MT::PrecisionDelay( 20 );
            waited += 20;
        }
        ASSERT_TRUE( CORE::FileExists( direct ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

#endif /* EXTERNALINSTALL_POSIX ? */

/*-------------------------------------------------------------------------*/

void
PerformExternalInstallTests( void )
{
    if ( !PrepareCodecs() )
    {
        GUCEF_TESTFW_TESTCASE( "ExternalInstall: the JSON codec is there" )
            ASSERT_TRUE( false );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }
    #ifdef EXTERNALINSTALL_POSIX
    PerformInspectionTests();
    PerformAdoptionTests();
    PerformChangeDetectionTests();
    PerformLockTests();
    PerformSelfUpdateTests();
    #endif
}

/*-------------------------------------------------------------------------*/
