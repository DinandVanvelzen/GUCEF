/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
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

#ifndef GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H
#include "gucefCORE_CFileSystemDirectoryWatcher.h"
#define GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H
#endif /* GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDirectoryWatcherRescan.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    #include <sys/stat.h>
    #include <unistd.h>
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

namespace {

/*-------------------------------------------------------------------------*/

/** Keeps what the watcher told; the watcher is pulsed on the test thread, so no lock is needed */
class CWatchRecorder : public CORE::CObserver
{
    public:

    CORE::CString::StringVector rescans;
    CORE::CString::StringSet createdFiles;
    UInt32 events;

    CWatchRecorder( void ) : CORE::CObserver(), rescans(), createdFiles(), events( 0 ) {}

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CWatchRecorder";
        return classTypeName;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++events;
        if ( CORE::CDirectoryWatcherEvents::RescanNeededEvent == eventId )
        {
            ASSERT_TRUE( CORE::CDirectoryWatcherEvents::IsDirectoryWatcherEvent( eventId ) );
            CORE::CString path;
            if ( GUCEF_NULL != eventData )
                path = static_cast< CORE::CDirectoryWatcherEvents::TRescanNeededEventData* >( eventData )->GetData();
            rescans.push_back( path );
        }
        else
        if ( CORE::CDirectoryWatcherEvents::FileCreatedEvent == eventId && GUCEF_NULL != eventData )
        {
            createdFiles.insert( static_cast< CORE::CDirectoryWatcherEvents::TFileCreatedEventData* >( eventData )->GetData() );
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Pulses until the condition holds or the time is up */
template< typename TCondition >
bool
PulseUntil( CORE::PulseGeneratorPtr& pulseGenerator, TCondition condition, UInt32 timeoutInMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    for (;;)
    {
        pulseGenerator->ForceDirectPulse();
        if ( condition() )
            return true;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) >= timeoutInMs )
            return false;
        MT::PrecisionDelay( 5 );
    }
}

/*-------------------------------------------------------------------------*/

class CHasRescanOf
{
    public:
    const CWatchRecorder& recorder;
    CORE::CString path;
    CHasRescanOf( const CWatchRecorder& r, const CORE::CString& p ) : recorder( r ), path( p ) {}
    bool operator()( void ) const
    {
        for ( size_t i=0; i<recorder.rescans.size(); ++i )
            if ( recorder.rescans[ i ] == path )
                return true;
        return false;
    }
};

class CHasCreated
{
    public:
    const CWatchRecorder& recorder;
    CORE::CString name;
    CHasCreated( const CWatchRecorder& r, const CORE::CString& n ) : recorder( r ), name( n ) {}
    bool operator()( void ) const { return recorder.createdFiles.find( name ) != recorder.createdFiles.end(); }
};

/*-------------------------------------------------------------------------*/

CORE::CString
WithoutTrailingSeparator( const CORE::CString& path )
{
    CORE::CString result = path;
    while ( result.Length() > 1 && ( result[ result.Length()-1 ] == '/' || result[ result.Length()-1 ] == '\\' ) )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDirectoryWatcherRescanTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "DirectoryWatcherRescan" );

    const CORE::CString rootDir = WithoutTrailingSeparator( CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefCORE_TestApp_DirWatchRescan" ) ) );

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcher: a dir of the tree that cannot be watched is told as needing a rescan, the rest is watched" )
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_SKIP( "a watch per dir is placed on Linux only, elsewhere one watch covers the tree" );
    #else
    GUCEF_TESTFW_SKIP_IF( 0 == ::geteuid(), "root may watch a dir without permissions" );
    #endif
    try
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        CORE::DeleteDir( rootDir, true );
        const CORE::CString okDir = CORE::CombinePath( rootDir, "ok" );
        const CORE::CString lockedDir = CORE::CombinePath( rootDir, "locked" );
        ASSERT_TRUE( CORE::CreateDirs( okDir ) );
        ASSERT_TRUE( CORE::CreateDirs( lockedDir ) );
        ASSERT_TRUE( 0 == ::chmod( lockedDir.C_String(), 0 ) );

        CORE::PulseGeneratorPtr pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
        CWatchRecorder recorder;
        {
            CORE::CFileSystemDirectoryWatcher watcher( pulseGenerator );
            recorder.SubscribeTo( &watcher );

            CORE::CIDirectoryWatcher::CDirWatchOptions options( true );
            options.watchSubTree = true;
            ASSERT_TRUE( watcher.AddDirToWatch( rootDir, options, false ) );

            // told in a polling cycle, with the absolute path of the dir
            ASSERT_TRUE( PulseUntil( pulseGenerator, CHasRescanOf( recorder, lockedDir ), 10000 ) );
            ASSERT_TRUE( 1 == recorder.rescans.size() );

            // the dirs that could be watched are
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( okDir, "seen.txt" ), "x" ) );
            ASSERT_TRUE( PulseUntil( pulseGenerator, CHasCreated( recorder, "ok/seen.txt" ), 10000 ) );

            watcher.RemoveAllWatches();
            recorder.UnsubscribeAllFromObserver();
        }
        ::chmod( lockedDir.C_String(), S_IRWXU );
        CORE::DeleteDir( rootDir, true );
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcher: notifications lost by the operating system are told as needing a rescan of the watched dir" )
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_SKIP( "the overflow is made with the inotify queue limit of Linux" );
    #endif
    try
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        CORE::CString limitText;
        ASSERT_TRUE( CORE::LoadTextFileAsString( "/proc/sys/fs/inotify/max_queued_events", limitText ) );
        const UInt32 limit = CORE::StringToUInt32( limitText.Trim( true ).Trim( false ) );
        ASSERT_TRUE( limit > 0 );
        if ( limit <= 200000 )
        {
            CORE::DeleteDir( rootDir, true );
            ASSERT_TRUE( CORE::CreateDirs( rootDir ) );

            CORE::PulseGeneratorPtr pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
            CWatchRecorder recorder;
            {
                CORE::CFileSystemDirectoryWatcher watcher( pulseGenerator );
                recorder.SubscribeTo( &watcher );

                CORE::CIDirectoryWatcher::CDirWatchOptions options( true );
                options.watchSubTree = true;
                ASSERT_TRUE( watcher.AddDirToWatch( rootDir, options, false ) );

                // without pulses nothing is read from the queue: each file is at least a creation and a close after writing
                const UInt32 fileCount = limit / 2 + 100;
                for ( UInt32 i=0; i<fileCount; ++i )
                    CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "f" + CORE::ToString( i ) ), "" );

                ASSERT_TRUE( PulseUntil( pulseGenerator, CHasRescanOf( recorder, rootDir ), 60000 ) );

                // the watching goes on
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "after_overflow.txt" ), "x" ) );
                ASSERT_TRUE( PulseUntil( pulseGenerator, CHasCreated( recorder, "after_overflow.txt" ), 60000 ) );

                watcher.RemoveAllWatches();
                recorder.UnsubscribeAllFromObserver();
            }
            CORE::DeleteDir( rootDir, true );
        }
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
