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

#include "gucefWEB_CSrtpContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSrtpContext::CSrtpContext( void )
    : m_cipher()
    , m_stateCount( 0 )
    , m_keyed( false )
{GUCEF_TRACE;

    memset( m_masterKey, 0, sizeof( m_masterKey ) );
    memset( m_masterSalt, 0, sizeof( m_masterSalt ) );
    memset( m_sessionSalt, 0, sizeof( m_sessionSalt ) );
    memset( m_authKey, 0, sizeof( m_authKey ) );
    memset( m_states, 0, sizeof( m_states ) );
}

/*-------------------------------------------------------------------------*/

bool
CSrtpContext::IsKeyed( void ) const
{GUCEF_TRACE;

    return m_keyed;
}

/*-------------------------------------------------------------------------*/

void
CSrtpContext::DeriveKey( UInt8 label, UInt8* out, UInt32 size ) const
{GUCEF_TRACE;

    // RFC 3711 4.3.1 with a key derivation rate of 0: x = (label || 0) XOR master salt, IV = x * 2^16
    UInt8 iv[ 16 ];
    memset( iv, 0, sizeof( iv ) );
    memcpy( iv, m_masterSalt, MasterSaltSize );
    iv[ 7 ] = (UInt8) ( iv[ 7 ] ^ label );

    UInt8 zero[ 48 ];
    memset( zero, 0, sizeof( zero ) );
    m_cipher.XorCounterKeyStream( iv, zero, out, size );
}

/*-------------------------------------------------------------------------*/

void
CSrtpContext::SetMasterKey( const UInt8* masterKey16, const UInt8* masterSalt14 )
{GUCEF_TRACE;

    memcpy( m_masterKey, masterKey16, MasterKeySize );
    memcpy( m_masterSalt, masterSalt14, MasterSaltSize );

    // the derivation uses the master key
    m_cipher.SetKey( m_masterKey );
    UInt8 sessionKey[ 16 ];
    DeriveKey( 0x00, sessionKey, 16 );
    DeriveKey( 0x01, m_authKey, 20 );
    DeriveKey( 0x02, m_sessionSalt, MasterSaltSize );
    m_cipher.SetKey( sessionKey );

    m_stateCount = 0;
    memset( m_states, 0, sizeof( m_states ) );
    m_keyed = true;
}

/*-------------------------------------------------------------------------*/

bool
CSrtpContext::ParseRtp( const UInt8* packet, UInt32 size, UInt32& headerSize, UInt16& seq, UInt32& ssrc )
{GUCEF_TRACE;

    if ( size < 12 || ( packet[ 0 ] >> 6 ) != 2 )
        return false;
    UInt32 csrcCount = packet[ 0 ] & 0x0F;
    headerSize = 12 + csrcCount * 4;
    if ( packet[ 0 ] & 0x10 )
    {
        if ( size < headerSize + 4 )
            return false;
        headerSize += 4 + 4 * ( (UInt32) ( ( packet[ headerSize + 2 ] << 8 ) | packet[ headerSize + 3 ] ) );
    }
    if ( size < headerSize )
        return false;
    seq = (UInt16) ( ( packet[ 2 ] << 8 ) | packet[ 3 ] );
    ssrc = ( (UInt32) packet[ 8 ] << 24 ) | ( (UInt32) packet[ 9 ] << 16 ) | ( (UInt32) packet[ 10 ] << 8 ) | packet[ 11 ];
    return true;
}

/*-------------------------------------------------------------------------*/

CSrtpContext::SSsrcState*
CSrtpContext::FindState( UInt32 ssrc, bool create )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_stateCount; ++i )
        if ( m_states[ i ].ssrc == ssrc )
            return &m_states[ i ];
    if ( !create || m_stateCount >= MaxSsrcs )
        return GUCEF_NULL;
    SSsrcState* state = &m_states[ m_stateCount++ ];
    memset( state, 0, sizeof( SSsrcState ) );
    state->ssrc = ssrc;
    return state;
}

/*-------------------------------------------------------------------------*/

void
CSrtpContext::BuildIv( UInt32 ssrc, UInt64 index, UInt8* iv16 ) const
{GUCEF_TRACE;

    // IV = (salt * 2^16) XOR (SSRC * 2^64) XOR (index * 2^16)
    memset( iv16, 0, 16 );
    memcpy( iv16, m_sessionSalt, MasterSaltSize );
    iv16[ 4 ] = (UInt8) ( iv16[ 4 ] ^ ( ssrc >> 24 ) );
    iv16[ 5 ] = (UInt8) ( iv16[ 5 ] ^ ( ssrc >> 16 ) );
    iv16[ 6 ] = (UInt8) ( iv16[ 6 ] ^ ( ssrc >> 8 ) );
    iv16[ 7 ] = (UInt8) ( iv16[ 7 ] ^ ssrc );
    for ( int i=0; i<6; ++i )
        iv16[ 8 + i ] = (UInt8) ( iv16[ 8 + i ] ^ ( index >> ( 8 * ( 5 - i ) ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CSrtpContext::Unprotect( UInt8* packet, UInt32& size )
{GUCEF_TRACE;

    if ( !m_keyed || size < 12 + AuthTagSize )
        return false;

    UInt32 headerSize = 0, ssrc = 0;
    UInt16 seq = 0;
    UInt32 authSize = size - AuthTagSize;
    if ( !ParseRtp( packet, authSize, headerSize, seq, ssrc ) )
        return false;

    SSsrcState* state = FindState( ssrc, true );
    if ( GUCEF_NULL == state )
        return false;

    // estimate the rollover counter of this packet (RFC 3711 appendix A)
    UInt32 roc = state->roc;
    if ( state->seen )
    {
        if ( state->highestSeq < 32768 )
        {
            if ( seq - state->highestSeq > 32768 && roc > 0 )
                roc = state->roc - 1;
        }
        else if ( state->highestSeq - 32768 > seq )
            roc = state->roc + 1;
    }
    UInt64 index = ( (UInt64) roc << 16 ) | seq;

    // replay check before the expensive work
    if ( state->seen )
    {
        if ( index <= state->highestIndex )
        {
            UInt64 delta = state->highestIndex - index;
            if ( delta >= 64 || ( state->replayWindow & ( (UInt64) 1 << delta ) ) )
                return false;
        }
    }

    UInt8 rocBytes[ 4 ] = { (UInt8) ( roc >> 24 ), (UInt8) ( roc >> 16 ), (UInt8) ( roc >> 8 ), (UInt8) roc };
    UInt8 mac[ CWebRtcCrypto::Sha1MacSize ];
    CWebRtcCrypto::HmacSha1( m_authKey, 20, packet, authSize, rocBytes, 4, mac );
    if ( !CWebRtcCrypto::ConstantTimeEquals( mac, packet + authSize, AuthTagSize ) )
        return false;

    // authentic: update the replay state, then decrypt
    if ( !state->seen || index > state->highestIndex )
    {
        UInt64 shift = state->seen ? index - state->highestIndex : 0;
        state->replayWindow = ( shift >= 64 ) ? 0 : ( state->replayWindow << shift );
        state->replayWindow |= 1;
        state->highestIndex = index;
        state->highestSeq = seq;
        state->roc = roc;
        state->seen = true;
    }
    else
        state->replayWindow |= (UInt64) 1 << ( state->highestIndex - index );

    UInt8 iv[ 16 ];
    BuildIv( ssrc, index, iv );
    m_cipher.XorCounterKeyStream( iv, packet + headerSize, packet + headerSize, authSize - headerSize );
    size = authSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSrtpContext::Protect( UInt8* packet, UInt32& size )
{GUCEF_TRACE;

    UInt32 headerSize = 0, ssrc = 0;
    UInt16 seq = 0;
    if ( !m_keyed || !ParseRtp( packet, size, headerSize, seq, ssrc ) )
        return false;

    SSsrcState* state = FindState( ssrc, true );
    if ( GUCEF_NULL == state )
        return false;

    // the sender counts the rollovers itself
    if ( state->seen && seq < state->highestSeq && state->highestSeq - seq > 32768 )
        ++state->roc;
    state->highestSeq = seq;
    state->seen = true;
    UInt32 roc = state->roc;
    UInt64 index = ( (UInt64) roc << 16 ) | seq;

    UInt8 iv[ 16 ];
    BuildIv( ssrc, index, iv );
    m_cipher.XorCounterKeyStream( iv, packet + headerSize, packet + headerSize, size - headerSize );

    UInt8 rocBytes[ 4 ] = { (UInt8) ( roc >> 24 ), (UInt8) ( roc >> 16 ), (UInt8) ( roc >> 8 ), (UInt8) roc };
    UInt8 mac[ CWebRtcCrypto::Sha1MacSize ];
    CWebRtcCrypto::HmacSha1( m_authKey, 20, packet, size, rocBytes, 4, mac );
    memcpy( packet + size, mac, AuthTagSize );
    size += AuthTagSize;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
