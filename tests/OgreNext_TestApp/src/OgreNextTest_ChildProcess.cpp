/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#include "OgreNextTest_ChildProcess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const HelperEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_HELPER";
const char* const HelperLogEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_HELPER_LOG";

static GUCEF::CORE::CString g_testAppPath;

/*-------------------------------------------------------------------------*/

void
SetTestAppPath( const char* argv0 )
{GUCEF_TRACE;

    g_testAppPath = GUCEF_NULL == argv0 ? GUCEF::CORE::CString() : GUCEF::CORE::CString( argv0 );

    // a path relative to the working directory has to stay valid when a program is started in another directory
    if ( GUCEF_NULL != argv0 && '\0' != argv0[ 0 ] )
    {
        const bool isAbsolute = '/' == argv0[ 0 ] || '\\' == argv0[ 0 ] || ':' == argv0[ 1 ];
        if ( !isAbsolute && GUCEF_NULL != strchr( argv0, '/' ) )
        {
            g_testAppPath = GUCEF::CORE::CombinePath( GUCEF::CORE::CurrentWorkingDir(),
                                                      GUCEF::CORE::CString( '.' == argv0[ 0 ] && '/' == argv0[ 1 ] ? argv0 + 2 : argv0 ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
GetTestAppPath( void )
{GUCEF_TRACE;

    return g_testAppPath;
}

/*-------------------------------------------------------------------------*/

/** The directories the build puts executables and libraries in: the executables are in bin, next to lib */
static void
GetBuildDirs( GUCEF::CORE::CString::StringVector& binDirs, GUCEF::CORE::CString::StringVector& libDirs )
{GUCEF_TRACE;

    if ( !g_testAppPath.IsNULLOrEmpty() )
    {
        const GUCEF::CORE::CString appDir = GUCEF::CORE::StripFilename( GUCEF::CORE::RelativePath( g_testAppPath ) );
        binDirs.push_back( appDir );
        libDirs.push_back( GUCEF::CORE::CombinePath( appDir, "../lib" ) );
    }
    binDirs.push_back( GUCEF::CORE::RelativePath( "$MODULEDIR$/../bin" ) );
    binDirs.push_back( GUCEF::CORE::RelativePath( "$MODULEDIR$" ) );
    binDirs.push_back( GUCEF::CORE::RelativePath( "$CURWORKDIR$" ) );
    libDirs.push_back( GUCEF::CORE::RelativePath( "$MODULEDIR$" ) );
    libDirs.push_back( GUCEF::CORE::RelativePath( "$CURWORKDIR$" ) );
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
FindBuiltTool( const GUCEF::CORE::CString& moduleName )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const GUCEF::CORE::CString fileName = moduleName + ".exe";
    #else
    const GUCEF::CORE::CString& fileName = moduleName;
    #endif

    GUCEF::CORE::CString::StringVector binDirs, libDirs;
    GetBuildDirs( binDirs, libDirs );
    for ( size_t i=0; i<binDirs.size(); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( binDirs[ i ], fileName );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
FindBuiltPlugin( const GUCEF::CORE::CString& moduleName )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const GUCEF::CORE::CString prefix;
    const GUCEF::CORE::CString extension = ".dll";
    #else
    const GUCEF::CORE::CString prefix = "lib";
    const GUCEF::CORE::CString extension = ".so";
    #endif

    GUCEF::CORE::CString::StringVector binDirs, libDirs;
    GetBuildDirs( binDirs, libDirs );
    for ( size_t i=0; i<libDirs.size(); ++i )
    {
        // the debug build adds _d to the name of the library
        const GUCEF::CORE::CString debugPath = GUCEF::CORE::CombinePath( libDirs[ i ], prefix + moduleName + "_d" + extension );
        if ( GUCEF::CORE::FileExists( debugPath ) )
            return debugPath;
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( libDirs[ i ], prefix + moduleName + extension );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    // on Windows the libraries are beside the executables
    for ( size_t i=0; i<binDirs.size(); ++i )
    {
        const GUCEF::CORE::CString debugPath = GUCEF::CORE::CombinePath( binDirs[ i ], moduleName + "_d" + extension );
        if ( GUCEF::CORE::FileExists( debugPath ) )
            return debugPath;
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( binDirs[ i ], moduleName + extension );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #endif
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
RunChildProcess( const GUCEF::CORE::CString& exePath                        ,
                 const GUCEF::CORE::CProcess::TStringVector& args           ,
                 const GUCEF::CORE::CString& workingDir                     ,
                 const GUCEF::CORE::CProcess::TStringMap& envOverrides      ,
                 GUCEF::Int32& exitCode                                     ,
                 GUCEF::CORE::CString& output                               ,
                 GUCEF::UInt32 timeoutInMs                                  )
{GUCEF_TRACE;

    output.Clear();
    exitCode = -1;

    GUCEF::CORE::CProcess process;
    GUCEF::CORE::CProcess::TStringMap environment = GUCEF::TESTFW::ChildEnvironmentWithOwnExitCode();
    for ( GUCEF::CORE::CProcess::TStringMap::const_iterator i = envOverrides.begin(); i != envOverrides.end(); ++i )
        environment[ (*i).first ] = (*i).second;

    if ( !process.LaunchWithPipes( exePath, args, false, true, true, workingDir, environment ) )
    {
        output = "program could not be started: " + exePath;
        return false;
    }

    // read what the program writes while it runs: a program that fills a pipe nobody reads blocks
    char buffer[ 1024 ];
    GUCEF::UInt32 waited = 0;
    bool ended = false;
    while ( !ended && waited <= timeoutInMs )
    {
        GUCEF::CORE::CProcessPipe* pipes[ 2 ] = { process.GetStdoutPipe(), process.GetStderrPipe() };
        bool gotData = false;
        for ( int i=0; i<2; ++i )
        {
            if ( GUCEF_NULL != pipes[ i ] && pipes[ i ]->WaitForData( 0 ) )
            {
                const GUCEF::UInt32 got = pipes[ i ]->ReadSome( buffer, sizeof( buffer ) - 1 );
                if ( got > 0 )
                {
                    buffer[ got ] = '\0';
                    output += buffer;
                    gotData = true;
                }
            }
        }
        if ( !gotData )
        {
            ended = process.WaitForExit( 20, exitCode );
            waited += 20;
        }
    }
    if ( !ended )
    {
        process.Terminate( false );
        output += "\n(program did not end in time and was terminated)";
        return false;
    }

    // what is left in the pipes
    for ( int i=0; i<2; ++i )
    {
        GUCEF::CORE::CProcessPipe* pipe = 0 == i ? process.GetStdoutPipe() : process.GetStderrPipe();
        while ( GUCEF_NULL != pipe && pipe->WaitForData( 0 ) )
        {
            const GUCEF::UInt32 got = pipe->ReadSome( buffer, sizeof( buffer ) - 1 );
            if ( 0 == got )
                break;
            buffer[ got ] = '\0';
            output += buffer;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
ReadTextFile( const GUCEF::CORE::CString& path )
{GUCEF_TRACE;

    GUCEF::CORE::CString text;
    GUCEF::CORE::CFileAccess file( path, "rb" );
    if ( file.IsValid() )
    {
        const GUCEF::UInt64 size = file.GetSize();
        if ( size > 0 && size < 4 * 1024 * 1024 )
        {
            GUCEF::vector< char > buffer;
            buffer.resize( (size_t) size + 1, '\0' );
            if ( 1 == file.Read( &buffer[ 0 ], (GUCEF::UInt32) size, 1 ) )
                text = &buffer[ 0 ];
        }
    }
    return text;
}

/*-------------------------------------------------------------------------*/

static GUCEF::CORE::CString
GetTestWorkRoot( void )
{GUCEF_TRACE;

    GUCEF::CORE::CString dir = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
    GUCEF::CORE::AppendToPath( dir, "OgreNext_TestApp_Work" );
    return dir;
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
GetTestWorkDir( const GUCEF::CORE::CString& name )
{GUCEF_TRACE;

    GUCEF::CORE::CString dir = GetTestWorkRoot();
    GUCEF::CORE::AppendToPath( dir, name );
    if ( GUCEF::CORE::DirExists( dir ) )
        GUCEF::CORE::DeleteDir( dir, true );
    GUCEF::CORE::CreatePathDirectories( dir + "/" );
    return dir;
}

/*-------------------------------------------------------------------------*/

void
RemoveTestWorkDir( const GUCEF::CORE::CString& name )
{GUCEF_TRACE;

    GUCEF::CORE::CString dir = GetTestWorkRoot();
    GUCEF::CORE::AppendToPath( dir, name );
    if ( GUCEF::CORE::DirExists( dir ) )
        GUCEF::CORE::DeleteDir( dir, true );

    // the work directory itself goes when nothing else is in it
    GUCEF::CORE::CFileSystemIterator iterator;
    bool empty = true;
    const GUCEF::CORE::CString root = GetTestWorkRoot();
    if ( iterator.FindFirst( root ) )
    {
        do
        {
            if ( "." != iterator.GetResourceName() && ".." != iterator.GetResourceName() )
                empty = false;
        }
        while ( empty && iterator.FindNext() );
        iterator.FindClose();
    }
    if ( empty && GUCEF::CORE::DirExists( root ) )
        GUCEF::CORE::DeleteDir( root, true );
}

}

/*-------------------------------------------------------------------------*/
