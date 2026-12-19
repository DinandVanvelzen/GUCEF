/*
 *  AssetWorkbenchLib: the capture of the backend of a cook target, on the window of the application or on a hidden window of its own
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

#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchCapturePass::CWorkbenchCapturePass( const CWorkbenchStageBackendRegistry& registry, CAssetCapture* ownCapture, UInt32 tileSize )
    : m_registry( registry )
    , m_ownCapture( ownCapture )
    , m_tileSize( tileSize )
    , m_windowSettings()
    , m_offscreen( false )
    , m_capture( GUCEF_NULL )
    , m_hiddenCapture( GUCEF_NULL )
    , m_hiddenWindow()
    , m_hiddenBackend( GUCEF_NULL )
    , m_cookTarget()
{GUCEF_TRACE;

    m_windowSettings.SetResolution( 320, 240, 32 );
    m_windowSettings.SetFullscreenState( false );
    m_windowSettings.SetVSyncState( false );
    m_windowSettings.SetFrequency( 0 );
}

/*-------------------------------------------------------------------------*/

CWorkbenchCapturePass::~CWorkbenchCapturePass()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchCapturePass::SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen )
{GUCEF_TRACE;

    // the window is only the place that the line draws in, and the pass draws its frames itself
    m_windowSettings = settings;
    m_windowSettings.SetResolution( 320, 240, 32 );
    m_windowSettings.SetFullscreenState( false );
    m_windowSettings.SetVSyncState( false );
    m_windowSettings.SetFrequency( 0 );
    m_offscreen = offscreen;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchCapturePass::MakeNotLoadedProblem( const CORE::CString& cookTarget, const CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CString problem = "target " + cookTarget + " is not loaded in this workbench";
    if ( !reason.IsNULLOrEmpty() )
        problem += ": " + reason;
    return problem;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapturePass::Open( const CORE::CString& cookTarget, CORE::CString& problem )
{GUCEF_TRACE;

    Close();
    problem.Clear();

    const CORE::CString target = cookTarget.Lowercase();
    if ( target.IsNULLOrEmpty() || ( GUCEF_NULL != m_ownCapture && target == m_ownCapture->GetBackend().GetCookTarget().Lowercase() ) )
    {
        if ( GUCEF_NULL == m_ownCapture )
        {
            problem = "there is no capture of the application to take the picture with";
            return false;
        }
        // an asset can take minutes to load: what no picture can be drawn without is looked at first
        if ( !m_ownCapture->GetBackend().CheckDataFiles( problem ) )
            return false;
        m_capture = m_ownCapture;
        m_cookTarget = m_ownCapture->GetBackend().GetCookTarget().Lowercase();
        return true;
    }

    CIWorkbenchStageBackend* backend = m_registry.TryGet( target );
    if ( GUCEF_NULL == backend )
    {
        problem = MakeNotLoadedProblem( target, CORE::CString::Empty );
        return false;
    }
    CORE::CString reason;
    if ( !backend->CheckUsable( STAGEUSE_CAPTURES, reason ) )
    {
        problem = MakeNotLoadedProblem( target, reason );
        return false;
    }
    GUI::TWindowManagerBackendPtr windowBackend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( backend->GetWindowBackendName() );
    if ( windowBackend.IsNULL() )
    {
        problem = MakeNotLoadedProblem( target, "there is no window backend " + backend->GetWindowBackendName() );
        return false;
    }

    CORE::CValueList params;
    if ( m_offscreen )
        backend->GetOffscreenWindowParameters( params );
    GUI::CVideoSettings settings( m_windowSettings );
    // the surface without a display is one of OpenGL: the automatic choice could take another render system
    if ( m_offscreen && settings.GetRenderer().IsNULLOrEmpty() )
        settings.SetRenderer( "OpenGL" );
    m_hiddenWindow = windowBackend->CreateWindowContext( "AssetWorkbench capture " + target, settings, &params );
    if ( m_hiddenWindow.IsNULL() )
    {
        problem = "the hidden window of " + backend->GetDisplayName() + " for the capture could not be made";
        return false;
    }
    m_hiddenBackend = backend;
    m_hiddenCapture = GUCEF_NEW CAssetCapture( m_hiddenWindow, *backend );
    if ( !m_hiddenCapture->Initialize( m_tileSize ) )
    {
        problem = "the render path of the capture of " + backend->GetDisplayName() + " cannot be made";
        Close();
        return false;
    }
    if ( !backend->CheckDataFiles( problem ) )
    {
        Close();
        return false;
    }
    m_capture = m_hiddenCapture;
    m_cookTarget = target;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchCapturePass: Captures for the cook target " << target << " (" << backend->GetDisplayName() << ") run on a hidden window, drawing with " << m_hiddenWindow->GetProperty( "RENDERER" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchCapturePass::Close( void )
{GUCEF_TRACE;

    m_capture = GUCEF_NULL;
    m_cookTarget.Clear();
    if ( GUCEF_NULL != m_hiddenCapture )
    {
        m_hiddenCapture->Shutdown();
        GUCEF_DELETE m_hiddenCapture;
        m_hiddenCapture = GUCEF_NULL;
    }
    if ( !m_hiddenWindow.IsNULL() )
    {
        if ( GUCEF_NULL != m_hiddenBackend )
        {
            GUI::TWindowManagerBackendPtr windowBackend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_hiddenBackend->GetWindowBackendName() );
            if ( !windowBackend.IsNULL() )
                windowBackend->DestroyWindowContext( m_hiddenWindow );
        }
        m_hiddenWindow.Unlink();
    }
    m_hiddenBackend = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAssetCapture* CWorkbenchCapturePass::GetCapture( void ) const { return m_capture; }
const CORE::CString& CWorkbenchCapturePass::GetCookTarget( void ) const { return m_cookTarget; }
bool CWorkbenchCapturePass::IsHiddenWindowOpen( void ) const { return !m_hiddenWindow.IsNULL(); }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
