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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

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

#include "vfspluginGIT_CGitGlobal.h"
#include "vfspluginGIT_CGitArchive.h"
#include "vfspluginGIT_CGitCliRepository.h"
#include "TestGitUtils.h"
#include "TestGitGroups.h"

using namespace GUCEF;
using namespace GitTest;

typedef VFSPLUGIN::GIT::CGitArchive TGitArchive;
typedef VFSPLUGIN::GIT::CGitSettings TGitSettings;
typedef VFSPLUGIN::GIT::SGitVersion TGitVersion;

namespace {

TGitSettings
LocalSettings( const CTestGitRepo& repo, const char* ref = "" )
{GUCEF_TRACE;

    TGitSettings settings;
    settings.repository = repo.GetPath();
    settings.ref = ref;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
ReadText( VFS::CArchive& archive, const char* path, std::string& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !ReadArchiveFile( archive, path, content ) )
        return false;
    text.assign( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
RangeMatches( VFS::CArchive& archive, const char* path, const CORE::CDynamicBuffer& whole, UInt64 offset, UInt32 length )
{GUCEF_TRACE;

    CORE::CDynamicBuffer got;
    if ( !ReadArchiveRange( archive, path, offset, length, got ) )
        return false;
    const UInt64 size = whole.GetDataSize();
    const UInt64 expected = offset >= size ? 0 : ( size - offset < length ? size - offset : length );
    return got.GetDataSize() == expected && ( 0 == expected || SameBytes( whole, (UInt32) offset, got.GetConstBufferPtr(), (UInt32) expected ) );
}

/*-------------------------------------------------------------------------*/

class CConcurrentReader : public MT::CActiveObject
{
    public:

    CConcurrentReader( VFS::CArchive& archive, const SStandardRepo& info, UInt32 threadNr )
        : MT::CActiveObject(), m_archive( archive ), m_info( info ), m_threadNr( threadNr ), m_done( 0 ), m_failures( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CConcurrentReader() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsDone( void ) const { return 0 != m_done.Load(); }
    UInt32 GetFailures( void ) const { return m_failures.Load(); }
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        try
        {
            for ( UInt32 round = 0; round < 6; ++round )
            {
                CORE::CDynamicBuffer content;
                if ( !ReadArchiveFile( m_archive, "bin/data.bin", content ) || !SameBytes( content, m_info.binary ) )
                    m_failures.FetchAdd( 1 );
                if ( !ReadArchiveFile( m_archive, "sub/dir/deep.txt", content ) || !SameBytes( content, m_info.sub ) )
                    m_failures.FetchAdd( 1 );
                if ( !RangeMatches( m_archive, "big.bin", m_info.big, 4096 * ( m_threadNr + round ) + 17, 70000 ) )
                    m_failures.FetchAdd( 1 );
                if ( ListFiles( m_archive, "", true ).size() != 9 )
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
    const SStandardRepo& m_info;
    UInt32 m_threadNr;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_failures;
};

/*-------------------------------------------------------------------------*/

void
TestMounting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mount: the head of a work tree repository serves the tree of the head commit" )
    try
    {
        CTestGitRepo repo( "vfsgit_mount" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );

        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-test" ) );
        ASSERT_TRUE( archive.GetCommit() == info.commit2 );
        ASSERT_TRUE( TGitArchive::ArchiveTypeName == archive.GetType() );
        ASSERT_TRUE( archive.IsHealthy() );

        ASSERT_TRUE( ListFiles( archive, "", false ) == MakeSet( "README.md", "big.bin", "run.sh", "empty.txt", "link" ) );
        ASSERT_TRUE( ListDirs( archive, "", false ) == MakeSet( "src", "bin", "sub" ) );
        ASSERT_TRUE( ListFiles( archive, "src", false ) == MakeSet( "main.cpp", "extra.cpp" ) );
        ASSERT_TRUE( ListDirs( archive, "sub", true ) == MakeSet( "dir" ) );
        ASSERT_TRUE( ListFiles( archive, "", true ).size() == 9 );

        ASSERT_TRUE( archive.FileExists( "src/main.cpp" ) );
        ASSERT_FALSE( archive.FileExists( "docs/guide.txt" ) );
        ASSERT_FALSE( archive.DirExists( "docs" ) );
        ASSERT_TRUE( archive.DirExists( "sub/dir" ) );
        ASSERT_TRUE( archive.DirExists( "" ) );
        ASSERT_FALSE( archive.FileExists( "sub/dir" ) );
        ASSERT_FALSE( archive.DirExists( "README.md" ) );
        ASSERT_FALSE( archive.FileExists( "nope.txt" ) );
        ASSERT_TRUE( archive.GetFileSize( "bin/data.bin" ) == 4096 );
        ASSERT_TRUE( archive.GetFileSize( "big.bin" ) == info.big.GetDataSize() );
        ASSERT_TRUE( archive.GetFileSize( "empty.txt" ) == 0 );
        ASSERT_TRUE( archive.GetFileSize( "nope.txt" ) == 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: a bare repository, and the repository of a sub folder of a work tree" )
    try
    {
        CTestGitRepo repo( "vfsgit_mount_bare" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );

        CTestGitRepo bare( "vfsgit_mount_bare_clone", true );
        ASSERT_TRUE( bare.IsUsable() );
        ASSERT_TRUE( bare.Git( MakeArgs( "fetch", "--quiet", repo.GetPath().C_String(), "+refs/heads/*:refs/heads/*" ) ) );
        TGitArchive bareArchive;
        ASSERT_TRUE( bareArchive.LoadArchive( LocalSettings( bare ), "git-bare" ) );
        ASSERT_TRUE( bareArchive.GetCommit() == info.commit2 );
        std::string text;
        ASSERT_TRUE( ReadText( bareArchive, "README.md", text ) );
        ASSERT_TRUE( "hello v2\n" == text );

        TGitSettings inside;
        inside.repository = CORE::CombinePath( repo.GetPath(), "src" );
        TGitArchive insideArchive;
        ASSERT_TRUE( insideArchive.LoadArchive( inside, "git-inside" ) );
        ASSERT_TRUE( insideArchive.GetCommit() == info.commit2 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: a branch, a tag, an annotated tag, a commit id (full and abbreviated) and a rev expression name the tree" )
    try
    {
        CTestGitRepo repo( "vfsgit_refs" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        std::string text;

        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, "v1.0" ), "git-v1" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit1 );
            ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v1\n" == text );
            ASSERT_TRUE( archive.FileExists( "docs/guide.txt" ) );
            ASSERT_FALSE( archive.FileExists( "src/extra.cpp" ) );
        }
        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, "v2.0" ), "git-v2" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit2 );
        }
        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, "feature/x" ), "git-feature" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commitFeature );
            ASSERT_TRUE( ReadText( archive, "feature.txt", text ) && "the feature\n" == text );
            ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v1\n" == text );
        }
        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, "main" ), "git-main" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit2 );
        }
        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, info.commit1.C_String() ), "git-sha" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit1 );
        }
        {
            TGitArchive archive;
            const std::string shortId = std::string( info.commit1.C_String() ).substr( 0, 10 );
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, shortId.c_str() ), "git-short" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit1 );
        }
        {
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo, "main~1" ), "git-expr" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: refusals give a reason, and a ref cannot be an option of git" )
    try
    {
        CTestGitRepo repo( "vfsgit_refuse" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );

        TGitArchive missingRef;
        ASSERT_FALSE( missingRef.LoadArchive( LocalSettings( repo, "no-such-branch" ), "git-missing" ) );
        ASSERT_TRUE( missingRef.GetLastLoadFailureReason().HasSubstr( "no-such-branch" ) >= 0 );

        TGitArchive optionRef;
        ASSERT_FALSE( optionRef.LoadArchive( LocalSettings( repo, "--output=/tmp/x" ), "git-option" ) );
        ASSERT_FALSE( optionRef.GetLastLoadFailureReason().IsNULLOrEmpty() );

        TGitSettings notRepo;
        notRepo.repository = CORE::CombinePath( CORE::TempDir(), "vfsgit_there_is_no_repository_here" );
        TGitArchive missingRepo;
        ASSERT_FALSE( missingRepo.LoadArchive( notRepo, "git-norepo" ) );
        ASSERT_FALSE( missingRepo.GetLastLoadFailureReason().IsNULLOrEmpty() );

        TGitSettings dashRepo;
        dashRepo.repository = "--upload-pack=x";
        TGitArchive dashArchive;
        ASSERT_FALSE( dashArchive.LoadArchive( dashRepo, "git-dash" ) );

        TGitSettings none;
        TGitArchive noneArchive;
        ASSERT_FALSE( noneArchive.LoadArchive( none, "git-none" ) );

        // not loaded from a resource
        TGitArchive resourceArchive;
        ASSERT_FALSE( resourceArchive.LoadArchive( "git-resource", VFS::TBasicVfsResourcePtr(), false ) );

        // an archive that failed to load serves nothing
        ASSERT_FALSE( missingRef.FileExists( "README.md" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: a subdirectory is the root of the archive; one that is not a directory refuses the mount" )
    try
    {
        CTestGitRepo repo( "vfsgit_subdir" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );

        TGitSettings settings = LocalSettings( repo );
        settings.subdirectory = "sub/dir/";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-sub" ) );
        ASSERT_TRUE( ListFiles( archive, "", true ) == MakeSet( "deep.txt" ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "deep.txt", content ) && SameBytes( content, info.sub ) );
        ASSERT_FALSE( archive.FileExists( "sub/dir/deep.txt" ) );
        ASSERT_FALSE( archive.FileExists( "README.md" ) );

        TGitSettings missing = LocalSettings( repo );
        missing.subdirectory = "no/such/dir";
        TGitArchive missingArchive;
        ASSERT_FALSE( missingArchive.LoadArchive( missing, "git-sub-missing" ) );

        TGitSettings file = LocalSettings( repo );
        file.subdirectory = "README.md";
        TGitArchive fileArchive;
        ASSERT_FALSE( fileArchive.LoadArchive( file, "git-sub-file" ) );

        TGitSettings climb = LocalSettings( repo );
        climb.subdirectory = "../x";
        TGitArchive climbArchive;
        ASSERT_FALSE( climbArchive.LoadArchive( climb, "git-sub-climb" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: through the VFS with the archive type git, with the settings saved as archive specific settings" )
    try
    {
        CTestGitRepo repo( "vfsgit_vfs" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        ASSERT_TRUE( VFSPLUGIN::GIT::CGitGlobal::Instance()->IsArchiveTypeRegistered() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        TGitSettings settings = LocalSettings( repo, "v1.0" );
        VFS::CArchiveSettings archiveSettings;
        archiveSettings.SetArchiveName( "git_vfs" );
        archiveSettings.SetArchiveType( TGitArchive::ArchiveTypeName );
        archiveSettings.SetArchivePath( repo.GetPath() );
        archiveSettings.SetActualArchivePath( repo.GetPath() );
        archiveSettings.SetMountPath( "/git_vfs/" );
        archiveSettings.SetWriteableRequested( false );
        settings.SaveToArchiveSettings( archiveSettings );
        ASSERT_TRUE( vfs.MountArchive( archiveSettings ) );

        ASSERT_TRUE( vfs.FileExists( "/git_vfs/docs/guide.txt" ) );
        ASSERT_TRUE( vfs.DirExists( "/git_vfs/sub/dir" ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( vfs.LoadFile( content, "/git_vfs/bin/data.bin", "rb" ) );
        ASSERT_TRUE( SameBytes( content, info.binary ) );
        VFS::CVFS::TArchivePtr mounted = vfs.GetMountedArchive( "git_vfs" );
        ASSERT_TRUE( !mounted.IsNULL() && TGitArchive::ArchiveTypeName == mounted->GetType() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "git_vfs" ) );
        ASSERT_FALSE( vfs.FileExists( "/git_vfs/docs/guide.txt" ) );

        // a mount that fails is not made
        TGitSettings wrong = LocalSettings( repo, "no-such-ref" );
        VFS::CArchiveSettings refusedSettings( archiveSettings );
        refusedSettings.SetArchiveName( "git_vfs_refused" );
        refusedSettings.SetMountPath( "/git_vfs_refused/" );
        refusedSettings.GetArchiveSpecificSettings().Clear();
        wrong.SaveToArchiveSettings( refusedSettings );
        ASSERT_FALSE( vfs.MountArchive( refusedSettings ) );
        ASSERT_TRUE( vfs.GetMountedArchive( "git_vfs_refused" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestReading( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Read: small, binary, empty and large files, whole and by range, forward and backward" )
    try
    {
        CTestGitRepo repo( "vfsgit_read" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-read" ) );

        std::string text;
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v2\n" == text );
        ASSERT_TRUE( ReadText( archive, "src/extra.cpp", text ) && "// extra\n" == text );
        ASSERT_TRUE( ReadText( archive, "link", text ) && "README.md" == text );     // a symbolic link is its target text
        ASSERT_TRUE( ReadText( archive, "empty.txt", text ) && text.empty() );

        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "bin/data.bin", content ) && SameBytes( content, info.binary ) );
        ASSERT_TRUE( ReadArchiveFile( archive, "big.bin", content ) && SameBytes( content, info.big ) );

        const UInt64 size = info.big.GetDataSize();
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, 0, 10 ) );
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, 1024 * 1024 - 5, 100 ) );
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, 2 * 1024 * 1024 + 7, 300000 ) );
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, 5, 3000 ) );          // back before the previous read
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, size - 10, 100 ) );   // cut at the end of the file
        ASSERT_TRUE( RangeMatches( archive, "big.bin", info.big, size, 100 ) );
        ASSERT_TRUE( RangeMatches( archive, "bin/data.bin", info.binary, 250, 20 ) );  // over the wrap of the byte values

        // absent and directory
        ASSERT_TRUE( archive.GetFile( "nope.txt", "rb" ).IsNULL() );
        ASSERT_TRUE( archive.GetFile( "src", "rb" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: the executable bit, the time of the commit, and the read only rule" )
    try
    {
        CTestGitRepo repo( "vfsgit_meta" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-meta" ) );

        CORE::CResourceMetaData metaData;
        ASSERT_TRUE( archive.GetFileMetaData( "run.sh", metaData ) );
        ASSERT_TRUE( metaData.hasIsExecutable && metaData.isExecutable );
        ASSERT_TRUE( metaData.hasResourceSizeInBytes && metaData.resourceSizeInBytes == 19 );
        CORE::CResourceMetaData plain;
        ASSERT_TRUE( archive.GetFileMetaData( "README.md", plain ) );
        ASSERT_TRUE( plain.hasIsExecutable && !plain.isExecutable );
        CORE::CResourceMetaData absent;
        ASSERT_FALSE( archive.GetFileMetaData( "nope.txt", absent ) && absent.resourceExists );

        ASSERT_FALSE( archive.IsWriteable() );
        CORE::CDynamicBuffer data;
        data.Append( "x", 1 );
        ASSERT_FALSE( archive.StoreAsFile( "new.txt", data, 0, true ) );
        ASSERT_FALSE( archive.StoreAsFile( "README.md", data, 0, true ) );
        ASSERT_FALSE( archive.DeleteFile( "README.md" ) );
        ASSERT_FALSE( archive.MoveFile( "README.md", "moved.md", true ) );
        ASSERT_TRUE( archive.GetFile( "new.txt", "wb" ).IsNULL() );
        std::string text;
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v2\n" == text );
        ASSERT_FALSE( archive.FileExists( "new.txt" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: several threads read and list at once" )
    try
    {
        CTestGitRepo repo( "vfsgit_threads" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-threads" ) );

        CConcurrentReader a( archive, info, 0 ), b( archive, info, 1 ), c( archive, info, 2 );
        ASSERT_TRUE( a.Activate( GUCEF_NULL ) && b.Activate( GUCEF_NULL ) && c.Activate( GUCEF_NULL ) );
        for ( UInt32 waited = 0; waited < 120000 && !( a.IsDone() && b.IsDone() && c.IsDone() ); waited += 10 )
            MT::ThreadDelay( 10 );
        ASSERT_TRUE( a.IsDone() && b.IsDone() && c.IsDone() );
        ASSERT_TRUE( 0 == a.GetFailures() && 0 == b.GetFailures() && 0 == c.GetFailures() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Read: files that are open when the archive is unloaded fail instead of reading on" )
    try
    {
        CTestGitRepo repo( "vfsgit_unload" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-unload" ) );
        VFS::TBasicVfsResourcePtr file = archive.GetFile( "big.bin", "rb" );
        ASSERT_TRUE( !file.IsNULL() && !file->GetAccess().IsNULL() );
        CORE::CDynamicBuffer first;
        first.SetBufferSize( 1025, false );
        ASSERT_TRUE( 1024 == file->GetAccess()->Read( first.GetBufferPtr(), 1, 1024 ) );
        ASSERT_TRUE( archive.UnloadArchive() );
        CORE::CDynamicBuffer second;
        second.SetBufferSize( 1024 * 1024 + 1, false );
        ASSERT_TRUE( 1024 * 1024 != file->GetAccess()->Read( second.GetBufferPtr(), 1, 1024 * 1024 ) );
        ASSERT_FALSE( archive.FileExists( "README.md" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestVersions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Versions: every branch, tag and commit of the history is listed; the directory .versions serves their trees" )
    try
    {
        CTestGitRepo repo( "vfsgit_versions" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-versions" ) );

        VFSPLUGIN::GIT::TGitVersionVector versions;
        CORE::CString failure;
        ASSERT_TRUE( archive.ListVersions( versions, failure ) );
        UInt32 branches = 0, tags = 0, commits = 0;
        bool sawMain = false, sawFeature = false, sawV1 = false, sawV2 = false, newestFirst = false;
        for ( size_t i = 0; i < versions.size(); ++i )
        {
            const TGitVersion& v = versions[ i ];
            switch ( v.kind )
            {
                case TGitVersion::KIND_BRANCH: ++branches; break;
                case TGitVersion::KIND_TAG: ++tags; break;
                default: ++commits; break;
            }
            if ( TGitVersion::KIND_BRANCH == v.kind && "main" == v.name ) sawMain = ( v.commit == info.commit2 );
            if ( TGitVersion::KIND_BRANCH == v.kind && "feature~x" == v.name ) sawFeature = ( v.commit == info.commitFeature );
            if ( TGitVersion::KIND_TAG == v.kind && "v1.0" == v.name ) sawV1 = ( v.commit == info.commit1 );
            if ( TGitVersion::KIND_TAG == v.kind && "v2.0" == v.name ) sawV2 = ( v.commit == info.commit2 );     // the annotated tag peels to its commit
            if ( TGitVersion::KIND_COMMIT == v.kind && v.commit == info.commit2 && "second" == v.subject && v.timeUtcMs > 0 ) newestFirst = ( 0 == commits - 1 );
        }
        ASSERT_TRUE( 2 == branches && 2 == tags && 2 == commits );
        ASSERT_TRUE( sawMain && sawFeature && sawV1 && sawV2 && newestFirst );

        // the trees of the versions, next to the tree that is served
        ASSERT_TRUE( archive.DirExists( ".versions" ) );
        ASSERT_TRUE( ListDirs( archive, ".versions", false ) == MakeSet( "main", "feature~x", "v1.0", "v2.0" ) );
        ASSERT_FALSE( ListDirs( archive, "", false ).count( ".versions" ) > 0 );
        std::string text;
        ASSERT_TRUE( ReadText( archive, ".versions/v1.0/README.md", text ) && "hello v1\n" == text );
        ASSERT_TRUE( ReadText( archive, ".versions/v2.0/README.md", text ) && "hello v2\n" == text );
        ASSERT_TRUE( ReadText( archive, ".versions/feature~x/feature.txt", text ) && "the feature\n" == text );
        ASSERT_TRUE( archive.FileExists( ".versions/v1.0/docs/guide.txt" ) );
        ASSERT_FALSE( archive.FileExists( ".versions/v2.0/docs/guide.txt" ) );
        ASSERT_TRUE( archive.DirExists( ".versions/v1.0" ) );
        ASSERT_TRUE( archive.DirExists( ".versions/v1.0/docs" ) );
        ASSERT_TRUE( ListFiles( archive, ".versions/v1.0", false ) == MakeSet( "README.md", "big.bin", "run.sh", "empty.txt", "link" ) );
        const CORE::CString byCommit = ".versions/" + info.commit1 + "/docs/guide.txt";
        ASSERT_TRUE( archive.FileExists( byCommit ) );
        ASSERT_TRUE( ReadText( archive, byCommit.C_String(), text ) && "the guide\n" == text );
        ASSERT_FALSE( archive.DirExists( ".versions/no-such-version" ) );
        ASSERT_FALSE( archive.FileExists( ".versions/v1.0/nope.txt" ) );

        // a file that did not change has the same content in both versions
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, ".versions/v1.0/big.bin", content ) && SameBytes( content, info.big ) );
        ASSERT_TRUE( archive.GetFileSize( ".versions/v1.0/big.bin" ) == archive.GetFileSize( "big.bin" ) );

        // listed in the root when asked
        TGitSettings listed = LocalSettings( repo );
        listed.listVersionsDirectory = true;
        TGitArchive listedArchive;
        ASSERT_TRUE( listedArchive.LoadArchive( listed, "git-versions-listed" ) );
        ASSERT_TRUE( ListDirs( listedArchive, "", false ).count( ".versions" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Versions: the archive moves to another ref and keeps its tree when the ref does not exist" )
    try
    {
        CTestGitRepo repo( "vfsgit_switch" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( LocalSettings( repo ), "git-switch" ) );
        std::string text;
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v2\n" == text );
        ASSERT_FALSE( archive.FileExists( "docs/guide.txt" ) );

        CORE::CString failure;
        ASSERT_TRUE( archive.SwitchVersion( "v1.0", failure ) );
        ASSERT_TRUE( archive.GetCommit() == info.commit1 );
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v1\n" == text );
        ASSERT_TRUE( archive.FileExists( "docs/guide.txt" ) );
        ASSERT_FALSE( archive.FileExists( "src/extra.cpp" ) );

        ASSERT_FALSE( archive.SwitchVersion( "no-such-ref", failure ) );
        ASSERT_FALSE( failure.IsNULLOrEmpty() );
        ASSERT_TRUE( archive.GetCommit() == info.commit1 );
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v1\n" == text );

        ASSERT_TRUE( archive.SwitchVersion( "feature/x", failure ) );
        ASSERT_TRUE( archive.FileExists( "feature.txt" ) );
        ASSERT_TRUE( archive.SwitchVersion( "main", failure ) );
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v2\n" == text );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: a branch that moved is followed; a tag and a commit stay" )
    try
    {
        CTestGitRepo repo( "vfsgit_refresh" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( repo, info ) );

        TGitArchive branch;
        ASSERT_TRUE( branch.LoadArchive( LocalSettings( repo, "main" ), "git-refresh-main" ) );
        TGitArchive head;
        ASSERT_TRUE( head.LoadArchive( LocalSettings( repo ), "git-refresh-head" ) );
        TGitArchive tag;
        ASSERT_TRUE( tag.LoadArchive( LocalSettings( repo, "v2.0" ), "git-refresh-tag" ) );
        TGitArchive commit;
        ASSERT_TRUE( commit.LoadArchive( LocalSettings( repo, info.commit2.C_String() ), "git-refresh-commit" ) );

        CORE::CString reason;
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == branch.RefreshWithResult( reason ) );

        std::string text;
        ASSERT_TRUE( ReadText( branch, "README.md", text ) && "hello v2\n" == text );

        ASSERT_TRUE( repo.WriteText( "README.md", "hello v3\n" ) );
        const CORE::CString commit3 = repo.Commit( "third" );
        ASSERT_FALSE( commit3.IsNULLOrEmpty() );

        // nothing changes by itself
        ASSERT_TRUE( ReadText( branch, "README.md", text ) && "hello v2\n" == text );
        ASSERT_TRUE( VFS::REFRESH_CHANGED == branch.RefreshWithResult( reason ) );
        ASSERT_TRUE( branch.GetCommit() == commit3 );
        ASSERT_TRUE( ReadText( branch, "README.md", text ) && "hello v3\n" == text );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == branch.RefreshWithResult( reason ) );

        ASSERT_TRUE( VFS::REFRESH_CHANGED == head.RefreshWithResult( reason ) );
        ASSERT_TRUE( head.GetCommit() == commit3 );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == tag.RefreshWithResult( reason ) );
        ASSERT_TRUE( tag.GetCommit() == info.commit2 );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == commit.RefreshWithResult( reason ) );
        ASSERT_TRUE( ReadText( commit, "README.md", text ) && "hello v2\n" == text );

        // a branch that is gone cannot be mounted
        ASSERT_TRUE( repo.Git( MakeArgs( "checkout", "--quiet", "--detach", "HEAD" ) ) );
        ASSERT_TRUE( repo.Git( MakeArgs( "branch", "-q", "-D", "feature/x" ) ) );
        TGitArchive gone;
        ASSERT_FALSE( gone.LoadArchive( LocalSettings( repo, "feature/x" ), "git-refresh-gone" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCredentials( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Credentials: taken out of a URL, kept out of saved settings, handed to git through the environment only" )
    try
    {
        TGitSettings settings;
        settings.repository = "https://alice:s3cret%21@git.example.invalid:8443/team/repo.git";
        settings.Normalize();
        ASSERT_TRUE( "https://git.example.invalid:8443/team/repo.git" == settings.repository );
        ASSERT_TRUE( "alice" == settings.username );
        ASSERT_TRUE( "s3cret!" == settings.token );
        ASSERT_TRUE( settings.IsRemote() );

        CORE::CValueList saved;
        settings.SaveToValueList( saved );
        CORE::CVariant value;
        ASSERT_FALSE( saved.TryGetValue( TGitSettings::KeyToken, value ) );
        ASSERT_FALSE( saved.TryGetValue( TGitSettings::KeyUsername, value ) );
        ASSERT_TRUE( saved.TryGetValue( TGitSettings::KeyRepository, value ) );
        ASSERT_TRUE( "https://git.example.invalid:8443/team/repo.git" == value.AsString( "", true ) );
        ASSERT_TRUE( "https://git.example.invalid:8443/team/repo.git" == settings.GetSafeRepository() );

        VFSPLUGIN::GIT::CGitCliRepository repository( settings );
        const CORE::CProcess::TStringMap env = repository.BuildEnvironment();
        const CORE::CString expected = "Authorization: Basic " + CORE::Base64Encode( CORE::CString( "alice:s3cret!" ) );
        ASSERT_TRUE( env.count( "GIT_CONFIG_VALUE_0" ) > 0 && expected == env.find( "GIT_CONFIG_VALUE_0" )->second );
        ASSERT_TRUE( "http.https://git.example.invalid:8443/.extraHeader" == env.find( "GIT_CONFIG_KEY_0" )->second );
        ASSERT_TRUE( "0" == env.find( "GIT_TERMINAL_PROMPT" )->second );
        for ( CORE::CProcess::TStringMap::const_iterator i = env.begin(); i != env.end(); ++i )
            ASSERT_TRUE( i->second.HasSubstr( "s3cret" ) < 0 );
        ASSERT_TRUE( repository.Scrub( "fatal: could not read s3cret! from the server" ).HasSubstr( "s3cret" ) < 0 );

        // the environment is the other source
        TGitSettings fromEnvironment;
        fromEnvironment.repository = "https://git.example.invalid/x.git";
        fromEnvironment.tokenEnv = "GUCEF_GIT_TEST_TOKEN_VAR";
        fromEnvironment.usernameEnv = "GUCEF_GIT_TEST_USER_VAR";
        CORE::SetEnv( "GUCEF_GIT_TEST_TOKEN_VAR", "envtoken123" );
        CORE::SetEnv( "GUCEF_GIT_TEST_USER_VAR", "bob" );
        VFSPLUGIN::GIT::CGitCliRepository envRepository( fromEnvironment );
        const CORE::CProcess::TStringMap envEnv = envRepository.BuildEnvironment();
        ASSERT_TRUE( envEnv.count( "GIT_CONFIG_VALUE_0" ) > 0 );
        ASSERT_TRUE( ( "Authorization: Basic " + CORE::Base64Encode( CORE::CString( "bob:envtoken123" ) ) ) == envEnv.find( "GIT_CONFIG_VALUE_0" )->second );
        ASSERT_TRUE( envRepository.Scrub( "x envtoken123 y" ).HasSubstr( "envtoken123" ) < 0 );
        CORE::UnsetEnv( "GUCEF_GIT_TEST_TOKEN_VAR" );
        CORE::UnsetEnv( "GUCEF_GIT_TEST_USER_VAR" );

        // no credentials, no header; a local repository never gets one
        TGitSettings plain;
        plain.repository = "https://git.example.invalid/x.git";
        plain.tokenEnv = "GUCEF_GIT_TEST_UNSET_VAR";
        ASSERT_TRUE( 0 == VFSPLUGIN::GIT::CGitCliRepository( plain ).BuildEnvironment().count( "GIT_CONFIG_COUNT" ) );
        TGitSettings local;
        local.repository = "/some/path";
        local.token = "tok3n";
        ASSERT_TRUE( 0 == VFSPLUGIN::GIT::CGitCliRepository( local ).BuildEnvironment().count( "GIT_CONFIG_COUNT" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: a path is local, a URL is remote, and the values survive a save and a load" )
    try
    {
        TGitSettings settings;
        settings.repository = "/home/x/repo";
        ASSERT_FALSE( settings.IsRemote() );
        settings.repository = "C:\\work\\repo";
        ASSERT_FALSE( settings.IsRemote() );
        settings.repository = "file:///x/repo";
        ASSERT_TRUE( settings.IsRemote() );
        settings.repository = "ssh://git@host/x.git";
        ASSERT_TRUE( settings.IsRemote() );
        settings.repository = "git@host:team/x.git";
        ASSERT_TRUE( settings.IsRemote() );

        TGitSettings original;
        original.repository = "https://host/x.git";
        original.ref = "release/1";
        original.subdirectory = "\\a\\b/";
        original.lazyBlobs = false;
        original.maxVersions = 7;
        original.listVersionsDirectory = true;
        original.cacheFolder = "/tmp/cache";
        original.Normalize();
        ASSERT_TRUE( "a/b" == original.subdirectory );
        CORE::CValueList saved;
        original.SaveToValueList( saved );
        TGitSettings loaded;
        loaded.LoadFromValueList( saved );
        ASSERT_TRUE( loaded.repository == original.repository && loaded.ref == original.ref && loaded.subdirectory == original.subdirectory );
        ASSERT_TRUE( !loaded.lazyBlobs && 7 == loaded.maxVersions && loaded.listVersionsDirectory && loaded.cacheFolder == original.cacheFolder );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformGitArchiveTests( void )
{GUCEF_TRACE;

    if ( !IsGitAvailable() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "vfspluginGIT_TestApp: the git program is not available: the tests cannot run" );
        GUCEF_TESTFW_TESTCASE( "The git program is available" )
        ASSERT_TRUE( false );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }
    TestMounting();
    TestReading();
    TestVersions();
    TestCredentials();
}
