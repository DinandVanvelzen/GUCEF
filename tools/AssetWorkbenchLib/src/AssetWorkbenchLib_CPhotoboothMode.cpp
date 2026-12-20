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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H ? */

#include "AssetWorkbenchLib_CPhotoboothMode.h"

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#include "AssetWorkbenchLib_CPhotoboothWorkspace.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoboothMode::SettingsQuietTimeMs;
const UInt32 CPhotoboothMode::OtherTargetTileSize;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsAbsoluteDiskPath( const CORE::CString& path )
{
    const char* text = path.C_String();
    return '/' == text[ 0 ] || ( '\0' != text[ 0 ] && ':' == text[ 1 ] );
}

UInt64
NowInMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothMode::CPhotoboothMode( CWorkbenchShell& shell )
    : CORE::CObservingNotifier()
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_form( GUCEF_NULL )
    , m_job( GUCEF_NULL )
    , m_dialog( GUCEF_NULL )
    , m_dialogPurpose( DIALOG_NONE )
    , m_dialogRig()
    , m_limits()
    , m_status()
    , m_lastResultPath()
    , m_backgroundPath()
    , m_backgroundFit( CPhotoBackgroundCompositor::IMAGEFIT_FILL )
    , m_savedProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE )
    , m_savedFieldOfView( 45.0f )
    , m_changedTick( 0 )
    , m_on( false )
    , m_sceneDirty( false )
    , m_rigBorrowed( false )
    , m_newScene( false )
    , m_rigBefore()
    , m_wasRendering( false )
    , m_settingsChanged( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_savedBackground[ i ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CPhotoboothMode::~CPhotoboothMode()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::Initialize( GUI::CGUIContext& context, GUI::CWidget* host, GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend )
{GUCEF_TRACE;

    Shutdown();
    if ( GUCEF_NULL == host )
        return false;
    m_context = &context;
    m_host = host;
    m_form = GUCEF_NEW CPhotoboothForm( &context );
    if ( !m_form->Build( host ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothMode: The panel of the photobooth cannot be built" );
        GUCEF_DELETE m_form;
        m_form = GUCEF_NULL;
        return false;
    }
    host->SetVisibility( false );
    CORE::CString folder;
    if ( CPhotoOutputWriter::GetDefaultFolder( folder ) )
        m_form->SetDefaultOutputFolder( folder );
    TEventCallback changedCallback( this, &CPhotoboothMode::OnSettingsChanged );
    SubscribeTo( m_form, CPhotoboothForm::SettingsChangedEvent, changedCallback );
    TEventCallback requestCallback( this, &CPhotoboothMode::OnFormRequest );
    SubscribeTo( m_form, CPhotoboothForm::FrameRequestedEvent, requestCallback );
    SubscribeTo( m_form, CPhotoboothForm::TakePictureRequestedEvent, requestCallback );
    SubscribeTo( m_form, CPhotoboothForm::CancelRequestedEvent, requestCallback );
    SubscribeTo( m_form, CPhotoboothForm::OpenFolderRequestedEvent, requestCallback );
    SubscribeTo( m_form, CPhotoboothForm::ResultActivatedEvent, requestCallback );
    GUI::CLightRigForm* rigs = m_form->GetLightRigForm();
    if ( GUCEF_NULL != rigs )
    {
        rigs->SetMaxLights( CStageLightRig::MaxLights );
        TEventCallback rigCallback( this, &CPhotoboothMode::OnRigEvent );
        SubscribeTo( rigs, GUI::CLightRigForm::RigEditedEvent, rigCallback );
        SubscribeTo( rigs, GUI::CLightRigForm::RigSelectedEvent, rigCallback );
        SubscribeTo( rigs, GUI::CLightRigForm::RigSaveRequestedEvent, rigCallback );
        SubscribeTo( rigs, GUI::CLightRigForm::RigRenameRequestedEvent, rigCallback );
        SubscribeTo( rigs, GUI::CLightRigForm::RigDeleteRequestedEvent, rigCallback );
        SubscribeTo( rigs, GUI::CLightRigForm::RigResetRequestedEvent, rigCallback );
    }
    m_job = GUCEF_NEW CPhotoboothJob( m_shell.GetStage(), window, backend, &m_shell.GetActivityService() );
    m_job->SetJobRegistry( &m_shell.GetJobRegistry() );
    m_job->SetModelView( &m_shell.GetModelView() );
    m_limits.ApplyTo( *m_job );
    TEventCallback takenCallback( this, &CPhotoboothMode::OnPhotoTaken );
    SubscribeTo( m_job, CPhotoboothJob::PhotoTakenEvent, takenCallback );
    SetStatus( "Frame the model in the view, set the background and the lights, then press Take picture (F12)." );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::Shutdown( void )
{GUCEF_TRACE;

    if ( m_on )
        Leave();
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_job;
    m_job = GUCEF_NULL;
    GUCEF_DELETE m_dialog;
    m_dialog = GUCEF_NULL;
    GUCEF_DELETE m_form;
    m_form = GUCEF_NULL;
    m_host = GUCEF_NULL;
    m_context = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::SetLimits( const CPhotoboothLimits& limits )
{GUCEF_TRACE;

    m_limits = limits;
    if ( GUCEF_NULL != m_job )
        m_limits.ApplyTo( *m_job );
    if ( m_on && GUCEF_NULL != m_form )
        m_form->SetSettings( GetSettings() );
}

/*-------------------------------------------------------------------------*/

const CPhotoboothLimits& CPhotoboothMode::GetLimits( void ) const { return m_limits; }
bool CPhotoboothMode::IsOn( void ) const { return m_on; }
CPhotoboothForm* CPhotoboothMode::GetForm( void ) const { return m_form; }
CPhotoboothJob* CPhotoboothMode::GetJob( void ) const { return m_job; }
const CORE::CString& CPhotoboothMode::GetStatus( void ) const { return m_status; }

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::SetStatus( const CORE::CString& text )
{GUCEF_TRACE;

    m_status = text;
    if ( GUCEF_NULL != m_form )
        m_form->SetStatus( text );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::SetOn( bool on )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_form )
        return false;
    if ( on == m_on )
        return true;
    // the Photobooth mode holds the photobooth: on shows the mode (which switches it on), off goes back to the mode before it
    // (which switches it off). Without the modes (a window without the frame) it is switched here
    CPhotoboothWorkspace* workspace = m_shell.GetPhotoboothWorkspace();
    if ( GUCEF_NULL != workspace && GUCEF_NULL != workspace->GetManager() && on != workspace->IsActive() )
    {
        if ( on )
            workspace->GetManager()->SwitchTo( CPhotoboothWorkspace::WorkspaceId );
        else
            workspace->GoBack();
        return on == m_on;
    }
    if ( on )
        Enter();
    else
        Leave();
    return true;
}

/*-------------------------------------------------------------------------*/

CPhotoboothSettings
CPhotoboothMode::GetSettings( void ) const
{GUCEF_TRACE;

    CPhotoboothSettings settings( m_shell.GetPreferences().photobooth );
    m_limits.ApplyTo( settings );
    if ( m_shell.IsInitialized() )
    {
        settings.lightRigName = m_shell.GetStage().GetLightRig().name;
        settings.hasInlineLightRig = false;
        if ( m_on )
            CPhotoboothSceneSetup::StoreCamera( m_shell.GetController(), settings );
    }
    return settings;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::Enter( void )
{GUCEF_TRACE;

    m_on = true;
    m_newScene = false;
    m_shell.ShowPhotoboothView();
    CIWorkbenchStage& stage = m_shell.GetStage();
    stage.GetBackgroundColour( m_savedBackground[ 0 ], m_savedBackground[ 1 ], m_savedBackground[ 2 ], m_savedBackground[ 3 ] );
    m_savedProjection = stage.GetMainProjection();
    m_savedFieldOfView = m_shell.GetController().GetFieldOfView();
    m_shell.ShowPhotoboothPanel( true );

    // the camera of the view stays as the user left it: the settings take its field of view and the rig that lights it
    CPhotoboothSettings& kept = m_shell.GetPreferences().photobooth;
    m_limits.ApplyTo( kept );
    kept.lightRigName = stage.GetLightRig().name;
    kept.hasInlineLightRig = false;
    kept.cameraFieldOfView = m_savedFieldOfView;
    CORE::CString::StringVector targets;
    GetOtherTargets( targets );
    m_form->SetCookTargets( targets );
    m_form->SetSettings( kept );
    m_sceneDirty = true;
    ApplyScene();
    ShowRigs();
    m_shell.ShowPhotoboothToggle( true );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::Leave( void )
{GUCEF_TRACE;

    // a photo that still renders needs the scene of the photobooth; one that is being written completes without it
    if ( GUCEF_NULL != m_job && m_job->IsRendering() )
        CancelPhoto( "The photobooth was switched off" );
    GiveRigBack();
    m_on = false;
    CIWorkbenchStage& stage = m_shell.GetStage();
    if ( stage.IsInitialized() )
    {
        stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), m_backgroundFit );
        stage.SetBackgroundOutputSize( 0, 0 );
        stage.SetBackgroundColour( m_savedBackground[ 0 ], m_savedBackground[ 1 ], m_savedBackground[ 2 ], m_savedBackground[ 3 ] );
        stage.SetMainProjection( m_savedProjection, 0.0f );
        stage.SetViewFrameAspect( 0.0f );
        stage.ResetContentTransform();
        m_shell.GetController().SetFieldOfView( m_savedFieldOfView );
        m_shell.RestoreViewAfterPhotobooth();
    }
    m_backgroundPath.Clear();
    m_shell.ShowPhotoboothPanel( false );
    m_shell.ShowPhotoboothToggle( false );
    m_settingsChanged = true;
    StorePreferences();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::ApplyBackground( void )
{GUCEF_TRACE;

    const CPhotoboothSettings& settings = m_shell.GetPreferences().photobooth;
    CIWorkbenchStage& stage = m_shell.GetStage();
    const bool image = CPhotoboothSettings::BACKGROUNDMODE_IMAGE == settings.backgroundMode;
    stage.SetBackgroundOutputSize( settings.width, settings.height );
    stage.SetBackgroundColour( settings.backgroundColour[ 0 ], settings.backgroundColour[ 1 ], settings.backgroundColour[ 2 ], !image && settings.transparent ? 0.0f : 1.0f );
    if ( !image || settings.backgroundImage.IsNULLOrEmpty() )
    {
        if ( stage.HasBackgroundImage() )
            stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), settings.imageFit );
        m_backgroundPath.Clear();
        return;
    }
    if ( settings.backgroundImage == m_backgroundPath && settings.imageFit == m_backgroundFit && stage.HasBackgroundImage() )
        return;
    // a path that is still being typed names no file yet
    CORE::CString vfsPath, problem;
    if ( !CWorkbenchImageReader::ResolveVfsPath( settings.backgroundImage, vfsPath ) && !CORE::FileExists( CAssetMounter::NormalizeDiskPath( settings.backgroundImage ) ) )
    {
        stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), settings.imageFit );
        m_backgroundPath.Clear();
        SetStatus( "There is no picture " + settings.backgroundImage );
        return;
    }
    IMAGE::TPixelMapPtr pixels;
    if ( !CWorkbenchImageReader::ReadPixelMapOfPath( settings.backgroundImage, pixels, problem ) || !stage.SetBackgroundImage( pixels, settings.imageFit ) )
    {
        stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), settings.imageFit );
        m_backgroundPath.Clear();
        SetStatus( "The picture " + settings.backgroundImage + " cannot be shown: " + problem );
        return;
    }
    m_backgroundPath = settings.backgroundImage;
    m_backgroundFit = settings.imageFit;
    SetStatus( "The background picture is shown in the view." );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::ApplyScene( void )
{GUCEF_TRACE;

    CIWorkbenchStage& stage = m_shell.GetStage();
    if ( !m_on || !stage.IsInitialized() )
        return;
    const CPhotoboothSettings& settings = m_shell.GetPreferences().photobooth;
    COrbitController& controller = m_shell.GetController();
    if ( stage.GetViewCount() > 1 )
        stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() );
    const Float32 aspect = (Float32) settings.width / (Float32) ( settings.height > 0 ? settings.height : 1 );
    stage.SetViewFrameAspect( aspect );
    controller.SetAspectRatio( aspect );
    controller.SetFieldOfView( settings.cameraFieldOfView );
    stage.SetMainProjection( settings.projection, 0.0f );
    if ( !m_shell.IsOpening() )
        CPhotoboothSceneSetup::ApplyModelTransform( settings, stage, controller );
    ApplyBackground();
    stage.ApplyController( controller );
    stage.MarkDirty();
    m_sceneDirty = m_shell.IsOpening();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::ShowRigs( void )
{GUCEF_TRACE;

    GUI::CLightRigForm* form = GUCEF_NULL != m_form ? m_form->GetLightRigForm() : GUCEF_NULL;
    if ( GUCEF_NULL == form )
        return;
    CORE::CString::StringVector names;
    m_shell.GetPreferences().GetLightRigNames( names );
    form->SetRigNames( names );
    const CStageLightRig& rig = m_shell.GetStage().GetLightRig();
    CORE::CDataNode node;
    if ( rig.SaveConfig( node ) )
        form->SetRig( node );
    form->SetRigHasBuiltInOrigin( CStageLightRig::FindSeededRig( rig.name ) >= 0 );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::NoteSettingsChanged( void )
{GUCEF_TRACE;

    m_settingsChanged = true;
    m_changedTick = NowInMs();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::StorePreferences( void )
{GUCEF_TRACE;

    if ( !m_settingsChanged )
        return;
    m_settingsChanged = false;
    m_shell.NotePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnSettingsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableUInt32* data = static_cast< const CORE::TCloneableUInt32* >( eventData );
    if ( GUCEF_NULL == data || !m_on )
        return;
    const UInt32 changes = data->GetData();
    CPhotoboothSettings& kept = m_shell.GetPreferences().photobooth;
    const CORE::CString rig = kept.lightRigName;
    kept = m_form->GetSettings();
    kept.lightRigName = rig;
    kept.hasInlineLightRig = false;
    NoteSettingsChanged();
    COrbitController& controller = m_shell.GetController();
    if ( 0 != ( changes & CPhotoboothForm::CHANGE_ORTHOHEIGHT ) )
        controller.SetDistance( CPhotoboothSceneSetup::GetDistanceForOrthoHeight( controller, m_form->GetOrthoHeight() ) );
    if ( 0 != ( changes & ( CPhotoboothForm::CHANGE_BACKGROUND | CPhotoboothForm::CHANGE_PROJECTION | CPhotoboothForm::CHANGE_FIELDOFVIEW |
                            CPhotoboothForm::CHANGE_MODEL | CPhotoboothForm::CHANGE_SIZE ) ) )
        ApplyScene();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnFormRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CPhotoboothForm::TakePictureRequestedEvent == eventId )
        TakePicture();
    else
    if ( CPhotoboothForm::CancelRequestedEvent == eventId )
    {
        if ( GUCEF_NULL != m_job && m_job->IsBusy() && !m_job->Cancel() )
            SetStatus( "The files are being written already: the photo completes." );
    }
    else
    if ( CPhotoboothForm::OpenFolderRequestedEvent == eventId )
        OpenOutputFolder();
    else
    if ( CPhotoboothForm::ResultActivatedEvent == eventId )
        ShowLastResult();
    else
    if ( CPhotoboothForm::FrameRequestedEvent == eventId )
    {
        m_shell.GetController().Frame();
        m_shell.GetStage().MarkDirty();
    }
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::CanPhotograph( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( m_shell.IsOpening() )
    {
        problem = "The asset is still being opened.";
        return false;
    }
    const EAssetKind kind = m_shell.GetShownKind();
    const bool picture = ASSETKIND_IMAGE == kind || ASSETKIND_TEXTURE == kind;
    if ( picture || ( m_shell.GetShownPath().IsNULLOrEmpty() && !m_shell.HasPackPresentation() ) )
    {
        problem = "There is nothing in the 3D view: open a model first.";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::TakePicture( void )
{GUCEF_TRACE;

    if ( !m_on )
    {
        // no surprise shot of a view that is not framed
        if ( SetOn( true ) )
            SetStatus( "The photobooth is on: frame the model, then press Take picture (F12)." );
        return false;
    }
    return TakePicture( GetSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::TakePicture( const CPhotoboothSettings& shot )
{GUCEF_TRACE;

    if ( !SetOn( true ) )
        return false;
    if ( m_job->IsBusy() )
    {
        SetStatus( "A photo is being taken already." );
        return false;
    }
    CORE::CString problem;
    if ( !CanPhotograph( problem ) )
    {
        SetStatus( "No picture: " + problem );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothMode: No picture: " << problem );
        return false;
    }
    if ( m_sceneDirty )
        ApplyScene();
    CIWorkbenchStage& stage = m_shell.GetStage();
    COrbitController& controller = m_shell.GetController();
    CPhotoboothSettings settings( shot );
    m_limits.ApplyTo( settings );
    if ( IsOtherTarget( settings ) )
        return TakePictureOnOtherTarget( settings );
    if ( settings.hasInlineLightRig || !( settings.lightRigName == stage.GetLightRig().name ) )
    {
        CStageLightRig rig;
        if ( !CPhotoboothSceneSetup::ResolveLightRig( settings, &m_shell.GetPreferences(), rig, problem ) )
        {
            SetStatus( "No picture: " + problem );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothMode: No picture: " << problem );
            return false;
        }
        m_rigBefore = stage.GetLightRig();
        stage.SetLightRig( rig );
        m_rigBorrowed = true;
    }
    // the shot records the camera it was taken with, and the settings of the photobooth keep it
    CPhotoboothSceneSetup::StoreCamera( controller, settings );
    if ( settings.motion.IsAnimated() )
        settings.cameraFrame = CPhotoboothSettings::CAMERAFRAME_AUTO;       // seen from the angles of the view, from where the whole motion is in the picture
    settings.lightRigName = stage.GetLightRig().name;
    settings.hasInlineLightRig = false;
    CPhotoboothSceneSetup::StoreCamera( controller, m_shell.GetPreferences().photobooth );
    NoteSettingsChanged();
    m_shell.UpdateModelForCamera();

    const CORE::CString model = m_shell.GetShownPath().IsNULLOrEmpty() ? m_shell.GetPackRoot() : m_shell.GetShownPath();
    SetStatus( "Taking the picture..." );
    const bool started = m_job->Begin( settings, model );
    if ( settings.motion.IsAnimated() )
    {
        // the photo has copied the camera of the motion: the view has its own again, and its lights when nothing is rendered
        stage.SetMainProjection( m_shell.GetPreferences().photobooth.projection, 0.0f );
        stage.ApplyController( controller );
    }
    if ( !started )
    {
        SetStatus( "No picture: " + m_job->GetLastResult().problem );
        GiveRigBack();
        return false;
    }
    m_wasRendering = true;
    m_form->SetBusy( true, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::IsOtherTarget( const CPhotoboothSettings& settings ) const
{GUCEF_TRACE;

    CIWorkbenchStageBackend* backend = m_shell.GetBackend();
    return !settings.cookTarget.IsNULLOrEmpty() && ( GUCEF_NULL == backend || settings.cookTarget.Lowercase() != backend->GetCookTarget().Lowercase() );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::GetOtherTargets( CORE::CString::StringVector& targets ) const
{GUCEF_TRACE;

    targets.clear();
    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == global )
        return;
    CWorkbenchStageBackendRegistry& registry = global->GetStageBackendRegistry();
    CORE::CString::StringVector registered;
    registry.GetTargets( registered );
    for ( size_t t=0; t<registered.size(); ++t )
    {
        CIWorkbenchStageBackend* backend = registry.TryGet( registered[ t ] );
        CORE::CString reason;
        if ( GUCEF_NULL != backend && backend != m_shell.GetBackend() && backend->CheckUsable( STAGEUSE_CAPTURES, reason ) )
            targets.push_back( registered[ t ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::PhotographOnOtherTarget( const CPhotoboothSettings& shot, CPhotoboothResult& result )
{GUCEF_TRACE;

    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        result.problem = "The stage backends are not available";
        return false;
    }
    const CORE::CString model = m_shell.GetShownPath();
    if ( model.IsNULLOrEmpty() )
    {
        result.problem = "the photo for the cook target " + shot.cookTarget + " needs a model that is shown";
        return false;
    }
    CPhotoboothSettings settings( shot );
    CStageLightRig rig;
    if ( !CPhotoboothSceneSetup::ResolveLightRig( settings, &m_shell.GetPreferences(), rig, result.problem ) )
        return false;
    // the photo is of the view as it is framed, seen by the line that was asked for
    CPhotoboothSceneSetup::StoreCamera( m_shell.GetController(), settings );
    if ( settings.motion.IsAnimated() )
        settings.cameraFrame = CPhotoboothSettings::CAMERAFRAME_AUTO;

    CWorkbenchCapturePass pass( global->GetStageBackendRegistry(), GUCEF_NULL, OtherTargetTileSize );
    const CWorkbenchTargetWindowSet* windows = m_shell.GetTargetWindows();
    if ( GUCEF_NULL != windows )
        pass.SetWindowSettings( windows->GetWindowSettings(), windows->IsOffscreen() );
    SetStatus( "Taking the picture on " + settings.cookTarget + "..." );
    if ( !pass.Open( settings.cookTarget, result.problem ) )
        return false;
    const bool taken = pass.GetCapture()->TakePhoto( m_shell.GetMounter(), model, settings, rig, m_limits, result );
    pass.Close();
    return taken;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::TakePictureOnOtherTarget( const CPhotoboothSettings& settings )
{GUCEF_TRACE;

    CPhotoboothResult result;
    if ( !PhotographOnOtherTarget( settings, result ) )
    {
        result.success = false;
        if ( result.problem.IsNULLOrEmpty() )
            result.problem = "the photo could not be taken";
    }
    ShowResult( result, false );
    return result.success;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::GiveRigBack( void )
{GUCEF_TRACE;

    if ( !m_rigBorrowed )
        return;
    m_rigBorrowed = false;
    m_shell.GetStage().SetLightRig( m_rigBefore );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnPhotoTaken( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GiveRigBack();
    if ( GUCEF_NULL != m_form )
        m_form->SetBusy( false, 0.0f );
    ShowResult( m_job->GetLastResult(), m_job->WasLastCancelled() );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::ShowResult( const CPhotoboothResult& result, bool cancelled )
{GUCEF_TRACE;

    if ( !result.success )
    {
        SetStatus( cancelled ? result.problem : CORE::CString( "No picture: " + result.problem ) );
        if ( !cancelled )
            m_shell.ReportPhoto( m_shell.GetShownPath(), result.problem, false );
        return;
    }
    m_lastResultPath = CORE::CombinePath( result.outputFolder, result.mainFile );
    CORE::CString names;
    for ( size_t i=0; i<result.files.size(); ++i )
    {
        if ( i > 0 )
            names += ", ";
        names += result.files[ i ].name;
    }
    SetStatus( "Saved " + names + " in " + result.outputFolder + " (click to show)" );
    m_shell.ReportPhoto( m_lastResultPath, "Photo written: " + names + " in " + result.outputFolder, true );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::GetOutputFolder( CORE::CString& folder ) const
{GUCEF_TRACE;

    folder = m_shell.GetPreferences().photobooth.outputFolder;
    if ( folder.IsNULLOrEmpty() && !CPhotoOutputWriter::GetDefaultFolder( folder ) )
        return false;
    folder = CAssetMounter::NormalizeDiskPath( folder );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::OpenOutputFolder( void )
{GUCEF_TRACE;

    CORE::CString folder;
    if ( !GetOutputFolder( folder ) )
    {
        SetStatus( "The system has no folder of pictures: choose an output folder." );
        return false;
    }
    if ( !IsAbsoluteDiskPath( folder ) )
    {
        SetStatus( "The output folder " + folder + " is not a full path." );
        return false;
    }
    if ( !CORE::DirExists( folder ) && !CORE::CreateDirs( folder ) )
    {
        SetStatus( "The output folder " + folder + " cannot be made." );
        return false;
    }
    if ( !CORE::ShowPathInFileManager( folder ) )
    {
        SetStatus( "The folder " + folder + " cannot be shown: there is no file manager to hand it to, or the path cannot be shown." );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothMode: The folder " << folder << " cannot be shown in a file manager" );
        return false;
    }
    SetStatus( "Opened " + folder + " in the file manager." );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::ShowLastResult( void )
{GUCEF_TRACE;

    if ( m_lastResultPath.IsNULLOrEmpty() )
        return false;
    if ( CORE::ShowPathInFileManager( m_lastResultPath ) )
        return true;
    SetStatus( "The file " + m_lastResultPath + " cannot be shown in a file manager." );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMode::SetSettings( const CPhotoboothSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CPhotoboothSettings taken( settings );
    m_limits.ApplyTo( taken );
    if ( !taken.IsValid( problem ) )
        return false;
    CStageLightRig rig;
    CWorkbenchPreferences& preferences = m_shell.GetPreferences();
    if ( !CPhotoboothSceneSetup::ResolveLightRig( taken, &preferences, rig, problem ) )
        return false;
    if ( !SetOn( true ) )
    {
        problem = "The photobooth cannot be switched on";
        return false;
    }
    if ( m_job->IsBusy() )
    {
        problem = "A photo is being taken";
        return false;
    }
    if ( taken.hasInlineLightRig )
    {
        // a rig that came with the settings is kept, without replacing a rig of the user that has its name and other lights
        const CORE::CString base = rig.name;
        const CStageLightRig* kept = preferences.FindLightRig( rig.name );
        for ( UInt32 number=1; GUCEF_NULL != kept && !( *kept == rig ); ++number )
        {
            rig.name = base + ( 1 == number ? CORE::CString( " (imported)" ) : CORE::CString( " (imported " + CORE::UInt32ToString( number ) + ")" ) );
            kept = preferences.FindLightRig( rig.name );
        }
        preferences.SetLightRig( rig );
    }
    taken.lightRigName = rig.name;
    taken.hasInlineLightRig = false;
    preferences.photobooth = taken;
    m_shell.ApplyLightRig( rig.name );
    m_shell.GetStage().SetLightRig( rig );
    m_shell.RefreshLightRigChoices();
    if ( CPhotoboothSettings::CAMERAFRAME_KEEP == taken.cameraFrame )
        CPhotoboothSceneSetup::ApplyCamera( taken, m_shell.GetController() );
    m_form->SetSettings( taken );
    ApplyScene();
    ShowRigs();
    NoteSettingsChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_job )
        return;
    m_job->Update();
    if ( m_wasRendering && !m_job->IsRendering() )
    {
        // the scene lives again: the lights follow the camera, and a borrowed rig goes back
        m_wasRendering = false;
        GiveRigBack();
        m_shell.GetStage().ApplyController( m_shell.GetController() );
    }
    if ( GUCEF_NULL != m_form && m_job->IsBusy() )
        m_form->SetBusy( true, m_job->GetProgress() );
    if ( m_settingsChanged && NowInMs() - m_changedTick >= SettingsQuietTimeMs )
        StorePreferences();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnFrame( void )
{GUCEF_TRACE;

    if ( !m_on || GUCEF_NULL == m_form )
        return;
    CIWorkbenchStage& stage = m_shell.GetStage();
    COrbitController& controller = m_shell.GetController();
    const CPhotoboothSettings& settings = m_shell.GetPreferences().photobooth;
    if ( m_sceneDirty && !m_shell.IsOpening() )
    {
        if ( m_newScene )
        {
            // another asset: the view of it that the workbench made is what switching off gives back
            m_newScene = false;
            m_savedFieldOfView = controller.GetFieldOfView();
        }
        ApplyScene();
    }
    else
    {
        // the view keeps the frame of the photo whatever resizes it or divides it
        controller.SetAspectRatio( (Float32) settings.width / (Float32) ( settings.height > 0 ? settings.height : 1 ) );
        if ( stage.GetViewCount() > 1 )
            ApplyScene();
    }
    m_form->SetViewValues( controller.GetFieldOfView(), CPhotoboothSceneSetup::GetOrthoHeight( controller ) );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::CancelPhoto( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_job || !m_job->IsBusy() )
        return;
    if ( m_job->Cancel() )
        SetStatus( "Cancelled: " + reason + ". No file was written." );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnSceneUnloading( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_job && m_job->IsRendering() )
        CancelPhoto( "another asset was opened" );
    if ( !m_on )
        return;
    m_shell.GetStage().ResetContentTransform();
    m_sceneDirty = true;
    m_newScene = true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnSceneChanging( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_job && m_job->IsRendering() )
        CancelPhoto( "the scene was changed while it was photographed" );
    // the change may move the content: the model transform of the photo is applied again about its new centre
    m_sceneDirty = m_on;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnLightRigApplied( void )
{GUCEF_TRACE;

    OnSceneChanging();
    m_rigBorrowed = false;
    if ( !m_on )
        return;
    m_shell.GetPreferences().photobooth.lightRigName = m_shell.GetStage().GetLightRig().name;
    ShowRigs();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnPreferencesReplaced( void )
{GUCEF_TRACE;

    if ( !m_on || GUCEF_NULL == m_form )
        return;
    CPhotoboothSettings& kept = m_shell.GetPreferences().photobooth;
    m_limits.ApplyTo( kept );
    kept.lightRigName = m_shell.GetStage().GetLightRig().name;
    m_form->SetSettings( kept );
    ApplyScene();
    ShowRigs();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::AskRig( EDialog dialog, const CORE::CString& title, const CORE::CString& text, const CORE::CString* input )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_dialog )
    {
        m_dialog = GUCEF_NEW GUI::CMessageBoxForm( m_context );
        if ( !m_dialog->Build() )
        {
            GUCEF_DELETE m_dialog;
            m_dialog = GUCEF_NULL;
            return;
        }
        TEventCallback callback( this, &CPhotoboothMode::OnDialogClosed );
        SubscribeTo( m_dialog, GUI::CMessageBoxForm::ClosedEvent, callback );
    }
    m_dialogPurpose = dialog;
    m_dialogRig = m_shell.GetStage().GetLightRig().name;
    if ( GUCEF_NULL != input )
        m_dialog->OpenInput( title, text, *input, GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_OK_CANCEL );
    else
        m_dialog->Open( title, text, GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnRigEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CLightRigForm* form = GUCEF_NULL != m_form ? m_form->GetLightRigForm() : GUCEF_NULL;
    const CORE::TCloneableString* data = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == form || GUCEF_NULL == data || !m_on )
        return;
    CWorkbenchPreferences& preferences = m_shell.GetPreferences();
    const CORE::CString name = data->GetData();
    if ( GUI::CLightRigForm::RigEditedEvent == eventId )
    {
        CORE::CDataNode node;
        CStageLightRig rig;
        if ( !form->GetRig( node ) || !rig.LoadConfig( node ) )
            return;
        OnSceneChanging();
        m_rigBorrowed = false;
        m_shell.GetStage().SetLightRig( rig );
        preferences.SetLightRig( rig );
        NoteSettingsChanged();
    }
    else
    if ( GUI::CLightRigForm::RigSelectedEvent == eventId )
        m_shell.ApplyLightRig( name );
    else
    if ( GUI::CLightRigForm::RigSaveRequestedEvent == eventId )
    {
        const CORE::CString proposal = name + " copy";
        AskRig( DIALOG_SAVE_RIG, "Save light rig", "A name for the copy of the rig " + name, &proposal );
    }
    else
    if ( GUI::CLightRigForm::RigRenameRequestedEvent == eventId )
        AskRig( DIALOG_RENAME_RIG, "Rename light rig", "The new name of the rig " + name, &name );
    else
    if ( GUI::CLightRigForm::RigDeleteRequestedEvent == eventId )
    {
        if ( preferences.lightRigs.size() < 2 )
            SetStatus( "The last light rig stays." );
        else
            AskRig( DIALOG_DELETE_RIG, "Delete light rig", "Delete the light rig " + name + "?", GUCEF_NULL );
    }
    else
    if ( GUI::CLightRigForm::RigResetRequestedEvent == eventId )
    {
        const Int32 seeded = CStageLightRig::FindSeededRig( name );
        CStageLightRig rig;
        if ( seeded < 0 || !CStageLightRig::MakeSeeded( (UInt32) seeded, rig ) )
            return;
        preferences.SetLightRig( rig );
        m_shell.ApplyLightRig( rig.name );
        m_shell.GetStage().SetLightRig( rig );
        ShowRigs();
        NoteSettingsChanged();
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMode::OnDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const EDialog purpose = m_dialogPurpose;
    m_dialogPurpose = DIALOG_NONE;
    if ( GUCEF_NULL == m_dialog )
        return;
    const GUI::CMessageBoxForm::EMessageBoxResult answer = m_dialog->GetResult();
    CWorkbenchPreferences& preferences = m_shell.GetPreferences();
    const CStageLightRig* found = preferences.FindLightRig( m_dialogRig );
    if ( DIALOG_NONE == purpose || GUCEF_NULL == found )
        return;
    if ( DIALOG_DELETE_RIG == purpose )
    {
        if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES != answer || preferences.lightRigs.size() < 2 )
            return;
        for ( size_t i=0; i<preferences.lightRigs.size(); ++i )
        {
            if ( preferences.lightRigs[ i ].name == m_dialogRig )
            {
                preferences.lightRigs.erase( preferences.lightRigs.begin() + i );
                break;
            }
        }
        m_shell.ApplyLightRig( preferences.lightRigs.front().name );
    }
    else
    {
        if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_OK != answer )
            return;
        const CORE::CString name = m_dialog->GetInputText().Trim( true ).Trim( false );
        if ( name.IsNULLOrEmpty() || ( !( name == m_dialogRig ) && GUCEF_NULL != preferences.FindLightRig( name ) ) )
        {
            SetStatus( name.IsNULLOrEmpty() ? CORE::CString( "A light rig needs a name." ) : CORE::CString( "There is a light rig \"" + name + "\" already." ) );
            return;
        }
        if ( name == m_dialogRig )
            return;
        CStageLightRig rig( *found );
        rig.name = name;
        if ( DIALOG_RENAME_RIG == purpose )
        {
            for ( size_t i=0; i<preferences.lightRigs.size(); ++i )
                if ( preferences.lightRigs[ i ].name == m_dialogRig )
                    preferences.lightRigs[ i ] = rig;
        }
        else
            preferences.SetLightRig( rig );
        m_shell.ApplyLightRig( name );
    }
    m_shell.RefreshLightRigChoices();
    ShowRigs();
    NoteSettingsChanged();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
