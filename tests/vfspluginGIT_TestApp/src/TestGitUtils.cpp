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

#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#include "TestGitUtils.h"

namespace GitTest {

/*-------------------------------------------------------------------------*/

TArgs
MakeArgs( const char* a, const char* b, const char* c, const char* d, const char* e, const char* f, const char* g )
{GUCEF_TRACE;

    TArgs args;
    const char* all[] = { a, b, c, d, e, f, g };
    for ( int i = 0; i < 7; ++i )
    {
        if ( GUCEF_NULL != all[ i ] )
            args.push_back( all[ i ] );
    }
    return args;
}

/*-------------------------------------------------------------------------*/

CORE::CProcess::TStringMap
TestGitEnvironment( void )
{GUCEF_TRACE;

    static TESTFW::CScopedTestDir* configDir = GUCEF_NEW TESTFW::CScopedTestDir( "vfsgit_cfg" );
    static CORE::CString emptyConfig;
    if ( emptyConfig.IsNULLOrEmpty() )
    {
        emptyConfig = CORE::CombinePath( configDir->GetPath(), "gitconfig" );
        CORE::CFileAccess file( emptyConfig, "wb" );
    }

    CORE::CProcess::TStringMap env;
    env[ "GIT_CONFIG_GLOBAL" ] = emptyConfig;
    env[ "GIT_CONFIG_NOSYSTEM" ] = "1";
    env[ "GIT_TERMINAL_PROMPT" ] = "0";
    env[ "GIT_AUTHOR_NAME" ] = "Test Author";
    env[ "GIT_AUTHOR_EMAIL" ] = "author@example.invalid";
    env[ "GIT_COMMITTER_NAME" ] = "Test Committer";
    env[ "GIT_COMMITTER_EMAIL" ] = "committer@example.invalid";
    env[ "LC_ALL" ] = "C";
    return env;
}

/*-------------------------------------------------------------------------*/

bool
RunGit( const CORE::CString& workDir, const TArgs& args, std::string* output, const CORE::CProcess::TStringMap* extraEnv )
{GUCEF_TRACE;

    CORE::CProcess::TStringMap env = TestGitEnvironment();
    if ( GUCEF_NULL != extraEnv )
    {
        for ( CORE::CProcess::TStringMap::const_iterator i = extraEnv->begin(); i != extraEnv->end(); ++i )
            env[ i->first ] = i->second;
    }

    CORE::CProcess process;
    if ( !process.LaunchWithPipes( "git", args, true, true, true, workDir, env ) )
        return false;
    process.CloseStdinPipe();

    std::string text;
    std::string errorText;
    char buffer[ 8192 ];
    bool outDone = false;
    bool errDone = false;
    while ( !outDone || !errDone )
    {
        if ( !outDone && process.GetStdoutPipe()->WaitForData( 5 ) )
        {
            const UInt32 got = process.GetStdoutPipe()->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got ) outDone = true; else text.append( buffer, got );
        }
        if ( !errDone && process.GetStderrPipe()->WaitForData( 5 ) )
        {
            const UInt32 got = process.GetStderrPipe()->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got ) errDone = true; else errorText.append( buffer, got );
        }
    }
    Int32 exitCode = -1;
    if ( !process.WaitForExit( 30000, exitCode ) )
    {
        process.Terminate( false );
        return false;
    }
    if ( GUCEF_NULL != output )
        *output = text;
    if ( 0 != exitCode )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitTest: git " << ( args.empty() ? CORE::CString() : args[ 0 ] ) << " ended with " << exitCode << ": " << errorText.c_str() );
    return 0 == exitCode;
}

/*-------------------------------------------------------------------------*/

bool
IsGitAvailable( void )
{GUCEF_TRACE;

    std::string output;
    return RunGit( CORE::CString(), MakeArgs( "--version" ), &output );
}

/*-------------------------------------------------------------------------*/

void
MakeContent( UInt32 seed, UInt32 size, CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    content.Clear( true );
    content.SetBufferSize( size + 1, false );
    content.SetDataSize( size );
    unsigned char* data = static_cast< unsigned char* >( content.GetBufferPtr() );
    UInt32 state = seed * 2654435761u + 12345u;
    for ( UInt32 i = 0; i < size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (unsigned char) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;

    return a.GetDataSize() == b.GetDataSize() &&
           ( 0 == a.GetDataSize() || 0 == ::memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, UInt32 offset, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( (UInt64) offset + size > a.GetDataSize() )
        return false;
    return 0 == size || 0 == ::memcmp( a.GetConstBufferPtr( offset ), data, size );
}

/*-------------------------------------------------------------------------*/

bool
ReadArchiveFile( VFS::CArchive& archive, const CORE::CString& path, CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    content.Clear( true );
    VFS::TBasicVfsResourcePtr file = archive.GetFile( path, "rb" );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    const UInt64 size = access->GetSize();
    content.SetBufferSize( (UInt32) size + 1, false );
    if ( size > 0 )
    {
        content.SetDataSize( (UInt32) size );
        const UInt32 got = access->Read( content.GetBufferPtr(), 1, (UInt32) size );
        content.SetDataSize( got );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadArchiveRange( VFS::CArchive& archive, const CORE::CString& path, UInt64 offset, UInt32 length, CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    content.Clear( true );
    VFS::TBasicVfsResourcePtr file = archive.GetFile( path, "rb" );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( 0 != access->Setpos( offset ) )
        return false;
    content.SetBufferSize( length + 1, false );
    content.SetDataSize( length );
    const UInt32 got = length > 0 ? access->Read( content.GetBufferPtr(), 1, length ) : 0;
    content.SetDataSize( got );
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringSet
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

CORE::CString::StringSet
MakeSet( const char* a, const char* b, const char* c, const char* d, const char* e, const char* f, const char* g, const char* h )
{GUCEF_TRACE;

    CORE::CString::StringSet names;
    const char* all[] = { a, b, c, d, e, f, g, h };
    for ( int i = 0; i < 8; ++i )
    {
        if ( GUCEF_NULL != all[ i ] )
            names.insert( all[ i ] );
    }
    return names;
}

/*-------------------------------------------------------------------------*/

CTestGitRepo::CTestGitRepo( const CORE::CString& baseName, bool bare )
    : m_dir( baseName )
    , m_path( m_dir.GetPath() )
    , m_usable( false )
    , m_commitCount( 0 )
    , m_pendingIndexInfo()
    , m_pendingExecutables()
{GUCEF_TRACE;

    TArgs args = MakeArgs( "init", "--quiet", "-b", "main" );
    if ( bare )
        args.push_back( "--bare" );
    m_usable = RunGit( m_path, args );
    // a server side repository hands out partial clones and any commit by its id
    if ( m_usable )
    {
        RunGit( m_path, MakeArgs( "config", "uploadpack.allowFilter", "true" ) );
        RunGit( m_path, MakeArgs( "config", "uploadpack.allowAnySHA1InWant", "true" ) );
        RunGit( m_path, MakeArgs( "config", "core.autocrlf", "false" ) );
    }
}

/*-------------------------------------------------------------------------*/

CTestGitRepo::~CTestGitRepo()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestGitRepo::GetFileUrl( void ) const
{GUCEF_TRACE;

    return "file://" + m_path;
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::WriteFile( const CORE::CString& path, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    const CORE::CString full = CORE::CombinePath( m_path, path );
    const CORE::CString parent = CORE::StripLastSubDir( full );
    if ( !CORE::DirExists( parent ) )
        CORE::CreateDirs( parent );
    CORE::CFileAccess file( full, "wb" );
    if ( !file.IsValid() )
        return false;
    if ( content.GetDataSize() > 0 && file.Write( content.GetConstBufferPtr(), 1, content.GetDataSize() ) != content.GetDataSize() )
        return false;
    file.Flush();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::WriteText( const CORE::CString& path, const char* text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    content.Append( text, (UInt32) ::strlen( text ) );
    return WriteFile( path, content );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::RemoveFile( const CORE::CString& path )
{GUCEF_TRACE;

    return RunGit( m_path, MakeArgs( "rm", "--quiet", "-f", "--", path.C_String() ) );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::Git( const TArgs& args, std::string* output )
{GUCEF_TRACE;

    return RunGit( m_path, args, output );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestGitRepo::Commit( const char* message )
{GUCEF_TRACE;

    ++m_commitCount;
    CORE::CProcess::TStringMap env;
    const std::string date = CORE::ToString( 1700000000 + m_commitCount * 1000 ).C_String() + std::string( " +0000" );
    env[ "GIT_AUTHOR_DATE" ] = date.c_str();
    env[ "GIT_COMMITTER_DATE" ] = date.c_str();
    if ( !RunGit( m_path, MakeArgs( "add", "-A" ), GUCEF_NULL, &env ) )
        return CORE::CString();
    // what the work tree cannot show to 'add -A': entries that have a mode of their own
    for ( size_t i = 0; i < m_pendingIndexInfo.size(); ++i )
    {
        if ( !RunGit( m_path, MakeArgs( "update-index", "--add", "--cacheinfo", m_pendingIndexInfo[ i ].c_str() ) ) )
            return CORE::CString();
    }
    for ( size_t i = 0; i < m_pendingExecutables.size(); ++i )
    {
        if ( !RunGit( m_path, MakeArgs( "update-index", "--chmod=+x", "--", m_pendingExecutables[ i ].c_str() ) ) )
            return CORE::CString();
    }
    m_pendingIndexInfo.clear();
    m_pendingExecutables.clear();
    if ( !RunGit( m_path, MakeArgs( "commit", "--quiet", "--allow-empty", "-m", message ), GUCEF_NULL, &env ) )
        return CORE::CString();
    return Rev( "HEAD" );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::Tag( const char* name, bool annotated )
{GUCEF_TRACE;

    if ( annotated )
        return RunGit( m_path, MakeArgs( "tag", "-a", "-m", name, name ) );
    return RunGit( m_path, MakeArgs( "tag", name ) );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::CreateBranch( const char* name )
{GUCEF_TRACE;

    return RunGit( m_path, MakeArgs( "checkout", "--quiet", "-b", name ) );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::Checkout( const char* name )
{GUCEF_TRACE;

    return RunGit( m_path, MakeArgs( "checkout", "--quiet", name ) );
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::SetExecutable( const CORE::CString& path )
{GUCEF_TRACE;

    m_pendingExecutables.push_back( path.C_String() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::AddSymlinkEntry( const CORE::CString& path, const char* target )
{GUCEF_TRACE;

    CORE::CString targetFile = CORE::CombinePath( m_path, ".symlink_target_tmp" );
    {
        CORE::CFileAccess file( targetFile, "wb" );
        file.Write( target, 1, (UInt32) ::strlen( target ) );
    }
    std::string id;
    const bool hashed = RunGit( m_path, MakeArgs( "hash-object", "-w", ".symlink_target_tmp" ), &id );
    CORE::DeleteFile( targetFile );
    if ( !hashed )
        return false;
    while ( !id.empty() && ( '\n' == id[ id.size() - 1 ] || '\r' == id[ id.size() - 1 ] ) )
        id.erase( id.size() - 1 );
    const std::string info = "120000," + id + "," + path.C_String();
    m_pendingIndexInfo.push_back( info );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestGitRepo::Rev( const char* spec )
{GUCEF_TRACE;

    std::string output;
    if ( !RunGit( m_path, MakeArgs( "rev-parse", spec ), &output ) )
        return CORE::CString();
    while ( !output.empty() && ( '\n' == output[ output.size() - 1 ] || '\r' == output[ output.size() - 1 ] ) )
        output.erase( output.size() - 1 );
    return output.c_str();
}

/*-------------------------------------------------------------------------*/

bool
CTestGitRepo::HasObject( const CORE::CString& id )
{GUCEF_TRACE;

    CORE::CProcess::TStringMap env;
    env[ "GIT_NO_LAZY_FETCH" ] = "1";
    return RunGit( m_path, MakeArgs( "cat-file", "-e", id.C_String() ), GUCEF_NULL, &env );
}

/*-------------------------------------------------------------------------*/

bool
BuildStandardRepo( CTestGitRepo& repo, SStandardRepo& info )
{GUCEF_TRACE;

    if ( !repo.IsUsable() )
        return false;

    CORE::CDynamicBuffer binary;
    binary.SetBufferSize( 4097, false );
    binary.SetDataSize( 4096 );
    for ( UInt32 i = 0; i < 4096; ++i )
        static_cast< unsigned char* >( binary.GetBufferPtr() )[ i ] = (unsigned char) ( i % 256 );
    info.binary = binary;
    MakeContent( 7, 3 * 1024 * 1024 + 123, info.big );
    MakeContent( 9, 777, info.sub );

    bool ok = true;
    ok = ok && repo.WriteText( "README.md", "hello v1\n" );
    ok = ok && repo.WriteText( "src/main.cpp", "int main() { return 0; }\n" );
    ok = ok && repo.WriteText( "docs/guide.txt", "the guide\n" );
    ok = ok && repo.WriteFile( "bin/data.bin", info.binary );
    ok = ok && repo.WriteFile( "big.bin", info.big );
    ok = ok && repo.WriteText( "run.sh", "#!/bin/sh\necho run\n" );
    ok = ok && repo.WriteText( "empty.txt", "" );
    ok = ok && repo.WriteFile( "sub/dir/deep.txt", info.sub );
    ok = ok && repo.SetExecutable( "run.sh" );
    ok = ok && repo.AddSymlinkEntry( "link", "README.md" );
    info.commit1 = repo.Commit( "first" );
    ok = ok && !info.commit1.IsNULLOrEmpty() && repo.Tag( "v1.0", false );

    ok = ok && repo.CreateBranch( "feature/x" );
    ok = ok && repo.WriteText( "feature.txt", "the feature\n" );
    info.commitFeature = repo.Commit( "feature" );
    ok = ok && !info.commitFeature.IsNULLOrEmpty();
    ok = ok && repo.Checkout( "main" );

    ok = ok && repo.WriteText( "README.md", "hello v2\n" );
    ok = ok && repo.WriteText( "src/extra.cpp", "// extra\n" );
    ok = ok && repo.RemoveFile( "docs/guide.txt" );
    info.commit2 = repo.Commit( "second" );
    ok = ok && !info.commit2.IsNULLOrEmpty() && repo.Tag( "v2.0", true );
    return ok;
}

/*-------------------------------------------------------------------------*/

CTestGitDaemon::CTestGitDaemon( const CORE::CString& baseDir )
    : m_baseDir( baseDir )
    , m_port( 0 )
    , m_process()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CTestGitDaemon::~CTestGitDaemon()
{GUCEF_TRACE;

    m_process.Terminate( true, 2000 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestGitDaemon::GetUrl( const char* repoName ) const
{GUCEF_TRACE;

    return "git://127.0.0.1:" + CORE::ToString( m_port ) + "/" + repoName;
}

/*-------------------------------------------------------------------------*/

bool
CTestGitDaemon::Start( const char* probeRepo, bool allowPush )
{GUCEF_TRACE;

    for ( int attempt = 0; attempt < 5; ++attempt )
    {
        m_port = TESTFW::FindFreePort( false, 0 );
        if ( 0 == m_port )
            return false;
        const std::string port = "--port=" + CORE::ToString( m_port ).STL_String();
        TArgs args = MakeArgs( "daemon", "--reuseaddr", "--listen=127.0.0.1", port.c_str(), "--export-all", "--max-connections=16" );
        if ( allowPush )
            args.push_back( "--enable=receive-pack" );
        args.push_back( CORE::CString( "--base-path=" ) + m_baseDir );
        args.push_back( m_baseDir );
        if ( !m_process.Launch( "git", args, CORE::CString(), TestGitEnvironment(), false ) )
            return false;

        // ready when it serves the probe repository
        for ( int wait = 0; wait < 100 && m_process.IsRunning(); ++wait )
        {
            if ( RunGit( CORE::CString(), MakeArgs( "ls-remote", GetUrl( probeRepo ).C_String() ) ) )
                return true;
            MT::ThreadDelay( 50 );
        }
        m_process.Terminate( false );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** A git http server with basic authentication: the python standard library in front of 'git http-backend'. The token is the only thing it accepts */
static const char* HttpServerScriptText =
"import base64, http.server, os, subprocess, sys\n"
"root, port, expected = sys.argv[1], int(sys.argv[2]), sys.argv[3]\n"
"class Handler(http.server.BaseHTTPRequestHandler):\n"
"    protocol_version = 'HTTP/1.1'\n"
"    def log_message(self, *args): pass\n"
"    def handle_any(self):\n"
"        header = self.headers.get('Authorization', '')\n"
"        if header != 'Basic ' + base64.b64encode(expected.encode()).decode():\n"
"            self.send_response(401)\n"
"            self.send_header('WWW-Authenticate', 'Basic realm=\"git\"')\n"
"            self.send_header('Content-Length', '0')\n"
"            self.end_headers()\n"
"            return\n"
"        path, _, query = self.path.partition('?')\n"
"        length = int(self.headers.get('Content-Length', '0') or 0)\n"
"        if 'chunked' in self.headers.get('Transfer-Encoding', '').lower():\n"
"            body = b''\n"
"            while True:\n"
"                size = int(self.rfile.readline().split(b';')[0].strip() or b'0', 16)\n"
"                if size == 0:\n"
"                    self.rfile.readline()\n"
"                    break\n"
"                body += self.rfile.read(size)\n"
"                self.rfile.readline()\n"
"        else:\n"
"            body = self.rfile.read(length) if length else b''\n"
"        env = dict(os.environ, GIT_PROJECT_ROOT=root, GIT_HTTP_EXPORT_ALL='1', REQUEST_METHOD=self.command, PATH_INFO=path,\n"
"                   QUERY_STRING=query, CONTENT_TYPE=self.headers.get('Content-Type', ''), CONTENT_LENGTH=str(len(body)),\n"
"                   REMOTE_USER='test', REMOTE_ADDR='127.0.0.1', GIT_CONFIG_NOSYSTEM='1')\n"
"        if self.headers.get('Content-Encoding'): env['HTTP_CONTENT_ENCODING'] = self.headers.get('Content-Encoding')\n"
"        if self.headers.get('Git-Protocol'): env['GIT_PROTOCOL'] = self.headers.get('Git-Protocol')\n"
"        result = subprocess.run(['git', 'http-backend'], input=body, env=env, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)\n"
"        head, _, content = result.stdout.partition(b'\\r\\n\\r\\n')\n"
"        status, headers = 200, []\n"
"        for line in head.split(b'\\r\\n'):\n"
"            name, _, value = line.decode().partition(':')\n"
"            if name.lower() == 'status': status = int(value.strip().split()[0])\n"
"            elif name: headers.append((name, value.strip()))\n"
"        self.send_response(status)\n"
"        for name, value in headers: self.send_header(name, value)\n"
"        self.send_header('Content-Length', str(len(content)))\n"
"        self.end_headers()\n"
"        self.wfile.write(content)\n"
"    do_GET = handle_any\n"
"    do_POST = handle_any\n"
"http.server.ThreadingHTTPServer(('127.0.0.1', port), Handler).serve_forever()\n";

/*-------------------------------------------------------------------------*/

const char*
GetHttpServerScript( void )
{GUCEF_TRACE;

    return HttpServerScriptText;
}

}; /* namespace GitTest */
