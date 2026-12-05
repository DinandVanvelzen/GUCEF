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

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_VFS_CVFSBLOCKCACHE_H
#include "gucefVFS_CVfsBlockCache.h"
#define GUCEF_VFS_CVFSBLOCKCACHE_H
#endif /* GUCEF_VFS_CVFSBLOCKCACHE_H ? */

#include "gucefANIMATION_CAnimationChunkWriter.h"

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
WriteUInt16( CORE::CBinaryWireWriter& writer, UInt16 value )
{GUCEF_TRACE;

    writer.WriteUInt8( static_cast< UInt8 >( value & 0xFF ) );
    writer.WriteUInt8( static_cast< UInt8 >( value >> 8 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationChunkWriter::CAnimationChunkWriter( void )
    : m_chunks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationChunkWriter::MakeFourCC( const char* four )
{GUCEF_TRACE;

    const UInt8* c = reinterpret_cast< const UInt8* >( four );
    return static_cast< UInt32 >( c[ 0 ] ) | ( static_cast< UInt32 >( c[ 1 ] ) << 8 ) |
           ( static_cast< UInt32 >( c[ 2 ] ) << 16 ) | ( static_cast< UInt32 >( c[ 3 ] ) << 24 );
}

/*-------------------------------------------------------------------------*/

void
CAnimationChunkWriter::AddChunk( UInt32 fourCC, UInt32 flags, const void* data, UInt32 size )
{GUCEF_TRACE;

    m_chunks.push_back( SChunk() );
    SChunk& chunk = m_chunks.back();
    chunk.fourCC = fourCC;
    chunk.flags = flags;
    if ( size > 0 && GUCEF_NULL != data )
        chunk.data.CopyFrom( size, data );
}

/*-------------------------------------------------------------------------*/

void
CAnimationChunkWriter::Clear( void )
{GUCEF_TRACE;

    m_chunks.clear();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationChunkWriter::Write( const char* magic, UInt16 versionMajor, UInt16 versionMinor, UInt32 fileFlags, CORE::CDynamicBuffer& out ) const
{GUCEF_TRACE;

    const UInt32 chunkCount = static_cast< UInt32 >( m_chunks.size() );
    const UInt64 tableEnd = HeaderSize + static_cast< UInt64 >( chunkCount ) * ChunkEntrySize;

    // the layout first: the file size is part of the header
    GUCEF::vector< UInt64 > offsets;
    UInt64 end = tableEnd;
    for ( UInt32 i=0; i<chunkCount; ++i )
    {
        end = ( end + ChunkAlignment - 1 ) & ~static_cast< UInt64 >( ChunkAlignment - 1 );
        offsets.push_back( end );
        end += m_chunks[ i ].data.GetDataSize();
    }
    if ( end > 0x7FFFFFFFU )
        return false;

    out.Clear( true );
    CORE::CBinaryWireWriter writer( out );
    writer.WriteBytes( magic, MagicSize );
    WriteUInt16( writer, versionMajor );
    WriteUInt16( writer, versionMinor );
    writer.WriteFixed32( fileFlags );
    writer.WriteFixed32( chunkCount );
    writer.WriteFixed32( 0 );                       // the header CRC, patched below
    writer.WriteFixed64( end );
    for ( UInt32 i=0; i<chunkCount; ++i )
    {
        const SChunk& chunk = m_chunks[ i ];
        const UInt32 size = chunk.data.GetDataSize();
        writer.WriteFixed32( chunk.fourCC );
        writer.WriteFixed32( chunk.flags );
        writer.WriteFixed64( offsets[ i ] );
        writer.WriteFixed32( size );
        writer.WriteFixed32( VFS::CVfsBlockCache::Checksum( chunk.data.GetConstBufferPtr(), size ) );
    }
    if ( writer.HasFailed() )
        return false;

    const UInt32 headerCrc = VFS::CVfsBlockCache::Checksum( out.GetConstBufferPtr(), static_cast< UInt32 >( tableEnd ) );
    writer.SetOffset( HeaderCrcOffset );
    writer.WriteFixed32( headerCrc );

    writer.SetOffset( static_cast< UInt32 >( tableEnd ) );
    for ( UInt32 i=0; i<chunkCount; ++i )
    {
        while ( writer.GetOffset() < offsets[ i ] && !writer.HasFailed() )
            writer.WriteUInt8( 0 );
        writer.WriteBytes( m_chunks[ i ].data.GetConstBufferPtr(), m_chunks[ i ].data.GetDataSize() );
    }
    return !writer.HasFailed();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
