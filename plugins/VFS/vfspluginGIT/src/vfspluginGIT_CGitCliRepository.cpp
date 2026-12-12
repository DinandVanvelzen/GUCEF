/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_VFS_CVFSDIGESTHASHER_H
#include "gucefVFS_CVfsDigestHasher.h"
#define GUCEF_VFS_CVFSDIGESTHASHER_H
#endif /* GUCEF_VFS_CVFSDIGESTHASHER_H ? */

#include "vfspluginGIT_CGitCliRepository.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CORE::CProcess::TStringVector TArgs;

TArgs
Args( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL, const char* f = GUCEF_NULL )
{GUCEF_TRACE;

    TArgs args;
    const char* all[] = { a, b, c, d, e, f };
    for ( int i = 0; i < 6; ++i )
    {
        if ( GUCEF_NULL != all[ i ] )
            args.push_back( all[ i ] );
    }
    return args;
}

/*-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------*/

std::string
FirstLine( const std::string& text )
{GUCEF_TRACE;

    const std::string trimmed = Trimmed( text );
    const size_t eol = trimmed.find( '\n' );
    return std::string::npos == eol ? trimmed : trimmed.substr( 0, eol );
}

/*-------------------------------------------------------------------------*/

void
Split( const std::string& text, char separator, size_t maxParts, std::vector< std::string >& parts )
{GUCEF_TRACE;

    parts.clear();
    size_t begin = 0;
    while ( parts.size() + 1 < maxParts )
    {
        const size_t at = text.find( separator, begin );
        if ( std::string::npos == at )
            break;
        parts.push_back( text.substr( begin, at - begin ) );
        begin = at + 1;
    }
    parts.push_back( text.substr( begin ) );
}

/*-------------------------------------------------------------------------*/

bool
ParseTreeRecord( const std::string& record, SGitTreeEntry& entry, std::string& fullName )
{GUCEF_TRACE;

    // <mode> SP <type> SP <id> [SP <size, padded with spaces>] TAB <path>: the size is there with --long
    const size_t tab = record.find( '\t' );
    if ( std::string::npos == tab )
        return false;
    const std::string meta = record.substr( 0, tab );
    fullName = record.substr( tab + 1 );

    char mode[ 16 ]; char type[ 16 ]; char id[ 80 ]; char size[ 32 ];
    size[ 0 ] = '\0';
    const int fields = ::sscanf( meta.c_str(), "%15s %15s %79s %31s", mode, type, id, size );
    if ( fields < 3 )
        return false;

    const size_t slash = fullName.rfind( '/' );
    entry.name = ( std::string::npos == slash ? fullName : fullName.substr( slash + 1 ) ).c_str();
    entry.sha = id;
    entry.isDirectory = 0 == ::strcmp( type, "tree" );
    entry.isSubmodule = 0 == ::strcmp( type, "commit" );
    entry.isSymlink = 0 == ::strcmp( mode, "120000" );
    entry.isExecutable = 0 == ::strcmp( mode, "100755" );
    entry.size = ( entry.isDirectory || entry.isSubmodule || 4 != fields ) ? 0 : (UInt64) ::strtoull( size, GUCEF_NULL, 10 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
ParseTreeOutput( const std::string& output, TGitTreeEntryVector& entries, std::vector< std::string >* fullNames )
{GUCEF_TRACE;

    size_t begin = 0;
    while ( begin < output.size() )
    {
        size_t end = output.find( '\0', begin );
        if ( std::string::npos == end )
            end = output.size();
        SGitTreeEntry entry;
        std::string fullName;
        if ( ParseTreeRecord( output.substr( begin, end - begin ), entry, fullName ) )
        {
            entries.push_back( entry );
            if ( GUCEF_NULL != fullNames )
                fullNames->push_back( fullName );
        }
        begin = end + 1;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsSafePathText( const CORE::CString& path )
{GUCEF_TRACE;

    return CGitRepository::IsSafePathText( path );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitCliRepository::CGitCliRepository( const CGitSettings& settings )
    : CGitRepository( settings )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitCliRepository::~CGitCliRepository()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const char*
CGitCliRepository::GetBackendName( void ) const
{GUCEF_TRACE;

    return "git";
}

/*-------------------------------------------------------------------------*/

CORE::CProcess::TStringMap
CGitCliRepository::BuildEnvironment( void ) const
{GUCEF_TRACE;

    CORE::CProcess::TStringMap env;
    env[ "GIT_TERMINAL_PROMPT" ] = "0";
    env[ "GIT_ALLOW_PROTOCOL" ] = "file:git:http:https:ssh";
    env[ "GIT_OPTIONAL_LOCKS" ] = "0";
    env[ "LC_ALL" ] = "C";

    if ( !m_settings.sshKeyFile.IsNULLOrEmpty() )
    {
        const std::string key = m_settings.sshKeyFile.C_String();
        if ( std::string::npos == key.find_first_of( "'\"\n\r" ) )
            env[ "GIT_SSH_COMMAND" ] = ( "ssh -i '" + key + "' -o IdentitiesOnly=yes -o BatchMode=yes" ).c_str();
    }

    CORE::CString user;
    CORE::CString secret;
    ResolveCredentials( user, secret );

    if ( !secret.IsNULLOrEmpty() && !m_authority.IsNULLOrEmpty() )
    {
        const std::string pair = std::string( user.IsNULLOrEmpty() ? "git" : user.C_String() ) + ":" + secret.C_String();
        const CORE::CString encoded = CORE::Base64Encode( pair.c_str(), (UInt32) pair.size() );
        env[ "GIT_CONFIG_COUNT" ] = "1";
        env[ "GIT_CONFIG_KEY_0" ] = ( std::string( "http." ) + m_authority.C_String() + "/.extraHeader" ).c_str();
        env[ "GIT_CONFIG_VALUE_0" ] = ( std::string( "Authorization: Basic " ) + encoded.C_String() ).c_str();
    }
    return env;
}

/*-------------------------------------------------------------------------*/

CGitCliRepository::SRunResult
CGitCliRepository::Run( const CORE::CProcess::TStringVector& args, bool withGitDir, UInt32 timeoutMs, const CORE::CProcess::TStringMap* extraEnv, const std::string* input ) const
{GUCEF_TRACE;

    SRunResult result;

    TArgs fullArgs;
    if ( withGitDir )
    {
        fullArgs.push_back( CORE::CString( "--git-dir=" ) + m_gitDir );
        fullArgs.push_back( "--literal-pathspecs" );
    }
    fullArgs.insert( fullArgs.end(), args.begin(), args.end() );

    CORE::CProcess::TStringMap env = BuildEnvironment();
    if ( GUCEF_NULL != extraEnv )
    {
        for ( CORE::CProcess::TStringMap::const_iterator e = extraEnv->begin(); e != extraEnv->end(); ++e )
            env[ e->first ] = e->second;
    }
    CORE::CProcess process;
    if ( !process.LaunchWithPipes( m_settings.gitExecutable, fullArgs, true, true, true, CORE::CString(), env ) )
    {
        result.errorText = std::string( "the git program \"" ) + m_settings.gitExecutable.C_String() + "\" cannot be started";
        return result;
    }
    result.started = true;
    if ( GUCEF_NULL != input && !input->empty() && GUCEF_NULL != process.GetStdinPipe() )
        process.GetStdinPipe()->Write( input->data(), 1, (UInt32) input->size() );
    process.CloseStdinPipe();

    CORE::CProcessPipe* out = process.GetStdoutPipe();
    CORE::CProcessPipe* err = process.GetStderrPipe();
    const UInt64 start = MT::PrecisionTickCount();
    bool outDone = GUCEF_NULL == out;
    bool errDone = GUCEF_NULL == err;
    char buffer[ 16384 ];
    while ( !outDone || !errDone )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) timeoutMs )
        {
            result.timedOut = true;
            break;
        }
        if ( !outDone && out->WaitForData( errDone ? 50 : 5 ) )
        {
            const UInt32 got = out->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got )
                outDone = true;
            else
                result.output.append( buffer, got );
        }
        if ( !errDone && err->WaitForData( outDone ? 50 : 5 ) )
        {
            const UInt32 got = err->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got )
                errDone = true;
            else
            if ( result.errorText.size() < 65536 )
                result.errorText.append( buffer, got );
        }
    }

    if ( result.timedOut )
    {
        process.Terminate( false );
        return result;
    }
    Int32 exitCode = -1;
    if ( process.WaitForExit( 10000, exitCode ) )
        result.exitCode = exitCode;
    else
    {
        result.timedOut = true;
        process.Terminate( false );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitCliRepository::Describe( const char* what, const SRunResult& result ) const
{GUCEF_TRACE;

    std::string text = what;
    if ( !result.started )
        text += ": " + result.errorText;
    else
    if ( result.timedOut )
        text += ": timed out";
    else
    {
        const std::string line = FirstLine( result.errorText );
        text += ": git exit code " + CORE::ToString( result.exitCode ).STL_String() + ( line.empty() ? "" : ", " + line );
    }
    return Scrub( text );
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::Open( CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    if ( m_settings.repository.IsNULLOrEmpty() )
    {
        failure = "no repository given";
        return false;
    }
    if ( '-' == m_settings.repository.C_String()[ 0 ] )
    {
        failure = "the repository cannot start with '-'";
        return false;
    }
    if ( !m_settings.ref.IsNULLOrEmpty() && !IsSafeRef( m_settings.ref ) )
    {
        failure = "the ref is not usable";
        return false;
    }
    if ( !m_settings.subdirectory.IsNULLOrEmpty() && !IsSafePathText( m_settings.subdirectory ) )
    {
        failure = "the subdirectory is not usable";
        return false;
    }

    if ( !IsRemote() )
    {
        SRunResult result = Run( Args( "-C", m_settings.repository.C_String(), "rev-parse", "--absolute-git-dir" ), false, m_settings.commandTimeoutMs );
        if ( !result.IsOk() )
        {
            failure = Describe( ( "\"" + std::string( m_settings.repository.C_String() ) + "\" is not a usable git repository" ).c_str(), result );
            return false;
        }
        m_gitDir = Trimmed( result.output ).c_str();
        return !m_gitDir.IsNULLOrEmpty();
    }

    m_gitDir = MakeCloneFolder();
    if ( !CORE::DirExists( CORE::CombinePath( m_gitDir, "objects" ) ) )
    {
        CORE::CreateDirs( m_gitDir );
        SRunResult init = Run( Args( "init", "--bare", "--quiet", m_gitDir.C_String() ), false, m_settings.commandTimeoutMs );
        if ( !init.IsOk() )
        {
            failure = Describe( "the clone of the remote cannot be created", init );
            return false;
        }
    }
    SRunResult config = Run( Args( "config", "remote.origin.url", m_settings.repository.C_String() ), true, m_settings.commandTimeoutMs );
    if ( !config.IsOk() )
    {
        failure = Describe( "the clone of the remote cannot be configured", config );
        return false;
    }
    Run( Args( "config", "gc.auto", "0" ), true, m_settings.commandTimeoutMs );

    if ( m_settings.fetchOnMount )
    {
        CORE::CString fetchFailure;
        if ( !Fetch( fetchFailure ) )
        {
            if ( !HasRefs() )
            {
                failure = fetchFailure;
                return false;
            }
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "GitRepository: Cannot fetch \"" << m_settings.GetSafeRepository() << "\", the earlier clone is used: " << fetchFailure );
        }
    }
    else
    if ( !HasRefs() )
    {
        failure = "the remote was never fetched and fetchOnMount is off";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::HasRefs( void ) const
{GUCEF_TRACE;

    SRunResult result = Run( Args( "for-each-ref", "--count=1", "--format=%(refname)" ), true, m_settings.commandTimeoutMs );
    return result.IsOk() && !Trimmed( result.output ).empty();
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::FetchRemote( bool withFilter, CORE::CString& failure ) const
{GUCEF_TRACE;

    TArgs args;
    args.push_back( "-c" ); args.push_back( "gc.auto=0" );
    args.push_back( "fetch" ); args.push_back( "--quiet" ); args.push_back( "--prune" ); args.push_back( "--force" );
    args.push_back( "--no-tags" ); args.push_back( "--no-write-fetch-head" );
    if ( withFilter )
        args.push_back( "--filter=blob:none" );
    args.push_back( "origin" );
    args.push_back( "+refs/heads/*:refs/heads/*" );
    if ( m_settings.writeable && !m_settings.branch.IsNULLOrEmpty() && IsSafeRef( m_settings.branch ) )
    {
        // the branch that is written keeps its local commits: the remote state of the branch is only kept next to it
        args.push_back( CORE::CString( "^refs/heads/" ) + m_settings.branch );
    }
    args.push_back( "+refs/tags/*:refs/tags/*" );
    args.push_back( "+HEAD:refs/vfsgit/HEAD" );

    SRunResult result = Run( args, true, m_settings.commandTimeoutMs * 10 );
    if ( result.IsOk() && m_settings.writeable && !m_settings.branch.IsNULLOrEmpty() && IsSafeRef( m_settings.branch ) )
    {
        // a negative refspec applies to every positive one, so the remote state of all branches is fetched on its own
        TArgs trackArgs;
        trackArgs.push_back( "-c" ); trackArgs.push_back( "gc.auto=0" );
        trackArgs.push_back( "fetch" ); trackArgs.push_back( "--quiet" ); trackArgs.push_back( "--prune" ); trackArgs.push_back( "--force" );
        trackArgs.push_back( "--no-tags" ); trackArgs.push_back( "--no-write-fetch-head" );
        if ( withFilter )
            trackArgs.push_back( "--filter=blob:none" );
        trackArgs.push_back( "origin" );
        trackArgs.push_back( "+refs/heads/*:refs/vfsgit/remote/*" );
        result = Run( trackArgs, true, m_settings.commandTimeoutMs * 10 );
    }
    if ( result.IsOk() )
        return true;
    failure = Describe( ( "fetching \"" + std::string( m_settings.GetSafeRepository().C_String() ) + "\" failed" ).c_str(), result );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::Fetch( CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    if ( !IsRemote() )
        return true;
    bool fetched = m_settings.lazyBlobs && FetchRemote( true, failure );
    if ( !fetched )
    {
        failure.Clear();
        fetched = FetchRemote( false, failure );
    }
    if ( fetched && m_settings.writeable )
        SyncWriteBranch();
    return fetched;
}

/*-------------------------------------------------------------------------*/

void
CGitCliRepository::SyncWriteBranch( void ) const
{GUCEF_TRACE;

    // the local branch follows the remote one as long as it has no commits of its own that the remote lacks
    if ( m_settings.branch.IsNULLOrEmpty() || !IsSafeRef( m_settings.branch ) )
        return;
    const std::string remoteRef = std::string( "refs/vfsgit/remote/" ) + m_settings.branch.C_String();
    const std::string localRef = std::string( "refs/heads/" ) + m_settings.branch.C_String();
    SRunResult remote = Run( Args( "rev-parse", "--verify", "--quiet", ( remoteRef + "^{commit}" ).c_str() ), true, m_settings.commandTimeoutMs );
    if ( !remote.IsOk() )
        return;
    const std::string remoteId = Trimmed( remote.output );
    SRunResult local = Run( Args( "rev-parse", "--verify", "--quiet", ( localRef + "^{commit}" ).c_str() ), true, m_settings.commandTimeoutMs );
    if ( !local.IsOk() )
    {
        Run( Args( "update-ref", localRef.c_str(), remoteId.c_str(), std::string( remoteId.size(), '0' ).c_str() ), true, m_settings.commandTimeoutMs );
        return;
    }
    const std::string localId = Trimmed( local.output );
    if ( localId == remoteId )
        return;
    SRunResult ancestor = Run( Args( "merge-base", "--is-ancestor", localId.c_str(), remoteId.c_str() ), true, m_settings.commandTimeoutMs );
    if ( ancestor.IsOk() )
        Run( Args( "update-ref", localRef.c_str(), remoteId.c_str(), localId.c_str() ), true, m_settings.commandTimeoutMs );
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::ResolveCommit( const CORE::CString& ref, CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    commitId.Clear();
    failure.Clear();

    CORE::CString name = ref;
    if ( name.IsNULLOrEmpty() )
        name = "HEAD";
    if ( !IsSafeRef( name ) )
    {
        failure = "the ref is not usable";
        return false;
    }
    // the HEAD of a clone is the HEAD of the remote as it was fetched
    if ( IsRemote() && name == "HEAD" )
        name = "refs/vfsgit/HEAD";

    const std::string spec = std::string( name.C_String() ) + "^{commit}";
    SRunResult result = Run( Args( "rev-parse", "--verify", "--quiet", spec.c_str() ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() && IsRemote() && name.Length() == 40 && IsHexId( name ) )
    {
        // a commit that no branch or tag leads to: the server may hand it out by its id
        SRunResult fetched = Run( Args( "fetch", "--quiet", "--no-write-fetch-head", "origin", name.C_String() ), true, m_settings.commandTimeoutMs * 10 );
        if ( fetched.IsOk() )
            result = Run( Args( "rev-parse", "--verify", "--quiet", spec.c_str() ), true, m_settings.commandTimeoutMs );
    }
    if ( !result.IsOk() )
    {
        failure = result.started && !result.timedOut && 1 == result.exitCode ? CORE::CString( "there is no branch, tag or commit \"" ) + ref + "\"" : Describe( "the ref cannot be resolved", result );
        return false;
    }
    commitId = Trimmed( result.output ).c_str();
    return !commitId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::StatPath( const CORE::CString& commitId, const CORE::CString& path, SGitTreeEntry& entry, bool& exists, CORE::CString& failure ) const
{GUCEF_TRACE;

    exists = false;
    failure.Clear();
    if ( !IsHexId( commitId ) || !IsSafePathText( path ) )
    {
        failure = "invalid commit or path";
        return false;
    }
    if ( path.IsNULLOrEmpty() )
    {
        SRunResult root = Run( Args( "rev-parse", "--verify", "--quiet", ( std::string( commitId.C_String() ) + "^{tree}" ).c_str() ), true, m_settings.commandTimeoutMs );
        if ( !root.IsOk() )
        {
            failure = Describe( "the commit cannot be read", root );
            return false;
        }
        entry = SGitTreeEntry();
        entry.isDirectory = true;
        entry.sha = Trimmed( root.output ).c_str();
        exists = true;
        return true;
    }

    SRunResult result = Run( Args( "ls-tree", "-z", "-l", commitId.C_String(), "--", path.C_String() ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
    {
        failure = Describe( "the path cannot be looked up", result );
        return false;
    }
    TGitTreeEntryVector entries;
    std::vector< std::string > names;
    ParseTreeOutput( result.output, entries, &names );
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        if ( names[ i ] == path.C_String() && !entries[ i ].isSubmodule )
        {
            entry = entries[ i ];
            exists = true;
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::ListDirectory( const CORE::CString& commitId, const CORE::CString& path, bool withSizes, TGitTreeEntryVector& entries, bool& dirExists, CORE::CString& failure ) const
{GUCEF_TRACE;

    entries.clear();
    dirExists = false;
    failure.Clear();
    if ( !IsHexId( commitId ) || !IsSafePathText( path ) )
    {
        failure = "invalid commit or path";
        return false;
    }

    const std::string spec = std::string( commitId.C_String() ) + ":" + path.C_String();
    TArgs listArgs = Args( "ls-tree", "-z" );
    if ( withSizes )
        listArgs.push_back( "-l" );
    listArgs.push_back( spec.c_str() );
    SRunResult result = Run( listArgs, true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
    {
        // a path that is not there, or is a file, is an answer; a commit that cannot be read is not
        SRunResult commit = Run( Args( "rev-parse", "--verify", "--quiet", ( std::string( commitId.C_String() ) + "^{commit}" ).c_str() ), true, m_settings.commandTimeoutMs );
        if ( commit.IsOk() && result.started && !result.timedOut )
            return true;
        failure = Describe( "the directory cannot be listed", result );
        return false;
    }
    dirExists = true;
    TGitTreeEntryVector all;
    ParseTreeOutput( result.output, all, GUCEF_NULL );
    for ( size_t i = 0; i < all.size(); ++i )
    {
        if ( !all[ i ].isSubmodule )
            entries.push_back( all[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::ListRefs( TGitRefVector& refs, CORE::CString& failure ) const
{GUCEF_TRACE;

    refs.clear();
    failure.Clear();
    SRunResult result = Run( Args( "for-each-ref", "--format=%(refname)%09%(objectname)%09%(objecttype)%09%(*objectname)%09%(*objecttype)", "refs/heads", "refs/tags" ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
    {
        failure = Describe( "the refs cannot be listed", result );
        return false;
    }
    size_t begin = 0;
    while ( begin < result.output.size() )
    {
        size_t end = result.output.find( '\n', begin );
        if ( std::string::npos == end )
            end = result.output.size();
        std::vector< std::string > parts;
        Split( result.output.substr( begin, end - begin ), '\t', 5, parts );
        begin = end + 1;
        if ( parts.size() < 5 )
            continue;

        SGitRef ref;
        const std::string& full = parts[ 0 ];
        ref.isTag = 0 == full.compare( 0, 10, "refs/tags/" );
        ref.name = full.substr( ref.isTag ? 10 : 11 ).c_str();
        if ( parts[ 2 ] == "commit" )
            ref.commit = parts[ 1 ].c_str();
        else
        if ( parts[ 2 ] == "tag" && parts[ 4 ] == "commit" )
            ref.commit = parts[ 3 ].c_str();
        else
            continue;
        refs.push_back( ref );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::ListCommits( const CORE::CString& commitId, UInt32 maxCount, TGitCommitVector& commits, CORE::CString& failure ) const
{GUCEF_TRACE;

    commits.clear();
    failure.Clear();
    if ( !IsHexId( commitId ) )
    {
        failure = "invalid commit";
        return false;
    }
    const std::string count = "--max-count=" + CORE::ToString( maxCount ).STL_String();
    SRunResult result = Run( Args( "log", count.c_str(), "--format=%H%x09%ct%x09%s", commitId.C_String(), "--" ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
    {
        failure = Describe( "the history cannot be read", result );
        return false;
    }
    size_t begin = 0;
    while ( begin < result.output.size() )
    {
        size_t end = result.output.find( '\n', begin );
        if ( std::string::npos == end )
            end = result.output.size();
        std::vector< std::string > parts;
        Split( result.output.substr( begin, end - begin ), '\t', 3, parts );
        begin = end + 1;
        if ( parts.size() < 3 )
            continue;
        SGitCommit commit;
        commit.id = parts[ 0 ].c_str();
        commit.timeUtcMs = (UInt64) ::strtoull( parts[ 1 ].c_str(), GUCEF_NULL, 10 ) * 1000;
        commit.subject = parts[ 2 ].c_str();
        commits.push_back( commit );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CGitCliRepository::GetCommitTimeUtcMs( const CORE::CString& commitId ) const
{GUCEF_TRACE;

    if ( !IsHexId( commitId ) )
        return 0;
    SRunResult result = Run( Args( "show", "-s", "--format=%ct", commitId.C_String() ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
        return 0;
    return (UInt64) ::strtoull( Trimmed( result.output ).c_str(), GUCEF_NULL, 10 ) * 1000;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::LaunchBlobReader( const CORE::CString& blobId, CORE::CProcess& process ) const
{GUCEF_TRACE;

    if ( !IsHexId( blobId ) )
        return false;
    TArgs args;
    args.push_back( CORE::CString( "--git-dir=" ) + m_gitDir );
    args.push_back( "cat-file" );
    args.push_back( "blob" );
    args.push_back( blobId );
    if ( !process.LaunchWithPipes( m_settings.gitExecutable, args, true, true, true, CORE::CString(), BuildEnvironment() ) )
        return false;
    process.CloseStdinPipe();
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The stream of 'git cat-file blob': a process whose output is read until it ends */
class CGitCliBlobReader : public CGitBlobReader
{
    public:

    CGitCliBlobReader( const CGitCliRepository& repository, const CORE::CString& blobId )
        : m_repository( repository )
        , m_process()
        , m_started( false )
    {GUCEF_TRACE;

        m_started = repository.LaunchBlobReader( blobId, m_process );
    }

    virtual ~CGitCliBlobReader() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_process.Terminate( false );
    }

    bool IsStarted( void ) const { return m_started; }

    virtual UInt32 Read( void* buffer, UInt32 length, const TGitShutdownFlagPtr& shutdown, EStatus& status ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        status = STATUS_OK;
        CORE::CProcessPipe* out = m_process.GetStdoutPipe();
        CORE::CProcessPipe* err = m_process.GetStderrPipe();
        if ( GUCEF_NULL == out )
            return 0;
        char scratch[ 1024 ];
        UInt32 total = 0;
        UInt64 lastProgress = MT::PrecisionTickCount();
        const Float64 stallMs = (Float64) m_repository.GetSettings().commandTimeoutMs;
        while ( total < length )
        {
            if ( !shutdown.IsNULL() && 0 != shutdown->Load() )
            {
                status = STATUS_CANCELLED;
                return total;
            }
            if ( out->WaitForData( 100 ) )
            {
                const UInt32 got = out->ReadSome( static_cast< char* >( buffer ) + total, length - total );
                if ( 0 == got )
                    break;
                total += got;
                lastProgress = MT::PrecisionTickCount();
                continue;
            }
            // keep the error stream empty: a child that fills it stops
            if ( GUCEF_NULL != err && err->WaitForData( 0 ) )
                err->ReadSome( scratch, sizeof( scratch ) );
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - lastProgress ) > stallMs )
            {
                status = STATUS_TIMEOUT;
                return total;
            }
        }
        return total;
    }

    virtual CORE::CString GetErrorText( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        std::string text;
        CORE::CProcessPipe* err = m_process.GetStderrPipe();
        char buffer[ 2048 ];
        while ( GUCEF_NULL != err && text.size() < 2048 && err->WaitForData( 100 ) )
        {
            const UInt32 got = err->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got )
                break;
            text.append( buffer, got );
        }
        const size_t eol = text.find( '\n' );
        return m_repository.Scrub( std::string::npos == eol ? text : text.substr( 0, eol ) );
    }

    private:

    const CGitCliRepository& m_repository;
    CORE::CProcess m_process;
    bool m_started;
};

/*-------------------------------------------------------------------------*/

CORE::CString
UniqueSuffix( void )
{GUCEF_TRACE;

    static MT::CTAtomic< UInt32 > counter( 0 );
    const UInt32 n = ++counter;
    return ( CORE::ToString( (UInt64) MT::PrecisionTickCount() ).STL_String() + "-" + CORE::ToString( n ).STL_String() ).c_str();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CGitBlobReader*
CGitCliRepository::OpenBlobReader( const CORE::CString& blobId ) const
{GUCEF_TRACE;

    CGitCliBlobReader* reader = GUCEF_NEW CGitCliBlobReader( *this, blobId );
    if ( !reader->IsStarted() )
    {
        GUCEF_DELETE reader;
        return GUCEF_NULL;
    }
    return reader;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::WriteBlob( const CORE::CString& filePath, CORE::CString& blobId, CORE::CString& failure ) const
{GUCEF_TRACE;

    blobId.Clear();
    failure.Clear();
    if ( filePath.IsNULLOrEmpty() || '-' == filePath.C_String()[ 0 ] )
    {
        failure = "the file to store is not usable";
        return false;
    }
    SRunResult result = Run( Args( "hash-object", "-w", "--no-filters", "--", filePath.C_String() ), true, m_settings.commandTimeoutMs * 10 );
    if ( !result.IsOk() )
    {
        failure = Describe( "the content cannot be stored in the repository", result );
        return false;
    }
    blobId = Trimmed( result.output ).c_str();
    if ( !IsHexId( blobId ) )
    {
        failure = "git gave no object id for the content";
        blobId.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::CreateCommit( const CORE::CString& parentCommit, const TGitChangeVector& changes, const SGitSignature& author, const CORE::CString& message, CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    commitId.Clear();
    failure.Clear();
    if ( !parentCommit.IsNULLOrEmpty() && !IsHexId( parentCommit ) )
    {
        failure = "the parent commit is not usable";
        return false;
    }

    // the changes as the input of update-index --index-info: a mode of 0 removes the path
    std::string input;
    for ( size_t i = 0; i < changes.size(); ++i )
    {
        const SGitChange& change = changes[ i ];
        const std::string path = change.path.C_String();
        if ( path.empty() || '/' == path[ 0 ] || '/' == path[ path.size() - 1 ] || std::string::npos != path.find( "//" ) || !IsSafePathText( change.path ) )
        {
            failure = "the path \"" + change.path + "\" is not usable in a commit";
            return false;
        }
        if ( change.deleted )
            input += "0 " + std::string( 40, '0' ) + "\t" + path;
        else
        {
            if ( !IsHexId( change.blobId ) )
            {
                failure = "the content of \"" + change.path + "\" has no object id";
                return false;
            }
            input += std::string( change.executable ? "100755 " : "100644 " ) + change.blobId.C_String() + "\t" + path;
        }
        input.push_back( '\0' );
    }

    const CORE::CString indexFile = CORE::CombinePath( m_gitDir, ( std::string( "gucef-vfs-index-" ) + UniqueSuffix().C_String() ).c_str() );
    CORE::CProcess::TStringMap env;
    env[ "GIT_INDEX_FILE" ] = indexFile;
    struct SIndexCleaner
    {
        CORE::CString file;
        ~SIndexCleaner() { CORE::DeleteFile( file ); CORE::DeleteFile( file + ".lock" ); }
    } cleaner;
    cleaner.file = indexFile;

    if ( !parentCommit.IsNULLOrEmpty() )
    {
        SRunResult read = Run( Args( "read-tree", parentCommit.C_String() ), true, m_settings.commandTimeoutMs, &env );
        if ( !read.IsOk() )
        {
            failure = Describe( "the tree of the parent commit cannot be read", read );
            return false;
        }
    }
    if ( !input.empty() )
    {
        SRunResult update = Run( Args( "update-index", "--add", "--replace", "-z", "--index-info" ), true, m_settings.commandTimeoutMs * 10, &env, &input );
        if ( !update.IsOk() )
        {
            failure = Describe( "the changes cannot be applied to the tree", update );
            return false;
        }
    }
    SRunResult tree = Run( Args( "write-tree" ), true, m_settings.commandTimeoutMs, &env );
    const std::string treeId = Trimmed( tree.output );
    if ( !tree.IsOk() || !IsHexId( treeId.c_str() ) )
    {
        failure = Describe( "the tree of the commit cannot be written", tree );
        return false;
    }

    CORE::CProcess::TStringMap commitEnv;
    commitEnv[ "GIT_AUTHOR_NAME" ] = author.name;
    commitEnv[ "GIT_AUTHOR_EMAIL" ] = author.email;
    commitEnv[ "GIT_COMMITTER_NAME" ] = author.name;
    commitEnv[ "GIT_COMMITTER_EMAIL" ] = author.email;
    TArgs commitArgs = Args( "-c", "commit.gpgsign=false", "commit-tree", treeId.c_str() );
    if ( !parentCommit.IsNULLOrEmpty() )
    {
        commitArgs.push_back( "-p" );
        commitArgs.push_back( parentCommit );
    }
    commitArgs.push_back( "-m" );
    commitArgs.push_back( message.IsNULLOrEmpty() ? CORE::CString( "VFS write" ) : message );
    SRunResult commit = Run( commitArgs, true, m_settings.commandTimeoutMs, &commitEnv );
    commitId = Trimmed( commit.output ).c_str();
    if ( !commit.IsOk() || !IsHexId( commitId ) )
    {
        failure = Describe( "the commit cannot be made", commit );
        commitId.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::GetBranchTip( const CORE::CString& branch, CORE::CString& commitId, bool& exists, CORE::CString& failure ) const
{GUCEF_TRACE;

    commitId.Clear();
    exists = false;
    failure.Clear();
    if ( !IsSafeRef( branch ) )
    {
        failure = "the branch name is not usable";
        return false;
    }
    SRunResult result = Run( Args( "rev-parse", "--verify", "--quiet", ( std::string( "refs/heads/" ) + branch.C_String() + "^{commit}" ).c_str() ), true, m_settings.commandTimeoutMs );
    if ( result.IsOk() )
    {
        commitId = Trimmed( result.output ).c_str();
        exists = true;
        return true;
    }
    if ( result.started && !result.timedOut && 1 == result.exitCode )
        return true;
    failure = Describe( "the branch cannot be looked up", result );
    return false;
}

/*-------------------------------------------------------------------------*/

EGitRefResult
CGitCliRepository::UpdateBranch( const CORE::CString& branch, const CORE::CString& newCommit, const CORE::CString& expectedOld, CORE::CString& failure ) const
{GUCEF_TRACE;

    failure.Clear();
    if ( !IsSafeRef( branch ) || ( !newCommit.IsNULLOrEmpty() && !IsHexId( newCommit ) ) || ( !expectedOld.IsNULLOrEmpty() && !IsHexId( expectedOld ) ) )
    {
        failure = "the branch or commit is not usable";
        return GITREF_FAILED;
    }
    const std::string ref = std::string( "refs/heads/" ) + branch.C_String();
    const size_t idLength = newCommit.IsNULLOrEmpty() ? ( expectedOld.IsNULLOrEmpty() ? 40 : expectedOld.Length() ) : newCommit.Length();
    const std::string none( idLength, '0' );
    SRunResult result;
    if ( newCommit.IsNULLOrEmpty() )
        result = Run( Args( "update-ref", "-d", ref.c_str(), expectedOld.IsNULLOrEmpty() ? none.c_str() : expectedOld.C_String() ), true, m_settings.commandTimeoutMs );
    else
        result = Run( Args( "update-ref", "-m", "gucef vfs commit", ref.c_str(), newCommit.C_String(), expectedOld.IsNULLOrEmpty() ? none.c_str() : expectedOld.C_String() ), true, m_settings.commandTimeoutMs );
    if ( result.IsOk() )
        return GITREF_OK;

    // a branch that is not where it was expected is the other writer being first; anything else is a failure
    CORE::CString tip;
    bool exists = false;
    CORE::CString lookupFailure;
    if ( GetBranchTip( branch, tip, exists, lookupFailure ) && ( expectedOld.IsNULLOrEmpty() ? exists : ( !exists || tip != expectedOld ) ) )
    {
        failure = "the branch \"" + branch + "\" moved: it is at " + ( exists ? tip : CORE::CString( "nothing" ) ) + " and not at " + ( expectedOld.IsNULLOrEmpty() ? CORE::CString( "nothing" ) : expectedOld );
        return GITREF_MOVED;
    }
    failure = Describe( "the branch cannot be moved", result );
    return GITREF_FAILED;
}

/*-------------------------------------------------------------------------*/

EGitPushResult
CGitCliRepository::PushBranch( const CORE::CString& branch, const CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    failure.Clear();
    if ( !IsSafeRef( branch ) || !IsHexId( commitId ) )
    {
        failure = "the branch or commit is not usable";
        return GITPUSH_FAILED;
    }
    const CORE::CString remote = IsRemote() ? CORE::CString( "origin" ) : m_settings.pushRemote;
    if ( remote.IsNULLOrEmpty() || '-' == remote.C_String()[ 0 ] )
    {
        failure = "the remote to push to is not usable";
        return GITPUSH_FAILED;
    }
    const std::string refspec = std::string( commitId.C_String() ) + ":refs/heads/" + branch.C_String();
    SRunResult result = Run( Args( "push", "--quiet", "--no-verify", remote.C_String(), refspec.c_str() ), true, m_settings.commandTimeoutMs * 10 );
    if ( result.IsOk() )
        return GITPUSH_OK;
    const std::string& text = result.errorText;
    if ( result.started && !result.timedOut && ( std::string::npos != text.find( "rejected" ) || std::string::npos != text.find( "non-fast-forward" ) || std::string::npos != text.find( "fetch first" ) ) )
    {
        failure = "the remote has commits that the branch \"" + branch + "\" lacks, the push was rejected";
        return GITPUSH_REJECTED;
    }
    failure = Describe( "the push failed", result );
    return GITPUSH_FAILED;
}

/*-------------------------------------------------------------------------*/

bool
CGitCliRepository::IsBranchCheckedOut( const CORE::CString& branch, CORE::CString& where ) const
{GUCEF_TRACE;

    where.Clear();
    SRunResult result = Run( Args( "worktree", "list", "--porcelain" ), true, m_settings.commandTimeoutMs );
    if ( !result.IsOk() )
        return false;
    const std::string wanted = std::string( "branch refs/heads/" ) + branch.C_String();
    std::string currentTree;
    size_t begin = 0;
    while ( begin < result.output.size() )
    {
        size_t end = result.output.find( '\n', begin );
        if ( std::string::npos == end )
            end = result.output.size();
        const std::string line = result.output.substr( begin, end - begin );
        begin = end + 1;
        if ( 0 == line.compare( 0, 9, "worktree " ) )
            currentTree = line.substr( 9 );
        else
        if ( line == wanted )
        {
            where = currentTree.c_str();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
