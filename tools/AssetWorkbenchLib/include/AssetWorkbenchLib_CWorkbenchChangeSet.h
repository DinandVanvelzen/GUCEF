/*
 *  AssetWorkbenchLib: the changes of the workbench to store assets that are not published yet, and their publication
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H
#include "AssetWorkbenchLib_CAssetWorkingCopyStore.h"
#define ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H
#endif /* ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchChangeSet;
typedef CORE::CTSharedPtr< CWorkbenchChangeSet, MT::CMutex > TWorkbenchChangeSetPtr;

/**
 *  The changes of the workbench to assets of store packs, local or of a remote service, that are not published: the working
 *  copies of CAssetWorkingCopyStore. The rig edit document, the rig mapping and the authored clips of a pack asset are saved
 *  into the working copy of the asset (the remote share is read only, a local pack is changed only through revisions too), with
 *  the kind, tier and target of the adjustment kind table of the revisions (ASSETSTORE::CAssetAdjustmentKindTable).
 *
 *  - A working copy starts from the current revision of the asset: the revision is its base and the files of that revision
 *    (GetRevisionFile()) are its first entries. Where the revision that was current when the content was read is noted
 *    (NoteOpenedRevision()), that one is the base, so a publication another made meanwhile is a conflict. RecordFile() never asks the service: the copy is recorded with its base unknown
 *    (HasUnresolved()) and ResolvePending() (ResolveAsync() on a thread of the pool) takes the current revision; a publication
 *    resolves the copies it sends that are still unknown.
 *  - GetChanges() of a copy (CAssetWorkingCopy) names the entries that are new, modified or removed against the base; the
 *    base files stay in the copy for the comparison and for Discard().
 *  - Publish() sends the copies, one change set per pack: a preview (the plan, the files the service lacks, a digest per pack)
 *    and with SPublishRequest::apply the publication, its content staged under its SHA-256 for the service (the remote service
 *    uploads what it lacks). A base that is not current any more is a conflict: the copy stays as it is, Rebase() takes the
 *    current revision as the base. A service without the revision operations answers ResultTooOld and the copies stay.
 *  - A published copy is publishing until the job of its change set ended; Refresh() asks the service: applied makes the
 *    published revision the base (the copy has no changes then, unless it was edited since), failed leaves the changes with
 *    the problem.
 *
 *  - The forms ending in Async run the work as a task of the pool ThreadPoolName and complete a CFutureResult whose task data is a
 *    CWorkbenchChangeSetTaskData with the outcome; the service is asked on that thread, never on the thread of the interface.
 *    The manifests are not locked while the service is asked.
 *
 *  ChangedEvent (TCloneableString: the service path of the asset; empty when several changed), FilesReplacedEvent (the same data:
 *  Discard() or Rebase() replaced files of the copy, an open document of it is to be read again), PublishedEvent (a change set
 *  was handed to the service; GetLastPublication()) and PublishProgressEvent (TCloneableString: what the publication does now;
 *  GetPublishProgress()) are raised on the thread that made the change set; a change made on another thread (a task of the
 *  pool) raises them at the next Update() on that thread. Every other member is thread safe.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchChangeSet : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent ChangedEvent;
    static const CORE::CEvent PublishedEvent;
    static const CORE::CEvent FilesReplacedEvent;
    static const CORE::CEvent PublishProgressEvent;

    static void RegisterEvents( void );

    static const CORE::CString LocalServiceKey;         /**< "local": the service of this computer */
    static const CORE::CString ThreadPoolName;          /**< "AssetWorkbench.Changes": the pool of the tasks of the Async forms */
    static const UInt32 MaxRefreshSets = 16;            /**< the change sets one Refresh() asks the service about at most */

    static const CORE::CString ResultOk;                /**< "ok" */
    static const CORE::CString ResultTooOld;            /**< "too-old": the service predates the revision operations */
    static const CORE::CString ResultUnsupported;       /**< "unsupported": the service does not publish for this caller */
    static const CORE::CString ResultUnavailable;       /**< "backend-unavailable": no service, or it cannot be reached */
    static const CORE::CString ResultNotSignedIn;       /**< "not-signed-in": the service wants this device signed in first */
    static const CORE::CString ResultConflict;          /**< "conflict": a base is not the current revision any more */
    static const CORE::CString ResultPreviewStale;      /**< "preview-stale": the plan differs from the preview that was confirmed */
    static const CORE::CString ResultNoChanges;         /**< "no-changes" */
    static const CORE::CString ResultNotesRequired;     /**< "notes-required" */
    static const CORE::CString ResultNotFound;          /**< "not-found": no working copy of the asset */
    static const CORE::CString ResultRefused;           /**< "refused": the service refused the change set */
    static const CORE::CString ResultLicenceRefused;    /**< "licence-refused": the licence of the pack does not allow the caller to change it */
    static const CORE::CString ResultBusy;              /**< "busy": a limit of the service refuses the publication now */
    static const CORE::CString ResultFailed;            /**< "failed" */

    /** What Publish() sends */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SPublishRequest
    {
        public:

        CORE::CString notes;                            /**< required */
        CORE::CString::StringVector servicePaths;       /**< the assets; empty: every copy of the service key that has changes */
        bool apply;                                     /**< false: the preview only */
        CORE::CString::StringMap previewDigests;        /**< pack id to the digest of the preview that was confirmed; a pack without one is applied with the plan of now */
        CORE::CString caller;                           /**< "workbench", "mcp:<subject>" */
        bool machine;                                   /**< an agent asks */
        CORE::CString authorClient;
        CORE::CString commandId;                        /**< the base of the command ids of the change sets ("<id>:<pack id>"), empty for none */

        SPublishRequest( void );
    };

    /** The change set of one pack */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SPackPublication
    {
        public:

        CORE::CString packId;
        CORE::CString::StringVector servicePaths;
        CORE::CString::StringVector assetIds;
        CORE::CString previewDigest;
        CORE::CDataNode preview;                        /**< the preview document of the service: assets with their entries and changes, plan, missingObjects */
        UInt64 uploadBytes;                             /**< what the service does not hold yet */
        UInt64 totalBytes;
        CORE::CString setId;                            /**< of the publication */
        CORE::CString jobId;
        CORE::CString code;                             /**< ResultOk or the reason this pack was not published */
        CORE::CString problemCode;                      /**< of the service */
        CORE::CString message;
        CORE::CDataNode conflicts;                      /**< array of { assetId, baseRevision, currentRevision } */
        CORE::CString applyRefused;                     /**< of a preview: why the service would refuse the apply now, empty when it would not */

        SPackPublication( void );
    };
    typedef GUCEF::vector< SPackPublication > TPackPublicationVector;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SPublishResult
    {
        public:

        CORE::CString code;                             /**< ResultOk when every pack was previewed (and applied) */
        CORE::CString message;
        CORE::CString groupId;                          /**< shared by the change sets of a publication across packs */
        TPackPublicationVector packs;
        UInt64 uploadBytes;
        UInt64 totalBytes;

        SPublishResult( void );
    };

    CWorkbenchChangeSet( void );

    virtual ~CWorkbenchChangeSet() GUCEF_VIRTUAL_OVERRIDE;

    /** Opens the store of the working copies in the folder of the disk; the thread that calls it gets the events */
    bool Open( const CORE::CString& diskFolder );

    void Close( void );

    bool IsOpen( void ) const;

    CAssetWorkingCopyStore& GetStore( void );

    const CAssetWorkingCopyStore& GetStore( void ) const;

    const ASSETSTORE::CAssetAdjustmentKindTable& GetKinds( void ) const;

    /**
     *  The service the files of new copies are recorded against (the base is asked of it) and its key. Not owned; on the thread
     *  of the events. A service that is not in this process (remote) is only asked through this thread
     */
    void SetService( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& serviceKey );

    ASSETSTORE::CIAssetStoreService* GetService( void ) const;

    CORE::CString GetServiceKey( void ) const;

    /*
     *  Places of the files
     */

    /** The key of the entry of a kind for an asset ("intermediate/<relativePath>", "target/<targetId>/<relativePath>"); empty with the problem */
    bool MakeEntry( const CORE::CString& assetPath, const CORE::CString& kind, const CORE::CString& name, const CORE::CString& targetId,
                    ASSETSTORE::CAssetRevisionEntry& entry, CORE::CString& problem ) const;

    /** The VFS path the working copy keeps the file of an entry at; empty when there is no store */
    CORE::CString GetWorkingFilePath( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey ) const;

    /** The VFS path of the file of a kind for the asset in its working copy (rig-edit, rig-mapping, clip with a name, ...) */
    CORE::CString GetWorkingFilePath( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                                      const CORE::CString& kind, const CORE::CString& name ) const;

    /*
     *  Recording
     */

    /**
     *  The file of the entry was written at GetWorkingFilePath(): the copy records it with its digest and size; the first file
     *  of an asset makes the copy, based on the current revision. False with the problem
     */
    bool RecordFile( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                     const CORE::CString& kind, const CORE::CString& name, const CORE::CString& targetId, CORE::CString& problem );

    /** Writes the content atomically into the working copy and records it; 'filePath' gets where */
    bool StoreFile( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                    const CORE::CString& kind, const CORE::CString& name, const CORE::CString& targetId, const CORE::CDynamicBuffer& content,
                    CORE::CString& filePath, CORE::CString& problem );

    /** Takes the entry out of the working copy: the publication removes the file of the base. False with the problem */
    bool RemoveEntry( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey, CORE::CString& problem );

    /**
     *  The current revision of the asset when its files were read to be edited: a copy RecordFile() makes of it takes it as
     *  its base. One note at a time; ForgetOpenedRevision() takes it away
     */
    void NoteOpenedRevision( const CORE::CString& serviceKey, const CORE::CString& servicePath, Int64 revision );

    void ForgetOpenedRevision( void );

    /*
     *  Listing, diff, discard
     */

    /** The copies of the service key in force ('withChangesOnly': those with changes or a publication under way) */
    bool List( TAssetWorkingCopyVector& copies, bool withChangesOnly ) const;

    bool GetCopy( const CORE::CString& serviceKey, const CORE::CString& servicePath, CAssetWorkingCopy& copy ) const;

    /** The copy of the asset with that id among the copies of the service key in force */
    bool FindCopyOfAsset( const CORE::CString& assetId, CAssetWorkingCopy& copy ) const;

    /** The number of entries that differ from the base, 0 without a copy */
    UInt32 CountChanges( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const;

    /** The number of changed entries of all copies of the service key in force */
    UInt32 CountAllChanges( void ) const;

    /** The content of an entry: of the working copy, or with 'base' of the base revision */
    bool GetEntryContent( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey, bool base,
                          CORE::CDynamicBuffer& content ) const;

    /**
     *  Undoes changes: the entries named (empty: all) get the content of the base again, or go when the base has none. A copy
     *  without changes after it is taken away. 'discarded' gets the keys that changed. False with the problem
     */
    bool Discard( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString::StringVector& entryKeys,
                  CORE::CString::StringVector& discarded, CORE::CString& problem );

    /** What Rebase() of a copy does now; the lists hold entry keys */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SRebasePlan
    {
        public:

        Int64 fromRevision;                             /**< the base of the copy */
        Int64 toRevision;                               /**< the current revision of the asset */
        CORE::CString::StringVector kept;               /**< changed in the copy: stay as they are */
        CORE::CString::StringVector replaces;           /**< of 'kept': also changed since the base, the next publication replaces what is there now */
        CORE::CString::StringVector updated;            /**< not changed in the copy: take the content of the current revision */
        CORE::CString::StringVector removed;            /**< not changed in the copy: the current revision does not have them any more */

        SRebasePlan( void );
    };

    /** The plan of a rebase of the copy; the service is asked, the files of the copy stay as they are. False with the problem */
    bool PlanRebase( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath,
                     SRebasePlan& plan, CORE::CString& problem );

    /**
     *  Takes the current revision of the asset as the new base: entries the copy did not change follow the current revision,
     *  changed ones stay. 'toRevision' of 0 or more takes that revision (the one of a plan) instead of the current one.
     *  Refused while the open document of the asset has steps that are not saved (HasUnsavedEdits()), which a re-read
     *  would lose. False with the problem
     */
    bool Rebase( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath, CORE::CString& problem,
                 Int64 toRevision = -1 );

    /** The service path of the asset whose open document has steps that are not saved, empty for none. From the event thread */
    void SetUnsavedEditsPath( const CORE::CString& servicePath );

    /** Whether the open document of the asset has steps that are not saved; from any thread */
    bool HasUnsavedEdits( const CORE::CString& servicePath ) const;

    /**
     *  Puts the intermediate files of the working copy of the asset into an intermediate folder at the place the service
     *  materialises them (the folder of the asset in its pack, then the relative path of the entry), for a conversion in the
     *  workbench cache; files of the base the copy removed are taken away there. Without a copy nothing changes. False with the problem
     */
    bool PlaceIntermediateFiles( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                                 const CORE::CString& intermediateVfsFolder, CORE::CString& problem ) const;

    /*
     *  Publication
     */

    /** Whether the service publishes revisions for this caller; false with ResultTooOld or ResultUnsupported and the text to show */
    static bool CheckService( ASSETSTORE::CIAssetStoreService& service, CORE::CString& code, CORE::CString& message );

    /** CheckService() on the answer of GetServiceInfo() or GetServiceInfoAsync(): its status and, when it is OK, the info */
    static bool CheckServiceInfo( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceInfo& info, CORE::CString& code, CORE::CString& message );

    /**
     *  Writes the files of a revision of an asset into a VFS folder below their entry keys ("intermediate/<path>",
     *  "target/<targetId>/<path>"); 'written' gets the VFS paths. Revision 0 has none. False with the problem
     */
    static bool FetchRevision( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder,
                               CORE::CString::StringVector& written, CORE::CString& problem );

    /** On the calling thread, which may be one of a pool; false with SPublishResult::code */
    bool Publish( ASSETSTORE::CIAssetStoreService& service, const SPublishRequest& request, SPublishResult& result );

    /**
     *  Asks the service about the copies that are publishing, at most MaxRefreshSets of them, those asked longest ago first; true
     *  when one of them ended (applied or failed)
     */
    bool Refresh( ASSETSTORE::CIAssetStoreService& service );

    /** Takes the current revision as the base of the copies of the service key in force whose base is not known; false with the problem of the first that failed */
    bool ResolvePending( ASSETSTORE::CIAssetStoreService& service, CORE::CString& problem );

    /** Whether a copy of the service key in force was recorded with its base unknown */
    bool HasUnresolved( void ) const;

    /** What the publication under way does now, empty when none runs */
    CORE::CString GetPublishProgress( void ) const;

    /*
     *  The same on a thread of the pool ThreadPoolName: the future completes with a CWorkbenchChangeSetTaskData that holds the
     *  outcome (CWorkbenchChangeSetTaskData::FromFuture()). The task keeps the change set and the service while it runs
     */

    static CORE::CFutureResult PublishAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service, const SPublishRequest& request );

    static CORE::CFutureResult RefreshAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service );

    static CORE::CFutureResult ResolveAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service );

    static CORE::CFutureResult RebaseAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service,
                                            const CORE::CString& serviceKey, const CORE::CString& servicePath );

    /**
     *  Makes an earlier revision of an asset current again as a new revision (SetCurrentRevision of the service: a preview,
     *  then the apply with its digest), based on the current revision. 'outcome' has the code (ResultOk, ResultConflict,
     *  ResultTooOld, ...), the message and the set and job of the service. On the calling thread
     */
    static bool MakeCurrent( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, Int64 revision, const CORE::CString& notes,
                             const CORE::CString& caller, bool machine, const CORE::CString& authorClient, SPackPublication& outcome );

    /** MakeCurrent() on a thread of the pool: the outcome is in CWorkbenchChangeSetTaskData::result (its only pack) */
    static CORE::CFutureResult MakeCurrentAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision,
                                                 const SPublishRequest& request );

    /** The message of the service for people: without the problem code before it ("REVISION_CONFLICT: the base ..." gives "the base ...") */
    static CORE::CString GetPlainMessage( const CORE::CString& message );

    /** The result code of a refused revision request: its status and the problem code of the service */
    static CORE::CString GetResultCodeOf( ASSETSTORE::TAssetStoreStatus status, const CORE::CString& problemCode );

    /** FetchRevision() on a thread of the pool; the written paths are in CWorkbenchChangeSetTaskData::written */
    static CORE::CFutureResult FetchRevisionAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision,
                                                   const CORE::CString& vfsFolder );

    /**
     *  Writes the files of a revision of an asset into 'vfsFolder'/r<revision> and those of its current revision into
     *  'vfsFolder'/current, below their entry keys, for a comparison; 'currentRevision' gets the number of the current revision.
     *  False with the problem
     */
    static bool FetchComparison( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder,
                                 CORE::CString::StringVector& written, CORE::CString::StringVector& currentWritten, Int64& currentRevision,
                                 CORE::CString& problem );

    /** FetchComparison() on a thread of the pool: the paths are in CWorkbenchChangeSetTaskData::written and currentWritten */
    static CORE::CFutureResult FetchComparisonAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision,
                                                     const CORE::CString& vfsFolder );

    /**
     *  Makes the working copy of the asset hold the files of a revision, with the current revision as its base: what is
     *  published from it is a new revision based on the current one, checked for a conflict against it. Pending changes of the
     *  copy are replaced (the caller asks first). A revision that is the current one leaves no copy. 'currentRevision' gets the
     *  base. Not while the copy is publishing. False with the problem
     */
    bool StartFromRevision( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath,
                            const CORE::CString& assetPath, const CORE::CString& assetId, Int64 revision, Int64& currentRevision,
                            CORE::CString& problem );

    /**
     *  StartFromRevision() on a thread of the pool; the base is in CWorkbenchChangeSetTaskData::currentRevision. Without a
     *  path ('servicePath' and 'assetPath' empty) the place of the asset is asked from the service first (FindPlaceOfAsset()),
     *  and the task data has it. Without 'replacePending' a working copy with changes is not touched: the task fails and
     *  CWorkbenchChangeSetTaskData::pendingChanges counts them
     */
    static CORE::CFutureResult StartFromRevisionAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service,
                                                       const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                                                       const CORE::CString& assetId, Int64 revision, bool replacePending = true );

    /**
     *  The place of a store asset as its working copy knows it: the path of its original in the VFS of the service and its path
     *  in the pack. False with the problem. On the calling thread
     */
    static bool FindPlaceOfAsset( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, CORE::CString& servicePath,
                                  CORE::CString& assetPath, CORE::CString& problem );

    /** The content of a file of a revision, in parts of at most 4 MiB, with its entry as the service describes it */
    static bool ReadRevisionFile( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, Int64 revision, const CORE::CString& entryKey,
                                  ASSETSTORE::CAssetRevisionEntry& entry, CORE::CDynamicBuffer& content, CORE::CString& problem );

    /** Whether a copy of the service key in force is publishing */
    bool IsPublishing( void ) const;

    SPublishResult GetLastPublication( void ) const;

    /** On the thread of the events: raises the events of changes made on other threads */
    void Update( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchChangeSet( const CWorkbenchChangeSet& src );
    CWorkbenchChangeSet& operator=( const CWorkbenchChangeSet& src );

    /** The pack id and the asset id of the copy; false with the problem. Asks the service */
    static bool ResolveIdentity( ASSETSTORE::CIAssetStoreService& service, CAssetWorkingCopy& copy, CORE::CString& problem );

    /** The entry keys of a revision (none for revision 0) and the number of the current revision; false with the problem */
    static bool ReadRevisionKeys( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, Int64 revision,
                                  CORE::CString::StringVector& keys, Int64& currentRevision, CORE::CString& problem );

    /**
     *  The entries of the current revision of the asset, or of the revision 'wanted' when it is not negative, with their content
     *  written into the base folder of the copy
     */
    bool FetchCurrentRevision( ASSETSTORE::CIAssetStoreService& service, const CAssetWorkingCopy& copy, Int64& revision,
                               ASSETSTORE::CAssetRevision::TEntryVector& entries, CORE::CString& problem, Int64 wanted = -1 );

    /** Makes the revision the base of the copy: its files the copy does not have yet become entries of it. With m_copiesLock */
    bool ApplyBase( CAssetWorkingCopy& copy, Int64 revision, const ASSETSTORE::CAssetRevision::TEntryVector& entries, CORE::CString& problem );

    /** Resolves the copy of the service path when its base or identity is unknown, asking the service without the lock of the manifests */
    bool ResolveOne( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath, CORE::CString& problem );

    void NotifyProgress( const CORE::CString& text );

    void UpdateUnresolved( void );

    static CORE::CFutureResult QueueTask( const CORE::CICloneable& taskData );

    bool PublishPack( ASSETSTORE::CIAssetStoreService& service, const SPublishRequest& request, const CORE::CString& groupId,
                      GUCEF::vector< CAssetWorkingCopy >& copies, SPackPublication& pack );

    void NotifyChanged( const CORE::CString& servicePath, bool filesReplaced = false );
    void NotifyPublished( const SPublishResult& result );
    bool IsEventThread( void ) const;

    /** Whether a Publish() call holds the copy */
    bool IsInFlight( const CORE::CString& servicePath ) const;

    CAssetWorkingCopyStore m_store;
    ASSETSTORE::CAssetAdjustmentKindTable m_kinds;
    ASSETSTORE::CIAssetStoreService* m_service;
    CORE::CString m_serviceKey;
    TThreadId m_eventThread;
    bool m_changedPending;
    CORE::CString m_changedPath;
    bool m_replacedPending;
    CORE::CString m_replacedPath;
    bool m_publishedPending;
    bool m_progressPending;
    CORE::CString m_progress;
    bool m_hasUnresolved;
    UInt32 m_refreshCursor;             /**< where the next Refresh() starts among the publishing copies */
    SPublishResult m_lastPublication;
    CORE::CString m_openedKey;          /**< the note of NoteOpenedRevision() */
    CORE::CString m_openedPath;
    Int64 m_openedRevision;
    CORE::CString::StringSet m_inFlight;  /**< the service paths of the copies a Publish() call holds */
    CORE::CString m_unsavedEditsPath;   /**< SetUnsavedEditsPath() */
    mutable MT::CMutex m_lock;          /**< the members */
    mutable MT::CMutex m_copiesLock;    /**< a read, change and write of a manifest */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H ? */
