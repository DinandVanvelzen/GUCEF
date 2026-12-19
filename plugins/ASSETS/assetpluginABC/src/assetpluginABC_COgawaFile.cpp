/*
 *  assetpluginABC: COgawaFile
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "assetpluginABC_COgawaFile.h"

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

static const UInt64 DataFlag = 0x8000000000000000ULL;
static const UInt32 HeaderSize = 16;

inline UInt64
DecodeUInt64( const UInt8* bytes )
{
    UInt64 value = 0;
    for ( UInt32 b=0; b<8; ++b )
        value |= ( (UInt64) bytes[ b ] ) << ( 8 * b );
    return value;
}

}

/*-------------------------------------------------------------------------*/

COgawaFile::COgawaFile( void )
    : m_resource()
    , m_access()
    , m_size( 0 )
    , m_rootGroup( 0 )
    , m_version( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgawaFile::~COgawaFile()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
COgawaFile::Close( void )
{GUCEF_TRACE;

    m_access.Unlink();
    m_resource.Unlink();
    m_size = 0;
    m_rootGroup = 0;
    m_version = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::Open( const CORE::CString& path, CORE::CString& error )
{GUCEF_TRACE;

    Close();
    m_resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path, "rb", false );
    if ( !m_resource.IsNULL() && !m_resource->GetAccess().IsNULL() )
        m_access = m_resource->GetAccess();
    else
        m_access = CORE::IOAccessPtr( GUCEF_NEW CORE::CFileAccess( path, "rb" ) );
    if ( m_access.IsNULL() || !m_access->IsValid() )
    {
        error = "The file " + path + " cannot be opened";
        Close();
        return false;
    }
    m_size = m_access->GetSize();

    UInt8 header[ HeaderSize ];
    if ( m_size < HeaderSize || !ReadAt( 0, HeaderSize, header ) )
    {
        error = "The file is too short to be an Alembic archive";
        Close();
        return false;
    }
    if ( 0 != memcmp( header, "Ogawa", 5 ) )
    {
        // the first bytes of the HDF5 container used before Alembic 1.5
        if ( 0x89 == header[ 0 ] && 'H' == header[ 1 ] && 'D' == header[ 2 ] && 'F' == header[ 3 ] )
            error = "The archive is an HDF5 file, the container of Alembic before 1.5: only the Ogawa container is read";
        else
            error = "The file is not an Ogawa container (it does not start with the Ogawa signature)";
        Close();
        return false;
    }
    if ( 0xFF != header[ 5 ] )
    {
        error = "The Ogawa file was not closed by its writer (the frozen flag is not set): it is incomplete";
        Close();
        return false;
    }
    m_version = (UInt16) ( ( header[ 6 ] << 8 ) | header[ 7 ] );
    m_rootGroup = DecodeUInt64( header + 8 );
    if ( 0 == m_rootGroup || 0 != ( m_rootGroup & DataFlag ) || m_rootGroup + 8 > m_size )
    {
        error = "The root group of the Ogawa file lies outside the file";
        Close();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
COgawaFile::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

UInt16
COgawaFile::GetVersion( void ) const
{GUCEF_TRACE;

    return m_version;
}

/*-------------------------------------------------------------------------*/

UInt64
COgawaFile::GetRootGroup( void ) const
{GUCEF_TRACE;

    return m_rootGroup;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::IsData( UInt64 child )
{GUCEF_TRACE;

    return 0 != ( child & DataFlag );
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadAt( UInt64 position, UInt64 size, void* destination ) const
{GUCEF_TRACE;

    if ( m_access.IsNULL() || position > m_size || size > m_size - position )
        return false;
    UInt8* out = static_cast< UInt8* >( destination );
    UInt64 done = 0;
    while ( done < size )
    {
        const UInt64 left = size - done;
        const UInt32 chunk = left > 0x40000000ULL ? 0x40000000U : (UInt32) left;
        if ( 0 != m_access->Setpos( position + done ) || chunk != m_access->Read( out + done, 1, chunk ) )
            return false;
        done += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadUInt64At( UInt64 position, UInt64& value ) const
{GUCEF_TRACE;

    UInt8 bytes[ 8 ];
    if ( !ReadAt( position, 8, bytes ) )
        return false;
    value = DecodeUInt64( bytes );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::GetChildCount( UInt64 group, UInt64& count ) const
{GUCEF_TRACE;

    count = 0;
    if ( 0 == group )
        return true;
    if ( IsData( group ) )
        return false;
    UInt64 stored = 0;
    if ( !ReadUInt64At( group, stored ) )
        return false;
    // a count that cannot fit in the file is a damaged group, which the Ogawa readers treat as empty
    if ( stored > m_size / 8 )
        return true;
    if ( group + 8 + stored * 8 > m_size )
        return false;
    count = stored;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadChild( UInt64 group, UInt64 index, UInt64& child ) const
{GUCEF_TRACE;

    UInt64 count = 0;
    if ( !GetChildCount( group, count ) || index >= count )
        return false;
    return ReadUInt64At( group + 8 + index * 8, child );
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadGroup( UInt64 group, GUCEF::vector< UInt64 >& children ) const
{GUCEF_TRACE;

    children.clear();
    UInt64 count = 0;
    if ( !GetChildCount( group, count ) )
        return false;
    if ( 0 == count )
        return true;
    GUCEF::vector< UInt8 > raw( (size_t) ( count * 8 ) );
    if ( !ReadAt( group + 8, count * 8, &raw[ 0 ] ) )
        return false;
    children.reserve( (size_t) count );
    for ( UInt64 c=0; c<count; ++c )
        children.push_back( DecodeUInt64( &raw[ (size_t) ( c * 8 ) ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::GetDataSize( UInt64 data, UInt64& size ) const
{GUCEF_TRACE;

    size = 0;
    if ( !IsData( data ) )
        return false;
    const UInt64 position = data & ~DataFlag;
    if ( 0 == position )
        return true;
    UInt64 stored = 0;
    if ( !ReadUInt64At( position, stored ) || stored > m_size - position - 8 )
        return false;
    size = stored;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadData( UInt64 data, UInt64 offset, UInt64 size, void* destination ) const
{GUCEF_TRACE;

    UInt64 dataSize = 0;
    if ( !GetDataSize( data, dataSize ) || offset > dataSize || size > dataSize - offset )
        return false;
    if ( 0 == size )
        return true;
    return ReadAt( ( data & ~DataFlag ) + 8 + offset, size, destination );
}

/*-------------------------------------------------------------------------*/

bool
COgawaFile::ReadAllData( UInt64 data, GUCEF::vector< UInt8 >& bytes ) const
{GUCEF_TRACE;

    bytes.clear();
    UInt64 size = 0;
    if ( !GetDataSize( data, size ) )
        return false;
    if ( 0 == size )
        return true;
    bytes.resize( (size_t) size );
    return ReadData( data, 0, size, &bytes[ 0 ] );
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
