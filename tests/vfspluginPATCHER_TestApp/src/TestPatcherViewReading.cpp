/*
 *  vfspluginPATCHER_TestApp: tests of the release view VFS plugin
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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#include "gucefVFS_CVfsThreadPolicyScope.h"
#define GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#include "vfspluginPATCHER_CPatcherViewIndex.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "TestPatcherViewUtils.h"
#include "TestPatcherViewReading.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace PatcherViewTest;

typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewIndex TIndex;

namespace {

/** The mount of the standard repository for the reading cases: RangeFile is read by range, the other identity blobs are verified whole */
TViewSettings
ReadingSettings( const CTestRepository& repository )
{GUCEF_TRACE;

    TViewSettings settings = repository.MakePointerSettings();
    settings.verifyInMemoryMaxBytes = 512 * 1024;
    return settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
ToSet( const CORE::CString::StringVector& list )
{GUCEF_TRACE;

    CORE::CString::StringSet names;
    for ( CORE::CString::StringVector::const_iterator i = list.begin(); i != list.end(); ++i )
    {
        CORE::CString name = (*i);
        if ( name.Length() > 0 && '/' == name[ name.Length() - 1 ] )
            name = name.CutChars( 1, false );
        names.insert( name );
    }
    return names;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
MakeSet( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL, const char* f = GUCEF_NULL )
{GUCEF_TRACE;

    CORE::CString::StringSet names;
    const char* all[] = { a, b, c, d, e, f };
    for ( UInt32 i=0; i<6; ++i )
        if ( GUCEF_NULL != all[ i ] )
            names.insert( all[ i ] );
    return names;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
ListFiles( VFS::CArchive& archive, const CORE::CString& location, bool recursive )
{GUCEF_TRACE;

    CORE::CString::StringVector list;
    archive.GetFileList( list, CORE::CString::Empty, location, recursive, false );
    return ToSet( list );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
ListDirs( VFS::CArchive& archive, const CORE::CString& location, bool recursive )
{GUCEF_TRACE;

    CORE::CString::StringVector list;
    archive.GetDirList( list, CORE::CString::Empty, location, recursive, false );
    return ToSet( list );
}

/*-------------------------------------------------------------------------*/

/** Whether a range read gives the bytes of the content at the offset, cut at the end of the file */
bool
RangeMatches( VFS::CArchive& archive, const CTestRepository& repository, const CORE::CString& path, UInt64 offset, UInt32 length )
{GUCEF_TRACE;

    const CTestRepository::SFile* file = repository.FindFile( path );
    if ( GUCEF_NULL == file )
        return false;
    const UInt64 size = file->content.GetDataSize();
    CORE::CDynamicBuffer got;
    if ( !ReadArchiveRange( archive, path, offset, length, got ) )
        return false;
    const UInt64 expected = offset >= size ? 0 : ( size - offset < length ? size - offset : length );
    if ( got.GetDataSize() != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: the range " << offset << "+" << length << " of " << path << " gave " << got.GetDataSize() << " bytes, expected " << expected );
        return false;
    }
    return 0 == expected || SameBytes( file->content, (UInt32) offset, got.GetConstBufferPtr(), (UInt32) expected );
}

/*-------------------------------------------------------------------------*/

bool
AllFilesMatch( VFS::CArchive& archive, const CTestRepository& repository )
{GUCEF_TRACE;

    bool ok = true;
    for ( CTestRepository::TFileVector::const_iterator i = repository.GetFiles().begin(); i != repository.GetFiles().end(); ++i )
    {
        CORE::CDynamicBuffer content;
        if ( !ReadArchiveFile( archive, (*i).path, content ) || !SameBytes( content, (*i).content ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: the content of " << (*i).path << " is not what was published (" << content.GetDataSize() << " bytes read)" );
            ok = false;
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Waits until the background fetches of the archive are done */
bool
WaitForFetches( TViewArchive& archive, UInt32 timeoutMs )
{GUCEF_TRACE;

    VFS::CVfsFetchSchedulerPtr scheduler = archive.GetFetchScheduler();
    if ( scheduler.IsNULL() )
        return false;
    for ( UInt32 waited=0; waited<timeoutMs; waited += 5 )
    {
        if ( 0 == scheduler->GetRunningCount() && 0 == scheduler->GetQueuedCount() )
            return true;
        MT::ThreadDelay( 5 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

struct SAsyncCall
{
    CORE::CFutureResult future;
    VFS::CVfsAsyncResultPtr result;

    SAsyncCall( void ) : future( CORE::TASKSTATUS_QUEUEING_FAILED ), result() {}

    bool Wait( UInt32 timeoutMs = 30000 )
    {
        if ( future.HasNoFuture() || result.IsNULL() )
            return false;
        for ( UInt32 waited=0; waited<=timeoutMs; ++waited )
        {
            if ( future.IsReady() )
                return true;
            MT::ThreadDelay( 1 );
        }
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/** A thread that reads every file of the repository a number of times, as another thread of the application would */
class CConcurrentReader : public MT::CActiveObject
{
    public:

    CConcurrentReader( VFS::CArchive& archive, const CTestRepository& repository, UInt32 threadNr, UInt32 rounds )
        : MT::CActiveObject()
        , m_archive( archive )
        , m_repository( repository )
        , m_threadNr( threadNr )
        , m_rounds( rounds )
        , m_done( 0 )
        , m_failures( 0 )
        , m_reads( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CConcurrentReader() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsDone( void ) const { return 0 != m_done.Load(); }
    UInt32 GetFailures( void ) const { return m_failures.Load(); }
    UInt32 GetReads( void ) const { return m_reads.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        try
        {
            const CTestRepository::TFileVector& files = m_repository.GetFiles();
            for ( UInt32 round=0; round<m_rounds; ++round )
            {
                for ( UInt32 n=0; n<(UInt32) files.size(); ++n )
                {
                    // every thread starts elsewhere, so they meet in the same files at other moments
                    const CTestRepository::SFile& file = files[ ( n + m_threadNr * 3 + round ) % files.size() ];
                    CORE::CDynamicBuffer content;
                    if ( !ReadArchiveFile( m_archive, file.path, content ) || !SameBytes( content, file.content ) )
                        m_failures.FetchAdd( 1 );
                    if ( !m_archive.FileExists( file.path ) || m_archive.GetFileSize( file.path ) != file.content.GetDataSize() )
                        m_failures.FetchAdd( 1 );
                    m_reads.FetchAdd( 1 );
                }
                CORE::CString::StringVector list;
                m_archive.GetFileList( list, CORE::CString::Empty, CORE::CString::Empty, true, false );
                if ( list.size() != files.size() )
                    m_failures.FetchAdd( 1 );
            }
        }
        catch ( ... )
        {
            m_failures.FetchAdd( 1 );
        }
        m_done.Store( 1 );
        return true;
    }

    private:

    VFS::CArchive& m_archive;
    const CTestRepository& m_repository;
    UInt32 m_threadNr;
    UInt32 m_rounds;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_failures;
    MT::CTAtomic< UInt32 > m_reads;
};

/*-------------------------------------------------------------------------*/

void
TestTree( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stat: existence and sizes of files and directories come from the index, without fetching anything" )
    try
    {
        CTestRepository repository( "patcherview_read_stat" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        for ( CTestRepository::TFileVector::const_iterator i = repository.GetFiles().begin(); i != repository.GetFiles().end(); ++i )
        {
            ASSERT_TRUE( archive.FileExists( (*i).path ) );
            ASSERT_FALSE( archive.DirExists( (*i).path ) );
            ASSERT_TRUE( archive.GetFileSize( (*i).path ) == (*i).content.GetDataSize() );
            ASSERT_TRUE( archive.GetFileDigest( (*i).path ).value == Sha256Hex( (*i).content ) );
        }
        const char* dirs[] = { "dir", "dir/sub", "big", "dup", "bin", "uni", ".release", "/dir/", "dir\\sub" };
        for ( UInt32 d=0; d<sizeof( dirs ) / sizeof( dirs[ 0 ] ); ++d )
        {
            ASSERT_TRUE( archive.DirExists( dirs[ d ] ) );
            ASSERT_FALSE( archive.FileExists( dirs[ d ] ) );
        }
        ASSERT_TRUE( archive.DirExists( CORE::CString::Empty ) );
        ASSERT_FALSE( archive.FileExists( "absent.txt" ) );
        ASSERT_FALSE( archive.DirExists( "absent" ) );
        ASSERT_FALSE( archive.DirExists( "di" ) );
        ASSERT_FALSE( archive.FileExists( "a.tx" ) );
        ASSERT_FALSE( archive.FileExists( "a.txt/below" ) );
        ASSERT_FALSE( archive.FileExists( "dir/../a.txt" ) );
        ASSERT_TRUE( 0 == archive.GetFileSize( "absent.txt" ) );

        // the release is in memory: no blob was read for any of this
        ASSERT_TRUE( 0 == archive.GetBackend()->GetBlobStore().GetFetchCount() );
        ASSERT_TRUE( 0 == archive.GetBackend()->GetRangeFetchCount() );
        ASSERT_TRUE( archive.GetBackend()->GetStatCallCount() > 0 );

        // the modification time of every file is the time the release was made
        const CORE::CDateTime modified = archive.GetFileModificationTime( SmallFile );
        ASSERT_TRUE( modified.ToUnixEpochBasedTicksInMillisecs() == archive.GetRelease()->createdUtc );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List: directories are listed from the index, the reserved directory is reached by its path and listed only when asked" )
    try
    {
        CTestRepository repository( "patcherview_read_list" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        ASSERT_TRUE( MakeSet( "a.txt", "empty.bin" ) == ListFiles( archive, CORE::CString::Empty, false ) );
        ASSERT_TRUE( MakeSet( "big", "bin", "dir", "dup", "uni" ) == ListDirs( archive, CORE::CString::Empty, false ) );
        ASSERT_TRUE( MakeSet( "b.bin" ) == ListFiles( archive, "dir", false ) );
        ASSERT_TRUE( MakeSet( "sub" ) == ListDirs( archive, "dir", false ) );
        ASSERT_TRUE( MakeSet( "one.bin", "two.bin" ) == ListFiles( archive, "dup", false ) );

        CORE::CString::StringVector recursive;
        archive.GetFileList( recursive, CORE::CString::Empty, CORE::CString::Empty, true, false );
        ASSERT_TRUE( repository.GetFiles().size() == recursive.size() );
        CORE::CString::StringVector withPath;
        archive.GetFileList( withPath, "/mnt", "dir", true, true );
        ASSERT_TRUE( MakeSet( "/mnt/dir/b.bin", "/mnt/dir/sub/c.txt" ) == ToSet( withPath ) );

        // the documents of the view
        ASSERT_TRUE( MakeSet( "manifest.json", "pointer.json", "release.json" ) == ListFiles( archive, ".release", false ) );
        ASSERT_TRUE( archive.FileExists( TIndex::ManifestDocumentPath ) );
        ASSERT_TRUE( archive.FileExists( TIndex::PointerDocumentPath ) );
        ASSERT_TRUE( archive.FileExists( TIndex::SummaryDocumentPath ) );
        ASSERT_TRUE( ListFiles( archive, "absent", false ).empty() );
        ASSERT_TRUE( ListFiles( archive, SmallFile, false ).empty() );
        archive.UnloadArchive();

        TViewSettings listing = ReadingSettings( repository );
        listing.listReleaseFiles = true;
        ASSERT_TRUE( archive.LoadArchive( listing, "patcher-test" ) );
        ASSERT_TRUE( MakeSet( ".release", "big", "bin", "dir", "dup", "uni" ) == ListDirs( archive, CORE::CString::Empty, false ) );
        CORE::CString::StringVector all;
        archive.GetFileList( all, CORE::CString::Empty, CORE::CString::Empty, true, false );
        ASSERT_TRUE( repository.GetFiles().size() + 3 == all.size() );
        ASSERT_TRUE( 0 == archive.GetBackend()->GetBlobStore().GetFetchCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Names: unicode paths exist, are listed with their exact name and read; an empty file opens and gives no bytes" )
    try
    {
        CTestRepository repository( "patcherview_read_names" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        const CORE::CString unicode = UnicodeFile();
        ASSERT_TRUE( archive.FileExists( unicode ) );
        CORE::CString::StringSet listed = ListFiles( archive, UnicodeDir, false );
        ASSERT_TRUE( 1 == listed.size() && listed.find( unicode.CutChars( CORE::CString( UnicodeDir ).Length() + 1, true ) ) != listed.end() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, unicode, content ) && SameBytes( content, repository.FindFile( unicode )->content ) );

        ASSERT_TRUE( archive.FileExists( EmptyFile ) );
        ASSERT_TRUE( 0 == archive.GetFileSize( EmptyFile ) );
        VFS::TBasicVfsResourcePtr empty = archive.GetFile( EmptyFile );
        ASSERT_TRUE( !empty.IsNULL() && !empty->GetAccess().IsNULL() );
        if ( !empty.IsNULL() && !empty->GetAccess().IsNULL() )
        {
            char byte = 0;
            ASSERT_TRUE( 0 == empty->GetAccess()->Read( &byte, 1, 1 ) );
            ASSERT_TRUE( 0 == empty->GetAccess()->GetSize() );
            ASSERT_TRUE( empty->GetAccess()->Eof() );
        }
        ASSERT_TRUE( archive.GetFileDigest( EmptyFile ).value == PATCHER::CReleaseDocumentRules::EmptySha256Hex );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Metadata: the executable bit of the manifest is in CResourceMetaData::isExecutable, also through the VFS" )
    try
    {
        CTestRepository repository( "patcherview_read_exec" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        CORE::CResourceMetaData metaData;
        ASSERT_TRUE( archive.GetFileMetaData( ExecutableFile, metaData ) );
        ASSERT_TRUE( metaData.hasIsExecutable && metaData.isExecutable );
        ASSERT_TRUE( metaData.hasResourceSizeInBytes && 4096 == metaData.resourceSizeInBytes );
        ASSERT_TRUE( metaData.hasIsReadOnly && metaData.isReadOnly );
        metaData.Clear();
        ASSERT_TRUE( archive.GetFileMetaData( SmallFile, metaData ) );
        ASSERT_TRUE( metaData.hasIsExecutable && !metaData.isExecutable );
        metaData.Clear();
        ASSERT_FALSE( archive.GetFileMetaData( "absent.txt", metaData ) );
        archive.UnloadArchive();

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        VFS::CArchiveSettings archiveSettings;
        archiveSettings.SetArchiveName( "patcherview_exec" );
        archiveSettings.SetArchiveType( TViewArchive::ArchiveTypeName );
        archiveSettings.SetActualArchivePath( repository.GetPointerUri() );
        archiveSettings.SetMountPath( "/patcherview_exec/" );
        ReadingSettings( repository ).SaveToArchiveSettings( archiveSettings );
        ASSERT_TRUE( vfs.MountArchive( archiveSettings ) );
        metaData.Clear();
        ASSERT_TRUE( vfs.GetFileMetaData( "/patcherview_exec/bin/tool", metaData ) );
        ASSERT_TRUE( metaData.hasIsExecutable && metaData.isExecutable );
        metaData.Clear();
        ASSERT_TRUE( vfs.GetFileMetaData( "/patcherview_exec/a.txt", metaData ) );
        ASSERT_TRUE( metaData.hasIsExecutable && !metaData.isExecutable );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_exec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBytes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Read: every file whole, identity blobs verified whole or read by range, zlib blobs decoded" )
    try
    {
        CTestRepository repository( "patcherview_read_whole" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );
        ASSERT_TRUE( archive.GetBackend()->GetRangeFetchCount() > 0 );          // RangeFile
        ASSERT_TRUE( archive.GetBackend()->GetBlobStore().GetFetchCount() > 0 );  // the others
        ASSERT_TRUE( 0 == archive.GetBackend()->GetCorruptBlobCount() );

        // a second read of what is held is no fetch
        const UInt64 fetches = archive.GetBackend()->GetBlobStore().GetFetchCount();
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, ZlibFile, content ) && SameBytes( content, repository.FindFile( ZlibFile )->content ) );
        ASSERT_TRUE( fetches == archive.GetBackend()->GetBlobStore().GetFetchCount() );
        archive.UnloadArchive();

        // without verification identity blobs are read by range and zlib blobs are still decoded
        TViewSettings unverified = ReadingSettings( repository );
        unverified.verifyBlobs = false;
        ASSERT_TRUE( archive.LoadArchive( unverified, "patcher-test" ) );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );
        archive.UnloadArchive();

        // with a block cache the same bytes come through the cache
        TESTFW::CScopedTestDir cacheDir( "patcherview_read_cache" );
        TViewSettings cached = ReadingSettings( repository );
        cached.blockCacheFolder = cacheDir.GetPath();
        ASSERT_TRUE( archive.LoadArchive( cached, "patcher-test" ) );
        ASSERT_TRUE( !archive.GetBlockCache().IsNULL() );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );
        archive.UnloadArchive();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: ranges at the start, inside, at the end and past the end, of every kind of blob" )
    try
    {
        CTestRepository repository( "patcherview_read_ranges" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        const char* files[] = { MidFile, ZlibFile, RangeFile, SmallFile, SharedFileA };
        for ( UInt32 f=0; f<sizeof( files ) / sizeof( files[ 0 ] ); ++f )
        {
            const UInt64 size = repository.FindFile( files[ f ] )->content.GetDataSize();
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], 0, 100 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size / 2, 1000 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size / 3, 70000 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size - 10, 10 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size - 10, 100 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size, 10 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], size + 100, 10 ) );
            ASSERT_TRUE( RangeMatches( archive, repository, files[ f ], 0, (UInt32) size ) );
        }

        // a block boundary of the layer (256 KiB without a cache) in the middle of a read
        ASSERT_TRUE( RangeMatches( archive, repository, RangeFile, 262144 - 7, 20 ) );
        ASSERT_TRUE( RangeMatches( archive, repository, MidFile, 262144 - 7, 20 ) );

        // reads of one access in sequence and back
        VFS::TBasicVfsResourcePtr file = archive.GetFile( RangeFile );
        ASSERT_TRUE( !file.IsNULL() );
        if ( !file.IsNULL() )
        {
            const CORE::CDynamicBuffer& expected = repository.FindFile( RangeFile )->content;
            CORE::IOAccessPtr access = file->GetAccess();
            UInt8 chunk[ 5000 ];
            ASSERT_TRUE( 0 == access->Setpos( 600000 ) );
            ASSERT_TRUE( 5000 == access->Read( chunk, 1, 5000 ) && SameBytes( expected, 600000, chunk, 5000 ) );
            ASSERT_TRUE( 0 == access->Setpos( 10 ) );
            ASSERT_TRUE( 5000 == access->Read( chunk, 1, 5000 ) && SameBytes( expected, 10, chunk, 5000 ) );
            ASSERT_TRUE( 5000 == access->Read( chunk, 1, 5000 ) && SameBytes( expected, 5010, chunk, 5000 ) );
            ASSERT_TRUE( 0 == access->Setpos( 700000 - 3 ) );
            ASSERT_TRUE( 3 == access->Read( chunk, 1, 5000 ) && SameBytes( expected, 700000 - 3, chunk, 3 ) );
            ASSERT_TRUE( 0 == access->Read( chunk, 1, 5000 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: two files that share one blob are both served, the blob is fetched once" )
    try
    {
        CTestRepository repository( "patcherview_read_shared" );
        AddStandardFiles( repository );
        repository.AddFile( "dup/three.bin", MakeContent( 2, 300000 ) );       // the content of MidFile, identity as MidFile is
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        const UInt64 before = archive.GetBackend()->GetBlobStore().GetFetchCount();
        CORE::CDynamicBuffer a, b;
        ASSERT_TRUE( ReadArchiveFile( archive, SharedFileA, a ) && SameBytes( a, repository.FindFile( SharedFileA )->content ) );
        ASSERT_TRUE( ReadArchiveFile( archive, SharedFileB, b ) && SameBytes( b, repository.FindFile( SharedFileB )->content ) );
        ASSERT_TRUE( before + 1 == archive.GetBackend()->GetBlobStore().GetFetchCount() );

        ASSERT_TRUE( ReadArchiveFile( archive, MidFile, a ) && ReadArchiveFile( archive, "dup/three.bin", b ) && SameBytes( a, b ) );
        ASSERT_TRUE( before + 2 == archive.GetBackend()->GetBlobStore().GetFetchCount() );
        ASSERT_TRUE( archive.GetFileDigest( MidFile ).Matches( archive.GetFileDigest( "dup/three.bin" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: the reserved documents are the verified pointer and manifest, and a summary of the release" )
    try
    {
        CTestRepository repository( "patcherview_read_documents" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 9 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );

        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::ManifestDocumentPath, content ) && SameBytes( content, repository.GetLastManifestBytes() ) );
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::PointerDocumentPath, content ) && SameBytes( content, repository.GetLastPointerBytes() ) );
        ASSERT_TRUE( archive.GetFileDigest( TIndex::ManifestDocumentPath ).value == archive.GetRelease()->manifestSha256 );
        ASSERT_TRUE( ReadArchiveRange( archive, TIndex::ManifestDocumentPath, 5, 10, content ) && SameBytes( repository.GetLastManifestBytes(), 5, content.GetConstBufferPtr(), 10 ) );

        // the manifest read from the view is a manifest that validates
        PATCHER::CReleaseManifest manifest;
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::ManifestDocumentPath, content ) );
        {
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) );
            CORE::CDynamicBufferAccess access( content );
            CORE::CDataNode root;
            ASSERT_TRUE( codec->BuildDataTree( &root, &access ) );
            ASSERT_TRUE( manifest.Deserialize( root, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( manifest.IsValid() && 9 == manifest.sequence );

            // the summary
            ASSERT_TRUE( ReadArchiveFile( archive, TIndex::SummaryDocumentPath, content ) );
            CORE::CDynamicBufferAccess summaryAccess( content );
            CORE::CDataNode summary;
            ASSERT_TRUE( codec->BuildDataTree( &summary, &summaryAccess ) );
            UInt64 value = 0;
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadUInt64( summary, "sequence", true, 0, value ) && 9 == value );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadUInt64( summary, "fileCount", true, 0, value ) && repository.GetFiles().size() == value );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadUInt64( summary, "totalSize", true, 0, value ) && manifest.GetTotalSize() == value );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadUInt64( summary, "createdUtc", true, 0, value ) && manifest.createdUtc == value );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadString( summary, "product" ) == CTestRepository::Product );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadString( summary, "channel" ) == CTestRepository::Channel );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadString( summary, "version" ) == manifest.version );
            ASSERT_TRUE( PATCHER::CReleaseDocumentRules::ReadString( summary, "manifestSha256" ) == archive.GetRelease()->manifestSha256 );
        }
        archive.UnloadArchive();

        // a fixed manifest has no pointer document
        ASSERT_TRUE( archive.LoadArchive( repository.MakeManifestSettings(), "patcher-test" ) );
        ASSERT_TRUE( archive.FileExists( TIndex::ManifestDocumentPath ) );
        ASSERT_FALSE( archive.FileExists( TIndex::PointerDocumentPath ) );
        ASSERT_TRUE( archive.FileExists( TIndex::SummaryDocumentPath ) );
        archive.UnloadArchive();

        // a manifest that the view does not keep in memory is fetched and verified again when it is read; changed bytes are not served
        TViewSettings small = ReadingSettings( repository );
        small.blobMemoryMaxBytes = 16;
        ASSERT_TRUE( archive.LoadArchive( small, "patcher-test" ) );
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::ManifestDocumentPath, content ) && SameBytes( content, repository.GetLastManifestBytes() ) );
        ASSERT_TRUE( CorruptFileByte( repository.GetLastManifestFilePath(), 3 ) );
        VFS::CVfsCallResult result;
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::ManifestDocumentPath, content, &result ) );
        ASSERT_TRUE( 0 == content.GetDataSize() && CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT == result.result );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDamage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Integrity: a corrupted blob is detected and its content is never served, for every way of reading" )
    try
    {
        CTestRepository repository( "patcherview_read_corrupt" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        const CTestRepository::SFile* mid = repository.FindFile( MidFile );
        const CTestRepository::SFile* zlib = repository.FindFile( ZlibFile );
        const CTestRepository::SFile* range = repository.FindFile( RangeFile );
        ASSERT_TRUE( CorruptFileByte( repository.GetBlobFilePath( Sha256Hex( mid->content ), false ), 1000 ) );
        ASSERT_TRUE( CorruptFileByte( repository.GetBlobFilePath( Sha256Hex( zlib->content ), true ), 100 ) );
        ASSERT_TRUE( CorruptFileByte( repository.GetBlobFilePath( Sha256Hex( range->content ), false ), 650000 ) );

        TESTFW::CScopedTestDir cacheDir( "patcherview_corrupt_cache" );
        for ( UInt32 withCache=0; withCache<2; ++withCache )
        {
            TViewSettings settings = ReadingSettings( repository );
            if ( 1 == withCache )
                settings.blockCacheFolder = cacheDir.GetPath();
            TViewArchive archive;
            ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );

            const char* damaged[] = { MidFile, ZlibFile, RangeFile };
            for ( UInt32 d=0; d<3; ++d )
            {
                for ( UInt32 attempt=0; attempt<2; ++attempt )
                {
                    CORE::CDynamicBuffer content;
                    VFS::CVfsCallResult result;
                    ASSERT_TRUE( ReadArchiveFile( archive, damaged[ d ], content, &result ) );
                    if ( 0 != content.GetDataSize() || CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT != result.result )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: " << damaged[ d ] << " (cache " << withCache << "): " << content.GetDataSize() << " bytes, " << result.ToString() );
                    ASSERT_TRUE( 0 == content.GetDataSize() );
                    ASSERT_TRUE( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT == result.result );
                }
            }
            ASSERT_TRUE( archive.GetBackend()->GetCorruptBlobCount() >= 3 );

            // what is not damaged reads as before
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadArchiveFile( archive, SmallFile, content ) && SameBytes( content, repository.FindFile( SmallFile )->content ) );
            ASSERT_TRUE( ReadArchiveFile( archive, SharedFileA, content ) && SameBytes( content, repository.FindFile( SharedFileA )->content ) );
            archive.UnloadArchive();
        }

        // a blob that is longer or shorter than the manifest says is no blob of it
        ASSERT_TRUE( repository.Publish( 2 ) );
        CORE::CDynamicBuffer longer = repository.FindFile( SmallFile )->content;
        longer.Append( "x", 1 );
        ASSERT_TRUE( WriteFileBytes( repository.GetBlobFilePath( Sha256Hex( repository.FindFile( SmallFile )->content ), false ), longer ) );
        CORE::CDynamicBuffer shorter = TextBuffer( "short" );
        ASSERT_TRUE( WriteFileBytes( repository.GetBlobFilePath( Sha256Hex( range->content ), false ), shorter ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );
        CORE::CDynamicBuffer content;
        VFS::CVfsCallResult result;
        ASSERT_TRUE( ReadArchiveFile( archive, SmallFile, content, &result ) );
        ASSERT_TRUE( 0 == content.GetDataSize() && CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT == result.result );
        ASSERT_TRUE( ReadArchiveFile( archive, RangeFile, content, &result ) );
        ASSERT_TRUE( 0 == content.GetDataSize() && !result.IsSuccess() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Integrity: a blob that is missing gives a clean error and leaves the rest of the release readable" )
    try
    {
        CTestRepository repository( "patcherview_read_missing" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        ASSERT_TRUE( CORE::DeleteFile( repository.GetBlobFilePath( Sha256Hex( repository.FindFile( MidFile )->content ), false ) ) );
        ASSERT_TRUE( CORE::DeleteFile( repository.GetBlobFilePath( Sha256Hex( repository.FindFile( ZlibFile )->content ), true ) ) );
        ASSERT_TRUE( CORE::DeleteFile( repository.GetBlobFilePath( Sha256Hex( repository.FindFile( RangeFile )->content ), false ) ) );

        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );
        const char* missing[] = { MidFile, ZlibFile, RangeFile };
        for ( UInt32 m=0; m<3; ++m )
        {
            ASSERT_TRUE( archive.FileExists( missing[ m ] ) );
            CORE::CDynamicBuffer content;
            VFS::CVfsCallResult result;
            ASSERT_TRUE( ReadArchiveFile( archive, missing[ m ], content, &result ) );
            ASSERT_TRUE( 0 == content.GetDataSize() );
            ASSERT_FALSE( result.IsSuccess() );
            ASSERT_TRUE( result.message.HasSubstr( "blob" ) >= 0 );
        }
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, SmallFile, content ) && SameBytes( content, repository.FindFile( SmallFile )->content ) );
        ASSERT_TRUE( ReadArchiveFile( archive, ExecutableFile, content ) && SameBytes( content, repository.FindFile( ExecutableFile )->content ) );

        // a blob base where nothing is: every file with bytes fails cleanly, the tree is still there
        archive.UnloadArchive();
        TViewSettings settings = ReadingSettings( repository );
        settings.blobBase = repository.GetRootUri() + "nowhere/";
        ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );
        VFS::CVfsCallResult result;
        ASSERT_TRUE( ReadArchiveFile( archive, SmallFile, content, &result ) );
        ASSERT_TRUE( 0 == content.GetDataSize() && !result.IsSuccess() );
        ASSERT_TRUE( archive.FileExists( SmallFile ) );
        ASSERT_TRUE( ReadArchiveFile( archive, TIndex::ManifestDocumentPath, content ) && SameBytes( content, repository.GetLastManifestBytes() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestThreads( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Threads: readers on several threads at once all get the right content" )
    try
    {
        CTestRepository repository( "patcherview_read_threads" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        TESTFW::CScopedTestDir cacheDir( "patcherview_threads_cache" );
        for ( UInt32 withCache=0; withCache<2; ++withCache )
        {
            TViewSettings settings = ReadingSettings( repository );
            settings.blobMemoryMaxBytes = 400000;       // less than all blobs: content is dropped and fetched again while others read
            if ( 1 == withCache )
                settings.blockCacheFolder = cacheDir.GetPath();
            TViewArchive archive;
            ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );

            const UInt32 threadCount = 4;
            CConcurrentReader* readers[ threadCount ];
            for ( UInt32 t=0; t<threadCount; ++t )
                readers[ t ] = GUCEF_NEW CConcurrentReader( archive, repository, t, 6 );
            for ( UInt32 t=0; t<threadCount; ++t )
                ASSERT_TRUE( readers[ t ]->Activate( GUCEF_NULL, 1, 1 ) );

            const UInt64 start = MT::PrecisionTickCount();
            bool allDone = false;
            while ( !allDone && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 120000.0 )
            {
                allDone = true;
                for ( UInt32 t=0; t<threadCount; ++t )
                    allDone = allDone && readers[ t ]->IsDone();
                if ( !allDone )
                    MT::ThreadDelay( 10 );
            }
            ASSERT_TRUE( allDone );
            UInt32 failures = 0;
            UInt32 reads = 0;
            for ( UInt32 t=0; t<threadCount; ++t )
            {
                failures += readers[ t ]->GetFailures();
                reads += readers[ t ]->GetReads();
                GUCEF_DELETE readers[ t ];
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: " << threadCount << " readers did " << reads << " reads with " << failures << " failures (block cache " << withCache << ")" );
            ASSERT_TRUE( 0 == failures );
            ASSERT_TRUE( threadCount * 6 * repository.GetFiles().size() == reads );
            archive.UnloadArchive();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Threads: a thread that must not wait is never held up by a fetch: it is told the bytes are not there yet, and a background fetch brings them" )
    try
    {
        CTestRepository repository( "patcherview_read_policy" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TESTFW::CScopedTestDir cacheDir( "patcherview_policy_cache" );
        TViewSettings settings = ReadingSettings( repository );
        settings.blockCacheFolder = cacheDir.GetPath();
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );

        // the metadata is known (asked by a thread that may wait), the bytes are not
        const char* files[] = { MidFile, RangeFile, ZlibFile };
        for ( UInt32 f=0; f<3; ++f )
            ASSERT_TRUE( archive.FileExists( files[ f ] ) );

        const UInt64 opensBefore = archive.GetBackend()->GetSourceOpenCount();
        {
            VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
            for ( UInt32 f=0; f<3; ++f )
            {
                CORE::CDynamicBuffer content;
                VFS::CVfsCallResult result;
                ASSERT_TRUE( ReadArchiveFile( archive, files[ f ], content, &result ) );
                ASSERT_TRUE( 0 == content.GetDataSize() );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == result.result );
            }
            // a refresh fetches documents: refused on such a thread
            TLoadResult refreshResult;
            ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &refreshResult ) );
            ASSERT_TRUE( TLoadResult::LOADRESULT_WOULD_BLOCK == refreshResult.code );
        }
        ASSERT_TRUE( opensBefore == archive.GetBackend()->GetSourceOpenCount() );

        {
            VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
            for ( UInt32 f=0; f<3; ++f )
            {
                CORE::CDynamicBuffer content;
                VFS::CVfsCallResult result;
                ASSERT_TRUE( ReadArchiveFile( archive, files[ f ], content, &result ) );
                ASSERT_TRUE( 0 == content.GetDataSize() );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == result.result );
            }
        }
        ASSERT_TRUE( WaitForFetches( archive, 30000 ) );

        // the background fetch brought the bytes: the thread that must not wait reads them from the cache
        {
            VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
            for ( UInt32 f=0; f<3; ++f )
            {
                CORE::CDynamicBuffer content;
                VFS::CVfsCallResult result;
                ASSERT_TRUE( ReadArchiveFile( archive, files[ f ], content, &result ) );
                ASSERT_TRUE( SameBytes( content, repository.FindFile( files[ f ] )->content ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestThroughVfs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "VFS: CVFS::GetFile, FetchFileAsync and PrefetchAsync on a release view mounted by type" )
    try
    {
        CTestRepository repository( "patcherview_read_vfs" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TESTFW::CScopedTestDir cacheDir( "patcherview_vfs_cache" );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        VFS::CArchiveSettings archiveSettings;
        archiveSettings.SetArchiveName( "patcherview_read_vfs" );
        archiveSettings.SetArchiveType( TViewArchive::ArchiveTypeName );
        archiveSettings.SetActualArchivePath( repository.GetPointerUri() );
        archiveSettings.SetMountPath( "/patcherview_read_vfs/" );
        TViewSettings settings = ReadingSettings( repository );
        settings.blockCacheFolder = cacheDir.GetPath();
        settings.SaveToArchiveSettings( archiveSettings );
        ASSERT_TRUE( vfs.MountArchive( archiveSettings ) );

        const CORE::CString root = "/patcherview_read_vfs/";
        VFS::TBasicVfsResourcePtr file = vfs.GetFile( root + MidFile );
        ASSERT_TRUE( !file.IsNULL() );
        if ( !file.IsNULL() )
        {
            CORE::CDynamicBuffer content( (UInt32) file->GetAccess()->GetSize(), true );
            content.SetDataSize( (UInt32) file->GetAccess()->GetSize() );
            ASSERT_TRUE( content.GetDataSize() == file->GetAccess()->Read( content.GetBufferPtr(), 1, content.GetDataSize() ) );
            ASSERT_TRUE( SameBytes( content, repository.FindFile( MidFile )->content ) );
        }

        VFS::CVfsDigest digest;
        ASSERT_TRUE( vfs.GetFileDigest( root + ZlibFile, digest ) && digest.value == Sha256Hex( repository.FindFile( ZlibFile )->content ) );

        // the whole file into the cache, verified against the digest of the manifest
        VFS::CVfsFetchRequest request;
        request.verifyDigest = true;
        VFS::CVfsFetchProgressPtr progress;
        SAsyncCall fetch;
        fetch.future = vfs.FetchFileAsync( root + RangeFile, request, progress, fetch.result );
        ASSERT_TRUE( fetch.Wait() );
        ASSERT_TRUE( !fetch.result.IsNULL() && fetch.result->result.IsSuccess() );
        VFS::CVfsCacheState state;
        ASSERT_TRUE( vfs.GetFileCacheState( root + RangeFile, state ) && state.complete && 700000 == state.fileSize );

        // several files at once
        VFS::CVfsFetchRequest prefetchRequest;
        prefetchRequest.files.push_back( root + ZlibFile );
        prefetchRequest.files.push_back( root + SharedFileA );
        prefetchRequest.files.push_back( root + UnicodeFile() );
        VFS::CVfsFetchProgressPtr prefetchProgress;
        SAsyncCall prefetch;
        prefetch.future = vfs.PrefetchAsync( prefetchRequest, prefetchProgress, prefetch.result );
        ASSERT_TRUE( prefetch.Wait() );
        ASSERT_TRUE( !prefetch.result.IsNULL() && prefetch.result->result.IsSuccess() );
        ASSERT_TRUE( !prefetchProgress.IsNULL() && 3 == prefetchProgress->filesDone.Load() );
        for ( UInt32 i=0; i<prefetchRequest.files.size(); ++i )
            ASSERT_TRUE( vfs.GetFileCacheState( prefetchRequest.files[ i ], state ) && state.complete );

        // what is in the cache is read by a thread that must not wait
        {
            VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( vfs.LoadFile( content, root + RangeFile, "rb" ) && SameBytes( content, repository.FindFile( RangeFile )->content ) );
            // LoadFile() appends to what the buffer holds
            CORE::CDynamicBuffer zlibContent;
            ASSERT_TRUE( vfs.LoadFile( zlibContent, root + ZlibFile, "rb" ) && SameBytes( zlibContent, repository.FindFile( ZlibFile )->content ) );
        }

        // a fetch of a file that is not in the release fails as not found
        SAsyncCall missing;
        VFS::CVfsFetchProgressPtr missingProgress;
        missing.future = vfs.FetchFileAsync( root + "absent.bin", request, missingProgress, missing.result );
        ASSERT_TRUE( missing.Wait() );
        ASSERT_TRUE( !missing.result.IsNULL() && !missing.result->result.IsSuccess() );

        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_read_vfs" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VFS: a blobBase of the vfs scheme reads the blobs through another mount of the VFS" )
    try
    {
        CTestRepository repository( "patcherview_read_vfsblobs" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( repository.GetRootDir() + "/blobs", "patcherview_blobs", false, false, "/patcherview_blobs/" ) );
        TViewSettings settings = ReadingSettings( repository );
        settings.blobBase = "vfs:///patcherview_blobs/";
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );
        ASSERT_TRUE( RangeMatches( archive, repository, RangeFile, 300000, 5000 ) );
        archive.UnloadArchive();
        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_blobs" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPackDeltas( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Packs: the delta files of the packs of a release are served below the reserved directory, verified like any file, and are no files of the release" )
    try
    {
        CTestRepository repository( "patcherview_read_packdeltas" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        // a manifest of the same files that says that one of them is a pack with a link: the delta file is a blob of the repository
        PATCHER::CReleaseManifest manifest;
        ASSERT_TRUE( repository.BuildManifest( 1, CTestRepository::SPublishOptions(), manifest ) );
        const CORE::CDynamicBuffer deltaContent = MakeContent( 77, 5000 );
        const CORE::CString deltaSha = Sha256Hex( deltaContent );
        const CORE::CString deltaBlobPath = repository.GetBlobFilePath( deltaSha, false );
        CORE::CreateDirs( CORE::StripFilename( deltaBlobPath ) );
        ASSERT_TRUE( WriteFileBytes( deltaBlobPath, deltaContent ) );

        PATCHER::CReleasePack pack;
        pack.target = SmallFile;
        pack.version = Sha256Hex( repository.FindFile( SmallFile )->content );
        PATCHER::CReleasePackDelta link;
        link.fromVersion = Sha256Hex( TextBuffer( "the version before" ) );
        link.toVersion = pack.version;
        link.file.sha256 = deltaSha;
        link.file.blob = deltaSha;
        link.file.merkleRoot = Sha256Hex( TextBuffer( "merkle:" ) );
        link.file.size = deltaContent.GetDataSize();
        link.file.storedSize = deltaContent.GetDataSize();
        link.file.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
        link.file.path = PATCHER::CReleasePackDelta::MakeViewPath( deltaSha );
        pack.deltas.push_back( link );
        // two packs that name the same blob: one file in the view
        PATCHER::CReleasePack second = pack;
        second.target = MidFile;
        second.version = Sha256Hex( repository.FindFile( MidFile )->content );
        second.deltas[ 0 ].toVersion = second.version;
        manifest.components[ 0 ].packs.push_back( pack );
        manifest.components[ 0 ].packs.push_back( second );
        ASSERT_TRUE( manifest.IsValid() );

        CORE::CString filePath;
        CORE::CString uri;
        CORE::CDynamicBuffer manifestBytes;
        ASSERT_TRUE( repository.WriteManifest( manifest, repository.GetKey(), filePath, uri, manifestBytes ) );
        PATCHER::CChannelPointer pointer;
        pointer.product = CTestRepository::Product;
        pointer.channel = CTestRepository::Channel;
        pointer.sequence = 1;
        pointer.manifestSha256 = Sha256Hex( manifestBytes );
        PATCHER::CRepositoryLayout::GetManifestName( 1, pointer.manifestSha256, pointer.manifestName );
        pointer.createdUtc = manifest.createdUtc;
        CORE::CDynamicBuffer pointerBytes;
        ASSERT_TRUE( repository.WritePointer( pointer, repository.GetKey(), pointerBytes ) );

        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( ReadingSettings( repository ), "patcher-test" ) );
        const CORE::CString viewPath = PATCHER::CReleasePackDelta::MakeViewPath( deltaSha );
        ASSERT_TRUE( archive.FileExists( viewPath ) && archive.DirExists( ".release/deltas" ) );
        ASSERT_TRUE( archive.GetFileSize( viewPath ) == deltaContent.GetDataSize() );
        ASSERT_TRUE( archive.GetFileDigest( viewPath ).value == deltaSha );
        CORE::CDynamicBuffer read;
        ASSERT_TRUE( ReadArchiveFile( archive, viewPath, read ) && SameBytes( read, deltaContent ) );
        ASSERT_TRUE( ReadArchiveRange( archive, viewPath, 1000, 500, read ) && SameBytes( deltaContent, 1000, read.GetConstBufferPtr(), 500 ) );

        // the files of the release are what they were: the delta file is not counted among them
        ASSERT_TRUE( archive.GetRelease()->fileCount == (UInt32) repository.GetFiles().size() );
        ASSERT_TRUE( AllFilesMatch( archive, repository ) );

        // a damaged delta file is refused like a damaged file
        ASSERT_TRUE( CorruptFileByte( deltaBlobPath, 100 ) );
        TViewArchive damaged;
        ASSERT_TRUE( damaged.LoadArchive( ReadingSettings( repository ), "patcher-test-damaged" ) );
        CORE::CDynamicBuffer damagedRead;
        ASSERT_FALSE( ReadArchiveFile( damaged, viewPath, damagedRead ) && SameBytes( damagedRead, deltaContent ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPatcherViewReadingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "vfspluginPATCHER.Reading" );

    TestTree();
    TestBytes();
    TestDamage();
    TestThreads();
    TestThroughVfs();
    TestPackDeltas();
}

/*-------------------------------------------------------------------------*/
