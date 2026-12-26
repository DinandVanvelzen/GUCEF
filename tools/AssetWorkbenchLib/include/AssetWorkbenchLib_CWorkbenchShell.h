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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CCONTENTBROWSERFORM_H
#include "gucefGUI_CContentBrowserForm.h"
#define GUCEF_GUI_CCONTENTBROWSERFORM_H
#endif /* GUCEF_GUI_CCONTENTBROWSERFORM_H ? */

#ifndef GUCEF_GUI_CVIEWPORTFORM_H
#include "gucefGUI_CViewportForm.h"
#define GUCEF_GUI_CVIEWPORTFORM_H
#endif /* GUCEF_GUI_CVIEWPORTFORM_H ? */

#ifndef GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H
#include "gucefGUI_CViewportControllerChain.h"
#define GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H
#endif /* GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H ? */

#ifndef ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H
#include "AssetWorkbenchLib_CViewportClickTool.h"
#define ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H
#endif /* ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTPICKTOOL_H
#include "AssetWorkbenchLib_CJointPickTool.h"
#define ASSETWORKBENCHLIB_CJOINTPICKTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTPICKTOOL_H ? */

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#include "AssetWorkbenchLib_CJointEditTool.h"
#define ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTEDITTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CADDBONETOOL_H
#include "AssetWorkbenchLib_CAddBoneTool.h"
#define ASSETWORKBENCHLIB_CADDBONETOOL_H
#endif /* ASSETWORKBENCHLIB_CADDBONETOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CADDCHAINTOOL_H
#include "AssetWorkbenchLib_CAddChainTool.h"
#define ASSETWORKBENCHLIB_CADDCHAINTOOL_H
#endif /* ASSETWORKBENCHLIB_CADDCHAINTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H
#include "AssetWorkbenchLib_CChainOptionsForm.h"
#define ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H
#endif /* ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CLAYOUTMANAGER_H
#include "gucefGUI_CLayoutManager.h"
#define GUCEF_GUI_CLAYOUTMANAGER_H
#endif /* GUCEF_GUI_CLAYOUTMANAGER_H ? */

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H
#include "AssetWorkbenchLib_CViewPresetTracker.h"
#define ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H
#endif /* ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef GUCEF_GUI_CIMAGEVIEWFORM_H
#include "gucefGUI_CImageViewForm.h"
#define GUCEF_GUI_CIMAGEVIEWFORM_H
#endif /* GUCEF_GUI_CIMAGEVIEWFORM_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef GUCEF_GUI_CTRANSFERQUEUEFORM_H
#include "gucefGUI_CTransferQueueForm.h"
#define GUCEF_GUI_CTRANSFERQUEUEFORM_H
#endif /* GUCEF_GUI_CTRANSFERQUEUEFORM_H ? */

#ifndef GUCEF_GUI_COPENACTIONSTRIPFORM_H
#include "gucefGUI_COpenActionStripForm.h"
#define GUCEF_GUI_COPENACTIONSTRIPFORM_H
#endif /* GUCEF_GUI_COPENACTIONSTRIPFORM_H ? */

#ifndef GUCEF_GUI_CRECENTLOCATIONS_H
#include "gucefGUI_CRecentLocations.h"
#define GUCEF_GUI_CRECENTLOCATIONS_H
#endif /* GUCEF_GUI_CRECENTLOCATIONS_H ? */

#ifndef GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#include "gucefGUI_CFileSystemDialogForm.h"
#define GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#endif /* GUCEF_GUI_CFILESYSTEMDIALOGFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESPANE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSIGNIN_H
#include "AssetWorkbenchLib_CWorkbenchSignIn.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSIGNIN_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSIGNIN_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H
#include "AssetWorkbenchLib_CWorkbenchStoreConnection.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchJobRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHFRAME_H
#include "AssetWorkbenchLib_CWorkbenchFrame.h"
#define ASSETWORKBENCHLIB_CWORKBENCHFRAME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHFRAME_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H
#include "AssetWorkbenchLib_CWorkbenchJobsForm.h"
#define ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H
#include "AssetWorkbenchLib_CBulkConversionForm.h"
#define ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H
#endif /* ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H
#include "AssetWorkbenchLib_CLibrarySyncForm.h"
#define ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H
#endif /* ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CSERVERSETTINGSFORM_H
#include "AssetWorkbenchLib_CServerSettingsForm.h"
#define ASSETWORKBENCHLIB_CSERVERSETTINGSFORM_H
#endif /* ASSETWORKBENCHLIB_CSERVERSETTINGSFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H
#include "AssetWorkbenchLib_CWorkbenchRedoActions.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H
#include "AssetWorkbenchLib_CWorkbenchReprocessActions.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H ? */

#ifndef GUCEF_GUI_CACTIVITYSERVICE_H
#include "gucefGUI_CActivityService.h"
#define GUCEF_GUI_CACTIVITYSERVICE_H
#endif /* GUCEF_GUI_CACTIVITYSERVICE_H ? */

#ifndef GUCEF_GUI_CACTIVITYINDICATORFORM_H
#include "gucefGUI_CActivityIndicatorForm.h"
#define GUCEF_GUI_CACTIVITYINDICATORFORM_H
#endif /* GUCEF_GUI_CACTIVITYINDICATORFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#include "AssetWorkbenchLib_CAssetPackSummary.h"
#define ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#endif /* ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H ? */

#ifndef GUCEF_GUI_CBREADCRUMBBAR_H
#include "gucefGUI_CBreadcrumbBar.h"
#define GUCEF_GUI_CBREADCRUMBBAR_H
#endif /* GUCEF_GUI_CBREADCRUMBBAR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H
#include "AssetWorkbenchLib_CWorkbenchPackDecorator.h"
#define ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHPACKDECORATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H
#include "AssetWorkbenchLib_CWorkbenchModelConversion.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETOPENER_H
#include "AssetWorkbenchLib_CAssetOpener.h"
#define ASSETWORKBENCHLIB_CASSETOPENER_H
#endif /* ASSETWORKBENCHLIB_CASSETOPENER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CTHUMBNAILPROVIDER_H
#include "AssetWorkbenchLib_CThumbnailProvider.h"
#define ASSETWORKBENCHLIB_CTHUMBNAILPROVIDER_H
#endif /* ASSETWORKBENCHLIB_CTHUMBNAILPROVIDER_H ? */

#ifndef ASSETWORKBENCHLIB_CREPORTLOGGER_H
#include "AssetWorkbenchLib_CReportLogger.h"
#define ASSETWORKBENCHLIB_CREPORTLOGGER_H
#endif /* ASSETWORKBENCHLIB_CREPORTLOGGER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H
#include "AssetWorkbenchLib_CWorkbenchAssetContext.h"
#define ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H
#include "AssetWorkbenchLib_CWorkbenchStageOwner.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#include "AssetWorkbenchLib_CAudioPreview.h"
#define ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CAUDIOPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchLib_CIStageEffectPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CMATERIALVIEW_H
#include "AssetWorkbenchLib_CMaterialView.h"
#define ASSETWORKBENCHLIB_CMATERIALVIEW_H
#endif /* ASSETWORKBENCHLIB_CMATERIALVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#include "AssetWorkbenchLib_CTextureView.h"
#define ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#endif /* ASSETWORKBENCHLIB_CTEXTUREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchLib_CIStageParticlePreview.h"
#define ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#include "AssetWorkbenchLib_CShowcaseView.h"
#define ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSHOWCASEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPRESENTATIONRESOLVER_H
#include "AssetWorkbenchLib_CPackPresentationResolver.h"
#define ASSETWORKBENCHLIB_CPACKPRESENTATIONRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CPACKPRESENTATIONRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CRESOURCEVIEWFILESYSTEMACCESS_H
#include "AssetWorkbenchLib_CResourceViewFileSystemAccess.h"
#define ASSETWORKBENCHLIB_CRESOURCEVIEWFILESYSTEMACCESS_H
#endif /* ASSETWORKBENCHLIB_CRESOURCEVIEWFILESYSTEMACCESS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXRUNRESULT_H
#include "AssetConverterLib_CPackIndexRunResult.h"
#define ASSETCONVERTERLIB_CPACKINDEXRUNRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXRUNRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#define ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#define ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#endif /* ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H ? */

#ifndef ASSETWORKBENCHLIB_CAUTOTHUMBNAILSTORE_H
#include "AssetWorkbenchLib_CAutoThumbnailStore.h"
#define ASSETWORKBENCHLIB_CAUTOTHUMBNAILSTORE_H
#endif /* ASSETWORKBENCHLIB_CAUTOTHUMBNAILSTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CWorkbenchTargetWindowSet;

class CShellFrameListener;
class CPackPresentationJob;
class CPackIndexJob;
class CResourceViewThumbnailProvider;
class CPhotoboothMode;
class CWorkbenchHandoff;
class CCatalogWorkspace;
class CPhotoboothWorkspace;
class CImportWorkspace;
class CRiggingWorkspace;
class CAnimatorWorkspace;
class CEffectsWorkspace;
class CPackProjectSession;
class CPackWorkspace;
class CWorkbenchAnimation;
class CWorkbenchWeightPaint;
class CWorkbenchReduction;
class CWorkbenchSurfaceInspection;
class CWorkbenchAssetPresenter;
class CWorkbenchChangesController;
class CChangesPanelForm;
class CPublishRevisionForm;
class CAssetHistoryForm;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The workbench as a window of a GUI context. Everything on it is one of the asset tool forms of gucefGUI, placed in panels:
 *    - left, in tabs: the content browser of the VFS (with thumbnails of the assets), the scene browser (the node tree of
 *      a scene, which is a content browser over CSceneTreeFileSystemAccess) and the asset sources (the primary store and the online
 *      stores, see CAssetSourcesPane; made by InitializeSources());
 *    - in the middle, in tabs: the 3D view (a viewport form on the render texture of the stage, and the time line of the
 *      animation clips below it), the texture (an image view form) and the UV layout of a sub mesh (a second image view form);
 *    - right: the property inspector, with the statistics and the editable properties of what is shown;
 *    - below: the report view with the warnings and errors that the workbench, Ogre and the plugins logged, and beside it the transfer
 *      queue with the downloads and the ingests of the asset sources.
 *  Opening an asset (OpenAsset(), a double click or a selection in the browser) chooses the view by the kind of the asset. The
 *  render texture of the stage is drawn in a frame listener of Ogre, when the camera, the animation or a switch changed it.
 *
 *  Opening: nothing is open when the workbench starts, so the content tab has an action strip at its top (CAssetOpener has the
 *  logic, the file system dialogs of gucefGUI the choosing): "Open folder...", "Open archive or pack..." and "Open file...", and a
 *  list of the places that were opened lately. The content browser has these roots: "Local files", the file system of the
 *  computer, where the workbench starts, "Local VFS", the local asset store and the folders and packs that are mounted from the
 *  disk (the VFS below CAssetMounter::LocalStoreRoot), "Remote VFS", the shares of the store service that is connected (the VFS below
 *  CAssetMounter::RemoteStoreRoot, empty while not connected), and "Resources". A folder, archive or pack that is opened
 *  is mounted at the path of the disk it came from below CAssetMounter::LocalDiskMountRoot (the file name becomes the directory
 *  that holds the content of a pack) and shown in the local VFS root; a file is opened in the view that suits it. Ctrl+O shows the dialog for a file and
 *  Ctrl+Shift+O the one for a folder. While nothing is open the 3D view says how to open something.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchShell : public CORE::CObservingNotifier
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchShell > TEventCallback;

    /** An action the shell does not do itself (the settings, the help, the developer console): TCloneableString, the id of the action. From a key or from the menu */
    static const CORE::CEvent ActionRequestedEvent;
    /** The shell changed a preference (the choice of a pack, the switch of the presentation, the automatic thumbnails): the application keeps the settings */
    static const CORE::CEvent PreferencesChangedEvent;
    /** TCloneableString: what the service answered to ScanStorage() */
    static const CORE::CEvent StorageScanAnsweredEvent;
    /** RequestQuit() found nothing left to ask, or the questions it asked were answered: the application may stop */
    static const CORE::CEvent QuitApprovedEvent;
    /** TCloneableString: the cook target the user chose for the main window; it applies at the next start, the application keeps it with the settings */
    static const CORE::CEvent StartTargetChosenEvent;

    /**
     *  Asks the asset store service for a scan of its storage (the action "ScanStorage", the menu Server / "Scan storage"):
     *  the packs that are placed on the storage are registered, as a job of the service that the jobs show. The answer of
     *  the service comes with StorageScanAnsweredEvent, for a service of this process before the call returns. False when it
     *  cannot be asked, with the reason
     */
    bool ScanStorage( CORE::CString& message );

    static void RegisterEvents( void );

    /** The display names of the roots of the content browser */
    static const CORE::CString LocalFilesRootName;
    static const CORE::CString VfsRootName;             /**< the 'Local VFS': the VFS below CAssetMounter::LocalStoreRoot, the local asset store and what is mounted from the disk */
    static const CORE::CString RemoteVfsRootName;       /**< the 'Remote VFS': the VFS below CAssetMounter::RemoteStoreRoot, the shares of the connected store service */
    /** The pages of the centre: the 3D view, the picture and the UV layout */
    enum ECenterTab
    {
        CENTERTAB_3D = 0 ,
        CENTERTAB_IMAGE  ,
        CENTERTAB_UV
    };

    static const CORE::CString SkeletonRootName;        /**< the root of the bone tree of the skeleton in the scene browser */
    static const CORE::CString ResourcesRootName;       /**< the root of the resource view of the content browser */

    /** The root of the content browser that shows a VFS path: the remote one for the paths below the mount of the remote store, else the local one */
    static const CORE::CString& GetVfsRootNameOfPath( const CORE::CString& vfsPath );

    /** True for the roots of the content browser that are views of the VFS (the local and the remote one) */
    static bool IsVfsRootName( const CORE::CString& rootName );
    static const CORE::CString ActionReIndex;           /**< the action that builds the pack index of the pack that is shown again */

    /** The ids of the actions of the open strip */
    static const CORE::CString ActionOpenFolder;
    static const CORE::CString ActionOpenArchive;
    static const CORE::CString ActionConvertForOgre;    /**< "ConvertForOgre": Convert for Ogre of what is shown */
    static const CORE::CString ActionOpenFile;

    /**
     *  The stage of the shell is made by 'backend'; without one by the backend of the default cook target of the
     *  registry. The window the shell is initialized for has to belong to the same backend
     */
    explicit CWorkbenchShell( CAssetMounter& mounter, CIWorkbenchStageBackend* backend = GUCEF_NULL );

    virtual ~CWorkbenchShell() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Builds the forms in the context. 'capture' (not owned, it has to stay as long as the shell) makes the thumbnails of the
     *  content browser, with the cache in 'thumbnailCacheFolder' when that is not empty; without it the browser lists types only
     */
    bool Initialize( GUI::CGUIContext& context, CAssetCapture* capture, const CORE::CString& thumbnailCacheFolder );

    void Shutdown( void );

    bool IsInitialized( void ) const;

    /**
     *  Makes the asset sources of the left tab from the settings: opens the primary store, starts the downloads and fills the page
     *  with the stores. An asset that is opened from the page is shown in the views, a folder in the content browser. False
     *  when the primary store cannot be opened (the page then says so); without this call the tab is empty
     */
    bool InitializeSources( const CAssetSourcesSettings& settings );

    /**
     *  The credential stores of the sign in of the online stores (not owned; they have to be there as long as the shell, before the
     *  sources are made): the saved passwords and the keyring code. Without them a sign in can only be done with the browser window,
     *  and nothing is saved
     */
    void SetCredentials( CWorkbenchCredentials* credentials );

    /** The manager of gucefAUTH that the stores that sign in with a provider of it use (not owned); before or after InitializeSources() */
    void SetAuthManager( AUTH::CAuthManager* manager );

    /**
     *  Shows an asset of the mounts in the view that suits its kind; false when it cannot be shown (the reason is in the report).
     *  The synchronous form, on the calling thread: for the command line, the console and the tests. The interface uses
     *  OpenAssetAsync(). While the Catalog is active in its grid, an asset its viewer shows is shown in the viewer (the request is to
     *  show it; the preview of the grid follows the selection of the browser)
     */
    bool OpenAsset( const CORE::CString& vfsPath );

    /**
     *  The asynchronous form of OpenAsset(): the file is read, decoded and imported on a thread of a pool (CAssetLoader), and the views
     *  are made on the thread of the renderer in pieces within a budget per frame (Update()), so the interface keeps drawing. The
     *  previous asset stays shown until the new one is ready. Opening something else meanwhile drops this result; the activity service
     *  shows the operation (label: the name of the asset) when it takes longer than the threshold, with a cancel button. The future
     *  is that of the preparation task; the asset is shown when IsOpening() is false again (LoadFinished of GetLoader())
     */
    CORE::CFutureResult OpenAssetAsync( const CORE::CString& vfsPath );

    /** Whether an asset is being opened with OpenAssetAsync(), or a pack that is to be presented is still being read */
    bool IsOpening( void ) const;

    /** Whether something a script waits for is under way: an asset that opens, or the rig edit session that reads or converts */
    bool IsBusy( void ) const;

    /** Ends the asset that is being opened: nothing of it is shown, the previous asset stays */
    void CancelOpening( void );

    /**
     *  Whether the selections and double clicks of the interface open with OpenAssetAsync() (on in the application) or OpenAsset()
     *  (off by default, so that a test that selects a file finds it shown at once)
     */
    void SetAsyncOpenEnabled( bool enabled );

    bool IsAsyncOpenEnabled( void ) const;

    /** The service that tells the user about what takes time; its indicator is in the status strip at the bottom of the window */
    GUI::CActivityService& GetActivityService( void );

    GUI::CActivityIndicatorForm* GetActivityIndicator( void ) const;

    CAssetLoader& GetLoader( void );

    /**
     *  Opens a folder, an archive or pack, or a file of the disk, as the open dialogs and the command line do (see CAssetOpener):
     *  it is mounted, remembered in the recent places, and shown: a folder or archive in the VFS root of the content browser, a file
     *  in the view that suits it. 'showInBrowser' false leaves the content browser where it is for a file (a double click on a file
     *  in the files of the computer). False when it cannot be opened (the reason is in the report)
     */
    bool OpenLocation( const CORE::CString& diskPath, bool showInBrowser = true );

    /** The dialogs of the open strip, as its buttons show them (the first call makes them); false when the dialog cannot be shown */
    bool ShowOpenFolderDialog( void );
    bool ShowOpenArchiveDialog( void );
    bool ShowOpenFileDialog( void );

    /** The keys of the workbench: those of the table of the shortcuts (GetActionTable()), by default Ctrl+O the open file dialog and Ctrl+Shift+O the open folder dialog; true when the key was one of them */
    bool HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers );

    /** The places that were opened lately (not owned; the list of the shell itself until another is given); it has to be there as long as the shell has it */
    void SetRecentLocations( GUI::CRecentLocations* recent );

    GUI::CRecentLocations* GetRecentLocations( void ) const;

    /** What the 3D view says while nothing is open, and whether it says so now */
    static const CORE::CString& GetEmptyStateText( void );
    bool IsEmptyStateShown( void ) const;

    /** Takes what is shown away */
    void CloseAsset( void );

    EAssetKind GetShownKind( void ) const;
    const CORE::CString& GetShownPath( void ) const;

    /** Work for the thread of the GUI between two frames: the report log, and the thumbnails within the budget in milliseconds */
    void Update( UInt32 thumbnailBudgetInMs );

    /** The log that feeds the report view (the application hands it to the log manager) */
    CReportLogger& GetLogger( void );

    /** Called at the start of every frame of the backend of the window: draws the render texture of the stage when something changed it */
    void OnStageFrameStarted( UInt32 deltaInMs );

    /*
     *  The parts, for tests and for applications that go beyond this
     */

    GUI::CContentBrowserForm* GetBrowser( void ) const;
    CWorkbenchPackDecorator* GetPackDecorator( void ) const;
    GUI::CBreadcrumbBar* GetBreadcrumbBar( void ) const;
    GUI::CContentBrowserForm* GetSceneBrowser( void ) const;
    GUI::CViewportForm* GetViewport( void ) const;
    GUI::CTimelineForm* GetTimeline( void ) const;
    GUI::CPropertyInspectorForm* GetInspector( void ) const;

    /** The tabs Details (the inspector) and History (the revisions of a store asset) that the Catalog and Import modes show */
    GUI::CWidget* GetAssetDetails( void ) const;
    GUI::CImageViewForm* GetImageView( void ) const;
    GUI::CImageViewForm* GetUvView( void ) const;
    GUI::CReportViewForm* GetReport( void ) const;
    GUI::CTransferQueueForm* GetTransfers( void ) const;
    GUI::COpenActionStripForm* GetOpenStrip( void ) const;
    GUI::CFileSystemDialogForm* GetFolderDialog( void ) const;
    GUI::CFileSystemDialogForm* GetArchiveDialog( void ) const;
    GUI::CFileSystemDialogForm* GetFileDialog( void ) const;
    CAssetSourcesPane* GetSources( void ) const;

    /** The sign in of the online stores: the forms and the routing; NULL before InitializeSources() */
    CWorkbenchSignIn* GetSignIn( void ) const;

    /**
     *  The connection to a remote asset store service (made by InitializeSources() or here, with the credential store that keeps the pairing; the key file
     *  store of the credentials of the workbench by default). When it is connected the sources tab, the transfers, the jobs and the bulk conversion work on the
     *  service it opened; when it ends they go back to the store of this process
     */
    CWorkbenchStoreConnection* GetStoreConnection( void ) const;
    bool InitializeStoreConnection( AUTH::ICredentialStore* store = GUCEF_NULL );

    /**
     *  Connects to the remote store the last session ended connected to (the preferences keep its address, set when a connection is made and
     *  cleared when the person disconnects) when connecting again at the start is on and this computer is paired. The connect is a pool task:
     *  the store of this computer is in use until the remote one is there; one that cannot be reached is tried again with a backoff, the status
     *  strip and the messages say so, and Retry now or Disconnect end the wait. False when nothing was started
     */
    bool ReconnectLastSession( void );

    /**
     *  Shows an asset of the VFS in the browser: its folder with it selected, as a click does; 'activate' also activates it, as a double click does
     *  (a model of a store shows its cooked output or is converted first, a pack opens). The folders of a remote store are listed by the service
     *  in the background: the browser goes down the folders as they arrive (at most 30 s). False when the path is no asset of a VFS root
     */
    bool RevealInBrowser( const CORE::CString& vfsPath, bool activate );

    /** A RevealInBrowser() that waits for folders to arrive */
    bool IsRevealPending( void ) const;

    /** The folder of the remote store the browser goes to after a connect, while it is not listed yet; empty when there is none */
    const CORE::CString& GetPendingStoreBrowsePath( void ) const;

    /** Switches connecting again at the start on or off (the preference "RemoteReconnect"); the settings of the user keep it */
    void SetReconnectAtStart( bool reconnect );
    CThumbnailProvider* GetThumbnailProvider( void ) const;

    /** What every mode works on: the asset that is shown, its load state, the edits that are not saved, the assets opened lately */
    CWorkbenchAssetContext& GetAssetContext( void );

    /** The shared 3D view: the viewport form on the render texture of the stage, which the modes move into their hosts */
    CWorkbenchStageView& GetStageView( void );

    /** What opens assets into the stage and fills the views and the inspector of them */
    CWorkbenchAssetPresenter& GetPresenter( void );

    CIWorkbenchStage& GetStage( void );
    COrbitController& GetController( void );
    CModelView& GetModelView( void );

    /** The effect preview on the stage, shared by the Effects and the Animator modes */
    CIStageEffectPreview& GetEffectPreview( void );

    /** False for a stage backend without an effects feature: GetEffectPreview() is not to be used then */
    bool HasEffectPreview( void ) const;

    /** The audio of the previews: the sounds of the effects and the audio files that are opened */
    CAudioPreview& GetAudioPreview( void );

    /**
     *  Opens the audio device of the settings ('silent': the null driver) for the previews, closing the one that was
     *  open; the application calls it after Initialize() and when the audio settings change. False when no device opens:
     *  the previews then play without sound
     */
    bool StartAudio( const AUDIO::CAudioSettings& settings, bool silent );

    /** Plays an audio file of the VFS (or a .gupafx) once, over what is shown; false (reported) when it cannot */
    bool PlayAudioFile( const CORE::CString& vfsPath );

    /** The mounts of the workbench (the local and remote stores, the folders and archives of the disk) */
    CAssetMounter& GetMounter( void );

    /**
     *  Gives the time line to the selected effect of the effect preview: a looping "effect" clip of its length, playing. Not
     *  while a model with clips is shown: the effect follows the clip of the model then. False when it does not take the time line
     */
    bool StartEffectClip( void );

    /** Takes the "effect" clip from the time line when it has it */
    void StopEffectClip( void );

    /** Whether the time line shows the clips of a model that is shown, which effects follow */
    bool HasModelClips( void ) const;

    /**
     *  Opens an effect definition (.gupvfx): it is read into the library of the effect preview and selected, and the Effects mode
     *  is shown with it. The asset that is shown stays (the character the effect plays on). False when it cannot be read
     */
    bool OpenEffect( const CORE::CString& vfsPath );

    /** The capture of the window given to Initialize(); NULL before it or when none was given */
    CAssetCapture* GetCapture( void ) const;

    /** The backend of the window of the GUI context given to Initialize(): the one of the capture, else the one of the window; NULL before Initialize() */
    CIWorkbenchStageBackend* GetBackend( void ) const;

    /** The cook target of the window: the one of its backend ("ogre", "ogrenext"); "ogre" before Initialize() */
    CORE::CString GetCookTarget( void ) const;

    /** The target windows of the workbench ("Show in target"); not owned, NULL for none. The menu offers them while there are some */
    void SetTargetWindows( CWorkbenchTargetWindowSet* targetWindows );

    CWorkbenchTargetWindowSet* GetTargetWindows( void ) const;

    /**
     *  Opens a target window on the line of the cook target and shows the asset in it: 'vfsPath' empty is the asset that is shown in this
     *  window. False with the reason in 'message' when there is no target window set, the target is no cook target, or the window cannot
     *  be made; an asset that the target cannot show leaves the window open, with the reason in 'message', and gives true. The outcome is
     *  also a line in the report
     */
    bool ShowInTarget( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& message );

    /**
     *  The switch of the target of this window: writes the cook target the main window opens on (StartTargetChosenEvent) and says in the
     *  report that it applies at the next start and that a target window shows the other target now. False with the reason in 'message'
     *  for a name that is no cook target
     */
    bool ChooseStartTarget( const CORE::CString& cookTarget, CORE::CString& message );

    /** Gives a conversion request the setting cookTargets: the cook targets that are cooked besides the one of the window (all registered ones when the setting is empty) */
    void ApplyCookTargetSetting( CPackAssetConverter::SRequest& request ) const;

    /** The options that look for the cooked output of the window's cook target (CCookedOutputResolver) */
    CCookedOutputResolver::SOptions GetCookedOutputOptions( void ) const;

    /** The joints selected in the skeleton of the model, shared by the viewport, the bone tree (Scene tab, root Skeleton) and the inspector */
    CRigSelection& GetRigSelection( void );

    /** The tool of the Joints selection mode of the 3D view */
    CJointPickTool& GetJointPickTool( void );

    /** The selection mode of the 3D view: Joints (a click picks a joint, the skeleton is shown) or Model; false without a skeleton */
    bool SetJointSelectMode( bool joints );

    /*
     *  Joint editing: the choices Pose and Bind of the Skeleton toggle of the tool bar, the Rig menu and the rig console command
     */

    /** The rig edit session of the model that is shown */
    CRigEditSession& GetRigEditSession( void );

    /**
     *  The working copies of the store assets the workbench changed (rig edits, rig mappings, authored clips): saved there, read
     *  over the version of the service, published as revisions. Its service follows the service of the sources
     */
    TWorkbenchChangeSetPtr GetChangeSet( void ) const;

    /** The requests of the interface, the console and the automation on the working copies and on the revisions of the service */
    CWorkbenchChangesController* GetChangesController( void ) const;

    /** The page Changes of the drawer, the Publish revision dialog and the History tab of the asset details */
    CChangesPanelForm* GetChangesPanel( void ) const;
    CPublishRevisionForm* GetPublishForm( void ) const;
    CAssetHistoryForm* GetHistoryForm( void ) const;

    /** Opens the Publish revision dialog; false before Initialize() */
    bool OpenPublishDialog( void );

    /**
     *  A converted file of a store asset (the intermediate of its pack) that is shown in the place of its original: its rig
     *  edits go into the working copy of the original asset. A file of the intermediate area with an original at the same path
     *  in the pack is found without it
     */
    void SetStoreOriginal( const CORE::CString& convertedVfsPath, const CORE::CString& originalVfsPath );

    /**
     *  The current revision of the store asset that is shown when it was opened: what a working copy made of it takes as its
     *  base (CWorkbenchChangeSet::NoteOpenedRevision()), until another asset is shown
     */
    void NoteOpenedRevision( Int64 revision );

    /** An asset that was asked to be shown, while the Catalog shows its grid, is shown in its viewer */
    void RevealShownAsset( void );

    /** The original of a converted file of a store asset (SetStoreOriginal(), or the same path in the original area); the path itself otherwise */
    CORE::CString GetStoreOriginal( const CORE::CString& vfsPath ) const;

    /** The key of the service the asset at a path of the VFS is of: local, or the remote store of the connection */
    CORE::CString GetServiceKeyOfPath( const CORE::CString& vfsPath ) const;

    /** The service key of the working copies of the assets of the remote store service */
    CORE::CString GetRemoteServiceKey( void ) const;

    /** The gizmo and the edits of the joints in the 3D view */
    CJointEditTool& GetJointEditTool( void );

    /**
     *  Joint edit Pose or Bind: starts the rig edit session of the model that is shown (its rig is read on a thread of a pool and the
     *  model is shown as the cooker builds it; IsBusy() until then) or switches the mode of the one that runs. Selects joints with a
     *  click (Joints mode). False with the reason in the report when the model cannot be edited
     */
    bool StartJointEdit( CRigEditSession::EMode mode );

    /**
     *  Joint edit Off: ends the session. With changes that are not saved and 'ask' a dialog asks first (Save, Discard or Cancel) and
     *  false is answered: the dialog ends it. Without 'ask' the changes are dropped (the model shows the rig as it was)
     */
    bool StopJointEdit( bool ask );

    /** Saves the rig edit document; false with the reason in the report */
    bool SaveRigEdits( void );

    /**
     *  Apply and cook: saves the rig edit document and converts the model with it as the converter does (a model outside a pack: into
     *  the rig edit folder of the workbench; a pack of the primary store: Convert for Ogre of the pack), then shows the cooked output
     */
    bool CookRigEdits( void );

    /*
     *  Weight painting: the Skeleton choice Paint, Rig, Paint weights, Ctrl+Shift+P and "rig paint"
     */

    /** Starts weight painting on the model that is shown (a joint edit first when none runs); false with the reason in the report */
    bool StartWeightPaint( void );
    void StopWeightPaint( void );
    /** The weight painting of the workbench; NULL before the shell is made */
    CWorkbenchWeightPaint* GetWeightPaint( void ) const;
    /** Reducing the triangles of the model that is shown (Edit, Reduce triangles...); NULL before the shell is made */
    CWorkbenchReduction* GetReduction( void ) const;
    /** The inspection of the surface of the model that is shown (Edit, Inspect surface...); NULL before the shell is made */
    CWorkbenchSurfaceInspection* GetSurfaceInspection( void ) const;
    /** Exports the model with its rig edits as a rigged glTF into a folder of this computer */
    bool ExportRiggedGltf( const CORE::CString& folder );
    /** The banner of the 3D view and the Skeleton toggle say the state of the joint edit and of weight painting again */
    void RefreshRigEditState( void );

    /** Where the rig edit document of a model is (in the intermediate of its pack, or in the workbench cache) and how it is converted */
    bool GetRigEditPlace( const CORE::CString& modelPath, CRigEditSession::SPlace& place ) const;

    /** The dialog that asks to save the rig edits (tests); NULL while none was shown */
    GUI::CMessageBoxForm* GetRigEditDialog( void ) const;

    /*
     *  Bone authoring: the Rig menu, the keys and the rig console command
     */

    enum EBoneTool
    {
        BONETOOL_NONE = 0   ,
        BONETOOL_ADD_BONE   ,   /**< CAddBoneTool: a joint in the volume under a click, a child of the selected joint or a root bone */
        BONETOOL_ADD_CHAIN      /**< CAddChainTool with the chain options form: a chain fitted from the selected joint to a clicked tip */
    };

    /**
     *  Starts a bone tool; without a rig edit session one is started in Bind mode first (also for a model without a skeleton) and the
     *  tool starts when it has read the rig. The joint pick of the view rests while the tool runs. False with the reason in the report
     */
    bool StartBoneTool( EBoneTool tool );
    /** Ends the bone tool that runs, adding nothing */
    void CancelBoneTool( void );
    /** The bone tool that runs (or waits for the session), BONETOOL_NONE for none */
    EBoneTool GetActiveBoneTool( void ) const;
    CAddBoneTool& GetAddBoneTool( void );
    CAddChainTool& GetAddChainTool( void );
    /** The chain panel over the 3D view; NULL before the shell is made */
    CChainOptionsForm* GetChainOptionsForm( void ) const;

    /**
     *  Animation: the animation panel over the 3D view, the rig mapping form and the clip library
     *  browser, and what plays (the animator of the model view through the time line). NULL before the shell is made
     */
    CWorkbenchAnimation* GetAnimation( void ) const;

    /** insertBone: splits the bone towards its only child joint at its middle ("<bone>_split") */
    bool InsertBone( const CORE::CString& bone, CORE::CString& message );
    /** deleteBone of each, as one step: children go to the parent, weights to the parent */
    bool DeleteBones( const CORE::CString::StringVector& bones, CORE::CString& message );
    bool RenameBone( const CORE::CString& from, const CORE::CString& to, CORE::CString& message );
    /** reparentBone; an empty parent makes it a root */
    bool ReparentBone( const CORE::CString& bone, const CORE::CString& parent, CORE::CString& message );
    /** mirrorBones over the plane x = 0, with their weights */
    bool MirrorBones( const CORE::CString::StringVector& bones, CORE::CString& message );
    /** Automatic weights for bones (the region around them, blended in at the parent of the first), with progress; see CRigEditSession::StartAutoWeights() */
    bool AutoWeights( const CORE::CString::StringVector& bones, CORE::CString& message );
    /** Whether a bone added by Add bone gets the offer of automatic weights (a dialog); on by default, the rig command answers it itself */
    void SetOfferAutoWeights( bool offer );
    bool GetOfferAutoWeights( void ) const;
    /** Asks for the new name of the selected joint (Rename bone); false when no joint is selected */
    bool AskRenameBone( void );
    /** The dialog that asks for a name or offers automatic weights (tests); NULL while none was shown */
    GUI::CMessageBoxForm* GetRigAskDialog( void ) const;

    /**
     *  The window is asked to close: true when nothing is left to ask, else a dialog asks (rig edits that are not saved: Yes saves,
     *  No drops them, Cancel keeps the window) and QuitApprovedEvent follows a Yes or No
     */
    bool RequestQuit( void );

    /** A question RequestQuit() asked was answered without a cancel: asks what is left, then QuitApprovedEvent */
    void ContinueQuit( void );
    CMaterialView& GetMaterialView( void );
    CTextureView& GetTextureView( void );
    CSceneView& GetSceneView( void );

    /** The particle systems of the scene or particle script shown, played by the time line ("particles" clip) */
    CIStageParticlePreview& GetParticlePreview( void );

    /** Which tab of the middle is in front: 0 the 3D view, 1 the texture, 2 the UV layout */
    Int32 GetCenterTab( void ) const;

    /** The title of a tab of the centre: "3D", "Image" or "Texture", "UV layout" */
    CORE::CString GetCenterTabTitle( UInt32 index ) const;

    /**
     *  Shows what a folder of the VFS is in the inspector: a recognised pack (Unity, Godot or Unreal project, MetaHuman package, model pack) with
     *  its engine, version, the files per kind, the size and the entry points. A folder that is no pack is shown only when nothing is open.
     *  False when it shows nothing. A folder that holds archive files is read on a thread of a pool, with the activity indicator, as
     *  listing what is inside them takes time: true then says that it was started (IsReadingFolderSummary()).
     */
    bool ShowFolderSummary( const CORE::CString& vfsFolder );

    /** Whether the summary of a folder is being read on a thread of a pool */
    bool IsReadingFolderSummary( void ) const;

    const CAssetPackSummary& GetPackSummary( void ) const;

    /** Whether the render texture is bound to the surface of the viewport form (needs the GUI driver ImGuiOgre) */
    bool IsStageBound( void ) const;

    /** The keys of the actions: F9 folds the left panels of the mode, F10 its right panels, F11 folds both sides (focus view) and back */
    static const CORE::CString ActionFoldLeft;
    static const CORE::CString ActionFoldRight;
    static const CORE::CString ActionPreview;
    /** More actions with a key: Ctrl+, the settings, F1 the help of the place, the key left of 1 the developer console (the ids of the open actions are above) */
    static const CORE::CString ActionSettings;
    static const CORE::CString ActionHelp;
    static const CORE::CString ActionConsole;
    static const CORE::CString ActionConnectStore;      /**< "ConnectStore": File, Connect to store...: the settings layer opens the page Remote store */
    static const CORE::CString ActionPhotobooth;        /**< "Photobooth": the photobooth mode on or off (Ctrl+F12) */
    static const CORE::CString ActionTakePicture;       /**< "TakePicture": takes a picture; outside the photobooth it only switches it on (F12) */

    /*
     *  The photobooth: a mode of the window in which the 3D view frames a photo and the right side shows its settings
     */

    /** NULL before Initialize() */
    CPhotoboothMode* GetPhotobooth( void ) const;

    /** The machine limits of the photos (application configuration); before or after Initialize() */
    void SetPhotoboothLimits( const CPhotoboothLimits& limits );

    /** An action of the table of the shortcuts: its id, the text of the settings, and the key the workbench ships it with */
    struct SActionInfo
    {
        const char* actionId;
        const char* title;
        INPUT::KeyCode defaultKey;
        UInt32 defaultModifiers;
    };
    typedef struct SActionInfo TActionInfo;

    /** The actions that have a key, in the order the settings list them */
    static const TActionInfo* GetActionTable( UInt32& count );

    /**
     *  The actions with a key of each mode (Catalog, Import and Conversion, Photobooth, Animator, Rigging), one table per mode: the mode binds
     *  them in its own map (BindModeActions()), the settings list them as a group per mode. A chord may be bound in several modes to different
     *  actions; a chord is unique within a mode and against the global actions
     */
    static UInt32 GetModeActionTableCount( void );
    static const TActionInfo* GetModeActionTable( UInt32 index, CORE::CString& modeId, CORE::CString& title, UInt32& count );
    static const TActionInfo* GetModeActionTable( const CORE::CString& modeId, UInt32& count );

    /** Binds the shipped chords of the actions of the mode in the map; the number bound */
    static UInt32 BindModeActions( const CORE::CString& modeId, GUI::CKeyboardShortcutMap& shortcuts );

    /** The help document of the mode (the overview for an id that is no mode) */
    static CORE::CString GetModeHelpTopic( const CORE::CString& modeId );

    static const CORE::CString ActionResetLayout;       /**< "ResetLayout": the layout of the mode back to its default (Shift+F11) */
    static const CORE::CString ActionCopyVfsPath;       /**< "CopyVfsPath": the VFS path of the asset that is shown on the clipboard */
    static const CORE::CString ActionQuit;              /**< "Quit": asks for what is not saved, then QuitApprovedEvent */
    static const CORE::CString ActionRecentAssets;      /**< "RecentAssets": the list of the recent assets (the asset chip's menu) */
    static const CORE::CString ActionModeHelp;          /**< "Help:mode": the help of the mode that is shown */

    /**
     *  The menu bar again: the global menus (File, Edit, View, Mode, Server while remote, Help) and the task menu of the mode that is shown
     *  (its title from CWorkspace::GetMenuTitle(), its items from CWorkspace::GetMenuItems() and the actions the shell adds for the mode).
     *  The window does it when the mode changes; a test or a mode whose items changed may ask for it
     */
    void RefreshMenus( void );

    /** The handoff of an asset to a mode when it is not ready for it (not imported, its original gone); NULL before Initialize() */
    CWorkbenchHandoff* GetHandoff( void ) const;

    /** The items of the menu bar as it has them now ("File/Settings...", "Clip/Key posed   K", ...) */
    CORE::CString::StringVector GetMenuPaths( void ) const;

    /** Does a menu item of the menu bar as a click on it does; false for a path that is no item */
    bool ActivateMenuPath( const CORE::CString& path );

    /** Folds the panels of the active mode that are docked at that side ("Left", "Right", "Bottom"): fold, unfold or toggle (-1); false when the mode has none */
    bool FoldModePanels( const CORE::CString& dock, Int32 fold );

    /** Whether a panel of the active mode docked at that side is folded */
    bool IsModePanelFolded( const CORE::CString& dock ) const;

    /** F11: folds both sides of the active mode, or unfolds them when they are folded */
    bool ToggleFocusView( void );

    /**
     *  Does the action as its key or its menu item does: the folds, the layouts and the open dialogs here, the settings, the help and the
     *  developer console by raising ActionRequestedEvent. "Layout:<name>" puts the Catalog in the fold state of that layout (ApplyCatalogLayout()). False for an action
     *  that is none
     */
    bool ExecuteAction( const CORE::CString& actionId );

    /** The GUI context the shell was made in, NULL before Initialize() */
    GUI::CGUIContext* GetGUIContext( void ) const;

    /** The menu bar at the top of the window, NULL before Initialize() */
    GUI::CWidget* GetMenuBar( void ) const;

    /** The text of the menu item as the menu bar has it ("File/Settings...") for the action; empty for an action that has none */
    CORE::CString GetMenuPathOfAction( const CORE::CString& actionId ) const;

    /** The developer console that gets the key of the console and the text that reached no one (not owned; NULL for none) */
    void SetDeveloperConsole( GUI::CDeveloperConsoleForm* console );
    GUI::CDeveloperConsoleForm* GetDeveloperConsole( void ) const;

    /**
     *  The legacy layout names (Browse, Review, Preview; case is ignored) as the Catalog with the matching fold
     *  state: Browse and Review the grid with the right panel open, Preview the viewer on what is shown with the right panel folded.
     *  Switches to the Catalog; false for another name or when the Catalog cannot be shown. Layouts are per mode (mode layout)
     */
    bool ApplyCatalogLayout( const CORE::CString& name );

    /** Shows the grid of the Catalog (switching to the Catalog), where the content browser shows its folder; false when it cannot be shown */
    bool ShowCatalogGrid( void );

    /*
     *  The frame of the window: the top bar with the menus, the switcher of the workspaces and the asset
     *  chip; the workspaces (the five modes); the bottom drawer with the
     *  pages Messages (the report view) and Jobs (the jobs of the service, downloads included, and the jobs overview); the status
     *  strip with the activity and the cells Jobs, Remote and Messages
     */

    static const CORE::CString ActionDrawerMessages;    /**< "Drawer:messages": the drawer on the page Messages, or closed (Ctrl+M) */
    static const CORE::CString ActionDrawerJobs;        /**< "Drawer:jobs": the drawer on the page Jobs, or closed (Ctrl+J) */
    static const CORE::CString StatusCellJobs;          /**< "Jobs": the counts of the jobs; a click opens the drawer on Jobs */
    static const CORE::CString StatusCellRemote;        /**< "Remote": the state of the remote store, only when one is set up; a click opens its settings page */
    static const CORE::CString ActionDrawerChanges;     /**< "Drawer:changes": the drawer on the page Changes, or closed */
    static const CORE::CString ActionPublishChanges;    /**< "Changes:publish": the Publish revision dialog */
    static const CORE::CString StatusCellAgent;         /**< "Agent": the agent access, only while it is on (CWorkbenchAgentAccess); a click opens the page Agent */
    static const CORE::CString StatusCellChanges;       /**< "Changes": the changes of the working copies that are not published; a click opens the page Changes */
    static const CORE::CString StatusCellMessages;      /**< "Messages": warnings and errors since the page Messages was last shown; a click opens it */

    /** The frame, NULL before Initialize() */
    CWorkbenchFrame* GetFrame( void ) const;

    /**
     *  The hidden panel below the root that is the home of the forms the modes borrow (the content browser, the scene browser, the
     *  sources, the views, the inspector, the photobooth panel): a form that no active mode shows is there. NULL before Initialize()
     */
    GUI::CWidget* GetFormHome( void ) const;

    /** The Asset Catalog mode, NULL before Initialize() */
    CCatalogWorkspace* GetCatalogWorkspace( void ) const;

    /** The Photobooth mode (Ctrl+3): it holds the photobooth (GetPhotobooth()) while it is shown */
    CPhotoboothWorkspace* GetPhotoboothWorkspace( void ) const;

    /** The Import and Conversion mode (Ctrl+2): the online stores, ingest, conversion, the jobs and their reports */
    CImportWorkspace* GetImportWorkspace( void ) const;

    /** The Animator mode (Ctrl+4): the clips of the model and the library, the time line with key tracks, clip authoring, graphs */
    CAnimatorWorkspace* GetAnimatorWorkspace( void ) const;

    /** The Rigging mode (Ctrl+5): the bones, joint edit, the bone tools, the skin weights and the rig mapping */
    CRiggingWorkspace* GetRiggingWorkspace( void ) const;

    /** The Effects mode (Ctrl+6): effect definitions on the stage, on nothing or on a character */
    CEffectsWorkspace* GetEffectsWorkspace( void ) const;

    /** The Pack Designer (Ctrl+7): the packs of a program and what goes into them; NULL before Initialize() */
    CPackWorkspace* GetPackWorkspace( void ) const;
    /** The pack project that is open in it; NULL before Initialize() */
    CPackProjectSession* GetPackProjectSession( void ) const;

    /** The asset that an action of a menu is about: the file selected in the browser while it is shown, else the asset that is open. Empty for none */
    CORE::CString GetSubjectAsset( void ) const;

    /** The marks of the pack project in the browser, and the actions on an asset, changed; with 'relist' also which files are listed */
    void RefreshPackMarks( bool relist );

    /** Lets the operations of the asset store service work on the open pack project: their edits go to the session */
    void SyncPackProjectTools( void );

    /**
     *  The document actions (Ctrl+Z, Ctrl+Y, Ctrl+S): their keys are in the table of the shortcuts, and a key of them goes to the
     *  active workspace (CWorkspace::HandleAction() with the id), which undoes, redoes or saves its own document (Rigging: the rig
     *  edits); a workspace without a document does not take the key. The menu items of the Rig menu do them on the rig edits
     */
    static const CORE::CString ActionDocumentUndo;      /**< "RigUndo" */
    static const CORE::CString ActionDocumentRedo;      /**< "RigRedo" */
    static const CORE::CString ActionDocumentSave;      /**< "RigSave" */

    /** The banner of the joint edit (its text: the mode, the changes, the document, the instruction of a bone tool); NULL before Initialize() */
    GUI::CWidget* GetRigBanner( void ) const;

    /** The host of the chain options of Add chain (over the 3D view, or docked by a mode); NULL before Initialize() */
    GUI::CWidget* GetChainFormHost( void ) const;

    /**
     *  Items the active workspace adds to the context menu of the content browser (after the items of a pack); their ids are the
     *  workspace's (ItemActionEvent of the browser). Empty: none
     */
    void SetExtraItemActions( const GUI::TContextMenuItemVector& actions );

    /** Opens the drawer on a page; with 'toggle' a drawer that is open on that page closes. False before Initialize() */
    bool ShowDrawer( CWorkbenchFrame::TDrawerPage page, bool toggle = false );

    GUI::CKeyboardShortcutMap& GetShortcuts( void );

    /*
     *  The view presets of the 3D view: Frame, the fixed views, Four views; the list shows Custom when the camera left the preset
     */

    CViewPresetTracker& GetViewPresetTracker( void );

    /** The text the view list shows now */
    CORE::CString GetViewPresetLabel( void ) const;

    /** Chooses a preset by its name as the user would in the view list (Frame, Front, Side, Top, Three quarter, Four views); false for a name that is none */
    bool ApplyViewPreset( const CORE::CString& name );

    /** Whether the four view layout is on */
    bool IsFourViewsShown( void ) const;

    /** The view preset an asset of the kind is shown with when it is opened, empty for the usual one (Frame); an application or a pack profile sets it */
    void SetDefaultViewPreset( EAssetKind kind, const CORE::CString& presetName );
    const CORE::CString& GetDefaultViewPreset( EAssetKind kind ) const;

    /*
     *  Pack presentations: what a pack that is opened shows without more clicks
     */

    /** The preferences the shell reads and writes (the switches, the choice per pack); without a call it has some of its own */
    void SetPreferences( CWorkbenchPreferences* preferences );
    CWorkbenchPreferences& GetPreferences( void );
    /** Whether a pack that is opened shows its presentation: the command line override when there is one, else the preference (on by default) */
    bool IsPackPresentationEnabled( void ) const;
    /** Switches the preference; it is kept (PreferencesChangedEvent) */
    void SetPackPresentationEnabled( bool enabled );
    /** What the command line says for this run: -1 nothing, 0 off, 1 on; it is not kept */
    void SetPackPresentationOverride( Int32 value );
    Int32 GetPackPresentationOverride( void ) const;
    /** The kind of presentation for the packs of this run (the command line): used when the user did not choose one; not kept. Empty for none */
    void SetPresentationKindOverride( const CORE::CString& kindId );
    /** The presentation of the pack at a VFS folder, as an open does: nothing happens when the presentation is switched off and the request is no explicit one. False when the folder is no recognised pack or nothing was started */
    bool OpenPack( const CORE::CString& vfsFolder, bool explicitRequest );
    /** Shows the presentation of a kind (CPackPresentation::GetKindId(), empty for the remembered choice or the default); a kind that was named is the choice of the user and is remembered */
    bool ShowPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& kindId, bool userChoice );
    /** Forgets the choice for the pack that is shown and shows its default */
    bool ResetPackPresentation( void );
    bool HasPackPresentation( void ) const;
    const CPackPresentation& GetPackPresentation( void ) const;
    /** The kinds that the selector offers for the pack that is shown */
    const GUCEF::vector< CPackPresentation::EKind >& GetOfferedPresentations( void ) const;
    /** The VFS folder of the pack that was opened last */
    const CORE::CString& GetPackRoot( void ) const;
    /** The key of the pack in the settings: its place on the disk */
    CORE::CString GetPackKey( const CORE::CString& vfsFolder ) const;
    CShowcaseView& GetShowcase( void );
    /**
     *  What a click on the 3D view at this point of its surface does while a showcase is shown: the model whose ground cell the
     *  ray of the camera comes down in is selected and the inspector says what it is. The index of that model; -1 for none (the
     *  selection is cleared), and when no showcase or no perspective view is at that point (the selection stays)
     */
    Int32 PickShowcaseModel( Int32 surfaceX, Int32 surfaceY );

    /*
     *  Lights: the rigs of the preferences, listed by the "Light" toggle of the 3D view
     */

    /** Lights the 3D view with the rig of the preferences of this name and keeps it as the active one; false when there is none */
    bool ApplyLightRig( const CORE::CString& name );
    /** Where the conversions of presentations are kept (a folder of the disk) */
    const CORE::CString& GetPackCacheFolder( void ) const;
    /** Loads more models into the showcase (48 more than before); false when the pack has no more */
    bool LoadMoreOfPresentation( void );
    /** Switches the automatic thumbnails (the preference and the store); kept like the other preferences */
    void SetAutomaticThumbnailsEnabled( bool enabled );

    /*
     *  The source of what is shown: the cooked Ogre output (gucef-ogre3d) of a model, scene or pack when it exists and is current, else the
     *  quick look through the Assimp codec (CCookedOutputResolver)
     */

    /** Whether a model, scene or pack with current cooked output shows that (on by default); the preference, kept like the others */
    bool IsCookedOutputPreferred( void ) const;
    void SetCookedOutputPreferred( bool preferred );
    /** The source of the model, scene or pack that is shown, as the inspector says it ("cooked Ogre v1 output (gucef-ogre3d)", "quick look: ..."); empty when nothing of that kind is shown */
    CORE::CString GetShownSourceDescription( void ) const;
    /** What the cooked output of the shown asset or pack is (absent, stale, current); an absent output with no reason when nothing was looked for */
    const CCookedOutputResolver::SCookedOutput& GetShownCookedOutput( void ) const;
    /** The line the console command source prints: what is shown, from where, what the cooked output is, and the setting */
    CORE::CString GetSourceReport( void ) const;
    /**
     *  Convert for Ogre: starts the conversion of what is shown into cooked Ogre output (gucef-ogre3d) as a job, and switches the view
     *  to that output when it is done. A pack or asset of the primary store is a convert_pack job of the asset store service (the bulk
     *  conversion, scope the shown asset or the pack); a pack of a local source with an importer is converted into the cache folder as
     *  a request of the loader. False, with the reason in the report, when there is nothing to convert or no way to do it.
     *  'cookTarget' is the target to cook for; empty is the cook target of the window
     */
    bool ConvertForOgre( const CORE::CString& cookTarget = CORE::CString::Empty );
    /** Whether Convert for Ogre was started and the view still waits for its result */
    bool IsConvertForOgrePending( void ) const;

    /** The automatic thumbnails: the renders of presentations that the content browser shows when there is no thumbnail of a better kind */
    CAutoThumbnailStore& GetAutoThumbnails( void );
    /** Takes a render of the 3D view now as the automatic thumbnail of the pack or model that is shown; false when it is not worthwhile or switched off */
    bool CaptureAutoThumbnail( void );
    /** Deletes the automatic thumbnails; the number deleted */
    UInt32 ClearAutoThumbnails( void );

    /*
     *  The resource view: the pack that is opened as its resources by function, in the content browser beside the files
     */

    /** Whether a pack that is opened starts in the resource view: the command line override when there is one, else the preference (on by default) */
    bool IsOpenPacksInResourceView( void ) const;
    /** Switches the preference; it is kept (PreferencesChangedEvent) */
    void SetOpenPacksInResourceView( bool enabled );
    /** What the command line says for this run (--resource-view, --files-view): -1 nothing, 0 files, 1 resources; it is not kept */
    void SetResourceViewOverride( Int32 value );
    Int32 GetResourceViewOverride( void ) const;
    /** The folder of the resource view the browser goes to once the index of the next pack that is opened is shown (the command line: --resource-path); not kept */
    void SetResourceViewStartPath( const CORE::CString& path );
    /** Whether the content browser shows the resource view now */
    bool IsResourceViewShown( void ) const;
    /** Switches the content browser between the files and the resources of the pack; the choice is kept */
    void ShowResourceView( bool shown );
    /** The file system the resource view shows: the index of the pack that was indexed last */
    CResourceViewFileSystemAccess& GetResourceView( void );
    /** The VFS folder of the pack the resource view shows */
    const CORE::CString& GetResourceViewPack( void ) const;
    /** Gets the index of the pack at the VFS folder in the background (read when fresh, built when missing or stale) and shows it in the resource view; 'redo' forces the build. False when nothing was started */
    bool StartPackIndex( const CORE::CString& vfsFolder, bool redo );
    /** Builds the index of the pack that the resource view shows again (the Re-index action); false without such a pack */
    bool ReIndexPack( void );
    /** Whether an index is being got now */
    bool IsIndexing( void ) const;
    CAssetLoader& GetIndexLoader( void );
    /** What the last index job did: the work gate's decision and the counters */
    const ASSETCONVERTER::CPackIndexRunResult& GetLastIndexResult( void ) const;
    /** The resource a path of the resource view names, as the inspector shows it; false for a folder or a path of the files */
    bool GetResourceOfPath( const CORE::CString& browserPath, ASSETCONVERTER::CPackIndexResource& resource ) const;
    /** Called by the index job on the thread of the renderer: shows the index */
    void ApplyPackIndex( const CORE::CString& vfsFolder, ASSETCONVERTER::CPackIndexDocument& document, const ASSETCONVERTER::CPackIndexRunResult& result );

    private:

    class COpenJob;
    friend class COpenJob;
    class CPackSummaryJob;
    friend class CPackSummaryJob;
    friend class CPackPresentationJob;
    friend class CPackIndexJob;
    friend class CPhotoboothMode;
    friend class CWorkbenchAssetPresenter;

    /** Builds the forms the modes borrow, in their hosts below the hidden home of the forms */
    bool BuildFormHome( GUI::CWidget& home );

    /*
     *  What the photobooth mode asks of the window
     */

    void ShowPhotoboothView( void );
    void ShowPhotoboothPanel( bool shown );
    void ShowPhotoboothToggle( bool on );
    void RestoreViewAfterPhotobooth( void );
    void UpdateModelForCamera( void );
    void ReportPhoto( const CORE::CString& path, const CORE::CString& text, bool written );
    void NotePreferencesChanged( void );
    void RefreshLightRigChoices( void );

    CWorkbenchShell( const CWorkbenchShell& src );
    CWorkbenchShell& operator=( const CWorkbenchShell& src );

    bool BuildLayout( void );
    void BindStage( void );
    void SetModelToggles( bool forMaterial );
    void SetInspector( const CORE::CDataNode& data, const GUI::CPropertyInspectorForm::TDescriptorMap& descriptors );
    void RefreshInspector( void );
    void ShowCenterTab( Int32 tab );
    void ShowUvLayout( Int32 subMesh );
    /** The second tab of the centre is called Image for a picture and Texture for GPU-ready data */
    void UpdateImageTabTitle( void );
    public:

    bool OpenAssetInteractive( const CORE::CString& vfsPath );

    /**
     *  A pack as a file in the VFS (a package of an engine, a zip, a character package): it is mounted as a pack of its own and
     *  presented as a pack is, not looked at as an asset. False when it cannot be mounted
     */
    bool OpenPackageFile( const CORE::CString& vfsPath );

    /** Whether the file at this VFS path is a pack in one file (a package or an archive), which OpenPackageFile() takes */
    static bool IsPackageFile( const CORE::CString& vfsPath );

    /*
     *  The pack files of the VFS roots (the local one and the remote one): a pack is opened as a folder in place by the VFS (the
     *  asset store service opens the packs of a remote store, nothing is downloaded to open one), the row of the browser says what
     *  state it is in, and a double click opens it and enters it
     */

    /**
     *  What a double click on the file of a VFS root does when it is a pack: an open pack is entered, a pack that can be opened (or
     *  failed to open before) is opened in the background with its row busy, and entered when it is open and the browser is still
     *  where it was. False when the file is no pack (or the state is not known yet)
     */
    bool ActivatePack( const CORE::CString& vfsPath );

    /** Ends the lease of the workbench on the pack (the server closes it when no one else holds it); false for a path that is not an open pack */
    bool ClosePack( const CORE::CString& vfsPath );

    /** The explicit choice "Download file": the whole file is fetched into the cache of this computer */
    bool DownloadPackFile( const CORE::CString& vfsPath );

    /**
     *  What a double click on a model of a pack of a store does (the badge of its row says where it stands): a model whose cooked output is current is shown from it
     *  (the cooked files are fetched into the cache first when this computer has not got them), one that is not converted or outdated is converted first, as a job of the
     *  service, and shown when the job is done: the outdated version is not shown meanwhile, the view says that the model is being converted. A model that is not in a pack
     *  is shown as a quick look. False when the file is no model of the roots, which then opens as any file
     */
    bool ActivateModel( const CORE::CString& vfsPath );

    /** The words in the view in the place of a model that is being converted or whose conversion failed; empty when there are none */
    const CORE::CString& GetViewMessage( void ) const;

    /** The conversion of the models, NULL while there is no service */
    CWorkbenchModelConversion* GetModelConversion( void ) const;

    /** The pack of the notice that offers to browse a pack that opened while the browser was elsewhere */
    bool IsPackNoticeShown( void ) const;
    const CORE::CString& GetPackNoticeText( void ) const;
    const CORE::CString& GetPackNoticePath( void ) const;

    /** What the button Browse of the notice does: enters the pack and takes the notice away */
    bool AcceptPackNotice( void );

    /** The ids of the actions of the context menu of a pack */
    static const CORE::CString ActionPackOpen;
    static const CORE::CString ActionPackClose;
    static const CORE::CString ActionPackDownload;
    static const CORE::CString ActionModelRetry;
    bool ShowMaterial( const CORE::CString& vfsPath );
    bool ShowScene( const CORE::CString& vfsPath );
    bool ShowSkeleton( const CORE::CString& vfsPath );
    bool ShowParticles( const CORE::CString& vfsPath );
    void FillTimeline( void );
    void ReportProblem( const CORE::CString& asset, const CORE::CString& message );
    void UpdateEmptyState( void );

    private:

    enum EModelPhase
    {
        MODELPHASE_NONE = 0     ,
        MODELPHASE_STATE        ,   /**< the state of the model is asked for */
        MODELPHASE_STATE_PREVIEW,   /**< the state of a model that was clicked is asked for: it is shown when it is current, nothing is converted */
        MODELPHASE_CONVERTING   ,   /**< the service converts it */
        MODELPHASE_STATE_AFTER  ,   /**< converted: its state is asked for again */
        MODELPHASE_REFRESH      ,   /**< current on the server: it is compared with its source once more before its files are fetched */
        MODELPHASE_FETCHING         /**< its cooked files are fetched */
    };

    bool ShowOpenDialog( GUI::CFileSystemDialogForm*& dialog, const CORE::CString& kind );
    GUI::CFileSystemDialogForm* MakeOpenDialog( const CORE::CString& kind );
    void PrepareOpenDialog( GUI::CFileSystemDialogForm& dialog );
    bool IsOpenDialogShown( void ) const;
    public:
    /** What a choice in the VFS dialog does: a pack is presented, an asset opened, a folder entered */
    bool OpenVfsSelection( const CORE::CString& vfsPath );
    private:

    void OnBrowserSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserFolderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesRemoteFilesReleasing( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserItemAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPackOpenFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPackItemsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** A model of a remote store that was clicked: shown from its cooked output when that is current, else the view says that a double click converts it */
    void PreviewModel( const CORE::CString& path, const CWorkbenchPackDecorator::TModelInfo& info );
    void OnModelStateReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnModelConversionEnded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesRemoteOpenFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void BeginModelOpen( const CORE::CString& path, const CWorkbenchPackDecorator::TModelInfo& info );
    bool StartModelConversion( const CORE::CString& path );
    void FailModelOpen( const CORE::CString& path, const CORE::CString& message );
    void OpenModelInBackground( const CORE::CString& path );
    void ShowViewMessage( const CORE::CString& text );
    void ClearViewMessage( void );
    void UpdateModelServices( void );
    /** Tells what the service answered to the request of a storage scan */
    void NoteStorageScanAnswer( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceResult& result );
    void OnBreadcrumbClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPackNoticeActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    bool OpenPackInPlace( const CORE::CString& vfsPath );
    void EnterPack( const CORE::CString& vfsPath );
    bool TryPendingEnter( void );
    void ShowPackNotice( const CORE::CString& vfsPath );
    void HidePackNotice( void );
    void UpdatePackActions( void );
    void RefreshBreadcrumb( void );
    void OnSceneFolderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSceneSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnToggleChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnClipSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTimeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlayStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesAssetOpenRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesFolderOpenRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesRemoteContentChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesSignInRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesSignInSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesSessionExpired( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnOpenActionRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnOpenRecentChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnOpenDialogAccepted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRootKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnShortcutActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRootTextInput( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMenuItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStatusCellClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAssetChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAssetChanging( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRecentAssetChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDrawerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnJobsOverviewActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void UpdateStatusCells( void );
    void UpdateAssetChip( void );
    void OnJobResultRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBulkTemplatesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void UpdateJobSummary( UInt32 deltaInMs );
    void AttachJobs( void );
    void OnStoreServiceReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStoreServiceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStoreDisconnectRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStoreConnectionState( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** The browser goes to the store in use: the original area of the remote store once it is listed, the VFS of this computer when it went */
    void TryPendingStoreBrowse( void );
    void TryPendingReveal( void );
    void DetachService( void );
    void ReattachService( void );
    void BuildMenuBar( void );
    /** The items of the menu bar: those of a remote service only while the workbench works on one */
    void AddTargetMenuItems( GUCEF::vector< CORE::CString >& items );
    void ShowMenuItems( void );
    void OnWorkspaceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void AddTaskMenuItems( GUI::CWorkspace& workspace, GUCEF::vector< CORE::CString >& paths, bool forLookup );
    struct SMenuEntry
    {
        CORE::CString path;
        CORE::CString actionId;
        bool task;                  /**< of the task menu of the mode: the mode does it first */
    };
    typedef struct SMenuEntry TMenuEntry;
    void BindShortcuts( void );

    void ResetViewPreset( EAssetKind kind );
    void ApplyViewLayout( void );
    void UpdateViewPreset( void );
    void ShowViewPresetLabel( void );
    void ApplyActiveLightRig( void );
    /** Makes the "Light" toggle show the rig that lights the stage */
    void ShowLightRigLabel( void );
    void OnViewportClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnJointModeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChangeSetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** The events of the working copies, the requests to the service that ended, the asset of the History tab */
    void UpdateChangeSet( void );
    void UpdateHistorySubject( void );
    void OnChangesFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnJointEdited( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigEditDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBoneToolEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChainFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigAskDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** Starts the bone tool that waits for the session; true when it started */
    bool StartPendingBoneTool( void );
    /** The joint pick rests while a bone tool runs, the chain panel shows Add chain, the banner its instruction */
    void UpdateBoneToolState( void );
    /** Reads the folder of the scene browser again; a joint folder that is gone gives way to the nearest one that is left */
    void RefreshSceneBrowser( void );
    /** Offers automatic weights for bones that were added (a dialog), when the model has a mesh */
    void OfferAutoWeights( const CORE::CString::StringVector& bones );
    /** Commits one operation of the Rig menu or the console and reports it */
    bool CommitRigOperation( const CORE::CDataNode& operation, const CORE::CString& what, CORE::CString& message );
    GUI::CMessageBoxForm* GetOrMakeRigAskDialog( void );
    /** The chain panel below the tool bar of the 3D view, which has as many rows as the width needs */
    void PlaceChainForm( void );
    /** Asks whether to save the rig edits before 'pendingOpen' (a path to open, or empty to end the session); false when there was nothing to ask */
    bool AskToSaveRigEdits( const CORE::CString& pendingOpen );
    /** Ends the session as the answer of the dialog says, then opens what waited for it */
    void EndJointEdit( bool save );
    /** The banner of the 3D view and the Skeleton toggle (its choices Pose and Bind) say the state of the session */
    void UpdateRigEditState( void );
    /** Shows the primary selected joint in the bone tree */
    void ShowSelectedJointInTree( void );
    /** The choice of the Skeleton toggle that says the state of the skeleton: off, on, x-ray, the Joints mode, or joint edit Pose or Bind */
    Int32 GetSkeletonChoice( void ) const;
    /** Applies a path of the bone tree (a joint folder or file) to the rig selection; false for a path that is no joint */
    bool SelectJointsOfTree( const CORE::CString::StringVector& paths );
    void RaisePreferencesChanged( void );
    void OnBrowserFolderActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnBrowserViewSwitched( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    public:

    /*
     *  The jobs and the bulk conversion
     */

    /** The long operations of the workbench itself (open, index, presentation, thumbnails), which the jobs list shows next to those of the service */
    CWorkbenchJobRegistry& GetJobRegistry( void );

    /** The jobs page (a window, made on first use; needs InitializeSources() for the jobs of the service); false when it cannot be shown. 'jobId' is selected in it */
    bool ShowJobs( const CORE::CString& jobId = CORE::CString::Empty );

    CWorkbenchJobsForm* GetJobsForm( void );

    /** The jobs summary of the status strip: the counts of the jobs list, running, queued and failed */
    CWorkbenchJobSummary GetJobSummary( void ) const;
    CORE::CString GetJobSummaryText( void ) const;
    /** Brings the cells of the status strip up to date now (they follow by themselves every 250 ms of frame time) */
    void RefreshJobSummary( void );

    /** The job of the activity indicator that shows now: the jobs page opens on it. Empty when the indicator shows nothing that is a job */
    CORE::CString GetJobIdOfActivity( UInt32 activityId ) const;

    /** The bulk conversion panel (a window, made on first use) with the scope of what is selected now: the pack of the sources tab, the selection or the folder of the browser */
    bool ShowBulkConversion( void );

    CBulkConversionForm* GetBulkConversionForm( void );
    CBulkConversionController* GetBulkConversionController( void ) const;

    /** The library sync panel (a window, made on first use): the online stores of the service with their plan, sync and progress */
    bool ShowLibrarySync( void );

    CLibrarySyncForm* GetLibrarySyncForm( void );
    CLibrarySyncController* GetLibrarySyncController( void ) const;

    /**
     *  The settings of the server (a window, made on first use): the run-time settings of the remote asset store service the workbench is
     *  connected to and the sync profiles of its stores. Only while the workbench works on a remote service (the menu item Server/Settings...
     *  is there only then); false otherwise
     */
    bool ShowServerSettings( void );

    /** Whether the workbench works on a remote service, so the settings of the server can be shown */
    bool IsServerSettingsAvailable( void ) const;

    CServerSettingsForm* GetServerSettingsForm( void );
    CServerSettingsController* GetServerSettingsController( void ) const;

    /** The scope of the browser as bulk conversion settings: the selected assets, else the folder, else the pack of the sources tab */
    CBulkConversionSettings MakeBulkScopeOfBrowser( void ) const;

    /** Opens what a finished job made (its result folder) in the content browser */
    bool OpenJobResult( const CORE::CString& jobId );

    /**
     *  A redo action (Re-index, Re-analyse, Re-import, Re-convert, Re-thumbnail) on the pack that is in the resource view (the index steps run
     *  here as local jobs) or the pack that is selected in the sources tab (a job of the service); false when there is no pack
     */
    bool RedoPack( CWorkbenchRedoActions::ERedoAction action );

    /** A redo action as a job of the service for a pack of the store, with the asset globs of its scope (empty: the whole pack) */
    bool RedoStorePack( CWorkbenchRedoActions::ERedoAction action, const CORE::CString& packId, const CORE::CString::StringVector& assetGlobs );

    /**
     *  A reprocessing of a pack of the store (CWorkbenchReprocessActions) as a job of the service, which the jobs view shows with the
     *  counts before and after; the plan answers its summary in 'message' and starts nothing. The pack is 'packId', else the pack
     *  selected in the sources tab; without assets in the options the assets selected in the browser are the scope of the actions
     *  that have an asset form. False with the reason in 'message' when there is no pack or the service refused it
     */
    bool ReprocessPack( CWorkbenchReprocessActions::EReprocessAction action, const CORE::CString& packId, const ASSETSTORE::CAssetReprocessRequest& options, CORE::CString& message );

    /** A local index job on a folder of the VFS with the redo of the action, registered as a job */
    bool RedoFolder( CWorkbenchRedoActions::ERedoAction action, const CORE::CString& vfsFolder );

    private:

    private:

    CAssetMounter& m_mounter;
    CWorkbenchAssetPresenter* m_presenter;      /**< opens assets into the stage and fills the views and the inspector */
    GUI::CGUIContext* m_context;
    CAssetTypeResolver m_resolver;
    CReportLogger m_logger;
    GUI::CActivityService m_activity;
    CWorkbenchModelConversion m_modelConversion;    /**< after the activity service it shows its operations in */
    CWorkbenchJobRegistry m_jobRegistry;
    CAssetLoader m_loader;
    CWorkbenchStageOwner m_stageOwner;              /**< gives the stage back to its backend after the members that were made with it */
    CIWorkbenchStage& m_stage;
    COrbitController m_controller;
    CWorkbenchStageView m_stageView;                /**< the shared 3D view on the render texture of the stage */
    CViewportClickTool m_clickTool;                 /**< before the camera in the chain: a click picks, a drag orbits */
    CRigSelection m_rigSelection;                   /**< before the model: the skeleton overlay of the model follows it until it goes */
    CModelView m_model;
    CAudioPreview m_audio;                          /**< before the effect preview: it stops its sounds when it goes */
    UInt64 m_audioTick;                             /**< the precision tick of the last audio update */
    CIStageEffectPreview* m_effects;                      /**< after the model: it disconnects the animator of the model when it goes */
    CJointPickTool m_jointPick;                     /**< between the click tool and the camera in the chain */
    CRigEditSession m_rigSession;                   /**< the rig edit of the model that is shown */
    CJointEditTool m_jointEdit;                     /**< first in the chain: the gizmo takes the pointer when it is on a handle */
    GUI::CMessageBoxForm* m_rigEditDialog;          /**< asks to save the rig edits before they are dropped */
    CORE::CString m_rigPendingOpen;                 /**< what to open once the dialog was answered; empty: only end the session */
    bool m_rigPendingClose;                         /**< the dialog was asked by Joint edit Off */
    GUI::CWidget* m_rigBanner;                      /**< over the 3D view: the mode of the joint edit and the changes */
    bool m_syncingJointTree;                        /**< the bone tree is being moved to the selection: its events are not a choice of the user */
    bool m_rigPendingQuit;                          /**< the dialog was asked by RequestQuit() */
    CAddBoneTool m_addBone;                         /**< after the joint edit tool in the chain */
    CAddChainTool m_addChain;
    EBoneTool m_pendingBoneTool;                    /**< starts when the session that was started for it has read the rig */
    bool m_jointPickBeforeTool;                     /**< whether the joint pick was active when a bone tool started */
    GUI::CWidget* m_chainFormHost;                  /**< over the 3D view at the right: the chain panel */
    CChainOptionsForm* m_chainForm;
    CWorkbenchAnimation* m_animation;               /**< the animation panel, the rig mapping form and the clip library */
    CWorkbenchReduction* m_reduction;               /**< the reduction of the triangles of the shown model, and its form */
    CWorkbenchSurfaceInspection* m_surfaceInspection;   /**< the shown model beside its converted result, with the views of its surface */
    CWorkbenchWeightPaint* m_weightPaint;           /**< weight painting: the brush, its panel, the legend, the export */
    UInt32 m_seenStructure;                         /**< the structure revision of the rig edit session the tree and inspector show */
    GUI::CWidget* m_viewportHost;                   /**< the 3D view and the time line below it, which gets the height it asks for */
    GUI::CWidget* m_timelineHost;
    Int32 m_timelineHeight;
    GUI::CMessageBoxForm* m_rigAskDialog;           /**< asks for a name (Rename bone) or offers automatic weights */
    CORE::CString m_rigAskBone;                     /**< the bone the rename dialog asks about */
    CORE::CString::StringVector m_rigAskWeights;    /**< the bones the weights dialog offers weights for */
    bool m_rigAskIsRename;
    bool m_offerAutoWeights;
    Int32 m_chainFormTop;                           /**< where the chain panel was placed, below the tool bar */
    CThumbnailProvider* m_thumbnails;
    CShellFrameListener* m_frameListener;
    CIWorkbenchStageBackend* m_backend;

    GUI::CWidget* m_root;
    GUI::CWidget* m_menuBar;
    CWorkbenchTargetWindowSet* m_targetWindows;     /**< not owned */
    CWorkbenchFrame* m_frame;
    GUI::CWidget* m_formHome;
    CCatalogWorkspace* m_catalogWorkspace;
    CPhotoboothWorkspace* m_photoboothWorkspace;
    CImportWorkspace* m_importWorkspace;
    CRiggingWorkspace* m_riggingWorkspace;
    CAnimatorWorkspace* m_animatorWorkspace;
    CEffectsWorkspace* m_effectsWorkspace;
    CPackProjectSession* m_packSession;
    CPackWorkspace* m_packWorkspace;
    const void* m_packToolHook;             /**< the converter hook that has the open pack project, to notice another one */
    CORE::CString m_packToolFolder;         /**< the folder of the pack project that the operations of the store may work in, empty for none */
    GUCEF::vector< TMenuEntry > m_menuEntries;       /**< the items of the menu bar with their actions */
    GUI::TContextMenuItemVector m_extraItemActions;    /**< what the active workspace adds to the menu of the browser */
    GUI::CWidget* m_jobsOverviewButton;
    GUI::CWidget* m_recentMenu;
    UInt32 m_seenWarnings;          /**< the warnings of the report when the page Messages was last shown */
    UInt32 m_seenErrors;            /**< the errors of the report then */
    CORE::CString m_chipPath;       /**< the path the asset chip shows */
    CORE::CString m_chipSource;     /**< and the source of it */
    GUI::CDeveloperConsoleForm* m_console;
    GUI::CWidget* m_centerTabs;
    GUI::CContentBrowserForm* m_browser;
    CWorkbenchPackDecorator* m_packs;
    CORE::CFutureResult m_scanStart;        /**< the request of a storage scan that waits for its answer */
    GUI::CWidget* m_breadcrumbHost;
    GUI::CBreadcrumbBar* m_breadcrumb;
    GUI::CWidget* m_packNoticeHost;
    GUI::CWidget* m_packNoticeLabel;
    GUI::CWidget* m_packNoticeButton;
    CORE::CString m_packNoticePath;
    CORE::CString m_enterPath;              /**< a pack the browser is to go into as soon as the VFS lists it as a folder */
    CORE::CString m_storeBrowsePath;        /**< the original area of the remote store that was connected to: the browser goes there as soon as the VFS lists it */
    CORE::CString m_storeBrowseFromRoot;    /**< where the browser was when the remote store was connected to: a browser that was moved since keeps its place */
    CORE::CString m_storeBrowseFromFolder;
    CORE::CString m_remoteStoreFolder;      /**< the VFS folder of the location of the remote store in use (below the mounts of its files); empty without one */
    UInt64 m_storeBrowseStartTick;
    CORE::CString m_revealPath;             /**< an asset RevealInBrowser() shows as soon as its folder is listed; empty for none */
    bool m_revealActivate;
    UInt64 m_revealStartTick;
    UInt64 m_enterStartTick;
    bool m_enterAsked;
    CORE::CString m_packNoticeText;
    GUCEF::map< CORE::CString, CORE::CString > m_packOrigins;     /**< the folder the browser was in when the open of a pack started */
    CORE::CString m_modelPath;              /**< the model whose open (state, conversion, fetch) is under way */
    UInt32 m_modelPhase;                    /**< what it waits for: EModelPhase */
    CORE::CString m_viewMessage;            /**< what the view says in the place of the model while it is converted or when that failed */
    GUI::CContentBrowserForm* m_sceneBrowser;
    GUI::CViewportForm* m_viewport;
    GUI::CTimelineForm* m_timeline;
    GUI::CPropertyInspectorForm* m_inspector;
    GUI::CWidget* m_inspectorHost;              /**< the pages of the right panel: the inspector ... */
    GUI::CWidget* m_photoboothHost;             /**< ... and the photobooth */
    CPhotoboothMode* m_photobooth;
    CPhotoboothLimits m_photoboothLimits;
    GUI::CImageViewForm* m_imageView;
    GUI::CImageViewForm* m_uvView;
    GUI::CReportViewForm* m_report;
    GUI::CTransferQueueForm* m_transfers;
    CWorkbenchJobsForm* m_jobsForm;
    CBulkConversionForm* m_bulkForm;
    CBulkConversionController* m_bulkController;
    CLibrarySyncForm* m_syncForm;
    CLibrarySyncController* m_syncController;
    CServerSettingsForm* m_serverSettingsForm;
    CServerSettingsController* m_serverSettingsController;
    UInt32 m_jobSummaryWaitMs;
    Int32 m_statusStripWidth;                   /**< the width the cells of the status strip were placed for */
    CWorkbenchJobSummary m_shownSummary;
    GUI::CWidget* m_sourcesHost;
    CAssetSourcesPane* m_sources;
    CWorkbenchSignIn* m_signIn;
    CWorkbenchStoreConnection* m_storeConnection;
    UInt32 m_storeConnectActivity;                  /**< the operation of the activity service while a connect to the remote store runs; 0 for none */
    bool m_storeUnreachableReported;                /**< the attempts of the current connect could not reach the service and the messages say so: once per connect */
    CWorkbenchCredentials* m_credentials;
    AUTH::CAuthManager* m_authManager;
    GUI::COpenActionStripForm* m_openStrip;
    GUI::CWidget* m_emptyState;
    GUI::CFileSystemDialogForm* m_folderDialog;
    GUI::CFileSystemDialogForm* m_archiveDialog;
    GUI::CFileSystemDialogForm* m_fileDialog;
    GUI::CRecentLocations m_ownRecent;
    GUI::CRecentLocations* m_recent;
    bool m_anythingOpened;
    bool m_asyncOpen;
    CORE::CString m_browserRoot;

    IMAGE::CImage m_uvImage;
    CWorkbenchAssetContext m_assetContext;          /**< what is shown, its load state, the documents with edits that are not saved, the recent assets */
    bool m_initialized;
    bool m_inspectorStale;
    UInt32 m_idleInMs;
    GUCEF::vector< CORE::CString > m_uvChoices;

    GUI::CKeyboardShortcutMap m_shortcuts;
    CViewPresetTracker m_viewPreset;
    bool m_updatingViewLabel;
    CORE::CString m_defaultViewPresets[ ASSETKIND_COUNT ];
    CWorkbenchPreferences m_ownPreferences;
    CWorkbenchPreferences* m_preferences;
    CORE::CString m_packCacheFolder;
    bool m_toggleForMaterial;
    UInt32 m_navigatingItself;
    UInt32 m_poolSerial;
    CORE::TFileSystemAccessPtr m_resourceViewHold;
    CResourceViewFileSystemAccess* m_resourceView;
    CORE::CString m_resourceViewPack;
    ASSETCONVERTER::CPackIndexResource m_selectedResource;
    CORE::CString m_selectedResourcePath;
    bool m_hasSelectedResource;
    CResourceViewThumbnailProvider* m_resourceThumbs;
    CAssetCapture* m_capture;
    CWorkbenchHandoff* m_handoff;                   /**< asks to import or reprocess what a mode is to get and is not ready */
    TWorkbenchChangeSetPtr m_changeSet;
    UInt64 m_changeRefreshTick;                     /**< when the requests on the working copies were last updated */
    CWorkbenchChangesController* m_changes;
    CChangesPanelForm* m_changesPanel;
    CPublishRevisionForm* m_publishForm;
    CAssetHistoryForm* m_historyForm;
    GUI::CWidget* m_assetDetails;                   /**< the tabs Details and History */
    CORE::CString::StringMap m_storeOriginals;      /**< converted files shown in the place of their originals, by normalised VFS path */
    CORE::CString m_openedRevisionShown;            /**< the shown path NoteOpenedRevision() was told for, empty without a note */
    CORE::CString m_historySubject;                 /**< the mode and the asset the History tab was last given */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */
