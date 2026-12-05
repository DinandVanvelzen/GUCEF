/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#define GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#include "gucefASSETSTORE_CAssetIngestJob.h"
#define GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTRESULT_H
#include "gucefASSETSTORE_CAssetIngestResult.h"
#define GUCEF_ASSETSTORE_CASSETINGESTRESULT_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTRESULT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPrimaryAssetStore;
class CAssetEarlierDocuments;

/**
 *  The ingest pipeline of the primary store, run on the calling thread:
 *    1. stage: a download is in the staging area of its location already; a pack from disk is copied into
 *       "<location>/staging/<ingest>/content" or referenced in place (then it has to be inside a location)
 *    2. identify: every file with its SHA-256 and size; the content of archives the VFS can mount is taken in,
 *       that of archives inside them as well, under the twin folder of each ("a.zip/b.zip/c"), to the depth
 *       MaxArchiveDepth; a pack whose source item, or all of whose file digests, the catalogue has already is a
 *       duplicate (skipped or kept by the duplicate policy)
 *    3. normalise: the metadata normaliser of the store (or the generic one, or the one for disk) for the pack; for
 *       every asset its keywords and, by the category rules on its name, its category
 *    4. analyse: the content analysers, as bounded pool tasks; resumable per asset
 *    5. convert: the converter hook when the keep policy asks for converted content, else "conversion pending". A
 *       pack the converter refuses (its licence record does not allow it) stays as original with the state
 *       "conversion refused", one whose conversion ends with errors as original with the state "conversion pending";
 *       neither is a failure of the ingest. A cancelled conversion, or one that cannot run, fails the step: the pack
 *       stays staged and Resume() converts it again
 *    6. place: into "<location>/original/<pack folder>/" (and "intermediate/" and "gucef-ogre3d/", CPackStorageLayout)
 *    7. index: the rows of the pack in one transaction where the backend has them, else pack row first ("indexing"),
 *       then the rows that refer to it, then the pack row again
 *    8. record: the ingest history; the staging folder of the ingest goes
 *  The state of the ingest is saved as its manifest after every step; a failed step leaves the pack staged (state
 *  failed with the reason in the catalogue) and Resume() continues from that step.
 *
 *  An ingest that runs as a pool task of the store gives the source of its future: a request to cancel the future is
 *  seen between the steps and by the conversion, which then ends the step with CANCELLED.
 */
class GUCEF_ASSETSTORE_PRIVATE_CPP CAssetIngestPipeline
{
    public:

    explicit CAssetIngestPipeline( CPrimaryAssetStore& store, const CORE::CFutureResultSource* cancel = GUCEF_NULL );

    /** How long Refresh() (AddMissingArchiveMembers()) waits for the index lock of the store; a wait that runs out throws timeout_exception */
    void SetIndexLockWaitMs( UInt32 waitMs );

    TAssetStoreStatus Start( const CAssetIngestRequest& request, CAssetIngestResult& result );

    TAssetStoreStatus Resume( const CORE::CString& ingestId, CAssetIngestResult& result );

    typedef GUCEF::map< CORE::CString, CAssetFileRecord > TFileMap;     /**< by the path below the original folder of a pack: size and digest */

    static const UInt32 MaxArchiveDepth;        /**< how many archive files inside each other are opened: an archive deeper than that is an asset, its members are not */
    static const UInt32 MaxNestedArchives;      /**< how many archive files inside other archive files are opened for one pack */

    /**
     *  Registers a pack folder that is in the original area of a location already, where it is (the storage scan): the
     *  identify, normalise, analyse and index steps of the pipeline without a copy, a conversion or a move. Nothing below
     *  the original folder is written, whatever fails; a step that fails or is cancelled takes the rows of the pack away
     *  again and leaves no manifest. 'packId' empty makes a new pack; 'documents' (may be GUCEF_NULL) are those an
     *  earlier life of the pack left in its intermediate folder, their facts are taken over. A pack with the files of
     *  another one is registered and reported (result.duplicateOfPackId)
     */
    TAssetStoreStatus Adopt( const CORE::CString& locationId, const CORE::CString& packFolder, const CORE::CString& packId,
                             const CAssetEarlierDocuments* documents, CAssetIngestResult& result );

    /**
     *  Brings the rows of a pack whose files changed on the storage in line with them. 'files' are the files that are
     *  below the original folder now, with their sizes and digests, 'changed' those of them that are new, back or have
     *  other content. Files that are gone keep their assets, their file rows get the role MissingRole. Only the archive
     *  files that changed are opened, with the archive files inside them; an archive that did not change keeps the
     *  members the catalogue has, so assets of members of inner archives that a catalogue does not have come when the
     *  archive around them changes, or by AddMissingArchiveMembers(). Only the files of 'scope', and what is inside those
     *  that are archive files, are added, changed or taken to be gone: the rest of the rows stays as it is. 'hashed' counts
     *  the members of archives that were read. With 'addOnly' nothing is changed or taken to be gone: only assets the
     *  catalogue does not have are added, and the state of the pack stays as it is
     */
    TAssetStoreStatus Refresh( const CAssetPackRecord& pack, const TFileMap& files, const CORE::CString::StringSet& changed,
                               const CORE::CString::StringSet& scope, UInt32& added, UInt32& updated, UInt32& vanished, UInt32& returned, UInt32& hashed, CORE::CString& message,
                               bool addOnly = false );

    /**
     *  Looks into every archive file of a pack, those inside others included, and adds the assets of the members the
     *  catalogue does not have: a catalogue that was made when fewer members were taken in gets the rest. Nothing is
     *  changed or taken to be gone. 'added' counts the assets that came
     */
    TAssetStoreStatus AddMissingArchiveMembers( const CAssetPackRecord& pack, UInt32& added, CORE::CString& message );

    static const CORE::CString MissingRole;             /**< "missing": the role of a file row whose file is gone */

    /** Whether a file below the folder of a pack is a file of the pack; 'reason' says why one with an unsafe name is not */
    static bool IsPackFile( const CORE::CString& relativePath, CORE::CString& reason );

    /** The VFS path of the manifest of an ingest that is staged, empty when there is none */
    static CORE::CString FindManifest( const CPrimaryAssetStore& store, const CORE::CString& ingestId );

    private:

    TAssetStoreStatus Run( CAssetIngestJob& job, CAssetIngestResult& result );
    TAssetStoreStatus RunStep( TAssetIngestStep step, CAssetIngestJob& job, CAssetIngestResult& result, CORE::CString& message );

    TAssetStoreStatus Stage( CAssetIngestJob& job, CORE::CString& message );
    TAssetStoreStatus Identify( CAssetIngestJob& job, CAssetIngestResult& result, CORE::CString& message );
    TAssetStoreStatus Normalise( CAssetIngestJob& job, CORE::CString& message );
    TAssetStoreStatus Analyse( CAssetIngestJob& job, CORE::CString& message );
    TAssetStoreStatus Convert( CAssetIngestJob& job, CORE::CString& message );
    /** The root path of the folder of the pack in the location: the one the job chose before, else a new one, reserved and kept in the manifest */
    CORE::CString ChoosePackLayout( CAssetIngestJob& job );

    TAssetStoreStatus Place( CAssetIngestJob& job, CORE::CString& message );
    TAssetStoreStatus Index( CAssetIngestJob& job, CORE::CString& message );
    TAssetStoreStatus IndexRows( CAssetIngestJob& job, const CAssetIngestJob& rowsJob, CORE::CString& message );
    TAssetStoreStatus Record( CAssetIngestJob& job, const CORE::CString& outcome, TAssetIngestStep step, CORE::CString& message );

    void NormaliseAssetNames( CAssetIngestJob& job ) const;
    void ApplyOriginalPrefix( CAssetIngestJob& job ) const;
    /** The licence of content placed by hand or ingested from disk (CAssetManualLicenceResolver) */
    void ResolveManualLicence( CAssetIngestJob& job ) const;
    /** What the storage scan keeps of a pack from disk that is in the original area: where its licence came from */
    void WriteScanRow( const CAssetIngestJob& job );
    /** The sizes and times of the files that were placed, so the first storage scan of the pack compares with them */
    void WriteScanFiles( const CAssetIngestJob& job );
    /** That the storage scan registers the pack: what is left of it when that is interrupted may be made again */
    TAssetStoreStatus MarkAdopting( const CORE::CString& packId, CORE::CString& message );

    /** The library sync: the store facts of an ingested pack (pack_sources) and the packs of the same item and format it supersedes */
    void RecordSourceFacts( CAssetIngestJob& job );

    /** The library sync: a download whose files duplicate a pack of the same item confirms the revision of that pack */
    void RevalidateDuplicate( CAssetIngestJob& job, const CORE::CString& duplicateOfPackId );

    bool IsCancelRequested( void ) const;
    bool IsInsideArchive( const CAssetIngestJob& job, const CAssetRecord& asset ) const;
    bool SaveManifest( const CAssetIngestJob& job ) const;
    CORE::CString ResolveAssetPath( const CAssetIngestJob& job, const CAssetRecord& asset ) const;
    /** Mounts the archive files of the job, one inside another through the mount of the one around it */
    void MountArchives( CAssetIngestJob& job );
    /** Mounts the archive file at a place of the job's list */
    bool MountArchive( const CAssetIngestJob& job, size_t index );
    /**
     *  Mounts the archive files of the job and lists what is in them; an archive file found in one is added to the job
     *  and mounted in turn, within the bounds, and listed too. 'members' are the paths below the content of the pack
     *  with their VFS paths, an archive before what is in it; 'problems' says what was left out
     */
    void ListArchiveMembers( CAssetIngestJob& job, CORE::CString::StringVector& members, CORE::CString::StringVector& vfsPaths, CORE::CString::StringVector& problems );
    /** The VFS path of a path below the content of the pack: through the mount of the innermost archive it is in */
    CORE::CString ResolveContentPath( const CAssetIngestJob& job, const CORE::CString& relativePath ) const;
    void UnmountArchives( void );
    TAssetStoreStatus FindDuplicate( const CAssetIngestJob& job, CORE::CString& duplicateOfPackId ) const;
    void RepairOriginals( CAssetIngestJob& job, const CORE::CString& packId, CORE::CString::StringVector& repaired );
    TAssetStoreStatus WritePackRow( const CAssetIngestJob& job, TAssetPackState state, const CORE::CString& reason );
    void BuildRows( const CAssetIngestJob& job, GUCEF::map< CORE::CString, CAssetCatalogue::TRowVector >& rows ) const;
    void DeriveFromContent( CAssetIngestJob& job ) const;
    void AddAsset( CAssetIngestJob& job, const CORE::CString& relativePath, const CORE::CString& vfsPath, Int64 size, const CORE::CString& digest ) const;

    public:

    /** The files below a VFS folder, recursively, as paths relative to it */
    static void ListFiles( const CORE::CString& vfsFolder, CORE::CString::StringVector& relativePaths );

    /** Copies the files below a VFS folder to another folder (the folders are made); false when a file could not be copied */
    static bool CopyTree( const CORE::CString& fromFolder, const CORE::CString& toFolder );

    private:

    static CORE::CString MakeId( const CORE::CString& prefix );

    CAssetIngestPipeline( const CAssetIngestPipeline& src );              /**< not implemented */
    CAssetIngestPipeline& operator=( const CAssetIngestPipeline& src );   /**< not implemented */

    private:

    CPrimaryAssetStore& m_store;
    const CORE::CFutureResultSource* m_cancel;      /**< not owned, may be GUCEF_NULL */
    CORE::CString::StringMap m_archiveMounts;       /**< archive relative path to its mount point */
    UInt32 m_indexLockWaitMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H ? */
