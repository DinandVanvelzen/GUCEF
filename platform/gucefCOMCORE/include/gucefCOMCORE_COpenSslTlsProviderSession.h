/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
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

#ifndef GUCEF_COMCORE_COPENSSLTLSPROVIDERSESSION_H
#define GUCEF_COMCORE_COPENSSLTLSPROVIDERSESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_ITLSSESSION_H
#include "gucefCOMCORE_ITlsSession.h"
#define GUCEF_COMCORE_ITLSSESSION_H
#endif /* GUCEF_COMCORE_ITLSSESSION_H ? */

#ifndef GUCEF_COMCORE_CTLSSETTINGS_H
#include "gucefCOMCORE_CTlsSettings.h"
#define GUCEF_COMCORE_CTLSSETTINGS_H
#endif /* GUCEF_COMCORE_CTLSSETTINGS_H ? */

#ifndef GUCEF_COMCORE_CTLSSERVERSETTINGS_H
#include "gucefCOMCORE_CTlsServerSettings.h"
#define GUCEF_COMCORE_CTLSSERVERSETTINGS_H
#endif /* GUCEF_COMCORE_CTLSSERVERSETTINGS_H ? */

#ifndef GUCEF_COMCORE_COPENSSLTLSPROVIDERABI_H
#include "gucefCOMCORE_COpenSslTlsProviderAbi.h"
#define GUCEF_COMCORE_COPENSSLTLSPROVIDERABI_H
#endif /* GUCEF_COMCORE_COPENSSLTLSPROVIDERABI_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the sessions of one OpenSSL provider share: the loaded entry points, the contexts that hold the trust
 *  anchors and options per distinct settings, and the sessions kept for resumption. Shared (reference counted)
 *  by the provider and its sessions so a session never outlives what it needs.
 *
 *  Thread safety: contexts are made and looked up under a lock and used without one: OpenSSL 1.1.0 and later
 *  allow that and the sessions made from a context are used by one thread each. The error queue of OpenSSL is
 *  per thread: every call into the library is preceded by ERR_clear_error() and the queue is read on the same
 *  thread by the session.
 */
class GUCEF_COMCORE_EXPORT_CPP COpenSslTlsProviderState
{
    public:

    SOpenSslApi api;                /**< valid once the provider probed successfully, never changes after that */
    CORE::CString providerName;
    CORE::CString versionInfo;
    Int64 verifyTimeOverride;       /**< test hook: unix time the certificates are verified at, 0 for the clock */

    COpenSslTlsProviderState( void );
    ~COpenSslTlsProviderState();

    /**
     *  The context for the settings, made when it is first needed and kept while the CA file and CA directory of the
     *  settings stay as they were (GetTlsFileStamp()): making one costs milliseconds (the trust store is read). When one
     *  of them changed a new context replaces the one of the settings; sessions that are open keep the context they were
     *  made with. A changed file that cannot be used fails the connection, the previous authority is not trusted on.
     *  @param contextIdentity  set to what identifies the context that is returned: the key of the settings and the stamps
     *                          of the files it was made from. Sessions kept for resumption are kept under it, so that a
     *                          session of a context that was replaced is never resumed
     *  @return NULL with the error set when the settings cannot be used
     */
    void* AcquireContext( const CTlsSettings& settings, CTlsError& error, CORE::CString& contextIdentity );

    /**
     *  The context of a server for the settings: its certificate, key and ALPN. Made when it is first needed and made
     *  again when the certificate or key file changed; sessions that are open keep the context they were made with.
     *  @return NULL with the error set when the files cannot be used
     */
    void* AcquireServerContext( const CTlsServerSettings& settings, CTlsError& error );

    /** What identifies the context for the settings: the key of the settings and what the trust of the system takes from the environment (SSL_CERT_FILE, SSL_CERT_DIR) */
    static CORE::CString GetContextKey( const CTlsSettings& settings );

    /** Takes the session kept under the key out of the cache, NULL when there is none. The caller frees it or hands it to a connection */
    void* TakeResumableSession( const CORE::CString& key );

    /** Keeps a session (a reference the caller gives away) for a later connection, the oldest ones fall out beyond maxEntries */
    void StoreResumableSession( const CORE::CString& key, void* session, UInt32 maxEntries );

    UInt32 GetContextCount( void );

    UInt32 GetResumableSessionCount( void );

    /**
     *  The text of the error queue of the calling thread (empties it), the entries joined with " | ".
     *  firstReason, when given, gets the reason code of the first entry (ERR_GET_REASON), 0 when there is none
     */
    CORE::CString CollectErrors( int* firstReason = GUCEF_NULL ) const;

    private:

    COpenSslTlsProviderState( const COpenSslTlsProviderState& src );
    COpenSslTlsProviderState& operator=( const COpenSslTlsProviderState& src );

    void* CreateContext( const CTlsSettings& settings, CTlsError& error );
    void* CreateServerContext( const CTlsServerSettings& settings, CTlsError& error );
    static CORE::CString GetTrustFileStamp( const CTlsSettings& settings );
    bool LoadSystemTrust( void* ctx, CTlsError& error );

    private:

    typedef GUCEF::map< CORE::CString, void* > TVoidPtrMap;
    typedef GUCEF::vector< CORE::CString > TStringVector;

    struct SContextEntry
    {
        CORE::CString fileStamp;        /**< GetTlsFileStamp() of the files the context was made from */
        void* ctx;
    };
    typedef GUCEF::map< CORE::CString, SContextEntry > TContextMap;
    typedef GUCEF::vector< CORE::CDynamicBuffer* > TBufferPtrVector;

    MT::CMutex m_lock;
    TContextMap m_contexts;             /**< client contexts, one per context key: a changed file replaces the entry */
    TVoidPtrMap m_resumable;
    TStringVector m_resumableOrder;     /**< oldest first */

    TContextMap m_serverContexts;
    TBufferPtrVector m_alpnLists;       /**< the ALPN lists of the server contexts in wire format, the argument of their selection callback: kept as long as this object */
};

typedef CORE::CTSharedPtr< COpenSslTlsProviderState, MT::CMutex > TOpenSslStatePtr;

/*-------------------------------------------------------------------------*/

/**
 *  A connection of the OpenSSL provider, the client or the server side: the SSL object with two memory BIOs,
 *  ciphertext in and out through them, so it works for any segmentation of the stream and never touches a socket.
 */
class GUCEF_COMCORE_EXPORT_CPP COpenSslTlsProviderSession : public ITlsSession
{
    public:

    COpenSslTlsProviderSession( const TOpenSslStatePtr& state       ,
                                const CTlsSettings& settings        ,
                                const CORE::CString& serverName     );

    /** The server side of a connection a client made */
    COpenSslTlsProviderSession( const TOpenSslStatePtr& state       ,
                                const CTlsServerSettings& settings  );

    virtual ~COpenSslTlsProviderSession() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the SSL object. @return false with the error set when that fails */
    bool Initialize( CTlsError& error );

    virtual bool Start( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ETlsState PushCiphertext( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ETlsState PushPlaintext( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PullCiphertext( CORE::CDynamicBuffer& out ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PullPlaintext( CORE::CDynamicBuffer& out ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ETlsState GetState( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void InitiateClose( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CTlsError& GetError( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CTlsSessionInfo& GetInfo( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void Advance( void );
    void ReadApplicationData( void );
    void OnEstablished( void );
    void Fail( int sslErrorCode, const char* whileDoing );
    void FailWith( ETlsErrorClass errorClass, const CORE::CString& message );
    void ClassifyCertificateFailure( long verifyResult );
    CORE::CString GetCertificateDate( void* peerCert, bool notAfter );
    CORE::CString GetPeerSubject( void* peerCert );
    CORE::CString GetResumptionKey( void ) const;
    void KeepSessionForResumption( void );

    private:

    TOpenSslStatePtr m_shared;
    CTlsSettings m_settings;
    CTlsServerSettings m_serverSettings;
    bool m_isServer;
    CORE::CString m_serverName;
    CORE::CString m_contextKey;
    bool m_isIpAddress;
    void* m_ssl;
    void* m_readBio;        /**< ciphertext from the peer goes in here, owned by m_ssl */
    void* m_writeBio;       /**< ciphertext for the peer comes out here, owned by m_ssl */
    ETlsState m_tlsState;
    CTlsError m_error;
    CTlsSessionInfo m_info;
    CORE::CDynamicBuffer m_plaintextOut;
    bool m_wasEstablished;
    bool m_shutdownSent;
    bool m_sessionKept;
    UInt64 m_startTicks;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_COPENSSLTLSPROVIDERSESSION_H ? */
