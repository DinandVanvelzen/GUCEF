/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_H
#include "gucefMT.h"
#define GUCEF_MT_H
#endif /* GUCEF_MT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#include "TestVfsMountLocking.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A thread that mounts a directory of the file system as an archive, once */
class CMountThread : public MT::CActiveObject
{
    public:

    CMountThread( const CORE::CString& directory, const CORE::CString& archiveName, const CORE::CString& mountPath )
        : MT::CActiveObject()
        , m_directory( directory )
        , m_archiveName( archiveName )
        , m_mountPath( mountPath )
        , m_started( 0 )
        , m_done( 0 )
        , m_mounted( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CMountThread() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsStarted( void ) const { return 0 != m_started.Load(); }
    bool IsDone( void ) const { return 0 != m_done.Load(); }
    bool IsMounted( void ) const { return 0 != m_mounted.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_started.Store( 1 );
        const bool mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_directory, m_archiveName, false, false, m_mountPath );
        m_mounted.Store( mounted ? 1 : 0 );
        m_done.Store( 1 );
        return true;
    }

    private:

    CORE::CString m_directory;
    CORE::CString m_archiveName;
    CORE::CString m_mountPath;
    MT::CTAtomic< UInt32 > m_started;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_mounted;
};

/** An archive of the file system whose load can be held at a gate, or made to fail, to stand for an archive of a remote place */
class CGatedLoadArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > entered;      /**< loads of an archive named "gated" that began */
    static MT::CTAtomic< UInt32 > open;         /**< 0 holds the loads of "gated" */
    static MT::CTAtomic< UInt32 > failLoads;    /**< 1 makes every load fail, after the gate */

    CGatedLoadArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CGatedLoadArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( settings.GetArchiveName() == "gated" )
        {
            entered.FetchAdd( 1 );
            for ( UInt32 waited=0; waited<30000 && 0 == open.Load(); ++waited )
                MT::ThreadDelay( 1 );
        }
        if ( 0 != failLoads.Load() )
            return false;
        return VFS::CFileSystemArchive::LoadArchive( settings );
    }

    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0 != failLoads.Load() ? CORE::CString( "the scripted source does not verify" ) : CORE::CString::Empty;
    }
};

MT::CTAtomic< UInt32 > CGatedLoadArchive::entered( 0 );
MT::CTAtomic< UInt32 > CGatedLoadArchive::open( 0 );
MT::CTAtomic< UInt32 > CGatedLoadArchive::failLoads( 0 );

typedef CORE::CTFactory< VFS::CArchive, CGatedLoadArchive, MT::CMutex > TGatedLoadArchiveFactory;

/** An archive of the file system that says its source is stale when it is refreshed, and counts the refreshes */
class CRefreshingArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > refreshes;
    static MT::CTAtomic< UInt32 > upToDate;

    CRefreshingArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CRefreshingArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Refresh( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        refreshes.FetchAdd( 1 );
        if ( 0 == upToDate.Load() )
        {
            failureReason = "the source is stale";
            return false;
        }
        failureReason.Clear();
        return true;
    }
};

MT::CTAtomic< UInt32 > CRefreshingArchive::refreshes( 0 );
MT::CTAtomic< UInt32 > CRefreshingArchive::upToDate( 0 );

typedef CORE::CTFactory< VFS::CArchive, CRefreshingArchive, MT::CMutex > TRefreshingArchiveFactory;

/** An archive of the file system that follows a source and says what a refresh did as a script tells it to */
class CScriptedRefreshArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > next;         /**< the VFS::TRefreshResult the next refresh answers */
    static MT::CTAtomic< UInt32 > refreshes;

    CScriptedRefreshArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CScriptedRefreshArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual VFS::TRefreshResult RefreshWithResult( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        refreshes.FetchAdd( 1 );
        const VFS::TRefreshResult result = (VFS::TRefreshResult) next.Load();
        if ( VFS::REFRESH_FAILED == result )
            failureReason = "the scripted source cannot be reached";
        else
            failureReason.Clear();
        return result;
    }
};

MT::CTAtomic< UInt32 > CScriptedRefreshArchive::next( 0 );
MT::CTAtomic< UInt32 > CScriptedRefreshArchive::refreshes( 0 );

typedef CORE::CTFactory< VFS::CArchive, CScriptedRefreshArchive, MT::CMutex > TScriptedRefreshArchiveFactory;

/** An archive of the file system that stores a document the generic way of the archive base class: a temporary sibling and a move */
class CGenericAtomicStoreArchive : public VFS::CFileSystemArchive
{
    public:

    CGenericAtomicStoreArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CGenericAtomicStoreArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool StoreAsFileAtomically( const VFS::CString& filePath          ,
                                        const CORE::CDynamicBuffer& data      ,
                                        const bool overwrite                  ) GUCEF_VIRTUAL_OVERRIDE
    {
        return VFS::CArchive::StoreAsFileAtomically( filePath, data, overwrite );
    }
};

typedef CORE::CTFactory< VFS::CArchive, CGenericAtomicStoreArchive, MT::CMutex > TGenericAtomicStoreArchiveFactory;

/** A thread that mounts an archive of the gated type, once */
class CGatedMountThread : public MT::CActiveObject
{
    public:

    CGatedMountThread( const CORE::CString& directory, const CORE::CString& archiveName, const CORE::CString& archiveType, const CORE::CString& mountPath )
        : MT::CActiveObject()
        , m_directory( directory )
        , m_archiveName( archiveName )
        , m_archiveType( archiveType )
        , m_mountPath( mountPath )
        , m_done( 0 )
        , m_mounted( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CGatedMountThread() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsDone( void ) const { return 0 != m_done.Load(); }
    bool IsMounted( void ) const { return 0 != m_mounted.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CArchiveSettings settings;
        settings.SetArchiveName( m_archiveName );
        settings.SetArchiveType( m_archiveType );
        settings.SetArchivePath( m_directory );
        settings.SetActualArchivePath( m_directory );
        settings.SetMountPath( m_mountPath );
        settings.SetWriteableRequested( true );
        m_mounted.Store( VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings ) ? 1 : 0 );
        m_done.Store( 1 );
        return true;
    }

    private:

    CORE::CString m_directory;
    CORE::CString m_archiveName;
    CORE::CString m_archiveType;
    CORE::CString m_mountPath;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_mounted;
};

/** A directory of its own in the temporary directory, removed with the object */
class CTempDir
{
    public:

    explicit CTempDir( const CORE::CString& tag )
        : m_path( CORE::CombinePath( CORE::TempDir(), "gucefvfs-" + tag + "-" + CORE::ToString( (UInt32) MT::PrecisionTickCount() ) ) )
    {
        CORE::CreateDirs( m_path );
    }
    ~CTempDir() { CORE::DeleteDir( m_path, true ); }
    const CORE::CString& GetPath( void ) const { return m_path; }

    private:

    CORE::CString m_path;
};

UInt32
CountEntries( const CORE::CString& directory )
{
    UInt32 count = 0;
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( directory ) )
    {
        do
        {
            const CORE::CString name = iterator.GetResourceName();
            if ( name != "." && name != ".." )
                ++count;
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    return count;
}

UInt64
NowMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformVfsMountLockingTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "VfsMountLocking" );

    GUCEF_TESTFW_TESTCASE( "Mount: a file system archive whose directory watcher waits for the pulse generator does not hold the VFS; the thread that holds the pulse generator reads the VFS meanwhile, and the mount completes once it lets go" )
    try
    {
        const CORE::CString directory = CORE::CombinePath( CORE::TempDir(), "gucefvfs-mountlocking-" + CORE::ToString( (UInt32) MT::PrecisionTickCount() ) );
        ASSERT_TRUE( CORE::CreateDirs( directory ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        CMountThread mount( directory, "MountLockingTest", "mountlockingtest" );
        UInt64 readMs = 0;
        bool otherMountFound = true;
        {
            // this thread holds the pulse generator as the pulse thread does while it notifies
            CORE::CNotifierScopeLock pulseLock( pulse.GetPointerAlways() );
            ASSERT_TRUE( mount.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && !mount.IsStarted(); waited += 5 )
                MT::ThreadDelay( 5 );
            // the mount is now making its archive, whose watcher waits for the lock this thread holds
            MT::ThreadDelay( 300 );
            ASSERT_FALSE( mount.IsDone() );
            const UInt64 start = NowMs();
            otherMountFound = vfs.IsMountedArchive( "/nosuchmountlockingtest/" );
            readMs = NowMs() - start;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsMountLocking: a read of the VFS while a mount waited for the pulse generator took " << readMs << " ms" );
        ASSERT_FALSE( otherMountFound );
        ASSERT_TRUE( readMs < 5000 );

        // let go: the mount completes
        for ( UInt32 waited=0; waited<30000 && !mount.IsDone(); waited += 5 )
            MT::ThreadDelay( 5 );
        ASSERT_TRUE( mount.IsDone() && mount.IsMounted() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountLockingTest" ) );
        CORE::DeleteDir( directory, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: an archive that is slow to load does not hold the VFS: another mount completes and the VFS is read meanwhile, the slow one is published when it has loaded" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::entered.Store( 0 );
        CGatedLoadArchive::open.Store( 0 );
        CGatedLoadArchive::failLoads.Store( 0 );
        CTempDir slowDir( "slowmount" );
        CTempDir fastDir( "fastmount" );

        {
            CGatedMountThread slowMount( slowDir.GetPath(), "gated", "gatedloadarchive", "/gatedmount/" );
            ASSERT_TRUE( slowMount.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && 0 == CGatedLoadArchive::entered.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( 1 == CGatedLoadArchive::entered.Load() );

            // the slow archive is loading and holds the gate: it is on its way, not mounted
            ASSERT_TRUE( 1 == vfs.GetPendingMountCount() );
            ASSERT_FALSE( slowMount.IsDone() );

            // the other mount completes meanwhile, and so do reads and an unmount of it
            const UInt64 start = NowMs();
            ASSERT_TRUE( vfs.AddRoot( fastDir.GetPath(), "FastWhileSlow", false, false, "fastwhileslow" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/fastwhileslow/" ) );
            ASSERT_FALSE( vfs.IsMountedArchive( "/gatedmount/" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FastWhileSlow" ) );
            const UInt64 elapsedMs = NowMs() - start;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsMountLocking: a mount, a read and an unmount took " << elapsedMs << " ms while another mount was loading" );
            ASSERT_TRUE( elapsedMs < 5000 );
            ASSERT_FALSE( slowMount.IsDone() );
            ASSERT_TRUE( 1 == vfs.GetPendingMountCount() );

            // the gate opens: the slow archive is published
            CGatedLoadArchive::open.Store( 1 );
            for ( UInt32 waited=0; waited<30000 && !slowMount.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( slowMount.IsDone() && slowMount.IsMounted() );
            ASSERT_TRUE( 0 == vfs.GetPendingMountCount() );
            ASSERT_TRUE( vfs.IsMountedArchive( "/gatedmount/" ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        }
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gated" ) );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: two mounts that load at the same time both complete, and a mount whose load fails is not mounted" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::entered.Store( 0 );
        CGatedLoadArchive::open.Store( 0 );
        CGatedLoadArchive::failLoads.Store( 0 );
        CTempDir dirOne( "twomounts1" );
        CTempDir dirTwo( "twomounts2" );

        {
            // both of the same type, both held at the gate by their name; the second is not named "gated" and loads at once
            CGatedMountThread first( dirOne.GetPath(), "gated", "gatedloadarchive", "/gatedfirst/" );
            ASSERT_TRUE( first.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && 0 == CGatedLoadArchive::entered.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            CGatedMountThread second( dirTwo.GetPath(), "notgated", "gatedloadarchive", "/gatedsecond/" );
            ASSERT_TRUE( second.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && !second.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( second.IsDone() && second.IsMounted() );
            ASSERT_FALSE( first.IsDone() );
            CGatedLoadArchive::open.Store( 1 );
            for ( UInt32 waited=0; waited<30000 && !first.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( first.IsDone() && first.IsMounted() );
        }
        ASSERT_TRUE( vfs.IsMountedArchive( "/gatedfirst/" ) && vfs.IsMountedArchive( "/gatedsecond/" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gated" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "notgated" ) );

        // a load that fails: nothing is mounted, nothing stays pending, the reason is kept
        CGatedLoadArchive::failLoads.Store( 1 );
        CTempDir dirFail( "failmount" );
        CGatedMountThread failing( dirFail.GetPath(), "notgated", "gatedloadarchive", "/gatedfail/" );
        ASSERT_TRUE( failing.Activate( GUCEF_NULL, 1, 1 ) );
        for ( UInt32 waited=0; waited<5000 && !failing.IsDone(); waited += 2 )
            MT::ThreadDelay( 2 );
        ASSERT_TRUE( failing.IsDone() && !failing.IsMounted() );
        ASSERT_FALSE( vfs.IsMountedArchive( "/gatedfail/" ) );
        ASSERT_TRUE( 0 == vfs.GetPendingMountCount() );
        CGatedLoadArchive::failLoads.Store( 0 );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: the reason of a refused mount is kept: no factory, a load that fails, a sealed prefix; a mount that succeeds clears it" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "mountreason" );

        // nothing yet
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "MountReasonFirst", false, false, "mountreasonfirst" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountReasonFirst" ) );

        // an archive type nobody made a factory for
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonNoFactory", false, false, "mountreasonnofactory", "no-such-archive-type" ) );
        const CORE::CString noFactory = vfs.GetLastMountFailureReason();
        ASSERT_TRUE( noFactory.HasSubstr( "no-such-archive-type" ) >= 0 );

        // an archive that does not load
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::failLoads.Store( 1 );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonFails", false, false, "mountreasonfails", "gatedloadarchive" ) );
        const CORE::CString loadFailed = vfs.GetLastMountFailureReason();
        ASSERT_TRUE( loadFailed.HasSubstr( "Failed to load" ) >= 0 && loadFailed.HasSubstr( "gatedloadarchive" ) >= 0 );
        ASSERT_TRUE( loadFailed != noFactory );
        // what the archive knows of its own failure is part of the reason
        ASSERT_TRUE( loadFailed.HasSubstr( "the scripted source does not verify" ) >= 0 );
        CGatedLoadArchive::failLoads.Store( 0 );

        // a path that is sealed for another type
        ASSERT_TRUE( vfs.SealPrefix( "/mountreasonsealed/", "somethingelse" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonSealed", false, false, "mountreasonsealed/inside" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "sealed" ) >= 0 );
        ASSERT_TRUE( vfs.UnsealPrefix( "/mountreasonsealed/" ) );

        // a mount that works clears it
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "MountReasonLast", false, false, "mountreasonlast" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountReasonLast" ) );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: an archive without a source to follow succeeds, an archive that cannot bring itself up to date says why, an unknown mount is refused" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "refresh" );
        TRefreshingArchiveFactory factory;
        vfs.RegisterArchiveFactory( "refreshingarchive", factory );

        // the file system has nothing to re-index
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "RefreshPlain", false, false, "refreshplain" ) );
        CORE::CString reason( "stale text" );
        ASSERT_TRUE( vfs.RefreshArchive( "RefreshPlain", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "RefreshPlain" ) );

        // an archive that follows a source
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "RefreshFollowing", false, false, "refreshfollowing", "refreshingarchive" ) );
        CRefreshingArchive::refreshes.Store( 0 );
        CRefreshingArchive::upToDate.Store( 0 );
        ASSERT_FALSE( vfs.RefreshArchive( "RefreshFollowing", reason ) );
        ASSERT_TRUE( reason == "the source is stale" );
        ASSERT_TRUE( 1 == CRefreshingArchive::refreshes.Load() );
        CRefreshingArchive::upToDate.Store( 1 );
        ASSERT_TRUE( vfs.RefreshArchive( "RefreshFollowing", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == CRefreshingArchive::refreshes.Load() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "RefreshFollowing" ) );

        // a mount that is not there
        ASSERT_FALSE( vfs.RefreshArchive( "RefreshNotMounted", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "RefreshNotMounted" ) >= 0 );
        vfs.UnregisterArchiveFactory( "refreshingarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RefreshWithResult: unsupported, unchanged, changed and failed are told apart, the bool form maps them, an archive that only has the bool form is still asked" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "refreshresult" );
        TScriptedRefreshArchiveFactory scriptedFactory;
        vfs.RegisterArchiveFactory( "scriptedrefresharchive", scriptedFactory );
        TRefreshingArchiveFactory legacyFactory;
        vfs.RegisterArchiveFactory( "refreshingarchive", legacyFactory );

        // an archive that follows no source
        CORE::CString reason( "stale text" );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultPlain", false, false, "resultplain" ) );
        ASSERT_TRUE( VFS::REFRESH_UNSUPPORTED == vfs.RefreshArchiveWithResult( "ResultPlain", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultPlain" ) );

        // an archive that follows a source, with every answer it has
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultScripted", false, false, "resultscripted", "scriptedrefresharchive" ) );
        CScriptedRefreshArchive::refreshes.Store( 0 );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_UNCHANGED );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_CHANGED );
        ASSERT_TRUE( VFS::REFRESH_CHANGED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_UNSUPPORTED );
        ASSERT_TRUE( VFS::REFRESH_UNSUPPORTED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_FAILED );
        ASSERT_TRUE( VFS::REFRESH_FAILED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason == "the scripted source cannot be reached" );
        ASSERT_FALSE( vfs.RefreshArchive( "ResultScripted", reason ) );
        ASSERT_TRUE( reason == "the scripted source cannot be reached" );
        ASSERT_TRUE( 8 == CScriptedRefreshArchive::refreshes.Load() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultScripted" ) );

        // an archive that only has the bool form: it is asked through it and a failure stays a failure
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultLegacy", false, false, "resultlegacy", "refreshingarchive" ) );
        CRefreshingArchive::upToDate.Store( 0 );
        ASSERT_FALSE( vfs.RefreshArchive( "ResultLegacy", reason ) );
        ASSERT_TRUE( reason == "the source is stale" );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultLegacy" ) );

        // a mount that is not there
        ASSERT_TRUE( VFS::REFRESH_FAILED == vfs.RefreshArchiveWithResult( "ResultNotMounted", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "ResultNotMounted" ) >= 0 );
        vfs.UnregisterArchiveFactory( "scriptedrefresharchive" );
        vfs.UnregisterArchiveFactory( "refreshingarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StoreAsFileAtomically: a document is stored whole, replaced whole, an existing file is kept without overwrite, nothing else is left in the directory" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGenericAtomicStoreArchiveFactory genericFactory;
        vfs.RegisterArchiveFactory( "genericatomicarchive", genericFactory );

        // the file system archive (a temporary file beside the target, synced, renamed) and the generic way of the archive
        // base class (a temporary sibling written through StoreAsFile and moved) give the same outcome
        const char* archiveTypes[ 2 ] = { "filesystem", "genericatomicarchive" };
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CTempDir directory( "atomicstore" );
            const CORE::CString name = CORE::CString( "AtomicStore" ) + CORE::ToString( variant );
            const CORE::CString mount = CORE::CString( "atomicstore" ) + CORE::ToString( variant ) + "/";
            ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), name, true, false, mount, ( 0 == variant ? VFS::CVFS::FileSystemArchiveTypeName : CORE::CString( archiveTypes[ variant ] ) ) ) );

            CORE::CDynamicBuffer first;
            first.Append( "first version", 13 );
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", first ) );
            CORE::CDynamicBuffer loaded;
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 13 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "first version", 13 ) );

            CORE::CDynamicBuffer second;
            second.Append( "second", 6 );
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", second ) );
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 6 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "second", 6 ) );

            // an existing file is not replaced when that is not wanted
            CORE::CDynamicBuffer third;
            third.Append( "third", 5 );
            ASSERT_FALSE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", third, false ) );
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 6 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "second", 6 ) );

            // a new file without overwrite
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/other.json", third, false ) );
            ASSERT_TRUE( vfs.FileExists( "/" + mount + "docs/other.json" ) );

            // only the two documents are in the directory: no temporary file is left
            ASSERT_TRUE( 2 == CountEntries( CORE::CombinePath( directory.GetPath(), "docs" ) ) );

            // a path that no writeable mount serves
            ASSERT_FALSE( vfs.StoreAsFileAtomically( "/nosuchatomicmount/file.json", first ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( name ) );
        }
        vfs.UnregisterArchiveFactory( "genericatomicarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Storage: the free space and the volume of a VFS path that a file system archive serves, also for a path that is not there yet" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "storage" );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "StorageProbe", true, false, "storageprobe" ) );

        CORE::CString nativePath;
        ASSERT_TRUE( vfs.GetNativePath( "/storageprobe/not/yet/there.bin", nativePath, true ) );
        ASSERT_TRUE( nativePath.HasSubstr( directory.GetPath() ) == 0 );
        ASSERT_TRUE( nativePath.HasSubstr( "there.bin" ) >= 0 );

        UInt64 freeBytes = 0;
        ASSERT_TRUE( vfs.GetFreeStorageSpace( "/storageprobe/not/yet/there.bin", freeBytes ) );
        ASSERT_TRUE( freeBytes > 0 );

        // the same volume as the directory itself
        CORE::CString volumeOfPath;
        CORE::CString volumeOfDirectory;
        ASSERT_TRUE( vfs.GetStorageVolumeId( "/storageprobe/not/yet/there.bin", volumeOfPath ) );
        ASSERT_TRUE( CORE::GetStorageVolumeIdOfPath( directory.GetPath(), volumeOfDirectory ) );
        ASSERT_TRUE( volumeOfPath == volumeOfDirectory );

        // a read only mount is no place to write to, the root of the mount is a directory
        ASSERT_TRUE( vfs.GetStorageVolumeId( "/storageprobe/", volumeOfPath ) && volumeOfPath == volumeOfDirectory );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "StorageProbe" ) );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "StorageProbeReadOnly", false, false, "storageprobero" ) );
        ASSERT_FALSE( vfs.GetFreeStorageSpace( "/storageprobero/not/yet/there.bin", freeBytes, true ) );
        ASSERT_TRUE( vfs.GetFreeStorageSpace( "/storageprobero/not/yet/there.bin", freeBytes, false ) && freeBytes > 0 );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "StorageProbeReadOnly" ) );

        // nothing serves it
        ASSERT_FALSE( vfs.GetFreeStorageSpace( "/nosuchstoragemount/file.bin", freeBytes ) );
        ASSERT_TRUE( 0 == freeBytes );
        ASSERT_FALSE( vfs.GetStorageVolumeId( "/nosuchstoragemount/file.bin", volumeOfPath ) );
        ASSERT_TRUE( volumeOfPath.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Seal: a sealed prefix with a character that is more than one byte is matched by its bytes" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "sealutf8" );

        // the prefix has a two byte character: inside it a mount of another type is refused, beside it one is accepted
        ASSERT_TRUE( vfs.SealPrefix( "/s\xC3\xA9" "al/", "somethingelse" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "SealUtf8Inside", false, false, "s\xC3\xA9" "al/a" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "SealUtf8Deep", false, false, "s\xC3\xA9" "al/a/b" ) );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "SealUtf8Beside", false, false, "s\xC3\xA9" "alx" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "SealUtf8Beside" ) );
        ASSERT_TRUE( vfs.UnsealPrefix( "/s\xC3\xA9" "al/" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
