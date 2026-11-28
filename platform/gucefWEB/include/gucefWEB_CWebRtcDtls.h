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

#ifndef GUCEF_WEB_CWEBRTCDTLS_H
#define GUCEF_WEB_CWEBRTCDTLS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#include "gucefCOMCORE_COpenSslTlsProvider.h"
#define GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#endif /* GUCEF_COMCORE_COPENSSLTLSPROVIDER_H ? */

#ifndef GUCEF_WEB_CSRTPCONTEXT_H
#include "gucefWEB_CSrtpContext.h"
#define GUCEF_WEB_CSRTPCONTEXT_H
#endif /* GUCEF_WEB_CSRTPCONTEXT_H ? */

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
 *  The identity of a WebRTC endpoint: a certificate with a key made for the occasion (the peer trusts it through the
 *  fingerprint in the signaling, not through a CA), and the DTLS settings every connection of the endpoint shares.
 *  Uses the OpenSSL 3 that the TLS provider of gucefCOMCORE loaded; the provider has to outlive this object.
 *  Thread safe once created.
 */
class GUCEF_WEB_PUBLIC_CPP CWebRtcDtlsContext
{
    public:

    /** @return NULL with the reason in error when OpenSSL 3 is not available or the certificate cannot be made */
    static CWebRtcDtlsContext* Create( const COMCORE::COpenSslTlsProvider& provider, CORE::CString& error );

    ~CWebRtcDtlsContext();

    /** SHA-256 of the certificate, "AB:CD:..." as in a=fingerprint */
    const CORE::CString& GetFingerprint( void ) const;

    const COMCORE::SOpenSslApi& GetApi( void ) const;
    void* GetSslContext( void ) const;

    private:

    CWebRtcDtlsContext( const COMCORE::SOpenSslApi& api );
    CWebRtcDtlsContext( const CWebRtcDtlsContext& src );
    CWebRtcDtlsContext& operator=( const CWebRtcDtlsContext& src );

    private:

    const COMCORE::SOpenSslApi& m_api;
    void* m_ctx;
    void* m_x509;
    void* m_key;
    CORE::CString m_fingerprint;
};

/**
 *  One DTLS association (RFC 6347 with the use_srtp extension of RFC 5764) over datagrams the caller moves: input
 *  goes in with FeedDatagram(), what has to be sent comes out of TakeDatagrams(). No sockets, no threads, so the
 *  caller decides how it is driven. Not thread safe.
 */
class GUCEF_WEB_PUBLIC_CPP CWebRtcDtlsTransport
{
    public:

    /** @param isClient the DTLS role: the client sends the first flight (a=setup:active) */
    CWebRtcDtlsTransport( CWebRtcDtlsContext& context, bool isClient );
    ~CWebRtcDtlsTransport();

    /** The fingerprint the certificate of the peer has to have (from its SDP). Without it the handshake is refused. */
    void SetExpectedRemoteFingerprint( const CORE::CString& sha256Fingerprint );

    /** Begins the handshake: for the client this produces the first flight */
    bool Start( void );

    /** One datagram that arrived, DTLS records. @return false when the association failed (see GetError()) */
    bool FeedDatagram( const UInt8* data, UInt32 size );

    /** Retransmits a flight that was not answered in time; call every 50 ms or so until established */
    void HandleTimeout( void );

    /** The datagrams to send now, one per DTLS record so none is larger than the MTU */
    void TakeDatagrams( GUCEF::vector< GUCEF::vector< UInt8 > >& datagrams );

    bool IsEstablished( void ) const;
    bool HasFailed( void ) const;
    const CORE::CString& GetError( void ) const;

    /** After the handshake: the SRTP contexts for what we send and what we receive */
    bool GetSrtpContexts( CSrtpContext& sending, CSrtpContext& receiving ) const;

    /** Sends close_notify; the datagram is available from TakeDatagrams() */
    void Close( void );

    private:

    void Pump( void );
    void Fail( const char* what );
    bool VerifyPeer( void );

    private:

    CWebRtcDtlsContext& m_context;
    void* m_ssl;
    void* m_readBio;
    void* m_writeBio;
    bool m_isClient;
    bool m_established;
    bool m_failed;
    bool m_peerVerified;
    CORE::CString m_expectedFingerprint;
    CORE::CString m_error;
    UInt8 m_srtpKeys[ 60 ];
    GUCEF::vector< GUCEF::vector< UInt8 > > m_pending;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CWEBRTCDTLS_H ? */
