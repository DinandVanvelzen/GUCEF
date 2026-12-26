/*
 *  AssetWorkbenchLib: the Photobooth mode of the workbench: frame an asset, light it and take its pictures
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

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
 *  The Photobooth mode: produce pictures of an asset.
 *
 *  Centre: the shared 3D view as the photo frame (the photobooth of the shell, CPhotoboothMode, puts the stage in the state of the
 *  photo while the mode is shown) with the shots of this session for the asset below it (a strip that folds; it opens after the
 *  first shot). Right: the panel of the photobooth (CPhotoboothForm) with the output folder and Take picture docked at its bottom.
 *  Left: the queue, when several assets were sent here (a multi-selection of the Catalog): Prev and Next (Page Up, Page Down) and
 *  Take all, which takes the picture of every asset of the queue in turn with the same settings; the queue folds into a strip when
 *  it has one asset or none.
 *
 *  The mode holds the photobooth: switching the photobooth on (Ctrl+F12, F12, the toolbar, the console, the command line) shows
 *  this mode, switching it off (Ctrl+F12 again) goes back to the mode before it. Entering the mode switches the photobooth on,
 *  leaving it switches it off.
 *
 *  Camera: the Photobooth has its own camera. Its framing is part of the shot: it is
 *  kept per asset (the last framings, also in the settings) and comes back whenever that asset is shown here again; an asset it
 *  has not framed starts from the camera it came with.
 *
 *  Widgets (below the root "photobooth.Root"): photobooth.Split (the queue | the rest), photobooth.Queue (foldable, left),
 *  photobooth.Inner (the centre | the right panel), photobooth.CentreSplit (the view | the shots), photobooth.ViewHost,
 *  photobooth.Shots (foldable, bottom), photobooth.Right (foldable, right) with photobooth.PanelHost.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "photobooth" */

    /** The actions of the mode (its keys, its menu, the console command photo queue) */
    static const CORE::CString ActionTake;          /**< "photobooth.take" */
    static const CORE::CString ActionTakeAll;       /**< "photobooth.takeall" */
    static const CORE::CString ActionNext;          /**< "photobooth.next" (Page Down) */
    static const CORE::CString ActionPrevious;      /**< "photobooth.prev" (Page Up) */
    static const CORE::CString ActionFrame;         /**< "photobooth.frame" */
    static const CORE::CString ActionOpenFolder;    /**< "photobooth.folder" */
    static const CORE::CString ActionBack;          /**< "photobooth.back": the mode before it (Ctrl+F12) */

    /** The id of the toggle set of the 3D view */
    static const CORE::CString ToggleSet;           /**< "photobooth" */

    enum EDefaults
    {
        MaxShots = 12           ,   /**< the shots the strip shows (the newest) */
        MaxFramings = 64        ,   /**< the assets whose framing is kept */
        ThumbnailSize = 96      ,   /**< the longest side of a thumbnail of a shot */
        QueueWidth = 240        ,
        ShotsHeight = 132
    };

    /** A picture taken in this session */
    class SShot
    {
        public:

        CORE::CString assetPath;    /**< the VFS path of the asset it is of */
        CORE::CString filePath;     /**< the main file on the disk */
        CORE::CString fileName;
        UInt32 width;
        UInt32 height;
        UInt64 bytes;               /**< all files of the shot */
        IMAGE::TPixelMapPtr thumbnail;

        SShot( void );
    };
    typedef GUCEF::vector< SShot > TShotVector;

    /** Whether Photobooth takes pictures of an asset of the kind: models, scenes, materials and effects */
    static bool IsPhotoKind( EAssetKind kind );

    explicit CPhotoboothWorkspace( CWorkbenchShell& shell );

    virtual ~CPhotoboothWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    /** The right panel per resolution class (compact 340, standard 400, wide 440 pixels), the queue and the shots folded */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    /** Switches the photobooth off: a photo that still renders is cancelled, Take all stops */
    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetMenuTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The framings per asset (the newest MaxFramings) */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Back to the mode before this one (the Catalog when there was none); false when that switch cannot happen now */
    bool GoBack( void );

    /** Every pulse of the application: Take all goes on */
    void Update( void );

    /*
     *  The queue
     */

    /** The assets to photograph one after the other (VFS paths; those Photobooth does not take are left out); the first is the current one */
    void SetQueue( const CORE::CString::StringVector& paths );

    const CORE::CString::StringVector& GetQueue( void ) const;

    /** The index of the asset of the queue that is shown, -1 when the asset shown is not in the queue */
    Int32 GetQueueIndex( void ) const;

    /** Opens the asset of the queue at the index; false when there is none or it cannot be opened */
    bool GoToQueueIndex( UInt32 index );

    bool Next( void );

    bool Previous( void );

    /** Takes the picture of every asset of the queue in turn with the settings of the panel; false when nothing can start */
    bool TakeAll( void );

    bool IsTakingAll( void ) const;

    /** Stops Take all after the photo that is being taken */
    void CancelTakeAll( void );

    /** The pictures Take all wrote and those that failed in its last run */
    UInt32 GetTakeAllWritten( void ) const;
    UInt32 GetTakeAllFailed( void ) const;

    /*
     *  The shots and the framing
     */

    /** The pictures of this session, oldest first (all assets) */
    const TShotVector& GetShots( void ) const;

    /** How many of the shots are of the asset shown (those the strip shows) */
    UInt32 GetShownShotCount( void ) const;

    /** Whether a framing is kept for the asset */
    bool HasFraming( const CORE::CString& assetPath ) const;

    /** Keeps the camera as it is now as the framing of the asset shown */
    void KeepFraming( void );

    /*
     *  The widgets, for the tests and the lint
     */

    GUI::CWidget* GetViewHost( void ) const;
    GUI::CFoldablePanel* GetQueuePanel( void ) const;
    GUI::CFoldablePanel* GetShotsPanel( void ) const;
    GUI::CFoldablePanel* GetRightPanel( void ) const;
    GUI::CWidget* GetEmptyState( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPhotoboothWorkspace > TEventCallback;

    struct SFraming
    {
        CORE::CString assetPath;
        COrbitController::SCameraState state;
    };
    typedef GUCEF::vector< SFraming > TFramingVector;

    enum ETakeAllPhase
    {
        TAKEALL_IDLE = 0    ,
        TAKEALL_OPENING     ,   /**< the asset of the queue is being opened */
        TAKEALL_SETTLING    ,   /**< it is shown: a few frames for the scene of the photo */
        TAKEALL_SHOOTING        /**< its photo is being taken */
    };

    void UpdateQueue( void );
    void UpdateShots( void );
    void UpdateEmptyState( void );
    bool RestoreFraming( void );
    void NoteFramedAsset( void );
    void AddShot( void );
    void StepTakeAll( bool failed );
    void EndTakeAll( const CORE::CString& reason );
    void BindQueueKeys( void );
    Int32 FindFraming( const CORE::CString& assetPath ) const;

    void OnAssetChanging( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLoadStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPhotoTaken( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnQueueClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnShotClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CPhotoboothWorkspace( void );
    CPhotoboothWorkspace( const CPhotoboothWorkspace& src );
    CPhotoboothWorkspace& operator=( const CPhotoboothWorkspace& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CSplitter* m_split;
    GUI::CFoldablePanel* m_queuePanel;
    GUI::CSplitter* m_inner;
    GUI::CSplitter* m_centreSplit;
    GUI::CWidget* m_viewHost;
    GUI::CWidget* m_emptyState;
    GUI::CFoldablePanel* m_shotsPanel;
    GUI::CWidget* m_shotsLabel;
    GUI::CWidget* m_shotTiles[ MaxShots ];
    GUI::CWidget* m_shotImages[ MaxShots ];
    GUI::CWidget* m_shotNames[ MaxShots ];
    GUI::CFoldablePanel* m_right;
    GUI::CWidget* m_panelHost;
    GUI::CWidget* m_queueLabel;
    GUI::CWidget* m_queueList;
    GUI::CWidget* m_previousButton;
    GUI::CWidget* m_nextButton;
    GUI::CWidget* m_takeAllButton;
    GUI::CWidget* m_borrowedPanel;          /**< the host of the panel of the photobooth, below the shell's right panel otherwise */
    GUI::CWidget* m_borrowedPanelHome;
    CORE::CString m_previousId;
    CORE::CString m_framedPath;             /**< the asset the camera frames now, empty while another is being opened */
    CORE::CString::StringVector m_queue;
    TShotVector m_shots;
    UInt32 m_shotTileAsset[ MaxShots ];     /**< the index in m_shots each tile shows */
    TFramingVector m_framings;
    ETakeAllPhase m_takeAllPhase;
    Int32 m_takeAllIndex;
    UInt32 m_takeAllActivity;
    UInt32 m_takeAllFrames;
    UInt32 m_takeAllWritten;
    UInt32 m_takeAllFailed;
    bool m_active;
    bool m_hadFirstShot;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H ? */
