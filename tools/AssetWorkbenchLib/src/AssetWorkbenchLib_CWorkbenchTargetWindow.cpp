/*
 *  AssetWorkbenchLib: a window that shows an asset on the stage of one cook target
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#ifndef GUCEF_GUI_CVIEWPORTFORM_H
#include "gucefGUI_CViewportForm.h"
#define GUCEF_GUI_CVIEWPORTFORM_H
#endif /* GUCEF_GUI_CVIEWPORTFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#define ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#endif /* ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H
#include "AssetWorkbenchLib_CWorkbenchStageOwner.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H
#include "AssetWorkbenchLib_CWorkbenchWindowInput.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#include "AssetWorkbenchLib_CWorkbenchTargetWindow.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Gives the target window its turn at the start of every frame of the line it is made on */
class CTargetWindowFrameListener : public CIStageFrameCallback
{
    public:

    explicit CTargetWindowFrameListener( CWorkbenchTargetWindow& window ) : m_window( window ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_window.OnStageFrameStarted( (UInt32) ( secondsSinceLastFrame * 1000.0f ) );
    }

    private:

    CWorkbenchTargetWindow& m_window;
};

namespace {

const char* const WindowFontName = "WorkbenchFont";
const UInt32 WindowFontPixelSize = 16;
const Float32 CameraFollowTolerance = 0.0001f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchTargetWindow::ToggleTarget = "Target";
const CORE::CString CWorkbenchTargetWindow::ToggleLinkCamera = "LinkCamera";

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindow::CWorkbenchTargetWindow( CWorkbenchStageBackendRegistry& registry, CAssetMounter& mounter, const CORE::CString& name )
    : CORE::CObservingNotifier()
    , m_registry( registry )
    , m_mounter( mounter )
    , m_name( name )
    , m_windowSettings()
    , m_offscreen( false )
    , m_inputEnabled( true )
    , m_cookTarget()
    , m_shownPath()
    , m_controller()
    , m_preferCooked( GUCEF_NULL )
    , m_pendingTarget()
    , m_targetChoices()
    , m_closeRequested( false )
    , m_viewPreset()
    , m_displayMode( CModelView::DISPLAYMODE_SHADED )
    , m_width( 0 )
    , m_height( 0 )
    , m_linkCamera( false )
    , m_cameraSource( GUCEF_NULL )
    , m_followedCamera()
    , m_hasFollowedCamera( false )
    , m_backend( GUCEF_NULL )
    , m_window()
    , m_gui()
    , m_stageOwner( GUCEF_NULL )
    , m_stageView( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_input( GUCEF_NULL )
    , m_frameListener( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_updatingToggles( false )
    , m_buildCount( 0 )
    , m_frameCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindow::~CWorkbenchTargetWindow()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen )
{GUCEF_TRACE;

    m_windowSettings = settings;
    m_offscreen = offscreen;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetInputEnabled( bool enabled )
{GUCEF_TRACE;

    m_inputEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetPreferCookedFlag( const bool* preferCooked )
{GUCEF_TRACE;

    m_preferCooked = preferCooked;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::BuildLine( const CORE::CString& cookTarget, UInt32 width, UInt32 height, CORE::CString& problem )
{GUCEF_TRACE;

    CIWorkbenchStageBackend* backend = m_registry.TryGet( cookTarget );
    if ( GUCEF_NULL == backend )
    {
        problem = "There is no stage backend for the cook target " + cookTarget + " (is its stage plugin loaded?)";
        return false;
    }
    CORE::CString reason;
    if ( !backend->CheckUsable( STAGEUSE_WINDOWS, reason ) )
    {
        problem = backend->GetDisplayName() + " cannot make windows: " + reason;
        return false;
    }
    GUI::TWindowManagerBackendPtr windowBackend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( backend->GetWindowBackendName() );
    if ( windowBackend.IsNULL() )
    {
        problem = "There is no window backend " + backend->GetWindowBackendName() + " (is its plugin loaded?)";
        return false;
    }

    GUI::CVideoSettings settings( m_windowSettings );
    if ( width > 0 && height > 0 )
        settings.SetResolution( width, height, settings.GetResolutionDepthInBits() );
    CORE::CValueList params;
    if ( m_offscreen )
        backend->GetOffscreenWindowParameters( params );
    m_window = windowBackend->CreateWindowContext( m_name, settings, &params );
    if ( m_window.IsNULL() )
    {
        problem = "The window of " + backend->GetDisplayName() + " could not be made";
        return false;
    }

    m_backend = backend;
    m_gui = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( backend->GetGuiDriverName(), m_window );
    GUI::CGUIContext* context = m_gui.IsNULL() ? GUCEF_NULL : m_gui->AsGUIContext();
    if ( GUCEF_NULL == context )
    {
        problem = "There is no GUI driver " + backend->GetGuiDriverName() + " (is its plugin loaded?)";
        DestroyLine();
        return false;
    }

    // the forms follow the real resolution of the window
    context->SetLogicalResolution( 0, 0 );
    if ( !GUI::CGuiGlobal::Instance()->MountData() || !context->RegisterFont( WindowFontName, GUI::CGuiGlobal::DefaultUiFontPath, WindowFontPixelSize ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindow: The font of the window " << m_name << " cannot be made (is the plugin fontpluginFREETYPE loaded?)" );
    CORE::CDataNode theme;
    GUI::BuildDarkTheme( theme, WindowFontName );
    context->SetTheme( theme );

    m_stageOwner = GUCEF_NEW CWorkbenchStageOwner( backend, m_name );
    CIWorkbenchStage* stage = m_stageOwner->GetStage();
    if ( GUCEF_NULL == stage || !stage->Initialize( 512, 512 ) )
    {
        problem = "The stage of " + backend->GetDisplayName() + " cannot be made";
        DestroyLine();
        return false;
    }

    m_root = context->CreateWidget( "Panel", "TargetWindow", GUCEF_NULL );
    GUI::CWidget* host = GUCEF_NULL == m_root ? GUCEF_NULL : context->CreateWidget( "Panel", "ViewportHost", m_root );
    if ( GUCEF_NULL == host )
    {
        problem = "The forms of the window cannot be made";
        DestroyLine();
        return false;
    }
    m_root->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_root->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,32,40,255" );
    host->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    host->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    host->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );

    m_stageView = GUCEF_NEW CWorkbenchStageView( *stage, m_controller );
    if ( !m_stageView->Build( *context, *host, *backend ) )
    {
        problem = "The 3D view of the window cannot be made";
        DestroyLine();
        return false;
    }
    m_stageView->GetControllerChain().Clear();
    m_stageView->GetControllerChain().Add( &m_controller );
    m_stageView->GetViewport()->SetController( &m_stageView->GetControllerChain() );
    TEventCallback toggleCallback( this, &CWorkbenchTargetWindow::OnToggleChanged );
    SubscribeTo( m_stageView->GetViewport(), GUI::CViewportForm::ToggleChangedEvent, toggleCallback );
    TEventCallback closeCallback( this, &CWorkbenchTargetWindow::OnCloseRequest );
    SubscribeTo( m_window.GetPointerAlways(), GUI::CWindowContext::WindowContextCloseRequestEvent, closeCallback );

    m_model = GUCEF_NEW CModelView( *stage );
    m_scene = GUCEF_NEW CSceneView( *stage );
    m_frameListener = GUCEF_NEW CTargetWindowFrameListener( *this );
    backend->AddFrameCallback( m_frameListener );

    if ( m_inputEnabled && !m_offscreen )
    {
        m_input = GUCEF_NEW CWorkbenchWindowInput();
        if ( !m_input->Attach( *context, m_window ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindow: The window " << m_name << " has no input, the camera cannot be moved with the pointer" );
    }

    m_cookTarget = cookTarget;
    m_width = m_window->GetWidth();
    m_height = m_window->GetHeight();
    m_hasFollowedCamera = false;
    ++m_buildCount;
    ShowToggles();
    m_stageView->BindStage();
    ApplyViewLayout();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchTargetWindow: The window " << m_name << " shows the cook target " << cookTarget << " (" << backend->GetDisplayName() << ") at "
        << m_width << "x" << m_height << ", drawing with " << m_window->GetProperty( "RENDERER" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::DestroyLine( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_input;
    m_input = GUCEF_NULL;
    if ( GUCEF_NULL != m_backend && GUCEF_NULL != m_frameListener )
        m_backend->RemoveFrameCallback( m_frameListener );
    GUCEF_DELETE m_frameListener;
    m_frameListener = GUCEF_NULL;
    if ( GUCEF_NULL != m_scene )
    {
        m_scene->Unload();
        GUCEF_DELETE m_scene;
        m_scene = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_model )
    {
        m_model->Unload();
        GUCEF_DELETE m_model;
        m_model = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_stageView )
    {
        m_stageView->Shutdown();
        GUCEF_DELETE m_stageView;
        m_stageView = GUCEF_NULL;
    }
    m_root = GUCEF_NULL;
    if ( GUCEF_NULL != m_stageOwner )
    {
        CIWorkbenchStage* stage = m_stageOwner->GetStage();
        if ( GUCEF_NULL != stage && stage->IsInitialized() )
            stage->Shutdown();
        GUCEF_DELETE m_stageOwner;
        m_stageOwner = GUCEF_NULL;
    }
    m_gui.Unlink();
    if ( !m_window.IsNULL() )
    {
        if ( GUCEF_NULL != m_backend )
        {
            GUI::TWindowManagerBackendPtr windowBackend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_backend->GetWindowBackendName() );
            if ( !windowBackend.IsNULL() )
                windowBackend->DestroyWindowContext( m_window );
        }
        m_window.Unlink();
    }
    m_backend = GUCEF_NULL;
    m_closeRequested = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::Open( const CORE::CString& cookTarget, UInt32 width, UInt32 height, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( IsOpen() )
    {
        problem = "The window is open already";
        return false;
    }
    const CORE::CString target = cookTarget.Trim( true ).Trim( false ).Lowercase();
    if ( !BuildLine( target, width, height, problem ) )
        return false;
    CORE::CString loadProblem;
    if ( !m_shownPath.IsNULLOrEmpty() && !LoadAsset( loadProblem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindow: " << loadProblem );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::SwitchTarget( const CORE::CString& cookTarget, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CString target = cookTarget.Trim( true ).Trim( false ).Lowercase();
    m_pendingTarget.Clear();
    if ( !IsOpen() )
        return Open( target, m_width, m_height, problem );

    // the neutral state is read before the line goes
    const CORE::CString previous = m_cookTarget;
    const UInt32 width = m_window->GetWidth() > 0 ? m_window->GetWidth() : m_width;
    const UInt32 height = m_window->GetHeight() > 0 ? m_window->GetHeight() : m_height;
    const COrbitController::SCameraState camera = m_controller.GetState();
    const bool hadAsset = !m_shownPath.IsNULLOrEmpty();

    DestroyLine();
    if ( !BuildLine( target, width, height, problem ) )
    {
        // the window stays where it was: on the line it came from
        CORE::CString ignored;
        if ( !BuildLine( previous, width, height, ignored ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindow: The window " << m_name << " could not be made again on " << previous << ": " << ignored );
            return false;
        }
        if ( hadAsset && LoadAsset( ignored ) )
            RestoreCamera( camera );
        return false;
    }

    if ( hadAsset )
    {
        CORE::CString loadProblem;
        if ( LoadAsset( loadProblem ) )
            RestoreCamera( camera );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindow: " << loadProblem );
    }
    m_viewPreset.Update( m_controller );
    ShowViewPresetLabel();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::RestoreCamera( const COrbitController::SCameraState& camera )
{GUCEF_TRACE;

    m_controller.SetTarget( camera.target );
    m_controller.SetAngles( camera.yaw, camera.pitch );
    m_controller.SetDistance( camera.distance );
    m_viewPreset.Update( m_controller );
    UpdateAsset();
    GetStage()->ApplyController( m_controller );
    GetStage()->MarkDirty();
    ShowViewPresetLabel();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::Close( void )
{GUCEF_TRACE;

    if ( IsOpen() )
    {
        m_width = m_window->GetWidth() > 0 ? m_window->GetWidth() : m_width;
        m_height = m_window->GetHeight() > 0 ? m_window->GetHeight() : m_height;
    }
    DestroyLine();
    m_pendingTarget.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_backend && !m_window.IsNULL();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindow::GetCookTarget( void ) const
{GUCEF_TRACE;

    return m_cookTarget;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchTargetWindow::GetBackend( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindow::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::LoadAsset( CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( !IsOpen() || GUCEF_NULL == m_model || GUCEF_NULL == m_stageView )
    {
        problem = "The window is not open";
        return false;
    }
    CORE::CString group, relative;
    if ( !CAssetCapture::ResolveModelSource( m_mounter, *m_backend, m_shownPath, m_cookTarget, GUCEF_NULL == m_preferCooked || *m_preferCooked, true, group, relative ) )
    {
        problem = m_shownPath + " is not in a mount";
        return false;
    }
    if ( !m_mounter.EnsureGroupIn( *m_backend, group ) )
    {
        problem = "The cook target " + m_cookTarget + " has no resource group for " + m_shownPath;
        return false;
    }
    m_model->Unload();
    m_scene->Unload();
    GetStage()->SetWireframe( false );
    if ( CAssetTypeResolver::IsCookedScene( relative ) )
    {
        if ( !m_scene->Load( group, relative ) )
        {
            problem = "The cook target " + m_cookTarget + " cannot show the cooked scene of " + m_shownPath;
            return false;
        }
        COrbitController::SVector3 low, high;
        if ( m_scene->GetBoundingBox( low, high ) )
            m_controller.SetBoundsBox( low, high );
        else
        {
            COrbitController::SVector3 center;
            Float32 radius = 1.0f;
            m_scene->GetBoundingSphere( center, radius );
            m_controller.SetBounds( center, radius );
        }
        m_controller.SetMinimumFarClip( 1.5f * m_scene->GetReach() );
        GetStage()->SetWireframe( CModelView::DISPLAYMODE_WIREFRAME == m_displayMode );
    }
    else
    {
        CORE::CString reason;
        if ( !CAssetCapture::LoadModelSource( *m_model, *m_backend, m_shownPath, group, relative, reason ) )
        {
            problem = "The cook target " + m_cookTarget + " cannot show " + m_shownPath + ": " + reason;
            return false;
        }
        m_model->FrameInController( m_controller );
        m_model->SetDisplayMode( m_displayMode );
    }
    m_viewPreset.Apply( m_viewPreset.IsFourViews() ? CViewPresetTracker::PRESET_FOUR_VIEWS : CViewPresetTracker::PRESET_FRAME, m_controller );
    ApplyViewLayout();
    UpdateAsset();
    GetStage()->ApplyController( m_controller );
    GetStage()->MarkDirty();
    ShowViewPresetLabel();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::ShowAsset( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( vfsPath.IsNULLOrEmpty() )
    {
        problem = "No asset is named";
        return false;
    }
    m_shownPath = vfsPath;
    return LoadAsset( problem );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindow::GetShownPath( void ) const
{GUCEF_TRACE;

    return m_shownPath;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::IsAssetLoaded( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL != m_model && m_model->IsLoaded() ) || ( GUCEF_NULL != m_scene && m_scene->IsLoaded() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::UpdateAsset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_model && m_model->IsLoaded() )
        m_model->Update( m_controller );
    else
    if ( GUCEF_NULL != m_scene && m_scene->IsLoaded() )
        m_scene->Update();
}

/*-------------------------------------------------------------------------*/

COrbitController&
CWorkbenchTargetWindow::GetController( void )
{GUCEF_TRACE;

    return m_controller;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetCameraSource( COrbitController* source )
{GUCEF_TRACE;

    m_cameraSource = source;
    m_hasFollowedCamera = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetLinkCamera( bool linked )
{GUCEF_TRACE;

    m_linkCamera = linked;
    m_hasFollowedCamera = false;
    if ( linked )
        FollowCameraSource();
    if ( IsOpen() )
        ShowToggles();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::IsLinkCamera( void ) const
{GUCEF_TRACE;

    return m_linkCamera;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::FollowCameraSource( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_cameraSource )
        return false;
    const COrbitController::SCameraState state = m_cameraSource->GetState();
    m_controller.SetTarget( state.target );
    m_controller.SetAngles( state.yaw, state.pitch );
    m_controller.SetDistance( state.distance );
    m_followedCamera = state;
    m_hasFollowedCamera = true;
    if ( IsOpen() )
    {
        m_viewPreset.Update( m_controller );
        UpdateAsset();
        GetStage()->ApplyController( m_controller );
        GetStage()->MarkDirty();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::SetViewPreset( CViewPresetTracker::EPreset preset )
{GUCEF_TRACE;

    m_viewPreset.Apply( preset, m_controller );
    if ( IsOpen() )
    {
        ApplyViewLayout();
        ShowViewPresetLabel();
    }
}

/*-------------------------------------------------------------------------*/

CViewPresetTracker::EPreset
CWorkbenchTargetWindow::GetViewPreset( void ) const
{GUCEF_TRACE;

    return m_viewPreset.GetPreset();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::SetDisplayMode( CModelView::EDisplayMode mode )
{GUCEF_TRACE;

    if ( IsOpen() )
    {
        CORE::CString unavailable;
        if ( !CWorkbenchCapabilityGate::IsDisplayModeAvailable( m_backend, CModelView::IsWeightDisplayMode( mode ) ? STAGEDISPLAYMODE_WEIGHT_COLOURS : STAGEDISPLAYMODE_SHADED,
                                                                CModelView::GetDisplayModeName( mode ), unavailable ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchTargetWindow: " << unavailable );
            return false;
        }
        if ( GUCEF_NULL != m_model )
            m_model->SetDisplayMode( mode );
        // a model view sets the wireframe of the stage itself
        if ( GUCEF_NULL != m_scene && m_scene->IsLoaded() )
            GetStage()->SetWireframe( CModelView::DISPLAYMODE_WIREFRAME == mode );
        GetStage()->MarkDirty();
    }
    m_displayMode = mode;
    return true;
}

/*-------------------------------------------------------------------------*/

CModelView::EDisplayMode
CWorkbenchTargetWindow::GetDisplayMode( void ) const
{GUCEF_TRACE;

    return m_displayMode;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindow::GetWidth( void ) const
{GUCEF_TRACE;

    return IsOpen() && m_window->GetWidth() > 0 ? m_window->GetWidth() : m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindow::GetHeight( void ) const
{GUCEF_TRACE;

    return IsOpen() && m_window->GetHeight() > 0 ? m_window->GetHeight() : m_height;
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
CWorkbenchTargetWindow::GetWindow( void ) const
{GUCEF_TRACE;

    return m_window;
}

/*-------------------------------------------------------------------------*/

GUI::CGUIContext*
CWorkbenchTargetWindow::GetGuiContext( void ) const
{GUCEF_TRACE;

    GUI::TGuiContextPtr gui( m_gui );
    return gui.IsNULL() ? GUCEF_NULL : gui->AsGUIContext();
}

/*-------------------------------------------------------------------------*/

CWorkbenchStageView*
CWorkbenchTargetWindow::GetStageView( void ) const
{GUCEF_TRACE;

    return m_stageView;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStage*
CWorkbenchTargetWindow::GetStage( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_stageOwner ? m_stageOwner->GetStage() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindow::GetBuildCount( void ) const
{GUCEF_TRACE;

    return m_buildCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindow::GetFrameCount( void ) const
{GUCEF_TRACE;

    return m_frameCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindow::GetPendingTarget( void ) const
{GUCEF_TRACE;

    return m_pendingTarget;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::ApplyPendingSwitch( CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( m_pendingTarget.IsNULLOrEmpty() )
        return true;
    const CORE::CString target = m_pendingTarget;
    return SwitchTarget( target, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindow::IsCloseRequested( void ) const
{GUCEF_TRACE;

    return m_closeRequested;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::OnStageFrameStarted( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( !IsOpen() )
        return;
    CIWorkbenchStage* stage = m_stageOwner->GetStage();
    if ( GUCEF_NULL == stage || !stage->IsInitialized() )
        return;
    ++m_frameCount;

    if ( m_linkCamera && GUCEF_NULL != m_cameraSource )
    {
        const COrbitController::SCameraState state = m_cameraSource->GetState();
        if ( !m_hasFollowedCamera || !m_controller.IsSameView( state, m_followedCamera, CameraFollowTolerance ) )
            FollowCameraSource();
    }

    UInt32 surfaceWidth = 0, surfaceHeight = 0;
    m_stageView->GetViewport()->GetSurfaceSize( surfaceWidth, surfaceHeight );
    if ( surfaceWidth > 0 && surfaceHeight > 0 )
        m_controller.SetAspectRatio( (Float32) surfaceWidth / (Float32) surfaceHeight );
    if ( m_controller.ConsumeChanged() )
    {
        UpdateAsset();
        stage->ApplyController( m_controller );
        if ( m_viewPreset.Update( m_controller ) )
            ShowViewPresetLabel();
    }
    if ( m_stageView->IsDrawing() && stage->IsDirty() )
        stage->Render();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::ShowToggles( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_stageView || !m_stageView->IsBuilt() )
        return;
    GUI::CViewportForm::TToggleVector toggles;

    // the targets that can make windows, the one of this window included
    m_targetChoices.clear();
    CORE::CString::StringVector targets;
    m_registry.GetTargets( targets );
    GUI::CViewportForm::TToggle target( ToggleTarget, "Target", "The cook target whose stage draws this window; another one makes the window again on that line" );
    Int32 current = -1;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CIWorkbenchStageBackend* backend = m_registry.TryGet( targets[ i ] );
        CORE::CString problem;
        if ( GUCEF_NULL == backend || ( targets[ i ] != m_cookTarget && !backend->CheckUsable( STAGEUSE_WINDOWS, problem ) ) )
            continue;
        if ( targets[ i ] == m_cookTarget )
            current = (Int32) m_targetChoices.size();
        m_targetChoices.push_back( targets[ i ] );
        target.choices.push_back( backend->GetDisplayName() );
    }
    if ( !target.choices.empty() )
    {
        target.choice = current < 0 ? 0 : current;
        toggles.push_back( target );
    }

    GUI::CViewportForm::TToggle display( CWorkbenchStageView::ToggleDisplay, "Display", "How the surfaces are drawn" );
    for ( UInt32 i=0; i<(UInt32) CModelView::DISPLAYMODE_COUNT; ++i )
        display.choices.push_back( CModelView::GetDisplayModeName( static_cast< CModelView::EDisplayMode >( i ) ) );
    display.choice = (Int32) m_displayMode;
    toggles.push_back( display );

    GUI::CViewportForm::TToggle view( CWorkbenchStageView::ToggleView, "View", "Frame the model, look at it from a fixed side or see four views at once; Custom when the camera left the preset" );
    view.choices.push_back( "Frame" );
    view.choices.push_back( "Front" );
    view.choices.push_back( "Side" );
    view.choices.push_back( "Top" );
    view.choices.push_back( "Three quarter" );
    view.choices.push_back( CViewPresetTracker::GetPresetName( CViewPresetTracker::PRESET_FOUR_VIEWS ) );
    view.choice = m_viewPreset.IsCustom() ? 0 : (Int32) m_viewPreset.GetPreset();
    toggles.push_back( view );

    toggles.push_back( GUI::CViewportForm::TToggle( ToggleLinkCamera, "Link camera", "The camera of this window follows the camera of the main window", m_linkCamera ) );

    m_updatingToggles = true;
    m_stageView->SetToggles( toggles );
    m_updatingToggles = false;
    ShowViewPresetLabel();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::ShowViewPresetLabel( void )
{GUCEF_TRACE;

    GUI::CViewportForm* viewport = GUCEF_NULL != m_stageView ? m_stageView->GetViewport() : GUCEF_NULL;
    if ( GUCEF_NULL == viewport )
        return;
    // what the window puts in the list itself is no choice of the user: no preset is applied because of it
    m_updatingToggles = true;
    if ( m_viewPreset.IsCustom() )
        viewport->SetToggleDisplayText( CWorkbenchStageView::ToggleView, m_viewPreset.GetLabel() );
    else
        viewport->SetToggleChoiceSilently( CWorkbenchStageView::ToggleView, (Int32) m_viewPreset.GetPreset() );
    m_updatingToggles = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::ApplyViewLayout( void )
{GUCEF_TRACE;

    CIWorkbenchStage* stage = GetStage();
    if ( GUCEF_NULL == stage || !stage->IsInitialized() )
        return;
    if ( !stage->SetViewLayout( m_viewPreset.IsFourViews() ? CWorkbenchViewLayout::MakeFourViews() : CWorkbenchViewLayout::MakeSingle() ) )
        return;
    stage->ApplyController( m_controller );
    stage->MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::OnToggleChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CViewportForm::TToggleChangedEventData* change = static_cast< const GUI::CViewportForm::TToggleChangedEventData* >( eventData );
    if ( GUCEF_NULL == change || m_updatingToggles )
        return;
    const GUI::CViewportForm::TToggleChange& toggle = change->GetData();
    if ( ToggleTarget == toggle.id )
    {
        // the target of the window takes back a choice that is not applied yet
        if ( toggle.choice >= 0 && (size_t) toggle.choice < m_targetChoices.size() )
            m_pendingTarget = m_targetChoices[ toggle.choice ] != m_cookTarget ? m_targetChoices[ toggle.choice ] : CORE::CString::Empty;
    }
    else
    if ( ToggleLinkCamera == toggle.id )
    {
        m_linkCamera = toggle.checked;
        m_hasFollowedCamera = false;
        if ( m_linkCamera )
            FollowCameraSource();
    }
    else
    if ( CWorkbenchStageView::ToggleDisplay == toggle.id )
    {
        if ( toggle.choice < 0 || toggle.choice >= (Int32) CModelView::DISPLAYMODE_COUNT )
            return;
        if ( !SetDisplayMode( static_cast< CModelView::EDisplayMode >( toggle.choice ) ) )
        {
            // the toggle keeps the mode that is shown
            m_updatingToggles = true;
            m_stageView->GetViewport()->SetToggleChoiceSilently( CWorkbenchStageView::ToggleDisplay, (Int32) m_displayMode );
            m_updatingToggles = false;
        }
    }
    else
    if ( CWorkbenchStageView::ToggleView == toggle.id )
    {
        if ( toggle.choice < 0 || toggle.choice >= (Int32) CViewPresetTracker::PRESET_COUNT )
            return;
        SetViewPreset( static_cast< CViewPresetTracker::EPreset >( toggle.choice ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindow::OnCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_closeRequested = true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindow::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchTargetWindow";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
