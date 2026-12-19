/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <sys/stat.h>
  #include <unistd.h>
  #include <string.h>
  #include <stdio.h>
#endif /* GUCEF_PLATFORM_MACOS ? */

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #include <sys/stat.h>
  #include <sys/syscall.h>
  #include <unistd.h>
  #include <dirent.h>
  #include <string.h>
  #include <stdio.h>
  #include <fcntl.h>
#endif

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#include "TestAllocationCounter.h"
#include "TestFileUtils.h"

using namespace GUCEF;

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/



/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
/** The number of file descriptors the process has open, counted without the iterator under test */
static UInt32
CountOpenFileDescriptors( void )
{
    UInt32 count = 0;
    DIR* fdDir = ::opendir( "/proc/self/fd" );
    if ( GUCEF_NULL == fdDir )
        return 0;
    while ( GUCEF_NULL != ::readdir( fdDir ) )
        ++count;
    ::closedir( fdDir );
    return count;
}
#endif

void
TestRelativePathFunction( void )
{
    try
    {
        // test that the $CURWORKDIR$ macro gets converted
        CORE::CString relPath = CORE::RelativePath( "$CURWORKDIR$/test.txt", true );
        ASSERT_TRUE( !relPath.IsNULLOrEmpty() );
        ASSERT_TRUE( !relPath.StartsWith( "$CURWORKDIR$" ) );
        ASSERT_TRUE( relPath.EndsWith( "test.txt" ) );
        CORE::CString::StringVector elements = relPath.ParseElements( GUCEF_DIRSEPCHAR );
        ASSERT_TRUE( elements.size() > 1 );

        // test that the $MODULEDIR$ macro gets converted
        relPath = CORE::RelativePath( "$MODULEDIR$/test.txt", true );
        ASSERT_TRUE( !relPath.IsNULLOrEmpty() );
        ASSERT_TRUE( !relPath.StartsWith( "$MODULEDIR$" ) );
        ASSERT_TRUE( relPath.EndsWith( "test.txt" ) );
        elements = relPath.ParseElements( GUCEF_DIRSEPCHAR );
        ASSERT_TRUE( elements.size() > 1 );

        // test that the function converts paths to use the O/S native dir separator
        relPath = CORE::RelativePath( "root/dir1/dir2/dir3/test.txt", true );
        ASSERT_TRUE( !relPath.IsNULLOrEmpty() );
        ASSERT_TRUE( relPath == CORE::CString( "root/dir1/dir2/dir3/test.txt" ).ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR ) );
        elements = relPath.ParseElements( GUCEF_DIRSEPCHAR );
        ASSERT_TRUE( elements.size() == 5 );

        // test that the function simplifies paths to reduce 'up dir' segments aka ../ if feasible
        relPath = CORE::RelativePath( "root/dir1/../dir3/../test.txt", true );
        ASSERT_TRUE( !relPath.IsNULLOrEmpty() );
        ASSERT_TRUE( relPath == CORE::CString( "root/test.txt" ).ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR ) );
        elements = relPath.ParseElements( GUCEF_DIRSEPCHAR );
        ASSERT_TRUE( elements.size() == 2 );

        // an absolute path stays absolute when its up dir segments are simplified
        relPath = CORE::RelativePath( "/root/dir1/../test.txt", true );
        ASSERT_TRUE( relPath == CORE::CString( "/root/test.txt" ).ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR ) );
        relPath = CORE::RelativePath( "$MODULEDIR$/../test.txt", true );
        ASSERT_TRUE( relPath.StartsWith( CORE::RelativePath( "$MODULEDIR$", true ).SubstrToIndex( 1, true ) ) );
    }
    catch (...)
    {
        ERRORHERE;
    }
}
/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) ) && !defined( __SANITIZE_ADDRESS__ ) && !defined( __SANITIZE_THREAD__ )

#define GUCEF_TEST_CAN_OBSERVE_FSYNC 1

/**
 *  What the calls of fsync() of this process are, as the durability tests look at them: this definition takes the
 *  place of the one of the C library for the libraries of the process too, and does the real call itself
 */
struct SFsyncObservation
{
    bool observing;
    const char* watchedPath;            /**< the path whose existence is recorded at every sync */
    UInt32 fileSyncs;
    UInt32 directorySyncs;
    bool watchedExistedAtFirstFileSync;
    bool watchedExistedAtLastDirectorySync;
    UInt32 syncsBeforeDirectorySync;    /**< file syncs that came before the last directory sync */

    SFsyncObservation( void ) : observing( false ), watchedPath( GUCEF_NULL ), fileSyncs( 0 ), directorySyncs( 0 ), watchedExistedAtFirstFileSync( false ),
                                watchedExistedAtLastDirectorySync( false ), syncsBeforeDirectorySync( 0 ) {}
};

static SFsyncObservation g_fsyncObservation;

extern "C" int
fsync( int fd )
{
    if ( g_fsyncObservation.observing )
    {
        struct stat info;
        if ( 0 == fstat( fd, &info ) )
        {
            const bool exists = GUCEF_NULL != g_fsyncObservation.watchedPath && 0 == access( g_fsyncObservation.watchedPath, F_OK );
            if ( S_ISDIR( info.st_mode ) )
            {
                ++g_fsyncObservation.directorySyncs;
                g_fsyncObservation.watchedExistedAtLastDirectorySync = exists;
                g_fsyncObservation.syncsBeforeDirectorySync = g_fsyncObservation.fileSyncs;
            }
            else
            {
                if ( 0 == g_fsyncObservation.fileSyncs )
                    g_fsyncObservation.watchedExistedAtFirstFileSync = exists;
                ++g_fsyncObservation.fileSyncs;
            }
        }
    }
    return (int) syscall( SYS_fsync, fd );
}

#endif

/*-------------------------------------------------------------------------*/

/** Whether this process may make a symbolic link here: Windows asks for a privilege or the developer mode for it */
static bool
CanMakeSymbolicLinks( void )
{
    TESTFW::CScopedTestDir probeDir( "gucefCORE_TestApp_SymbolicLinkProbe" );
    if ( !CORE::CreateDirs( probeDir.GetPath() ) )
        return false;
    const CORE::CString link = CORE::CombinePath( probeDir.GetPath(), "probelink" );
    const bool made = CORE::CreateSymbolicLink( link, "nowhere", false );
    if ( made )
        CORE::DeleteLink( link );
    return made;
}

/*-------------------------------------------------------------------------*/

void
PerformFileUtilsTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING File Utils TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "FileUtils" );

    GUCEF_TESTFW_TESTCASE( "Test: CStorageVolumeInfoOSData gives back the platform data it made" )
    if ( !CORETEST::IsLiveHeapMeasurementAvailable() )
        GUCEF_TESTFW_SKIP( "the live heap cannot be measured in this build" );
    try
    {
        // every object makes its platform data on the heap; 20000 objects that kept it would hold several hundred KiB
        const UInt32 objects = 20000;
        const UInt64 before = CORETEST::GetLiveHeapBytes();
        for ( UInt32 i=0; i<objects; ++i )
        {
            CORE::CStorageVolumeInfoOSData* info = GUCEF_NEW CORE::CStorageVolumeInfoOSData();
            ASSERT_TRUE( GUCEF_NULL != info->GetOsData() );
            GUCEF_DELETE info;
        }
        const UInt64 after = CORETEST::GetLiveHeapBytes();
        ASSERT_TRUE( after < before + 64 * 1024 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: RelativePath function" )
        TestRelativePathFunction();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CDynamicBuffer writes an empty buffer as an empty file and appends nothing without failing" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_WriteContent" );

            const CORE::CString emptyPath = CORE::CombinePath( scratch.GetPath(), "empty.bin" );
            CORE::CDynamicBuffer empty;
            ASSERT_TRUE( empty.WriteContentToFile( emptyPath, 0, true ) );
            ASSERT_TRUE( CORE::FileExists( emptyPath ) );
            ASSERT_TRUE( 0 == CORE::FileSize( emptyPath ) );

            // an empty buffer written over a file with content makes it an empty file
            const CORE::CString filledPath = CORE::CombinePath( scratch.GetPath(), "filled.bin" );
            CORE::CDynamicBuffer filled;
            filled.Append( "abcdef", 6 );
            ASSERT_TRUE( filled.WriteContentToFile( filledPath, 0, true ) );
            ASSERT_TRUE( 6 == CORE::FileSize( filledPath ) );
            ASSERT_TRUE( empty.WriteContentToFile( filledPath, 0, true ) );
            ASSERT_TRUE( CORE::FileExists( filledPath ) && 0 == CORE::FileSize( filledPath ) );

            // appending nothing keeps the file as it is, and appending content adds to it
            ASSERT_TRUE( filled.AppendContentToFile( filledPath ) );
            ASSERT_TRUE( 6 == CORE::FileSize( filledPath ) );
            ASSERT_TRUE( empty.AppendContentToFile( filledPath ) );
            ASSERT_TRUE( 6 == CORE::FileSize( filledPath ) );
            ASSERT_TRUE( filled.AppendContentToFile( filledPath ) );
            ASSERT_TRUE( 12 == CORE::FileSize( filledPath ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Resource meta data says whether a resource is executable, and clears and copies that flag" )
        try
        {
            CORE::CResourceMetaData metaData;
            ASSERT_FALSE( metaData.hasIsExecutable );
            ASSERT_FALSE( metaData.isExecutable );
            metaData.hasIsExecutable = true;
            metaData.isExecutable = true;
            CORE::CResourceMetaData copy( metaData );
            ASSERT_TRUE( copy.hasIsExecutable && copy.isExecutable );
            metaData.Clear();
            ASSERT_FALSE( metaData.hasIsExecutable );
            ASSERT_FALSE( metaData.isExecutable );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    GUCEF_TESTFW_TESTCASE( "Test: Resource meta data says whether a resource is a symbolic link, and clears and copies that flag" )
        try
        {
            CORE::CResourceMetaData metaData;
            ASSERT_FALSE( metaData.hasIsSymlink );
            ASSERT_FALSE( metaData.isSymlink );
            metaData.hasIsSymlink = true;
            metaData.isSymlink = true;
            CORE::CResourceMetaData copy( metaData );
            ASSERT_TRUE( copy.hasIsSymlink && copy.isSymlink );
            metaData.Clear();
            ASSERT_FALSE( metaData.hasIsSymlink );
            ASSERT_FALSE( metaData.isSymlink );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    GUCEF_TESTFW_TESTCASE( "Test: GetFileMetaData tells a symbolic link from the file or directory it points to" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_Symlink" );
            const CORE::CString realFile = CORE::CombinePath( scratch.GetPath(), "real.txt" );
            const CORE::CString realDir = CORE::CombinePath( scratch.GetPath(), "dir" );
            FILE* file = ::fopen( realFile.C_String(), "wb" );
            ASSERT_TRUE( GUCEF_NULL != file );
            ::fputs( "content", file );
            ::fclose( file );
            ASSERT_TRUE( CORE::CreateDirs( realDir ) );

            const CORE::CString fileLink = CORE::CombinePath( scratch.GetPath(), "file.link" );
            const CORE::CString dirLink = CORE::CombinePath( scratch.GetPath(), "dir.link" );
            const CORE::CString loopLink = CORE::CombinePath( realDir, "up.link" );
            const CORE::CString dangling = CORE::CombinePath( scratch.GetPath(), "dangling.link" );
            ASSERT_TRUE( 0 == ::symlink( "real.txt", fileLink.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( "dir", dirLink.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( "..", loopLink.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( "nowhere", dangling.C_String() ) );

            CORE::CResourceMetaData info;

            // what is not a link says so, and has a flag
            ASSERT_TRUE( CORE::GetFileMetaData( realFile, info ) );
            ASSERT_TRUE( info.hasIsSymlink && !info.isSymlink );
            ASSERT_TRUE( CORE::GetFileMetaData( realDir, info ) );
            ASSERT_TRUE( info.hasIsSymlink && !info.isSymlink );

            // a link says so, and the rest is that of what it points to
            ASSERT_TRUE( CORE::GetFileMetaData( fileLink, info ) );
            ASSERT_TRUE( info.hasIsSymlink && info.isSymlink );
            ASSERT_TRUE( info.hasResourceSizeInBytes && 7 == info.resourceSizeInBytes );
            ASSERT_TRUE( CORE::GetFileMetaData( dirLink, info ) );
            ASSERT_TRUE( info.hasIsSymlink && info.isSymlink );
            ASSERT_TRUE( CORE::GetFileMetaData( loopLink, info ) );
            ASSERT_TRUE( info.hasIsSymlink && info.isSymlink );

            // a link to nothing is not a resource: no flag
            ASSERT_FALSE( CORE::GetFileMetaData( dangling, info ) );
            ASSERT_FALSE( info.resourceExists );
            ASSERT_FALSE( info.hasIsSymlink );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: SetFileMetaData sets the execute permission and the times of a file on POSIX systems, and GetFileMetaData reads them" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_FileMetaData" );
            const CORE::CString path = CORE::CombinePath( scratch.GetPath(), "tool.sh" );
            FILE* file = ::fopen( path.C_String(), "wb" );
            ASSERT_TRUE( GUCEF_NULL != file );
            ::fputs( "#!/bin/sh\n", file );
            ::fclose( file );
            ASSERT_TRUE( 0 == ::chmod( path.C_String(), 0644 ) );

            CORE::CResourceMetaData info;
            ASSERT_TRUE( CORE::GetFileMetaData( path, info ) );
            ASSERT_TRUE( info.hasIsExecutable );
            ASSERT_FALSE( info.isExecutable );

            // on: the execute permission goes where the read permission is
            CORE::CResourceMetaData change;
            change.hasIsExecutable = true;
            change.isExecutable = true;
            ASSERT_TRUE( CORE::SetFileMetaData( path, change ) );
            struct stat st;
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &st ) );
            ASSERT_TRUE( 0755 == ( st.st_mode & 07777 ) );
            ASSERT_TRUE( CORE::GetFileMetaData( path, info ) );
            ASSERT_TRUE( info.hasIsExecutable && info.isExecutable );

            // off again
            change.isExecutable = false;
            ASSERT_TRUE( CORE::SetFileMetaData( path, change ) );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &st ) );
            ASSERT_TRUE( 0644 == ( st.st_mode & 07777 ) );

            // a file that others cannot read does not become executable for them
            ASSERT_TRUE( 0 == ::chmod( path.C_String(), 0600 ) );
            change.isExecutable = true;
            ASSERT_TRUE( CORE::SetFileMetaData( path, change ) );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &st ) );
            ASSERT_TRUE( 0700 == ( st.st_mode & 07777 ) );

            // the times, to the millisecond that the system keeps; the execute permission was left as it was
            CORE::CResourceMetaData times;
            times.hasModifiedDateTime = true;
            times.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( 1700000000123ULL );
            times.hasLastAccessedDateTime = true;
            times.lastAccessedDateTime.FromUnixEpochBasedTicksInMillisecs( 1700000100456ULL );
            ASSERT_TRUE( CORE::SetFileMetaData( path, times ) );
            ASSERT_TRUE( CORE::GetFileMetaData( path, info ) );
            ASSERT_TRUE( info.hasModifiedDateTime );
            ASSERT_TRUE( 1700000000 == (UInt64) ( info.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() / 1000 ) );
            ASSERT_TRUE( info.hasLastAccessedDateTime );
            ASSERT_TRUE( 1700000100 == (UInt64) ( info.lastAccessedDateTime.ToUnixEpochBasedTicksInMillisecs() / 1000 ) );
            ASSERT_TRUE( info.hasIsExecutable && info.isExecutable );

            // only the modified time: the access time stays
            CORE::CResourceMetaData onlyModified;
            onlyModified.hasModifiedDateTime = true;
            onlyModified.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( 1600000000000ULL );
            ASSERT_TRUE( CORE::SetFileMetaData( path, onlyModified ) );
            ASSERT_TRUE( CORE::GetFileMetaData( path, info ) );
            ASSERT_TRUE( 1600000000 == (UInt64) ( info.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() / 1000 ) );
            ASSERT_TRUE( 1700000100 == (UInt64) ( info.lastAccessedDateTime.ToUnixEpochBasedTicksInMillisecs() / 1000 ) );

            // attributes that have no place in a POSIX file system are no failure
            CORE::CResourceMetaData hidden;
            hidden.hasIsHidden = true;
            hidden.isHidden = true;
            ASSERT_TRUE( CORE::SetFileMetaData( path, hidden ) );

            // a directory has no execute flag in the meta data, and a file that is not there cannot be changed
            ASSERT_TRUE( CORE::GetFileMetaData( scratch.GetPath(), info ) );
            ASSERT_FALSE( info.hasIsExecutable );
            ASSERT_FALSE( CORE::SetFileMetaData( CORE::CombinePath( scratch.GetPath(), "missing.sh" ), change ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif


    // the per user directories for data and caches follow the XDG base directories on Linux
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "Test: The cache and app data dirs follow XDG with its defaults" )
        try
        {
            const char* savedCache = getenv( "XDG_CACHE_HOME" );
            const char* savedData = getenv( "XDG_DATA_HOME" );
            const CORE::CString cacheBackup = GUCEF_NULL != savedCache ? CORE::CString( savedCache ) : CORE::CString();
            const CORE::CString dataBackup = GUCEF_NULL != savedData ? CORE::CString( savedData ) : CORE::CString();
            const CORE::CString home = getenv( "HOME" );

            unsetenv( "XDG_CACHE_HOME" );
            unsetenv( "XDG_DATA_HOME" );
            CORE::CString dir;
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_CACHE_DIR, dir ) && CORE::CombinePath( home, ".cache" ) == dir );
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_INTERNET_CACHE_DIR, dir ) && CORE::CombinePath( home, ".cache" ) == dir );
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_APPDATA_DIR, dir ) && CORE::CombinePath( home, ".local/share" ) == dir );
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_LOCAL_APPDATA_DIR, dir ) && CORE::CombinePath( home, ".local/share" ) == dir );
            ASSERT_TRUE( CORE::ResolveVars( "$CACHEDIR$/game" ) == CORE::CombinePath( home, ".cache" ) + "/game" );
            ASSERT_TRUE( CORE::ResolveVars( "$APPDATADIR$/game" ) == CORE::CombinePath( home, ".local/share" ) + "/game" );

            setenv( "XDG_CACHE_HOME", "/tmp/xdgcache", 1 );
            setenv( "XDG_DATA_HOME", "/tmp/xdgdata", 1 );
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_CACHE_DIR, dir ) && "/tmp/xdgcache" == dir );
            ASSERT_TRUE( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_APPDATA_DIR, dir ) && "/tmp/xdgdata" == dir );
            ASSERT_TRUE( CORE::ResolveVars( "$CACHEDIR$" ) == "/tmp/xdgcache" );
            ASSERT_TRUE( CORE::ResolveVars( "$APPDATADIR$" ) == "/tmp/xdgdata" );

            if ( GUCEF_NULL != savedCache ) setenv( "XDG_CACHE_HOME", cacheBackup.C_String(), 1 ); else unsetenv( "XDG_CACHE_HOME" );
            if ( GUCEF_NULL != savedData ) setenv( "XDG_DATA_HOME", dataBackup.C_String(), 1 ); else unsetenv( "XDG_DATA_HOME" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: StripFilename edge cases" )
        try
        {
            ASSERT_TRUE( CORE::StripFilename( "file.txt" ).IsNULLOrEmpty() );
            CORE::CString dirSep( GUCEF_DIRSEPCHAR );
            ASSERT_TRUE( CORE::StripFilename( dirSep + "file.txt" ) == dirSep );
            ASSERT_TRUE( CORE::StripFilename( "dir" + dirSep + "file.txt" ) == "dir" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // CreateDirs() handles absolute paths and relative paths with multiple segments
    GUCEF_TESTFW_TESTCASE( "Test: CreateDirs with absolute and multi segment paths" )
        try
        {
            TESTFW::CScopedTestDir scoped_CreateDirs( "gucefCORE_TestApp_CreateDirs" );
            CORE::CString nestedDir = CORE::CombinePath( scoped_CreateDirs.GetPath(), "a/b/c" );
            ASSERT_TRUE( CORE::CreateDirs( nestedDir ) );
            ASSERT_TRUE( CORE::DirExists( nestedDir ) );
            // creating it again must also succeed
            ASSERT_TRUE( CORE::CreateDirs( nestedDir ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // TempDir() gives an existing directory on every platform
    GUCEF_TESTFW_TESTCASE( "Test: TempDir returns an existing directory" )
        try
        {
            CORE::CString tempDir = CORE::TempDir();
            ASSERT_TRUE( !tempDir.IsNULLOrEmpty() );
            ASSERT_TRUE( CORE::DirExists( tempDir ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // CFileSystemIterator does not depend on the process wide working dir, so concurrent iterators (other threads
    // or interleaved use) classify entries correctly
    GUCEF_TESTFW_TESTCASE( "Test: CFileSystemIterator does not depend on the working dir" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_FsIterator( "gucefCORE_TestApp_FsIterator" );
            CORE::CString rootDir = scoped_gucefCORE_TestApp_FsIterator.GetPath();
            CORE::CString dirA = CORE::CombinePath( rootDir, "A" );
            CORE::CString dirB = CORE::CombinePath( rootDir, "B" );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dirA, "subDirA" ) ) );
            ASSERT_TRUE( CORE::CreateDirs( dirB ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dirA, "fileA1.txt" ), "A1" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dirA, "fileA2.txt" ), "A2" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dirB, "fileB1.txt" ), "B1" ) );

            CORE::CString cwdBefore = CORE::CurrentWorkingDir();

            // Interleave two iterators on different dirs, entries of A must still be classified correctly
            CORE::CFileSystemIterator itA;
            CORE::CFileSystemIterator itB;
            ASSERT_TRUE( itA.FindFirst( dirA ) );
            ASSERT_TRUE( itB.FindFirst( dirB ) );

            UInt32 filesInA = 0;
            UInt32 dirsInA = 0;
            do
            {
                CORE::CString name = itA.GetResourceName();
                ASSERT_TRUE( itA.GetResourcePath() == CORE::CombinePath( dirA, name ) );
                if ( itA.IsAFile() )
                {
                    ASSERT_TRUE( name.StartsWith( "fileA" ) );
                    ++filesInA;
                }
                else
                if ( itA.IsADirectory() )
                {
                    ASSERT_TRUE( name == "subDirA" );
                    ++dirsInA;
                }
                itB.FindNext();
            }
            while ( itA.FindNext() );
            itA.FindClose();
            itB.FindClose();

            ASSERT_TRUE( 2 == filesInA );
            ASSERT_TRUE( 1 == dirsInA );
            ASSERT_TRUE( cwdBefore == CORE::CurrentWorkingDir() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CFileAccess::Sync flushes to storage" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_Durable( "gucefCORE_TestApp_Durable" );
            CORE::CString dir = scoped_gucefCORE_TestApp_Durable.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "synced.txt" );

            CORE::CFileAccess unopened;
            ASSERT_FALSE( unopened.Sync() );

            {
                CORE::CFileAccess file( path, "wb" );
                ASSERT_TRUE( file.IsValid() );
                ASSERT_TRUE( 5 == file.Write( "hello", 1, 5 ) );
                ASSERT_TRUE( file.Sync() );

                // the data must be readable by others while the file is still open
                CORE::CString content;
                ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) );
                ASSERT_TRUE( content == "hello" );
            }
            CORE::DeleteFile( path );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: WriteFileAtomically creates and replaces files without leftovers" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_Atomic( "gucefCORE_TestApp_Atomic" );
            CORE::CString dir = scoped_gucefCORE_TestApp_Atomic.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "target.txt" );
            if ( CORE::FileExists( path ) )
                CORE::DeleteFile( path );

            // new file
            ASSERT_TRUE( CORE::WriteFileAtomically( path, "first version", 13 ) );
            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) );
            ASSERT_TRUE( content == "first version" );

            // replace with a different size
            CORE::CDynamicBuffer buffer;
            buffer.CopyFrom( 6, "second" );
            ASSERT_TRUE( CORE::WriteFileAtomically( path, buffer ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) );
            ASSERT_TRUE( content == "second" );

            // empty content
            ASSERT_TRUE( CORE::WriteFileAtomically( path, GUCEF_NULL, 0 ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) );
            ASSERT_TRUE( content.IsNULLOrEmpty() );

            // only the target may remain in the directory
            UInt32 fileCount = 0;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( dir ) )
            {
                do
                {
                    ++fileCount;
                    ASSERT_TRUE( it.GetResourceName() == "target.txt" );
                }
                while ( it.FindNext() );
                it.FindClose();
            }
            ASSERT_TRUE( 1 == fileCount );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: WriteFileAtomically leaves the original intact when the replace fails" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_AtomicFail( "gucefCORE_TestApp_AtomicFail" );
            CORE::CString dir = scoped_gucefCORE_TestApp_AtomicFail.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );

            // Case 1: the target is a directory so moving the temp file over it fails after the temp file was written
            CORE::CString dirTarget = CORE::CombinePath( dir, "isadir" );
            ASSERT_TRUE( CORE::CreateDirs( dirTarget ) );
            ASSERT_FALSE( CORE::WriteFileAtomically( dirTarget, "data", 4 ) );
            ASSERT_TRUE( CORE::DirExists( dirTarget ) );

            #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

            // Case 2: the temp file cannot be written at all. Not applicable when running as root
            if ( 0 != geteuid() )
            {
                CORE::CString lockedDir = CORE::CombinePath( dir, "locked" );
                ASSERT_TRUE( CORE::CreateDirs( lockedDir ) );
                CORE::CString lockedFile = CORE::CombinePath( lockedDir, "original.txt" );
                ASSERT_TRUE( CORE::WriteStringAsTextFile( lockedFile, "original" ) );
                ::chmod( lockedDir.C_String(), 0555 );

                bool replaced = CORE::WriteFileAtomically( lockedFile, "replacement", 11 );
                ::chmod( lockedDir.C_String(), 0755 );

                ASSERT_FALSE( replaced );
                CORE::CString content;
                ASSERT_TRUE( CORE::LoadTextFileAsString( lockedFile, content, false ) );
                ASSERT_TRUE( content == "original" );
            }

            #endif

            // no temp files may be left behind in the dir
            UInt32 entryCount = 0;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( dir ) )
            {
                do
                {
                    ++entryCount;
                    ASSERT_FALSE( it.GetResourceName().HasSubstr( ".tmp" ) >= 0 );
                }
                while ( it.FindNext() );
                it.FindClose();
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: SetOwnerOnlyAccess restricts a file and a directory to the user" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_OwnerOnly( "gucefCORE_TestApp_OwnerOnly" );
            CORE::CString dir = scoped_gucefCORE_TestApp_OwnerOnly.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "secret.bin" );
            ASSERT_TRUE( CORE::WriteFileAtomically( path, "key material", 12 ) );

            ASSERT_TRUE( CORE::SetOwnerOnlyAccess( path ) );
            ASSERT_TRUE( CORE::SetOwnerOnlyAccess( dir ) );
            // nothing changes about being able to use them
            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) && content == "key material" );

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            struct stat info;
            ASSERT_TRUE( 0 == ::stat( dir.C_String(), &info ) && 0700 == ( info.st_mode & 0777 ) );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
            // a file made by replacing it is a new file: it is restricted again
            ASSERT_TRUE( CORE::WriteFileAtomically( path, "replaced", 8 ) );
            ASSERT_TRUE( CORE::SetOwnerOnlyAccess( path ) );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
            // a file that is open to others is closed to them
            ::chmod( path.C_String(), 0666 );
            ASSERT_TRUE( CORE::SetOwnerOnlyAccess( path ) );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
            #endif

            // what is not there and what is not a path
            ASSERT_FALSE( CORE::SetOwnerOnlyAccess( CORE::CombinePath( dir, "missing.bin" ) ) );
            ASSERT_FALSE( CORE::SetOwnerOnlyAccess( CORE::CString::Empty ) );
            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // MoveFile replaces an existing target only with the overwrite flag
    GUCEF_TESTFW_TESTCASE( "Test: MoveFile honors the overwrite flag" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_MoveFile( "gucefCORE_TestApp_MoveFile" );
            CORE::CString dir = scoped_gucefCORE_TestApp_MoveFile.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString source = CORE::CombinePath( dir, "source.txt" );
            CORE::CString target = CORE::CombinePath( dir, "target.txt" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "source" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( target, "target" ) );

            ASSERT_FALSE( CORE::MoveFile( source, target, false ) );
            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) );
            ASSERT_TRUE( content == "target" );
            ASSERT_TRUE( CORE::FileExists( source ) );

            ASSERT_TRUE( CORE::MoveFile( source, target, true ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) );
            ASSERT_TRUE( content == "source" );
            ASSERT_FALSE( CORE::FileExists( source ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Copy-on-write table partitions rely on this: a file is replaced as a whole, never seen half written
    GUCEF_TESTFW_TESTCASE( "Test: MoveFile replaces a file atomically: a reader of the old file keeps it, the path gives the new one" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_MoveFileAtomic( "gucefCORE_TestApp_MoveFileAtomic" );
            CORE::CString dir = scoped_gucefCORE_TestApp_MoveFileAtomic.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString target = CORE::CombinePath( dir, "partition.bin" );
            CORE::CString replacement = CORE::CombinePath( dir, "partition.bin.tmp-1-1" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( target, "old contents of the partition" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( replacement, "new contents" ) );

            CORE::CFileAccess reader( target, "rb" );
            ASSERT_TRUE( reader.IsValid() );
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
            // Windows refuses to replace a file that is open (sharing violation), so the reader cannot stay open over the move
            reader.Close();
            #endif
            ASSERT_TRUE( CORE::MoveFile( replacement, target, true ) );
            ASSERT_FALSE( CORE::FileExists( replacement ) );

            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) );
            ASSERT_TRUE( content == "new contents" );

            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            // POSIX: the open file is the old one, whole; Windows refuses to replace a file that is open (sharing violation)
            char oldBytes[ 64 ];
            ASSERT_TRUE( 0 == reader.Setpos( 0 ) );
            UInt32 read = reader.Read( oldBytes, 1, sizeof( oldBytes ) );
            ASSERT_TRUE( 29 == read && 0 == memcmp( oldBytes, "old contents of the partition", 29 ) );
            #endif
            reader.Close();

            // the directories of a target are made, a missing source fails without touching the target
            CORE::CString nested = CORE::CombinePath( dir, "a/b/partition.bin" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( replacement, "nested" ) );
            ASSERT_TRUE( CORE::MoveFile( replacement, nested, true ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( nested, content, false ) && content == "nested" );
            ASSERT_FALSE( CORE::MoveFile( replacement, target, true ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) && content == "new contents" );

            CORE::DeleteFile( nested );
            CORE::DeleteFile( target );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    GUCEF_TESTFW_TESTCASE( "Test: MoveFile never widens permissions: the moved file keeps its mode, a refused move leaves the source as it was" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_MoveFileMode( "gucefCORE_TestApp_MoveFileMode" );
            CORE::CString dir = scoped_gucefCORE_TestApp_MoveFileMode.GetPath();
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString source = CORE::CombinePath( dir, "secret.bin" );
            CORE::CString target = CORE::CombinePath( dir, "moved.bin" );
            struct stat info;

            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "secret" ) && 0 == ::chmod( source.C_String(), 0600 ) );
            ASSERT_TRUE( CORE::MoveFile( source, target, true ) );
            ASSERT_TRUE( 0 == ::stat( target.C_String(), &info ) && 0600 == ( info.st_mode & 07777 ) );

            // the rename is refused: a directory with a file in it is where the file would go
            CORE::CString blocker = CORE::CombinePath( dir, "blocker" );
            ASSERT_TRUE( CORE::CreateDirs( blocker ) && CORE::WriteStringAsTextFile( CORE::CombinePath( blocker, "inside.txt" ), "x" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "secret" ) && 0 == ::chmod( source.C_String(), 0600 ) );
            ASSERT_FALSE( CORE::MoveFile( source, blocker, true ) );
            ASSERT_TRUE( 0 == ::stat( source.C_String(), &info ) && 0600 == ( info.st_mode & 07777 ) );

            CORE::DeleteDir( dir, true );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: MoveFileAtomically renames or refuses: files only, the overwrite flag, the mode both files have in common" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_MoveFileAtomically( "gucefCORE_TestApp_MoveFileAtomically" );
            CORE::CString dir = scoped_gucefCORE_TestApp_MoveFileAtomically.GetPath();
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString source = CORE::CombinePath( dir, "new.bin" );
            CORE::CString target = CORE::CombinePath( dir, "part.bin" );
            CORE::CString content;
            struct stat info;

            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "new" ) && CORE::WriteStringAsTextFile( target, "old" ) );
            ASSERT_TRUE( 0 == ::chmod( source.C_String(), 0664 ) && 0 == ::chmod( target.C_String(), 0640 ) );
            ASSERT_FALSE( CORE::MoveFileAtomically( source, target, false ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) && content == "old" );
            ASSERT_TRUE( CORE::MoveFileAtomically( source, target, true ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, content, false ) && content == "new" && !CORE::FileExists( source ) );
            ASSERT_TRUE( 0 == ::stat( target.C_String(), &info ) && 0640 == ( info.st_mode & 07777 ) );

            // a new target keeps the mode of the file moved; a missing source, a directory as source or target are refused
            ASSERT_TRUE( CORE::MoveFileAtomically( target, CORE::CombinePath( dir, "a/b/moved.bin" ), false ) );
            ASSERT_TRUE( 0 == ::stat( CORE::CombinePath( dir, "a/b/moved.bin" ).C_String(), &info ) && 0640 == ( info.st_mode & 07777 ) );
            ASSERT_FALSE( CORE::MoveFileAtomically( target, CORE::CombinePath( dir, "other.bin" ), true ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "x" ) );
            ASSERT_FALSE( CORE::MoveFileAtomically( source, CORE::CombinePath( dir, "a" ), true ) );
            ASSERT_FALSE( CORE::MoveFileAtomically( CORE::CombinePath( dir, "a" ), CORE::CombinePath( dir, "c" ), true ) );
            ASSERT_TRUE( CORE::FileExists( source ) && CORE::DirExists( CORE::CombinePath( dir, "a" ) ) );

            CORE::DeleteDir( dir, true );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: WriteFileAtomically keeps the permissions of the file it replaces, also with umask 0, and a new file follows the umask" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_WriteAtomicallyMode( "gucefCORE_TestApp_WriteAtomicallyMode" );
            CORE::CString dir = scoped_gucefCORE_TestApp_WriteAtomicallyMode.GetPath();
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "owner.bin" );
            struct stat info;

            ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "first" ) && 0 == ::chmod( path.C_String(), 0600 ) );
            mode_t previousMask = ::umask( 0 );
            const bool replaced = CORE::WriteFileAtomically( path, "second", 6 );
            ::umask( previousMask );
            ASSERT_TRUE( replaced );
            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( path, content, false ) && content == "second" );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &info ) && 0600 == ( info.st_mode & 07777 ) );

            ASSERT_TRUE( CORE::DeleteFile( path ) );
            previousMask = ::umask( 022 );
            const bool created = CORE::WriteFileAtomically( path, "third", 5 );
            ::umask( previousMask );
            ASSERT_TRUE( created );
            ASSERT_TRUE( 0 == ::stat( path.C_String(), &info ) && 0644 == ( info.st_mode & 07777 ) );

            CORE::DeleteDir( dir, true );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    // the C style Move_File( dst, src ) moves src to dst
    GUCEF_TESTFW_TESTCASE( "Test: Move_File moves the source to the destination" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_Move_File( "gucefCORE_TestApp_Move_File" );
            CORE::CString dir = scoped_gucefCORE_TestApp_Move_File.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString source = CORE::CombinePath( dir, "source.txt" );
            CORE::CString destination = CORE::CombinePath( dir, "destination.txt" );
            CORE::DeleteFile( destination );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( source, "moved content" ) );

            ASSERT_TRUE( 0 != CORE::Move_File( destination.C_String(), source.C_String(), 1 ) );
            ASSERT_FALSE( CORE::FileExists( source ) );
            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( destination, content, false ) );
            ASSERT_TRUE( content == "moved content" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // FileExists is false for directories on every platform
    GUCEF_TESTFW_TESTCASE( "Test: FileExists is only true for files and DirExists only for directories" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_FileExists( "gucefCORE_TestApp_FileExists" );
            CORE::CString dir = scoped_gucefCORE_TestApp_FileExists.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString file = CORE::CombinePath( dir, "file.txt" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( file, "content" ) );

            ASSERT_TRUE( CORE::FileExists( file ) );
            ASSERT_FALSE( CORE::DirExists( file ) );
            ASSERT_FALSE( CORE::FileExists( dir ) );
            ASSERT_TRUE( CORE::DirExists( dir ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "nothing.txt" ) ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Remove_Directory removes a directory with its files and sub directories" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_RemoveDir( "gucefCORE_TestApp_RemoveDir" );
            CORE::CString dir = scoped_gucefCORE_TestApp_RemoveDir.GetPath();
            CORE::CString sub = CORE::CombinePath( dir, "sub" );
            ASSERT_TRUE( CORE::CreateDirs( sub ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "a.txt" ), "a" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( sub, "b.txt" ), "b" ) );

            ASSERT_TRUE( 0 != CORE::Remove_Directory( dir.C_String(), 1 ) );
            ASSERT_FALSE( CORE::DirExists( dir ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // The recursive deletes below run only when the listing is known to be free of . and ..
    bool iteratorIsSafe = false;

    GUCEF_TESTFW_TESTCASE( "Test: CFileSystemIterator never lists . or .., wherever the file system puts them in the listing" )
        try
        {
            // In a sandbox of the working dir (a disk file system, which lists in hash order), never in a real dir
            CORE::CString sandbox = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucefCORE_TestApp_IteratorDots" );
            CORE::CString dir = CORE::CombinePath( sandbox, "listed" );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "sub" ) ) );
            for ( UInt32 i=0; i<64; ++i )
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "file" + CORE::ToString( i ) + ".txt" ), "x" ) );

            UInt32 entries = 0;
            UInt32 dots = 0;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( dir ) )
            {
                do
                {
                    ++entries;
                    CORE::CString name = it.GetResourceName();
                    if ( "." == name || ".." == name )
                        ++dots;
                }
                while ( it.FindNext() );
                it.FindClose();
            }
            ASSERT_TRUE( 0 == dots );
            ASSERT_TRUE( 65 == entries );
            iteratorIsSafe = 0 == dots;

            // Removed one by one: a recursive delete is only safe once the listing is
            for ( UInt32 i=0; i<64; ++i )
                CORE::DeleteFile( CORE::CombinePath( dir, "file" + CORE::ToString( i ) + ".txt" ) );
            CORE::DeleteDir( CORE::CombinePath( dir, "sub" ), false );
            CORE::DeleteDir( dir, false );
            CORE::DeleteDir( sandbox, false );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CFileSystemIterator with a glob pattern lists the matching entries only, wherever they are in the listing" )
        try
        {
            CORE::CString dir = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucefCORE_TestApp_IteratorGlob" );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            // Names that are part of the pattern itself, which a match the wrong way around takes for matches
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
            static const char* names[] = { "a.txt", "b.txt", "t", "x", "tx", "xt", ".t", "txt", "c.dat", "d.dat" };
            #else
            // where a name may have a '*', a name taken for the pattern matches wrongly
            static const char* names[] = { "a.txt", "b.txt", "t", "x", "tx", "xt", ".t", "txt", "c.dat", "d.dat", "t*", "x*", ".t*", "*t", "z.*" };
            #endif
            const UInt32 nameCount = sizeof( names ) / sizeof( names[ 0 ] );
            for ( UInt32 i=0; i<nameCount; ++i )
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, names[ i ] ), "x" ) );

            CORE::CString::StringSet found;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( CORE::CombinePath( dir, "*.txt" ) ) )
            {
                do
                {
                    found.insert( it.GetResourceName() );
                }
                while ( it.FindNext() );
                it.FindClose();
            }
            ASSERT_TRUE( 2 == found.size() );
            ASSERT_TRUE( found.find( "a.txt" ) != found.end() && found.find( "b.txt" ) != found.end() );

            for ( UInt32 i=0; i<nameCount; ++i )
                CORE::DeleteFile( CORE::CombinePath( dir, names[ i ] ) );
            CORE::DeleteDir( dir, false );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: DeleteDir removes what is in the directory only: not its parent, not what a symlink in it points to" )
        GUCEF_TESTFW_SKIP_IF( !iteratorIsSafe, "The directory listing is not safe for a recursive delete" );
        try
        {
            // The sandbox has sentinels next to the directory that is deleted and in a directory a symlink points to
            CORE::CString sandbox = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucefCORE_TestApp_DeleteDirSandbox" );
            CORE::CString victim = CORE::CombinePath( sandbox, "victim" );
            CORE::CString outside = CORE::CombinePath( sandbox, "outside" );
            CORE::CString parentSentinel = CORE::CombinePath( sandbox, "sentinel.txt" );
            CORE::CString outsideSentinel = CORE::CombinePath( outside, "sentinel.txt" );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( victim, "sub" ) ) );
            ASSERT_TRUE( CORE::CreateDirs( outside ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( parentSentinel, "keep" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( outsideSentinel, "keep" ) );
            for ( UInt32 i=0; i<64; ++i )
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( victim, "file" + CORE::ToString( i ) + ".txt" ), "x" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( victim, "sub" ), "deep.txt" ), "x" ) );
            #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
            ASSERT_TRUE( 0 == ::symlink( outside.C_String(), CORE::CombinePath( victim, "linkToOutside" ).C_String() ) );
            #endif

            // . and .. are no directories to delete
            ASSERT_FALSE( CORE::DeleteDir( CORE::CombinePath( victim, "." ), true ) );
            ASSERT_FALSE( CORE::DeleteDir( CORE::CombinePath( victim, ".." ), true ) );
            ASSERT_TRUE( CORE::FileExists( parentSentinel ) && CORE::DirExists( victim ) );

            ASSERT_TRUE( CORE::DeleteDir( victim, true ) );
            ASSERT_FALSE( CORE::DirExists( victim ) );
            ASSERT_TRUE( CORE::FileExists( parentSentinel ) );
            ASSERT_TRUE( CORE::FileExists( outsideSentinel ) );

            CORE::DeleteFile( outsideSentinel );
            CORE::DeleteFile( parentSentinel );
            CORE::DeleteDir( outside, false );
            CORE::DeleteDir( sandbox, false );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    GUCEF_TESTFW_TESTCASE( "Test: CFileSystemIterator releases the directory when a listing ends" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_IteratorRelease( "gucefCORE_TestApp_IteratorRelease" );
            CORE::CString dir = scoped_gucefCORE_TestApp_IteratorRelease.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "a.txt" ), "a" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "b.txt" ), "b" ) );

            const UInt32 before = CountOpenFileDescriptors();
            for ( UInt32 i=0; i<20; ++i )
            {
                // listed to the end
                CORE::CFileSystemIterator it;
                if ( it.FindFirst( dir ) )
                {
                    while ( it.FindNext() ) {}
                }

                // nothing matches the pattern
                CORE::CFileSystemIterator none;
                ASSERT_FALSE( none.FindFirst( CORE::CombinePath( dir, "*.nothing" ) ) );
            }
            ASSERT_TRUE( before == CountOpenFileDescriptors() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CFileSystemIterator resolves a symlink whose target path is longer than the first read buffer" )
        try
        {
            // the target path is over 256 bytes, so the link is read again into a grown buffer
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_LongLink( "gucefCORE_TestApp_LongLink" );
            CORE::CString base = scoped_gucefCORE_TestApp_LongLink.GetPath();
            CORE::Remove_Directory( base.C_String(), 1 );
            CORE::CString targetDir = base;
            for ( UInt32 i=0; i<5; ++i )
                targetDir = CORE::CombinePath( targetDir, "a_rather_long_directory_name_to_make_the_path_long_" + CORE::ToString( i ) );
            ASSERT_TRUE( CORE::CreateDirs( targetDir ) );
            const CORE::CString target = CORE::CombinePath( targetDir, "target.txt" );
            ASSERT_TRUE( target.Length() > 256 );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( target, "0123456789" ) );
            ASSERT_TRUE( 0 == symlink( target.C_String(), CORE::CombinePath( base, "link" ).C_String() ) );

            bool foundLink = false;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( base ) )
            {
                do
                {
                    if ( "link" == it.GetResourceName() )
                    {
                        foundLink = true;
                        ASSERT_TRUE( it.IsSymlink() );
                        ASSERT_TRUE( target == it.GetSymlinkedResourcePath() );      // exactly the target, nothing left over from the first read
                    }
                }
                while ( it.FindNext() );
            }
            it.FindClose();
            ASSERT_TRUE( foundLink );
            CORE::Remove_Directory( base.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CreateOwnerOnlyFile makes a new file for the owner only in one step, also with umask 0, and never replaces what is there" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_OwnerOnlyFile( "gucefCORE_TestApp_OwnerOnlyFile" );
            CORE::CString dir = scoped_gucefCORE_TestApp_OwnerOnlyFile.GetPath();
            CORE::Remove_Directory( dir.C_String(), 1 );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString secretFile = CORE::CombinePath( dir, "secret.token" );
            const char* secret = "s3cr3t-token";
            CORE::CString problem;

            // umask 0 would make a plain create 0666: the mode is given to open() itself, so it is 0600 from the first moment
            const mode_t oldMask = ::umask( 0 );
            const bool created = CORE::CreateOwnerOnlyFile( secretFile, secret, (UInt32) strlen( secret ), problem );
            struct stat info;
            const bool statted = 0 == ::lstat( secretFile.C_String(), &info );
            ::umask( oldMask );
            ASSERT_TRUE( created );
            ASSERT_TRUE( statted && S_ISREG( info.st_mode ) && 0600 == ( info.st_mode & 07777 ) && info.st_uid == ::geteuid() );

            CORE::CDynamicBuffer content;
            bool missing = true;
            ASSERT_TRUE( CORE::ReadOwnerOnlyFile( secretFile, content, problem, &missing ) && !missing );
            ASSERT_TRUE( CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ) == secret );

            // a file that is there already, made by someone before us (the race), is never written to or trusted by a create
            ASSERT_FALSE( CORE::CreateOwnerOnlyFile( secretFile, "other", 5, problem ) );
            ASSERT_TRUE( CORE::ReadOwnerOnlyFile( secretFile, content, problem ) );
            ASSERT_TRUE( CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ) == secret );

            // a symbolic link at the path, to a file or to nothing, is not followed
            const CORE::CString target = CORE::CombinePath( dir, "target.txt" );
            const CORE::CString linkToFile = CORE::CombinePath( dir, "link-to-file" );
            const CORE::CString linkToNothing = CORE::CombinePath( dir, "link-to-nothing" );
            const CORE::CString nothing = CORE::CombinePath( dir, "planted-later" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( target, "not a secret" ) );
            ASSERT_TRUE( 0 == ::symlink( target.C_String(), linkToFile.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( nothing.C_String(), linkToNothing.C_String() ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyFile( linkToFile, "x", 1, problem ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyFile( linkToNothing, "x", 1, problem ) );
            ASSERT_FALSE( CORE::FileExists( nothing ) );
            CORE::CString targetText;
            ASSERT_TRUE( CORE::LoadTextFileAsString( target, targetText ) && targetText == "not a secret" );

            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: ReadOwnerOnlyFile refuses a link, a file others can read, another kind of file, and tells a missing file apart" )
        try
        {
            TESTFW::CScopedTestDir scoped_gucefCORE_TestApp_OwnerOnlyFileRead( "gucefCORE_TestApp_OwnerOnlyFileRead" );
            CORE::CString dir = scoped_gucefCORE_TestApp_OwnerOnlyFileRead.GetPath();
            CORE::Remove_Directory( dir.C_String(), 1 );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString problem;
            CORE::CDynamicBuffer content;
            bool missing = false;

            const CORE::CString good = CORE::CombinePath( dir, "good.token" );
            ASSERT_TRUE( CORE::CreateOwnerOnlyFile( good, "abc", 3, problem ) );
            ASSERT_TRUE( CORE::ReadOwnerOnlyFile( good, content, problem, &missing ) && !missing && 3 == content.GetDataSize() );

            // readable by the group or by others: refused, whatever it holds
            const CORE::CString open = CORE::CombinePath( dir, "open.token" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( open, "abc" ) );
            ASSERT_TRUE( 0 == ::chmod( open.C_String(), 0644 ) );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( open, content, problem, &missing ) );
            ASSERT_FALSE( missing );
            ASSERT_TRUE( 0 == ::chmod( open.C_String(), 0620 ) );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( open, content, problem ) );
            ASSERT_TRUE( 0 == ::chmod( open.C_String(), 0600 ) );
            ASSERT_TRUE( CORE::ReadOwnerOnlyFile( open, content, problem ) );

            // a link to a good file is not followed
            const CORE::CString link = CORE::CombinePath( dir, "link.token" );
            ASSERT_TRUE( 0 == ::symlink( good.C_String(), link.C_String() ) );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( link, content, problem, &missing ) );
            ASSERT_FALSE( missing );

            // a directory and a FIFO are no files with a secret; the FIFO does not block the read
            const CORE::CString subDir = CORE::CombinePath( dir, "sub.token" );
            ASSERT_TRUE( CORE::CreateDirs( subDir ) );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( subDir, content, problem ) );
            const CORE::CString fifo = CORE::CombinePath( dir, "fifo.token" );
            ASSERT_TRUE( 0 == ::mkfifo( fifo.C_String(), 0600 ) );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( fifo, content, problem ) );

            const CORE::CString absent = CORE::CombinePath( dir, "absent.token" );
            ASSERT_FALSE( CORE::ReadOwnerOnlyFile( absent, content, problem, &missing ) );
            ASSERT_TRUE( missing );

            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: OpenNewOwnerOnlyFile gives the open file of an owner-only creation: writes go to it, not to what is put at the path afterwards" )
        try
        {
            TESTFW::CScopedTestDir scoped( "gucefCORE_TestApp_OwnerOnlyDescriptor" );
            CORE::CString dir = scoped.GetPath();
            CORE::Remove_Directory( dir.C_String(), 1 );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString problem;

            const CORE::CString work = CORE::CombinePath( dir, "work.bin" );
            const mode_t oldMask = ::umask( 0 );
            const int fd = CORE::OpenNewOwnerOnlyFile( work, problem );
            struct stat info;
            const bool statted = 0 == ::lstat( work.C_String(), &info );
            ::umask( oldMask );
            ASSERT_TRUE( fd >= 0 );
            ASSERT_TRUE( statted && S_ISREG( info.st_mode ) && 0600 == ( info.st_mode & 07777 ) && info.st_uid == ::geteuid() );

            // the path is taken away and a link to another file put there: the writes still go to the file that was made
            const CORE::CString victim = CORE::CombinePath( dir, "victim.txt" );
            const CORE::CString moved = CORE::CombinePath( dir, "work.moved" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( victim, "untouched" ) );
            ASSERT_TRUE( 0 == ::rename( work.C_String(), moved.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( victim.C_String(), work.C_String() ) );
            {
                CORE::CFileAccess file;
                ASSERT_TRUE( file.OpenFromFileDescriptor( fd, "wb", true ) );
                ASSERT_TRUE( 6 == file.Write( "sealed", 1, 6 ) );
                ASSERT_TRUE( file.Sync() );
                file.Close();
            }
            CORE::CString text;
            ASSERT_TRUE( CORE::LoadTextFileAsString( victim, text ) && text == "untouched" );
            ASSERT_TRUE( CORE::LoadTextFileAsString( moved, text ) && text == "sealed" );

            // nothing that exists is used: a file, a link to a file, a link to nothing, a directory
            ASSERT_TRUE( -1 == CORE::OpenNewOwnerOnlyFile( moved, problem ) && !problem.IsNULLOrEmpty() );
            ASSERT_TRUE( -1 == CORE::OpenNewOwnerOnlyFile( work, problem ) );
            const CORE::CString linkToNothing = CORE::CombinePath( dir, "link-to-nothing" );
            ASSERT_TRUE( 0 == ::symlink( CORE::CombinePath( dir, "planted-later" ).C_String(), linkToNothing.C_String() ) );
            ASSERT_TRUE( -1 == CORE::OpenNewOwnerOnlyFile( linkToNothing, problem ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "planted-later" ) ) );
            ASSERT_TRUE( -1 == CORE::OpenNewOwnerOnlyFile( dir, problem ) );
            ASSERT_TRUE( -1 == CORE::OpenNewOwnerOnlyFile( CORE::CString::Empty, problem ) );

            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CreateOwnerOnlyDirectory makes a new directory 0700 also with umask 0, and refuses whatever is at the path already" )
        try
        {
            TESTFW::CScopedTestDir scoped( "gucefCORE_TestApp_OwnerOnlyDirectory" );
            CORE::CString dir = scoped.GetPath();
            CORE::Remove_Directory( dir.C_String(), 1 );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString problem;

            const CORE::CString made = CORE::CombinePath( dir, "work-1" );
            const mode_t oldMask = ::umask( 0 );
            const bool created = CORE::CreateOwnerOnlyDirectory( made, problem );
            struct stat info;
            const bool statted = 0 == ::lstat( made.C_String(), &info );
            ::umask( oldMask );
            ASSERT_TRUE( created );
            ASSERT_TRUE( statted && S_ISDIR( info.st_mode ) && 0700 == ( info.st_mode & 07777 ) && info.st_uid == ::geteuid() );

            // a directory planted beforehand at the predictable name, even one of the user and 0700, is not taken
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( made, problem ) );
            ASSERT_TRUE( !problem.IsNULLOrEmpty() );
            const CORE::CString planted = CORE::CombinePath( dir, "work-2" );
            ASSERT_TRUE( 0 == ::mkdir( planted.C_String(), 0777 ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( planted, problem ) );
            // a link to a directory and a link to nothing are not followed; a file is refused; no parent, no directory
            const CORE::CString linkToDir = CORE::CombinePath( dir, "work-3" );
            const CORE::CString linkToNothing = CORE::CombinePath( dir, "work-4" );
            ASSERT_TRUE( 0 == ::symlink( planted.C_String(), linkToDir.C_String() ) );
            ASSERT_TRUE( 0 == ::symlink( CORE::CombinePath( dir, "later" ).C_String(), linkToNothing.C_String() ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( linkToDir, problem ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( linkToNothing, problem ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( dir, "later" ) ) );
            const CORE::CString file = CORE::CombinePath( dir, "work-5" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( file, "x" ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( file, problem ) );
            ASSERT_FALSE( CORE::CreateOwnerOnlyDirectory( CORE::CombinePath( CORE::CombinePath( dir, "absent" ), "child" ), problem ) );

            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: SyncDirectory syncs a directory and fails for what it cannot open: a missing path, a file, a directory without read permission" )
        try
        {
            TESTFW::CScopedTestDir scoped( "gucefCORE_TestApp_SyncDirectory" );
            CORE::CString dir = scoped.GetPath();
            CORE::Remove_Directory( dir.C_String(), 1 );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            ASSERT_TRUE( CORE::SyncDirectory( dir ) );
            ASSERT_FALSE( CORE::SyncDirectory( CORE::CombinePath( dir, "absent" ) ) );
            const CORE::CString file = CORE::CombinePath( dir, "file.txt" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( file, "x" ) );
            ASSERT_FALSE( CORE::SyncDirectory( file ) );
            // write and search permission only: entries can be renamed into it, the directory cannot be opened to sync it
            const CORE::CString closed = CORE::CombinePath( dir, "closed" );
            ASSERT_TRUE( 0 == ::mkdir( closed.C_String(), 0300 ) );
            if ( 0 != ::geteuid() )
                ASSERT_FALSE( CORE::SyncDirectory( closed ) );
            ASSERT_TRUE( 0 == ::chmod( closed.C_String(), 0700 ) );
            ASSERT_TRUE( CORE::SyncDirectory( closed ) );
            CORE::Remove_Directory( dir.C_String(), 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: IsOnMemoryBackedFileSystem tells tmpfs from a disk file system on Linux" )
        try
        {
            bool memoryBacked = true;
            ASSERT_FALSE( CORE::IsOnMemoryBackedFileSystem( "/nonexistent-gucef-path/child", memoryBacked ) );
            ASSERT_FALSE( memoryBacked );
            if ( CORE::DirExists( "/dev/shm" ) )
                ASSERT_TRUE( CORE::IsOnMemoryBackedFileSystem( "/dev/shm", memoryBacked ) && memoryBacked );
            // /proc is a file system of its own kind: known, not memory backed for files
            ASSERT_TRUE( CORE::IsOnMemoryBackedFileSystem( "/proc", memoryBacked ) && !memoryBacked );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    #ifdef GUCEF_TEST_CAN_OBSERVE_FSYNC
    GUCEF_TESTFW_TESTCASE( "Test: WriteFileAtomically puts the data on storage before the rename and the directory entry after it" )
        try
        {
            TESTFW::CScopedTestDir scoped_Durable( "gucefCORE_TestApp_Durable" );
            CORE::CString dir = scoped_Durable.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "durable.txt" );
            CORE::DeleteFile( path );

            g_fsyncObservation = SFsyncObservation();
            g_fsyncObservation.watchedPath = path.C_String();
            g_fsyncObservation.observing = true;
            const bool stored = CORE::WriteFileAtomically( path, "durable content", 15 );
            g_fsyncObservation.observing = false;
            ASSERT_TRUE( stored );

            // the data of the temporary file was synced while the target was not there yet, and the directory was synced after the rename
            ASSERT_TRUE( g_fsyncObservation.fileSyncs >= 1 );
            ASSERT_FALSE( g_fsyncObservation.watchedExistedAtFirstFileSync );
            ASSERT_TRUE( g_fsyncObservation.directorySyncs >= 1 );
            ASSERT_TRUE( g_fsyncObservation.watchedExistedAtLastDirectorySync );
            ASSERT_TRUE( g_fsyncObservation.syncsBeforeDirectorySync >= 1 );

            // replacing a file: the same sequence
            g_fsyncObservation = SFsyncObservation();
            g_fsyncObservation.watchedPath = path.C_String();
            g_fsyncObservation.observing = true;
            const bool replaced = CORE::WriteFileAtomically( path, "replaced content", 16 );
            g_fsyncObservation.observing = false;
            ASSERT_TRUE( replaced );
            ASSERT_TRUE( g_fsyncObservation.fileSyncs >= 1 && g_fsyncObservation.directorySyncs >= 1 );
            ASSERT_TRUE( g_fsyncObservation.syncsBeforeDirectorySync >= 1 );
        }
        catch( ... )
        {
            g_fsyncObservation.observing = false;
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a failed WriteFileAtomically reports no success and leaves no temporary file" )
        try
        {
            TESTFW::CScopedTestDir scoped_DurableFail( "gucefCORE_TestApp_DurableFail" );
            CORE::CString dir = scoped_DurableFail.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            ASSERT_FALSE( CORE::WriteFileAtomically( CORE::CombinePath( CORE::CombinePath( dir, "missing-directory" ), "file.txt" ), "x", 1 ) );
            UInt32 entries = 0;
            CORE::CFileSystemIterator it;
            if ( it.FindFirst( dir ) )
            {
                do { ++entries; } while ( it.FindNext() );
                it.FindClose();
            }
            ASSERT_TRUE( 0 == entries );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: GetFreeStorageSpace gives the free space of the volume of a path that need not exist" )
        try
        {
            TESTFW::CScopedTestDir scoped_Free( "gucefCORE_TestApp_FreeSpace" );
            CORE::CString dir = scoped_Free.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );

            UInt64 freeBytes = 0;
            ASSERT_TRUE( CORE::GetFreeStorageSpace( dir, freeBytes ) );
            ASSERT_TRUE( freeBytes > 0 );

            // the volume is not smaller than what is free of it
            CORE::CStorageVolumeInformation volumeInfo;
            if ( CORE::GetFileSystemStorageVolumeInformationByDirPath( volumeInfo, dir ) && volumeInfo.hasTotalNumberOfBytes )
                ASSERT_TRUE( freeBytes <= volumeInfo.totalNumberOfBytes );

            // a file that is not there, in a directory that is not there: the volume of what is
            UInt64 freeForNew = 0;
            ASSERT_TRUE( CORE::GetFreeStorageSpace( CORE::CombinePath( CORE::CombinePath( dir, "not/yet/there" ), "file.bin" ), freeForNew ) );
            ASSERT_TRUE( freeForNew > 0 );

            // a file that is there: the volume of its directory
            CORE::CString existing = CORE::CombinePath( dir, "existing.txt" );
            ASSERT_TRUE( CORE::WriteFileAtomically( existing, "x", 1 ) );
            UInt64 freeForFile = 0;
            ASSERT_TRUE( CORE::GetFreeStorageSpace( existing, freeForFile ) );
            ASSERT_TRUE( freeForFile > 0 );

            // nothing to ask about
            freeBytes = 5;
            ASSERT_FALSE( CORE::GetFreeStorageSpace( CORE::CString(), freeBytes ) );
            ASSERT_TRUE( 0 == freeBytes );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: GetStorageVolumeIdOfPath is equal for paths on one volume and differs between volumes" )
        try
        {
            TESTFW::CScopedTestDir scoped_Vol( "gucefCORE_TestApp_VolumeId" );
            CORE::CString dir = scoped_Vol.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );

            CORE::CString dirId;
            ASSERT_TRUE( CORE::GetStorageVolumeIdOfPath( dir, dirId ) );
            ASSERT_FALSE( dirId.IsNULLOrEmpty() );

            CORE::CString deeperId;
            ASSERT_TRUE( CORE::GetStorageVolumeIdOfPath( CORE::CombinePath( dir, "not/yet/there.bin" ), deeperId ) );
            ASSERT_TRUE( dirId == deeperId );

            CORE::CString nothing( "stale" );
            ASSERT_FALSE( CORE::GetStorageVolumeIdOfPath( CORE::CString(), nothing ) );
            ASSERT_TRUE( nothing.IsNULLOrEmpty() );

            #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
            // /proc is a file system of its own
            if ( CORE::DirExists( "/proc/self" ) )
            {
                CORE::CString procId;
                ASSERT_TRUE( CORE::GetStorageVolumeIdOfPath( "/proc/self", procId ) );
                ASSERT_TRUE( procId != dirId );
            }
            #endif
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    GUCEF_TESTFW_TESTCASE( "Test: a file that CFileAccess opened is not inherited by a process that is started while it is open" )
        try
        {
            TESTFW::CScopedTestDir scoped_Inherit( "gucefCORE_TestApp_NotInherited" );
            CORE::CString dir = scoped_Inherit.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            CORE::CString path = CORE::CombinePath( dir, "open.bin" );

            CORE::CFileAccess file( path, "wb" );
            ASSERT_TRUE( file.IsValid() );
            ASSERT_TRUE( 4 == file.Write( "data", 1, 4 ) );

            CORE::CProcess child;
            CORE::CProcess::TStringVector args;
            args.push_back( "30" );
            ASSERT_TRUE( child.Launch( "sleep", args ) );
            ASSERT_TRUE( child.IsRunning() );

            // every descriptor the child has: none of them is the file
            char fdDir[ 64 ];
            snprintf( fdDir, sizeof( fdDir ), "/proc/%u/fd", (unsigned int) child.GetProcessId() );
            bool childHasFile = false;
            DIR* d = opendir( fdDir );
            ASSERT_TRUE( GUCEF_NULL != d );
            if ( GUCEF_NULL != d )
            {
                struct dirent* entry = GUCEF_NULL;
                while ( GUCEF_NULL != ( entry = readdir( d ) ) )
                {
                    char linkPath[ 512 ];
                    char target[ 1024 ];
                    snprintf( linkPath, sizeof( linkPath ), "%s/%s", fdDir, entry->d_name );
                    ssize_t length = readlink( linkPath, target, sizeof( target ) - 1 );
                    if ( length > 0 )
                    {
                        target[ length ] = 0;
                        if ( 0 == strcmp( target, path.C_String() ) )
                            childHasFile = true;
                    }
                }
                closedir( d );
            }
            ASSERT_FALSE( childHasFile );
            child.Terminate( false );
            file.Close();

            // and SetFileNotInheritable() does it for a file of someone else
            FILE* plain = fopen( path.C_String(), "rb" );
            ASSERT_TRUE( GUCEF_NULL != plain );
            ASSERT_TRUE( CORE::SetFileNotInheritable( plain ) );
            const int flags = fcntl( fileno( plain ), F_GETFD, 0 );
            ASSERT_TRUE( flags >= 0 && 0 != ( flags & FD_CLOEXEC ) );
            fclose( plain );
            ASSERT_FALSE( CORE::SetFileNotInheritable( GUCEF_NULL ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: symbolic links are made, read, recognised and removed as links, a dangling one and a relative target included" )
        GUCEF_TESTFW_SKIP_IF( !CanMakeSymbolicLinks(), "the system does not let this process make symbolic links" );
        try
        {
            TESTFW::CScopedTestDir scoped_Links( "gucefCORE_TestApp_SymbolicLinks" );
            const CORE::CString dir = scoped_Links.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString realDir = CORE::CombinePath( dir, "realdir" );
            ASSERT_TRUE( CORE::CreateDirs( realDir ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( realDir, "inside.txt" ), "inside", 6 ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( dir, "realfile.txt" ), "real", 4 ) );

            const CORE::CString dirLink = CORE::CombinePath( dir, "dirlink" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( dirLink, "realdir", true ) );

            // a link to a directory with a relative target: read as it was made, a link and a directory at the same time
            CORE::CString target;
            ASSERT_TRUE( CORE::IsSymbolicLink( dirLink ) );
            ASSERT_TRUE( CORE::ReadLink( dirLink, target ) );
            ASSERT_TRUE( target == "realdir" );
            ASSERT_TRUE( CORE::DirExists( dirLink ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( dirLink, "inside.txt" ) ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( realDir ) );
            ASSERT_FALSE( CORE::ReadLink( realDir, target ) );
            ASSERT_TRUE( target.IsNULLOrEmpty() );

            // nothing that is there is replaced, also not by a link to a file
            ASSERT_FALSE( CORE::CreateSymbolicLink( dirLink, "realfile.txt", false ) );
            ASSERT_FALSE( CORE::CreateSymbolicLink( CORE::CombinePath( dir, "realfile.txt" ), "realdir", true ) );

            // a link to a file, and one that points nowhere
            const CORE::CString fileLink = CORE::CombinePath( dir, "filelink" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( fileLink, "realfile.txt", false ) );
            ASSERT_TRUE( CORE::IsSymbolicLink( fileLink ) && CORE::ReadLink( fileLink, target ) && target == "realfile.txt" );
            const CORE::CString danglingLink = CORE::CombinePath( dir, "danglinglink" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( danglingLink, "nothing-is-here", false ) );
            ASSERT_TRUE( CORE::IsSymbolicLink( danglingLink ) && CORE::ReadLink( danglingLink, target ) && target == "nothing-is-here" );
            ASSERT_FALSE( CORE::CreateSymbolicLink( danglingLink, "realfile.txt", false ) );

            // a target with a character of more than one byte is read whole, also when it starts with a space
            const CORE::CString utf8Link = CORE::CombinePath( dir, "utf8link" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( utf8Link, " gr\xC3\xBC\xC3\x9F" "e/\xE2\x82\xAC", false ) );
            ASSERT_TRUE( CORE::ReadLink( utf8Link, target ) );
            ASSERT_TRUE( target == " gr\xC3\xBC\xC3\x9F" "e/\xE2\x82\xAC" );

            // the links are removed, what they point to is not
            ASSERT_FALSE( CORE::DeleteLink( realDir ) );
            ASSERT_TRUE( CORE::DeleteLink( fileLink ) );
            ASSERT_TRUE( CORE::DeleteLink( danglingLink ) );
            ASSERT_TRUE( CORE::DeleteLink( utf8Link ) );
            ASSERT_TRUE( CORE::DeleteLink( dirLink ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( dirLink ) || CORE::IsSymbolicLink( fileLink ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( dir, "realfile.txt" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( realDir, "inside.txt" ) ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( "" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: ResolveRealPath follows the links of the file and of the directories on the way, and gives another path once a directory link points elsewhere" )
        GUCEF_TESTFW_SKIP_IF( !CanMakeSymbolicLinks(), "the system does not let this process make symbolic links" );
        try
        {
            // the layout of a Kubernetes Secret mount: file -> ..data/file, ..data -> a directory per version
            TESTFW::CScopedTestDir scoped_RealPath( "gucefCORE_TestApp_ResolveRealPath" );
            const CORE::CString dir = scoped_RealPath.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "version1" ) ) );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "version2" ) ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( CORE::CombinePath( dir, "version1" ), "ca.crt" ), "one", 3 ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( CORE::CombinePath( dir, "version2" ), "ca.crt" ), "two", 3 ) );
            const CORE::CString dataLink = CORE::CombinePath( dir, "..data" );
            const CORE::CString fileLink = CORE::CombinePath( dir, "ca.crt" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( dataLink, "version1", true ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( fileLink, CORE::CombinePath( "..data", "ca.crt" ), false ) );

            CORE::CString expected1, expected2, resolved;
            ASSERT_TRUE( CORE::ResolveRealPath( CORE::CombinePath( CORE::CombinePath( dir, "version1" ), "ca.crt" ), expected1 ) );
            ASSERT_TRUE( CORE::ResolveRealPath( CORE::CombinePath( CORE::CombinePath( dir, "version2" ), "ca.crt" ), expected2 ) );
            ASSERT_TRUE( expected1 != expected2 );
            ASSERT_FALSE( CORE::IsSymbolicLink( expected1 ) );

            // the link of the file is unchanged by the swap, what it resolves to is not
            ASSERT_TRUE( CORE::ResolveRealPath( fileLink, resolved ) && resolved == expected1 );
            ASSERT_TRUE( CORE::DeleteLink( dataLink ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( dataLink, "version2", true ) );
            ASSERT_TRUE( CORE::ResolveRealPath( fileLink, resolved ) && resolved == expected2 );

            // "." and ".." elements are gone, a missing path gives nothing
            ASSERT_TRUE( CORE::ResolveRealPath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "version1" ), ".." ), CORE::CombinePath( "version2", "ca.crt" ) ), resolved ) && resolved == expected2 );
            ASSERT_FALSE( CORE::ResolveRealPath( CORE::CombinePath( dir, "nothing-is-here" ), resolved ) );
            ASSERT_TRUE( resolved.IsNULLOrEmpty() );
            ASSERT_FALSE( CORE::ResolveRealPath( "", resolved ) );

            ASSERT_TRUE( CORE::DeleteLink( fileLink ) );
            ASSERT_TRUE( CORE::DeleteLink( dataLink ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: DeleteDir of a path that is a link to a directory removes the link and leaves the target alone" )
        GUCEF_TESTFW_SKIP_IF( !CanMakeSymbolicLinks(), "the system does not let this process make symbolic links" );
        try
        {
            TESTFW::CScopedTestDir scoped_LinkDelete( "gucefCORE_TestApp_DeleteDirLink" );
            const CORE::CString dir = scoped_LinkDelete.GetPath();
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString realDir = CORE::CombinePath( dir, "realdir" );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( realDir, "sub" ) ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( realDir, "keep.txt" ), "keep", 4 ) );
            ASSERT_TRUE( CORE::WriteFileAtomically( CORE::CombinePath( CORE::CombinePath( realDir, "sub" ), "deep.txt" ), "deep", 4 ) );

            const CORE::CString dirLink = CORE::CombinePath( dir, "dirlink" );
            ASSERT_TRUE( CORE::CreateSymbolicLink( dirLink, realDir, true ) );

            // with the contents, then without them
            ASSERT_TRUE( CORE::DeleteDir( dirLink, true ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( dirLink ) );
            ASSERT_FALSE( CORE::DirExists( dirLink ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( realDir, "keep.txt" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( realDir, "sub" ), "deep.txt" ) ) );

            ASSERT_TRUE( CORE::CreateSymbolicLink( dirLink, realDir, true ) );
            ASSERT_TRUE( CORE::DeleteDir( dirLink, false ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( dirLink ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( realDir, "keep.txt" ) ) );

            // a directory with a link in it keeps the target of the link, and the directory itself goes
            const CORE::CString outerDir = CORE::CombinePath( dir, "outer" );
            ASSERT_TRUE( CORE::CreateDirs( outerDir ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( outerDir, "inner" ), realDir, true ) );
            ASSERT_TRUE( CORE::DeleteDir( outerDir, true ) );
            ASSERT_FALSE( CORE::DirExists( outerDir ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( realDir, "keep.txt" ) ) );

            // the real directory is deleted as it was
            ASSERT_TRUE( CORE::DeleteDir( realDir, true ) );
            ASSERT_FALSE( CORE::DirExists( realDir ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL File Utils TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
