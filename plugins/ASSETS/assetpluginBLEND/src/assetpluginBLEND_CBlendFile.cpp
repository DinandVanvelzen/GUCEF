/*
 *  assetpluginBLEND: A Blender file in memory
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
#include <algorithm>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginBLEND_CBlendFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether the blocks are ordered by old address, for the lookup of pointers */
class CAddressLess
{
    public:

    CAddressLess( const GUCEF::vector< CBlendBlock >& blocks ) : m_blocks( blocks ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        if ( m_blocks[ a ].GetOldAddress() != m_blocks[ b ].GetOldAddress() )
            return m_blocks[ a ].GetOldAddress() < m_blocks[ b ].GetOldAddress();
        return a < b;
    }

    private:

    const GUCEF::vector< CBlendBlock >& m_blocks;
};

}

/*-------------------------------------------------------------------------*/

CBlendFile::CBlendFile( void )
    : m_path()
    , m_buffer()
    , m_bytes( GUCEF_NULL )
    , m_size( 0 )
    , m_version( 0 )
    , m_formatVersion( 0 )
    , m_pointerSize( 8 )
    , m_isLittleEndian( true )
    , m_isLargeBlockHeader( false )
    , m_blocksOffset( 0 )
    , m_wrapping()
    , m_blocks()
    , m_addressOrder()
    , m_sdna()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::Decompress( const char* codecName, const char* pluginName, const UInt8* bytes, UInt64 size, CORE::CDynamicBuffer& out, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, codecName, codecs ) || codecs.empty() )
    {
        error = CORE::CString( "The file is wrapped in " ) + codecName + " and no " + codecName + " codec is loaded: load the plugin " + pluginName;
        return false;
    }
    if ( size > 0xFFFFFFF0ULL )
    {
        error = CORE::CString( "The " ) + codecName + " wrapped file is larger than 4 GiB";
        return false;
    }
    CORE::CDynamicBuffer source( (const char*) bytes, (UInt32) size, false );
    CORE::CDynamicBufferAccess sourceAccess( &source, false );
    out.Clear( true );
    CORE::CDynamicBufferAccess targetAccess( &out, false );
    if ( !codecs.front()->Decode( sourceAccess, targetAccess ) || 0 == out.GetDataSize() )
    {
        error = CORE::CString( "The " ) + codecName + " wrapping of the file cannot be decoded";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::Unwrap( const UInt8* bytes, UInt64 size, CORE::CString& error )
{GUCEF_TRACE;

    m_wrapping = CORE::CString::Empty;
    const bool isGzip = size >= 3 && 0x1F == bytes[ 0 ] && 0x8B == bytes[ 1 ];
    const bool isZstd = size >= 4 && ( ( 0x28 == bytes[ 0 ] && 0xB5 == bytes[ 1 ] && 0x2F == bytes[ 2 ] && 0xFD == bytes[ 3 ] ) ||
                                       ( 0x50 == ( bytes[ 0 ] & 0xF0 ) && 0x2A == bytes[ 1 ] && 0x4D == bytes[ 2 ] && 0x18 == bytes[ 3 ] ) );
    if ( isGzip )
    {
        m_wrapping = "gzip";
        if ( !Decompress( "gzip", "codecspluginZLIB", bytes, size, m_buffer, error ) )
            return false;
    }
    else
    if ( isZstd )
    {
        m_wrapping = "zstd";
        if ( !Decompress( "zstd", "codecspluginZSTD", bytes, size, m_buffer, error ) )
            return false;
    }
    else
    {
        if ( size > 0xFFFFFFF0ULL )
        {
            error = "The file is larger than 4 GiB";
            return false;
        }
        m_buffer.Clear( true );
        m_buffer.CopyFrom( (UInt32) size, bytes );
    }
    m_bytes = m_buffer.AsConstTypePtr< UInt8 >();
    m_size = m_buffer.GetDataSize();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::ParseHeader( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_size < 12 || 0 != memcmp( m_bytes, "BLENDER", 7 ) )
    {
        error = "The file does not start with BLENDER: it is not a Blender file";
        return false;
    }
    const char* h = reinterpret_cast< const char* >( m_bytes );
    const bool isSized = h[ 7 ] >= '0' && h[ 7 ] <= '9' && h[ 8 ] >= '0' && h[ 8 ] <= '9';
    UInt32 digitsAt = 9;
    UInt32 pointerAt = 7;
    UInt32 endianAt = 8;
    m_isLargeBlockHeader = false;
    m_formatVersion = 0;
    if ( isSized )
    {
        // "BLENDER" + header size (2 digits) + pointer char + file format version (2 digits) + byte order char + version (4 digits)
        const UInt32 headerSize = (UInt32) ( h[ 7 ] - '0' ) * 10 + (UInt32) ( h[ 8 ] - '0' );
        if ( headerSize < 17 || m_size < headerSize )
        {
            error = "The header of the file has a header size that is not possible: " + CORE::UInt32ToString( headerSize );
            return false;
        }
        pointerAt = 9;
        endianAt = 12;
        digitsAt = 13;
        m_formatVersion = (UInt32) ( h[ 10 ] - '0' ) * 10 + (UInt32) ( h[ 11 ] - '0' );
        m_isLargeBlockHeader = true;
        m_blocksOffset = headerSize;
        m_version = 0;
        for ( UInt32 i=0; i<4; ++i )
        {
            if ( h[ digitsAt + i ] < '0' || h[ digitsAt + i ] > '9' )
            {
                error = "The version in the header of the file is not a number";
                return false;
            }
            m_version = m_version * 10 + (UInt32) ( h[ digitsAt + i ] - '0' );
        }
    }
    else
    {
        m_blocksOffset = 12;
        m_version = 0;
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( h[ digitsAt + i ] < '0' || h[ digitsAt + i ] > '9' )
            {
                error = "The version in the header of the file is not a number";
                return false;
            }
            m_version = m_version * 10 + (UInt32) ( h[ digitsAt + i ] - '0' );
        }
    }

    if ( '_' == h[ pointerAt ] )
        m_pointerSize = 4;
    else
    if ( '-' == h[ pointerAt ] )
        m_pointerSize = 8;
    else
    {
        error = "The header of the file has a pointer size marker that is neither _ nor -";
        return false;
    }
    if ( 'v' == h[ endianAt ] )
        m_isLittleEndian = true;
    else
    if ( 'V' == h[ endianAt ] )
        m_isLittleEndian = false;
    else
    {
        error = "The header of the file has a byte order marker that is neither v nor V";
        return false;
    }
    if ( m_isLargeBlockHeader && 4 == m_pointerSize )
    {
        error = "The header of the file has a header size and 4-byte pointers, which no Blender writes";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::ParseBlocks( CORE::CString& error )
{GUCEF_TRACE;

    m_blocks.clear();
    const UInt32 headSize = m_isLargeBlockHeader ? 32 : ( 4 == m_pointerSize ? 20 : 24 );
    UInt64 at = m_blocksOffset;
    bool hasEnd = false;
    bool hasSdna = false;
    while ( at + headSize <= m_size )
    {
        char code[ 4 ];
        memcpy( code, m_bytes + at, 4 );
        UInt64 old = 0, length = 0, count = 0;
        UInt32 sdna = 0;
        if ( m_isLargeBlockHeader )
        {
            // code, struct index, old address (64), length (64), count (64)
            sdna = (UInt32) ReadUnsigned( at + 4, 4 );
            old = ReadUnsigned( at + 8, 8 );
            length = ReadUnsigned( at + 16, 8 );
            count = ReadUnsigned( at + 24, 8 );
        }
        else
        {
            // code, length, old address (32 or 64), struct index, count
            length = ReadUnsigned( at + 4, 4 );
            old = ReadUnsigned( at + 8, m_pointerSize );
            sdna = (UInt32) ReadUnsigned( at + 8 + m_pointerSize, 4 );
            count = ReadUnsigned( at + 12 + m_pointerSize, 4 );
        }
        const UInt64 dataOffset = at + headSize;
        if ( length > m_size || dataOffset + length > m_size )
        {
            error = "The block " + CORE::CString( code, ( 0 == code[ 2 ] ? 2 : 4 ) ) + " at offset " + CORE::UInt64ToString( at ) + " has " + CORE::UInt64ToString( length ) + " bytes of data and the file ends before that: the file is truncated";
            return false;
        }
        const CBlendBlock block( code, old, length, sdna, count, dataOffset );
        m_blocks.push_back( block );
        if ( block.HasCode( "ENDB" ) )
        {
            hasEnd = true;
            break;
        }
        if ( block.HasCode( "DNA1" ) )
        {
            if ( !m_sdna.Parse( m_bytes + dataOffset, length, m_pointerSize, m_isLittleEndian, error ) )
                return false;
            hasSdna = true;
        }
        at = dataOffset + length;
    }
    if ( !hasEnd )
    {
        error = "The file has no ENDB block: it is truncated";
        return false;
    }
    if ( !hasSdna )
    {
        error = "The file has no DNA1 block: the layout of its structs is unknown";
        return false;
    }

    m_addressOrder.clear();
    for ( size_t b=0; b<m_blocks.size(); ++b )
        if ( 0 != m_blocks[ b ].GetOldAddress() && m_blocks[ b ].GetLength() > 0 )
            m_addressOrder.push_back( (UInt32) b );
    std::sort( m_addressOrder.begin(), m_addressOrder.end(), CAddressLess( m_blocks ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::LoadFromMemory( const void* bytes, UInt64 size, CORE::CString& error )
{GUCEF_TRACE;

    m_blocks.clear();
    m_addressOrder.clear();
    m_sdna.Clear();
    m_bytes = GUCEF_NULL;
    m_size = 0;
    if ( GUCEF_NULL == bytes || size < 12 )
    {
        error = "The file is shorter than the header of a Blender file";
        return false;
    }
    if ( !Unwrap( static_cast< const UInt8* >( bytes ), size, error ) )
        return false;
    return ParseHeader( error ) && ParseBlocks( error );
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::Load( const CORE::CString& vfsPath, CORE::CString& error )
{GUCEF_TRACE;

    m_path = vfsPath;
    CORE::CDynamicBuffer file;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, vfsPath, "rb" ) )
    {
        error = "The file " + vfsPath + " cannot be read";
        return false;
    }
    return LoadFromMemory( file.GetConstBufferPtr(), file.GetDataSize(), error );
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CBlendFile::GetPath( void ) const { GUCEF_TRACE; return m_path; }
UInt32 CBlendFile::GetVersion( void ) const { GUCEF_TRACE; return m_version; }
UInt32 CBlendFile::GetFormatVersion( void ) const { GUCEF_TRACE; return m_formatVersion; }
UInt32 CBlendFile::GetPointerSize( void ) const { GUCEF_TRACE; return m_pointerSize; }
bool CBlendFile::IsLittleEndian( void ) const { GUCEF_TRACE; return m_isLittleEndian; }
bool CBlendFile::IsLargeBlockHeader( void ) const { GUCEF_TRACE; return m_isLargeBlockHeader; }
const CORE::CString& CBlendFile::GetWrapping( void ) const { GUCEF_TRACE; return m_wrapping; }
const CBlendSdna& CBlendFile::GetSdna( void ) const { GUCEF_TRACE; return m_sdna; }
UInt64 CBlendFile::GetSize( void ) const { GUCEF_TRACE; return m_size; }
UInt32 CBlendFile::GetBlockCount( void ) const { GUCEF_TRACE; return (UInt32) m_blocks.size(); }

/*-------------------------------------------------------------------------*/

const CBlendBlock&
CBlendFile::GetBlock( UInt32 index ) const
{GUCEF_TRACE;

    static const CBlendBlock none;
    return index < m_blocks.size() ? m_blocks[ index ] : none;
}

/*-------------------------------------------------------------------------*/

void
CBlendFile::FindBlocksByCode( const char* code, GUCEF::vector< UInt32 >& blocks ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_blocks.size(); ++b )
        if ( m_blocks[ b ].HasCode( code ) )
            blocks.push_back( (UInt32) b );
}

/*-------------------------------------------------------------------------*/

bool
CBlendFile::ResolveAddress( UInt64 address, UInt64& dataOffset, UInt64& availableBytes, UInt32& blockIndex ) const
{GUCEF_TRACE;

    if ( 0 == address || m_addressOrder.empty() )
        return false;

    // the last block that starts at or before the address
    size_t low = 0, high = m_addressOrder.size();
    while ( low < high )
    {
        const size_t middle = ( low + high ) / 2;
        if ( m_blocks[ m_addressOrder[ middle ] ].GetOldAddress() <= address )
            low = middle + 1;
        else
            high = middle;
    }
    if ( 0 == low )
        return false;

    // among blocks with the same start address the first one is the one that is found
    size_t first = low - 1;
    const UInt64 start = m_blocks[ m_addressOrder[ first ] ].GetOldAddress();
    while ( first > 0 && m_blocks[ m_addressOrder[ first - 1 ] ].GetOldAddress() == start )
        --first;
    const CBlendBlock& found = m_blocks[ m_addressOrder[ first ] ];
    const UInt64 inBlock = address - start;
    if ( inBlock >= found.GetLength() )
        return false;
    dataOffset = found.GetDataOffset() + inBlock;
    availableBytes = found.GetLength() - inBlock;
    blockIndex = m_addressOrder[ first ];
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendFile::GetBytesToBlockEnd( UInt64 offset ) const
{GUCEF_TRACE;

    // the blocks lie in the file in order of their data offsets
    size_t low = 0, high = m_blocks.size();
    while ( low < high )
    {
        const size_t middle = ( low + high ) / 2;
        if ( m_blocks[ middle ].GetDataOffset() <= offset )
            low = middle + 1;
        else
            high = middle;
    }
    if ( 0 == low )
        return 0;
    const CBlendBlock& block = m_blocks[ low - 1 ];
    const UInt64 end = block.GetDataOffset() + block.GetLength();
    return offset < end ? end - offset : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendFile::GetAddressOfOffset( UInt64 offset ) const
{GUCEF_TRACE;

    size_t low = 0, high = m_blocks.size();
    while ( low < high )
    {
        const size_t middle = ( low + high ) / 2;
        if ( m_blocks[ middle ].GetDataOffset() <= offset )
            low = middle + 1;
        else
            high = middle;
    }
    if ( 0 == low )
        return 0;
    const CBlendBlock& block = m_blocks[ low - 1 ];
    if ( offset >= block.GetDataOffset() + block.GetLength() || 0 == block.GetOldAddress() )
        return 0;
    return block.GetOldAddress() + ( offset - block.GetDataOffset() );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CBlendFile::GetBytes( UInt64 offset, UInt64 length ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_bytes || offset > m_size || length > m_size - offset )
        return GUCEF_NULL;
    return m_bytes + offset;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendFile::ReadUnsigned( UInt64 offset, UInt32 byteCount ) const
{GUCEF_TRACE;

    const UInt8* b = GetBytes( offset, byteCount );
    if ( GUCEF_NULL == b || byteCount > 8 )
        return 0;
    UInt64 value = 0;
    if ( m_isLittleEndian )
        for ( UInt32 i=byteCount; i>0; --i )
            value = ( value << 8 ) | b[ i - 1 ];
    else
        for ( UInt32 i=0; i<byteCount; ++i )
            value = ( value << 8 ) | b[ i ];
    return value;
}

/*-------------------------------------------------------------------------*/

Int64
CBlendFile::ReadSigned( UInt64 offset, UInt32 byteCount ) const
{GUCEF_TRACE;

    const UInt64 value = ReadUnsigned( offset, byteCount );
    if ( 0 == byteCount || byteCount >= 8 )
        return (Int64) value;
    const UInt64 signBit = (UInt64) 1 << ( byteCount * 8 - 1 );
    return 0 != ( value & signBit ) ? (Int64) ( value | ~( ( signBit << 1 ) - 1 ) ) : (Int64) value;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendFile::ReadFloat32( UInt64 offset ) const
{GUCEF_TRACE;

    const UInt32 bits = (UInt32) ReadUnsigned( offset, 4 );
    Float32 value;
    memcpy( &value, &bits, 4 );
    return value;
}

/*-------------------------------------------------------------------------*/

Float64
CBlendFile::ReadFloat64( UInt64 offset ) const
{GUCEF_TRACE;

    const UInt64 bits = ReadUnsigned( offset, 8 );
    Float64 value;
    memcpy( &value, &bits, 8 );
    return value;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendFile::ReadPointer( UInt64 offset ) const
{GUCEF_TRACE;

    return ReadUnsigned( offset, m_pointerSize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
