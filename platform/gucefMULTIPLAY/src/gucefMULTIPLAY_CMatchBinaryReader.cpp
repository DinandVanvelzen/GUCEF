/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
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

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "gucefMULTIPLAY_CMatchBinaryReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsValidUtf8( const UInt8* p, UInt32 size )
{GUCEF_TRACE;

    // a null character cannot be part of a string
    return 0 == size || ( GUCEF_NULL == memchr( p, 0, size ) && CORE::CUtf8String::IsValidUtf8( reinterpret_cast< const char* >( p ), size ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMatchBinaryReader::CMatchBinaryReader( const void* data, UInt32 size )
    : m_data( static_cast< const UInt8* >( data ) )
    , m_size( GUCEF_NULL == data ? 0 : size )
    , m_position( 0 )
    , m_ok( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const UInt8*
CMatchBinaryReader::Take( UInt32 size )
{GUCEF_TRACE;

    if ( !m_ok || size > m_size - m_position )
    {
        m_ok = false;
        return GUCEF_NULL;
    }
    const UInt8* result = m_data + m_position;
    m_position += size;
    return result;
}

/*-------------------------------------------------------------------------*/

UInt8
CMatchBinaryReader::ReadUInt8( void )
{GUCEF_TRACE;

    const UInt8* p = Take( 1 );
    return GUCEF_NULL == p ? 0 : p[ 0 ];
}

/*-------------------------------------------------------------------------*/

UInt16
CMatchBinaryReader::ReadUInt16( void )
{GUCEF_TRACE;

    const UInt8* p = Take( 2 );
    if ( GUCEF_NULL == p )
        return 0;
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    UInt16 value = 0;
    memcpy( &value, p, 2 );
    return value;
    #else
    return (UInt16)( (UInt16) p[ 0 ] | ( (UInt16) p[ 1 ] << 8 ) );
    #endif
}

/*-------------------------------------------------------------------------*/

UInt32
CMatchBinaryReader::ReadUInt32( void )
{GUCEF_TRACE;

    const UInt8* p = Take( 4 );
    if ( GUCEF_NULL == p )
        return 0;
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    UInt32 value = 0;
    memcpy( &value, p, 4 );
    return value;
    #else
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
    #endif
}

/*-------------------------------------------------------------------------*/

UInt64
CMatchBinaryReader::ReadUInt64( void )
{GUCEF_TRACE;

    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    const UInt8* p = Take( 8 );
    if ( GUCEF_NULL == p )
        return 0;
    UInt64 value = 0;
    memcpy( &value, p, 8 );
    return value;
    #else
    UInt64 low = ReadUInt32();
    UInt64 high = ReadUInt32();
    return ( high << 32 ) | low;
    #endif
}

/*-------------------------------------------------------------------------*/

Int64
CMatchBinaryReader::ReadInt64( void )
{GUCEF_TRACE;

    return (Int64) ReadUInt64();
}

/*-------------------------------------------------------------------------*/

bool
CMatchBinaryReader::ReadBool( void )
{GUCEF_TRACE;

    UInt8 value = ReadUInt8();
    if ( value > 1 )
        m_ok = false;
    return 1 == value;
}

/*-------------------------------------------------------------------------*/

bool
CMatchBinaryReader::ReadRaw( void* destination, UInt32 size )
{GUCEF_TRACE;

    const UInt8* p = Take( size );
    if ( GUCEF_NULL == p )
        return false;
    if ( size > 0 )
        memcpy( destination, p, size );
    return true;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CMatchBinaryReader::ReadRawInPlace( UInt32 size )
{GUCEF_TRACE;

    return Take( size );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CMatchBinaryReader::ReadBytesInPlace( UInt32& size, UInt32 maxLength )
{GUCEF_TRACE;

    size = ReadUInt32();
    if ( !m_ok )
    {
        size = 0;
        return GUCEF_NULL;
    }
    if ( size > maxLength )
    {
        m_ok = false;
        size = 0;
        return GUCEF_NULL;
    }
    const UInt8* p = Take( size );
    if ( GUCEF_NULL == p )
        size = 0;
    return p;
}

/*-------------------------------------------------------------------------*/

bool
CMatchBinaryReader::ReadString( CORE::CString& text, UInt32 maxLength )
{GUCEF_TRACE;

    UInt32 size = 0;
    const UInt8* p = ReadBytesInPlace( size, maxLength );
    if ( !m_ok )
    {
        text.Clear();
        return false;
    }
    // a text is valid UTF-8 without a zero byte: nothing else is made into a string
    if ( !IsValidUtf8( p, size ) )
    {
        m_ok = false;
        text.Clear();
        return false;
    }
    text.Set( size > 0 ? reinterpret_cast< const char* >( p ) : "", size );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatchBinaryReader::IsOk( void ) const
{GUCEF_TRACE;

    return m_ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatchBinaryReader::GetRemaining( void ) const
{GUCEF_TRACE;

    return m_size - m_position;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatchBinaryReader::GetPosition( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

bool
CMatchBinaryReader::IsAtEndAndOk( void ) const
{GUCEF_TRACE;

    return m_ok && m_position == m_size;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
