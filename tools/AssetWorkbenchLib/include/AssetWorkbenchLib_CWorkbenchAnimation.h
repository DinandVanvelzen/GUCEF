/*
 *  AssetWorkbenchLib: the animation of the model in the workbench: panel, rig mapping, clip library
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H
#include "gucefANIMATION_CAnimationClipLibrary.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H
#include "AssetWorkbenchLib_CAnimationPanelForm.h"
#define ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H
#endif /* ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H
#include "AssetWorkbenchLib_CRigMappingForm.h"
#define ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H
#endif /* ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H
#include "AssetWorkbenchLib_CClipLibraryForm.h"
#define ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H
#endif /* ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H
#include "AssetWorkbenchLib_CMorphWeightsForm.h"
#define ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H
#endif /* ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H ? */

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CCLIPAUTHORING_H
#include "AssetWorkbenchLib_CClipAuthoring.h"
#define ASSETWORKBENCHLIB_CCLIPAUTHORING_H
#endif /* ASSETWORKBENCHLIB_CCLIPAUTHORING_H ? */

#ifndef ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H
#include "AssetWorkbenchLib_CClipAuthoringForm.h"
#define ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H
#endif /* ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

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

class CWorkbenchShell;

/**
 *  What the workbench does with animation besides playing it (CModelAnimator through the time line): the animation panel over
 *  the 3D view (parameters, root motion, layer clip, events), the rig mapping form (the proposal of the auto mapper with its
 *  confidences, fixed by the user and saved as <stem>.rigmap.json beside the rig edit document, where the converter reads it;
 *  read back when the model opens again) and the clip library browser (a CAnimationClipLibrary over VFS folders; its default
 *  folder is in the workbench cache, where the humanoid placeholder clips can be written).
 *  The mapping file names the skeleton by the content hash of the converter's skeleton (CAssetSkeletonBuilder over the scene of
 *  the model), so Save reads that scene (the rig edit session's, or on a thread of a pool) before it writes. Every action has a
 *  console form (the command anim).
 *
 *  Clip authoring: a CClipAuthoring session on the skeleton of the model with its panel (CClipAuthoringForm) and the key
 *  tracks of the time line: the clip plays as the source "Authoring: <name>", the model is posed with the joint gizmo (joint
 *  edit Pose), keys are set at the time of the time line, selected, moved and deleted there; Save writes the clip into the
 *  folder authored of the clip library (role space per profile when the rig is mapped). A clip with changes that are not
 *  saved is asked about before another model opens and before the workbench quits (AskToSaveClip()).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAnimation : public CORE::CObservingNotifier
{
    public:

    /** The VFS root of the clip library folder of the workbench cache */
    static const char* const LibraryMountPoint;

    explicit CWorkbenchAnimation( CWorkbenchShell& shell );
    virtual ~CWorkbenchAnimation() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the panels over the 3D view (hidden) */
    bool Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder );

    void Shutdown( void );

    /** Puts the panels below the tool bar of the 3D view, whose height is 'top' less a margin */
    void PlaceForms( Int32 top );

    /**
     *  Every frame: follows what the shell shows (a model that is shown gets its mapping file read when there is one; the forms close when
     *  it goes), the status of the panel, the save that waits for the scene
     */
    void Update( void );

    /** The time line selected a source of the animator */
    void OnSourceSelected( void );

    /** Whether a save waits for the scene of the model */
    bool IsBusy( void ) const;

    /**
     *  Does an action of the clip authoring form as its button does ("new", "copy", "close", "edit:<library path>", "apply", "key",
     *  "keyall", "deletekeys", "selectall", "ease", "copypose", "pastepose", "mirrorpose", "mirrorclip", "addevent", "undo", "redo",
     *  "save"); new, copy, close and edit ask first about changes that are not saved. False when it was not done (the reason is on
     *  the form)
     */
    bool RunAuthoringAction( const CORE::CString& action );

    /** Whether a host of a form (GetPanelHost(), ...) is docked by a mode: not over the 3D view where Build() made it */
    bool IsDocked( const GUI::CWidget* host ) const;

    /*
     *  Sources and playing
     */

    /** Selects a source by name (see CModelAnimator::FindSource()) on the time line; -1 or "none" for the bind pose. False with the reason */
    bool Play( const CORE::CString& name, CORE::CString& problem );

    /** Puts the list of the time line in step with the animator (after the mapping or a library clip changed the sources) */
    void RefreshTimeline( void );

    /*
     *  The animation panel
     */

    void SetPanelWanted( bool wanted );
    bool IsPanelWanted( void ) const;
    bool IsPanelShown( void ) const;
    CAnimationPanelForm* GetPanel( void ) const;

    /*
     *  Rig mapping
     */

    bool OpenMappingForm( CORE::CString& problem );
    void CloseMappingForm( void );
    bool IsMappingFormShown( void ) const;
    CRigMappingForm* GetMappingForm( void ) const;

    /**
     *  The hosts of the forms over the 3D view (the animation panel, the rig mapping, the clip library, clip authoring); a mode may
     *  dock them in a panel of its own, PlaceForms() then leaves them where they are, opening one form does not close a docked
     *  one, and a docked animation panel is shown also while nothing plays. NULL before Build()
     */
    GUI::CWidget* GetPanelHost( void ) const;
    GUI::CWidget* GetMappingHost( void ) const;
    GUI::CWidget* GetLibraryHost( void ) const;
    GUI::CWidget* GetAuthoringHost( void ) const;
    GUI::CWidget* GetMorphWeightsHost( void ) const;

    /**
     *  Where the mapping file of the model that is shown is written: its VFS path and, for the user, where that is; false when it has
     *  none. For an asset of a store pack that is its working copy
     */
    bool GetMappingDocument( CORE::CString& vfsPath, CORE::CString& location ) const;

    /** The mapping file that is read: that of the working copy, else that of the service; false when neither is there */
    bool GetMappingReadPath( CORE::CString& vfsPath ) const;

    /** Uses the mapping of the form (or the animator's) and writes it; may finish later (IsBusy()). False with the reason */
    bool SaveMapping( CORE::CString& problem );

    /** Reads the mapping file of the model into the animator; false when there is none or it does not fit */
    bool LoadMapping( CORE::CString& problem );

    /** Uses a mapping on the model: the animator and the time line take it, and the rig mapping form when it is shown */
    bool SetMapping( const ANIMATION::CRigMapping& mapping, CORE::CString& problem );

    /*
     *  Clip library
     */

    ANIMATION::CAnimationClipLibrary& GetLibrary( void );
    bool OpenLibraryForm( CORE::CString& problem );
    void CloseLibraryForm( void );
    bool IsLibraryFormShown( void ) const;
    CClipLibraryForm* GetLibraryForm( void ) const;

    /** Reads the folders of the library again */
    bool RescanLibrary( CORE::CString& report );

    /*
     *  Morph weights
     */

    /**
     *  Opens the form with a slider per morph target of the model shown; false, with the reason, for a model without any. It
     *  takes the place of the other forms over the 3D view. While the time line plays a clip that sets the weights the sliders are
     *  disabled, and the form shows the weights as they are
     */
    bool OpenMorphWeightsForm( CORE::CString& problem );
    void CloseMorphWeightsForm( void );
    bool IsMorphWeightsFormShown( void ) const;
    CMorphWeightsForm* GetMorphWeightsForm( void ) const;

    /**
     *  The authored clips of the asset of the model shown, as clips of the model: those its published revision put beside
     *  its intermediate, with those of its working copy over them. Reads them again; the sources are listed again only
     *  when they changed
     */
    void RefreshAssetClips( void );

    /** Plays a clip of the library (its VFS path) on the model; false with the reason */
    bool PreviewLibraryClip( const CORE::CString& vfsPath, CORE::CString& problem );

    /** Writes the humanoid placeholder clips as .gucanim files below a VFS folder (the library folder when empty); 'written' receives the paths */
    bool WritePlaceholders( const CORE::CString& vfsFolder, CORE::CString::StringVector& written, CORE::CString& problem );

    /*
     *  Clip authoring
     */

    CClipAuthoring& GetAuthoring( void );
    CClipAuthoringForm* GetAuthoringForm( void ) const;
    bool OpenAuthoringForm( CORE::CString& problem );
    void CloseAuthoringForm( void );
    bool IsAuthoringFormShown( void ) const;

    /** A new clip on the model, shown on the time line; the clip that was open goes (ask first: AskToSaveClip()) */
    bool NewClip( const CORE::CString& name, Float32 duration, CORE::CString& problem );

    /** A copy of a source of the time line (by name; empty: the one that plays) to edit under a new name (empty: "<name> copy") */
    bool EditCopyOfSource( const CORE::CString& source, const CORE::CString& name, CORE::CString& problem );

    /** A copy of a clip of the library (its VFS path) to edit, baked onto the model when it is in role space */
    bool EditCopyOfLibraryClip( const CORE::CString& vfsPath, const CORE::CString& name, CORE::CString& problem );

    /** A copy of a clip in memory to edit (a generated or retargeted draft), baked onto the model when it is in role space */
    bool EditCopyOfClip( const ANIMATION::CAnimationClip& clip, const CORE::CString& name, CORE::CString& problem );

    /** Keys the pose the model shows at the time of the time line: all bones, the bones named, or (neither) the posed and selected joints */
    bool KeyPose( bool allBones, const CORE::CString::StringVector& bones, CORE::CString& problem );

    bool CopyPose( CORE::CString& problem );
    bool PastePose( CORE::CString& problem );

    /** The keys selected on the time line */
    bool DeleteSelectedKeys( CORE::CString& problem );
    bool MoveSelectedKeys( Float32 offset, CORE::CString& problem );
    bool EaseSelectedKeys( const CORE::CString& ease, CORE::CString& problem );

    /** Selects the keys of the time line from 'from' to 'to' seconds, of the tracks whose name contains 'track' (empty: all); returns the count */
    UInt32 SelectKeys( Float32 from, Float32 to, const CORE::CString& track );

    /** Mirrors the pose at the time of the time line, or the whole clip */
    bool Mirror( bool wholeClip, CORE::CString& problem );

    bool AddEvent( const CORE::CString& name, CORE::CString& problem );

    /** An event with a string and an integer payload at the time of the time line */
    bool AddEvent( const CORE::CString& name, const CORE::CString& stringValue, Int32 intValue, CORE::CString& problem );

    /** The name, length, loop and tags of the clip */
    bool SetClipSettings( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags, CORE::CString& problem );

    bool UndoClip( void );
    bool RedoClip( void );

    /** Saves the clip into the clip library and rescans it; 'written' receives the VFS paths */
    bool SaveClip( CORE::CString::StringVector& written, CORE::CString& problem );

    /** Ends the session (what was not saved is dropped) */
    void CloseClip( void );

    bool IsClipModified( void ) const;

    /**
     *  Asks about the changes of the clip that are not saved before 'pendingOpen' opens or (quit) the workbench quits. True when the
     *  question is asked: the answer saves or drops them and opens the asset or lets the workbench quit, or cancels
     */
    bool AskToSaveClip( const CORE::CString& pendingOpen, bool quit );

    /** The time of the time line in seconds */
    Float32 GetTimelineTime( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchAnimation > TEventCallback;

    void OnPanelEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMappingFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLibraryFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMorphFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ShowMorphWeights( void );
    void OnSceneLoaded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAuthoringFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAuthoringChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTimelineKeysEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnClipDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    bool StartAuthoring( CORE::CString& problem );
    void ShowKeyTracks( void );
    void ShowAuthoringState( void );
    void GetSelectedKeyIds( CClipAuthoring::TKeyIdVector& keys ) const;
    void Say( bool ok, const CORE::CString& message );
    void FrameModelIfCut( void );

    void OnModelShown( void );
    void OnModelClosed( void );
    void UpdateVisibility( void );
    void ShowPanelSource( void );
    void ShowPanelStatus( void );
    bool WriteMapping( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem );
    void Report( bool ok, const CORE::CString& message, const CORE::CString& details );
    bool MountLibrary( void );

    CWorkbenchAnimation( const CWorkbenchAnimation& src );
    CWorkbenchAnimation& operator=( const CWorkbenchAnimation& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CWidget* m_panelHost;
    GUI::CWidget* m_mappingHost;
    GUI::CWidget* m_libraryHost;
    GUI::CWidget* m_authoringHost;
    GUI::CWidget* m_morphHost;
    GUI::CWidget* m_homeHost;               /**< where the hosts were made: the host of the 3D view */
    GUI::CWidget* m_mappingBody;            /**< the scrolling bodies the mapping form and the library are built in */
    GUI::CWidget* m_libraryBody;
    CAnimationPanelForm* m_panel;
    CRigMappingForm* m_mappingForm;
    CClipLibraryForm* m_libraryForm;
    CClipAuthoringForm* m_authoringForm;
    CMorphWeightsForm* m_morphForm;
    CORE::CString::StringVector m_morphNames;           /**< scratch for the names and values the morph form shows */
    GUCEF::vector< Float32 > m_morphValues;
    CClipAuthoring m_authoring;
    GUI::CMessageBoxForm* m_clipDialog;
    CORE::CString m_clipPendingOpen;
    bool m_clipPendingQuit;
    bool m_timelineSubscribed;
    UInt32 m_shownClipLength;               /**< the length and name of the authored clip as the time line lists it */
    CORE::CString m_shownClipName;
    CORE::CString m_shownSettings;          /**< the settings the fields of the authoring form show */
    CORE::CString m_clipPendingAction;      /**< an action of the authoring form that waits for the question about the changes */
    Int32 m_framedSource;                   /**< the source the view was last checked for */
    bool m_authoredShown;                   /**< the clip being authored is on the time line: after a rebuild of the model it is again */
    UInt32 m_authoredTimeInMs;
    GUCEF::vector< CClipAuthoring::SKeyId > m_keyTracks;               /**< the track of each key track row (its time unused) */
    GUCEF::vector< GUCEF::vector< Float32 > > m_keyTimes;              /**< the times of the keys of each row */
    CRigEditSession* m_sceneSession;        /**< reads the scene of the model for a save when the shell's session does not run */
    CORE::CString m_assetClipKey;           /**< the files of the authored clips of the asset as they were last listed */
    ANIMATION::CAnimationClipLibrary m_library;
    CORE::CString m_cacheFolder;
    bool m_libraryMounted;
    bool m_panelWanted;
    bool m_savePending;
    UInt64 m_lastStatusTick;
    Int32 m_top;
    const void* m_shownSkeleton;            /**< the skeleton of the model the forms were made for */
    UInt32 m_shownSerial;                   /**< and the attach serial of the animator for it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */
