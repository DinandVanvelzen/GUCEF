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

#include <stdio.h>
#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestArchiveUtils.h"
#include "TestVpArchive.h"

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
using namespace TestArchiveUtils;

/*-------------------------------------------------------------------------*/

namespace {

/** One member of the VP archive built here: a file with content, a directory (no content) or the entry that leaves a directory */
struct SVpMember
{
    const char* name;
    const char* content;    /**< NULL for a directory */
};

static void
AppendU32( CORE::CDynamicBuffer& buffer, UInt32 value )
{
    buffer.Append( &value, 4, true );
}

/** The bytes of a VP archive: the header, the data of the files, then the index. ".." as a name leaves the directory that was entered last */
static void
BuildVp( const SVpMember* members, UInt32 count, CORE::CDynamicBuffer& vp )
{
    vp.Clear( false );
    vp.Append( "VPVP", 4, true );
    AppendU32( vp, 2 );
    AppendU32( vp, 0 );     // the offset of the index, filled in below
    AppendU32( vp, count );

    GUCEF::vector< UInt32 > offsets( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( GUCEF_NULL == members[ i ].content )
            continue;
        offsets[ i ] = vp.GetDataSize();
        vp.Append( members[ i ].content, (UInt32) strlen( members[ i ].content ), true );
    }

    const UInt32 indexOffset = vp.GetDataSize();
    for ( UInt32 i=0; i<count; ++i )
    {
        const bool isDir = GUCEF_NULL == members[ i ].content;
        AppendU32( vp, offsets[ i ] );
        AppendU32( vp, isDir ? 0 : (UInt32) strlen( members[ i ].content ) );
        char name[ 32 ];
        memset( name, 0, sizeof( name ) );
        memcpy( name, members[ i ].name, strlen( members[ i ].name ) );
        vp.Append( name, 32, true );
        AppendU32( vp, 0 );
    }
    memcpy( static_cast< UInt8* >( vp.GetBufferPtr() ) + 8, &indexOffset, 4 );
}

static bool
Has( const VFS::CVFS::TStringVector& list, const char* name )
{
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == name )
            return true;
    return false;
}

/**
 *  The checks that hold for any way of listing the archive. The archive has the files alpha.txt, beta.bin and gamma.txt at its
 *  root, the directories docs and data, in docs the files readme.txt, notes.bin and more.txt, and in data the file table.bin.
 *  The list functions are given the way the VFS gives them, with the archive as the object they list.
 */
class CVpLister
{
    public:

    virtual ~CVpLister() {}
    virtual void Files( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max ) = 0;
    virtual void Dirs( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max ) = 0;
};

class CVpArchiveLister : public CVpLister
{
    public:

    CVpArchiveLister( VFS::CArchive& archive ) : m_archive( archive ) {}
    virtual void Files( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max )
    {
        m_archive.GetFileList( out, CORE::CString::Empty, location, recursive, false, filters, max );
    }
    virtual void Dirs( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max )
    {
        m_archive.GetDirList( out, CORE::CString::Empty, location, recursive, false, filters, max );
    }

    private:
    VFS::CArchive& m_archive;
};

class CVpVfsLister : public CVpLister
{
    public:

    CVpVfsLister( VFS::CVFS& vfs, const CORE::CString& mountPath ) : m_vfs( vfs ), m_mountPath( mountPath ) {}
    virtual void Files( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max )
    {
        m_vfs.GetFileList( out, m_mountPath + "/" + location, recursive, false, filters, max );
    }
    virtual void Dirs( VFS::CVFS::TStringVector& out, const CORE::CString& location, bool recursive, const CORE::CString::StringSet& filters, UInt32 max )
    {
        m_vfs.GetDirList( out, m_mountPath + "/" + location, recursive, false, filters, max );
    }

    private:
    VFS::CVFS& m_vfs;
    CORE::CString m_mountPath;
};

/** Returns true when the lists of the archive follow the filters and the limit that are asked for */
static bool
CheckFiltersAndLimit( CVpLister& lister )
{
    const UInt32 noLimit = GUCEF_UINT32MAX;
    CORE::CString::StringSet none;
    CORE::CString::StringSet txt;
    txt.insert( "*.txt" );
    CORE::CString::StringSet bin;
    bin.insert( "*.bin" );
    CORE::CString::StringSet both;
    both.insert( "*.txt" );
    both.insert( "*.bin" );
    CORE::CString::StringSet nothing;
    nothing.insert( "*.xyz" );
    CORE::CString::StringSet docsOnly;
    docsOnly.insert( "do*" );

    // no filters: the files of the root, then all of them
    VFS::CVFS::TStringVector files;
    lister.Files( files, "", false, none, noLimit );
    if ( 3 != files.size() )
        return false;
    files.clear();
    lister.Files( files, "", true, none, noLimit );
    if ( 7 != files.size() )
        return false;

    // a filter keeps the names that match it
    files.clear();
    lister.Files( files, "", false, txt, noLimit );
    if ( 2 != files.size() || !Has( files, "alpha.txt" ) || !Has( files, "gamma.txt" ) )
        return false;
    files.clear();
    lister.Files( files, "", true, bin, noLimit );
    if ( 3 != files.size() || !Has( files, "beta.bin" ) || !Has( files, "notes.bin" ) || !Has( files, "table.bin" ) )
        return false;
    files.clear();
    lister.Files( files, "docs", false, txt, noLimit );
    if ( 2 != files.size() || !Has( files, "readme.txt" ) || !Has( files, "more.txt" ) )
        return false;

    // a name has to match one of the filters
    files.clear();
    lister.Files( files, "", true, both, noLimit );
    if ( 7 != files.size() )
        return false;
    files.clear();
    lister.Files( files, "", true, nothing, noLimit );
    if ( !files.empty() )
        return false;

    // the list is not longer than the limit
    files.clear();
    lister.Files( files, "", true, none, 4 );
    if ( 4 != files.size() )
        return false;
    files.clear();
    lister.Files( files, "", true, txt, 1 );
    if ( 1 != files.size() || !( Has( files, "alpha.txt" ) || Has( files, "gamma.txt" ) || Has( files, "readme.txt" ) || Has( files, "more.txt" ) ) )
        return false;
    files.clear();
    lister.Files( files, "", true, none, 0 );
    if ( !files.empty() )
        return false;

    // the same for the directories
    VFS::CVFS::TStringVector dirs;
    lister.Dirs( dirs, "", false, none, noLimit );
    if ( 2 != dirs.size() )
        return false;
    dirs.clear();
    lister.Dirs( dirs, "", false, docsOnly, noLimit );
    if ( 1 != dirs.size() || ( !Has( dirs, "docs" ) && !Has( dirs, "docs/" ) ) )
        return false;
    dirs.clear();
    lister.Dirs( dirs, "", false, nothing, noLimit );
    if ( !dirs.empty() )
        return false;
    dirs.clear();
    lister.Dirs( dirs, "", false, none, 1 );
    if ( 1 != dirs.size() )
        return false;
    dirs.clear();
    lister.Dirs( dirs, "", false, none, 0 );
    return dirs.empty();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformVpArchiveTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING VP plugin TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "VpArchive" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool pluginLoaded = !vfs.CreateArchive( "vp" ).IsNULL() || LoadVfsPlugin( "vfspluginVP" );

    CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_VpArchive" );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "VpTempDir", false, false, "vptemp" );

    const SVpMember members[] =
    {
        { "alpha.txt", "alpha" }, { "beta.bin", "beta" }, { "gamma.txt", "gamma" },
        { "docs", GUCEF_NULL }, { "readme.txt", "readme" }, { "notes.bin", "notes" }, { "more.txt", "more" }, { "..", GUCEF_NULL },
        { "data", GUCEF_NULL }, { "table.bin", "table" }, { "..", GUCEF_NULL }
    };
    CORE::CDynamicBuffer vpBytes;
    BuildVp( members, sizeof( members ) / sizeof( members[ 0 ] ), vpBytes );

    GUCEF_TESTFW_TESTCASE( "Test: The file and directory lists of a VP archive loaded from a path follow the name filters and the limit on the entries" )
        try
        {
            ASSERT_TRUE( pluginLoaded );
            ASSERT_TRUE( vpBytes.WriteContentToFile( CORE::CombinePath( dir, "lists.vp" ), 0, true ) );
            ASSERT_TRUE( vfs.MountArchive( "vp_lists", "vptemp/lists.vp", "vp", "vp_lists", false, false ) );
            CVpVfsLister lister( vfs, "vp_lists" );
            ASSERT_TRUE( CheckFiltersAndLimit( lister ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "vp_lists" ) );
            CORE::DeleteFile( CORE::CombinePath( dir, "lists.vp" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The file and directory lists of a VP archive loaded from a stream follow the name filters and the limit on the entries" )
        try
        {
            ASSERT_TRUE( pluginLoaded );
            VFS::CVFS::TArchivePtr archive = vfs.CreateArchive( "vp" );
            ASSERT_FALSE( archive.IsNULL() );
            if ( !archive.IsNULL() )
            {
                VFS::TBasicVfsResourcePtr resource( VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( vpBytes ) ), "lists.vp", "lists.vp" ) ) );
                ASSERT_TRUE( archive->LoadArchive( "vp_lists_stream", resource, false ) );
                CVpArchiveLister lister( *archive );
                ASSERT_TRUE( CheckFiltersAndLimit( lister ) );
                archive->UnloadArchive();
                resource.Unlink();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    vfs.UnmountArchiveByName( "VpTempDir" );

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL VP plugin TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
