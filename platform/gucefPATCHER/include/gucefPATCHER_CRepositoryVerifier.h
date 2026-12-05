/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#define GUCEF_PATCHER_CREPOSITORYVERIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
namespace VFS { class CVFS; }
namespace PATCHER {

class CReleaseRepository;
class CReleaseManifest;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Checks a release repository the way a client would trust it: every channel pointer and every manifest of every
 *  product must carry a signature of a trusted key over its bytes, be a valid document, and agree with each other
 *  (the pointer names the manifest by its name and the SHA-256 of its bytes; a manifest name holds the SHA-256 of its
 *  bytes and its sequence); every blob a manifest refers to must be there with the stored size of the manifest. The
 *  deep check also reads every blob (decoding zlib) and compares the SHA-256 and the root of the hash tree of the
 *  content, and the leaf hash files with the root. Each distinct blob is checked once.
 *
 *  The key statements of the repository (keys/, CKeyStatement) are read first and extend the trusted keys the way a
 *  client does (CKeyStatementResolver): a document signed by a key that a chain of statements from a trusted key
 *  introduced verifies, one signed by a revoked key does not, and a statement that is refused, or that no trusted key
 *  leads to, is an issue.
 *
 *  A document whose signature does not verify is not read further, as a client does not. Nothing is changed.
 */
class GUCEF_PATCHER_EXPORT_CPP CRepositoryVerifier
{
    public:

    enum TIssueKind
    {
        ISSUE_LISTING_FAILED = 0    ,   /**< a directory of the repository cannot be listed */
        ISSUE_DOCUMENT_UNREADABLE   ,   /**< a pointer or manifest is there but cannot be read */
        ISSUE_SIGNATURE_MISSING     ,   /**< no <document>.sig */
        ISSUE_SIGNATURE_INVALID     ,   /**< the signature does not verify with a trusted key (detail: the reason) */
        ISSUE_DOCUMENT_INVALID      ,   /**< the document does not parse or breaks a rule of its type */
        ISSUE_MANIFEST_MISSING      ,   /**< a pointer names a manifest that is not there */
        ISSUE_POINTER_MISMATCH      ,   /**< a pointer does not agree with the manifest it names */
        ISSUE_MANIFEST_NAME_MISMATCH,   /**< the name of a manifest is not its sequence and the SHA-256 of its bytes */
        ISSUE_BLOB_MISSING          ,
        ISSUE_BLOB_SIZE_MISMATCH    ,   /**< a blob of another size than the stored size of the manifest */
        ISSUE_BLOB_CONTENT_MISMATCH ,   /**< deep: the content of a blob is not the one of the manifest */
        ISSUE_TREE_INVALID          ,   /**< a leaf hash file of the wrong size, or (deep) of another root */
        ISSUE_KEY_STATEMENT_INVALID     /**< a key statement that is refused, cannot be read, or that no trusted key leads to (detail: the reason) */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SIssue
    {
        TIssueKind kind;
        CORE::CString path;             /**< of the repository */
        CORE::CString detail;

        SIssue( void );
        SIssue( TIssueKind kind, const CORE::CString& path, const CORE::CString& detail );
    };
    typedef GUCEF::vector< SIssue > TIssueVector;

    struct GUCEF_PATCHER_EXPORT_CPP SSettings
    {
        bool deep;                      /**< read and hash every blob */
        CORE::CString documentCodec;    /**< of the pointers and manifests: "json" */
        UInt64 atUtc;                   /**< the time the keys must be valid at; 0: now */
        UInt32 readChunkBytes;          /**< of the deep check */

        SSettings( void );
    };

    struct GUCEF_PATCHER_EXPORT_CPP SReport
    {
        TIssueVector issues;
        UInt32 products;
        UInt32 pointersChecked;
        UInt32 manifestsChecked;
        UInt32 blobsChecked;
        UInt32 statementsChecked;       /**< key statements found in keys/ */
        UInt32 keysFromStatements;      /**< keys that the statements added to the trusted keys */
        UInt64 bytesHashed;
        UInt32 temporaryFiles;          /**< files of an unfinished write; not an issue, prune removes old ones */

        SReport( void );
        void Clear( void );
        bool IsOk( void ) const;
        bool Has( TIssueKind kind ) const;
        UInt32 Count( TIssueKind kind ) const;
    };

    static const char* IssueKindToString( TIssueKind kind );

    /** True when the repository has no issue; the report holds what was found */
    static bool Verify( VFS::CVFS& vfs                         ,
                        const CORE::CString& repositoryVfsPath ,
                        const CTrustedKeySet& trustedKeys      ,
                        const SSettings& settings              ,
                        SReport& report                        );

    /**
     *  Checks the blobs that one manifest refers to in a repository, and their leaf hash files, as Verify() does for
     *  every manifest: each distinct blob is there with the stored size of the manifest, and with settings.deep its
     *  content is read and compared with the SHA-256 and the root of the hash tree of the manifest. The issues are
     *  added to the report (blobsChecked and bytesHashed count on). True when none was found
     */
    static bool VerifyManifestBlobs( const CReleaseRepository& repository ,
                                     const CReleaseManifest& manifest     ,
                                     const SSettings& settings            ,
                                     SReport& report                      );

    private:

    CRepositoryVerifier( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CREPOSITORYVERIFIER_H ? */
