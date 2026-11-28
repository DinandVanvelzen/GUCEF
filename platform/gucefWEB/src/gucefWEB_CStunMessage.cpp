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

#include "gucefWEB_CStunMessage.h"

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

static UInt16 Get16( const UInt8* p ) { return (UInt16) ( ( p[ 0 ] << 8 ) | p[ 1 ] ); }
static UInt32 Get32( const UInt8* p ) { return ( (UInt32) p[ 0 ] << 24 ) | ( (UInt32) p[ 1 ] << 16 ) | ( (UInt32) p[ 2 ] << 8 ) | p[ 3 ]; }
static void Put16( UInt8* p, UInt16 v ) { p[ 0 ] = (UInt8) ( v >> 8 ); p[ 1 ] = (UInt8) v; }
static void Put32( UInt8* p, UInt32 v ) { p[ 0 ] = (UInt8) ( v >> 24 ); p[ 1 ] = (UInt8) ( v >> 16 ); p[ 2 ] = (UInt8) ( v >> 8 ); p[ 3 ] = (UInt8) v; }

/*-------------------------------------------------------------------------*/

/** Writes message headers and attributes into a buffer */
class CStunWriter
{
    public:

    CStunWriter( UInt8* out, UInt32 capacity, UInt16 type, const UInt8* transactionId )
        : m_out( out ), m_capacity( capacity ), m_size( CStunMessage::HeaderSize ), m_ok( capacity >= CStunMessage::HeaderSize )
    {
        if ( m_ok )
        {
            Put16( out, type );
            Put16( out + 2, 0 );
            Put32( out + 4, CStunMessage::MagicCookie );
            memcpy( out + 8, transactionId, 12 );
        }
    }

    UInt8* Reserve( UInt16 type, UInt16 length )
    {
        UInt32 padded = ( (UInt32) length + 3 ) & ~3U;
        if ( !m_ok || m_size + 4 + padded > m_capacity )
        {
            m_ok = false;
            return GUCEF_NULL;
        }
        UInt8* p = m_out + m_size;
        Put16( p, type );
        Put16( p + 2, length );
        memset( p + 4, 0, padded );
        m_size += 4 + padded;
        return p + 4;
    }

    void AddBytes( UInt16 type, const void* data, UInt16 length )
    {
        UInt8* p = Reserve( type, length );
        if ( GUCEF_NULL != p && length > 0 )
            memcpy( p, data, length );
    }

    void SetLengthField( UInt32 messageSizeIncludingNext ) { Put16( m_out + 2, (UInt16) ( messageSizeIncludingNext - CStunMessage::HeaderSize ) ); }

    /** The integrity attribute: the length field counts the attribute itself, the HMAC is over what is before it */
    void AddIntegrity( const CORE::CString& password )
    {
        if ( !m_ok || m_size + 24 > m_capacity )
        {
            m_ok = false;
            return;
        }
        SetLengthField( m_size + 24 );
        UInt8 mac[ 20 ];
        CWebRtcCrypto::HmacSha1( (const UInt8*) password.C_String(), password.Length(), m_out, m_size, mac );
        AddBytes( CStunMessage::AttrMessageIntegrity, mac, 20 );
    }

    void AddFingerprint( void )
    {
        if ( !m_ok || m_size + 8 > m_capacity )
        {
            m_ok = false;
            return;
        }
        SetLengthField( m_size + 8 );
        UInt32 crc = CWebRtcCrypto::Crc32( m_out, m_size ) ^ 0x5354554E;
        UInt8 value[ 4 ];
        Put32( value, crc );
        AddBytes( CStunMessage::AttrFingerprint, value, 4 );
    }

    UInt32 Finish( void )
    {
        if ( !m_ok )
            return 0;
        SetLengthField( m_size );
        return m_size;
    }

    private:

    UInt8* m_out;
    UInt32 m_capacity;
    UInt32 m_size;
    bool m_ok;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CStunMessage::LooksLikeStun( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    return size >= HeaderSize && ( data[ 0 ] & 0xC0 ) == 0 && Get32( data + 4 ) == MagicCookie;
}

/*-------------------------------------------------------------------------*/

CStunMessage::CStunMessage( void )
    : m_size( 0 )
    , m_type( 0 )
    , m_attrCount( 0 )
    , m_username()
{GUCEF_TRACE;

    memset( m_message, 0, sizeof( m_message ) );
    memset( m_transactionId, 0, sizeof( m_transactionId ) );
    memset( m_attrs, 0, sizeof( m_attrs ) );
}

/*-------------------------------------------------------------------------*/

bool
CStunMessage::Read( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    m_size = 0;
    m_attrCount = 0;
    m_username.Clear();
    if ( !LooksLikeStun( data, size ) || size > sizeof( m_message ) )
        return false;

    UInt32 length = Get16( data + 2 );
    if ( ( length % 4 ) != 0 || HeaderSize + length != size )
        return false;

    memcpy( m_message, data, size );
    m_size = size;
    m_type = Get16( data );
    memcpy( m_transactionId, data + 8, 12 );

    UInt32 pos = HeaderSize;
    while ( pos + 4 <= size )
    {
        UInt16 type = Get16( m_message + pos );
        UInt16 attrLength = Get16( m_message + pos + 2 );
        UInt32 padded = ( (UInt32) attrLength + 3 ) & ~3U;
        if ( pos + 4 + padded > size )
        {
            m_size = 0;
            return false;
        }
        if ( m_attrCount < MaxAttrs )
        {
            m_attrs[ m_attrCount ].type = type;
            m_attrs[ m_attrCount ].length = attrLength;
            m_attrs[ m_attrCount ].offset = pos + 4;
            ++m_attrCount;
        }
        pos += 4 + padded;
    }
    if ( pos != size )
    {
        m_size = 0;
        return false;
    }

    const SAttr* username = Find( AttrUsername );
    if ( GUCEF_NULL != username )
        m_username.Set( (const char*) ( m_message + username->offset ), username->length );
    return true;
}

/*-------------------------------------------------------------------------*/

const CStunMessage::SAttr*
CStunMessage::Find( UInt16 type ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_attrCount; ++i )
        if ( m_attrs[ i ].type == type )
            return &m_attrs[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt16 CStunMessage::GetType( void ) const { return m_type; }
const UInt8* CStunMessage::GetTransactionId( void ) const { return m_transactionId; }
const CORE::CString& CStunMessage::GetUsername( void ) const { return m_username; }
bool CStunMessage::HasUseCandidate( void ) const { return GUCEF_NULL != Find( AttrUseCandidate ); }

/*-------------------------------------------------------------------------*/

bool
CStunMessage::HasPriority( void ) const
{GUCEF_TRACE;

    const SAttr* a = Find( AttrPriority );
    return GUCEF_NULL != a && 4 == a->length;
}

/*-------------------------------------------------------------------------*/

UInt32
CStunMessage::GetPriority( void ) const
{GUCEF_TRACE;

    const SAttr* a = Find( AttrPriority );
    return ( GUCEF_NULL != a && 4 == a->length ) ? Get32( m_message + a->offset ) : 0;
}

/*-------------------------------------------------------------------------*/

bool
CStunMessage::HasValidFingerprint( void ) const
{GUCEF_TRACE;

    const SAttr* a = Find( AttrFingerprint );
    if ( GUCEF_NULL == a || 4 != a->length || m_size == 0 )
        return false;

    // the fingerprint covers the message up to itself, with a length field that counts it
    UInt32 start = a->offset - 4;
    UInt8 copy[ 1500 ];
    memcpy( copy, m_message, start );
    Put16( copy + 2, (UInt16) ( start + 8 - HeaderSize ) );
    UInt32 crc = CWebRtcCrypto::Crc32( copy, start ) ^ 0x5354554E;
    return crc == Get32( m_message + a->offset );
}

/*-------------------------------------------------------------------------*/

bool
CStunMessage::HasValidIntegrity( const CORE::CString& password ) const
{GUCEF_TRACE;

    const SAttr* a = Find( AttrMessageIntegrity );
    if ( GUCEF_NULL == a || 20 != a->length || m_size == 0 )
        return false;

    UInt32 start = a->offset - 4;
    UInt8 copy[ 1500 ];
    memcpy( copy, m_message, start );
    Put16( copy + 2, (UInt16) ( start + 24 - HeaderSize ) );
    UInt8 mac[ 20 ];
    CWebRtcCrypto::HmacSha1( (const UInt8*) password.C_String(), password.Length(), copy, start, mac );
    return CWebRtcCrypto::ConstantTimeEquals( mac, m_message + a->offset, 20 );
}

/*-------------------------------------------------------------------------*/

UInt32
CStunMessage::BuildBindingSuccess( const CORE::CString& password, UInt32 sourceIPv4HostOrder, UInt16 sourcePort, UInt8* out, UInt32 capacity ) const
{GUCEF_TRACE;

    CStunWriter w( out, capacity, BindingSuccessResponse, m_transactionId );
    UInt8 mapped[ 8 ];
    mapped[ 0 ] = 0;
    mapped[ 1 ] = 0x01;     // IPv4
    Put16( mapped + 2, (UInt16) ( sourcePort ^ ( MagicCookie >> 16 ) ) );
    Put32( mapped + 4, sourceIPv4HostOrder ^ MagicCookie );
    w.AddBytes( AttrXorMappedAddress, mapped, 8 );
    w.AddIntegrity( password );
    w.AddFingerprint();
    return w.Finish();
}

/*-------------------------------------------------------------------------*/

UInt32
CStunMessage::BuildBindingError( UInt16 code, const char* reason, UInt8* out, UInt32 capacity ) const
{GUCEF_TRACE;

    CStunWriter w( out, capacity, BindingErrorResponse, m_transactionId );
    UInt32 reasonLength = (UInt32) strlen( reason );
    UInt8 value[ 4 + 128 ];
    if ( reasonLength > 128 )
        reasonLength = 128;
    value[ 0 ] = 0;
    value[ 1 ] = 0;
    value[ 2 ] = (UInt8) ( code / 100 );
    value[ 3 ] = (UInt8) ( code % 100 );
    memcpy( value + 4, reason, reasonLength );
    w.AddBytes( AttrErrorCode, value, (UInt16) ( 4 + reasonLength ) );
    w.AddFingerprint();
    return w.Finish();
}

/*-------------------------------------------------------------------------*/

UInt32
CStunMessage::BuildBindingRequest( const UInt8* transactionId12, const CORE::CString& username, const CORE::CString& peerPassword,
                                   UInt32 priority, bool useCandidate, UInt8* out, UInt32 capacity )
{GUCEF_TRACE;

    CStunWriter w( out, capacity, BindingRequest, transactionId12 );
    w.AddBytes( AttrUsername, username.C_String(), (UInt16) username.Length() );
    UInt8 value[ 8 ];
    Put32( value, priority );
    w.AddBytes( AttrPriority, value, 4 );
    memset( value, 0x5A, 8 );
    w.AddBytes( AttrIceControlling, value, 8 );
    if ( useCandidate )
        w.AddBytes( AttrUseCandidate, GUCEF_NULL, 0 );
    w.AddIntegrity( peerPassword );
    w.AddFingerprint();
    return w.Finish();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
