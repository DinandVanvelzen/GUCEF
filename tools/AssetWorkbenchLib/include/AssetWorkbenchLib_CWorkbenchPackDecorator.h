/*
 *  AssetWorkbenchLib: the state of the pack files of the VFS roots of the workbench, and opening them as folders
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H
#define ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_IFILESYSTEMACCESS_H
#include "gucefCORE_IFileSystemAccess.h"
#define GUCEF_CORE_IFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_IFILESYSTEMACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSASYNCRESULT_H
#include "gucefVFS_CVfsAsyncResult.h"
#define GUCEF_VFS_CVFSASYNCRESULT_H
#endif /* GUCEF_VFS_CVFSASYNCRESULT_H ? */

#ifndef GUCEF_VFS_CVFSFETCHPROGRESS_H
#include "gucefVFS_CVfsFetchProgress.h"
#define GUCEF_VFS_CVFSFETCHPROGRESS_H
#endif /* GUCEF_VFS_CVFSFETCHPROGRESS_H ? */

#ifndef GUCEF_GUI_CICONTENTITEMDECORATOR_H
#include "gucefGUI_CIContentItemDecorator.h"
#define GUCEF_GUI_CICONTENTITEMDECORATOR_H
#endif /* GUCEF_GUI_CICONTENTITEMDECORATOR_H ? */

#ifndef GUCEF_GUI_CACTIVITYSERVICE_H
#include "gucefGUI_CActivityService.h"
#define GUCEF_GUI_CACTIVITYSERVICE_H
#endif /* GUCEF_GUI_CACTIVITYSERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CIREMOTEFILESOURCE_H
#include "gucefASSETSTORE_CIRemoteFileSource.h"
#define GUCEF_ASSETSTORE_CIREMOTEFILESOURCE_H
#endif /* GUCEF_ASSETSTORE_CIREMOTEFILESOURCE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  What the content browser of the workbench shows of the files of the VFS roots that are packs (zip, Unity package, ...), and
 *  the operations on them: opening a pack as a folder in place and closing it again. Local packs are opened by the VFS on this
 *  computer, the packs of the remote store are opened by the asset store service that serves them (nothing of the pack is
 *  transferred to open it, and there is no way to open one on this side).
 *
 *  As the decorator of the browser it asks the VFS for the state of the visible files (CVFS::GetSubArchiveState()), never waits
 *  for an answer (a state the remote place has to tell is answered later: the arrival event of the VFS brings it, the browser
 *  asks again), and keeps the answers per path until the VFS says something changed.
 *
 *  An open is asynchronous (CVFS::OpenSubArchiveAsync()) and is an operation of the activity service; Update() takes the
 *  finished ones, once per frame, and notifies PackOpenFinishedEvent with the path of the pack. A pack that changed on the
 *  server while the open was under way is opened again once, with the new version. A failure is kept for the pack with its words
 *  until the open is tried again.
 *
 *  The same decorator says how the models of the roots stand: converted for Ogre (and complete in the cache of this computer),
 *  not converted, or outdated with the reason. What that takes (the cooked output is located, and its key is compared with the
 *  source, which reads all of it) is done one model at a time on a thread of a pool; the rows ask again when the answer is in
 *  (ItemsChangedEvent). An answer is kept per path and revision of the file, until the VFS says the file changed or the operation
 *  on the model ends (Invalidate()). A model that is not in a pack has no badge.
 */
class CPackProjectSession;

class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchPackDecorator : public GUI::CIContentItemDecorator
{
    public:

    /** TCloneableString with the path of the pack file: an open that was started has ended, GetPackInfo() says how */
    static const CORE::CEvent PackOpenFinishedEvent;

    /** TCloneableString with the path of the pack file: a close that was started has ended, GetLastCloseText() says how */
    static const CORE::CEvent PackClosedEvent;

    static void RegisterEvents( void );

    /**
     *  The least time an open is shown as busy: an answer that is there at once is not a flicker of the spinner. It counts
     *  from the first Update() after the start, so an interface that was held up for longer than this still shows it once.
     */
    static const UInt32 MinBusyShownInMs = 250;

    /** The name the leases of the workbench on packs are taken under */
    static const CORE::CString LeaseOwner;

    /** The registered image of the archive glyph the badges and the segments of the path use */
    static const CORE::CString PackGlyphName;

    /** TCloneableString with the path of a model: its state was asked for and is known now (GetModelInfo() has it) */
    static const CORE::CEvent ModelStateReadyEvent;

    /** The name of the thread pool that works out the states of the models: one thread, so one model at a time */
    static const CORE::CString ModelPoolName;

    /** The least time a state of a model is trusted without an event of the VFS: what changed unnoticed shows up after this (the default of SetModelStateLifetime()) */
    static const UInt32 ModelStateLifetimeInMs = 20000;

    enum EPackState
    {
        PACKSTATE_UNKNOWN = 0   ,   /**< not known yet: the remote place has not told, or the path is not in the VFS */
        PACKSTATE_NOT_A_PACK    ,   /**< a plain file */
        PACKSTATE_CAN_OPEN      ,   /**< a pack that can be opened */
        PACKSTATE_OPENING       ,   /**< an open is under way */
        PACKSTATE_OPEN          ,   /**< open as a folder */
        PACKSTATE_FAILED            /**< the last open failed: 'text' says why */
    };
    typedef enum EPackState TPackState;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SPackInfo
    {
        public:

        TPackState state;
        bool remote;                            /**< the pack is of the remote store: the server opens it */
        CORE::TFileSystemAccessResult result;   /**< of the last failed open */
        CORE::CString text;                     /**< of the last failed open, in words */
        CORE::CString folderPath;               /**< the folder of an open pack */

        SPackInfo( void );
    };
    typedef class SPackInfo TPackInfo;

    enum EModelState
    {
        MODELSTATE_UNKNOWN = 0      ,   /**< not known yet: the answer is on its way */
        MODELSTATE_NOT_IN_PACK      ,   /**< not in a pack of a store: there is nothing to convert, the model is shown as a quick look */
        MODELSTATE_NOT_CONVERTED    ,   /**< nothing was cooked for it */
        MODELSTATE_CURRENT          ,   /**< cooked, and the cooked files stand for the source (on the server for a remote store) */
        MODELSTATE_CURRENT_CACHED   ,   /**< current, and every cooked file is in the cache of this computer */
        MODELSTATE_OUTDATED         ,   /**< cooked once, but no longer for this source: 'reason' says why */
        MODELSTATE_CONVERTING       ,   /**< a conversion of it is under way (set with MarkModelConverting()) */
        MODELSTATE_FAILED               /**< the last conversion or fetch failed (set with MarkModelFailed()): 'failure' says why */
    };
    typedef enum EModelState TModelState;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SModelInfo
    {
        public:

        TModelState state;
        CCookedOutputResolver::EStaleReason reason;     /**< why the output is outdated */
        CORE::CString failure;                          /**< of a failed conversion, in words */
        CORE::CString convertedDate;                    /**< when the output was made, empty when not known */
        CORE::CString originalDate;                     /**< when the original was modified, empty when not known */
        bool remote;                                    /**< the model is in the remote store */

        SModelInfo( void );
    };
    typedef class SModelInfo TModelInfo;

    explicit CWorkbenchPackDecorator( VFS::CVFS& vfs );

    virtual ~CWorkbenchPackDecorator() GUCEF_VIRTUAL_OVERRIDE;

    /** The cook target of the window the decorator is for ("ogre" by default): the cooked output of the models is looked for in its area. Set before the first state is asked for */
    void SetCookTarget( const CORE::CString& cookTarget );
    const CORE::CString& GetCookTarget( void ) const;

    /** The service that shows the opens as operations (not owned, NULL for none); it has to be there while it is set */
    void SetActivityService( GUI::CActivityService* activity );

    /** The files of the remote store as this computer has them (not owned, NULL for none): what says that the cooked files of a model are all in the cache. Set it again when it goes */
    void SetRemoteFileSource( ASSETSTORE::CIRemoteFileSource* source );

    /**
     *  The service whose catalogue says which folders are packs (not owned, NULL for none: then nothing is a pack member). Whether a model is in a pack is what the
     *  catalogue says of its folder (FindPackOfPath()), asked without waiting and kept per folder; the state of a model waits for it. Set it again when it goes
     */
    void SetService( ASSETSTORE::CIAssetStoreService* service );

    /** How long the answers about models (and about the packs their folders are in) are trusted without an event of the VFS, in milliseconds; they are asked again after it, whatever else happens */
    void SetModelStateLifetime( UInt32 lifetimeInMs );

    UInt32 GetModelStateLifetime( void ) const;

    /**
     *  A revision of the set of packs of the catalogue (CAssetSourcesPane::GetPackSetRevision()). When it changes what was
     *  kept of which folders are packs, and the states of the models that follow from it, are asked again: the badges of the
     *  models of a pack that a storage scan registered appear
     */
    void SetPackSetRevision( UInt32 revision );

    /** How many times the catalogue was asked which pack a folder is in, to see that the answer is kept per folder */
    UInt32 GetPackQueryCount( void ) const;

    /** Whether a path is a model of the VFS roots: a file of the kind model that is not a cooked file of Ogre */
    static bool IsModelPath( const CORE::CString& vfsFilePath );

    /**
     *  What is known of a model of the VFS roots without waiting; false while it is not known (the state was asked for: ModelStateReadyEvent and
     *  ItemsChangedEvent follow) and for a path that is no model of the roots
     */
    bool GetModelInfo( const CORE::CString& vfsFilePath, TModelInfo& info );

    /** The cooked files (VFS paths) of a model whose output is current or outdated, as the last answer has them; empty when not known */
    CORE::CString::StringVector GetModelCookedFiles( const CORE::CString& vfsFilePath ) const;

    /** The cooked output of a model as the last answer located and compared it (current or outdated); false when there is none */
    bool GetModelCookedOutput( const CORE::CString& vfsFilePath, CCookedOutputResolver::SCookedOutput& cooked ) const;

    /** Asks for the state again from the source, also for what was known (the answer comes later); false for a path that is no model of the roots */
    bool RequestModelState( const CORE::CString& vfsFilePath, bool forget );

    /** A conversion of the model is under way: the row is busy and the state is "converting" until the mark is taken away */
    void MarkModelConverting( const CORE::CString& vfsFilePath );

    /** The conversion of the model failed: the row is an error with the words and offers to retry, until the mark is taken away */
    void MarkModelFailed( const CORE::CString& vfsFilePath, const CORE::CString& failure );

    /** Takes the mark away and asks for the state again */
    void ClearModelMark( const CORE::CString& vfsFilePath );

    /** The words of a state of a model for the label of its row, for the engine of a cook target: "Ogre", "Ogre, cached", "Not converted", "Outdated: original changed", ...; empty for none */
    static CORE::CString GetModelBadgeText( const TModelInfo& info, const CORE::CString& cookTarget );

    /** The tooltip of a model in a state, with the dates when they are known */
    static CORE::CString GetModelTooltip( const TModelInfo& info, const CORE::CString& cookTarget );

    /** How many models were worked out on the pool, to see that what is known is not worked out again */
    UInt32 GetModelJobCount( void ) const;

    /** Whether a path is one of the files of the VFS roots of the workbench (the local store or the remote one) */
    static bool IsStorePath( const CORE::CString& vfsPath );

    /** Whether a path is one of the remote store */
    static bool IsRemoteStorePath( const CORE::CString& vfsPath );

    /**
     *  What is known of a file of the VFS roots without waiting; false for a path that is not in them or whose state is not
     *  known yet (a request for it is on its way: ItemsChangedEvent follows when it arrives)
     */
    bool GetPackInfo( const CORE::CString& vfsFilePath, TPackInfo& info );

    /** Whether the path is a pack file that can be opened or is open (what a double click opens), as far as it is known */
    bool IsPack( const CORE::CString& vfsFilePath );

    /** Starts opening the pack as a folder (again after a failure); false when the path is no pack, an open is under way already or the pack is open */
    bool BeginOpen( const CORE::CString& vfsFilePath );

    /** Ends the lease of the workbench on the pack, on a thread of the pool: the state follows when it is done */
    bool BeginClose( const CORE::CString& vfsFilePath );

    /** Fetches the whole file into the cache of this computer (the explicit choice "Download file"), on a thread of the pool; the pack is not opened */
    bool BeginDownload( const CORE::CString& vfsFilePath );

    /** Takes the opens and closes that ended; true when one did. Once per frame */
    bool Update( void );

    /** Whether the close that ended last went well, and what it says in words when it did not */
    bool WasLastCloseSuccessful( void ) const;
    const CORE::CString& GetLastCloseText( void ) const;

    /** How many opens, closes and downloads are under way */
    UInt32 GetBusyCount( void ) const;

    /** Whether the open or the close of the pack is under way */
    bool IsBusy( const CORE::CString& vfsFilePath ) const;

    /** Forgets what is known of a path (an empty path: of all) and tells the browser to ask again */
    void Invalidate( const CORE::CString& vfsFilePath );

    /** How many times the VFS was asked for a state; what the cache answered is not counted */
    UInt32 GetStateRequestCount( void ) const;

    /** The words for a failed open or close: the result of the VFS, its message, and whether the pack is of the remote store */
    static CORE::CString DescribeFailure( CORE::TFileSystemAccessResult result, const CORE::CString& message, bool remote );

    /** The words of the label of a pack row in a state: "open", "opening...", "failed"; none for a pack that can be opened */
    static CORE::CString GetPackBadgeText( TPackState state );

    /** The tooltip of a pack in a state */
    static CORE::CString GetPackTooltip( TPackState state, bool remote );

    virtual void DecorateItems( const CORE::CString& folderPath, TDecoratedItemVector& items ) GUCEF_VIRTUAL_OVERRIDE;

    /** The open pack project, whose assets are marked (not owned, NULL for none); 'onlyInProject' lists no other files */
    void SetPackProject( const CPackProjectSession* session, bool onlyInProject );

    /** The marks of the pack project changed: the rows ask again */
    void RefreshPackProjectMarks( void );

    virtual bool IsItemListed( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetSegmentIconName( const CORE::CString& folderPath, const CORE::CString& segmentPath ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EOperationKind
    {
        OPERATION_OPEN = 0  ,
        OPERATION_CLOSE     ,
        OPERATION_DOWNLOAD
    };

    class SOperation
    {
        public:

        EOperationKind kind;
        CORE::CFutureResult future;
        VFS::CVfsAsyncResultPtr result;
        VFS::CVfsFetchProgressPtr progress;
        UInt32 activityId;
        bool retriedForChange;
        bool remote;
        UInt64 shownSinceInMs;      /**< when the interface first came by after the start (Update()), the time busy is shown counts from there */
        bool shown;

        SOperation( void );
    };
    typedef GUCEF::map< CORE::CString, SOperation > TOperationMap;

    class SEntry
    {
        public:

        TPackInfo info;
        UInt64 stampInMs;
        bool pending;           /**< the state was asked and is not known yet */

        SEntry( void );
    };
    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;

    typedef CORE::CTEventHandlerFunctor< CWorkbenchPackDecorator > TEventCallback;

    class CModelStateJob;

    enum EMembership
    {
        MEMBERSHIP_UNKNOWN = 0  ,   /**< not asked */
        MEMBERSHIP_ASKING       ,   /**< the catalogue was asked, the answer is on its way */
        MEMBERSHIP_PACK         ,   /**< the folder is in a pack of the catalogue */
        MEMBERSHIP_NOT_PACK         /**< the folder is in no pack (or nothing can say) */
    };

    class SFolderPack
    {
        public:

        EMembership state;
        CORE::CFutureResult future;
        UInt64 stampInMs;

        SFolderPack( void );
    };
    typedef GUCEF::map< CORE::CString, SFolderPack > TFolderPackMap;

    class SModelEntry
    {
        public:

        TModelInfo info;
        CORE::CString::StringVector cookedFiles;    /**< the cooked files of the last answer, VFS paths */
        CCookedOutputResolver::SCookedOutput cooked;    /**< the located and compared output of the last answer, when it has one */
        bool hasCooked;
        CORE::CString revision;                     /**< the revision of the model file the answer is for */
        CORE::CString cacheKey;                     /**< the key of the cache entry of the converter the answer is for */
        UInt64 stampInMs;
        bool answered;                              /**< 'info' is an answer, not a placeholder */
        bool requested;                             /**< a job is queued or runs */
        bool wantsEvent;                            /**< ModelStateReadyEvent follows when the answer is in */

        SModelEntry( void );
    };
    typedef GUCEF::map< CORE::CString, SModelEntry > TModelEntryMap;

    class SModelMark
    {
        public:

        TModelState state;
        CORE::CString failure;
        SModelMark( void );
    };
    typedef GUCEF::map< CORE::CString, SModelMark > TModelMarkMap;

    CWorkbenchPackDecorator( const CWorkbenchPackDecorator& src );
    CWorkbenchPackDecorator& operator=( const CWorkbenchPackDecorator& src );

    void OnVfsArrival( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnModelLoaded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The entry of a model (made when it is not there) with a job queued for it when its answer is missing or old */
    SModelEntry& ResolveModel( const CORE::CString& path );
    void QueueModel( const CORE::CString& path );
    void StartNextModel( void );

    /** Whether the folder of a model is in a pack of the catalogue; starts asking when that is not known, MEMBERSHIP_ASKING while the answer is on its way */
    EMembership GetMembership( const CORE::CString& modelPath );
    void TakeMembershipAnswers( void );
    void TakeModelAnswer( CModelStateJob& job );
    void RefreshCachedState( SModelEntry& entry );
    void ForgetModelsBelow( const CORE::CString& path );
    static CORE::CString NormalizeModelPath( const CORE::CString& vfsFilePath );

    static CORE::CString NormalizePath( const CORE::CString& vfsFilePath );

    /** The entry of the path with the state as the VFS says it now, asked without waiting */
    SEntry& Resolve( const CORE::CString& path );

    bool StartOpen( const CORE::CString& path, bool retriedForChange );

    void FinishOperation( const CORE::CString& path, SOperation& operation );

    UInt64 NowInMs( void ) const;

    VFS::CVFS* m_vfs;
    CORE::CString m_cookTarget;                         /**< the cook target of the window */
    GUI::CActivityService* m_activity;
    ASSETSTORE::CIRemoteFileSource* m_remoteFiles;
    ASSETSTORE::CIAssetStoreService* m_service;
    TFolderPackMap m_folderPacks;
    UInt32 m_packQueries;
    UInt32 m_packSetRevision;
    const CPackProjectSession* m_packProject;
    bool m_onlyInProject;
    UInt32 m_modelLifetimeInMs;
    TEntryMap m_entries;
    TOperationMap m_operations;
    TModelEntryMap m_models;
    TModelMarkMap m_marks;
    CORE::CString::StringVector m_modelQueue;
    CAssetLoader m_modelLoader;
    TAssetLoadJobPtr m_modelJob;
    CORE::CString m_modelRunning;
    UInt32 m_modelJobs;
    UInt32 m_stateRequests;
    bool m_lastCloseSucceeded;
    CORE::CString m_lastCloseText;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H ? */
