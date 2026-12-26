/*
 *  AssetWorkbenchLib: a rig edit session: the document of a model, applied to its scene, with undo and redo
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

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H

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

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H
#include "AssetWorkbenchLib_CRigEditSessionJob.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H ? */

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
 *  A rig edit session on one model: its source imported and normalised as the converter does it, the rig edit document of
 *  the model applied to it (CRigEditHistory, through the converter's CRigEditApplier), the operations the user commits, undo,
 *  redo, saving the document and cooking the model with it.
 *
 *  - Begin() starts the import on a thread of a pool (a job of the loader, with progress when it takes long); LoadedEvent
 *    follows, IsActive() says whether it worked and GetProblem() why not. Update() takes the results: call it every frame.
 *  - The mode is what the joints are edited for: MODE_POSE moves the joints of the displayed skeleton to test the skinning
 *    (nothing is recorded), MODE_BIND changes the rig: every edit is a setBind operation of the document.
 *  - The scene is in the space of the document: the normalised intermediate (metres, +Y up), the space the cooked mesh of the
 *    model is in. Every change of it raises GetRevision() and ChangedEvent follows; the display is rebuilt from it.
 *  - The document is the file of SPlace::documentVfsPath: for an asset of a store pack in the working copy of the asset
 *    (CWorkbenchChangeSet: Save() records it there, a publication makes it a revision; while the copy has none the document of
 *    the service, SPlace::baseDocumentVfsPath, is read), for a model outside a pack in the rig edit folder of the workbench cache
 *    (SPlace::documentLocation says where, in words). It only reaches cooked output through a conversion: StartCook() saves it
 *    and converts the model with it in the workbench cache, with the files of the working copy as authored inputs.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigEditSession : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent LoadedEvent;      /**< the load ended: IsActive() or GetProblem() */
    static const CORE::CEvent ChangedEvent;     /**< the mode, the operations, the cursor or the saved state changed */
    static const CORE::CEvent CookedEvent;      /**< a cook ended: GetCookResult(), GetProblem() when it failed */
    static const CORE::CEvent EndedEvent;       /**< the session ended */
    static const CORE::CEvent WeightsEvent;     /**< automatic weights ended: committed (GetWeightSummary()), or GetProblem() says why not */
    static const CORE::CEvent ExportedEvent;    /**< an export ended: GetExportedFiles(), GetProblem() when it failed */

    static void RegisterEvents( void );

    enum EMode
    {
        MODE_POSE = 0   ,   /**< test: the joints of the display move, the mesh deforms, nothing is recorded */
        MODE_BIND           /**< edit: the joints move in their rest (bind) pose, the mesh stays; recorded as setBind */
    };

    /** Where the model and its document are */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SPlace
    {
        public:

        CORE::CString sourceVfsPath;        /**< the model */
        CORE::CString assetPath;            /**< its path in its pack: what the document names */
        CORE::CString documentVfsPath;      /**< where the document is read and written */
        CORE::CString documentLocation;     /**< where that is, for the user: a path of the disk when there is one */
        bool quickLook;                     /**< a model outside a pack: its document is in the workbench cache */
        CORE::CString serviceKey;           /**< an asset of a store pack: the service of its working copy; empty for a quick look */
        CORE::CString servicePath;          /**< the path of the model in the VFS of that service */
        CORE::CString baseDocumentVfsPath;  /**< the document of the service, read while the working copy has none; empty for none */
        CPackAssetConverter::SRequest cookRequest;  /**< the conversion of StartCook(), with the document in its intermediate; no cache folder: StartCook() is not possible */

        SPlace( void );
    };

    /** The activity service shows the load; not owned, may be NULL */
    explicit CRigEditSession( GUI::CActivityService* activity );

    virtual ~CRigEditSession() GUCEF_VIRTUAL_OVERRIDE;

    /** The registry the load and the cook are jobs of when they take long (not owned, NULL for none) */
    void SetJobRegistry( CWorkbenchJobRegistry* registry );

    /** The working copies a document of a store asset is recorded in when saved (not owned, NULL for none) */
    void SetChangeSet( CWorkbenchChangeSet* changeSet );

    /** Starts a session (one that runs ends first, its changes are dropped); false when it cannot start */
    bool Begin( const SPlace& place, EMode mode );

    /** Takes the result of the job that ended; on the thread of the interface, every frame */
    void Update( void );

    /** Ends the session; what was not saved is dropped */
    void End( void );

    bool IsLoading( void ) const;
    bool IsActive( void ) const;
    bool IsBusy( void ) const;

    /** Why the last load, save or cook failed */
    const CORE::CString& GetProblem( void ) const;

    const SPlace& GetPlace( void ) const;

    void SetMode( EMode mode );
    EMode GetMode( void ) const;
    static const char* GetModeName( EMode mode );

    /** The scene with the operations before the cursor applied; only while IsActive() */
    const ASSETCONVERTER::CAssetScene& GetScene( void ) const;

    /** Raised by every change of the scene */
    UInt32 GetRevision( void ) const;

    /** Raised by every change of the scene that is not a change of skin weights only: the display has to be built again */
    UInt32 GetStructureRevision( void ) const;

    const CRigEditHistory* GetHistory( void ) const;

    /** The name of the importer that read the source */
    const CORE::CString& GetImporterName( void ) const;

    /** Whether a document was there when the session started */
    bool HadDocument( void ) const;

    /** The bind transform of a bone in the space of the model (the inverse of its inverse bind matrix; of a node that is no joint, its world transform) */
    bool GetBindWorld( const CORE::CString& bone, MATH::TFloat32Matrix4D& bindWorld ) const;

    /** The bone of a node of the scene (by name) has a parent bone: its name; empty for a root */
    CORE::CString GetParentName( const CORE::CString& bone ) const;

    /**
     *  Commits a setBind operation: the bone gets this bind transform (in the space of the model); its children keep their
     *  place unless they follow. False with the reason when the applier skipped it
     */
    bool SetBind( const CORE::CString& bone, const MATH::TFloat32Matrix4D& bindWorld, bool childrenFollow, CORE::CString& message );

    /** Commits an operation of any kind; false with the reason when the applier skipped it */
    bool Commit( const CORE::CDataNode& operation, CORE::CString& message );

    /**
     *  Commits operations as one step (CRigEditHistory::CommitGroup()): one undo takes them all back. 'weightSets' is empty or has
     *  a weight set per operation (NULL for none). False with the reason when the applier skipped one of them: nothing is kept
     */
    bool CommitGroup( const CRigEditHistory::TOperationVector& operations, const CRigEditHistory::TWeightSetPtrVector& weightSets, CORE::CString& message );

    /** CRigEditHistory::JoinSteps(): the steps from the operation of a serial up to now become one step */
    bool JoinSteps( UInt64 firstSerial );

    /** The surface of the model for the bone tools, made by the load; NULL while there is none */
    CRigSurfaceProbe* GetSurfaceProbe( void );

    /**
     *  The author the operations committed from now on are kept with in the history (CRigEditHistory::UserAuthor by default,
     *  empty sets that). Automatic weights are kept with the author of the time they started
     */
    void SetAuthor( const CORE::CString& author );
    const CORE::CString& GetAuthor( void ) const;

    /** The author of the step Undo() takes back, of the step Redo() applies again; empty when there is none */
    const CORE::CString& GetUndoAuthor( void ) const;
    const CORE::CString& GetRedoAuthor( void ) const;

    /**
     *  Automatic skin weights for bones, on a thread of a pool with progress: the region around
     *  'targets' (the new bones) is weighted for them and blended into the weights there, around 'attach' (the joint they hang from;
     *  empty for none); a mesh that is not skinned yet is weighted for every joint. The result is committed as autoWeights
     *  operations, one step of the history; WeightsEvent follows. False with GetProblem() when it cannot start
     */
    bool StartAutoWeights( const CORE::CString::StringVector& targets, const CORE::CString& attach );
    bool IsSolvingWeights( void ) const;
    /** Stops the automatic weights that run: nothing of them is committed, GetProblem() says they were cancelled, WeightsEvent follows. False when none run */
    bool CancelAutoWeights( void );
    const CORE::CString& GetWeightSummary( void ) const;
    /** The bones of the last automatic weights that started */
    const CORE::CString::StringVector& GetWeightTargets( void ) const;

    bool Undo( void );
    bool Redo( void );
    bool CanUndo( void ) const;
    bool CanRedo( void ) const;

    /** The operations that apply differ from the document as saved (or loaded) */
    bool IsModified( void ) const;

    /** The number of operations that apply */
    UInt32 GetOperationCount( void ) const;

    /**
     *  Writes the document (atomically, through the VFS); false with GetProblem(). Weight operations that follow one another are
     *  written merged (CRigEditHistory::Compact()) unless SetCompactOnSave() switched that off; the history keeps them all
     */
    bool Save( void );

    void SetCompactOnSave( bool compact );
    bool GetCompactOnSave( void ) const;
    /** How many operations the last Save() merged away */
    UInt32 GetLastCompacted( void ) const;

    /**
     *  Exports the model with the operations that apply as a rigged glTF (with its buffer and textures) into a folder of the VFS
     *  that can be written, on a thread of a pool; the document on disk is not touched. 'request' names the source and a folder of
     *  its own for the conversion (its mounts are made). ExportedEvent follows. False with GetProblem()
     */
    bool StartExport( const CPackAssetConverter::SRequest& request, const CORE::CString& destinationVfsFolder );
    bool IsExporting( void ) const;
    /** The files of the last export, relative to its folder, the glTF first */
    const CORE::CString::StringVector& GetExportedFiles( void ) const;

    /** Whether StartCook() is possible: a model whose conversion the workbench runs itself */
    bool CanCook( void ) const;

    /** Saves the document and converts and cooks the model with it on a thread of a pool; CookedEvent follows */
    bool StartCook( void );
    bool IsCooking( void ) const;
    const CPackAssetConverter::SResult& GetCookResult( void ) const;

    /** The state in words: the mode, the changes and whether they are saved, for the banner of the view */
    CORE::CString DescribeState( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CRigEditSession > TEventCallback;

    void OnLoadFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ReleaseData( void );
    void Changed( bool sceneChanged, bool structureChanged = true );
    /** Which submeshes are skinned and by what: a change of it is more than a change of weights */
    UInt32 GetSkinningSignature( void ) const;
    /** Whether the operations between two cursors of the history only change weights */
    bool AreWeightOperations( UInt32 from, UInt32 to ) const;

    CRigEditSession( const CRigEditSession& src );
    CRigEditSession& operator=( const CRigEditSession& src );

    private:

    CAssetLoader m_loader;
    TAssetLoadJobPtr m_jobPtr;
    CRigEditSessionJob* m_job;              /**< the job in flight, owned by m_jobPtr */
    SPlace m_place;
    EMode m_mode;
    bool m_loading;
    bool m_cooking;
    CORE::CString m_problem;
    CORE::CString m_importerName;
    bool m_hadDocument;
    CRigEditHistory* m_history;
    ASSETCONVERTER::CAssetScene* m_scene;
    UInt32 m_revision;
    UInt32 m_structureRevision;
    bool m_compactOnSave;
    UInt32 m_lastCompacted;
    bool m_exporting;
    CORE::CString::StringVector m_exportedFiles;
    CORE::CString::StringVector m_weightTargets;
    CPackAssetConverter::SResult m_cookResult;
    CRigSurfaceProbe* m_probe;
    bool m_weighting;
    CORE::CString m_weightSummary;
    CORE::CString m_author;                 /**< the author of the operations committed now */
    CORE::CString m_weightAuthor;           /**< the author of the automatic weights in flight */
    CWorkbenchChangeSet* m_changeSet;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */
