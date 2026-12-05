/*
 *  AssetWorkbenchLib: the Asset Catalog mode of the workbench: find an asset, see it, understand it, hand it to another mode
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

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H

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

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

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
 *  The Asset Catalog mode: find an asset, see it, understand it and decide what to do with it.
 *
 *  Grid state: the content browser (the open strip, the path, the folders and the tiles) in the centre; at the right the preview
 *  (the shared 3D view, small, on the selected asset), the handoff buttons and the inspector. A click selects an asset and the
 *  preview and the inspector follow it; a double click (or Enter) on a model, scene, texture, material or effect opens the viewer
 *  state, in the Catalog; a double click on a folder or pack goes into it.
 *
 *  Viewer state: Back (to the grid with the same folder and selection), the title of the asset and the pages 3D, Image, UV and
 *  Scene in the centre with the shared 3D view large; the page Scene has the node tree of a scene (the scene browser of the
 *  shell), whose selection the inspector shows; the inspector and the handoff buttons stay at the right.
 *
 *  Handoffs (buttons, the context menu of the browser and keys): Open in Photobooth (Ctrl+P), Animator (Ctrl+Shift+A), Rigging
 *  (Ctrl+Shift+R), and Reveal (Ctrl+Shift+E: the browser goes to the folder of the current asset and selects it). Only the
 *  handoffs that apply to the kind are shown. Photobooth is a mode (CPhotoboothWorkspace); a multi-selection goes there as its
 *  queue. Animator (CAnimatorWorkspace) and Rigging (CRiggingWorkspace) are modes too: a handoff shows the mode with the asset.
 *
 *  The Catalog borrows the forms of the shell while it is active (the content browser with its open strip and path, the
 *  inspector, the image and UV views, the scene browser, the shared 3D view) and gives them back when it is left: the shell
 *  keeps one set of forms and one stage. Online store libraries are not in the Catalog: they are in Import
 *  and Conversion only.
 *
 *  Camera: the Catalog has its own camera, framed on the asset on the first entry with an asset, and kept per
 *  asset while it comes back to it (CWorkbenchStageView::KeepCamera()).
 *
 *  Widgets (below the root "catalog.Root"): catalog.Split (splitter), catalog.Centre with catalog.Grid and catalog.Viewer
 *  (catalog.ViewerBar with catalog.Back and catalog.Title, catalog.ViewerTabs with the pages), catalog.Right (foldable panel)
 *  with catalog.PreviewHost, catalog.Handoffs (the buttons) and catalog.InspectorHost.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CCatalogWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "catalog" */

    /** The actions of the Catalog (its keys, its buttons, the context menu of the browser, the console command catalog) */
    static const CORE::CString ActionGrid;          /**< "catalog.grid": back to the grid */
    static const CORE::CString ActionViewer;        /**< "catalog.viewer": the viewer on the current asset */
    static const CORE::CString ActionPhotobooth;    /**< "catalog.photobooth" */
    static const CORE::CString ActionAnimator;      /**< "catalog.animator" */
    static const CORE::CString ActionRigging;       /**< "catalog.rigging" */
    static const CORE::CString ActionReveal;        /**< "catalog.reveal" */

    /** The ids of the toggle sets of the 3D view: the preview of the grid, the viewer */
    static const CORE::CString PreviewToggleSet;    /**< "catalog.preview" */
    static const CORE::CString ViewerToggleSet;     /**< "catalog.viewer" */

    enum EState
    {
        STATE_GRID = 0  ,
        STATE_VIEWER
    };

    /** The handoffs to other modes */
    enum EHandoff
    {
        HANDOFF_PHOTOBOOTH = 0  ,
        HANDOFF_ANIMATOR        ,
        HANDOFF_RIGGING         ,

        HANDOFF_COUNT
    };

    /** The pages of the viewer state */
    enum EViewerPage
    {
        VIEWERPAGE_3D = 0   ,
        VIEWERPAGE_IMAGE    ,
        VIEWERPAGE_UV       ,
        VIEWERPAGE_SCENE    ,   /**< the node tree of a scene */

        VIEWERPAGE_COUNT
    };

    enum EDefaults
    {
        ViewerBarHeight = 30    ,   /**< the row with Back and the title of the viewer */
        HandoffRowHeight = 32   ,   /**< the row of the handoff buttons */
        PreviewMinHeight = 200      /**< the preview keeps at least this height in the grid state */
    };

    /** Whether the handoff applies to an asset of the kind: Animator and Rigging for models, Photobooth for models, scenes, materials and effects */
    static bool IsHandoffFor( EHandoff handoff, EAssetKind kind );

    /** Whether the viewer state shows an asset of the kind (a double click opens it): models, scenes, textures, pictures, materials, effects, skeletons */
    static bool IsViewerKind( EAssetKind kind );

    /**
     *  What the title of the viewer says about the source of what it shows: short enough to stand behind the name of the
     *  asset in a narrow window. A quick look says that it is not the converted output, whether Convert for Ogre helps
     *  and whether the preference for cooked output is off; any other description is kept. The tooltip of the title has
     *  the whole description
     */
    static CORE::CString GetBriefSourceDescription( const CORE::CString& description );

    /** The workspace id of the legacy window layout in the settings ("workbench") */
    static const CORE::CString LegacyWorkspaceId;

    /**
     *  Migrates the legacy window settings, once: the record of its workspace leaves the section Workspaces (an
     *  Active that names it becomes the Catalog), and its layout (the node Layout of the application, 'legacyLayout', NULL for
     *  none) becomes the layout of the Catalog when the Catalog has none of its own yet: the Browse and Review presets are the
     *  grid with the right panel open (the default layout, so no layout of the user is written), Preview or a folded inspector
     *  the right panel folded in every resolution class. True when the section changed
     */
    static bool MigrateLegacySettings( const CORE::CDataNode* legacyLayout, CORE::CDataNode& workspaces );

    explicit CCatalogWorkspace( CWorkbenchShell& shell );

    virtual ~CCatalogWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    /** The right panel per resolution class (compact 360, standard 440, wide 560 pixels) */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "grid" or "viewer:<vfs path>" */
    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RestoreLocation( const CORE::CString& location ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetMenuTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The state of the grid (viewer or grid) and the size of the tiles */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  The states
     */

    EState GetState( void ) const;

    /** The viewer on what is shown (or on 'vfsPath', which is opened first when it is something else); false when there is nothing it shows */
    bool ShowViewer( const CORE::CString& vfsPath = CORE::CString::Empty );

    /** Back to the grid, with the folder, the scroll position and the selection it had */
    bool ShowGrid( void );

    /** The page of the viewer in front (it shows in the viewer state); false for a page that is not there */
    bool ShowViewerPage( EViewerPage page );

    /** The page of the viewer in front, VIEWERPAGE_COUNT before Build() */
    EViewerPage GetViewerPage( void ) const;

    /*
     *  Handoffs and Reveal
     */

    /** Opens the asset (the selected one, else the one shown) in the mode of the handoff; false with the reason when it does not apply */
    bool Handoff( EHandoff handoff, CORE::CString& problem );

    /** The browser goes to the folder of the asset that is shown and selects it; false when nothing of the VFS is shown */
    bool Reveal( void );

    /** The asset the handoffs and the viewer are for: the single selected file of the browser, else the asset shown */
    CORE::CString GetSubjectPath( void ) const;

    /** The selected files of the browser Photobooth takes (models, scenes, materials, effects): a multi-selection is the queue of Photobooth */
    CORE::CString::StringVector GetSelectedPhotoPaths( void ) const;

    /** Whether the handoff button is shown now */
    bool IsHandoffShown( EHandoff handoff ) const;

    /*
     *  The widgets, for the tests and the lint
     */

    GUI::CSplitter* GetSplitter( void ) const;
    GUI::CFoldablePanel* GetRightPanel( void ) const;
    GUI::CWidget* GetPreviewHost( void ) const;
    GUI::CWidget* GetViewerHost( void ) const;
    GUI::CWidget* GetViewerPageHost( EViewerPage page ) const;
    GUI::CWidget* GetHandoffButton( EHandoff handoff ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CCatalogWorkspace > TEventCallback;

    /** A form of the shell the Catalog shows while it is active: where its root was, to give it back */
    struct SBorrowed
    {
        GUI::CWidget* widget;
        GUI::CWidget* home;
    };
    typedef GUCEF::vector< SBorrowed > TBorrowedVector;

    void Borrow( GUI::CWidget* widget, GUI::CWidget* host );
    void GiveBack( void );
    void ApplyState( void );
    void PlaceView( void );
    void UpdateHandoffs( void );
    void UpdateItemActions( void );
    void UpdateViewerTitle( void );
    void ShowViewerPageOfKind( EAssetKind kind );
    EAssetKind GetSubjectKind( void ) const;
    bool OpenSubject( const CORE::CString& path );
    void KeepCamera( void );
    void RestoreCamera( void );

    void OnBrowserItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserItemAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CCatalogWorkspace( void );
    CCatalogWorkspace( const CCatalogWorkspace& src );
    CCatalogWorkspace& operator=( const CCatalogWorkspace& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CSplitter* m_split;
    GUI::CWidget* m_centre;
    GUI::CWidget* m_grid;
    GUI::CWidget* m_viewer;
    GUI::CWidget* m_viewerBar;
    GUI::CWidget* m_backButton;
    GUI::CWidget* m_title;
    GUI::CWidget* m_viewerTabs;
    GUI::CWidget* m_viewerPages[ VIEWERPAGE_COUNT ];
    GUI::CFoldablePanel* m_right;
    GUI::CWidget* m_previewHost;
    GUI::CWidget* m_handoffRow;
    GUI::CWidget* m_handoffButtons[ HANDOFF_COUNT ];
    GUI::CWidget* m_openButton;
    GUI::CWidget* m_revealButton;
    GUI::CWidget* m_inspectorHost;
    TBorrowedVector m_borrowed;
    EState m_state;
    bool m_active;
    bool m_subscribed;
    CORE::CString m_viewerPath;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */
