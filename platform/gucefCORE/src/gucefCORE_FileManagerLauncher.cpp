/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "gucefCORE_FileManagerLauncher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The longest path ShowPathInFileManager() takes, in bytes */
static const UInt32 FileManagerMaxPathLength = 4096;

/** How long a launched helper is waited for: long enough to see it fail, short enough not to stall the caller */
static const UInt32 FileManagerHelperWaitTimeInMs = 500;

static MT::CMutex g_fileManagerHandlerLock;
static CIFileManagerHandler* g_fileManagerHandler = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIFileManagerHandler::CIFileManagerHandler( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIFileManagerHandler::~CIFileManagerHandler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIFileManagerHandler*
SetFileManagerHandler( CIFileManagerHandler* handler )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_fileManagerHandlerLock );
    CIFileManagerHandler* previous = g_fileManagerHandler;
    g_fileManagerHandler = handler;
    return previous;
}

/*-------------------------------------------------------------------------*/

CIFileManagerHandler*
GetFileManagerHandler( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_fileManagerHandlerLock );
    return g_fileManagerHandler;
}

/*-------------------------------------------------------------------------*/

bool
IsShowablePath( const CString& nativePath )
{GUCEF_TRACE;

    if ( nativePath.IsNULLOrEmpty() )
        return false;

    const UInt32 byteLength = nativePath.ByteSize() > 0 ? nativePath.ByteSize() - 1 : 0;
    if ( 0 == byteLength || byteLength > FileManagerMaxPathLength )
        return false;

    const unsigned char* p = reinterpret_cast< const unsigned char* >( nativePath.C_String() );
    for ( UInt32 i=0; i<byteLength; ++i )
    {
        if ( p[ i ] < 0x20 || 0x7F == p[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The folder a file is in: everything before the last separator, "." for a path that has none, "/" for a file in the root */
static CString
FolderOfFile( const CString& nativePath )
{GUCEF_TRACE;

    const char* p = nativePath.C_String();
    const Int32 byteLength = (Int32) ( nativePath.ByteSize() > 0 ? nativePath.ByteSize() - 1 : 0 );
    Int32 last = byteLength;
    // a separator at the very end belongs to a folder path and is not the one that splits off the name
    while ( last > 1 && ( '/' == p[ last-1 ] || '\\' == p[ last-1 ] ) )
        --last;
    for ( Int32 i=last-1; i>=0; --i )
    {
        if ( '/' == p[ i ] || '\\' == p[ i ] )
            return 0 == i ? CString( p, 1 ) : CString( p, (UInt32) i );
    }
    return ".";
}

/*-------------------------------------------------------------------------*/

/** A path that starts with a dash is not an option of the helper */
static CString
GuardAgainstOption( const CString& nativePath )
{GUCEF_TRACE;

    if ( nativePath.ByteSize() > 1 && '-' == nativePath.C_String()[ 0 ] )
        return "./" + nativePath;
    return nativePath;
}

/*-------------------------------------------------------------------------*/

bool
MakeFileManagerCommand( const CString& nativePath       ,
                        bool isFile                     ,
                        Int32 platform                  ,
                        CString& exe                    ,
                        CProcess::TStringVector& args   )
{GUCEF_TRACE;

    exe.Clear();
    args.clear();
    if ( !IsShowablePath( nativePath ) )
        return false;

    switch ( platform )
    {
        case GUCEF_PLATFORM_MSWIN :
        {
            exe = "explorer.exe";
            if ( isFile )
                args.push_back( "/select," + nativePath );
            else
                args.push_back( nativePath );
            return true;
        }
        case GUCEF_PLATFORM_APPLE_MACOS :
        {
            exe = "open";
            if ( isFile )
                args.push_back( "-R" );
            args.push_back( GuardAgainstOption( nativePath ) );
            return true;
        }
        case GUCEF_PLATFORM_LINUX :
        {
            // xdg-open opens what the desktop opens a file with: the folder is what a person wants to see
            exe = "xdg-open";
            args.push_back( GuardAgainstOption( isFile ? FolderOfFile( nativePath ) : nativePath ) );
            return true;
        }
        default :
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
MakeFileManagerCommand( const CString& nativePath       ,
                        bool isFile                     ,
                        CString& exe                    ,
                        CProcess::TStringVector& args   )
{GUCEF_TRACE;

    return MakeFileManagerCommand( nativePath, isFile, (Int32) GUCEF_PLATFORM, exe, args );
}

/*-------------------------------------------------------------------------*/

static bool
ShowWithPlatform( const CString& nativePath, bool isFile )
{GUCEF_TRACE;

    CString exe;
    CProcess::TStringVector args;
    if ( !MakeFileManagerCommand( nativePath, isFile, exe, args ) )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ShowPathInFileManager: This platform has no file manager launcher in gucefCORE and no handler is installed" );
        return false;
    }

    // the file manager outlives the program and must not write to its terminal
    CProcess process;
    process.SetIsolateFromParent( true );
    if ( !process.Launch( exe, args, CString(), CProcess::TStringMap(), true ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ShowPathInFileManager: Unable to start \"" << exe << "\"" );
        return false;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    // explorer.exe reports success with an exit code of 1 as often as not: it started, that is what is known
    return true;
    #else
    // the helper hands the path to the file manager and ends; one that is still busy is on its way to showing it
    Int32 exitCode = 0;
    if ( process.WaitForExit( FileManagerHelperWaitTimeInMs, exitCode ) && 0 != exitCode )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ShowPathInFileManager: \"" << exe << "\" ended with exit code " << exitCode );
        return false;
    }
    return true;
    #endif
}

/*-------------------------------------------------------------------------*/

bool
ShowPathInFileManager( const CString& nativePath )
{GUCEF_TRACE;

    if ( !IsShowablePath( nativePath ) )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ShowPathInFileManager: Refused an empty path or a path with control characters" );
        return false;
    }

    // a handler decides for itself whether the path exists (a remote or virtual path is its business)
    CIFileManagerHandler* handler = GetFileManagerHandler();
    const bool isDirectory = DirExists( nativePath );
    if ( GUCEF_NULL == handler && !isDirectory && !PathExists( nativePath ) )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ShowPathInFileManager: The path \"" << nativePath << "\" does not exist" );
        return false;
    }

    if ( GUCEF_NULL != handler )
        return handler->ShowPath( nativePath, !isDirectory );

    return ShowWithPlatform( nativePath, !isDirectory );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
