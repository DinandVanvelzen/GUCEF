/*
 *  gucefMcpLocalLlm: MCP server that delegates coding tasks to local LLMs
 *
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

#include <cstdlib>
#include <fstream>

#include "dvcppfileutils.h"
#include "dvcppstringutils.h"
#include "CDataNode.h"
#include "gucefCORE_Logging.h"
#include "gucefCOM_CJsonRpcEndpoint.h"
#include "gucefMcpLocalLlm_ProcessRun.h"
#include "gucefMcpLocalLlm_TaskSources.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpLocalLlm {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* SourcesFormat = "GUCEF.AgentTaskSources";
static const UInt64 MaxSourcesFileBytes = 256 * 1024;
static const UInt32 MaxSourcePaths = 64;
static const UInt32 DefaultSourceMiB = 1024;
static const UInt32 MaxSourceMiB = 65536;
static const UInt32 CopyTimeoutInMs = 600000;
static const char* StatesDirName = "states.git";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

STaskSource::STaskSource( void )
    : name()
    , repo()
    , revision( "HEAD" )
    , paths()
    , maxBytes( (UInt64) DefaultSourceMiB * 1048576 )
{
}

/*-------------------------------------------------------------------------*/

bool
IsValidTaskSourceName( const CORE::CString& name )
{
    const std::string text = name.STL_String();
    if ( text.empty() || text.size() > 64 )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        const bool alnum = ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' );
        if ( !alnum && ( 0 == i || ( '.' != c && '_' != c && '-' != c ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A revision git takes as one: a ref name or an expression such as HEAD~1, never an option, a range or rev:path */
static bool
IsSafeRevision( const std::string& text )
{
    if ( text.empty() || text.size() > 128 || '-' == text[ 0 ] || std::string::npos != text.find( ".." ) )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' );
        if ( !plain && std::string::npos == std::string( "._/@{}~^-" ).find( c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A path of a repository to copy: relative, below the root, and of plain characters only (no pathspec magic) */
static bool
IsSafeSourcePath( const std::string& text )
{
    if ( text.empty() || text.size() > 512 || '/' == text[ 0 ] || '-' == text[ 0 ] || '/' == text[ text.size()-1 ] )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' );
        if ( !plain && std::string::npos == std::string( "._/+-" ).find( c ) )
            return false;
    }
    size_t start = 0;
    while ( start <= text.size() )
    {
        size_t end = text.find( '/', start );
        if ( std::string::npos == end )
            end = text.size();
        const std::string segment = text.substr( start, end - start );
        if ( segment.empty() || "." == segment || ".." == segment )
            return false;
        start = end + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** An absolute path without . or .. segments and without control characters */
static bool
IsPlainAbsolutePath( const std::string& text )
{
    if ( text.size() < 2 || '/' != text[ 0 ] || text.size() > 4096 )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
        if ( (unsigned char) text[ i ] < 0x20 )
            return false;
    const std::string rest = text.substr( 1 );
    size_t start = 0;
    while ( start <= rest.size() )
    {
        size_t end = rest.find( '/', start );
        if ( std::string::npos == end )
            end = rest.size();
        const std::string segment = rest.substr( start, end - start );
        if ( ( segment.empty() && end != rest.size() ) || "." == segment || ".." == segment )
            return false;
        start = end + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The names of the members of an object node: its attributes and its children */
static bool
OnlyKnownMembers( const CORE::CDataNode& node, const char** known, size_t count, CORE::CString& unknown )
{
    for ( UInt32 i=0; i<node.GetAttCount(); ++i )
    {
        const CORE::CString& key = (*node.GetAttribute( i )).first;
        bool found = false;
        for ( size_t k=0; k<count && !found; ++k )
            found = key == known[ k ];
        if ( !found )
        {
            unknown = key;
            return false;
        }
    }
    for ( CORE::CDataNode::const_iterator i = node.ConstBegin(); i != node.ConstEnd(); ++i )
    {
        const CORE::CString& key = (*i)->GetName();
        bool found = false;
        for ( size_t k=0; k<count && !found; ++k )
            found = key == known[ k ];
        if ( !found )
        {
            unknown = key;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A text member; absent: 'value' stays. @return false when it is there and no text */
static bool
TextMember( const CORE::CDataNode& node, const char* key, CORE::CString& value )
{
    const CORE::CDataNode::TKeyValuePair* attribute = node.GetAttribute( key );
    if ( GUCEF_NULL == attribute )
        return GUCEF_NULL == node.FindChild( key );
    if ( !(*attribute).second.IsString() )
        return false;
    value = (*attribute).second.AsString();
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ReadSource( const CORE::CDataNode& node, STaskSource& source, CORE::CString& reason )
{
    static const char* known[] = { "name", "repo", "revision", "paths", "maxMiB" };
    CORE::CString unknown;
    if ( GUCEF_DATATYPE_OBJECT != node.GetNodeType() )
    {
        reason = "an entry of sources is not an object";
        return false;
    }
    if ( !OnlyKnownMembers( node, known, sizeof( known ) / sizeof( known[ 0 ] ), unknown ) )
    {
        reason = "unknown key in a source: " + CORE::CString( unknown.STL_String().substr( 0, 64 ) );
        return false;
    }
    if ( !TextMember( node, "name", source.name ) || !IsValidTaskSourceName( source.name ) )
    {
        reason = "a source has no name of [a-z0-9][a-z0-9._-]*";
        return false;
    }
    const CORE::CString where = "source " + source.name + ": ";
    if ( !TextMember( node, "repo", source.repo ) || !IsPlainAbsolutePath( source.repo.STL_String() ) )
    {
        reason = where + "repo is not an absolute path";
        return false;
    }
    if ( !TextMember( node, "revision", source.revision ) || !IsSafeRevision( source.revision.STL_String() ) )
    {
        reason = where + "revision is not a ref name or a revision such as HEAD~1";
        return false;
    }
    const CORE::CDataNode* paths = node.FindChild( "paths" );
    if ( GUCEF_NULL != paths )
    {
        if ( GUCEF_DATATYPE_ARRAY != paths->GetNodeType() )
        {
            reason = where + "paths is not a list";
            return false;
        }
        const CORE::CDataNode::TVariantVector items = paths->GetChildrenValues();
        if ( items.size() != paths->GetNrOfChildNodes() || items.size() > MaxSourcePaths )
        {
            reason = where + "paths is a list of at most " + CORE::UInt32ToString( MaxSourcePaths ) + " texts";
            return false;
        }
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( !items[ i ].IsString() || !IsSafeSourcePath( items[ i ].AsString().STL_String() ) )
            {
                reason = where + "paths holds a path that is not relative or not plain (letters, digits, . _ / + -)";
                return false;
            }
            source.paths.push_back( items[ i ].AsString() );
        }
    }
    const CORE::CDataNode::TKeyValuePair* size = node.GetAttribute( "maxMiB" );
    if ( GUCEF_NULL != size )
    {
        const Int64 mib = (*size).second.AsInt64( -1 );
        if ( !(*size).second.IsInteger() || mib < 1 || mib > (Int64) MaxSourceMiB )
        {
            reason = where + "maxMiB is a whole number from 1 to " + CORE::UInt32ToString( MaxSourceMiB );
            return false;
        }
        source.maxBytes = (UInt64) mib * 1048576;
    }
    else
    if ( GUCEF_NULL != node.FindChild( "maxMiB" ) )
    {
        reason = where + "maxMiB is not a number";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadTaskSources( const CORE::CString& file, TTaskSourceMap& sources, CORE::CString& reason )
{GUCEF_TRACE;

    sources.clear();
    if ( !CORE::FileExists( file ) )
    {
        reason = "the sources file " + file + " is not there";
        return false;
    }
    if ( CORE::FileSize( file ) > MaxSourcesFileBytes )
    {
        reason = "the sources file is larger than " + CORE::UInt64ToString( MaxSourcesFileBytes ) + " bytes";
        return false;
    }
    std::ifstream stream( file.C_String(), std::ios::in | std::ios::binary );
    std::string content( ( std::istreambuf_iterator< char >( stream ) ), std::istreambuf_iterator< char >() );
    CORE::CDataNode root;
    if ( content.empty() || !COM::CJsonRpcEndpoint::ParseJsonText( CORE::CString( content ), root ) || GUCEF_DATATYPE_OBJECT != root.GetNodeType() )
    {
        reason = "the sources file is not a JSON object";
        return false;
    }
    static const char* known[] = { "format", "version", "sources" };
    CORE::CString unknown;
    if ( !OnlyKnownMembers( root, known, sizeof( known ) / sizeof( known[ 0 ] ), unknown ) )
    {
        reason = "unknown key in the sources file: " + CORE::CString( unknown.STL_String().substr( 0, 64 ) );
        return false;
    }
    CORE::CString format;
    if ( !TextMember( root, "format", format ) || format != SourcesFormat || root.GetAttributeValue( "version" ).AsInt64( 0 ) != 1 )
    {
        reason = CORE::CString( "the sources file is not of format " ) + SourcesFormat + " version 1";
        return false;
    }
    const CORE::CDataNode* list = root.FindChild( "sources" );
    if ( GUCEF_NULL == list || GUCEF_DATATYPE_ARRAY != list->GetNodeType() )
    {
        reason = "the sources file has no list sources";
        return false;
    }
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        STaskSource source;
        if ( !ReadSource( *(*i), source, reason ) )
        {
            sources.clear();
            return false;
        }
        if ( sources.find( source.name ) != sources.end() )
        {
            reason = "the source " + source.name + " is there twice";
            sources.clear();
            return false;
        }
        sources[ source.name ] = source;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Runs a program to its end; 'output' is what it wrote. @return whether it exited with 0 in time */
static bool
RunTool( const CORE::CString& exe, const CORE::CProcess::TStringVector& args, const CORE::CProcess::TStringMap& env, CORE::CString& output )
{GUCEF_TRACE;

    CProcessRun run;
    if ( !run.Start( exe, args, CORE::CString::Empty, env, CopyTimeoutInMs ) )
    {
        output = exe + " could not be started";
        return false;
    }
    run.RunToEnd();
    output = run.GetOutput();
    if ( run.TimedOut() )
        output = exe + " took longer than " + CORE::UInt32ToString( CopyTimeoutInMs / 1000 ) + " s";
    return !run.TimedOut() && 0 == run.GetExitCode();
}

/*-------------------------------------------------------------------------*/

/** The first line of an output, at most 200 characters, for a reason */
static CORE::CString
Brief( const CORE::CString& output )
{
    const std::string text = output.STL_String();
    std::string line = text.substr( 0, text.find_first_of( "\r\n" ) );
    if ( line.size() > 200 )
        line = line.substr( 0, 200 );
    return CORE::CString( line );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CTaskSourceCopy::CTaskSourceCopy( void )
    : m_name()
    , m_commit()
    , m_copyDir()
    , m_taskDir()
    , m_tree()
    , m_env()
{
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTaskSourceCopy::GetCommit( void ) const
{
    return m_commit;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTaskSourceCopy::GetName( void ) const
{
    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
CTaskSourceCopy::Git( const CORE::CProcess::TStringVector& gitArgs, CORE::CString& output ) const
{GUCEF_TRACE;

    // the configuration of the repository of the states only; nothing of the copy can name a program to run
    CORE::CProcess::TStringVector args;
    const char* settings[] = { "core.fsmonitor=", "core.hooksPath=/dev/null", "core.attributesFile=/dev/null", "core.excludesFile=/dev/null",
                               "core.autocrlf=false", "core.safecrlf=false", "core.symlinks=true", "core.quotepath=off" };
    for ( size_t i=0; i<sizeof( settings ) / sizeof( settings[ 0 ] ); ++i )
    {
        args.push_back( "-c" );
        args.push_back( settings[ i ] );
    }
    args.insert( args.end(), gitArgs.begin(), gitArgs.end() );
    return RunTool( "git", args, m_env, output );
}

/*-------------------------------------------------------------------------*/

bool
CTaskSourceCopy::WriteTree( CORE::CString& tree, CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CProcess::TStringVector args;
    CORE::CString output;
    args.push_back( "add" );
    args.push_back( "--all" );
    args.push_back( "--force" );            // what a .gitignore of the copy names is part of the change as well
    args.push_back( "--" );
    args.push_back( "." );
    if ( !Git( args, output ) )
    {
        reason = "the state of the copy " + m_name + " cannot be written: " + Brief( output );
        return false;
    }
    args.clear();
    args.push_back( "write-tree" );
    if ( !Git( args, output ) )
    {
        reason = "the state of the copy " + m_name + " cannot be written: " + Brief( output );
        return false;
    }
    tree = Brief( output ).Trim( true ).Trim( false );
    return !tree.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CTaskSourceCopy::Make( const STaskSource& source, const CORE::CString& workDir, const CORE::CString& taskDir, CORE::CString& reason )
{GUCEF_TRACE;

    m_name = source.name;
    m_taskDir = taskDir;
    m_copyDir = CORE::CombinePath( workDir, source.name );
    if ( !CORE::DirExists( source.repo ) )
    {
        reason = "the repository of the source " + source.name + " is not there";
        return false;
    }

    // the commit, from the repository of the source as it is; nothing of its work tree is read
    CORE::CProcess::TStringVector args;
    CORE::CProcess::TStringMap noEnv;
    CORE::CString output;
    args.push_back( "-C" );
    args.push_back( source.repo );
    args.push_back( "-c" );
    args.push_back( "core.fsmonitor=" );
    args.push_back( "rev-parse" );
    args.push_back( "--verify" );
    args.push_back( "--quiet" );
    args.push_back( "--end-of-options" );
    args.push_back( source.revision + "^{commit}" );
    if ( !RunTool( "git", args, noEnv, output ) )
    {
        reason = "the source " + source.name + " has no commit " + source.revision;
        return false;
    }
    m_commit = Brief( output ).Trim( true ).Trim( false );

    // the size of what would be copied, before anything is written
    args.resize( 4 );
    args.push_back( "ls-tree" );
    args.push_back( "-r" );
    args.push_back( "-l" );
    args.push_back( "-z" );
    args.push_back( m_commit );
    args.push_back( "--" );
    args.insert( args.end(), source.paths.begin(), source.paths.end() );
    if ( !RunTool( "git", args, noEnv, output ) )
    {
        reason = "the files of the source " + source.name + " cannot be listed: " + Brief( output );
        return false;
    }
    UInt64 total = 0;
    UInt64 entries = 0;
    const std::string listing = output.STL_String();
    size_t start = 0;
    while ( start < listing.size() )
    {
        size_t end = listing.find( '\0', start );
        if ( std::string::npos == end )
            end = listing.size();
        // "<mode> <type> <object> <size>\t<path>"; the size is - for a submodule
        const std::string entry = listing.substr( start, end - start );
        const size_t tab = entry.find( '\t' );
        const size_t space = std::string::npos == tab ? tab : entry.rfind( ' ', tab );
        if ( std::string::npos != space )
            total += (UInt64) strtoull( entry.c_str() + space + 1, GUCEF_NULL, 10 );
        ++entries;
        start = end + 1;
    }
    if ( 0 == entries )
    {
        reason = "the source " + source.name + " has no files at " + source.revision + ( source.paths.empty() ? CORE::CString::Empty : " in its paths" );
        return false;
    }
    if ( total > source.maxBytes )
    {
        reason = "the source " + source.name + " holds " + CORE::UInt64ToString( total / 1048576 ) + " MiB, more than its limit of " +
                 CORE::UInt64ToString( source.maxBytes / 1048576 ) + " MiB";
        return false;
    }

    // git archive writes the tree of the commit; tar puts it in the scratch directory
    const CORE::CString archive = CORE::CombinePath( taskDir, "source-" + source.name + ".tar" );
    args.resize( 4 );
    args.push_back( "archive" );
    args.push_back( "--format=tar" );
    args.push_back( "--output=" + archive );
    args.push_back( m_commit );
    args.push_back( "--" );
    args.insert( args.end(), source.paths.begin(), source.paths.end() );
    CORE::CString problem;
    if ( !CORE::CreateOwnerOnlyDirectory( m_copyDir, problem ) )
    {
        reason = "the directory of the copy " + source.name + " cannot be made: " + problem;
        return false;
    }
    bool copied = RunTool( "git", args, noEnv, output );
    if ( copied )
    {
        CORE::CProcess::TStringVector tarArgs;
        tarArgs.push_back( "-x" );
        tarArgs.push_back( "--no-same-owner" );
        tarArgs.push_back( "-f" );
        tarArgs.push_back( archive );
        tarArgs.push_back( "-C" );
        tarArgs.push_back( m_copyDir );
        copied = RunTool( "tar", tarArgs, noEnv, output );
    }
    CORE::DeleteFile( archive );
    if ( !copied )
    {
        reason = "the source " + source.name + " cannot be copied: " + Brief( output );
        return false;
    }

    // the state before the task, in a repository of the task directory
    const CORE::CString statesDir = CORE::CombinePath( taskDir, StatesDirName );
    m_env.clear();
    m_env[ "GIT_CONFIG_NOSYSTEM" ] = "1";
    m_env[ "GIT_CONFIG_GLOBAL" ] = "/dev/null";
    m_env[ "GIT_DIR" ] = statesDir;
    m_env[ "GIT_WORK_TREE" ] = m_copyDir;
    m_env[ "GIT_INDEX_FILE" ] = CORE::CombinePath( taskDir, "states-" + source.name + ".index" );
    m_env[ "GIT_AUTHOR_NAME" ] = "agent task";
    m_env[ "GIT_AUTHOR_EMAIL" ] = "agent-task@localhost";
    if ( !CORE::DirExists( statesDir ) )
    {
        args.clear();
        args.push_back( "init" );
        args.push_back( "--quiet" );
        args.push_back( "--bare" );
        args.push_back( "--template=" );
        args.push_back( statesDir );
        CORE::CProcess::TStringMap initEnv;
        initEnv[ "GIT_CONFIG_NOSYSTEM" ] = "1";
        initEnv[ "GIT_CONFIG_GLOBAL" ] = "/dev/null";
        if ( !RunTool( "git", args, initEnv, output ) )
        {
            reason = "the repository of the states cannot be made: " + Brief( output );
            return false;
        }
    }
    return WriteTree( m_tree, reason );
}

/*-------------------------------------------------------------------------*/

bool
CTaskSourceCopy::Compare( TFileChangeVector& files, std::string& patch, CORE::CString& reason )
{GUCEF_TRACE;

    files.clear();
    patch.clear();
    if ( m_tree.IsNULLOrEmpty() )
    {
        reason = "the copy " + m_name + " was not made";
        return false;
    }
    if ( !CORE::DirExists( m_copyDir ) )
    {
        reason = "the copy " + m_name + " is gone";
        return false;
    }
    CORE::CString after;
    if ( !WriteTree( after, reason ) )
        return false;
    if ( after == m_tree )
        return true;

    CORE::CProcess::TStringVector args;
    args.push_back( "diff" );
    args.push_back( "--no-renames" );
    args.push_back( "--no-color" );
    args.push_back( "--no-ext-diff" );
    args.push_back( "--no-textconv" );
    args.push_back( "--numstat" );
    args.push_back( m_tree );
    args.push_back( after );
    CORE::CString output;
    if ( !Git( args, output ) )
    {
        reason = "the change of the copy " + m_name + " cannot be listed: " + Brief( output );
        return false;
    }
    const std::string numstat = output.STL_String();
    size_t start = 0;
    while ( start < numstat.size() )
    {
        size_t end = numstat.find( '\n', start );
        if ( std::string::npos == end )
            end = numstat.size();
        const std::string line = numstat.substr( start, end - start );
        start = end + 1;
        const size_t first = line.find( '\t' );
        const size_t second = std::string::npos == first ? first : line.find( '\t', first + 1 );
        if ( std::string::npos == second )
            continue;
        SFileChange file;
        file.binary = '-' == line[ 0 ];
        file.added = (UInt32) strtoul( line.c_str(), GUCEF_NULL, 10 );
        file.deleted = (UInt32) strtoul( line.c_str() + first + 1, GUCEF_NULL, 10 );
        file.path = line.substr( second + 1 );
        files.push_back( file );
    }

    // the patch goes to a file: the output of a process also holds what it wrote to standard error
    const CORE::CString patchFile = CORE::CombinePath( m_taskDir, "states-" + m_name + ".patch" );
    CORE::DeleteFile( patchFile );
    args.pop_back();
    args.pop_back();
    args.pop_back();
    args.push_back( "--binary" );
    args.push_back( "--full-index" );
    args.push_back( "--src-prefix=a/" );
    args.push_back( "--dst-prefix=b/" );
    args.push_back( "--output=" + patchFile );
    args.push_back( m_tree );
    args.push_back( after );
    if ( !Git( args, output ) )
    {
        CORE::DeleteFile( patchFile );
        reason = "the change of the copy " + m_name + " cannot be written: " + Brief( output );
        return false;
    }
    std::ifstream stream( patchFile.C_String(), std::ios::in | std::ios::binary );
    patch.assign( ( std::istreambuf_iterator< char >( stream ) ), std::istreambuf_iterator< char >() );
    stream.close();
    CORE::DeleteFile( patchFile );
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */

/*-------------------------------------------------------------------------*/
