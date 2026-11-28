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

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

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

const UInt32 CGupPackFormat::SectionTypeLocalState = 0x80000001u;

/*-------------------------------------------------------------------------*/

UInt64
CGupPackFormat::Bit( UInt32 bit )
{GUCEF_TRACE;

    return ( (UInt64) 1 ) << ( bit % 64 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackFormat::IsBitSet( const UInt64* words, UInt32 wordCount, UInt32 bit )
{GUCEF_TRACE;

    const UInt32 word = bit / 64;
    if ( word >= wordCount )
        return false;
    return 0 != ( words[ word ] & Bit( bit ) );
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackFormat::ReadU16( const UInt8* p )
{GUCEF_TRACE;

    return (UInt16) ( (UInt16) p[ 0 ] | ( (UInt16) p[ 1 ] << 8 ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackFormat::ReadU32( const UInt8* p )
{GUCEF_TRACE;

    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackFormat::ReadU64( const UInt8* p )
{GUCEF_TRACE;

    return (UInt64) ReadU32( p ) | ( (UInt64) ReadU32( p + 4 ) << 32 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::WriteU16( UInt8* p, UInt16 v )
{GUCEF_TRACE;

    p[ 0 ] = (UInt8) ( v & 0xFF );
    p[ 1 ] = (UInt8) ( ( v >> 8 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::WriteU32( UInt8* p, UInt32 v )
{GUCEF_TRACE;

    p[ 0 ] = (UInt8) ( v & 0xFF );
    p[ 1 ] = (UInt8) ( ( v >> 8 ) & 0xFF );
    p[ 2 ] = (UInt8) ( ( v >> 16 ) & 0xFF );
    p[ 3 ] = (UInt8) ( ( v >> 24 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::WriteU64( UInt8* p, UInt64 v )
{GUCEF_TRACE;

    WriteU32( p, (UInt32) ( v & 0xFFFFFFFFu ) );
    WriteU32( p + 4, (UInt32) ( v >> 32 ) );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutU8( CORE::CDynamicBuffer& buffer, UInt8 v )
{GUCEF_TRACE;

    buffer.Append( &v, 1 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutU16( CORE::CDynamicBuffer& buffer, UInt16 v )
{GUCEF_TRACE;

    UInt8 bytes[ 2 ];
    WriteU16( bytes, v );
    buffer.Append( bytes, 2 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutU32( CORE::CDynamicBuffer& buffer, UInt32 v )
{GUCEF_TRACE;

    UInt8 bytes[ 4 ];
    WriteU32( bytes, v );
    buffer.Append( bytes, 4 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutU64( CORE::CDynamicBuffer& buffer, UInt64 v )
{GUCEF_TRACE;

    UInt8 bytes[ 8 ];
    WriteU64( bytes, v );
    buffer.Append( bytes, 8 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutBytes( CORE::CDynamicBuffer& buffer, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( size > 0 )
        buffer.Append( data, size );
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::PutZeros( CORE::CDynamicBuffer& buffer, UInt32 size )
{GUCEF_TRACE;

    UInt8 zeros[ 64 ];
    memset( zeros, 0, sizeof( zeros ) );
    while ( size > 0 )
    {
        const UInt32 chunk = size > sizeof( zeros ) ? (UInt32) sizeof( zeros ) : size;
        buffer.Append( zeros, chunk );
        size -= chunk;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackFormat::Crc32( const void* data, UInt32 size )
{GUCEF_TRACE;

    // bitwise on purpose: the CRC only covers headers, and a table needs a thread safe initialisation
    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt32 crc = 0xFFFFFFFFu;
    for ( UInt32 i = 0; i < size; ++i )
    {
        crc ^= bytes[ i ];
        for ( int bit = 0; bit < 8; ++bit )
            crc = ( crc & 1 ) ? ( crc >> 1 ) ^ 0xEDB88320u : ( crc >> 1 );
    }
    return crc ^ 0xFFFFFFFFu;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackFormat::Fnv1a64( const void* data, UInt32 size, UInt64 basis )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt64 hash = basis;
    for ( UInt32 i = 0; i < size; ++i )
    {
        hash ^= bytes[ i ];
        hash *= (UInt64) 0x100000001b3ULL;
    }
    return hash;
}

/*-------------------------------------------------------------------------*/

void
CGupPackFormat::MakeOpenPathTag( const CORE::CString& canonicalPath, const UInt8* packId16, UInt8* tag16 )
{GUCEF_TRACE;

    const UInt64 basis = (UInt64) 0xcbf29ce484222325ULL ^ ReadU64( packId16 );
    const UInt64 hash = Fnv1a64( canonicalPath.C_String(), CGupPackFormat::ByteLength( canonicalPath ), basis );
    memset( tag16, 0, 16 );
    WriteU64( tag16, hash );
}

/*-------------------------------------------------------------------------*/

static bool
IsReservedSegmentName( const char* segment, UInt32 length )
{GUCEF_TRACE;

    // the part up to the first dot, in ASCII upper case
    UInt32 baseLength = 0;
    while ( baseLength < length && segment[ baseLength ] != '.' )
        ++baseLength;
    if ( baseLength == 0 || baseLength > 8 )
        return false;

    char base[ 9 ];
    for ( UInt32 i = 0; i < baseLength; ++i )
    {
        char c = segment[ i ];
        if ( c >= 'a' && c <= 'z' )
            c = (char) ( c - 'a' + 'A' );
        base[ i ] = c;
    }
    base[ baseLength ] = '\0';

    static const char* names[] = { "CON", "PRN", "AUX", "NUL", "CONIN$", "CONOUT$", GUCEF_NULL };
    for ( int i = 0; names[ i ] != GUCEF_NULL; ++i )
        if ( 0 == strcmp( base, names[ i ] ) )
            return true;

    // COM1 to COM9 and LPT1 to LPT9, also with the superscript digits 1, 2 and 3 (UTF-8 C2 B9, C2 B2, C2 B3)
    if ( baseLength == 4 && ( 0 == strncmp( base, "COM", 3 ) || 0 == strncmp( base, "LPT", 3 ) ) && base[ 3 ] >= '1' && base[ 3 ] <= '9' )
        return true;
    if ( baseLength == 5 && ( 0 == strncmp( base, "COM", 3 ) || 0 == strncmp( base, "LPT", 3 ) ) )
    {
        const UInt8 b3 = (UInt8) base[ 3 ];
        const UInt8 b4 = (UInt8) base[ 4 ];
        if ( b3 == 0xC2 && ( b4 == 0xB9 || b4 == 0xB2 || b4 == 0xB3 ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
IsWellFormedUtf8( const UInt8* s, UInt32 length )
{GUCEF_TRACE;

    UInt32 i = 0;
    while ( i < length )
    {
        const UInt8 c = s[ i ];
        UInt32 extra = 0;
        UInt32 minValue = 0;
        UInt32 value = 0;
        if ( c < 0x80 ) { ++i; continue; }
        else if ( ( c & 0xE0 ) == 0xC0 ) { extra = 1; minValue = 0x80; value = c & 0x1F; }
        else if ( ( c & 0xF0 ) == 0xE0 ) { extra = 2; minValue = 0x800; value = c & 0x0F; }
        else if ( ( c & 0xF8 ) == 0xF0 ) { extra = 3; minValue = 0x10000; value = c & 0x07; }
        else return false;
        if ( i + extra >= length )
            return false;
        for ( UInt32 k = 1; k <= extra; ++k )
        {
            if ( ( s[ i + k ] & 0xC0 ) != 0x80 )
                return false;
            value = ( value << 6 ) | ( s[ i + k ] & 0x3F );
        }
        if ( value < minValue || value > 0x10FFFF || ( value >= 0xD800 && value <= 0xDFFF ) )
            return false;
        i += extra + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

int
CGupPackFormat::NextTlv( const UInt8* data, UInt32 size, UInt32& pos, UInt16& type, UInt16& flags, const UInt8*& value, UInt32& length )
{GUCEF_TRACE;

    if ( pos == size )
        return 0;
    if ( size - pos < (UInt32) TlvHeaderSize )
        return -1;
    type = ReadU16( data + pos );
    flags = ReadU16( data + pos + 2 );
    length = ReadU32( data + pos + 4 );
    pos += TlvHeaderSize;
    if ( length > (UInt32) MaxTlvValueSize || length > size - pos )
        return -1;
    value = data + pos;
    pos += length;
    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackFormat::IsCanonicalPath( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( path );
    if ( length == 0 || length > MaxNameLength )
        return false;

    const char* s = path.C_String();
    if ( !IsWellFormedUtf8( reinterpret_cast< const UInt8* >( s ), length ) )
        return false;

    UInt32 segmentStart = 0;
    for ( UInt32 i = 0; i <= length; ++i )
    {
        const bool atEnd = ( i == length );
        const char c = atEnd ? '/' : s[ i ];
        if ( !atEnd )
        {
            const UInt8 u = (UInt8) c;
            if ( c == '\\' || c == ':' || u < 0x20 || u == 0x7F )
                return false;   // also covers a NUL byte inside the name
        }
        if ( c == '/' )
        {
            const UInt32 segmentLength = i - segmentStart;
            if ( segmentLength == 0 )
                return false;   // leading slash, trailing slash or an empty segment
            const char* segment = s + segmentStart;
            if ( ( segmentLength == 1 && segment[ 0 ] == '.' ) || ( segmentLength == 2 && segment[ 0 ] == '.' && segment[ 1 ] == '.' ) )
                return false;
            if ( segment[ segmentLength - 1 ] == '.' || segment[ segmentLength - 1 ] == ' ' )
                return false;
            if ( IsReservedSegmentName( segment, segmentLength ) )
                return false;
            segmentStart = i + 1;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackFormat::MakeCollisionKey( const CORE::CString& canonicalPath )
{GUCEF_TRACE;

    CORE::CString key( canonicalPath );
    char* s = key.C_String();
    const UInt32 length = CGupPackFormat::ByteLength( key );
    for ( UInt32 i = 0; i < length; ++i )
        if ( s[ i ] >= 'A' && s[ i ] <= 'Z' )
            s[ i ] = (char) ( s[ i ] - 'A' + 'a' );
    return key;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackFormat::ToCanonicalPath( const CORE::CString& vfsPath, CORE::CString& canonicalPath )
{GUCEF_TRACE;

    CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    if ( CGupPackFormat::ByteLength( path ) > 0 && path.C_String()[ 0 ] == '/' )
        path = path.CutChars( 1, true );
    if ( !IsCanonicalPath( path ) )
        return false;
    canonicalPath = path;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackFormat::ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = text.ByteSize();
    return size > 0 ? size - 1 : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackFormat::AlignUp( UInt64 value, UInt64 alignment )
{GUCEF_TRACE;

    if ( alignment == 0 )
        return value;
    return ( ( value + alignment - 1 ) / alignment ) * alignment;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
