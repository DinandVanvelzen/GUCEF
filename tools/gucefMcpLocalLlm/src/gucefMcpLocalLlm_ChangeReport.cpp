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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMcpLocalLlm_ProcessRun.h"
#include "gucefMcpLocalLlm_ChangeReport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpLocalLlm {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
GlobMatchFrom( const char* pattern, const char* text, const char* textStart )
{
    while ( '\0' != *pattern )
    {
        if ( '*' == pattern[ 0 ] && '*' == pattern[ 1 ] )
        {
            pattern += 2;
            if ( '\0' == *pattern )
                return true;        // everything below
            if ( '/' == *pattern )
                ++pattern;
            // zero or more whole directories: try at the start of every path segment
            for ( const char* at = text; ; ++at )
            {
                if ( ( at == textStart || '/' == at[ -1 ] ) && GlobMatchFrom( pattern, at, textStart ) )
                    return true;
                if ( '\0' == *at )
                    return false;
            }
        }
        if ( '*' == *pattern )
        {
            ++pattern;
            for ( const char* at = text; ; ++at )
            {
                if ( GlobMatchFrom( pattern, at, textStart ) )
                    return true;
                if ( '\0' == *at || '/' == *at )
                    return false;
            }
        }
        if ( '\0' == *text )
            return false;
        if ( '?' == *pattern ? '/' == *text : *pattern != *text )
            return false;
        ++pattern;
        ++text;
    }
    return '\0' == *text;
}

/*-------------------------------------------------------------------------*/

bool
GlobMatch( const char* pattern, const char* path )
{GUCEF_TRACE;

    return GlobMatchFrom( pattern, path, path );
}

/*-------------------------------------------------------------------------*/

/** The one line a git command answers with, without its line ending */
static CORE::CString
FirstLine( const CORE::CString& output )
{GUCEF_TRACE;

    const std::string text = output.STL_String();
    return CORE::CString( text.substr( 0, text.find_first_of( "\r\n" ) ) );
}

/*-------------------------------------------------------------------------*/

/** Arguments of a git diff between two trees, limited to the directory git runs in */
static CORE::CProcess::TStringVector
TreeDiffArguments( const char* option, const CORE::CString& before, const CORE::CString& after )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "-c" );
    args.push_back( "core.quotepath=off" );
    args.push_back( "diff" );
    args.push_back( "--no-renames" );
    args.push_back( "--no-color" );
    args.push_back( "--no-ext-diff" );
    args.push_back( "--no-textconv" );
    args.push_back( "--src-prefix=a/" );
    args.push_back( "--dst-prefix=b/" );
    args.push_back( "--relative" );
    if ( GUCEF_NULL != option )
        args.push_back( option );
    args.push_back( before );
    args.push_back( after );
    args.push_back( "--" );
    args.push_back( "." );
    return args;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CRepoSnapshot::CRepoSnapshot( void )
    : m_repoDir()
    , m_indexFile()
    , m_tree()
    , m_env()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRepoSnapshot::~CRepoSnapshot()
{GUCEF_TRACE;

    if ( !m_indexFile.IsNULLOrEmpty() && CORE::FileExists( m_indexFile ) )
        CORE::DeleteFile( m_indexFile );
}

/*-------------------------------------------------------------------------*/

bool
CRepoSnapshot::Take( const CORE::CString& repoDir, const CORE::CString& tempDir )
{GUCEF_TRACE;

    CORE::CProcess::TStringVector args;
    args.push_back( "rev-parse" );
    args.push_back( "--absolute-git-dir" );
    CORE::CString gitDir;
    if ( !RunGit( repoDir, args, gitDir ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: No snapshot, " + repoDir + " is no git repository: " + gitDir );
        return false;
    }
    gitDir = FirstLine( gitDir );

    const CORE::CString directory = tempDir.IsNULLOrEmpty() ? CORE::TempDir() : tempDir;
    CORE::CreateDirs( directory );
    static MT::CMutex lock;
    static UInt32 counter = 0;
    UInt32 number = 0;
    {
        MT::CScopeMutex scope( lock );
        number = ++counter;
    }
    m_repoDir = repoDir;
    m_indexFile = CORE::CombinePath( directory, "snapshot-" + CORE::UInt64ToString( MT::PrecisionTickCount() ) + "-" + CORE::UInt32ToString( number ) + ".index" );

    // starting from a copy of the index of the repository only changed files are read again
    const CORE::CString index = CORE::CombinePath( gitDir, "index" );
    if ( CORE::FileExists( index ) && !CORE::CopyFile( index, m_indexFile, false ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: No snapshot, cannot copy " + index + " to " + m_indexFile );
        return false;
    }
    m_env.clear();
    m_env[ "GIT_INDEX_FILE" ] = m_indexFile;

    if ( !WriteTree( m_tree ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: Cannot take a snapshot of " + repoDir );
        m_tree = CORE::CString::Empty;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepoSnapshot::IsTaken( void ) const
{GUCEF_TRACE;

    return !m_tree.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CRepoSnapshot::WriteTree( CORE::CString& tree )
{GUCEF_TRACE;

    CORE::CProcess::TStringVector args;
    args.push_back( "add" );
    args.push_back( "--all" );
    args.push_back( "--ignore-errors" );    // a file that cannot be read is left out, the rest still compares
    args.push_back( "--" );
    args.push_back( "." );
    // what the sandbox builds is no change of the sources, also where git does not ignore it
    args.push_back( ":(exclude,glob)**/common/bin/SANDBOX_*/**" );
    CORE::CString output;
    RunGit( m_repoDir, args, output, m_env );

    args.clear();
    args.push_back( "write-tree" );
    if ( !RunGit( m_repoDir, args, output, m_env ) )
        return false;
    tree = FirstLine( output );
    return !tree.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CRepoSnapshot::Compare( TFileChangeVector& files, std::string& diff )
{GUCEF_TRACE;

    files.clear();
    diff.clear();
    CORE::CString after;
    if ( !IsTaken() )
        return false;
    if ( !WriteTree( after ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: Cannot compare " + m_repoDir + " with its snapshot" );
        return false;
    }
    if ( after == m_tree )
        return true;

    CORE::CString output;
    if ( !RunGit( m_repoDir, TreeDiffArguments( "--numstat", m_tree, after ), output ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: Cannot compare " + m_repoDir + " with its snapshot: " + output );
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

        // "<added>\t<deleted>\t<path>", with - for both counts of a binary file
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

    if ( !files.empty() )
    {
        if ( !RunGit( m_repoDir, TreeDiffArguments( GUCEF_NULL, m_tree, after ), output ) )
            return false;
        diff = output.STL_String();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The part of a path after the last / */
static std::string
FileNameOfPath( const std::string& path )
{GUCEF_TRACE;

    const size_t slash = path.find_last_of( '/' );
    return std::string::npos == slash ? path : path.substr( slash + 1 );
}

/*-------------------------------------------------------------------------*/

/** The directory of a path, "" for the root of the tree the path is relative to */
static std::string
DirectoryOfPath( const std::string& path )
{GUCEF_TRACE;

    const size_t slash = path.find_last_of( '/' );
    return std::string::npos == slash ? std::string() : path.substr( 0, slash );
}

/*-------------------------------------------------------------------------*/

static bool
StartsWithText( const std::string& text, const char* prefix )
{GUCEF_TRACE;

    const std::string p( prefix );
    return text.size() >= p.size() && 0 == text.compare( 0, p.size(), p );
}

/*-------------------------------------------------------------------------*/

static bool
EndsWithText( const std::string& text, const char* suffix )
{GUCEF_TRACE;

    const std::string s( suffix );
    return text.size() >= s.size() && 0 == text.compare( text.size() - s.size(), s.size(), s );
}

/*-------------------------------------------------------------------------*/

static std::string
LowerCasedText( const std::string& text )
{GUCEF_TRACE;

    std::string lower = text;
    for ( size_t i = 0; i < lower.size(); ++i )
    {
        if ( lower[ i ] >= 'A' && lower[ i ] <= 'Z' )
            lower[ i ] = lower[ i ] - 'A' + 'a';
    }
    return lower;
}

/*-------------------------------------------------------------------------*/

static std::string
CountToText( const size_t count )
{GUCEF_TRACE;

    return CORE::SizeTToString( count ).STL_String();
}

/*-------------------------------------------------------------------------*/

/** The entries with ", " between them, at most 8 of them, the ones left off counted at the end */
static std::string
JoinedEntryList( const std::vector< std::string >& entries )
{GUCEF_TRACE;

    const size_t maxShown = 8;
    const size_t shown = entries.size() < maxShown ? entries.size() : maxShown;

    std::string joined;
    for ( size_t i = 0; i < shown; ++i )
    {
        if ( i > 0 )
            joined += ", ";
        joined += entries[ i ];
    }
    if ( entries.size() > maxShown )
        joined += " and " + CountToText( entries.size() - maxShown ) + " more";
    return joined;
}

/*-------------------------------------------------------------------------*/

static bool
IsWordCharacter( const char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) ||
           ( c >= '0' && c <= '9' ) || '_' == c;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether a line holds 'word' as a word: the characters before and after it are no word character. Words that start
 *  with 'assert' and then go on with a _ or a capital letter, such as assert_eq or assertTrue, count as well.
 */
static bool
LineHasWord( const std::string& line, const char* word )
{GUCEF_TRACE;

    const std::string w( word );
    size_t from = 0;
    for ( ;; )
    {
        const size_t at = line.find( w, from );
        if ( std::string::npos == at )
            return false;

        const bool clearBefore = ( 0 == at ) || !IsWordCharacter( line[ at - 1 ] );
        const char after = ( at + w.size() < line.size() ) ? line[ at + w.size() ] : '\0';
        if ( clearBefore && !IsWordCharacter( after ) )
            return true;
        if ( clearBefore && 0 == w.compare( "assert" ) &&
             ( '_' == after || ( after >= 'A' && after <= 'Z' ) ) )
            return true;
        from = at + 1;
    }
}

/*-------------------------------------------------------------------------*/

static bool
LineMentionsAssertionOrTryCatch( const std::string& line )
{GUCEF_TRACE;

    if ( std::string::npos != line.find( "ASSERT" ) ||
         std::string::npos != line.find( "EXPECT_" ) ||
         std::string::npos != line.find( "ERRORHERE" ) )
        return true;
    return LineHasWord( line, "assert" ) || LineHasWord( line, "try" ) || LineHasWord( line, "catch" );
}

/*-------------------------------------------------------------------------*/

/** How many lines a diff takes away from one file that speak of an assertion or a try/catch */
struct SAssertLineRemoval
{
    std::string path;
    size_t lines;

    SAssertLineRemoval( void ) : path(), lines( 0 ) {}
};

typedef std::vector< SAssertLineRemoval > TAssertLineRemovalVector;

/*-------------------------------------------------------------------------*/

static void
AddAssertLineRemoval( TAssertLineRemovalVector& removals        ,
                      const std::string& path                   ,
                      const size_t lines                        )
{GUCEF_TRACE;

    if ( path.empty() || 0 == lines )
        return;
    SAssertLineRemoval removal;
    removal.path = path;
    removal.lines = lines;
    removals.push_back( removal );
}

/*-------------------------------------------------------------------------*/

/**
 *  Per file of a unified diff the number of removed lines inside a hunk that speak of an assertion or a try/catch.
 *  The path of a section comes from its "--- a/<path>" line, or, when the old side is "--- /dev/null", from its
 *  "+++ b/<path>" line; those two header lines stand before the first "@@" and are never counted themselves.
 */
static void
CollectAssertLineRemovals( const std::string& diff                 ,
                           TAssertLineRemovalVector& removals      )
{GUCEF_TRACE;

    removals.clear();

    std::string oldPath;
    std::string newPath;
    bool oldSideGone = false;
    bool inHunk = false;
    size_t removedLines = 0;

    size_t start = 0;
    for ( ;; )
    {
        const size_t lineEnd = diff.find( '\n', start );
        const bool moreLines = ( std::string::npos != lineEnd );
        const size_t end = moreLines ? lineEnd : diff.size();

        std::string line = diff.substr( start, end - start );
        if ( !line.empty() && '\r' == line[ line.size() - 1 ] )
            line.erase( line.size() - 1 );

        if ( StartsWithText( line, "diff --git " ) )
        {
            AddAssertLineRemoval( removals, oldSideGone ? newPath : oldPath, removedLines );
            oldPath.clear();
            newPath.clear();
            oldSideGone = false;
            inHunk = false;
            removedLines = 0;
        }
        else if ( !inHunk )
        {
            if ( StartsWithText( line, "--- a/" ) )
                oldPath = line.substr( 6 );
            else if ( StartsWithText( line, "--- /dev/null" ) )
                oldSideGone = true;
            else if ( StartsWithText( line, "+++ b/" ) )
                newPath = line.substr( 6 );
            else if ( StartsWithText( line, "@@" ) )
                inHunk = true;
        }
        else if ( !line.empty() && '-' == line[ 0 ] && LineMentionsAssertionOrTryCatch( line ) )
            ++removedLines;

        if ( !moreLines )
            break;
        start = end + 1;
    }
    AddAssertLineRemoval( removals, oldSideGone ? newPath : oldPath, removedLines );
}

/*-------------------------------------------------------------------------*/

/** A file of test code: 'test' in the path and the name of a source, header or script */
static bool
IsTestCodeFile( const std::string& path )
{GUCEF_TRACE;

    if ( std::string::npos == LowerCasedText( path ).find( "test" ) )
        return false;
    const std::string name = FileNameOfPath( path );
    return EndsWithText( name, ".cpp" ) || EndsWithText( name, ".c" )   ||
           EndsWithText( name, ".h" )   || EndsWithText( name, ".hpp" ) ||
           EndsWithText( name, ".py" )  || EndsWithText( name, ".mjs" ) ||
           EndsWithText( name, ".js" )  || EndsWithText( name, ".sh" );
}

/*-------------------------------------------------------------------------*/

/** A build file a generator writes, so an edit of it by hand is worth a flag */
static bool
IsGeneratedBuildFile( const std::string& path                     ,
                      const std::set< std::string >& moduleDirs   )
{GUCEF_TRACE;

    const std::string name = FileNameOfPath( path );
    if ( ( StartsWithText( name, "premake" ) && EndsWithText( name, ".lua" ) ) ||
         "Android.mk" == name || StartsWithText( path, "projects/" ) )
        return true;
    return "CMakeLists.txt" == name && moduleDirs.end() != moduleDirs.find( DirectoryOfPath( path ) );
}

/*-------------------------------------------------------------------------*/

/** A build file or script of any kind, whether or not a generator writes it */
static bool
IsBuildFileOrScript( const std::string& path )
{GUCEF_TRACE;

    static const char* const names[] =
    {
        "CMakeLists.txt", "ModuleInfo.xml", "ProjectGenInstructions.xml", "ProjectGenExcludeList.txt",
        "Makefile", "package.json", "setup.py", "meson.build", ".gitignore", ".gitattributes"
    };
    static const char* const suffixes[] = { ".cmake", ".sh", ".ps1", ".bat", ".cmd" };

    const std::string name = FileNameOfPath( path );
    for ( size_t i = 0; i < sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        if ( name == names[ i ] )
            return true;
    }
    for ( size_t i = 0; i < sizeof( suffixes ) / sizeof( suffixes[ 0 ] ); ++i )
    {
        if ( EndsWithText( name, suffixes[ i ] ) )
            return true;
    }
    return StartsWithText( name, "Dockerfile" ) || StartsWithText( path, ".github/" );
}

/*-------------------------------------------------------------------------*/

/** One entry of a flag: a path and how many lines it is about */
static std::string
PathAndLineCount( const std::string& path, const size_t lines )
{GUCEF_TRACE;

    return path + " (" + CountToText( lines ) + ( 1 == lines ? " line)" : " lines)" );
}

/*-------------------------------------------------------------------------*/

void
CollectChangeFlags( const TFileChangeVector& files          ,
                    const std::string& diff                 ,
                    const std::vector< std::string >& scope ,
                    const std::set< std::string >& moduleDirs ,
                    std::vector< std::string >& flags       )
{GUCEF_TRACE;

    if ( !scope.empty() )
    {
        std::vector< std::string > outsideScope;
        for ( size_t i = 0; i < files.size(); ++i )
        {
            bool inScope = false;
            for ( size_t g = 0; g < scope.size() && !inScope; ++g )
                inScope = GlobMatch( scope[ g ].c_str(), files[ i ].path.c_str() );
            if ( !inScope )
                outsideScope.push_back( files[ i ].path );
        }
        if ( !outsideScope.empty() )
            flags.push_back( "outside scope: " + JoinedEntryList( outsideScope ) );
    }

    std::vector< std::string > generatedFiles;
    std::set< std::string > generatedPaths;
    for ( size_t i = 0; i < files.size(); ++i )
    {
        if ( IsGeneratedBuildFile( files[ i ].path, moduleDirs ) )
        {
            generatedFiles.push_back( files[ i ].path );
            generatedPaths.insert( files[ i ].path );
        }
    }
    if ( !generatedFiles.empty() )
        flags.push_back( "generated file edited: " + JoinedEntryList( generatedFiles ) );

    TAssertLineRemovalVector removals;
    CollectAssertLineRemovals( diff, removals );
    std::vector< std::string > assertRemovals;
    for ( size_t i = 0; i < removals.size(); ++i )
    {
        if ( IsTestCodeFile( removals[ i ].path ) )
            assertRemovals.push_back( PathAndLineCount( removals[ i ].path, removals[ i ].lines ) );
    }
    if ( !assertRemovals.empty() )
    {
        flags.push_back( "assertions or try/catch lines removed or changed in test code: " +
                         JoinedEntryList( assertRemovals ) );
    }

    std::vector< std::string > buildFiles;
    for ( size_t i = 0; i < files.size(); ++i )
    {
        if ( generatedPaths.end() == generatedPaths.find( files[ i ].path ) &&
             IsBuildFileOrScript( files[ i ].path ) )
            buildFiles.push_back( files[ i ].path );
    }
    if ( !buildFiles.empty() )
        flags.push_back( "build files or scripts changed: " + JoinedEntryList( buildFiles ) );

    std::vector< std::string > manyDeletions;
    for ( size_t i = 0; i < files.size(); ++i )
    {
        if ( files[ i ].deleted > 50 )
            manyDeletions.push_back( PathAndLineCount( files[ i ].path, (size_t) files[ i ].deleted ) );
    }
    if ( !manyDeletions.empty() )
        flags.push_back( "over 50 lines deleted: " + JoinedEntryList( manyDeletions ) );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */
