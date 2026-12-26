/*
 *  AssetWorkbenchLib: the view of the pack designer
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

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTFORM_H
#define ASSETWORKBENCHLIB_CPACKPROJECTFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#include "AssetWorkbenchLib_CPackPageForm.h"
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

#ifndef GUCEF_GUI_CITABLEVIEWMODEL_H
#include "gucefGUI_CITableViewModel.h"
#define GUCEF_GUI_CITABLEVIEWMODEL_H
#endif /* GUCEF_GUI_CITABLEVIEWMODEL_H ? */

#ifndef GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H
#include "gucefGUI_CIGridContextMenuProvider.h"
#define GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H
#endif /* GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H ? */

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
namespace GUI { class CCombobox; class CDiagramForm; class CFoldablePanel; class CGridView; class CListbox; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackBuildPanelForm;
class CPackConfigurationForm;
class CPackFlowDiagram;
class CPackItemInspectorForm;
class CPackItemTableModel;
class CPackSavedTrayForm;
class CPackTargetsForm;
class CPackTreeModel;
/*-------------------------------------------------------------------------*/

/**
 *  The view of the pack designer: the project with its packs, targets and saved assets, its items as a table, as the tree of the
 *  packs or as the workflow of one item, what is selected, and the build. The pack, the variant, the filter and the selection are
 *  the same in every view. What needs the workbench (a dialog for a file, another workspace) is asked with ActionRequestedEvent.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackProjectForm : public CPackPageForm                  ,
                                                      public CIPackPageHost                 ,
                                                      public GUI::CIGridContextMenuProvider
{
    public:

    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString: an action of CPackWorkspace that the workbench does; GetRequestedArgument() has its argument */
    static const CORE::CEvent ViewChangedEvent;         /**< the view, the pack, the variant or the selection changed */

    static void RegisterEvents( void );

    enum EView
    {
        VIEW_TABLE = 0  ,
        VIEW_TREE       ,
        VIEW_FLOW       ,
        VIEW_COUNT
    };
    enum EPage
    {
        PAGE_ITEMS = 0      ,
        PAGE_CONFIGURATION  ,
        PAGE_TARGETS        ,
        PAGE_COUNT
    };

    CPackProjectForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackProjectForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Once for a frame: shows what changed since; does nothing otherwise */
    void Update( void );

    /** How often Update() had something to show, for a check that nothing is done while nothing changes */
    UInt32 GetRefreshCount( void ) const;

    void ShowView( EView view );
    EView GetView( void ) const;
    static const char* ViewToString( EView view );
    static bool StringToView( const CORE::CString& text, EView& view );
    void ShowPage( EPage page );
    EPage GetPage( void ) const;

    /** Words, and a status of an item or empty for all of them */
    void SetFilter( const CORE::CString& text, const CORE::CString& status );
    const CORE::CString& GetFilterText( void ) const;
    const CORE::CString& GetFilterStatus( void ) const;

    /** Shows the differences between the tree and a pack that was built */
    bool CompareWithPack( const CORE::CString& packVfsPath, CORE::CString& reason );

    const CORE::CString& GetRequestedArgument( void ) const;

    CPackItemTableModel* GetTable( void ) const;
    CPackTreeModel* GetTree( void ) const;
    CPackFlowDiagram* GetFlow( void ) const;
    CPackTargetsForm* GetTargetsForm( void ) const;
    CPackConfigurationForm* GetConfigurationForm( void ) const;
    CPackBuildPanelForm* GetBuildPanel( void ) const;
    CPackSavedTrayForm* GetTrayForm( void ) const;
    CPackItemInspectorForm* GetInspector( void ) const;
    GUI::CGridView* GetTableGrid( void ) const;
    GUI::CGridView* GetTreeGrid( void ) const;

    virtual bool RunPackAction( const CORE::CString& actionId, const CORE::CString& argument = CORE::CString::Empty ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsPackActionEnabled( const CORE::CString& actionId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SelectItem( const CORE::CString& itemId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SelectPack( const CORE::CString& packId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SelectVariant( const CORE::CString& variant ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetShownItem( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetShownPack( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetShownVariant( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetShownStep( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetShownSavedAsset( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetContextMenuItems( const GUI::CGridView& grid, Int32 row, Int32 column, GUI::TContextMenuItemVector& items ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnContextMenuItem( GUI::CGridView& grid, Int32 row, Int32 column, const CORE::CString& itemId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackProjectForm > TEventCallback;

    enum EChange
    {
        CHANGE_PROJECT = 1  ,
        CHANGE_PLAN = 2     ,
        CHANGE_BUILD = 4    ,
        CHANGE_TRAY = 8     ,
        CHANGE_VIEW = 16
    };

    CPackProjectForm( const CPackProjectForm& src );              /**< not implemented */
    CPackProjectForm& operator=( const CPackProjectForm& src );   /**< not implemented */

    bool BuildHeader( void );
    bool BuildLeft( GUI::CWidget* parent );
    bool BuildItems( GUI::CWidget* parent );
    void RefreshChanged( UInt32 changes );
    void ShowHeader( void );
    void ShowLists( void );
    void ShowTree( void );
    void ShowFlow( void );
    void ShowCounts( void );
    void ShowVisibility( void );
    void RevealSelection( void );
    void RequestAction( const CORE::CString& actionId, const CORE::CString& argument );
    bool EditItem( const char* action, CORE::CString& message );
    bool AddItem( void );
    bool AddPack( void );
    bool RunStep( void );
    void Tell( bool success, const CORE::CString& message );
    void NotifyViewChanged( void );

    void OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnComboChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnListClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCursorChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFlowEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    GUI::CWidget* m_header;
    GUI::CWidget* m_body;
    GUI::CWidget* m_welcome;
    GUI::CWidget* m_welcomeTray;
    GUI::CWidget* m_title;
    GUI::CWidget* m_status;
    GUI::CWidget* m_count;
    GUI::CWidget* m_filterBox;
    GUI::CCombobox* m_statusBox;
    GUI::CCombobox* m_packBox;
    GUI::CCombobox* m_variantBox;
    GUI::CListbox* m_packList;
    GUI::CListbox* m_targetList;
    GUI::CGridView* m_tableGrid;
    GUI::CGridView* m_treeGrid;
    GUI::CWidget* m_flowHost;
    GUI::CWidget* m_flowHint;
    GUI::CWidget* m_pages[ PAGE_COUNT ];
    GUI::CWidget* m_views[ VIEW_COUNT ];
    GUI::CWidget* m_tools[ VIEW_COUNT ];
    static const UInt32 TabCount = (UInt32) VIEW_COUNT + (UInt32) PAGE_COUNT - 1;
    GUI::CWidget* m_tabs[ TabCount ];       /**< the views, then the other pages: what is shown has another colour */
    CORE::CString m_tabColour;              /**< of the ones that are not shown */
    GUI::CFoldablePanel* m_buildFold;
    CPackItemTableModel* m_table;       /**< the grid has it */
    GUI::TTableViewModelPtr m_tablePtr;
    CPackTreeModel* m_tree;             /**< the grid has it */
    GUI::TTableViewModelPtr m_treePtr;
    CPackFlowDiagram* m_flow;
    GUI::CDiagramForm* m_flowForm;
    CPackItemInspectorForm* m_inspector;
    CPackSavedTrayForm* m_tray;
    CPackTargetsForm* m_targets;
    CPackConfigurationForm* m_configuration;
    CPackBuildPanelForm* m_build;
    CORE::CString::StringVector m_packIds;      /**< of the lists; the first one of the combobox is all of them */
    CORE::CString::StringVector m_variantNames;
    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_itemId;
    CORE::CString m_filterText;
    CORE::CString m_filterStatus;
    CORE::CString m_argument;
    EView m_view;
    EPage m_page;
    UInt32 m_changes;
    UInt32 m_refreshCount;
    bool m_isShowing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKPROJECTFORM_H ? */
