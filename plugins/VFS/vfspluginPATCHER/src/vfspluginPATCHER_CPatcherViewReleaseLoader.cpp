/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSDIGEST_H
#include "gucefVFS_CVfsDigest.h"
#define GUCEF_VFS_CVFSDIGEST_H
#endif /* GUCEF_VFS_CVFSDIGEST_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#include "gucefPATCHER_CReleaseValidationReport.h"
#define GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#endif /* GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#include "vfspluginPATCHER_CPatcherViewUriReader.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H
#include "vfspluginPATCHER_CPatcherViewKeyStatementSource.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#include "vfspluginPATCHER_CPatcherViewReleaseLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ::GUCEF::PATCHER::CSignedDocument          TSignedDocument;
typedef ::GUCEF::PATCHER::CChannelPointer          TChannelPointer;
typedef ::GUCEF::PATCHER::CReleaseManifest         TReleaseManifest;
typedef ::GUCEF::PATCHER::CReleaseComponent        TReleaseComponent;
typedef ::GUCEF::PATCHER::CReleaseFileEntry        TReleaseFileEntry;
typedef ::GUCEF::PATCHER::CRepositoryLayout        TRepositoryLayout;
typedef ::GUCEF::PATCHER::CReleaseDocumentRules    TDocumentRules;
typedef ::GUCEF::PATCHER::CReleaseValidationReport TValidationReport;
typedef ::GUCEF::PATCHER::CTrustedKeySet           TTrustedKeySet;

const char* SummaryFormatName = "gucef-patcher-release-view-v1";

/*-------------------------------------------------------------------------*/

bool
EndsWith( const CORE::CString& text, const CORE::CString& suffix )
{GUCEF_TRACE;

    const UInt32 textLength = VFS::CVfsRemotePath::GetByteCount( text );
    const UInt32 suffixLength = VFS::CVfsRemotePath::GetByteCount( suffix );
    return suffixLength <= textLength && 0 == ::memcmp( text.C_String() + ( textLength - suffixLength ), suffix.C_String(), suffixLength );
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;

    return a.GetDataSize() == b.GetDataSize() &&
           ( 0 == a.GetDataSize() || 0 == ::memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

/** The root of the repository (ending with '/') of a pointer that has the place of the layout, <root>/<product>/channels/<channel>.json; empty when it has another place */
CORE::CString
RepositoryRootOfPointerUri( const CORE::CString& pointerUri )
{GUCEF_TRACE;

    const UInt32 bytes = VFS::CVfsRemotePath::GetByteCount( pointerUri );
    const char* chars = pointerUri.C_String();
    // from the end: <channel>.json, "channels", <product>, then the root with its '/'
    Int32 slashes[ 3 ];
    UInt32 found = 0;
    for ( Int32 i = (Int32) bytes - 1; i >= 0 && found < 3; --i )
    {
        if ( '/' == chars[ i ] )
            slashes[ found++ ] = i;
    }
    if ( found < 3 )
        return CORE::CString::Empty;
    // slashes[ 0 ] before the file name, slashes[ 1 ] before "channels", slashes[ 2 ] before the product
    if ( 9 != slashes[ 0 ] - slashes[ 1 ] || 0 != ::memcmp( chars + slashes[ 1 ] + 1, "channels", 8 ) || slashes[ 2 ] + 1 >= slashes[ 1 ] )
        return CORE::CString::Empty;
    return CORE::CString( chars, (UInt32) slashes[ 2 ] + 1 );
}

/*-------------------------------------------------------------------------*/

/** Reads a signed document and its signature file and verifies it as the kind; nothing of the document is parsed */
CPatcherViewLoadResult
ReadDocument( const CORE::CString& documentUri, UInt32 maxBytes, const char* what, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    bool tooLarge = false;
    VFS::CVfsCallResult read = CPatcherViewUriReader::ReadWhole( documentUri, maxBytes, bytes, tooLarge );
    if ( tooLarge )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_DOCUMENT_TOO_LARGE, CORE::CString( "the " ) + what + " \"" + documentUri + "\" has more than the " +
                                       CORE::ToString( maxBytes ) + " bytes allowed (maxDocumentBytes)" );
    if ( !read.IsSuccess() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_FETCH_FAILED, CORE::CString( "the " ) + what + " cannot be read: " + read.message );
    return CPatcherViewLoadResult();
}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult
VerifyDocument( const CORE::CDynamicBuffer& bytes                ,
                const CORE::CString& documentUri                 ,
                const CORE::CString& signatureUri                ,
                TSignedDocument::TDocumentKind kind              ,
                const TTrustedKeySet& keys                       ,
                UInt64 nowUtc                                    ,
                UInt32 maxBytes                                  ,
                const char* what                                 )
{GUCEF_TRACE;

    CORE::CDynamicBuffer signatureFile;
    bool tooLarge = false;
    VFS::CVfsCallResult read = CPatcherViewUriReader::ReadWhole( signatureUri, TSignedDocument::MaxSignatureFileSize, signatureFile, tooLarge );
    if ( !read.IsSuccess() && !tooLarge )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_SIGNATURE_MISSING, CORE::CString( "the signature of the " ) + what + " \"" + documentUri +
                                       "\" cannot be read: " + read.message );

    TSignedDocument document;
    document.SetDocument( bytes );
    if ( tooLarge || !document.DeserializeSignatureFile( signatureFile.GetConstBufferPtr(), signatureFile.GetDataSize() ) )
    {
        CPatcherViewLoadResult result( CPatcherViewLoadResult::LOADRESULT_SIGNATURE_REFUSED, CORE::CString( "the signature file \"" ) + signatureUri + "\" of the " + what + " is malformed" );
        result.verifyResult = TSignedDocument::VERIFY_MALFORMED_ENVELOPE;
        return result;
    }

    const TSignedDocument::TVerifyResult verified = document.Verify( kind, keys, nowUtc, maxBytes );
    if ( TSignedDocument::VERIFY_OK != verified )
    {
        CPatcherViewLoadResult result( TSignedDocument::VERIFY_DOCUMENT_TOO_LARGE == verified ? CPatcherViewLoadResult::LOADRESULT_DOCUMENT_TOO_LARGE
                                                                                               : CPatcherViewLoadResult::LOADRESULT_SIGNATURE_REFUSED ,
                                       CORE::CString( "the signature of the " ) + what + " \"" + documentUri + "\" is refused: " + TSignedDocument::VerifyResultToString( verified ) );
        result.verifyResult = verified;
        return result;
    }
    return CPatcherViewLoadResult();
}

/*-------------------------------------------------------------------------*/

/** Reads verified bytes as a document of the data store codec */
CPatcherViewLoadResult
ParseDocument( const CORE::CDynamicBuffer& bytes, const CORE::CString& codecName, CORE::CIDataNodeSerializable& document, const char* what )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NO_CODEC, "there is no data store codec \"" + codecName + "\" to read the " + what +
                                       " (for json: dstorepluginJSONPARSER)" );

    CORE::CDynamicBufferAccess access( bytes );
    CORE::CDataNode root;
    if ( !codec->BuildDataTree( &root, &access ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_MALFORMED_DOCUMENT, CORE::CString( "the " ) + what + " is not a document of the codec \"" + codecName + "\"" );

    CORE::CDataNodeSerializableSettings serializerSettings;
    if ( !document.Deserialize( root, serializerSettings ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_MALFORMED_DOCUMENT, CORE::CString( "the " ) + what + " has a field that is missing or malformed, or is of another format" );
    return CPatcherViewLoadResult();
}

/*-------------------------------------------------------------------------*/

bool
MakeSummary( const TReleaseManifest& manifest, const CORE::CString& manifestSha256, const CORE::CString& codecName, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;

    CORE::CDataNode root;
    root.SetAttribute( "format", SummaryFormatName );
    root.SetAttribute( "product", manifest.product );
    root.SetAttribute( "channel", manifest.channel );
    TDocumentRules::WriteUInt64( root, "sequence", manifest.sequence );
    root.SetAttribute( "version", manifest.version );
    TDocumentRules::WriteUInt64( root, "createdUtc", manifest.createdUtc );
    TDocumentRules::WriteUInt64( root, "expiresUtc", manifest.expiresUtc );
    TDocumentRules::WriteUInt64( root, "fileCount", manifest.GetFileCount() );
    TDocumentRules::WriteUInt64( root, "totalSize", manifest.GetTotalSize() );
    root.SetAttribute( "manifestSha256", manifestSha256 );

    bytes.Clear( true );
    CORE::CDynamicBufferAccess access( bytes );
    return codec->StoreDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtc( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewReleaseLoader::Sha256Hex( const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    return VFS::CVfsDigest::FromBytes( VFS::CVfsDigest::ALGORITHM_SHA256, digest, sizeof( digest ) ).value;
}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult
CPatcherViewReleaseLoader::LoadTrustedKeys( const CPatcherViewSettings& settings, TTrustedKeySet& keys )
{GUCEF_TRACE;

    keys.Clear();

    CORE::CString::StringVector candidates = settings.trustedKeys.ParseElements( ';', false );
    if ( !settings.trustedKeysFile.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer content;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, settings.trustedKeysFile, "rb" ) )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "the trusted keys file \"" + settings.trustedKeysFile + "\" cannot be read through the VFS" );
        CORE::CString text;
        if ( content.GetDataSize() > 0 )
            text.Set( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
        CORE::CString::StringVector lines = text.ParseElements( '\n', false );
        for ( CORE::CString::StringVector::const_iterator i = lines.begin(); i != lines.end(); ++i )
        {
            const CORE::CString line = (*i).RemoveChar( '\r' ).Trim( true ).Trim( false );
            if ( !line.IsNULLOrEmpty() && '#' != line[ 0 ] )
                candidates.push_back( line );
        }
    }

    for ( CORE::CString::StringVector::const_iterator i = candidates.begin(); i != candidates.end(); ++i )
    {
        const CORE::CString key = (*i).Trim( true ).Trim( false );
        if ( key.IsNULLOrEmpty() )
            continue;
        if ( !keys.AddKey( key ) )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "\"" + key + "\" is not an Ed25519 public key of 64 hex digits, or is given twice" );
    }

    if ( 0 == keys.GetKeyCount() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "no key is trusted: give trustedKeys or trustedKeysFile" );
    return CPatcherViewLoadResult();
}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult
CPatcherViewReleaseLoader::Load( const CPatcherViewSettings& settings     ,
                                 const CPatcherViewRelease* current       ,
                                 CPatcherViewReleasePtr& release          ,
                                 CORE::CDynamicBuffer& manifestBytes      )
{GUCEF_TRACE;

    release.Unlink();
    manifestBytes.Clear( true );

    // what to mount
    const bool viaPointer = !settings.pointerUri.IsNULLOrEmpty();
    if ( viaPointer == !settings.manifestUri.IsNULLOrEmpty() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_BAD_SETTINGS, "give exactly one of pointerUri and manifestUri" );
    const bool productGiven = !settings.product.IsNULLOrEmpty();
    if ( productGiven != !settings.channel.IsNULLOrEmpty() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_BAD_SETTINGS, "product and channel are given together or not at all" );
    if ( productGiven && ( !TDocumentRules::IsIdentifier( settings.product ) || !TDocumentRules::IsIdentifier( settings.channel ) ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_BAD_SETTINGS, "product \"" + settings.product + "\" and channel \"" + settings.channel + "\" are not both identifiers" );
    if ( GUCEF_NULL != current && !viaPointer )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NOT_SUPPORTED, "a mount of a fixed manifest does not change: only a mount of a pointer can be refreshed" );

    TTrustedKeySet keys;
    CPatcherViewLoadResult result = LoadTrustedKeys( settings, keys );
    if ( !result.IsOk() )
        return result;

    const UInt64 nowUtc = NowUtc();
    const UInt32 maxBytes = settings.maxDocumentBytes;

    CORE::CString repositoryRoot;               // ends with '/' when known
    CORE::CString pointerDocumentUri;
    CORE::CDynamicBuffer pointerBytes;
    TChannelPointer pointer;
    CORE::CString manifestDocumentUri;
    CORE::CString manifestSignatureUri;

    if ( viaPointer )
    {
        if ( productGiven )
        {
            CORE::CString pointerPath;
            TRepositoryLayout::GetPointerPath( settings.product, settings.channel, pointerPath );
            repositoryRoot = CPatcherViewUriReader::AsDirectory( settings.pointerUri );
            pointerDocumentUri = repositoryRoot + pointerPath;
        }
        else
        {
            pointerDocumentUri = settings.pointerUri;
        }

        result = ReadDocument( pointerDocumentUri, maxBytes, "channel pointer", pointerBytes );
        if ( !result.IsOk() )
            return result;

        // the cheap check of a refresh: the same bytes are the same verified pointer
        if ( GUCEF_NULL != current && SameBytes( pointerBytes, current->pointerBytes ) )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_UNCHANGED, "the channel pointer is the one of the release served" );

        // the key statements of the repository extend the trusted keys before anything is verified; the repository
        // is known when the pointer has the place the layout gives it (<root>/<product>/channels/<channel>.json)
        CORE::CString statementRoot = repositoryRoot;
        if ( statementRoot.IsNULLOrEmpty() )
            statementRoot = RepositoryRootOfPointerUri( pointerDocumentUri );
        if ( !statementRoot.IsNULLOrEmpty() )
        {
            CPatcherViewKeyStatementSource statements( statementRoot, 64 * 1024 );
            PATCHER::CKeyStatementResolver::SReport statementReport;
            PATCHER::CKeyStatementResolver::Resolve( statements, keys, nowUtc, statementReport, settings.documentCodec );
            if ( statementReport.statementsFound > 0 )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPatcherViewReleaseLoader: the key statements of \"" << statementRoot << "\": " << statementReport.statementsFound << " found, " <<
                           statementReport.statementsApplied << " applied, " << statementReport.statementsRefused << " refused" );
            }
        }

        const CORE::CString pointerSignatureUri = settings.signatureUri.IsNULLOrEmpty() ? TRepositoryLayout::GetSignaturePath( pointerDocumentUri ) : settings.signatureUri;
        result = VerifyDocument( pointerBytes, pointerDocumentUri, pointerSignatureUri, TSignedDocument::DOCUMENTKIND_POINTER, keys, nowUtc, maxBytes, "channel pointer" );
        if ( !result.IsOk() )
            return result;

        result = ParseDocument( pointerBytes, settings.documentCodec, pointer, "channel pointer" );
        if ( !result.IsOk() )
            return result;
        TValidationReport pointerReport;
        pointer.Validate( pointerReport );
        if ( !pointerReport.IsValid() )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the channel pointer breaks a rule: " + pointerReport.GetFirstErrorDescription() );

        // a pointer signed for another channel must not stand in for this one
        CORE::CString expectedPointerPath;
        TRepositoryLayout::GetPointerPath( pointer.product, pointer.channel, expectedPointerPath );
        if ( productGiven )
        {
            if ( pointer.product != settings.product || pointer.channel != settings.channel )
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_POINTER_MISMATCH, "the channel pointer is the one of " + pointer.product + "/" + pointer.channel +
                                               ", not of " + settings.product + "/" + settings.channel );
        }
        else
        {
            if ( !EndsWith( pointerDocumentUri, "/" + expectedPointerPath ) )
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_POINTER_MISMATCH, "the channel pointer is the one of " + pointer.product + "/" + pointer.channel +
                                               ", which is not at \"" + pointerDocumentUri + "\": give the repository root as pointerUri with product and channel, or the URI of the pointer itself" );
            repositoryRoot.Set( pointerDocumentUri.C_String(), VFS::CVfsRemotePath::GetByteCount( pointerDocumentUri ) - VFS::CVfsRemotePath::GetByteCount( expectedPointerPath ) );
        }

        if ( pointer.sequence < settings.minimumSequence )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_ROLLBACK, "the channel pointer is of sequence " + CORE::ToString( pointer.sequence ) +
                                           ", below the minimum sequence " + CORE::ToString( settings.minimumSequence ) );
        if ( GUCEF_NULL != current )
        {
            if ( pointer.sequence < current->sequence )
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_ROLLBACK, "the channel pointer is of sequence " + CORE::ToString( pointer.sequence ) +
                                               ", below the sequence " + CORE::ToString( current->sequence ) + " of the release served" );
            if ( pointer.sequence == current->sequence )
            {
                if ( pointer.manifestSha256 == current->manifestSha256 )
                    return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_UNCHANGED, "the channel pointer points at the release served" );
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_ROLLBACK, "the channel pointer gives the sequence " + CORE::ToString( pointer.sequence ) +
                                               " of the release served to another manifest: a sequence is never reused" );
            }
        }

        CORE::CString manifestPath;
        if ( !TRepositoryLayout::GetManifestPath( pointer.product, pointer.manifestName, manifestPath ) )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the channel pointer names the manifest \"" + pointer.manifestName + "\", which is no manifest name" );
        manifestDocumentUri = repositoryRoot + manifestPath;
        manifestSignatureUri = TRepositoryLayout::GetSignaturePath( manifestDocumentUri );
    }
    else
    {
        manifestDocumentUri = settings.manifestUri;
        manifestSignatureUri = settings.signatureUri.IsNULLOrEmpty() ? TRepositoryLayout::GetSignaturePath( manifestDocumentUri ) : settings.signatureUri;
    }

    // the manifest: verified as bytes first, then checked against the pointer, then read and validated
    CORE::CDynamicBuffer bytes;
    result = ReadDocument( manifestDocumentUri, maxBytes, "manifest", bytes );
    if ( !result.IsOk() )
        return result;
    result = VerifyDocument( bytes, manifestDocumentUri, manifestSignatureUri, TSignedDocument::DOCUMENTKIND_MANIFEST, keys, nowUtc, maxBytes, "manifest" );
    if ( !result.IsOk() )
        return result;

    const CORE::CString manifestSha256 = Sha256Hex( bytes );
    if ( viaPointer && manifestSha256 != pointer.manifestSha256 )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_POINTER_MISMATCH, "the manifest \"" + manifestDocumentUri + "\" has the SHA-256 " + manifestSha256 +
                                       ", the channel pointer says " + pointer.manifestSha256 );

    TReleaseManifest manifest;
    result = ParseDocument( bytes, settings.documentCodec, manifest, "manifest" );
    if ( !result.IsOk() )
        return result;

    TValidationReport report;
    TDocumentRules::SLimits limits;
    limits.maxFiles = settings.maxFiles;
    manifest.Validate( report, limits );
    if ( !report.IsValid() )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the manifest breaks a rule: " + report.GetFirstErrorDescription() );

    if ( viaPointer && !pointer.IsConsistentWith( manifest, manifestSha256 ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_POINTER_MISMATCH, "the manifest is of " + manifest.product + "/" + manifest.channel + " sequence " +
                                       CORE::ToString( manifest.sequence ) + ", the channel pointer points at " + pointer.product + "/" + pointer.channel + " sequence " +
                                       CORE::ToString( pointer.sequence ) );
    if ( productGiven && ( manifest.product != settings.product || manifest.channel != settings.channel ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_POINTER_MISMATCH, "the manifest is the one of " + manifest.product + "/" + manifest.channel +
                                       ", not of " + settings.product + "/" + settings.channel );
    if ( manifest.sequence < settings.minimumSequence )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_ROLLBACK, "the manifest is of sequence " + CORE::ToString( manifest.sequence ) +
                                       ", below the minimum sequence " + CORE::ToString( settings.minimumSequence ) );
    if ( GUCEF_NULL != current && manifest.sequence <= current->sequence )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_ROLLBACK, "the manifest is of sequence " + CORE::ToString( manifest.sequence ) +
                                       ", not above the sequence " + CORE::ToString( current->sequence ) + " of the release served" );
    if ( manifest.IsExpired( nowUtc ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_EXPIRED, "the manifest of sequence " + CORE::ToString( manifest.sequence ) + " expired at " +
                                       CORE::ToString( manifest.expiresUtc ) + " (milliseconds since 1970 UTC)" );

    // the documents of the view live in ".release": a file of the release there (in any case, for file systems that fold it) is refused
    const CORE::CString reservedPrefix = CORE::CString( CPatcherViewIndex::ReservedDirectory ) + "/";
    UInt64 pathBytes = 0;
    UInt32 fileCount = 0;
    for ( ::GUCEF::PATCHER::TReleaseComponentVector::const_iterator c = manifest.components.begin(); c != manifest.components.end(); ++c )
    {
        for ( ::GUCEF::PATCHER::TReleaseFileEntryVector::const_iterator f = (*c).files.begin(); f != (*c).files.end(); ++f )
        {
            const CORE::CString folded = TDocumentRules::FoldCase( (*f).path );
            if ( folded == CPatcherViewIndex::ReservedDirectory || 0 == ::strncmp( folded.C_String(), reservedPrefix.C_String(), VFS::CVfsRemotePath::GetByteCount( reservedPrefix ) ) )
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_RESERVED_PATH, "the manifest has the file \"" + (*f).path + "\" in the directory \"" +
                                               CPatcherViewIndex::ReservedDirectory + "\", which the release view keeps for its documents" );
            pathBytes += VFS::CVfsRemotePath::GetByteCount( (*f).path );
            ++fileCount;
        }
    }

    // the delta files of the packs are served by the view too, below the reserved directory: the engine reads them as it reads any file
    CORE::CString::StringSet deltaPaths;
    for ( ::GUCEF::PATCHER::TReleaseComponentVector::const_iterator c = manifest.components.begin(); c != manifest.components.end(); ++c )
    {
        for ( ::GUCEF::PATCHER::TReleasePackVector::const_iterator p = (*c).packs.begin(); p != (*c).packs.end(); ++p )
        {
            for ( ::GUCEF::PATCHER::TReleasePackDeltaVector::const_iterator d = (*p).deltas.begin(); d != (*p).deltas.end(); ++d )
            {
                if ( deltaPaths.insert( (*d).file.path ).second )
                    pathBytes += VFS::CVfsRemotePath::GetByteCount( (*d).file.path );
            }
        }
    }

    // where the blobs are
    CORE::CString blobBase = settings.blobBase;
    if ( blobBase.IsNULLOrEmpty() && repositoryRoot.IsNULLOrEmpty() )
    {
        // a manifest at <root>/<product>/manifests/<name> tells the root
        const CORE::CString marker = "/" + manifest.product + "/manifests/";
        const Int32 at = manifestDocumentUri.HasSubstr( marker, false );
        if ( at >= 0 )
            repositoryRoot = manifestDocumentUri.SubstrToIndex( (UInt32) at + 1, true );
    }
    if ( blobBase.IsNULLOrEmpty() )
    {
        if ( repositoryRoot.IsNULLOrEmpty() )
            return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_BAD_SETTINGS, "blobBase is not given and the root of the repository cannot be told from \"" + manifestDocumentUri + "\"" );
        blobBase = repositoryRoot + TRepositoryLayout::GetBlobsDirectory();
    }
    blobBase = CPatcherViewUriReader::AsDirectory( blobBase );

    // the release and its index
    CPatcherViewReleasePtr made( GUCEF_NEW CPatcherViewRelease() );
    CPatcherViewRelease& target = *made;
    target.product = manifest.product;
    target.channel = manifest.channel;
    target.sequence = manifest.sequence;
    target.version = manifest.version;
    target.createdUtc = manifest.createdUtc;
    target.expiresUtc = manifest.expiresUtc;
    target.fileCount = fileCount;
    target.totalSize = manifest.GetTotalSize();
    target.manifestSha256 = manifestSha256;
    target.manifestUri = manifestDocumentUri;
    target.pointerUri = viaPointer ? pointerDocumentUri : CORE::CString::Empty;
    target.blobBase = blobBase;
    if ( viaPointer )
        target.pointerBytes = pointerBytes;
    if ( !MakeSummary( manifest, manifestSha256, settings.documentCodec, target.summaryBytes ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NO_CODEC, "the summary of the release cannot be written with the codec \"" + settings.documentCodec + "\"" );

    CPatcherViewIndex& index = target.index;
    index.Reserve( fileCount + (UInt32) deltaPaths.size() + 3, pathBytes + 128 );
    for ( ::GUCEF::PATCHER::TReleaseComponentVector::const_iterator c = manifest.components.begin(); c != manifest.components.end(); ++c )
    {
        const UInt16 component = index.AddComponent( (*c).name );
        for ( ::GUCEF::PATCHER::TReleaseFileEntryVector::const_iterator f = (*c).files.begin(); f != (*c).files.end(); ++f )
        {
            const TReleaseFileEntry& file = (*f);
            const CPatcherViewIndex::TEncoding encoding = file.encoding == TReleaseFileEntry::EncodingZlib ? CPatcherViewIndex::ENCODING_ZLIB : CPatcherViewIndex::ENCODING_IDENTITY;
            if ( !index.AddFile( file.path, file.size, file.storedSize, file.sha256, encoding, file.executable, component, CPatcherViewIndex::SOURCE_BLOB ) )
                return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the file \"" + file.path + "\" cannot be indexed" );
        }
    }

    const UInt16 viewComponent = index.AddComponent( CORE::CString::Empty );
    {
        CORE::CString::StringSet added;
        for ( ::GUCEF::PATCHER::TReleaseComponentVector::const_iterator c = manifest.components.begin(); c != manifest.components.end(); ++c )
        {
            for ( ::GUCEF::PATCHER::TReleasePackVector::const_iterator p = (*c).packs.begin(); p != (*c).packs.end(); ++p )
            {
                for ( ::GUCEF::PATCHER::TReleasePackDeltaVector::const_iterator d = (*p).deltas.begin(); d != (*p).deltas.end(); ++d )
                {
                    const TReleaseFileEntry& file = (*d).file;
                    if ( !added.insert( file.path ).second )
                        continue;
                    const CPatcherViewIndex::TEncoding encoding = file.encoding == TReleaseFileEntry::EncodingZlib ? CPatcherViewIndex::ENCODING_ZLIB : CPatcherViewIndex::ENCODING_IDENTITY;
                    if ( !index.AddFile( file.path, file.size, file.storedSize, file.sha256, encoding, false, viewComponent, CPatcherViewIndex::SOURCE_BLOB ) )
                        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the delta file \"" + file.path + "\" cannot be indexed" );
                }
            }
        }
    }
    index.AddFile( CPatcherViewIndex::ManifestDocumentPath, bytes.GetDataSize(), bytes.GetDataSize(), manifestSha256, CPatcherViewIndex::ENCODING_IDENTITY, false, viewComponent, CPatcherViewIndex::SOURCE_MANIFEST_DOCUMENT );
    if ( viaPointer )
        index.AddFile( CPatcherViewIndex::PointerDocumentPath, pointerBytes.GetDataSize(), pointerBytes.GetDataSize(), Sha256Hex( pointerBytes ), CPatcherViewIndex::ENCODING_IDENTITY, false, viewComponent, CPatcherViewIndex::SOURCE_POINTER_DOCUMENT );
    index.AddFile( CPatcherViewIndex::SummaryDocumentPath, target.summaryBytes.GetDataSize(), target.summaryBytes.GetDataSize(), Sha256Hex( target.summaryBytes ), CPatcherViewIndex::ENCODING_IDENTITY, false, viewComponent, CPatcherViewIndex::SOURCE_SUMMARY_DOCUMENT );

    CORE::CString why;
    if ( !index.Finish( why ) )
        return CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_INVALID_DOCUMENT, "the file tree of the manifest cannot be indexed: " + why );

    manifestBytes = bytes;
    release = made;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewReleaseLoader: Verified release " << manifest.sequence << " (" << manifest.version << ") of " << manifest.product << "/" <<
        manifest.channel << " from \"" << manifestDocumentUri << "\": " << fileCount << " files, " << target.totalSize << " bytes, index of " << index.GetMemoryBytes() << " bytes" );
    return CPatcherViewLoadResult();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
