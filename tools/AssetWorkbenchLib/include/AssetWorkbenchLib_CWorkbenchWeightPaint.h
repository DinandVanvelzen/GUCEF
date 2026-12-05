/*
 *  AssetWorkbenchLib: weight painting of the workbench: the panel, the test strip, the legend and the glTF export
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#define ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H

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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#include "gucefGUI_CFileSystemDialogForm.h"
#define GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#endif /* GUCEF_GUI_CFILESYSTEMDIALOGFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H
#include "AssetWorkbenchLib_CWeightLegendForm.h"
#define ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H
#include "AssetWorkbenchLib_CWeightPaintSettingsForm.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H
#include "AssetWorkbenchLib_CRigTestStripForm.h"
#define ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H
#endif /* ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H
#include "AssetWorkbenchLib_CWeightPaintTool.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H ? */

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

class CWorkbenchShell;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the workbench adds around the weight paint tool: entering and leaving painting (the Skeleton
 *  choice Paint, Rig, Paint weights, the "rig paint" command; a rig edit session is started when none runs), the panel with the
 *  brush and the test strip over the 3D view at the right, the colour legend of the views of skin weights at the bottom left,
 *  and "Export rigged glTF": a conversion of the model with the rig edits into a folder the user chooses. The shell owns it,
 *  calls Update() every frame and Shutdown() before the stage goes. Use it on the thread of the interface.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchWeightPaint : public CORE::CObservingNotifier
{
    public:

    explicit CWorkbenchWeightPaint( CWorkbenchShell& shell );
    virtual ~CWorkbenchWeightPaint() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the panels over the 3D view ('viewportHost'); 'cacheFolder' is the cache of the workbench, where exports convert */
    bool Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder );

    /** Takes the panels and the brush away: before the stage and the context go */
    void Shutdown( void );

    CWeightPaintTool& GetTool( void );

    /**
     *  Starts weight painting on the model that is shown; a joint edit (Bind) starts first when none runs, and painting when it
     *  has read the rig. False with the reason in the report
     */
    bool Start( void );

    /** Ends painting (the joint edit goes on) */
    void Stop( void );

    /** Painting is on, prepares or waits for the joint edit */
    bool IsOn( void ) const;
    /** Something a script waits for: the joint edit or the preparation before painting, or an export that waits */
    bool IsBusy( void ) const;

    /**
     *  Exports the model with its rig edits as a rigged glTF into a folder of this computer (made when needed); a joint edit starts
     *  first when none runs. False with the reason in the report; the report says when it is done
     */
    bool ExportRiggedGltf( const CORE::CString& folder );
    /** Asks for the folder of ExportRiggedGltf() */
    bool ShowExportDialog( void );
    GUI::CFileSystemDialogForm* GetExportDialog( void ) const;
    /** The folder of the last export that was started */
    const CORE::CString& GetExportFolder( void ) const;

    /** The heat map of the bone weights on or off */
    bool ToggleHeatMap( void );

    /** The line the banner of the 3D view says while painting; empty otherwise */
    CORE::CString GetBannerText( void ) const;

    /** Per frame, before the model view updates and the stage renders; 'top' is the room the tool bar of the view takes */
    void Update( Int32 top );

    CWeightPaintSettingsForm* GetSettingsForm( void ) const;
    CRigTestStripForm* GetTestForm( void ) const;
    CWeightLegendForm* GetLegend( void ) const;
    bool IsPanelShown( void ) const;
    bool IsLegendShown( void ) const;

    /**
     *  The hosts of the paint panel (the brush settings with the deform test strip) and of the legend, over the 3D view; a mode may
     *  dock them in a panel of its own (the paint panel is then not placed below the tool bar of the view). NULL before Build()
     */
    GUI::CWidget* GetPanelHost( void ) const;
    GUI::CWidget* GetLegendHost( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchWeightPaint > TEventCallback;

    void OnToolEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnExportFolderChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void StartPending( void );
    void StartPendingExport( void );
    bool StartExportNow( const CORE::CString& folder );
    void ReleaseExportMount( void );
    /** The joint pick of the view as it was before painting */
    void RestorePick( void );
    void ShowPanel( void );
    void ShowLegend( void );
    void Report( bool ok, const CORE::CString& message, const CORE::CString& details );

    CWorkbenchWeightPaint( const CWorkbenchWeightPaint& src );
    CWorkbenchWeightPaint& operator=( const CWorkbenchWeightPaint& src );

    private:

    CWorkbenchShell& m_shell;
    CWeightPaintTool m_tool;
    GUI::CGUIContext* m_context;
    GUI::CWidget* m_panelHost;
    GUI::CWidget* m_legendHost;
    GUI::CWidget* m_homeHost;               /**< where the hosts were made: the host of the 3D view */
    CWeightPaintSettingsForm* m_settingsForm;
    CRigTestStripForm* m_testForm;
    CWeightLegendForm* m_legend;
    GUI::CFileSystemDialogForm* m_exportDialog;
    CORE::CString m_cacheFolder;
    CORE::CString m_exportFolder;
    CORE::CString m_pendingExport;
    CORE::CString m_exportMount;            /**< the name of the archive mounted for the export that runs */
    CORE::CString::StringVector m_legendBones;
    Int32 m_legendMode;
    Int32 m_panelTop;
    Int32 m_legendWidth;
    UInt32 m_exportSerial;
    bool m_pending;
    bool m_wasOn;
    bool m_pickBefore;
    bool m_panelDirty;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H ? */
