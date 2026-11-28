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

#include <string.h>
#include <stdio.h>

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDECODER_H
#include "gucefGUPPACK_CGupPackDecoder.h"
#define GUCEF_GUPPACK_CGUPPACKDECODER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDECODER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCODECDESCRIPTOR_H
#include "gucefGUPPACK_CGupPackCodecDescriptor.h"
#define GUCEF_GUPPACK_CGUPPACKCODECDESCRIPTOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKCODECDESCRIPTOR_H ? */

#include "gucefGUPPACK_CGupPackDeltaContentAccess.h"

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

CGupPackDeltaContentAccess::CGupPackDeltaContentAccess( const TGupPackDeltaReaderPtr& delta, UInt32 entryIndex, const TGupPackReaderPtr& base )
    : CORE::CIOAccess()
    , m_delta( delta )
    , m_base( base )
    , m_source()
    , m_entryIndex( entryIndex )
    , m_refusal()
    , m_starts()
    , m_size( 0 )
    , m_pos( 0 )
    , m_whole( false )
    , m_content( true )
    , m_holdsContent( false )
    , m_loadedRef( 0 )
    , m_haveBlock( false )
    , m_block( true )
    , m_firstOffset( 0 )
{GUCEF_TRACE;

    Initialize( entryIndex );
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaContentAccess::CGupPackDeltaContentAccess( const TGupPackDeltaReaderPtr& delta, UInt32 entryIndex, const TGupPackBlockSourcePtr& source )
    : CORE::CIOAccess()
    , m_delta( delta )
    , m_base()
    , m_source( source )
    , m_entryIndex( entryIndex )
    , m_refusal()
    , m_starts()
    , m_size( 0 )
    , m_pos( 0 )
    , m_whole( false )
    , m_content( true )
    , m_holdsContent( false )
    , m_loadedRef( 0 )
    , m_haveBlock( false )
    , m_block( true )
    , m_firstOffset( 0 )
{GUCEF_TRACE;

    Initialize( entryIndex );
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaContentAccess::Initialize( UInt32 entryIndex )
{GUCEF_TRACE;

    if ( m_delta.IsNULL() || entryIndex >= m_delta->GetEntryCount() )
    {
        m_refusal = "There is no such instruction in the delta pack";
        return;
    }
    const CGupPackDeltaEntry& entry = m_delta->GetEntry( entryIndex );
    if ( entry.GetDirectory() || ( entry.GetOperation() != CGupPackDeltaFormat::OpAdd && entry.GetOperation() != CGupPackDeltaFormat::OpChange ) )
    {
        m_refusal = "The instruction does not give content";
        return;
    }

    // every block has to be one that the delta carries or one that the base pack can give
    UInt64 start = 0;
    m_firstOffset = entry.GetOffsetInFirstBlock();
    for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
    {
        const SGupPackDeltaBlockRef& ref = m_delta->GetBlockRef( entry.GetFirstBlockRef() + b );
        if ( 0 == ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) && !m_source.IsNULL() )
        {
            if ( !m_source->HasBlock( ref.blockId ) )
            {
                m_refusal = "A block that the delta refers to is not in the blocks below it";
                return;
            }
        }
        else if ( 0 == ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
        {
            if ( m_base.IsNULL() )
            {
                m_refusal = "The content is partly in the base pack and the base pack is not supplied";
                return;
            }
            if ( ref.index == CGupPackDeltaFormat::NoBlock || ref.index >= m_base->GetIndex().GetBlockCount() ||
                 0 != memcmp( m_base->GetIndex().GetBlock( ref.index ).blockId, ref.blockId, 32 ) )
            {
                m_refusal = "A block that the delta refers to is not in the base pack that was supplied";
                return;
            }
        }
        m_starts.push_back( start );
        start += ref.plainSize;
    }
    m_starts.push_back( start );
    m_size = entry.GetResultSize();
    if ( 0 != ( entry.GetResultEntryFlags() & CGupPackFormat::EntryFlagStreamCompressed ) )
        m_whole = true;
    else if ( (UInt64) m_firstOffset + m_size > start )
    {
        m_refusal = "The size of the entry does not fit its blocks";
        m_size = 0;
    }
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaContentAccess::~CGupPackDeltaContentAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::IsResolvable( void ) const
{GUCEF_TRACE;

    return m_refusal.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaContentAccess::GetRefusalReason( void ) const
{GUCEF_TRACE;

    return m_refusal;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::LoadBlock( UInt32 refIndex )
{GUCEF_TRACE;

    if ( m_haveBlock && m_loadedRef == refIndex )
        return true;
    const CGupPackDeltaEntry& entry = m_delta->GetEntry( m_entryIndex );
    const SGupPackDeltaBlockRef& ref = m_delta->GetBlockRef( entry.GetFirstBlockRef() + refIndex );
    m_haveBlock = false;
    if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
    {
        if ( !m_delta->ReadNewBlockPlain( ref.index, m_block ) )
            return false;
    }
    else if ( !m_source.IsNULL() )
    {
        if ( !m_source->ReadPlain( ref.blockId, m_block ) )
            return false;
    }
    else
    {
        CGupPackReader::TBufferPtr plain = m_base->GetBlock( ref.index );
        if ( plain.IsNULL() )
            return false;
        m_block.Clear( true );
        m_block.Append( plain->GetConstBufferPtr(), plain->GetDataSize() );
    }
    if ( m_block.GetDataSize() != ref.plainSize )
        return false;
    m_loadedRef = refIndex;
    m_haveBlock = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::LoadWhole( void )
{GUCEF_TRACE;

    // a stream compressed entry: the blocks are pieces of one compressed stream, which is decoded as a whole
    const CGupPackDeltaEntry& entry = m_delta->GetEntry( m_entryIndex );
    CORE::CDynamicBuffer stream( true );
    for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
    {
        if ( !LoadBlock( b ) )
            return false;
        stream.Append( m_block.GetConstBufferPtr(), m_block.GetDataSize() );
    }
    if ( entry.GetCodecIdx() == CGupPackFormat::NoIndex16 || m_size > 0xFFFFFFFFull )
        return false;
    CGupPackCodecDescriptor descriptor;
    CORE::CString type;
    CORE::CString::StringMap params;
    if ( !m_delta->GetCodec( entry.GetCodecIdx(), descriptor.family, descriptor.type, params ) )
        return false;
    for ( CORE::CString::StringMap::const_iterator i = params.begin(); i != params.end(); ++i )
        descriptor.params.Set( (*i).first, CORE::CVariant( (*i).second ) );
    descriptor.isValid = true;
    CORE::CString error;
    m_content.Clear( true );
    if ( !CGupPackDecoder::DecodeWhole( descriptor, stream.GetConstBufferPtr(), stream.GetDataSize(), (UInt32) m_size, m_content, error ) )
        return false;
    m_holdsContent = true;
    m_size = m_content.GetDataSize();
    m_firstOffset = 0;
    m_starts.clear();
    m_starts.push_back( 0 );
    m_starts.push_back( m_size );
    m_loadedRef = 0;
    m_haveBlock = false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaContentAccess::Read( void* dest, UInt32 esize, UInt32 elements )
{GUCEF_TRACE;

    if ( !IsResolvable() || esize == 0 )
        return 0;
    if ( m_whole && !m_holdsContent && !LoadWhole() )
    {
        m_refusal = "The stream compressed content cannot be decoded";
        return 0;
    }
    UInt64 want = (UInt64) esize * elements;
    if ( m_pos >= m_size )
        return 0;
    if ( want > m_size - m_pos )
        want = ( ( m_size - m_pos ) / esize ) * esize;
    UInt8* out = static_cast< UInt8* >( dest );
    UInt64 done = 0;
    if ( m_holdsContent )
    {
        memcpy( out, static_cast< const UInt8* >( m_content.GetConstBufferPtr() ) + m_pos, (size_t) want );
        done = want;
    }
    else
    {
        // the blocks that cover the range, from the one that holds the position
        const CGupPackDeltaEntry& entry = m_delta->GetEntry( m_entryIndex );
        while ( done < want )
        {
            const UInt64 at = m_pos + done + m_firstOffset;
            size_t ref = 0;
            while ( ref + 1 < m_starts.size() && m_starts[ ref + 1 ] <= at )
                ++ref;
            if ( ref >= entry.GetBlockRefCount() || !LoadBlock( (UInt32) ref ) )
            {
                m_refusal = "A block of the content cannot be read";
                break;
            }
            const UInt64 inBlock = at - m_starts[ ref ];
            UInt64 count = m_block.GetDataSize() - inBlock;
            if ( count > want - done )
                count = want - done;
            memcpy( out + done, static_cast< const UInt8* >( m_block.GetConstBufferPtr() ) + inBlock, (size_t) count );
            done += count;
        }
    }
    m_pos += done;
    return (UInt32) ( done / esize );
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaContentAccess::Open( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaContentAccess::Close( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::Opened( void ) const
{GUCEF_TRACE;

    return IsResolvable();
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaContentAccess::Tell( void ) const
{GUCEF_TRACE;

    return m_pos;
}

/*-------------------------------------------------------------------------*/

Int32
CGupPackDeltaContentAccess::Seek( Int64 offset, Int32 origin )
{GUCEF_TRACE;

    Int64 target = 0;
    switch ( origin )
    {
        case SEEK_SET: target = offset; break;
        case SEEK_CUR: target = (Int64) m_pos + offset; break;
        case SEEK_END: target = (Int64) m_size + offset; break;
        default: return -1;
    }
    if ( target < 0 || (UInt64) target > m_size )
        return -1;
    m_pos = (UInt64) target;
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaContentAccess::Setpos( UInt64 position )
{GUCEF_TRACE;

    if ( position > m_size )
        return 1;
    m_pos = position;
    return 0;
}

/*-------------------------------------------------------------------------*/

char
CGupPackDeltaContentAccess::GetChar( void )
{GUCEF_TRACE;

    char c = 0;
    if ( 1 != Read( &c, 1, 1 ) )
        return 0;
    return c;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::IsValid( void )
{GUCEF_TRACE;

    return IsResolvable();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::Eof( void ) const
{GUCEF_TRACE;

    return m_pos >= m_size;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::IsReadable( void ) const
{GUCEF_TRACE;

    return IsResolvable();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaContentAccess::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaContentAccess::Flush( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaContentAccess::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGupPackDeltaContentAccess::Clone( void ) const
{GUCEF_TRACE;

    if ( !m_source.IsNULL() )
        return GUCEF_NEW CGupPackDeltaContentAccess( m_delta, m_entryIndex, m_source );
    return GUCEF_NEW CGupPackDeltaContentAccess( m_delta, m_entryIndex, m_base );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
