/*
 *  AssetWorkbenchLib: the workspace of the pack designer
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

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWORKSPACE_H
#include "gucefGUI_CWorkspace.h"
#define GUCEF_GUI_CWORKSPACE_H
#endif /* GUCEF_GUI_CWORKSPACE_H ? */

#ifndef GUCEF_GUI_CCONTEXTMENUITEM_H
#include "gucefGUI_CContextMenuItem.h"
#define GUCEF_GUI_CCONTEXTMENUITEM_H
#endif /* GUCEF_GUI_CCONTEXTMENUITEM_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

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
namespace GUI { class CFileSystemDialogForm; class CGUIContext; class CMessageBoxForm; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackItemPickerForm;
class CPackLinkBar;
class CPackProjectForm;
class CPackProjectSession;
class CWorkbenchShell;

/*-------------------------------------------------------------------------*/

/**
 *  The pack designer: the view of the open project (CPackProjectForm) and what it needs of the workbench: the dialogs for files, the
 *  Catalog to find a source in, the bar that keeps the item a source is looked for in every other workspace, and the actions on the
 *  asset another workspace shows. It needs nothing of the 3D stage.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackWorkspace : public GUI::CWorkspace  ,
                                                    public CIPackPageHost
{
    public:

    static const CORE::CString WorkspaceId;
    static const CORE::CString ActionNew;
    static const CORE::CString ActionOpen;
    static const CORE::CString ActionSave;
    static const CORE::CString ActionImportTable;
    static const CORE::CString ActionExportTable;
    static const CORE::CString ActionViewTable;
    static const CORE::CString ActionViewTree;
    static const CORE::CString ActionViewFlow;
    static const CORE::CString ActionFindSource;
    static const CORE::CString ActionBuild;
    static const CORE::CString ActionUndo;
    static const CORE::CString ActionRedo;
    static const CORE::CString ActionClose;
    static const CORE::CString ActionViewItems;
    static const CORE::CString ActionViewConfiguration;
    static const CORE::CString ActionViewTargets;
    static const CORE::CString ActionShowItem;
    static const CORE::CString ActionGoToSource;
    static const CORE::CString ActionNextOpen;
    static const CORE::CString ActionPreviousOpen;
    static const CORE::CString ActionStopLooking;
    static const CORE::CString ActionLinkShown;
    static const CORE::CString ActionAddItem;
    static const CORE::CString ActionRemoveItem;
    static const CORE::CString ActionUnlink;
    static const CORE::CString ActionAcceptChange;
    static const CORE::CString ActionStartBuild;
    static const CORE::CString ActionCancelBuild;
    static const CORE::CString ActionPublish;
    static const CORE::CString ActionRestorePublished;
    static const CORE::CString ActionReplan;
    static const CORE::CString ActionCopyScript;
    static const CORE::CString ActionSavePicture;
    static const CORE::CString ActionComparePack;
    static const CORE::CString ActionEndComparison;
    static const CORE::CString ActionRunStep;
    static const CORE::CString ActionOpenResult;
    static const CORE::CString ActionInspectSurface;    /**< the source of the item beside its converted model */
    static const CORE::CString ActionPartImportance;    /**< the same with the importance of the parts, which can be set there */
    static const CORE::CString ActionAddNote;
    static const CORE::CString ActionArrange;
    static const CORE::CString ActionFit;
    static const CORE::CString ActionAddPack;
    static const CORE::CString ActionRemovePack;
    static const CORE::CString ActionLinkSaved;
    static const CORE::CString ActionAddSaved;
    static const CORE::CString ActionRemoveSaved;
    static const CORE::CString ActionTakeOver;
    static const CORE::CString ActionFilter;
    static const CORE::CString ActionInProject;

    /** The prefix of all actions of the pack designer, and what can be done with the asset that any workspace shows */
    static const CORE::CString ActionPrefix;
    static const CORE::CString ActionAssetLink;     /**< links the asset that is shown to the item a source is looked for */
    static const CORE::CString ActionAssetLinkTo;   /**< asks to which item */
    static const CORE::CString ActionAssetAdd;      /**< makes an item of it */
    static const CORE::CString ActionAssetSave;     /**< puts it in the tray */

    enum EDialog
    {
        DIALOG_NEW = 0  ,
        DIALOG_OPEN     ,
        DIALOG_IMPORT   ,
        DIALOG_EXPORT   ,
        DIALOG_COMPARE  ,
        DIALOG_COUNT
    };

    CPackWorkspace( CWorkbenchShell& shell, CPackProjectSession& session );
    virtual ~CPackWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;
    /** "*" while the project has changes that are not saved */
    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** 'argument': the VFS path of a project to open, or "item:<id>" */
    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool RestoreLocation( const CORE::CString& location ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The project that is open, the view, and the assets that were saved without a project */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Every pulse of the application; does nothing while nothing changes */
    void Update( void );

    /** Lets go of the forms, while the user interface is still there */
    void Shutdown( void );

    /** The bar that every other workspace shows while a source is looked for */
    bool BuildLinkBar( GUI::CGUIContext& context, GUI::CWidget& host );
    /** Whether there is something to show in the bar */
    bool IsLinkBarWanted( void ) const;

    /** What the menu of an asset has in every workspace; 'isFile' false for a folder */
    void GetAssetActions( bool isFile, GUI::TContextMenuItemVector& items ) const;
    /** Does one of them with an asset by its VFS path; an empty path is the asset that is shown */
    bool RunAssetAction( const CORE::CString& actionId, const CORE::CString& vfsPath );

    /** Whether the browser lists only the assets the project has */
    void SetOnlyInProject( bool isOnly );
    bool IsOnlyInProject( void ) const;

    bool OpenProject( const CORE::CString& path, bool isDiskPath );
    bool CreateProject( const CORE::CString& diskPath );
    bool SaveProject( void );
    bool ImportTable( const CORE::CString& diskPath );
    bool ExportTable( const CORE::CString& diskPath );
    bool ComparePack( const CORE::CString& diskPath );

    /** Asks whether the changes are to be saved before the workbench ends; false when nothing has to be asked */
    bool AskToSave( bool isQuitting );

    /** NULL until the workspace is built */
    CPackProjectForm* GetForm( void ) const;
    CPackLinkBar* GetLinkBar( void ) const;
    /** NULL until it is used first */
    CPackItemPickerForm* GetItemPicker( void ) const;
    GUI::CFileSystemDialogForm* GetDialog( EDialog dialog ) const;
    GUI::CMessageBoxForm* GetSaveQuestion( void ) const;

    /** The question whether files in the asset store are replaced, by those that differ or by the previous generation; NULL before it was asked */
    GUI::CMessageBoxForm* GetPublishQuestion( void ) const;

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

    private:

    typedef CORE::CTEventHandlerFunctor< CPackWorkspace > TEventCallback;

    CPackWorkspace( const CPackWorkspace& src );              /**< not implemented */
    CPackWorkspace& operator=( const CPackWorkspace& src );   /**< not implemented */

    bool ShowDialog( EDialog dialog );
    bool RunWorkbenchAction( const CORE::CString& actionId, const CORE::CString& argument );
    bool AskFirst( const CORE::CString& pendingAction );
    void AskToReplacePublished( void );
    bool AskToRestorePublished( void );
    bool MakePublishQuestion( void );
    bool ShowItemPicker( const CORE::CString& vfsPath );
    void FindSource( void );
    void Report( const CORE::CString& title, const CORE::CString& details );
    void ReportProblems( const CORE::CString& title, const CORE::CString& details );
    void ApplyLoadedState( void );
    void UpdateBadge( void );

    /** Opens a source or a result of the project in the catalog. The mounter gets to know its folder: 'resultFolder', or the one of the project it is in */
    bool ShowFileInCatalog( const CORE::CString& vfsPath, const CORE::CString& resultFolder );
    /** The mounter lets go of the folders that nothing is shown of and that the open project does not use; of all without 'keepsUsed' */
    void ReleaseShownFolders( bool keepsUsed );
    void OnActionRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDialogAccepted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSaveQuestionClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPublishQuestionClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchShell* m_shell;
    CPackProjectSession* m_session;
    GUI::CGUIContext* m_context;
    CPackProjectForm* m_form;
    CPackLinkBar* m_linkBar;
    CPackItemPickerForm* m_picker;
    GUI::CFileSystemDialogForm* m_dialogs[ DIALOG_COUNT ];
    GUI::CMessageBoxForm* m_saveQuestion;
    GUI::CMessageBoxForm* m_publishQuestion;
    bool m_isRestoreQuestion;               /**< what m_publishQuestion asks: the previous generation back, or the files that differ */
    CORE::CString m_pendingAction;          /**< what goes on when the question about the changes is answered */
    CORE::CString m_lastBadge;
    CORE::CString m_loadedProject;          /**< of the last session; it is opened when the workspace is first entered */
    CORE::CString m_loadedView;
    CORE::CString m_loadedPack;
    CORE::CString m_loadedVariant;
    CORE::CString m_loadedItem;
    CORE::CString m_exportPath;
    UInt32 m_exportId;                      /**< the operation that makes the table, 0 for none */
    UInt64 m_messageTick;                   /**< when the bar got its message, 0 for none */
    bool m_importAfterCreate;
    bool m_onlyInProject;
    bool m_active;
    CORE::CString::StringVector m_shownFolders;     /**< the folders of the project that the mounter lists for the 3D view */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */
