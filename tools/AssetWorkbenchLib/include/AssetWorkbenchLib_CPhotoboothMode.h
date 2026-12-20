/*
 *  AssetWorkbenchLib: the photobooth mode of the workbench window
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H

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

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H
#include "AssetWorkbenchLib_CPhotoboothForm.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#include "AssetWorkbenchLib_CPhotoboothJob.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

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
 *  The photobooth of the workbench window. While it is on the right side of the window shows the panel of the photobooth
 *  (CPhotoboothForm) in the place of the inspector, the 3D view is a single view in the frame of the photo with the background
 *  of the photo behind the model, and the camera follows the projection of the photo; the camera controls of the view work as
 *  always. Switching it off gives the view back as it was. TakePicture() takes the photo of what is framed (CPhotoboothJob).
 *  An animated photo is seen from the angles of the view, from where the whole motion is in the picture; the view shows its frames
 *  as they are rendered.
 *
 *  The settings are those of the preferences (CWorkbenchPreferences::photobooth): every change is applied at once and the
 *  preferences are told to be kept when the changes have come to rest, when the mode ends and when the workbench closes.
 *  The shell owns the mode and tells it what happens to the scene.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothMode : public CORE::CObservingNotifier
{
    public:

    static const UInt32 OtherTargetTileSize = 256;      /**< the tile size of the hidden capture of another target than the one of the window */
    static const UInt32 SettingsQuietTimeMs = 1000;     /**< changes of the settings are kept after this long without one */

    explicit CPhotoboothMode( CWorkbenchShell& shell );

    virtual ~CPhotoboothMode() GUCEF_VIRTUAL_OVERRIDE;

    /** Builds the panel in 'host' (not shown yet); 'window' draws the frames of the photos (NULL: the Root of the backend alone), 'backend' is the one of the window */
    bool Initialize( GUI::CGUIContext& context, GUI::CWidget* host, GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend );

    /** Switches the mode off (a photo that is being written completes) and lets the panel go */
    void Shutdown( void );

    void SetLimits( const CPhotoboothLimits& limits );

    const CPhotoboothLimits& GetLimits( void ) const;

    bool IsOn( void ) const;

    bool SetOn( bool on );

    /**
     *  The action "Take picture": while the mode is off it is only switched on, so that no view is photographed that was not
     *  framed. Otherwise the picture of the settings is taken. True when a photo was started
     */
    bool TakePicture( void );

    /**
     *  Switches the mode on and takes a photo of these settings (a one-off: they are not kept) of the view as it is framed. When the
     *  settings name a cook target other than the one of the window, the photo is taken at once on a hidden window of the backend
     *  of that target in the same process (the path of the command line photobooth), with the camera of the view; the live view stays
     *  on the target of the window. A target that is not loaded or cannot capture is reported as the reason
     */
    bool TakePicture( const CPhotoboothSettings& shot );

    /** The settings as they are now, with the camera of the view and the limits of the configuration */
    CPhotoboothSettings GetSettings( void ) const;

    /**
     *  Takes settings as the settings of the photobooth (an import) and switches the mode on; false with the reason. A light rig
     *  that comes inline is kept under its name, or under "<name> (imported)" when a rig of that name has other lights
     */
    bool SetSettings( const CPhotoboothSettings& settings, CORE::CString& problem );

    /** The folder of the disk the photos go to: of the settings, else the default folder; false when there is none */
    bool GetOutputFolder( CORE::CString& folder ) const;

    /** Makes the output folder when it is not there and shows it in the file manager; false with the reason in the status */
    bool OpenOutputFolder( void );

    /** Shows the main file of the last photo in the file manager */
    bool ShowLastResult( void );

    /** What the panel says below Take picture */
    const CORE::CString& GetStatus( void ) const;

    CPhotoboothForm* GetForm( void ) const;

    CPhotoboothJob* GetJob( void ) const;

    /** Every pulse of the application, outside of frames: the photo that runs */
    void Update( void );

    /** At the start of a frame, before the stage is drawn */
    void OnFrame( void );

    /** The views are about to take away what they show: a photo that renders is cancelled */
    void OnSceneUnloading( void );

    /** The user changes what is in the scene: a photo that renders is cancelled, as its tiles have to see one scene */
    void OnSceneChanging( void );

    /** Another light rig was chosen */
    void OnLightRigApplied( void );

    /** The preferences were replaced or loaded */
    void OnPreferencesReplaced( void );

    /** Tells at once that changed settings are to be kept */
    void StorePreferences( void );

    private:

    typedef CORE::CTEventHandlerFunctor< CPhotoboothMode > TEventCallback;

    enum EDialog
    {
        DIALOG_NONE = 0     ,
        DIALOG_SAVE_RIG     ,
        DIALOG_RENAME_RIG   ,
        DIALOG_DELETE_RIG
    };

    void Enter( void );
    void Leave( void );
    void ApplyScene( void );
    void ApplyBackground( void );
    void ShowRigs( void );
    void SetStatus( const CORE::CString& text );
    void NoteSettingsChanged( void );
    void CancelPhoto( const CORE::CString& reason );
    void GiveRigBack( void );
    bool CanPhotograph( CORE::CString& problem ) const;
    bool IsOtherTarget( const CPhotoboothSettings& settings ) const;
    bool TakePictureOnOtherTarget( const CPhotoboothSettings& settings );
    /** The cook targets besides that of the window whose backend can draw captures now */
    void GetOtherTargets( CORE::CString::StringVector& targets ) const;
    bool PhotographOnOtherTarget( const CPhotoboothSettings& settings, CPhotoboothResult& result );
    void ShowResult( const CPhotoboothResult& result, bool cancelled );
    void AskRig( EDialog dialog, const CORE::CString& title, const CORE::CString& text, const CORE::CString* input );

    void OnSettingsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFormRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPhotoTaken( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CPhotoboothMode( const CPhotoboothMode& src );
    CPhotoboothMode& operator=( const CPhotoboothMode& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CWidget* m_host;
    CPhotoboothForm* m_form;
    CPhotoboothJob* m_job;
    GUI::CMessageBoxForm* m_dialog;
    EDialog m_dialogPurpose;
    CORE::CString m_dialogRig;              /**< the rig the dialog is about */
    CPhotoboothLimits m_limits;
    CORE::CString m_status;
    CORE::CString m_lastResultPath;
    CORE::CString m_backgroundPath;         /**< of the picture the preview shows */
    CPhotoBackgroundCompositor::EImageFit m_backgroundFit;
    Float32 m_savedBackground[ 4 ];
    CWorkbenchViewLayout::EProjection m_savedProjection;
    Float32 m_savedFieldOfView;
    UInt64 m_changedTick;
    bool m_on;
    bool m_sceneDirty;                      /**< the scene has to be brought into the state of the settings */
    bool m_rigBorrowed;                     /**< the stage shows the rig of a one-off photo */
    bool m_newScene;                        /**< another asset: its field of view is the one to give back */
    CStageLightRig m_rigBefore;             /**< the rig of the view while the stage shows a borrowed one */
    bool m_wasRendering;
    bool m_settingsChanged;                 /**< not told to be kept yet */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */
