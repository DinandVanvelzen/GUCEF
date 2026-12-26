/*
 *  AssetWorkbenchLib: the shell of the workbench: the asset tool forms of gucefGUI composed into the content browser, the views, the inspector and the report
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#include "gucefCORE_CNativeFileSystemAccess.h"
#define GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GUI_CFILEOPENDIALOGFORM_H
#include "gucefGUI_CFileOpenDialogForm.h"
#define GUCEF_GUI_CFILEOPENDIALOGFORM_H
#endif /* GUCEF_GUI_CFILEOPENDIALOGFORM_H ? */

#ifndef GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H
#include "gucefGUI_CDirectoryOpenDialogForm.h"
#define GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H
#endif /* GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#include "gucefAUTH_CWebSessionSignIn.h"
#define GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#endif /* GUCEF_AUTH_CWEBSESSIONSIGNIN_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#ifndef GUCEF_GUI_CMENUBAR_H
#include "gucefGUI_CMenuBar.h"
#define GUCEF_GUI_CMENUBAR_H
#endif /* GUCEF_GUI_CMENUBAR_H ? */

#ifndef GUCEF_GUI_CPOPUPMENU_H
#include "gucefGUI_CPopupMenu.h"
#define GUCEF_GUI_CPOPUPMENU_H
#endif /* GUCEF_GUI_CPOPUPMENU_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#include "AssetWorkbenchLib_CImportWorkspace.h"
#define ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#include "AssetWorkbenchLib_CPhotoboothWorkspace.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#include "AssetWorkbenchLib_CRiggingWorkspace.h"
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H
#include "AssetWorkbenchLib_CEffectsWorkspace.h"
#define ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#include "AssetWorkbenchLib_CWorkbenchHelp.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHELP_H ? */

#ifndef ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H
#include "AssetWorkbenchLib_CResourceViewThumbnailProvider.h"
#define ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H
#endif /* ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKINDEXJOB_H
#include "AssetWorkbenchLib_CPackIndexJob.h"
#define ASSETWORKBENCHLIB_CPACKINDEXJOB_H
#endif /* ASSETWORKBENCHLIB_CPACKINDEXJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#include "AssetWorkbenchLib_CPhotoboothMode.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#include "AssetWorkbenchLib_CRigEditOperations.h"
#define ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#include "AssetWorkbenchLib_CWorkbenchMaterials.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#include "AssetWorkbenchLib_CWorkbenchReduction.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#include "AssetWorkbenchLib_CWorkbenchSurfaceInspection.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#include "AssetWorkbenchLib_CWorkbenchWeightPaint.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H ? */

#include "AssetWorkbenchLib_CWorkbenchShell.h"
#include "gucefGUI_CSecretInput.h"
#include "AssetWorkbenchLib_CWorkbenchHandoff.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefASSETSTORE_CPackStorageLayout.h"
#include "gucefASSETSTORE_CAssetTargetTable.h"
#include "AssetWorkbenchLib_CPackPresentationJob.h"
#include "gucefASSETSTORE_CRemoteAssetShares.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CRigEditPostProcessor.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetWorkbenchLib_CPackAssetConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H
#include "AssetWorkbenchLib_CWorkbenchAssetPresenter.h"
#define ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPRIMARYSTORESEARCHMODEL_H
#include "AssetWorkbenchLib_CPrimaryStoreSearchModel.h"
#define ASSETWORKBENCHLIB_CPRIMARYSTORESEARCHMODEL_H
#endif /* ASSETWORKBENCHLIB_CPRIMARYSTORESEARCHMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H
#include "AssetWorkbenchLib_CWorkbenchChangesController.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CCHANGESPANELFORM_H
#include "AssetWorkbenchLib_CChangesPanelForm.h"
#define ASSETWORKBENCHLIB_CCHANGESPANELFORM_H
#endif /* ASSETWORKBENCHLIB_CCHANGESPANELFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H
#include "AssetWorkbenchLib_CPublishRevisionForm.h"
#define ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H
#endif /* ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETHISTORYFORM_H
#include "AssetWorkbenchLib_CAssetHistoryForm.h"
#define ASSETWORKBENCHLIB_CASSETHISTORYFORM_H
#endif /* ASSETWORKBENCHLIB_CASSETHISTORYFORM_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H
#include "AssetStoreConverterHook_CPackProjectHookOperations.h"
#define ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H
#endif /* ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#include "AssetWorkbenchLib_CPackWorkspace.h"
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H ? */

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The frame callback that gives the shell its turn at the start of every frame of the backend of its window */
class CShellFrameListener : public CIStageFrameCallback
{
    public:

    explicit CShellFrameListener( CWorkbenchShell& shell ) : m_shell( shell ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_shell.OnStageFrameStarted( (UInt32) ( secondsSinceLastFrame * 1000.0f ) );
    }

    private:

    CWorkbenchShell& m_shell;
};

namespace {

const UInt32 TimelineHeight = 120;

/** The least height the 3D view keeps when the time line asks for more: its tool bar and three lines of the panels over it */
const UInt32 MinimumViewportHeight = 240;
const UInt32 BreadcrumbHeight = 24;        /**< the row with the path of the browser, between the open strip and the browser */
const UInt32 PackNoticeWidth = 300;         /**< the room of the notice that offers to browse a pack, at the end of the row of the path */

const char* const FolderDialogKind = "folder";
const char* const ArchiveDialogKind = "archive";
const char* const FileDialogKind = "file";


const char* const ActionRigPrefix = "RigEdit:";
const char* const ActionRigUndo = "RigUndo";
const char* const ActionRigRedo = "RigRedo";
const char* const ActionRigSave = "RigSave";
const char* const ActionRigResetPose = "RigResetPose";
const char* const ActionRigCook = "RigCook";
const char* const ActionRigChildren = "RigChildren";
const char* const ActionRigAddBone = "RigAddBone";
const char* const ActionRigAddChain = "RigAddChain";
const char* const ActionRigInsertBone = "RigInsertBone";
const char* const ActionRigDeleteBone = "RigDeleteBone";
const char* const ActionRigRenameBone = "RigRenameBone";
const char* const ActionRigReparentBone = "RigReparentBone";
const char* const ActionRigMirrorBones = "RigMirrorBones";
const char* const ActionRigAutoWeights = "RigAutoWeights";
const char* const ActionRigPaint = "RigPaint";
const char* const ActionRigHeatMap = "RigHeatMap";
const char* const ActionRigExport = "RigExport";
const char* const ActionReduceMesh = "ReduceMesh";
const char* const ActionInspectSurface = "InspectSurface";

const char* const ActionShowInTargetPrefix = "ShowInTarget:";
const char* const ActionStartTargetPrefix = "StartTarget:";

const char* const ActionPackPresentation = "PackPresentation";
const char* const ActionPresentationPrefix = "Presentation:";


/** Binds a key without modifiers to an action unless an action has it already (the existing binding is the owner of the key) */
void
BindShortcut( GUI::CKeyboardShortcutMap& shortcuts, const CORE::CString& action, INPUT::KeyCode key, UInt32 modifiers )
{
    const CORE::CString owner = shortcuts.FindAction( key, modifiers );
    if ( !owner.IsNULLOrEmpty() && owner != action )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The key " << GUI::CKeyboardShortcutMap::DescribeChord( key, modifiers ) << " is the key of " << owner << " already and is not given to " << action );
        return;
    }
    shortcuts.Bind( action, key, modifiers );
}

GUI::CWidget*
MakePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* position, const char* size )
{
    GUI::CWidget* panel = context.CreateWidget( "Panel", name, parent );
    if ( GUCEF_NULL == panel )
        return GUCEF_NULL;
    panel->SetProperty( GUI::EWidgetProperty_Position, position );
    panel->SetProperty( GUI::EWidgetProperty_Size, size );
    panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return panel;
}

/** The archive glyph of the packs of the browser: a box with a lid and a strap, light so it shows on the dark theme */
IMAGE::TPixelMapPtr
MakePackGlyph( void )
{
    const UInt32 size = 16;
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 i=0; i<size*size*4; ++i )
        data[ i ] = 0;
    for ( UInt32 y=2; y<=13; ++y )
    {
        for ( UInt32 x=1; x<=14; ++x )
        {
            const bool edge = 1 == x || 14 == x || 2 == y || 13 == y;
            const bool lid = y <= 4;
            const bool strap = ( 7 == x || 8 == x ) && y >= 4 && 0 == ( y % 2 );
            UInt8* pixel = data + ( y * size + x ) * 4;
            if ( edge || strap )
            {
                pixel[ 0 ] = 232; pixel[ 1 ] = 236; pixel[ 2 ] = 244;
            }
            else
            if ( lid )
            {
                pixel[ 0 ] = 150; pixel[ 1 ] = 168; pixel[ 2 ] = 200;
            }
            else
            {
                pixel[ 0 ] = 96; pixel[ 1 ] = 112; pixel[ 2 ] = 142;
            }
            pixel[ 3 ] = 255;
        }
    }
    return pixels;
}

GUI::CWidget*
MakeTabs( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* position, const char* size, const CORE::CString& titles, UInt32 pageCount, GUI::CWidget** pages )
{
    GUI::CWidget* tabs = context.CreateWidget( "TabControl", name, parent );
    if ( GUCEF_NULL == tabs )
        return GUCEF_NULL;
    tabs->SetProperty( GUI::EWidgetProperty_Position, position );
    tabs->SetProperty( GUI::EWidgetProperty_Size, size );
    tabs->SetProperty( GUI::EWidgetProperty_Tabs, titles );
    // a title wider than its tab (a narrow window, a larger font) is shortened with "...", its tooltip the whole title
    tabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<pageCount; ++i )
        pages[ i ] = context.CreateWidget( "TabContentPane", name + "Page" + CORE::UInt32ToString( i ), tabs );
    return tabs;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchShell::ActionDrawerMessages = "Drawer:messages";
const CORE::CString CWorkbenchShell::ActionDrawerJobs = "Drawer:jobs";
const CORE::CString CWorkbenchShell::StatusCellJobs = "Jobs";
const CORE::CString CWorkbenchShell::StatusCellRemote = "Remote";
const CORE::CString CWorkbenchShell::StatusCellMessages = "Messages";
const CORE::CString CWorkbenchShell::ActionDrawerChanges = "Drawer:changes";
const CORE::CString CWorkbenchShell::ActionPublishChanges = "Changes:publish";
const CORE::CString CWorkbenchShell::StatusCellChanges = "Changes";
const CORE::CString CWorkbenchShell::StatusCellAgent = "Agent";
const CORE::CString CWorkbenchShell::ActionFoldLeft = "FoldLeftSide";
const CORE::CString CWorkbenchShell::ActionFoldRight = "FoldRightSide";
const CORE::CString CWorkbenchShell::ActionPreview = "PreviewLayout";

/** A menu item of the window: the path of an item as the menu bar has it ("File/Settings..."), and the action it does */
struct SMenuItem
{
    const char* path;
    const char* actionId;
    bool remoteOnly;        /**< only while the workbench works on a remote service */
};

/**
 *  The global menus before the task menu of the mode (File, Edit, View; Mode is made of the modes themselves) and after it (Server, Help);
 *  "-" is a line between groups
 */
const SMenuItem g_menuItemsBeforeTask[] =
{
    { "File/Open file...   Ctrl+O", "file", false },
    { "File/Open folder...   Ctrl+Shift+O", "folder", false },
    { "File/Open archive or pack...", "archive", false },
    { "File/Recent assets...", "RecentAssets", false },
    { "File/-", "", false },
    { "File/Connect to store...", "ConnectStore", false },
    { "File/Settings...   Ctrl+,", "Settings", false },
    { "File/-", "", false },
    { "File/Quit", "Quit", false },
    { "Edit/Undo   Ctrl+Z", "RigUndo", false },
    { "Edit/Redo   Ctrl+Y", "RigRedo", false },
    { "Edit/Save   Ctrl+S", "RigSave", false },
    { "Edit/-", "", false },
    { "Edit/Reduce triangles...", "ReduceMesh", false },
    { "Edit/Inspect surface...", "InspectSurface", false },
    { "Edit/-", "", false },
    { "Edit/Copy VFS path", "CopyVfsPath", false },
    { "Edit/-", "", false },
    { "Edit/Link to the pack item   Ctrl+L", "pack.asset.link", false },
    { "Edit/Link to a pack item...   Ctrl+Shift+L", "pack.asset.linkto", false },
    { "Edit/Add as new pack item", "pack.asset.add", false },
    { "Edit/Save for a pack later   Ctrl+Shift+D", "pack.asset.save", false },
    { "View/Fold left   F9", "FoldLeftSide", false },
    { "View/Fold right   F10", "FoldRightSide", false },
    { "View/Focus view   F11", "PreviewLayout", false },
    { "View/Reset layout of this mode   Shift+F11", "ResetLayout", false },
    { "View/-", "", false },
    { "View/Messages   Ctrl+M", "Drawer:messages", false },
    { "View/Jobs   Ctrl+J", "Drawer:jobs", false },
    { "View/Changes", "Drawer:changes", false },
    { "View/Publish revision...", "Changes:publish", false },
    { "View/Only assets in the pack project (on or off)", "pack.inproject", false },
    { "View/Developer console", "DeveloperConsole", false },
    { GUCEF_NULL, GUCEF_NULL, false }
};

const SMenuItem g_menuItemsAfterTask[] =
{
    { "Server/Settings...", "ServerSettings", true },
    { "Server/Scan storage", "ScanStorage", true },
    { "Help/Help of this place   F1", "Help", false },
    { "Help/Help of this mode", "Help:mode", false },
    { "Help/Modes and navigation", "Help:workbench.modes", false },
    { "Help/Keyboard shortcuts", "Help:workbench.shortcuts", false },
    { GUCEF_NULL, GUCEF_NULL, false }
};

/**
 *  What the shell adds to the task menu of a mode: the actions it does itself for that mode (the pack work of the Catalog, the jobs of Import
 *  and Conversion, the switches of Rigging). The task menu has the mode's own items (CWorkspace::GetMenuItems()) first
 */
struct STaskMenuExtra
{
    const char* modeId;
    const char* text;           /**< NULL: the command of the conversion for the cook target of the window */
    const char* actionId;
};

const STaskMenuExtra g_taskMenuExtras[] =
{
    { "catalog", "-", "" },
    { "catalog", GUCEF_NULL, "ConvertForOgre" },
    { "catalog", "Re-index pack", "ReIndex" },
    { "catalog", "Resource view (on or off)", "ResourceView" },
    { "catalog", "Pack presentation", "PackPresentation" },
    { "catalog", "Default presentation", "Presentation:default" },
    { "catalog", "More models", "PresentationMore" },
    { "import", "-", "" },
    { "import", "Open item in Photobooth", "Handoff:photobooth" },
    { "import", "Open item in Animator", "Handoff:animator" },
    { "import", "Open item in Rigging", "Handoff:rigging" },
    { "import", "-", "" },
    { "import", "Jobs overview...", "Jobs" },
    { "import", "Bulk conversion...", "BulkConversion" },
    { "import", "Library sync...", "LibrarySync" },
    { "import", GUCEF_NULL, "ConvertForOgre" },
    { "import", "-", "" },
    { "import", "Re-index", "Redo:reindex" },
    { "import", "Re-analyse", "Redo:reanalyse" },
    { "import", "Re-import", "Redo:reimport" },
    { "import", "Re-convert", "Redo:reconvert" },
    { "import", "Re-thumbnail", "Redo:rethumbnail" },
    { "import", "-", "" },
    { "import", "Reprocess pack: plan", "Reprocess:plan" },
    { "import", "Reprocess pack: regenerate intermediate", "Reprocess:intermediate" },
    { "import", "Reprocess pack: regenerate target", "Reprocess:target" },
    { "import", "Reprocess pack: download original again", "Reprocess:redownload" },
    { "import", "Reprocess pack: all steps", "Reprocess:reprocess" },
    { "import", "Reprocess pack: roll back regeneration", "Reprocess:rollback" },
    { "rigging", "-", "" },
    { "rigging", "Children follow a moved joint (on or off)", "rigging.children" },
    { "rigging", "Weight heat map (on or off)", "rigging.heatmap" },
    { "rigging", "Skeleton through the model (X-ray)", "rigging.xray" },
    { "rigging", "Stop joint edit", "RigEdit:off" },
    { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }
};

/** The global actions with a key, in the order the settings list them (the switches of the modes, back and forward are the manager's keys) */
const CWorkbenchShell::TActionInfo g_actions[] =
{
    { "file", "Open a file", INPUT::KEYCODE_O, INPUT::KEYMOD_CTRL },
    { "folder", "Open a folder", INPUT::KEYCODE_O, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "FoldLeftSide", "Fold or unfold the left panel of the mode", INPUT::KEYCODE_F9, 0 },
    { "FoldRightSide", "Fold or unfold the right panel of the mode", INPUT::KEYCODE_F10, 0 },
    { "PreviewLayout", "Focus view: fold both sides of the mode, or unfold them", INPUT::KEYCODE_F11, 0 },
    { "ResetLayout", "Reset the layout of the mode", INPUT::KEYCODE_F11, INPUT::KEYMOD_SHIFT },
    { "Photobooth", "Photobooth, and back to the mode before it", INPUT::KEYCODE_F12, INPUT::KEYMOD_CTRL },
    { "TakePicture", "Take a picture (outside Photobooth: switch to it)", INPUT::KEYCODE_F12, 0 },
    { "Settings", "Open the settings", INPUT::KEYCODE_COMMA, INPUT::KEYMOD_CTRL },
    { "Help", "Help of the place you are at", INPUT::KEYCODE_F1, 0 },
    { "DeveloperConsole", "Open or close the developer console", INPUT::KEYCODE_GRAVE, 0 },
    { "Drawer:messages", "Messages (the drawer) open or closed", INPUT::KEYCODE_M, INPUT::KEYMOD_CTRL },
    { "Drawer:jobs", "Jobs (the drawer) open or closed", INPUT::KEYCODE_J, INPUT::KEYMOD_CTRL },
    { "RigUndo", "Undo in the document of the mode (Animator: the clip; Rigging: the rig)", INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL },
    { "RigRedo", "Redo in the document of the mode (Animator: the clip; Rigging: the rig)", INPUT::KEYCODE_Y, INPUT::KEYMOD_CTRL },
    { "RigSave", "Save the document of the mode (Animator: the clip; Rigging: the rig edits)", INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL },
    { "RigPaint", "Paint skin weights (on or off)", INPUT::KEYCODE_P, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "pack.asset.link", "Link the asset to the pack item a source is looked for", INPUT::KEYCODE_L, INPUT::KEYMOD_CTRL },
    { "pack.asset.linkto", "Link the asset to a pack item", INPUT::KEYCODE_L, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "pack.asset.save", "Save the asset for a pack later", INPUT::KEYCODE_D, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT }
};

/** The actions with a key of each mode, bound in the map of the mode (CWorkspace::GetShortcuts()); asked only while the mode is shown */
const CWorkbenchShell::TActionInfo g_catalogActions[] =
{
    { "catalog.photobooth", "Open in Photobooth", INPUT::KEYCODE_P, INPUT::KEYMOD_CTRL },
    { "catalog.animator", "Open in Animator", INPUT::KEYCODE_A, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "catalog.rigging", "Open in Rigging", INPUT::KEYCODE_R, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "catalog.reveal", "Reveal the asset in the Catalog", INPUT::KEYCODE_E, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT }
};

const CWorkbenchShell::TActionInfo g_importActions[] =
{
    { "import.import", "Import the selected item", INPUT::KEYCODE_I, INPUT::KEYMOD_CTRL },
    { "import.convert", "Convert the selected pack", INPUT::KEYCODE_C, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "import.refresh", "Rescan the sources", INPUT::KEYCODE_F5, 0 }
};

const CWorkbenchShell::TActionInfo g_photoboothActions[] =
{
    { "photobooth.next", "Next asset of the queue", INPUT::KEYCODE_PGDOWN, 0 },
    { "photobooth.prev", "Previous asset of the queue", INPUT::KEYCODE_PGUP, 0 }
};

const CWorkbenchShell::TActionInfo g_animatorActions[] =
{
    { "animator.key", "Key the posed joints", INPUT::KEYCODE_K, 0 },
    { "animator.keyall", "Key all joints", INPUT::KEYCODE_K, INPUT::KEYMOD_SHIFT },
    { "animator.play", "Play or pause", INPUT::KEYCODE_SPACE, 0 },
    { "animator.stepback", "One frame back", INPUT::KEYCODE_LEFT, 0 },
    { "animator.stepforward", "One frame forward", INPUT::KEYCODE_RIGHT, 0 },
    { "animator.first", "To the first frame", INPUT::KEYCODE_HOME, 0 },
    { "animator.last", "To the last frame", INPUT::KEYCODE_END, 0 },
    { "animator.loop", "Loop on or off", INPUT::KEYCODE_L, 0 },
    { "animator.deletekeys", "Delete the selected keys", INPUT::KEYCODE_DELETE, 0 },
    { "animator.newclip", "New clip", INPUT::KEYCODE_N, INPUT::KEYMOD_CTRL }
};

const CWorkbenchShell::TActionInfo g_riggingActions[] =
{
    { "rigging.select", "Tool: select", INPUT::KEYCODE_Q, 0 },
    { "rigging.addbone", "Tool: add bone", INPUT::KEYCODE_B, 0 },
    { "rigging.addchain", "Tool: add chain", INPUT::KEYCODE_C, 0 },
    { "rigging.insert", "Insert a bone (split the selected bone)", INPUT::KEYCODE_I, 0 },
    { "rigging.delete", "Delete the selected bones", INPUT::KEYCODE_DELETE, 0 },
    { "rigging.rename", "Rename the selected bone", INPUT::KEYCODE_F2, 0 },
    { "rigging.cook", "Apply and cook the rig edits", INPUT::KEYCODE_K, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT }
};

const CWorkbenchShell::TActionInfo g_effectsActions[] =
{
    { "effects.play", "Play or stop the effect", INPUT::KEYCODE_SPACE, 0 },
    { "effects.restart", "Play the effect from its start", INPUT::KEYCODE_HOME, 0 }
};

const CWorkbenchShell::TActionInfo g_packActions[] =
{
    { "pack.viewtable", "The items as a table", INPUT::KEYCODE_1, INPUT::KEYMOD_ALT },
    { "pack.viewtree", "The items as the tree of the packs", INPUT::KEYCODE_2, INPUT::KEYMOD_ALT },
    { "pack.viewflow", "The workflow of the item", INPUT::KEYCODE_3, INPUT::KEYMOD_ALT },
    { "pack.viewconfiguration", "Pack configuration", INPUT::KEYCODE_4, INPUT::KEYMOD_ALT },
    { "pack.viewtargets", "Targets and profiles", INPUT::KEYCODE_5, INPUT::KEYMOD_ALT },
    { "pack.new", "New pack project", INPUT::KEYCODE_N, INPUT::KEYMOD_CTRL },
    { "pack.additem", "Add an item", INPUT::KEYCODE_INSERT, 0 },
    { "pack.findsource", "Find a source for the item", INPUT::KEYCODE_F, INPUT::KEYMOD_CTRL },
    { "pack.filter", "Filter the items", INPUT::KEYCODE_F, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT },
    { "pack.build", "Build: show the plan", INPUT::KEYCODE_F7, 0 },
    { "pack.startbuild", "Start the build", INPUT::KEYCODE_F7, INPUT::KEYMOD_CTRL },
    { "pack.replan", "Make the plan again", INPUT::KEYCODE_F5, 0 }
};

/** The action tables of the modes, by the id of the mode */
struct SModeActions
{
    const char* modeId;
    const char* title;
    const CWorkbenchShell::TActionInfo* actions;
    UInt32 count;
};

#define ASSETWORKBENCH_ACTION_COUNT( table ) ( (UInt32) ( sizeof( table ) / sizeof( table[ 0 ] ) ) )

const SModeActions g_modeActions[] =
{
    { "catalog", "Asset Catalog", g_catalogActions, ASSETWORKBENCH_ACTION_COUNT( g_catalogActions ) },
    { "import", "Import and Conversion", g_importActions, ASSETWORKBENCH_ACTION_COUNT( g_importActions ) },
    { "photobooth", "Photobooth", g_photoboothActions, ASSETWORKBENCH_ACTION_COUNT( g_photoboothActions ) },
    { "animator", "Animator", g_animatorActions, ASSETWORKBENCH_ACTION_COUNT( g_animatorActions ) },
    { "rigging", "Rigging", g_riggingActions, ASSETWORKBENCH_ACTION_COUNT( g_riggingActions ) },
    { "effects", "Effects", g_effectsActions, ASSETWORKBENCH_ACTION_COUNT( g_effectsActions ) },
    { "pack", "Pack Designer", g_packActions, ASSETWORKBENCH_ACTION_COUNT( g_packActions ) }
};

/** The help document of each mode, for the root of the mode (F1 where no part of it has a topic of its own) and Help, Help of this mode */
struct SModeHelp
{
    const char* modeId;
    const char* topic;
};

const SModeHelp g_modeHelp[] =
{
    { "catalog", "workbench.catalog" },
    { "import", "workbench.importing" },
    { "photobooth", "workbench.photobooth" },
    { "animator", "workbench.animator" },
    { "rigging", "workbench.rigging" },
    { "pack", "workbench.packdesigner" }
};

const CORE::CString CWorkbenchShell::ActionSettings = "Settings";
const CORE::CString CWorkbenchShell::ActionResetLayout = "ResetLayout";
const CORE::CString CWorkbenchShell::ActionCopyVfsPath = "CopyVfsPath";
const CORE::CString CWorkbenchShell::ActionQuit = "Quit";
const CORE::CString CWorkbenchShell::ActionRecentAssets = "RecentAssets";
const CORE::CString CWorkbenchShell::ActionModeHelp = "Help:mode";
const CORE::CString CWorkbenchShell::ActionHelp = "Help";
const CORE::CString CWorkbenchShell::ActionConsole = "DeveloperConsole";
const CORE::CString CWorkbenchShell::ActionConnectStore = "ConnectStore";
const CORE::CString CWorkbenchShell::ActionPhotobooth = "Photobooth";
const CORE::CString CWorkbenchShell::ActionTakePicture = "TakePicture";
const CORE::CString CWorkbenchShell::ActionDocumentUndo = "RigUndo";
const CORE::CString CWorkbenchShell::ActionDocumentRedo = "RigRedo";
const CORE::CString CWorkbenchShell::ActionDocumentSave = "RigSave";
const CORE::CEvent CWorkbenchShell::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchShell::ActionRequestedEvent";
const CORE::CEvent CWorkbenchShell::PreferencesChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchShell::PreferencesChangedEvent";
const CORE::CEvent CWorkbenchShell::StorageScanAnsweredEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchShell::StorageScanAnsweredEvent";
const CORE::CEvent CWorkbenchShell::QuitApprovedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchShell::QuitApprovedEvent";
const CORE::CEvent CWorkbenchShell::StartTargetChosenEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchShell::StartTargetChosenEvent";
const CORE::CString CWorkbenchShell::LocalFilesRootName = "Local files";
const CORE::CString CWorkbenchShell::VfsRootName = "Local VFS";
const CORE::CString CWorkbenchShell::RemoteVfsRootName = "Remote VFS";
const CORE::CString CWorkbenchShell::ResourcesRootName = "Resources";
const CORE::CString CWorkbenchShell::SkeletonRootName = "Skeleton";
const CORE::CString CWorkbenchShell::ActionReIndex = "ReIndex";
const CORE::CString CWorkbenchShell::ActionOpenFolder = "folder";
const CORE::CString CWorkbenchShell::ActionOpenArchive = "archive";
const CORE::CString CWorkbenchShell::ActionOpenFile = "file";
const CORE::CString CWorkbenchShell::ActionConvertForOgre = "ConvertForOgre";
const CORE::CString CWorkbenchShell::ActionPackOpen = "PackOpen";
const CORE::CString CWorkbenchShell::ActionPackClose = "PackClose";
const CORE::CString CWorkbenchShell::ActionPackDownload = "PackDownload";
const CORE::CString CWorkbenchShell::ActionModelRetry = "ModelRetry";

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetVfsRootNameOfPath( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const CORE::CString& remote = CAssetMounter::RemoteStoreRoot;
    const bool isRemote = path == remote || ( path.Length() > remote.Length() && '/' == path[ remote.Length() ] && 0 == path.HasSubstr( remote, true ) );
    return isRemote ? RemoteVfsRootName : VfsRootName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsVfsRootName( const CORE::CString& rootName )
{GUCEF_TRACE;

    return VfsRootName == rootName || RemoteVfsRootName == rootName;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The views of the two parts of the VFS the workbench shows, as file systems: paths in them are complete VFS paths */
CORE::TFileSystemAccessPtr
MakeLocalVfsAccess( void )
{
    // the row of a pack file stands for the folder of it that is open: the folder is not a row of its own
    VFS::CVfsFileSystemAccess* access = GUCEF_NEW VFS::CVfsFileSystemAccess( CWorkbenchShell::VfsRootName, "/" + CAssetMounter::LocalStoreRoot );
    access->SetListsSubArchiveTwins( false );
    return CORE::TFileSystemAccessPtr( access );
}

CORE::TFileSystemAccessPtr
MakeRemoteVfsAccess( void )
{
    VFS::CVfsFileSystemAccess* access = GUCEF_NEW VFS::CVfsFileSystemAccess( CWorkbenchShell::RemoteVfsRootName, "/" + CAssetMounter::RemoteStoreRoot );
    access->SetListsSubArchiveTwins( false );
    return CORE::TFileSystemAccessPtr( access );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchShell::CWorkbenchShell( CAssetMounter& mounter, CIWorkbenchStageBackend* backend )
    : CORE::CObservingNotifier()
    , m_mounter( mounter )
    , m_presenter( GUCEF_NULL )
    , m_context( GUCEF_NULL )
    , m_resolver()
    , m_logger()
    , m_activity()
    , m_modelConversion( &m_activity )
    , m_jobRegistry()
    , m_loader( &m_activity )
    , m_stageOwner( backend, "Workbench" )
    , m_stage( *m_stageOwner.GetStage() )
    , m_controller()
    , m_stageView( m_stage, m_controller )
    , m_clickTool()
    , m_rigSelection()
    , m_model( m_stage )
    , m_audio()
    , m_audioTick( 0 )
    , m_effects( GUCEF_NULL )
    , m_jointPick( m_stage, m_controller, m_model.GetSkeletonOverlay(), m_rigSelection )
    , m_rigSession( &m_activity )
    , m_jointEdit( m_stage, m_controller, m_model, m_rigSelection, m_rigSession )
    , m_rigEditDialog( GUCEF_NULL )
    , m_rigPendingOpen()
    , m_rigPendingClose( false )
    , m_rigBanner( GUCEF_NULL )
    , m_syncingJointTree( false )
    , m_rigPendingQuit( false )
    , m_addBone( m_stage, m_controller, m_rigSelection, m_rigSession )
    , m_addChain( m_stage, m_controller, m_rigSelection, m_rigSession )
    , m_pendingBoneTool( BONETOOL_NONE )
    , m_jointPickBeforeTool( false )
    , m_chainFormHost( GUCEF_NULL )
    , m_chainForm( GUCEF_NULL )
    , m_animation( GUCEF_NULL )
    , m_weightPaint( GUCEF_NULL )
    , m_reduction( GUCEF_NULL )
    , m_surfaceInspection( GUCEF_NULL )
    , m_seenStructure( 0 )
    , m_viewportHost( GUCEF_NULL )
    , m_timelineHost( GUCEF_NULL )
    , m_timelineHeight( (Int32) TimelineHeight )
    , m_rigAskDialog( GUCEF_NULL )
    , m_rigAskBone()
    , m_rigAskWeights()
    , m_rigAskIsRename( false )
    , m_offerAutoWeights( true )
    , m_chainFormTop( -1 )
    , m_thumbnails( GUCEF_NULL )
    , m_frameListener( GUCEF_NULL )
    , m_backend( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_menuBar( GUCEF_NULL )
    , m_targetWindows( GUCEF_NULL )
    , m_frame( GUCEF_NULL )
    , m_formHome( GUCEF_NULL )
    , m_catalogWorkspace( GUCEF_NULL )
    , m_photoboothWorkspace( GUCEF_NULL )
    , m_importWorkspace( GUCEF_NULL )
    , m_riggingWorkspace( GUCEF_NULL )
    , m_animatorWorkspace( GUCEF_NULL )
    , m_effectsWorkspace( GUCEF_NULL )
    , m_packSession( GUCEF_NULL )
    , m_packWorkspace( GUCEF_NULL )
    , m_packToolHook( GUCEF_NULL )
    , m_packToolFolder()
    , m_extraItemActions()
    , m_jobsOverviewButton( GUCEF_NULL )
    , m_recentMenu( GUCEF_NULL )
    , m_seenWarnings( 0 )
    , m_seenErrors( 0 )
    , m_chipPath()
    , m_chipSource()
    , m_console( GUCEF_NULL )
    , m_centerTabs( GUCEF_NULL )
    , m_browser( GUCEF_NULL )
    , m_packs( GUCEF_NULL )
    , m_scanStart( CORE::TASKSTATUS_UNDEFINED )
    , m_breadcrumbHost( GUCEF_NULL )
    , m_breadcrumb( GUCEF_NULL )
    , m_packNoticeHost( GUCEF_NULL )
    , m_packNoticeLabel( GUCEF_NULL )
    , m_packNoticeButton( GUCEF_NULL )
    , m_packNoticePath()
    , m_enterPath()
    , m_storeBrowsePath()
    , m_storeBrowseFromRoot()
    , m_storeBrowseFromFolder()
    , m_remoteStoreFolder()
    , m_storeBrowseStartTick( 0 )
    , m_revealPath()
    , m_revealActivate( false )
    , m_revealStartTick( 0 )
    , m_enterStartTick( 0 )
    , m_enterAsked( false )
    , m_packNoticeText()
    , m_packOrigins()
    , m_modelPath()
    , m_modelPhase( MODELPHASE_NONE )
    , m_viewMessage()
    , m_sceneBrowser( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_timeline( GUCEF_NULL )
    , m_inspector( GUCEF_NULL )
    , m_inspectorHost( GUCEF_NULL )
    , m_photoboothHost( GUCEF_NULL )
    , m_photobooth( GUCEF_NULL )
    , m_photoboothLimits()
    , m_imageView( GUCEF_NULL )
    , m_uvView( GUCEF_NULL )
    , m_report( GUCEF_NULL )
    , m_transfers( GUCEF_NULL )
    , m_jobsForm( GUCEF_NULL )
    , m_bulkForm( GUCEF_NULL )
    , m_bulkController( GUCEF_NULL )
    , m_syncForm( GUCEF_NULL )
    , m_syncController( GUCEF_NULL )
    , m_serverSettingsForm( GUCEF_NULL )
    , m_serverSettingsController( GUCEF_NULL )
    , m_jobSummaryWaitMs( 0 )
    , m_statusStripWidth( 0 )
    , m_shownSummary()
    , m_sourcesHost( GUCEF_NULL )
    , m_sources( GUCEF_NULL )
    , m_signIn( GUCEF_NULL )
    , m_storeConnection( GUCEF_NULL )
    , m_storeConnectActivity( 0 )
    , m_storeUnreachableReported( false )
    , m_credentials( GUCEF_NULL )
    , m_authManager( GUCEF_NULL )
    , m_openStrip( GUCEF_NULL )
    , m_emptyState( GUCEF_NULL )
    , m_folderDialog( GUCEF_NULL )
    , m_archiveDialog( GUCEF_NULL )
    , m_fileDialog( GUCEF_NULL )
    , m_ownRecent()
    , m_recent( &m_ownRecent )
    , m_anythingOpened( false )
    , m_asyncOpen( false )
    , m_browserRoot()
    , m_uvImage()
    , m_initialized( false )
    , m_inspectorStale( false )
    , m_idleInMs( 0 )
    , m_uvChoices()
    , m_shortcuts()
    , m_viewPreset()
    , m_updatingViewLabel( false )
    , m_ownPreferences()
    , m_preferences( &m_ownPreferences )
    , m_packCacheFolder()
    , m_toggleForMaterial( false )
    , m_navigatingItself( 0 )
    , m_poolSerial( 0 )
    , m_resourceViewHold()
    , m_resourceView( GUCEF_NULL )
    , m_resourceViewPack()
    , m_selectedResource()
    , m_selectedResourcePath()
    , m_hasSelectedResource( false )
    , m_resourceThumbs( GUCEF_NULL )
    , m_capture( GUCEF_NULL )
    , m_handoff( GUCEF_NULL )
    , m_changeSet( GUCEF_NEW CWorkbenchChangeSet() )
    , m_changeRefreshTick( 0 )
    , m_changes( GUCEF_NULL )
    , m_changesPanel( GUCEF_NULL )
    , m_publishForm( GUCEF_NULL )
    , m_historyForm( GUCEF_NULL )
    , m_assetDetails( GUCEF_NULL )
    , m_storeOriginals()
    , m_openedRevisionShown()
    , m_historySubject()
{GUCEF_TRACE;

    RegisterEvents();
    CIWorkbenchStageBackend* stageBackend = m_stageOwner.GetBackend();
    if ( GUCEF_NULL != stageBackend && GUCEF_NULL != stageBackend->GetEffectsFeature() )
        m_effects = stageBackend->GetEffectsFeature()->CreateEffectPreview();
    m_presenter = GUCEF_NEW CWorkbenchAssetPresenter( *this );
}

/*-------------------------------------------------------------------------*/

CWorkbenchShell::~CWorkbenchShell()
{GUCEF_TRACE;

    Shutdown();
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_presenter;
    m_presenter = GUCEF_NULL;
    // the effect preview disconnects the animator of the model: it goes before the model
    CIWorkbenchStageBackend* stageBackend = m_stageOwner.GetBackend();
    if ( GUCEF_NULL != m_effects && GUCEF_NULL != stageBackend && GUCEF_NULL != stageBackend->GetEffectsFeature() )
        stageBackend->GetEffectsFeature()->DestroyEffectPreview( m_effects );
    m_effects = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::BuildLayout( void )
{GUCEF_TRACE;

    m_root = m_context->CreateWidget( "Panel", "AssetWorkbench", GUCEF_NULL );
    if ( GUCEF_NULL == m_root )
        return false;
    m_root->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_root->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,32,40,255" );
    m_root->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOverview );

    // the frame: the top bar (menus, the switcher of the workspaces, the asset chip), the workspaces, the drawer and the status strip
    m_frame = GUCEF_NEW CWorkbenchFrame();
    if ( !m_frame->Build( *m_context, *m_root ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The frame of the window cannot be built" );
        return false;
    }
    BuildMenuBar();
    m_frame->SetMenuBar( m_menuBar );

    // the drawer: the report on the page Messages; on the page Jobs the jobs of the service (downloads, ingests, conversions) and the
    // way to the jobs overview, which also has the work of the workbench itself and the history
    GUI::CWidget* reportHost = m_frame->GetDrawerPageHost( CWorkbenchFrame::DRAWERPAGE_MESSAGES );
    GUI::CWidget* jobsPage = m_frame->GetDrawerPageHost( CWorkbenchFrame::DRAWERPAGE_JOBS );
    GUI::CWidget* jobsBar = MakePanel( *m_context, "JobsBar", jobsPage, "0,0 0,0", "1,0 0,30" );
    GUI::CWidget* transferHost = MakePanel( *m_context, "TransferHost", jobsPage, "0,0 0,30", "1,0 1,-30" );
    m_jobsOverviewButton = GUCEF_NULL != jobsBar ? m_context->CreateWidget( "Button", "JobsOverview", jobsBar ) : GUCEF_NULL;
    if ( GUCEF_NULL == reportHost || GUCEF_NULL == transferHost || GUCEF_NULL == m_jobsOverviewButton )
        return false;
    m_jobsOverviewButton->SetProperty( GUI::EWidgetProperty_Position, "0,4 0,3" );
    m_jobsOverviewButton->SetProperty( GUI::EWidgetProperty_Size, "0,170 0,24" );
    m_jobsOverviewButton->SetProperty( GUI::EWidgetProperty_Text, "Jobs overview..." );
    m_jobsOverviewButton->SetProperty( GUI::EWidgetProperty_Tooltip, "All jobs, also those of the workbench itself, with the history, the filters, the reports and the results" );
    transferHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
    jobsPage->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
    m_report = GUCEF_NEW GUI::CReportViewForm( m_context );
    m_report->SetExportName( "assetworkbench-log" );
    m_transfers = GUCEF_NEW GUI::CTransferQueueForm( m_context );
    if ( !m_report->Build( reportHost ) || !m_transfers->Build( transferHost ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The forms of the drawer cannot be built" );
        return false;
    }
    // the page Changes: the edits of store assets that are not published, and the dialog that publishes them; the requests to the
    // service run on the pool of the change set
    m_changes = GUCEF_NEW CWorkbenchChangesController();
    m_changes->SetChangeSet( m_changeSet );
    m_changesPanel = GUCEF_NEW CChangesPanelForm();
    m_publishForm = GUCEF_NEW CPublishRevisionForm( m_context );
    GUI::CWidget* changesHost = m_frame->GetDrawerPageHost( CWorkbenchFrame::DRAWERPAGE_CHANGES );
    if ( GUCEF_NULL == changesHost || !m_changesPanel->Build( changesHost ) || !m_publishForm->Build() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The forms of the changes of store assets cannot be built" );
        return false;
    }
    changesHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
    m_changesPanel->SetController( m_changes );
    m_publishForm->SetController( m_changes );
    TEventCallback changesFormCallback( this, &CWorkbenchShell::OnChangesFormEvent );
    SubscribeTo( m_changesPanel, CChangesPanelForm::PublishRequestedEvent, changesFormCallback );
    SubscribeTo( m_changes, CWorkbenchChangesController::ChangedEvent, changesFormCallback );

    // the home of the forms the modes borrow: a hidden panel below the root, beside the frame; a mode takes the forms it shows
    // into its own widgets while it is active and gives them back here when it is left
    m_formHome = MakePanel( *m_context, "FormHome", m_root, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_formHome || !BuildFormHome( *m_formHome ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The forms of the workbench cannot be built" );
        return false;
    }
    m_formHome->SetVisibility( false );

    // the workspaces: the Asset Catalog (Ctrl+1), Import and Conversion (Ctrl+2), Photobooth (Ctrl+3), Animator (Ctrl+4), Rigging (Ctrl+5),
    // Effects (Ctrl+6), Pack Designer (Ctrl+7).
    // The window starts in the Catalog; the application switches to the mode of the last session (CWorkbenchApp)
    m_catalogWorkspace = GUCEF_NEW CCatalogWorkspace( *this );
    m_importWorkspace = GUCEF_NEW CImportWorkspace( *this );
    // a mode that needs a capability the backend of the window lacks is not made: it is not in the switcher and its tools say so
    CORE::CString unavailable;
    m_photoboothWorkspace = GUCEF_NEW CPhotoboothWorkspace( *this );
    if ( CWorkbenchCapabilityGate::IsWorkspaceAvailable( m_backend, CAnimatorWorkspace::WorkspaceId, unavailable ) )
        m_animatorWorkspace = GUCEF_NEW CAnimatorWorkspace( *this );
    else
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << unavailable );
    if ( CWorkbenchCapabilityGate::IsWorkspaceAvailable( m_backend, CRiggingWorkspace::WorkspaceId, unavailable ) )
        m_riggingWorkspace = GUCEF_NEW CRiggingWorkspace( *this );
    else
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << unavailable );
    if ( CWorkbenchCapabilityGate::IsWorkspaceAvailable( m_backend, CEffectsWorkspace::WorkspaceId, unavailable ) )
        m_effectsWorkspace = GUCEF_NEW CEffectsWorkspace( *this );
    else
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << unavailable );
    m_packSession = GUCEF_NEW CPackProjectSession();
    m_packSession->SetMounter( &m_mounter );
    m_packSession->SetJobServices( &m_activity, &m_jobRegistry );
    m_packWorkspace = GUCEF_NEW CPackWorkspace( *this, *m_packSession );
    if ( GUCEF_NULL == m_frame->GetBarHost() || !m_packWorkspace->BuildLinkBar( *m_context, *m_frame->GetBarHost() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The bar of the pack designer cannot be built" );
        return false;
    }
    if ( GUCEF_NULL != m_packs )
        m_packs->SetPackProject( m_packSession, false );
    GUI::CWorkspaceManager& workspaces = m_frame->GetWorkspaces();
    TEventCallback workspaceChangedCallback( this, &CWorkbenchShell::OnWorkspaceChanged );
    SubscribeTo( &workspaces, GUI::CWorkspaceManager::WorkspaceChangedEvent, workspaceChangedCallback );
    if ( !workspaces.Add( *m_catalogWorkspace ) || !workspaces.Add( *m_importWorkspace ) || !workspaces.Add( *m_photoboothWorkspace ) ||
         ( GUCEF_NULL != m_animatorWorkspace && !workspaces.Add( *m_animatorWorkspace ) ) || ( GUCEF_NULL != m_riggingWorkspace && !workspaces.Add( *m_riggingWorkspace ) ) ||
         ( GUCEF_NULL != m_effectsWorkspace && !workspaces.Add( *m_effectsWorkspace ) ) || !workspaces.Add( *m_packWorkspace ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The workspaces of the workbench cannot be added" );
        return false;
    }
    return m_context->ShowRoot( m_root, false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::BuildFormHome( GUI::CWidget& home )
{GUCEF_TRACE;

    // a page per group of forms, each the size of the home: the content (the open strip, the path, the browser), the scene browser,
    // the asset sources, the views (the 3D view with its time line, the texture, the UV layout) and the right side (the inspector,
    // the photobooth). The hosts keep the places the forms have within a mode that borrows them
    GUI::CWidget* contentPage = MakePanel( *m_context, "ContentHome", &home, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* scenePage = MakePanel( *m_context, "SceneHome", &home, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* sourcesPage = MakePanel( *m_context, "SourcesHome", &home, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* sidePage = MakePanel( *m_context, "SideHome", &home, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* centerPages[ 3 ] = { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL };
    m_centerTabs = MakeTabs( *m_context, "CenterTabs", &home, "0,0 0,0", "1,0 1,0", "3D\nImage\nUV layout", 3, centerPages );
    if ( GUCEF_NULL == contentPage || GUCEF_NULL == scenePage || GUCEF_NULL == sourcesPage || GUCEF_NULL == sidePage || GUCEF_NULL == m_centerTabs )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( GUCEF_NULL == centerPages[ i ] )
            return false;
    // the details of the asset: the inspector, and the history of a store asset beside it
    m_inspectorHost = MakePanel( *m_context, "InspectorHost", sidePage, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* detailPages[ 2 ] = { GUCEF_NULL, GUCEF_NULL };
    m_assetDetails = GUCEF_NULL != m_inspectorHost ? MakeTabs( *m_context, "AssetDetails", m_inspectorHost, "0,0 0,0", "1,0 1,0", "Details\nHistory", 2, detailPages ) : GUCEF_NULL;
    if ( GUCEF_NULL == m_assetDetails || GUCEF_NULL == detailPages[ 0 ] || GUCEF_NULL == detailPages[ 1 ] )
        return false;
    m_assetDetails->SetProperty( GUI::EWidgetProperty_Tooltip, "Details: what the asset is; History: the revisions of an asset of the store" );
    GUI::CWidget* inspectorHost = MakePanel( *m_context, "InspectorPage", detailPages[ 0 ], "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* historyHost = MakePanel( *m_context, "HistoryPage", detailPages[ 1 ], "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == historyHost )
        return false;
    m_historyForm = GUCEF_NEW CAssetHistoryForm();
    if ( !m_historyForm->Build( historyHost ) )
        return false;
    m_historyForm->SetController( m_changes );
    TEventCallback historyCallback( this, &CWorkbenchShell::OnChangesFormEvent );
    SubscribeTo( m_historyForm, CAssetHistoryForm::OpenRequestedEvent, historyCallback );
    historyHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );
    m_photoboothHost = MakePanel( *m_context, "PhotoboothHost", sidePage, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == inspectorHost || GUCEF_NULL == m_photoboothHost )
        return false;
    m_photoboothHost->SetVisibility( false );
    m_photoboothHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicPhotobooth );

    const CORE::CString timelineSize = "1,0 0," + CORE::UInt32ToString( TimelineHeight );
    const CORE::CString timelinePosition = "0,0 1,-" + CORE::UInt32ToString( TimelineHeight );
    const CORE::CString viewportSize = "1,0 1,-" + CORE::UInt32ToString( TimelineHeight );
    GUI::CWidget* viewportHost = MakePanel( *m_context, "ViewportHost", centerPages[ CENTERTAB_3D ], "0,0 0,0", viewportSize.C_String() );
    GUI::CWidget* timelineHost = MakePanel( *m_context, "TimelineHost", centerPages[ CENTERTAB_3D ], timelinePosition.C_String(), timelineSize.C_String() );
    m_viewportHost = viewportHost;
    m_timelineHost = timelineHost;
    m_timelineHeight = (Int32) TimelineHeight;
    GUI::CWidget* imageHost = MakePanel( *m_context, "ImageHost", centerPages[ CENTERTAB_IMAGE ], "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* uvHost = MakePanel( *m_context, "UvHost", centerPages[ CENTERTAB_UV ], "0,0 0,0", "1,0 1,0" );
    // the content tab: the strip with the ways to open something, and the browser below it
    const CORE::CString stripHeight = CORE::UInt32ToString( GUI::COpenActionStripForm::GetPreferredHeight() );
    const CORE::CString stripSize = "1,0 0," + stripHeight;
    const CORE::CString breadcrumbPosition = "0,0 0," + stripHeight;
    const CORE::CString breadcrumbSize = "1,0 0," + CORE::UInt32ToString( BreadcrumbHeight );
    const CORE::CString browserOffset = CORE::UInt32ToString( GUI::COpenActionStripForm::GetPreferredHeight() + BreadcrumbHeight );
    const CORE::CString browserPosition = "0,0 0," + browserOffset;
    const CORE::CString browserSize = "1,0 1,-" + browserOffset;
    GUI::CWidget* openHost = MakePanel( *m_context, "OpenStripHost", contentPage, "0,0 0,0", stripSize.C_String() );
    m_breadcrumbHost = MakePanel( *m_context, "BreadcrumbHost", contentPage, breadcrumbPosition.C_String(), breadcrumbSize.C_String() );
    GUI::CWidget* browserHost = MakePanel( *m_context, "BrowserHost", contentPage, browserPosition.C_String(), browserSize.C_String() );
    GUI::CWidget* sceneHost = MakePanel( *m_context, "SceneHost", scenePage, "0,0 0,0", "1,0 1,0" );
    m_sourcesHost = MakePanel( *m_context, "SourcesHost", sourcesPage, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == openHost || GUCEF_NULL == m_sourcesHost || GUCEF_NULL == viewportHost || GUCEF_NULL == timelineHost || GUCEF_NULL == imageHost || GUCEF_NULL == uvHost || GUCEF_NULL == browserHost || GUCEF_NULL == sceneHost )
        return false;

    // F1 opens the help of the area the focus is in: the hosts that a mode borrows carry their topic with them
    openHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOpening );
    m_breadcrumbHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOpening );
    browserHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOpening );
    contentPage->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOpening );
    scenePage->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );
    sourcesPage->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
    m_sourcesHost->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
    for ( UInt32 i=0; i<3; ++i )
        centerPages[ i ]->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );
    sidePage->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );

    m_browser = GUCEF_NEW GUI::CContentBrowserForm( m_context );
    m_sceneBrowser = GUCEF_NEW GUI::CContentBrowserForm( m_context );
    m_timeline = GUCEF_NEW GUI::CTimelineForm( m_context );
    m_inspector = GUCEF_NEW GUI::CPropertyInspectorForm( m_context );
    m_imageView = GUCEF_NEW GUI::CImageViewForm( m_context );
    m_uvView = GUCEF_NEW GUI::CImageViewForm( m_context );
    m_openStrip = GUCEF_NEW GUI::COpenActionStripForm( m_context );
    m_openStrip->AddAction( ActionOpenFolder, "Open folder...", "Browse a folder of this computer or of the VFS (Ctrl+Shift+O)" );
    m_openStrip->AddAction( ActionOpenArchive, "Open archive or pack...", "Browse a zip, 7z, rar, tar or Unity package as a folder" );
    m_openStrip->AddAction( ActionOpenFile, "Open file...", "Show a model, scene or picture; an archive is browsed (Ctrl+O)" );
    const bool built = m_openStrip->Build( openHost ) && m_browser->Build( browserHost ) && m_sceneBrowser->Build( sceneHost ) && m_stageView.Build( *m_context, *viewportHost, *m_backend ) &&
                       m_timeline->Build( timelineHost ) && m_inspector->Build( inspectorHost ) && m_imageView->Build( imageHost ) &&
                       m_uvView->Build( uvHost );
    if ( !built )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The forms of the workbench cannot be built" );
        return false;
    }
    m_viewport = m_stageView.GetViewport();

    // the path of the browser, as segments that go back to the folder they name, and the notice that offers to browse a pack that
    // opened while the browser was elsewhere
    if ( GUCEF_NULL != m_breadcrumbHost )
    {
        m_breadcrumb = GUI::CWidget::As< GUI::CBreadcrumbBar >( m_context->CreateWidget( "BreadcrumbBar", "Breadcrumb", m_breadcrumbHost ) );
        if ( GUCEF_NULL != m_breadcrumb )
        {
            m_breadcrumb->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
            m_breadcrumb->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
            m_breadcrumb->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,33,40,255" );
            m_breadcrumb->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
            m_breadcrumb->SetProperty( GUI::EWidgetProperty_SelectionColour, "140,190,255,255" );        // the segments that can be clicked
        }
        const CORE::CString noticePosition = "1,-" + CORE::UInt32ToString( PackNoticeWidth ) + " 0,0";
        const CORE::CString noticeSize = "0," + CORE::UInt32ToString( PackNoticeWidth ) + " 1,0";
        m_packNoticeHost = MakePanel( *m_context, "PackNotice", m_breadcrumbHost, noticePosition.C_String(), noticeSize.C_String() );
        if ( GUCEF_NULL != m_packNoticeHost )
        {
            m_packNoticeLabel = m_context->CreateWidget( "Label", "Text", m_packNoticeHost );
            m_packNoticeButton = m_context->CreateWidget( "Button", "Browse", m_packNoticeHost );
            if ( GUCEF_NULL != m_packNoticeLabel )
            {
                m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
                m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_Size, "1,-76 1,0" );
                m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
                m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
                m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
            }
            if ( GUCEF_NULL != m_packNoticeButton )
            {
                m_packNoticeButton->SetProperty( GUI::EWidgetProperty_Position, "1,-72 0,1" );
                m_packNoticeButton->SetProperty( GUI::EWidgetProperty_Size, "0,72 1,-2" );
                m_packNoticeButton->SetProperty( GUI::EWidgetProperty_Text, "Browse" );
                m_packNoticeButton->SetProperty( GUI::EWidgetProperty_Tooltip, "Go into the pack that was opened" );
            }
            m_packNoticeHost->SetVisibility( false );
        }
    }
    // what the 3D view says while nothing is open, over the viewport
    m_emptyState = m_context->CreateWidget( "Label", "EmptyState", viewportHost );
    if ( GUCEF_NULL != m_emptyState )
    {
        m_emptyState->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_WordWrap, "true" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_Text, GetEmptyStateText() );
    }
    // what the 3D view says while a joint is edited: the mode, the changes and whether they are saved
    m_rigBanner = m_context->CreateWidget( "Label", "RigEditBanner", viewportHost );
    if ( GUCEF_NULL != m_rigBanner )
    {
        m_rigBanner->SetProperty( GUI::EWidgetProperty_Position, "0,0 1,-26" );
        m_rigBanner->SetProperty( GUI::EWidgetProperty_Size, "1,0 0,24" );
        m_rigBanner->SetProperty( GUI::EWidgetProperty_BackgroundColour, "20,22,28,220" );
        m_rigBanner->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
        m_rigBanner->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
        m_rigBanner->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
        m_rigBanner->SetVisibility( false );
    }
    // the chain panel of Add chain, over the 3D view at the right, while the tool runs
    m_chainFormHost = m_context->CreateWidget( "Panel", "ChainOptionsHost", viewportHost );
    if ( GUCEF_NULL != m_chainFormHost )
    {
        m_chainFormHost->SetProperty( GUI::EWidgetProperty_Position, "1,-328 0,8" );
        // as high as the view lets it be, above the banner: the panel scrolls in a low view
        m_chainFormHost->SetProperty( GUI::EWidgetProperty_Size, "0,320 1,-44" );
        m_chainFormHost->SetProperty( GUI::EWidgetProperty_BackgroundColour, "24,26,32,235" );
        m_chainForm = GUCEF_NEW CChainOptionsForm( m_context );
        if ( !m_chainForm->Build( m_chainFormHost ) )
        {
            GUCEF_DELETE m_chainForm;
            m_chainForm = GUCEF_NULL;
        }
        m_chainFormHost->SetVisibility( false );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::Initialize( GUI::CGUIContext& context, CAssetCapture* capture, const CORE::CString& thumbnailCacheFolder )
{GUCEF_TRACE;

    if ( m_initialized )
        return true;

    // the backend of the line that draws the window: the one of the capture, else the one of the window of the context
    CIWorkbenchStageBackend* backend = GUCEF_NULL != capture ? &capture->GetBackend() : GUCEF_NULL;
    if ( GUCEF_NULL == backend )
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        backend = GUCEF_NULL != global ? global->GetStageBackendRegistry().TryGetForWindow( context.GetWindowContext() ) : GUCEF_NULL;
    }
    if ( GUCEF_NULL == backend )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: There is no stage backend for the window of the GUI context" );
        return false;
    }
    if ( backend != m_stageOwner.GetBackend() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The stage of the shell was made by the backend of the cook target " << m_stageOwner.GetBackend()->GetCookTarget() <<
                         ", the window of the GUI context belongs to the backend of " << backend->GetCookTarget() );
        return false;
    }
    m_backend = backend;
    m_context = &context;

    // the workbench's own log: warnings and errors of what is loaded
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &m_logger );

    const bool stageMade = m_stage.Initialize( 512, 512 );
    if ( stageMade )
    {
        ApplyActiveLightRig();
        // the effects of the Effects and the Animator modes play in the scene of the stage
        if ( GUCEF_NULL != m_effects )
            m_effects->Initialize( m_stage, &m_model.GetAnimator() );
        m_audio.SetStage( &m_stage );
    }
    if ( !stageMade || !BuildLayout() )
    {
        Shutdown();
        return false;
    }

    m_browser->SetContentTypeResolver( &m_resolver );

    // the state of the pack files of the VFS roots: what the rows show, and how a pack is opened as a folder
    m_context->RegisterImage( CWorkbenchPackDecorator::PackGlyphName, MakePackGlyph() );
    m_packs = GUCEF_NEW CWorkbenchPackDecorator( VFS::CVfsGlobal::Instance()->GetVfs() );
    m_packs->SetCookTarget( GetCookTarget() );
    m_jointEdit.SetCookTarget( GetCookTarget() );
    m_modelConversion.SetCookTarget( GetCookTarget() );
    m_packs->SetActivityService( &m_activity );
    m_browser->SetItemDecorator( m_packs );

    // the presentations of packs: their conversions are kept next to the thumbnails, and the particles open in the four views
    m_presenter->m_autoThumbnails.SetFolder( thumbnailCacheFolder );
    m_presenter->m_autoThumbnails.SetCookTarget( GetCookTarget() );
    m_presenter->m_autoThumbnails.SetEnabled( m_preferences->automaticThumbnails );
    m_packCacheFolder = thumbnailCacheFolder.IsNULLOrEmpty() ? CORE::RelativePath( "$CACHEDIR$/AssetWorkbench/packs" ) : CORE::CString( thumbnailCacheFolder + "_packs" );
    // the changes to store assets that are not published, kept over restarts
    const CORE::CString workingCopies = thumbnailCacheFolder.IsNULLOrEmpty() ? CORE::RelativePath( "$CACHEDIR$/AssetWorkbench/working-copies" ) : CORE::CString( thumbnailCacheFolder + "_working-copies" );
    if ( !m_changeSet->Open( workingCopies ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The working copies cannot be kept in " << workingCopies << "; edits of store assets cannot be saved" );
    // the files of a revision opened in the History tab are fetched beside the working copies, read only for the workbench
    if ( GUCEF_NULL != m_historyForm && m_changeSet->IsOpen() )
        m_historyForm->SetFetchFolder( m_changeSet->GetStore().GetRootVfsPath() + "/.revisions" );

    // animation: the panel over the 3D view, the rig mapping form and the clip library browser (its folder is in the cache)
    GUI::CWidget* viewportHost = GUCEF_NULL != m_viewport ? m_viewport->GetParent() : GUCEF_NULL;
    m_animation = GUCEF_NEW CWorkbenchAnimation( *this );
    if ( !m_animation->Build( *m_context, viewportHost, m_packCacheFolder ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The animation panels cannot be built" );
    m_weightPaint = GUCEF_NEW CWorkbenchWeightPaint( *this );
    if ( !m_weightPaint->Build( *m_context, viewportHost, m_packCacheFolder ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The weight painting panels cannot be built" );
    m_reduction = GUCEF_NEW CWorkbenchReduction( *this );
    if ( !m_reduction->Build( *m_context, viewportHost, m_packCacheFolder ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The form that reduces triangles cannot be built" );
    m_surfaceInspection = GUCEF_NEW CWorkbenchSurfaceInspection( *this );
    if ( !m_surfaceInspection->Build( *m_context, viewportHost, m_packCacheFolder ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The form that inspects surfaces cannot be built" );
    SetDefaultViewPreset( ASSETKIND_PARTICLE, CViewPresetTracker::GetPresetName( CViewPresetTracker::PRESET_FOUR_VIEWS ) );

    // the files of the computer are where the workbench starts, with the folder of the user as the first folder; the local and the remote VFS follow
    CORE::CString home;
    if ( !CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home ) )
        home.Clear();
    m_browser->AddRoot( LocalFilesRootName, CORE::TFileSystemAccessPtr( GUCEF_NEW CORE::CNativeFileSystemAccess( LocalFilesRootName ) ), home );
    m_browser->AddRoot( VfsRootName, MakeLocalVfsAccess() );
    // there for the whole session: it lists nothing until a store service is connected and its shares are mounted below the root
    m_browser->AddRoot( RemoteVfsRootName, MakeRemoteVfsAccess() );
    // the resources of a pack by function: a root of its own beside the files, with the switch in the tool bar of the browser
    m_resourceView = GUCEF_NEW CResourceViewFileSystemAccess( ResourcesRootName );
    m_resourceViewHold = CORE::TFileSystemAccessPtr( m_resourceView );
    m_browser->AddRoot( ResourcesRootName, m_resourceViewHold );
    m_browser->SetAlternateRoot( ResourcesRootName, "Files", "Resources" );
    m_browser->SetRootOrder( ResourcesRootName, m_resourceView );
    m_presenter->m_indexLoader.SetThreadPoolName( CAssetLoader::DefaultThreadPoolName + "_index" );
    m_presenter->m_folderSummaryLoader.SetThreadPoolName( CAssetLoader::DefaultThreadPoolName + "_summary" );
    m_presenter->m_presentationSummaryLoader.SetThreadPoolName( CAssetLoader::DefaultThreadPoolName + "_summary" );
    if ( m_mounter.GetMountCount() > 0 )
    {
        // something was mounted before the workbench started (--mount): that is what is shown
        m_anythingOpened = true;
        m_browser->NavigateTo( VfsRootName, "/" + CAssetMounter::LocalStoreRoot );
    }
    m_openStrip->SetRecentLocations( m_recent );
    if ( GUCEF_NULL != capture )
    {
        // the pictures of models follow the setting: cooked output or the quick look
        capture->SetPreferCookedFlag( &m_preferences->preferCookedOutput );
        m_capture = capture;
        m_thumbnails = GUCEF_NEW CThumbnailProvider( m_mounter, *capture );
        m_thumbnails->SetCacheFolder( thumbnailCacheFolder );
        m_thumbnails->SetAutoThumbnails( &m_presenter->m_autoThumbnails );
        // the resource view gets the thumbnails that exist, for the files of the pack
        m_resourceThumbs = GUCEF_NEW CResourceViewThumbnailProvider( *m_thumbnails, *m_resourceView );
        m_browser->SetThumbnailProvider( m_resourceThumbs );
    }
    // the files of the computer are a list (name, type, size, date), the mounts show thumbnails when they can be made
    m_browserRoot = m_browser->GetCurrentRootName();
    m_browser->SetViewMode( LocalFilesRootName != m_browserRoot && ResourcesRootName != m_browserRoot && GUCEF_NULL != m_thumbnails ? GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS : GUI::CContentBrowserForm::VIEWMODE_DETAILS );
    m_sceneBrowser->AddRoot( "Scene", m_presenter->m_scene.GetFileSystem() );
    // the bone tree of the skeleton of a model: a folder per joint, holding the joint as the file <name>.joint
    m_sceneBrowser->AddRoot( SkeletonRootName, m_model.GetSkeletonOverlay().GetJointTree() );

    // the reports that came before the report view did
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, CORE::CString::Empty, "Asset workbench started", "Renderer: " + m_backend->GetActiveRendererName() );
    if ( !m_anythingOpened )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, CORE::CString::Empty, "Nothing is open", GetEmptyStateText() );
    UpdateEmptyState();

    TEventCallback selectionCallback( this, &CWorkbenchShell::OnBrowserSelectionChanged );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::SelectionChangedEvent, selectionCallback );
    TEventCallback folderCallback( this, &CWorkbenchShell::OnBrowserFolderChanged );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::FolderChangedEvent, folderCallback );
    TEventCallback activatedCallback( this, &CWorkbenchShell::OnBrowserItemActivated );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::ItemActivatedEvent, activatedCallback );
    TEventCallback folderActivatedCallback( this, &CWorkbenchShell::OnBrowserFolderActivated );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::FolderActivatedEvent, folderActivatedCallback );
    TEventCallback filterChangedCallback( this, &CWorkbenchShell::OnBrowserFilterChanged );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::FilterChangedEvent, filterChangedCallback );
    TEventCallback viewSwitchedCallback( this, &CWorkbenchShell::OnBrowserViewSwitched );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::ViewSwitchedEvent, viewSwitchedCallback );
    TEventCallback itemActionCallback( this, &CWorkbenchShell::OnBrowserItemAction );
    SubscribeTo( m_browser, GUI::CContentBrowserForm::ItemActionEvent, itemActionCallback );
    TEventCallback packFinishedCallback( this, &CWorkbenchShell::OnPackOpenFinished );
    SubscribeTo( m_packs, CWorkbenchPackDecorator::PackOpenFinishedEvent, packFinishedCallback );
    TEventCallback packItemsCallback( this, &CWorkbenchShell::OnPackItemsChanged );
    SubscribeTo( m_packs, GUI::CIContentItemDecorator::ItemsChangedEvent, packItemsCallback );
    TEventCallback modelStateCallback( this, &CWorkbenchShell::OnModelStateReady );
    SubscribeTo( m_packs, CWorkbenchPackDecorator::ModelStateReadyEvent, modelStateCallback );
    TEventCallback modelConvertedCallback( this, &CWorkbenchShell::OnModelConversionEnded );
    SubscribeTo( &m_modelConversion, CWorkbenchModelConversion::ConversionEndedEvent, modelConvertedCallback );
    if ( GUCEF_NULL != m_breadcrumb )
    {
        TEventCallback breadcrumbCallback( this, &CWorkbenchShell::OnBreadcrumbClicked );
        SubscribeTo( m_breadcrumb, GUI::CBreadcrumbBar::ItemClickedEvent, breadcrumbCallback );
    }
    if ( GUCEF_NULL != m_packNoticeButton )
    {
        TEventCallback noticeCallback( this, &CWorkbenchShell::OnPackNoticeActivated );
        SubscribeTo( m_packNoticeButton, GUI::CWidget::ActivatedEvent, noticeCallback );
    }
    RefreshBreadcrumb();
    TEventCallback sceneFolderCallback( this, &CWorkbenchShell::OnSceneFolderChanged );
    SubscribeTo( m_sceneBrowser, GUI::CContentBrowserForm::FolderChangedEvent, sceneFolderCallback );
    TEventCallback sceneSelectionCallback( this, &CWorkbenchShell::OnSceneSelectionChanged );
    SubscribeTo( m_sceneBrowser, GUI::CContentBrowserForm::SelectionChangedEvent, sceneSelectionCallback );
    TEventCallback toggleCallback( this, &CWorkbenchShell::OnToggleChanged );
    SubscribeTo( m_viewport, GUI::CViewportForm::ToggleChangedEvent, toggleCallback );
    TEventCallback clipCallback( this, &CWorkbenchShell::OnClipSelected );
    SubscribeTo( m_timeline, GUI::CTimelineForm::ClipSelectedEvent, clipCallback );
    TEventCallback timeCallback( this, &CWorkbenchShell::OnTimeChanged );
    SubscribeTo( m_timeline, GUI::CTimelineForm::TimeChangedEvent, timeCallback );
    TEventCallback playCallback( this, &CWorkbenchShell::OnPlayStateChanged );
    SubscribeTo( m_timeline, GUI::CTimelineForm::PlayStateChangedEvent, playCallback );
    TEventCallback propertyCallback( this, &CWorkbenchShell::OnPropertyChanged );
    SubscribeTo( m_inspector, GUI::CPropertyInspectorForm::PropertyChangedEvent, propertyCallback );
    TEventCallback actionCallback( this, &CWorkbenchShell::OnOpenActionRequested );
    SubscribeTo( m_openStrip, GUI::COpenActionStripForm::ActionRequestedEvent, actionCallback );
    TEventCallback recentCallback( this, &CWorkbenchShell::OnOpenRecentChosen );
    SubscribeTo( m_openStrip, GUI::COpenActionStripForm::RecentChosenEvent, recentCallback );
    TEventCallback keyCallback( this, &CWorkbenchShell::OnRootKeyDown );
    SubscribeTo( m_root, GUI::CWidget::KeyDownEvent, keyCallback );

    // the keys of the workbench; a chord that is taken by another action is not given away
    BindShortcuts();
    TEventCallback textInputCallback( this, &CWorkbenchShell::OnRootTextInput );
    SubscribeTo( m_root, GUI::CWidget::TextInputEvent, textInputCallback );
    TEventCallback shortcutCallback( this, &CWorkbenchShell::OnShortcutActivated );
    SubscribeTo( &m_shortcuts, GUI::CKeyboardShortcutMap::ShortcutActivatedEvent, shortcutCallback );

    // what takes time is shown by the activity service: the busy cursor, and the indicator in the status strip
    m_activity.Attach( m_context );
    if ( GUCEF_NULL != m_frame && GUCEF_NULL != m_frame->GetStatusStrip() )
    {
        // the cells at the right of the activity: what is not shown takes no room (a cell without text is not shown)
        GUI::CStatusStripForm* strip = m_frame->GetStatusStrip();
        strip->SetActivityService( &m_activity );
        strip->AddCell( StatusCellAgent, "The agent that works with you: click for the page Agent", 120 );
        strip->AddCell( StatusCellChanges, "The edits of store assets that are not published: click for the page Changes", 120 );
        strip->AddCell( StatusCellJobs, "The jobs of the workbench and of the asset store service: click for the page Jobs (Ctrl+J)", 120 );
        strip->AddCell( StatusCellRemote, "The remote asset store service: click for its settings", 120 );
        strip->AddCell( StatusCellMessages, "Warnings and errors since the messages were last looked at: click for the page Messages (Ctrl+M)", 90 );
        TEventCallback cellCallback( this, &CWorkbenchShell::OnStatusCellClicked );
        SubscribeTo( strip, GUI::CStatusStripForm::CellClickedEvent, cellCallback );
        TEventCallback chipCallback( this, &CWorkbenchShell::OnAssetChipActivated );
        SubscribeTo( m_frame, CWorkbenchFrame::AssetChipActivatedEvent, chipCallback );
        TEventCallback drawerCallback( this, &CWorkbenchShell::OnDrawerChanged );
        SubscribeTo( m_frame, CWorkbenchFrame::DrawerChangedEvent, drawerCallback );
        TEventCallback overviewCallback( this, &CWorkbenchShell::OnJobsOverviewActivated );
        SubscribeTo( m_jobsOverviewButton, GUI::CWidget::ActivatedEvent, overviewCallback );
    }
    m_jobRegistry.SetActivityService( &m_activity );
    m_loader.SetJobRegistry( &m_jobRegistry, "open" );
    m_presenter->m_indexLoader.SetJobRegistry( &m_jobRegistry, "index" );
    m_presenter->Initialize();
    TEventCallback assetChangingCallback( this, &CWorkbenchShell::OnAssetChanging );
    SubscribeTo( &m_assetContext, CWorkbenchAssetContext::AssetChangingEvent, assetChangingCallback );

    m_stageView.GetControllerChain().Clear();
    m_stageView.GetControllerChain().Add( &m_jointEdit );
    m_stageView.GetControllerChain().Add( &m_addBone );
    m_stageView.GetControllerChain().Add( &m_addChain );
    if ( GUCEF_NULL != m_weightPaint )
        m_stageView.GetControllerChain().Add( &m_weightPaint->GetTool() );
    m_stageView.GetControllerChain().Add( &m_clickTool );
    m_stageView.GetControllerChain().Add( &m_jointPick );
    m_stageView.GetControllerChain().Add( &m_controller );
    m_model.SetRigSelection( &m_rigSelection );
    TEventCallback rigSelectionCallback( this, &CWorkbenchShell::OnRigSelectionChanged );
    SubscribeTo( &m_rigSelection, CRigSelection::SelectionChangedEvent, rigSelectionCallback );
    TEventCallback jointModeCallback( this, &CWorkbenchShell::OnJointModeChanged );
    SubscribeTo( &m_jointPick, CJointPickTool::ModeChangedEvent, jointModeCallback );
    m_rigSession.SetJobRegistry( &m_jobRegistry );
    if ( GUCEF_NULL != m_weightPaint )
        m_weightPaint->GetTool().SetJobRegistry( &m_jobRegistry );
    if ( GUCEF_NULL != m_reduction )
        m_reduction->SetJobRegistry( &m_jobRegistry );
    if ( GUCEF_NULL != m_surfaceInspection )
        m_surfaceInspection->SetJobRegistry( &m_jobRegistry );
    TEventCallback rigSessionCallback( this, &CWorkbenchShell::OnRigSessionEvent );
    SubscribeTo( &m_rigSession, CRigEditSession::LoadedEvent, rigSessionCallback );
    SubscribeTo( &m_rigSession, CRigEditSession::ChangedEvent, rigSessionCallback );
    SubscribeTo( &m_rigSession, CRigEditSession::CookedEvent, rigSessionCallback );
    SubscribeTo( &m_rigSession, CRigEditSession::EndedEvent, rigSessionCallback );
    SubscribeTo( &m_rigSession, CRigEditSession::WeightsEvent, rigSessionCallback );
    m_rigSession.SetChangeSet( m_changeSet.GetPointerAlways() );
    TEventCallback changeSetCallback( this, &CWorkbenchShell::OnChangeSetEvent );
    SubscribeTo( m_changeSet.GetPointerAlways(), CWorkbenchChangeSet::FilesReplacedEvent, changeSetCallback );
    TEventCallback boneToolCallback( this, &CWorkbenchShell::OnBoneToolEvent );
    SubscribeTo( &m_addBone, CRigAuthoringTool::StateChangedEvent, boneToolCallback );
    SubscribeTo( &m_addBone, CRigAuthoringTool::CommittedEvent, boneToolCallback );
    SubscribeTo( &m_addChain, CRigAuthoringTool::StateChangedEvent, boneToolCallback );
    SubscribeTo( &m_addChain, CRigAuthoringTool::CommittedEvent, boneToolCallback );
    if ( GUCEF_NULL != m_chainForm )
    {
        TEventCallback chainFormCallback( this, &CWorkbenchShell::OnChainFormEvent );
        SubscribeTo( m_chainForm, CChainOptionsForm::OptionsChangedEvent, chainFormCallback );
        SubscribeTo( m_chainForm, CChainOptionsForm::CreateRequestedEvent, chainFormCallback );
        SubscribeTo( m_chainForm, CChainOptionsForm::CancelRequestedEvent, chainFormCallback );
    }
    TEventCallback jointEditedCallback( this, &CWorkbenchShell::OnJointEdited );
    SubscribeTo( &m_jointEdit, CJointEditTool::JointEditedEvent, jointEditedCallback );
    TEventCallback clickedCallback( this, &CWorkbenchShell::OnViewportClicked );
    SubscribeTo( &m_clickTool, CViewportClickTool::ClickedEvent, clickedCallback );
    m_viewport->SetController( &m_stageView.GetControllerChain() );
    m_controller.SetBounds( COrbitController::SVector3(), 1.0f );
    m_stage.ApplyController( m_controller );

    m_frameListener = GUCEF_NEW CShellFrameListener( *this );
    m_backend->AddFrameCallback( m_frameListener );

    m_initialized = true;
    BindStage();
    m_handoff = GUCEF_NEW CWorkbenchHandoff( *this );
    m_photobooth = GUCEF_NEW CPhotoboothMode( *this );
    m_photobooth->SetLimits( m_photoboothLimits );
    if ( !m_photobooth->Initialize( *m_context, m_photoboothHost, GUCEF_NULL != capture ? capture->GetWindow() : GUI::TWindowContextPtr(), *m_backend ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: There is no photobooth" );

    // the window starts in the Catalog; the application switches to the mode of the last session (CWorkbenchApp)
    if ( !m_frame->GetWorkspaces().SwitchTo( CCatalogWorkspace::WorkspaceId ) || !m_catalogWorkspace->IsBuilt() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The Catalog cannot be shown" );
        Shutdown();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_frameListener )
    {
        if ( GUCEF_NULL != m_backend )
            m_backend->RemoveFrameCallback( m_frameListener );
        GUCEF_DELETE m_frameListener;
        m_frameListener = GUCEF_NULL;
    }
    UnsubscribeAllFromObserver();
    m_presenter->Shutdown();
    // the photobooth gives the view back and lets its photo go while everything is still there; its mode first gives back what it
    // borrowed
    if ( GUCEF_NULL != m_photoboothWorkspace && m_photoboothWorkspace->IsActive() )
        m_photoboothWorkspace->OnLeave();
    if ( GUCEF_NULL != m_riggingWorkspace && m_riggingWorkspace->IsActive() )
        m_riggingWorkspace->OnLeave();
    if ( GUCEF_NULL != m_animatorWorkspace && m_animatorWorkspace->IsActive() )
        m_animatorWorkspace->OnLeave();
    if ( GUCEF_NULL != m_effectsWorkspace && m_effectsWorkspace->IsActive() )
        m_effectsWorkspace->OnLeave();
    GUCEF_DELETE m_photobooth;
    m_photobooth = GUCEF_NULL;
    GUCEF_DELETE m_handoff;
    m_handoff = GUCEF_NULL;
    if ( GUCEF_NULL != m_capture )
        m_capture->SetPreferCookedFlag( GUCEF_NULL );
    m_capture = GUCEF_NULL;
    CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( &m_logger );

    // what is being opened is let go of before the views and the stage it would have gone to
    m_loader.Cancel();
    m_loader.Update( 0 );
    m_presenter->m_indexLoader.Cancel();
    m_presenter->m_indexLoader.Update( 0 );
    m_presenter->m_folderSummaryLoader.Cancel();
    m_presenter->m_folderSummaryLoader.Update( 0 );
    m_presenter->m_presentationSummaryLoader.Cancel();
    m_presenter->m_presentationSummaryLoader.Update( 0 );
    m_rigSession.End();
    m_rigSession.SetJobRegistry( GUCEF_NULL );
    m_rigSession.SetChangeSet( GUCEF_NULL );
    // the requests on the working copies end before the change set closes and the service goes
    if ( GUCEF_NULL != m_changes )
        m_changes->Shutdown();
    if ( GUCEF_NULL != m_changesPanel )
        m_changesPanel->SetController( GUCEF_NULL );
    if ( GUCEF_NULL != m_publishForm )
        m_publishForm->SetController( GUCEF_NULL );
    if ( GUCEF_NULL != m_historyForm )
        m_historyForm->SetController( GUCEF_NULL );
    GUCEF_DELETE m_publishForm;     m_publishForm = GUCEF_NULL;
    GUCEF_DELETE m_changesPanel;    m_changesPanel = GUCEF_NULL;
    GUCEF_DELETE m_historyForm;     m_historyForm = GUCEF_NULL;
    GUCEF_DELETE m_changes;         m_changes = GUCEF_NULL;
    m_assetDetails = GUCEF_NULL;
    m_changeSet->SetService( GUCEF_NULL, CWorkbenchChangeSet::LocalServiceKey );
    m_changeSet->Close();
    // the plan and the build of the pack project end while the store and the mounts are there
    if ( GUCEF_NULL != m_packs )
        m_packs->SetPackProject( GUCEF_NULL, false );
    if ( GUCEF_NULL != m_packSession )
    {
        ASSETSTORECONVERTER::CPipelineConverterHook* hook = GUCEF_NULL == m_sources ? GUCEF_NULL : m_sources->GetPipelineHook();
        if ( GUCEF_NULL != hook )
            hook->GetPackProjectOperations().SetOpenProjects( GUCEF_NULL );
        m_packToolHook = GUCEF_NULL;
        m_packToolFolder.Clear();
        m_packSession->Shutdown();
    }
    m_loader.SetJobRegistry( GUCEF_NULL, CORE::CString::Empty );
    m_presenter->m_indexLoader.SetJobRegistry( GUCEF_NULL, CORE::CString::Empty );
    m_activity.Detach();
    if ( GUCEF_NULL != m_reduction )
        m_reduction->MoveHome();
    if ( GUCEF_NULL != m_surfaceInspection )
        m_surfaceInspection->MoveHome();
    // the frame lets go of the workspace before the workspace goes
    if ( GUCEF_NULL != m_frame )
        m_frame->Shutdown();
    GUCEF_DELETE m_catalogWorkspace; m_catalogWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_photoboothWorkspace; m_photoboothWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_importWorkspace; m_importWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_riggingWorkspace; m_riggingWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_animatorWorkspace; m_animatorWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_effectsWorkspace; m_effectsWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_packWorkspace; m_packWorkspace = GUCEF_NULL;
    GUCEF_DELETE m_packSession; m_packSession = GUCEF_NULL;
    m_extraItemActions.clear();
    if ( GUCEF_NULL != m_recentMenu && GUCEF_NULL != m_context )
        m_context->DestroyWidget( m_recentMenu );
    m_recentMenu = GUCEF_NULL;

    if ( GUCEF_NULL != m_viewport )
        m_viewport->SetController( GUCEF_NULL );
    if ( GUCEF_NULL != m_browser )
    {
        m_browser->SetThumbnailProvider( GUCEF_NULL );
        m_browser->SetContentTypeResolver( GUCEF_NULL );
        m_browser->SetItemDecorator( GUCEF_NULL );
    }
    m_presenter->UnloadViews();
    // the view lets go of the render texture and its form
    m_stageView.Shutdown();

    // the connection goes first: its service is let go of by the sources, the transfers and the bulk conversion while they are still there
    GUCEF_DELETE m_storeConnection; m_storeConnection = GUCEF_NULL;
    GUCEF_DELETE m_bulkForm;        m_bulkForm = GUCEF_NULL;
    GUCEF_DELETE m_bulkController;  m_bulkController = GUCEF_NULL;
    GUCEF_DELETE m_syncForm;        m_syncForm = GUCEF_NULL;
    GUCEF_DELETE m_syncController;  m_syncController = GUCEF_NULL;
    GUCEF_DELETE m_serverSettingsForm;          m_serverSettingsForm = GUCEF_NULL;
    GUCEF_DELETE m_serverSettingsController;    m_serverSettingsController = GUCEF_NULL;
    GUCEF_DELETE m_jobsForm;        m_jobsForm = GUCEF_NULL;
    m_jobsOverviewButton = GUCEF_NULL;
    GUCEF_DELETE m_signIn;          m_signIn = GUCEF_NULL;
    GUCEF_DELETE m_sources;         m_sources = GUCEF_NULL;
    GUCEF_DELETE m_folderDialog;    m_folderDialog = GUCEF_NULL;
    GUCEF_DELETE m_archiveDialog;   m_archiveDialog = GUCEF_NULL;
    GUCEF_DELETE m_fileDialog;      m_fileDialog = GUCEF_NULL;
    GUCEF_DELETE m_openStrip;       m_openStrip = GUCEF_NULL;
    m_emptyState = GUCEF_NULL;
    m_menuBar = GUCEF_NULL;
    GUCEF_DELETE m_frame;           m_frame = GUCEF_NULL;
    m_console = GUCEF_NULL;
    GUCEF_DELETE m_transfers;       m_transfers = GUCEF_NULL;
    m_sourcesHost = GUCEF_NULL;
    GUCEF_DELETE m_report;          m_report = GUCEF_NULL;
    GUCEF_DELETE m_uvView;          m_uvView = GUCEF_NULL;
    GUCEF_DELETE m_imageView;       m_imageView = GUCEF_NULL;
    GUCEF_DELETE m_inspector;       m_inspector = GUCEF_NULL;
    m_inspectorHost = GUCEF_NULL;
    m_photoboothHost = GUCEF_NULL;
    GUCEF_DELETE m_timeline;        m_timeline = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    GUCEF_DELETE m_sceneBrowser;    m_sceneBrowser = GUCEF_NULL;
    GUCEF_DELETE m_browser;         m_browser = GUCEF_NULL;
    GUCEF_DELETE m_packs;           m_packs = GUCEF_NULL;
    m_breadcrumb = GUCEF_NULL;
    m_breadcrumbHost = GUCEF_NULL;
    m_packNoticeHost = GUCEF_NULL;
    m_packNoticeLabel = GUCEF_NULL;
    m_packNoticeButton = GUCEF_NULL;
    if ( GUCEF_NULL != m_browser )
        m_browser->SetThumbnailProvider( GUCEF_NULL );
    GUCEF_DELETE m_resourceThumbs;  m_resourceThumbs = GUCEF_NULL;
    GUCEF_DELETE m_thumbnails;      m_thumbnails = GUCEF_NULL;
    m_root = GUCEF_NULL;
    m_formHome = GUCEF_NULL;
    m_centerTabs = GUCEF_NULL;
    GUCEF_DELETE m_rigEditDialog;   m_rigEditDialog = GUCEF_NULL;
    GUCEF_DELETE m_rigAskDialog;    m_rigAskDialog = GUCEF_NULL;
    GUCEF_DELETE m_animation;       m_animation = GUCEF_NULL;
    GUCEF_DELETE m_chainForm;       m_chainForm = GUCEF_NULL;
    m_chainFormHost = GUCEF_NULL;
    m_rigBanner = GUCEF_NULL;
    m_addBone.Shutdown();
    m_addChain.Shutdown();
    if ( GUCEF_NULL != m_weightPaint )
    {
        m_weightPaint->GetTool().SetJobRegistry( GUCEF_NULL );
        m_stageView.GetControllerChain().Remove( &m_weightPaint->GetTool() );
        m_weightPaint->Shutdown();
        GUCEF_DELETE m_weightPaint;
        m_weightPaint = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_surfaceInspection )
    {
        m_surfaceInspection->SetJobRegistry( GUCEF_NULL );
        m_surfaceInspection->Shutdown();
        GUCEF_DELETE m_surfaceInspection;
        m_surfaceInspection = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_reduction )
    {
        m_reduction->SetJobRegistry( GUCEF_NULL );
        m_reduction->Shutdown();
        GUCEF_DELETE m_reduction;
        m_reduction = GUCEF_NULL;
    }
    m_jointEdit.Shutdown();
    // the player and its objects go before the scene of the stage (the animator of the model lets go of its target first)
    if ( GUCEF_NULL != m_effects )
    {
        m_effects->Shutdown();
        m_effects->SetAudio( GUCEF_NULL );
    }
    m_audio.Shutdown();
    m_stage.Shutdown();
    m_context = GUCEF_NULL;
    m_initialized = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_initialized;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::BindStage( void )
{GUCEF_TRACE;

    if ( m_initialized )
        m_stageView.BindStage();
}

/*-------------------------------------------------------------------------*/

EAssetKind
CWorkbenchShell::GetShownKind( void ) const
{GUCEF_TRACE;

    return m_assetContext.GetShownKind();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetShownPath( void ) const
{GUCEF_TRACE;

    return m_assetContext.GetShownPath();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ReportProblem( const CORE::CString& asset, const CORE::CString& message )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: " << asset << ": " << message );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetInspector( const CORE::CDataNode& data, const GUI::CPropertyInspectorForm::TDescriptorMap& descriptors )
{GUCEF_TRACE;

    m_inspector->ClearDescriptors();
    m_inspector->SetDescriptors( descriptors );
    m_inspector->SetDataCopy( data );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshInspector( void )
{GUCEF_TRACE;

    CORE::CDataNode data;
    GUI::CPropertyInspectorForm::TDescriptorMap descriptors;
    switch ( m_assetContext.GetShownKind() )
    {
        case ASSETKIND_MODEL:
        {
            m_model.WriteInspectorData( data );
            m_model.GetInspectorDescriptors( descriptors );
            if ( m_rigSession.IsActive() || m_rigSession.IsLoading() )
            {
                const CRigEditSession::SPlace& place = m_rigSession.GetPlace();
                CORE::CDataNode* rig = data.AddChild( "RigEdit" );
                rig->SetAttribute( "Mode", m_rigSession.IsLoading() ? CORE::CString( "reading the rig" ) : CORE::CString( CRigEditSession::GetModeName( m_rigSession.GetMode() ) ) );
                rig->SetAttribute( "Changes", CORE::UInt32ToString( m_rigSession.GetOperationCount() ) + ( m_rigSession.IsModified() ? ", not saved" : ", saved" ) );
                rig->SetAttribute( "Document", place.documentLocation );
                rig->SetAttribute( "TakesEffect", place.quickLook ? "when the model is converted: Rig, Apply and cook (the model is outside a pack)"
                                                                  : "when the pack is converted again: Rig, Apply and cook" );
                descriptors[ "RigEdit@Mode" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "Pose: test the skinning, nothing is saved. Bind: rig edits (setBind operations)" );
                descriptors[ "RigEdit@Changes" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The rig edits that apply (Ctrl+Z undo, Ctrl+Y redo, Ctrl+S save)" );
                descriptors[ "RigEdit@Document" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The rig edit document: where the edits are saved" );
                descriptors[ "RigEdit@TakesEffect" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithLabel( "Takes effect" ).WithTooltip( "A rig edit changes the source of the cooked output only through a conversion" );
                CORE::CString::StringVector editable;
                m_jointEdit.GetEditableJointProperties( editable );
                for ( size_t i=0; i<editable.size(); ++i )
                {
                    const bool rotation = editable[ i ].HasSubstr( "Rotation" ) >= 0;
                    descriptors[ editable[ i ] ] = GUI::CPropertyRowDescriptor::Text().WithUnit( rotation ? "deg" : "m" )
                        .WithTooltip( rotation ? "Type x, y, z degrees (around X, Y and Z) and press Enter: the joint turns" : "Type x, y, z and press Enter: the joint moves" );
                    if ( editable[ i ].HasSubstr( "ModelPosition" ) >= 0 )
                        descriptors[ editable[ i ] ] = descriptors[ editable[ i ] ].WithLabel( "Model position" );
                }
                // the rig edit comes right after the joint: it says what an edit of the joint does
                CORE::CDataNode ordered( data );
                ordered.DelSubTree();
                const CORE::CDataNode* joint = data.FindChild( "Joint" );
                if ( GUCEF_NULL != joint )
                    ordered.AddChild( *joint );
                ordered.AddChild( *rig );
                for ( const CORE::CDataNode* child = data.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
                    if ( child != joint && child != rig )
                        ordered.AddChild( *child );
                data = ordered;
            }
            if ( !m_presenter->m_sourceText.IsNULLOrEmpty() )
                data.SetAttribute( "Source", m_presenter->m_sourceText );
            break;
        }
        case ASSETKIND_MATERIAL:
        {
            m_presenter->m_material.WriteInspectorData( data );
            m_presenter->m_material.GetInspectorDescriptors( descriptors );
            break;
        }
        case ASSETKIND_SCENE:
        {
            m_presenter->m_scene.WriteInspectorData( data );
            if ( GUCEF_NULL != m_presenter->m_particles )
                m_presenter->m_particles->WriteInspectorData( data );
            if ( !m_presenter->m_sourceText.IsNULLOrEmpty() )
                data.SetAttribute( "Source", m_presenter->m_sourceText );
            break;
        }
        case ASSETKIND_PARTICLE:
        {
            data.SetName( "Particles" );
            data.SetAttribute( "Name", m_assetContext.GetShownPath() );
            if ( GUCEF_NULL != m_presenter->m_particles )
                m_presenter->m_particles->WriteInspectorData( data );
            break;
        }
        case ASSETKIND_IMAGE:
        case ASSETKIND_TEXTURE:
        {
            m_presenter->m_texture.WriteInspectorData( data );
            break;
        }
        case ASSETKIND_FOLDER:
        {
            // the presentation of a pack that has no 3D view of its own: the summary of the pack and what is shown of it
            if ( !m_presenter->m_hasPresentation )
                return;
            m_presenter->m_packSummary.WriteInspectorData( data );
            break;
        }
        default:
        {
            return;
        }
    }
    m_presenter->AppendResourceInspector( data );
    m_presenter->AppendPresentationInspector( data );
    SetInspector( data, descriptors );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowCenterTab( Int32 tab )
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_centerTabs );
    if ( GUCEF_NULL != tabs )
        tabs->SetActiveTab( (UInt32) tab );
    // the viewer of the Catalog shows the same page (the UV layout of a sub mesh, the picture, the 3D view)
    if ( GUCEF_NULL != m_catalogWorkspace && GUCEF_NULL != m_frame && CCatalogWorkspace::WorkspaceId == m_frame->GetWorkspaces().GetActiveId() &&
         CCatalogWorkspace::STATE_VIEWER == m_catalogWorkspace->GetState() && tab >= 0 && tab <= (Int32) CENTERTAB_UV )
    {
        const CCatalogWorkspace::EViewerPage page = CENTERTAB_UV == tab ? CCatalogWorkspace::VIEWERPAGE_UV : ( CENTERTAB_IMAGE == tab ? CCatalogWorkspace::VIEWERPAGE_IMAGE : CCatalogWorkspace::VIEWERPAGE_3D );
        // the page of the scene stays in front while the 3D view of a scene is shown
        if ( CCatalogWorkspace::VIEWERPAGE_3D != page || CCatalogWorkspace::VIEWERPAGE_SCENE != m_catalogWorkspace->GetViewerPage() )
            m_catalogWorkspace->ShowViewerPage( page );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchShell::GetCenterTab( void ) const
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_centerTabs );
    return GUCEF_NULL != tabs ? tabs->GetActiveTab() : -1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetCenterTabTitle( UInt32 index ) const
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_centerTabs );
    return GUCEF_NULL != tabs ? tabs->GetTabTitle( index ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/



void
CWorkbenchShell::SetModelToggles( bool forMaterial )
{GUCEF_TRACE;

    m_toggleForMaterial = forMaterial;
    GUI::CViewportForm::TToggleVector toggles;

    GUI::CViewportForm::TToggle display( CWorkbenchStageView::ToggleDisplay, "Display", "How the surfaces are drawn" );
    CORE::CString unavailableModes;
    for ( UInt32 i=0; i<(UInt32) CModelView::DISPLAYMODE_COUNT; ++i )
    {
        const CModelView::EDisplayMode mode = static_cast< CModelView::EDisplayMode >( i );
        display.choices.push_back( CModelView::GetDisplayModeName( mode ) );
        CORE::CString unavailable;
        if ( !CWorkbenchCapabilityGate::IsDisplayModeAvailable( m_backend, CModelView::IsWeightDisplayMode( mode ) ? STAGEDISPLAYMODE_WEIGHT_COLOURS : STAGEDISPLAYMODE_SHADED,
                                                                CModelView::GetDisplayModeName( mode ), unavailable ) )
            unavailableModes += ( unavailableModes.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ". " ) ) + unavailable;
    }
    // the modes the target cannot show stay in the list; picking one keeps the mode that is shown and says why
    if ( !unavailableModes.IsNULLOrEmpty() )
        display.tooltip += ". Disabled: " + unavailableModes;
    display.choice = forMaterial ? 0 : (Int32) m_model.GetDisplayMode();
    toggles.push_back( display );

    GUI::CViewportForm::TToggle lighting( CWorkbenchStageView::ToggleLighting, "Light", "The light rig" );
    m_preferences->GetLightRigNames( lighting.choices );
    // a toggle without choices would be a check box: there is no list without rigs
    if ( !lighting.choices.empty() )
    {
        lighting.choice = 0;
        toggles.push_back( lighting );
    }

    GUI::CViewportForm::TToggle view( CWorkbenchStageView::ToggleView, "View", "Frame the model, look at it from a fixed side (keys 1 to 4, F) or see four views at once; Custom when the camera left the preset" );
    view.choices.push_back( "Frame" );
    view.choices.push_back( "Front" );
    view.choices.push_back( "Side" );
    view.choices.push_back( "Top" );
    view.choices.push_back( "Three quarter" );
    view.choices.push_back( CViewPresetTracker::GetPresetName( CViewPresetTracker::PRESET_FOUR_VIEWS ) );
    view.choice = m_viewPreset.IsCustom() ? 0 : (Int32) m_viewPreset.GetPreset();
    toggles.push_back( view );
    toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::TogglePhotobooth, "Photobooth", "Photobooth: frame the model, set the background and the lights and take pictures (Ctrl+F12)",
                                                    GUCEF_NULL != m_photobooth && m_photobooth->IsOn() ) );

    if ( forMaterial )
    {
        GUI::CViewportForm::TToggle shape( CWorkbenchStageView::ToggleShape, "Shape", "What the material is shown on" );
        for ( UInt32 i=0; i<(UInt32) CMaterialView::SHAPE_COUNT; ++i )
            shape.choices.push_back( CMaterialView::GetShapeName( static_cast< CMaterialView::EShape >( i ) ) );
        shape.choice = (Int32) m_presenter->m_material.GetShape();
        toggles.push_back( shape );
    }

    toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleGrid, "Grid", "The grid on the ground", m_stage.IsGridVisible() ) );
    toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleAxes, "Axes", "The axes of the world", m_stage.IsAxesVisible() ) );
    toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleBounds, "Bounds", "The bounding box", false ) );
    toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleBloom, "Bloom", "Bloom: values above the threshold glow (HDR emissive, particles with an HDR colour)", m_stage.IsBloomEnabled() ) );
    if ( !forMaterial )
    {
        const CSkeletonOverlay& overlay = m_model.GetSkeletonOverlay();
        if ( overlay.IsAttached() )
        {
            // one toggle for all of the skeleton: the tool bar keeps one row on a wide window
            GUI::CViewportForm::TToggle skeleton( CWorkbenchStageView::ToggleBones, "Skeleton", "The joints and bones of the skeleton. On: the model hides what is inside it; X-ray: they are seen through "
                                                  "the model; Joints: a click selects a joint (Shift adds, Ctrl toggles, Tab switches back). Names and size: in the inspector. "
                                                  "Pose and Bind move the selected joint with the gizmo (W move, E rotate, Q off, X local/world, Ctrl snaps, Esc cancels): Pose tests the "
                                                  "skinning and saves nothing (Rig, Reset pose); Bind moves the joint in its rest pose inside the mesh, a rig edit (Ctrl+Z undo, Ctrl+Y redo, Ctrl+S save); "
                                                  "Paint paints how much each bone moves the mesh (skin weights), with a heat map (Ctrl+Shift+P)" );
            skeleton.choices.push_back( "Off" );
            skeleton.choices.push_back( "On" );
            skeleton.choices.push_back( "X-ray" );
            skeleton.choices.push_back( "Joints" );
            skeleton.choices.push_back( "Pose" );
            skeleton.choices.push_back( "Bind" );
            skeleton.choices.push_back( "Paint" );
            skeleton.choice = GetSkeletonChoice();
            toggles.push_back( skeleton );
        }

        // what the cooked documents beside the mesh give the model
        const CModelRigFeatures& features = m_model.GetRigFeatures();
        if ( features.Has( CModelRigFeatures::FEATURE_CLOTH ) )
            toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleCloth, "Cloth", "The cloth of the model, simulated while a clip plays; off: the mesh as it is skinned",
                                                            features.IsEnabled( CModelRigFeatures::FEATURE_CLOTH ) ) );
        if ( features.Has( CModelRigFeatures::FEATURE_HAIR ) )
            toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleHair, "Hair", "The strands of the groom of the model, as lines", features.IsEnabled( CModelRigFeatures::FEATURE_HAIR ) ) );
        if ( features.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) )
            toggles.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleRigLogic, "Rig logic", "The joints and morph targets that the controls of the rig drive (the inspector sets a control)",
                                                            features.IsEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC ) ) );

        // automatic says what the format of the file gave
        GUI::CViewportForm::TToggle up( CWorkbenchStageView::ToggleUpAxis, "Up", "The axis of the file that points up; automatic: Z for 3D printing files (stl, 3mf, amf), Y for the others" );
        for ( UInt32 i=0; i<(UInt32) CModelView::UPAXIS_COUNT; ++i )
        {
            const CModelView::EUpAxis upAxis = static_cast< CModelView::EUpAxis >( i );
            CORE::CString name = CModelView::GetUpAxisName( upAxis );
            if ( CModelView::UPAXIS_AUTOMATIC == upAxis && m_model.IsLoaded() )
                name += CORE::CString( " (" ) + CModelView::GetUpAxisName( m_model.GetEffectiveUpAxis() ) + ")";
            up.choices.push_back( name );
        }
        up.choice = (Int32) m_model.GetUpAxis();
        toggles.push_back( up );

        GUI::CViewportForm::TToggle place( CWorkbenchStageView::TogglePlacement, "Place", "Where the model stands; automatic: 3D printing files on the grid, the others as authored" );
        for ( UInt32 i=0; i<(UInt32) CModelView::PLACEMENT_COUNT; ++i )
        {
            const CModelView::EPlacement placement = static_cast< CModelView::EPlacement >( i );
            CORE::CString name = CModelView::GetPlacementName( placement );
            if ( CModelView::PLACEMENT_AUTOMATIC == placement && m_model.IsLoaded() )
                name += CORE::CString( " (" ) + CModelView::GetPlacementName( m_model.GetEffectivePlacement() ) + ")";
            place.choices.push_back( name );
        }
        place.choice = (Int32) m_model.GetPlacement();
        toggles.push_back( place );

        GUI::CViewportForm::TToggle uv( CWorkbenchStageView::ToggleUv, "UV", "The texture coordinates of a sub mesh" );
        uv.choices.push_back( "Off" );
        for ( UInt32 i=0; i<m_model.GetSubMeshCount(); ++i )
            uv.choices.push_back( "Submesh " + CORE::UInt32ToString( i ) );
        uv.choice = 0;
        toggles.push_back( uv );
    }
    m_presenter->AddPresentationToggle( toggles );
    m_stageView.SetToggles( toggles );
    ShowViewPresetLabel();
    ShowLightRigLabel();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::FillTimeline( void )
{GUCEF_TRACE;

    GUI::CTimelineForm::TClipVector clips;
    const CModelView::TClipVector& modelClips = m_model.GetClips();
    for ( size_t i=0; i<modelClips.size(); ++i )
        clips.push_back( GUI::CTimelineForm::TClip( modelClips[ i ].name, modelClips[ i ].lengthInMs ) );
    m_timeline->SetClips( clips );
    // the model's own clips start selected, and so does the first pose animation of a model without a skeleton; procedural motion and
    // other sources wait to be chosen
    const CModelAnimator::TSourceVector& sources = m_model.GetAnimator().GetSources();
    if ( !clips.empty() && ( m_model.HasMorphClips() || ( !sources.empty() && CModelAnimator::SOURCEKIND_MODEL_CLIP == sources[ 0 ].kind ) ) )
        m_timeline->SelectClip( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsPackageFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    return ASSETKIND_PACKAGE == CAssetTypeResolver::GetKind( path ) || !CAssetMounter::GetArchiveType( path ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenPackageFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    // a pack of the VFS roots is opened as a folder in place by the VFS (the server opens the packs of a remote store): it is never mounted from this side
    if ( CWorkbenchPackDecorator::IsStorePath( path ) )
        return OpenPackInPlace( path );
    CORE::CString mountPoint;
    // a file of a folder of the disk is mounted from the disk, as the open dialogs do (an archive made from a resource of the VFS needs the
    // resource to be read from several places, which a file read into memory cannot); else the VFS path is the source
    CORE::CString source = path;
    for ( UInt32 i=0; i<m_mounter.GetMountCount(); ++i )
    {
        const CAssetMounter::SMount& mount = m_mounter.GetMount( i );
        if ( mount.adopted || mount.archiveType != VFS::CVFS::FileSystemArchiveTypeName || path.Length() <= mount.mountPoint.Length() + 1 )
            continue;
        if ( path.SubstrFromRange( 0, mount.mountPoint.Length() ) == mount.mountPoint && '/' == path[ mount.mountPoint.Length() ] )
        {
            const CORE::CString onDisk = CAssetMounter::NormalizeDiskPath( mount.source ) + "/" + path.CutChars( mount.mountPoint.Length() + 1, true );
            if ( CORE::FileExists( onDisk ) )
                source = onDisk;
        }
    }
    // a pack that was opened already is the same mount: its presentation is shown again
    if ( !m_mounter.MountUnique( source, mountPoint ) )
    {
        ReportProblem( path, "The package " + path + " cannot be mounted as a pack" );
        return false;
    }
    m_anythingOpened = true;
    UpdateEmptyState();
    m_browser->Refresh();
    ++m_navigatingItself;
    m_browser->NavigateTo( GetVfsRootNameOfPath( mountPoint ), "/" + mountPoint );
    --m_navigatingItself;
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, path, "Opened as " + mountPoint + " in the VFS" );
    m_presenter->OpenPack( mountPoint, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_presenter->OpenAsset( vfsPath ) )
        return false;
    // a request to show an asset (the command line, the console, a script) shows it
    RevealShownAsset();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RevealShownAsset( void )
{GUCEF_TRACE;

    // in the Catalog that is its viewer, not the preview of the grid, which follows the selection of the browser
    if ( GUCEF_NULL != m_catalogWorkspace && GUCEF_NULL != m_frame && CCatalogWorkspace::WorkspaceId == m_frame->GetWorkspaces().GetActiveId() &&
         CCatalogWorkspace::STATE_GRID == m_catalogWorkspace->GetState() && CCatalogWorkspace::IsViewerKind( m_assetContext.GetShownKind() ) )
        m_catalogWorkspace->ShowViewer();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::NoteOpenedRevision( Int64 revision )
{GUCEF_TRACE;

    CRigEditSession::SPlace place;
    const CORE::CString shown = m_assetContext.GetShownPath();
    if ( revision < 0 || shown.IsNULLOrEmpty() || !GetRigEditPlace( shown, place ) || place.servicePath.IsNULLOrEmpty() )
        return;
    m_changeSet->NoteOpenedRevision( place.serviceKey, place.servicePath, revision );
    m_openedRevisionShown = shown;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenAssetInteractive( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    // rig edits and clip changes that were not saved are not dropped without asking: the asset context asks the documents (OnAssetChanging())
    // an effect definition plays over what is shown (the character it is for): no change of the asset
    const EAssetKind openedKind = CAssetTypeResolver::GetKind( CAssetMounter::NormalizePath( vfsPath ) );
    if ( ASSETKIND_EFFECT == openedKind || ASSETKIND_SPECIAL_EFFECT == openedKind || ASSETKIND_AUDIO_EFFECT == openedKind )
        return OpenEffect( vfsPath );
    // a sound plays over what is shown too
    if ( ASSETKIND_AUDIO == openedKind )
        return PlayAudioFile( vfsPath );
    if ( !m_assetContext.RequestChange( vfsPath ) )
        return true;

    if ( IsPackageFile( vfsPath ) )
        return OpenPackageFile( vfsPath );
    if ( !m_asyncOpen )
        return m_presenter->OpenAsset( vfsPath );
    // the result is shown later; true when it was started
    return !m_presenter->OpenAssetAsync( vfsPath ).HasNoFuture();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateImageTabTitle( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_centerTabs )
        return;
    const CORE::CString titles = ASSETKIND_TEXTURE == m_assetContext.GetShownKind() ? CORE::CString( "3D\nTexture\nUV layout" ) : CORE::CString( "3D\nImage\nUV layout" );
    if ( titles != m_centerTabs->GetProperty( GUI::EWidgetProperty_Tabs ) )
        m_centerTabs->SetProperty( GUI::EWidgetProperty_Tabs, titles );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowUvLayout( Int32 subMesh )
{GUCEF_TRACE;

    if ( subMesh < 0 )
    {
        m_uvView->SetImage( GUCEF_NULL );
        ShowCenterTab( CENTERTAB_3D );
        return;
    }
    IMAGE::TPixelMapPtr layout;
    if ( !m_model.RenderUvLayout( (UInt32) subMesh, 1024, layout ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Sub mesh " << subMesh << " has no texture coordinates to show" );
        m_uvView->SetImage( GUCEF_NULL );
        return;
    }
    m_uvImage.Assign( layout );
    m_uvView->SetImage( &m_uvImage );
    m_uvView->FitToView();
    ShowCenterTab( CENTERTAB_UV );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdatePackActions();
    // the files of the computer are opened by a double click: a click on one of them does not mount its folder
    if ( LocalFilesRootName == m_browser->GetCurrentRootName() )
        return;
    const GUI::CContentBrowserForm::TInt32Vector selection = m_browser->GetSelection();
    if ( 1 != selection.size() )
        return;
    const GUI::CContentBrowserForm::TItem& item = m_browser->GetListedItem( (UInt32) selection[ 0 ] );
    // the summary of a folder that was selected before is not what the inspector is to show any more
    m_presenter->m_folderSummaryLoader.Cancel();
    if ( ResourcesRootName == m_browser->GetCurrentRootName() )
    {
        // a resource is shown where it is in the pack; a group is summarised
        if ( item.isDirectory )
        {
            m_presenter->ShowResourceFolderSummary( item.path );
            return;
        }
        ASSETCONVERTER::CPackIndexResource resource;
        if ( !m_presenter->GetResourceOfPath( item.path, resource ) )
            return;
        m_selectedResource = resource;
        m_selectedResourcePath = CAssetMounter::NormalizePath( m_resourceView->GetVfsPathOf( resource ) );
        m_hasSelectedResource = true;
        if ( !CAssetTypeResolver::HasView( m_selectedResourcePath ) || m_selectedResourcePath == m_assetContext.GetShownPath() )
        {
            if ( m_selectedResourcePath == m_assetContext.GetShownPath() )
                RefreshInspector();
            return;
        }
        OpenAssetInteractive( m_selectedResourcePath );
        return;
    }
    if ( item.isDirectory )
    {
        m_presenter->ShowFolderSummary( item.path );
        return;
    }
    if ( item.isDirectory || !CAssetTypeResolver::HasView( item.path ) )
        return;
    if ( CAssetMounter::NormalizePath( item.path ) == m_assetContext.GetShownPath() )
    {
        // it stays: the presentation of its pack that is still loading does not take its place
        m_presenter->KeepShown();
        return;
    }
    // a model of a pack of the remote store: a click never reads the original, which the remote store has not handed over to this computer. A model
    // with current cooked output is shown from it (its cooked files are fetched); one that has to be converted first says that its double click does that
    if ( IsVfsRootName( m_browser->GetCurrentRootName() ) && CWorkbenchPackDecorator::IsModelPath( item.path ) && CWorkbenchPackDecorator::IsRemoteStorePath( item.path ) )
    {
        CWorkbenchPackDecorator::TModelInfo info;
        const CORE::CString model = "/" + CAssetMounter::NormalizePath( item.path );
        if ( GUCEF_NULL != m_packs && !m_modelConversion.IsBusy( model ) && !( MODELPHASE_FETCHING == m_modelPhase && model == m_modelPath ) )
        {
            if ( m_packs->GetModelInfo( model, info ) )
                PreviewModel( model, info );
            else
            {
                // not known yet: worked out on a thread of a pool, the preview follows when it is
                m_modelPath = model;
                m_modelPhase = MODELPHASE_STATE_PREVIEW;
                m_packs->RequestModelState( model, false );
            }
        }
        return;
    }
    OpenAssetInteractive( item.path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserFolderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_resourceThumbs )
        m_resourceThumbs->SetResourceMode( ResourcesRootName == m_browser->GetCurrentRootName() );
    RefreshBreadcrumb();
    UpdatePackActions();
    if ( !m_packNoticePath.IsNULLOrEmpty() && CAssetMounter::NormalizePath( m_browser->GetCurrentDirectory() ) == CAssetMounter::NormalizePath( m_packNoticePath ) )
        HidePackNotice();

    // entering the root of a pack (the double click on it) is the request for its presentation, whatever the switch says; the places the
    // shell navigates to itself are no request
    const CORE::TCloneableString* entered = static_cast< const CORE::TCloneableString* >( eventData );
    if ( 0 == m_navigatingItself && GUCEF_NULL != entered && IsVfsRootName( m_browser->GetCurrentRootName() ) )
    {
        const CORE::CString folder = CAssetMounter::NormalizePath( entered->GetData() );
        CAssetMounter::SMount mount;
        CORE::CString relative;
        // (the root of a location of a store is the whole store, not a pack)
        if ( !folder.IsNULLOrEmpty() && m_mounter.FindMount( folder, mount, relative ) && relative.IsNULLOrEmpty() && !mount.storeLocation && folder != m_presenter->m_packRoot )
            m_presenter->OpenPack( folder, true );
    }
    // going from the files of the computer to the mounts or back changes how the files are listed; within a root the choice of the user stays
    if ( m_browserRoot == m_browser->GetCurrentRootName() )
        return;
    m_browserRoot = m_browser->GetCurrentRootName();
    m_browser->SetViewMode( LocalFilesRootName != m_browserRoot && ResourcesRootName != m_browserRoot && GUCEF_NULL != m_thumbnails ? GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS : GUI::CContentBrowserForm::VIEWMODE_DETAILS );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path )
        return;
    if ( LocalFilesRootName == m_browser->GetCurrentRootName() )
    {
        // an archive or pack is entered like a folder, an asset is shown where the browser is
        OpenLocation( path->GetData(), CAssetOpener::OPENKIND_ARCHIVE == CAssetOpener::Classify( path->GetData() ) );
        return;
    }
    if ( ResourcesRootName == m_browser->GetCurrentRootName() )
    {
        // a double click on a resource opens it where it is in the pack
        ASSETCONVERTER::CPackIndexResource resource;
        if ( !m_presenter->GetResourceOfPath( path->GetData(), resource ) )
            return;
        m_selectedResource = resource;
        m_selectedResourcePath = CAssetMounter::NormalizePath( m_resourceView->GetVfsPathOf( resource ) );
        m_hasSelectedResource = true;
        if ( m_selectedResourcePath == m_assetContext.GetShownPath() )
            return;
        OpenAssetInteractive( m_selectedResourcePath );
        return;
    }
    // a pack file of the VFS roots opens as a folder (in place) and is entered, whatever state it is in
    if ( IsVfsRootName( m_browser->GetCurrentRootName() ) && ActivatePack( path->GetData() ) )
        return;
    // a model of a pack of a store: its badge says what the double click does (show the cooked output, or convert it first)
    if ( IsVfsRootName( m_browser->GetCurrentRootName() ) && ActivateModel( path->GetData() ) )
        return;
    if ( CAssetMounter::NormalizePath( path->GetData() ) == m_assetContext.GetShownPath() )
        return;
    OpenAssetInteractive( path->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshSceneBrowser( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneBrowser )
        return;
    if ( SkeletonRootName == m_sceneBrowser->GetCurrentRootName() )
    {
        const CORE::TFileSystemAccessPtr tree = m_model.GetSkeletonOverlay().GetJointTree();
        const CORE::CString directory = m_sceneBrowser->GetCurrentDirectory();
        CORE::CString left = directory;
        while ( !tree.IsNULL() && !left.IsNULLOrEmpty() && "/" != left )
        {
            CORE::TFileSystemIteratorPtr iterator;
            if ( CORE::FILESYSTEMACCESS_SUCCESS == tree->TryGetFileSystemIterator( left, iterator ) )
                break;
            // the folder above: what is before the last separator that does not end the path
            const char* const text = left.C_String();
            UInt32 end = left.ByteSize() - 1;
            if ( end > 0 && '/' == text[ end-1 ] )
                --end;
            while ( end > 0 && '/' != text[ end-1 ] )
                --end;
            const CORE::CString above( text, end > 0 ? end-1 : 0 );
            left = above;
        }
        if ( left != directory )
        {
            // up to a folder that is still there; the tree of folders is read again below, it holds the joint that went
            m_syncingJointTree = true;
            m_sceneBrowser->NavigateTo( SkeletonRootName, left );
            m_sceneBrowser->Refresh();
            m_syncingJointTree = false;
            return;
        }
    }
    m_sceneBrowser->Refresh();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSceneFolderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != path && ASSETKIND_MODEL == m_assetContext.GetShownKind() && !m_syncingJointTree && SkeletonRootName == m_sceneBrowser->GetCurrentRootName() )
    {
        // a joint folder that is opened in the bone tree is the joint that is selected
        CORE::CString::StringVector paths;
        paths.push_back( path->GetData() );
        SelectJointsOfTree( paths );
        return;
    }
    if ( GUCEF_NULL == path || ASSETKIND_SCENE != m_assetContext.GetShownKind() )
        return;
    if ( m_presenter->m_scene.Select( path->GetData() ) )
        RefreshInspector();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSceneSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
    {
        if ( !m_syncingJointTree && SkeletonRootName == m_sceneBrowser->GetCurrentRootName() )
            SelectJointsOfTree( m_sceneBrowser->GetSelectedPaths() );
        return;
    }
    if ( ASSETKIND_SCENE != m_assetContext.GetShownKind() )
        return;
    const CORE::CString::StringVector paths = m_sceneBrowser->GetSelectedPaths();
    if ( 1 == paths.size() && m_presenter->m_scene.Select( paths[ 0 ] ) )
        RefreshInspector();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnToggleChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CViewportForm::TToggleChangedEventData* change = static_cast< const GUI::CViewportForm::TToggleChangedEventData* >( eventData );
    if ( GUCEF_NULL == change )
        return;
    const GUI::CViewportForm::TToggleChange& toggle = change->GetData();
    if ( CWorkbenchStageView::TogglePhotobooth == toggle.id )
    {
        if ( GUCEF_NULL != m_photobooth )
            m_photobooth->SetOn( toggle.checked );
        return;
    }
    // what changes the scene ends a photo that is being rendered of it (the camera may be moved: the photo has its own)
    if ( GUCEF_NULL != m_photobooth && !( CWorkbenchStageView::ToggleView == toggle.id ) && !( CWorkbenchStageView::ToggleGrid == toggle.id ) && !( CWorkbenchStageView::ToggleAxes == toggle.id ) && !( CWorkbenchStageView::ToggleLighting == toggle.id ) )
        m_photobooth->OnSceneChanging();
    if ( CWorkbenchStageView::ToggleDisplay == toggle.id )
    {
        // the display modes are of a model (a material is drawn on a shape of Ogre, which takes them as well)
        CModelView& view = ASSETKIND_MATERIAL == m_assetContext.GetShownKind() ? m_presenter->m_material.GetPreview() : m_model;
        const CModelView::EDisplayMode displayMode = static_cast< CModelView::EDisplayMode >( toggle.choice );
        CORE::CString unavailable;
        if ( !CWorkbenchCapabilityGate::IsDisplayModeAvailable( m_backend, CModelView::IsWeightDisplayMode( displayMode ) ? STAGEDISPLAYMODE_WEIGHT_COLOURS : STAGEDISPLAYMODE_SHADED,
                                                                CModelView::GetDisplayModeName( displayMode ), unavailable ) )
        {
            // the toggle keeps the mode that is shown
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << unavailable );
            SetModelToggles( m_toggleForMaterial );
            return;
        }
        view.SetDisplayMode( displayMode );
    }
    else
    if ( CWorkbenchStageView::ToggleLighting == toggle.id )
    {
        CORE::CString::StringVector rigNames;
        m_preferences->GetLightRigNames( rigNames );
        if ( toggle.choice >= 0 && (size_t) toggle.choice < rigNames.size() )
            ApplyLightRig( rigNames[ toggle.choice ] );
    }
    else
    if ( CWorkbenchStageView::ToggleView == toggle.id )
    {
        // the label that the shell put there itself (Custom, or the preset the camera came back to) is no choice of the user
        if ( m_updatingViewLabel || toggle.choice < 0 || toggle.choice >= (Int32) CViewPresetTracker::PRESET_COUNT )
            return;
        m_viewPreset.Apply( static_cast< CViewPresetTracker::EPreset >( toggle.choice ), m_controller );
        ApplyViewLayout();
    }
    else
    if ( CWorkbenchStageView::TogglePresentation == toggle.id )
    {
        // the first choice puts the default back, the others are the kinds the pack offers; what the shell put there itself is no choice
        if ( m_updatingViewLabel || m_presenter->m_packRoot.IsNULLOrEmpty() )
            return;
        if ( 0 == toggle.choice )
            m_presenter->ResetPackPresentation();
        else
        if ( toggle.choice > 0 && (size_t) toggle.choice <= m_presenter->m_offered.size() )
            m_presenter->ShowPackPresentation( m_presenter->m_packRoot, CPackPresentation::GetKindId( m_presenter->m_offered[ (size_t) toggle.choice - 1 ] ), true );
        return;
    }
    else
    if ( CWorkbenchStageView::ToggleGrid == toggle.id )
        m_stage.SetGridVisible( toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleAxes == toggle.id )
        m_stage.SetAxesVisible( toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleBloom == toggle.id )
        m_stage.SetBloomEnabled( toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleCloth == toggle.id )
        m_model.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_CLOTH, toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleHair == toggle.id )
        m_model.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_HAIR, toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleRigLogic == toggle.id )
        m_model.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC, toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleBounds == toggle.id )
        ( ASSETKIND_MATERIAL == m_assetContext.GetShownKind() ? m_presenter->m_material.GetPreview() : m_model ).SetBoundsVisible( toggle.checked );
    else
    if ( CWorkbenchStageView::ToggleBones == toggle.id && CWorkbenchStageView::SKELETONCHOICE_PAINT == toggle.choice )
    {
        StartWeightPaint();
        UpdateRigEditState();
        m_stage.MarkDirty();
        return;
    }
    // another choice of the skeleton ends painting first
    if ( CWorkbenchStageView::ToggleBones == toggle.id && GUCEF_NULL != m_weightPaint && m_weightPaint->IsOn() )
        StopWeightPaint();
    if ( CWorkbenchStageView::ToggleBones == toggle.id && ( CWorkbenchStageView::SKELETONCHOICE_POSE == toggle.choice || CWorkbenchStageView::SKELETONCHOICE_BIND == toggle.choice ) )
    {
        StartJointEdit( CWorkbenchStageView::SKELETONCHOICE_BIND == toggle.choice ? CRigEditSession::MODE_BIND : CRigEditSession::MODE_POSE );
        UpdateRigEditState();
    }
    else
    if ( CWorkbenchStageView::ToggleBones == toggle.id && ( m_rigSession.IsActive() || m_rigSession.IsLoading() ) && !StopJointEdit( true ) )
    {
        // the dialog asks about the rig edits first: the toggle stays at the joint edit
        UpdateRigEditState();
    }
    else
    if ( CWorkbenchStageView::ToggleBones == toggle.id )
    {
        if ( CWorkbenchStageView::SKELETONCHOICE_JOINTS == toggle.choice )
            SetJointSelectMode( true );
        else
        {
            m_jointPick.SetActive( false );
            if ( toggle.choice > CWorkbenchStageView::SKELETONCHOICE_OFF )
                m_model.GetSkeletonOverlay().SetXRay( CWorkbenchStageView::SKELETONCHOICE_XRAY == toggle.choice );
            m_model.SetSkeletonVisible( toggle.choice > CWorkbenchStageView::SKELETONCHOICE_OFF );
        }
    }
    else
    if ( CWorkbenchStageView::ToggleUpAxis == toggle.id || CWorkbenchStageView::TogglePlacement == toggle.id )
    {
        if ( CWorkbenchStageView::ToggleUpAxis == toggle.id )
            m_model.SetUpAxis( static_cast< CModelView::EUpAxis >( toggle.choice ) );
        else
            m_model.SetPlacement( static_cast< CModelView::EPlacement >( toggle.choice ) );
        // the model moved: look at it again
        m_model.FrameInController( m_controller );
        m_model.Update( m_controller );
        m_stage.ApplyController( m_controller );
    }
    else
    if ( CWorkbenchStageView::ToggleUv == toggle.id )
        ShowUvLayout( toggle.choice - 1 );
    else
    if ( CWorkbenchStageView::ToggleShape == toggle.id )
    {
        m_presenter->m_material.SetShape( static_cast< CMaterialView::EShape >( toggle.choice ) );
        m_presenter->m_material.GetPreview().FrameInController( m_controller );
        RefreshInspector();
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnClipSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableInt32* index = static_cast< const CORE::TCloneableInt32* >( eventData );
    if ( GUCEF_NULL != index && ASSETKIND_MODEL == m_assetContext.GetShownKind() )
    {
        m_model.SelectClip( index->GetData() );
        if ( GUCEF_NULL != m_animation )
            m_animation->OnSourceSelected();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnTimeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a photo is being taken: the pose and the particles stay as they are until it is done
    if ( m_stage.IsCaptureFrozen() )
        return;
    const GUI::CTimelineForm::TTimeChangedEventData* change = static_cast< const GUI::CTimelineForm::TTimeChangedEventData* >( eventData );
    // the effect clip of the effect preview: the selected effect on its own time line
    if ( GUCEF_NULL != change && GUCEF_NULL != m_effects && m_effects->HasOwnClip() )
    {
        m_effects->OnTimelineTime( change->GetData().timeInMs, !change->GetData().scrubbed && m_timeline->IsPlaying(), m_timeline->GetClipLength() );
        m_stage.MarkDirty();
        return;
    }
    if ( GUCEF_NULL != change && m_presenter->m_particleClip )
    {
        // the particles follow the time line: on while it plays (also across a loop), from the start after a scrub or a
        // change while it does not play
        const UInt32 timeInMs = change->GetData().timeInMs;
        if ( change->GetData().scrubbed || !m_timeline->IsPlaying() )
            m_presenter->m_particles->SetTime( 0.001f * (Float32) timeInMs );
        else
        if ( timeInMs >= m_presenter->m_particleTimeInMs )
            m_presenter->m_particles->Advance( 0.001f * (Float32) ( timeInMs - m_presenter->m_particleTimeInMs ) );
        else
            m_presenter->m_particles->Advance( 0.001f * (Float32) ( m_timeline->GetClipLength() - m_presenter->m_particleTimeInMs + timeInMs ) );
        m_presenter->m_particleTimeInMs = timeInMs;
        m_stage.MarkDirty();
        if ( timeInMs < m_presenter->m_particleInspectorMs || timeInMs >= m_presenter->m_particleInspectorMs + 500 )
        {
            m_presenter->m_particleInspectorMs = timeInMs;
            RefreshInspector();
        }
        return;
    }
    // while the time line plays a graph runs on from the time before; a scrub or a step is evaluated from the start
    if ( GUCEF_NULL != change && ASSETKIND_MODEL == m_assetContext.GetShownKind() )
    {
        const bool continuous = !change->GetData().scrubbed && m_timeline->IsPlaying();
        m_model.SetClipTime( change->GetData().timeInMs, continuous );
        // the effects follow the clip of the model: those of its clip events and the selected one of the effect preview
        if ( GUCEF_NULL != m_effects )
            m_effects->OnTimelineTime( change->GetData().timeInMs, continuous, m_timeline->GetClipLength() );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnPlayStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableBool* playing = static_cast< const CORE::TCloneableBool* >( eventData );
    if ( GUCEF_NULL != playing && m_presenter->m_particleClip )
        m_presenter->m_particles->SetPlaying( playing->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->OnSceneChanging();

    const GUI::CPropertyInspectorForm::TPropertyChangedEventData* change = static_cast< const GUI::CPropertyInspectorForm::TPropertyChangedEventData* >( eventData );
    if ( GUCEF_NULL == change )
        return;
    const GUI::CPropertyInspectorForm::TPropertyChange& property = change->GetData();
    if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
    {
        // the Joint page edits the joint while a joint edit runs
        CORE::CString message;
        CORE::CString::StringVector editable;
        m_jointEdit.GetEditableJointProperties( editable );
        bool jointEdit = false;
        for ( size_t i=0; i<editable.size() && !jointEdit; ++i )
            jointEdit = editable[ i ] == property.path;
        if ( jointEdit )
        {
            if ( !m_jointEdit.ApplyJointProperty( property.path, property.newValue, message ) )
                m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The joint was not changed", message );
            RefreshInspector();
        }
        else
            m_model.ApplyProperty( property.path, property.newValue );
    }
    else
    if ( ASSETKIND_MATERIAL == m_assetContext.GetShownKind() )
        m_presenter->m_material.ApplyProperty( property.path, property.newValue );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::InitializeSources( const CAssetSourcesSettings& settings )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL != m_sources )
        return false;
    m_sources = GUCEF_NEW CAssetSourcesPane( m_mounter );
    m_sources->SetCookTarget( GetCookTarget() );
    const bool opened = m_sources->Open( settings );
    if ( !m_sources->Initialize( *m_context, m_sourcesHost, m_inspector, m_transfers, m_thumbnails ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The asset sources cannot be shown" );
        GUCEF_DELETE m_sources;
        m_sources = GUCEF_NULL;
        return false;
    }
    TEventCallback assetCallback( this, &CWorkbenchShell::OnSourcesAssetOpenRequested );
    SubscribeTo( m_sources, CAssetSourcesPane::AssetOpenRequestedEvent, assetCallback );
    TEventCallback folderCallback( this, &CWorkbenchShell::OnSourcesFolderOpenRequested );
    SubscribeTo( m_sources, CAssetSourcesPane::FolderOpenRequestedEvent, folderCallback );
    TEventCallback remoteOpenFailedCallback( this, &CWorkbenchShell::OnSourcesRemoteOpenFailed );
    SubscribeTo( m_sources, CAssetSourcesPane::RemoteOpenFailedEvent, remoteOpenFailedCallback );

    // the files of a remote store: the fetches are operations of the activity indicator and jobs of the jobs list, the pictures come from the service
    m_sources->SetFeedback( &m_activity, &m_jobRegistry );
    {
        CORE::CString remoteCache = m_packCacheFolder;
        if ( remoteCache.Length() > 6 && "_packs" == remoteCache.SubstrFromRange( remoteCache.Length() - 6, remoteCache.Length() ) )
            remoteCache = remoteCache.SubstrFromRange( 0, remoteCache.Length() - 6 ) + "_remote";
        else
        if ( remoteCache.Length() > 6 && "/packs" == remoteCache.SubstrFromRange( remoteCache.Length() - 6, remoteCache.Length() ) )
            remoteCache = remoteCache.SubstrFromRange( 0, remoteCache.Length() - 6 ) + "/remote";
        m_sources->SetRemoteCacheFolder( remoteCache );
        m_sources->SetRemoteMountPrefix( CAssetMounter::RemoteStoreRoot );
    }
    if ( GUCEF_NULL != m_thumbnails )
        m_thumbnails->SetRemoteSource( m_sources->GetRemoteThumbnails() );
    TEventCallback remoteChangedCallback( this, &CWorkbenchShell::OnSourcesRemoteContentChanged );
    SubscribeTo( m_sources, CAssetSourcesPane::RemoteContentChangedEvent, remoteChangedCallback );

    // the sign in of the online stores: the forms and the routing of the buttons of the page
    m_signIn = GUCEF_NEW CWorkbenchSignIn();
    if ( m_signIn->Initialize( *m_context, m_report, m_credentials ) )
    {
        m_signIn->SetAuthManager( m_authManager );
        TEventCallback signInCallback( this, &CWorkbenchShell::OnSourcesSignInRequested );
        SubscribeTo( m_sources, CAssetSourcesPane::SignInRequestedEvent, signInCallback );
        TEventCallback settingsCallback( this, &CWorkbenchShell::OnSourcesSignInSettingsRequested );
        SubscribeTo( m_sources, CAssetSourcesPane::SignInSettingsRequestedEvent, settingsCallback );
        TEventCallback expiredCallback( this, &CWorkbenchShell::OnSourcesSessionExpired );
        SubscribeTo( m_sources, CAssetSourcesPane::SessionExpiredEvent, expiredCallback );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The sign in of the online stores cannot be shown" );
        GUCEF_DELETE m_signIn;
        m_signIn = GUCEF_NULL;
    }
    InitializeStoreConnection( GUCEF_NULL != m_credentials ? &m_credentials->GetSessionStore() : GUCEF_NULL );
    TEventCallback releasingCallback( this, &CWorkbenchShell::OnSourcesRemoteFilesReleasing );
    SubscribeTo( m_sources, CAssetSourcesPane::RemoteFilesReleasingEvent, releasingCallback );
    if ( GUCEF_NULL != m_credentials )
        m_packSession->SetCredentialStore( &m_credentials->GetSessionStore() );
    AttachJobs();
    return opened;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetCredentials( CWorkbenchCredentials* credentials )
{GUCEF_TRACE;

    m_credentials = credentials;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetAuthManager( AUTH::CAuthManager* manager )
{GUCEF_TRACE;

    m_authManager = manager;
    if ( GUCEF_NULL != m_signIn )
        m_signIn->SetAuthManager( manager );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesAssetOpenRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path )
        return;
    // the cooked files of a model that was double clicked are in the cache: the model opens, from its cooked output
    if ( MODELPHASE_FETCHING == m_modelPhase && "/" + CAssetMounter::NormalizePath( path->GetData() ) == m_modelPath )
    {
        const CORE::CString model = m_modelPath;
        m_modelPhase = MODELPHASE_NONE;
        ClearViewMessage();
        if ( GUCEF_NULL != m_packs )
        {
            // the cooked files are in the cache now, and the lists of their folders are known: the resource group that holds them is made again from that, so
            // that it sees what was added to the folders since it was made (the models of a pack that were opened before)
            CCookedOutputResolver::SCookedOutput cooked;
            if ( m_packs->GetModelCookedOutput( model, cooked ) && !cooked.cookedFolder.IsNULLOrEmpty() )
            {
                GUCEF::set< CORE::CString > folders;
                for ( size_t f=0; f<cooked.files.size(); ++f )
                {
                    const Int32 slash = cooked.files[ f ].HasChar( '/', false );
                    if ( slash > 0 )
                        folders.insert( CAssetMounter::NormalizePath( cooked.files[ f ].SubstrFromRange( 0, (UInt32) slash ) ) );
                }
                CORE::CString::StringVector folderList;
                for ( GUCEF::set< CORE::CString >::const_iterator i = folders.begin(); i != folders.end(); ++i )
                    folderList.push_back( *i );
                // the group is destroyed with what Ogre loaded from it: the model that is shown from it goes first, the next one is opened below
                m_presenter->UnloadViews();
                m_mounter.InvalidateResourceGroup( cooked.mainFile );
                m_mounter.AdoptRemotePack( CAssetMounter::NormalizePath( cooked.cookedFolder ), folderList );
            }
            m_packs->RequestModelState( model, false );
        }
        OpenModelInBackground( model );
        return;
    }
    m_presenter->OpenAsset( path->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesRemoteContentChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // folders and files of a remote store arrived: the folder of the content browser is read again
    if ( GUCEF_NULL != m_browser )
        m_browser->Refresh();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesFolderOpenRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path || GUCEF_NULL == m_browser )
        return;
    m_anythingOpened = true;
    UpdateEmptyState();
    m_browser->Refresh();
    m_browser->NavigateTo( GetVfsRootNameOfPath( path->GetData() ), "/" + path->GetData() );
    // the folder is shown where the browser is: the grid of the Catalog, when the request is of the person in Import and Conversion
    // (the folder of a pack it opens) or in the Catalog; the requests of an open that a handoff to another mode started stay there
    const CORE::CString activeId = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActiveId() : CORE::CString::Empty;
    if ( CImportWorkspace::WorkspaceId == activeId || CCatalogWorkspace::WorkspaceId == activeId )
        ShowCatalogGrid();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesSignInRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the route of the kind of the store (a browser window for a web session, the sign in service of gucefAUTH) is the business of CWorkbenchSignIn
    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != storeId && GUCEF_NULL != m_signIn )
        m_signIn->SignIn( storeId->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesSignInSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != storeId && GUCEF_NULL != m_signIn )
        m_signIn->OpenSettings( storeId->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesSessionExpired( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != storeId && GUCEF_NULL != m_signIn )
        m_signIn->OnSessionExpired( storeId->GetData() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetEmptyStateText( void )
{GUCEF_TRACE;

    static const CORE::CString text = "Open a folder, archive or pack to start: use the buttons on the Content tab, press Ctrl+O, or start the workbench with a path.";
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsEmptyStateShown( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_emptyState && m_emptyState->IsVisible();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateEmptyState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_emptyState )
        m_emptyState->SetVisibility( !m_viewMessage.IsNULLOrEmpty() || ( !m_anythingOpened && ASSETKIND_OTHER == m_assetContext.GetShownKind() ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetRecentLocations( GUI::CRecentLocations* recent )
{GUCEF_TRACE;

    m_recent = GUCEF_NULL != recent ? recent : &m_ownRecent;
    if ( GUCEF_NULL != m_openStrip )
        m_openStrip->SetRecentLocations( m_recent );
}

/*-------------------------------------------------------------------------*/

GUI::CRecentLocations*
CWorkbenchShell::GetRecentLocations( void ) const
{GUCEF_TRACE;

    return m_recent;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenLocation( const CORE::CString& diskPath, bool showInBrowser )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;

    CAssetOpener opener( m_mounter );
    CAssetOpener::SOpenResult result;
    if ( !opener.Open( diskPath, result ) )
    {
        ReportProblem( diskPath, result.problem );
        // a place that is gone is not offered again
        m_recent->Remove( diskPath );
        return false;
    }
    m_recent->Add( result.diskPath );
    m_anythingOpened = true;
    UpdateEmptyState();

    // folders and archives are shown in the VFS root of the browser, which lists the new mount
    const bool isFile = CAssetOpener::OPENKIND_FILE == result.kind;
    if ( showInBrowser || !isFile )
    {
        m_browser->Refresh();
        ++m_navigatingItself;
        m_browser->NavigateTo( GetVfsRootNameOfPath( result.vfsFolder ), "/" + result.vfsFolder );
        --m_navigatingItself;
    }
    if ( isFile )
        return OpenAssetInteractive( result.vfsAsset );
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, result.diskPath, "Opened as " + result.mountPoint + " in the VFS" );
    // a pack that is recognised shows what it is without more clicks, unless the user switched that off
    m_presenter->OpenPack( result.vfsFolder, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenVfsSelection( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    // chosen in the VFS root of a dialog: it is mounted already
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    if ( path.IsNULLOrEmpty() )
        return false;
    m_anythingOpened = true;
    if ( IsPackageFile( path ) )
        return OpenPackageFile( path );
    if ( CAssetTypeResolver::HasView( path ) )
    {
        const Int32 slash = path.HasChar( '/', false );
        const CORE::CString folder = slash > 0 ? "/" + path.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString( "/" );
        m_browser->NavigateTo( GetVfsRootNameOfPath( folder ), folder );
        return OpenAssetInteractive( path );
    }
    ++m_navigatingItself;
    m_browser->NavigateTo( GetVfsRootNameOfPath( path ), "/" + path );
    --m_navigatingItself;
    UpdateEmptyState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsOpenDialogShown( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL != m_folderDialog && m_folderDialog->IsOpen() ) ||
           ( GUCEF_NULL != m_archiveDialog && m_archiveDialog->IsOpen() ) ||
           ( GUCEF_NULL != m_fileDialog && m_fileDialog->IsOpen() );
}

/*-------------------------------------------------------------------------*/

GUI::CFileSystemDialogForm*
CWorkbenchShell::MakeOpenDialog( const CORE::CString& kind )
{GUCEF_TRACE;

    GUI::CFileSystemDialogForm* dialog = GUCEF_NULL;
    if ( FolderDialogKind == kind )
        dialog = GUCEF_NEW GUI::CDirectoryOpenDialogForm( m_context );
    else
        dialog = GUCEF_NEW GUI::CFileOpenDialogForm( m_context );

    // the files of the computer first, then the mounts; nothing is changed by what is chosen
    CORE::CString home;
    if ( !CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home ) )
        home.Clear();
    dialog->AddRoot( LocalFilesRootName, CORE::TFileSystemAccessPtr( GUCEF_NEW CORE::CNativeFileSystemAccess( LocalFilesRootName ) ), home );
    dialog->AddRoot( VfsRootName, MakeLocalVfsAccess() );
    dialog->AddRoot( RemoteVfsRootName, MakeRemoteVfsAccess() );
    GUI::CFileSystemDialogForm::TOptions& options = dialog->GetOptions();
    options.readOnly = true;
    options.mustExist = true;
    options.multiSelect = false;
    options.initialRoot = LocalFilesRootName;

    if ( FolderDialogKind == kind )
    {
        options.title = "Open a folder";
        options.acceptLabel = "Open folder";
    }
    else
    if ( ArchiveDialogKind == kind )
    {
        options.title = "Open an archive or pack";
        options.acceptLabel = "Open";
        options.includeAllFilesType = true;
        CORE::CString::StringVector archives;
        CAssetOpener::GetArchivePatterns( archives );
        dialog->AddFileType( "Archives and packs", archives );
    }
    else
    {
        options.title = "Open a file";
        options.acceptLabel = "Open";
        options.includeAllFilesType = true;
        CORE::CString::StringVector supported, models, textures, archives;
        CAssetOpener::GetSupportedPatterns( supported );
        CAssetOpener::GetModelPatterns( models );
        CAssetOpener::GetTexturePatterns( textures );
        CAssetOpener::GetArchivePatterns( archives );
        dialog->AddFileType( "All supported", supported );
        dialog->AddFileType( "3D models, scenes and materials", models );
        dialog->AddFileType( "Images and textures", textures );
        dialog->AddFileType( "Archives and packs", archives );
    }

    if ( !dialog->Build() )
    {
        GUCEF_DELETE dialog;
        return GUCEF_NULL;
    }
    TEventCallback acceptedCallback( this, &CWorkbenchShell::OnOpenDialogAccepted );
    SubscribeTo( dialog, GUI::CFileSystemDialogForm::AcceptedEvent, acceptedCallback );
    return dialog;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::PrepareOpenDialog( GUI::CFileSystemDialogForm& dialog )
{GUCEF_TRACE;

    // the places pane: the folders of the user that are there, the mounts, and the folders of the places that were opened lately
    dialog.ClearPlaces();
    const struct { CORE::TSpecialDirs dir; const char* label; } userFolders[] =
    {
        { CORE::SPECIALDIR_HOME_DIR, "Home" }, { CORE::SPECIALDIR_DESKTOP_DIR, "Desktop" },
        { CORE::SPECIALDIR_MY_DOCUMENTS_DIR, "Documents" }, { CORE::SPECIALDIR_MY_DOWNLOADS_DIR, "Downloads" }
    };
    CORE::CString::StringVector userPaths;
    for ( size_t u=0; u<sizeof( userFolders ) / sizeof( userFolders[ 0 ] ); ++u )
    {
        CORE::CString userPath;
        if ( !CORE::TryResolveSpecialDir( userFolders[ u ].dir, userPath ) )
            continue;
        userPath = CAssetMounter::NormalizeDiskPath( userPath );
        bool known = userPath.IsNULLOrEmpty() || !CORE::DirExists( userPath );
        for ( size_t k=0; k<userPaths.size() && !known; ++k )
            known = userPaths[ k ] == userPath;
        if ( known )
            continue;
        userPaths.push_back( userPath );
        dialog.AddPlace( userFolders[ u ].label, LocalFilesRootName, userPath );
    }
    dialog.AddPlace( "Local VFS", VfsRootName, "/" + CAssetMounter::LocalStoreRoot );
    dialog.AddPlace( "Remote VFS", RemoteVfsRootName, "/" + CAssetMounter::RemoteStoreRoot );
    CORE::CString::StringVector folders;
    CORE::CString startFolder;
    for ( UInt32 i=0; i<m_recent->GetCount(); ++i )
    {
        const CORE::CString path = CAssetMounter::NormalizeDiskPath( m_recent->Get( i ) );
        const CORE::CString folder = CORE::DirExists( path ) ? path : CORE::StripLastSubDir( path ).ReplaceChar( '\\', '/' );
        if ( folder.IsNULLOrEmpty() || !CORE::DirExists( folder ) )
            continue;
        bool known = false;
        for ( size_t f=0; f<folders.size() && !known; ++f )
            known = folders[ f ] == folder;
        if ( known )
            continue;
        if ( folders.empty() )
            startFolder = folder;
        folders.push_back( folder );
        dialog.AddPlace( "Recent: " + GUI::CRecentLocations::GetShortName( folder ), LocalFilesRootName, folder );
    }

    // it starts where the last place was, and else in the folder of the user
    dialog.GetOptions().initialRoot = LocalFilesRootName;
    dialog.GetOptions().initialDirectory = startFolder;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowOpenDialog( GUI::CFileSystemDialogForm*& dialog, const CORE::CString& kind )
{GUCEF_TRACE;

    if ( !m_initialized || IsOpenDialogShown() )
        return false;
    if ( GUCEF_NULL == dialog )
        dialog = MakeOpenDialog( kind );
    if ( GUCEF_NULL == dialog )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The dialog to open something cannot be made" );
        return false;
    }
    PrepareOpenDialog( *dialog );
    return dialog->Open();
}

/*-------------------------------------------------------------------------*/

bool CWorkbenchShell::ShowOpenFolderDialog( void ) { return ShowOpenDialog( m_folderDialog, FolderDialogKind ); }
bool CWorkbenchShell::ShowOpenArchiveDialog( void ) { return ShowOpenDialog( m_archiveDialog, ArchiveDialogKind ); }
bool CWorkbenchShell::ShowOpenFileDialog( void ) { return ShowOpenDialog( m_fileDialog, FileDialogKind ); }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    // the key of the developer console first: it is typed in a text field that has the focus
    if ( GUCEF_NULL != m_console && 0 == ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT ) ) && m_console->HandleKey( keyCode, modifiers ) )
        return true;
    // the document keys (undo, redo, save) belong to the document of the active workspace: one without a document leaves the key
    const CORE::CString action = m_shortcuts.FindAction( keyCode, modifiers );
    if ( ActionDocumentUndo == action || ActionDocumentRedo == action || ActionDocumentSave == action )
    {
        GUI::CWorkspace* active = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActive() : GUCEF_NULL;
        return GUCEF_NULL != active && active->HandleAction( action );
    }
    // the global keys, then those of the workspaces (the switch to a workspace, back and forward, the keys of the active one)
    if ( m_shortcuts.HandleKey( keyCode, modifiers ) )
        return true;
    return GUCEF_NULL != m_frame && m_frame->GetWorkspaces().HandleKey( keyCode, modifiers );
}

/*-------------------------------------------------------------------------*/




bool
CWorkbenchShell::ApplyCatalogLayout( const CORE::CString& name )
{GUCEF_TRACE;

    // the legacy layout names are the Catalog with the matching fold state: Browse and Review the grid with
    // the preview and the inspector, Preview the view of the asset without the right panel
    GUI::CWorkspaceManager* workspaces = GUCEF_NULL != m_frame ? &m_frame->GetWorkspaces() : GUCEF_NULL;
    if ( GUCEF_NULL == workspaces || GUCEF_NULL == m_catalogWorkspace )
        return false;
    const bool preview = name.Equals( "Preview", false );
    if ( !preview && !name.Equals( "Browse", false ) && !name.Equals( "Review", false ) )
        return false;
    if ( CCatalogWorkspace::WorkspaceId != workspaces->GetActiveId() && !workspaces->SwitchTo( CCatalogWorkspace::WorkspaceId ) )
        return false;
    if ( preview )
        m_catalogWorkspace->ShowViewer();
    else
        m_catalogWorkspace->ShowGrid();
    return FoldModePanels( "Right", preview ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowCatalogGrid( void )
{GUCEF_TRACE;

    GUI::CWorkspaceManager* workspaces = GUCEF_NULL != m_frame ? &m_frame->GetWorkspaces() : GUCEF_NULL;
    if ( GUCEF_NULL == workspaces || GUCEF_NULL == m_catalogWorkspace )
        return false;
    if ( CCatalogWorkspace::WorkspaceId != workspaces->GetActiveId() && !workspaces->SwitchTo( CCatalogWorkspace::WorkspaceId, "grid" ) )
        return false;
    return m_catalogWorkspace->ShowGrid();
}

/*-------------------------------------------------------------------------*/

CWorkbenchFrame* CWorkbenchShell::GetFrame( void ) const { return m_frame; }
GUI::CWidget* CWorkbenchShell::GetFormHome( void ) const { return m_formHome; }
CCatalogWorkspace* CWorkbenchShell::GetCatalogWorkspace( void ) const { return m_catalogWorkspace; }
CWorkbenchHandoff* CWorkbenchShell::GetHandoff( void ) const { return m_handoff; }
CPhotoboothWorkspace* CWorkbenchShell::GetPhotoboothWorkspace( void ) const { return m_photoboothWorkspace; }
CImportWorkspace* CWorkbenchShell::GetImportWorkspace( void ) const { return m_importWorkspace; }
CRiggingWorkspace* CWorkbenchShell::GetRiggingWorkspace( void ) const { return m_riggingWorkspace; }
CAnimatorWorkspace* CWorkbenchShell::GetAnimatorWorkspace( void ) const { return m_animatorWorkspace; }
CEffectsWorkspace* CWorkbenchShell::GetEffectsWorkspace( void ) const { return m_effectsWorkspace; }
CPackWorkspace* CWorkbenchShell::GetPackWorkspace( void ) const { return m_packWorkspace; }
CPackProjectSession* CWorkbenchShell::GetPackProjectSession( void ) const { return m_packSession; }
CIStageEffectPreview& CWorkbenchShell::GetEffectPreview( void ) { return *m_effects; }
bool CWorkbenchShell::HasEffectPreview( void ) const { return GUCEF_NULL != m_effects; }
CAudioPreview& CWorkbenchShell::GetAudioPreview( void ) { return m_audio; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartAudio( const AUDIO::CAudioSettings& settings, bool silent )
{GUCEF_TRACE;

    // the effect preview lets go of the sounds of the device that closes
    if ( GUCEF_NULL != m_effects )
        m_effects->SetAudio( GUCEF_NULL );
    m_audio.Shutdown();
    const bool started = m_audio.Initialize( settings, silent );
    m_audio.SetStage( &m_stage );
    m_audioTick = MT::PrecisionTickCount();
    if ( started && GUCEF_NULL != m_effects )
        m_effects->SetAudio( &m_audio );
    return started;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::PlayAudioFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    if ( !m_audio.IsInitialized() )
    {
        ReportProblem( path, "There is no audio device to play the sound on (see the audio settings)" );
        return false;
    }
    if ( !m_audio.PlayFile( path ) )
    {
        ReportProblem( path, "The sound cannot be played" );
        return false;
    }
    m_assetContext.AddRecentAsset( path );
    return true;
}
CAssetMounter& CWorkbenchShell::GetMounter( void ) { return m_mounter; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::HasModelClips( void ) const
{GUCEF_TRACE;

    return ASSETKIND_MODEL == m_assetContext.GetShownKind() && !m_model.GetClips().empty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartEffectClip( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_effects )
        return false;
    const UInt32 length = m_effects->GetEffectLengthInMs();
    if ( GUCEF_NULL == m_timeline || 0 == length || HasModelClips() )
        return false;
    // the effect takes the time line from the particles of a particle script
    m_presenter->m_particleClip = false;
    GUI::CTimelineForm::TClipVector clips;
    clips.push_back( GUI::CTimelineForm::TClip( CIStageEffectPreview::ClipName, length ) );
    m_effects->SetOwnClip( true );
    m_timeline->SetClips( clips );
    m_timeline->SelectClip( 0 );
    m_timeline->SetLooping( true );
    m_timeline->Play();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::StopEffectClip( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_effects || !m_effects->HasOwnClip() )
        return;
    m_effects->SetOwnClip( false );
    if ( GUCEF_NULL != m_timeline )
        m_timeline->ClearClips();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenEffect( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    CORE::CString id;
    if ( GUCEF_NULL == m_effects )
    {
        ReportProblem( path, "The cook target of this window has no effect preview" );
        return false;
    }
    if ( !m_effects->LoadFile( path, id ) )
    {
        ReportProblem( path, "The effect definition cannot be read" );
        return false;
    }
    m_effects->SetEffect( id, CIStageEffectPreview::KindOfFile( path ) );
    m_assetContext.AddRecentAsset( path );
    // the Effects mode shows it; it picks the effect up from the preview when it enters
    if ( GUCEF_NULL != m_frame && GUCEF_NULL != m_effectsWorkspace && CEffectsWorkspace::WorkspaceId != m_frame->GetWorkspaces().GetActiveId() )
        m_frame->GetWorkspaces().SwitchTo( CEffectsWorkspace::WorkspaceId, path );
    else
    if ( GUCEF_NULL != m_effectsWorkspace )
        m_effectsWorkspace->OnEffectOpened( id );
    return true;
}
GUI::CWidget* CWorkbenchShell::GetRigBanner( void ) const { return m_rigBanner; }
GUI::CWidget* CWorkbenchShell::GetChainFormHost( void ) const { return m_chainFormHost; }

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesRemoteFilesReleasing( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the next update gives the session what the page has by then
    if ( GUCEF_NULL != m_packSession )
        m_packSession->SetStore( ASSETSTORE::TAssetStoreServicePtr(), GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetSubjectAsset( void ) const
{GUCEF_TRACE;

    // the file that is selected in the browser while the mode shows it, else the asset that is open
    bool isBrowserShown = GUCEF_NULL != m_browser && IsVfsRootName( m_browser->GetCurrentRootName() );
    for ( const GUI::CWidget* widget = isBrowserShown ? m_browser->GetRootWidget() : GUCEF_NULL; GUCEF_NULL != widget && isBrowserShown; widget = widget->GetParentWidget() )
        isBrowserShown = widget->IsVisible();
    if ( isBrowserShown )
    {
        const GUI::CContentBrowserForm::TInt32Vector selection = m_browser->GetSelection();
        if ( 1 == selection.size() && !m_browser->GetListedItem( (UInt32) selection[ 0 ] ).isDirectory )
            return CAssetMounter::NormalizePath( m_browser->GetListedItem( (UInt32) selection[ 0 ] ).path );
    }
    return m_assetContext.GetShownPath();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SyncPackProjectTools( void )
{GUCEF_TRACE;

    ASSETSTORECONVERTER::CPipelineConverterHook* hook = GUCEF_NULL == m_sources ? GUCEF_NULL : m_sources->GetPipelineHook();
    ASSETSTORE::CAssetToolRoot root;
    if ( !m_packSession->GetToolRoot( root ) )
        root.vfsPath.Clear();
    if ( static_cast< const void* >( hook ) == m_packToolHook && root.vfsPath == m_packToolFolder )
        return;
    m_packToolHook = hook;
    m_packToolFolder = root.vfsPath;
    if ( GUCEF_NULL == hook )
        return;

    ASSETSTORECONVERTER::CPipelineOperationSettings settings( hook->GetOperationSettings() );
    for ( size_t r=settings.roots.size(); r>0; --r )
        if ( CPackProjectSession::ToolRootId == settings.roots[ r-1 ].id )
            settings.roots.erase( settings.roots.begin() + ( r-1 ) );
    if ( !root.vfsPath.IsNULLOrEmpty() )
        settings.roots.push_back( root );
    settings.packPublishFolder = m_sources->GetSettings().packPublishFolder;
    hook->SetOperationSettings( settings );
    hook->GetPackProjectOperations().SetOpenProjects( root.vfsPath.IsNULLOrEmpty() ? GUCEF_NULL : m_packSession );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshPackMarks( bool relist )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_packs || GUCEF_NULL == m_packWorkspace )
        return;
    m_packs->SetPackProject( m_packSession, m_packWorkspace->IsOnlyInProject() );
    if ( relist && GUCEF_NULL != m_browser )
        m_browser->RefreshFilter();
    m_packs->RefreshPackProjectMarks();
    UpdatePackActions();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetExtraItemActions( const GUI::TContextMenuItemVector& actions )
{GUCEF_TRACE;

    m_extraItemActions = actions;
    UpdatePackActions();
}
GUI::CKeyboardShortcutMap& CWorkbenchShell::GetShortcuts( void ) { return m_shortcuts; }

/*-------------------------------------------------------------------------*/

namespace {

/** The foldable panels below the widget that are docked at the side, in the order of the tree */
void
FindDockedPanels( GUI::CWidget& widget, const CORE::CString& dock, GUCEF::vector< GUI::CFoldablePanel* >& panels )
{
    const GUI::CWidget::TWidgetVector& children = widget.GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        GUI::CWidget* child = children[ i ];
        if ( GUCEF_NULL == child )
            continue;
        GUI::CFoldablePanel* panel = GUI::CWidget::As< GUI::CFoldablePanel >( child );
        if ( GUCEF_NULL != panel && dock.Equals( panel->GetProperty( GUI::EWidgetProperty_Dock ), false ) )
            panels.push_back( panel );
        FindDockedPanels( *child, dock, panels );
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::FoldModePanels( const CORE::CString& dock, Int32 fold )
{GUCEF_TRACE;

    GUI::CWorkspace* active = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActive() : GUCEF_NULL;
    if ( GUCEF_NULL == active || GUCEF_NULL == active->GetRoot() )
        return false;
    GUCEF::vector< GUI::CFoldablePanel* > panels;
    FindDockedPanels( *active->GetRoot(), dock, panels );
    if ( panels.empty() )
        return false;
    // a toggle follows the first panel: all fold when it is open, all open when it is folded
    const bool folded = fold < 0 ? !panels[ 0 ]->IsFolded() : 0 != fold;
    for ( size_t i=0; i<panels.size(); ++i )
        panels[ i ]->SetFolded( folded );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsModePanelFolded( const CORE::CString& dock ) const
{GUCEF_TRACE;

    GUI::CWorkspace* active = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActive() : GUCEF_NULL;
    if ( GUCEF_NULL == active || GUCEF_NULL == active->GetRoot() )
        return false;
    GUCEF::vector< GUI::CFoldablePanel* > panels;
    FindDockedPanels( *active->GetRoot(), dock, panels );
    return !panels.empty() && panels[ 0 ]->IsFolded();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ToggleFocusView( void )
{GUCEF_TRACE;

    GUI::CWorkspace* active = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActive() : GUCEF_NULL;
    if ( GUCEF_NULL == active || GUCEF_NULL == active->GetRoot() )
        return false;
    GUCEF::vector< GUI::CFoldablePanel* > left, right;
    FindDockedPanels( *active->GetRoot(), "Left", left );
    FindDockedPanels( *active->GetRoot(), "Right", right );
    if ( left.empty() && right.empty() )
        return false;
    // focus: both sides fold; when they are folded already both open again
    bool allFolded = true;
    for ( size_t i=0; i<left.size(); ++i )
        allFolded = allFolded && left[ i ]->IsFolded();
    for ( size_t i=0; i<right.size(); ++i )
        allFolded = allFolded && right[ i ]->IsFolded();
    for ( size_t i=0; i<left.size(); ++i )
        left[ i ]->SetFolded( !allFolded );
    for ( size_t i=0; i<right.size(); ++i )
        right[ i ]->SetFolded( !allFolded );
    return true;
}

/*-------------------------------------------------------------------------*/




void
CWorkbenchShell::OnShortcutActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* action = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == action )
        return;
    // a key of the developer console without modifiers is the console's own (HandleKey()): it is in the map to be listed and not to be taken by
    // another action, and it is not typed away from a text field; a chord with modifiers is an action like the others
    if ( ActionConsole == action->GetData() )
    {
        INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
        UInt32 modifiers = 0;
        if ( !m_shortcuts.GetChord( ActionConsole, key, modifiers ) || 0 == modifiers )
            return;
    }
    ExecuteAction( action->GetData() );
}

/*-------------------------------------------------------------------------*/

CWorkbenchJobRegistry&
CWorkbenchShell::GetJobRegistry( void )
{GUCEF_TRACE;

    return m_jobRegistry;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::AttachJobs( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sources )
        return;
    CAssetStoreTransferModel* model = m_sources->GetTransferModel();
    if ( GUCEF_NULL != model )
        model->SetLocalJobs( &m_jobRegistry );
    ASSETSTORE::CIAssetStoreService* service = m_sources->GetService();
    if ( GUCEF_NULL != service && GUCEF_NULL == m_bulkController )
    {
        m_bulkController = GUCEF_NEW CBulkConversionController( *service );
        m_presenter->ObserveBulkConversion( *m_bulkController );
    }
    if ( GUCEF_NULL != m_jobsForm )
    {
        m_jobsForm->SetModel( model );
        m_jobsForm->SetService( service );
    }
    if ( GUCEF_NULL != m_bulkForm )
    {
        m_bulkForm->SetController( m_bulkController );
        m_bulkForm->SetModel( model );
    }
    if ( GUCEF_NULL != service && GUCEF_NULL == m_syncController )
        m_syncController = GUCEF_NEW CLibrarySyncController( *service );
    if ( GUCEF_NULL != m_syncForm )
        m_syncForm->SetController( m_syncController );
    // the settings of the server: of a remote service only
    if ( GUCEF_NULL != service && !service->IsInProcess() && GUCEF_NULL == m_serverSettingsController )
        m_serverSettingsController = GUCEF_NEW CServerSettingsController( *service );
    if ( GUCEF_NULL != m_serverSettingsForm )
        m_serverSettingsForm->SetController( m_serverSettingsController );
    ShowMenuItems();
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreConnection*
CWorkbenchShell::GetStoreConnection( void ) const
{GUCEF_TRACE;

    return m_storeConnection;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::InitializeStoreConnection( AUTH::ICredentialStore* store )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_storeConnection )
    {
        if ( GUCEF_NULL != store )
            m_storeConnection->SetCredentialStore( store );
        return true;
    }
    m_storeConnection = GUCEF_NEW CWorkbenchStoreConnection();
    if ( !m_storeConnection->Initialize( store ) )
    {
        GUCEF_DELETE m_storeConnection;
        m_storeConnection = GUCEF_NULL;
        return false;
    }
    TEventCallback readyCallback( this, &CWorkbenchShell::OnStoreServiceReady );
    SubscribeTo( m_storeConnection, CWorkbenchStoreConnection::ServiceReadyEvent, readyCallback );
    TEventCallback lostCallback( this, &CWorkbenchShell::OnStoreServiceLost );
    SubscribeTo( m_storeConnection, CWorkbenchStoreConnection::ServiceLostEvent, lostCallback );
    TEventCallback disconnectCallback( this, &CWorkbenchShell::OnStoreDisconnectRequested );
    SubscribeTo( m_storeConnection, CWorkbenchStoreConnection::DisconnectRequestedEvent, disconnectCallback );
    TEventCallback stateCallback( this, &CWorkbenchShell::OnStoreConnectionState );
    SubscribeTo( m_storeConnection, CWorkbenchStoreConnection::StateChangedEvent, stateCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStoreServiceReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sources || GUCEF_NULL == m_storeConnection )
        return;
    // what works on the model and the service of the page lets go first: the page deletes its model when it takes the other service
    DetachService();
    const bool taken = m_sources->UseService( m_storeConnection->GetService(), m_storeConnection->GetActiveEndpoint(), &m_storeConnection->GetServiceInfo() );
    ReattachService();
    if ( taken )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the workbench works on the remote store " << m_storeConnection->GetStoreLabel() );
    }
    // the Catalog and the content browser show the remote store: the original area of its first location that is online, as soon as the VFS lists it
    m_storeBrowsePath.Clear();
    ASSETSTORE::CRemoteAssetShares* shares = m_sources->GetRemoteFiles();
    const ASSETSTORE::CAssetServiceInfo& serviceInfo = m_storeConnection->GetServiceInfo();
    if ( taken && GUCEF_NULL != shares && GUCEF_NULL != m_browser && !serviceInfo.locations.empty() )
    {
        const ASSETSTORE::CAssetLocationInfo* location = &serviceInfo.locations[ 0 ];
        for ( size_t i=serviceInfo.locations.size(); i>0; --i )
            if ( serviceInfo.locations[ i-1 ].online )
                location = &serviceInfo.locations[ i-1 ];
        m_remoteStoreFolder = CAssetMounter::NormalizePath( shares->ToClientPath( location->location.vfsRoot ) );
        m_storeBrowsePath = ASSETSTORE::CPackStorageLayout::Join( m_remoteStoreFolder, ASSETSTORE::CPackStorageLayout::OriginalArea );
        m_storeBrowseFromRoot = m_browser->GetCurrentRootName();
        m_storeBrowseFromFolder = m_browser->GetCurrentDirectory();
        m_storeBrowseStartTick = MT::PrecisionTickCount();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the browser goes to the remote store at " << m_storeBrowsePath );
        TryPendingStoreBrowse();
    }

    // the next start connects to this store again (unless the person switched that off or disconnects before the end)
    const CORE::CString endpoint = m_storeConnection->GetActiveEndpoint();
    if ( !m_preferences->remoteLastConnected || !( m_preferences->remoteLastEndpoint == endpoint ) )
    {
        m_preferences->remoteLastConnected = true;
        m_preferences->remoteLastEndpoint = endpoint;
        RaisePreferencesChanged();
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ReconnectLastSession( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_storeConnection || !m_preferences->ShouldReconnectAtStart() )
        return false;
    if ( !m_storeConnection->IsPaired() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The last session was connected to the remote store " << m_preferences->remoteLastEndpoint
                           << ", but this computer is not paired any more: the workbench uses the store of this computer" );
        return false;
    }
    const CORE::CString endpoint = m_preferences->remoteLastEndpoint.IsNULLOrEmpty() ? m_storeConnection->GetEndpoint() : m_preferences->remoteLastEndpoint;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The last session was connected to the remote store " << endpoint << ", connecting to it again" );
    return m_storeConnection->Connect( endpoint );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetReconnectAtStart( bool reconnect )
{GUCEF_TRACE;

    if ( m_preferences->remoteReconnect == reconnect )
        return;
    m_preferences->remoteReconnect = reconnect;
    RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStoreDisconnectRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the person disconnected: the next start works on the store of this computer
    if ( m_preferences->remoteLastConnected )
    {
        m_preferences->remoteLastConnected = false;
        RaisePreferencesChanged();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStoreConnectionState( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_storeConnection )
        return;
    const CWorkbenchStoreConnection::TState state = m_storeConnection->GetState();
    const bool attempting = CWorkbenchStoreConnection::STATE_CONNECTING == state && !m_storeConnection->IsRetrying();
    const CORE::CString endpoint = m_storeConnection->GetEndpoint().IsNULLOrEmpty() ? CORE::CString( "the store service" ) : m_storeConnection->GetEndpoint();
    if ( attempting && 0 == m_storeConnectActivity )
        m_storeConnectActivity = m_activity.Begin( "Connecting to the remote store " + endpoint );
    else
    if ( !attempting && 0 != m_storeConnectActivity )
    {
        m_activity.End( m_storeConnectActivity );
        m_storeConnectActivity = 0;
    }
    if ( m_storeConnection->IsRetrying() )
    {
        // the store of this computer is in use meanwhile; said once per connect, the status strip follows the attempts
        if ( !m_storeUnreachableReported && GUCEF_NULL != m_report )
        {
            m_storeUnreachableReported = true;
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "remote store", "The remote store " + endpoint + " cannot be reached",
                                "The workbench uses the store of this computer and tries to connect again by itself. Settings, Remote store: Retry now, or Disconnect to stop. "
                                + m_storeConnection->GetErrorText() );
        }
    }
    else
    if ( CWorkbenchStoreConnection::STATE_CONNECTED == state || CWorkbenchStoreConnection::STATE_DISCONNECTED == state )
        m_storeUnreachableReported = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStoreServiceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sources )
        return;
    // where the browser is, before the files of the remote store are unmounted
    const CORE::CString root = GUCEF_NULL != m_browser ? m_browser->GetCurrentRootName() : CORE::CString::Empty;
    const CORE::CString folder = GUCEF_NULL != m_browser ? CAssetMounter::NormalizePath( m_browser->GetCurrentDirectory() ) : CORE::CString::Empty;
    const bool inRemoteStore = RemoteVfsRootName == root || ( VfsRootName == root && !m_remoteStoreFolder.IsNULLOrEmpty() &&
                               ( folder == m_remoteStoreFolder || 0 == folder.HasSubstr( m_remoteStoreFolder + "/", true ) ) );
    m_storeBrowsePath.Clear();
    m_remoteStoreFolder.Clear();
    DetachService();
    const bool taken = m_sources->UseLocalService();
    ReattachService();
    if ( taken )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the workbench works on the store of this computer again" );
    }
    // a browser in the files of the remote store that went shows the VFS of this computer
    if ( GUCEF_NULL != m_browser && inRemoteStore )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the browser goes from " << folder << " of the remote store to the VFS of this computer" );
        if ( !m_browser->NavigateTo( VfsRootName, "/" ) )
            m_browser->NavigateTo( LocalFilesRootName, CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::TryPendingStoreBrowse( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_browser || m_storeBrowsePath.IsNULLOrEmpty() )
        return;
    // the person (or a script) went elsewhere meanwhile: that place is kept
    if ( !( m_browser->GetCurrentRootName() == m_storeBrowseFromRoot ) || !( m_browser->GetCurrentDirectory() == m_storeBrowseFromFolder ) )
    {
        m_storeBrowsePath.Clear();
        return;
    }
    const CORE::CString& root = GetVfsRootNameOfPath( m_storeBrowsePath );
    if ( m_browser->NavigateTo( root, "/" + m_storeBrowsePath ) )
    {
        m_storeBrowsePath.Clear();
        return;
    }
    // the folders of the location arrive in the background; the start of the root when they do not come
    const UInt64 resolution = MT::PrecisionTimerResolution();
    if ( 0 != resolution && ( MT::PrecisionTickCount() - m_storeBrowseStartTick ) * 1000 / resolution > 10000 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the folder " << m_storeBrowsePath << " of the remote store is not listed, the browser shows the start of " << root );
        m_browser->NavigateTo( root, CORE::CString::Empty );
        m_storeBrowsePath.Clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RevealInBrowser( const CORE::CString& vfsPath, bool activate )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    if ( GUCEF_NULL == m_browser || path.IsNULLOrEmpty() || path.HasChar( '/' ) < 0 )
        return false;
    // a reveal of the person or a script takes the place of where the browser was to go after a connect
    m_storeBrowsePath.Clear();
    m_revealPath = path;
    m_revealActivate = activate;
    m_revealStartTick = MT::PrecisionTickCount();
    TryPendingReveal();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsRevealPending( void ) const
{GUCEF_TRACE;

    return !m_revealPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::TryPendingReveal( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_browser || m_revealPath.IsNULLOrEmpty() )
        return;
    const CORE::CString& root = GetVfsRootNameOfPath( m_revealPath );
    const Int32 slash = m_revealPath.HasChar( '/', false );
    const CORE::CString folder = "/" + m_revealPath.SubstrToIndex( (UInt32) slash, true );
    const CORE::CString name = m_revealPath.SubstrFromRange( (UInt32) slash + 1, m_revealPath.Length() );
    if ( !( m_browser->GetCurrentRootName() == root ) || !( CAssetMounter::NormalizePath( m_browser->GetCurrentDirectory() ) == CAssetMounter::NormalizePath( folder ) ) )
    {
        // the deepest folder on the way that is known: going there has the folders below it listed
        CORE::CString step = folder;
        while ( !step.IsNULLOrEmpty() && !m_browser->NavigateTo( root, step ) )
        {
            const Int32 up = step.HasChar( '/', false );
            step = up > 0 ? step.SubstrToIndex( (UInt32) up, true ) : CORE::CString::Empty;
        }
    }
    else
    {
        CORE::CString::StringVector names;
        names.push_back( name );
        if ( m_browser->SelectNames( names ) )
        {
            const CORE::CString path = m_revealPath;
            const bool activate = m_revealActivate;
            m_revealPath.Clear();
            const GUI::CContentBrowserForm::TInt32Vector selection = m_browser->GetSelection();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the browser shows " << path << ( activate ? ", activated" : "" ) );
            if ( activate && 1 == selection.size() )
                m_browser->ActivateItem( (UInt32) selection[ 0 ] );
            return;
        }
    }
    const UInt64 resolution = MT::PrecisionTimerResolution();
    if ( 0 != resolution && ( MT::PrecisionTickCount() - m_revealStartTick ) * 1000 / resolution > 30000 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << m_revealPath << " is not listed in its folder: the browser does not show it" );
        m_revealPath.Clear();
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetPendingStoreBrowsePath( void ) const
{GUCEF_TRACE;

    return m_storeBrowsePath;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::DetachService( void )
{GUCEF_TRACE;

    // the jobs page, the bulk conversion and its controller hold the model and the service of the page
    if ( GUCEF_NULL != m_jobsForm )
    {
        m_jobsForm->SetModel( GUCEF_NULL );
        m_jobsForm->SetService( GUCEF_NULL );
    }
    if ( GUCEF_NULL != m_bulkForm )
    {
        m_bulkForm->SetController( GUCEF_NULL );
        m_bulkForm->SetModel( GUCEF_NULL );
    }
    GUCEF_DELETE m_bulkController;
    m_bulkController = GUCEF_NULL;
    if ( GUCEF_NULL != m_syncForm )
        m_syncForm->SetController( GUCEF_NULL );
    GUCEF_DELETE m_syncController;
    m_syncController = GUCEF_NULL;
    if ( GUCEF_NULL != m_serverSettingsForm )
    {
        m_serverSettingsForm->SetController( GUCEF_NULL );
        m_serverSettingsForm->Close();
    }
    GUCEF_DELETE m_serverSettingsController;
    m_serverSettingsController = GUCEF_NULL;
    ShowMenuItems();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ReattachService( void )
{GUCEF_TRACE;

    // the jobs page and the bulk conversion work on the service of the page again: a new controller for it
    AttachJobs();
}

/*-------------------------------------------------------------------------*/

CWorkbenchJobsForm*
CWorkbenchShell::GetJobsForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_jobsForm && m_initialized )
    {
        m_jobsForm = GUCEF_NEW CWorkbenchJobsForm( m_context );
        if ( !m_jobsForm->Build() )
        {
            GUCEF_DELETE m_jobsForm;
            m_jobsForm = GUCEF_NULL;
            return GUCEF_NULL;
        }
        m_jobsForm->GetRootWidget()->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
        TEventCallback resultCallback( this, &CWorkbenchShell::OnJobResultRequested );
        SubscribeTo( m_jobsForm, CWorkbenchJobsForm::OpenResultRequestedEvent, resultCallback );
        AttachJobs();
    }
    return m_jobsForm;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowJobs( const CORE::CString& jobId )
{GUCEF_TRACE;

    CWorkbenchJobsForm* form = GetJobsForm();
    if ( GUCEF_NULL == form || !form->Open() )
        return false;
    if ( !jobId.IsNULLOrEmpty() )
        form->SelectJob( jobId );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchJobSummary
CWorkbenchShell::GetJobSummary( void ) const
{GUCEF_TRACE;

    CAssetStoreTransferModel* model = GUCEF_NULL != m_sources ? m_sources->GetTransferModel() : GUCEF_NULL;
    if ( GUCEF_NULL != model )
        return model->GetSummary();
    ASSETSTORE::TAssetJobEntryVector jobs;
    m_jobRegistry.GetJobs( jobs );
    return CWorkbenchJobSummary::Count( jobs );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetJobSummaryText( void ) const
{GUCEF_TRACE;

    return GetJobSummary().ToText();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshJobSummary( void )
{GUCEF_TRACE;

    m_jobSummaryWaitMs = 1000000;
    UpdateJobSummary( 0 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateJobSummary( UInt32 deltaInMs )
{GUCEF_TRACE;

    m_jobSummaryWaitMs += deltaInMs;
    if ( m_jobSummaryWaitMs < 250 )
        return;
    m_jobSummaryWaitMs = 0;
    UpdateStatusCells();
    UpdateAssetChip();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateStatusCells( void )
{GUCEF_TRACE;

    GUI::CStatusStripForm* strip = GUCEF_NULL != m_frame ? m_frame->GetStatusStrip() : GUCEF_NULL;
    if ( GUCEF_NULL == strip )
        return;

    // a window that changed its width: the cells are placed for the new one
    const Int32 stripWidth = GUCEF_NULL != strip->GetRootWidget() ? strip->GetRootWidget()->GetRect().width : 0;
    if ( stripWidth != m_statusStripWidth )
    {
        m_statusStripWidth = stripWidth;
        strip->Relayout();
    }

    // the jobs: shown while something needs attention (running, waiting or failed jobs); the page Jobs, the jobs menu and the
    // console show them at any time
    const CWorkbenchJobSummary summary = GetJobSummary();
    m_shownSummary = summary;
    const bool any = ( summary.running + summary.queued + summary.failed ) > 0;
    strip->SetCellText( StatusCellJobs, any ? summary.ToShortText() : CORE::CString::Empty );
    strip->SetCellTooltip( StatusCellJobs, summary.ToText() + ": click for the page Jobs (Ctrl+J)" );

    // the changes of the working copies: shown while there are some, or while they are being published
    if ( GUCEF_NULL != m_changes )
    {
        const UInt32 count = m_changes->GetChangeCount();
        CORE::CString text;
        if ( m_changes->IsPublishing() )
            text = "Publishing";
        else
        if ( count > 0 )
            text = CORE::UInt32ToString( count ) + ( 1 == count ? " change" : " changes" );
        strip->SetCellText( StatusCellChanges, text );
        strip->SetCellTooltip( StatusCellChanges, CORE::UInt32ToString( count ) + " changes of " + CORE::UInt32ToString( (UInt32) m_changes->GetCopies().size() ) +
                               " store assets are not published: click for the page Changes" );
    }

    // the remote asset store service: only when one is set up (paired, connected or being connected)
    CORE::CString remote;
    CORE::CString remoteDetail;
    if ( GUCEF_NULL != m_storeConnection && m_storeConnection->IsInitialized() &&
         ( m_storeConnection->IsConnected() || m_storeConnection->IsBusy() || m_storeConnection->IsPaired() ) )
    {
        remote = "Remote: " + m_storeConnection->GetShortStateText();
        remoteDetail = m_storeConnection->GetStateText() + " ";
    }
    strip->SetCellText( StatusCellRemote, remote );
    strip->SetCellTooltip( StatusCellRemote, remoteDetail + "The remote asset store service: click for its settings" );

    // the messages: the warnings and the errors since the page Messages was last shown; the info lines never count
    if ( GUCEF_NULL != m_report )
    {
        const UInt32 warnings = m_report->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING );
        const UInt32 errors = m_report->GetEntryCount( GUI::CReportViewForm::SEVERITY_FAILURE );
        const bool looking = m_frame->IsDrawerOpen() && CWorkbenchFrame::DRAWERPAGE_MESSAGES == m_frame->GetDrawerPage();
        if ( looking || warnings < m_seenWarnings || errors < m_seenErrors )
        {
            // looked at, or the report was cleared: counted from here
            m_seenWarnings = warnings;
            m_seenErrors = errors;
        }
        const UInt32 newWarnings = warnings - m_seenWarnings;
        const UInt32 newErrors = errors - m_seenErrors;
        const UInt32 fresh = newWarnings + newErrors;
        strip->SetCellText( StatusCellMessages, 0 == fresh ? CORE::CString::Empty : CORE::CString( "Messages" ) );
        strip->SetCellBadge( StatusCellMessages, 0 == fresh ? CORE::CString::Empty : CORE::UInt32ToString( fresh ) );
        strip->SetCellTooltip( StatusCellMessages, CORE::UInt32ToString( newErrors ) + " errors and " + CORE::UInt32ToString( newWarnings ) +
                               " warnings since the messages were last looked at: click for the page Messages (Ctrl+M)" );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateAssetChip( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_frame )
        return;
    const CORE::CString source = m_presenter->GetShownSourceDescription();
    if ( m_assetContext.GetShownPath() == m_chipPath && source == m_chipSource )
        return;
    m_chipPath = m_assetContext.GetShownPath();
    m_chipSource = source;
    if ( m_assetContext.GetShownPath().IsNULLOrEmpty() )
    {
        m_frame->SetAsset( CORE::CString::Empty, CORE::CString::Empty );
        return;
    }
    CORE::CString name = CORE::ExtractFilename( m_assetContext.GetShownPath().ReplaceChar( '\\', '/' ) );
    if ( name.IsNULLOrEmpty() )
        name = m_assetContext.GetShownPath();
    const CORE::CString lower = source.Lowercase();
    if ( lower.HasSubstr( "quick look" ) >= 0 )
        name += "  (quick look)";
    else
    if ( lower.HasSubstr( "cooked" ) >= 0 )
        name += "  (cooked)";
    m_frame->SetAsset( name, m_assetContext.GetShownPath() + ( source.IsNULLOrEmpty() ? CORE::CString::Empty : "\n" + source ) + "\nClick for the assets opened lately" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetJobIdOfActivity( UInt32 activityId ) const
{GUCEF_TRACE;

    const UInt32 number = m_jobRegistry.FindByActivity( activityId );
    return 0 == number ? CORE::CString::Empty : CWorkbenchJobRegistry::IdPrefix + CORE::UInt32ToString( number );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStatusCellClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* cell = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == cell )
        return;
    if ( StatusCellJobs == cell->GetData() )
        ShowDrawer( CWorkbenchFrame::DRAWERPAGE_JOBS );
    else
    if ( StatusCellAgent == cell->GetData() )
        ShowDrawer( CWorkbenchFrame::DRAWERPAGE_AGENT );
    else
    if ( StatusCellChanges == cell->GetData() )
        ShowDrawer( CWorkbenchFrame::DRAWERPAGE_CHANGES );
    else
    if ( StatusCellMessages == cell->GetData() )
        ShowDrawer( CWorkbenchFrame::DRAWERPAGE_MESSAGES );
    else
    if ( StatusCellRemote == cell->GetData() )
        ExecuteAction( ActionConnectStore );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowDrawer( CWorkbenchFrame::TDrawerPage page, bool toggle )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_frame )
        return false;
    const bool done = toggle ? m_frame->ToggleDrawer( page ) : m_frame->OpenDrawer( page );
    if ( CWorkbenchFrame::DRAWERPAGE_JOBS == page && m_frame->IsDrawerOpen() && GUCEF_NULL != m_transfers )
        m_transfers->Refresh();
    UpdateStatusCells();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnDrawerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* page = static_cast< const CORE::TCloneableString* >( eventData );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CWorkbenchShell: The drawer " << ( GUCEF_NULL == page || page->GetData().IsNULLOrEmpty() ? CORE::CString( "closed" ) : "shows " + page->GetData() ) );
    UpdateStatusCells();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnJobsOverviewActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the job of the activity that shows now is the one to select
    GUI::CActivityService::TActivityInfoVector shown;
    m_activity.GetShownOperations( shown );
    ShowJobs( shown.empty() ? CORE::CString::Empty : GetJobIdOfActivity( shown[ shown.size() - 1 ].id ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnAssetChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context || GUCEF_NULL == m_frame || GUCEF_NULL == m_frame->GetAssetChip() )
        return;
    if ( GUCEF_NULL == m_recentMenu )
    {
        m_recentMenu = m_context->CreateWidget( "PopupMenu", "AssetWorkbench#RecentAssets", GUCEF_NULL );
        if ( GUCEF_NULL == m_recentMenu )
            return;
        TEventCallback itemCallback( this, &CWorkbenchShell::OnRecentAssetChosen );
        SubscribeTo( m_recentMenu, GUI::CWidget::ItemActivatedEvent, itemCallback );
    }
    // the assets opened lately, newest first, by their names (the index of the item is the index in the list)
    GUI::CPopupMenu::TStringVector items;
    const CORE::CString::StringVector& recent = m_assetContext.GetRecentAssets();
    for ( size_t i=0; i<recent.size(); ++i )
        items.push_back( GUI::CRecentLocations::GetShortName( recent[ i ] ) );
    if ( items.empty() )
        items.push_back( "Nothing was opened yet" );
    GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( m_recentMenu );
    if ( GUCEF_NULL == menu )
        return;
    menu->SetItems( items );
    const GUI::CRect& chip = m_frame->GetAssetChip()->GetRect();
    menu->ShowAt( chip.left, chip.Bottom() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnAssetChanging( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the documents of the asset with edits that are not saved ask first; the open is made again once the user answered
    const CORE::TCloneableString* next = static_cast< const CORE::TCloneableString* >( eventData );
    const CORE::CString nextPath = GUCEF_NULL != next ? next->GetData() : CORE::CString::Empty;
    if ( AskToSaveRigEdits( nextPath ) )
    {
        m_assetContext.VetoChange( "The rig edits of " + m_assetContext.GetShownPath() + " are not saved" );
        return;
    }
    if ( GUCEF_NULL != m_animation && m_animation->AskToSaveClip( nextPath, false ) )
        m_assetContext.VetoChange( "The clip being authored is not saved" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRecentAssetChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CItemEventData* item = CORE::CICloneable::CloneableAs< GUI::CItemEventData >( eventData );
    const CORE::CString::StringVector& recent = m_assetContext.GetRecentAssets();
    if ( GUCEF_NULL == item || item->index < 0 || (size_t) item->index >= recent.size() )
        return;
    // a copy: the open puts the asset first in the list
    const CORE::CString path = recent[ (size_t) item->index ];
    OpenAssetInteractive( path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnJobResultRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* jobId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != jobId )
        OpenJobResult( jobId->GetData() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenJobResult( const CORE::CString& jobId )
{GUCEF_TRACE;

    CAssetStoreTransferModel* model = GUCEF_NULL != m_sources ? m_sources->GetTransferModel() : GUCEF_NULL;
    ASSETSTORE::CAssetJobEntry job;
    if ( GUCEF_NULL == model || !model->GetJob( jobId, job ) || !job.IsEnded() || job.folder.IsNULLOrEmpty() )
        return false;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Opening the result of the job " << jobId << ": " << job.folder );
    return OpenLocation( job.folder, true );
}

/*-------------------------------------------------------------------------*/

CBulkConversionForm*
CWorkbenchShell::GetBulkConversionForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_bulkForm && m_initialized )
    {
        m_bulkForm = GUCEF_NEW CBulkConversionForm( m_context );
        if ( !m_bulkForm->Build() )
        {
            GUCEF_DELETE m_bulkForm;
            m_bulkForm = GUCEF_NULL;
            return GUCEF_NULL;
        }
        m_bulkForm->GetRootWidget()->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
        m_bulkForm->SetPreferences( m_preferences );
        TEventCallback changedCallback( this, &CWorkbenchShell::OnBulkTemplatesChanged );
        SubscribeTo( m_bulkForm, CBulkConversionForm::TemplatesChangedEvent, changedCallback );
        AttachJobs();
    }
    return m_bulkForm;
}

/*-------------------------------------------------------------------------*/

CBulkConversionController*
CWorkbenchShell::GetBulkConversionController( void ) const
{GUCEF_TRACE;

    return m_bulkController;
}

/*-------------------------------------------------------------------------*/

CLibrarySyncForm*
CWorkbenchShell::GetLibrarySyncForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_syncForm && m_initialized )
    {
        m_syncForm = GUCEF_NEW CLibrarySyncForm( m_context );
        if ( !m_syncForm->Build() )
        {
            GUCEF_DELETE m_syncForm;
            m_syncForm = GUCEF_NULL;
            return GUCEF_NULL;
        }
        m_syncForm->GetRootWidget()->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );
        AttachJobs();
    }
    return m_syncForm;
}

/*-------------------------------------------------------------------------*/

CLibrarySyncController*
CWorkbenchShell::GetLibrarySyncController( void ) const
{GUCEF_TRACE;

    return m_syncController;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowLibrarySync( void )
{GUCEF_TRACE;

    CLibrarySyncForm* form = GetLibrarySyncForm();
    return GUCEF_NULL != form && form->Open();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsServerSettingsAvailable( void ) const
{GUCEF_TRACE;

    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    return GUCEF_NULL != service && !service->IsInProcess() && GUCEF_NULL != m_serverSettingsController;
}

/*-------------------------------------------------------------------------*/

CServerSettingsForm*
CWorkbenchShell::GetServerSettingsForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_serverSettingsForm && m_initialized )
    {
        m_serverSettingsForm = GUCEF_NEW CServerSettingsForm( m_context );
        if ( !m_serverSettingsForm->Build() )
        {
            GUCEF_DELETE m_serverSettingsForm;
            m_serverSettingsForm = GUCEF_NULL;
            return GUCEF_NULL;
        }
        m_serverSettingsForm->SetController( m_serverSettingsController );
    }
    return m_serverSettingsForm;
}

/*-------------------------------------------------------------------------*/

CServerSettingsController*
CWorkbenchShell::GetServerSettingsController( void ) const
{GUCEF_TRACE;

    return m_serverSettingsController;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowServerSettings( void )
{GUCEF_TRACE;

    if ( !IsServerSettingsAvailable() )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: the settings of a server are shown while the workbench is connected to a remote asset store service" );
        return false;
    }
    CServerSettingsForm* form = GetServerSettingsForm();
    return GUCEF_NULL != form && form->Open();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBulkTemplatesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

CBulkConversionSettings
CWorkbenchShell::MakeBulkScopeOfBrowser( void ) const
{GUCEF_TRACE;

    CBulkConversionSettings settings;
    if ( GUCEF_NULL != m_sources )
        settings.packId = m_sources->GetSelectedPackId();
    if ( GUCEF_NULL == m_browser )
        return settings;
    // the paths of the pack: relative to the root of the pack the browser shows
    const CORE::CString root = m_presenter->IsResourceViewShown() ? m_resourceViewPack : m_presenter->m_packRoot;
    const CORE::CString::StringVector selected = m_browser->GetSelectedPaths();
    for ( size_t i=0; i<selected.size(); ++i )
    {
        ASSETCONVERTER::CPackIndexResource resource;
        CORE::CString path;
        if ( m_presenter->IsResourceViewShown() && m_presenter->GetResourceOfPath( selected[ i ], resource ) )
            path = resource.path;
        else
        if ( !root.IsNULLOrEmpty() )
        {
            const CORE::CString normal = CAssetMounter::NormalizePath( selected[ i ] );
            if ( 0 == normal.HasSubstr( root + "/" ) )
                path = normal.CutChars( (UInt32) root.Length() + 1, true );
        }
        if ( !path.IsNULLOrEmpty() )
            settings.assets.push_back( path );
    }
    if ( !settings.assets.empty() )
    {
        settings.scopeKind = CBulkConversionSettings::ScopeSelection;
        return settings;
    }
    if ( m_presenter->IsResourceViewShown() )
    {
        CORE::CString groupId;
        bool isGroupFolder = false;
        if ( CResourceViewFileSystemAccess::GetGroupOfPath( m_browser->GetCurrentDirectory(), groupId, isGroupFolder ) && !groupId.IsNULLOrEmpty() && GUCEF_NULL != m_resourceView )
        {
            const ASSETCONVERTER::CPackIndexResource::TResourceVector& all = m_resourceView->GetManifest().resources;
            for ( size_t i=0; i<all.size(); ++i )
                if ( all[ i ].group == groupId )
                    settings.assets.push_back( all[ i ].path );
            if ( !settings.assets.empty() )
            {
                settings.scopeKind = CBulkConversionSettings::ScopeGroup;
                settings.groupId = groupId;
            }
        }
    }
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowBulkConversion( void )
{GUCEF_TRACE;

    CBulkConversionForm* form = GetBulkConversionForm();
    if ( GUCEF_NULL == form || !form->Open() )
        return false;
    form->SetSettings( MakeBulkScopeOfBrowser() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RedoStorePack( CWorkbenchRedoActions::ERedoAction action, const CORE::CString& packId, const CORE::CString::StringVector& assetGlobs )
{GUCEF_TRACE;

    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    if ( GUCEF_NULL == service || packId.IsNULLOrEmpty() )
        return false;
    ASSETSTORE::CAssetPipelineRequest request;
    CWorkbenchRedoActions::MakePipelineRequest( action, packId, assetGlobs, request );
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << CWorkbenchRedoActions::MakeConfirmation( action, "the pack " + packId, 0 ) );
    if ( !service->IsInProcess() )
        return service->StartPipelineJobAsync( CORE::CString::Empty, request ).HasAFuture();
    ASSETSTORE::CAssetServiceResult result;
    const bool started = ASSETSTORE::ASSETSTORE_STATUS_OK == service->StartPipelineJob( CORE::CString::Empty, request, result );
    if ( !started )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, packId, CORE::CString( CWorkbenchRedoActions::GetInfo( action ).menuText ) + " was refused", result.message );
    return started;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RedoFolder( CWorkbenchRedoActions::ERedoAction action, const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    ASSETCONVERTER::CPackRedoRequest redo;
    if ( !m_initialized || !CWorkbenchRedoActions::MakeLocalRedo( action, redo ) )
        return false;
    const CORE::CString root = CAssetMounter::NormalizePath( vfsFolder );
    if ( root.IsNULLOrEmpty() )
        return false;
    TAssetLoadJobPtr job( GUCEF_NEW CPackIndexJob( *this, root, redo ) );
    CAssetMounter::SMount mount;
    CORE::CString relative;
    const CORE::CString label = CORE::CString( CWorkbenchRedoActions::GetInfo( action ).menuText ) + " " + ( m_mounter.FindMount( root, mount, relative ) ? mount.mountPoint : root );
    m_presenter->m_indexingFolder = root;
    m_presenter->m_indexAutoSwitch = false;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << CWorkbenchRedoActions::MakeConfirmation( action, root, 0 ) );
    m_presenter->m_indexLoader.DescribeNext( "index", CWorkbenchRedoActions::GetJobSubKind( action ), root );
    return !m_presenter->m_indexLoader.Begin( job, label ).HasNoFuture();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RedoPack( CWorkbenchRedoActions::ERedoAction action )
{GUCEF_TRACE;

    // the index steps on the pack of the resource view run here; the others, and a pack that is only in the store, are jobs of the service
    if ( CWorkbenchRedoActions::IsLocal( action ) && !m_resourceViewPack.IsNULLOrEmpty() )
        return RedoFolder( action, m_resourceViewPack );
    CORE::CString::StringVector globs;
    const CBulkConversionSettings scope = MakeBulkScopeOfBrowser();
    if ( CBulkConversionSettings::ScopeSelection == scope.scopeKind || CBulkConversionSettings::ScopeGroup == scope.scopeKind )
        globs = scope.assets;
    return RedoStorePack( action, scope.packId, globs );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ReprocessPack( CWorkbenchReprocessActions::EReprocessAction action, const CORE::CString& packId, const ASSETSTORE::CAssetReprocessRequest& options, CORE::CString& message )
{GUCEF_TRACE;

    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    if ( GUCEF_NULL == service )
    {
        message = "There is no asset store service";
        return false;
    }
    ASSETSTORE::CAssetReprocessRequest scoped( options );
    CORE::CString pack = packId;
    if ( pack.IsNULLOrEmpty() )
    {
        // the pack of the sources tab, and the assets the browser has selected in it
        const CBulkConversionSettings scope = MakeBulkScopeOfBrowser();
        pack = scope.packId;
        if ( scoped.assets.empty() && scoped.storeAssetIds.empty() && GUCEF_NULL != CWorkbenchReprocessActions::GetInfo( action ).assetOperation &&
             CBulkConversionSettings::ScopeSelection == scope.scopeKind )
            scoped.assets = scope.assets;
    }
    if ( pack.IsNULLOrEmpty() )
    {
        message = "There is no pack to do that for: name a pack of the store, or select one in the sources tab";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    CWorkbenchReprocessActions::MakePipelineRequest( action, pack, scoped, request );
    if ( CWorkbenchReprocessActions::REPROCESS_PLAN == action )
    {
        ASSETSTORE::CAssetServiceDocument plan;
        const ASSETSTORE::TAssetStoreStatus status = service->RunPipelineQuery( request, plan );
        message = ASSETSTORE::ASSETSTORE_STATUS_OK == status ? plan.document.GetAttributeValueOrChildValueByName( "summary" ).AsString( plan.message, true ) : "The plan was refused: " + plan.message;
        return ASSETSTORE::ASSETSTORE_STATUS_OK == status;
    }
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << CWorkbenchReprocessActions::MakeConfirmation( action, pack, (UInt32) scoped.assets.size() ) );
    if ( !service->IsInProcess() )
    {
        // a remote service answers later: the jobs view shows the job, or the refusal in the report
        const bool queued = service->StartPipelineJobAsync( CORE::CString::Empty, request ).HasAFuture();
        message = queued ? CORE::CString( CWorkbenchReprocessActions::GetInfo( action ).menuText ) + " of " + pack + " is asked of the service, see the jobs" : "The request could not be sent";
        return queued;
    }
    ASSETSTORE::CAssetServiceResult result;
    const bool started = ASSETSTORE::ASSETSTORE_STATUS_OK == service->StartPipelineJob( CORE::CString::Empty, request, result );
    message = started ? CORE::CString( CWorkbenchReprocessActions::GetInfo( action ).menuText ) + " of " + pack + " is the job " + result.id + " now, see the jobs"
                      : CORE::CString( CWorkbenchReprocessActions::GetInfo( action ).menuText ) + " of " + pack + " was refused: " + result.message;
    if ( !started && GUCEF_NULL != m_report )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, pack, CORE::CString( CWorkbenchReprocessActions::GetInfo( action ).menuText ) + " was refused", result.message );
    return started;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RegisterEvents( void )
{GUCEF_TRACE;

    ActionRequestedEvent.Initialize();
    PreferencesChangedEvent.Initialize();
    StorageScanAnsweredEvent.Initialize();
    QuitApprovedEvent.Initialize();
    StartTargetChosenEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      PHOTOBOOTH                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothMode*
CWorkbenchShell::GetPhotobooth( void ) const
{GUCEF_TRACE;

    return m_photobooth;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetPhotoboothLimits( const CPhotoboothLimits& limits )
{GUCEF_TRACE;

    m_photoboothLimits = limits;
    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->SetLimits( limits );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowPhotoboothView( void )
{GUCEF_TRACE;

    ShowCenterTab( CENTERTAB_3D );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowPhotoboothPanel( bool shown )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inspectorHost || GUCEF_NULL == m_photoboothHost )
        return;
    m_inspectorHost->SetVisibility( !shown );
    m_photoboothHost->SetVisibility( shown );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowPhotoboothToggle( bool on )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_viewport && m_viewport->GetToggleChecked( CWorkbenchStageView::TogglePhotobooth ) != on )
        m_viewport->SetToggleChecked( CWorkbenchStageView::TogglePhotobooth, on );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RestoreViewAfterPhotobooth( void )
{GUCEF_TRACE;

    UInt32 width = 0, height = 0;
    if ( GUCEF_NULL != m_viewport )
        m_viewport->GetSurfaceSize( width, height );
    if ( width > 0 && height > 0 )
        m_controller.SetAspectRatio( (Float32) width / (Float32) height );
    ApplyViewLayout();
    UpdateModelForCamera();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateModelForCamera( void )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
        m_model.Update( m_controller );
    else
    if ( ASSETKIND_MATERIAL == m_assetContext.GetShownKind() )
        m_presenter->m_material.GetPreview().Update( m_controller );
    m_stage.ApplyController( m_controller );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ReportPhoto( const CORE::CString& path, const CORE::CString& text, bool written )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_report )
        m_report->AddEntry( written ? GUI::CReportViewForm::SEVERITY_INFO : GUI::CReportViewForm::SEVERITY_FAILURE, path, text );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::NotePreferencesChanged( void )
{GUCEF_TRACE;

    RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshLightRigChoices( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport )
        return;
    GUI::CViewportForm::TToggleVector toggles = m_stageView.GetAllToggles();
    for ( size_t i=0; i<toggles.size(); ++i )
    {
        if ( toggles[ i ].id == CWorkbenchStageView::ToggleLighting )
        {
            toggles[ i ].choices.clear();
            m_preferences->GetLightRigNames( toggles[ i ].choices );
            toggles[ i ].choice = 0;
            m_stageView.SetToggles( toggles );
            ShowViewPresetLabel();
            ShowLightRigLabel();
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

const CWorkbenchShell::TActionInfo*
CWorkbenchShell::GetActionTable( UInt32& count )
{GUCEF_TRACE;

    count = (UInt32) ( sizeof( g_actions ) / sizeof( g_actions[ 0 ] ) );
    return g_actions;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchShell::GetModeActionTableCount( void )
{GUCEF_TRACE;

    return ASSETWORKBENCH_ACTION_COUNT( g_modeActions );
}

/*-------------------------------------------------------------------------*/

const CWorkbenchShell::TActionInfo*
CWorkbenchShell::GetModeActionTable( UInt32 index, CORE::CString& modeId, CORE::CString& title, UInt32& count )
{GUCEF_TRACE;

    count = 0;
    if ( index >= GetModeActionTableCount() )
        return GUCEF_NULL;
    modeId = g_modeActions[ index ].modeId;
    title = g_modeActions[ index ].title;
    count = g_modeActions[ index ].count;
    return g_modeActions[ index ].actions;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchShell::TActionInfo*
CWorkbenchShell::GetModeActionTable( const CORE::CString& modeId, UInt32& count )
{GUCEF_TRACE;

    count = 0;
    for ( UInt32 i=0; i<GetModeActionTableCount(); ++i )
    {
        if ( modeId == g_modeActions[ i ].modeId )
        {
            count = g_modeActions[ i ].count;
            return g_modeActions[ i ].actions;
        }
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchShell::BindModeActions( const CORE::CString& modeId, GUI::CKeyboardShortcutMap& shortcuts )
{GUCEF_TRACE;

    UInt32 count = 0;
    const TActionInfo* actions = GetModeActionTable( modeId, count );
    UInt32 bound = 0;
    for ( UInt32 i=0; i<count; ++i )
        if ( shortcuts.Bind( actions[ i ].actionId, actions[ i ].defaultKey, actions[ i ].defaultModifiers ) )
            ++bound;
    return bound;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetModeHelpTopic( const CORE::CString& modeId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ASSETWORKBENCH_ACTION_COUNT( g_modeHelp ); ++i )
        if ( modeId == g_modeHelp[ i ].modeId )
            return g_modeHelp[ i ].topic;
    return CWorkbenchHelp::TopicOverview;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::BindShortcuts( void )
{GUCEF_TRACE;

    UInt32 count = 0;
    const TActionInfo* actions = GetActionTable( count );
    for ( UInt32 i=0; i<count; ++i )
        BindShortcut( m_shortcuts, actions[ i ].actionId, actions[ i ].defaultKey, actions[ i ].defaultModifiers );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ExecuteAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    if ( 0 == actionId.HasSubstr( CPackWorkspace::ActionPrefix, true ) )
        return GUCEF_NULL != m_packWorkspace && m_packWorkspace->RunPackAction( actionId );
    else
    if ( ActionFoldLeft == actionId )
        return FoldModePanels( "Left", -1 );
    else
    if ( ActionFoldRight == actionId )
        return FoldModePanels( "Right", -1 );
    else
    if ( ActionPreview == actionId )
        return ToggleFocusView();
    else
    if ( ActionResetLayout == actionId )
    {
        GUI::CWorkspaceManager* workspaces = GUCEF_NULL != m_frame ? &m_frame->GetWorkspaces() : GUCEF_NULL;
        return GUCEF_NULL != workspaces && workspaces->ResetLayout( workspaces->GetActiveId() );
    }
    else
    if ( ActionCopyVfsPath == actionId )
    {
        const CORE::CString& path = m_assetContext.GetShownPath();
        return !path.IsNULLOrEmpty() && GUI::CSecretInput::WriteClipboardText( path );
    }
    else
    if ( ActionQuit == actionId )
    {
        if ( RequestQuit() )
            NotifyObservers( QuitApprovedEvent );
    }
    else
    if ( ActionRecentAssets == actionId )
    {
        // the menu of the asset chip: the recent assets
        if ( GUCEF_NULL == m_frame )
            return false;
        OnAssetChipActivated( m_frame, CWorkbenchFrame::AssetChipActivatedEvent, GUCEF_NULL );
    }
    else
    if ( 0 == actionId.HasSubstr( "Handoff:", true ) )
    {
        // the item selected in the online store of Import and Conversion to a mode: imported first when it is not in the primary store
        const CORE::CString itemId = GUCEF_NULL != m_sources ? m_sources->GetSelectedItemId() : CORE::CString::Empty;
        if ( GUCEF_NULL == m_handoff || itemId.IsNULLOrEmpty() )
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, CORE::CString::Empty, "There is no item to hand over", "Select an item of an online store in Import and Conversion first" );
            return false;
        }
        return m_handoff->HandOffStoreItem( actionId.SubstrFromRange( 8, actionId.Length() ), m_sources->GetSelectedStoreId(), itemId, itemId );
    }
    else
    if ( ActionModeHelp == actionId )
    {
        const CORE::CString modeId = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActiveId() : CORE::CString::Empty;
        CORE::TCloneableString data( "Help:" + GetModeHelpTopic( modeId ) );
        NotifyObservers( ActionRequestedEvent, &data );
    }
    else
    if ( ActionDrawerMessages == actionId )
        return ShowDrawer( CWorkbenchFrame::DRAWERPAGE_MESSAGES, true );
    else
    if ( ActionDrawerJobs == actionId )
        return ShowDrawer( CWorkbenchFrame::DRAWERPAGE_JOBS, true );
    else
    if ( ActionDrawerChanges == actionId )
        return ShowDrawer( CWorkbenchFrame::DRAWERPAGE_CHANGES, true );
    else
    if ( ActionPublishChanges == actionId )
        return OpenPublishDialog();
    else
    if ( ActionPhotobooth == actionId )
        return GUCEF_NULL != m_photobooth && m_photobooth->SetOn( !m_photobooth->IsOn() );
    else
    if ( ActionTakePicture == actionId )
    {
        if ( GUCEF_NULL == m_photobooth )
            return false;
        m_photobooth->TakePicture();
        return true;
    }
    else
    if ( ActionConvertForOgre == actionId )
        m_presenter->ConvertForOgre();
    else
    if ( 0 == actionId.HasSubstr( ActionRigPrefix ) )
    {
        const CORE::CString mode = actionId.SubstrToIndex( (UInt32) strlen( ActionRigPrefix ), false );
        if ( "off" == mode )
            StopJointEdit( true );
        else
            StartJointEdit( "bind" == mode ? CRigEditSession::MODE_BIND : CRigEditSession::MODE_POSE );
        UpdateRigEditState();
    }
    else
    if ( ActionRigUndo == actionId )
        return m_rigSession.Undo();
    else
    if ( ActionRigRedo == actionId )
        return m_rigSession.Redo();
    else
    if ( ActionRigSave == actionId )
        return SaveRigEdits();
    else
    if ( ActionRigResetPose == actionId )
        m_jointEdit.ResetPose();
    else
    if ( ActionRigCook == actionId )
        return CookRigEdits();
    else
    if ( ActionRigPaint == actionId )
    {
        if ( GUCEF_NULL != m_weightPaint && m_weightPaint->IsOn() )
        {
            StopWeightPaint();
            return true;
        }
        return StartWeightPaint();
    }
    else
    if ( ActionRigHeatMap == actionId )
        return GUCEF_NULL != m_weightPaint && m_weightPaint->ToggleHeatMap();
    else
    if ( ActionReduceMesh == actionId )
    {
        CORE::CString problem;
        if ( GUCEF_NULL != m_reduction && m_reduction->IsFormShown() )
        {
            m_reduction->CloseForm();
            return true;
        }
        if ( GUCEF_NULL != m_reduction && m_reduction->OpenForm( problem ) )
            return true;
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The triangles cannot be reduced here", problem );
        return false;
    }
    else
    if ( ActionInspectSurface == actionId )
    {
        CORE::CString problem;
        if ( GUCEF_NULL != m_surfaceInspection && m_surfaceInspection->IsFormShown() )
        {
            m_surfaceInspection->CloseForm();
            return true;
        }
        if ( GUCEF_NULL != m_surfaceInspection && m_surfaceInspection->OpenForm( problem ) )
            return true;
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The surface cannot be inspected here", problem );
        return false;
    }
    else
    if ( ActionRigExport == actionId )
        return GUCEF_NULL != m_weightPaint && m_weightPaint->ShowExportDialog();
    else
    if ( ActionRigAddBone == actionId )
        return StartBoneTool( BONETOOL_ADD_BONE );
    else
    if ( ActionRigAddChain == actionId )
        return StartBoneTool( BONETOOL_ADD_CHAIN );
    else
    if ( ActionRigInsertBone == actionId || ActionRigDeleteBone == actionId || ActionRigReparentBone == actionId || ActionRigMirrorBones == actionId || ActionRigAutoWeights == actionId )
    {
        const CORE::CString::StringVector selected = m_rigSelection.GetSelected();
        CORE::CString message;
        bool done = false;
        if ( selected.empty() )
            message = "Select a joint first (Joints mode, or the bone tree of the Scene tab)";
        else
        if ( ActionRigInsertBone == actionId )
            done = InsertBone( m_rigSelection.GetPrimary(), message );
        else
        if ( ActionRigDeleteBone == actionId )
            done = DeleteBones( selected, message );
        else
        if ( ActionRigReparentBone == actionId )
        {
            if ( selected.size() < 2 )
                message = "Select the bones to move, then (Shift) the new parent last";
            else
            {
                done = true;
                for ( size_t i=0; i+1<selected.size() && done; ++i )
                    done = ReparentBone( selected[ i ], selected.back(), message );
            }
        }
        else
        if ( ActionRigMirrorBones == actionId )
            done = MirrorBones( selected, message );
        else
            done = AutoWeights( selected, message );
        if ( !done && selected.empty() )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "No joint is selected", message );
        return done;
    }
    else
    if ( ActionRigRenameBone == actionId )
        return AskRenameBone();
    else
    if ( "AnimMapRig" == actionId || "AnimLibrary" == actionId )
    {
        CORE::CString problem;
        const bool opened = GUCEF_NULL != m_animation && ( "AnimMapRig" == actionId ? m_animation->OpenMappingForm( problem ) : m_animation->OpenLibraryForm( problem ) );
        if ( !opened )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "AnimMapRig" == actionId ? "Map rig is not possible here" : "The clip library cannot be opened", problem );
    }
    else
    if ( "AnimAuthoring" == actionId )
    {
        CORE::CString problem;
        if ( GUCEF_NULL == m_animation || !m_animation->OpenAuthoringForm( problem ) )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Clip authoring is not possible here", problem );
    }
    else
    if ( "AnimPanel" == actionId )
    {
        if ( GUCEF_NULL != m_animation )
            m_animation->SetPanelWanted( !m_animation->IsPanelWanted() );
    }
    else
    if ( ActionRigChildren == actionId )
    {
        m_jointEdit.SetChildrenFollow( !m_jointEdit.GetChildrenFollow() );
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Joint edit, Bind",
                            m_jointEdit.GetChildrenFollow() ? "The children of a moved joint follow it" : "The children of a moved joint keep their place" );
    }
    else
    if ( ActionOpenFile == actionId )
    {
        if ( !IsOpenDialogShown() )
            ShowOpenFileDialog();
    }
    else
    if ( ActionOpenFolder == actionId )
    {
        if ( !IsOpenDialogShown() )
            ShowOpenFolderDialog();
    }
    else
    if ( ActionOpenArchive == actionId )
    {
        if ( !IsOpenDialogShown() )
            ShowOpenArchiveDialog();
    }
    else
    if ( 0 == actionId.HasSubstr( "Layout:" ) )
        return ApplyCatalogLayout( actionId.SubstrToIndex( 7, false ) );
    else
    if ( "ResourceView" == actionId )
        m_presenter->ShowResourceView( !m_presenter->IsResourceViewShown() );
    else
    if ( "Jobs" == actionId )
        return ShowJobs();
    else
    if ( "BulkConversion" == actionId )
        return ShowBulkConversion();
    else
    if ( "LibrarySync" == actionId )
        return ShowLibrarySync();
    else
    if ( "ServerSettings" == actionId )
        return ShowServerSettings();
    else
    if ( "ScanStorage" == actionId )
    {
        CORE::CString message;
        return ScanStorage( message );
    }
    else
    if ( 0 == actionId.HasSubstr( "Redo:" ) )
    {
        CWorkbenchRedoActions::ERedoAction redo = CWorkbenchRedoActions::REDO_REINDEX;
        return CWorkbenchRedoActions::ParseActionId( actionId, redo ) && RedoPack( redo );
    }
    else
    if ( 0 == actionId.HasSubstr( "Reprocess:" ) )
    {
        CWorkbenchReprocessActions::EReprocessAction reprocess = CWorkbenchReprocessActions::REPROCESS_INTERMEDIATE;
        if ( !CWorkbenchReprocessActions::ParseActionId( actionId, reprocess ) )
            return false;
        CORE::CString message;
        const bool started = ReprocessPack( reprocess, CORE::CString::Empty, ASSETSTORE::CAssetReprocessRequest(), message );
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << message );
        return started;
    }
    else
    if ( ActionReIndex == actionId )
        return m_presenter->ReIndexPack();
    else
    if ( ActionPackPresentation == actionId )
        m_presenter->SetPackPresentationEnabled( !m_presenter->IsPackPresentationEnabled() );
    else
    if ( "PresentationMore" == actionId )
        return m_presenter->LoadMoreOfPresentation();
    else
    if ( 0 == actionId.HasSubstr( ActionPresentationPrefix ) )
    {
        const CORE::CString kind = actionId.SubstrFromRange( (UInt32) CORE::CString( ActionPresentationPrefix ).Length(), actionId.Length() );
        if ( m_presenter->m_packRoot.IsNULLOrEmpty() )
            return false;
        // a menu item is an explicit request, whatever the switch of the presentation says
        return "default" == kind ? m_presenter->ResetPackPresentation() : m_presenter->ShowPackPresentation( m_presenter->m_packRoot, kind, true );
    }
    else
    if ( ActionSettings == actionId || ActionHelp == actionId || ActionConsole == actionId || ActionConnectStore == actionId || 0 == actionId.HasSubstr( "Help:" ) )
    {
        CORE::TCloneableString data( actionId );
        NotifyObservers( ActionRequestedEvent, &data );
    }
    else
    if ( 0 == actionId.HasSubstr( ActionShowInTargetPrefix ) )
    {
        CORE::CString message;
        return ShowInTarget( actionId.SubstrToIndex( (UInt32) sizeof( "ShowInTarget:" ) - 1, false ), CORE::CString::Empty, message );
    }
    else
    if ( 0 == actionId.HasSubstr( ActionStartTargetPrefix ) )
    {
        CORE::CString message;
        return ChooseStartTarget( actionId.SubstrToIndex( (UInt32) sizeof( "StartTarget:" ) - 1, false ), message );
    }
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::BuildMenuBar( void )
{GUCEF_TRACE;

    // in the top bar of the frame, at the left of the switcher of the workspaces
    GUI::CWidget* host = GUCEF_NULL != m_frame ? m_frame->GetMenuHost() : m_root;
    m_menuBar = m_context->CreateWidget( "MenuBar", "MenuBar", host );
    if ( GUCEF_NULL == m_menuBar )
        return;
    m_menuBar->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_menuBar->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    ShowMenuItems();
    TEventCallback itemCallback( this, &CWorkbenchShell::OnMenuItemActivated );
    SubscribeTo( m_menuBar, GUI::CWidget::ItemActivatedEvent, itemCallback );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::AddTaskMenuItems( GUI::CWorkspace& workspace, GUCEF::vector< CORE::CString >& paths, bool forLookup )
{GUCEF_TRACE;

    // the items of the mode, then what the shell does for it; a line is "-", an item that cannot be done now is still listed (a menu bar
    // has no disabled items) and does nothing
    const CORE::CString title = workspace.GetMenuTitle();
    if ( title.IsNULLOrEmpty() )
        return;
    GUI::TContextMenuItemVector items;
    workspace.GetMenuItems( items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CString path = title + "/" + items[ i ].GetDisplayText();
        if ( !forLookup )
            paths.push_back( path );
        TMenuEntry entry;
        entry.path = path;
        entry.actionId = items[ i ].separator ? CORE::CString::Empty : items[ i ].id;
        entry.task = true;
        m_menuEntries.push_back( entry );
    }
    for ( UInt32 i=0; GUCEF_NULL != g_taskMenuExtras[ i ].modeId; ++i )
    {
        if ( workspace.GetId() != g_taskMenuExtras[ i ].modeId )
            continue;
        const CORE::CString path = title + "/" + ( GUCEF_NULL != g_taskMenuExtras[ i ].text ? CORE::CString( g_taskMenuExtras[ i ].text ) : CCookedOutputResolver::GetConvertCommandText( GetCookTarget() ) );
        if ( !forLookup )
            paths.push_back( path );
        TMenuEntry entry;
        entry.path = path;
        entry.actionId = g_taskMenuExtras[ i ].actionId;
        entry.task = true;
        m_menuEntries.push_back( entry );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::AddTargetMenuItems( GUCEF::vector< CORE::CString >& items )
{GUCEF_TRACE;

    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == m_targetWindows || GUCEF_NULL == global )
        return;
    CORE::CString::StringVector targets;
    global->GetStageBackendRegistry().GetTargets( targets );
    const CORE::CString current = GetCookTarget();
    CORE::CString::StringVector usable;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CIWorkbenchStageBackend* backend = global->GetStageBackendRegistry().TryGet( targets[ i ] );
        CORE::CString problem;
        if ( GUCEF_NULL != backend && backend->CheckUsable( STAGEUSE_WINDOWS, problem ) )
            usable.push_back( targets[ i ] );
    }
    if ( usable.empty() )
        return;
    for ( int pass=0; pass<2; ++pass )
    {
        TMenuEntry separator;
        separator.path = "View/-";
        separator.task = false;
        items.push_back( separator.path );
        m_menuEntries.push_back( separator );
        for ( size_t i=0; i<usable.size(); ++i )
        {
            CIWorkbenchStageBackend* backend = global->GetStageBackendRegistry().TryGet( usable[ i ] );
            TMenuEntry entry;
            entry.task = false;
            if ( 0 == pass )
            {
                entry.path = "View/Show in target: " + backend->GetDisplayName();
                entry.actionId = CORE::CString( ActionShowInTargetPrefix ) + usable[ i ];
            }
            else
            {
                // the main window is made once; its target applies at the next start
                entry.path = "View/Main window opens on: " + backend->GetDisplayName() + ( usable[ i ] == current ? "   (now)" : "   (next start)" );
                entry.actionId = CORE::CString( ActionStartTargetPrefix ) + usable[ i ];
            }
            items.push_back( entry.path );
            m_menuEntries.push_back( entry );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetTargetWindows( CWorkbenchTargetWindowSet* targetWindows )
{GUCEF_TRACE;

    m_targetWindows = targetWindows;
    if ( m_initialized )
        ShowMenuItems();
}

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindowSet*
CWorkbenchShell::GetTargetWindows( void ) const
{GUCEF_TRACE;

    return m_targetWindows;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ShowInTarget( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    const CORE::CString target = cookTarget.Trim( true ).Trim( false ).Lowercase();
    if ( !CWorkbenchStartTargetResolver::IsKnownTarget( target ) )
    {
        message = "The cook target " + cookTarget + " is not one of ogre, ogrenext";
        return false;
    }
    if ( GUCEF_NULL == m_targetWindows )
    {
        message = "This workbench has no target windows";
        return false;
    }
    const CORE::CString path = vfsPath.IsNULLOrEmpty() ? m_assetContext.GetShownPath() : vfsPath;
    CORE::CString problem;
    CWorkbenchTargetWindow* window = m_targetWindows->Show( target, path, problem );
    if ( GUCEF_NULL == window )
    {
        message = problem;
        if ( GUCEF_NULL != m_report )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, path, "Show in target", problem );
        return false;
    }
    window->SetCameraSource( &m_controller );
    message = path.IsNULLOrEmpty() ? "Opened a window on the cook target " + target : "Opened a window on the cook target " + target + " showing " + path;
    if ( !problem.IsNULLOrEmpty() )
        message += ": " + problem;
    if ( GUCEF_NULL != m_report )
        m_report->AddEntry( problem.IsNULLOrEmpty() ? GUI::CReportViewForm::SEVERITY_INFO : GUI::CReportViewForm::SEVERITY_WARNING, path, "Show in target", message );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ChooseStartTarget( const CORE::CString& cookTarget, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    const CORE::CString target = cookTarget.Trim( true ).Trim( false ).Lowercase();
    if ( !CWorkbenchStartTargetResolver::IsKnownTarget( target ) )
    {
        message = "The cook target " + cookTarget + " is not one of ogre, ogrenext";
        return false;
    }
    CORE::TCloneableString data( target );
    NotifyObservers( StartTargetChosenEvent, &data );
    message = "The main window opens on the cook target " + target + " at the next start; open a target window to see " + target + " now";
    if ( GUCEF_NULL != m_report )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, CORE::CString::Empty, "Cook target", "Applies at the next start; open a target window to see " + target + " now" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowMenuItems( void )
{GUCEF_TRACE;

    m_menuEntries.clear();
    const bool remote = IsServerSettingsAvailable();
    GUI::TStringVector items;
    for ( UInt32 i=0; GUCEF_NULL != g_menuItemsBeforeTask[ i ].path; ++i )
    {
        items.push_back( g_menuItemsBeforeTask[ i ].path );
        TMenuEntry entry;
        entry.path = g_menuItemsBeforeTask[ i ].path;
        entry.actionId = g_menuItemsBeforeTask[ i ].actionId;
        entry.task = false;
        m_menuEntries.push_back( entry );
    }

    // View: the target windows and the target of the main window, for the cook targets that can make windows
    AddTargetMenuItems( items );

    // Mode: the modes with their keys, then back and forward
    GUI::CWorkspace* active = GUCEF_NULL;
    if ( GUCEF_NULL != m_frame )
    {
        GUI::CWorkspaceManager& workspaces = m_frame->GetWorkspaces();
        active = workspaces.GetActive();
        GUI::CKeyboardShortcutMap& switchKeys = workspaces.GetSwitchShortcuts();
        for ( UInt32 i=0; i<workspaces.GetCount(); ++i )
        {
            GUI::CWorkspace* workspace = workspaces.GetAt( i );
            const CORE::CString actionId = GUI::CWorkspaceManager::GetSwitchActionId( workspace->GetId() );
            const CORE::CString chord = switchKeys.GetShortcutText( actionId );
            TMenuEntry entry;
            entry.path = "Mode/" + workspace->GetTitle() + ( chord.IsNULLOrEmpty() ? CORE::CString::Empty : "   " + chord );
            entry.actionId = actionId;
            entry.task = false;
            items.push_back( entry.path );
            m_menuEntries.push_back( entry );
        }
        const char* const navigation[][ 2 ] = { { "Mode/-", "" }, { "Mode/Back", "workspace.back" }, { "Mode/Forward", "workspace.forward" } };
        for ( UInt32 i=0; i<3; ++i )
        {
            TMenuEntry entry;
            entry.actionId = navigation[ i ][ 1 ];
            const CORE::CString chord = entry.actionId.IsNULLOrEmpty() ? CORE::CString::Empty : switchKeys.GetShortcutText( entry.actionId );
            entry.path = CORE::CString( navigation[ i ][ 0 ] ) + ( chord.IsNULLOrEmpty() ? CORE::CString::Empty : "   " + chord );
            entry.task = false;
            items.push_back( entry.path );
            m_menuEntries.push_back( entry );
        }
    }

    // the task menu of the mode that is shown
    if ( GUCEF_NULL != active )
        AddTaskMenuItems( *active, items, false );

    for ( UInt32 i=0; GUCEF_NULL != g_menuItemsAfterTask[ i ].path; ++i )
    {
        if ( !remote && g_menuItemsAfterTask[ i ].remoteOnly )
            continue;
        items.push_back( g_menuItemsAfterTask[ i ].path );
        TMenuEntry entry;
        entry.path = g_menuItemsAfterTask[ i ].path;
        entry.actionId = g_menuItemsAfterTask[ i ].actionId;
        entry.task = false;
        m_menuEntries.push_back( entry );
    }
    if ( GUCEF_NULL != m_menuBar )
        m_menuBar->SetProperty( GUI::EWidgetProperty_Items, GUI::JoinStringList( items ) );
    if ( GUCEF_NULL != m_frame )
        m_frame->Update();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshMenus( void )
{GUCEF_TRACE;

    ShowMenuItems();
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CWorkbenchShell::GetMenuPaths( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    for ( size_t i=0; i<m_menuEntries.size(); ++i )
        paths.push_back( m_menuEntries[ i ].path );
    return paths;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ActivateMenuPath( const CORE::CString& path )
{GUCEF_TRACE;

    // the entries are copied: an action may change the menus
    TMenuEntry found;
    bool known = false;
    for ( size_t i=0; i<m_menuEntries.size() && !known; ++i )
    {
        if ( m_menuEntries[ i ].path == path )
        {
            found = m_menuEntries[ i ];
            known = true;
        }
    }
    if ( !known || found.actionId.IsNULLOrEmpty() )
        return false;
    GUI::CWorkspaceManager* workspaces = GUCEF_NULL != m_frame ? &m_frame->GetWorkspaces() : GUCEF_NULL;
    bool done = false;
    if ( 0 == found.actionId.HasSubstr( "workspace.", true ) )
        done = GUCEF_NULL != workspaces && workspaces->HandleAction( found.actionId );
    else
    if ( found.task && GUCEF_NULL != workspaces && workspaces->HandleAction( found.actionId ) )
        done = true;
    else
    if ( ActionDocumentUndo == found.actionId || ActionDocumentRedo == found.actionId || ActionDocumentSave == found.actionId )
    {
        // as the keys of the document: the one of the mode that is shown, and that of the rig in a mode without one
        GUI::CWorkspace* active = GUCEF_NULL != workspaces ? workspaces->GetActive() : GUCEF_NULL;
        done = ( GUCEF_NULL != active && active->HandleAction( found.actionId ) ) || ( ( GUCEF_NULL == active || active->GetId() != CPackWorkspace::WorkspaceId ) && ExecuteAction( found.actionId ) );
    }
    else
        done = ExecuteAction( found.actionId );
    // what the items of the task menu can do follows what was done
    ShowMenuItems();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnMenuItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CItemEventData* item = CORE::CICloneable::CloneableAs< GUI::CItemEventData >( eventData );
    if ( GUCEF_NULL != item )
        ActivateMenuPath( item->item );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnWorkspaceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // F1 in a part of the mode without a topic of its own opens the help of the mode
    GUI::CWorkspace* active = GUCEF_NULL != m_frame ? m_frame->GetWorkspaces().GetActive() : GUCEF_NULL;
    if ( GUCEF_NULL != active && GUCEF_NULL != active->GetRoot() )
    {
        if ( active->GetRoot()->GetProperty( GUI::EWidgetProperty_HelpTopic ).IsNULLOrEmpty() )
            active->GetRoot()->SetProperty( GUI::EWidgetProperty_HelpTopic, GetModeHelpTopic( active->GetId() ) );
    }
    ShowMenuItems();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetMenuPathOfAction( const CORE::CString& actionId ) const
{GUCEF_TRACE;

    // the menu bar as it is, then the task menus of the modes that are not shown
    for ( size_t i=0; i<m_menuEntries.size(); ++i )
        if ( actionId == m_menuEntries[ i ].actionId )
            return m_menuEntries[ i ].path;
    // the items that are listed only at times (Server, while remote)
    for ( UInt32 i=0; GUCEF_NULL != g_menuItemsAfterTask[ i ].path; ++i )
        if ( actionId == g_menuItemsAfterTask[ i ].actionId )
            return g_menuItemsAfterTask[ i ].path;
    if ( GUCEF_NULL == m_frame )
        return CORE::CString::Empty;
    CWorkbenchShell& self = const_cast< CWorkbenchShell& >( *this );
    const GUCEF::vector< TMenuEntry > shown = m_menuEntries;
    CORE::CString path;
    GUI::CWorkspaceManager& workspaces = m_frame->GetWorkspaces();
    GUI::TStringVector unused;
    for ( UInt32 w=0; w<workspaces.GetCount() && path.IsNULLOrEmpty(); ++w )
    {
        self.m_menuEntries.clear();
        self.AddTaskMenuItems( *workspaces.GetAt( w ), unused, true );
        for ( size_t i=0; i<m_menuEntries.size() && path.IsNULLOrEmpty(); ++i )
            if ( actionId == m_menuEntries[ i ].actionId )
                path = m_menuEntries[ i ].path;
    }
    self.m_menuEntries = shown;
    return path;
}

/*-------------------------------------------------------------------------*/

GUI::CGUIContext*
CWorkbenchShell::GetGUIContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchShell::GetMenuBar( void ) const
{GUCEF_TRACE;

    return m_menuBar;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetDeveloperConsole( GUI::CDeveloperConsoleForm* console )
{GUCEF_TRACE;

    m_console = console;
}

/*-------------------------------------------------------------------------*/

GUI::CDeveloperConsoleForm*
CWorkbenchShell::GetDeveloperConsole( void ) const
{GUCEF_TRACE;

    return m_console;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRootTextInput( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CTextEventData* text = CORE::CICloneable::CloneableAs< GUI::CTextEventData >( eventData );
    if ( GUCEF_NULL == text || text->handled || GUI::EVENTPHASE_BUBBLE == text->phase || GUCEF_NULL == m_console )
        return;
    // the character of the console key that reached the window, or the character a layout has on another key
    if ( m_console->HandleText( text->text ) )
        text->handled = true;
}

/*-------------------------------------------------------------------------*/

CViewPresetTracker&
CWorkbenchShell::GetViewPresetTracker( void )
{GUCEF_TRACE;

    return m_viewPreset;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetViewPresetLabel( void ) const
{GUCEF_TRACE;

    return m_viewPreset.GetLabel();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsFourViewsShown( void ) const
{GUCEF_TRACE;

    return m_viewPreset.IsFourViews();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ApplyViewPreset( const CORE::CString& name )
{GUCEF_TRACE;

    CViewPresetTracker::EPreset preset = CViewPresetTracker::PRESET_FRAME;
    if ( !CViewPresetTracker::TryParsePreset( name, preset ) || CViewPresetTracker::PRESET_CUSTOM == preset )
        return false;
    m_viewPreset.Apply( preset, m_controller );
    ApplyViewLayout();
    ShowViewPresetLabel();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetDefaultViewPreset( EAssetKind kind, const CORE::CString& presetName )
{GUCEF_TRACE;

    if ( (Int32) kind >= 0 && (Int32) kind < (Int32) ASSETKIND_COUNT )
        m_defaultViewPresets[ kind ] = presetName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetDefaultViewPreset( EAssetKind kind ) const
{GUCEF_TRACE;

    return (Int32) kind >= 0 && (Int32) kind < (Int32) ASSETKIND_COUNT ? m_defaultViewPresets[ kind ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ResetViewPreset( EAssetKind kind )
{GUCEF_TRACE;

    // a new asset starts framed; the four views stay while they are on, and the kind may name a preset of its own
    CViewPresetTracker::EPreset preset = m_viewPreset.IsFourViews() ? CViewPresetTracker::PRESET_FOUR_VIEWS : CViewPresetTracker::PRESET_FRAME;
    CViewPresetTracker::EPreset named = CViewPresetTracker::PRESET_FRAME;
    if ( !GetDefaultViewPreset( kind ).IsNULLOrEmpty() && CViewPresetTracker::TryParsePreset( GetDefaultViewPreset( kind ), named ) && CViewPresetTracker::PRESET_CUSTOM != named )
        preset = named;
    m_viewPreset.Apply( preset, m_controller );
    ApplyViewLayout();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ApplyViewLayout( void )
{GUCEF_TRACE;

    if ( !m_stage.IsInitialized() )
        return;
    const bool wanted = m_viewPreset.IsFourViews();
    if ( !m_stage.SetViewLayout( wanted ? CWorkbenchViewLayout::MakeFourViews() : CWorkbenchViewLayout::MakeSingle() ) )
        return;
    m_stage.ApplyController( m_controller );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateViewPreset( void )
{GUCEF_TRACE;

    if ( m_viewPreset.Update( m_controller ) )
        ShowViewPresetLabel();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowViewPresetLabel( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport )
        return;
    // what the shell puts in the list itself is no choice of the user: no preset is applied because of it
    m_updatingViewLabel = true;
    if ( m_viewPreset.IsCustom() )
        m_viewport->SetToggleDisplayText( CWorkbenchStageView::ToggleView, m_viewPreset.GetLabel() );
    else
        m_viewport->SetToggleChoiceSilently( CWorkbenchStageView::ToggleView, (Int32) m_viewPreset.GetPreset() );
    m_updatingViewLabel = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRootKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CKeyEventData* key = CORE::CICloneable::CloneableAs< GUI::CKeyEventData >( eventData );
    if ( GUCEF_NULL == key || key->handled || GUI::EVENTPHASE_BUBBLE == key->phase )
        return;
    if ( HandleKey( key->keyCode, key->modifiers ) )
        key->handled = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnOpenActionRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* action = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == action )
        return;
    if ( ActionOpenFolder == action->GetData() )
        ShowOpenFolderDialog();
    else
    if ( ActionOpenArchive == action->GetData() )
        ShowOpenArchiveDialog();
    else
    if ( ActionOpenFile == action->GetData() )
        ShowOpenFileDialog();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnOpenRecentChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != path )
        OpenLocation( path->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnOpenDialogAccepted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CFileSystemDialogForm* dialog = static_cast< GUI::CFileSystemDialogForm* >( notifier );
    if ( ( dialog != m_folderDialog && dialog != m_archiveDialog && dialog != m_fileDialog ) || dialog->GetSelection().empty() )
        return;
    const GUI::CFileSystemDialogForm::TSelection& selection = dialog->GetSelection().front();
    if ( IsVfsRootName( selection.rootName ) )
        OpenVfsSelection( selection.path );
    else
        OpenLocation( selection.path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::Update( UInt32 thumbnailBudgetInMs )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    if ( GUCEF_NULL != m_frame )
        m_frame->Update();
    UpdateJobSummary( 0 );
    m_logger.Pump( m_report );
    m_loader.Update();
    m_rigSession.Update();
    UpdateChangeSet();
    // the documents with edits that are not saved, for the badges of the modes (a change of the flags only is told)
    m_assetContext.SetDirty( CWorkbenchAssetContext::DOCUMENT_RIG, m_rigSession.IsModified() );
    // a rebase of the working copy of the rig that is open would read it again over its steps that are not saved
    if ( !m_changeSet.IsNULL() )
        m_changeSet->SetUnsavedEditsPath( m_rigSession.IsActive() && m_rigSession.IsModified() ? m_rigSession.GetPlace().servicePath : CORE::CString::Empty );
    m_assetContext.SetDirty( CWorkbenchAssetContext::DOCUMENT_CLIP, GUCEF_NULL != m_animation && m_animation->IsClipModified() );
    // the time line gets the height it asks for (the rows of clips, the key tracks), as far as the 3D view keeps room for its tool
    // bar and the panels over it; the time line fits its key track rows into what it gets
    if ( GUCEF_NULL != m_timeline && GUCEF_NULL != m_timelineHost && GUCEF_NULL != m_viewportHost && GUCEF_NULL != m_timelineHost->GetParentWidget() )
    {
        Int32 height = (Int32) m_timeline->GetPreferredHeight();
        const Int32 page = m_timelineHost->GetParentWidget()->GetRect().height;
        if ( page > 0 && height > page - (Int32) MinimumViewportHeight )
            height = page - (Int32) MinimumViewportHeight;
        if ( page > 0 && height > page * 45 / 100 )
            height = page * 45 / 100;
        if ( height < (Int32) TimelineHeight )
            height = (Int32) TimelineHeight;
        // painting weights needs the height for the brush panel and the model, and nothing of the time line: it makes way
        const bool painting = GUCEF_NULL != m_weightPaint && m_weightPaint->IsOn() && ASSETKIND_MODEL == m_assetContext.GetShownKind();
        if ( painting )
            height = 0;
        if ( m_timelineHost->IsVisible() == painting )
            m_timelineHost->SetVisibility( !painting );
        if ( height != m_timelineHeight )
        {
            m_timelineHeight = height;
            const CORE::CString text = CORE::Int32ToString( height );
            m_timelineHost->SetProperty( GUI::EWidgetProperty_Position, "0,0 1,-" + text );
            m_timelineHost->SetProperty( GUI::EWidgetProperty_Size, "1,0 0," + text );
            m_viewportHost->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,-" + text );
        }
    }
    if ( GUCEF_NULL != m_animation )
    {
        GUI::CWidget* toolbar = GUCEF_NULL != m_viewport ? m_viewport->GetWidget( "Toolbar" ) : GUCEF_NULL;
        m_animation->PlaceForms( ( GUCEF_NULL != toolbar ? (Int32) toolbar->GetRect().height : 0 ) + 8 );
        m_animation->Update();
    }
    if ( GUCEF_NULL != m_reduction )
    {
        GUI::CWidget* toolbar = GUCEF_NULL != m_viewport ? m_viewport->GetWidget( "Toolbar" ) : GUCEF_NULL;
        m_reduction->Update( ( GUCEF_NULL != toolbar ? (Int32) toolbar->GetRect().height : 0 ) + 8 );
    }
    if ( GUCEF_NULL != m_surfaceInspection )
    {
        GUI::CWidget* toolbar = GUCEF_NULL != m_viewport ? m_viewport->GetWidget( "Toolbar" ) : GUCEF_NULL;
        m_surfaceInspection->Update( ( GUCEF_NULL != toolbar ? (Int32) toolbar->GetRect().height : 0 ) + 8 );
    }
    m_presenter->m_indexLoader.Update();
    m_presenter->m_folderSummaryLoader.Update();
    m_presenter->m_presentationSummaryLoader.Update();
    UpdateModelServices();
    m_modelConversion.Update();
    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->Update();
    if ( GUCEF_NULL != m_photoboothWorkspace )
        m_photoboothWorkspace->Update();
    if ( GUCEF_NULL != m_importWorkspace )
        m_importWorkspace->Update();
    if ( GUCEF_NULL != m_riggingWorkspace )
        m_riggingWorkspace->Update();
    if ( GUCEF_NULL != m_animatorWorkspace )
        m_animatorWorkspace->Update();
    if ( GUCEF_NULL != m_effects )
        m_effects->Update();
    if ( m_audio.IsInitialized() )
    {
        // the sounds advance in real time; the listener follows the camera of the stage
        const UInt64 now = MT::PrecisionTickCount();
        const UInt64 resolution = MT::PrecisionTimerResolution();
        const Float32 seconds = 0 != resolution && 0 != m_audioTick ? (Float32) ( (Float64) ( now - m_audioTick ) / (Float64) resolution ) : 0.0f;
        m_audioTick = now;
        m_audio.Update( seconds < 0.25f ? seconds : 0.25f );
    }
    // the sequences, grass and terrain levels of detail of a loaded scene follow the clock and the camera
    m_presenter->m_scene.Update();
    if ( GUCEF_NULL != m_effectsWorkspace )
        m_effectsWorkspace->Update();
    if ( GUCEF_NULL != m_packSession && GUCEF_NULL != m_packWorkspace )
    {
        m_packSession->SetStore( GUCEF_NULL != m_sources ? m_sources->GetServicePtr() : ASSETSTORE::TAssetStoreServicePtr(),
                                 GUCEF_NULL != m_sources ? m_sources->GetRemoteFiles() : GUCEF_NULL );
        m_packSession->SetPublishFolder( GUCEF_NULL != m_sources ? m_sources->GetSettings().packPublishFolder : CORE::CString() );
        m_packSession->Update();
        SyncPackProjectTools();
        m_packWorkspace->Update();
        if ( GUCEF_NULL != m_frame && m_frame->IsBarVisible() != m_packWorkspace->IsLinkBarWanted() )
            m_frame->SetBarVisible( !m_frame->IsBarVisible() );
    }
    if ( GUCEF_NULL != m_handoff )
        m_handoff->Update();
    if ( GUCEF_NULL != m_packs )
        m_packs->Update();
    if ( !m_enterPath.IsNULLOrEmpty() )
        TryPendingEnter();
    if ( !m_storeBrowsePath.IsNULLOrEmpty() )
        TryPendingStoreBrowse();
    if ( !m_revealPath.IsNULLOrEmpty() )
        TryPendingReveal();
    m_presenter->m_presentationJobActive = m_presenter->m_presentationJobActive && m_loader.IsBusy();
    // the conversion of the scene of a pack that takes longer than the preference allows is cancelled (the importer stops within a moment,
    // what it did is dropped) and the generated showcase is shown; it loads in another thread pool, as the one of the conversion is busy
    // until the importer has seen the cancel
    if ( m_presenter->m_presentationJobActive && CPackPresentation::KIND_SCENE_DEMO == m_presenter->m_presentationJobKind && m_loader.IsBusy() && m_presenter->m_presentationRetries < 2 &&
         ( MT::PrecisionTickCount() - m_presenter->m_presentationStartTick ) * 1000 / MT::PrecisionTimerResolution() > (UInt64) m_preferences->maxSceneSeconds * 1000 )
    {
        ++m_presenter->m_presentationRetries;
        m_presenter->m_presentationJobActive = false;
        const CORE::CString root = m_presenter->m_packRoot;
        const CORE::CString reason = "The conversion of the scene took longer than " + CORE::UInt32ToString( m_preferences->maxSceneSeconds ) + " s and was cancelled";
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: " << reason );
        m_loader.Cancel();
        m_loader.SetThreadPoolName( CAssetLoader::DefaultThreadPoolName + "_" + CORE::UInt32ToString( ++m_poolSerial ) );
        m_presenter->StartPackPresentation( root, CORE::CString::Empty, false, CPackPresentation::KIND_SCENE_DEMO, reason );
    }
    if ( GUCEF_NULL != m_thumbnails )
        m_thumbnails->Update( thumbnailBudgetInMs );
    if ( GUCEF_NULL != m_sources )
        m_sources->Update( thumbnailBudgetInMs );
    // the answers about the settings of the server, also while their page is closed (the console asks too)
    if ( GUCEF_NULL != m_serverSettingsController )
        m_serverSettingsController->Update();
}

/*-------------------------------------------------------------------------*/

CReportLogger&
CWorkbenchShell::GetLogger( void )
{GUCEF_TRACE;

    return m_logger;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnStageFrameStarted( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( !m_initialized || !m_stage.IsInitialized() )
        return;
    UpdateJobSummary( deltaInMs );
    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->OnFrame();
    if ( m_controller.ConsumeChanged() )
    {
        if ( GUCEF_NULL != m_surfaceInspection )
            m_surfaceInspection->OnCameraMoved( m_controller );
        if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
            m_model.Update( m_controller );
        else
        if ( ASSETKIND_MATERIAL == m_assetContext.GetShownKind() )
            m_presenter->m_material.GetPreview().Update( m_controller );
        m_stage.ApplyController( m_controller );
        UpdateViewPreset();
        m_inspectorStale = true;
        m_idleInMs = 0;
    }
    else
    if ( m_inspectorStale )
    {
        // the distance and the level of detail in the inspector follow the camera once it has come to rest
        m_idleInMs += deltaInMs;
        if ( m_idleInMs > 300 )
        {
            m_inspectorStale = false;
            if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
                RefreshInspector();
        }
    }
    if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
    {
        m_jointEdit.Update();
        m_addBone.Update();
        m_addChain.Update();
        if ( GUCEF_NULL != m_weightPaint )
        {
            GUI::CWidget* toolbar = GUCEF_NULL != m_viewport ? m_viewport->GetWidget( "Toolbar" ) : GUCEF_NULL;
            m_weightPaint->Update( ( GUCEF_NULL != toolbar ? (Int32) toolbar->GetRect().height : 0 ) + 8 );
        }
        // the tool bar takes another number of rows when the window changes its size
        PlaceChainForm();
    }
    if ( m_stageView.IsDrawing() && m_stage.IsDirty() )
        m_stage.Render();
    m_presenter->UpdateAutoThumbnailCapture( deltaInMs );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      PACK PRESENTATIONS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetPreferences( CWorkbenchPreferences* preferences )
{GUCEF_TRACE;

    m_preferences = GUCEF_NULL != preferences ? preferences : &m_ownPreferences;
    if ( GUCEF_NULL != m_capture )
        m_capture->SetPreferCookedFlag( &m_preferences->preferCookedOutput );
    m_presenter->m_autoThumbnails.SetEnabled( m_preferences->automaticThumbnails );
    ApplyActiveLightRig();
    if ( m_initialized )
        SetModelToggles( m_toggleForMaterial );
    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->OnPreferencesReplaced();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ApplyLightRig( const CORE::CString& name )
{GUCEF_TRACE;

    const CStageLightRig* rig = m_preferences->FindLightRig( name );
    if ( GUCEF_NULL == rig )
        return false;
    m_stage.SetLightRig( *rig );
    if ( !( m_preferences->activeLightRig == name ) )
    {
        m_preferences->activeLightRig = name;
        RaisePreferencesChanged();
    }
    ShowLightRigLabel();
    if ( GUCEF_NULL != m_photobooth )
        m_photobooth->OnLightRigApplied();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ApplyActiveLightRig( void )
{GUCEF_TRACE;

    const CStageLightRig* rig = m_preferences->FindLightRig( m_preferences->activeLightRig );
    if ( GUCEF_NULL != rig )
        m_stage.SetLightRig( *rig );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowLightRigLabel( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport )
        return;
    CORE::CString::StringVector rigNames;
    m_preferences->GetLightRigNames( rigNames );
    const CORE::CString& shown = m_stage.GetLightRig().name;
    for ( size_t i=0; i<rigNames.size(); ++i )
    {
        if ( rigNames[ i ] == shown )
        {
            m_viewport->SetToggleChoiceSilently( CWorkbenchStageView::ToggleLighting, (Int32) i );
            return;
        }
    }
    // a rig that is not in the list (any more): the list says its name
    m_viewport->SetToggleDisplayText( CWorkbenchStageView::ToggleLighting, shown );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnViewportClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CViewportClickTool::TClickedEventData* click = static_cast< const CViewportClickTool::TClickedEventData* >( eventData );
    if ( GUCEF_NULL != click )
        m_presenter->PickShowcaseModel( click->GetData().x, click->GetData().y );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::SetJointSelectMode( bool joints )
{GUCEF_TRACE;

    if ( joints && !m_model.GetSkeletonOverlay().IsAttached() )
        return false;
    // the joints are picked where they are seen: through the model
    if ( joints )
    {
        m_model.GetSkeletonOverlay().SetXRay( true );
        m_model.SetSkeletonVisible( true );
    }
    m_jointPick.SetActive( joints );
    if ( GUCEF_NULL != m_viewport )
        m_viewport->SetToggleChoiceSilently( CWorkbenchStageView::ToggleBones, GetSkeletonChoice() );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchShell::GetSkeletonChoice( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_weightPaint && m_weightPaint->IsOn() )
        return CWorkbenchStageView::SKELETONCHOICE_PAINT;
    if ( m_rigSession.IsActive() || m_rigSession.IsLoading() )
        return CRigEditSession::MODE_BIND == m_rigSession.GetMode() ? CWorkbenchStageView::SKELETONCHOICE_BIND : CWorkbenchStageView::SKELETONCHOICE_POSE;
    if ( m_jointPick.IsActive() )
        return CWorkbenchStageView::SKELETONCHOICE_JOINTS;
    if ( !m_model.IsSkeletonVisible() )
        return CWorkbenchStageView::SKELETONCHOICE_OFF;
    return m_model.GetSkeletonOverlay().GetXRay() ? CWorkbenchStageView::SKELETONCHOICE_XRAY : CWorkbenchStageView::SKELETONCHOICE_ON;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnJointModeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // Tab in the viewport switched the mode: the toolbar and the skeleton follow
    SetJointSelectMode( m_jointPick.IsActive() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRigSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_assetContext.GetShownKind() )
        return;
    ShowSelectedJointInTree();
    RefreshInspector();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowSelectedJointInTree( void )
{GUCEF_TRACE;

    const CSkeletonOverlay& overlay = m_model.GetSkeletonOverlay();
    const Int32 joint = overlay.FindJoint( m_rigSelection.GetPrimary() );
    if ( GUCEF_NULL == m_sceneBrowser || joint < 0 || m_syncingJointTree )
        return;
    // the folder of the joint, with the joint itself selected in it
    const CSkeletonOverlay::SJoint& entry = overlay.GetJoint( (UInt32) joint );
    m_syncingJointTree = true;
    m_sceneBrowser->NavigateTo( SkeletonRootName, entry.treePath );
    CORE::CString::StringVector names;
    const Int32 slash = entry.treePath.HasChar( '/', false );
    names.push_back( entry.treePath.SubstrFromRange( (UInt32) ( slash + 1 ), entry.treePath.Length() ) + ".joint" );
    m_sceneBrowser->SelectNames( names );
    m_syncingJointTree = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::SelectJointsOfTree( const CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    const CSkeletonOverlay& overlay = m_model.GetSkeletonOverlay();
    CORE::CString::StringVector names;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        const Int32 joint = overlay.FindJointByTreePath( paths[ i ] );
        if ( joint >= 0 )
            names.push_back( overlay.GetJoint( (UInt32) joint ).name );
    }
    if ( names.empty() )
        return false;
    m_syncingJointTree = true;
    m_rigSelection.SelectAll( names );
    m_syncingJointTree = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchPreferences&
CWorkbenchShell::GetPreferences( void )
{GUCEF_TRACE;

    return *m_preferences;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RaisePreferencesChanged( void )
{GUCEF_TRACE;

    NotifyObservers( PreferencesChangedEvent );
}

/*-------------------------------------------------------------------------*/

GUI::CContentBrowserForm* CWorkbenchShell::GetBrowser( void ) const { return m_browser; }
CWorkbenchPackDecorator* CWorkbenchShell::GetPackDecorator( void ) const { return m_packs; }
GUI::CBreadcrumbBar* CWorkbenchShell::GetBreadcrumbBar( void ) const { return m_breadcrumb; }
GUI::CContentBrowserForm* CWorkbenchShell::GetSceneBrowser( void ) const { return m_sceneBrowser; }
GUI::CViewportForm* CWorkbenchShell::GetViewport( void ) const { return m_viewport; }
GUI::CTimelineForm* CWorkbenchShell::GetTimeline( void ) const { return m_timeline; }
GUI::CPropertyInspectorForm* CWorkbenchShell::GetInspector( void ) const { return m_inspector; }
GUI::CImageViewForm* CWorkbenchShell::GetImageView( void ) const { return m_imageView; }
GUI::CImageViewForm* CWorkbenchShell::GetUvView( void ) const { return m_uvView; }
GUI::CReportViewForm* CWorkbenchShell::GetReport( void ) const { return m_report; }
GUI::CTransferQueueForm* CWorkbenchShell::GetTransfers( void ) const { return m_transfers; }
GUI::COpenActionStripForm* CWorkbenchShell::GetOpenStrip( void ) const { return m_openStrip; }
GUI::CFileSystemDialogForm* CWorkbenchShell::GetFolderDialog( void ) const { return m_folderDialog; }
GUI::CFileSystemDialogForm* CWorkbenchShell::GetArchiveDialog( void ) const { return m_archiveDialog; }
GUI::CFileSystemDialogForm* CWorkbenchShell::GetFileDialog( void ) const { return m_fileDialog; }
CAssetSourcesPane* CWorkbenchShell::GetSources( void ) const { return m_sources; }
CWorkbenchSignIn* CWorkbenchShell::GetSignIn( void ) const { return m_signIn; }
CThumbnailProvider* CWorkbenchShell::GetThumbnailProvider( void ) const { return m_thumbnails; }
CIWorkbenchStage& CWorkbenchShell::GetStage( void ) { return m_stage; }
COrbitController& CWorkbenchShell::GetController( void ) { return m_controller; }
CAssetCapture* CWorkbenchShell::GetCapture( void ) const { return m_capture; }
CIWorkbenchStageBackend* CWorkbenchShell::GetBackend( void ) const { return m_backend; }

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetCookTarget( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_backend ? m_backend->GetCookTarget() : CORE::CString( ASSETSTORE::CAssetTargetTable::DefaultTargetId );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ApplyCookTargetSetting( CPackAssetConverter::SRequest& request ) const
{GUCEF_TRACE;

    request.cookTargets = m_preferences->cookTargets;
}

/*-------------------------------------------------------------------------*/

CCookedOutputResolver::SOptions
CWorkbenchShell::GetCookedOutputOptions( void ) const
{GUCEF_TRACE;

    CCookedOutputResolver::SOptions options;
    options.cookTarget = GetCookTarget();
    return options;
}

/*-------------------------------------------------------------------------*/
CModelView& CWorkbenchShell::GetModelView( void ) { return m_model; }
CRigSelection& CWorkbenchShell::GetRigSelection( void ) { return m_rigSelection; }
CJointPickTool& CWorkbenchShell::GetJointPickTool( void ) { return m_jointPick; }
CMaterialView& CWorkbenchShell::GetMaterialView( void ) { return m_presenter->m_material; }
CTextureView& CWorkbenchShell::GetTextureView( void ) { return m_presenter->m_texture; }
CSceneView& CWorkbenchShell::GetSceneView( void ) { return m_presenter->m_scene; }
CIStageParticlePreview& CWorkbenchShell::GetParticlePreview( void ) { return *m_presenter->m_particles; }
CWorkbenchAssetContext& CWorkbenchShell::GetAssetContext( void ) { return m_assetContext; }
bool CWorkbenchShell::IsStageBound( void ) const { return m_stageView.IsStageBound(); }
CWorkbenchStageView& CWorkbenchShell::GetStageView( void ) { return m_stageView; }
GUI::CActivityService& CWorkbenchShell::GetActivityService( void ) { return m_activity; }
GUI::CActivityIndicatorForm* CWorkbenchShell::GetActivityIndicator( void ) const { return GUCEF_NULL != m_frame && GUCEF_NULL != m_frame->GetStatusStrip() ? &m_frame->GetStatusStrip()->GetActivityIndicator() : GUCEF_NULL; }
CAssetLoader& CWorkbenchShell::GetLoader( void ) { return m_loader; }
bool CWorkbenchShell::IsOpening( void ) const { return m_loader.IsBusy() || m_presenter->m_presentationSummaryLoader.IsBusy(); }
bool CWorkbenchShell::IsBusy( void ) const { return IsOpening() || IsRevealPending() || m_rigSession.IsBusy() || ( GUCEF_NULL != m_animation && m_animation->IsBusy() ) || ( GUCEF_NULL != m_weightPaint && m_weightPaint->IsBusy() ) || ( GUCEF_NULL != m_reduction && m_reduction->IsBusy() ) || ( GUCEF_NULL != m_surfaceInspection && m_surfaceInspection->IsBusy() ); }
CWorkbenchAnimation* CWorkbenchShell::GetAnimation( void ) const { return m_animation; }
CRigEditSession& CWorkbenchShell::GetRigEditSession( void ) { return m_rigSession; }
TWorkbenchChangeSetPtr CWorkbenchShell::GetChangeSet( void ) const { return m_changeSet; }
CJointEditTool& CWorkbenchShell::GetJointEditTool( void ) { return m_jointEdit; }
GUI::CMessageBoxForm* CWorkbenchShell::GetRigEditDialog( void ) const { return m_rigEditDialog; }
GUI::CMessageBoxForm* CWorkbenchShell::GetRigAskDialog( void ) const { return m_rigAskDialog; }
CAddBoneTool& CWorkbenchShell::GetAddBoneTool( void ) { return m_addBone; }
CAddChainTool& CWorkbenchShell::GetAddChainTool( void ) { return m_addChain; }
CChainOptionsForm* CWorkbenchShell::GetChainOptionsForm( void ) const { return m_chainForm; }
bool CWorkbenchShell::IsAsyncOpenEnabled( void ) const { return m_asyncOpen; }
void CWorkbenchShell::SetAsyncOpenEnabled( bool enabled ) { m_asyncOpen = enabled; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      WHAT THE ASSET PRESENTER DOES (CWorkbenchAssetPresenter)           //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAssetPresenter& CWorkbenchShell::GetPresenter( void ) { return *m_presenter; }
void CWorkbenchShell::CloseAsset( void ) { m_presenter->CloseAsset(); }
bool CWorkbenchShell::ShowFolderSummary( const CORE::CString& vfsFolder ) { return m_presenter->ShowFolderSummary( vfsFolder ); }
bool CWorkbenchShell::IsReadingFolderSummary( void ) const { return m_presenter->IsReadingFolderSummary(); }
const CAssetPackSummary& CWorkbenchShell::GetPackSummary( void ) const { return m_presenter->GetPackSummary(); }
CORE::CFutureResult CWorkbenchShell::OpenAssetAsync( const CORE::CString& vfsPath ) { return m_presenter->OpenAssetAsync( vfsPath ); }
void CWorkbenchShell::CancelOpening( void ) { m_presenter->CancelOpening(); }
bool CWorkbenchShell::ShowMaterial( const CORE::CString& path ) { return m_presenter->ShowMaterial( path ); }
bool CWorkbenchShell::ShowScene( const CORE::CString& path ) { return m_presenter->ShowScene( path ); }
bool CWorkbenchShell::ShowSkeleton( const CORE::CString& path ) { return m_presenter->ShowSkeleton( path ); }
bool CWorkbenchShell::ShowParticles( const CORE::CString& path ) { return m_presenter->ShowParticles( path ); }
Int32 CWorkbenchShell::PickShowcaseModel( Int32 surfaceX, Int32 surfaceY ) { return m_presenter->PickShowcaseModel( surfaceX, surfaceY ); }
bool CWorkbenchShell::IsPackPresentationEnabled( void ) const { return m_presenter->IsPackPresentationEnabled(); }
void CWorkbenchShell::SetPackPresentationEnabled( bool enabled ) { m_presenter->SetPackPresentationEnabled( enabled ); }
void CWorkbenchShell::SetPackPresentationOverride( Int32 value ) { m_presenter->SetPackPresentationOverride( value ); }
Int32 CWorkbenchShell::GetPackPresentationOverride( void ) const { return m_presenter->GetPackPresentationOverride(); }
void CWorkbenchShell::SetPresentationKindOverride( const CORE::CString& kindId ) { m_presenter->SetPresentationKindOverride( kindId ); }
void CWorkbenchShell::SetAutomaticThumbnailsEnabled( bool enabled ) { m_presenter->SetAutomaticThumbnailsEnabled( enabled ); }
CORE::CString CWorkbenchShell::GetPackKey( const CORE::CString& vfsFolder ) const { return m_presenter->GetPackKey( vfsFolder ); }
bool CWorkbenchShell::OpenPack( const CORE::CString& vfsFolder, bool explicitRequest ) { return m_presenter->OpenPack( vfsFolder, explicitRequest ); }
bool CWorkbenchShell::ShowPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& kindId, bool userChoice ) { return m_presenter->ShowPackPresentation( vfsFolder, kindId, userChoice ); }
bool CWorkbenchShell::ResetPackPresentation( void ) { return m_presenter->ResetPackPresentation(); }
bool CWorkbenchShell::LoadMoreOfPresentation( void ) { return m_presenter->LoadMoreOfPresentation(); }
bool CWorkbenchShell::HasPackPresentation( void ) const { return m_presenter->HasPackPresentation(); }
const CPackPresentation& CWorkbenchShell::GetPackPresentation( void ) const { return m_presenter->GetPackPresentation(); }
const GUCEF::vector< CPackPresentation::EKind >& CWorkbenchShell::GetOfferedPresentations( void ) const { return m_presenter->GetOfferedPresentations(); }
const CORE::CString& CWorkbenchShell::GetPackRoot( void ) const { return m_presenter->GetPackRoot(); }
CShowcaseView& CWorkbenchShell::GetShowcase( void ) { return m_presenter->GetShowcase(); }
const CORE::CString& CWorkbenchShell::GetPackCacheFolder( void ) const { return m_presenter->GetPackCacheFolder(); }
CAutoThumbnailStore& CWorkbenchShell::GetAutoThumbnails( void ) { return m_presenter->GetAutoThumbnails(); }
bool CWorkbenchShell::IsCookedOutputPreferred( void ) const { return m_presenter->IsCookedOutputPreferred(); }
void CWorkbenchShell::SetCookedOutputPreferred( bool preferred ) { m_presenter->SetCookedOutputPreferred( preferred ); }
CORE::CString CWorkbenchShell::GetShownSourceDescription( void ) const { return m_presenter->GetShownSourceDescription(); }
const CCookedOutputResolver::SCookedOutput& CWorkbenchShell::GetShownCookedOutput( void ) const { return m_presenter->GetShownCookedOutput(); }
bool CWorkbenchShell::IsConvertForOgrePending( void ) const { return m_presenter->IsConvertForOgrePending(); }
CORE::CString CWorkbenchShell::GetSourceReport( void ) const { return m_presenter->GetSourceReport(); }
bool CWorkbenchShell::ConvertForOgre( const CORE::CString& cookTarget ) { return m_presenter->ConvertForOgre( cookTarget ); }
bool CWorkbenchShell::CaptureAutoThumbnail( void ) { return m_presenter->CaptureAutoThumbnail(); }
UInt32 CWorkbenchShell::ClearAutoThumbnails( void ) { return m_presenter->ClearAutoThumbnails(); }
void CWorkbenchShell::SetOpenPacksInResourceView( bool enabled ) { m_presenter->SetOpenPacksInResourceView( enabled ); }
void CWorkbenchShell::SetResourceViewOverride( Int32 value ) { m_presenter->SetResourceViewOverride( value ); }
void CWorkbenchShell::SetResourceViewStartPath( const CORE::CString& path ) { m_presenter->SetResourceViewStartPath( path ); }
Int32 CWorkbenchShell::GetResourceViewOverride( void ) const { return m_presenter->GetResourceViewOverride(); }
CResourceViewFileSystemAccess& CWorkbenchShell::GetResourceView( void ) { return m_presenter->GetResourceView(); }
const CORE::CString& CWorkbenchShell::GetResourceViewPack( void ) const { return m_presenter->GetResourceViewPack(); }
bool CWorkbenchShell::IsIndexing( void ) const { return m_presenter->IsIndexing(); }
CAssetLoader& CWorkbenchShell::GetIndexLoader( void ) { return m_presenter->GetIndexLoader(); }
const ASSETCONVERTER::CPackIndexRunResult& CWorkbenchShell::GetLastIndexResult( void ) const { return m_presenter->GetLastIndexResult(); }
bool CWorkbenchShell::IsResourceViewShown( void ) const { return m_presenter->IsResourceViewShown(); }
void CWorkbenchShell::ShowResourceView( bool shown ) { m_presenter->ShowResourceView( shown ); }
bool CWorkbenchShell::StartPackIndex( const CORE::CString& vfsFolder, bool redo ) { return m_presenter->StartPackIndex( vfsFolder, redo ); }
bool CWorkbenchShell::ReIndexPack( void ) { return m_presenter->ReIndexPack(); }
void CWorkbenchShell::ApplyPackIndex( const CORE::CString& vfsFolder, ASSETCONVERTER::CPackIndexDocument& document, const ASSETCONVERTER::CPackIndexRunResult& result ) { m_presenter->ApplyPackIndex( vfsFolder, document, result ); }
bool CWorkbenchShell::GetResourceOfPath( const CORE::CString& browserPath, ASSETCONVERTER::CPackIndexResource& resource ) const { return m_presenter->GetResourceOfPath( browserPath, resource ); }

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE RESOURCE VIEW                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsOpenPacksInResourceView( void ) const
{GUCEF_TRACE;

    return m_presenter->m_resourceViewOverride >= 0 ? 0 != m_presenter->m_resourceViewOverride : m_preferences->openPacksInResourceView;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenPackInPlace( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_packs )
        return false;
    const CORE::CString path = "/" + CAssetMounter::NormalizePath( vfsPath );
    CWorkbenchPackDecorator::TPackInfo info;
    if ( !m_packs->GetPackInfo( path, info ) )
    {
        ReportProblem( path, "The state of " + path + " is not known: it cannot be opened as a pack now" );
        return false;
    }
    switch ( info.state )
    {
        case CWorkbenchPackDecorator::PACKSTATE_OPEN:
        {
            EnterPack( path );
            return true;
        }
        case CWorkbenchPackDecorator::PACKSTATE_OPENING:
        {
            return true;
        }
        case CWorkbenchPackDecorator::PACKSTATE_CAN_OPEN:
        case CWorkbenchPackDecorator::PACKSTATE_FAILED:
        {
            if ( m_packs->BeginOpen( path ) )
            {
                m_packOrigins[ path ] = m_browser->GetCurrentDirectory();
                return true;
            }
            break;
        }
        default:
            break;
    }
    ReportProblem( path, "The package " + path + " cannot be opened as a pack" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowViewMessage( const CORE::CString& text )
{GUCEF_TRACE;

    m_viewMessage = text;
    if ( GUCEF_NULL != m_emptyState )
    {
        m_emptyState->SetProperty( GUI::EWidgetProperty_Text, text );
        m_emptyState->SetVisibility( true );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ClearViewMessage( void )
{GUCEF_TRACE;

    if ( m_viewMessage.IsNULLOrEmpty() )
        return;
    m_viewMessage.Clear();
    if ( GUCEF_NULL != m_emptyState )
        m_emptyState->SetProperty( GUI::EWidgetProperty_Text, GetEmptyStateText() );
    UpdateEmptyState();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetViewMessage( void ) const
{GUCEF_TRACE;

    return m_viewMessage;
}

/*-------------------------------------------------------------------------*/

CWorkbenchModelConversion*
CWorkbenchShell::GetModelConversion( void ) const
{GUCEF_TRACE;

    return const_cast< CWorkbenchModelConversion* >( &m_modelConversion );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateModelServices( void )
{GUCEF_TRACE;

    // what says that the cooked files of a model are all in the cache of this computer
    if ( GUCEF_NULL != m_packs )
        m_packs->SetRemoteFileSource( GUCEF_NULL != m_sources ? m_sources->GetRemoteFiles() : GUCEF_NULL );
    // and the catalogue that says which folders are packs
    if ( GUCEF_NULL != m_packs )
        m_packs->SetService( GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL );
    // the working copies are recorded against the same service
    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    m_changeSet->SetService( service, GUCEF_NULL == service || service->IsInProcess() ? CWorkbenchChangeSet::LocalServiceKey :
                                      GetRemoteServiceKey() );
    // packs that came or went (a storage scan): the rows ask again
    if ( GUCEF_NULL != m_packs && GUCEF_NULL != m_sources )
        m_packs->SetPackSetRevision( m_sources->GetPackSetRevision() );
    if ( m_scanStart.HasAFuture() && m_scanStart.IsReady() )
    {
        const CORE::CFutureResult answered = m_scanStart;
        m_scanStart = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
        ASSETSTORE::CAssetServiceResult result;
        ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::ASSETSTORE_STATUS_OK;
        if ( !ASSETSTORE::CIAssetStoreService::TryGetFutureResult( answered, result ) )
        {
            status = ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( answered );
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
                status = ASSETSTORE::ASSETSTORE_STATUS_FAILED;
        }
        else
            status = result.status;
        NoteStorageScanAnswer( status, result );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ScanStorage( CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    if ( GUCEF_NULL == service )
    {
        message = "The asset store service is not there";
        return false;
    }
    if ( m_scanStart.HasAFuture() )
    {
        message = "A storage scan is being asked for already";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::ScanStorage;
    if ( !service->IsInProcess() )
    {
        m_scanStart = service->StartPipelineJobAsync( CORE::CString::Empty, request );
        if ( !m_scanStart.HasAFuture() )
        {
            message = "The storage scan cannot be asked for now";
            return false;
        }
        message = "The service is asked to scan its storage, see the jobs";
        return true;
    }
    ASSETSTORE::CAssetServiceResult result;
    const ASSETSTORE::TAssetStoreStatus status = service->StartPipelineJob( CORE::CString::Empty, request, result );
    NoteStorageScanAnswer( status, result );
    message = ASSETSTORE::ASSETSTORE_STATUS_OK == status ? "The storage scan is job " + result.id : result.message;
    return ASSETSTORE::ASSETSTORE_STATUS_OK == status;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::NoteStorageScanAnswer( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceResult& result )
{GUCEF_TRACE;

    CORE::CString text;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
        text = "The storage scan is job " + result.id;
    else
    if ( ASSETSTORE::ASSETSTORE_STATUS_ALREADY_EXISTS == status )
        text = result.message;
    else
    {
        text = "The storage scan was not started: " + ( result.message.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : result.message );
        if ( GUCEF_NULL != m_report )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, "storage", "The storage scan was not started", text );
    }
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << text );
    CORE::TCloneableString eventData( text );
    NotifyObservers( StorageScanAnsweredEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ActivateModel( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_packs || !CWorkbenchPackDecorator::IsModelPath( vfsPath ) )
        return false;
    const CORE::CString path = "/" + CAssetMounter::NormalizePath( vfsPath );
    if ( m_modelConversion.IsBusy( path ) || ( MODELPHASE_FETCHING == m_modelPhase && path == m_modelPath ) )
        return true;        // the row is busy: the double click is ignored
    m_modelPath = path;
    CWorkbenchPackDecorator::TModelInfo info;
    if ( !m_packs->GetModelInfo( path, info ) )
    {
        // not known yet: it is worked out (on a thread of a pool) and the model opens when it is
        m_modelPhase = MODELPHASE_STATE;
        m_packs->RequestModelState( path, false );
        return true;
    }
    if ( CWorkbenchPackDecorator::MODELSTATE_CURRENT == info.state && info.remote )
    {
        // the model is compared with its source again before its files are fetched: what was known may be old (it was the source of that conversion, not of another), and
        // what this computer knows of the files of the pack is read again in the same go
        m_modelPhase = MODELPHASE_REFRESH;
        m_packs->RequestModelState( path, true );
        return true;
    }
    BeginModelOpen( path, info );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::BeginModelOpen( const CORE::CString& path, const CWorkbenchPackDecorator::TModelInfo& info )
{GUCEF_TRACE;

    m_modelPhase = MODELPHASE_NONE;
    switch ( info.state )
    {
        case CWorkbenchPackDecorator::MODELSTATE_CURRENT:
        case CWorkbenchPackDecorator::MODELSTATE_CURRENT_CACHED:
        {
            // current on the server: the cooked files are fetched into the cache of this computer (the retry of what the views miss included), then the model opens.
            // Files that are in the cache already are taken from it at once, and the fetch makes the folders of the cooked area known to this session, which the
            // resource group of the cooked output is made from
            if ( info.remote && GUCEF_NULL != m_sources )
            {
                const CORE::CString::StringVector files = m_packs->GetModelCookedFiles( path );
                if ( m_sources->OpenRemoteModel( path, files, false ) )
                {
                    m_modelPhase = MODELPHASE_FETCHING;
                    return;
                }
            }
            OpenModelInBackground( path );
            return;
        }
        case CWorkbenchPackDecorator::MODELSTATE_NOT_CONVERTED:
        case CWorkbenchPackDecorator::MODELSTATE_OUTDATED:
        case CWorkbenchPackDecorator::MODELSTATE_FAILED:
        {
            if ( StartModelConversion( path ) )
                return;
            OpenModelInBackground( path );
            return;
        }
        case CWorkbenchPackDecorator::MODELSTATE_CONVERTING:
            return;
        case CWorkbenchPackDecorator::MODELSTATE_NOT_IN_PACK:
        {
            // nothing to convert: the quick look of the file itself, which a remote store has to hand over to this computer first
            if ( info.remote && GUCEF_NULL != m_sources )
            {
                CORE::CString::StringVector files;
                files.push_back( path );
                if ( m_sources->OpenRemoteModel( path, files, false ) )
                {
                    m_modelPhase = MODELPHASE_FETCHING;
                    return;
                }
            }
            OpenModelInBackground( path );
            return;
        }
        default:
        {
            // in no pack, or complete in the cache: the model opens as any file, from its cooked output when it has a current one
            OpenModelInBackground( path );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartModelConversion( const CORE::CString& path )
{GUCEF_TRACE;

    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_sources ? m_sources->GetService() : GUCEF_NULL;
    if ( GUCEF_NULL == service )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, path, "The model cannot be converted: there is no asset store service", "The quick look is shown" );
        return false;
    }
    // the path of the model in the VFS of the service: the remote store maps below its own root, a store of this computer is the same VFS
    CORE::CString servicePath;
    if ( !( GUCEF_NULL != m_sources->GetRemoteFiles() && m_sources->GetRemoteFiles()->ToServicePath( path, servicePath ) ) )
        servicePath = CAssetMounter::NormalizePath( path );
    // the outdated version is not shown meanwhile: the views are empty and say what happens
    m_presenter->UnloadViews();
    const bool remote = CWorkbenchPackDecorator::IsRemoteStorePath( path );
    ShowViewMessage( "Converting for " + CCookedOutputResolver::GetCookTargetEngineName( GetCookTarget() ) + ( remote ? " on the server..." : "..." ) );
    m_modelConversion.Forget( path );
    m_packs->MarkModelConverting( path );
    m_modelPhase = MODELPHASE_CONVERTING;
    if ( !m_modelConversion.Begin( *service, path, servicePath ) )
    {
        FailModelOpen( path, "the conversion could not be started" );
        return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OpenModelInBackground( const CORE::CString& path )
{GUCEF_TRACE;

    // the cooked output of a model of a remote store is compared with the source (which is read through the files of the server) on a thread of a pool: the thread of
    // the interface does not wait for the server
    m_presenter->m_knownCookedFor.Clear();
    CCookedOutputResolver::SCookedOutput cooked;
    if ( GUCEF_NULL != m_packs && m_packs->GetModelCookedOutput( path, cooked ) && cooked.IsCurrent() )
    {
        m_presenter->m_knownCooked = cooked;
        m_presenter->m_knownCookedFor = CAssetMounter::NormalizePath( path );
    }
    if ( m_presenter->OpenAssetAsync( path ).HasNoFuture() )
    {
        m_presenter->m_knownCookedFor.Clear();
        m_presenter->OpenAsset( path );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::FailModelOpen( const CORE::CString& path, const CORE::CString& message )
{GUCEF_TRACE;

    m_modelPhase = MODELPHASE_NONE;
    if ( GUCEF_NULL != m_packs )
        m_packs->MarkModelFailed( path, message );
    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? path : path.SubstrFromRange( (UInt32) slash + 1, path.Length() );
    if ( path == m_modelPath )
        ShowViewMessage( name + " cannot be shown: " + message );
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, path, "The model cannot be converted for " + CCookedOutputResolver::GetCookTargetEngineName( GetCookTarget() ), message );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::PreviewModel( const CORE::CString& path, const CWorkbenchPackDecorator::TModelInfo& info )
{GUCEF_TRACE;

    m_modelPhase = MODELPHASE_NONE;
    if ( CWorkbenchPackDecorator::MODELSTATE_CURRENT == info.state || CWorkbenchPackDecorator::MODELSTATE_CURRENT_CACHED == info.state )
    {
        ActivateModel( path );
        return;
    }
    if ( CWorkbenchPackDecorator::MODELSTATE_NOT_CONVERTED == info.state || CWorkbenchPackDecorator::MODELSTATE_OUTDATED == info.state || CWorkbenchPackDecorator::MODELSTATE_FAILED == info.state )
    {
        m_presenter->UnloadViews();
        ShowViewMessage( CORE::ExtractFilename( path ) + ": " + CWorkbenchPackDecorator::GetModelBadgeText( info, GetCookTarget() ) + ". Double-click it to convert it for " + CCookedOutputResolver::GetCookTargetEngineName( GetCookTarget() ) + " on the server." );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnModelStateReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path || GUCEF_NULL == m_packs || path->GetData() != m_modelPath )
        return;
    CWorkbenchPackDecorator::TModelInfo info;
    if ( !m_packs->GetModelInfo( m_modelPath, info ) )
        return;
    if ( MODELPHASE_STATE_PREVIEW == m_modelPhase )
    {
        PreviewModel( m_modelPath, info );
        return;
    }
    if ( MODELPHASE_STATE == m_modelPhase || MODELPHASE_REFRESH == m_modelPhase )
    {
        BeginModelOpen( m_modelPath, info );
        return;
    }
    if ( MODELPHASE_STATE_AFTER == m_modelPhase )
    {
        if ( CWorkbenchPackDecorator::MODELSTATE_CURRENT == info.state || CWorkbenchPackDecorator::MODELSTATE_CURRENT_CACHED == info.state )
            BeginModelOpen( m_modelPath, info );
        else
            FailModelOpen( m_modelPath, "the conversion ended but there is no current cooked output of the model (" + CWorkbenchPackDecorator::GetModelBadgeText( info, GetCookTarget() ).Lowercase() + ")" );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnModelConversionEnded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path || GUCEF_NULL == m_packs )
        return;
    const CWorkbenchModelConversion::SOutcome outcome = m_modelConversion.GetOutcome( path->GetData() );
    const bool wanted = MODELPHASE_CONVERTING == m_modelPhase && path->GetData() == m_modelPath;
    if ( CWorkbenchModelConversion::PHASE_FAILED == outcome.phase )
    {
        if ( wanted )
            FailModelOpen( path->GetData(), outcome.message );
        else
            m_packs->MarkModelFailed( path->GetData(), outcome.message );
        return;
    }
    // converted: what the cache and the lists of this computer know of the folders is old, the state is worked out again from what the server holds now
    // (and what the archives of Ogre listed of the folders of the cooked output, which now hold a file more)
    m_mounter.InvalidateArchiveListings( CWorkbenchPackDecorator::IsRemoteStorePath( path->GetData() ) ? CAssetMounter::RemoteStoreRoot : CAssetMounter::LocalStoreRoot );
    m_packs->ClearModelMark( path->GetData() );
    if ( GUCEF_NULL != m_sources && GUCEF_NULL != m_sources->GetRemoteFiles() )
        m_sources->GetRemoteFiles()->ForgetMetadata();
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, path->GetData(), "Converted for " + CCookedOutputResolver::GetCookTargetEngineName( GetCookTarget() ), outcome.message );
    if ( wanted )
    {
        m_modelPhase = MODELPHASE_STATE_AFTER;
        m_packs->RequestModelState( path->GetData(), true );
    }
    else
        m_packs->RequestModelState( path->GetData(), true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnSourcesRemoteOpenFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
    if ( MODELPHASE_FETCHING != m_modelPhase || GUCEF_NULL == text )
        return;
    FailModelOpen( m_modelPath, text->GetData() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ActivatePack( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_packs )
        return false;
    const CORE::CString path = "/" + CAssetMounter::NormalizePath( vfsPath );
    CWorkbenchPackDecorator::TPackInfo info;
    if ( !m_packs->GetPackInfo( path, info ) )
        return false;
    switch ( info.state )
    {
        case CWorkbenchPackDecorator::PACKSTATE_OPEN:
        case CWorkbenchPackDecorator::PACKSTATE_CAN_OPEN:
        case CWorkbenchPackDecorator::PACKSTATE_FAILED:
            return OpenPackInPlace( path );
        case CWorkbenchPackDecorator::PACKSTATE_OPENING:
            return true;        // the row is busy: the double click is ignored
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ClosePack( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_packs )
        return false;
    CWorkbenchPackDecorator::TPackInfo info;
    if ( !m_packs->GetPackInfo( vfsPath, info ) || CWorkbenchPackDecorator::PACKSTATE_OPEN != info.state )
        return false;
    return m_packs->BeginClose( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::DownloadPackFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_packs )
        return false;
    return m_packs->BeginDownload( vfsPath );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::EnterPack( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    m_enterPath = CAssetMounter::NormalizePath( vfsPath );
    m_enterStartTick = MT::PrecisionTickCount();
    m_enterAsked = false;
    TryPendingEnter();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::TryPendingEnter( void )
{GUCEF_TRACE;

    if ( m_enterPath.IsNULLOrEmpty() || GUCEF_NULL == m_browser )
        return false;
    const CORE::CString path = m_enterPath;
    // the folder of a pack of the remote store is known when the answer of the open has been taken into the metadata of the mount: the thread of
    // the interface does not wait for it, the next frame asks again
    if ( !m_enterAsked )
    {
        m_enterAsked = true;
        m_browser->Refresh();
    }
    ++m_navigatingItself;
    // the trailing separator names the folder of the pack: without it the path is the file
    const bool entered = m_browser->NavigateTo( GetVfsRootNameOfPath( path ), "/" + path + "/" );
    --m_navigatingItself;
    if ( !entered )
    {
        if ( ( MT::PrecisionTickCount() - m_enterStartTick ) * 1000 / MT::PrecisionTimerResolution() > 15000 )
        {
            m_enterPath.Clear();
            ReportProblem( path, "The pack " + path + " is open but its folder cannot be shown" );
        }
        return false;
    }
    m_enterPath.Clear();
    m_anythingOpened = true;
    UpdateEmptyState();
    if ( CAssetMounter::NormalizePath( m_packNoticePath ) == path )
        HidePackNotice();
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, path, "Opened as a folder in the VFS" );
    // a pack of this computer is presented as a pack is
    if ( !CWorkbenchPackDecorator::IsRemoteStorePath( path ) )
        m_presenter->OpenPack( path, false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ShowPackNotice( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_packNoticeHost || GUCEF_NULL == m_packNoticeLabel )
        return;
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? path : path.SubstrFromRange( (UInt32) slash + 1, path.Length() );
    m_packNoticePath = path;
    m_packNoticeText = CWorkbenchPackDecorator::IsRemoteStorePath( path ) ? name + " is open on the server" : name + " is open";
    m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_Text, m_packNoticeText );
    m_packNoticeLabel->SetProperty( GUI::EWidgetProperty_Tooltip, m_packNoticeText );
    if ( GUCEF_NULL != m_breadcrumb )
        m_breadcrumb->SetProperty( GUI::EWidgetProperty_Size, ( "1,-" + CORE::UInt32ToString( PackNoticeWidth ) + " 1,0" ).C_String() );
    m_packNoticeHost->SetVisibility( true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::HidePackNotice( void )
{GUCEF_TRACE;

    m_packNoticePath.Clear();
    m_packNoticeText.Clear();
    if ( GUCEF_NULL != m_packNoticeHost )
        m_packNoticeHost->SetVisibility( false );
    if ( GUCEF_NULL != m_breadcrumb )
        m_breadcrumb->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::IsPackNoticeShown( void ) const
{GUCEF_TRACE;

    return !m_packNoticePath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetPackNoticeText( void ) const
{GUCEF_TRACE;

    return m_packNoticeText;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchShell::GetPackNoticePath( void ) const
{GUCEF_TRACE;

    return m_packNoticePath;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::AcceptPackNotice( void )
{GUCEF_TRACE;

    if ( m_packNoticePath.IsNULLOrEmpty() )
        return false;
    const CORE::CString path = m_packNoticePath;
    HidePackNotice();
    EnterPack( path );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdatePackActions( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_browser || GUCEF_NULL == m_packs )
        return;
    // the menu of a pack: what can be done with it now; other files have no menu
    GUI::TContextMenuItemVector actions;
    if ( IsVfsRootName( m_browser->GetCurrentRootName() ) )
    {
        const CORE::CString::StringVector selected = m_browser->GetSelectedPaths();
        CWorkbenchPackDecorator::TPackInfo info;
        if ( 1 == selected.size() && m_packs->GetPackInfo( selected[ 0 ], info ) &&
             ( CWorkbenchPackDecorator::PACKSTATE_CAN_OPEN == info.state || CWorkbenchPackDecorator::PACKSTATE_OPEN == info.state ||
               CWorkbenchPackDecorator::PACKSTATE_OPENING == info.state || CWorkbenchPackDecorator::PACKSTATE_FAILED == info.state ) )
        {
            const bool busy = m_packs->IsBusy( selected[ 0 ] );
            CORE::CString openText = "Open";
            if ( CWorkbenchPackDecorator::PACKSTATE_OPEN == info.state )
                openText = "Browse";
            else
            if ( CWorkbenchPackDecorator::PACKSTATE_FAILED == info.state )
                openText = "Retry";
            actions.push_back( GUI::CContextMenuItem( ActionPackOpen, openText, "Enter", !busy ) );
            actions.push_back( GUI::CContextMenuItem( ActionPackClose, info.remote ? "Close on server" : "Close", CORE::CString::Empty, !busy && CWorkbenchPackDecorator::PACKSTATE_OPEN == info.state ) );
            if ( info.remote )
            {
                actions.push_back( GUI::CContextMenuItem::Separator() );
                actions.push_back( GUI::CContextMenuItem( ActionPackDownload, "Download file", CORE::CString::Empty, !busy ) );
            }
        }
    }
    // a model whose conversion failed: Retry
    if ( actions.empty() && IsVfsRootName( m_browser->GetCurrentRootName() ) )
    {
        const CORE::CString::StringVector selected = m_browser->GetSelectedPaths();
        CWorkbenchPackDecorator::TModelInfo model;
        if ( 1 == selected.size() && m_packs->GetModelInfo( selected[ 0 ], model ) && CWorkbenchPackDecorator::MODELSTATE_FAILED == model.state )
            actions.push_back( GUI::CContextMenuItem( ActionModelRetry, "Retry", "Convert again", true ) );
    }
    // what the active workspace adds (the handoffs of the Catalog)
    if ( !m_extraItemActions.empty() )
    {
        if ( !actions.empty() )
            actions.push_back( GUI::CContextMenuItem::Separator() );
        actions.insert( actions.end(), m_extraItemActions.begin(), m_extraItemActions.end() );
    }
    // what the pack designer does with an asset, in every workspace
    if ( GUCEF_NULL != m_packWorkspace && IsVfsRootName( m_browser->GetCurrentRootName() ) )
    {
        const GUI::CContentBrowserForm::TInt32Vector selection = m_browser->GetSelection();
        if ( !selection.empty() )
        {
            if ( !actions.empty() )
                actions.push_back( GUI::CContextMenuItem::Separator() );
            m_packWorkspace->GetAssetActions( !m_browser->GetListedItem( (UInt32) selection[ 0 ] ).isDirectory, actions );
        }
    }
    m_browser->SetItemActions( actions );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshBreadcrumb( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_breadcrumb || GUCEF_NULL == m_browser )
        return;
    const GUI::CBreadcrumbBar::TItemVector items = m_browser->GetBreadcrumbItems();
    const GUI::CBreadcrumbBar::TItemVector& shown = m_breadcrumb->GetItems();
    bool same = items.size() == shown.size();
    for ( size_t i=0; same && i<items.size(); ++i )
        same = items[ i ].id == shown[ i ].id && items[ i ].text == shown[ i ].text && items[ i ].iconName == shown[ i ].iconName;
    if ( !same )
    {
        m_breadcrumb->SetItems( items );
        // the whole path, for the segments that are shortened or collapsed into the "..." item
        CORE::CString path;
        for ( size_t i=0; i<items.size(); ++i )
            path += ( 0 == i ? CORE::CString::Empty : CORE::CString( " > " ) ) + items[ i ].text;
        m_breadcrumb->SetProperty( GUI::EWidgetProperty_Tooltip, path );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserItemAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* action = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == action || GUCEF_NULL == m_browser )
        return;
    const CORE::CString::StringVector selected = m_browser->GetSelectedPaths();
    if ( selected.empty() )
        return;
    if ( GUCEF_NULL != m_packWorkspace && 0 == action->GetData().HasSubstr( CPackWorkspace::ActionPrefix, true ) )
    {
        // several assets can be added or saved at once; a link has one
        const CORE::CString actionId = action->GetData();
        const bool isForAll = CPackWorkspace::ActionAssetAdd == actionId || CPackWorkspace::ActionAssetSave == actionId;
        for ( size_t s=0; s<selected.size() && ( isForAll || 0 == s ); ++s )
            m_packWorkspace->RunAssetAction( actionId, CAssetMounter::NormalizePath( selected[ s ] ) );
        return;
    }
    if ( ActionPackOpen == action->GetData() )
        ActivatePack( selected[ 0 ] );
    else
    if ( ActionPackClose == action->GetData() )
        ClosePack( selected[ 0 ] );
    else
    if ( ActionPackDownload == action->GetData() )
        DownloadPackFile( selected[ 0 ] );
    else
    if ( ActionModelRetry == action->GetData() )
    {
        // the mark of the failure goes, and the model is opened as a double click does it
        if ( GUCEF_NULL != m_packs )
            m_packs->ClearModelMark( selected[ 0 ] );
        m_modelConversion.Forget( "/" + CAssetMounter::NormalizePath( selected[ 0 ] ) );
        ActivateModel( selected[ 0 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnPackOpenFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* pack = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == pack || GUCEF_NULL == m_packs )
        return;
    const CORE::CString path = pack->GetData();
    CORE::CString origin;
    bool hasOrigin = false;
    GUCEF::map< CORE::CString, CORE::CString >::iterator found = m_packOrigins.find( path );
    if ( found != m_packOrigins.end() )
    {
        origin = (*found).second;
        hasOrigin = true;
        m_packOrigins.erase( found );
    }
    CWorkbenchPackDecorator::TPackInfo info;
    m_packs->GetPackInfo( path, info );
    if ( CWorkbenchPackDecorator::PACKSTATE_OPEN == info.state )
    {
        if ( hasOrigin )
        {
            // the user is where the double click was: the pack is entered; elsewhere the row says so and the notice offers it
            if ( IsVfsRootName( m_browser->GetCurrentRootName() ) && CAssetMounter::NormalizePath( origin ) == CAssetMounter::NormalizePath( m_browser->GetCurrentDirectory() ) )
                EnterPack( path );
            else
                ShowPackNotice( path );
        }
    }
    else
    if ( CWorkbenchPackDecorator::PACKSTATE_FAILED == info.state )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, path, "The pack cannot be opened", info.text );
    UpdatePackActions();
    RefreshBreadcrumb();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnPackItemsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RefreshBreadcrumb();
    UpdatePackActions();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBreadcrumbClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CItemEventData* click = static_cast< const GUI::CItemEventData* >( eventData );
    if ( GUCEF_NULL == click || GUCEF_NULL == m_browser )
        return;
    // the first segment is the root: its start folder
    m_browser->NavigateTo( m_browser->GetCurrentRootName(), 0 == click->index ? CORE::CString::Empty : click->item );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnPackNoticeActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    AcceptPackNotice();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserFolderActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the double click on a group of the resource view opens the presentation of that group: effects play in four views, models stand in a grid, ...
    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path || ResourcesRootName != m_browser->GetCurrentRootName() || m_resourceViewPack.IsNULLOrEmpty() )
        return;
    CORE::CString groupId;
    bool isGroupFolder = false;
    if ( !CResourceViewFileSystemAccess::GetGroupOfPath( path->GetData(), groupId, isGroupFolder ) || !isGroupFolder )
        return;
    static const char* const presentations[][ 2 ] =
    {
        { "scenes", "scene" }, { "characters", "portrait" }, { "static-models", "grid" }, { "animations", "animation" }, { "visual-effects", "effect" },
        { "materials", "material" }, { "textures", "images" }, { "audio", "audio" }
    };
    CORE::CString kindId = "summary";
    for ( size_t i=0; i<sizeof( presentations ) / sizeof( presentations[ 0 ] ); ++i )
        if ( groupId == presentations[ i ][ 0 ] )
            kindId = presentations[ i ][ 1 ];
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The group " << groupId << " of " << m_resourceViewPack << " opens its presentation: " << kindId );
    m_presenter->ShowPackPresentation( m_resourceViewPack, kindId, false );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // in the resource view the filter line searches the whole pack, not only the folder that is open: the root lists what matches in every group
    if ( !m_initialized || GUCEF_NULL == m_resourceView || m_resourceView->GetSearch() == m_browser->GetFilter() )
        return;
    m_resourceView->SetSearch( m_browser->GetFilter() );
    if ( ResourcesRootName == m_browser->GetCurrentRootName() )
        m_browser->Refresh();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBrowserViewSwitched( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the choice of the person with the switch of the tool bar is kept
    m_preferences->resourceViewShown = m_browser->IsAlternateViewActive();
    RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      JOINT EDITING                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CWorkbenchShell::GetRigEditPlace( const CORE::CString& modelPath, CRigEditSession::SPlace& place ) const
{GUCEF_TRACE;

    place = CRigEditSession::SPlace();
    // a converted file of a store asset edits the rig of its original asset
    const CORE::CString path = CAssetMounter::NormalizePath( GetStoreOriginal( modelPath ) );
    if ( path.IsNULLOrEmpty() )
        return false;
    place.sourceVfsPath = "/" + path;
    CORE::CString root, packFolder, relative;
    if ( CCookedOutputResolver::SplitStorePath( path, root, packFolder, relative ) && !relative.IsNULLOrEmpty() )
    {
        // an asset of a pack of a store: the service has its document beside its .conversion.json in the intermediate of the pack
        place.assetPath = relative;
        place.quickLook = false;
        const CORE::CString intermediate = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::IntermediateArea ), packFolder );
        const CORE::CString serviceDocument = "/" + ASSETCONVERTER::CVfsPaths::Normalize( ASSETCONVERTER::CRigEditPostProcessor::GetDocumentPath( intermediate, relative ) );
        // the edits go into the working copy of the asset (a remote share is read only; a local pack changes through revisions too)
        CORE::CString servicePath;
        if ( CWorkbenchPackDecorator::IsRemoteStorePath( path ) )
        {
            ASSETSTORE::CRemoteAssetShares* shares = GUCEF_NULL != m_sources ? m_sources->GetRemoteFiles() : GUCEF_NULL;
            if ( GUCEF_NULL == shares || !shares->ToServicePath( path, servicePath ) )
                servicePath.Clear();
        }
        else
        {
            servicePath = path;
        }
        const CORE::CString serviceKey = GetServiceKeyOfPath( path );
        const CORE::CString workingFile = servicePath.IsNULLOrEmpty() || !m_changeSet->IsOpen() ? CORE::CString::Empty :
                                          m_changeSet->GetWorkingFilePath( serviceKey, servicePath, relative, "rig-edit", CORE::CString::Empty );
        if ( workingFile.IsNULLOrEmpty() )
        {
            // without working copies the document of the service is all there is; it cannot be saved where the share is read only
            place.documentVfsPath = serviceDocument;
            place.documentLocation = serviceDocument + " (the intermediate of the pack)";
            return true;
        }
        place.serviceKey = serviceKey;
        place.servicePath = servicePath;
        place.documentVfsPath = "/" + workingFile;
        place.baseDocumentVfsPath = serviceDocument;
        const CORE::CString& storeRoot = m_changeSet->GetStore().GetRootVfsPath();
        place.documentLocation = CORE::CombinePath( m_changeSet->GetStore().GetDiskFolder(), workingFile.CutChars( storeRoot.Length() + 1, true ) ) +
                                 " (the working copy of the asset: published as a revision)";
        // Apply and cook converts the model in the workbench cache with the files of the working copy: what the service will make of them
        CPackAssetConverter::SRequest& request = place.cookRequest;
        request.id = "rigedit_" + CPackPresentationJob::MakeId( path );
        request.cookTarget = GetCookTarget();
        ApplyCookTargetSetting( request );
        request.sourceFolder = "/" + ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::OriginalArea ), packFolder );
        request.assetPath = relative;
        request.cacheFolder = CORE::CombinePath( CORE::CombinePath( m_packCacheFolder, "rigedit" ), request.id );
        request.cook = true;
        return true;
    }
    // a model outside a pack: its document is kept in the rig edit folder of the workbench cache, the intermediate of the conversion
    // the workbench runs for it (Apply and cook)
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( path );
    CPackAssetConverter::SRequest& request = place.cookRequest;
    request.id = "rigedit_" + CPackPresentationJob::MakeId( path );
    request.cookTarget = GetCookTarget();
    ApplyCookTargetSetting( request );
    request.sourceFolder = "/" + ASSETCONVERTER::CVfsPaths::FolderOf( path );
    request.assetPath = name;
    request.cacheFolder = CORE::CombinePath( CORE::CombinePath( m_packCacheFolder, "rigedit" ), request.id );
    request.cook = true;
    place.assetPath = name;
    place.quickLook = true;
    const CORE::CString document = ASSETCONVERTER::CRigEditDocument::GetDocumentPath( name );
    place.documentVfsPath = "/" + CPackAssetConverter::GetCacheMountPoint( request ) + "/intermediate/" + document;
    place.documentLocation = CORE::CombinePath( CORE::CombinePath( CORE::RelativePath( request.cacheFolder ), "intermediate" ), document );
    return true;
}


/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::SetStoreOriginal( const CORE::CString& convertedVfsPath, const CORE::CString& originalVfsPath )
{GUCEF_TRACE;

    const CORE::CString converted = CAssetMounter::NormalizePath( convertedVfsPath );
    const CORE::CString original = CAssetMounter::NormalizePath( originalVfsPath );
    if ( converted.IsNULLOrEmpty() )
        return;
    if ( original.IsNULLOrEmpty() || original == converted )
        m_storeOriginals.erase( converted );
    else
        m_storeOriginals[ converted ] = original;
    m_historySubject.Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetStoreOriginal( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    CORE::CString::StringMap::const_iterator known = m_storeOriginals.find( path );
    if ( known != m_storeOriginals.end() )
        return (*known).second;
    // the intermediate area of a store location: the original at the same path in the pack
    const CORE::CString marker = "/" + ASSETSTORE::CPackStorageLayout::IntermediateArea + "/";
    const Int32 at = ( "/" + path ).HasSubstr( marker, false );
    if ( at >= 0 )
    {
        const CORE::CString original = ( "/" + path ).SubstrToIndex( (UInt32) at, true ) + "/" + ASSETSTORE::CPackStorageLayout::OriginalArea + "/" +
                                       ( "/" + path ).CutChars( (UInt32) at + marker.Length(), true );
        const CORE::CString normalised = CAssetMounter::NormalizePath( original );
        if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( normalised ) )
            return normalised;
    }
    return vfsPath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetServiceKeyOfPath( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    if ( !CWorkbenchPackDecorator::IsRemoteStorePath( vfsPath ) )
        return CWorkbenchChangeSet::LocalServiceKey;
    return GetRemoteServiceKey();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchShell::GetRemoteServiceKey( void ) const
{GUCEF_TRACE;

    const CORE::CString endpoint = GUCEF_NULL != m_storeConnection ? m_storeConnection->GetEndpoint() : CORE::CString::Empty;
    return endpoint.IsNULLOrEmpty() ? CORE::CString( "remote" ) : "remote-" + endpoint;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateChangeSet( void )
{GUCEF_TRACE;

    const UInt64 now = MT::PrecisionTickCount();
    const UInt64 resolution = MT::PrecisionTimerResolution();
    const UInt32 delta = 0 == resolution || 0 == m_changeRefreshTick ? 0 : (UInt32) ( ( now - m_changeRefreshTick ) * 1000 / resolution );
    m_changeRefreshTick = now;
    // what is shown next was read anew
    if ( !m_openedRevisionShown.IsNULLOrEmpty() && m_openedRevisionShown != m_assetContext.GetShownPath() )
    {
        m_openedRevisionShown.Clear();
        m_changeSet->ForgetOpenedRevision();
    }
    if ( GUCEF_NULL == m_changes )
    {
        m_changeSet->Update();
        return;
    }
    // the requests go to the service of the sources (a shell without sources keeps the service it was given); every one runs on
    // the pool of the change set, none waits here
    if ( GUCEF_NULL != m_sources )
        m_changes->SetService( m_sources->GetServicePtr() );
    m_changes->Update( delta );
    UpdateHistorySubject();
    if ( GUCEF_NULL != m_historyForm )
        m_historyForm->Update();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateHistorySubject( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_historyForm || GUCEF_NULL == m_frame )
        return;
    // only a change of the mode or of the asset is looked at again
    const bool import = CImportWorkspace::WorkspaceId == m_frame->GetWorkspaces().GetActiveId() && GUCEF_NULL != m_sources;
    const CORE::CString subject = import ? "import|" + m_sources->GetSelectedResultKey() : "shown|" + m_assetContext.GetShownPath();
    if ( subject == m_historySubject )
        return;
    m_historySubject = subject;
    // Import and Conversion: the result selected in the search of the primary store; elsewhere the asset that is shown
    if ( import )
    {
        const CORE::CString key = m_sources->GetSelectedResultKey();
        if ( key.IsNULLOrEmpty() )
            m_historyForm->SetNoAsset( "Select an asset in the search results to see its revisions" );
        else
        if ( 0 == key.HasSubstr( CPrimaryStoreSearchModel::PackKeyPrefix ) )
            m_historyForm->SetNoAsset( "Revisions are kept per asset: select an asset of the pack to see its history" );
        else
        {
            ASSETSTORE::CAssetSearchHit hit;
            const bool known = GUCEF_NULL != m_sources->GetSearchModel() && m_sources->GetSearchModel()->FindHit( key, hit );
            m_historyForm->SetAsset( key, known ? hit.m_name : key );
        }
        return;
    }
    CRigEditSession::SPlace place;
    const CORE::CString shown = m_assetContext.GetShownPath();
    if ( shown.IsNULLOrEmpty() )
    {
        m_historyForm->SetNoAsset( "Open an asset of the store to see its revisions" );
        return;
    }
    if ( !GetRigEditPlace( shown, place ) || place.quickLook || place.servicePath.IsNULLOrEmpty() )
    {
        m_historyForm->SetNoAsset( "The asset is not in a pack of the store: it has no revisions" );
        return;
    }
    m_historyForm->SetAssetPath( place.servicePath, place.assetPath, ASSETCONVERTER::CVfsPaths::NameOf( place.assetPath ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnChangesFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CChangesPanelForm::PublishRequestedEvent == eventId )
    {
        OpenPublishDialog();
        return;
    }
    if ( CWorkbenchChangesController::ChangedEvent == eventId )
    {
        // the count of the strip follows the copies at once
        UpdateStatusCells();
        return;
    }
    if ( CAssetHistoryForm::OpenRequestedEvent == eventId )
    {
        const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != path && !path->GetData().IsNULLOrEmpty() )
            OpenAsset( "/" + CAssetMounter::NormalizePath( path->GetData() ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::OpenPublishDialog( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_publishForm )
        return false;
    if ( GUCEF_NULL != m_changes )
        m_changes->ReadCopies();
    return m_publishForm->Open();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget* CWorkbenchShell::GetAssetDetails( void ) const { return m_assetDetails; }
CWorkbenchChangesController* CWorkbenchShell::GetChangesController( void ) const { return m_changes; }
CChangesPanelForm* CWorkbenchShell::GetChangesPanel( void ) const { return m_changesPanel; }
CPublishRevisionForm* CWorkbenchShell::GetPublishForm( void ) const { return m_publishForm; }
CAssetHistoryForm* CWorkbenchShell::GetHistoryForm( void ) const { return m_historyForm; }

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnChangeSetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // files of a working copy were put back (discard, rebase): an open rig edit of that asset reads its document again
    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( CWorkbenchChangeSet::FilesReplacedEvent != eventId || !( m_rigSession.IsActive() || m_rigSession.IsLoading() ) ||
         m_rigSession.GetPlace().servicePath.IsNULLOrEmpty() )
        return;
    if ( GUCEF_NULL != path && !path->GetData().IsNULLOrEmpty() && path->GetData() != m_rigSession.GetPlace().servicePath )
        return;
    const CRigEditSession::EMode mode = m_rigSession.GetMode();
    m_rigSession.End();
    if ( GUCEF_NULL != m_report )
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Rig edits replaced",
                            "The working copy of the asset changed outside the joint edit: its rig is read again" );
    StartJointEdit( mode );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartJointEdit( CRigEditSession::EMode mode )
{GUCEF_TRACE;

    if ( m_rigSession.IsActive() || m_rigSession.IsLoading() )
    {
        m_rigSession.SetMode( mode );
        UpdateRigEditState();
        return true;
    }
    // a model without a skeleton can be edited too: bones are added to it, and a rig edit document of it gives it its skeleton
    if ( ASSETKIND_MODEL != m_assetContext.GetShownKind() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Joint edit is not possible here", "Open a model first" );
        UpdateRigEditState();
        return false;
    }
    // the edits are those of the model itself, not of a reduced copy of it
    if ( GUCEF_NULL != m_surfaceInspection )
        m_surfaceInspection->CloseForm();
    if ( GUCEF_NULL != m_reduction )
        m_reduction->CloseForm();
    // the joints are posed by hand: what plays stops and the skeleton is back in its bind pose
    if ( m_model.GetAnimator().GetSelected() >= 0 && GUCEF_NULL != m_timeline )
        m_timeline->SelectClip( -1 );
    CRigEditSession::SPlace place;
    if ( !GetRigEditPlace( m_assetContext.GetShownPath(), place ) || !m_rigSession.Begin( place, mode ) )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Joint edit cannot start", m_rigSession.GetProblem() );
        UpdateRigEditState();
        return false;
    }
    // the joints are selected with a click while they are edited
    SetJointSelectMode( true );
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), CORE::CString( "Joint edit: " ) + CRigEditSession::GetModeName( mode ),
                        "The rig edit document is " + place.documentLocation +
                        ( place.quickLook ? ". The model is outside a pack: the edits reach cooked output with Rig, Apply and cook (a conversion of this model into that folder)"
                                          : ". The edits reach the cooked output of the pack when it is converted again (Rig, Apply and cook)" ) );
    UpdateRigEditState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::AskToSaveRigEdits( const CORE::CString& pendingOpen )
{GUCEF_TRACE;

    if ( !m_rigSession.IsModified() || GUCEF_NULL == m_context )
        return false;
    if ( GUCEF_NULL == m_rigEditDialog )
    {
        m_rigEditDialog = GUCEF_NEW GUI::CMessageBoxForm( m_context );
        if ( !m_rigEditDialog->Build() )
        {
            GUCEF_DELETE m_rigEditDialog;
            m_rigEditDialog = GUCEF_NULL;
            return false;
        }
        TEventCallback callback( this, &CWorkbenchShell::OnRigEditDialogClosed );
        SubscribeTo( m_rigEditDialog, GUI::CMessageBoxForm::ClosedEvent, callback );
    }
    m_rigPendingOpen = pendingOpen;
    m_rigPendingClose = pendingOpen.IsNULLOrEmpty();
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( m_rigSession.GetPlace().sourceVfsPath );
    const UInt32 count = m_rigSession.GetOperationCount();
    m_rigEditDialog->Open( "Rig edits not saved",
                           "The rig of " + name + " has " + CORE::UInt32ToString( count ) + ( 1 == count ? " change" : " changes" ) + " that are not saved.\n"
                           "Save them to " + m_rigSession.GetPlace().documentLocation + "?\n\nYes saves them, No drops them, Cancel keeps editing.",
                           GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO_CANCEL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRigEditDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CMessageBoxForm::EMessageBoxResult answer = m_rigEditDialog->GetResult();
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == answer )
        EndJointEdit( true );
    else
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO == answer )
        EndJointEdit( false );
    else
    {
        // editing goes on: nothing is opened, the window stays
        m_rigPendingOpen.Clear();
        m_rigPendingClose = false;
        m_rigPendingQuit = false;
        UpdateRigEditState();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::EndJointEdit( bool save )
{GUCEF_TRACE;

    if ( save && !SaveRigEdits() )
    {
        m_rigPendingOpen.Clear();
        m_rigPendingClose = false;
        m_rigPendingQuit = false;
        return;
    }
    if ( !save && m_rigSession.IsModified() )
    {
        // the model shows the rig as it was: the changes are dropped
        CORE::CString problem;
        m_jointEdit.ShowBaseScene( problem );
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Rig edits dropped", CORE::UInt32ToString( m_rigSession.GetOperationCount() ) + " changes that were not saved" );
    }
    m_rigSession.End();
    m_rigPendingClose = false;
    UpdateRigEditState();
    RefreshInspector();
    if ( m_rigPendingQuit )
    {
        m_rigPendingQuit = false;
        m_rigPendingOpen.Clear();
        ContinueQuit();
        return;
    }
    const CORE::CString open = m_rigPendingOpen;
    m_rigPendingOpen.Clear();
    if ( !open.IsNULLOrEmpty() )
        OpenAssetInteractive( open );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StopJointEdit( bool ask )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() && !m_rigSession.IsLoading() )
        return true;
    if ( ask && AskToSaveRigEdits( CORE::CString::Empty ) )
        return false;
    EndJointEdit( false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartWeightPaint( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_weightPaint && m_weightPaint->Start();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::StopWeightPaint( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_weightPaint )
        m_weightPaint->Stop();
}

/*-------------------------------------------------------------------------*/

CWorkbenchReduction*
CWorkbenchShell::GetReduction( void ) const
{GUCEF_TRACE;

    return m_reduction;
}

/*-------------------------------------------------------------------------*/

CWorkbenchSurfaceInspection*
CWorkbenchShell::GetSurfaceInspection( void ) const
{GUCEF_TRACE;

    return m_surfaceInspection;
}

/*-------------------------------------------------------------------------*/

CWorkbenchWeightPaint*
CWorkbenchShell::GetWeightPaint( void ) const
{GUCEF_TRACE;

    return m_weightPaint;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ExportRiggedGltf( const CORE::CString& folder )
{GUCEF_TRACE;

    return GUCEF_NULL != m_weightPaint && m_weightPaint->ExportRiggedGltf( folder );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::RefreshRigEditState( void )
{GUCEF_TRACE;

    UpdateRigEditState();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::SaveRigEdits( void )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "There are no rig edits to save", "Set Skeleton to Bind and move a joint first" );
        return false;
    }
    if ( !m_rigSession.Save() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, m_assetContext.GetShownPath(), "The rig edits are not saved", m_rigSession.GetProblem() );
        return false;
    }
    CORE::CString saved = CORE::UInt32ToString( m_rigSession.GetOperationCount() ) + " changes in " + m_rigSession.GetPlace().documentLocation;
    if ( m_rigSession.GetLastCompacted() > 0 )
        saved += " (" + CORE::UInt32ToString( m_rigSession.GetLastCompacted() ) + " weight strokes merged in the file)";
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Rig edits saved", saved );
    UpdateRigEditState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::CookRigEdits( void )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Apply and cook needs a joint edit", "Set Skeleton to Bind first" );
        return false;
    }
    if ( m_rigSession.CanCook() )
    {
        if ( !m_rigSession.StartCook() )
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Apply and cook did not start", m_rigSession.GetProblem() );
            return false;
        }
        UpdateRigEditState();
        return true;
    }
    // an asset of a pack of the store: the document is saved in the intermediate of the pack and the pack is converted for Ogre
    if ( !SaveRigEdits() )
        return false;
    return m_presenter->ConvertForOgre();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRigSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CRigEditSession::LoadedEvent == eventId )
    {
        m_seenStructure = m_rigSession.GetStructureRevision();
        CORE::CString problem;
        if ( !m_rigSession.IsActive() )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Joint edit cannot start", m_rigSession.GetProblem() );
        else
        if ( !m_jointEdit.SyncDisplay( problem ) )
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Joint edit cannot start", problem );
            m_rigSession.End();
        }
        else
        {
            // the model was built again: its skeleton is that of the scene of the session
            m_presenter->m_sourceText = "the rig edit scene (" + m_rigSession.GetImporterName() + " import of the source, normalised, rig edits applied), built by the Ogre cooker";
            SetJointSelectMode( true );
            SetModelToggles( false );
            RefreshSceneBrowser();
            StartPendingBoneTool();
        }
    }
    else
    if ( CRigEditSession::ChangedEvent == eventId && m_rigSession.IsActive() && m_rigSession.GetStructureRevision() == m_seenStructure )
    {
        // weights, the mode or the saved state: the display of the weights follows without building the model again
        CORE::CString problem;
        if ( !m_jointEdit.SyncDisplay( problem ) )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The edited weights cannot be shown", problem );
        UpdateRigEditState();
        if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
            RefreshInspector();
        return;
    }
    else
    if ( CRigEditSession::ChangedEvent == eventId && m_rigSession.IsActive() )
    {
        m_seenStructure = m_rigSession.GetStructureRevision();
        // a commit, undo or redo: the model shows the scene as it is now
        CORE::CString problem;
        if ( !m_jointEdit.SyncDisplay( problem ) )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The edited rig cannot be shown", problem );
        // the first bone of a model without a skeleton: the tool bar gets the Skeleton choices, Paint among them
        if ( m_model.GetSkeletonOverlay().IsAttached() && GUCEF_NULL != m_viewport && m_viewport->GetToggleChoice( CWorkbenchStageView::ToggleBones ) < 0 )
            SetModelToggles( false );
        // a first bone gives a model without a skeleton one: the joints can be picked from now on
        if ( m_model.GetSkeletonOverlay().IsAttached() && !m_jointPick.IsActive() && BONETOOL_NONE == GetActiveBoneTool() &&
             !( GUCEF_NULL != m_weightPaint && m_weightPaint->IsOn() ) )
            SetJointSelectMode( true );
        RefreshSceneBrowser();
    }
    else
    if ( CRigEditSession::WeightsEvent == eventId )
    {
        if ( m_rigSession.GetWeightSummary().IsNULLOrEmpty() )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Automatic weights failed", m_rigSession.GetProblem() );
        else
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Automatic weights", m_rigSession.GetWeightSummary() );
            // the heat map of the first bone that was weighted shows what they did
            const CORE::CString::StringVector& targets = m_rigSession.GetWeightTargets();
            CORE::CString problem;
            if ( !targets.empty() && m_jointEdit.BindWeightDisplay( problem ) )
            {
                if ( !m_rigSelection.IsSelected( targets[ 0 ] ) )
                    m_rigSelection.Select( targets[ 0 ] );
                m_model.SetDisplayMode( CModelView::DISPLAYMODE_BONE_WEIGHTS );
            }
        }
    }
    else
    if ( CRigEditSession::EndedEvent == eventId )
    {
        m_pendingBoneTool = BONETOOL_NONE;
        m_addBone.Cancel();
        m_addChain.Cancel();
    }
    else
    if ( CRigEditSession::CookedEvent == eventId )
    {
        const CPackAssetConverter::SResult& result = m_rigSession.GetCookResult();
        CORE::CString mesh;
        for ( size_t i=0; i<result.files.size() && mesh.IsNULLOrEmpty(); ++i )
            if ( "mesh" == ASSETCONVERTER::CVfsPaths::ExtensionOf( result.files[ i ] ).Lowercase() )
                mesh = result.files[ i ];
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Apply and cook ended " << ( result.ok ? "well" : "badly" ) << ": " << (UInt32) result.files.size() << " files, the mesh " << ( mesh.IsNULLOrEmpty() ? CORE::CString( "none" ) : mesh ) );
        if ( !result.ok && mesh.IsNULLOrEmpty() )
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_FAILURE, m_assetContext.GetShownPath(), "Apply and cook failed", m_rigSession.GetProblem() );
        }
        else
        if ( mesh.IsNULLOrEmpty() )
        {
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Apply and cook made no mesh", result.summary );
        }
        else
        {
            // the cooked output with the rig edits replaces the session: it is what the converter makes of the saved document
            const CPackAssetConverter::SRequest& request = m_rigSession.GetPlace().cookRequest;
            const CORE::CString mountPoint = CPackAssetConverter::GetCacheMountPoint( request );
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Applied and cooked", "The converter applied the rig edit document: " + mesh );
            m_rigSession.End();
            m_mounter.Adopt( mountPoint );
            m_mounter.InvalidateResourceGroup( mesh );
            // the mesh names its skeleton and materials by their paths in the folder of the cook profile: that folder is a place of the group
            m_mounter.AddResourceLocation( CPackAssetConverter::GetCookOutputFolder( request, request.cookTarget ) );
            CORE::CString relative;
            const CORE::CString group = m_mounter.GetResourceGroup( mesh, relative );
            if ( !group.IsNULLOrEmpty() )
                GetBackend()->GetResourceLocations().LoadMaterialScriptsNear( group, relative );
            m_presenter->OpenAsset( mesh );
            m_presenter->m_sourceText = "cooked with the rig edits (" + m_rigSession.GetPlace().documentLocation + ")";
            RefreshInspector();
        }
    }
    UpdateRigEditState();
    if ( ASSETKIND_MODEL == m_assetContext.GetShownKind() )
        RefreshInspector();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnJointEdited( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the inspector shows the joint as it is now, once the pointer rests
    m_inspectorStale = true;
    m_idleInMs = 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateRigEditState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_viewport )
        m_viewport->SetToggleChoiceSilently( CWorkbenchStageView::ToggleBones, GetSkeletonChoice() );
    if ( GUCEF_NULL == m_rigBanner )
        return;
    CORE::CString text = m_rigSession.DescribeState();
    // a bone tool says what to do next
    const CORE::CString& instruction = m_addChain.IsActive() ? m_addChain.GetInstruction() : m_addBone.GetInstruction();
    if ( !instruction.IsNULLOrEmpty() )
        text = instruction;
    // painting says what is painted and how
    const CORE::CString paint = GUCEF_NULL != m_weightPaint ? m_weightPaint->GetBannerText() : CORE::CString::Empty;
    if ( !paint.IsNULLOrEmpty() )
        text = paint;
    const bool shown = !text.IsNULLOrEmpty() && ASSETKIND_MODEL == m_assetContext.GetShownKind();
    m_rigBanner->SetVisibility( shown );
    if ( !shown )
        return;
    const bool bind = CRigEditSession::MODE_BIND == m_rigSession.GetMode();
    m_rigBanner->SetProperty( GUI::EWidgetProperty_Text, "  " + text );
    m_rigBanner->SetProperty( GUI::EWidgetProperty_Tooltip, "The rig edit document: " + m_rigSession.GetPlace().documentLocation );
    m_rigBanner->SetProperty( GUI::EWidgetProperty_TextColour, !paint.IsNULLOrEmpty() ? "255,214,120,255" : ( bind ? "255,170,80,255" : "150,200,255,255" ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchShell::EBoneTool
CWorkbenchShell::GetActiveBoneTool( void ) const
{GUCEF_TRACE;

    if ( m_addBone.IsActive() )
        return BONETOOL_ADD_BONE;
    if ( m_addChain.IsActive() )
        return BONETOOL_ADD_CHAIN;
    return m_pendingBoneTool;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartBoneTool( EBoneTool tool )
{GUCEF_TRACE;

    if ( BONETOOL_NONE == tool )
    {
        CancelBoneTool();
        return true;
    }
    StopWeightPaint();
    if ( ASSETKIND_MODEL != m_assetContext.GetShownKind() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Bones cannot be added here", "Open a model first" );
        return false;
    }
    CancelBoneTool();
    m_pendingBoneTool = tool;
    if ( m_rigSession.IsActive() && !m_rigSession.IsBusy() )
    {
        // bones are rig edits: the session edits the bind pose
        if ( CRigEditSession::MODE_BIND != m_rigSession.GetMode() )
            StartJointEdit( CRigEditSession::MODE_BIND );
        return StartPendingBoneTool();
    }
    if ( m_rigSession.IsLoading() || m_rigSession.IsBusy() )
        return true;
    // the session reads the rig first; the tool starts when it is there (OnRigSessionEvent)
    if ( !StartJointEdit( CRigEditSession::MODE_BIND ) )
    {
        m_pendingBoneTool = BONETOOL_NONE;
        return false;
    }
    UpdateBoneToolState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::StartPendingBoneTool( void )
{GUCEF_TRACE;

    const EBoneTool tool = m_pendingBoneTool;
    m_pendingBoneTool = BONETOOL_NONE;
    if ( BONETOOL_NONE == tool )
        return false;
    CRigAuthoringTool& authoring = BONETOOL_ADD_BONE == tool ? static_cast< CRigAuthoringTool& >( m_addBone ) : static_cast< CRigAuthoringTool& >( m_addChain );
    m_jointPickBeforeTool = m_jointPickBeforeTool || m_jointPick.IsActive();
    CORE::CString problem;
    if ( !authoring.Start( problem ) )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), BONETOOL_ADD_BONE == tool ? "Add bone cannot start" : "Add chain cannot start", problem );
        UpdateBoneToolState();
        return false;
    }
    if ( BONETOOL_ADD_CHAIN == tool && GUCEF_NULL != m_chainForm )
    {
        m_chainForm->SetOptions( m_addChain.GetOptions() );
        m_chainForm->SetAttach( m_addChain.GetAttach() );
        m_chainForm->SetReplacedJoints( m_addChain.GetReplacedJoints() );
    }
    // the skeleton is seen through the model while bones are added
    if ( m_model.GetSkeletonOverlay().IsAttached() )
    {
        m_model.GetSkeletonOverlay().SetXRay( true );
        m_model.SetSkeletonVisible( true );
    }
    UpdateBoneToolState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::CancelBoneTool( void )
{GUCEF_TRACE;

    m_pendingBoneTool = BONETOOL_NONE;
    m_addBone.Cancel();
    m_addChain.Cancel();
    UpdateBoneToolState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::UpdateBoneToolState( void )
{GUCEF_TRACE;

    const bool running = m_addBone.IsActive() || m_addChain.IsActive();
    // a click of a bone tool is a point of the surface, not a pick of a joint
    if ( running && m_jointPick.IsActive() )
        m_jointPick.SetActive( false );
    else
    if ( !running && m_jointPickBeforeTool )
    {
        // back to picking joints once the skeleton is there (a model without one gets it with its first bone)
        if ( m_jointPick.IsActive() || SetJointSelectMode( true ) )
            m_jointPickBeforeTool = false;
    }
    if ( GUCEF_NULL != m_chainFormHost )
    {
        PlaceChainForm();
        m_chainFormHost->SetVisibility( m_addChain.IsActive() );
    }
    if ( GUCEF_NULL != m_chainForm && !m_addChain.IsActive() )
        m_chainForm->SetCreateEnabled( false );
    if ( GUCEF_NULL != m_chainForm && m_addChain.IsActive() )
    {
        m_chainForm->SetReplacedJoints( m_addChain.GetReplacedJoints() );
        m_chainForm->SetStatus( m_addChain.HasPreview() ? "Fitted " + CORE::UInt32ToString( m_addChain.GetOptions().boneCount ) + " bones along " +
                                                          CORE::FloatToString( (Float32) m_addChain.GetFit().length ) + " m. Create adds them."
                                                        : CORE::CString( "Click the end of the chain on the model: the tail tip." ) );
        m_chainForm->SetCreateEnabled( m_addChain.HasPreview() );
    }
    UpdateRigEditState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::PlaceChainForm( void )
{GUCEF_TRACE;

    // below the tool bar of the view, which takes one row or more by the width of the window, and above the banner; a mode that
    // docked the panel (Rigging, its tab Tool) places it itself
    if ( GUCEF_NULL == m_chainFormHost || !m_addChain.IsActive() || GUCEF_NULL == m_viewport || m_chainFormHost->GetParentWidget() != m_viewportHost )
        return;
    GUI::CWidget* toolbar = m_viewport->GetWidget( "Toolbar" );
    const Int32 top = ( GUCEF_NULL != toolbar ? (Int32) toolbar->GetRect().height : 0 ) + 8;
    if ( top == m_chainFormTop )
        return;
    m_chainFormTop = top;
    m_chainFormHost->SetProperty( GUI::EWidgetProperty_Position, "1,-328 0," + CORE::Int32ToString( top ) );
    m_chainFormHost->SetProperty( GUI::EWidgetProperty_Size, "0,320 1," + CORE::Int32ToString( -( top + 36 ) ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnBoneToolEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CRigAuthoringTool::CommittedEvent == eventId )
    {
        const CORE::CString::StringVector& added = notifier == &m_addBone ? m_addBone.GetLastCommitted() : m_addChain.GetLastCommitted();
        if ( !added.empty() )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), notifier == &m_addBone ? "Bone added" : "Chain added",
                                added.size() == 1 ? added[ 0 ] : added.front() + " .. " + added.back() + " (" + CORE::UInt32ToString( (UInt32) added.size() ) + " bones)" );
        // a single bone gets its weights on request: the chain asks its own options
        if ( notifier == &m_addBone && !added.empty() )
            OfferAutoWeights( added );
        RefreshSceneBrowser();
    }
    UpdateBoneToolState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnChainFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_chainForm )
        return;
    if ( CChainOptionsForm::OptionsChangedEvent == eventId )
    {
        m_addChain.SetOptions( m_chainForm->GetOptions() );
    }
    else
    if ( CChainOptionsForm::CreateRequestedEvent == eventId )
    {
        m_addChain.SetOptions( m_chainForm->GetOptions() );
        CORE::CString message;
        if ( !m_addChain.Accept( message ) )
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "The chain was not added", message );
        else
            m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Add chain", message );
    }
    else
    if ( CChainOptionsForm::CancelRequestedEvent == eventId )
    {
        m_addChain.Cancel();
    }
    UpdateBoneToolState();
}

/*-------------------------------------------------------------------------*/

GUI::CMessageBoxForm*
CWorkbenchShell::GetOrMakeRigAskDialog( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_rigAskDialog && GUCEF_NULL != m_context )
    {
        m_rigAskDialog = GUCEF_NEW GUI::CMessageBoxForm( m_context );
        if ( !m_rigAskDialog->Build() )
        {
            GUCEF_DELETE m_rigAskDialog;
            m_rigAskDialog = GUCEF_NULL;
            return GUCEF_NULL;
        }
        TEventCallback callback( this, &CWorkbenchShell::OnRigAskDialogClosed );
        SubscribeTo( m_rigAskDialog, GUI::CMessageBoxForm::ClosedEvent, callback );
    }
    return m_rigAskDialog;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OfferAutoWeights( const CORE::CString::StringVector& bones )
{GUCEF_TRACE;

    if ( !m_offerAutoWeights || bones.empty() || !m_rigSession.IsActive() || 0 == m_rigSession.GetScene().GetVertexCount() )
        return;
    GUI::CMessageBoxForm* dialog = GetOrMakeRigAskDialog();
    if ( GUCEF_NULL == dialog )
        return;
    m_rigAskIsRename = false;
    m_rigAskWeights = bones;
    dialog->Open( "Automatic weights",
                  "A new bone moves the mesh only with skin weights.\n"
                  "Compute automatic weights for the region around " + ( 1 == bones.size() ? bones[ 0 ] : bones.front() + " .. " + bones.back() ) + " now?\n\n"
                  "Yes computes them (with progress), No leaves the weights as they are (Rig, Automatic weights for selected bones does it later).",
                  GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO );
}

/*-------------------------------------------------------------------------*/

void CWorkbenchShell::SetOfferAutoWeights( bool offer ) { m_offerAutoWeights = offer; }
bool CWorkbenchShell::GetOfferAutoWeights( void ) const { return m_offerAutoWeights; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::AskRenameBone( void )
{GUCEF_TRACE;

    const CORE::CString bone = m_rigSelection.GetPrimary();
    if ( bone.IsNULLOrEmpty() )
    {
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Rename bone", "Select the joint to rename first" );
        return false;
    }
    GUI::CMessageBoxForm* dialog = GetOrMakeRigAskDialog();
    if ( GUCEF_NULL == dialog )
        return false;
    m_rigAskIsRename = true;
    m_rigAskBone = bone;
    return dialog->OpenInput( "Rename bone", "The new name of " + bone + " (animation clips elsewhere that name it are not changed):", bone, GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_OK_CANCEL );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::OnRigAskDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CMessageBoxForm::EMessageBoxResult answer = m_rigAskDialog->GetResult();
    CORE::CString message;
    if ( m_rigAskIsRename )
    {
        if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_OK == answer )
        {
            const CORE::CString to = m_rigAskDialog->GetInputText().Trim( true ).Trim( false );
            if ( !to.IsNULLOrEmpty() && to != m_rigAskBone )
                RenameBone( m_rigAskBone, to, message );
        }
        m_rigAskBone.Clear();
        return;
    }
    const CORE::CString::StringVector bones = m_rigAskWeights;
    m_rigAskWeights.clear();
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == answer )
        AutoWeights( bones, message );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::CommitRigOperation( const CORE::CDataNode& operation, const CORE::CString& what, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() )
    {
        message = "Start joint edit (Bind) first: Rig, Joint edit: bind";
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), what, message );
        return false;
    }
    if ( CRigEditSession::MODE_BIND != m_rigSession.GetMode() )
        StartJointEdit( CRigEditSession::MODE_BIND );
    CORE::CString reason;
    if ( !m_rigSession.Commit( operation, reason ) )
    {
        message = what + " was not done: " + reason;
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), what, reason );
        return false;
    }
    message = what + " done; " + m_rigSession.DescribeState();
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), what, m_rigSession.DescribeState() );
    UpdateRigEditState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::InsertBone( const CORE::CString& bone, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() )
        return CommitRigOperation( CORE::CDataNode(), "Insert bone", message );
    CORE::CString::StringVector children;
    CRigEditOperations::GetChildJoints( m_rigSession.GetScene(), bone, children );
    if ( children.empty() )
    {
        message = bone + " has no child joint: a bone is split towards its child";
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Insert bone", message );
        return false;
    }
    // towards the child that is selected too, else the first
    CORE::CString child = children[ 0 ];
    for ( size_t i=0; i<children.size(); ++i )
        if ( m_rigSelection.IsSelected( children[ i ] ) )
            child = children[ i ];
    const CORE::CString name = CRigEditOperations::MakeUniqueName( m_rigSession.GetScene(), bone + "_split" );
    if ( !CommitRigOperation( CRigEditOperations::MakeInsertBone( bone, 0.5f, name, child ), "Insert bone", message ) )
        return false;
    m_rigSelection.Select( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::DeleteBones( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_rigSession.IsActive() )
        return CommitRigOperation( CORE::CDataNode(), "Delete bone", message );
    CRigEditOperations::TOperationVector operations;
    for ( size_t i=0; i<bones.size(); ++i )
        operations.push_back( CRigEditOperations::MakeDeleteBone( bones[ i ], "parent", CORE::CString::Empty ) );
    if ( CRigEditSession::MODE_BIND != m_rigSession.GetMode() )
        StartJointEdit( CRigEditSession::MODE_BIND );
    CORE::CString reason;
    if ( !m_rigSession.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), reason ) )
    {
        message = "Delete bone was not done: " + reason;
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Delete bone", reason );
        return false;
    }
    message = "Deleted " + CORE::UInt32ToString( (UInt32) bones.size() ) + ( 1 == bones.size() ? " bone" : " bones" ) + "; their weights went to their parents";
    m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_assetContext.GetShownPath(), "Delete bone", message );
    m_rigSelection.Clear();
    UpdateRigEditState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RenameBone( const CORE::CString& from, const CORE::CString& to, CORE::CString& message )
{GUCEF_TRACE;

    const bool selected = m_rigSelection.IsSelected( from );
    if ( !CommitRigOperation( CRigEditOperations::MakeRenameBone( from, to ), "Rename bone", message ) )
        return false;
    if ( selected )
        m_rigSelection.Select( to );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::ReparentBone( const CORE::CString& bone, const CORE::CString& parent, CORE::CString& message )
{GUCEF_TRACE;

    return CommitRigOperation( CRigEditOperations::MakeReparentBone( bone, parent ), "Re-parent bone", message );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::MirrorBones( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    return CommitRigOperation( CRigEditOperations::MakeMirrorBones( bones, true ), "Mirror bones", message );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::AutoWeights( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    if ( bones.empty() )
    {
        message = "Select the bones to weight first";
        return false;
    }
    if ( !m_rigSession.IsActive() )
    {
        message = "Start joint edit (Bind) first";
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Automatic weights", message );
        return false;
    }
    // the band blends the new weights into those of the parent of the first bone
    const CORE::CString attach = m_rigSession.GetParentName( bones[ 0 ] );
    if ( !m_rigSession.StartAutoWeights( bones, attach ) )
    {
        message = "Automatic weights did not start: " + m_rigSession.GetProblem();
        m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_assetContext.GetShownPath(), "Automatic weights", m_rigSession.GetProblem() );
        return false;
    }
    message = "Automatic weights for " + CORE::UInt32ToString( (UInt32) bones.size() ) + ( 1 == bones.size() ? " bone" : " bones" ) + " are being computed";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchShell::RequestQuit( void )
{GUCEF_TRACE;

    if ( m_rigSession.IsModified() && AskToSaveRigEdits( CORE::CString::Empty ) )
    {
        m_rigPendingQuit = true;
        return false;
    }
    // the clip being authored: its answer calls ContinueQuit()
    if ( GUCEF_NULL != m_animation && m_animation->AskToSaveClip( CORE::CString::Empty, true ) )
        return false;
    if ( GUCEF_NULL != m_packWorkspace && m_packWorkspace->AskToSave( true ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchShell::ContinueQuit( void )
{GUCEF_TRACE;

    if ( RequestQuit() )
        NotifyObservers( QuitApprovedEvent );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
