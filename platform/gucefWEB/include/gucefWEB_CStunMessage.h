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

#ifndef GUCEF_WEB_CSTUNMESSAGE_H
#define GUCEF_WEB_CSTUNMESSAGE_H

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
 *  The part of STUN (RFC 8489) that the connectivity checks of ICE (RFC 8445) use, from the side of the endpoint
 *  that answers them: reading a binding request, checking its short term credentials and building the answer.
 */
class GUCEF_WEB_PUBLIC_CPP CStunMessage
{
    public:

    static const UInt32 HeaderSize = 20;
    static const UInt32 MagicCookie = 0x2112A442;

    static const UInt16 BindingRequest = 0x0001;
    static const UInt16 BindingSuccessResponse = 0x0101;
    static const UInt16 BindingErrorResponse = 0x0111;

    static const UInt16 AttrUsername = 0x0006;
    static const UInt16 AttrMessageIntegrity = 0x0008;
    static const UInt16 AttrErrorCode = 0x0009;
    static const UInt16 AttrXorMappedAddress = 0x0020;
    static const UInt16 AttrPriority = 0x0024;
    static const UInt16 AttrUseCandidate = 0x0025;
    static const UInt16 AttrFingerprint = 0x8028;
    static const UInt16 AttrIceControlled = 0x8029;
    static const UInt16 AttrIceControlling = 0x802A;

    /** Whether the datagram looks like STUN (first two bits 0, magic cookie): to tell it from DTLS and SRTP (RFC 7983) */
    static bool LooksLikeStun( const UInt8* data, UInt32 size );

    CStunMessage( void );

    /** Reads a message. @return false when it is not well formed; the attributes of a message that is are available */
    bool Read( const UInt8* data, UInt32 size );

    UInt16 GetType( void ) const;
    const UInt8* GetTransactionId( void ) const;       /**< 12 bytes */
    bool HasUseCandidate( void ) const;
    bool HasPriority( void ) const;
    UInt32 GetPriority( void ) const;

    /** The USERNAME attribute: "<ufrag of the receiver>:<ufrag of the sender>" for an ICE check, empty when absent */
    const CORE::CString& GetUsername( void ) const;

    /** Whether the fingerprint attribute is there and right */
    bool HasValidFingerprint( void ) const;

    /** Whether there is a MESSAGE-INTEGRITY attribute and it is right for the password (the ICE password of the receiver) */
    bool HasValidIntegrity( const CORE::CString& password ) const;

    /**
     *  Builds the answer to a binding request: a success response with the address the request came from
     *  (XOR-MAPPED-ADDRESS, IPv4), authenticated with the password and ending in the fingerprint.
     *  @return the size written, 0 when capacity does not suffice
     */
    UInt32 BuildBindingSuccess( const CORE::CString& password, UInt32 sourceIPv4HostOrder, UInt16 sourcePort, UInt8* out, UInt32 capacity ) const;

    /** A binding error response with an error code, for example 401 for a failed check, without credentials */
    UInt32 BuildBindingError( UInt16 code, const char* reason, UInt8* out, UInt32 capacity ) const;

    /**
     *  A binding request as the controlling side sends it (for tests and for an agent that checks too): username,
     *  priority, optionally use-candidate, integrity with the password of the peer and fingerprint
     */
    static UInt32 BuildBindingRequest( const UInt8* transactionId12, const CORE::CString& username, const CORE::CString& peerPassword,
                                       UInt32 priority, bool useCandidate, UInt8* out, UInt32 capacity );

    private:

    struct SAttr
    {
        UInt16 type;
        UInt16 length;
        UInt32 offset;      /**< of the value in the message */
    };

    static const UInt32 MaxAttrs = 24;

    const SAttr* Find( UInt16 type ) const;

    private:

    UInt8 m_message[ 1500 ];
    UInt32 m_size;
    UInt16 m_type;
    UInt8 m_transactionId[ 12 ];
    SAttr m_attrs[ MaxAttrs ];
    UInt32 m_attrCount;
    CORE::CString m_username;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CSTUNMESSAGE_H ? */
