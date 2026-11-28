/*
 *  gucefWEB: GUCEF module providing WEB application functionality
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <string>

#ifndef GUCEF_CORE_CSHA1_H
#include "gucefCORE_CSha1.h"
#define GUCEF_CORE_CSHA1_H
#endif /* GUCEF_CORE_CSHA1_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#include "gucefWEB_CWebRtcCrypto.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt8 g_aesSbox[ 256 ];
static bool g_aesSboxReady = false;

/*-------------------------------------------------------------------------*/

static UInt8
Rotl8( UInt8 x, int shift )
{
    return (UInt8) ( ( x << shift ) | ( x >> ( 8 - shift ) ) );
}

/*-------------------------------------------------------------------------*/

/** Computes the AES substitution box from its definition (the multiplicative inverse in GF(2^8) and an affine map) */
static void
InitSbox( void )
{
    if ( g_aesSboxReady )
        return;

    UInt8 p = 1, q = 1;
    do
    {
        // multiply p by 3
        p = (UInt8) ( p ^ ( p << 1 ) ^ ( ( p & 0x80 ) ? 0x11B : 0 ) );
        // divide q by 3
        q ^= (UInt8) ( q << 1 );
        q ^= (UInt8) ( q << 2 );
        q ^= (UInt8) ( q << 4 );
        if ( q & 0x80 )
            q ^= 0x09;
        UInt8 x = (UInt8) ( q ^ Rotl8( q, 1 ) ^ Rotl8( q, 2 ) ^ Rotl8( q, 3 ) ^ Rotl8( q, 4 ) );
        g_aesSbox[ p ] = (UInt8) ( x ^ 0x63 );
    }
    while ( p != 1 );
    g_aesSbox[ 0 ] = 0x63;
    g_aesSboxReady = true;
}

/*-------------------------------------------------------------------------*/

static UInt8
XTime( UInt8 x )
{
    return (UInt8) ( ( x << 1 ) ^ ( ( x & 0x80 ) ? 0x1B : 0 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWebRtcCrypto::HmacSha1( const UInt8* key, UInt32 keySize, const UInt8* data, UInt32 dataSize, UInt8* mac )
{GUCEF_TRACE;

    HmacSha1( key, keySize, data, dataSize, GUCEF_NULL, 0, mac );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcCrypto::HmacSha1( const UInt8* key, UInt32 keySize, const UInt8* data1, UInt32 data1Size, const UInt8* data2, UInt32 data2Size, UInt8* mac )
{GUCEF_TRACE;

    UInt8 block[ CORE::CSha1::BlockSize ];
    memset( block, 0, sizeof( block ) );
    if ( keySize > CORE::CSha1::BlockSize )
        CORE::CSha1::Hash( key, keySize, block );
    else if ( keySize > 0 )
        memcpy( block, key, keySize );

    UInt8 pad[ CORE::CSha1::BlockSize ];
    for ( UInt32 i=0; i<CORE::CSha1::BlockSize; ++i )
        pad[ i ] = (UInt8) ( block[ i ] ^ 0x36 );

    UInt8 inner[ CORE::CSha1::DigestSize ];
    CORE::CSha1 sha;
    sha.Update( pad, CORE::CSha1::BlockSize );
    if ( data1Size > 0 )
        sha.Update( data1, data1Size );
    if ( data2Size > 0 )
        sha.Update( data2, data2Size );
    sha.Final( inner );

    for ( UInt32 i=0; i<CORE::CSha1::BlockSize; ++i )
        pad[ i ] = (UInt8) ( block[ i ] ^ 0x5C );
    sha.Reset();
    sha.Update( pad, CORE::CSha1::BlockSize );
    sha.Update( inner, CORE::CSha1::DigestSize );
    sha.Final( mac );
}

/*-------------------------------------------------------------------------*/

UInt32
CWebRtcCrypto::Crc32( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    UInt32 crc = 0xFFFFFFFFU;
    for ( UInt32 i=0; i<size; ++i )
    {
        crc ^= data[ i ];
        for ( int bit=0; bit<8; ++bit )
            crc = ( crc >> 1 ) ^ ( 0xEDB88320U & ( 0U - ( crc & 1U ) ) );
    }
    return ~crc;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcCrypto::ConstantTimeEquals( const UInt8* a, const UInt8* b, UInt32 size )
{GUCEF_TRACE;

    UInt8 diff = 0;
    for ( UInt32 i=0; i<size; ++i )
        diff |= (UInt8) ( a[ i ] ^ b[ i ] );
    return 0 == diff;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcCrypto::Sha256( const UInt8* data, UInt32 size, UInt8* digest )
{GUCEF_TRACE;

    CORE::CSha256 sha;
    sha.Update( data, size );
    sha.Final( digest );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWebRtcCrypto::ToFingerprintText( const UInt8* digest, UInt32 size )
{GUCEF_TRACE;

    static const char hex[] = "0123456789ABCDEF";
    CORE::CString text;
    for ( UInt32 i=0; i<size; ++i )
    {
        if ( i > 0 )
            text += ":";
        char pair[ 3 ] = { hex[ digest[ i ] >> 4 ], hex[ digest[ i ] & 0xF ], 0 };
        text += pair;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

UInt32
CWebRtcCrypto::FromFingerprintText( const CORE::CString& text, UInt8* digest, UInt32 capacity )
{GUCEF_TRACE;

    const std::string s = text.STL_String();
    UInt32 count = 0;
    size_t pos = 0;
    while ( pos < s.size() )
    {
        if ( pos + 2 > s.size() || count >= capacity )
            return 0;
        int value = 0;
        for ( int n=0; n<2; ++n )
        {
            char c = s[ pos + n ];
            int v;
            if ( c >= '0' && c <= '9' ) v = c - '0';
            else if ( c >= 'a' && c <= 'f' ) v = c - 'a' + 10;
            else if ( c >= 'A' && c <= 'F' ) v = c - 'A' + 10;
            else return 0;
            value = value * 16 + v;
        }
        digest[ count++ ] = (UInt8) value;
        pos += 2;
        if ( pos < s.size() )
        {
            if ( s[ pos ] != ':' || pos + 1 >= s.size() )
                return 0;
            ++pos;
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

CWebRtcCrypto::CAes128::CAes128( void )
{GUCEF_TRACE;

    memset( m_roundKeys, 0, sizeof( m_roundKeys ) );
}

/*-------------------------------------------------------------------------*/

CWebRtcCrypto::CAes128::CAes128( const UInt8* key16 )
{GUCEF_TRACE;

    SetKey( key16 );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcCrypto::CAes128::SetKey( const UInt8* key16 )
{GUCEF_TRACE;

    InitSbox();
    memcpy( m_roundKeys, key16, 16 );
    UInt8 rcon = 1;
    for ( int i=16; i<176; i+=4 )
    {
        UInt8 t[ 4 ] = { m_roundKeys[ i-4 ], m_roundKeys[ i-3 ], m_roundKeys[ i-2 ], m_roundKeys[ i-1 ] };
        if ( 0 == ( i % 16 ) )
        {
            UInt8 first = t[ 0 ];
            t[ 0 ] = (UInt8) ( g_aesSbox[ t[ 1 ] ] ^ rcon );
            t[ 1 ] = g_aesSbox[ t[ 2 ] ];
            t[ 2 ] = g_aesSbox[ t[ 3 ] ];
            t[ 3 ] = g_aesSbox[ first ];
            rcon = XTime( rcon );
        }
        for ( int n=0; n<4; ++n )
            m_roundKeys[ i+n ] = (UInt8) ( m_roundKeys[ i-16+n ] ^ t[ n ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CWebRtcCrypto::CAes128::EncryptBlock( const UInt8* in16, UInt8* out16 ) const
{GUCEF_TRACE;

    UInt8 s[ 16 ];
    for ( int i=0; i<16; ++i )
        s[ i ] = (UInt8) ( in16[ i ] ^ m_roundKeys[ i ] );

    for ( int round=1; round<=10; ++round )
    {
        // SubBytes and ShiftRows
        UInt8 t[ 16 ];
        for ( int c=0; c<4; ++c )
            for ( int r=0; r<4; ++r )
                t[ c*4 + r ] = g_aesSbox[ s[ ( ( c + r ) % 4 ) * 4 + r ] ];

        if ( round < 10 )
        {
            // MixColumns
            for ( int c=0; c<4; ++c )
            {
                UInt8* col = &t[ c*4 ];
                UInt8 a0 = col[ 0 ], a1 = col[ 1 ], a2 = col[ 2 ], a3 = col[ 3 ];
                UInt8 all = (UInt8) ( a0 ^ a1 ^ a2 ^ a3 );
                col[ 0 ] = (UInt8) ( a0 ^ all ^ XTime( (UInt8) ( a0 ^ a1 ) ) );
                col[ 1 ] = (UInt8) ( a1 ^ all ^ XTime( (UInt8) ( a1 ^ a2 ) ) );
                col[ 2 ] = (UInt8) ( a2 ^ all ^ XTime( (UInt8) ( a2 ^ a3 ) ) );
                col[ 3 ] = (UInt8) ( a3 ^ all ^ XTime( (UInt8) ( a3 ^ a0 ) ) );
            }
        }
        for ( int i=0; i<16; ++i )
            s[ i ] = (UInt8) ( t[ i ] ^ m_roundKeys[ round*16 + i ] );
    }
    memcpy( out16, s, 16 );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcCrypto::CAes128::XorCounterKeyStream( const UInt8* iv16, const UInt8* in, UInt8* out, UInt32 size ) const
{GUCEF_TRACE;

    UInt8 counter[ 16 ];
    memcpy( counter, iv16, 16 );
    UInt32 offset = 0;
    while ( offset < size )
    {
        UInt8 stream[ 16 ];
        EncryptBlock( counter, stream );
        UInt32 n = size - offset;
        if ( n > 16 )
            n = 16;
        for ( UInt32 i=0; i<n; ++i )
            out[ offset + i ] = (UInt8) ( in[ offset + i ] ^ stream[ i ] );
        offset += n;

        // increment the 16 bit counter in the last two bytes
        if ( 0 == ++counter[ 15 ] )
            ++counter[ 14 ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
