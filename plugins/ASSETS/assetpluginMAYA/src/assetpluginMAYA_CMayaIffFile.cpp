/*
 *  assetpluginMAYA: CMayaIffFile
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

#include "assetpluginMAYA_CMayaIffFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 MaxChunks = 100000000;
static const UInt32 MaxDepth = 32;

static UInt32
GetFormWordSize( const UInt8* tag )
{
    if ( 0 == memcmp( tag, "FOR4", 4 ) || 0 == memcmp( tag, "LIS4", 4 ) || 0 == memcmp( tag, "CAT4", 4 ) )
        return 4;
    if ( 0 == memcmp( tag, "FOR8", 4 ) || 0 == memcmp( tag, "LIS8", 4 ) || 0 == memcmp( tag, "CAT8", 4 ) )
        return 8;
    return 0;
}

}

/*-------------------------------------------------------------------------*/

CMayaIffFile::CMayaIffFile( void )
    : m_data( GUCEF_NULL )
    , m_size( 0 )
    , m_chunks()
    , m_formType()
    , m_wordSize( 4 )
    , m_truncated( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaIffFile::~CMayaIffFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32 CMayaIffFile::GetChunkCount( void ) const {GUCEF_TRACE; return (UInt32) m_chunks.size(); }
const CMayaIffChunk& CMayaIffFile::GetChunk( UInt32 index ) const {GUCEF_TRACE; return m_chunks[ index ]; }
const UInt8* CMayaIffFile::GetChunkData( UInt32 index ) const {GUCEF_TRACE; return m_data + m_chunks[ index ].GetDataOffset(); }
const CORE::CString& CMayaIffFile::GetFormType( void ) const {GUCEF_TRACE; return m_formType; }
UInt32 CMayaIffFile::GetWordSize( void ) const {GUCEF_TRACE; return m_wordSize; }
bool CMayaIffFile::IsTruncated( void ) const {GUCEF_TRACE; return m_truncated; }

/*-------------------------------------------------------------------------*/

UInt16
CMayaIffFile::ReadUInt16( const UInt8* bytes )
{GUCEF_TRACE;

    return (UInt16) ( ( (UInt16) bytes[ 0 ] << 8 ) | bytes[ 1 ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CMayaIffFile::ReadUInt32( const UInt8* bytes )
{GUCEF_TRACE;

    return ( (UInt32) bytes[ 0 ] << 24 ) | ( (UInt32) bytes[ 1 ] << 16 ) | ( (UInt32) bytes[ 2 ] << 8 ) | bytes[ 3 ];
}

/*-------------------------------------------------------------------------*/

UInt64
CMayaIffFile::ReadUInt64( const UInt8* bytes )
{GUCEF_TRACE;

    return ( (UInt64) ReadUInt32( bytes ) << 32 ) | ReadUInt32( bytes + 4 );
}

/*-------------------------------------------------------------------------*/

Float32
CMayaIffFile::ReadFloat32( const UInt8* bytes )
{GUCEF_TRACE;

    const UInt32 bits = ReadUInt32( bytes );
    Float32 value = 0.0f;
    memcpy( &value, &bits, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaIffFile::ReadFloat64( const UInt8* bytes )
{GUCEF_TRACE;

    const UInt64 bits = ReadUInt64( bytes );
    Float64 value = 0.0;
    memcpy( &value, &bits, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

bool
CMayaIffFile::Parse( const UInt8* data, UInt64 size, CORE::CString& error )
{GUCEF_TRACE;

    m_data = data;
    m_size = size;
    m_chunks.clear();
    m_formType.Clear();
    m_truncated = false;
    if ( GUCEF_NULL == data || size < 12 || 0 == GetFormWordSize( data ) )
    {
        error = "The file does not start with an IFF form (FOR4 or FOR8)";
        return false;
    }
    m_wordSize = GetFormWordSize( data );
    ParseChildren( 0, size, -1, m_wordSize, 0 );
    if ( m_chunks.empty() || !m_chunks[ 0 ].IsForm() )
    {
        error = "The IFF form at the start of the file is cut off before its type";
        return false;
    }
    m_formType = m_chunks[ 0 ].GetFormType();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMayaIffFile::ParseChildren( UInt64 start, UInt64 end, Int32 parent, UInt32 wordSize, UInt32 depth )
{GUCEF_TRACE;

    UInt64 position = start;
    while ( m_chunks.size() < MaxChunks )
    {
        // the tag and the size, with four bytes of padding between them for the eight byte words
        const UInt32 formWord = position + 4 <= end ? GetFormWordSize( m_data + position ) : 0;
        const UInt32 word = formWord > 0 ? formWord : wordSize;
        const UInt64 headerSize = 4 + ( 8 == word ? 4 : 0 ) + word;
        if ( position + headerSize > end )
        {
            if ( position < end )
                m_truncated = true;
            return;
        }
        const UInt8* header = m_data + position;
        UInt64 dataSize = 4 == word ? ReadUInt32( header + 4 ) : ReadUInt64( header + 8 );
        const UInt64 dataStart = position + headerSize;
        if ( dataSize > end - dataStart )
        {
            dataSize = end - dataStart;
            m_truncated = true;
        }
        const UInt32 tag = CMayaIffChunk::MakeCode( (const char*) header );
        if ( formWord > 0 )
        {
            // the type of a form is four bytes whatever the word size, the children follow it
            if ( dataSize < 4 )
            {
                m_truncated = true;
                return;
            }
            const UInt32 formType = CMayaIffChunk::MakeCode( (const char*) ( m_data + dataStart ) );
            const Int32 index = (Int32) m_chunks.size();
            m_chunks.push_back( CMayaIffChunk( tag, formType, true, parent, dataStart + 4, dataSize - 4 ) );
            if ( depth < MaxDepth )
                ParseChildren( dataStart + 4, dataStart + dataSize, index, word, depth + 1 );
            // the size of a form holds the padding of its children
            position = dataStart + dataSize;
        }
        else
        {
            m_chunks.push_back( CMayaIffChunk( tag, 0, false, parent, dataStart, dataSize ) );
            // the data of a chunk is padded to the alignment
            position = dataStart + ( dataSize + word - 1 ) / word * word;
        }
        if ( position >= end )
            return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
