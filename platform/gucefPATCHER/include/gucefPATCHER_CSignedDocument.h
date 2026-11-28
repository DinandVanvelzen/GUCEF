/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A signed release document (design section 5.4): the document bytes as published, the key id of the signing key and
 *  the Ed25519 signature. The signature covers the bytes as given, never a re-serialisation, so the data store codec
 *  of the document does not matter to verification. The signed bytes are
 *
 *      "gucef-patcher-v1" 0x00 <kind> 0x00 <document bytes>
 *
 *  with kind "manifest", "pointer", "catalogue", "keystatement" or "content": a signature over one kind of document never verifies as another.
 *  An unverifiable document is to be refused before it is parsed beyond this envelope.
 *
 *  The key id and the signature are published beside the document as <document>.sig, in a fixed text form:
 *
 *      gucef-patcher-sig-v1
 *      key <16 lower case hex digits>
 *      sig <128 lower case hex digits>
 *
 *  Ed25519 comes from the "ed25519" SignatureCodec of the codec registry (codecspluginMONOCYPHER) through
 *  DRN::CDRNCrypto. Without that codec signing fails and verification reports VERIFY_NO_CODEC.
 */
class GUCEF_PATCHER_EXPORT_CPP CSignedDocument
{
    public:

    enum TDocumentKind
    {
        DOCUMENTKIND_MANIFEST = 1   ,
        DOCUMENTKIND_POINTER        ,
        DOCUMENTKIND_CATALOGUE      ,
        DOCUMENTKIND_KEYSTATEMENT   ,   /**< a statement about the keys that are trusted (CKeyStatement) */
        DOCUMENTKIND_CONTENT            /**< the art and news pack of a launcher (gucefPRODMAN CContentPack) */
    };

    /** Why a document was refused, VERIFY_OK when it was not */
    enum TVerifyResult
    {
        VERIFY_OK = 0                   ,
        VERIFY_NO_CODEC                 ,   /**< no "ed25519" signature codec is registered */
        VERIFY_UNKNOWN_KEY              ,   /**< the key id names no trusted key */
        VERIFY_KEY_NOT_VALID            ,   /**< the key is trusted, but not at the time of verification */
        VERIFY_BAD_SIGNATURE            ,   /**< the signature is not one of the key over these bytes of this kind */
        VERIFY_MALFORMED_ENVELOPE       ,   /**< no or a malformed key id or signature, or an unknown kind */
        VERIFY_DOCUMENT_TOO_LARGE       ,   /**< more bytes than the caller allows */
        VERIFY_KEY_REVOKED                  /**< the key is trusted, but a statement has revoked it for this time */
    };

    static const char* DomainPrefix;                    /**< "gucef-patcher-v1" */
    static const char* SignatureFileHeader;             /**< "gucef-patcher-sig-v1" */
    static const UInt32 SignatureSize = 64;
    static const UInt32 PrivateKeySeedSize = 32;        /**< the RFC 8032 seed */
    static const UInt32 DefaultMaxDocumentSize = 256 * 1024 * 1024;
    static const UInt32 MaxSignatureFileSize = 1024;

    CSignedDocument( void );

    CSignedDocument( const CSignedDocument& src );

    ~CSignedDocument();

    CSignedDocument& operator=( const CSignedDocument& src );

    static const char* DocumentKindToString( TDocumentKind kind );

    static bool DocumentKindFromString( const CORE::CString& text, TDocumentKind& kind );

    static const char* VerifyResultToString( TVerifyResult result );

    /** The bytes the signature covers; false for an unknown kind */
    static bool BuildSignedBytes( TDocumentKind kind, const void* document, UInt32 documentSize, CORE::CDynamicBuffer& signedBytes );

    /** Takes a copy of the document bytes; the key id and signature are cleared */
    void SetDocument( const void* document, UInt32 documentSize );

    void SetDocument( const CORE::CDynamicBuffer& document );

    const CORE::CDynamicBuffer& GetDocument( void ) const;

    /** Sets the envelope as read from elsewhere; nothing is checked until Verify() */
    void SetSignature( const CORE::CString& keyId, const CORE::CString& signatureHex );

    const CORE::CString& GetKeyId( void ) const;

    const CORE::CString& GetSignatureHex( void ) const;

    /**
     *  The publisher side: signs the document as the given kind with the private key (the 32 byte Ed25519 seed) and sets
     *  the key id of its public key. False without the signature codec or for an unknown kind; the envelope is then cleared
     */
    bool Sign( TDocumentKind kind, const UInt8* privateKeySeed );

    /**
     *  Whether the document is of the expected kind and signed by a key of the set that is valid at the given time
     *  (milliseconds since 1970-01-01 UTC). Nothing of the document is parsed
     */
    TVerifyResult Verify( TDocumentKind expectedKind                        ,
                          const CTrustedKeySet& trustedKeys                 ,
                          UInt64 atUtc                                      ,
                          UInt32 maxDocumentSize = DefaultMaxDocumentSize   ) const;

    /** The text of the <document>.sig file; false when there is no well formed envelope to write */
    bool SerializeSignatureFile( CORE::CDynamicBuffer& signatureFile ) const;

    /**
     *  Reads the text of a <document>.sig file (lines end in LF or CR LF, the last one may have no end). False for
     *  anything else, the envelope is then cleared so verification reports VERIFY_MALFORMED_ENVELOPE
     */
    bool DeserializeSignatureFile( const void* signatureFile, UInt32 signatureFileSize );

    private:

    CORE::CDynamicBuffer m_document;
    CORE::CString m_keyId;
    CORE::CString m_signatureHex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */
