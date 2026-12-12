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
#include <string.h>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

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

/** The output of git in the directory, trimmed; empty when git failed */
std::string
GitOut( const CORE::CString& dir, const TArgs& args )
{GUCEF_TRACE;

    std::string output;
    if ( !RunGit( dir, args, &output ) )
        return std::string();
    return Trimmed( output );
}

std::string
GitOut( const CORE::CString& dir, const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL )
{GUCEF_TRACE;

    return GitOut( dir, MakeArgs( a, b, c, d, e ) );
}

/** The content of 'branch:path' of a repository, as the text git shows */
std::string
GitShow( const CORE::CString& repo, const std::string& branch, const std::string& path )
{GUCEF_TRACE;

    std::string output;
    if ( !RunGit( repo, MakeArgs( "show", ( branch + ":" + path ).c_str() ), &output ) )
        return "<absent>";
    return output;
}

bool
GitHasFile( const CORE::CString& repo, const std::string& branch, const std::string& path )
{GUCEF_TRACE;

    return RunGit( repo, MakeArgs( "cat-file", "-e", ( branch + ":" + path ).c_str() ) );
}

UInt32
CommitCount( const CORE::CString& repo, const std::string& branch )
{GUCEF_TRACE;

    return (UInt32) ::strtoul( GitOut( repo, "rev-list", "--count", branch.c_str() ).c_str(), GUCEF_NULL, 10 );
}

UInt32
FileCount( const CORE::CString& repo, const std::string& branch )
{GUCEF_TRACE;

    std::string output;
    if ( !RunGit( repo, MakeArgs( "ls-tree", "-r", "--name-only", branch.c_str() ), &output ) )
        return 0;
    UInt32 lines = 0;
    for ( size_t i = 0; i < output.size(); ++i )
    {
        if ( '\n' == output[ i ] )
            ++lines;
    }
    return lines;
}

bool
StoreText( VFS::CArchive& archive, const char* path, const char* text, bool overwrite = true )
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    data.Append( text, (UInt32) ::strlen( text ) );
    return archive.StoreAsFile( path, data, 0, overwrite );
}

/** Whether a file with the text exists below the directory: false also where grep is not available */
bool
TreeHasText( const CORE::CString& dir, const std::string& text )
{GUCEF_TRACE;

    CORE::CProcess grep;
    if ( !grep.LaunchWithPipes( "grep", MakeArgs( "-r", "-l", "-a", "-F", "--", text.c_str(), dir.C_String() ), true, true, true ) )
        return false;
    grep.CloseStdinPipe();
    std::string found;
    char buffer[ 1024 ];
    while ( grep.GetStdoutPipe()->WaitForData( 200 ) )
    {
        const UInt32 got = grep.GetStdoutPipe()->ReadSome( buffer, sizeof( buffer ) );
        if ( 0 == got )
            break;
        found.append( buffer, got );
    }
    Int32 code = -1;
    grep.WaitForExit( 10000, code );
    return 0 == code || !found.empty();
}

/** The backends that this build has */
std::vector< std::string >
Backends( void )
{GUCEF_TRACE;

    std::vector< std::string > backends;
    backends.push_back( "git" );
    if ( TGitRepository::IsLibgit2Available() )
        backends.push_back( "libgit2" );
    return backends;
}

/** A bare repository with one commit: made from a work tree repository by cloning it */
class CBareFixture
{
    public:

    CBareFixture( const char* name, const char* sub = "repo.git" )
        : m_source( ( std::string( name ) + "_src" ).c_str() )
        , m_dir( ( std::string( name ) + "_bare" ).c_str() )
        , m_path()
        , m_branch()
        , m_initial()
        , m_ok( false )
    {GUCEF_TRACE;

        if ( !m_source.IsUsable() )
            return;
        bool ok = m_source.WriteText( "README.md", "hello\n" ) && m_source.WriteText( "src/a.txt", "a\n" ) && m_source.WriteText( "docs/guide.txt", "guide\n" ) && m_source.WriteText( "conf.txt", "base\n" );
        m_initial = m_source.Commit( "initial" );
        m_branch = GitOut( m_source.GetPath(), "rev-parse", "--abbrev-ref", "HEAD" );
        m_path = CORE::CombinePath( m_dir.GetPath(), sub );
        ok = ok && !m_initial.IsNULLOrEmpty() && RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", m_source.GetPath().C_String(), m_path.C_String() ) );
        m_ok = ok;
    }

    bool IsOk( void ) const { return m_ok; }
    const CORE::CString& GetPath( void ) const { return m_path; }
    const CORE::CString& GetRoot( void ) const { return m_dir.GetPath(); }
    const std::string& GetBranch( void ) const { return m_branch; }
    const CORE::CString& GetInitial( void ) const { return m_initial; }
    CORE::CString GetFileUrl( void ) const { return "file://" + m_path; }
    CTestGitRepo& GetSource( void ) { return m_source; }

    /** Another writer: a clone of the bare repository that commits a file and pushes it, which moves the branch of the bare repository */
    bool OtherWriterPushes( const char* path, const char* text, const char* clonePrefix )
    {GUCEF_TRACE;

        TESTFW::CScopedTestDir work( clonePrefix );
        const CORE::CString clone = CORE::CombinePath( work.GetPath(), "clone" );
        if ( !RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", m_path.C_String(), clone.C_String() ) ) )
            return false;
        {
            const CORE::CString file = CORE::CombinePath( clone, path );
            CORE::CreateDirs( CORE::StripFilename( file ) );
            CORE::CFileAccess out( file, "wb" );
            out.Write( text, 1, (UInt32) ::strlen( text ) );
        }
        CORE::CProcess::TStringMap env;
        env[ "GIT_AUTHOR_NAME" ] = "Other"; env[ "GIT_AUTHOR_EMAIL" ] = "other@localhost";
        env[ "GIT_COMMITTER_NAME" ] = "Other"; env[ "GIT_COMMITTER_EMAIL" ] = "other@localhost";
        return RunGit( clone, MakeArgs( "add", "-A" ) ) &&
               RunGit( clone, MakeArgs( "commit", "--quiet", "-m", "other writer" ), GUCEF_NULL, &env ) &&
               RunGit( clone, MakeArgs( "push", "--quiet", "origin", ( m_branch + ":" + m_branch ).c_str() ) );
    }

    private:

    CTestGitRepo m_source;
    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_path;
    std::string m_branch;
    CORE::CString m_initial;
    bool m_ok;
};

TGitSettings
WriteSettings( const std::string& backend, const CORE::CString& repository, const std::string& branch )
{GUCEF_TRACE;

    TGitSettings settings;
    settings.repository = repository;
    settings.branch = branch.c_str();
    settings.writeable = true;
    settings.backend = backend.c_str();
    settings.commandTimeoutMs = 60000;
    settings.maxCommitRetries = 40;
    return settings;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE CASES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
BasicWrites( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: basic writes with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_basic" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString repo = fixture.GetPath();
    const UInt32 before = CommitCount( repo, branch );

    {
        TGitSettings settings = WriteSettings( backend, repo, branch );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-write" ) );
        ASSERT_TRUE( archive.IsWriteable() );

        // a new file in new directories
        ASSERT_TRUE( StoreText( archive, "new/dir/file.txt", "first\n" ) );
        ASSERT_TRUE( archive.FileExists( "new/dir/file.txt" ) );
        ASSERT_TRUE( archive.DirExists( "new/dir" ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "new/dir/file.txt", content ) && SameBytes( content, 0, "first\n", 6 ) );
        ASSERT_TRUE( GitShow( repo, branch, "new/dir/file.txt" ) == "first\n" );
        ASSERT_TRUE( CommitCount( repo, branch ) == before + 1 );
        ASSERT_TRUE( archive.GetCommit() == GitOut( repo, "rev-parse", branch.c_str() ).c_str() );

        // the author and the message of the commit are the generic defaults
        ASSERT_TRUE( GitOut( repo, "log", "-1", "--format=%an|%ae|%cn|%s", branch.c_str() ) == "GUCEF VFS|gucef-vfs@localhost|GUCEF VFS|VFS: store new/dir/file.txt" );

        // an existing file is not replaced unless asked to
        ASSERT_FALSE( StoreText( archive, "new/dir/file.txt", "second\n", false ) );
        ASSERT_TRUE( GitShow( repo, branch, "new/dir/file.txt" ) == "first\n" );
        ASSERT_TRUE( StoreText( archive, "new/dir/file.txt", "second\n", true ) );
        ASSERT_TRUE( GitShow( repo, branch, "new/dir/file.txt" ) == "second\n" );

        // a delete and a move
        ASSERT_TRUE( archive.DeleteFile( "src/a.txt" ) );
        ASSERT_FALSE( archive.FileExists( "src/a.txt" ) );
        ASSERT_FALSE( GitHasFile( repo, branch, "src/a.txt" ) );
        ASSERT_FALSE( archive.DirExists( "src" ) );
        const std::string readmeBlob = GitOut( repo, "rev-parse", ( branch + ":README.md" ).c_str() );
        ASSERT_TRUE( archive.MoveFile( "README.md", "docs/README.md", false ) );
        ASSERT_FALSE( GitHasFile( repo, branch, "README.md" ) );
        ASSERT_TRUE( GitOut( repo, "rev-parse", ( branch + ":docs/README.md" ).c_str() ) == readmeBlob );
        ASSERT_FALSE( archive.MoveFile( "docs/README.md", "docs/guide.txt", false ) );
        ASSERT_TRUE( GitShow( repo, branch, "docs/guide.txt" ) == "guide\n" );
        ASSERT_TRUE( CommitCount( repo, branch ) == before + 4 );
        ASSERT_TRUE( GitOut( repo, "log", "-1", "--format=%s", branch.c_str() ) == "VFS: move docs/README.md, README.md" || GitOut( repo, "log", "-1", "--format=%s", branch.c_str() ) == "VFS: move README.md, docs/README.md" );

    }

    // a read only mount refuses writes
    {
        TGitSettings settings = WriteSettings( backend, repo, branch );
        settings.writeable = false;
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-readonly" ) );
        ASSERT_FALSE( archive.IsWriteable() );
        ASSERT_FALSE( StoreText( archive, "refused.txt", "x" ) );
        ASSERT_FALSE( archive.DeleteFile( "docs/guide.txt" ) );
        ASSERT_FALSE( archive.MoveFile( "docs/guide.txt", "g.txt", true ) );
        ASSERT_FALSE( GitHasFile( repo, branch, "refused.txt" ) );
    }
}

/*-------------------------------------------------------------------------*/

void
Refusals( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: refusals with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_refuse" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString repo = fixture.GetPath();
    ASSERT_TRUE( RunGit( repo, MakeArgs( "tag", "v1", branch.c_str() ) ) );

    // a tag and a commit id are never written to
    {
        TGitSettings settings = WriteSettings( backend, repo, "" );
        settings.ref = "v1";
        TGitArchive archive;
        ASSERT_FALSE( archive.LoadArchive( settings, "git-tag" ) );
        ASSERT_TRUE( archive.GetLastLoadFailureReason().HasSubstr( "tag" ) >= 0 );
        settings.ref = fixture.GetInitial();
        TGitArchive byId;
        ASSERT_FALSE( byId.LoadArchive( settings, "git-id" ) );
        ASSERT_TRUE( byId.GetLastLoadFailureReason().HasSubstr( "commit" ) >= 0 );
        settings.ref.Clear();
        settings.branch = "v1";
        TGitArchive byTagBranch;
        ASSERT_FALSE( byTagBranch.LoadArchive( settings, "git-tag-branch" ) );
        settings.branch.Clear();
        TGitArchive none;
        ASSERT_FALSE( none.LoadArchive( settings, "git-none" ) );
        // the same tag is fine to read
        settings.writeable = false;
        settings.ref = "v1";
        TGitArchive reader;
        ASSERT_TRUE( reader.LoadArchive( settings, "git-tag-read" ) );
        ASSERT_FALSE( reader.IsWriteable() );
    }

    // the versions are read only, a name that git does not allow is refused
    {
        TGitSettings settings = WriteSettings( backend, repo, branch );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-versions" ) );
        ASSERT_FALSE( StoreText( archive, ( ".versions/" + branch + "/x.txt" ).c_str(), "x" ) );
        ASSERT_TRUE( archive.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_NOT_WRITEABLE );
        ASSERT_FALSE( StoreText( archive, "a/../../escape.txt", "x" ) );
        ASSERT_FALSE( StoreText( archive, ".git/config", "x" ) );
        ASSERT_FALSE( StoreText( archive, "README.md/inside.txt", "x" ) );       // a file is the parent
        ASSERT_FALSE( StoreText( archive, "docs", "x" ) );                       // a directory is in the way
        ASSERT_FALSE( archive.DeleteFile( "docs" ) );
        ASSERT_TRUE( CommitCount( repo, branch ) == 1 );
        TGitSettings badBranch = WriteSettings( backend, repo, "bad..name" );
        TGitArchive bad;
        ASSERT_FALSE( bad.LoadArchive( badBranch, "git-bad-branch" ) );
        TGitSettings headBranch = WriteSettings( backend, repo, "HEAD" );
        TGitArchive head;
        ASSERT_FALSE( head.LoadArchive( headBranch, "git-head-branch" ) );
    }

    // a branch that does not exist yet is made from HEAD by the first commit
    {
        TGitSettings settings = WriteSettings( backend, repo, "vfs-new" );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-new-branch" ) );
        ASSERT_FALSE( GitHasFile( repo, "vfs-new", "README.md" ) );
        ASSERT_TRUE( StoreText( archive, "made.txt", "made\n" ) );
        ASSERT_TRUE( GitOut( repo, "rev-parse", "vfs-new~1" ) == fixture.GetInitial().C_String() );
        ASSERT_TRUE( GitShow( repo, "vfs-new", "made.txt" ) == "made\n" );
        ASSERT_TRUE( GitShow( repo, "vfs-new", "README.md" ) == "hello\n" );
        ASSERT_TRUE( GitOut( repo, "rev-parse", branch.c_str() ) == fixture.GetInitial().C_String() );
    }

    // a branch that is checked out in a work tree is not moved under it
    {
        CTestGitRepo local( "vfsgit_w_checkedout" );
        ASSERT_TRUE( local.IsUsable() );
        ASSERT_TRUE( local.WriteText( "a.txt", "a\n" ) );
        ASSERT_FALSE( local.Commit( "one" ).IsNULLOrEmpty() );
        const std::string checkedOut = GitOut( local.GetPath(), "rev-parse", "--abbrev-ref", "HEAD" );
        TGitSettings settings = WriteSettings( backend, local.GetPath(), checkedOut );
        TGitArchive refused;
        ASSERT_FALSE( refused.LoadArchive( settings, "git-checked-out" ) );
        ASSERT_TRUE( refused.GetLastLoadFailureReason().HasSubstr( "checked out" ) >= 0 );
        ASSERT_TRUE( local.CreateBranch( "side" ) && local.Checkout( checkedOut.c_str() ) );
        settings.branch = "side";
        TGitArchive allowed;
        ASSERT_TRUE( allowed.LoadArchive( settings, "git-other-branch" ) );
        ASSERT_TRUE( StoreText( allowed, "b.txt", "b\n" ) );
        ASSERT_TRUE( GitShow( local.GetPath(), "side", "b.txt" ) == "b\n" );
        ASSERT_FALSE( GitHasFile( local.GetPath(), checkedOut, "b.txt" ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CommitSettingsAndModes( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: commit settings and modes with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_modes" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString repo = fixture.GetPath();

    // author from the environment, the message from the template
    {
        CORE::SetEnv( "GUCEF_GIT_AUTHOR_NAME", "Env Author" );
        CORE::SetEnv( "GUCEF_GIT_AUTHOR_EMAIL", "env.author@example.invalid" );
        TGitSettings settings = WriteSettings( backend, repo, branch );
        settings.commitMessageTemplate = "chore({action}): {count} file(s), first {path}";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-env-author" ) );
        ASSERT_TRUE( StoreText( archive, "env.txt", "env\n" ) );
        ASSERT_TRUE( GitOut( repo, "log", "-1", "--format=%an|%ae|%s", branch.c_str() ) == "Env Author|env.author@example.invalid|chore(store): 1 file(s), first env.txt" );
        CORE::UnsetEnv( "GUCEF_GIT_AUTHOR_NAME" );
        CORE::UnsetEnv( "GUCEF_GIT_AUTHOR_EMAIL" );
        // the settings win over the environment
        settings.authorName = "Setting Author";
        settings.authorEmail = "setting@example.invalid";
        TGitArchive second;
        ASSERT_TRUE( second.LoadArchive( settings, "git-setting-author" ) );
        ASSERT_TRUE( StoreText( second, "set.txt", "set\n" ) );
        ASSERT_TRUE( GitOut( repo, "log", "-1", "--format=%an|%ae", branch.c_str() ) == "Setting Author|setting@example.invalid" );
    }

    // onFlush: a commit when the handle is flushed, and CommitPending() for what is not
    {
        UInt32 count = CommitCount( repo, branch );
        TGitSettings settings = WriteSettings( backend, repo, branch );
        settings.commitMode = "onFlush";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-on-flush" ) );
        {
            VFS::TBasicVfsResourcePtr file = archive.GetFile( "flush/a.txt", "wb", 0, true );
            ASSERT_FALSE( file.IsNULL() );
            if ( !file.IsNULL() )
            {
                CORE::IOAccessPtr access = file->GetAccess();
                ASSERT_TRUE( 4 == access->Write( "abc\n", 1, 4 ) );
                ASSERT_TRUE( CommitCount( repo, branch ) == count );
                access->Flush();
                ASSERT_TRUE( CommitCount( repo, branch ) == count + 1 );
                ASSERT_TRUE( GitShow( repo, branch, "flush/a.txt" ) == "abc\n" );
            }
        }
        // closed again with the same content: no new commit
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 1 );
        ASSERT_TRUE( StoreText( archive, "flush/b.txt", "b\n" ) );
        ASSERT_TRUE( StoreText( archive, "flush/c.txt", "c\n" ) );
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 1 );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "flush/c.txt", content ) );        // the working view shows what is not committed
        ASSERT_TRUE( archive.CommitPending() );
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 2 );
        ASSERT_TRUE( GitShow( repo, branch, "flush/c.txt" ) == "c\n" );
        ASSERT_TRUE( archive.CommitPending() );     // nothing to do
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 2 );
    }

    // onUnmount: one commit for everything when the archive is unloaded
    {
        const UInt32 count = CommitCount( repo, branch );
        TGitSettings settings = WriteSettings( backend, repo, branch );
        settings.commitMode = "onUnmount";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-on-unmount" ) );
        ASSERT_TRUE( StoreText( archive, "unmount/1.txt", "1\n" ) );
        ASSERT_TRUE( StoreText( archive, "unmount/2.txt", "2\n" ) );
        ASSERT_TRUE( archive.DeleteFile( "conf.txt" ) );
        ASSERT_FALSE( archive.FileExists( "conf.txt" ) );
        ASSERT_TRUE( archive.FileExists( "unmount/2.txt" ) );
        ASSERT_TRUE( 2 == ListFiles( archive, "unmount", false ).size() );
        ASSERT_TRUE( CommitCount( repo, branch ) == count );
        archive.UnloadArchive();
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 1 );
        ASSERT_TRUE( GitShow( repo, branch, "unmount/2.txt" ) == "2\n" );
        ASSERT_FALSE( GitHasFile( repo, branch, "conf.txt" ) );
        ASSERT_TRUE( GitOut( repo, "log", "-1", "--format=%s", branch.c_str() ).find( "3 more" ) == std::string::npos );
    }

    // perWrite with a batching window: the writes of a window share one commit
    {
        const UInt32 count = CommitCount( repo, branch );
        TGitSettings settings = WriteSettings( backend, repo, branch );
        settings.commitBatchWindowMs = 400;
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-window" ) );
        for ( int i = 0; i < 5; ++i )
            ASSERT_TRUE( StoreText( archive, ( "window/" + CORE::ToString( i ).STL_String() + ".txt" ).c_str(), "w\n" ) );
        ASSERT_TRUE( CommitCount( repo, branch ) == count );
        for ( int wait = 0; wait < 100 && CommitCount( repo, branch ) == count; ++wait )
            MT::ThreadDelay( 100 );
        ASSERT_TRUE( CommitCount( repo, branch ) == count + 1 );
        ASSERT_TRUE( GitOut( repo, "ls-tree", "--name-only", ( branch + ":window" ).c_str() ).find( "4.txt" ) != std::string::npos );
        ASSERT_TRUE( 1 == archive.GetWriter()->GetCommitCount() );
    }
}

/*-------------------------------------------------------------------------*/

/** A thread that stores files into an archive */
class CWriterThread : public MT::CActiveObject
{
    public:

    CWriterThread( TGitArchive& archive, const std::string& prefix, UInt32 count )
        : MT::CActiveObject(), m_archive( archive ), m_prefix( prefix ), m_count( count ), m_done( 0 ), m_failures( 0 ) {}
    virtual ~CWriterThread() GUCEF_VIRTUAL_OVERRIDE { Deactivate( false, true ); }
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return this; }

    bool IsDone( void ) const { return 0 != m_done.Load(); }
    UInt32 GetFailures( void ) const { return m_failures.Load(); }

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( UInt32 i = 0; i < m_count; ++i )
        {
            const std::string path = m_prefix + "/" + CORE::ToString( i ).STL_String() + ".txt";
            const std::string text = m_prefix + " " + CORE::ToString( i ).STL_String() + "\n";
            if ( !StoreText( m_archive, path.c_str(), text.c_str() ) )
                ++m_failures;
        }
        m_done.Store( 1 );
        return true;
    }

    private:

    TGitArchive& m_archive;
    std::string m_prefix;
    UInt32 m_count;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_failures;
};

void
ConcurrentWriters( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: concurrent writers with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_race" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString repo = fixture.GetPath();
    const UInt32 filesBefore = FileCount( repo, branch );

    // three archives, each with its own view, and a fourth thread on the first one: all of them write to one branch
    TGitSettings settings = WriteSettings( backend, repo, branch );
    TGitArchive a, b, c;
    ASSERT_TRUE( a.LoadArchive( settings, "git-race-a" ) );
    ASSERT_TRUE( b.LoadArchive( settings, "git-race-b" ) );
    ASSERT_TRUE( c.LoadArchive( settings, "git-race-c" ) );
    {
        CWriterThread ta( a, "ra", 8 ), tb( b, "rb", 8 ), tc( c, "rc", 8 ), ta2( a, "ra2", 8 );
        ASSERT_TRUE( ta.Activate() && tb.Activate() && tc.Activate() && ta2.Activate() );
        for ( int wait = 0; wait < 6000 && !( ta.IsDone() && tb.IsDone() && tc.IsDone() && ta2.IsDone() ); ++wait )
            MT::ThreadDelay( 50 );
        ASSERT_TRUE( ta.IsDone() && tb.IsDone() && tc.IsDone() && ta2.IsDone() );
        ASSERT_TRUE( 0 == ta.GetFailures() && 0 == tb.GetFailures() && 0 == tc.GetFailures() && 0 == ta2.GetFailures() );
    }
    ASSERT_TRUE( FileCount( repo, branch ) == filesBefore + 32 );
    ASSERT_TRUE( CommitCount( repo, branch ) == 1 + 32 );
    ASSERT_TRUE( GitShow( repo, branch, "rc/7.txt" ) == "rc 7\n" );
    ASSERT_TRUE( GitShow( repo, branch, "ra2/3.txt" ) == "ra2 3\n" );
    ASSERT_TRUE( RunGit( repo, MakeArgs( "fsck", "--no-dangling", "--strict" ) ) );

    // an archive that moved on sees what the others wrote after it is refreshed
    CORE::CString failure;
    ASSERT_TRUE( VFS::REFRESH_FAILED != a.RefreshWithResult( failure ) );
    ASSERT_TRUE( a.FileExists( "rc/0.txt" ) && a.FileExists( "rb/7.txt" ) );

    // two writers on one file: the one that is second gets a conflict, and what it writes elsewhere goes on top
    TGitArchive first, second;
    ASSERT_TRUE( first.LoadArchive( settings, "git-conflict-first" ) );
    ASSERT_TRUE( second.LoadArchive( settings, "git-conflict-second" ) );
    ASSERT_TRUE( StoreText( first, "conf.txt", "first wins\n" ) );
    ASSERT_FALSE( StoreText( second, "conf.txt", "second loses\n" ) );
    ASSERT_TRUE( second.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_CONFLICT );
    ASSERT_TRUE( second.GetLastWriteFailure().HasSubstr( "conf.txt" ) >= 0 );
    ASSERT_TRUE( GitShow( repo, branch, "conf.txt" ) == "first wins\n" );
    CORE::CDynamicBuffer shown;
    ASSERT_TRUE( ReadArchiveFile( second, "conf.txt", shown ) && SameBytes( shown, 0, "base\n", 5 ) );       // the failed write left no trace in the view of the loser
    const UInt32 before = CommitCount( repo, branch );
    ASSERT_TRUE( StoreText( second, "elsewhere.txt", "other file\n" ) );
    ASSERT_TRUE( CommitCount( repo, branch ) == before + 1 );
    ASSERT_TRUE( GitShow( repo, branch, "conf.txt" ) == "first wins\n" );
    ASSERT_TRUE( GitShow( repo, branch, "elsewhere.txt" ) == "other file\n" );
    ASSERT_TRUE( second.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_NONE );
    // the same content from both is not a conflict
    ASSERT_TRUE( StoreText( second, "conf.txt", "first wins\n" ) );
}

/*-------------------------------------------------------------------------*/

void
LargeBlobAndRoundTrip( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: a large blob and the round trip with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_large" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString repo = fixture.GetPath();

    const UInt32 chunkSize = 1024 * 1024;
    const UInt32 chunks = 24;
    CORE::CDynamicBuffer chunk;
    CORE::CDynamicBuffer binary;
    {
        TGitSettings settings = WriteSettings( backend, repo, branch );
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-large" ) );

        VFS::TBasicVfsResourcePtr file = archive.GetFile( "large/blob.bin", "wb", 0, true );
        ASSERT_FALSE( file.IsNULL() );
        if ( file.IsNULL() )
            return;
        CORE::IOAccessPtr access = file->GetAccess();
        for ( UInt32 i = 0; i < chunks; ++i )
        {
            MakeContent( 9000 + i, chunkSize, chunk );
            ASSERT_TRUE( chunkSize == access->Write( chunk.GetConstBufferPtr(), 1, chunkSize ) );
        }
        access->Flush();
        access.Unlink();
        file.Unlink();
        ASSERT_TRUE( archive.GetFileSize( "large/blob.bin" ) == (UInt64) chunkSize * chunks );
        ASSERT_TRUE( GitOut( repo, "cat-file", "-s", ( branch + ":large/blob.bin" ).c_str() ) == CORE::ToString( chunkSize * chunks ).STL_String() );

        // reads of pieces, the first, one across a chunk border and the last
        CORE::CDynamicBuffer piece, expected;
        ASSERT_TRUE( ReadArchiveRange( archive, "large/blob.bin", 0, 4096, piece ) );
        MakeContent( 9000, chunkSize, expected );
        ASSERT_TRUE( SameBytes( piece, 0, expected.GetConstBufferPtr(), 4096 ) );
        ASSERT_TRUE( ReadArchiveRange( archive, "large/blob.bin", (UInt64) chunkSize * 5 - 100, 300, piece ) );
        CORE::CDynamicBuffer left, right;
        MakeContent( 9004, chunkSize, left );
        MakeContent( 9005, chunkSize, right );
        ASSERT_TRUE( SameBytes( piece, 0, static_cast< const char* >( left.GetConstBufferPtr() ) + chunkSize - 100, 100 ) );
        ASSERT_TRUE( SameBytes( piece, 100, right.GetConstBufferPtr(), 200 ) );
        ASSERT_TRUE( ReadArchiveRange( archive, "large/blob.bin", (UInt64) chunkSize * chunks - 64, 64, piece ) );
        MakeContent( 9000 + chunks - 1, chunkSize, expected );
        ASSERT_TRUE( SameBytes( piece, 0, static_cast< const char* >( expected.GetConstBufferPtr() ) + chunkSize - 64, 64 ) );

        // every byte value, NUL included, and an empty file
        binary.SetBufferSize( 4097, false );
        binary.SetDataSize( 4096 );
        for ( UInt32 i = 0; i < 4096; ++i )
            static_cast< unsigned char* >( binary.GetBufferPtr() )[ i ] = (unsigned char) ( i * 7 );
        ASSERT_TRUE( archive.StoreAsFile( "large/bytes.bin", binary, 0, true ) );
        CORE::CDynamicBuffer empty;
        ASSERT_TRUE( archive.StoreAsFile( "large/empty.txt", empty, 0, true ) );
        ASSERT_TRUE( archive.FileExists( "large/empty.txt" ) && 0 == archive.GetFileSize( "large/empty.txt" ) );
        ASSERT_TRUE( archive.DeleteFile( "docs/guide.txt" ) );
    }

    // the round trip: a clone of what was written has the same bytes
    TESTFW::CScopedTestDir work( "vfsgit_w_large_clone" );
    const CORE::CString clone = CORE::CombinePath( work.GetPath(), "clone" );
    ASSERT_TRUE( RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", repo.C_String(), clone.C_String() ) ) );
    {
        CORE::CFileAccess blob( CORE::CombinePath( clone, "large/blob.bin" ), "rb" );
        ASSERT_TRUE( blob.IsValid() );
        bool same = true;
        CORE::CDynamicBuffer read, expected;
        for ( UInt32 i = 0; i < chunks && same; ++i )
        {
            read.SetBufferSize( chunkSize + 1, false );
            read.SetDataSize( chunkSize );
            same = chunkSize == blob.Read( read.GetBufferPtr(), 1, chunkSize );
            MakeContent( 9000 + i, chunkSize, expected );
            same = same && SameBytes( read, expected );
        }
        ASSERT_TRUE( same );
        CORE::CFileAccess bytes( CORE::CombinePath( clone, "large/bytes.bin" ), "rb" );
        CORE::CDynamicBuffer readBytes;
        readBytes.SetBufferSize( 4097, false );
        readBytes.SetDataSize( 4096 );
        ASSERT_TRUE( 4096 == bytes.Read( readBytes.GetBufferPtr(), 1, 4096 ) && SameBytes( readBytes, binary ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( clone, "large/empty.txt" ) ) && 0 == CORE::FileSize( CORE::CombinePath( clone, "large/empty.txt" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( clone, "docs/guide.txt" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( clone, "README.md" ) ) );
    }
    // and a mount of the clone reads the same through the archive
    {
        TGitSettings settings;
        settings.repository = clone;
        settings.backend = backend.c_str();
        TGitArchive reader;
        ASSERT_TRUE( reader.LoadArchive( settings, "git-roundtrip" ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( reader, "large/bytes.bin", content ) && SameBytes( content, binary ) );
        ASSERT_TRUE( reader.GetFileSize( "large/blob.bin" ) == (UInt64) chunkSize * chunks );
    }
}

/*-------------------------------------------------------------------------*/

void
PushToBareAndLocal( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: pushes to a local bare repository with the backend " << backend );
    CBareFixture fixture( "vfsgit_w_push" );
    ASSERT_TRUE( fixture.IsOk() );
    if ( !fixture.IsOk() )
        return;
    const std::string branch = fixture.GetBranch();
    const CORE::CString remoteRepo = fixture.GetPath();

    // a clone of a remote (file://): the commit goes to the remote at once
    {
        TESTFW::CScopedTestDir cache( "vfsgit_w_push_cache" );
        TGitSettings settings = WriteSettings( backend, fixture.GetFileUrl(), branch );
        settings.cacheFolder = cache.GetPath();
        settings.pushOnCommit = true;
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-push" ) );
        ASSERT_TRUE( archive.IsWriteable() );
        ASSERT_TRUE( StoreText( archive, "pushed/one.txt", "one\n" ) );
        ASSERT_TRUE( GitShow( remoteRepo, branch, "pushed/one.txt" ) == "one\n" );
        ASSERT_TRUE( archive.GetCommit() == GitOut( remoteRepo, "rev-parse", branch.c_str() ).c_str() );

        // another writer pushed meanwhile: the next write goes on top of that
        ASSERT_TRUE( fixture.OtherWriterPushes( "theirs/file.txt", "theirs\n", "vfsgit_w_push_other" ) );
        ASSERT_TRUE( StoreText( archive, "pushed/two.txt", "two\n" ) );
        ASSERT_TRUE( GitShow( remoteRepo, branch, "pushed/two.txt" ) == "two\n" );
        ASSERT_TRUE( GitShow( remoteRepo, branch, "theirs/file.txt" ) == "theirs\n" );
        ASSERT_TRUE( archive.FileExists( "theirs/file.txt" ) );
        ASSERT_TRUE( GitOut( remoteRepo, "rev-list", "--count", "--merges", branch.c_str() ) == "0" );

        // and when they changed the very file that is written: a conflict, and the remote is not touched
        ASSERT_TRUE( fixture.OtherWriterPushes( "conf.txt", "theirs conf\n", "vfsgit_w_push_other2" ) );
        const std::string remoteTip = GitOut( remoteRepo, "rev-parse", branch.c_str() );
        ASSERT_FALSE( StoreText( archive, "conf.txt", "ours conf\n" ) );
        ASSERT_TRUE( archive.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_CONFLICT );
        ASSERT_TRUE( GitOut( remoteRepo, "rev-parse", branch.c_str() ) == remoteTip );
        ASSERT_TRUE( GitShow( remoteRepo, branch, "conf.txt" ) == "theirs conf\n" );
    }

    // a commit that is not pushed stays on the branch of the clone, and the next push takes it along
    {
        TESTFW::CScopedTestDir cache( "vfsgit_w_nopush_cache" );
        TGitSettings settings = WriteSettings( backend, fixture.GetFileUrl(), branch );
        settings.cacheFolder = cache.GetPath();
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-nopush" ) );
        const std::string remoteTip = GitOut( remoteRepo, "rev-parse", branch.c_str() );
        ASSERT_TRUE( StoreText( archive, "local/only.txt", "only\n" ) );
        ASSERT_TRUE( GitOut( remoteRepo, "rev-parse", branch.c_str() ) == remoteTip );
        ASSERT_FALSE( GitHasFile( remoteRepo, branch, "local/only.txt" ) );
        CORE::CString failure;
        archive.RefreshWithResult( failure );      // a fetch does not drop the local commit
        ASSERT_TRUE( archive.FileExists( "local/only.txt" ) );
    }

    // a local repository that pushes to its remote, and a remote that has moved: the push is rejected, nothing is forced and the branch is put back
    {
        TESTFW::CScopedTestDir localDir( "vfsgit_w_local_push" );
        const CORE::CString local = CORE::CombinePath( localDir.GetPath(), "local.git" );
        ASSERT_TRUE( RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", remoteRepo.C_String(), local.C_String() ) ) );
        ASSERT_TRUE( RunGit( local, MakeArgs( "remote", "remove", "origin" ) ) );
        ASSERT_TRUE( RunGit( local, MakeArgs( "remote", "add", "upstream", remoteRepo.C_String() ) ) );
        TGitSettings settings = WriteSettings( backend, local, branch );
        settings.pushOnCommit = true;
        settings.pushRemote = "upstream";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-local-push" ) );
        ASSERT_TRUE( StoreText( archive, "up/one.txt", "one\n" ) );
        ASSERT_TRUE( GitShow( remoteRepo, branch, "up/one.txt" ) == "one\n" );

        ASSERT_TRUE( fixture.OtherWriterPushes( "elsewhere/x.txt", "x\n", "vfsgit_w_local_other" ) );
        const std::string remoteTip = GitOut( remoteRepo, "rev-parse", branch.c_str() );
        const std::string localTip = GitOut( local, "rev-parse", branch.c_str() );
        ASSERT_FALSE( StoreText( archive, "up/two.txt", "two\n" ) );
        ASSERT_TRUE( archive.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_PUSH_REJECTED );
        ASSERT_TRUE( GitOut( remoteRepo, "rev-parse", branch.c_str() ) == remoteTip );
        ASSERT_TRUE( GitOut( local, "rev-parse", branch.c_str() ) == localTip );
        ASSERT_FALSE( archive.FileExists( "up/two.txt" ) );
    }
}

/*-------------------------------------------------------------------------*/

void
PushOverTheNetwork( const std::string& backend )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriteTest: pushes to the git daemon and the http server with the backend " << backend );

    // the git daemon, with pushing switched on
    {
        CBareFixture fixture( "vfsgit_w_daemon", "repo.git" );
        ASSERT_TRUE( fixture.IsOk() );
        if ( fixture.IsOk() )
        {
            CTestGitDaemon gitDaemon( fixture.GetRoot() );
            if ( !gitDaemon.Start( "repo.git", true ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "vfspluginGIT_TestApp: the git daemon cannot be started here: the git:// push test is not run" );
            }
            else
            {
                TESTFW::CScopedTestDir cache( "vfsgit_w_daemon_cache" );
                TGitSettings settings = WriteSettings( backend, gitDaemon.GetUrl( "repo.git" ), fixture.GetBranch() );
                settings.cacheFolder = cache.GetPath();
                settings.pushOnCommit = true;
                TGitArchive archive;
                ASSERT_TRUE( archive.LoadArchive( settings, "git-daemon-push" ) );
                ASSERT_TRUE( StoreText( archive, "daemon/pushed.txt", "via git://\n" ) );
                ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), "daemon/pushed.txt" ) == "via git://\n" );
                ASSERT_TRUE( archive.DeleteFile( "docs/guide.txt" ) );
                ASSERT_FALSE( GitHasFile( fixture.GetPath(), fixture.GetBranch(), "docs/guide.txt" ) );
            }
        }
    }

    // the http smart server with basic authentication: the credentials come from the environment only
    {
        CORE::CProcess probe;
        bool pythonAvailable = false;
        if ( probe.LaunchWithPipes( "python3", MakeArgs( "-I", "--version" ), false, true, true ) )
        {
            Int32 code = -1;
            pythonAvailable = probe.WaitForExit( 10000, code ) && 0 == code;
        }
        std::string execPath;
        if ( !pythonAvailable || !RunGit( CORE::CString(), MakeArgs( "--exec-path" ), &execPath ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "vfspluginGIT_TestApp: python3 or git http-backend is not available here: the http push test is not run" );
            return;
        }
        CBareFixture fixture( "vfsgit_w_http", "repo.git" );
        ASSERT_TRUE( fixture.IsOk() );
        if ( !fixture.IsOk() )
            return;
        TESTFW::CScopedTestDir scriptDir( "vfsgit_w_http_script" );
        const CORE::CString script = CORE::CombinePath( scriptDir.GetPath(), "git_http_server.py" );
        {
            CORE::CFileAccess file( script, "wb" );
            ASSERT_TRUE( file.IsValid() );
            file.Write( GetHttpServerScript(), 1, (UInt32) ::strlen( GetHttpServerScript() ) );
        }
        const char* user = "erin";
        const char* secret = "push-secret-token-8841";
        const UInt16 port = TESTFW::FindFreePort( false, 0 );
        ASSERT_TRUE( 0 != port );
        CORE::CProcess server;
        server.SetIsolateFromParent( true );
        const std::string portText = CORE::ToString( port ).STL_String();
        const std::string expected = std::string( user ) + ":" + secret;
        ASSERT_TRUE( server.Launch( "python3", MakeArgs( "-I", script.C_String(), fixture.GetRoot().C_String(), portText.c_str(), expected.c_str() ), CORE::CString(), CORE::CProcess::TStringMap(), false ) );
        const CORE::CString url = "http://127.0.0.1:" + portText + "/repo.git";
        bool up = false;
        for ( int wait = 0; wait < 100 && !up; ++wait )
        {
            CORE::CProcess::TStringMap env;
            env[ "GIT_CONFIG_COUNT" ] = "1";
            env[ "GIT_CONFIG_KEY_0" ] = ( "http.http://127.0.0.1:" + portText + "/.extraHeader" ).c_str();
            env[ "GIT_CONFIG_VALUE_0" ] = ( "Authorization: Basic " + CORE::Base64Encode( CORE::CString( expected.c_str() ) ) ).C_String();
            up = RunGit( CORE::CString(), MakeArgs( "ls-remote", url.C_String() ), GUCEF_NULL, &env );
            if ( !up )
                MT::ThreadDelay( 50 );
        }
        ASSERT_TRUE( up );
        if ( !up )
            return;

        TESTFW::CScopedTestDir cache( "vfsgit_w_http_cache" );
        std::string logged;
        {
            CORE::SetEnv( "GUCEF_GIT_USERNAME", user );
            CORE::SetEnv( "GUCEF_GIT_TOKEN", secret );
            TGitSettings settings = WriteSettings( backend, url, fixture.GetBranch() );
            settings.cacheFolder = cache.GetPath();
            settings.pushOnCommit = true;
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( settings, "git-http-push" ) );
            ASSERT_TRUE( StoreText( archive, "http/pushed.txt", "via http\n" ) );
            ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), "http/pushed.txt" ) == "via http\n" );
            ASSERT_TRUE( archive.MoveFile( "http/pushed.txt", "http/moved.txt", false ) );
            ASSERT_TRUE( GitShow( fixture.GetPath(), fixture.GetBranch(), "http/moved.txt" ) == "via http\n" );

            // a token that the server does not accept: the push fails, says so and does not repeat the token
            CORE::SetEnv( "GUCEF_GIT_TOKEN", "wrong-token-for-the-test-7717" );
            const std::string tip = GitOut( fixture.GetPath(), "rev-parse", fixture.GetBranch().c_str() );
            ASSERT_FALSE( StoreText( archive, "http/denied.txt", "denied\n" ) );
            ASSERT_TRUE( archive.GetLastWriteFailureKind() == VFSPLUGIN::GIT::GITWRITE_PUSH_FAILED );
            logged = archive.GetLastWriteFailure().STL_String();
            ASSERT_TRUE( logged.find( "wrong-token-for-the-test-7717" ) == std::string::npos && logged.find( secret ) == std::string::npos );
            ASSERT_TRUE( GitOut( fixture.GetPath(), "rev-parse", fixture.GetBranch().c_str() ) == tip );
            ASSERT_FALSE( archive.FileExists( "http/denied.txt" ) );
            CORE::UnsetEnv( "GUCEF_GIT_USERNAME" );
            CORE::UnsetEnv( "GUCEF_GIT_TOKEN" );
        }

        // the token is nowhere: not in the clone, not in the repository that was pushed to, not in the log of this run
        CORE::CLogStreamScope::FlushLogs();
        ASSERT_FALSE( TreeHasText( cache.GetPath(), secret ) );
        ASSERT_FALSE( TreeHasText( fixture.GetPath(), secret ) );
        CORE::CString logFile = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFile, "vfspluginGIT_TestApp_Log.txt" );
        ASSERT_FALSE( TreeHasText( logFile, secret ) );
        ASSERT_FALSE( TreeHasText( logFile, "wrong-token-for-the-test-7717" ) );
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE GROUP                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGitWriteTests( void )
{GUCEF_TRACE;

    if ( !IsGitAvailable() )
        return;
    const std::vector< std::string > backends = Backends();

    GUCEF_TESTFW_TESTCASE( "Git write: stores, deletes and moves become commits on the branch, a read only mount refuses them" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            BasicWrites( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: tags, commit ids, the versions and checked out branches are not written to; a new branch is made" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            Refusals( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: author, message template and commit modes (per write, window, on flush, on unmount)" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            CommitSettingsAndModes( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: concurrent writers race on one branch and none loses a write; a changed file is a conflict" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            ConcurrentWriters( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: a large blob is written and read in pieces, and a clone of the result has the same bytes" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            LargeBlobAndRoundTrip( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: push to a bare repository, a rebase on a moved remote, a conflict, and a rejected push that is never forced" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            PushToBareAndLocal( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Git write: push to the git daemon and to an http smart server, credentials from the environment never in a clone, a message or the log" )
    try
    {
        for ( size_t i = 0; i < backends.size(); ++i )
            PushOverTheNetwork( backends[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
