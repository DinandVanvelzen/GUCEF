/*
 *  AssetWorkbenchLib: the open pack project of the workbench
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

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#include "AssetConverterLib_CIPackProjectHost.h"
#define ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#endif /* ASSETCONVERTERLIB_CIPACKPROJECTHOST_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#include "AssetConverterLib_CPackProjectSavedLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H
#include "AssetStoreConverterHook_CStorePackPublishReceiver.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

#ifndef ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#include "AssetWorkbenchLib_CIAssetLoadJob.h"
#define ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#endif /* ASSETWORKBENCHLIB_CIASSETLOADJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H
#include "AssetWorkbenchLib_CPackProjectEdit.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H ? */

namespace GUCEF { namespace ASSETSTORE { class CAssetToolRoot; class CIRemoteFileSource; } }
namespace GUCEF { namespace AUTH { class ICredentialStore; } }
namespace GUCEF { namespace GUI { class CActivityService; } }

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

class CAssetLoader;
class CAssetMounter;
class CWorkbenchJobRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  The open pack project, shared by all workspaces and by the tools: its document, its history, the item that a source is
 *  looked for, and its plan. Every edit is an operation of CPackProjectOperations, so whatever a person can do a script
 *  can do. An edit of a tool appears at once, has its author and can be undone. It is the host of the operations.
 *
 *  LoadProject() and StoreProject() can be called from any thread: a tool edits the document they guard, and Update()
 *  brings it to GetProject(). Everything else belongs to the thread that made the session.
 *
 *  Operations that trace or read sources take time, so a user interface starts them with BeginOperation(). Plans and builds
 *  run in the background as well, each on a copy of the project, so the project can be edited meanwhile.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackProjectSession : public CORE::CObservingNotifier, public ASSETCONVERTER::CIPackProjectHost
{
    public:

    static const CORE::CEvent ProjectChangedEvent;      /**< the document changed, was opened or closed */
    static const CORE::CEvent PlanChangedEvent;
    static const CORE::CEvent LookingForChangedEvent;   /**< the item a source is looked for changed */
    static const CORE::CEvent OperationFinishedEvent;   /**< TCloneableUInt32: the id of BeginOperation(); GetLastResult() has the result */
    static const CORE::CEvent MessageEvent;             /**< TCloneableString: what a link or a saved asset led to, for people */
    static const CORE::CEvent BuildChangedEvent;        /**< a build began, went on or ended */
    static const CORE::CEvent PublishFinishedEvent;     /**< GetPublishResult() has the result */
    static const CORE::CEvent TrayChangedEvent;         /**< the links that the user saved without an open project changed */

    static const CORE::CString AuthorUser;              /**< "user" */

    CPackProjectSession( void );

    virtual ~CPackProjectSession() GUCEF_VIRTUAL_OVERRIDE;

    static void RegisterEvents( void );

    /*
     *  What the program gives the session. None is owned; each may be NULL
     */

    /** The mounts of the workbench, to know the file of the disk of an asset that is shown */
    void SetMounter( const CAssetMounter* mounter );

    /** The asset store for the mounts of the kind "assetStore". Waits for what runs with the earlier one */
    void SetStore( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CIRemoteFileSource* remoteFiles );

    /** Whether the store of SetStore() is this one */
    bool HasStore( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CIRemoteFileSource* remoteFiles ) const;

    /** A folder of the disk to publish to in place of the default location of the store; empty for that one */
    void SetPublishFolder( const CORE::CString& diskFolder );

    /** Where the keys of the packs are. Waits for what runs with the earlier one */
    void SetCredentialStore( AUTH::ICredentialStore* store );

    /** Plans, builds and longer operations are activities and jobs of these. Before the first of them */
    void SetJobServices( GUI::CActivityService* activity, CWorkbenchJobRegistry* registry );

    /** Ends what runs and closes the project */
    void Shutdown( void );

    /*
     *  The project
     */

    /** A project in a folder of the VFS that can be written */
    bool Open( const CORE::CString& vfsPath, ASSETCONVERTER::TPackProjectProblemVector& problems );

    /** A project file of the disk: its folder is mounted for as long as it is open */
    bool OpenFile( const CORE::CString& diskPath, ASSETCONVERTER::TPackProjectProblemVector& problems );

    /** Makes a project file on the disk and opens it; a file that is there is refused */
    bool CreateFile( const CORE::CString& diskPath, const CORE::CString& name, ASSETCONVERTER::TPackProjectProblemVector& problems );

    bool Save( ASSETCONVERTER::TPackProjectProblemVector& problems );

    /** Changes that are not saved are lost */
    void Close( void );

    bool IsOpen( void ) const;

    bool IsModified( void ) const;

    const ASSETCONVERTER::CPackProject& GetProject( void ) const;

    const CORE::CString& GetProjectPath( void ) const;

    /** Empty when it was opened by its VFS path and the workbench does not know the file */
    const CORE::CString& GetProjectDiskPath( void ) const;

    const CORE::CString& GetRevision( void ) const;

    static const CORE::CString ToolRootId;              /**< "packproject" */

    /** The folder of the open project as a folder the tools of an agent may work in; false when no project is open */
    bool GetToolRoot( ASSETSTORE::CAssetToolRoot& root ) const;

    /**
     *  The name of the agent that works through the tools of the workbench: the history shows it in place of the account of the
     *  connection. Empty when none or more than one is connected. Any thread
     */
    void SetAgentName( const CORE::CString& name );

    /** The shipped profiles and those of the project */
    const ASSETCONVERTER::CPlatformProfileRegistry& GetProfiles( void );

    /*
     *  Operations. "project" is the open one when the arguments do not name one
     */

    /** On the calling thread. The only way to edit the project, with BeginOperation() */
    bool RunOperation( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& author, ASSETCONVERTER::CPackProjectOperationResult& result );

    /** packproject_items_edit with these "operations" by the user, in the background when it needs the sources. False with the reason when it is refused */
    bool EditItems( const CORE::CDataNode& operations, CORE::CString& message );

    /** packproject_edit with these "operations" by the user */
    bool EditProject( const CORE::CDataNode& operations, CORE::CString& message );

    /** Raises MessageEvent */
    void Tell( const CORE::CString& message );

    /** In the background, one after the other in the order they were begun. The id for OperationFinishedEvent, 0 without an open project */
    UInt32 BeginOperation( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& author );

    /** Whether the operation reads or traces sources, so that a user interface has to begin it in the background */
    static bool NeedsSources( const CORE::CString& operation, const CORE::CDataNode& arguments );

    const ASSETCONVERTER::CPackProjectOperationResult& GetLastResult( void ) const;

    /** Whether operations of BeginOperation() are left */
    bool HasOperations( void ) const;

    void CopyLastActionsAsScript( CORE::CString& script ) const;

    /*
     *  History
     */

    bool Undo( void );

    bool Redo( void );

    bool CanUndo( void ) const;

    bool CanRedo( void ) const;

    /** "Edit the items (user)"; empty when there is nothing */
    CORE::CString GetUndoText( void ) const;

    CORE::CString GetRedoText( void ) const;

    /*
     *  Plan
     */

    const ASSETCONVERTER::CPackBuildPlan& GetPlan( void ) const;

    /** Whether the plan is that of the project as it is */
    bool IsPlanCurrent( void ) const;

    /** Plans in the background; PlanChangedEvent tells when it is there */
    void RequestPlan( void );

    bool IsPlanning( void ) const;

    /** From the plan; without one, whether there is a link */
    ASSETCONVERTER::EPackItemStatus GetItemStatus( const CORE::CString& itemId ) const;

    /*
     *  Links
     */

    /** Empty for none */
    void SetLookingFor( const CORE::CString& itemId );

    const CORE::CString& GetLookingFor( void ) const;

    /** The items without a source, in the order of the project */
    void GetOpenItems( CORE::CString::StringVector& itemIds ) const;

    /** The next open item after the one that is looked for, or the one before it; false when there is none */
    bool StepLookingFor( bool forward );

    /** The mount and the path of an asset that the workbench shows; false with the reason when no mount of the project holds it */
    bool FindAsset( const CORE::CString& vfsPath, CORE::CString& mount, CORE::CString& path, CORE::CString& reason ) const;

    /** In the background. True when it began; MessageEvent tells what it led to. The item that was looked for gives way to the next open one */
    bool LinkAsset( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& itemId, CORE::CString& message );

    /** An asset that the workbench shows. The project gets a mount for the store when it has none */
    bool LinkShownAsset( const CORE::CString& vfsPath, const CORE::CString& itemId, CORE::CString& message );

    /** A new item of the kind of the asset, linked to it, in the pack, or in the first one */
    bool AddShownAssetAsItem( const CORE::CString& vfsPath, const CORE::CString& packId, CORE::CString& message );

    bool LinkSavedAsset( const CORE::CString& savedId, const CORE::CString& itemId, CORE::CString& message );

    bool AddSavedAssetAsItem( const CORE::CString& savedId, const CORE::CString& packId, CORE::CString& message );

    /** Into the tray of the project, or of the user when none is open */
    bool SaveForLater( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& note, CORE::CString& message );

    bool SaveShownAssetForLater( const CORE::CString& vfsPath, const CORE::CString& note, CORE::CString& message );

    /** Of the tray that is in use */
    bool RemoveSavedAsset( const CORE::CString& savedId, CORE::CString& message );

    /** The tray of the project, or that of the user when none is open */
    const ASSETCONVERTER::TPackProjectSavedLinkVector& GetTray( void ) const;

    /** What was saved without an open project: "pickedPath" of a link is the path in the VFS of the workbench */
    const ASSETCONVERTER::TPackProjectSavedLinkVector& GetUserTray( void ) const;

    void SetUserTray( const ASSETCONVERTER::TPackProjectSavedLinkVector& links );

    /** Moves the tray of the user into the open project; what no mount holds stays. How many were begun */
    UInt32 TakeOverUserTray( CORE::CString& message );

    enum EAssetMark
    {
        ASSETMARK_NONE = 0  ,
        ASSETMARK_LINKED    ,   /**< an item of the project has it as its source */
        ASSETMARK_SAVED         /**< it is in the tray */
    };

    /** Of an asset that the workbench shows; cheap, for marks in a list of files */
    EAssetMark GetAssetMark( const CORE::CString& vfsPath ) const;

    /** Where the workbench shows the source of an item: the file that was picked, else its original; false with a reason when it is not there */
    bool GetSourcePath( const CORE::CString& itemId, CORE::CString& vfsPath, CORE::CString& reason ) const;
    /** The folder of the VFS of each folder that the project takes sources from, by the name of its mount */
    const CORE::CString::StringMap& GetSourceFolders( void ) const { return m_sourceFolders; }

    /** The VFS path of a file on the disk in the folder of the project; empty for any other file */
    CORE::CString GetProjectFilePath( const CORE::CString& diskPath ) const;

    /*
     *  Build
     */

    /** Begins "packproject_build" with the arguments; false with the reason when a build runs */
    bool BeginBuild( const CORE::CDataNode& arguments, CORE::CString& reason );

    /** Begins "packproject_publish" with the arguments in the place of a build: one of the two runs at a time, with the same progress */
    bool BeginPublish( const CORE::CDataNode& arguments, CORE::CString& reason );

    /** Begins the last publication once more, with leave to replace the files that differ */
    bool BeginReplacingPublish( CORE::CString& reason );

    /** Whether a build or a publication runs */
    bool IsBuilding( void ) const;

    /** Whether what runs, or ran last, is a publication */
    bool IsPublishing( void ) const;

    /** Of what runs, also of a publication */
    void CancelBuild( void );

    /** Of the last publication; without success and without a code before the first one ended */
    const ASSETCONVERTER::CPackProjectOperationResult& GetPublishResult( void ) const;

    /** Of the last BeginPublish() */
    const CORE::CDataNode& GetPublishArguments( void ) const { return m_publishArguments; }

    void GetBuildProgress( UInt32& stepsDone, UInt32& stepsTotal, CORE::CString& activity ) const;

    /** Of the last build; without success and without a code before the first one ended */
    const ASSETCONVERTER::CPackProjectOperationResult& GetBuildResult( void ) const;

    /** The state of a step as the running or last build has it; false for a step it did not touch */
    bool GetBuildStepState( const CORE::CString& stepId, ASSETCONVERTER::EPackBuildStepState& state, CORE::CString& text ) const;

    /** Every step that the running or last build touched */
    void GetBuildSteps( CORE::CString::StringVector& stepIds ) const;

    /** Every pulse of the application; does nothing while nothing runs and no tool edits */
    void Update( void );

    /** Whether an operation, a plan or a build runs or waits */
    bool IsBusy( void ) const;

    /** For scripts and captures: Update() until nothing runs, for at most this long; false when something still does */
    bool WaitUntilIdle( UInt32 timeoutInMs );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::CIPackPublishReceiver* GetPublishReceiver( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::CIPackBuildSourceResolver* GetSourceResolver( const ASSETCONVERTER::CPackProject& project, const CORE::CString& projectVfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::CIPackBuildKeySource* GetKeySource( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Any thread; false without a problem when 'vfsPath' is not the open project */
    virtual bool LoadProject( const CORE::CString& vfsPath, ASSETCONVERTER::CPackProject& project, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    /** Any thread; the document in memory, not the file, which Save() writes */
    virtual bool StoreProject( const CORE::CString& vfsPath, const ASSETCONVERTER::CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CCallHost;
    class CPlanJob;
    class COperationJob;
    friend class CCallHost;
    friend class CPlanJob;
    friend class COperationJob;

    enum EOperationPurpose
    {
        PURPOSE_CALL = 0    ,
        PURPOSE_LINK        ,
        PURPOSE_ADD         ,
        PURPOSE_SAVE
    };

    class CPendingOperation
    {
        public:

        CPendingOperation( void );

        UInt32 GetId( void ) const { return m_id; }
        void SetId( UInt32 value ) { m_id = value; }

        const CORE::CString& GetOperation( void ) const { return m_operation; }
        void SetOperation( const CORE::CString& value ) { m_operation = value; }

        const CORE::CDataNode& GetArguments( void ) const { return m_arguments; }
        CORE::CDataNode& GetArguments( void ) { return m_arguments; }
        void SetArguments( const CORE::CDataNode& value ) { m_arguments = value; }

        const CORE::CString& GetAuthor( void ) const { return m_author; }
        void SetAuthor( const CORE::CString& value ) { m_author = value; }

        /** Of a link */
        const CORE::CString& GetItemId( void ) const { return m_itemId; }
        void SetItemId( const CORE::CString& value ) { m_itemId = value; }

        /** The entry of the user's tray that goes when it succeeded */
        const CORE::CString& GetUserTrayId( void ) const { return m_userTrayId; }
        void SetUserTrayId( const CORE::CString& value ) { m_userTrayId = value; }

        EOperationPurpose GetPurpose( void ) const { return m_purpose; }
        void SetPurpose( EOperationPurpose value ) { m_purpose = value; }

        private:

        UInt32 m_id;
        CORE::CString m_operation;
        CORE::CDataNode m_arguments;
        CORE::CString m_author;
        CORE::CString m_itemId;
        CORE::CString m_userTrayId;
        EOperationPurpose m_purpose;
    };
    typedef GUCEF::vector< CPendingOperation > TPendingOperationVector;

    class CStepState
    {
        public:

        ASSETCONVERTER::EPackBuildStepState GetState( void ) const { return m_state; }
        void SetState( ASSETCONVERTER::EPackBuildStepState value ) { m_state = value; }

        const CORE::CString& GetText( void ) const { return m_text; }
        void SetText( const CORE::CString& value ) { m_text = value; }

        private:

        ASSETCONVERTER::EPackBuildStepState m_state;
        CORE::CString m_text;
    };
    typedef GUCEF::map< CORE::CString, CStepState > TStepStateMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TAssetKeyMap;

    CPackProjectSession( const CPackProjectSession& src );              /**< not implemented */
    CPackProjectSession& operator=( const CPackProjectSession& src );   /**< not implemented */

    CAssetLoader& GetLoader( CAssetLoader*& loader, const char* poolName, const char* jobKind );
    bool MountProjectFolder( const CORE::CString& diskFolder, CORE::CString& mountPoint, CORE::CString& reason );
    void UnmountAll( void );
    void MountSources( void );
    void CollectAssets( void );
    CORE::CString GetDiskPath( const CORE::CString& vfsPath, bool& isStore ) const;
    void MakeCallHost( CCallHost& host ) const;
    void Synchronise( void );
    bool StepHistory( TPackProjectEditVector& from, TPackProjectEditVector& to, bool isUndo );
    UInt32 Queue( CPendingOperation& operation );
    bool PrepareShownAsset( const CORE::CString& vfsPath, CORE::CString& mount, CORE::CString& path, CORE::CString& message );
    bool QueueAdd( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& packId, CORE::CString& message );
    bool QueueSave( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& note, const CORE::CString& userTrayId, CORE::CString& message );
    const ASSETCONVERTER::CPackProjectSavedLink* FindSaved( const CORE::CString& savedId, CORE::CString& message ) const;
    void StartNext( void );
    void StartPlan( void );
    void FinishOperation( void );
    bool BeginJob( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& activity, CORE::CString& reason );
    void AddAction( const CORE::CString& operation, const CORE::CDataNode& arguments );
    void WaitForTasks( void );

    const CAssetMounter* m_mounter;
    ASSETSTORE::TAssetStoreServicePtr m_service;
    const ASSETSTORE::CIRemoteFileSource* m_remoteFiles;
    CORE::CString m_publishFolder;
    ASSETSTORECONVERTER::CStorePackPublishReceiver m_publishReceiver;
    AUTH::ICredentialStore* m_credentials;
    ASSETCONVERTER::TIPackBuildKeySourcePtr m_keySource;
    ASSETCONVERTER::TIPackBuildSourceResolverPtr m_resolver;
    GUI::CActivityService* m_activity;
    CWorkbenchJobRegistry* m_registry;

    // the document as the operations of all threads have it
    mutable MT::CMutex m_lock;
    ASSETCONVERTER::CPackProject m_shared;
    CORE::CString m_sharedPath;
    CORE::CString m_sharedRevision;
    CORE::CString m_agentName;
    CORE::CString m_fileRevision;               /**< of the file that Save() replaces */
    UInt32 m_revisionNumber;
    bool m_sharedChanged;
    TPackProjectEditVector m_undo;
    TPackProjectEditVector m_redo;
    Int32 m_savedDepth;                         /**< the length of m_undo at which the document is that of the file, -1 for none */

    // the document as the user interface has it
    ASSETCONVERTER::CPackProject m_project;
    ASSETCONVERTER::CPackBuildPlan m_plan;
    ASSETCONVERTER::CPlatformProfileRegistry m_profiles;
    CORE::CString m_vfsPath;
    CORE::CString m_diskPath;
    CORE::CString m_revision;
    CORE::CString m_planRevision;
    CORE::CString m_lookingFor;
    CORE::CString::StringVector m_mountedArchives;
    CORE::CString::StringMap m_sourceFolders;   /**< the VFS folder of a mount of the kind "folder", by its name */
    CORE::CString::StringMap m_sourceDiskFolders;
    TAssetKeyMap m_assetMarks;                  /**< "mount:path" of the picked files and originals: an EAssetMark */
    bool m_open;
    bool m_hasPlan;
    bool m_hasProfiles;
    bool m_planRequested;

    CAssetLoader* m_operationLoader;
    CAssetLoader* m_planLoader;
    CAssetLoader* m_buildLoader;
    TPendingOperationVector m_operations;       /**< the first one runs */
    TAssetLoadJobPtr m_operationJob;            /**< a COperationJob, NULL while none runs */
    TAssetLoadJobPtr m_buildJob;
    ASSETCONVERTER::CPackProjectOperationResult m_result;
    ASSETCONVERTER::CPackProjectOperationResult m_buildResult;
    ASSETCONVERTER::CPackProjectOperationResult m_publishResult;
    CORE::CDataNode m_publishArguments;
    bool m_isPublishing;
    UInt32 m_nextOperationId;

    mutable MT::CMutex m_buildLock;
    TStepStateMap m_buildSteps;
    UInt32 m_buildDone;
    UInt32 m_buildTotal;
    CORE::CString m_buildActivity;
    bool m_buildChanged;

    ASSETCONVERTER::TPackProjectSavedLinkVector m_userTray;
    GUCEF::vector< CORE::CDataNode > m_actions; /**< the steps of the script of the last actions */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */
