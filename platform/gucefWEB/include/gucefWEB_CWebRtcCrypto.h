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

#ifndef GUCEF_WEB_CWEBRTCCRYPTO_H
#define GUCEF_WEB_CWEBRTCCRYPTO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_WEB_MACROS_H
#include "gucefWEB_macros.h"
#define GUCEF_WEB_MACROS_H
#endif /* GUCEF_WEB_MACROS_H ? */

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
 *  The small primitives the WebRTC protocols need that the crypto provider of the platform does not offer in a
 *  form that is usable on every platform: HMAC-SHA1 (STUN message integrity, SRTP authentication), AES-128 in
 *  counter mode (SRTP), CRC-32 (the STUN fingerprint) and the certificate fingerprint of SDP.
 *  Software implementations, checked against the published test vectors.
 */
class GUCEF_WEB_PUBLIC_CPP CWebRtcCrypto
{
    public:

    static const UInt32 Sha1MacSize = 20;
    static const UInt32 AesBlockSize = 16;

    /** HMAC-SHA1 (RFC 2104) over data, writes 20 bytes */
    static void HmacSha1( const UInt8* key, UInt32 keySize, const UInt8* data, UInt32 dataSize, UInt8* mac );

    /** HMAC-SHA1 over two consecutive pieces of data, writes 20 bytes */
    static void HmacSha1( const UInt8* key, UInt32 keySize, const UInt8* data1, UInt32 data1Size, const UInt8* data2, UInt32 data2Size, UInt8* mac );

    /** CRC-32 (IEEE 802.3, the one of zlib and STUN) */
    static UInt32 Crc32( const UInt8* data, UInt32 size );

    /** Compares in time that does not depend on where the first difference is */
    static bool ConstantTimeEquals( const UInt8* a, const UInt8* b, UInt32 size );

    /** AES-128 with the key schedule of one key: encrypts single blocks */
    class GUCEF_WEB_PUBLIC_CPP CAes128
    {
        public:

        CAes128( void );
        explicit CAes128( const UInt8* key16 );

        void SetKey( const UInt8* key16 );

        void EncryptBlock( const UInt8* in16, UInt8* out16 ) const;

        /**
         *  Counter mode as SRTP uses it (RFC 3711 4.1.1): the keystream is the encryption of iv, iv + 1, ... where the
         *  counter is the last two bytes of the 16 byte iv. XORs the keystream into the data, which is in place or not.
         */
        void XorCounterKeyStream( const UInt8* iv16, const UInt8* in, UInt8* out, UInt32 size ) const;

        private:

        UInt8 m_roundKeys[ 176 ];
    };

    /** "AB:CD:..." in upper case, the form of a=fingerprint in SDP */
    static CORE::CString ToFingerprintText( const UInt8* digest, UInt32 size );

    /** The digest of the text of ToFingerprintText(), case insensitive. @return the number of bytes, 0 when it is not valid */
    static UInt32 FromFingerprintText( const CORE::CString& text, UInt8* digest, UInt32 capacity );

    /** SHA-256 of data, 32 bytes */
    static void Sha256( const UInt8* data, UInt32 size, UInt8* digest );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CWEBRTCCRYPTO_H ? */
