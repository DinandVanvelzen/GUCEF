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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CFILESYSTEMARCHIVE_H
#include "gucefVFS_CFileSystemArchive.h"
#define GUCEF_VFS_CFILESYSTEMARCHIVE_H
#endif /* GUCEF_VFS_CFILESYSTEMARCHIVE_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#include "gucefPRODMAN_CUpdateServiceMounts.h"
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestUpdateServiceMounts.h"

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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

#define CAFE "caf\xC3\xA9"

const char* Product = "gucef-mcp";
const char* Channel = "stable";

/*-------------------------------------------------------------------------*/

/** Mounts whose repositories can be told to be offline and whose refreshes answer what they are told */
class CScriptedMounts : public CUpdateServiceMounts
{
    public:

    CORE::CString::StringSet offline;
    CORE::CString::StringSet acceptedWithoutVfs;    /**< mounted as far as the mounts know, without an archive: the type has no plugin here */
    UInt32 mountCalls;
    UInt32 refreshCalls;
    TRefreshOutcome refreshOutcome;
    bool useBaseRefresh;

    CScriptedMounts( void )
        : CUpdateServiceMounts( VFS::CVfsGlobal::Instance()->GetVfs() )
        , offline(), acceptedWithoutVfs(), mountCalls( 0 ), refreshCalls( 0 ), refreshOutcome( REFRESH_UNCHANGED ), useBaseRefresh( false )
    {
    }

    protected:

    virtual bool MountRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++mountCalls;
        if ( offline.find( repository.id ) != offline.end() )
        {
            error = "the scripted repository \"" + repository.id + "\" is offline";
            return false;
        }
        if ( acceptedWithoutVfs.find( repository.id ) != acceptedWithoutVfs.end() )
            return true;
        return CUpdateServiceMounts::MountRepositoryArchive( repository, error );
    }

    virtual TRefreshOutcome RefreshRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++refreshCalls;
        if ( useBaseRefresh )
            return CUpdateServiceMounts::RefreshRepositoryArchive( repository, detail );
        detail = "scripted " + CORE::CString( RefreshOutcomeToString( refreshOutcome ) );
        return refreshOutcome;
    }
};

/*-------------------------------------------------------------------------*/

/** An archive of the file system that follows a source: what a refresh answers is what the script says */
class CFollowingArchive : public VFS::CFileSystemArchive
{
    public:

    static VFS::TRefreshResult next;
    static UInt32 refreshes;

    CFollowingArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CFollowingArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual VFS::TRefreshResult RefreshWithResult( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++refreshes;
        if ( VFS::REFRESH_FAILED == next )
            failureReason = "the scripted source cannot be reached";
        else
            failureReason.Clear();
        return next;
    }
};

VFS::TRefreshResult CFollowingArchive::next = VFS::REFRESH_UNCHANGED;
UInt32 CFollowingArchive::refreshes = 0;

typedef CORE::CTFactory< VFS::CArchive, CFollowingArchive, MT::CMutex > TFollowingArchiveFactory;

/*-------------------------------------------------------------------------*/

/** The shares of a hub as a script says they stand */
class CScriptedShareSource : public CIRepositoryShareSource
{
    public:

    bool online;
    mutable UInt32 asks;
    mutable CORE::CString lastShare;

    CScriptedShareSource( void ) : CIRepositoryShareSource(), online( false ), asks( 0 ), lastShare() {}

    virtual bool IsShareOnline( const CORE::CString& share, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE
    {
        ++asks;
        lastShare = share;
        if ( !online )
            reason = "the scripted link to the hub is down";
        return online;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the events of the mounts */
class CMountEvents : public CORE::CObservingNotifier
{
    public:

    UInt32 mounted;
    UInt32 unavailable;
    UInt32 refreshed;
    CORE::CString lastId;

    explicit CMountEvents( CUpdateServiceMounts& mounts )
        : CORE::CObservingNotifier(), mounted( 0 ), unavailable( 0 ), refreshed( 0 ), lastId()
    {
        typedef CORE::CTEventHandlerFunctor< CMountEvents > TCallback;
        TCallback onMounted( this, &CMountEvents::OnMounted );
        SubscribeTo( &mounts, CUpdateServiceMounts::RepositoryMountedEvent, onMounted );
        TCallback onUnavailable( this, &CMountEvents::OnUnavailable );
        SubscribeTo( &mounts, CUpdateServiceMounts::RepositoryUnavailableEvent, onUnavailable );
        TCallback onRefreshed( this, &CMountEvents::OnRefreshed );
        SubscribeTo( &mounts, CUpdateServiceMounts::RepositoryRefreshedEvent, onRefreshed );
    }

    virtual ~CMountEvents()
    {
        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "UpdateTest::CMountEvents";
        return name;
    }

    private:

    void Note( CORE::CICloneable* data )
    {
        CORE::TCloneableString* id = static_cast< CORE::TCloneableString* >( data );
        if ( GUCEF_NULL != id )
            lastId = id->GetData();
    }

    void OnMounted( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* data ) { ++mounted; Note( data ); }
    void OnUnavailable( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* data ) { ++unavailable; Note( data ); }
    void OnRefreshed( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* data ) { ++refreshed; Note( data ); }
};

/*-------------------------------------------------------------------------*/

/** A repository that is a directory of the file system mounted as is: the form CReleaseSourceDir writes */
CUpdateRepositorySettings
FileSystemRepository( const CORE::CString& id, const CORE::CString& directory, UInt32 retryInitialMs = 1000, UInt32 retryMaxMs = 4000, UInt32 refreshIntervalMs = 0 )
{
    CUpdateRepositorySettings repository;
    repository.id = id;
    repository.type = VFS::CVFS::FileSystemArchiveTypeName;
    repository.mountSettings[ "uri" ] = directory;
    repository.retryInitialMs = retryInitialMs;
    repository.retryMaxMs = retryMaxMs;
    repository.refreshIntervalMs = refreshIntervalMs;
    return repository;
}

/*-------------------------------------------------------------------------*/

/** A target of the service, kind NONE, with the engine settings of the tests */
CUpdateServiceTargetSettings
ServiceTarget( const CORE::CString& id, const CORE::CString& installPath, const CORE::CString& repositoryId )
{
    CUpdateServiceTargetSettings target;
    target.target.id = id;
    target.target.product = Product;
    target.target.channel = Channel;
    target.target.kind = CUpdateTargetSettings::TARGETKIND_NONE;
    target.target.healthType = CUpdateTargetSettings::HEALTHTYPE_NONE;
    target.target.applyMode = PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE;
    target.target.engine.cpuThreadPoolName = "prodman.test.cpu";
    target.target.engine.ioThreadPoolName = "prodman.test.io";
    target.target.engine.jobThreadPoolName = "prodman.test.job";
    target.target.engine.freeSpaceMarginBytes = 0;
    target.target.engine.documentCodec = JsonCodec;
    target.target.engine.healthPollIntervalMs = 1;
    target.installPath = installPath;
    target.repositories.push_back( repositoryId );
    return target;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadDiskFile( const CORE::CString& path )
{
    CORE::CDynamicBuffer bytes;
    if ( !CORE::FileExists( path ) || !bytes.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    CORE::CString text;
    text.Set( (const char*) bytes.GetConstBufferPtr(), bytes.GetDataSize() );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
WriteDiskFile( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const bool ok = 0 == size || size == file.Write( text.C_String(), 1, size );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

/** The job of the latest job end of the target since the serial, NONE when there is none */
CUpdateTarget::TJob
LatestJobSince( CUpdateCoordinator& coordinator, const CORE::CString& targetId, UInt64 serial )
{
    CUpdateCoordinator::TJobEndVector ends;
    coordinator.GetJobEndsSince( serial, ends );
    CUpdateTarget::TJob job = CUpdateTarget::TARGETJOB_NONE;
    for ( size_t i=0; i<ends.size(); ++i )
        if ( ends[ i ].targetId == targetId )
            job = ends[ i ].job;
    return job;
}

/*-------------------------------------------------------------------------*/

void
PerformInstallRootTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: every install directory is made and mounted writeable, and unmounted again" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsInstalls" );
        CReleaseSourceDir source( "MountsInstalls" );
        const CORE::CString firstPath = CORE::CombinePath( scratch.GetPath(), CAFE " one" );
        const CORE::CString secondPath = CORE::CombinePath( CORE::CombinePath( scratch.GetPath(), "nested" ), "two " CAFE );
        ASSERT_TRUE( CORE::CreateDirs( firstPath ) );

        CUpdateServiceSettings settings;
        settings.repositories.push_back( FileSystemRepository( "source", source.Dir().DiskPath() ) );
        settings.targets.push_back( ServiceTarget( "one", firstPath, "source" ) );
        settings.targets.push_back( ServiceTarget( "two", secondPath, "source" ) );
        settings.targets.back().target.installRoot = "custom/" CAFE;

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        {
            CScriptedMounts mounts;
            CORE::CString error;
            ASSERT_TRUE( mounts.SetSettings( settings, error ) );
            ASSERT_FALSE( mounts.AreInstallRootsMounted() );
            ASSERT_TRUE( mounts.MountInstallRoots( error ) );
            ASSERT_TRUE( mounts.AreInstallRootsMounted() );
            ASSERT_TRUE( CORE::DirExists( secondPath ) );

            VFS::CVFS::TArchivePtr first = vfs.GetMountedArchive( "gup-install-one" );
            VFS::CVFS::TArchivePtr second = vfs.GetMountedArchive( "gup-install-two" );
            ASSERT_TRUE( !first.IsNULL() && first->IsWriteable() );
            ASSERT_TRUE( !second.IsNULL() && second->IsWriteable() );

            // the VFS paths reach the directories
            ASSERT_TRUE( WriteDiskFile( CORE::CombinePath( firstPath, "marker.txt" ), "one" ) );
            ASSERT_TRUE( vfs.FileExists( "installs/one/marker.txt" ) );
            ASSERT_TRUE( WriteDiskFile( CORE::CombinePath( secondPath, "marker.txt" ), "two" ) );
            ASSERT_TRUE( vfs.FileExists( "custom/" CAFE "/marker.txt" ) );

            // the settings cannot change while the mounts are made
            ASSERT_FALSE( mounts.SetSettings( settings, error ) );
            ASSERT_TRUE( mounts.MountInstallRoots( error ) );

            mounts.UnmountAll();
            ASSERT_FALSE( mounts.AreInstallRootsMounted() );
            ASSERT_TRUE( vfs.GetMountedArchive( "gup-install-one" ).IsNULL() );
            ASSERT_FALSE( vfs.FileExists( "installs/one/marker.txt" ) );
            ASSERT_TRUE( mounts.MountInstallRoots( error ) );
        }
        // the destructor unmounts
        ASSERT_TRUE( vfs.GetMountedArchive( "gup-install-one" ).IsNULL() && vfs.GetMountedArchive( "gup-install-two" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: an install directory that cannot be made fails the mounts and leaves none" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsBlocked" );
        CReleaseSourceDir source( "MountsBlocked" );
        const CORE::CString firstPath = CORE::CombinePath( scratch.GetPath(), "first" );
        const CORE::CString blocked = CORE::CombinePath( scratch.GetPath(), "blocked" );
        ASSERT_TRUE( WriteDiskFile( blocked, "a file where a directory should be" ) );

        CUpdateServiceSettings settings;
        settings.repositories.push_back( FileSystemRepository( "source", source.Dir().DiskPath() ) );
        settings.targets.push_back( ServiceTarget( "first", firstPath, "source" ) );
        settings.targets.push_back( ServiceTarget( "second", CORE::CombinePath( blocked, "below" ), "source" ) );

        CScriptedMounts mounts;
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) );
        ASSERT_FALSE( mounts.MountInstallRoots( error ) );
        ASSERT_TRUE( error.HasSubstr( "second" ) >= 0 );
        ASSERT_FALSE( mounts.AreInstallRootsMounted() );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().GetMountedArchive( "gup-install-first" ).IsNULL() );

        // invalid settings are refused
        CUpdateServiceSettings invalid = settings;
        invalid.targets.back().installPath.Clear();
        CScriptedMounts other;
        ASSERT_FALSE( other.SetSettings( invalid, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformRepositoryTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: an unavailable repository is not fatal and is retried with a doubling delay until it comes" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsRetry" );
        CReleaseSourceDir near( "MountsRetryNear" );
        CReleaseSourceDir far( "MountsRetryFar" );

        CUpdateServiceSettings settings;
        settings.repositories.push_back( FileSystemRepository( CAFE, far.Dir().DiskPath(), 1000, 4000 ) );
        settings.repositories.push_back( FileSystemRepository( "near", near.Dir().DiskPath() ) );
        settings.targets.push_back( ServiceTarget( "lonely", CORE::CombinePath( scratch.GetPath(), "lonely" ), CAFE ) );
        settings.targets.push_back( ServiceTarget( "both", CORE::CombinePath( scratch.GetPath(), "both" ), CAFE ) );
        settings.targets.back().repositories.push_back( "near" );

        CScriptedMounts mounts;
        CMountEvents events( mounts );
        mounts.offline.insert( CAFE );
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) );
        ASSERT_TRUE( mounts.MountInstallRoots( error ) );

        mounts.MountRepositories( 0 );
        ASSERT_TRUE( 2 == mounts.mountCalls );
        ASSERT_TRUE( 1 == events.mounted && 1 == events.unavailable );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "near" ) );
        ASSERT_FALSE( mounts.IsRepositoryMounted( CAFE ) );

        CUpdateServiceMounts::SRepositoryState state;
        ASSERT_TRUE( mounts.GetRepositoryState( CAFE, state ) );
        ASSERT_TRUE( !state.mounted && 1 == state.failedAttempts && 1000 == state.nextAttemptMs );
        ASSERT_TRUE( state.lastError.HasSubstr( "offline" ) >= 0 );
        ASSERT_TRUE( state.mountPath == "repositories/" CAFE );

        // a target with one repository mounted is available, one with none is not, and says why
        ASSERT_TRUE( mounts.IsTargetAvailable( "both" ) );
        ASSERT_FALSE( mounts.IsTargetAvailable( "lonely" ) );
        ASSERT_FALSE( mounts.IsTargetAvailable( "ghost" ) );
        CORE::CString::StringVector unavailable;
        mounts.GetUnavailableTargets( unavailable );
        ASSERT_TRUE( 1 == unavailable.size() && unavailable[ 0 ] == "lonely" );
        ASSERT_TRUE( mounts.DescribeUnavailability( "lonely" ).HasSubstr( "offline" ) >= 0 );
        ASSERT_TRUE( mounts.DescribeUnavailability( "both" ).IsNULLOrEmpty() );

        // not before its time; then 1000, 2000, 4000 and 4000 ms apart
        mounts.Update( 999 );
        ASSERT_TRUE( 2 == mounts.mountCalls );
        mounts.Update( 1000 );
        ASSERT_TRUE( 3 == mounts.mountCalls );
        ASSERT_TRUE( mounts.GetRepositoryState( CAFE, state ) && 2 == state.failedAttempts && 3000 == state.nextAttemptMs );
        mounts.Update( 2999 );
        ASSERT_TRUE( 3 == mounts.mountCalls );
        mounts.Update( 3000 );
        ASSERT_TRUE( mounts.GetRepositoryState( CAFE, state ) && 3 == state.failedAttempts && 7000 == state.nextAttemptMs );
        mounts.Update( 7000 );
        ASSERT_TRUE( mounts.GetRepositoryState( CAFE, state ) && 4 == state.failedAttempts && 11000 == state.nextAttemptMs );
        ASSERT_TRUE( 5 == mounts.mountCalls && 4 == events.unavailable );
        // the mounted one is left alone
        ASSERT_TRUE( mounts.GetRepositoryState( "near", state ) && state.mounted && 1 == state.mounts );

        // it comes back: mounted at the next attempt, the target is available
        mounts.offline.clear();
        mounts.Update( 10999 );
        ASSERT_FALSE( mounts.IsRepositoryMounted( CAFE ) );
        mounts.Update( 11000 );
        ASSERT_TRUE( mounts.IsRepositoryMounted( CAFE ) );
        ASSERT_TRUE( 2 == events.mounted && events.lastId == CAFE );
        ASSERT_TRUE( mounts.IsTargetAvailable( "lonely" ) );
        mounts.GetUnavailableTargets( unavailable );
        ASSERT_TRUE( unavailable.empty() );
        ASSERT_TRUE( mounts.GetRepositoryState( CAFE, state ) && 0 == state.failedAttempts && state.lastError.IsNULLOrEmpty() );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "repositories/" CAFE ) ||
                     !VFS::CVfsGlobal::Instance()->GetVfs().GetMountedArchive( "gup-repository-" CAFE ).IsNULL() );
        mounts.Update( 20000 );
        ASSERT_TRUE( 6 == mounts.mountCalls );

        CUpdateServiceMounts::TRepositoryStateVector states;
        mounts.GetRepositoryStates( states );
        ASSERT_TRUE( 2 == states.size() && states[ 0 ].id == CAFE && states[ 1 ].id == "near" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: a repository of the hub share is mounted only while its share is online, at once when it comes, and taken away when it goes, so its target reads from the mirror" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsHubShare" );
        CReleaseSourceDir mirrorDir( "MountsHubShareMirror" );

        CUpdateServiceSettings settings;
        settings.hub.enabled = true;
        CUpdateRepositorySettings hub;
        hub.id = "hub-" CAFE;
        hub.source = CUpdateRepositorySettings::HubShareSource;
        hub.mountSettings[ "product" ] = Product;
        hub.mountSettings[ "channel" ] = Channel;
        hub.mountSettings[ "trustedKeys" ] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
        hub.retryInitialMs = 1000;
        hub.retryMaxMs = 8000;
        hub.refreshIntervalMs = 0;
        settings.repositories.push_back( hub );
        settings.repositories.push_back( FileSystemRepository( "mirror", mirrorDir.Dir().DiskPath() ) );
        settings.targets.push_back( ServiceTarget( "tool", CORE::CombinePath( scratch.GetPath(), "tool" ), hub.id ) );
        settings.targets.back().repositories.push_back( "mirror" );
        settings.targets.push_back( ServiceTarget( "only-hub", CORE::CombinePath( scratch.GetPath(), "only-hub" ), hub.id ) );

        CScriptedMounts mounts;
        CMountEvents events( mounts );
        mounts.acceptedWithoutVfs.insert( hub.id );
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) );
        ASSERT_TRUE( mounts.MountInstallRoots( error ) );

        // no share source (a verb, or no link to the hub): unavailable with the reason, the mount is not even tried
        mounts.MountRepositories( 0 );
        ASSERT_TRUE( 1 == mounts.mountCalls );
        ASSERT_FALSE( mounts.IsRepositoryMounted( hub.id ) );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "mirror" ) );
        ASSERT_TRUE( mounts.DescribeUnavailability( "only-hub" ).HasSubstr( "nothing mounts the shares" ) >= 0 );
        ASSERT_TRUE( mounts.IsTargetAvailable( "tool" ) );

        // the share is offline: still not tried, the reason of the share source is given
        CScriptedShareSource shares;
        mounts.SetShareSource( &shares );
        ASSERT_TRUE( &shares == mounts.GetShareSource() );
        mounts.Update( 100 );
        ASSERT_TRUE( 1 == mounts.mountCalls && shares.asks > 0 && shares.lastShare == CUpdateRepositorySettings::DefaultHubShare );
        mounts.Update( 1000 );
        ASSERT_TRUE( 1 == mounts.mountCalls );
        ASSERT_TRUE( mounts.DescribeUnavailability( "only-hub" ).HasSubstr( "scripted link to the hub is down" ) >= 0 );
        CUpdateServiceMounts::SRepositoryState state;
        ASSERT_TRUE( mounts.GetRepositoryState( hub.id, state ) && 2 == state.failedAttempts && 3000 == state.nextAttemptMs );

        // it comes online: mounted at once, long before the retry delay is over
        shares.online = true;
        const UInt32 mountedBefore = events.mounted;
        mounts.Update( 1100 );
        ASSERT_TRUE( 2 == mounts.mountCalls && mounts.IsRepositoryMounted( hub.id ) );
        ASSERT_TRUE( mountedBefore + 1 == events.mounted && events.lastId == hub.id );
        ASSERT_TRUE( mounts.IsTargetAvailable( "only-hub" ) );
        mounts.Update( 50000 );
        ASSERT_TRUE( 2 == mounts.mountCalls );

        // it goes offline: taken away, unavailable with the reason; the target with the mirror stays available
        shares.online = false;
        const UInt32 unavailableBefore = events.unavailable;
        mounts.Update( 50100 );
        ASSERT_FALSE( mounts.IsRepositoryMounted( hub.id ) );
        ASSERT_TRUE( unavailableBefore + 1 == events.unavailable && events.lastId == hub.id );
        ASSERT_TRUE( mounts.GetRepositoryState( hub.id, state ) && state.lastError.HasSubstr( "is offline" ) >= 0 && 51100 == state.nextAttemptMs );
        ASSERT_FALSE( mounts.IsTargetAvailable( "only-hub" ) );
        ASSERT_TRUE( mounts.IsTargetAvailable( "tool" ) );
        mounts.Update( 51100 );
        ASSERT_TRUE( 2 == mounts.mountCalls );

        // back: mounted again at once, without a refused attempt of the mount in between
        shares.online = true;
        mounts.Update( 51200 );
        ASSERT_TRUE( 3 == mounts.mountCalls && mounts.IsRepositoryMounted( hub.id ) );
        ASSERT_TRUE( mounts.GetRepositoryState( hub.id, state ) && 2 == state.mounts && 0 == state.failedAttempts );

        // the share source goes (the link stopped): taken away at the next update
        mounts.SetShareSource( GUCEF_NULL );
        mounts.Update( 51300 );
        ASSERT_FALSE( mounts.IsRepositoryMounted( hub.id ) );
        ASSERT_TRUE( mounts.DescribeUnavailability( "only-hub" ).HasSubstr( "nothing mounts the shares" ) >= 0 );
        mounts.UnmountAll();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: a mounted repository is refreshed at its interval, and mounted again when its mount is lost" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsRefresh" );
        CReleaseSourceDir source( "MountsRefresh" );

        CUpdateServiceSettings settings;
        settings.repositories.push_back( FileSystemRepository( "source", source.Dir().DiskPath(), 1000, 4000, 500 ) );
        settings.targets.push_back( ServiceTarget( "svc", CORE::CombinePath( scratch.GetPath(), "svc" ), "source" ) );

        CScriptedMounts mounts;
        CMountEvents events( mounts );
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) && mounts.MountInstallRoots( error ) );
        mounts.MountRepositories( 100 );
        CUpdateServiceMounts::SRepositoryState state;
        ASSERT_TRUE( mounts.GetRepositoryState( "source", state ) && state.mounted && 600 == state.nextRefreshMs );

        mounts.Update( 599 );
        ASSERT_TRUE( 0 == mounts.refreshCalls );
        mounts.Update( 600 );
        ASSERT_TRUE( 1 == mounts.refreshCalls && 0 == events.refreshed );

        mounts.refreshOutcome = CUpdateServiceMounts::REFRESH_SWITCHED;
        mounts.Update( 1100 );
        ASSERT_TRUE( 2 == mounts.refreshCalls && 1 == events.refreshed && events.lastId == "source" );
        ASSERT_TRUE( mounts.GetRepositoryState( "source", state ) && 1 == state.switches && 2 == state.refreshes && 1600 == state.nextRefreshMs );

        // a failed check keeps the mount
        mounts.refreshOutcome = CUpdateServiceMounts::REFRESH_FAILED;
        mounts.Update( 1600 );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "source" ) && 1 == events.refreshed );

        // a lost mount is mounted again at once
        mounts.refreshOutcome = CUpdateServiceMounts::REFRESH_LOST;
        const UInt32 mountsBefore = mounts.mountCalls;
        mounts.Update( 2100 );
        ASSERT_TRUE( mountsBefore + 1 == mounts.mountCalls );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "source" ) && 1 == events.unavailable && 2 == events.mounted );

        // a type that cannot be refreshed is not asked again
        mounts.useBaseRefresh = true;
        mounts.Update( 2600 );
        const UInt32 calls = mounts.refreshCalls;
        mounts.Update( 3100 );
        mounts.Update( 9000 );
        ASSERT_TRUE( calls == mounts.refreshCalls );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "source" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: the refresh asks the archive of the mount: only a changed state is an event, an archive that follows no source is not asked again, a mount that is gone is mounted again" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsRefreshVfs" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TFollowingArchiveFactory factory;
        vfs.RegisterArchiveFactory( "prodmanfollowing", factory );

        CUpdateServiceSettings settings;
        CUpdateRepositorySettings following = FileSystemRepository( "following", scratch.GetPath(), 1000, 4000, 500 );
        following.type = "prodmanfollowing";
        CUpdateRepositorySettings plain = FileSystemRepository( "plain", scratch.GetPath(), 1000, 4000, 500 );
        settings.repositories.push_back( following );
        settings.repositories.push_back( plain );
        CUpdateServiceTargetSettings target = ServiceTarget( "svc", CORE::CombinePath( scratch.GetPath(), "svc" ), "following" );
        target.repositories.push_back( "plain" );
        settings.targets.push_back( target );

        CUpdateServiceMounts mounts( vfs );
        CMountEvents events( mounts );
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) && mounts.MountInstallRoots( error ) );
        mounts.MountRepositories( 100 );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "following" ) && mounts.IsRepositoryMounted( "plain" ) );

        CFollowingArchive::refreshes = 0;
        CFollowingArchive::next = VFS::REFRESH_UNCHANGED;
        mounts.Update( 600 );
        ASSERT_TRUE( 1 == CFollowingArchive::refreshes && 0 == events.refreshed );

        CFollowingArchive::next = VFS::REFRESH_CHANGED;
        mounts.Update( 1100 );
        ASSERT_TRUE( 2 == CFollowingArchive::refreshes && 1 == events.refreshed && events.lastId == "following" );
        CUpdateServiceMounts::SRepositoryState state;
        ASSERT_TRUE( mounts.GetRepositoryState( "following", state ) && 1 == state.switches && 2 == state.refreshes );

        // a failed check keeps the mount and is no event
        CFollowingArchive::next = VFS::REFRESH_FAILED;
        mounts.Update( 1600 );
        ASSERT_TRUE( 3 == CFollowingArchive::refreshes && 1 == events.refreshed && mounts.IsRepositoryMounted( "following" ) );

        // the archive of the file system follows no source: it is asked once, and not again
        ASSERT_TRUE( mounts.GetRepositoryState( "plain", state ) && 1 == state.refreshes );
        mounts.Update( 2100 );
        mounts.Update( 2600 );
        ASSERT_TRUE( mounts.GetRepositoryState( "plain", state ) && 1 == state.refreshes && 0 == state.switches );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "plain" ) );

        // a mount that went away is mounted again with the retries
        ASSERT_TRUE( vfs.UnmountArchiveByName( following.GetArchiveName() ) );
        CFollowingArchive::next = VFS::REFRESH_UNCHANGED;
        mounts.Update( 3100 );
        ASSERT_TRUE( mounts.IsRepositoryMounted( "following" ) && 1 == events.unavailable && 3 == events.mounted );
        mounts.UnmountAll();
        vfs.UnregisterArchiveFactory( "prodmanfollowing" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: a repository of an archive type the VFS does not know is unavailable with a reason" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsUnknownType" );
        CUpdateServiceSettings settings;
        CUpdateRepositorySettings repository = FileSystemRepository( "odd", scratch.GetPath() );
        repository.type = "noSuchArchiveType";
        settings.repositories.push_back( repository );
        settings.targets.push_back( ServiceTarget( "svc", CORE::CombinePath( scratch.GetPath(), "svc" ), "odd" ) );

        CUpdateServiceMounts mounts( VFS::CVfsGlobal::Instance()->GetVfs() );
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) && mounts.MountInstallRoots( error ) );
        mounts.MountRepositories( 0 );
        ASSERT_FALSE( mounts.IsRepositoryMounted( "odd" ) );
        ASSERT_FALSE( mounts.IsTargetAvailable( "svc" ) );
        ASSERT_TRUE( mounts.DescribeUnavailability( "svc" ).HasSubstr( "noSuchArchiveType" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformCoordinatorTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateServiceMounts: a coordinator over the mounts installs, and a policy run installs the newer release" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_MountsCoordinator" );
        CReleaseSourceDir source( "MountsCoordinator" );
        ASSERT_TRUE( source.Publish( Product, Channel, 1, MakeReleaseFiles( 1 ) ) );
        const CORE::CString installPath = CORE::CombinePath( scratch.GetPath(), CAFE " install" );

        CUpdateServiceSettings settings;
        settings.repositories.push_back( FileSystemRepository( CAFE, source.Dir().DiskPath() ) );
        settings.targets.push_back( ServiceTarget( "svc", installPath, CAFE ) );

        CScriptedMounts mounts;
        CORE::CString error;
        ASSERT_TRUE( mounts.SetSettings( settings, error ) && mounts.MountInstallRoots( error ) );
        mounts.MountRepositories( 0 );
        ASSERT_TRUE( mounts.IsTargetAvailable( "svc" ) );

        TUpdateTargetSettingsVector targets;
        ASSERT_TRUE( settings.GetCoordinatorTargets( targets, error ) );
        CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
        CUpdateCoordinator coordinator( pulse, GUCEF_NULL, GUCEF_NULL );
        ASSERT_TRUE( coordinator.SetTargets( targets, error ) );
        ASSERT_TRUE( coordinator.Recover() );

        ASSERT_TRUE( coordinator.RequestUpdate( "svc", "test", true ) );
        CCoordinatorIdle idle( coordinator );
        ASSERT_TRUE( PumpCoordinatorUntil( pulse, coordinator, idle ) );
        CUpdateTarget* target = coordinator.FindTarget( "svc" );
        ASSERT_TRUE( GUCEF_NULL != target && 1 == target->GetStatus().installedSequence );
        const CORE::CString installed = CORE::CombinePath( CORE::CombinePath( installPath, "current" ), "data" );
        ASSERT_TRUE( ReadDiskFile( CORE::CombinePath( installed, "config.txt" ) ) == "configuration of release 1" );

        // a newer release: the policy of the target (automatic) makes it an update
        ASSERT_TRUE( source.Publish( Product, Channel, 2, MakeReleaseFiles( 2 ) ) );
        UInt64 serial = coordinator.GetLastJobEndSerial();
        ASSERT_TRUE( coordinator.RequestPolicyRun( "svc", "refresh" ) );
        // not twice
        CORE::CString reason;
        ASSERT_FALSE( coordinator.RequestPolicyRun( "svc", "refresh", &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "busy" ) >= 0 );
        ASSERT_TRUE( PumpCoordinatorUntil( pulse, coordinator, idle ) );
        ASSERT_TRUE( 2 == target->GetStatus().installedSequence );
        ASSERT_TRUE( ReadDiskFile( CORE::CombinePath( installed, "config.txt" ) ) == "configuration of release 2" );
        ASSERT_TRUE( CUpdateTarget::TARGETJOB_APPLY == LatestJobSince( coordinator, "svc", serial ) );
        ASSERT_FALSE( coordinator.RequestPolicyRun( "ghost" ) );

        // a manual target only checks, a download only target only prepares
        ASSERT_TRUE( source.Publish( Product, Channel, 3, MakeReleaseFiles( 3 ) ) );
        targets[ 0 ].policy = CUpdateTargetSettings::UPDATEPOLICY_MANUAL;
        ASSERT_TRUE( coordinator.SetTargets( targets, error ) );
        serial = coordinator.GetLastJobEndSerial();
        ASSERT_TRUE( coordinator.RequestPolicyRun( "svc" ) );
        ASSERT_TRUE( PumpCoordinatorUntil( pulse, coordinator, idle ) );
        ASSERT_TRUE( CUpdateTarget::TARGETJOB_CHECK == LatestJobSince( coordinator, "svc", serial ) );
        target = coordinator.FindTarget( "svc" );
        ASSERT_TRUE( 2 == target->GetStatus().installedSequence && CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == target->GetState() );

        targets[ 0 ].policy = CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY;
        ASSERT_TRUE( coordinator.SetTargets( targets, error ) );
        serial = coordinator.GetLastJobEndSerial();
        ASSERT_TRUE( coordinator.RequestPolicyRun( "svc" ) );
        ASSERT_TRUE( PumpCoordinatorUntil( pulse, coordinator, idle ) );
        ASSERT_TRUE( CUpdateTarget::TARGETJOB_PREPARE == LatestJobSince( coordinator, "svc", serial ) );
        target = coordinator.FindTarget( "svc" );
        ASSERT_TRUE( 2 == target->GetStatus().installedSequence && CUpdateTarget::TARGETSTATE_PREPARED == target->GetState() );

        coordinator.Shutdown( 1000 );
        ASSERT_FALSE( coordinator.RequestPolicyRun( "svc", CORE::CString::Empty, &reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUpdateServiceMountsTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Update Service Mounts TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "UpdateServiceMounts" );

    if ( !PrepareCodecs() )
        return;
    PerformInstallRootTests();
    PerformRepositoryTests();
    PerformCoordinatorTests();
}

/*-------------------------------------------------------------------------*/
