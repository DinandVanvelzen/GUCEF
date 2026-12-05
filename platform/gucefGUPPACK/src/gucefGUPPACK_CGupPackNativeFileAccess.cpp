/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUPPACK_CGupPackNativeFileAccess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackNativeFileAccess::CGupPackNativeFileAccess( void )
    : IGupPackFileAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackNativeFileAccess::~CGupPackNativeFileAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TGupPackFileAccessPtr
CGupPackNativeFileAccess::Make( void )
{GUCEF_TRACE;

    return TGupPackFileAccessPtr( GUCEF_NEW CGupPackNativeFileAccess() );
}

/*-------------------------------------------------------------------------*/

CGupPackNativeFileAccess::EEntryKind
CGupPackNativeFileAccess::GetEntryKind( const CORE::CString& path )
{GUCEF_TRACE;

    // a file is a file of its own, a link is not followed: find the directory entry and look at what it is
    const CORE::CString leaf = CORE::ExtractFilename( path );
    EEntryKind kind = ENTRY_MISSING;
    CORE::CString directory = CORE::StripFilename( path );
    if ( directory.IsNULLOrEmpty() )
        directory = ".";            // a name without a directory is a file of the working directory
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( directory ) )
    {
        do
        {
            if ( iterator.GetResourceName() == leaf )
            {
                kind = ( iterator.IsAFile() && !iterator.IsSymlink() && !iterator.IsADirectory() ) ? ENTRY_PLAIN_FILE : ENTRY_OTHER;
                break;
            }
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    return kind;
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackNativeFileAccess::OpenForRead( const CORE::CString& path )
{GUCEF_TRACE;

    const EEntryKind kind = GetEntryKind( path );
    if ( ENTRY_MISSING == kind )
        return CORE::IOAccessPtr();
    if ( ENTRY_PLAIN_FILE != kind )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackNativeFileAccess: Not opened, not a plain file: " << path );
        return CORE::IOAccessPtr();
    }

    CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( path, "rb" ) );
    if ( !access->Opened() )
        return CORE::IOAccessPtr();
    return access;
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackNativeFileAccess::Create( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( path, "wb" ) );
    if ( !access->Opened() )
        return CORE::IOAccessPtr();
    return access;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::FileExists( const CORE::CString& path )
{GUCEF_TRACE;

    return ENTRY_PLAIN_FILE == GetEntryKind( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::Rename( const CORE::CString& fromPath, const CORE::CString& toPath )
{GUCEF_TRACE;

    // a plain file only: a link is not moved, and the move is a rename within the file system or it fails
    if ( ENTRY_PLAIN_FILE != GetEntryKind( fromPath ) )
        return false;
    if ( !CORE::MoveFileAtomically( fromPath, toPath, true ) )
        return false;
    // the rename itself survives a power loss only once the directory is on storage
    CORE::SyncDirectory( CORE::StripFilename( toPath ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::Delete( const CORE::CString& path )
{GUCEF_TRACE;

    const EEntryKind kind = GetEntryKind( path );
    if ( ENTRY_MISSING == kind )
        return true;
    if ( ENTRY_PLAIN_FILE != kind )
        return false;
    return CORE::DeleteFile( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::DirectoryExists( const CORE::CString& path )
{GUCEF_TRACE;

    return CORE::DirExists( path ) && !CORE::IsSymbolicLink( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::MakeDirectory( const CORE::CString& path )
{GUCEF_TRACE;

    return CORE::CreateDirs( path ) || CORE::DirExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::DeleteDirectory( const CORE::CString& path, bool recursive )
{GUCEF_TRACE;

    if ( !CORE::DirExists( path ) )
        return true;
    if ( CORE::IsSymbolicLink( path ) )
        return false;
    return CORE::DeleteDir( path, recursive ) || !CORE::DirExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNativeFileAccess::WriteAtomically( const CORE::CString& path, const void* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CreatePathDirectories( path );
    return CORE::WriteFileAtomically( path, data, size );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
