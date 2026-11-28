/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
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

#include "gucef_essentials.h"

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #include <unistd.h>
  #define GUCEF_VFS_TESTAPP_CAN_SYMLINK 1
#endif

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFileSystemSymlinks.h"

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

#ifdef GUCEF_VFS_TESTAPP_CAN_SYMLINK

static bool
Contains( const VFS::CVFS::TStringVector& list, const CORE::CString& part )
{
    for ( size_t i = 0; i < list.size(); ++i )
        if ( 0 <= list[ i ].HasSubstr( part, true ) )
            return true;
    return false;
}

static bool
WriteText( const CORE::CString& path, const char* text )
{
    CORE::CFileAccess file( path, "wb" );
    return file.Opened() && strlen( text ) == file.Write( text, 1, (UInt32) strlen( text ) );
}

#endif

void
PerformFileSystemSymlinksTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING VfsFileSystemSymlinks TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "VfsFileSystemSymlinks" );

    #ifdef GUCEF_VFS_TESTAPP_CAN_SYMLINK

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString root = CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_Symlinks" );

    GUCEF_TESTFW_TESTCASE( "FileSystemSymlinks: a recursive listing does not enter directories that are links, and ends also when it is told to follow them" )
        try
        {
            // a tree with a link back to its parent, a link to a directory that is no loop, and a link to a file
            CORE::DeleteDir( root, true );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( root, "a" ) ) );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( root, "real" ) ) );
            ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( root, "a" ), "f.txt" ), "hi" ) );
            ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( root, "real" ), "g.txt" ), "there" ) );
            ASSERT_TRUE( 0 == symlink( "..", CORE::CombinePath( CORE::CombinePath( root, "a" ), "loop" ).C_String() ) );
            ASSERT_TRUE( 0 == symlink( "real", CORE::CombinePath( root, "linkdir" ).C_String() ) );
            ASSERT_TRUE( 0 == symlink( "real/g.txt", CORE::CombinePath( root, "filelink" ).C_String() ) );

            // by default: nothing is listed twice and nothing goes around
            {
                VFS::CArchiveSettings settings;
                settings.SetArchiveName( "gpsl" );
                settings.SetArchivePath( "unused" );
                settings.SetActualArchivePath( root );
                settings.SetArchiveType( "FileSystem" );
                settings.SetMountPath( "gpsl" );
                ASSERT_TRUE( vfs.MountArchive( settings ) );

                VFS::CVFS::TStringVector files, dirs;
                vfs.GetFileList( files, "gpsl", true, true, CORE::CString::EmptyStringSet );
                vfs.GetDirList( dirs, "gpsl", true, true, CORE::CString::EmptyStringSet );
                ASSERT_TRUE( Contains( files, "a/f.txt" ) );
                ASSERT_TRUE( Contains( files, "real/g.txt" ) );
                ASSERT_TRUE( Contains( files, "filelink" ) );               // a link to a file is a file
                ASSERT_FALSE( Contains( files, "loop/" ) );
                ASSERT_FALSE( Contains( files, "linkdir/g.txt" ) );         // the same files are not a second subtree
                ASSERT_TRUE( files.size() <= 4 );
                ASSERT_TRUE( Contains( dirs, "a/" ) );                      // the links are directories, they are just not entered
                ASSERT_TRUE( Contains( dirs, "linkdir/" ) );
                ASSERT_TRUE( Contains( dirs, "a/loop/" ) );
                ASSERT_TRUE( dirs.size() <= 5 );
                ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsl" ) );
            }

            // when told to follow links the listing enters them, and ends at the depth limit
            {
                VFS::CArchiveSettings settings;
                settings.SetArchiveName( "gpsl" );
                settings.SetArchivePath( "unused" );
                settings.SetActualArchivePath( root );
                settings.SetArchiveType( "FileSystem" );
                settings.SetMountPath( "gpsl" );
                settings.GetArchiveSpecificSettings().Set( "followSymlinks", CORE::CVariant( "true" ) );
                ASSERT_TRUE( vfs.MountArchive( settings ) );

                VFS::CVFS::TStringVector files;
                vfs.GetFileList( files, "gpsl", true, true, CORE::CString::EmptyStringSet );
                ASSERT_TRUE( Contains( files, "linkdir/g.txt" ) );
                ASSERT_TRUE( Contains( files, "a/loop/a/f.txt" ) );
                ASSERT_TRUE( files.size() < 5000 );
                ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsl" ) );
            }
            CORE::DeleteDir( root, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FileSystemSymlinks: a link to a directory is removed through the VFS without touching its target, and a link is moved as a link" )
        try
        {
            const CORE::CString linkRoot = CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SymlinkRemoval" );
            CORE::DeleteDir( linkRoot, true );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( linkRoot, "real/sub" ) ) );
            ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ), "keep" ) );
            ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( linkRoot, "real/sub" ), "deep.txt" ), "deep" ) );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( linkRoot, "other" ) ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ), "real", true ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( linkRoot, "linkfile" ), "real/keep.txt", false ) );

            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "gpsr" );
            settings.SetArchivePath( "unused" );
            settings.SetActualArchivePath( linkRoot );
            settings.SetArchiveType( "FileSystem" );
            settings.SetMountPath( "gpsr" );
            settings.SetWriteableRequested( true );
            ASSERT_TRUE( vfs.MountArchive( settings ) );

            // what is not a link is not removed by this call
            ASSERT_FALSE( vfs.DeleteLink( "gpsr/real" ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ) ) );
            ASSERT_FALSE( vfs.DeleteLink( "gpsr/nosuch" ) );
            ASSERT_FALSE( vfs.DeleteLink( "nosuchmount/linkdir" ) );

            // a link with a relative target is moved to another directory: it is moved, and there it points elsewhere
            ASSERT_TRUE( vfs.MoveDir( "gpsr/linkdir", "gpsr/other/movedlink" ) );
            ASSERT_TRUE( CORE::IsSymbolicLink( CORE::CombinePath( CORE::CombinePath( linkRoot, "other" ), "movedlink" ) ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ) ) );

            // the link is removed, the directory it points to stays whole
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ), "real", true ) );
            ASSERT_TRUE( vfs.DeleteLink( "gpsr/linkdir" ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real/sub" ), "deep.txt" ) ) );

            // a link to a file, and the dangling link that the move made
            ASSERT_TRUE( vfs.DeleteLink( "gpsr/linkfile" ) );
            ASSERT_TRUE( vfs.DeleteLink( "gpsr/other/movedlink" ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ) ) );

            // DeleteDir of the path of a link is the same: only the link
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ), "real", true ) );
            ASSERT_TRUE( vfs.DeleteDir( "gpsr/linkdir", true ) );
            ASSERT_FALSE( CORE::IsSymbolicLink( CORE::CombinePath( linkRoot, "linkdir" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( linkRoot, "real" ), "keep.txt" ) ) );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsr" ) );
            CORE::DeleteDir( linkRoot, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #else

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsFileSystemSymlinks: symbolic links are not made on this platform by the tests" );

    #endif
}

/*-------------------------------------------------------------------------*/
