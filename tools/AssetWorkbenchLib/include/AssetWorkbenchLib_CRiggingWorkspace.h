/*
 *  AssetWorkbenchLib: the Rigging mode of the workbench: the skeleton and the skin of a model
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

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H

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

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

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

/**
 *  The Rigging mode: make and fix the skeleton and its skin of a model: joints, bones, chains,
 *  weights and the rig mapping; then apply and cook.
 *
 *  Left: the bones, the joint tree of the shell (the scene browser on its root Skeleton) with the selection shared with the view;
 *  a model without a skeleton shows "No skeleton" with Add root bone and Add chain. Centre: the tool bar of the mode (the edit mode
 *  Bind or Pose test as a two-state control, the tools Select, Add bone, Add chain, Insert, Paint, the view aids X-ray and Names,
 *  and the document actions Undo, Redo, Save, Cook), the shared 3D view, and one status line (the state of the joint edit, the
 *  changes, the document, the instruction of the tool). Right, tabbed: Joint (the inspector with the joint and the rig edit),
 *  Tool (the bone actions and the chain options of Add chain, docked), Weights (paint, automatic weights, the heat map, the brush
 *  settings with the deform test strip, the legend), Mapping (the rig mapping form, roles grouped by profile). Choosing a tool
 *  shows its tab (Add chain: Tool, Paint: Weights) and Joint again when the tool ends.
 *
 *  The rig edit session is the shell's: it outlives a switch of the mode (rig edits are not asked about on a switch, only when
 *  the asset changes, by the shell). Entering the mode starts the joint edit in the edit mode the mode had (Bind at first) on a
 *  model with a skeleton; leaving ends the tool and the weight painting that run, and keeps the session.
 *
 *  Keys of the mode: Ctrl+Z, Ctrl+Y, Ctrl+S undo, redo and save the rig (the document actions of the shell go to the active
 *  mode), F2 renames the selected bone, Ctrl+Shift+K applies and cooks.
 *
 *  Camera: adopt on handoff, then its own. A handoff (argument "handoff") keeps the
 *  camera of the mode it came from; otherwise the camera the mode kept for the asset comes back, and the camera shown is kept when
 *  it kept none.
 *
 *  Widgets (below the root "rigging.Root"): rigging.Split (the bones | the rest), rigging.Bones (foldable, left), rigging.Inner
 *  (the centre | the right panel), rigging.Centre with rigging.Toolbar, rigging.ViewHost and rigging.Status, rigging.Right
 *  (foldable, right) with the tabs rigging.Tabs.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRiggingWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "rigging" */

    /** The id of the toggle set of the 3D view */
    static const CORE::CString ToggleSet;           /**< "rigging" */

    /** The actions of the mode (its tool bar, its keys, its menu, the console) */
    static const CORE::CString ActionBind;          /**< "rigging.bind": joint edit of the rest pose (rig edits) */
    static const CORE::CString ActionPose;          /**< "rigging.pose": joint edit as a test pose (nothing is saved) */
    static const CORE::CString ActionSelect;        /**< "rigging.select": no tool, a click selects joints */
    static const CORE::CString ActionAddBone;       /**< "rigging.addbone" */
    static const CORE::CString ActionAddChain;      /**< "rigging.addchain" */
    static const CORE::CString ActionInsert;        /**< "rigging.insert": splits the selected bone */
    static const CORE::CString ActionPaint;         /**< "rigging.paint": weight painting on or off */
    static const CORE::CString ActionXRay;          /**< "rigging.xray": the skeleton through the model, on or off */
    static const CORE::CString ActionNames;         /**< "rigging.names": the names of the joints: none, selected, all */
    static const CORE::CString ActionDelete;        /**< "rigging.delete" */
    static const CORE::CString ActionRename;        /**< "rigging.rename" (F2) */
    static const CORE::CString ActionReparent;      /**< "rigging.reparent" */
    static const CORE::CString ActionMirror;        /**< "rigging.mirror" */
    static const CORE::CString ActionAutoWeights;   /**< "rigging.autoweights" */
    static const CORE::CString ActionHeatMap;       /**< "rigging.heatmap" */
    static const CORE::CString ActionChildren;      /**< "rigging.children": the children of a moved joint follow or keep their place */
    static const CORE::CString ActionResetPose;     /**< "rigging.resetpose" */
    static const CORE::CString ActionCook;          /**< "rigging.cook": apply and cook (Ctrl+Shift+K) */
    static const CORE::CString ActionExport;        /**< "rigging.export": export a rigged glTF */
    static const CORE::CString ActionNoSkeletonBone;/**< "rigging.rootbone": Add root bone of the empty state of the bones */

    /** The tabs of the right panel */
    enum ETab
    {
        TAB_JOINT = 0   ,
        TAB_TOOL        ,
        TAB_WEIGHTS     ,
        TAB_MAPPING     ,
        TAB_COUNT
    };

    /** The tools of the tool bar; Insert is an action, not a tool that stays */
    enum ETool
    {
        TOOL_SELECT = 0 ,
        TOOL_ADDBONE    ,
        TOOL_ADDCHAIN   ,
        TOOL_PAINT      ,
        TOOL_COUNT
    };

    enum EDefaults
    {
        ToolbarHeight = 30  ,
        StatusHeight = 26
    };

    static const char* GetTabName( ETab tab );
    static bool ParseTab( const CORE::CString& name, ETab& tab );
    static const char* GetToolName( ETool tool );
    static bool ParseTool( const CORE::CString& name, ETool& tool );

    explicit CRiggingWorkspace( CWorkbenchShell& shell );

    virtual ~CRiggingWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "*" while the rig edits are not saved */
    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    /** The bones and the right panel per resolution class (compact 240 and 340, standard 300 and 380, wide 340 and 440 pixels) */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The tab of the right panel ("joint", "tool", "weights", "mapping") */
    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RestoreLocation( const CORE::CString& location ) GUCEF_VIRTUAL_OVERRIDE;

    /** Borrows the bone tree, the inspector, the chain options, the weight paint panel and the mapping form; the view to the centre */
    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    /** Ends the tool and the weight painting that run, keeps the camera, gives every form back; the rig edit session stays */
    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The actions of the mode and the document actions of the shell (CWorkbenchShell::ActionDocumentUndo, ...) */
    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetMenuTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The tab and the edit mode */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Every pulse of the application: the joint edit that waits for the model, the tab of the tool, the tool bar and the status line */
    void Update( void );

    /** Shows a tab of the right panel (Mapping opens the mapping of the model); false when the mode is not built */
    bool ShowTab( ETab tab );
    ETab GetTab( void ) const;

    /** Starts a tool (Select ends the tool that runs); false with the reason in the report of the shell */
    bool StartTool( ETool tool );
    ETool GetActiveTool( void ) const;

    /** Joint edit in Bind or Pose test (starts the session when none runs); false when the model cannot be edited */
    bool SetEditMode( CRigEditSession::EMode mode );
    CRigEditSession::EMode GetEditMode( void ) const;

    /** What the status line says */
    CORE::CString GetStatusText( void ) const;

    /*
     *  The widgets, for the tests and the lint
     */

    GUI::CWidget* GetViewHost( void ) const;
    GUI::CFoldablePanel* GetBonesPanel( void ) const;
    GUI::CFoldablePanel* GetRightPanel( void ) const;
    GUI::CWidget* GetTabHost( ETab tab ) const;
    GUI::CWidget* GetToolbar( void ) const;
    GUI::CWidget* GetToolbarButton( const CORE::CString& actionId ) const;
    GUI::CWidget* GetEditModeControl( void ) const;
    GUI::CWidget* GetStatusLine( void ) const;
    GUI::CWidget* GetEmptyState( void ) const;
    GUI::CWidget* GetNoSkeletonState( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CRiggingWorkspace > TEventCallback;

    /** A widget of the shell shown in a host of the mode, and where it goes back to */
    class SBorrowed
    {
        public:

        GUI::CWidget* widget;
        GUI::CWidget* home;
        bool wasVisible;
        bool keepVisibility;        /**< its owner decides whether it is shown (the chain options, the paint panel, the legend) */
        CORE::CString position;
        CORE::CString size;
    
        SBorrowed( void ) : widget( GUCEF_NULL ), home( GUCEF_NULL ), wasVisible( false ), keepVisibility( false ), position(), size() {}
    };
    typedef GUCEF::vector< SBorrowed > TBorrowedVector;

    /** A button of the tool bar and its widths */
    class SToolbarButton
    {
        public:

        CORE::CString actionId;
        GUI::CWidget* widget;
        CORE::CString text;
        CORE::CString shortText;
        Int32 width;
        Int32 shortWidth;
        Int32 group;                /**< 0 the tools (left), 1 the view aids (dropped first), 2 the document actions (right) */
    
        SToolbarButton( void ) : actionId(), widget( GUCEF_NULL ), text(), shortText(), width( 0 ), shortWidth( 0 ), group( 0 ) {}
    };
    typedef GUCEF::vector< SToolbarButton > TToolbarButtonVector;

    GUI::CWidget* AddToolbarButton( GUI::CGUIContext& context, const CORE::CString& actionId, const CORE::CString& text, const CORE::CString& shortText,
                                    const CORE::CString& tooltip, Int32 width, Int32 shortWidth, Int32 group );
    GUI::CWidget* AddPageButton( GUI::CGUIContext& context, GUI::CWidget* page, const CORE::CString& actionId, const CORE::CString& text,
                                 const CORE::CString& tooltip, UInt32 column, UInt32 columns, Int32 y );
    CORE::CString PageNameOf( const GUI::CWidget* page ) const;
    void Borrow( GUI::CWidget* widget, GUI::CWidget* host, bool keepVisibility );
    void GiveBack( void );
    void PlaceToolbar( void );
    void UpdateToolbar( void );
    void UpdateTabOfTool( void );
    void UpdateStates( void );
    void TryStartJointEdit( void );
    void ShowSkeletonTree( void );
    void KeepCamera( void );
    bool HasSkeleton( void ) const;
    bool IsModelShown( void ) const;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnEditModeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CRiggingWorkspace( void );
    CRiggingWorkspace( const CRiggingWorkspace& src );
    CRiggingWorkspace& operator=( const CRiggingWorkspace& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CSplitter* m_split;
    GUI::CFoldablePanel* m_bones;
    GUI::CSplitter* m_inner;
    GUI::CWidget* m_centre;
    GUI::CWidget* m_toolbar;
    GUI::CWidget* m_editMode;
    GUI::CWidget* m_viewHost;
    GUI::CWidget* m_emptyState;
    GUI::CWidget* m_status;
    GUI::CFoldablePanel* m_right;
    GUI::CWidget* m_tabs;
    GUI::CWidget* m_tabHosts[ TAB_COUNT ];
    GUI::CWidget* m_treeHost;
    GUI::CWidget* m_noSkeleton;
    GUI::CWidget* m_jointHost;
    GUI::CWidget* m_toolInfo;
    GUI::CWidget* m_chainHost;
    GUI::CWidget* m_weightsInfo;
    GUI::CWidget* m_weightsHost;
    GUI::CWidget* m_legendHost;
    GUI::CWidget* m_mappingHost;
    TToolbarButtonVector m_toolbarButtons;
    TBorrowedVector m_borrowed;
    CORE::CString m_treeRootBefore;
    CORE::CString m_treeFolderBefore;
    CORE::CString m_lastBadge;
    CORE::CString m_lastStatus;
    CORE::CString m_startTriedFor;          /**< the asset the joint edit was started for on entry, once */
    Int32 m_toolbarWidth;
    ETab m_tab;
    ETool m_lastTool;
    bool m_tabByTool;                       /**< the tab was shown because a tool started: it goes back to Joint when the tool ends */
    CRigEditSession::EMode m_editModeWanted;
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

#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */
