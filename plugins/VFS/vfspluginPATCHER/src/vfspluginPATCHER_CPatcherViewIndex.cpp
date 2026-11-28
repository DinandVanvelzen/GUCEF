/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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
#include <algorithm>

#ifndef GUCEF_VFS_CVFSDIGEST_H
#include "gucefVFS_CVfsDigest.h"
#define GUCEF_VFS_CVFSDIGEST_H
#endif /* GUCEF_VFS_CVFSDIGEST_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

#include "vfspluginPATCHER_CPatcherViewIndex.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CPatcherViewIndex::ReservedDirectory = ".release";
const char* CPatcherViewIndex::ManifestDocumentPath = ".release/manifest.json";
const char* CPatcherViewIndex::PointerDocumentPath = ".release/pointer.json";
const char* CPatcherViewIndex::SummaryDocumentPath = ".release/release.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Byte order, as strcmp() of the UTF-8 orders it */
Int32
ComparePathBytes( const char* a, UInt32 aLength, const char* b, UInt32 bLength )
{
    const UInt32 common = aLength < bLength ? aLength : bLength;
    const int result = 0 == common ? 0 : ::memcmp( a, b, common );
    if ( 0 != result )
        return result;
    if ( aLength == bLength )
        return 0;
    return aLength < bLength ? -1 : 1;
}

/*-------------------------------------------------------------------------*/

/** Orders records by their path in the pool */
class CEntryPathLess
{
    public:

    explicit CEntryPathLess( const char* pool ) : m_pool( pool ) {}

    bool operator()( const CPatcherViewIndex::SEntry& a, const CPatcherViewIndex::SEntry& b ) const
    {
        return ComparePathBytes( m_pool + a.pathOffset, a.pathLength, m_pool + b.pathOffset, b.pathLength ) < 0;
    }

    private:
    const char* m_pool;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewIndex::SEntry::SEntry( void )
    : size( 0 )
    , storedSize( 0 )
    , pathOffset( 0 )
    , pathLength( 0 )
    , component( 0 )
    , encoding( ENCODING_IDENTITY )
    , source( SOURCE_BLOB )
    , flags( 0 )
    , unused( 0 )
{GUCEF_TRACE;

    ::memset( sha256, 0, sizeof( sha256 ) );
}

/*-------------------------------------------------------------------------*/

CPatcherViewIndex::SChild::SChild( void )
    : name()
    , isDirectory( false )
    , entry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewIndex::CPatcherViewIndex( void )
    : m_entries()
    , m_pathPool( true )
    , m_components()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewIndex::~CPatcherViewIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPatcherViewIndex::Clear( void )
{GUCEF_TRACE;

    TEntryVector none;
    m_entries.swap( none );
    m_pathPool.Clear( true );
    m_components.clear();
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewIndex::Reserve( UInt32 fileCount, UInt64 pathBytes )
{GUCEF_TRACE;

    m_entries.reserve( fileCount );
    if ( pathBytes < GUCEF_UINT32MAX )
        m_pathPool.SetBufferSize( (UInt32) pathBytes, false );
}

/*-------------------------------------------------------------------------*/

UInt16
CPatcherViewIndex::AddComponent( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_components.size(); ++i )
    {
        if ( m_components[ i ] == name )
            return (UInt16) i;
    }
    m_components.push_back( name );
    return (UInt16) ( m_components.size() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewIndex::AddFile( const CORE::CString& path       ,
                            UInt64 size                     ,
                            UInt64 storedSize               ,
                            const CORE::CString& sha256Hex  ,
                            TEncoding encoding              ,
                            bool executable                 ,
                            UInt16 component                ,
                            TSource source                  )
{GUCEF_TRACE;

    const UInt32 pathLength = VFS::CVfsRemotePath::GetByteCount( path );
    if ( 0 == pathLength || pathLength > 0xFFFF )
        return false;
    if ( (UInt64) m_pathPool.GetDataSize() + pathLength >= GUCEF_UINT32MAX )
        return false;

    SEntry entry;
    UInt32 digestBytes = 0;
    if ( !VFS::CVfsDigest( VFS::CVfsDigest::ALGORITHM_SHA256, sha256Hex ).ToBytes( entry.sha256, digestBytes ) || sizeof( entry.sha256 ) != digestBytes )
        return false;

    entry.size = size;
    entry.storedSize = storedSize;
    entry.pathOffset = m_pathPool.GetDataSize();
    entry.pathLength = (UInt16) pathLength;
    entry.component = component;
    entry.encoding = (UInt8) encoding;
    entry.source = (UInt8) source;
    entry.flags = executable ? FlagExecutable : 0;

    if ( pathLength != m_pathPool.Append( path.C_String(), pathLength ) )
        return false;
    m_entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewIndex::Finish( CORE::CString& why )
{GUCEF_TRACE;

    why.Clear();
    if ( m_entries.empty() )
        return true;

    const char* pool = static_cast< const char* >( m_pathPool.GetConstBufferPtr() );
    std::sort( m_entries.begin(), m_entries.end(), CEntryPathLess( pool ) );

    // neighbours in path order: the same path twice, or a file that is also the directory of the next one ("a" then "a/b")
    for ( UInt32 i=1; i<(UInt32) m_entries.size(); ++i )
    {
        const SEntry& previous = m_entries[ i-1 ];
        const SEntry& current = m_entries[ i ];
        const char* previousPath = pool + previous.pathOffset;
        const char* currentPath = pool + current.pathOffset;
        if ( 0 == ComparePathBytes( previousPath, previous.pathLength, currentPath, current.pathLength ) )
        {
            why = "the path \"" + GetPath( current ) + "\" is there twice";
            return false;
        }
        if ( current.pathLength > previous.pathLength && 0 == ::memcmp( previousPath, currentPath, previous.pathLength ) && '/' == currentPath[ previous.pathLength ] )
        {
            why = "the path \"" + GetPath( previous ) + "\" is a file and the directory of \"" + GetPath( current ) + "\"";
            return false;
        }
    }

    // a file "a" and a file "a/b" need not be neighbours ("a.txt" sorts between them): every directory prefix is looked up once,
    // a prefix that the previous path shares was looked up for that path
    for ( UInt32 i=0; i<(UInt32) m_entries.size(); ++i )
    {
        const SEntry& current = m_entries[ i ];
        const char* currentPath = pool + current.pathOffset;
        UInt32 shared = 0;
        if ( i > 0 )
        {
            const SEntry& previous = m_entries[ i-1 ];
            const char* previousPath = pool + previous.pathOffset;
            while ( shared < previous.pathLength && shared < current.pathLength && previousPath[ shared ] == currentPath[ shared ] )
                ++shared;
        }
        for ( UInt32 c=shared; c<current.pathLength; ++c )
        {
            if ( '/' != currentPath[ c ] )
                continue;
            const UInt32 found = LowerBound( currentPath, c );
            if ( found < (UInt32) m_entries.size() && 0 == ComparePathBytes( pool + m_entries[ found ].pathOffset, m_entries[ found ].pathLength, currentPath, c ) )
            {
                why = "the path \"" + GetPath( m_entries[ found ] ) + "\" is a file and the directory of \"" + GetPath( current ) + "\"";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CPatcherViewIndex::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const char*
CPatcherViewIndex::GetPathBytes( const SEntry& entry ) const
{GUCEF_TRACE;

    return static_cast< const char* >( m_pathPool.GetConstBufferPtr() ) + entry.pathOffset;
}

/*-------------------------------------------------------------------------*/

UInt32
CPatcherViewIndex::LowerBound( const char* key, UInt32 keyLength ) const
{GUCEF_TRACE;

    const char* pool = static_cast< const char* >( m_pathPool.GetConstBufferPtr() );
    UInt32 first = 0;
    UInt32 count = (UInt32) m_entries.size();
    while ( count > 0 )
    {
        const UInt32 step = count / 2;
        const UInt32 middle = first + step;
        const SEntry& entry = m_entries[ middle ];
        if ( ComparePathBytes( pool + entry.pathOffset, entry.pathLength, key, keyLength ) < 0 )
        {
            first = middle + 1;
            count -= step + 1;
        }
        else
        {
            count = step;
        }
    }
    return first;
}

/*-------------------------------------------------------------------------*/

const CPatcherViewIndex::SEntry*
CPatcherViewIndex::FindFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    const UInt32 length = VFS::CVfsRemotePath::GetByteCount( path );
    if ( 0 == length || m_entries.empty() )
        return GUCEF_NULL;
    const UInt32 found = LowerBound( path.C_String(), length );
    if ( found >= (UInt32) m_entries.size() )
        return GUCEF_NULL;
    const SEntry& entry = m_entries[ found ];
    if ( 0 != ComparePathBytes( GetPathBytes( entry ), entry.pathLength, path.C_String(), length ) )
        return GUCEF_NULL;
    return &entry;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewIndex::IsDirectory( const CORE::CString& path ) const
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return true;
    const CORE::CString prefix = path + "/";
    const UInt32 prefixLength = VFS::CVfsRemotePath::GetByteCount( prefix );
    const UInt32 found = LowerBound( prefix.C_String(), prefixLength );
    if ( found >= (UInt32) m_entries.size() )
        return false;
    const SEntry& entry = m_entries[ found ];
    return entry.pathLength > prefixLength && 0 == ::memcmp( GetPathBytes( entry ), prefix.C_String(), prefixLength );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewIndex::ListDirectory( const CORE::CString& dirPath, TChildVector& children ) const
{GUCEF_TRACE;

    children.clear();

    const CORE::CString prefix = dirPath.IsNULLOrEmpty() ? CORE::CString::Empty : dirPath + "/";
    const UInt32 prefixLength = VFS::CVfsRemotePath::GetByteCount( prefix );
    UInt32 i = LowerBound( prefix.C_String(), prefixLength );
    bool any = false;
    while ( i < (UInt32) m_entries.size() )
    {
        const SEntry& entry = m_entries[ i ];
        const char* path = GetPathBytes( entry );
        if ( entry.pathLength <= prefixLength || ( prefixLength > 0 && 0 != ::memcmp( path, prefix.C_String(), prefixLength ) ) )
            break;
        any = true;

        const char* rest = path + prefixLength;
        const UInt32 restLength = entry.pathLength - prefixLength;
        const char* slash = static_cast< const char* >( ::memchr( rest, '/', restLength ) );

        SChild child;
        if ( GUCEF_NULL == slash )
        {
            child.name.Set( rest, restLength );
            child.isDirectory = false;
            child.entry = &entry;
            children.push_back( child );
            ++i;
        }
        else
        {
            // a directory: its whole subtree is skipped with one search, for the first path past "<dir>/", which is "<dir>0" ('0' follows '/')
            const UInt32 nameLength = (UInt32) ( slash - rest );
            child.name.Set( rest, nameLength );
            child.isDirectory = true;
            children.push_back( child );

            CORE::CString next;
            next.Set( path, prefixLength + nameLength );
            next += "0";
            const UInt32 skipTo = LowerBound( next.C_String(), VFS::CVfsRemotePath::GetByteCount( next ) );
            i = skipTo > i ? skipTo : i + 1;
        }
    }
    return any || dirPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewIndex::GetPath( const SEntry& entry ) const
{GUCEF_TRACE;

    CORE::CString path;
    path.Set( GetPathBytes( entry ), entry.pathLength );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewIndex::GetSha256Hex( const SEntry& entry )
{GUCEF_TRACE;

    return VFS::CVfsDigest::FromBytes( VFS::CVfsDigest::ALGORITHM_SHA256, entry.sha256, sizeof( entry.sha256 ) ).value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPatcherViewIndex::GetComponentName( const SEntry& entry ) const
{GUCEF_TRACE;

    if ( entry.component < m_components.size() )
        return m_components[ entry.component ];
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewIndex::GetMemoryBytes( void ) const
{GUCEF_TRACE;

    UInt64 bytes = (UInt64) m_entries.capacity() * sizeof( SEntry ) + m_pathPool.GetBufferSize();
    for ( UInt32 i=0; i<m_components.size(); ++i )
        bytes += sizeof( CORE::CString ) + m_components[ i ].ByteSize();
    return bytes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
