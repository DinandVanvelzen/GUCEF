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

namespace {

/** The content of a file of a repository directory, empty when it is not there */
std::string
ReadWholeFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return std::string();
    std::string text;
    char buffer[ 4096 ];
    UInt32 got = 0;
    while ( 0 != ( got = file.Read( buffer, 1, sizeof( buffer ) ) ) )
        text.append( buffer, got );
    return text;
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

/** Whether a clone has the object, without letting git fetch it: a git older than 2.44 knows no GIT_NO_LAZY_FETCH, no protocol is allowed then */
bool
CloneHasObject( const CORE::CString& gitDir, const CORE::CString& id )
{GUCEF_TRACE;

    CORE::CProcess::TStringMap env;
    env[ "GIT_NO_LAZY_FETCH" ] = "1";
    return RunGit( CORE::CString(), MakeArgs( "-c", "protocol.allow=never", ( "--git-dir=" + gitDir ).C_String(), "cat-file", "-e", id.C_String() ), GUCEF_NULL, &env );
}

/*-------------------------------------------------------------------------*/

void
TestFileUrl( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Remote file://: the repository is cloned without file contents, which come when a file is read" )
    try
    {
        CTestGitRepo source( "vfsgit_remote_src" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( source, info ) );
        TESTFW::CScopedTestDir cache( "vfsgit_remote_cache" );

        TGitSettings settings;
        settings.repository = source.GetFileUrl();
        settings.cacheFolder = cache.GetPath();
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-file" ) );
        ASSERT_TRUE( archive.GetCommit() == info.commit2 );

        const CORE::CString gitDir = archive.GetRepository()->GetGitDir();
        ASSERT_TRUE( CORE::DirExists( gitDir ) );
        ASSERT_TRUE( gitDir.HasSubstr( cache.GetPath() ) >= 0 );
        const CORE::CString bigId = source.Rev( "HEAD:big.bin" );
        ASSERT_FALSE( bigId.IsNULLOrEmpty() );

        // listing the tree fetches no blob; a file that is asked for (size, content) has its blob fetched, the others do not
        const CORE::CString dataId = source.Rev( "HEAD:bin/data.bin" );
        ASSERT_TRUE( ListFiles( archive, "", true ).size() == 9 );
        ASSERT_TRUE( archive.DirExists( "sub/dir" ) );
        ASSERT_FALSE( CloneHasObject( gitDir, bigId ) );
        ASSERT_FALSE( CloneHasObject( gitDir, dataId ) );

        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "big.bin", content ) && SameBytes( content, info.big ) );
        ASSERT_TRUE( archive.GetFileSize( "big.bin" ) == info.big.GetDataSize() );
        ASSERT_TRUE( CloneHasObject( gitDir, bigId ) );
        ASSERT_FALSE( CloneHasObject( gitDir, dataId ) );
        std::string text;
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v2\n" == text );

        // the branches and tags of the remote are the versions
        VFSPLUGIN::GIT::TGitVersionVector versions;
        CORE::CString failure;
        ASSERT_TRUE( archive.ListVersions( versions, failure ) );
        ASSERT_TRUE( versions.size() >= 6 );
        ASSERT_TRUE( ReadText( archive, ".versions/v1.0/README.md", text ) && "hello v1\n" == text );
        ASSERT_TRUE( ReadText( archive, ".versions/feature~x/feature.txt", text ) && "the feature\n" == text );

        // refs
        TGitSettings tagged = settings;
        tagged.ref = "v1.0";
        TGitArchive taggedArchive;
        ASSERT_TRUE( taggedArchive.LoadArchive( tagged, "git-file-tag" ) );
        ASSERT_TRUE( taggedArchive.GetCommit() == info.commit1 );
        ASSERT_TRUE( taggedArchive.FileExists( "docs/guide.txt" ) );
        TGitSettings branch = settings;
        branch.ref = "feature/x";
        TGitArchive branchArchive;
        ASSERT_TRUE( branchArchive.LoadArchive( branch, "git-file-branch" ) );
        ASSERT_TRUE( branchArchive.GetCommit() == info.commitFeature );
        TGitSettings missing = settings;
        missing.ref = "nope";
        TGitArchive missingArchive;
        ASSERT_FALSE( missingArchive.LoadArchive( missing, "git-file-missing" ) );
        // a commit that is not the end of a branch or tag is asked of the server
        TGitSettings sha = settings;
        sha.ref = info.commit1;
        TGitArchive shaArchive;
        ASSERT_TRUE( shaArchive.LoadArchive( sha, "git-file-sha" ) );
        ASSERT_TRUE( shaArchive.GetCommit() == info.commit1 );

        // subdirectory
        TGitSettings sub = settings;
        sub.subdirectory = "sub";
        TGitArchive subArchive;
        ASSERT_TRUE( subArchive.LoadArchive( sub, "git-file-sub" ) );
        ASSERT_TRUE( subArchive.FileExists( "dir/deep.txt" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote file://: refresh fetches and follows the branch; without lazy blobs the contents are fetched at once" )
    try
    {
        CTestGitRepo source( "vfsgit_remote_refresh_src" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( source, info ) );
        TESTFW::CScopedTestDir cache( "vfsgit_remote_refresh_cache" );

        TGitSettings settings;
        settings.repository = source.GetFileUrl();
        settings.cacheFolder = cache.GetPath();
        settings.lazyBlobs = false;
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-file-refresh" ) );
        ASSERT_TRUE( CloneHasObject( archive.GetRepository()->GetGitDir(), source.Rev( "HEAD:big.bin" ) ) );

        CORE::CString reason;
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == archive.RefreshWithResult( reason ) );
        ASSERT_TRUE( source.WriteText( "README.md", "hello v3\n" ) );
        const CORE::CString commit3 = source.Commit( "third" );
        ASSERT_TRUE( VFS::REFRESH_CHANGED == archive.RefreshWithResult( reason ) );
        ASSERT_TRUE( archive.GetCommit() == commit3 );
        std::string text;
        ASSERT_TRUE( ReadText( archive, "README.md", text ) && "hello v3\n" == text );

        // a second mount of the same remote shares the clone, and works from it when the remote is gone
        TGitSettings again = settings;
        TGitArchive offline;
        const CORE::CString moved = source.GetPath() + "_moved";
        ASSERT_TRUE( 0 == ::rename( source.GetPath().C_String(), moved.C_String() ) );
        const bool mounted = offline.LoadArchive( again, "git-file-offline" );
        ::rename( moved.C_String(), source.GetPath().C_String() );
        ASSERT_TRUE( mounted );
        ASSERT_TRUE( offline.GetCommit() == commit3 );
        ASSERT_TRUE( ReadText( offline, "README.md", text ) && "hello v3\n" == text );

        // no fetch at mount, and no clone to use: refused with a reason
        TESTFW::CScopedTestDir emptyCache( "vfsgit_remote_nofetch_cache" );
        TGitSettings noFetch = settings;
        noFetch.cacheFolder = emptyCache.GetPath();
        noFetch.fetchOnMount = false;
        TGitArchive noFetchArchive;
        ASSERT_FALSE( noFetchArchive.LoadArchive( noFetch, "git-file-nofetch" ) );
        ASSERT_FALSE( noFetchArchive.GetLastLoadFailureReason().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote: a credential that is not needed is not written to the clone, and an unreachable remote fails without telling it" )
    try
    {
        CTestGitRepo source( "vfsgit_remote_secret_src" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( source, info ) );
        TESTFW::CScopedTestDir cache( "vfsgit_remote_secret_cache" );

        TGitSettings settings;
        settings.repository = source.GetFileUrl();
        settings.cacheFolder = cache.GetPath();
        settings.username = "carol";
        settings.token = "tok3n-must-not-leak";
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-file-secret" ) );
        const CORE::CString configPath = CORE::CombinePath( archive.GetRepository()->GetGitDir(), "config" );
        const std::string config = ReadWholeFile( configPath );
        ASSERT_FALSE( config.empty() );
        ASSERT_TRUE( std::string::npos == config.find( "tok3n-must-not-leak" ) );
        ASSERT_TRUE( std::string::npos == config.find( "Authorization" ) );

        TESTFW::CScopedTestDir otherCache( "vfsgit_remote_secret_cache2" );
        TGitSettings unreachable = settings;
        unreachable.repository = "file://" + CORE::CombinePath( CORE::TempDir(), "vfsgit_no_such_remote_repo" );
        unreachable.cacheFolder = otherCache.GetPath();
        TGitArchive failed;
        ASSERT_FALSE( failed.LoadArchive( unreachable, "git-file-unreachable" ) );
        ASSERT_FALSE( failed.GetLastLoadFailureReason().IsNULLOrEmpty() );
        ASSERT_TRUE( failed.GetLastLoadFailureReason().HasSubstr( "tok3n-must-not-leak" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDaemon( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Remote git://: a repository of a local git daemon is mounted, read and refreshed" )
    try
    {
        CTestGitRepo source( "vfsgit_daemon_src" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( source, info ) );
        TESTFW::CScopedTestDir served( "vfsgit_daemon_root" );
        const CORE::CString bare = CORE::CombinePath( served.GetPath(), "repo.git" );
        ASSERT_TRUE( RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", source.GetPath().C_String(), bare.C_String() ) ) );
        ASSERT_TRUE( RunGit( bare, MakeArgs( "config", "uploadpack.allowFilter", "true" ) ) );
        ASSERT_TRUE( RunGit( bare, MakeArgs( "config", "uploadpack.allowAnySHA1InWant", "true" ) ) );

        CTestGitDaemon daemon( served.GetPath() );
        if ( !daemon.Start( "repo.git" ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "vfspluginGIT_TestApp: the git daemon cannot be started here: the git:// test is not run" );
            return;
        }

        TESTFW::CScopedTestDir cache( "vfsgit_daemon_cache" );
        TGitSettings settings;
        settings.repository = daemon.GetUrl( "repo.git" );
        settings.cacheFolder = cache.GetPath();
        TGitArchive archive;
        ASSERT_TRUE( archive.LoadArchive( settings, "git-daemon" ) );
        ASSERT_TRUE( archive.GetCommit() == info.commit2 );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, "big.bin", content ) && SameBytes( content, info.big ) );
        ASSERT_TRUE( ReadArchiveFile( archive, "bin/data.bin", content ) && SameBytes( content, info.binary ) );

        ASSERT_TRUE( source.WriteText( "NEW.txt", "new\n" ) );
        const CORE::CString commit3 = source.Commit( "third" );
        ASSERT_TRUE( source.Git( MakeArgs( "push", "--quiet", bare.C_String(), "main" ) ) );
        CORE::CString reason;
        ASSERT_TRUE( VFS::REFRESH_CHANGED == archive.RefreshWithResult( reason ) );
        ASSERT_TRUE( archive.GetCommit() == commit3 );
        std::string text;
        ASSERT_TRUE( ReadText( archive, "NEW.txt", text ) && "new\n" == text );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestHttp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Remote http://: an http smart server with basic authentication accepts the credentials of the settings and of the environment only" )
    try
    {
        std::string versionText;
        CORE::CProcess probe;
        bool pythonAvailable = false;
        if ( probe.LaunchWithPipes( "python3", MakeArgs( "-I", "--version" ), false, true, true ) )
        {
            Int32 code = -1;
            pythonAvailable = probe.WaitForExit( 10000, code ) && 0 == code;
        }
        std::string httpBackend;
        const bool backendAvailable = RunGit( CORE::CString(), MakeArgs( "--exec-path" ), &httpBackend );
        if ( !pythonAvailable || !backendAvailable )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "vfspluginGIT_TestApp: python3 or git http-backend is not available here: the http test is not run" );
            return;
        }

        CTestGitRepo source( "vfsgit_http_src" );
        SStandardRepo info;
        ASSERT_TRUE( BuildStandardRepo( source, info ) );
        TESTFW::CScopedTestDir served( "vfsgit_http_root" );
        const CORE::CString bare = CORE::CombinePath( served.GetPath(), "repo.git" );
        ASSERT_TRUE( RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", source.GetPath().C_String(), bare.C_String() ) ) );
        ASSERT_TRUE( RunGit( bare, MakeArgs( "config", "uploadpack.allowFilter", "true" ) ) );

        TESTFW::CScopedTestDir scriptDir( "vfsgit_http_script" );
        const CORE::CString script = CORE::CombinePath( scriptDir.GetPath(), "git_http_server.py" );
        {
            CORE::CFileAccess file( script, "wb" );
            ASSERT_TRUE( file.IsValid() );
            file.Write( GetHttpServerScript(), 1, (UInt32) ::strlen( GetHttpServerScript() ) );
        }

        const char* user = "dave";
        const char* secret = "http-secret-token";
        const UInt16 port = TESTFW::FindFreePort( false, 0 );
        ASSERT_TRUE( 0 != port );
        CORE::CProcess server;
        server.SetIsolateFromParent( true );
        const std::string portText = CORE::ToString( port ).STL_String();
        const std::string expected = std::string( user ) + ":" + secret;
        ASSERT_TRUE( server.Launch( "python3", MakeArgs( "-I", script.C_String(), served.GetPath().C_String(), portText.c_str(), expected.c_str() ), CORE::CString(), CORE::CProcess::TStringMap(), false ) );

        const CORE::CString url = "http://127.0.0.1:" + CORE::ToString( port ) + "/repo.git";
        TGitSettings good;
        good.repository = url;
        good.username = user;
        good.token = secret;

        // up when it answers with the right credentials
        bool up = false;
        for ( int wait = 0; wait < 100 && !up; ++wait )
        {
            CORE::CProcess::TStringMap env;
            env[ "GIT_CONFIG_COUNT" ] = "1";
            env[ "GIT_CONFIG_KEY_0" ] = ( "http." + std::string( "http://127.0.0.1:" ) + portText + "/.extraHeader" ).c_str();
            env[ "GIT_CONFIG_VALUE_0" ] = ( "Authorization: Basic " + CORE::Base64Encode( CORE::CString( expected.c_str() ) ) ).C_String();
            up = RunGit( CORE::CString(), MakeArgs( "ls-remote", url.C_String() ), GUCEF_NULL, &env );
            if ( !up )
                MT::ThreadDelay( 50 );
        }
        ASSERT_TRUE( up );

        // the credentials of the settings
        {
            TESTFW::CScopedTestDir cache( "vfsgit_http_cache1" );
            TGitSettings settings = good;
            settings.cacheFolder = cache.GetPath();
            TGitArchive archive;
            ASSERT_TRUE( archive.LoadArchive( settings, "git-http" ) );
            ASSERT_TRUE( archive.GetCommit() == info.commit2 );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadArchiveFile( archive, "big.bin", content ) && SameBytes( content, info.big ) );
            const std::string config = ReadWholeFile( CORE::CombinePath( archive.GetRepository()->GetGitDir(), "config" ) );
            ASSERT_TRUE( std::string::npos == config.find( secret ) );
            ASSERT_TRUE( std::string::npos == config.find( "Authorization" ) );
            const CORE::CString shown = archive.GetRepository()->GetSettings().GetSafeRepository();
            ASSERT_TRUE( shown.HasSubstr( secret ) < 0 );
        }

        // the credentials of the environment, and of the URL
        {
            TESTFW::CScopedTestDir cache( "vfsgit_http_cache2" );
            CORE::SetEnv( "GUCEF_GIT_TOKEN", secret );
            CORE::SetEnv( "GUCEF_GIT_USERNAME", user );
            TGitSettings settings;
            settings.repository = url;
            settings.cacheFolder = cache.GetPath();
            TGitArchive archive;
            const bool mounted = archive.LoadArchive( settings, "git-http-env" );
            // the blobs of a partial clone are fetched with the credentials of the environment of the moment
            const bool found = mounted && archive.FileExists( "README.md" );
            CORE::UnsetEnv( "GUCEF_GIT_TOKEN" );
            CORE::UnsetEnv( "GUCEF_GIT_USERNAME" );
            ASSERT_TRUE( mounted );
            ASSERT_TRUE( found );

            TESTFW::CScopedTestDir cache2( "vfsgit_http_cache3" );
            TGitSettings inUrl;
            inUrl.repository = "http://" + CORE::CString( user ) + ":" + secret + "@127.0.0.1:" + CORE::ToString( port ) + "/repo.git";
            inUrl.cacheFolder = cache2.GetPath();
            TGitArchive urlArchive;
            ASSERT_TRUE( urlArchive.LoadArchive( inUrl, "git-http-url" ) );
            ASSERT_TRUE( urlArchive.FileExists( "README.md" ) );
        }

        // none, and the wrong ones: refused, and the reason does not hold the credential
        {
            TESTFW::CScopedTestDir cache( "vfsgit_http_cache4" );
            TGitSettings none;
            none.repository = url;
            none.cacheFolder = cache.GetPath();
            none.tokenEnv = "GUCEF_GIT_TEST_UNSET_VAR";
            TGitArchive archive;
            ASSERT_FALSE( archive.LoadArchive( none, "git-http-none" ) );
            ASSERT_FALSE( archive.GetLastLoadFailureReason().IsNULLOrEmpty() );

            TESTFW::CScopedTestDir cache2( "vfsgit_http_cache5" );
            TGitSettings wrong = good;
            wrong.token = "wrong-token-value";
            wrong.cacheFolder = cache2.GetPath();
            TGitArchive wrongArchive;
            ASSERT_FALSE( wrongArchive.LoadArchive( wrong, "git-http-wrong" ) );
            ASSERT_TRUE( wrongArchive.GetLastLoadFailureReason().HasSubstr( "wrong-token-value" ) < 0 );
            ASSERT_TRUE( wrongArchive.GetLastLoadFailureReason().HasSubstr( secret ) < 0 );
        }
        server.Terminate( false );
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
PerformGitRemoteTests( void )
{GUCEF_TRACE;

    if ( !IsGitAvailable() )
        return;
    TestFileUrl();
    TestDaemon();
    TestHttp();
}
