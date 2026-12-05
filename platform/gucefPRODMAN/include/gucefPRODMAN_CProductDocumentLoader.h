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

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a signed document of gucefPRODMAN (the catalogue, the content pack): the bytes as published, beside them the
 *  signature file (<document>.sig of gucefPATCHER), from a path of the VFS or from a URI, refuses what does not verify
 *  before anything of it is parsed, and then reads it through a data store codec of the registry ("json" by default).
 *  No transport code lives here: a VFS path goes through CVFS (a mount of any archive type, a release view, a
 *  cache), a URI through the URI resource accessor of its scheme (CORE::CUriResourceAccessorFactory: file, data, vfs,
 *  and http where the web module is loaded).
 *
 *  The signature covers the bytes as read (PATCHER::CSignedDocument), checked with a PATCHER::CTrustedKeySet at a time
 *  the caller gives, so key validity periods and revocations (key statements applied to the set beforehand) count.
 *
 *  The blocking calls read files and may wait for a network: call them from a task of a pool, not from a pulse.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductDocumentLoader
{
    public:

    /** The largest document read, bytes: a catalogue or content pack of this size is far beyond any real one */
    static const UInt32 MaxDocumentBytes = 16 * 1024 * 1024;

    /** The data store codec of the documents unless the caller says otherwise */
    static const CORE::CString DefaultCodec;

    /** Why a document was refused, LOAD_OK when it was not */
    enum TLoadStatus
    {
        LOAD_OK = 0         ,
        LOAD_NOT_FOUND      ,   /**< no such file or resource */
        LOAD_UNREADABLE     ,   /**< it is there but cannot be read, or the URI has no accessor */
        LOAD_TOO_LARGE      ,   /**< more than MaxDocumentBytes */
        LOAD_NOT_SIGNED     ,   /**< no signature file, or a malformed one */
        LOAD_NOT_VERIFIED   ,   /**< the signature does not verify: unknown, expired or revoked key, bad signature, other kind of document */
        LOAD_CORRUPT        ,   /**< signed correctly, but the codec or the document refuses the bytes */
        LOAD_INVALID            /**< read, but the document breaks a rule of its kind (set by the callers that validate) */
    };

    static const char* LoadStatusToString( TLoadStatus status );

    /**
     *  Verifies and reads a document of bytes
     *
     *  @param documentBytes    the bytes as published
     *  @param signatureFile    the bytes of the .sig file; GUCEF_NULL for none (LOAD_NOT_SIGNED)
     *  @param kind             the kind the signature has to be of
     *  @param trustedKeys      the keys that are accepted
     *  @param atUtc            the time the keys are judged at, milliseconds since 1970 UTC
     *  @param codecName        the data store codec of the document
     *  @param document         receives the document, only meaningful for LOAD_OK
     *  @param detail           receives what the refusal is about
     */
    static TLoadStatus ParseSigned( const CORE::CDynamicBuffer& documentBytes         ,
                                    const CORE::CDynamicBuffer* signatureFile         ,
                                    PATCHER::CSignedDocument::TDocumentKind kind      ,
                                    const PATCHER::CTrustedKeySet& trustedKeys        ,
                                    UInt64 atUtc                                      ,
                                    const CORE::CString& codecName                    ,
                                    CORE::CIDataNodeSerializable& document            ,
                                    CORE::CString& detail                             );

    /** The document at a path of the VFS and the signature file beside it (the path plus ".sig") */
    static TLoadStatus LoadFromVfs( VFS::CVFS& vfs                                    ,
                                    const CORE::CString& documentVfsPath              ,
                                    PATCHER::CSignedDocument::TDocumentKind kind      ,
                                    const PATCHER::CTrustedKeySet& trustedKeys        ,
                                    UInt64 atUtc                                      ,
                                    const CORE::CString& codecName                    ,
                                    CORE::CIDataNodeSerializable& document            ,
                                    CORE::CString& detail                             ,
                                    CORE::CDynamicBuffer* documentBytes = GUCEF_NULL  );

    /** The document at a URI and the signature file at the same URI with ".sig" after its path */
    static TLoadStatus LoadFromUri( const CORE::CString& uri                          ,
                                    PATCHER::CSignedDocument::TDocumentKind kind      ,
                                    const PATCHER::CTrustedKeySet& trustedKeys        ,
                                    UInt64 atUtc                                      ,
                                    const CORE::CString& codecName                    ,
                                    CORE::CIDataNodeSerializable& document            ,
                                    CORE::CString& detail                             ,
                                    CORE::CDynamicBuffer* documentBytes = GUCEF_NULL  );

    /** The bytes of a document and of its signature file as one status; the building block of the two above */
    static TLoadStatus FetchVfs( VFS::CVFS& vfs, const CORE::CString& documentVfsPath, CORE::CDynamicBuffer& document, CORE::CDynamicBuffer& signatureFile, bool& hasSignature, CORE::CString& detail );

    static TLoadStatus FetchUri( const CORE::CString& uri, CORE::CDynamicBuffer& document, CORE::CDynamicBuffer& signatureFile, bool& hasSignature, CORE::CString& detail );

    private:

    CProductDocumentLoader( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H ? */
