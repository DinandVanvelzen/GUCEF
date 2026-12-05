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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackNativeRootSource.h"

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

CGupPackNativeRootSource::CGupPackNativeRootSource( void )
    : IGupPackRootSource()
    , m_directories()
    , m_files()
    , m_found()
    , m_error()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackNativeRootSource::CGupPackNativeRootSource( const CORE::CString& directory )
    : IGupPackRootSource()
    , m_directories()
    , m_files()
    , m_found()
    , m_error()
{GUCEF_TRACE;

    m_directories.push_back( directory );
}


/*-------------------------------------------------------------------------*/


CGupPackNativeRootSource::~CGupPackNativeRootSource()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


void
CGupPackNativeRootSource::AddDirectory( const CORE::CString& directory )
{GUCEF_TRACE;

    m_directories.push_back( directory );
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::AddFile( const CORE::CString& rootPath, const CORE::CString& nativePath )
{GUCEF_TRACE;

    CORE::CString canonical;
    if ( !CGupPackFormat::ToCanonicalPath( rootPath, canonical ) )
    {
        m_error = "The name is not a valid canonical path: " + rootPath;
        return false;
    }
    m_files[ canonical ] = nativePath;
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::Scan( const CORE::CString& directory, const CORE::CString& rootPath, TEntryVector& entries, TPathMap& files )
{GUCEF_TRACE;

    CORE::CFileSystemIterator iterator;
    if ( !iterator.FindFirst( directory ) )
        return true;                // nothing in it

    bool ok = true;
    GUCEF::vector< CORE::CString > subDirectories;
    do
    {
        const CORE::CString name = iterator.GetResourceName();
        if ( name == "." || name == ".." || name.IsNULLOrEmpty() )
            continue;
        if ( iterator.IsSymlink() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackNativeRootSource: A symbolic link is not part of the root: " << CORE::CombinePath( directory, name ) );
            continue;
        }

        const CORE::CString path = rootPath.IsNULLOrEmpty() ? name : rootPath + "/" + name;
        if ( !CGupPackFormat::IsCanonicalPath( path ) )
        {
            m_error = "The name cannot be an entry of a pack: " + path;
            ok = false;
            continue;
        }

        CGupPackRootEntry entry;
        entry.SetPath( path );
        const CORE::CString nativePath = CORE::CombinePath( directory, name );
        if ( iterator.IsADirectory() )
        {
            entry.SetDirectory( true );
            entries.push_back( entry );
            subDirectories.push_back( name );
            continue;
        }

        CORE::CResourceMetaData meta;
        UInt64 size = 0;
        if ( iterator.TryReadMetaData( meta ) && meta.hasResourceSizeInBytes )
            size = meta.resourceSizeInBytes;
        else
            size = CORE::FileSize( nativePath );
        entry.SetSize( size );
        if ( meta.hasModifiedDateTime )
            entry.SetModificationTimeMs( meta.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() );
        UInt32 attributes = 0;
        if ( meta.hasIsReadOnly && meta.isReadOnly )
            attributes |= 1;
        if ( meta.hasIsExecutable && meta.isExecutable )
            attributes |= 2;
        entry.SetAttributes( attributes );
        entries.push_back( entry );
        files[ path ] = nativePath;
    }
    while ( iterator.FindNext() );
    iterator.FindClose();

    for ( size_t i = 0; i < subDirectories.size(); ++i )
    {
        const CORE::CString path = rootPath.IsNULLOrEmpty() ? subDirectories[ i ] : rootPath + "/" + subDirectories[ i ];
        if ( !Scan( CORE::CombinePath( directory, subDirectories[ i ] ), path, entries, files ) )
            ok = false;
    }
    return ok;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::Enumerate( TEntryVector& entries )
{GUCEF_TRACE;

    m_found.clear();
    bool ok = true;
    for ( size_t i = 0; i < m_directories.size(); ++i )
    {
        if ( !CORE::DirExists( m_directories[ i ] ) )
        {
            m_error = "The directory does not exist: " + m_directories[ i ];
            return false;
        }
        if ( !Scan( m_directories[ i ], CORE::CString::Empty, entries, m_found ) )
            ok = false;
    }
    for ( TPathMap::const_iterator i = m_files.begin(); i != m_files.end(); ++i )
    {
        if ( !CORE::FileExists( (*i).second ) )
        {
            m_error = "The file does not exist: " + (*i).second;
            return false;
        }
        CGupPackRootEntry entry;
        entry.SetPath( (*i).first );
        entry.SetSize( CORE::FileSize( (*i).second ) );
        entry.SetModificationTimeMs( CORE::GetFileModificationTime( (*i).second ).ToUnixEpochBasedTicksInMillisecs() );
        entries.push_back( entry );
        m_found[ (*i).first ] = (*i).second;
    }
    return ok;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::Resolve( const CORE::CString& path, CORE::CString& nativePath )
{GUCEF_TRACE;

    TPathMap::const_iterator i = m_found.find( path );
    if ( i == m_found.end() )
    {
        m_error = "The root has no file " + path;
        return false;
    }
    nativePath = (*i).second;
    return true;
}


/*-------------------------------------------------------------------------*/


CORE::IOAccessPtr
CGupPackNativeRootSource::OpenFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString nativePath;
    if ( !Resolve( path, nativePath ) )
        return CORE::IOAccessPtr();
    return CGupPackNativeFileAccess::Make()->OpenForRead( nativePath );
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::GetContentDigest( const CORE::CString& path, UInt8* digest32 )
{GUCEF_TRACE;

    CORE::IOAccessPtr file = OpenFile( path );
    if ( file.IsNULL() )
        return false;
    CORE::CSha256 sha;
    CORE::CDynamicBuffer buffer( 65536, true );
    buffer.SetDataSize( 65536 );
    for ( ;; )
    {
        const UInt32 got = file->Read( buffer.GetBufferPtr(), 1, 65536 );
        if ( got == 0 )
            break;
        sha.Update( buffer.GetConstBufferPtr(), got );
    }
    sha.Final( digest32 );
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::AllowsParallelReads( void ) const
{GUCEF_TRACE;

    return true;
}


/*-------------------------------------------------------------------------*/


TGupPackReaderPtr
CGupPackNativeRootSource::GetPackReader( void )
{GUCEF_TRACE;

    return TGupPackReaderPtr();
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, UInt32& offsetInFirstBlock )
{GUCEF_TRACE;

    return false;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNativeRootSource::ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    return false;
}


/*-------------------------------------------------------------------------*/


CORE::CString
CGupPackNativeRootSource::GetDescription( void ) const
{GUCEF_TRACE;

    if ( m_directories.size() == 1 && m_files.empty() )
        return "directory " + m_directories[ 0 ];
    return "a set of " + CORE::UInt32ToString( (UInt32) ( m_directories.size() + m_files.size() ) ) + " directories and files";
}


/*-------------------------------------------------------------------------*/


const CORE::CString&
CGupPackNativeRootSource::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
