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
#include <stdio.h>

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#include "gucefWEB_CWebRtcDtls.h"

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

/** WebRTC authenticates the peer by the fingerprint in the signaling, the chain is not checked */
static int
AcceptAnyCertificate( int preverifyOk, void* storeContext )
{
    return 1;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
LastOpenSslError( const COMCORE::SOpenSslApi& api )
{
    CORE::CString text;
    unsigned long e;
    while ( 0 != ( e = api.ERR_get_error() ) )
    {
        char buffer[ 256 ];
        api.ERR_error_string_n( e, buffer, sizeof( buffer ) );
        if ( !text.IsNULLOrEmpty() )
            text += "; ";
        text += buffer;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FingerprintOf( const COMCORE::SOpenSslApi& api, const void* x509 )
{
    int der = api.i2d_X509( x509, GUCEF_NULL );
    if ( der <= 0 )
        return CORE::CString();
    GUCEF::vector< UInt8 > buffer( (size_t) der );
    UInt8* p = &buffer[ 0 ];
    api.i2d_X509( x509, &p );
    UInt8 digest[ 32 ];
    CWebRtcCrypto::Sha256( &buffer[ 0 ], (UInt32) der, digest );
    return CWebRtcCrypto::ToFingerprintText( digest, 32 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWebRtcDtlsContext::CWebRtcDtlsContext( const COMCORE::SOpenSslApi& api )
    : m_api( api )
    , m_ctx( GUCEF_NULL )
    , m_x509( GUCEF_NULL )
    , m_key( GUCEF_NULL )
    , m_fingerprint()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CWebRtcDtlsContext::~CWebRtcDtlsContext()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_ctx )
        m_api.SSL_CTX_free( m_ctx );
    if ( GUCEF_NULL != m_x509 )
        m_api.X509_free( m_x509 );
    if ( GUCEF_NULL != m_key )
        m_api.EVP_PKEY_free( m_key );
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CWebRtcDtlsContext::GetFingerprint( void ) const { return m_fingerprint; }
const COMCORE::SOpenSslApi& CWebRtcDtlsContext::GetApi( void ) const { return m_api; }
void* CWebRtcDtlsContext::GetSslContext( void ) const { return m_ctx; }

/*-------------------------------------------------------------------------*/

CWebRtcDtlsContext*
CWebRtcDtlsContext::Create( const COMCORE::COpenSslTlsProvider& provider, CORE::CString& error )
{GUCEF_TRACE;

    const COMCORE::SOpenSslApi* api = provider.GetApi();
    if ( GUCEF_NULL == api )
    {
        CORE::CString whyNot;
        provider.IsAvailable( whyNot );
        error = "OpenSSL is not available: " + whyNot;
        return GUCEF_NULL;
    }
    if ( !api->HasDtls() || api->versionNumber < COMCORE::OSSL_VERSION_NUMBER_3 )
    {
        error = "WebRTC needs OpenSSL 3 (DTLS-SRTP and certificate generation), found " + provider.GetVersionInfo();
        return GUCEF_NULL;
    }

    CWebRtcDtlsContext* context = GUCEF_NEW CWebRtcDtlsContext( *api );
    const COMCORE::SOpenSslApi& a = *api;
    a.ERR_clear_error();

    // a key and a certificate that live for a year, subject and issuer the same random name
    context->m_key = a.EVP_PKEY_Q_keygen( GUCEF_NULL, GUCEF_NULL, "EC", "P-256" );
    context->m_x509 = a.X509_new();
    bool ok = GUCEF_NULL != context->m_key && GUCEF_NULL != context->m_x509;
    if ( ok )
    {
        char name[ 32 ];
        UInt32 id = CORE::CRandom::GetRandomUInt32( 1, 0x7FFFFFFF );
        snprintf( name, sizeof( name ), "gucef-%08llx", (unsigned long long) id );

        void* x = context->m_x509;
        ok = 1 == a.X509_set_version( x, 2 ) &&
             1 == a.ASN1_INTEGER_set( a.X509_get_serialNumber( x ), (long) id ) &&
             GUCEF_NULL != a.X509_gmtime_adj( a.X509_getm_notBefore( x ), -3600 ) &&
             GUCEF_NULL != a.X509_gmtime_adj( a.X509_getm_notAfter( x ), 365L * 24 * 3600 ) &&
             1 == a.X509_set_pubkey( x, context->m_key ) &&
             1 == a.X509_NAME_add_entry_by_txt( a.X509_get_subject_name( x ), "CN", COMCORE::OSSL_MBSTRING_ASC, (const unsigned char*) name, -1, -1, 0 ) &&
             1 == a.X509_set_issuer_name( x, a.X509_get_subject_name( x ) ) &&
             0 != a.X509_sign( x, context->m_key, a.EVP_sha256() );
    }
    if ( ok )
    {
        context->m_ctx = a.SSL_CTX_new( a.DTLS_method() );
        ok = GUCEF_NULL != context->m_ctx;
    }
    if ( ok )
    {
        void* ctx = context->m_ctx;
        a.SSL_CTX_ctrl( ctx, COMCORE::OSSL_SSL_CTRL_SET_MIN_PROTO_VERSION, COMCORE::OSSL_DTLS1_2_VERSION, GUCEF_NULL );
        a.SSL_CTX_ctrl( ctx, COMCORE::OSSL_SSL_CTRL_SET_READ_AHEAD, 1, GUCEF_NULL );
        a.SetOptions( ctx, COMCORE::OSSL_SSL_OP_NO_QUERY_MTU );
        a.SSL_CTX_set_verify( ctx, COMCORE::OSSL_SSL_VERIFY_PEER, (void*) &AcceptAnyCertificate );
        // returns 0 on success
        ok = 0 == a.SSL_CTX_set_tlsext_use_srtp( ctx, "SRTP_AES128_CM_SHA1_80" ) &&
             1 == a.SSL_CTX_use_certificate( ctx, context->m_x509 ) &&
             1 == a.SSL_CTX_use_PrivateKey( ctx, context->m_key );
    }
    if ( !ok )
    {
        error = "Cannot set up DTLS: " + LastOpenSslError( a );
        GUCEF_DELETE context;
        return GUCEF_NULL;
    }
    context->m_fingerprint = FingerprintOf( a, context->m_x509 );
    return context;
}

/*-------------------------------------------------------------------------*/

CWebRtcDtlsTransport::CWebRtcDtlsTransport( CWebRtcDtlsContext& context, bool isClient )
    : m_context( context )
    , m_ssl( GUCEF_NULL )
    , m_readBio( GUCEF_NULL )
    , m_writeBio( GUCEF_NULL )
    , m_isClient( isClient )
    , m_established( false )
    , m_failed( false )
    , m_peerVerified( false )
    , m_expectedFingerprint()
    , m_error()
    , m_pending()
{GUCEF_TRACE;

    memset( m_srtpKeys, 0, sizeof( m_srtpKeys ) );
}

/*-------------------------------------------------------------------------*/

CWebRtcDtlsTransport::~CWebRtcDtlsTransport()
{GUCEF_TRACE;

    // SSL_free frees the BIOs that are set on it
    if ( GUCEF_NULL != m_ssl )
        m_context.GetApi().SSL_free( m_ssl );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::SetExpectedRemoteFingerprint( const CORE::CString& sha256Fingerprint )
{GUCEF_TRACE;

    m_expectedFingerprint = sha256Fingerprint;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcDtlsTransport::Start( void )
{GUCEF_TRACE;

    const COMCORE::SOpenSslApi& a = m_context.GetApi();
    a.ERR_clear_error();
    m_ssl = a.SSL_new( m_context.GetSslContext() );
    m_readBio = a.BIO_new( a.BIO_s_mem() );
    m_writeBio = a.BIO_new( a.BIO_s_mem() );
    if ( GUCEF_NULL == m_ssl || GUCEF_NULL == m_readBio || GUCEF_NULL == m_writeBio )
    {
        Fail( "cannot create the DTLS session" );
        return false;
    }
    a.SSL_set_bio( m_ssl, m_readBio, m_writeBio );
    a.SSL_ctrl( m_ssl, COMCORE::OSSL_SSL_CTRL_SET_MTU, 1200, GUCEF_NULL );
    if ( m_isClient )
        a.SSL_set_connect_state( m_ssl );
    else
        a.SSL_set_accept_state( m_ssl );
    Pump();
    return !m_failed;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::Fail( const char* what )
{GUCEF_TRACE;

    m_failed = true;
    m_error = what;
    CORE::CString detail = LastOpenSslError( m_context.GetApi() );
    if ( !detail.IsNULLOrEmpty() )
        m_error += ": " + detail;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcDtlsTransport::VerifyPeer( void )
{GUCEF_TRACE;

    const COMCORE::SOpenSslApi& a = m_context.GetApi();
    void* cert = a.PeerCertificate( m_ssl );
    if ( GUCEF_NULL == cert )
        return false;
    CORE::CString actual = FingerprintOf( a, cert );
    a.X509_free( cert );

    // case insensitive comparison of the hexadecimal text
    UInt8 expected[ 32 ], got[ 32 ];
    UInt32 expectedSize = CWebRtcCrypto::FromFingerprintText( m_expectedFingerprint, expected, 32 );
    UInt32 gotSize = CWebRtcCrypto::FromFingerprintText( actual, got, 32 );
    return 32 == expectedSize && 32 == gotSize && CWebRtcCrypto::ConstantTimeEquals( expected, got, 32 );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::Pump( void )
{GUCEF_TRACE;

    if ( m_failed || GUCEF_NULL == m_ssl )
        return;
    const COMCORE::SOpenSslApi& a = m_context.GetApi();

    if ( !m_established )
    {
        a.ERR_clear_error();
        int r = a.SSL_do_handshake( m_ssl );
        if ( 1 == r )
        {
            if ( !VerifyPeer() )
                Fail( "the certificate of the peer does not have the fingerprint of its description" );
            else
            {
                const void* profile = a.SSL_get_selected_srtp_profile( m_ssl );
                if ( GUCEF_NULL == profile )
                    Fail( "no SRTP profile was negotiated" );
                else if ( 1 != a.SSL_export_keying_material( m_ssl, m_srtpKeys, sizeof( m_srtpKeys ), "EXTRACTOR-dtls_srtp", 19, GUCEF_NULL, 0, 0 ) )
                    Fail( "cannot export the SRTP keys" );
                else
                    m_established = true;
            }
        }
        else
        {
            int err = a.SSL_get_error( m_ssl, r );
            if ( err != COMCORE::OSSL_SSL_ERROR_WANT_READ && err != COMCORE::OSSL_SSL_ERROR_WANT_WRITE )
                Fail( "DTLS handshake failed" );
        }
    }
    else
    {
        // application data is not used; reading processes alerts such as close_notify
        UInt8 scratch[ 256 ];
        a.ERR_clear_error();
        int r = a.SSL_read( m_ssl, scratch, sizeof( scratch ) );
        if ( r <= 0 )
        {
            int err = a.SSL_get_error( m_ssl, r );
            if ( err == COMCORE::OSSL_SSL_ERROR_ZERO_RETURN )
            {
                m_established = false;
                m_failed = true;
                m_error = "the peer closed the DTLS association";
            }
        }
    }

    // take what OpenSSL wants to send, one DTLS record per datagram (13 byte header, 2 byte length at the end)
    int pending;
    while ( ( pending = (int) a.BIO_ctrl( m_writeBio, COMCORE::OSSL_BIO_CTRL_PENDING, 0, GUCEF_NULL ) ) > 0 )
    {
        GUCEF::vector< UInt8 > chunk( (size_t) pending );
        int n = a.BIO_read( m_writeBio, &chunk[ 0 ], pending );
        if ( n <= 0 )
            break;
        chunk.resize( (size_t) n );
        size_t pos = 0;
        while ( pos < chunk.size() )
        {
            size_t recordSize = chunk.size() - pos;
            if ( recordSize >= 13 )
            {
                size_t length = ( (size_t) chunk[ pos + 11 ] << 8 ) | chunk[ pos + 12 ];
                if ( 13 + length <= recordSize )
                    recordSize = 13 + length;
            }
            m_pending.push_back( GUCEF::vector< UInt8 >( chunk.begin() + pos, chunk.begin() + pos + recordSize ) );
            pos += recordSize;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcDtlsTransport::FeedDatagram( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( m_failed || GUCEF_NULL == m_ssl )
        return false;
    m_context.GetApi().BIO_write( m_readBio, data, (int) size );
    Pump();
    return !m_failed;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::HandleTimeout( void )
{GUCEF_TRACE;

    if ( m_failed || m_established || GUCEF_NULL == m_ssl )
        return;
    m_context.GetApi().SSL_ctrl( m_ssl, COMCORE::OSSL_DTLS_CTRL_HANDLE_TIMEOUT, 0, GUCEF_NULL );
    Pump();
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::TakeDatagrams( GUCEF::vector< GUCEF::vector< UInt8 > >& datagrams )
{GUCEF_TRACE;

    datagrams.swap( m_pending );
    m_pending.clear();
}

/*-------------------------------------------------------------------------*/

bool CWebRtcDtlsTransport::IsEstablished( void ) const { return m_established; }
bool CWebRtcDtlsTransport::HasFailed( void ) const { return m_failed; }
const CORE::CString& CWebRtcDtlsTransport::GetError( void ) const { return m_error; }

/*-------------------------------------------------------------------------*/

bool
CWebRtcDtlsTransport::GetSrtpContexts( CSrtpContext& sending, CSrtpContext& receiving ) const
{GUCEF_TRACE;

    if ( !m_established )
        return false;

    // RFC 5764 4.2: client key, server key, client salt, server salt
    const UInt8* clientKey = m_srtpKeys;
    const UInt8* serverKey = m_srtpKeys + 16;
    const UInt8* clientSalt = m_srtpKeys + 32;
    const UInt8* serverSalt = m_srtpKeys + 46;
    if ( m_isClient )
    {
        sending.SetMasterKey( clientKey, clientSalt );
        receiving.SetMasterKey( serverKey, serverSalt );
    }
    else
    {
        sending.SetMasterKey( serverKey, serverSalt );
        receiving.SetMasterKey( clientKey, clientSalt );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcDtlsTransport::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_ssl && m_established )
    {
        m_context.GetApi().SSL_shutdown( m_ssl );
        Pump();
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
