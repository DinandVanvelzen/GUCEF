/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "vfspluginGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackEntryIOAccess::CGupPackEntryIOAccess( const TGupPackReaderPtr& reader, UInt32 entryIndex )
    : CORE::CROIOAccess()
    , m_reader( reader )
    , m_entryIndex( entryIndex )
    , m_pos( 0 )
    , m_blockHint( 0 )
    , m_lastReadBlock( 0xFFFFFFFFu )
    , m_streamData( true )
    , m_streamDecoded( false )
    , m_streamFailed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackEntryIOAccess::~CGupPackEntryIOAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGupPackEntryIOAccess::Open( void )
{GUCEF_TRACE;

    m_pos = 0;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntryIOAccess::Close( void )
{GUCEF_TRACE;

    m_pos = 0;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryIOAccess::Opened( void ) const
{GUCEF_TRACE;

    return !m_reader.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryIOAccess::IsValid( void )
{GUCEF_TRACE;

    return !m_reader.IsNULL() && m_entryIndex < m_reader->GetIndex().GetEntryCount();
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackEntryIOAccess::GetSize( void ) const
{GUCEF_TRACE;

    if ( m_reader.IsNULL() || m_entryIndex >= m_reader->GetIndex().GetEntryCount() )
        return 0;
    return m_reader->GetIndex().GetEntry( m_entryIndex ).size;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackEntryIOAccess::Tell( void ) const
{GUCEF_TRACE;

    return m_pos;
}

/*-------------------------------------------------------------------------*/

Int32
CGupPackEntryIOAccess::Seek( Int64 offset, Int32 origin )
{GUCEF_TRACE;

    const Int64 size = (Int64) GetSize();
    Int64 target = 0;
    switch ( origin )
    {
        case SEEK_SET: target = offset; break;
        case SEEK_CUR: target = (Int64) m_pos + offset; break;
        case SEEK_END: target = size + offset; break;
        default: return -1;
    }
    if ( target < 0 || target > size )
        return -1;
    m_pos = (UInt64) target;
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackEntryIOAccess::Setpos( UInt64 position )
{GUCEF_TRACE;

    if ( position > GetSize() )
        return 1;
    m_pos = position;
    return 0;
}

/*-------------------------------------------------------------------------*/

char
CGupPackEntryIOAccess::GetChar( void )
{GUCEF_TRACE;

    char c = 0;
    if ( 1 != Read( &c, 1, 1 ) )
        return 0;
    return c;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryIOAccess::Eof( void ) const
{GUCEF_TRACE;

    return m_pos >= GetSize();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGupPackEntryIOAccess::Clone( void ) const
{GUCEF_TRACE;

    CGupPackEntryIOAccess* clone = GUCEF_NEW CGupPackEntryIOAccess( m_reader, m_entryIndex );
    clone->m_pos = m_pos;
    return clone;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackEntryIOAccess::Read( void* dest, UInt32 esize, UInt32 elements )
{GUCEF_TRACE;

    if ( esize == 0 || elements == 0 || !IsValid() )
        return 0;
    const UInt64 size = GetSize();
    if ( m_pos >= size )
        return 0;

    UInt64 want = (UInt64) esize * elements;
    if ( want > size - m_pos )
        want = size - m_pos;
    if ( want > 0x40000000u )
        want = 0x40000000u;
    want -= want % esize;
    if ( want == 0 )
        return 0;

    const UInt32 got = ReadBytesAt( m_pos, dest, (UInt32) want );
    m_pos += got;
    return got / esize;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryIOAccess::EnsureStreamDecoded( const SGupPackEntry& entry )
{GUCEF_TRACE;

    if ( m_streamDecoded )
        return true;
    if ( m_streamFailed )
        return false;
    m_streamFailed = true;

    const CGupPackIndex& index = m_reader->GetIndex();
    const CGupPackCodecDescriptor* descriptor = index.GetCodecDescriptorPtr( entry.codecIdx );
    if ( GUCEF_NULL == descriptor )
        return false;
    CGupPackDecoder decoder;
    if ( !decoder.Init( *descriptor ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackEntryIOAccess: " + decoder.GetError() );
        return false;
    }

    m_streamData.Clear( false );
    CORE::CDynamicBuffer piece( true );
    const UInt32 window = entry.blockCount > 1 ? m_reader->GetPrefetchWindow() : 0;
    for ( UInt32 b = 0; b < entry.blockCount; ++b )
    {
        const UInt32 blockIndex = entry.firstBlock + b;
        const SGupPackBlock& block = index.GetBlock( blockIndex );

        // the blocks that follow are made ready while this one is decoded
        if ( window > 0 && b + 1 < entry.blockCount )
            CGupPackReader::PrefetchBlocks( m_reader, blockIndex + 1, b + 1 + window <= entry.blockCount ? window : entry.blockCount - b - 1 );
        piece.SetBufferSize( block.plainSize );
        piece.SetDataSize( block.plainSize );
        if ( !m_reader->ReadRaw( blockIndex, 0, piece.GetBufferPtr(), block.plainSize ) )
            return false;
        if ( !decoder.Feed( piece.GetConstBufferPtr(), block.plainSize, b == 0, b + 1 == entry.blockCount, entry.size, m_streamData ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackEntryIOAccess: " + decoder.GetError() );
            return false;
        }
    }
    if ( m_streamData.GetDataSize() != entry.size )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackEntryIOAccess: A stream compressed entry decoded to another size than the pack declares" );
        return false;
    }
    m_streamDecoded = true;
    m_streamFailed = false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackEntryIOAccess::ReadFromBlocks( const SGupPackEntry& entry, UInt64 position, UInt8* dest, UInt32 size )
{GUCEF_TRACE;

    const CGupPackIndex& index = m_reader->GetIndex();
    const UInt64 entryStart = index.GetBlockPlainStart( entry.firstBlock );
    UInt32 done = 0;

    while ( done < size )
    {
        const UInt64 at = position + done;

        // the block that holds this position: a sequential reader is served by the hint, others by a binary search
        UInt32 b = m_blockHint < entry.blockCount ? m_blockHint : 0;
        const bool hintHolds = at >= index.GetBlockPlainStart( entry.firstBlock + b ) - entryStart &&
                               at < index.GetBlockPlainStart( entry.firstBlock + b + 1 ) - entryStart;
        if ( !hintHolds )
        {
            UInt32 lo = 0, hi = entry.blockCount;
            while ( lo + 1 < hi )
            {
                const UInt32 mid = lo + ( hi - lo ) / 2;
                if ( index.GetBlockPlainStart( entry.firstBlock + mid ) - entryStart <= at )
                    lo = mid;
                else
                    hi = mid;
            }
            b = lo;
        }
        m_blockHint = b;

        const UInt32 blockIndex = entry.firstBlock + b;
        const SGupPackBlock& block = index.GetBlock( blockIndex );
        const UInt64 blockStart = index.GetBlockPlainStart( blockIndex ) - entryStart;

        // a reader that goes through the blocks in order gets the ones that follow made ready by the workers
        if ( b + 1 < entry.blockCount && ( b == 0 || b == m_lastReadBlock + 1 ) )
        {
            const UInt32 window = m_reader->GetPrefetchWindow();
            if ( window > 0 )
                CGupPackReader::PrefetchBlocks( m_reader, blockIndex + 1, b + 1 + window <= entry.blockCount ? window : entry.blockCount - b - 1 );
        }
        m_lastReadBlock = b;
        const UInt32 inBlock = (UInt32) ( at - blockStart );
        UInt32 n = block.plainSize - inBlock;
        if ( n > size - done )
            n = size - done;

        if ( block.codecIdx == CGupPackFormat::NoIndex16 )
        {
            if ( !m_reader->ReadRaw( blockIndex, inBlock, dest + done, n ) )
                break;
        }
        else
        {
            CGupPackReader::TBufferPtr plain = m_reader->GetBlock( blockIndex );
            if ( plain.IsNULL() || plain->GetDataSize() < inBlock + n )
                break;
            memcpy( dest + done, static_cast< const UInt8* >( plain->GetConstBufferPtr() ) + inBlock, n );
        }
        done += n;
    }
    return done;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackEntryIOAccess::ReadBytesAt( UInt64 position, void* dest, UInt32 size )
{GUCEF_TRACE;

    const CGupPackIndex& index = m_reader->GetIndex();
    const SGupPackEntry& entry = index.GetEntry( m_entryIndex );
    UInt8* out = static_cast< UInt8* >( dest );

    if ( entry.blockCount == 0 )
        return 0;

    if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagStreamCompressed ) )
    {
        if ( !EnsureStreamDecoded( entry ) )
            return 0;
        memcpy( out, static_cast< const UInt8* >( m_streamData.GetConstBufferPtr() ) + position, size );
        return size;
    }

    // an entry in a solid block is a range of that block
    if ( 0 != ( index.GetBlock( entry.firstBlock ).flags & CGupPackFormat::BlockFlagSolid ) )
    {
        const SGupPackBlock& block = index.GetBlock( entry.firstBlock );
        const UInt32 offset = entry.offsetInFirstBlock + (UInt32) position;
        if ( block.codecIdx == CGupPackFormat::NoIndex16 )
            return m_reader->ReadRaw( entry.firstBlock, offset, out, size ) ? size : 0;
        CGupPackReader::TBufferPtr plain = m_reader->GetBlock( entry.firstBlock );
        if ( plain.IsNULL() || plain->GetDataSize() < offset + size )
            return 0;
        memcpy( out, static_cast< const UInt8* >( plain->GetConstBufferPtr() ) + offset, size );
        return size;
    }

    return ReadFromBlocks( entry, position, out, size );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
