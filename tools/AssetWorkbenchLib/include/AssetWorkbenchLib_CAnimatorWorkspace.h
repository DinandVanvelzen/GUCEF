/*
 *  AssetWorkbenchLib: the Animator mode of the workbench: see and make the motion of a model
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

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CWORKSPACE_H
#include "gucefGUI_CWorkspace.h"
#define GUCEF_GUI_CWORKSPACE_H
#endif /* GUCEF_GUI_CWORKSPACE_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H
#include "AssetWorkbenchLib_CRigTemplateHarvest.h"
#define ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H
#endif /* ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H ? */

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

class CWorkbenchShell;
class CRigTemplatesForm;

/**
 *  The Animator mode: see and make motion: play what the model has, retarget library clips, drive
 *  the parameters of graphs, author clips.
 *
 *  Left, Clips: the sources of the model (its own clips, procedural motion, graphs, placeholders and the clip being authored; a
 *  click plays one) with Edit copy and New clip, and below them the clip library (CClipLibraryForm of CWorkbenchAnimation, docked).
 *  Centre: the tool bar of the mode (Pose, the gizmo, the skeleton, Key and Key all, the document actions Undo, Redo, Save), the
 *  shared 3D view with a one-line banner below it (a clip keyed on a rig with unsaved edits; a model without a skeleton), and the
 *  time line of the shell docked below in a splitter: no clip list (the Clips panel has it), the track filter row (All, Keyed,
 *  Selected joints, a text), the key track rows filling the height and scrolling. Right, tabbed: Clip (the clip authoring form),
 *  Graph (the animation panel: parameters, root motion, layer clip), Rig (a read-only summary of the rig mapping, the rig edits
 *  that are not saved, and the links Fix mapping in Rigging and Edit rig in Rigging). Nothing floats over the 3D view.
 *
 *  The clip authoring session is CWorkbenchAnimation's: it outlives a switch of the mode (asked about only when the asset changes
 *  or the workbench quits). The mapping is edited in Rigging; the Rig tab only shows it.
 *
 *  Keys of the mode (the workspace manager leaves keys that type to a text field with the focus): K key the posed joints, Shift+K
 *  key all, Space play or pause, Left and Right a step, Home and End the first and last time, L loop, Delete the selected keys,
 *  Ctrl+N a new clip; Ctrl+Z, Ctrl+Y, Ctrl+S undo, redo and save the clip (the document actions of the shell go to the active
 *  mode).
 *
 *  Camera: its own, kept per asset; on the first entry with an asset it is framed on the
 *  whole motion (the model framed with room around it for what it does).
 *
 *  Widgets (below the root "animator.Root"): animator.Split (the clips | the rest), animator.Clips (foldable, left) with
 *  animator.ClipsSplit (animator.Sources | animator.Library), animator.Inner (the centre | the right panel), animator.Centre with
 *  animator.Toolbar and animator.ViewSplit (animator.ViewArea with animator.ViewHost and animator.Banner | animator.TimelineHost),
 *  animator.Right (foldable, right) with the tabs animator.Tabs.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAnimatorWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "animator" */

    /** The id of the toggle set of the 3D view */
    static const CORE::CString ToggleSet;           /**< "animator" */

    /** The actions of the mode (its tool bar, its keys, its menu, the console) */
    static const CORE::CString ActionPose;          /**< "animator.pose": joint edit as a pose to key (on or off) */
    static const CORE::CString ActionGizmo;         /**< "animator.gizmo": the gizmo rotates or moves */
    static const CORE::CString ActionSkeleton;      /**< "animator.skeleton": the skeleton on, through the model, off */
    static const CORE::CString ActionEffects;       /**< "animator.effects": the "fx.*" events of the clips play their effects, or not */
    static const CORE::CString ActionKey;           /**< "animator.key": key the posed and selected joints (K) */
    static const CORE::CString ActionKeyAll;        /**< "animator.keyall": key all bones (Shift+K) */
    static const CORE::CString ActionDeleteKeys;    /**< "animator.deletekeys" (Delete) */
    static const CORE::CString ActionNewClip;       /**< "animator.newclip" (Ctrl+N) */
    static const CORE::CString ActionEditCopy;      /**< "animator.editcopy": a copy of the selected source to author */
    static const CORE::CString ActionCloseClip;     /**< "animator.closeclip": ends the clip, asks about changes */
    static const CORE::CString ActionPlay;          /**< "animator.play": play or pause (Space) */
    static const CORE::CString ActionStepBack;      /**< "animator.stepback" (Left) */
    static const CORE::CString ActionStepForward;   /**< "animator.stepforward" (Right) */
    static const CORE::CString ActionFirst;         /**< "animator.first" (Home) */
    static const CORE::CString ActionLast;          /**< "animator.last" (End) */
    static const CORE::CString ActionLoop;          /**< "animator.loop" (L) */
    static const CORE::CString ActionMirrorPose;    /**< "animator.mirrorpose" */
    static const CORE::CString ActionMirrorClip;    /**< "animator.mirrorclip" */
    static const CORE::CString ActionCopyPose;      /**< "animator.copypose" */
    static const CORE::CString ActionPastePose;     /**< "animator.pastepose" */
    static const CORE::CString ActionPlaceholders;  /**< "animator.placeholders": writes the humanoid placeholder clips into the library */
    static const CORE::CString ActionRescan;        /**< "animator.rescan": reads the folders of the library again */
    static const CORE::CString ActionFixMapping;    /**< "animator.fixmapping": Rigging on its tab Mapping */
    static const CORE::CString ActionEditRig;       /**< "animator.editrig": Rigging, joint edit of the rest pose */
    static const CORE::CString ActionSaveRig;       /**< "animator.saverig": saves the rig edits */
    static const CORE::CString ActionLibrary;       /**< "animator.library": the clip library page of the Clips panel */
    static const CORE::CString ActionTemplates;     /**< "animator.templates": the rig templates and clip candidates of the clip harvest */

    /** The tabs of the right panel */
    enum ETab
    {
        TAB_CLIP = 0    ,
        TAB_GRAPH       ,
        TAB_RIG         ,
        TAB_COUNT
    };

    enum EDefaults
    {
        ToolbarHeight = 30  ,
        BannerHeight = 24
    };

    static const char* GetTabName( ETab tab );
    static bool ParseTab( const CORE::CString& name, ETab& tab );

    explicit CAnimatorWorkspace( CWorkbenchShell& shell );

    virtual ~CAnimatorWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "*" while the clip being authored has changes that are not saved */
    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    /** The clips, the right panel and the time line per resolution class (compact 260, 320, 300; standard 320, 360, 380; wide 360, 420, 460 pixels) */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The tab of the right panel ("clip", "graph", "rig") */
    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RestoreLocation( const CORE::CString& location ) GUCEF_VIRTUAL_OVERRIDE;

    /** Borrows the time line, the clip library, the authoring form and the animation panel; the view to the centre; its own camera */
    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A pose of the clip that is authored that is not keyed (joints posed with the gizmo, not keyed yet) is not dropped without
     *  asking: "Discard the pose that is not keyed?" (LEAVE_ASKING): Yes puts the posed joints back to the clip and leaves, No stays
     *  in the mode to key it. LEAVE_NOW otherwise
     */
    virtual ELeaveAnswer OnLeaveRequested( const CORE::CString& nextId ) GUCEF_VIRTUAL_OVERRIDE;

    /** Keeps the camera, gives every form and the options of the time line back; the clip authoring session stays */
    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The question of a pose that is not keyed when the mode is left; NULL before it was first asked */
    GUI::CMessageBoxForm* GetLeaveDialog( void ) const;

    /** The actions of the mode and the document actions of the shell (CWorkbenchShell::ActionDocumentUndo, ...: the clip's) */
    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetMenuTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The tab and the filter of the key tracks */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Every pulse of the application: the badge, the sources, the empty states, the banner, the Rig summary, the tool bar */
    void Update( void );

    /** Shows a tab of the right panel; false when the mode is not built */
    bool ShowTab( ETab tab );
    ETab GetTab( void ) const;

    /** Plays a source of the model by its index in the Clips panel (the index of the animator); -1 the bind pose */
    bool PlaySource( Int32 index );

    /** The filter of the key tracks of the time line (kept while the mode is left) */
    bool SetTrackFilter( GUI::CTimelineForm::ETrackFilter filter, const CORE::CString& text );

    /** What the Rig tab says: the mapping of the model, its fit, the rig edits that are not saved */
    CORE::CString GetRigSummary( void ) const;

    /** What the banner below the 3D view says; empty when it is hidden */
    CORE::CString GetBannerText( void ) const;

    /*
     *  The clip harvest: the page Templates beside the clip library in the Clips panel
     */

    /** Shows the page Library (false) or Templates (true) of the clip library side; the templates are read when first shown */
    bool ShowLibraryPage( bool templates );
    bool IsTemplatesPageShown( void ) const;

    /** The rig templates and candidates of the service the workbench works with */
    CRigTemplateHarvest& GetHarvest( void );
    CRigTemplatesForm* GetTemplatesForm( void ) const;

    /**
     *  Plays the selected candidate on the representative model of its template: the model is opened when another is shown and
     *  the clip plays once it is there (retargeted when it is in role space). The files are those of the store, read through
     *  the VFS of this process: a remote service needs its files mounted (the remote VFS root)
     */
    bool PreviewCandidate( CORE::CString& problem );

    /** A decision on the selected candidate (CRigTemplateHarvest::Decide()); an accepted clip joins the clip library */
    bool DecideCandidate( const CORE::CString& action, const CORE::CString::StringVector& tags, Int32 source, Float32 mappingThreshold, CORE::CString& message );

    /** The clip that a preview waits to play (its model is being opened); empty when none waits */
    const CORE::CString& GetPendingPreview( void ) const;

    /*
     *  The widgets, for the tests and the lint
     */

    GUI::CWidget* GetViewHost( void ) const;
    GUI::CWidget* GetTimelineHost( void ) const;
    GUI::CFoldablePanel* GetClipsPanel( void ) const;
    GUI::CFoldablePanel* GetRightPanel( void ) const;
    GUI::CWidget* GetSourcesList( void ) const;
    GUI::CWidget* GetLibraryHost( void ) const;
    GUI::CWidget* GetLibraryTabs( void ) const;
    GUI::CWidget* GetTemplatesHost( void ) const;
    GUI::CWidget* GetTabHost( ETab tab ) const;
    GUI::CWidget* GetToolbar( void ) const;
    GUI::CWidget* GetToolbarButton( const CORE::CString& actionId ) const;
    GUI::CWidget* GetBanner( void ) const;
    GUI::CWidget* GetEmptyState( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CAnimatorWorkspace > TEventCallback;

    /** A widget of the shell shown in a host of the mode, and where it goes back to */
    class SBorrowed
    {
        public:

        GUI::CWidget* widget;
        GUI::CWidget* home;
        bool wasVisible;
        CORE::CString position;
        CORE::CString size;
    
        SBorrowed( void ) : widget( GUCEF_NULL ), home( GUCEF_NULL ), wasVisible( false ), position(), size() {}
    };
    typedef GUCEF::vector< SBorrowed > TBorrowedVector;

    /** A button of the tool bar or a page, and its widths */
    struct SButton
    {
        CORE::CString actionId;
        GUI::CWidget* widget;
        CORE::CString text;
        CORE::CString shortText;
        Int32 width;
        Int32 shortWidth;
        Int32 group;                /**< 0 the posing aids (left), 1 the keys, 2 the document actions (right), -1 a button of a page */
    };
    typedef GUCEF::vector< SButton > TButtonVector;

    GUI::CWidget* AddToolbarButton( GUI::CGUIContext& context, const CORE::CString& actionId, const CORE::CString& text, const CORE::CString& shortText,
                                    const CORE::CString& tooltip, Int32 width, Int32 shortWidth, Int32 group );
    GUI::CWidget* AddPageButton( GUI::CGUIContext& context, GUI::CWidget* page, const CORE::CString& name, const CORE::CString& actionId, const CORE::CString& text,
                                 const CORE::CString& tooltip, const CORE::CString& position, const CORE::CString& size );
    void Borrow( GUI::CWidget* widget, GUI::CWidget* host );
    void Adjust( GUI::CWidget* widget, const CORE::CString& position, const CORE::CString& size, bool visible );
    void GiveBack( void );
    void UpdateTimelineRoom( void );
    void OpenTimeline( void );
    void PlaceToolbar( void );
    void UpdateToolbar( void );
    void UpdateSources( void );
    void UpdateStates( void );
    void UpdateSelectedTracks( void );
    void UpdateCamera( void );
    void FrameMotion( void );
    void KeepCamera( void );
    bool HasSkeleton( void ) const;
    bool IsModelShown( void ) const;
    bool SwitchToRigging( bool mapping );

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourceClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTrackFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLeaveDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTemplatesFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnHarvestChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLibraryTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void UpdateHarvest( void );
    void FitLibraryPage( bool templates );

    CAnimatorWorkspace( void );
    CAnimatorWorkspace( const CAnimatorWorkspace& src );
    CAnimatorWorkspace& operator=( const CAnimatorWorkspace& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CMessageBoxForm* m_leaveDialog;
    UInt32 m_libraryColumnsHidden;                  /**< the columns of the clip library the mode hid (bits of NarrowLibraryHiddenColumns) */
    GUI::CSplitter* m_split;
    GUI::CFoldablePanel* m_clips;
    GUI::CSplitter* m_clipsSplit;
    GUI::CWidget* m_sourcesPane;
    GUI::CWidget* m_sources;
    GUI::CWidget* m_sourcesNote;
    GUI::CWidget* m_libraryPane;
    GUI::CWidget* m_libraryNote;
    GUI::CWidget* m_libraryHost;
    GUI::CWidget* m_libraryTabs;                    /**< Library | Templates */
    GUI::CWidget* m_libraryPages[ 2 ];
    GUI::CWidget* m_templatesHost;
    CRigTemplatesForm* m_templatesForm;
    CRigTemplateHarvest m_harvest;
    bool m_templatesRead;                           /**< the templates were asked for once */
    Int32 m_sourcesExtent;                          /**< the height of the model's sources before the page Templates made it small; -1 while it did not */
    CORE::CString m_previewModel;                   /**< the model a preview waits for, and its clip */
    CORE::CString m_previewClip;
    GUI::CSplitter* m_inner;
    GUI::CWidget* m_centre;
    GUI::CWidget* m_toolbar;
    GUI::CSplitter* m_viewSplit;
    GUI::CWidget* m_viewArea;
    GUI::CWidget* m_viewHost;
    GUI::CWidget* m_banner;
    GUI::CWidget* m_bannerText;
    GUI::CWidget* m_bannerButton;
    GUI::CWidget* m_emptyState;
    GUI::CWidget* m_timelineHost;
    GUI::CFoldablePanel* m_right;
    GUI::CWidget* m_tabs;
    GUI::CWidget* m_tabHosts[ TAB_COUNT ];
    GUI::CWidget* m_rigSummary;
    TButtonVector m_buttons;
    TBorrowedVector m_borrowed;
    TBorrowedVector m_adjusted;                     /**< widgets of the docked forms placed or hidden for the mode (their home is unused) */
    Int32 m_compactHeight;                          /**< the height of the split the time line was made compact for; -1 while it is not */
    Int32 m_openHeight;                             /**< the height of the split the time line with key tracks was last seen at */
    Int32 m_timelinePixels;                         /**< the height of the time line with key tracks, kept when the window changes size */
    CORE::CString::StringVector m_shownSources;     /**< the names of the sources the Clips panel shows */
    CORE::CString::StringVector m_shownSelection;   /**< the joints the Selected filter of the key tracks was made for */
    UInt32 m_shownTrackCount;
    CORE::CString m_lastBadge;
    CORE::CString m_lastBanner;
    CORE::CString m_lastSummary;
    CORE::CString m_cameraFor;                      /**< the asset the camera of the mode was put in place for */
    CORE::CString m_trackFilterText;
    GUI::CTimelineForm::ETrackFilter m_trackFilter;
    bool m_timelineClipList;                        /**< the options of the time line before the mode, given back on leave */
    bool m_timelineFilterShown;
    UInt32 m_timelineMaxRows;
    Int32 m_toolbarWidth;
    ETab m_tab;
    bool m_active;
    bool m_syncing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */
