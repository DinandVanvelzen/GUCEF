/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H
#include "gucefCORE_CUriResourceAccessorFactory.h"
#define GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H
#endif /* GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#include "gucefPRODMAN_CProductDocumentLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CProductDocumentLoader::MaxDocumentBytes;
const CORE::CString CProductDocumentLoader::DefaultCodec = "json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CProductDocumentLoader::LoadStatusToString( TLoadStatus status )
{GUCEF_TRACE;

    switch ( status )
    {
        case LOAD_OK:           return "ok";
        case LOAD_NOT_FOUND:    return "not found";
        case LOAD_UNREADABLE:   return "unreadable";
        case LOAD_TOO_LARGE:    return "too large";
        case LOAD_NOT_SIGNED:   return "not signed";
        case LOAD_NOT_VERIFIED: return "not verified";
        case LOAD_CORRUPT:      return "corrupt";
        case LOAD_INVALID:      return "invalid";
    }
    return "unknown";
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductDocumentLoader::ParseSigned( const CORE::CDynamicBuffer& documentBytes         ,
                                     const CORE::CDynamicBuffer* signatureFile         ,
                                     PATCHER::CSignedDocument::TDocumentKind kind      ,
                                     const PATCHER::CTrustedKeySet& trustedKeys        ,
                                     UInt64 atUtc                                      ,
                                     const CORE::CString& codecName                    ,
                                     CORE::CIDataNodeSerializable& document            ,
                                     CORE::CString& detail                             )
{GUCEF_TRACE;

    if ( documentBytes.GetDataSize() > MaxDocumentBytes )
    {
        detail = "the document is larger than " + CORE::ToString( MaxDocumentBytes ) + " bytes";
        return LOAD_TOO_LARGE;
    }
    if ( GUCEF_NULL == signatureFile || 0 == signatureFile->GetDataSize() )
    {
        detail = "the document has no signature";
        return LOAD_NOT_SIGNED;
    }

    PATCHER::CSignedDocument signedDocument;
    signedDocument.SetDocument( documentBytes );
    if ( !signedDocument.DeserializeSignatureFile( signatureFile->GetConstBufferPtr(), signatureFile->GetDataSize() ) )
    {
        detail = "the signature file is malformed";
        return LOAD_NOT_SIGNED;
    }
    const PATCHER::CSignedDocument::TVerifyResult verdict = signedDocument.Verify( kind, trustedKeys, atUtc, MaxDocumentBytes );
    if ( PATCHER::CSignedDocument::VERIFY_OK != verdict )
    {
        detail = CORE::CString( "the signature is refused: " ) + PATCHER::CSignedDocument::VerifyResultToString( verdict );
        return LOAD_NOT_VERIFIED;
    }

    if ( !PATCHER::CVfsDocumentFile::FromBytes( documentBytes, codecName, document ) )
    {
        detail = "the document cannot be read with the codec \"" + codecName + "\" or is not of the expected form";
        return LOAD_CORRUPT;
    }
    detail.Clear();
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductDocumentLoader::FetchVfs( VFS::CVFS& vfs, const CORE::CString& documentVfsPath, CORE::CDynamicBuffer& document, CORE::CDynamicBuffer& signatureFile, bool& hasSignature, CORE::CString& detail )
{GUCEF_TRACE;

    hasSignature = false;
    document.Clear( true );
    signatureFile.Clear( true );

    // the directory part is the "repository" of the helper that reads a document and its signature file
    const CORE::CString path = PATCHER::CReleaseRepository::NormaliseVfsPath( documentVfsPath );
    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString directory = slash > 0 ? path.SubstrToIndex( (UInt32) slash, true ) : CORE::CString::Empty;
    const CORE::CString fileName = slash >= 0 ? path.CutChars( (UInt32) slash + 1, true ) : path;
    if ( fileName.IsNULLOrEmpty() )
    {
        detail = "the path \"" + documentVfsPath + "\" names no file";
        return LOAD_NOT_FOUND;
    }

    PATCHER::CReleaseRepository location( vfs, directory );
    UInt64 size = 0;
    if ( !location.GetFileSize( fileName, size ) )
    {
        detail = "\"" + path + "\" is not there";
        return LOAD_NOT_FOUND;
    }
    if ( size > MaxDocumentBytes )
    {
        detail = "\"" + path + "\" is larger than " + CORE::ToString( MaxDocumentBytes ) + " bytes";
        return LOAD_TOO_LARGE;
    }
    PATCHER::CSignedDocument signedDocument;
    CORE::CString error;
    if ( !location.ReadSignedDocument( fileName, signedDocument, hasSignature, error ) )
    {
        detail = error;
        return LOAD_UNREADABLE;
    }
    document = signedDocument.GetDocument();
    if ( hasSignature )
    {
        const CORE::CString signaturePath = PATCHER::CRepositoryLayout::GetSignaturePath( fileName );
        UInt64 signatureSize = 0;
        if ( location.GetFileSize( signaturePath, signatureSize ) && signatureSize <= PATCHER::CSignedDocument::MaxSignatureFileSize )
        {
            CORE::CString readError;
            if ( !location.ReadDocument( signaturePath, signatureFile, readError ) )
                signatureFile.Clear( true );
        }
    }
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductDocumentLoader::LoadFromVfs( VFS::CVFS& vfs                                    ,
                                     const CORE::CString& documentVfsPath              ,
                                     PATCHER::CSignedDocument::TDocumentKind kind      ,
                                     const PATCHER::CTrustedKeySet& trustedKeys        ,
                                     UInt64 atUtc                                      ,
                                     const CORE::CString& codecName                    ,
                                     CORE::CIDataNodeSerializable& document            ,
                                     CORE::CString& detail                             ,
                                     CORE::CDynamicBuffer* documentBytes               )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBuffer signatureFile;
    bool hasSignature = false;
    const TLoadStatus fetched = FetchVfs( vfs, documentVfsPath, bytes, signatureFile, hasSignature, detail );
    if ( LOAD_OK != fetched )
        return fetched;
    const TLoadStatus status = ParseSigned( bytes, hasSignature ? &signatureFile : GUCEF_NULL, kind, trustedKeys, atUtc, codecName, document, detail );
    if ( LOAD_OK == status && GUCEF_NULL != documentBytes )
        *documentBytes = bytes;
    return status;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductDocumentLoader::FetchUri( const CORE::CString& uriText, CORE::CDynamicBuffer& document, CORE::CDynamicBuffer& signatureFile, bool& hasSignature, CORE::CString& detail )
{GUCEF_TRACE;

    hasSignature = false;
    document.Clear( true );
    signatureFile.Clear( true );

    const CORE::CUri uri( uriText );
    CORE::CUriResourceAccessorFactory::TProductPtr accessor = CORE::CCoreGlobal::Instance()->GetUriResourceAccessorFactory().CreateAccessor( uri );
    if ( accessor.IsNULL() )
    {
        detail = "no accessor is registered for the scheme \"" + uri.GetScheme() + "\" of \"" + uriText + "\"";
        return LOAD_UNREADABLE;
    }
    if ( !accessor->GetResource( uri, document ) )
    {
        detail = "\"" + uriText + "\" cannot be read";
        document.Clear( true );
        return LOAD_NOT_FOUND;
    }
    if ( document.GetDataSize() > MaxDocumentBytes )
    {
        detail = "\"" + uriText + "\" is larger than " + CORE::ToString( MaxDocumentBytes ) + " bytes";
        document.Clear( true );
        return LOAD_TOO_LARGE;
    }

    CORE::CUri signatureUri( uri );
    signatureUri.SetPath( uri.GetPath() + PATCHER::CRepositoryLayout::SignatureSuffix );
    if ( accessor->GetResource( signatureUri, signatureFile ) && signatureFile.GetDataSize() > 0 && signatureFile.GetDataSize() <= PATCHER::CSignedDocument::MaxSignatureFileSize )
        hasSignature = true;
    else
        signatureFile.Clear( true );
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductDocumentLoader::LoadFromUri( const CORE::CString& uri                          ,
                                     PATCHER::CSignedDocument::TDocumentKind kind      ,
                                     const PATCHER::CTrustedKeySet& trustedKeys        ,
                                     UInt64 atUtc                                      ,
                                     const CORE::CString& codecName                    ,
                                     CORE::CIDataNodeSerializable& document            ,
                                     CORE::CString& detail                             ,
                                     CORE::CDynamicBuffer* documentBytes               )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBuffer signatureFile;
    bool hasSignature = false;
    const TLoadStatus fetched = FetchUri( uri, bytes, signatureFile, hasSignature, detail );
    if ( LOAD_OK != fetched )
        return fetched;
    const TLoadStatus status = ParseSigned( bytes, hasSignature ? &signatureFile : GUCEF_NULL, kind, trustedKeys, atUtc, codecName, document, detail );
    if ( LOAD_OK == status && GUCEF_NULL != documentBytes )
        *documentBytes = bytes;
    return status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
