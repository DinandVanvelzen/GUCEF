/*
 *  assetpluginABC: CAbcArchive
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
#include <set>

#include "assetpluginABC_CAbcArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
ReadUInt32Blob( const COgawaFile& file, UInt64 data, UInt32& value )
{
    UInt64 size = 0;
    if ( !file.GetDataSize( data, size ) || 4 != size )
        return false;
    UInt8 bytes[ 4 ];
    if ( !file.ReadData( data, 0, 4, bytes ) )
        return false;
    value = (UInt32) bytes[ 0 ] | ( (UInt32) bytes[ 1 ] << 8 ) | ( (UInt32) bytes[ 2 ] << 16 ) | ( (UInt32) bytes[ 3 ] << 24 );
    return true;
}

UInt32
ReadUInt32Of( const UInt8* bytes )
{
    return (UInt32) bytes[ 0 ] | ( (UInt32) bytes[ 1 ] << 8 ) | ( (UInt32) bytes[ 2 ] << 16 ) | ( (UInt32) bytes[ 3 ] << 24 );
}

}

/*-------------------------------------------------------------------------*/

CAbcArchive::CAbcArchive( void )
    : m_file()
    , m_libraryVersion( 0 )
    , m_metaData()
    , m_indexedMetaData()
    , m_timeSamplings()
    , m_objects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcArchive::~CAbcArchive()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const COgawaFile&
CAbcArchive::GetFile( void ) const
{GUCEF_TRACE;

    return m_file;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcArchive::GetLibraryVersion( void ) const
{GUCEF_TRACE;

    return m_libraryVersion;
}

/*-------------------------------------------------------------------------*/

const CAbcMetaData&
CAbcArchive::GetMetaData( void ) const
{GUCEF_TRACE;

    return m_metaData;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CAbcMetaData >&
CAbcArchive::GetIndexedMetaData( void ) const
{GUCEF_TRACE;

    return m_indexedMetaData;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcArchive::GetTimeSamplingCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_timeSamplings.size();
}

/*-------------------------------------------------------------------------*/

const CAbcTimeSampling&
CAbcArchive::GetTimeSampling( UInt32 index ) const
{GUCEF_TRACE;

    return m_timeSamplings[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcArchive::GetObjectCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_objects.size();
}

/*-------------------------------------------------------------------------*/

const CAbcObject&
CAbcArchive::GetObject( UInt32 index ) const
{GUCEF_TRACE;

    return m_objects[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAbcArchive::OpenProperties( UInt32 object, CAbcCompound& out, CORE::CString& error ) const
{GUCEF_TRACE;

    if ( object >= m_objects.size() )
    {
        error = "The object does not exist";
        return false;
    }
    // the first child of the group of an object holds its properties; an object without a group has none
    UInt64 properties = 0;
    UInt64 count = 0;
    if ( m_file.GetChildCount( m_objects[ object ].GetGroup(), count ) && count > 0 )
    {
        UInt64 first = 0;
        if ( m_file.ReadChild( m_objects[ object ].GetGroup(), 0, first ) && !COgawaFile::IsData( first ) )
            properties = first;
    }
    return out.Open( *this, properties, error );
}

/*-------------------------------------------------------------------------*/

bool
CAbcArchive::Open( const CORE::CString& path, CORE::CString& error )
{GUCEF_TRACE;

    m_objects.clear();
    m_timeSamplings.clear();
    m_indexedMetaData.clear();
    m_metaData = CAbcMetaData();
    m_libraryVersion = 0;

    if ( !m_file.Open( path, error ) )
        return false;

    // the root group holds, in order: the file version, the library version, the top object, the meta data of the archive,
    // the time samplings and the indexed meta data
    GUCEF::vector< UInt64 > root;
    if ( !m_file.ReadGroup( m_file.GetRootGroup(), root ) )
    {
        error = "The root group of the archive lies outside the file";
        return false;
    }
    if ( root.size() < 6 || !COgawaFile::IsData( root[ 0 ] ) || !COgawaFile::IsData( root[ 1 ] ) || COgawaFile::IsData( root[ 2 ] ) ||
         !COgawaFile::IsData( root[ 3 ] ) || !COgawaFile::IsData( root[ 4 ] ) || !COgawaFile::IsData( root[ 5 ] ) )
    {
        error = "The Ogawa file is not laid out as an Alembic archive";
        return false;
    }
    UInt32 fileVersion = 0;
    if ( !ReadUInt32Blob( m_file, root[ 0 ], fileVersion ) )
    {
        error = "The Alembic archive has no file version";
        return false;
    }
    // the archive layout of this version has been written since the first Ogawa release
    if ( fileVersion > 0 )
    {
        error = "The Alembic archive has the file version " + CORE::UInt32ToString( fileVersion ) + ", newer than the version 0 that is read";
        return false;
    }
    if ( !ReadUInt32Blob( m_file, root[ 1 ], m_libraryVersion ) || m_libraryVersion < 9999 )
    {
        error = "The Alembic archive was written by a library older than 1.0";
        return false;
    }

    GUCEF::vector< UInt8 > bytes;
    if ( !m_file.ReadAllData( root[ 4 ], bytes ) || !CAbcTimeSampling::ParseTable( bytes, m_timeSamplings, error ) )
    {
        if ( error.IsNULLOrEmpty() )
            error = "The time samplings of the archive lie outside the file";
        return false;
    }

    // the indexed meta data starts with the empty set, then the entries: one byte of size and the text
    m_indexedMetaData.push_back( CAbcMetaData() );
    if ( !m_file.ReadAllData( root[ 5 ], bytes ) || bytes.size() > 65536 )
    {
        error = "The indexed meta data of the archive lies outside the file or is too large";
        return false;
    }
    for ( size_t position = 0; position < bytes.size(); )
    {
        const UInt32 size = bytes[ position++ ];
        if ( position + size > bytes.size() )
        {
            error = "The indexed meta data of the archive ends inside an entry";
            return false;
        }
        CAbcMetaData entry;
        if ( size > 0 )
            entry.Parse( reinterpret_cast< const char* >( &bytes[ position ] ), size );
        m_indexedMetaData.push_back( entry );
        position += size;
    }

    if ( m_file.ReadAllData( root[ 3 ], bytes ) && !bytes.empty() )
        m_metaData.Parse( reinterpret_cast< const char* >( &bytes[ 0 ] ), (UInt32) bytes.size() );

    return ReadObjects( root[ 2 ], error );
}

/*-------------------------------------------------------------------------*/

bool
CAbcArchive::ReadObjects( UInt64 topGroup, CORE::CString& error )
{GUCEF_TRACE;

    CAbcObject top;
    top.SetName( "ABC" );
    top.SetFullName( "/" );
    top.SetGroup( topGroup );
    top.GetMetaData() = m_metaData;
    m_objects.push_back( top );

    // a group that two objects share would make a loop of the hierarchy: every group is an object once
    GUCEF::set< UInt64 > seen;
    seen.insert( topGroup );

    // objects are read in the order they are added, so the parents come first
    for ( size_t o=0; o<m_objects.size(); ++o )
    {
        const UInt64 group = m_objects[ o ].GetGroup();
        GUCEF::vector< UInt64 > children;
        if ( !m_file.ReadGroup( group, children ) )
        {
            error = "The object " + m_objects[ o ].GetFullName() + " lies outside the file";
            return false;
        }
        if ( children.empty() || !COgawaFile::IsData( children.back() ) )
            continue;

        // the data after the last child holds the headers of the child objects and, last, 32 bytes of hashes
        GUCEF::vector< UInt8 > bytes;
        if ( !m_file.ReadAllData( children.back(), bytes ) )
        {
            error = "The headers of the child objects of " + m_objects[ o ].GetFullName() + " lie outside the file";
            return false;
        }
        if ( bytes.size() <= 32 )
            continue;
        const size_t end = bytes.size() - 32;
        size_t position = 0;
        UInt32 childNumber = 0;
        while ( position < end )
        {
            if ( position + 4 > end )
            {
                error = "An object header of " + m_objects[ o ].GetFullName() + " ends inside its name size";
                return false;
            }
            const UInt32 nameSize = ReadUInt32Of( &bytes[ position ] );
            position += 4;
            if ( 0 == nameSize || position + nameSize + 1 > end )
            {
                error = "An object header of " + m_objects[ o ].GetFullName() + " has no name or a name that runs past its data";
                return false;
            }
            CAbcObject child;
            child.SetName( CORE::CString( reinterpret_cast< const char* >( &bytes[ position ] ), nameSize ) );
            position += nameSize;
            const UInt32 metaIndex = bytes[ position++ ];
            if ( 0xFF == metaIndex )
            {
                if ( position + 4 > end )
                {
                    error = "An object header of " + m_objects[ o ].GetFullName() + " ends inside its meta data size";
                    return false;
                }
                const UInt32 metaSize = ReadUInt32Of( &bytes[ position ] );
                position += 4;
                if ( position + metaSize > end )
                {
                    error = "An object header of " + m_objects[ o ].GetFullName() + " has meta data that runs past its data";
                    return false;
                }
                if ( metaSize > 0 )
                    child.GetMetaData().Parse( reinterpret_cast< const char* >( &bytes[ position ] ), metaSize );
                position += metaSize;
            }
            else if ( metaIndex < m_indexedMetaData.size() )
            {
                child.GetMetaData() = m_indexedMetaData[ metaIndex ];
            }
            else
            {
                error = "An object header of " + m_objects[ o ].GetFullName() + " names the meta data " + CORE::UInt32ToString( metaIndex ) + ", which the archive does not have";
                return false;
            }

            // the group of the child follows the properties group of its parent
            const UInt32 childChild = childNumber + 1;
            ++childNumber;
            if ( childChild + 1 >= children.size() )
            {
                error = "The object " + m_objects[ o ].GetFullName() + " has more child headers than child groups";
                return false;
            }
            const UInt64 childGroup = children[ childChild ];
            if ( COgawaFile::IsData( childGroup ) )
            {
                error = "The child " + child.GetName() + " of " + m_objects[ o ].GetFullName() + " is data instead of a group";
                return false;
            }
            if ( 0 != childGroup && !seen.insert( childGroup ).second )
            {
                error = "The child " + child.GetName() + " of " + m_objects[ o ].GetFullName() + " shares its group with another object";
                return false;
            }
            child.SetGroup( childGroup );
            child.SetParent( (Int32) o );
            child.SetFullName( ( 0 == o ? CORE::CString::Empty : m_objects[ o ].GetFullName() ) + "/" + child.GetName() );
            const UInt32 index = (UInt32) m_objects.size();
            m_objects.push_back( child );
            m_objects[ o ].AddChild( index );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
