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

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHJOB_H
#define GUCEF_PATCHER_CRELEASEPUBLISHJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#include "gucefPATCHER_CReleasePublisherSettings.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H
#include "gucefPATCHER_CReleasePublishResult.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CReleaseRepository;

/**
 *  One publish of CReleasePublisher, from the scan of the source to the pointer. The job runs on one thread, the
 *  calling thread of CReleasePublisher::Publish() or a thread of the job pool for PublishAsync(); it hands the hashing
 *  and the storing of blobs to the pool tasks of the cpu pool (CORE::CASync, one task per file, or per range of leaves
 *  of a large file plus one for the SHA-256 of the whole), with at most a bounded number of files in flight
 *  (CORE::CFutureResultGroup). The job never waits for a task from a thread of the cpu pool, so a pool of one thread
 *  works.
 *
 *  Order of the writes (design section 5.1): blobs, each to a temporary name and renamed into place, then the leaf hash
 *  files, the manifest and its signature, and last the pointer and its signature. A job that fails or is cancelled
 *  before the pointer leaves the pointer as it was and removes its temporary files.
 *
 *  For use by CReleasePublisher: the job is shared with the pool tasks, which hold it while they run.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePublishJob : public CORE::CTSharedObjCreator< CReleasePublishJob, MT::CMutex >
{
    public:

    enum TUnitKind
    {
        UNIT_HASH_FILE = 0      ,   /**< SHA-256 and all leaves in one pass */
        UNIT_HASH_CONTENT       ,   /**< the SHA-256 alone, beside UNIT_HASH_LEAVES tasks */
        UNIT_HASH_LEAVES        ,   /**< a range of leaves */
        UNIT_STORE_BLOB             /**< the blob: read again, hashed again, encoded and written */
    };

    struct SFile;

    /** The work of one pool task, filled in by that task alone */
    struct GUCEF_PATCHER_EXPORT_CPP SUnit
    {
        TUnitKind kind;
        SFile* file;
        UInt64 firstLeaf;
        UInt64 leafCount;
        CORE::CString encoding;                 /**< UNIT_STORE_BLOB: the encoding asked for */
        bool ran;
        bool ok;
        CORE::CString error;
        UInt8 sha256[ CReleaseBlobIO::HashSize ];
        CORE::CString storedEncoding;           /**< UNIT_STORE_BLOB: the encoding stored, identity when zlib does not make it smaller */
        UInt64 storedSize;
        UInt8* leafOutput;                      /**< the hashing tasks: where their leaf hashes go, in the buffer of the file */

        SUnit( void );
    };
    typedef GUCEF::vector< SUnit* > TUnitVector;

    enum TFileStage
    {
        STAGE_WAITING = 0   ,
        STAGE_HASHING       ,
        STAGE_STORING       ,
        STAGE_DONE          ,
        STAGE_FAILED
    };

    /** A file of the release while the job works on it */
    struct GUCEF_PATCHER_EXPORT_CPP SFile
    {
        CORE::CString path;                     /**< relative to the source, '/' separated: the path in the manifest */
        CORE::CString vfsPath;
        UInt64 size;
        bool executable;
        CORE::CDateTime modified;
        bool hasModified;
        UInt32 component;
        TFileStage stage;
        CORE::CDynamicBuffer leafHashes;        /**< the leaves of the DRN hash tree; tasks write into their own ranges */
        CORE::CString sha256;
        CORE::CString merkleRoot;
        CORE::CString encoding;
        UInt64 storedSize;
        SFile* sameContentAs;                   /**< another file of the release with this content, which owns the blob */
        bool isPackDelta;                       /**< not a file of the release: the delta file of a link of a pack, named in the manifest by its view path */
        UInt32 packIndex;                       /**< isPackDelta: the pack (SPack) whose new link this is */
        TUnitVector units;
        CORE::CFutureResult::TFutureResultVector futures;

        SFile( void );
        ~SFile();
        void ClearUnits( void );
    };
    typedef GUCEF::vector< SFile* > TFileVector;

    /** A pack of the release: the file, its version and the links of its chain (notes of the delta packs, section 12.7) */
    struct GUCEF_PATCHER_EXPORT_CPP SPack
    {
        UInt32 fileIndex;                       /**< the SFile of the pack */
        CORE::CString target;
        CORE::CString kind;
        CORE::CString version;
        TReleasePackDeltaVector carried;        /**< links of the previous release that lead to the previous version, oldest first */
        bool hasNewLink;
        CORE::CString newFromVersion;
        CORE::CString newToVersion;
        UInt32 newLinkFileIndex;                /**< the SFile of the delta file of the new link */
        SPack( void );
    };
    typedef GUCEF::vector< SPack > TPackVector;

    CReleasePublishJob( void );

    virtual ~CReleasePublishJob();

    /** Takes a copy of the settings and of the private key seed (wiped when the job ends) */
    void Setup( VFS::CVFS& vfs, const CReleasePublisherSettings& settings, const UInt8* privateKeySeed );

    /** The publish on the calling thread; the result is also kept for GetResult() */
    bool Run( void );

    /** For PublishAsync(): Run() on a thread of the job pool, then completes the future */
    bool RunAsync( void );

    /** The future that RunAsync() completes; a cancellation requested on it stops the job */
    void SetFutureSource( const CORE::CFutureResultSource& source );

    /** The strategies that make the deltas of packs, not owned; GUCEF_NULL, the default, publishes every file as it is */
    void SetContentUpdateRegistry( const CContentUpdateRegistry* registry );

    /** The work of a pool task */
    bool RunUnit( SUnit* unit );

    CReleasePublishProgress& GetProgress( void );

    const CReleasePublishProgress& GetProgress( void ) const;

    /** The result, complete once Run() returned */
    CReleasePublishResult GetResult( void ) const;

    bool IsFinished( void ) const;

    private:

    typedef GUCEF::vector< CORE::CGlobPattern > TGlobVector;

    typedef GUCEF::map< CORE::CString, SFile* > TBlobOwnerMap;

    CReleasePublishJob( const CReleasePublishJob& src );                /**< not implemented */
    CReleasePublishJob& operator=( const CReleasePublishJob& src );     /**< not implemented */

    bool RunPublish( CReleasePublishResult& result );
    bool PrepareSettings( CReleasePublishResult& result );
    bool ReadCurrentPointer( const CReleaseRepository& repository, CReleasePublishResult& result );
    bool Scan( CReleasePublishResult& result );
    bool PreparePacks( const CReleaseRepository& repository, CReleasePublishResult& result );
    void PreparePack( const CReleaseRepository& repository, IContentUpdateStrategy& strategy, const CReleaseManifest* previous,
                      UInt32 fileIndex, UInt32& packCounter, CReleasePublishResult& result );
    bool LoadPreviousManifest( const CReleaseRepository& repository, CReleaseManifest& manifest );
    bool ExtractBlob( const CReleaseRepository& repository, const CReleaseFileEntry& entry, const CORE::CString& targetVfsPath, CORE::CString& error );
    bool ProcessFiles( const CReleaseRepository& repository, CReleasePublishResult& result );
    bool StartHashing( SFile& file );
    bool FinishHashing( SFile& file, const CReleaseRepository& repository, CReleasePublishResult& result );
    bool FinishStoring( SFile& file, CReleasePublishResult& result );
    bool WriteTreeFile( SFile& file, const CReleaseRepository& repository, CReleasePublishResult& result );
    bool QueueUnit( SFile& file, SUnit* unit );
    bool AreUnitsReady( const SFile& file ) const;
    bool CollectUnitErrors( SFile& file, CReleasePublishResult& result );
    bool FindExistingBlob( const CReleaseRepository& repository, const CORE::CString& sha256, UInt64 size,
                           const CORE::CString& preferredEncoding, CORE::CString& encoding, UInt64& storedSize,
                           CReleasePublishResult& result );
    CORE::CString ChooseEncoding( const SFile& file ) const;
    bool BuildManifest( CReleaseManifest& manifest, CReleasePublishResult& result );
    bool WriteDocuments( const CReleaseRepository& repository, CReleasePublishResult& result );
    bool IsCancelled( void );
    bool Matches( const TGlobVector& globs, const CORE::CString& path ) const;
    void WaitForAllUnits( void );
    void AddError( CReleasePublishResult& result, const CORE::CString& error );
    void AddWarning( CReleasePublishResult& result, const CORE::CString& warning );
    void Cleanup( void );

    VFS::CVFS* m_vfs;
    CReleasePublisherSettings m_settings;
    UInt8 m_seed[ CSignedDocument::PrivateKeySeedSize ];
    bool m_hasSeed;
    CORE::CString m_sourcePath;
    CORE::CString m_repositoryPath;
    CReleasePublisherSettings::TComponentRuleVector m_components;
    GUCEF::vector< TGlobVector > m_componentGlobs;
    TGlobVector m_includes;
    TGlobVector m_excludes;
    UInt64 m_sequence;
    UInt64 m_previousSequence;
    UInt64 m_createdUtc;
    bool m_zlibAvailable;
    UInt32 m_maxFilesInFlight;
    CORE::ThreadPoolPtr m_cpuPool;
    TFileVector m_files;
    const CContentUpdateRegistry* m_contentRegistry;
    TPackVector m_packs;
    CORE::CString m_packScratch;
    UInt32 m_packDeltasMade;
    UInt64 m_packDeltaBytes;
    TBlobOwnerMap m_blobOwners;
    CORE::CFutureResultGroup m_inFlight;
    CReleasePublishProgress m_progress;
    CORE::CFutureResultSource m_futureSource;
    bool m_hasFutureSource;
    CReleasePublishResult m_result;
    bool m_finished;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CReleasePublishJob, MT::CMutex > CReleasePublishJobPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPUBLISHJOB_H ? */
