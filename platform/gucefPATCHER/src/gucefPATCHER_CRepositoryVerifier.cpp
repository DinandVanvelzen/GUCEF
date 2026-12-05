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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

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

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#include "gucefPATCHER_CKeyStatementStore.h"
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#include "gucefPATCHER_CRepositoryVerifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::map< CORE::CString, CChannelPointer > TPointerMap;      /**< channel to pointer */

/*-------------------------------------------------------------------------*/

void
AddIssue( CRepositoryVerifier::SReport& report, CRepositoryVerifier::TIssueKind kind, const CORE::CString& path, const CORE::CString& detail )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RepositoryVerifier: " << CRepositoryVerifier::IssueKindToString( kind ) << ": " << path << ": " << detail );
    if ( report.issues.size() < 10000 )
        report.issues.push_back( CRepositoryVerifier::SIssue( kind, path, detail ) );
}

/*-------------------------------------------------------------------------*/

/** Reads and verifies a signed document; false (with the issue reported) when it is not to be read further */
bool
ReadVerified( const CReleaseRepository& repository        ,
              const CORE::CString& path                    ,
              CSignedDocument::TDocumentKind kind          ,
              const CTrustedKeySet& trustedKeys            ,
              UInt64 atUtc                                 ,
              CSignedDocument& document                    ,
              CRepositoryVerifier::SReport& report         )
{GUCEF_TRACE;

    bool hasSignature = false;
    CORE::CString error;
    if ( !repository.ReadSignedDocument( path, document, hasSignature, error ) )
    {
        AddIssue( report, CRepositoryVerifier::ISSUE_DOCUMENT_UNREADABLE, path, error );
        return false;
    }
    if ( !hasSignature )
    {
        AddIssue( report, CRepositoryVerifier::ISSUE_SIGNATURE_MISSING, path, "there is no " + CRepositoryLayout::GetSignaturePath( path ) );
        return false;
    }
    CSignedDocument::TVerifyResult verified = document.Verify( kind, trustedKeys, atUtc );
    if ( CSignedDocument::VERIFY_OK != verified )
    {
        AddIssue( report, CRepositoryVerifier::ISSUE_SIGNATURE_INVALID, path, CSignedDocument::VerifyResultToString( verified ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The sequence and the digest in a manifest name <sequence>-<sha256>.json */
bool
ParseManifestName( const CORE::CString& name, UInt64& sequence, CORE::CString& sha256 )
{GUCEF_TRACE;

    Int32 dash = name.HasChar( '-', true );
    if ( dash <= 0 || !name.EndsWith( ".json" ) )
        return false;
    const CORE::CString sequenceText = name.SubstrToIndex( (UInt32) dash, true );
    const CORE::CString rest = name.CutChars( (UInt32) dash + 1, true );
    sha256 = rest.CutChars( 5, false );
    return CReleaseDocumentRules::ParseDecimalUInt64( sequenceText, sequence ) && CORE::IsLowerHexDigest( sha256, 64 );
}

/*-------------------------------------------------------------------------*/

void
CheckBlob( const CReleaseRepository& repository                   ,
           const CReleaseFileEntry& entry                         ,
           const CRepositoryVerifier::SSettings& settings         ,
           CORE::CString::StringSet& checked                      ,
           CRepositoryVerifier::SReport& report                   )
{GUCEF_TRACE;

    CORE::CString blobPath;
    if ( !CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath ) )
        return;     // the manifest validation reports it
    if ( !checked.insert( blobPath ).second )
        return;
    ++report.blobsChecked;

    UInt64 storedSize = 0;
    if ( !repository.GetFileSize( blobPath, storedSize ) )
    {
        AddIssue( report, CRepositoryVerifier::ISSUE_BLOB_MISSING, blobPath, "the blob of " + entry.path + " is not there" );
        return;
    }
    if ( storedSize != entry.storedSize )
    {
        AddIssue( report, CRepositoryVerifier::ISSUE_BLOB_SIZE_MISMATCH, blobPath, "it has " + CORE::ToString( storedSize ) + " bytes, the manifest says " + CORE::ToString( entry.storedSize ) );
        return;
    }

    CORE::CDynamicBuffer leafHashes;
    if ( settings.deep )
    {
        UInt8 sha256[ CReleaseBlobIO::HashSize ];
        UInt64 contentSize = 0;
        CORE::CString error;
        CORE::CString merkleRoot;
        if ( !CReleaseBlobIO::HashBlob( repository.GetVfs(), repository.GetVfsPath( blobPath ), entry.encoding, settings.readChunkBytes,
                                        sha256, contentSize, &leafHashes, GUCEF_NULL, error ) )
        {
            AddIssue( report, CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH, blobPath, error );
            return;
        }
        report.bytesHashed += contentSize;
        if ( contentSize != entry.size || CORE::ConvertBytesToLowerHexString( sha256, CReleaseBlobIO::HashSize ) != entry.sha256 )
        {
            AddIssue( report, CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH, blobPath, "the content is not the one of the manifest (size or SHA-256)" );
            return;
        }
        if ( !CReleaseBlobIO::ComputeMerkleRoot( contentSize, static_cast< const UInt8* >( leafHashes.GetConstBufferPtr() ), merkleRoot ) || merkleRoot != entry.merkleRoot )
        {
            AddIssue( report, CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH, blobPath, "the root of the hash tree is not the one of the manifest" );
            return;
        }
    }

    CORE::CString treePath;
    UInt64 treeSize = 0;
    if ( CRepositoryLayout::GetBlobTreePath( entry.blob, treePath ) && checked.insert( treePath ).second && repository.GetFileSize( treePath, treeSize ) )
    {
        const UInt64 expected = CReleaseBlobIO::GetLeafCount( entry.size ) * CReleaseBlobIO::HashSize;
        if ( treeSize != expected )
        {
            AddIssue( report, CRepositoryVerifier::ISSUE_TREE_INVALID, treePath, "it has " + CORE::ToString( treeSize ) + " bytes, " + CORE::ToString( expected ) + " are the leaf hashes of the blob" );
            return;
        }
        if ( settings.deep )
        {
            CORE::CDynamicBuffer treeBytes;
            CORE::CString error;
            CORE::CString merkleRoot;
            if ( !repository.ReadDocument( treePath, treeBytes, error ) || treeBytes.GetDataSize() != expected ||
                 !CReleaseBlobIO::ComputeMerkleRoot( entry.size, static_cast< const UInt8* >( treeBytes.GetConstBufferPtr() ), merkleRoot ) ||
                 merkleRoot != entry.merkleRoot )
            {
                AddIssue( report, CRepositoryVerifier::ISSUE_TREE_INVALID, treePath, "the leaf hashes do not give the root of the manifest" );
            }
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRepositoryVerifier::SIssue::SIssue( void )
    : kind( ISSUE_LISTING_FAILED )
    , path()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRepositoryVerifier::SIssue::SIssue( TIssueKind issueKind, const CORE::CString& issuePath, const CORE::CString& issueDetail )
    : kind( issueKind )
    , path( issuePath )
    , detail( issueDetail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRepositoryVerifier::SSettings::SSettings( void )
    : deep( false )
    , documentCodec( "json" )
    , atUtc( 0 )
    , readChunkBytes( 1024 * 1024 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRepositoryVerifier::SReport::SReport( void )
    : issues()
    , products( 0 )
    , pointersChecked( 0 )
    , manifestsChecked( 0 )
    , blobsChecked( 0 )
    , statementsChecked( 0 )
    , keysFromStatements( 0 )
    , bytesHashed( 0 )
    , temporaryFiles( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRepositoryVerifier::SReport::Clear( void )
{GUCEF_TRACE;

    *this = SReport();
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryVerifier::SReport::IsOk( void ) const
{GUCEF_TRACE;

    return issues.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryVerifier::SReport::Has( TIssueKind kind ) const
{GUCEF_TRACE;

    return Count( kind ) > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CRepositoryVerifier::SReport::Count( TIssueKind kind ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<issues.size(); ++i )
        if ( issues[ i ].kind == kind )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

const char*
CRepositoryVerifier::IssueKindToString( TIssueKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case ISSUE_LISTING_FAILED:          return "listing failed";
        case ISSUE_DOCUMENT_UNREADABLE:     return "document unreadable";
        case ISSUE_SIGNATURE_MISSING:       return "signature missing";
        case ISSUE_SIGNATURE_INVALID:       return "signature invalid";
        case ISSUE_DOCUMENT_INVALID:        return "document invalid";
        case ISSUE_MANIFEST_MISSING:        return "manifest missing";
        case ISSUE_POINTER_MISMATCH:        return "pointer mismatch";
        case ISSUE_MANIFEST_NAME_MISMATCH:  return "manifest name mismatch";
        case ISSUE_BLOB_MISSING:            return "blob missing";
        case ISSUE_BLOB_SIZE_MISMATCH:      return "blob size mismatch";
        case ISSUE_BLOB_CONTENT_MISMATCH:   return "blob content mismatch";
        case ISSUE_TREE_INVALID:            return "leaf hashes invalid";
        case ISSUE_KEY_STATEMENT_INVALID:   return "key statement invalid";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryVerifier::VerifyManifestBlobs( const CReleaseRepository& repository ,
                                          const CReleaseManifest& manifest     ,
                                          const SSettings& settings            ,
                                          SReport& report                      )
{GUCEF_TRACE;

    const size_t issuesBefore = report.issues.size();
    CORE::CString::StringSet checkedBlobs;
    TReleaseFileEntryVector entries;
    manifest.CollectBlobEntries( entries );
    for ( size_t f=0; f<entries.size(); ++f )
        CheckBlob( repository, entries[ f ], settings, checkedBlobs, report );
    return report.issues.size() == issuesBefore;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryVerifier::Verify( VFS::CVFS& vfs                         ,
                             const CORE::CString& repositoryVfsPath ,
                             const CTrustedKeySet& givenKeys        ,
                             const SSettings& settings              ,
                             SReport& report                        )
{GUCEF_TRACE;

    report.Clear();
    const UInt64 atUtc = 0 != settings.atUtc ? settings.atUtc : CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    CReleaseRepository repository( vfs, repositoryVfsPath );

    // the keys of the statements of the repository, as a client that holds the given keys would follow them
    CTrustedKeySet effectiveKeys( givenKeys );
    {
        CKeyStatementStore statements( repository, settings.documentCodec );
        CKeyStatementResolver::SReport resolved;
        CKeyStatementResolver::Resolve( statements, effectiveKeys, atUtc, resolved, settings.documentCodec );
        report.keysFromStatements = resolved.keysAdded;
        CORE::CString::StringVector statementPaths;
        if ( !statements.ListStatementPaths( statementPaths ) )
            AddIssue( report, ISSUE_LISTING_FAILED, CRepositoryLayout::GetKeysDirectory(), "the key statements cannot be listed" );
        report.statementsChecked = (UInt32) statementPaths.size();
        for ( size_t s=0; s<statementPaths.size(); ++s )
        {
            bool reached = false;
            for ( size_t o=0; o<resolved.outcomes.size(); ++o )
            {
                if ( resolved.outcomes[ o ].path != statementPaths[ s ] )
                    continue;
                reached = true;
                if ( CTrustedKeySet::STATEMENT_APPLIED != resolved.outcomes[ o ].verdict && CTrustedKeySet::STATEMENT_ALREADY_KNOWN != resolved.outcomes[ o ].verdict )
                    AddIssue( report, ISSUE_KEY_STATEMENT_INVALID, statementPaths[ s ], CORE::CString( CTrustedKeySet::StatementVerdictToString( resolved.outcomes[ o ].verdict ) ) + ": " + resolved.outcomes[ o ].detail );
            }
            if ( !reached )
                AddIssue( report, ISSUE_KEY_STATEMENT_INVALID, statementPaths[ s ], "no trusted key leads to this statement" );
        }
        if ( resolved.fetchFailures > 0 )
            AddIssue( report, ISSUE_KEY_STATEMENT_INVALID, CRepositoryLayout::GetKeysDirectory(), CORE::ToString( resolved.fetchFailures ) + " statements cannot be read" );
    }
    const CTrustedKeySet& trustedKeys = effectiveKeys;

    CORE::CString::StringVector products;
    if ( !repository.ListProducts( products ) )
    {
        AddIssue( report, ISSUE_LISTING_FAILED, repository.GetRepositoryVfsPath(), "the repository cannot be listed" );
        return false;
    }
    report.products = (UInt32) products.size();

    CORE::CString::StringSet checkedBlobs;
    for ( size_t p=0; p<products.size(); ++p )
    {
        const CORE::CString& product = products[ p ];

        // the pointers of the channels
        TPointerMap pointers;
        CORE::CString::StringVector channels;
        if ( !repository.ListChannels( product, channels ) )
            AddIssue( report, ISSUE_LISTING_FAILED, product + "/channels", "the channels cannot be listed" );
        for ( size_t c=0; c<channels.size(); ++c )
        {
            CORE::CString pointerPath;
            CRepositoryLayout::GetPointerPath( product, channels[ c ], pointerPath );
            ++report.pointersChecked;
            CSignedDocument document;
            if ( !ReadVerified( repository, pointerPath, CSignedDocument::DOCUMENTKIND_POINTER, trustedKeys, atUtc, document, report ) )
                continue;
            CChannelPointer pointer;
            CReleaseValidationReport validation;
            if ( !CReleaseRepository::DocumentFromBytes( document.GetDocument(), settings.documentCodec, pointer ) )
            {
                AddIssue( report, ISSUE_DOCUMENT_INVALID, pointerPath, "it is not a channel pointer" );
                continue;
            }
            pointer.Validate( validation );
            if ( !validation.IsValid() )
            {
                AddIssue( report, ISSUE_DOCUMENT_INVALID, pointerPath, validation.GetFirstErrorDescription() );
                continue;
            }
            if ( pointer.product != product || pointer.channel != channels[ c ] )
            {
                AddIssue( report, ISSUE_POINTER_MISMATCH, pointerPath, "it names " + pointer.product + "/" + pointer.channel );
                continue;
            }
            CORE::CString manifestPath;
            if ( !CRepositoryLayout::GetManifestPath( product, pointer.manifestName, manifestPath ) || !repository.FileExists( manifestPath ) )
            {
                AddIssue( report, ISSUE_MANIFEST_MISSING, pointerPath, "the manifest " + pointer.manifestName + " is not there" );
                continue;
            }
            pointers[ channels[ c ] ] = pointer;
        }

        // the manifests, with the blobs they refer to
        CORE::CString::StringVector manifestNames;
        if ( !repository.ListManifestNames( product, manifestNames ) )
            AddIssue( report, ISSUE_LISTING_FAILED, product + "/manifests", "the manifests cannot be listed" );
        CORE::CString::StringSet verifiedManifests;
        for ( size_t m=0; m<manifestNames.size(); ++m )
        {
            CORE::CString manifestPath;
            CRepositoryLayout::GetManifestPath( product, manifestNames[ m ], manifestPath );
            ++report.manifestsChecked;
            CSignedDocument document;
            if ( !ReadVerified( repository, manifestPath, CSignedDocument::DOCUMENTKIND_MANIFEST, trustedKeys, atUtc, document, report ) )
                continue;

            const CORE::CString bytesSha256 = CReleaseRepository::Sha256Hex( document.GetDocument() );
            UInt64 nameSequence = 0;
            CORE::CString nameSha256;
            if ( !ParseManifestName( manifestNames[ m ], nameSequence, nameSha256 ) || nameSha256 != bytesSha256 )
            {
                AddIssue( report, ISSUE_MANIFEST_NAME_MISMATCH, manifestPath, "the SHA-256 of its bytes is " + bytesSha256 );
                continue;
            }
            CReleaseManifest manifest;
            if ( !CReleaseRepository::DocumentFromBytes( document.GetDocument(), settings.documentCodec, manifest ) )
            {
                AddIssue( report, ISSUE_DOCUMENT_INVALID, manifestPath, "it is not a release manifest" );
                continue;
            }
            CReleaseValidationReport validation;
            manifest.Validate( validation );
            if ( !validation.IsValid() )
            {
                AddIssue( report, ISSUE_DOCUMENT_INVALID, manifestPath, validation.GetFirstErrorDescription() );
                continue;
            }
            if ( manifest.product != product || manifest.sequence != nameSequence )
            {
                AddIssue( report, ISSUE_MANIFEST_NAME_MISMATCH, manifestPath, "it is the manifest of " + manifest.product + " sequence " + CORE::ToString( manifest.sequence ) );
                continue;
            }
            verifiedManifests.insert( manifestNames[ m ] );

            TPointerMap::const_iterator pointer = pointers.begin();
            while ( pointer != pointers.end() )
            {
                if ( (*pointer).second.manifestName == manifestNames[ m ] && !(*pointer).second.IsConsistentWith( manifest, bytesSha256 ) )
                {
                    CORE::CString pointerPath;
                    CRepositoryLayout::GetPointerPath( product, (*pointer).first, pointerPath );
                    AddIssue( report, ISSUE_POINTER_MISMATCH, pointerPath, "it does not agree with the manifest " + manifestNames[ m ] + " (channel, sequence or SHA-256)" );
                }
                ++pointer;
            }

            {
                TReleaseFileEntryVector entries;
                manifest.CollectBlobEntries( entries );
                for ( size_t f=0; f<entries.size(); ++f )
                    CheckBlob( repository, entries[ f ], settings, checkedBlobs, report );
            }
        }

        // a pointer to a manifest that did not verify is not trusted either
        TPointerMap::const_iterator pointer = pointers.begin();
        while ( pointer != pointers.end() )
        {
            if ( verifiedManifests.find( (*pointer).second.manifestName ) == verifiedManifests.end() )
            {
                CORE::CString pointerPath;
                CRepositoryLayout::GetPointerPath( product, (*pointer).first, pointerPath );
                AddIssue( report, ISSUE_POINTER_MISMATCH, pointerPath, "the manifest it names, " + (*pointer).second.manifestName + ", did not verify" );
            }
            ++pointer;
        }
    }

    CORE::CString::StringVector blobFiles;
    repository.ListBlobDirectoryFiles( blobFiles );
    for ( size_t i=0; i<blobFiles.size(); ++i )
        if ( CReleaseRepository::IsTemporaryPath( blobFiles[ i ] ) )
            ++report.temporaryFiles;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RepositoryVerifier: " << repository.GetRepositoryVfsPath() << ": " << report.products << " products, "
        << report.pointersChecked << " pointers, " << report.manifestsChecked << " manifests, " << report.blobsChecked << " blobs"
        << ( settings.deep ? " hashed" : "" ) << ", " << report.issues.size() << " issues" );
    return report.IsOk();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
