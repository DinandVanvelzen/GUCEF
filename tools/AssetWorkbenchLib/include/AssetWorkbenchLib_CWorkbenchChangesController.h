/*
 *  AssetWorkbenchLib: the asynchronous work on the working copies and the revisions of store assets for the interface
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#include "AssetWorkbenchLib_CWorkbenchChangeSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H ? */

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

/**
 *  The work of the interface, the console and the automation on the working copies (CWorkbenchChangeSet) and on the revisions of
 *  the service, without a wait on the thread of the interface: every request to the service is a task of the pool of the change
 *  set (CWorkbenchChangeSet::ThreadPoolName) whose future Update() takes when it is ready.
 *
 *  - The copies with changes or a publication under way are read again when the change set says it changed (GetCopies()).
 *  - What the service offers is asked once per service (GetServiceInfoAsync); CanPublish() and GetServiceMessage() say it.
 *  - Copies recorded with their base unknown are resolved by one task at a time (IsResolving()).
 *  - While a copy is publishing the service is asked about it every RefreshIntervalInMs by one task at a time, each asking at
 *    most CWorkbenchChangeSet::MaxRefreshSets change sets.
 *  - Publish(), Rebase(), RequestHistory(), MakeCurrent() and FetchRevision(): one of each kind at a time; their ends are
 *    events. Shutdown() waits for the tasks that run.
 *
 *  All members on the thread that calls Update().
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchChangesController : public CORE::CObservingNotifier
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchChangesController > TEventCallback;

    static const CORE::CEvent ChangedEvent;             /**< no data: the copies, the counts, the state of the service or of a request changed */
    static const CORE::CEvent PublishEndedEvent;        /**< no data: GetLastPublication() */
    static const CORE::CEvent RebaseEndedEvent;         /**< TCloneableString: the service path */
    static const CORE::CEvent HistoryEvent;             /**< TCloneableString: the asset id whose history was read */
    static const CORE::CEvent MakeCurrentEndedEvent;    /**< TCloneableString: the asset id */
    static const CORE::CEvent RevisionFetchedEvent;     /**< TCloneableString: the asset id */
    static const CORE::CEvent ComparedEvent;            /**< TCloneableString: the asset id; GetComparison() */
    static const CORE::CEvent EditStartedEvent;         /**< TCloneableString: the asset id; GetEditOutcome() */

    static void RegisterEvents( void );

    enum EDefaults
    {
        RefreshIntervalInMs = 2000      ,
        ResolveRetryInMs = 5000         ,
        ServiceRetryInMs = 10000        ,
        ShutdownWaitInMs = 30000
    };

    CWorkbenchChangesController( void );

    virtual ~CWorkbenchChangesController() GUCEF_VIRTUAL_OVERRIDE;

    void SetChangeSet( const TWorkbenchChangeSetPtr& changes );

    TWorkbenchChangeSetPtr GetChangeSet( void ) const;

    /** The service the requests go to; another one is asked again what it offers */
    void SetService( const ASSETSTORE::TAssetStoreServicePtr& service );

    const ASSETSTORE::TAssetStoreServicePtr& GetService( void ) const;

    /** Takes the futures that are ready and starts what is due */
    void Update( UInt32 deltaInMs );

    /** Waits at most ShutdownWaitInMs for the tasks that run and lets go of the change set and the service */
    void Shutdown( void );

    /*
     *  The copies
     */

    /** The copies with changes or a publication under way */
    const TAssetWorkingCopyVector& GetCopies( void ) const;

    /** The changed entries of GetCopies() */
    UInt32 GetChangeCount( void ) const;

    /** The copies of GetCopies() whose base is not known yet */
    UInt32 GetUnresolvedCount( void ) const;

    bool IsResolving( void ) const;

    bool IsRefreshing( void ) const;

    /** Reads the copies again now */
    void ReadCopies( void );

    /*
     *  The service
     */

    bool IsServiceChecked( void ) const;

    /** Whether the service publishes revisions for this workbench */
    bool CanPublish( void ) const;

    /** CWorkbenchChangeSet::ResultOk, ResultTooOld, ResultUnsupported, ResultUnavailable or ResultNotSignedIn */
    const CORE::CString& GetServiceCode( void ) const;

    /** Why it cannot publish, for people; empty when it can */
    const CORE::CString& GetServiceMessage( void ) const;

    /** Asks the service what it offers again */
    void CheckServiceAgain( void );

    /*
     *  Publication
     */

    /** Starts a preview or a publication; false with the problem when one runs or nothing can be asked */
    bool Publish( const CWorkbenchChangeSet::SPublishRequest& request, CORE::CString& problem );

    bool IsPublishing( void ) const;

    /** What the publication under way does now */
    CORE::CString GetProgress( void ) const;

    bool HasPublication( void ) const;

    /** The result of the last preview or publication that ended */
    const CWorkbenchChangeSet::SPublishResult& GetLastPublication( void ) const;

    /** Whether the last one that ended was an apply */
    bool WasLastApply( void ) const;

    /** Takes the current revision as the base of the copy of the service path (a conflict); false with the problem */
    bool Rebase( const CORE::CString& servicePath, CORE::CString& problem );

    bool IsRebasing( void ) const;

    const CORE::CString& GetRebaseProblem( void ) const;

    /** Undoes changes of the copy of the service path on this thread; the copy holds no request to the service */
    bool Discard( const CORE::CString& servicePath, const CORE::CString::StringVector& entryKeys, CORE::CString::StringVector& discarded, CORE::CString& problem );

    /*
     *  Revisions of the service
     */

    /** Reads the history of an asset (the newest MaxHistoryEntries revisions); false when no service is there */
    bool RequestHistory( const CORE::CString& assetId );

    bool IsHistoryPending( void ) const;

    /** The answer of GetAssetRevisions() for the asset, GUCEF_NULL when it was not read */
    const CORE::CDataNode* GetHistory( const CORE::CString& assetId ) const;

    /** Why the history of the asset could not be read, empty when it could */
    CORE::CString GetHistoryProblem( const CORE::CString& assetId ) const;

    static const UInt32 MaxHistoryEntries = 200;

    /** Makes the revision current again with the notes; false with the problem when it cannot be asked */
    bool MakeCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& notes, CORE::CString& problem );

    bool IsMakingCurrent( void ) const;

    /** The outcome of the last MakeCurrent() that ended: code, message, set */
    const CWorkbenchChangeSet::SPackPublication& GetMakeCurrentOutcome( void ) const;

    /** Writes the files of a revision into a VFS folder; false when one is being fetched */
    bool FetchRevision( const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder, CORE::CString& problem );

    bool IsFetching( void ) const;

    const CORE::CString::StringVector& GetFetchedFiles( void ) const;

    const CORE::CString& GetFetchProblem( void ) const;

    /** The files of a revision and of the current revision of an asset, fetched for a comparison */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SRevisionComparison
    {
        public:

        CORE::CString assetId;
        Int64 revision;
        Int64 currentRevision;                      /**< -1 until it is known */
        CORE::CString vfsFolder;                    /**< 'revision' is in r<revision> below it, the current revision in current */
        CORE::CString::StringVector revisionFiles;  /**< VFS paths */
        CORE::CString::StringVector currentFiles;
        CORE::CString problem;                      /**< why it could not be fetched; empty when it was */

        SRevisionComparison( void );
    };

    /** Fetches a revision and the current revision of an asset into a VFS folder for a comparison; false when one is under way */
    bool CompareWithCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& vfsFolder, CORE::CString& problem );
    bool IsComparing( void ) const;
    /** The last comparison that ended */
    const SRevisionComparison& GetComparison( void ) const;

    /** What an edit from a revision did */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SEditOutcome
    {
        public:

        CORE::CString assetId;
        CORE::CString servicePath;
        CORE::CString assetPath;
        Int64 revision;
        Int64 baseRevision;                         /**< the current revision the copy is based on, -1 when it failed */
        UInt32 pendingChanges;                      /**< changes of the copy that were not to be replaced, 0 otherwise */
        bool succeeded;
        CORE::CString problem;

        SEditOutcome( void );
    };

    /**
     *  Starts the working copy of an asset from a revision, based on the current revision (CWorkbenchChangeSet::
     *  StartFromRevision()). The paths name its place in the store; both empty asks the service for it on the pool, so any
     *  asset of the store can be named by its id. Pending changes of the copy are replaced with 'replacePending'; without it
     *  they stay and the outcome counts them. False with the problem when it cannot be started
     */
    bool EditFromRevision( const CORE::CString& servicePath, const CORE::CString& assetPath, const CORE::CString& assetId, Int64 revision, CORE::CString& problem,
                           bool replacePending = true );
    bool IsStartingEdit( void ) const;
    /** The last edit from a revision that ended */
    const SEditOutcome& GetEditOutcome( void ) const;

    /** The author of what the workbench sends: caller "workbench", owner */
    static void SetOwnerAuthor( CWorkbenchChangeSet::SPublishRequest& request );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchChangesController( const CWorkbenchChangesController& src );
    CWorkbenchChangesController& operator=( const CWorkbenchChangesController& src );

    void OnChangeSetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void TakeServiceInfo( void );
    void TakePublication( void );
    void TakeRebase( void );
    void TakeResolve( void );
    void TakeRefresh( void );
    void TakeHistory( void );
    void TakeMakeCurrent( void );
    void TakeFetch( void );
    void TakeCompare( void );
    void TakeEdit( void );
    void StartDueWork( void );

    /** A request to the service: its future, and whether one was started and not taken yet */
    class SSlot
    {
        public:

        CORE::CFutureResult future;
        bool armed;

        SSlot( void );
        void Arm( const CORE::CFutureResult& started );
        void Clear( void );
        bool IsRunning( void ) const;
        bool IsDone( void ) const;
    };

    private:

    TWorkbenchChangeSetPtr m_changes;
    ASSETSTORE::TAssetStoreServicePtr m_service;
    TAssetWorkingCopyVector m_copies;
    UInt32 m_changeCount;
    UInt32 m_unresolvedCount;
    bool m_copiesDirty;

    SSlot m_infoFuture;
    bool m_serviceChecked;
    CORE::CString m_serviceCode;
    CORE::CString m_serviceMessage;
    UInt32 m_serviceWaitMs;

    SSlot m_publishFuture;
    bool m_publishApply;
    bool m_hasPublication;
    bool m_lastApply;
    CWorkbenchChangeSet::SPublishResult m_lastPublication;

    SSlot m_rebaseFuture;
    CORE::CString m_rebasePath;
    CORE::CString m_rebaseProblem;

    SSlot m_resolveFuture;
    UInt32 m_resolveWaitMs;
    bool m_resolveFailed;

    SSlot m_refreshFuture;
    UInt32 m_refreshWaitMs;

    SSlot m_historyFuture;
    CORE::CString m_historyAssetId;
    GUCEF::map< CORE::CString, CORE::CDataNode > m_histories;
    CORE::CString::StringMap m_historyProblems;

    SSlot m_makeCurrentFuture;
    CORE::CString m_makeCurrentAssetId;
    CWorkbenchChangeSet::SPackPublication m_makeCurrentOutcome;

    SSlot m_fetchFuture;
    CORE::CString m_fetchAssetId;
    CORE::CString::StringVector m_fetched;
    CORE::CString m_fetchProblem;
    SSlot m_compareFuture;
    SRevisionComparison m_comparison;
    SSlot m_editFuture;
    SEditOutcome m_editOutcome;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H ? */
