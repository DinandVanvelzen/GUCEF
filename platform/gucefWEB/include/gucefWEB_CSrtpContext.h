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

#ifndef GUCEF_WEB_CSRTPCONTEXT_H
#define GUCEF_WEB_CSRTPCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_WEB_CWEBRTCCRYPTO_H
#include "gucefWEB_CWebRtcCrypto.h"
#define GUCEF_WEB_CWEBRTCCRYPTO_H
#endif /* GUCEF_WEB_CWEBRTCCRYPTO_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One direction of an SRTP session (RFC 3711) with the profile of WebRTC: AES-128 counter mode encryption and
 *  HMAC-SHA1 authentication with an 80 bit tag (SRTP_AES128_CM_SHA1_80), no master key identifier and a key
 *  derivation rate of 0. The keys come from the DTLS handshake (RFC 5764).
 *
 *  A context protects (sender) or unprotects (receiver) the RTP of any number of SSRCs of one direction; one context
 *  per direction. Not thread safe.
 */
class GUCEF_WEB_PUBLIC_CPP CSrtpContext
{
    public:

    static const UInt32 MasterKeySize = 16;
    static const UInt32 MasterSaltSize = 14;
    static const UInt32 AuthTagSize = 10;

    CSrtpContext( void );

    /** Derives the session keys (RFC 3711 4.3). Resets the replay state and the rollover counters. */
    void SetMasterKey( const UInt8* masterKey16, const UInt8* masterSalt14 );

    bool IsKeyed( void ) const;

    /**
     *  Verifies and decrypts an SRTP packet in place. @param size the size of the packet in, of the RTP packet out
     *  (the tag is removed). @return false for a packet that is too short, fails authentication or is a replay
     */
    bool Unprotect( UInt8* packet, UInt32& size );

    /**
     *  Encrypts an RTP packet in place and appends the tag. The buffer has room for AuthTagSize more bytes than size.
     *  @return false for a packet that is not RTP
     */
    bool Protect( UInt8* packet, UInt32& size );

    private:

    struct SSsrcState
    {
        UInt32 ssrc;
        bool seen;
        UInt32 roc;
        UInt16 highestSeq;
        UInt64 replayWindow;        /**< bit n set: the packet n below the highest index was received */
        UInt64 highestIndex;
    };

    static const UInt32 MaxSsrcs = 8;

    SSsrcState* FindState( UInt32 ssrc, bool create );
    void BuildIv( UInt32 ssrc, UInt64 index, UInt8* iv16 ) const;
    void DeriveKey( UInt8 label, UInt8* out, UInt32 size ) const;
    static bool ParseRtp( const UInt8* packet, UInt32 size, UInt32& headerSize, UInt16& seq, UInt32& ssrc );

    private:

    UInt8 m_masterKey[ MasterKeySize ];
    UInt8 m_masterSalt[ MasterSaltSize ];
    UInt8 m_sessionSalt[ MasterSaltSize ];
    UInt8 m_authKey[ 20 ];
    CWebRtcCrypto::CAes128 m_cipher;
    SSsrcState m_states[ MaxSsrcs ];
    UInt32 m_stateCount;
    bool m_keyed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CSRTPCONTEXT_H ? */
