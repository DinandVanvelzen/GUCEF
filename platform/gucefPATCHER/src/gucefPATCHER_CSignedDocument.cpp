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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPATCHER_CSignedDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CSignedDocument::DomainPrefix = "gucef-patcher-v1";
const char* CSignedDocument::SignatureFileHeader = "gucef-patcher-sig-v1";
const UInt32 CSignedDocument::SignatureSize;
const UInt32 CSignedDocument::PrivateKeySeedSize;
const UInt32 CSignedDocument::DefaultMaxDocumentSize;
const UInt32 CSignedDocument::MaxSignatureFileSize;

static const UInt32 KeyIdHexDigits = CTrustedKeySet::KeyIdSize * 2;
static const UInt32 SignatureHexDigits = CSignedDocument::SignatureSize * 2;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The next line of the text from the offset: the bytes up to LF, without a CR before it. False at the end of the
 *  text. A line is taken only as text of visible ASCII
 */
static bool
NextLine( const char* text, UInt32 size, UInt32& offset, CORE::CString& line )
{GUCEF_TRACE;

    if ( offset >= size )
        return false;
    UInt32 start = offset;
    UInt32 end = offset;
    while ( end < size && '\n' != text[ end ] )
        ++end;
    offset = end < size ? end + 1 : end;
    if ( end > start && '\r' == text[ end - 1 ] )
        --end;
    for ( UInt32 i=start; i<end; ++i )
        if ( text[ i ] < 0x20 || text[ i ] > 0x7E )
            return false;
    line.Set( text + start, end - start );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The value of a "<name> <value>" line */
static bool
TakeField( const CORE::CString& line, const char* name, CORE::CString& value )
{GUCEF_TRACE;

    UInt32 nameLength = (UInt32) strlen( name );
    const char* chars = line.C_String();
    UInt32 lineLength = line.ByteSize() > 0 ? line.ByteSize() - 1 : 0;
    if ( GUCEF_NULL == chars || lineLength <= nameLength + 1 || 0 != strncmp( chars, name, nameLength ) || ' ' != chars[ nameLength ] )
        return false;
    value.Set( chars + nameLength + 1, lineLength - nameLength - 1 );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSignedDocument::CSignedDocument( void )
    : m_document()
    , m_keyId()
    , m_signatureHex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSignedDocument::CSignedDocument( const CSignedDocument& src )
    : m_document( src.m_document )
    , m_keyId( src.m_keyId )
    , m_signatureHex( src.m_signatureHex )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSignedDocument::~CSignedDocument()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSignedDocument&
CSignedDocument::operator=( const CSignedDocument& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_document = src.m_document;
        m_keyId = src.m_keyId;
        m_signatureHex = src.m_signatureHex;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const char*
CSignedDocument::DocumentKindToString( TDocumentKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case DOCUMENTKIND_MANIFEST:     return "manifest";
        case DOCUMENTKIND_POINTER:      return "pointer";
        case DOCUMENTKIND_CATALOGUE:    return "catalogue";
        case DOCUMENTKIND_KEYSTATEMENT: return "keystatement";
        case DOCUMENTKIND_CONTENT:      return "content";
        default:                        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSignedDocument::DocumentKindFromString( const CORE::CString& text, TDocumentKind& kind )
{GUCEF_TRACE;

    if ( "manifest" == text )
        kind = DOCUMENTKIND_MANIFEST;
    else
    if ( "pointer" == text )
        kind = DOCUMENTKIND_POINTER;
    else
    if ( "catalogue" == text )
        kind = DOCUMENTKIND_CATALOGUE;
    else
    if ( "keystatement" == text )
        kind = DOCUMENTKIND_KEYSTATEMENT;
    else
    if ( "content" == text )
        kind = DOCUMENTKIND_CONTENT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CSignedDocument::VerifyResultToString( TVerifyResult result )
{GUCEF_TRACE;

    switch ( result )
    {
        case VERIFY_OK:                     return "verified";
        case VERIFY_NO_CODEC:               return "no ed25519 signature codec";
        case VERIFY_UNKNOWN_KEY:            return "unknown key";
        case VERIFY_KEY_NOT_VALID:          return "key not valid at this time";
        case VERIFY_BAD_SIGNATURE:          return "bad signature";
        case VERIFY_MALFORMED_ENVELOPE:     return "malformed envelope";
        case VERIFY_DOCUMENT_TOO_LARGE:     return "document too large";
        case VERIFY_KEY_REVOKED:            return "key revoked";
        default:                            return "unknown result";
    }
}

/*-------------------------------------------------------------------------*/

bool
CSignedDocument::BuildSignedBytes( TDocumentKind kind, const void* document, UInt32 documentSize, CORE::CDynamicBuffer& signedBytes )
{GUCEF_TRACE;

    const char* kindText = DocumentKindToString( kind );
    if ( GUCEF_NULL == kindText || ( GUCEF_NULL == document && documentSize > 0 ) )
        return false;
    UInt32 prefixSize = (UInt32) strlen( DomainPrefix );
    UInt32 kindSize = (UInt32) strlen( kindText );
    if ( documentSize > GUCEF_UINT32MAX - prefixSize - kindSize - 2 )
        return false;

    static const char separator = '\0';
    signedBytes.Clear( true );
    signedBytes.SetBufferSize( prefixSize + 1 + kindSize + 1 + documentSize );
    signedBytes.Append( DomainPrefix, prefixSize );
    signedBytes.Append( &separator, 1 );
    signedBytes.Append( kindText, kindSize );
    signedBytes.Append( &separator, 1 );
    if ( documentSize > 0 )
        signedBytes.Append( document, documentSize );
    return signedBytes.GetDataSize() == prefixSize + 1 + kindSize + 1 + documentSize;
}

/*-------------------------------------------------------------------------*/

void
CSignedDocument::SetDocument( const void* document, UInt32 documentSize )
{GUCEF_TRACE;

    m_document.Clear( true );
    if ( GUCEF_NULL != document && documentSize > 0 )
        m_document.Append( document, documentSize );
    m_keyId.Clear();
    m_signatureHex.Clear();
}

/*-------------------------------------------------------------------------*/

void
CSignedDocument::SetDocument( const CORE::CDynamicBuffer& document )
{GUCEF_TRACE;

    SetDocument( document.GetConstBufferPtr(), document.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CSignedDocument::GetDocument( void ) const
{GUCEF_TRACE;

    return m_document;
}

/*-------------------------------------------------------------------------*/

void
CSignedDocument::SetSignature( const CORE::CString& keyId, const CORE::CString& signatureHex )
{GUCEF_TRACE;

    m_keyId = keyId;
    m_signatureHex = signatureHex;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSignedDocument::GetKeyId( void ) const
{GUCEF_TRACE;

    return m_keyId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSignedDocument::GetSignatureHex( void ) const
{GUCEF_TRACE;

    return m_signatureHex;
}

/*-------------------------------------------------------------------------*/

bool
CSignedDocument::Sign( TDocumentKind kind, const UInt8* privateKeySeed )
{GUCEF_TRACE;

    m_keyId.Clear();
    m_signatureHex.Clear();
    if ( GUCEF_NULL == privateKeySeed )
        return false;

    CORE::CDynamicBuffer signedBytes;
    if ( !BuildSignedBytes( kind, m_document.GetConstBufferPtr(), m_document.GetDataSize(), signedBytes ) )
        return false;

    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    UInt8 signature[ SignatureSize ];
    if ( !DRN::CDRNCrypto::GetSignaturePublicKey( privateKeySeed, publicKey ) ||
         !DRN::CDRNCrypto::Sign( privateKeySeed, signedBytes.GetConstBufferPtr(), signedBytes.GetDataSize(), signature ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSignedDocument: cannot sign a " << DocumentKindToString( kind ) << ", is the ed25519 signature codec there?" );
        return false;
    }
    m_keyId = CTrustedKeySet::ComputeKeyId( publicKey );
    m_signatureHex = CORE::ConvertBytesToLowerHexString( signature, SignatureSize );
    return true;
}

/*-------------------------------------------------------------------------*/

CSignedDocument::TVerifyResult
CSignedDocument::Verify( TDocumentKind expectedKind          ,
                         const CTrustedKeySet& trustedKeys   ,
                         UInt64 atUtc                        ,
                         UInt32 maxDocumentSize              ) const
{GUCEF_TRACE;

    if ( m_document.GetDataSize() > maxDocumentSize )
        return VERIFY_DOCUMENT_TOO_LARGE;
    if ( GUCEF_NULL == DocumentKindToString( expectedKind )                             ||
         !CORE::IsLowerHexDigest( m_keyId, KeyIdHexDigits )                  ||
         !CORE::IsLowerHexDigest( m_signatureHex, SignatureHexDigits )       )
        return VERIFY_MALFORMED_ENVELOPE;

    const CTrustedKeySet::STrustedKey* key = trustedKeys.FindKey( m_keyId );
    if ( GUCEF_NULL == key )
        return VERIFY_UNKNOWN_KEY;
    if ( key->IsRevokedAt( atUtc ) )
        return VERIFY_KEY_REVOKED;
    if ( !key->IsValidAt( atUtc ) )
        return VERIFY_KEY_NOT_VALID;
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() )
        return VERIFY_NO_CODEC;

    UInt8 signature[ SignatureSize ];
    if ( !DRN::CDRNCrypto::FromHex( m_signatureHex, signature, SignatureSize ) )
        return VERIFY_MALFORMED_ENVELOPE;
    CORE::CDynamicBuffer signedBytes;
    if ( !BuildSignedBytes( expectedKind, m_document.GetConstBufferPtr(), m_document.GetDataSize(), signedBytes ) )
        return VERIFY_MALFORMED_ENVELOPE;
    if ( !DRN::CDRNCrypto::Verify( key->publicKey, signedBytes.GetConstBufferPtr(), signedBytes.GetDataSize(), signature ) )
        return VERIFY_BAD_SIGNATURE;
    return VERIFY_OK;
}

/*-------------------------------------------------------------------------*/

bool
CSignedDocument::SerializeSignatureFile( CORE::CDynamicBuffer& signatureFile ) const
{GUCEF_TRACE;

    if ( !CORE::IsLowerHexDigest( m_keyId, KeyIdHexDigits ) || !CORE::IsLowerHexDigest( m_signatureHex, SignatureHexDigits ) )
        return false;
    CORE::CString text = SignatureFileHeader;
    text += "\nkey ";
    text += m_keyId;
    text += "\nsig ";
    text += m_signatureHex;
    text += '\n';
    signatureFile.Clear( true );
    signatureFile.Append( text.C_String(), ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSignedDocument::DeserializeSignatureFile( const void* signatureFile, UInt32 signatureFileSize )
{GUCEF_TRACE;

    m_keyId.Clear();
    m_signatureHex.Clear();
    if ( GUCEF_NULL == signatureFile || 0 == signatureFileSize || signatureFileSize > MaxSignatureFileSize )
        return false;

    const char* text = static_cast< const char* >( signatureFile );
    UInt32 offset = 0;
    CORE::CString header;
    CORE::CString keyLine;
    CORE::CString signatureLine;
    if ( !NextLine( text, signatureFileSize, offset, header )        ||
         !NextLine( text, signatureFileSize, offset, keyLine )       ||
         !NextLine( text, signatureFileSize, offset, signatureLine ) ||
         offset != signatureFileSize                                 ||
         header != SignatureFileHeader                               )
        return false;

    CORE::CString keyId;
    CORE::CString signatureHex;
    if ( !TakeField( keyLine, "key", keyId ) || !TakeField( signatureLine, "sig", signatureHex ) )
        return false;
    if ( !CORE::IsLowerHexDigest( keyId, KeyIdHexDigits ) || !CORE::IsLowerHexDigest( signatureHex, SignatureHexDigits ) )
        return false;
    m_keyId = keyId;
    m_signatureHex = signatureHex;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
