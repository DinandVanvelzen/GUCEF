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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#include "gucefPATCHER_CRepositoryVerifier.h"
#define GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#endif /* GUCEF_PATCHER_CREPOSITORYVERIFIER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#include "gucefPATCHER_CKeyStatementStore.h"
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleasePromoter.h"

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

const CORE::CString CReleasePromoter::DefaultCopyThreadPoolName = "patcher.cpu";
const UInt32 CReleasePromoter::DefaultMaxParallelCopies = 4;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long the promoter waits for a copy at once before it looks again */
const Int32 AwaitSliceInMs = 50;

/*-------------------------------------------------------------------------*/

/** One blob of the release to bring to the target repository, and what became of it */
struct SBlobWork
{
    VFS::CVFS* vfs;
    CORE::CString sourceBlob;               /**< VFS paths */
    CORE::CString targetBlob;
    CORE::CString sourceTree;
    CORE::CString targetTree;
    CORE::CString encoding;
    CORE::CString sha256;
    CORE::CString merkleRoot;
    UInt64 size;
    UInt64 storedSize;
    UInt32 chunkBytes;
    bool deepExisting;                      /**< a blob that is there already is read and compared too */
    bool ran;
    bool ok;
    bool copied;
    bool present;
    UInt64 bytesCopied;
    UInt64 bytesHashed;
    CORE::CString error;

    SBlobWork( void )
        : vfs( GUCEF_NULL ), sourceBlob(), targetBlob(), sourceTree(), targetTree(), encoding(), sha256(), merkleRoot()
        , size( 0 ), storedSize( 0 ), chunkBytes( 0 ), deepExisting( false ), ran( false ), ok( false ), copied( false )
        , present( false ), bytesCopied( 0 ), bytesHashed( 0 ), error()
    {GUCEF_TRACE;
    }
};
typedef GUCEF::vector< SBlobWork* > TBlobWorkVector;

/*-------------------------------------------------------------------------*/

/** Whether the file of the VFS path has exactly this size */
bool
HasSize( VFS::CVFS& vfs, const CORE::CString& path, UInt64 size )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    return vfs.FileExists( path ) && vfs.GetFileMetaData( path, metaData ) && metaData.hasResourceSizeInBytes && metaData.resourceSizeInBytes == size;
}

/*-------------------------------------------------------------------------*/

/** Reads a blob as stored and compares what it decodes to with the entry; the leaf hashes are kept when asked for */
bool
CheckBlobContent( SBlobWork& work, const CORE::CString& path, CORE::CDynamicBuffer* leafHashes, CORE::CString& error )
{GUCEF_TRACE;

    UInt8 sha256[ CReleaseBlobIO::HashSize ];
    UInt64 contentSize = 0;
    CORE::CDynamicBuffer leaves;
    if ( !CReleaseBlobIO::HashBlob( *work.vfs, path, work.encoding, work.chunkBytes, sha256, contentSize, &leaves, GUCEF_NULL, error ) )
        return false;
    work.bytesHashed += contentSize;
    if ( contentSize != work.size || CORE::ConvertBytesToLowerHexString( sha256, CReleaseBlobIO::HashSize ) != work.sha256 )
    {
        error = "the content is not the one of the manifest (size or SHA-256)";
        return false;
    }
    CORE::CString merkleRoot;
    if ( !CReleaseBlobIO::ComputeMerkleRoot( contentSize, static_cast< const UInt8* >( leaves.GetConstBufferPtr() ), merkleRoot ) || merkleRoot != work.merkleRoot )
    {
        error = "the root of the hash tree is not the one of the manifest";
        return false;
    }
    if ( GUCEF_NULL != leafHashes )
        *leafHashes = leaves;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The leaf hash file of the blob: copied when the source has one that is right and the target has none */
bool
CopyTreeFile( SBlobWork& work, CORE::CString& error )
{GUCEF_TRACE;

    if ( !work.vfs->FileExists( work.sourceTree ) )
        return true;
    const UInt64 expected = CReleaseBlobIO::GetLeafCount( work.size ) * CReleaseBlobIO::HashSize;
    if ( HasSize( *work.vfs, work.targetTree, expected ) )
        return true;
    CORE::CDynamicBuffer bytes;
    if ( !HasSize( *work.vfs, work.sourceTree, expected ) || !work.vfs->LoadFile( bytes, work.sourceTree, "rb" ) || bytes.GetDataSize() != expected )
    {
        error = "the leaf hash file \"" + work.sourceTree + "\" is not the leaf hashes of the blob";
        return false;
    }
    CORE::CString merkleRoot;
    if ( !CReleaseBlobIO::ComputeMerkleRoot( work.size, static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), merkleRoot ) || merkleRoot != work.merkleRoot )
    {
        error = "the leaf hashes in \"" + work.sourceTree + "\" do not give the root of the manifest";
        return false;
    }
    if ( !work.vfs->StoreAsFileAtomically( work.targetTree, bytes, true ) )
    {
        error = "the leaf hash file \"" + work.targetTree + "\" cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The work of one pool task: the blob in the target repository, verified, and its leaf hash file */
void
BringBlob( SBlobWork& work )
{GUCEF_TRACE;

    work.ran = true;
    CORE::CString error;
    bool present = HasSize( *work.vfs, work.targetBlob, work.storedSize );
    if ( present && work.deepExisting && !CheckBlobContent( work, work.targetBlob, GUCEF_NULL, error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePromoter: the blob \"" << work.targetBlob << "\" of the target is damaged and is written again: " << error );
        present = false;
        error.Clear();
    }

    if ( present )
    {
        work.present = true;
    }
    else
    {
        const CORE::CString partialPath = CReleaseRepository::MakePartialPath( work.targetBlob );
        UInt8 storedDigest[ CReleaseBlobIO::HashSize ];
        bool ok = CReleaseBlobIO::CopyContent( *work.vfs, work.sourceBlob, partialPath, work.storedSize, work.chunkBytes, storedDigest, GUCEF_NULL, error );
        if ( ok )
        {
            // read back what was written, not what was read: the copy is as good as what the target holds
            ok = CheckBlobContent( work, partialPath, GUCEF_NULL, error );
        }
        if ( ok && !work.vfs->MoveFileAtomically( partialPath, work.targetBlob, true ) )
        {
            ok = false;
            error = "the blob \"" + work.targetBlob + "\" cannot be renamed into place";
        }
        if ( !ok )
        {
            work.vfs->DeleteFile( partialPath, true );
            work.ok = false;
            work.error = "the blob \"" + work.sourceBlob + "\" cannot be brought to the target: " + error;
            return;
        }
        work.copied = true;
        work.bytesCopied = work.storedSize;
    }

    if ( !CopyTreeFile( work, error ) )
    {
        work.ok = false;
        work.error = error;
        return;
    }
    work.ok = true;
}

/*-------------------------------------------------------------------------*/

/** Carries the pool tasks of the copies: the member function the tasks run, on an object they hold while they run */
class CBlobCopyTasks : public CORE::CTSharedObjCreator< CBlobCopyTasks, MT::CMutex >
{
    public:

    CBlobCopyTasks( void )
        : CORE::CTSharedObjCreator< CBlobCopyTasks, MT::CMutex >( this )
    {GUCEF_TRACE;
    }

    virtual ~CBlobCopyTasks()
    {GUCEF_TRACE;
    }

    bool Run( SBlobWork* work )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == work )
            return true;
        try
        {
            BringBlob( *work );
        }
        catch ( ... )
        {
            work->ok = false;
            work->error = "an exception ended the copy of the blob \"" + work->sourceBlob + "\"";
        }
        work->ran = true;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

void
AddError( CReleasePromoter::SResult& result, const CORE::CString& error )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ReleasePromoter: " << error );
    result.errors.push_back( error );
}

/*-------------------------------------------------------------------------*/

void
AddWarning( CReleasePromoter::SResult& result, const CORE::CString& warning )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePromoter: " << warning );
    result.warnings.push_back( warning );
}

/*-------------------------------------------------------------------------*/

/** Reads a signed document of a repository and verifies it; false with the reason in words */
bool
ReadVerifiedDocument( const CReleaseRepository& repository       ,
                      const CORE::CString& path                  ,
                      CSignedDocument::TDocumentKind kind        ,
                      const CTrustedKeySet& keys                 ,
                      UInt64 atUtc                               ,
                      CSignedDocument& document                  ,
                      CORE::CString& error                       )
{GUCEF_TRACE;

    bool hasSignature = false;
    CORE::CString readError;
    if ( !repository.ReadSignedDocument( path, document, hasSignature, readError ) )
    {
        error = readError;
        return false;
    }
    if ( !hasSignature )
    {
        error = "\"" + path + "\" has no signature file";
        return false;
    }
    const CSignedDocument::TVerifyResult verified = document.Verify( kind, keys, atUtc );
    if ( CSignedDocument::VERIFY_OK != verified )
    {
        error = "\"" + path + "\" does not verify: " + CSignedDocument::VerifyResultToString( verified );
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePromoter::SSettings::SSettings( void )
    : product()
    , sourceChannel()
    , targetChannel()
    , sourceRepositoryPath()
    , targetRepositoryPath()
    , sequence( 0 )
    , deep( false )
    , dryRun( false )
    , createdUtc( 0 )
    , atUtc( 0 )
    , documentCodec( "json" )
    , readChunkBytes( 1024 * 1024 )
    , maxParallelCopies( DefaultMaxParallelCopies )
    , copyThreadPoolName( DefaultCopyThreadPoolName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleasePromoter::SSettings::IsAcrossRepositories( void ) const
{GUCEF_TRACE;

    return !targetRepositoryPath.IsNULLOrEmpty() &&
           CReleaseRepository::NormaliseVfsPath( targetRepositoryPath ) != CReleaseRepository::NormaliseVfsPath( sourceRepositoryPath );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePromoter::SSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( sourceRepositoryPath.IsNULLOrEmpty() )
        problem = "no source repository is given";
    else if ( !CReleaseDocumentRules::IsIdentifier( product ) || CRepositoryLayout::IsReservedTopLevelName( product ) )
        problem = "the product \"" + product + "\" is not an identifier of a product";
    else if ( !CReleaseDocumentRules::IsIdentifier( sourceChannel ) )
        problem = "the source channel \"" + sourceChannel + "\" is not an identifier";
    else if ( !CReleaseDocumentRules::IsIdentifier( targetChannel ) )
        problem = "the target channel \"" + targetChannel + "\" is not an identifier";
    else if ( sourceChannel == targetChannel && !IsAcrossRepositories() )
        problem = "the source and the target are the same channel of the same repository: nothing to promote";
    else if ( documentCodec.IsNULLOrEmpty() )
        problem = "no document codec is given";
    else if ( 0 == readChunkBytes || 0 != readChunkBytes % ( 64 * 1024 ) || readChunkBytes > 64 * 1024 * 1024 )
        problem = "the read chunk size must be a multiple of 64 KiB, at most 64 MiB";
    else if ( 0 == maxParallelCopies )
        problem = "at least one copy at a time is needed";
    else if ( copyThreadPoolName.IsNULLOrEmpty() )
        problem = "the copies need a thread pool name";
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CReleasePromoter::SResult::SResult( void )
    : success( false )
    , dryRun( false )
    , unchanged( false )
    , errors()
    , warnings()
    , product()
    , sourceChannel()
    , targetChannel()
    , sourceSequence( 0 )
    , sequence( 0 )
    , previousTargetSequence( 0 )
    , sourceManifestName()
    , manifestName()
    , manifestSha256()
    , manifestPath()
    , pointerPath()
    , blobsInRelease( 0 )
    , blobsCopied( 0 )
    , blobsPresent( 0 )
    , bytesCopied( 0 )
    , bytesHashed( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleasePromoter::SResult::Clear( void )
{GUCEF_TRACE;

    *this = SResult();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleasePromoter::SResult::GetFirstError( void ) const
{GUCEF_TRACE;

    return errors.empty() ? CORE::CString::Empty : errors.front();
}

/*-------------------------------------------------------------------------*/

CReleasePromoter::CReleasePromoter( void )
    : m_vfs( &VFS::CVfsGlobal::Instance()->GetVfs() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePromoter::CReleasePromoter( VFS::CVFS& vfs )
    : m_vfs( &vfs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleasePromoter::Promote( const SSettings& settings          ,
                           const CTrustedKeySet& trustedKeys  ,
                           const UInt8* privateKeySeed        ,
                           SResult& result                    )
{GUCEF_TRACE;

    result.Clear();
    result.dryRun = settings.dryRun;
    result.product = settings.product;
    result.sourceChannel = settings.sourceChannel;
    result.targetChannel = settings.targetChannel;

    CORE::CString problem;
    if ( !settings.IsValid( problem ) )
    {
        AddError( result, "the settings are not valid: " + problem );
        return false;
    }
    if ( GUCEF_NULL == privateKeySeed )
    {
        AddError( result, "no private key is given" );
        return false;
    }
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() )
    {
        AddError( result, "there is no ed25519 signature codec (codecspluginMONOCYPHER): the release cannot be signed" );
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( settings.documentCodec, codec, false ) || codec.IsNULL() )
    {
        AddError( result, "there is no data store codec \"" + settings.documentCodec + "\" for the documents (dstorepluginJSONPARSER for json)" );
        return false;
    }

    const UInt64 nowUtc = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    const UInt64 atUtc = 0 != settings.atUtc ? settings.atUtc : nowUtc;
    const bool across = settings.IsAcrossRepositories();
    const CORE::CString sourcePath = CReleaseRepository::NormaliseVfsPath( settings.sourceRepositoryPath );
    const CORE::CString targetPath = across ? CReleaseRepository::NormaliseVfsPath( settings.targetRepositoryPath ) : sourcePath;
    const CReleaseRepository source( *m_vfs, sourcePath );
    const CReleaseRepository target( *m_vfs, targetPath );
    if ( !m_vfs->DirExists( sourcePath ) )
    {
        AddError( result, "the source repository \"" + sourcePath + "\" is not a directory of the VFS" );
        return false;
    }
    if ( !target.IsWriteable() )
    {
        AddError( result, "the repository \"" + targetPath + "\" is not on a writeable mount of the VFS" );
        return false;
    }

    // the keys: the given ones and what the key statements of the source repository add to them
    CTrustedKeySet keys( trustedKeys );
    {
        CKeyStatementStore statements( source, settings.documentCodec );
        CKeyStatementResolver::SReport resolved;
        CKeyStatementResolver::Resolve( statements, keys, atUtc, resolved, settings.documentCodec );
        for ( size_t o=0; o<resolved.outcomes.size(); ++o )
            if ( CTrustedKeySet::STATEMENT_APPLIED != resolved.outcomes[ o ].verdict && CTrustedKeySet::STATEMENT_ALREADY_KNOWN != resolved.outcomes[ o ].verdict )
                AddWarning( result, "the key statement " + resolved.outcomes[ o ].path + " is not used: " + CTrustedKeySet::StatementVerdictToString( resolved.outcomes[ o ].verdict ) + ": " + resolved.outcomes[ o ].detail );
    }

    // the release of the source channel: the pointer, and the manifest it names, both verified
    CORE::CString sourcePointerPath;
    CRepositoryLayout::GetPointerPath( settings.product, settings.sourceChannel, sourcePointerPath );
    if ( !source.FileExists( sourcePointerPath ) )
    {
        AddError( result, "the source repository has no pointer for " + settings.product + "/" + settings.sourceChannel + " (" + sourcePointerPath + ")" );
        return false;
    }
    CSignedDocument signedSourcePointer;
    CORE::CString error;
    if ( !ReadVerifiedDocument( source, sourcePointerPath, CSignedDocument::DOCUMENTKIND_POINTER, keys, atUtc, signedSourcePointer, error ) )
    {
        AddError( result, "the pointer of the source channel is refused: " + error );
        return false;
    }
    CChannelPointer sourcePointer;
    if ( !CReleaseRepository::DocumentFromBytes( signedSourcePointer.GetDocument(), settings.documentCodec, sourcePointer ) || !sourcePointer.IsValid() )
    {
        AddError( result, "the pointer \"" + sourcePointerPath + "\" is not a valid channel pointer" );
        return false;
    }
    if ( sourcePointer.product != settings.product || sourcePointer.channel != settings.sourceChannel )
    {
        AddError( result, "the pointer \"" + sourcePointerPath + "\" names " + sourcePointer.product + "/" + sourcePointer.channel );
        return false;
    }

    CORE::CString sourceManifestPath;
    if ( !CRepositoryLayout::GetManifestPath( settings.product, sourcePointer.manifestName, sourceManifestPath ) || !source.FileExists( sourceManifestPath ) )
    {
        AddError( result, "the manifest " + sourcePointer.manifestName + " that the source pointer names is not there" );
        return false;
    }
    CSignedDocument signedSourceManifest;
    if ( !ReadVerifiedDocument( source, sourceManifestPath, CSignedDocument::DOCUMENTKIND_MANIFEST, keys, atUtc, signedSourceManifest, error ) )
    {
        AddError( result, "the manifest of the source release is refused: " + error );
        return false;
    }
    const CORE::CString sourceManifestSha256 = CReleaseRepository::Sha256Hex( signedSourceManifest.GetDocument() );
    CReleaseManifest sourceManifest;
    CReleaseValidationReport validation;
    if ( !CReleaseRepository::DocumentFromBytes( signedSourceManifest.GetDocument(), settings.documentCodec, sourceManifest ) )
    {
        AddError( result, "the manifest \"" + sourceManifestPath + "\" is not a release manifest" );
        return false;
    }
    sourceManifest.Validate( validation );
    if ( !validation.IsValid() )
    {
        AddError( result, "the manifest \"" + sourceManifestPath + "\" is not valid: " + validation.GetFirstErrorDescription() );
        return false;
    }
    if ( !sourcePointer.IsConsistentWith( sourceManifest, sourceManifestSha256 ) )
    {
        AddError( result, "the source pointer does not agree with the manifest it names (channel, sequence or SHA-256)" );
        return false;
    }
    if ( sourceManifest.IsExpired( atUtc ) )
    {
        AddError( result, "the release has expired: it is not promoted" );
        return false;
    }
    result.sourceSequence = sourceManifest.sequence;
    result.sourceManifestName = sourcePointer.manifestName;

    // the sequence on the target channel
    CORE::CString targetPointerPath;
    CRepositoryLayout::GetPointerPath( settings.product, settings.targetChannel, targetPointerPath );
    result.pointerPath = target.GetVfsPath( targetPointerPath );
    CChannelPointer currentTarget;
    bool hasCurrentTarget = false;
    if ( target.FileExists( targetPointerPath ) )
    {
        CORE::CDynamicBuffer pointerBytes;
        if ( !target.ReadDocument( targetPointerPath, pointerBytes, error ) ||
             !CReleaseRepository::DocumentFromBytes( pointerBytes, settings.documentCodec, currentTarget ) || !currentTarget.IsValid() )
        {
            AddError( result, "the pointer \"" + targetPointerPath + "\" of the target channel cannot be read: check the repository (verify-repo) before promoting" );
            return false;
        }
        if ( currentTarget.product != settings.product || currentTarget.channel != settings.targetChannel )
        {
            AddError( result, "the pointer \"" + targetPointerPath + "\" names " + currentTarget.product + "/" + currentTarget.channel );
            return false;
        }
        hasCurrentTarget = true;
        result.previousTargetSequence = currentTarget.sequence;
    }
    const UInt64 newSequence = 0 != settings.sequence ? settings.sequence : sourceManifest.sequence;
    if ( newSequence < sourceManifest.sequence && 0 != settings.sequence )
        AddWarning( result, "the release gets a lower sequence on the target channel than it has on the source channel" );
    result.sequence = newSequence;

    // the manifest of the release for the target channel: the same release, named for the channel it is in
    CReleaseManifest targetManifest( sourceManifest );
    targetManifest.channel = settings.targetChannel;
    targetManifest.sequence = newSequence;
    CORE::CDynamicBuffer manifestBytes;
    CReleaseManifest readBack;
    CReleaseValidationReport targetValidation;
    targetManifest.Validate( targetValidation );
    if ( !targetValidation.IsValid() )
    {
        AddError( result, "the manifest for the target channel is not valid: " + targetValidation.GetFirstErrorDescription() );
        return false;
    }
    if ( !CReleaseRepository::DocumentToBytes( targetManifest, settings.documentCodec, manifestBytes ) ||
         !CReleaseRepository::DocumentFromBytes( manifestBytes, settings.documentCodec, readBack ) )
    {
        AddError( result, "the manifest cannot be written with the codec \"" + settings.documentCodec + "\" and read back" );
        return false;
    }
    result.manifestSha256 = CReleaseRepository::Sha256Hex( manifestBytes );
    CORE::CString manifestRepositoryPath;
    if ( !CRepositoryLayout::GetManifestName( newSequence, result.manifestSha256, result.manifestName ) ||
         !CRepositoryLayout::GetManifestPath( settings.product, result.manifestName, manifestRepositoryPath ) )
    {
        AddError( result, "the manifest cannot be named" );
        return false;
    }
    result.manifestPath = target.GetVfsPath( manifestRepositoryPath );

    if ( hasCurrentTarget )
    {
        if ( newSequence < currentTarget.sequence )
        {
            AddError( result, "the sequence " + CORE::ToString( newSequence ) + " is below the sequence " + CORE::ToString( currentTarget.sequence ) +
                              " of the pointer of " + settings.product + "/" + settings.targetChannel + ": a release is never rolled back by a promotion; give a higher --sequence" );
            return false;
        }
        if ( newSequence == currentTarget.sequence )
        {
            if ( currentTarget.manifestName == result.manifestName && currentTarget.manifestSha256 == result.manifestSha256 && target.FileExists( manifestRepositoryPath ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePromoter: " << settings.product << "/" << settings.targetChannel << " names this release already, sequence " << newSequence );
                result.unchanged = true;
                result.success = true;
                return true;
            }
            AddError( result, "the sequence " + CORE::ToString( newSequence ) + " is the sequence of the pointer of " + settings.product + "/" + settings.targetChannel +
                              " and it names another release: a sequence is never reused; give a higher --sequence" );
            return false;
        }
    }

    // a sequence is never reused on a channel: another manifest of the target channel with this sequence is from a publish that did not reach its pointer
    {
        CORE::CString::StringVector manifestNames;
        target.ListManifestNames( settings.product, manifestNames );
        const CORE::CString sequencePrefix = CORE::ToString( newSequence ) + "-";
        for ( size_t i=0; i<manifestNames.size(); ++i )
        {
            if ( manifestNames[ i ] == result.manifestName || !manifestNames[ i ].StartsWith( sequencePrefix ) )
                continue;
            CORE::CString otherPath;
            CORE::CString readError;
            CORE::CDynamicBuffer otherBytes;
            CReleaseManifest other;
            const bool readable = CRepositoryLayout::GetManifestPath( settings.product, manifestNames[ i ], otherPath ) &&
                                  target.ReadDocument( otherPath, otherBytes, readError ) &&
                                  CReleaseRepository::DocumentFromBytes( otherBytes, settings.documentCodec, other );
            if ( !readable || other.channel == settings.targetChannel )
            {
                AddError( result, "the target repository has another manifest of the sequence " + CORE::ToString( newSequence ) + " for the channel " +
                                  settings.targetChannel + " (" + manifestNames[ i ] + "): give a higher --sequence" );
                return false;
            }
        }
    }

    // the blobs: all there and sound before anything is written
    CRepositoryVerifier::SSettings verifierSettings;
    verifierSettings.deep = settings.deep;
    verifierSettings.documentCodec = settings.documentCodec;
    verifierSettings.readChunkBytes = settings.readChunkBytes;
    CRepositoryVerifier::SReport blobReport;
    {
        CORE::CString::StringSet distinct;
        TReleaseFileEntryVector blobEntries;
        sourceManifest.CollectBlobEntries( blobEntries );
        for ( size_t f=0; f<blobEntries.size(); ++f )
            distinct.insert( blobEntries[ f ].blob + "/" + blobEntries[ f ].encoding );
        result.blobsInRelease = (UInt32) distinct.size();
    }
    if ( !CRepositoryVerifier::VerifyManifestBlobs( source, sourceManifest, verifierSettings, blobReport ) )
    {
        for ( size_t i=0; i<blobReport.issues.size() && i<5; ++i )
            AddError( result, "the source release has a problem: " + CORE::CString( CRepositoryVerifier::IssueKindToString( blobReport.issues[ i ].kind ) ) + ": " + blobReport.issues[ i ].path + ": " + blobReport.issues[ i ].detail );
        if ( blobReport.issues.size() > 5 )
            AddError( result, CORE::ToString( blobReport.issues.size() - 5 ) + " more problems with the blobs of the source release" );
        return false;
    }
    result.bytesHashed += blobReport.bytesHashed;

    if ( across )
    {
        // the blobs the target lacks, brought over verified, a bounded number at a time on the pool
        TBlobWorkVector works;
        CORE::CString::StringSet seen;
        TReleaseFileEntryVector blobEntries;
        sourceManifest.CollectBlobEntries( blobEntries );
        {
            for ( size_t f=0; f<blobEntries.size(); ++f )
            {
                const CReleaseFileEntry& entry = blobEntries[ f ];
                CORE::CString blobPath;
                CORE::CString treePath;
                if ( !CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath ) || !CRepositoryLayout::GetBlobTreePath( entry.blob, treePath ) ||
                     !seen.insert( blobPath ).second )
                    continue;
                SBlobWork* work = GUCEF_NEW SBlobWork();
                work->vfs = m_vfs;
                work->sourceBlob = source.GetVfsPath( blobPath );
                work->targetBlob = target.GetVfsPath( blobPath );
                work->sourceTree = source.GetVfsPath( treePath );
                work->targetTree = target.GetVfsPath( treePath );
                work->encoding = entry.encoding;
                work->sha256 = entry.sha256;
                work->merkleRoot = entry.merkleRoot;
                work->size = entry.size;
                work->storedSize = entry.storedSize;
                work->chunkBytes = settings.readChunkBytes;
                work->deepExisting = settings.deep;
                works.push_back( work );
            }
        }

        if ( settings.dryRun )
        {
            for ( size_t w=0; w<works.size(); ++w )
            {
                if ( HasSize( *m_vfs, works[ w ]->targetBlob, works[ w ]->storedSize ) )
                    ++result.blobsPresent;
                else
                {
                    ++result.blobsCopied;
                    result.bytesCopied += works[ w ]->storedSize;
                }
                GUCEF_DELETE works[ w ];
            }
            works.clear();
        }
        else
        {
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( settings.copyThreadPoolName, true );
            if ( !pool.IsNULL() && 0 == pool->GetDesiredMinNrOfWorkerThreads() )
                pool->SetDesiredMinNrOfWorkerThreads( 1 );
            CBlobCopyTasks::TSharedPtrType tasks = CBlobCopyTasks::CreateSharedObj();
            CORE::CFutureResultGroup inFlight;
            size_t next = 0;
            size_t running = 0;
            bool failed = false;
            for ( ;; )
            {
                while ( !failed && running < settings.maxParallelCopies && next < works.size() )
                {
                    SBlobWork* work = works[ next++ ];
                    CORE::CFutureResult future( CORE::TASKSTATUS_QUEUEING_FAILED );
                    if ( !pool.IsNULL() )
                    {
                        CORE::CASync async( pool );
                        future = async.QueueMemberCallback( tasks, &CBlobCopyTasks::Run, work );
                    }
                    if ( future.HasNoFuture() )
                    {
                        // the pool refused it: the copy is done here
                        tasks->Run( work );
                        continue;
                    }
                    inFlight.Add( future );
                    ++running;
                }
                if ( 0 == running )
                    break;
                inFlight.AwaitAny( AwaitSliceInMs );
                inFlight.RemoveReady();
                running = inFlight.GetCount();
                for ( size_t w=0; w<next; ++w )
                    if ( works[ w ]->ran && !works[ w ]->ok && !works[ w ]->error.IsNULLOrEmpty() )
                        failed = true;
            }
            // every started copy has ended here: what a failed one left is removed, nothing else
            for ( size_t w=0; w<works.size(); ++w )
            {
                const SBlobWork& work = *works[ w ];
                if ( !work.ran )
                    continue;
                if ( !work.ok )
                {
                    AddError( result, work.error.IsNULLOrEmpty() ? "a blob could not be brought to the target" : work.error );
                    failed = true;
                    continue;
                }
                if ( work.copied )
                {
                    ++result.blobsCopied;
                    result.bytesCopied += work.bytesCopied;
                }
                else
                    ++result.blobsPresent;
                result.bytesHashed += work.bytesHashed;
            }
            for ( size_t w=0; w<works.size(); ++w )
                GUCEF_DELETE works[ w ];
            works.clear();
            if ( failed )
            {
                if ( result.errors.empty() )
                    AddError( result, "a blob could not be brought to the target" );
                return false;
            }
        }
    }

    if ( settings.dryRun )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePromoter: dry run: " << settings.product << " " << settings.sourceChannel << " sequence " << sourceManifest.sequence <<
            " would become " << settings.targetChannel << " sequence " << newSequence << " as " << result.manifestName );
        result.success = true;
        return true;
    }

    // the target holds every blob now: the manifest, then the pointer
    if ( across )
    {
        CRepositoryVerifier::SReport targetReport;
        if ( !CRepositoryVerifier::VerifyManifestBlobs( target, sourceManifest, verifierSettings, targetReport ) )
        {
            AddError( result, "the target repository does not hold the release soundly after the copy: " +
                              ( targetReport.issues.empty() ? CORE::CString::Empty : targetReport.issues[ 0 ].path + ": " + targetReport.issues[ 0 ].detail ) );
            return false;
        }
    }

    CSignedDocument signedManifest;
    signedManifest.SetDocument( manifestBytes );
    if ( !signedManifest.Sign( CSignedDocument::DOCUMENTKIND_MANIFEST, privateKeySeed ) )
    {
        AddError( result, "the manifest cannot be signed" );
        return false;
    }
    CChannelPointer pointer;
    pointer.product = settings.product;
    pointer.channel = settings.targetChannel;
    pointer.sequence = newSequence;
    pointer.manifestName = result.manifestName;
    pointer.manifestSha256 = result.manifestSha256;
    pointer.createdUtc = 0 != settings.createdUtc ? settings.createdUtc : nowUtc;
    CReleaseValidationReport pointerReport;
    pointer.Validate( pointerReport );
    CORE::CDynamicBuffer pointerBytes;
    if ( !pointerReport.IsValid() || !CReleaseRepository::DocumentToBytes( pointer, settings.documentCodec, pointerBytes ) )
    {
        AddError( result, "the pointer cannot be made: " + pointerReport.GetFirstErrorDescription() );
        return false;
    }
    CSignedDocument signedPointer;
    signedPointer.SetDocument( pointerBytes );
    if ( !signedPointer.Sign( CSignedDocument::DOCUMENTKIND_POINTER, privateKeySeed ) )
    {
        AddError( result, "the pointer cannot be signed" );
        return false;
    }

    if ( !target.WriteSignedDocument( manifestRepositoryPath, signedManifest, error ) )
    {
        AddError( result, "the manifest cannot be written: " + error );
        return false;
    }

    // another writer of the target channel since the start: its release stays the current one
    {
        UInt64 nowSequence = 0;
        if ( target.FileExists( targetPointerPath ) )
        {
            CORE::CDynamicBuffer bytes;
            CChannelPointer again;
            if ( !target.ReadDocument( targetPointerPath, bytes, error ) || !CReleaseRepository::DocumentFromBytes( bytes, settings.documentCodec, again ) )
            {
                AddError( result, "the pointer of the target channel cannot be read again before it is written" );
                return false;
            }
            nowSequence = again.sequence;
        }
        if ( nowSequence != result.previousTargetSequence )
        {
            AddError( result, "the pointer of the target channel changed while the release was promoted: promote again" );
            return false;
        }
    }
    if ( !target.WriteSignedDocument( targetPointerPath, signedPointer, error ) )
    {
        AddError( result, "the pointer cannot be written: " + error );
        return false;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePromoter: " << settings.product << " " << settings.sourceChannel << " sequence " << sourceManifest.sequence <<
        " is " << settings.targetChannel << " sequence " << newSequence << " as " << result.manifestName << ( across ? ", " + CORE::ToString( result.blobsCopied ) + " blobs copied" : CORE::CString::Empty ) );
    result.success = true;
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
