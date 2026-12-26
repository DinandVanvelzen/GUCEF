/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H
#include "gucefCORE_CFileSystemEntryListIterator.h"
#define GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H
#endif /* GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSURIRESOURCEACCESSOR_H
#include "gucefVFS_CVfsUriResourceAccessor.h"
#define GUCEF_VFS_CVFSURIRESOURCEACCESSOR_H
#endif /* GUCEF_VFS_CVFSURIRESOURCEACCESSOR_H ? */

#ifndef GUCEF_CORE_CFILESYSTEMURIRESOURCEACCESSOR_H
#include "gucefCORE_CFileSystemUriResourceAccessor.h"
#define GUCEF_CORE_CFILESYSTEMURIRESOURCEACCESSOR_H
#endif /* GUCEF_CORE_CFILESYSTEMURIRESOURCEACCESSOR_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestArchiveUtils.h"
#include "TestFileSystemAccess.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A fresh, empty directory of the file system for a test */
CORE::CString
MakeTestDir( const char* name )
{
    CORE::CString dir = CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_FileSystemAccess" ), name );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    return dir;
}

/*-------------------------------------------------------------------------*/

/** The names an iterator gives, with a '/' after directories */
CORE::CString::StringVector
ListNames( CORE::IFileSystemIterator& iterator, const CORE::CString& dir )
{
    CORE::CString::StringVector names;
    if ( iterator.FindFirst( dir ) )
    {
        do
        {
            names.push_back( iterator.GetResourceName() + ( iterator.IsADirectory() ? "/" : "" ) );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    return names;
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformVfsFixesTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: MoveFileAsync and CopyFileAsync move and copy the file (their task keeps its own copy of the request)" )
        try
        {
            const CORE::CString dir = MakeTestDir( "asyncmove" );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaAsyncMove", true, false, "fsaasyncmove" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "a.txt" ), "abc" ) );
            CORE::CFutureResult future = vfs.MoveFileAsync( "fsaasyncmove/a.txt", "fsaasyncmove/b.txt", false );
            future.Await( 10000 );
            ASSERT_TRUE( future.IsReady() );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( dir, "b.txt" ) ) && !CORE::FileExists( CORE::CombinePath( dir, "a.txt" ) ) );
            CORE::CFutureResult copied = vfs.CopyFileAsync( "fsaasyncmove/b.txt", "fsaasyncmove/c.txt", false );
            copied.Await( 10000 );
            ASSERT_TRUE( copied.IsReady() );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( dir, "b.txt" ) ) && 3 == CORE::FileSize( CORE::CombinePath( dir, "c.txt" ) ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaAsyncMove" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: Listing the mounted archives of a directory without recursion gives the mounts right below it" )
        try
        {
            const CORE::CString dir = MakeTestDir( "nestedmount" );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaNestedMount", false, false, "fsanested/inner" ) );
            VFS::CVFS::TStringSet mounts;
            vfs.GetMountedArchiveList( "/fsanested/", CORE::CString::Empty, false, mounts );
            ASSERT_TRUE( mounts.find( "/fsanested/inner/" ) != mounts.end() );
            mounts.clear();
            vfs.GetMountedArchiveList( "/", CORE::CString::Empty, false, mounts );
            ASSERT_TRUE( mounts.find( "/fsanested/inner/" ) == mounts.end() );     // two levels below the root
            // the filter is held against the last folder of the mount path
            mounts.clear();
            vfs.GetMountedArchiveList( "/fsanested/", "inn*", true, mounts );
            ASSERT_TRUE( 1 == mounts.size() );
            mounts.clear();
            vfs.GetMountedArchiveList( "/fsanested/", "outer*", true, mounts );
            ASSERT_TRUE( mounts.empty() );
            // the root has no name: what is mounted there is listed for it like for "/", and is not below a folder
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaRootMount", false, false, CORE::CString::Empty ) );
            VFS::CVFS::TStringSet ofRoot;
            mounts.clear();
            vfs.GetMountedArchiveList( CORE::CString::Empty, "*", true, mounts );
            vfs.GetMountedArchiveList( "/", "*", true, ofRoot );
            ASSERT_TRUE( mounts.find( "/" ) != mounts.end() && mounts.find( "/fsanested/inner/" ) != mounts.end() && mounts == ofRoot );
            mounts.clear();
            vfs.GetMountedArchiveList( "fsanested", CORE::CString::Empty, true, mounts );
            ASSERT_TRUE( 1 == mounts.size() && mounts.find( "/fsanested/inner/" ) != mounts.end() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaRootMount" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaNestedMount" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformVfsDirectoryTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: The VFS makes, moves and deletes directories in writeable mounts only" )
        try
        {
            const CORE::CString rwDir = MakeTestDir( "rw" );
            const CORE::CString roDir = MakeTestDir( "ro" );
            ASSERT_TRUE( vfs.AddRoot( rwDir, "FsaDirRw", true, false, "fsadirrw" ) );
            ASSERT_TRUE( vfs.AddRoot( roDir, "FsaDirRo", false, false, "fsadirro" ) );

            ASSERT_TRUE( vfs.IsWriteable( "fsadirrw/x" ) && !vfs.IsWriteable( "fsadirro/x" ) );
            ASSERT_TRUE( vfs.CreateDir( "fsadirrw/x/y" ) && CORE::DirExists( CORE::CombinePath( rwDir, "x/y" ) ) );
            ASSERT_FALSE( vfs.CreateDir( "fsadirro/x" ) || CORE::DirExists( CORE::CombinePath( roDir, "x" ) ) );
            ASSERT_TRUE( vfs.DirExists( "fsadirrw/x/y" ) );

            ASSERT_TRUE( vfs.MoveDir( "fsadirrw/x", "fsadirrw/z" ) );
            ASSERT_TRUE( CORE::DirExists( CORE::CombinePath( rwDir, "z/y" ) ) && !CORE::DirExists( CORE::CombinePath( rwDir, "x" ) ) );
            ASSERT_FALSE( vfs.MoveDir( "fsadirrw/z", "fsadirro/z" ) );          // no copy between archives

            ASSERT_FALSE( vfs.DeleteDir( "fsadirrw/z", false ) );               // not empty
            ASSERT_TRUE( vfs.DeleteDir( "fsadirrw/z", true ) && !CORE::DirExists( CORE::CombinePath( rwDir, "z" ) ) );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( roDir, "keep" ) ) );
            ASSERT_FALSE( vfs.DeleteDir( "fsadirro/keep", true ) || !CORE::DirExists( CORE::CombinePath( roDir, "keep" ) ) );

            // A path that leaves the archive deletes nothing outside it
            const CORE::CString sibling = MakeTestDir( "sibling" );
            const CORE::CString siblingFile = CORE::CombinePath( sibling, "keep.txt" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( siblingFile, "keep" ) );
            ASSERT_FALSE( vfs.DeleteDir( "fsadirrw/../sibling", true ) );
            ASSERT_FALSE( vfs.DeleteDir( "fsadirrw/x/../../sibling", true ) );
            ASSERT_FALSE( vfs.DeleteDir( "fsadirrw/..", true ) );
            ASSERT_TRUE( CORE::FileExists( siblingFile ) && CORE::DirExists( rwDir ) );
            CORE::DeleteDir( sibling, true );

            // the special directory stubs
            CORE::TSpecialDirSet specialDirs;
            specialDirs.insert( CORE::SPECIALDIR_HOME_DIR );
            CORE::CString path;
            ASSERT_TRUE( vfs.ListAvailableSpecialDirs( specialDirs ) && specialDirs.empty() );
            ASSERT_FALSE( vfs.TryResolveSpecialDirToVfsPath( CORE::SPECIALDIR_HOME_DIR, path ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaDirRw" ) && vfs.UnmountArchiveByName( "FsaDirRo" ) );
            CORE::DeleteDir( rwDir, true );
            CORE::DeleteDir( roDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformVfsUriAccessorTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsUriResourceAccessor: GetPartialResource delivers exactly the requested bytes from the offset, a negative count meaning up to the end" )
        try
        {
            const CORE::CString dir = MakeTestDir( "uripartial" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "data.bin" ), "0123456789" ) );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaUriPartial", true, false, "fsauripartial" ) );

            VFS::CVfsUriResourceAccessor accessor;
            const CORE::CUri uri( "vfs://fsauripartial/data.bin" );

            struct SCase { UInt64 offset; Int64 count; const char* expected; bool result; };
            const SCase cases[] =
            {
                {  0,   4, "0123", true },      // at the start
                {  3,   4, "3456", true },      // in the middle
                {  6,   4, "6789", true },      // exactly up to the end
                {  8,  50, "89"  , true },      // more requested than is left
                {  9,   1, "9"   , true },      // the last byte
                {  6,  -1, "6789", true },      // negative count: everything from the offset
                {  0,  -1, "0123456789", true },
                { 10,   5, ""    , true },      // at the end: nothing left
                { 50,   5, ""    , true }       // past the end: nothing there, as for a file system file
            };
            for ( size_t i=0; i<sizeof(cases)/sizeof(cases[0]); ++i )
            {
                CORE::CDynamicBuffer buffer;
                CORE::CDynamicBufferAccess destination( buffer );
                ASSERT_TRUE( cases[ i ].result == accessor.GetPartialResource( uri, cases[ i ].offset, cases[ i ].count, destination ) );
                const UInt32 expectedLen = (UInt32) strlen( cases[ i ].expected );
                ASSERT_TRUE( expectedLen == buffer.GetDataSize() );
                ASSERT_TRUE( expectedLen == buffer.GetDataSize() && ( 0 == expectedLen || 0 == memcmp( buffer.GetConstBufferPtr(), cases[ i ].expected, expectedLen ) ) );
            }

            // the same request gives the same bytes as the file system accessor does for the file itself
            CORE::CDynamicBuffer fsBuffer;
            CORE::CDynamicBufferAccess fsDestination( fsBuffer );
            CORE::CFileSystemUriResourceAccessor fsAccessor;
            ASSERT_TRUE( fsAccessor.GetPartialResource( CORE::CUri( "file://" + CORE::CombinePath( dir, "data.bin" ) ), 3, 4, fsDestination ) );
            ASSERT_TRUE( 4 == fsBuffer.GetDataSize() && 0 == memcmp( fsBuffer.GetConstBufferPtr(), "3456", 4 ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaUriPartial" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsUriResourceAccessor: UpdatePartialResource overwrites exactly the given range at the offset" )
        try
        {
            const CORE::CString dir = MakeTestDir( "uriupdate" );
            const CORE::CString filePath = CORE::CombinePath( dir, "data.bin" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( filePath, "0123456789" ) );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaUriUpdate", true, false, "fsauriupdate" ) );

            VFS::CVfsUriResourceAccessor accessor;
            const CORE::CUri uri( "vfs://fsauriupdate/data.bin" );

            CORE::CDynamicBuffer source;
            source.CopyFrom( 6, "abcdef" );
            CORE::CDynamicBufferAccess sourceAccess( source );
            ASSERT_TRUE( accessor.UpdatePartialResource( uri, 2, 3, sourceAccess ) );

            CORE::CString content;
            ASSERT_TRUE( CORE::LoadTextFileAsString( filePath, content ) );
            ASSERT_TRUE( "01abc56789" == content );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaUriUpdate" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsUriResourceAccessor: GetResourceAccess hands the caller an access object that reads the file" )
        try
        {
            const CORE::CString dir = MakeTestDir( "uriaccess" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "data.bin" ), "0123456789" ) );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaUriAccess", true, false, "fsauriaccess" ) );

            VFS::CVfsUriResourceAccessor accessor;
            CORE::IOAccessPtr access;
            ASSERT_TRUE( accessor.GetResourceAccess( CORE::CUri( "vfs://fsauriaccess/data.bin" ), access, CORE::CUriResourceAccessor::URI_RESOURCEACCESS_MODE_READ ) );
            ASSERT_FALSE( access.IsNULL() );
            char buffer[ 16 ] = { 0 };
            ASSERT_TRUE( !access.IsNULL() && 10 == access->Read( buffer, 1, 16 ) );
            ASSERT_TRUE( 0 == memcmp( buffer, "0123456789", 10 ) );
            access.Unlink();

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaUriAccess" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformVfsFileSystemAccessTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: The VFS as a file system: listing with mounts merged, operations, read-only places" )
        try
        {
            const CORE::CString rwDir = MakeTestDir( "fsarw" );
            const CORE::CString roDir = MakeTestDir( "fsaro" );
            const CORE::CString overlayDir = MakeTestDir( "fsaoverlay" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rwDir, "same.txt" ), "first" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( overlayDir, "same.txt" ), "second" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( overlayDir, "extra.txt" ), "extra" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( roDir, "locked.txt" ), "locked" ) );
            ASSERT_TRUE( vfs.AddRoot( rwDir, "FsaRw", true, false, "fsa/rw" ) );
            ASSERT_TRUE( vfs.AddRoot( overlayDir, "FsaOverlay", false, false, "fsa/rw" ) );
            ASSERT_TRUE( vfs.AddRoot( roDir, "FsaRo", false, false, "fsa/ro" ) );

            CORE::TFileSystemAccessPtr access = ( GUCEF_NEW VFS::CVfsFileSystemAccess() )->CreateSharedPtr();
            ASSERT_TRUE( "/" == access->GetRootPath() && VFS::CVfsFileSystemAccess::DefaultDisplayName == access->GetDisplayName() );
            ASSERT_TRUE( "/a/b" == VFS::CVfsFileSystemAccess::ConformPath( "a\\b/" ) && "/" == VFS::CVfsFileSystemAccess::ConformPath( "" ) );

            // the root and "/fsa" exist because of the mounts below them
            CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetEntryType( "/fsa", type ) && CORE::FILESYSTEMENTRYTYPE_DIRECTORY == type );
            CORE::TFileSystemIteratorPtr iterator;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetFileSystemIterator( "/", iterator ) );
            ASSERT_FALSE( iterator.IsNULL() );
            ASSERT_TRUE( Contains( ListNames( *iterator, "/" ), "fsa/" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetFileSystemIterator( "/fsa", iterator ) );
            CORE::CString::StringVector names = ListNames( *iterator, "/fsa" );
            ASSERT_TRUE( Contains( names, "rw/" ) && Contains( names, "ro/" ) && 2 == names.size() );

            // two archives on one mount point: merged, each name once
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetFileSystemIterator( "/fsa/rw/", iterator ) );
            names = ListNames( *iterator, "/fsa/rw" );
            ASSERT_TRUE( 2 == names.size() && Contains( names, "same.txt" ) && Contains( names, "extra.txt" ) );
            ASSERT_TRUE( iterator->FindFirst( "/fsa/rw" ) );
            while ( "extra.txt" != iterator->GetResourceName() && iterator->FindNext() ) {}
            CORE::CResourceMetaData metaData;
            ASSERT_TRUE( "/fsa/rw/extra.txt" == iterator->GetResourcePath() && iterator->TryReadMetaData( metaData ) && 5 == metaData.resourceSizeInBytes );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access->TryGetFileSystemIterator( "/fsa/none", iterator ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_A_DIRECTORY == access->TryGetFileSystemIterator( "/fsa/rw/same.txt", iterator ) );

            // writing where a writeable mount is, refused where only read-only ones are
            ASSERT_TRUE( access->IsWriteable( "/fsa/rw" ) && !access->IsWriteable( "/fsa/ro" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryCreateDirectory( "/fsa/rw/new", false ) && CORE::DirExists( CORE::CombinePath( rwDir, "new" ) ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ALREADY_EXISTS == access->TryCreateDirectory( "/fsa/rw/new", false ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_PARENT_NOT_FOUND == access->TryCreateDirectory( "/fsa/rw/p/q", false ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryCreateDirectory( "/fsa/rw/p/q", true ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_READ_ONLY == access->TryCreateDirectory( "/fsa/ro/new", false ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_READ_ONLY == access->TryDeleteFile( "/fsa/ro/locked.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_READ_ONLY == access->TryRenameFile( "/fsa/ro/locked.txt", "open.txt" ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( roDir, "locked.txt" ) ) );

            ASSERT_TRUE( CORE::FILESYSTEMACCESS_INVALID_NAME == access->TryRenameFile( "/fsa/rw/same.txt", "a/b" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryRenameFile( "/fsa/rw/same.txt", "renamed.txt" ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rwDir, "renamed.txt" ) ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryMoveFile( "/fsa/rw/renamed.txt", "/fsa/rw/new/moved.txt", false ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rwDir, "new/moved.txt" ) ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SAME_PATH == access->TryMoveFile( "/fsa/rw/new/moved.txt", "/fsa/rw/new/moved.txt", true ) );

            CORE::CString::StringVector files;
            files.push_back( "/fsa/rw/new/moved.txt" );
            files.push_back( "/fsa/rw/none.txt" );
            CORE::IFileSystemAccess::TFileSystemAccessResultVector perFile;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_PARTIAL_SUCCESS == access->TryMoveFiles( files, "/fsa/rw/p", false, &perFile ) );
            ASSERT_TRUE( 2 == perFile.size() && CORE::FILESYSTEMACCESS_SUCCESS == perFile[ 0 ] && CORE::FILESYSTEMACCESS_NOT_FOUND == perFile[ 1 ] );

            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryMoveDirectory( "/fsa/rw/p", "/fsa/rw/p2" ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rwDir, "p2/moved.txt" ) ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_INVALID_PATH == access->TryMoveDirectory( "/fsa/rw/p2", "/fsa/rw/p2/inside" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_DIRECTORY_NOT_EMPTY == access->TryDeleteDirectory( "/fsa/rw/p2", false ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryDeleteFile( "/fsa/rw/p2/moved.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryDeleteDirectory( "/fsa/rw/p2", true ) && !CORE::DirExists( CORE::CombinePath( rwDir, "p2" ) ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access->TryDeleteDirectory( "/fsa/rw/p2", true ) );

            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetMetaData( "/fsa/ro/locked.txt", metaData ) && 6 == metaData.resourceSizeInBytes );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access->TryGetMetaData( "/fsa/ro/none.txt", metaData ) );

            // the VFS has no special directories of its own
            CORE::TSpecialDirSet specialDirs;
            CORE::CString path;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->ListAvailableSpecialDirs( specialDirs ) && specialDirs.empty() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == access->TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, path ) );

            // async through the default of the interface: the listing is read on a pool thread
            CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access->TryGetFileSystemIteratorAsync( "/fsa/rw", future ) );
            future.Await( 10000 );
            CORE::TFileSystemAccessResult result = CORE::FILESYSTEMACCESS_TIMEOUT;
            ASSERT_TRUE( CORE::IFileSystemAccess::TryGetAsyncResult( future, result ) && CORE::FILESYSTEMACCESS_SUCCESS == result );
            ASSERT_TRUE( CORE::IFileSystemAccess::TryGetAsyncIterator( future, iterator ) && Contains( ListNames( *iterator, "/fsa/rw" ), "new/" ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaRw" ) && vfs.UnmountArchiveByName( "FsaOverlay" ) && vfs.UnmountArchiveByName( "FsaRo" ) );
            CORE::DeleteDir( rwDir, true );
            CORE::DeleteDir( roDir, true );
            CORE::DeleteDir( overlayDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The content of a file read through the VFS as text, empty when it cannot be read */
CORE::CString
ReadVfsText( VFS::CVFS& vfs, const CORE::CString& path )
{
    CORE::CDynamicBuffer content;
    if ( !vfs.LoadFile( content, path, "rb" ) || 0 == content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** The content of an open VFS file from its start, as text */
CORE::CString
ReadHandleText( VFS::TBasicVfsResourcePtr& file )
{
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return CORE::CString::Empty;
    CORE::IOAccessPtr access = file->GetAccess();
    access->Setpos( 0 );
    CORE::CDynamicBuffer content;
    content.Append( *access );
    if ( 0 == content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

void
PerformFolderArchiveChangeTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: A small file rewritten outside the VFS with the same size reads back the new content" )
        try
        {
            const CORE::CString dir = MakeTestDir( "samesizerewrite" );
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaSameSizeRewrite", true, false, "fsasamesize" ) );
            const CORE::CString path = CORE::CombinePath( dir, "licence.txt" );

            ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "first" ) );
            ASSERT_TRUE( "first" == ReadVfsText( vfs, "fsasamesize/licence.txt" ) );
            ASSERT_TRUE( "first" == ReadVfsText( vfs, "fsasamesize/licence.txt" ) );   // an unchanged file reads the same again

            // no handle is open: the next read sees the new bytes at once
            ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "other" ) );
            ASSERT_TRUE( "other" == ReadVfsText( vfs, "fsasamesize/licence.txt" ) );

            // a handle stays open on the old content: a later read sees the new bytes, the open handle keeps its own
            VFS::TBasicVfsResourcePtr held = vfs.GetFile( "fsasamesize/licence.txt", "rb", false );
            ASSERT_TRUE( "other" == ReadHandleText( held ) );
            MT::ThreadDelay( 50 );     // past the granularity of the modification time of the file system
            ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "third" ) );
            ASSERT_TRUE( "third" == ReadVfsText( vfs, "fsasamesize/licence.txt" ) );
            ASSERT_TRUE( "other" == ReadHandleText( held ) );
            held.Unlink();

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaSameSizeRewrite" ) );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: CopyFile copies between two folder archives, the source in a read-only mount" )
        try
        {
            const CORE::CString srcDir = MakeTestDir( "copysrc" );
            const CORE::CString dstDir = MakeTestDir( "copydst" );
            ASSERT_TRUE( vfs.AddRoot( srcDir, "FsaCopySrc", false, false, "fsacopysrc" ) );
            ASSERT_TRUE( vfs.AddRoot( dstDir, "FsaCopyDst", true, false, "fsacopydst" ) );

            // a small file, loaded in memory, and one larger than the memory load size of the VFS
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( srcDir, "small.txt" ), "small file" ) );
            CORE::CString large;
            for ( UInt32 i=0; i<600; ++i )
                large += "0123456789";
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( srcDir, "large.txt" ), large ) );

            ASSERT_TRUE( vfs.CopyFile( "fsacopysrc/small.txt", "fsacopydst/sub/small.txt", false ) );
            ASSERT_TRUE( "small file" == ReadVfsText( vfs, "fsacopydst/sub/small.txt" ) );
            ASSERT_TRUE( vfs.CopyFile( "fsacopysrc/large.txt", "fsacopydst/large.txt", false ) );
            ASSERT_TRUE( large == ReadVfsText( vfs, "fsacopydst/large.txt" ) );
            ASSERT_TRUE( "small file" == ReadVfsText( vfs, "fsacopysrc/small.txt" ) );     // the source stays
            ASSERT_TRUE( vfs.CopyFileContent( "fsacopysrc/large.txt", "fsacopydst/content.txt", true ) );
            ASSERT_TRUE( large == ReadVfsText( vfs, "fsacopydst/content.txt" ) );

            // overwrite replaces the copy, without it an existing copy stays
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( srcDir, "small.txt" ), "changed source" ) );
            ASSERT_FALSE( vfs.CopyFile( "fsacopysrc/small.txt", "fsacopydst/sub/small.txt", false ) );
            ASSERT_TRUE( "small file" == ReadVfsText( vfs, "fsacopydst/sub/small.txt" ) );
            ASSERT_TRUE( vfs.CopyFile( "fsacopysrc/small.txt", "fsacopydst/sub/small.txt", true ) );
            ASSERT_TRUE( "changed source" == ReadVfsText( vfs, "fsacopydst/sub/small.txt" ) );

            // a read-only mount does not take a copy
            ASSERT_FALSE( vfs.CopyFile( "fsacopydst/large.txt", "fsacopysrc/copied.txt", true ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( srcDir, "copied.txt" ) ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaCopySrc" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaCopyDst" ) );
            CORE::DeleteDir( srcDir, true );
            CORE::DeleteDir( dstDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    const bool zipAvailable = !vfs.CreateArchiveWriter( "zip" ).IsNULL() || TestArchiveUtils::LoadVfsPlugin( "vfspluginZIP" );

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: CopyFile copies from a zip archive to a folder archive" )
        GUCEF_TESTFW_SKIP_IF( !zipAvailable || vfs.CreateArchiveWriter( "zip" ).IsNULL(), "vfspluginZIP is not available" );
        try
        {
            const CORE::CString zipDir = MakeTestDir( "copyzip" );
            const CORE::CString dstDir = MakeTestDir( "copyzipdst" );
            const CORE::CString zipPath = CORE::CombinePath( zipDir, "pack.zip" );
            CORE::CString text = "a file in a zip archive";
            CORE::CDynamicBuffer textContent;
            textContent.CopyFrom( text.Length(), text.C_String() );
            {
                CORE::CFileAccess output( zipPath, "wb" );
                VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "zip" );
                ASSERT_TRUE( output.IsValid() && !writer.IsNULL() );
                if ( output.IsValid() && !writer.IsNULL() )
                {
                    ASSERT_TRUE( writer->Open( output ) );
                    CORE::CDynamicBufferAccess textAccess( textContent );
                    VFS::CArchiveWriterEntrySettings deflated;
                    deflated.compression = VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE;
                    ASSERT_TRUE( writer->AddFile( "textures/readme.txt", textAccess, deflated ) );
                    ASSERT_TRUE( writer->Close() );
                }
            }
            ASSERT_TRUE( vfs.AddRoot( zipDir, "FsaCopyZipDir", false, false, "fsacopyzipdir" ) );
            ASSERT_TRUE( vfs.MountArchive( "FsaCopyZip", "fsacopyzipdir/pack.zip", "zip", "fsacopyzip", false, false ) );
            ASSERT_TRUE( vfs.AddRoot( dstDir, "FsaCopyZipDst", true, false, "fsacopyzipdst" ) );

            ASSERT_TRUE( vfs.CopyFile( "fsacopyzip/textures/readme.txt", "fsacopyzipdst/readme.txt", false ) );
            ASSERT_TRUE( text == ReadVfsText( vfs, "fsacopyzipdst/readme.txt" ) );
            ASSERT_TRUE( vfs.CopyFile( "fsacopyzip/textures/readme.txt", "fsacopyzipdst/readme.txt", true ) );
            ASSERT_TRUE( text == ReadVfsText( vfs, "fsacopyzipdst/readme.txt" ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaCopyZip" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaCopyZipDir" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaCopyZipDst" ) );
            CORE::DeleteDir( zipDir, true );
            CORE::DeleteDir( dstDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformArchiveExtensionTests( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: Archive types declare their file extensions, only loaded types are offered, the first declaration wins" )
        try
        {
            if ( vfs.CreateArchiveWriter( "zip" ).IsNULL() )
                TestArchiveUtils::LoadVfsPlugin( "vfspluginZIP" );

            CORE::CString::StringSet extensions;
            vfs.GetArchiveFileExtensions( extensions );
            ASSERT_TRUE( extensions.find( "zip" ) != extensions.end() && extensions.find( "pk3" ) != extensions.end() );
            ASSERT_TRUE( extensions.find( "filesystem" ) == extensions.end() );        // not a file

            CORE::CString type;
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "/somewhere/Data.ZIP", type ) && "zip" == type );
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "c:\\games\\mod.pk3", type ) && "pk3" == type );
            ASSERT_FALSE( vfs.TryGetArchiveTypeForFile( "/somewhere/notes.txt", type ) );
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "x.filesystem", type ) && VFS::CVFS::FileSystemArchiveTypeName == type );   // named like the type

            // a type whose factory is not registered is not offered
            vfs.SetArchiveTypeFileExtensions( "fsanosuchtype", CORE::CString( ".NSX" ).ParseUniqueElements( ';', false ) );
            vfs.GetArchiveFileExtensions( extensions );
            ASSERT_TRUE( extensions.find( "nsx" ) == extensions.end() );
            ASSERT_FALSE( vfs.TryGetArchiveTypeForFile( "a.nsx", type ) );

            // when two types claim an extension the one that declared it first wins
            vfs.SetArchiveTypeFileExtensions( VFS::CVFS::FileSystemArchiveTypeName, CORE::CString( "zip;fsx" ).ParseUniqueElements( ';', false ) );
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "a.zip", type ) && "zip" == type );
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "a.fsx", type ) && VFS::CVFS::FileSystemArchiveTypeName == type );
            vfs.SetArchiveTypeFileExtensions( VFS::CVFS::FileSystemArchiveTypeName, CORE::CString::StringSet() );
            ASSERT_FALSE( vfs.TryGetArchiveTypeForFile( "a.fsx", type ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: Sub archives are mounted by their extension, from their own file, and go with their archive" )
        try
        {
            if ( vfs.CreateArchiveWriter( "zip" ).IsNULL() )
                TestArchiveUtils::LoadVfsPlugin( "vfspluginZIP" );
            const CORE::CString dir = MakeTestDir( "automount" );
            const CORE::CString zipPath = CORE::CombinePath( dir, "inner.zip" );
            {
                CORE::CFileAccess output( zipPath, "wb" );
                VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "zip" );
                ASSERT_TRUE( !writer.IsNULL() && output.IsValid() );
                if ( !writer.IsNULL() && output.IsValid() )
                {
                    CORE::CDynamicBuffer content;
                    content.CopyFrom( 5, "hello" );
                    CORE::CDynamicBufferAccess contentAccess( content );
                    ASSERT_TRUE( writer->Open( output ) && writer->AddFile( "hello.txt", contentAccess, VFS::CArchiveWriterEntrySettings() ) && writer->Close() );
                }
            }
            ASSERT_TRUE( vfs.AddRoot( dir, "FsaAutoMount", false, true, "fsaauto" ) );
            VFS::CVFS::TStringSet mounts;
            vfs.GetMountedArchiveList( "/", CORE::CString::Empty, true, mounts );
            CORE::CString innerMount;
            VFS::CVFS::TStringSet::const_iterator i = mounts.begin();
            while ( i != mounts.end() )
            {
                if ( (*i).HasSubstr( "inner.zip" ) >= 0 )
                    innerMount = (*i);
                ++i;
            }
            ASSERT_FALSE( innerMount.IsNULLOrEmpty() );
            if ( !innerMount.IsNULLOrEmpty() )
                ASSERT_TRUE( vfs.FileExists( CORE::CombinePath( innerMount, "hello.txt" ) ) );
            // unmounting the archive unmounts the sub archives it mounted
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaAutoMount" ) );
            mounts.clear();
            vfs.GetMountedArchiveList( "/", CORE::CString::Empty, true, mounts );
            ASSERT_TRUE( mounts.find( innerMount ) == mounts.end() );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The ways a file gets into a mounted directory after the mount was read from */
enum ELateWriter
{
    LATEWRITER_STORE_AS_FILE,
    LATEWRITER_STORE_ATOMICALLY,
    LATEWRITER_VFS_HANDLE,
    LATEWRITER_DISK,
    LATEWRITER_COUNT
};

/*-------------------------------------------------------------------------*/

/** Writes 'text' as the new file 'relPath' of the directory 'dir' that is mounted at 'mount' */
bool
WriteLateFile( VFS::CVFS& vfs, ELateWriter writer, const CORE::CString& dir, const CORE::CString& mount, const CORE::CString& relPath, const CORE::CString& text )
{
    const CORE::CString vfsPath = mount + relPath;
    const CORE::CString diskPath = CORE::CombinePath( dir, relPath );
    CORE::CDynamicBuffer content;
    content.CopyFrom( text.ByteSize() - 1, text.C_String() );

    switch ( writer )
    {
        case LATEWRITER_STORE_AS_FILE: return vfs.StoreAsFile( vfsPath, content, 0, true );
        case LATEWRITER_STORE_ATOMICALLY: return vfs.StoreAsFileAtomically( vfsPath, content, true );
        case LATEWRITER_VFS_HANDLE:
        {
            VFS::TBasicVfsResourcePtr file = vfs.GetFile( vfsPath, "wb", true );
            if ( file.IsNULL() || file->GetAccess().IsNULL() )
                return false;
            return content.GetDataSize() == file->GetAccess()->Write( content.GetConstBufferPtr(), 1, content.GetDataSize() );
        }
        case LATEWRITER_DISK:
            return CORE::CreateDirs( CORE::StripFilename( diskPath ) ) && CORE::WriteStringAsTextFile( diskPath, text );
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
AwaitCall( CORE::CFutureResult future )
{
    if ( future.HasNoFuture() && !future.IsReady() )
        return false;
    future.Await( 30000 );
    return future.IsReady();
}

/*-------------------------------------------------------------------------*/

/** The access paths of loaders that do not find the file, as a text; empty when all of them find it with the content 'text' */
CORE::CString
AccessPathsThatMiss( VFS::CVFS& vfs, const CORE::CString& vfsPath, const CORE::CString& text )
{
    CORE::CString missed;
    const CORE::UInt64 size = text.ByteSize() - 1;

    if ( !vfs.FileExists( vfsPath ) )
        missed += "FileExists ";

    {
        VFS::TBasicVfsResourcePtr file = vfs.GetFile( vfsPath, "rb", false );
        if ( text != ReadHandleText( file ) )
            missed += "GetFile ";
    }

    if ( text != ReadVfsText( vfs, vfsPath ) )
        missed += "LoadFile ";

    if ( size != vfs.GetFileSize( vfsPath ) )
        missed += "GetFileSize ";

    CORE::CResourceMetaData metaData;
    if ( !vfs.GetFileMetaData( vfsPath, metaData ) )
        missed += "GetFileMetaData ";

    CORE::CString actualPath;
    if ( !vfs.GetActualFilePath( vfsPath, actualPath ) )
        missed += "GetActualFilePath ";

    const CORE::CString name = vfsPath.CutChars( (CORE::UInt32) vfsPath.HasChar( '/', false ) + 1, true );
    VFS::CVFS::TStringVector names;
    vfs.GetFileList( names, vfsPath.CutChars( name.Length(), false ), false, false, CORE::CString::EmptyStringSet );
    if ( !Contains( names, name ) )
        missed += "GetFileList ";

    VFS::CVfsAsyncResultPtr opened;
    if ( !AwaitCall( vfs.GetFileAsync( vfsPath, opened ) ) || !opened->result.IsSuccess() || text != ReadHandleText( opened->resource ) )
        missed += "GetFileAsync ";

    VFS::CVfsAsyncResultPtr range;
    if ( !AwaitCall( vfs.ReadFileRangeAsync( vfsPath, 0, (CORE::UInt32) size, range ) ) || !range->result.IsSuccess() || size != range->data.GetDataSize() )
        missed += "ReadFileRangeAsync ";

    VFS::CVfsAsyncResultPtr described;
    if ( !AwaitCall( vfs.GetFileMetaDataAsync( vfsPath, described ) ) || !described->exists )
        missed += "GetFileMetaDataAsync ";

    return missed;
}

/*-------------------------------------------------------------------------*/

/** Whether every access path says that the file is not there: a lookup that fails must not be remembered */
bool
IsAbsent( VFS::CVFS& vfs, const CORE::CString& vfsPath )
{
    CORE::CResourceMetaData metaData;
    CORE::CDynamicBuffer content;
    VFS::CVfsAsyncResultPtr opened;
    return !vfs.FileExists( vfsPath ) &&
           vfs.GetFile( vfsPath, "rb", false ).IsNULL() &&
           !vfs.LoadFile( content, vfsPath, "rb" ) &&
           AwaitCall( vfs.GetFileAsync( vfsPath, opened ) ) && opened->resource.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
PerformLateFileTests( bool zipAvailable )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_LONG_TESTCASE( "VfsFileSystemAccess: A file written into a mounted directory after the mount was read from is found by every way of loading, whatever the mount options" )
        try
        {
            // plain, sub archives mounted automatically, those recursively, and mounted at the root of the VFS
            const char* const mountPoints[] = { "fsalate", "fsalateauto", "fsalaterec", "" };
            const char* const lateNames[] = { "late.bin", "late.animgraph.json", "newdir/late.bin", "new.dir/late.bin", "folder.zip/late.bin" };
            const CORE::UInt32 lateNameCount = sizeof( lateNames ) / sizeof( lateNames[ 0 ] );

            for ( CORE::UInt32 option=0; option<4; ++option )
            {
                const CORE::CString archiveName = "FsaLate" + CORE::ToString( option );
                const CORE::CString mount = 0 == *mountPoints[ option ] ? CORE::CString( "/" ) : CORE::CString( "/" ) + mountPoints[ option ] + "/";

                for ( CORE::UInt32 writer=0; writer<LATEWRITER_COUNT; ++writer )
                {
                    const CORE::CString dir = MakeTestDir( "latefiles" );
                    ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "fsalate_first.dat" ), "first" ) );

                    VFS::CArchiveSettings settings;
                    settings.SetArchiveName( archiveName );
                    settings.SetActualArchivePath( dir );
                    settings.SetArchiveType( VFS::CVFS::FileSystemArchiveTypeName );
                    settings.SetMountPath( mountPoints[ option ] );
                    settings.SetWriteableRequested( true );
                    settings.SetAutoMountSubArchives( 1 == option || 2 == option );
                    settings.SetAutoMountSubArchivesIsRecursive( 2 == option );
                    ASSERT_TRUE( vfs.MountArchive( settings ) );

                    // the first read from the mount; the handle stays open, so that the memory of the file stays cached
                    VFS::TBasicVfsResourcePtr first = vfs.GetFile( mount + "fsalate_first.dat", "rb", false );
                    ASSERT_TRUE( "first" == ReadHandleText( first ) );

                    for ( CORE::UInt32 n=0; n<lateNameCount; ++n )
                    {
                        const CORE::CString vfsPath = mount + lateNames[ n ];
                        const CORE::CString text = CORE::CString( "written late: " ) + lateNames[ n ];
                        ASSERT_TRUE( IsAbsent( vfs, vfsPath ) );
                        ASSERT_TRUE( WriteLateFile( vfs, (ELateWriter) writer, dir, mount, lateNames[ n ], text ) );
                        const CORE::CString missed = AccessPathsThatMiss( vfs, vfsPath, text );
                        if ( !missed.IsNULLOrEmpty() )
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Late file \"" << vfsPath << "\" of writer " << writer << " is missed by: " << missed );
                        ASSERT_TRUE( missed.IsNULLOrEmpty() );
                    }

                    first.Unlink();
                    ASSERT_TRUE( vfs.UnmountArchiveByName( archiveName ) );
                    CORE::DeleteDir( dir, true );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VfsFileSystemAccess: An archive written into a mounted directory after the mount was read from is opened on the way of a path through it" )
        GUCEF_TESTFW_SKIP_IF( !zipAvailable || vfs.CreateArchiveWriter( "zip" ).IsNULL(), "vfspluginZIP is not available" );
        try
        {
            for ( CORE::UInt32 option=0; option<2; ++option )
            {
                const CORE::CString dir = MakeTestDir( "latearchive" );
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "first.dat" ), "first" ) );
                ASSERT_TRUE( vfs.AddRoot( dir, "FsaLateArchive", true, 1 == option, "fsalatearchive" ) );
                ASSERT_TRUE( "first" == ReadVfsText( vfs, "fsalatearchive/first.dat" ) );

                const CORE::CString entry = "fsalatearchive/late" + CORE::ToString( option ) + ".zip/textures/readme.txt";
                ASSERT_TRUE( IsAbsent( vfs, entry ) );
                {
                    CORE::CFileAccess output( CORE::CombinePath( dir, "late" + CORE::ToString( option ) + ".zip" ), "wb" );
                    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "zip" );
                    CORE::CDynamicBuffer content;
                    content.CopyFrom( 5, "hello" );
                    CORE::CDynamicBufferAccess contentAccess( content );
                    ASSERT_TRUE( writer->Open( output ) && writer->AddFile( "textures/readme.txt", contentAccess, VFS::CArchiveWriterEntrySettings() ) && writer->Close() );
                }

                // auto mounting looks at the directory when it is mounted, a later archive is opened on demand
                ASSERT_TRUE( vfs.FileExists( entry ) );
                ASSERT_TRUE( "hello" == ReadVfsText( vfs, entry ) );
                VFS::CVfsAsyncResultPtr opened;
                ASSERT_TRUE( AwaitCall( vfs.GetFileAsync( entry, opened ) ) );
                ASSERT_TRUE( opened->result.IsSuccess() && "hello" == ReadHandleText( opened->resource ) );
                opened = VFS::CVfsAsyncResultPtr();

                ASSERT_TRUE( vfs.UnmountArchiveByName( "FsaLateArchive" ) );
                CORE::DeleteDir( dir, true );
            }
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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFileSystemAccessTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING VfsFileSystemAccess TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "VfsFileSystemAccess" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    PerformVfsFixesTests();
    PerformVfsDirectoryTests();
    PerformVfsUriAccessorTests();
    PerformVfsFileSystemAccessTests();
    PerformArchiveExtensionTests();
    PerformFolderArchiveChangeTests();
    PerformLateFileTests( !vfs.CreateArchiveWriter( "zip" ).IsNULL() || TestArchiveUtils::LoadVfsPlugin( "vfspluginZIP" ) );
}

/*-------------------------------------------------------------------------*/
