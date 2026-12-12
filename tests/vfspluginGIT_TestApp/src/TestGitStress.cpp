/*
 *  vfspluginGIT_TestApp: tests of the git VFS plugin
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#include "gucefVFS_CVfsThreadPolicyScope.h"
#define GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H ? */

#ifndef GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#include "gucefVFS_CRemoteArchiveEvents.h"
#define GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#endif /* GUCEF_VFS_CREMOTEARCHIVEEVENTS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "vfspluginGIT_CGitArchive.h"
#include "TestGitUtils.h"
#include "TestGitGroups.h"

using namespace GUCEF;
using namespace GitTest;

typedef VFSPLUGIN::GIT::CGitArchive TGitArchive;
typedef VFSPLUGIN::GIT::CGitSettings TGitSettings;
typedef VFSPLUGIN::GIT::CGitRepository TGitRepository;

namespace {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Ends the process when a case does not finish within its limit: a case that hangs (a deadlock) is reported as such instead of
 *  stopping the run without a word. Disarmed by the destructor.
 */
class CWatchdog : public MT::CActiveObject
{
    public:

    CWatchdog( const char* caseName, UInt32 limitMs )
        : MT::CActiveObject(), m_caseName( caseName ), m_limitMs( limitMs ), m_disarmed( false )
    {GUCEF_TRACE;

        Activate();
    }

    virtual ~CWatchdog() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_disarmed.Store( true );
        Deactivate( false, true );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt64 start = MT::PrecisionTickCount();
        while ( !m_disarmed.Load() )
        {
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) m_limitMs )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GitStressTest: the case \"" << m_caseName << "\" did not finish within " << m_limitMs << " ms: it hangs, the run ends" );
                CORE::CLogStreamScope::FlushLogs();
                ::fprintf( stderr, "GitStressTest: watchdog: the case \"%s\" did not finish within %u ms\n", m_caseName.c_str(), (unsigned) m_limitMs );
                ::fflush( stderr );
                ::abort();
            }
            MT::ThreadDelay( 50 );
        }
        return true;
    }

    private:

    std::string m_caseName;
    UInt32 m_limitMs;
    MT::CTAtomic< bool > m_disarmed;
};

/*-------------------------------------------------------------------------*/

/** A thread that runs a body until it is told to stop or its own deadline passes */
class CLoopThread : public MT::CActiveObject
{
    public:

    explicit CLoopThread( UInt32 deadlineMs )
        : MT::CActiveObject(), m_stop( false ), m_done( false ), m_deadlineMs( deadlineMs ), m_rounds( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CLoopThread() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_stop.Store( true );
        Deactivate( false, true );
    }

    void Stop( void ) { m_stop.Store( true ); }

    /** Stops the thread and waits for it; a derived class calls it in its destructor, before its own part is gone */
    void Halt( void )
    {GUCEF_TRACE;

        m_stop.Store( true );
        Deactivate( false, true );
    }
    bool IsDone( void ) const { return m_done.Load(); }
    UInt32 GetRounds( void ) const { return m_rounds.Load(); }
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    /** Waits until the thread finished; false when it did not within the time */
    bool WaitDone( UInt32 timeoutMs ) const
    {GUCEF_TRACE;

        for ( UInt32 waited = 0; waited < timeoutMs && !IsDone(); waited += 10 )
            MT::ThreadDelay( 10 );
        return IsDone();
    }

    protected:

    /** One round of the work; false ends the thread */
    virtual bool Round( UInt32 round ) = 0;

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt64 start = MT::PrecisionTickCount();
        try
        {
            for ( UInt32 round = 0; !m_stop.Load(); ++round )
            {
                if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) m_deadlineMs )
                    break;
                if ( !Round( round ) )
                    break;
                m_rounds.FetchAdd( 1 );
            }
        }
        catch ( ... )
        {
            OnException();
        }
        m_done.Store( true );
        return true;
    }

    virtual void OnException( void ) = 0;

    MT::CTAtomic< bool > m_stop;

    private:

    MT::CTAtomic< bool > m_done;
    UInt32 m_deadlineMs;
    MT::CTAtomic< UInt32 > m_rounds;
};

/*-------------------------------------------------------------------------*/

/** Counts the remote archive events that an archive raises, and those that come after a mark */
class CEventCounter : public CORE::CObserver
{
    public:

    CEventCounter( void ) : CORE::CObserver(), m_total( 0 ), m_afterMark( 0 ), m_marked( false ) {}
    virtual ~CEventCounter() { UnsubscribeAllFromObserver(); }

    void Mark( void ) { m_marked.Store( true ); }
    UInt32 GetTotal( void ) const { return m_total.Load(); }
    UInt32 GetAfterMark( void ) const { return m_afterMark.Load(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !VFS::CRemoteArchiveEvents::IsRemoteArchiveEvent( eventId ) )
            return;
        m_total.FetchAdd( 1 );
        if ( m_marked.Load() )
            m_afterMark.FetchAdd( 1 );
    }

    private:

    MT::CTAtomic< UInt32 > m_total;
    MT::CTAtomic< UInt32 > m_afterMark;
    MT::CTAtomic< bool > m_marked;
};

/*-------------------------------------------------------------------------*/

/** A small pseudo random number generator, one per thread */
UInt32
NextRandom( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return state >> 8;
}

/*-------------------------------------------------------------------------*/

bool
StoreText( VFS::CArchive& archive, const std::string& path, const std::string& text, bool overwrite = true )
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    data.Append( text.c_str(), (UInt32) text.size() );
    return archive.StoreAsFile( path.c_str(), data, 0, overwrite );
}

/*-------------------------------------------------------------------------*/

/** Reads the whole file; false when it cannot be opened or not all of its bytes could be read */
bool
ReadText( VFS::CArchive& archive, const std::string& path, std::string& text )
{GUCEF_TRACE;

    text.clear();
    VFS::TBasicVfsResourcePtr file = archive.GetFile( path.c_str(), "rb" );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    const UInt64 size = access->GetSize();
    if ( 0 == size )
        return true;
    std::vector< char > bytes( (size_t) size );
    const UInt32 got = access->Read( &bytes[ 0 ], 1, (UInt32) size );
    if ( got != size )
        return false;
    text.assign( &bytes[ 0 ], (size_t) size );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The content of 'branch:path' of a repository, "<absent>" when it has no such file */
std::string
GitShow( const CORE::CString& repo, const std::string& branch, const std::string& path )
{GUCEF_TRACE;

    std::string output;
    if ( !RunGit( repo, MakeArgs( "show", ( branch + ":" + path ).c_str() ), &output ) )
        return "<absent>";
    return output;
}

/*-------------------------------------------------------------------------*/

std::string
Trimmed( const std::string& text )
{GUCEF_TRACE;

    size_t begin = 0;
    size_t end = text.size();
    while ( begin < end && ::isspace( (unsigned char) text[ begin ] ) )
        ++begin;
    while ( end > begin && ::isspace( (unsigned char) text[ end - 1 ] ) )
        --end;
    return text.substr( begin, end - begin );
}

/*-------------------------------------------------------------------------*/

/** A bare repository with one commit that holds "stable/0.txt" .. "stable/3.txt" and a README, cloned from a work tree repository */
class CStressBareRepo
{
    public:

    explicit CStressBareRepo( const char* name )
        : m_source( ( std::string( name ) + "_src" ).c_str() )
        , m_dir( ( std::string( name ) + "_bare" ).c_str() )
        , m_path()
        , m_branch()
        , m_ok( false )
    {GUCEF_TRACE;

        if ( !m_source.IsUsable() )
            return;
        bool ok = m_source.WriteText( "README.md", "stress\n" );
        for ( UInt32 i = 0; i < StableCount; ++i )
            ok = ok && m_source.WriteText( StablePath( i ).c_str(), InitialText( i ).c_str() );
        ok = ok && !m_source.Commit( "initial" ).IsNULLOrEmpty();
        std::string branch;
        ok = ok && RunGit( m_source.GetPath(), MakeArgs( "rev-parse", "--abbrev-ref", "HEAD" ), &branch );
        m_branch = Trimmed( branch );
        m_path = CORE::CombinePath( m_dir.GetPath(), "repo.git" );
        ok = ok && !m_branch.empty() && RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", m_source.GetPath().C_String(), m_path.C_String() ) );
        m_ok = ok;
    }

    static const UInt32 StableCount = 4;
    static std::string StablePath( UInt32 i ) { return "stable/" + CORE::ToString( i ).STL_String() + ".txt"; }
    static std::string InitialText( UInt32 i ) { return "stable " + CORE::ToString( i ).STL_String() + " initial\n"; }

    bool IsOk( void ) const { return m_ok; }
    const CORE::CString& GetPath( void ) const { return m_path; }
    const std::string& GetBranch( void ) const { return m_branch; }

    private:

    CTestGitRepo m_source;
    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_path;
    std::string m_branch;
    bool m_ok;
};

/*-------------------------------------------------------------------------*/

TGitSettings
WriteSettings( const std::string& backend, const CORE::CString& repository, const std::string& branch )
{GUCEF_TRACE;

    TGitSettings settings;
    settings.repository = repository;
    settings.branch = branch.c_str();
    settings.writeable = true;
    settings.backend = backend.c_str();
    settings.commandTimeoutMs = 120000;
    settings.maxCommitRetries = 60;
    return settings;
}

/*-------------------------------------------------------------------------*/

std::vector< std::string >
Backends( void )
{GUCEF_TRACE;

    std::vector< std::string > backends;
    backends.push_back( "git" );
    if ( TGitRepository::IsLibgit2Available() )
        backends.push_back( "libgit2" );
    return backends;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UNLOAD WHILE READING AND SUBMITTING                                //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the threads of an unload round share */
struct SUnloadRound
{
    TGitArchive* archive;                       /**< calls on it stop before it is deleted */
    const SStandardRepo* info;
    MT::CTAtomic< bool > archiveCallsAllowed;   /**< cleared before the archive object is deleted */
    MT::CTAtomic< bool > unloaded;              /**< set once UnloadArchive() returned */
    MT::CTAtomic< UInt32 > wrongBytes;          /**< a read that succeeded with bytes that are not those of the file */
    MT::CTAtomic< UInt32 > readsAfterUnload;    /**< reads through open files that started after the unload */
    MT::CTAtomic< UInt32 > succeededAfterUnload;/**< of those, the ones that gave bytes */
    MT::CTAtomic< UInt32 > exceptions;

    SUnloadRound( void ) : archive( GUCEF_NULL ), info( GUCEF_NULL ), archiveCallsAllowed( true ), unloaded( false ), wrongBytes( 0 ), readsAfterUnload( 0 ), succeededAfterUnload( 0 ), exceptions( 0 ) {}
};

/**
 *  Reads the files of the standard repository through the archive and through files it keeps open across the unload. A thread
 *  that never waits (FAIL_AND_FETCH) starts a background job with every miss: those are the submits that race with the unload.
 */
class CUnloadReader : public CLoopThread
{
    public:

    CUnloadReader( SUnloadRound& shared, UInt32 threadNr, bool neverWaits )
        : CLoopThread( 120000 ), m_shared( shared ), m_threadNr( threadNr ), m_neverWaits( neverWaits ), m_random( 977 + threadNr * 7919 )
    {GUCEF_TRACE;
    }


    virtual ~CUnloadReader() GUCEF_VIRTUAL_OVERRIDE { Halt(); }

    protected:

    virtual bool Round( UInt32 round ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CVfsThreadPolicyScope policy( VFS::CVfsGlobal::Instance()->GetThreadPolicyRegistry(),
                                           VFS::CVfsThreadPolicy( m_neverWaits ? VFS::MISSACTION_FAIL_AND_FETCH : VFS::MISSACTION_WAIT ) );

        // through the archive, while it may be called
        if ( m_shared.archiveCallsAllowed.Load() )
        {
            TGitArchive& archive = *m_shared.archive;
            if ( m_neverWaits )
            {
                // every path is new: every miss is a submit of a background job
                const std::string missing = "miss/" + CORE::ToString( m_threadNr ).STL_String() + "/" + CORE::ToString( round ).STL_String() + ".txt";
                archive.FileExists( missing.c_str() );
                archive.FileExists( "src/main.cpp" );
                archive.DirExists( "sub/dir" );
                ListFiles( archive, ( "lst" + CORE::ToString( round % 13 ).STL_String() ).c_str(), false );
            }
            else
            {
                archive.FileExists( "README.md" );
                ListFiles( archive, "", true );
            }

            // a file kept open for the rest of the round, and longer: some of them outlive the unload
            if ( m_open.size() < 4 )
            {
                VFS::TBasicVfsResourcePtr file = archive.GetFile( 0 == round % 2 ? "big.bin" : "bin/data.bin", "rb" );
                if ( !file.IsNULL() && !file->GetAccess().IsNULL() )
                {
                    m_open.push_back( file );
                    m_openIsBig.push_back( 0 == round % 2 );
                }
            }
        }

        // through the open files
        for ( size_t i = 0; i < m_open.size(); ++i )
        {
            const CORE::CDynamicBuffer& whole = m_openIsBig[ i ] ? m_shared.info->big : m_shared.info->binary;
            const UInt32 size = whole.GetDataSize();
            if ( 0 == size )
                continue;
            const UInt32 offset = NextRandom( m_random ) % size;
            const UInt32 length = 1 + NextRandom( m_random ) % ( size - offset < 70000 ? size - offset : 70000 );
            const bool afterUnload = m_shared.unloaded.Load();
            CORE::IOAccessPtr access = m_open[ i ]->GetAccess();
            if ( access.IsNULL() )
                continue;
            CORE::CDynamicBuffer got;
            got.SetBufferSize( length + 1, false );
            UInt32 read = 0;
            if ( 0 == access->Setpos( offset ) )
                read = access->Read( got.GetBufferPtr(), 1, length );
            if ( read > 0 && !SameBytes( whole, offset, got.GetConstBufferPtr(), read ) )
                m_shared.wrongBytes.FetchAdd( 1 );
            if ( afterUnload )
            {
                m_shared.readsAfterUnload.FetchAdd( 1 );
                if ( read > 0 )
                    m_shared.succeededAfterUnload.FetchAdd( 1 );
            }
        }
        if ( m_open.size() >= 4 && 0 == NextRandom( m_random ) % 3 && m_shared.archiveCallsAllowed.Load() )
        {
            m_open.erase( m_open.begin() );
            m_openIsBig.erase( m_openIsBig.begin() );
        }
        MT::ThreadDelay( 0 == NextRandom( m_random ) % 4 ? 1 : 0 );
        return true;
    }

    virtual void OnException( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_shared.exceptions.FetchAdd( 1 );
    }

    private:

    SUnloadRound& m_shared;
    UInt32 m_threadNr;
    bool m_neverWaits;
    UInt32 m_random;
    std::vector< VFS::TBasicVfsResourcePtr > m_open;
    std::vector< bool > m_openIsBig;
};

/*-------------------------------------------------------------------------*/

void
UnloadWhileReadingAndSubmitting( void )
{GUCEF_TRACE;

    CTestGitRepo repo( "vfsgit_stress_unload" );
    SStandardRepo info;
    ASSERT_TRUE( BuildStandardRepo( repo, info ) );
    TESTFW::CScopedTestDir cacheDir( "vfsgit_stress_cache" );

    const UInt32 rounds = 12;
    UInt32 lateAccepted = 0, lateEvents = 0, lateReads = 0, wrongBytes = 0, exceptions = 0, unjoined = 0, submittedTotal = 0;
    for ( UInt32 round = 0; round < rounds; ++round )
    {
        TGitSettings settings;
        settings.repository = repo.GetPath();
        settings.blockCacheFolder = cacheDir.GetPath();
        settings.cacheIdentity = ( "stress-" + CORE::ToString( round ).STL_String() ).c_str();   // a cache of its own per round: every round misses
        settings.maxBackgroundFetches = 3;
        settings.maxQueuedFetches = 32;
        settings.metadataTtlMs = 0;

        SUnloadRound shared;
        shared.info = &info;
        shared.archive = GUCEF_NEW TGitArchive();
        if ( !shared.archive->LoadArchive( settings, "git-stress-unload" ) )
        {
            ASSERT_TRUE( false );
            GUCEF_DELETE shared.archive;
            continue;
        }
        VFS::CVfsFetchSchedulerPtr scheduler = shared.archive->GetFetchScheduler();
        ASSERT_TRUE( !scheduler.IsNULL() );
        CEventCounter events;
        events.SubscribeTo( shared.archive );

        {
            CUnloadReader waiting1( shared, 0, false ), waiting2( shared, 1, false ), never1( shared, 2, true ), never2( shared, 3, true );
            ASSERT_TRUE( waiting1.Activate() && waiting2.Activate() && never1.Activate() && never2.Activate() );

            // the unload comes at a different moment every round, while all of them are busy
            MT::ThreadDelay( 20 + ( round * 37 ) % 120 );
            shared.archive->UnloadArchive();
            VFS::CVfsFetchScheduler::SCounters atUnload;
            scheduler->GetCounters( atUnload );
            events.Mark();
            shared.unloaded.Store( true );
            submittedTotal += (UInt32) ( atUnload.accepted + atUnload.merged + atUnload.refused );

            // the calls go on against the unloaded archive, then the archive object goes while files of it are still open
            MT::ThreadDelay( 60 );
            shared.archiveCallsAllowed.Store( false );
            MT::ThreadDelay( 20 );
            events.UnsubscribeAllFromObserver();
            GUCEF_DELETE shared.archive;
            shared.archive = GUCEF_NULL;
            MT::ThreadDelay( 40 );

            VFS::CVfsFetchScheduler::SCounters later;
            scheduler->GetCounters( later );
            if ( later.accepted != atUnload.accepted )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: round " << round << ": " << ( later.accepted - atUnload.accepted ) << " job(s) were accepted after the unload returned" );
                ++lateAccepted;
            }
            if ( later.running != 0 || later.queued != 0 )
                ++lateAccepted;

            waiting1.Stop(); waiting2.Stop(); never1.Stop(); never2.Stop();
            if ( !waiting1.WaitDone( 60000 ) || !waiting2.WaitDone( 60000 ) || !never1.WaitDone( 60000 ) || !never2.WaitDone( 60000 ) )
                ++unjoined;
        }
        lateEvents += events.GetAfterMark();
        lateReads += shared.succeededAfterUnload.Load();
        wrongBytes += shared.wrongBytes.Load();
        exceptions += shared.exceptions.Load();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: unload round " << round << ": " << events.GetTotal() << " event(s), " << shared.readsAfterUnload.Load() << " read(s) after the unload" );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: unload rounds: " << submittedTotal << " submit(s) before the unloads" );
    ASSERT_TRUE( 0 == unjoined );
    ASSERT_TRUE( 0 == lateAccepted );       // no job accepted after the unload returned, and none left
    ASSERT_TRUE( 0 == lateEvents );         // no event of the archive after the unload returned
    ASSERT_TRUE( 0 == lateReads );          // an open file reads nothing once the archive is unloaded
    ASSERT_TRUE( 0 == wrongBytes );         // what was read is what the file holds
    ASSERT_TRUE( 0 == exceptions );
    ASSERT_TRUE( submittedTotal > 0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WRITES AGAINST READERS                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SWriteRound
{
    TGitArchive* archive;
    MT::CTAtomic< UInt32 > missing;             /**< a file that exists before and after every write was not there */
    MT::CTAtomic< UInt32 > wrongContent;        /**< content that no write gave */
    MT::CTAtomic< UInt32 > readOwnWriteFailed;  /**< the writer did not read back what it just wrote */
    MT::CTAtomic< UInt32 > writeFailures;
    MT::CTAtomic< UInt32 > lostAcknowledged;    /**< a file whose write was acknowledged is not in the view */
    MT::CTAtomic< UInt32 > refreshFailures;
    MT::CTAtomic< UInt32 > readsOfReplacedRevision;   /**< reads that failed because the file was rewritten after it was opened */
    MT::CTAtomic< UInt32 > exceptions;

    SWriteRound( void ) : archive( GUCEF_NULL ), missing( 0 ), wrongContent( 0 ), readOwnWriteFailed( 0 ), writeFailures( 0 ), lostAcknowledged( 0 ), refreshFailures( 0 ), readsOfReplacedRevision( 0 ), exceptions( 0 ) {}
};

/** Rewrites the stable files and adds new ones; reads back what it wrote, and checks that every file it added stays in the view */
class CStressWriter : public CLoopThread
{
    public:

    CStressWriter( SWriteRound& shared, UInt32 writes )
        : CLoopThread( 300000 ), m_shared( shared ), m_writes( writes ), m_added()
    {GUCEF_TRACE;
    }


    virtual ~CStressWriter() GUCEF_VIRTUAL_OVERRIDE { Halt(); }

    protected:

    virtual bool Round( UInt32 round ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( round >= m_writes )
            return false;
        TGitArchive& archive = *m_shared.archive;
        const UInt32 stable = round % CStressBareRepo::StableCount;
        const std::string path = CStressBareRepo::StablePath( stable );
        const std::string text = "stable " + CORE::ToString( stable ).STL_String() + " v" + CORE::ToString( round ).STL_String() + "\n";
        if ( !StoreText( archive, path, text ) )
        {
            m_shared.writeFailures.FetchAdd( 1 );
            return true;
        }
        std::string back;
        if ( !ReadText( archive, path, back ) || back != text )
            m_shared.readOwnWriteFailed.FetchAdd( 1 );

        const std::string added = "added/" + CORE::ToString( round ).STL_String() + ".txt";
        if ( StoreText( archive, added, "added " + CORE::ToString( round ).STL_String() + "\n", false ) )
            m_added.push_back( added );
        else
            m_shared.writeFailures.FetchAdd( 1 );
        for ( size_t i = 0; i < m_added.size(); ++i )
        {
            if ( !archive.FileExists( m_added[ i ].c_str() ) )
                m_shared.lostAcknowledged.FetchAdd( 1 );
        }
        return true;
    }

    virtual void OnException( void ) GUCEF_VIRTUAL_OVERRIDE { m_shared.exceptions.FetchAdd( 1 ); }

    private:

    SWriteRound& m_shared;
    UInt32 m_writes;
    std::vector< std::string > m_added;
};

/** Looks at the stable files over and over: they exist in every state of the archive, and their content is one that a write gave */
class CStressReader : public CLoopThread
{
    public:

    explicit CStressReader( SWriteRound& shared ) : CLoopThread( 300000 ), m_shared( shared ) {}


    virtual ~CStressReader() GUCEF_VIRTUAL_OVERRIDE { Halt(); }

    protected:

    virtual bool Round( UInt32 round ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TGitArchive& archive = *m_shared.archive;
        const UInt32 stable = round % CStressBareRepo::StableCount;
        const std::string path = CStressBareRepo::StablePath( stable );
        if ( !archive.FileExists( path.c_str() ) )
            m_shared.missing.FetchAdd( 1 );
        std::string text;
        if ( ReadText( archive, path, text ) )
        {
            const std::string prefix = "stable " + CORE::ToString( stable ).STL_String() + " ";
            if ( 0 != text.compare( 0, prefix.size(), prefix ) )
            {
                if ( m_shared.wrongContent.FetchAdd( 1 ) < 5 )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: \"" << path << "\" read as \"" << text << "\" (" << text.size() << " bytes)" );
            }
        }
        else
        {
            // opened at one revision, rewritten before its bytes were read: the read fails instead of giving bytes of another revision
            m_shared.readsOfReplacedRevision.FetchAdd( 1 );
        }
        if ( 0 == round % 4 )
        {
            const CORE::CString::StringSet listed = ListFiles( archive, "stable", false );
            for ( UInt32 i = 0; i < CStressBareRepo::StableCount; ++i )
            {
                if ( 0 == listed.count( ( CORE::ToString( i ) + ".txt" ) ) )
                    m_shared.missing.FetchAdd( 1 );
            }
        }
        return true;
    }

    virtual void OnException( void ) GUCEF_VIRTUAL_OVERRIDE { m_shared.exceptions.FetchAdd( 1 ); }

    private:

    SWriteRound& m_shared;
};

/** Refreshes the archive over and over while it is written */
class CStressRefresher : public CLoopThread
{
    public:

    explicit CStressRefresher( SWriteRound& shared ) : CLoopThread( 300000 ), m_shared( shared ) {}


    virtual ~CStressRefresher() GUCEF_VIRTUAL_OVERRIDE { Halt(); }

    protected:

    virtual bool Round( UInt32 round ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CString failure;
        if ( VFS::REFRESH_FAILED == m_shared.archive->RefreshWithResult( failure ) )
            m_shared.refreshFailures.FetchAdd( 1 );
        MT::ThreadDelay( 1 + round % 7 );
        return true;
    }

    virtual void OnException( void ) GUCEF_VIRTUAL_OVERRIDE { m_shared.exceptions.FetchAdd( 1 ); }

    private:

    SWriteRound& m_shared;
};

/*-------------------------------------------------------------------------*/

void
WritesAgainstReadersAndRefreshes( const std::string& backend, bool batched )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: writes against readers and refreshes, backend " << backend << ( batched ? ", batched commits" : ", a commit per write" ) );
    CStressBareRepo fixture( "vfsgit_stress_rw" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;

    TGitSettings settings = WriteSettings( backend, fixture.GetPath(), fixture.GetBranch() );
    if ( batched )
        settings.commitBatchWindowMs = 30;
    SWriteRound shared;
    TGitArchive archive;
    ASSERT_TRUE( archive.LoadArchive( settings, "git-stress-rw" ) );
    shared.archive = &archive;

    const UInt32 writes = 24;
    {
        CStressWriter writer( shared, writes );
        CStressReader reader1( shared ), reader2( shared ), reader3( shared );
        CStressRefresher refresher( shared );
        ASSERT_TRUE( reader1.Activate() && reader2.Activate() && reader3.Activate() && refresher.Activate() );
        ASSERT_TRUE( writer.Activate() );
        ASSERT_TRUE( writer.WaitDone( 280000 ) );
        reader1.Stop(); reader2.Stop(); reader3.Stop(); refresher.Stop();
        ASSERT_TRUE( reader1.WaitDone( 60000 ) && reader2.WaitDone( 60000 ) && reader3.WaitDone( 60000 ) && refresher.WaitDone( 60000 ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: " << reader1.GetRounds() + reader2.GetRounds() + reader3.GetRounds() << " read round(s), " << refresher.GetRounds() << " refresh(es), "
                  << shared.readsOfReplacedRevision.Load() << " read(s) of a file rewritten while it was open" );
    }
    ASSERT_TRUE( archive.CommitPending() );
    ASSERT_TRUE( 0 == shared.writeFailures.Load() );
    ASSERT_TRUE( 0 == shared.readOwnWriteFailed.Load() );
    ASSERT_TRUE( 0 == shared.missing.Load() );
    ASSERT_TRUE( 0 == shared.wrongContent.Load() );
    ASSERT_TRUE( 0 == shared.lostAcknowledged.Load() );
    ASSERT_TRUE( 0 == shared.refreshFailures.Load() );
    ASSERT_TRUE( 0 == shared.exceptions.Load() );

    // the branch holds the last write of every stable file and every added file
    for ( UInt32 i = 0; i < CStressBareRepo::StableCount; ++i )
    {
        const UInt32 last = writes - CStressBareRepo::StableCount + i;
        ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), CStressBareRepo::StablePath( i ) ) == "stable " + CORE::ToString( i ).STL_String() + " v" + CORE::ToString( last ).STL_String() + "\n" );
    }
    for ( UInt32 r = 0; r < writes; ++r )
        ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), "added/" + CORE::ToString( r ).STL_String() + ".txt" ) == "added " + CORE::ToString( r ).STL_String() + "\n" );
    ASSERT_TRUE( RunGit( fixture.GetPath(), MakeArgs( "fsck", "--no-dangling", "--strict" ) ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CREATE-ONLY WRITES TO ONE PATH                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SCreateRace
{
    TGitArchive* archive;
    MT::CTAtomic< bool > go;
    MT::CTAtomic< UInt32 > ready;
    std::string path;
    MT::CTAtomic< UInt32 > successes;
    MT::CTAtomic< UInt32 > winner;

    SCreateRace( void ) : archive( GUCEF_NULL ), go( false ), ready( 0 ), path(), successes( 0 ), winner( 0 ) {}
};

/** Stores its own text at the path without 'overwrite', at the same moment as the others */
class CCreateRacer : public MT::CActiveObject
{
    public:

    CCreateRacer( SCreateRace& race, UInt32 nr ) : MT::CActiveObject(), m_race( race ), m_nr( nr ), m_done( false ) {}
    virtual ~CCreateRacer() GUCEF_VIRTUAL_OVERRIDE { Deactivate( false, true ); }
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }
    bool IsDone( void ) const { return m_done.Load(); }

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        try
        {
            m_race.ready.FetchAdd( 1 );
            for ( UInt32 waited = 0; !m_race.go.Load() && waited < 60000; ++waited )
                MT::ThreadDelay( 1 );
            if ( StoreText( *m_race.archive, m_race.path, "racer " + CORE::ToString( m_nr ).STL_String() + "\n", false ) )
            {
                m_race.successes.FetchAdd( 1 );
                m_race.winner.Store( m_nr );
            }
        }
        catch ( ... )
        {
        }
        m_done.Store( true );
        return true;
    }

    private:

    SCreateRace& m_race;
    UInt32 m_nr;
    MT::CTAtomic< bool > m_done;
};

void
CreateOnlyWritesRace( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: create-only writes to one path, backend " << backend );
    CStressBareRepo fixture( "vfsgit_stress_create" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;

    // the window keeps the commit out of the race: what is raced is the check and the change of the view
    TGitSettings settings = WriteSettings( backend, fixture.GetPath(), fixture.GetBranch() );
    settings.commitBatchWindowMs = 200;
    TGitArchive archive;
    ASSERT_TRUE( archive.LoadArchive( settings, "git-stress-create" ) );

    const UInt32 paths = 16;
    const UInt32 racers = 4;
    UInt32 wrongCount = 0, wrongContent = 0, unfinished = 0;
    std::vector< UInt32 > winners;
    for ( UInt32 p = 0; p < paths; ++p )
    {
        SCreateRace race;
        race.archive = &archive;
        race.path = "race/" + CORE::ToString( p ).STL_String() + ".txt";
        {
            CCreateRacer r0( race, 0 ), r1( race, 1 ), r2( race, 2 ), r3( race, 3 );
            ASSERT_TRUE( r0.Activate() && r1.Activate() && r2.Activate() && r3.Activate() );
            for ( UInt32 waited = 0; race.ready.Load() < racers && waited < 60000; ++waited )
                MT::ThreadDelay( 1 );
            race.go.Store( true );
            for ( UInt32 waited = 0; !( r0.IsDone() && r1.IsDone() && r2.IsDone() && r3.IsDone() ) && waited < 12000; ++waited )
                MT::ThreadDelay( 10 );
            if ( !( r0.IsDone() && r1.IsDone() && r2.IsDone() && r3.IsDone() ) )
                ++unfinished;
        }
        if ( 1 != race.successes.Load() )
            ++wrongCount;
        std::string text;
        if ( !ReadText( archive, race.path, text ) || text != "racer " + CORE::ToString( race.winner.Load() ).STL_String() + "\n" )
            ++wrongContent;
        winners.push_back( race.winner.Load() );
    }
    ASSERT_TRUE( 0 == unfinished );
    ASSERT_TRUE( 0 == wrongCount );         // exactly one create of every path succeeds
    ASSERT_TRUE( 0 == wrongContent );       // and its content is the one that is there
    ASSERT_TRUE( archive.CommitPending() );
    for ( UInt32 p = 0; p < paths; ++p )
        ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), "race/" + CORE::ToString( p ).STL_String() + ".txt" ) == "racer " + CORE::ToString( winners[ p ] ).STL_String() + "\n" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UNLOAD WHILE WRITING AND COMMITTING                                //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SUnloadWrite
{
    TGitArchive* archive;
    MT::CMutex lock;
    std::vector< std::string > acknowledged;
    MT::CTAtomic< UInt32 > exceptions;

    SUnloadWrite( void ) : archive( GUCEF_NULL ), lock(), acknowledged(), exceptions( 0 ) {}
};

/** Stores new files until the archive refuses them; records which writes were acknowledged */
class CUnloadWriter : public CLoopThread
{
    public:

    CUnloadWriter( SUnloadWrite& shared, UInt32 nr ) : CLoopThread( 300000 ), m_shared( shared ), m_nr( nr ), m_refusals( 0 ) {}


    virtual ~CUnloadWriter() GUCEF_VIRTUAL_OVERRIDE { Halt(); }

    protected:

    virtual bool Round( UInt32 round ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const std::string path = "w" + CORE::ToString( m_nr ).STL_String() + "/" + CORE::ToString( round ).STL_String() + ".txt";
        if ( StoreText( *m_shared.archive, path, path + "\n" ) )
        {
            MT::CScopeMutex lock( m_shared.lock );
            m_shared.acknowledged.push_back( path );
        }
        else
        if ( ++m_refusals > 3 )
            return false;       // unloaded
        return true;
    }

    virtual void OnException( void ) GUCEF_VIRTUAL_OVERRIDE { m_shared.exceptions.FetchAdd( 1 ); }

    private:

    SUnloadWrite& m_shared;
    UInt32 m_nr;
    UInt32 m_refusals;
};

void
UnloadWhileWritingAndCommitting( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: unload while writing and committing, backend " << backend );
    UInt32 lost = 0, exceptions = 0, acknowledgedTotal = 0, unfinished = 0;
    for ( UInt32 round = 0; round < 4; ++round )
    {
        CStressBareRepo fixture( "vfsgit_stress_unloadw" );
        ASSERT_TRUE( fixture.IsOk() );
        if ( !fixture.IsOk() )
            return;

        // rounds alternate between commits of a batch window (the timer thread commits) and a commit per write (the writers commit)
        TGitSettings settings = WriteSettings( backend, fixture.GetPath(), fixture.GetBranch() );
        if ( 0 == round % 2 )
            settings.commitBatchWindowMs = 20;
        SUnloadWrite shared;
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-stress-unloadw" ) );
        shared.archive = &archive;
        {
            CUnloadWriter w0( shared, 0 ), w1( shared, 1 ), w2( shared, 2 );
            ASSERT_TRUE( w0.Activate() && w1.Activate() && w2.Activate() );
            MT::ThreadDelay( 150 + round * 90 );
            archive.UnloadArchive();
            if ( !w0.WaitDone( 120000 ) || !w1.WaitDone( 120000 ) || !w2.WaitDone( 120000 ) )
                ++unfinished;
        }
        exceptions += shared.exceptions.Load();
        acknowledgedTotal += (UInt32) shared.acknowledged.size();

        // every write that was acknowledged is on the branch: what was pending at the unload was committed then
        std::string listing;
        RunGit( fixture.GetPath(), MakeArgs( "ls-tree", "-r", "--name-only", fixture.GetBranch().c_str() ), &listing );
        for ( size_t i = 0; i < shared.acknowledged.size(); ++i )
        {
            if ( std::string::npos == listing.find( shared.acknowledged[ i ] + "\n" ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: the acknowledged write of \"" << shared.acknowledged[ i ] << "\" is not on the branch" );
                ++lost;
            }
        }
        ASSERT_TRUE( RunGit( fixture.GetPath(), MakeArgs( "fsck", "--no-dangling", "--strict" ) ) );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitStressTest: " << acknowledgedTotal << " acknowledged write(s) around the unloads" );
    ASSERT_TRUE( 0 == unfinished );
    ASSERT_TRUE( 0 == lost );
    ASSERT_TRUE( 0 == exceptions );
    ASSERT_TRUE( acknowledgedTotal > 0 );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE GROUP                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGitStressTests( void )
{GUCEF_TRACE;

    if ( !IsGitAvailable() )
        return;
    const std::vector< std::string > backends = Backends();

    GUCEF_TESTFW_TESTCASE( "Git stress: unload while threads read, keep files open and submit background fetches: no job or event after the unload, open files fail, nothing breaks" )
    try
    {
        CWatchdog watchdog( "unload while reading", 600000 );
        UnloadWhileReadingAndSubmitting();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git stress: writes, reads and refreshes at once: files that always exist never vanish, a write reads back, an acknowledged file stays in the view" )
    try
    {
        CWatchdog watchdog( "writes against readers", 1200000 );
        for ( size_t i = 0; i < backends.size(); ++i )
        {
            WritesAgainstReadersAndRefreshes( backends[ i ], false );
            WritesAgainstReadersAndRefreshes( backends[ i ], true );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git stress: writes without overwrite to one new path at the same moment: exactly one succeeds" )
    try
    {
        CWatchdog watchdog( "create-only race", 600000 );
        for ( size_t i = 0; i < backends.size(); ++i )
            CreateOnlyWritesRace( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git stress: unload while writers store and the batch timer commits: every acknowledged write is on the branch" )
    try
    {
        CWatchdog watchdog( "unload while writing", 900000 );
        for ( size_t i = 0; i < backends.size(); ++i )
            UnloadWhileWritingAndCommitting( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
