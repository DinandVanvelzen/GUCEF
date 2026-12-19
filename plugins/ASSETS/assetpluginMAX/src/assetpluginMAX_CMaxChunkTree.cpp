/*
 *  assetpluginMAX: the chunk tree of a stream of a 3ds Max file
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

#include <string.h>

#ifndef GUCEF_CORE_CUTF16STRING_H
#include "gucefCORE_CUtf16String.h"
#define GUCEF_CORE_CUTF16STRING_H
#endif /* GUCEF_CORE_CUTF16STRING_H ? */

#include "assetpluginMAX_CMaxChunkTree.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt64 ShortHeaderSize = 6;
static const UInt64 LongHeaderSize = 14;

static UInt32
LoadUInt32( const UInt8* p )
{
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

static UInt64
LoadUInt64( const UInt8* p )
{
    return (UInt64) LoadUInt32( p ) | ( (UInt64) LoadUInt32( p + 4 ) << 32 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaxChunkTree::CMaxChunkTree( void )
    : m_data( GUCEF_NULL )
    , m_size( 0 )
    , m_chunks()
    , m_roots()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaxChunkTree::Clear( void )
{GUCEF_TRACE;

    m_data = GUCEF_NULL;
    m_size = 0;
    m_chunks.clear();
    m_roots.clear();
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::Parse( const CORE::CDynamicBuffer& stream, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    m_data = static_cast< const UInt8* >( stream.GetConstBufferPtr() );
    m_size = stream.GetDataSize();
    if ( GUCEF_NULL == m_data )
        m_size = 0;

    // the containers still being read: where they end and the chunk that is the container, -1 for the stream itself
    GUCEF::vector< UInt64 > ends;
    GUCEF::vector< Int32 > owners;
    ends.push_back( m_size );
    owners.push_back( -1 );
    UInt64 position = 0;

    while ( !ends.empty() )
    {
        const UInt64 end = ends.back();
        if ( position + ShortHeaderSize > end )
        {
            // nothing, or less than a header, is left in this container; trailing bytes after the last chunk of the stream are padding
            if ( position != end && owners.back() >= 0 )
            {
                error = "the container chunk at offset " + CORE::UInt64ToString( m_chunks[ (size_t) owners.back() ].GetDataOffset() ) + " ends inside a chunk header";
                Clear();
                return false;
            }
            ends.pop_back();
            owners.pop_back();
            continue;
        }

        const UInt16 id = (UInt16) ( m_data[ position ] | ( m_data[ position + 1 ] << 8 ) );
        UInt64 size = LoadUInt32( m_data + position + 2 );
        UInt64 headerSize = ShortHeaderSize;
        bool isContainer = false;
        if ( 0 == size )
        {
            if ( position + LongHeaderSize > end )
            {
                error = "the chunk 0x" + CORE::UInt64ToLowerHexString( id, 4 ) + " at offset " + CORE::UInt64ToString( position ) + " has a header that is cut off";
                Clear();
                return false;
            }
            size = LoadUInt64( m_data + position + ShortHeaderSize );
            headerSize = LongHeaderSize;
            isContainer = 0 != ( size >> 63 );
            size &= ~( (UInt64) 1 << 63 );
        }
        else
        {
            isContainer = 0 != ( size >> 31 );
            size &= 0x7FFFFFFFULL;
        }

        if ( size < headerSize || size > end - position )
        {
            error = "the chunk 0x" + CORE::UInt64ToLowerHexString( id, 4 ) + " at offset " + CORE::UInt64ToString( position ) + " has the size " + CORE::UInt64ToString( size ) + ", which does not fit in its container";
            Clear();
            return false;
        }
        if ( m_chunks.size() >= 0x7FFFFFFFULL )
        {
            error = "the stream has more chunks than can be indexed";
            Clear();
            return false;
        }

        const UInt32 index = (UInt32) m_chunks.size();
        m_chunks.push_back( CMaxChunk( id, isContainer, position + headerSize, size - headerSize, owners.back() ) );
        if ( owners.back() < 0 )
            m_roots.push_back( index );
        else
            m_chunks[ (size_t) owners.back() ].AddChild( index );

        if ( isContainer )
        {
            ends.push_back( position + size );
            owners.push_back( (Int32) index );
            position += headerSize;
        }
        else
        {
            position += size;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxChunkTree::GetChunkCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_chunks.size();
}

/*-------------------------------------------------------------------------*/

const CMaxChunk&
CMaxChunkTree::GetChunk( UInt32 index ) const
{GUCEF_TRACE;

    return m_chunks[ index ];
}

/*-------------------------------------------------------------------------*/

const CMaxChunkTree::TChunkIndexVector&
CMaxChunkTree::GetRoots( void ) const
{GUCEF_TRACE;

    return m_roots;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxChunkTree::FindChild( UInt32 container, UInt16 id ) const
{GUCEF_TRACE;

    if ( container >= m_chunks.size() )
        return -1;
    const CMaxChunk::TChunkIndexVector& children = m_chunks[ container ].GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
        if ( m_chunks[ children[ i ] ].GetId() == id )
            return (Int32) children[ i ];
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CMaxChunkTree::FindChildren( UInt32 container, UInt16 id, TChunkIndexVector& chunks ) const
{GUCEF_TRACE;

    if ( container >= m_chunks.size() )
        return;
    const CMaxChunk::TChunkIndexVector& children = m_chunks[ container ].GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
        if ( m_chunks[ children[ i ] ].GetId() == id )
            chunks.push_back( children[ i ] );
}

/*-------------------------------------------------------------------------*/

Int32
CMaxChunkTree::FindDescendant( UInt32 container, UInt16 id ) const
{GUCEF_TRACE;

    if ( container >= m_chunks.size() )
        return -1;
    // the chunks of a container are consecutive and in order: a chunk is below the container when the container is an ancestor
    for ( UInt32 c=container+1; c<m_chunks.size(); ++c )
    {
        // walk up until the container or the top is reached
        Int32 parent = m_chunks[ c ].GetParent();
        bool below = false;
        while ( parent >= 0 )
        {
            if ( (UInt32) parent == container )
            {
                below = true;
                break;
            }
            parent = m_chunks[ (size_t) parent ].GetParent();
        }
        if ( !below )
        {
            // chunks are numbered in stream order: the first chunk that is not below the container ends its subtree
            break;
        }
        if ( m_chunks[ c ].GetId() == id )
            return (Int32) c;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CMaxChunkTree::GetData( UInt32 chunk ) const
{GUCEF_TRACE;

    if ( chunk >= m_chunks.size() )
        return GUCEF_NULL;
    return m_data + m_chunks[ chunk ].GetDataOffset();
}

/*-------------------------------------------------------------------------*/

UInt64
CMaxChunkTree::GetDataSize( UInt32 chunk ) const
{GUCEF_TRACE;

    return chunk < m_chunks.size() ? m_chunks[ chunk ].GetDataSize() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadUInt16( UInt32 chunk, UInt64 offset, UInt16& value ) const
{GUCEF_TRACE;

    if ( chunk >= m_chunks.size() || offset + 2 > m_chunks[ chunk ].GetDataSize() )
        return false;
    const UInt8* p = m_data + m_chunks[ chunk ].GetDataOffset() + offset;
    value = (UInt16) ( p[ 0 ] | ( p[ 1 ] << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadUInt32( UInt32 chunk, UInt64 offset, UInt32& value ) const
{GUCEF_TRACE;

    if ( chunk >= m_chunks.size() || offset + 4 > m_chunks[ chunk ].GetDataSize() )
        return false;
    value = LoadUInt32( m_data + m_chunks[ chunk ].GetDataOffset() + offset );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadInt32( UInt32 chunk, UInt64 offset, Int32& value ) const
{GUCEF_TRACE;

    UInt32 raw = 0;
    if ( !ReadUInt32( chunk, offset, raw ) )
        return false;
    value = (Int32) raw;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadFloat32( UInt32 chunk, UInt64 offset, Float32& value ) const
{GUCEF_TRACE;

    UInt32 raw = 0;
    if ( !ReadUInt32( chunk, offset, raw ) )
        return false;
    memcpy( &value, &raw, sizeof( value ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadFloat32s( UInt32 chunk, UInt64 offset, UInt32 count, Float32* values ) const
{GUCEF_TRACE;

    if ( chunk >= m_chunks.size() || offset + (UInt64) count * 4 > m_chunks[ chunk ].GetDataSize() )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        ReadFloat32( chunk, offset + (UInt64) i * 4, values[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaxChunkTree::ReadUtf16String( UInt32 chunk ) const
{GUCEF_TRACE;

    CORE::CString text;
    ReadUtf16Units( chunk, 0, (UInt32) ( GetDataSize( chunk ) / 2 ), text );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunkTree::ReadUtf16Units( UInt32 chunk, UInt64 offset, UInt32 characters, CORE::CString& text ) const
{GUCEF_TRACE;

    text.Clear();
    if ( chunk >= m_chunks.size() || offset + (UInt64) characters * 2 > m_chunks[ chunk ].GetDataSize() )
        return false;

    // up to the first NUL unit
    GUCEF::vector< UInt16 > units;
    for ( UInt32 i=0; i<characters; ++i )
    {
        UInt16 unit = 0;
        ReadUInt16( chunk, offset + (UInt64) i * 2, unit );
        if ( 0 == unit )
            break;
        units.push_back( unit );
    }
    if ( units.empty() )
        return true;
    const CORE::CUtf16String utf16( &units[ 0 ], (UInt32) units.size(), false );
    text = CORE::CString( utf16.STL_String().c_str() );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
