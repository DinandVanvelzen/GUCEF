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

#ifndef GUCEF_CORE_CDIRECTORYWATCHERUTILS_H
#include "gucefCORE_CDirectoryWatcherUtils.h"
#define GUCEF_CORE_CDIRECTORYWATCHERUTILS_H
#endif /* GUCEF_CORE_CDIRECTORYWATCHERUTILS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDirectoryWatcherUtils.h"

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

typedef CORE::CDirectoryWatcherUtils TUtils;

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
Ignored( const char* a, const char* b = GUCEF_NULL )
{
    CORE::CString::StringSet ignored;
    ignored.insert( a );
    if ( GUCEF_NULL != b )
        ignored.insert( b );
    return ignored;
}

/*-------------------------------------------------------------------------*/

bool
HasChange( const TUtils::TChangeVector& changes, const TUtils::SChange& change )
{
    for ( size_t i=0; i<changes.size(); ++i )
        if ( changes[ i ] == change )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

size_t
IndexOf( const TUtils::TChangeVector& changes, const TUtils::SChange& change )
{
    for ( size_t i=0; i<changes.size(); ++i )
        if ( changes[ i ] == change )
            return i;
    return changes.size();
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDirectoryWatcherUtilsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "DirectoryWatcherUtils" );

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: relative paths are given with '/' and without empty or '.' elements" )
    try
    {
        ASSERT_TRUE( TUtils::NormalizeRelativePath( "a\\b\\c.txt" ) == "a/b/c.txt" );
        ASSERT_TRUE( TUtils::NormalizeRelativePath( "/a//b/./c/" ) == "a/b/c" );
        ASSERT_TRUE( TUtils::NormalizeRelativePath( ".\\a" ) == "a" );
        ASSERT_TRUE( TUtils::NormalizeRelativePath( "a/../b" ) == "a/../b" );
        ASSERT_TRUE( TUtils::NormalizeRelativePath( "" ).IsNULLOrEmpty() );
        ASSERT_TRUE( TUtils::NormalizeRelativePath( "/" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: a path is made relative to the watched dir, with either separator and case as asked" )
    try
    {
        CORE::CString rel;
        ASSERT_TRUE( TUtils::MakeRelativePath( "/data/watched", "/data/watched/sub/f.txt", true, rel ) );
        ASSERT_TRUE( rel == "sub/f.txt" );
        ASSERT_TRUE( TUtils::MakeRelativePath( "/data/watched/", "/data/watched", true, rel ) );
        ASSERT_TRUE( rel.IsNULLOrEmpty() );
        ASSERT_FALSE( TUtils::MakeRelativePath( "/data/watched", "/data/watchedother/f.txt", true, rel ) );
        ASSERT_FALSE( TUtils::MakeRelativePath( "/data/watched", "/data", true, rel ) );
        ASSERT_FALSE( TUtils::MakeRelativePath( "/data/watched", "data/watched/f.txt", true, rel ) );
        ASSERT_TRUE( TUtils::MakeRelativePath( "/", "/etc/hosts", true, rel ) );
        ASSERT_TRUE( rel == "etc/hosts" );

        ASSERT_TRUE( TUtils::MakeRelativePath( "C:\\Data\\Watched", "c:/data/watched/Sub\\F.txt", false, rel ) );
        ASSERT_TRUE( rel == "Sub/F.txt" );
        ASSERT_FALSE( TUtils::MakeRelativePath( "C:\\Data\\Watched", "c:/data/watched/Sub\\F.txt", true, rel ) );
        ASSERT_TRUE( TUtils::MakeRelativePath( "\\\\server\\share", "\\\\server\\share\\x", false, rel ) );
        ASSERT_TRUE( rel == "x" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: an ignored dir name matches at any depth, an ignored path only from the watched dir" )
    try
    {
        const CORE::CString::StringSet byName = Ignored( "build" );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byName, "build", true, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byName, "build", false, true ) );       // a file named so is not a dir
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byName, "build/x.o", false, true ) );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byName, "a/b/build/c/x.o", false, true ) );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byName, "a\\build\\x.o", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byName, "builder/x.o", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byName, "a/x.o", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byName, "Build/x.o", false, true ) );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byName, "Build/x.o", false, false ) );

        const CORE::CString::StringSet byPath = Ignored( "src/generated" );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byPath, "src/generated", true, true ) );
        ASSERT_TRUE( TUtils::IsInIgnoredDir( byPath, "src/generated/a/b.h", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byPath, "other/src/generated/b.h", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byPath, "src", true, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( byPath, "src/generatedx/b.h", false, true ) );

        ASSERT_FALSE( TUtils::IsInIgnoredDir( CORE::CString::StringSet(), "build/x.o", false, true ) );
        ASSERT_FALSE( TUtils::IsInIgnoredDir( Ignored( "" ), "build/x.o", false, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: a change gives the event its options ask for, a rescan always" )
    try
    {
        CORE::CIDirectoryWatcher::CDirWatchOptions options( false );
        options.watchForFileRenames = true;

        CORE::CEvent eventId;
        CORE::CICloneable* eventData = GUCEF_NULL;
        ASSERT_FALSE( TUtils::ChangeToEvent( options, TUtils::SChange( TUtils::CHANGE_FILE_CREATED, "a.txt" ), eventId, eventData ) );
        ASSERT_TRUE( GUCEF_NULL == eventData );
        ASSERT_FALSE( TUtils::ChangeToEvent( options, TUtils::SChange( TUtils::CHANGE_DIR_RENAMED, "d2", "d1" ), eventId, eventData ) );

        ASSERT_TRUE( TUtils::ChangeToEvent( options, TUtils::SChange( TUtils::CHANGE_FILE_RENAMED, "sub/b.txt", "sub/a.txt" ), eventId, eventData ) );
        ASSERT_TRUE( CORE::CDirectoryWatcherEvents::FileRenamedEvent == eventId );
        ASSERT_TRUE( GUCEF_NULL != eventData );
        if ( GUCEF_NULL != eventData )
        {
            CORE::CDirectoryWatcherEvents::TFileRenamedEventData* renamed = static_cast< CORE::CDirectoryWatcherEvents::TFileRenamedEventData* >( eventData );
            ASSERT_TRUE( renamed->GetData().oldFilename == "sub/a.txt" );
            ASSERT_TRUE( renamed->GetData().newFilename == "sub/b.txt" );
            GUCEF_DELETE eventData;
            eventData = GUCEF_NULL;
        }

        ASSERT_TRUE( TUtils::ChangeToEvent( options, TUtils::SChange( TUtils::CHANGE_RESCAN_NEEDED, "/data/watched" ), eventId, eventData ) );
        ASSERT_TRUE( CORE::CDirectoryWatcherEvents::RescanNeededEvent == eventId );
        if ( GUCEF_NULL != eventData )
        {
            ASSERT_TRUE( static_cast< CORE::CDirectoryWatcherEvents::TRescanNeededEventData* >( eventData )->GetData() == "/data/watched" );
            GUCEF_DELETE eventData;
            eventData = GUCEF_NULL;
        }

        options.watchForDirCreation = true;
        ASSERT_TRUE( TUtils::ChangeToEvent( options, TUtils::SChange( TUtils::CHANGE_DIR_CREATED, "d" ), eventId, eventData ) );
        ASSERT_TRUE( CORE::CDirectoryWatcherEvents::DirCreatedEvent == eventId );
        GUCEF_DELETE eventData;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: the difference of two snapshots is deletions deepest first, creations highest first, renames and modifications" )
    try
    {
        TUtils::TDirSnapshot before;
        before[ "keep.txt" ] = TUtils::SEntryState( false, 10, 1000 );
        before[ "grow.txt" ] = TUtils::SEntryState( false, 10, 1000 );
        before[ "touch.txt" ] = TUtils::SEntryState( false, 10, 1000 );
        before[ "old" ] = TUtils::SEntryState( true, 0, 1000 );
        before[ "old/inner.txt" ] = TUtils::SEntryState( false, 5, 1000 );
        before[ "moved_from.txt" ] = TUtils::SEntryState( false, 77, 4242 );
        before[ "type" ] = TUtils::SEntryState( false, 1, 1000 );
        before[ "dirtime" ] = TUtils::SEntryState( true, 0, 1000 );

        TUtils::TDirSnapshot after;
        after[ "keep.txt" ] = TUtils::SEntryState( false, 10, 1000 );
        after[ "grow.txt" ] = TUtils::SEntryState( false, 20, 1000 );
        after[ "touch.txt" ] = TUtils::SEntryState( false, 10, 2000 );
        after[ "new" ] = TUtils::SEntryState( true, 0, 3000 );
        after[ "new/inner.txt" ] = TUtils::SEntryState( false, 6, 3000 );
        after[ "moved_to.txt" ] = TUtils::SEntryState( false, 77, 4242 );
        after[ "type" ] = TUtils::SEntryState( true, 0, 3000 );
        after[ "dirtime" ] = TUtils::SEntryState( true, 0, 9999 );

        TUtils::TChangeVector changes;
        TUtils::DiffSnapshots( before, after, changes );

        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_DELETED, "old/inner.txt" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_DIR_DELETED, "old" ) ) );
        ASSERT_TRUE( IndexOf( changes, TUtils::SChange( TUtils::CHANGE_FILE_DELETED, "old/inner.txt" ) ) < IndexOf( changes, TUtils::SChange( TUtils::CHANGE_DIR_DELETED, "old" ) ) );

        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_DIR_CREATED, "new" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_CREATED, "new/inner.txt" ) ) );
        ASSERT_TRUE( IndexOf( changes, TUtils::SChange( TUtils::CHANGE_DIR_CREATED, "new" ) ) < IndexOf( changes, TUtils::SChange( TUtils::CHANGE_FILE_CREATED, "new/inner.txt" ) ) );

        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_RENAMED, "moved_to.txt", "moved_from.txt" ) ) );
        ASSERT_FALSE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_DELETED, "moved_from.txt" ) ) );
        ASSERT_FALSE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_CREATED, "moved_to.txt" ) ) );

        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_MODIFIED, "grow.txt" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_MODIFIED, "touch.txt" ) ) );

        // a file that became a dir is a deletion and a creation; a dir whose time changed is no change
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_DELETED, "type" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_DIR_CREATED, "type" ) ) );
        ASSERT_TRUE( changes.size() == 9 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: files that went and came with the same size and time are no rename when that is not unique" )
    try
    {
        TUtils::TDirSnapshot before;
        before[ "a1" ] = TUtils::SEntryState( false, 1, 500 );
        before[ "a2" ] = TUtils::SEntryState( false, 1, 500 );
        TUtils::TDirSnapshot after;
        after[ "b1" ] = TUtils::SEntryState( false, 1, 500 );
        after[ "b2" ] = TUtils::SEntryState( false, 1, 500 );

        TUtils::TChangeVector changes;
        TUtils::DiffSnapshots( before, after, changes );
        ASSERT_TRUE( changes.size() == 4 );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_DELETED, "a1" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_CREATED, "b2" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectoryWatcherUtils: a snapshot of a dir tree leaves out the ignored dirs, and only the top dir without the sub tree option" )
    try
    {
        const CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefCORE_TestApp_DirWatchUtils" ) );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( rootDir, "sub/deeper" ) ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( rootDir, "sub/build" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "top.txt" ), "top" ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "sub/deeper/d.txt" ), "deeper" ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "sub/build/x.o" ), "x" ) );

        CORE::CIDirectoryWatcher::CDirWatchOptions options;
        options.watchSubTree = true;
        options.ignoredDirs.insert( "build" );

        TUtils::TDirSnapshot snapshot;
        ASSERT_TRUE( TUtils::TakeSnapshot( rootDir, options, true, snapshot ) );
        ASSERT_TRUE( snapshot.size() == 4 );
        ASSERT_TRUE( snapshot.find( "top.txt" ) != snapshot.end() );
        ASSERT_TRUE( snapshot.find( "sub" ) != snapshot.end() && snapshot[ "sub" ].isDir );
        ASSERT_TRUE( snapshot.find( "sub/deeper" ) != snapshot.end() );
        ASSERT_TRUE( snapshot.find( "sub/deeper/d.txt" ) != snapshot.end() && 6 == snapshot[ "sub/deeper/d.txt" ].sizeInBytes );
        ASSERT_TRUE( snapshot.find( "sub/build" ) == snapshot.end() );

        // a change and a rename, seen from the next snapshot
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "top.txt" ), "top, longer now" ) );
        ASSERT_TRUE( CORE::MoveFile( CORE::CombinePath( rootDir, "sub/deeper/d.txt" ), CORE::CombinePath( rootDir, "sub/e.txt" ), false ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "sub/build/y.o" ), "y" ) );
        TUtils::TDirSnapshot next;
        ASSERT_TRUE( TUtils::TakeSnapshot( rootDir, options, true, next ) );
        TUtils::TChangeVector changes;
        TUtils::DiffSnapshots( snapshot, next, changes );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_MODIFIED, "top.txt" ) ) );
        ASSERT_TRUE( HasChange( changes, TUtils::SChange( TUtils::CHANGE_FILE_RENAMED, "sub/e.txt", "sub/deeper/d.txt" ) ) );
        ASSERT_TRUE( changes.size() == 2 );

        options.watchSubTree = false;
        ASSERT_TRUE( TUtils::TakeSnapshot( rootDir, options, true, snapshot ) );
        ASSERT_TRUE( snapshot.size() == 2 );       // top.txt and sub

        ASSERT_FALSE( TUtils::TakeSnapshot( CORE::CombinePath( rootDir, "does_not_exist" ), options, true, snapshot ) );

        CORE::DeleteDir( rootDir, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
