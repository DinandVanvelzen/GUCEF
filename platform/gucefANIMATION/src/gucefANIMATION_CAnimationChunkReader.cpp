/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_VFS_CVFSBLOCKCACHE_H
#include "gucefVFS_CVfsBlockCache.h"
#define GUCEF_VFS_CVFSBLOCKCACHE_H
#endif /* GUCEF_VFS_CVFSBLOCKCACHE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#include "gucefANIMATION_CAnimationChunkWriter.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H ? */

#include "gucefANIMATION_CAnimationChunkReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
ReadUInt16( CORE::CBinaryWireReader& reader, UInt16& value )
{GUCEF_TRACE;

    UInt8 low = 0;
    UInt8 high = 0;
    reader.ReadUInt8( low );
    reader.ReadUInt8( high );
    value = static_cast< UInt16 >( low | ( high << 8 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationChunkReader::CAnimationChunkReader( void )
    : m_chunks()
    , m_versionMajor( 0 )
    , m_versionMinor( 0 )
    , m_fileFlags( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::HasMagic( const void* data, UInt32 size, const char* magic )
{GUCEF_TRACE;

    return GUCEF_NULL != data && size >= CAnimationChunkWriter::MagicSize && 0 == memcmp( data, magic, CAnimationChunkWriter::MagicSize );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::Refuse( CORE::CString& reason, const char* why )
{GUCEF_TRACE;

    m_chunks.clear();
    reason = why;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::ReadTableSize( const void* header, UInt32 headerSize, UInt64 fileSize, const char* magic, UInt16 versionMajor,
                                      UInt32& tableEnd, CORE::CString& reason )
{GUCEF_TRACE;

    tableEnd = 0;
    if ( !HasMagic( header, headerSize, magic ) )
    {
        reason = "the data does not start with the magic of the format";
        return false;
    }
    if ( headerSize < CAnimationChunkWriter::HeaderSize )
    {
        reason = "the data ends inside the header";
        return false;
    }

    CORE::CBinaryWireReader reader( header, headerSize );
    UInt16 major = 0;
    UInt16 minor = 0;
    UInt32 flags = 0;
    UInt32 chunkCount = 0;
    UInt32 headerCrc = 0;
    UInt64 namedSize = 0;
    reader.SkipBytes( CAnimationChunkWriter::MagicSize );
    ReadUInt16( reader, major );
    ReadUInt16( reader, minor );
    reader.ReadFixed32( flags );
    reader.ReadFixed32( chunkCount );
    reader.ReadFixed32( headerCrc );
    reader.ReadFixed64( namedSize );
    if ( reader.HasFailed() )
    {
        reason = "the data ends inside the header";
        return false;
    }
    if ( major != versionMajor )
    {
        reason = "the major version is not supported";
        return false;
    }
    if ( namedSize != fileSize )
    {
        reason = "the size of the data differs from the file size of the header: truncated or extended";
        return false;
    }
    if ( fileSize < CAnimationChunkWriter::HeaderSize || chunkCount > ( fileSize - CAnimationChunkWriter::HeaderSize ) / CAnimationChunkWriter::ChunkEntrySize ||
         chunkCount > ( 0xFFFFFFFFU - CAnimationChunkWriter::HeaderSize ) / CAnimationChunkWriter::ChunkEntrySize )
    {
        reason = "the chunk table does not fit the file";
        return false;
    }
    tableEnd = CAnimationChunkWriter::HeaderSize + chunkCount * CAnimationChunkWriter::ChunkEntrySize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::ReadTable( const void* data, UInt32 size, UInt64 fileSize, const char* magic, UInt16 versionMajor,
                                  TEntryVector& entries, UInt16& versionMinor, UInt32& fileFlags, CORE::CString& reason )
{GUCEF_TRACE;

    entries.clear();
    UInt32 tableEnd = 0;
    if ( !ReadTableSize( data, size, fileSize, magic, versionMajor, tableEnd, reason ) )
        return false;
    if ( size < tableEnd )
    {
        reason = "the data ends inside the chunk table";
        return false;
    }

    const UInt8* bytes = static_cast< const UInt8* >( data );
    CORE::CBinaryWireReader reader( data, tableEnd );
    UInt16 major = 0;
    UInt32 chunkCount = 0;
    UInt32 headerCrc = 0;
    UInt64 namedSize = 0;
    reader.SkipBytes( CAnimationChunkWriter::MagicSize );
    ReadUInt16( reader, major );
    ReadUInt16( reader, versionMinor );
    reader.ReadFixed32( fileFlags );
    reader.ReadFixed32( chunkCount );
    reader.ReadFixed32( headerCrc );
    reader.ReadFixed64( namedSize );

    const UInt8 zero[ 4 ] = { 0, 0, 0, 0 };
    UInt32 crc = VFS::CVfsBlockCache::Checksum( bytes, CAnimationChunkWriter::HeaderCrcOffset );
    crc = VFS::CVfsBlockCache::Checksum( zero, 4, crc );
    crc = VFS::CVfsBlockCache::Checksum( bytes + CAnimationChunkWriter::HeaderCrcOffset + 4, tableEnd - CAnimationChunkWriter::HeaderCrcOffset - 4, crc );
    if ( crc != headerCrc )
    {
        reason = "the CRC of the header and chunk table does not match";
        return false;
    }

    UInt64 previousEnd = tableEnd;
    for ( UInt32 i=0; i<chunkCount; ++i )
    {
        SEntry entry;
        reader.ReadFixed32( entry.fourCC );
        reader.ReadFixed32( entry.flags );
        reader.ReadFixed64( entry.offset );
        reader.ReadFixed32( entry.size );
        reader.ReadFixed32( entry.crc );
        const char* problem = GUCEF_NULL;
        if ( reader.HasFailed() )
            problem = "the data ends inside the chunk table";
        else
        if ( entry.offset < tableEnd || entry.offset > fileSize || entry.size > fileSize - entry.offset )
            problem = "a chunk lies outside the file";
        else
        // shared bytes would let a small file ask for a multiple of its size in memory
        if ( entry.offset < previousEnd )
            problem = "chunks overlap or are out of order";
        else
        if ( 0 != entry.offset % CAnimationChunkWriter::ChunkAlignment )
            problem = "a chunk is not aligned";
        if ( GUCEF_NULL != problem )
        {
            entries.clear();
            reason = problem;
            return false;
        }
        previousEnd = entry.offset + entry.size;
        entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::IsChunkIntact( const SEntry& entry, const void* data )
{GUCEF_TRACE;

    return VFS::CVfsBlockCache::Checksum( data, entry.size ) == entry.crc;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkReader::Open( const void* data, UInt32 size, const char* magic, UInt16 versionMajor, CORE::CString& reason )
{GUCEF_TRACE;

    m_chunks.clear();
    m_versionMajor = 0;
    m_versionMinor = 0;
    m_fileFlags = 0;

    TEntryVector entries;
    if ( !ReadTable( data, size, size, magic, versionMajor, entries, m_versionMinor, m_fileFlags, reason ) )
        return false;
    m_versionMajor = versionMajor;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        SChunk chunk;
        chunk.fourCC = entries[ i ].fourCC;
        chunk.flags = entries[ i ].flags;
        chunk.size = entries[ i ].size;
        chunk.data = bytes + static_cast< UInt32 >( entries[ i ].offset );
        if ( !IsChunkIntact( entries[ i ], chunk.data ) )
            return Refuse( reason, "the CRC of a chunk does not match" );
        m_chunks.push_back( chunk );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CAnimationChunkReader::GetVersionMajor( void ) const
{GUCEF_TRACE;

    return m_versionMajor;
}

/*-------------------------------------------------------------------------*/

UInt16
CAnimationChunkReader::GetVersionMinor( void ) const
{GUCEF_TRACE;

    return m_versionMinor;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationChunkReader::GetFileFlags( void ) const
{GUCEF_TRACE;

    return m_fileFlags;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationChunkReader::GetChunkCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_chunks.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationChunkReader::SChunk&
CAnimationChunkReader::GetChunk( UInt32 index ) const
{GUCEF_TRACE;

    return m_chunks[ index ];
}

/*-------------------------------------------------------------------------*/

const CAnimationChunkReader::SChunk*
CAnimationChunkReader::FindChunk( UInt32 fourCC ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_chunks.size(); ++i )
    {
        if ( m_chunks[ i ].fourCC == fourCC )
            return &m_chunks[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
