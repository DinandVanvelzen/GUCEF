/*
 *  AssetWorkbenchLib: the shared 3D view of the workbench: the viewport form on the render texture of the stage, re-parentable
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

#include "AssetWorkbenchLib_CWorkbenchStageView.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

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

const CORE::CString CWorkbenchStageView::ToggleDisplay = "display";
const CORE::CString CWorkbenchStageView::ToggleLighting = "lighting";
const CORE::CString CWorkbenchStageView::ToggleView = "view";
const CORE::CString CWorkbenchStageView::ToggleGrid = "grid";
const CORE::CString CWorkbenchStageView::ToggleAxes = "axes";
const CORE::CString CWorkbenchStageView::ToggleBounds = "bounds";
const CORE::CString CWorkbenchStageView::ToggleBloom = "bloom";
const CORE::CString CWorkbenchStageView::ToggleBones = "bones";
const CORE::CString CWorkbenchStageView::ToggleCloth = "cloth";
const CORE::CString CWorkbenchStageView::ToggleHair = "hair";
const CORE::CString CWorkbenchStageView::ToggleRigLogic = "riglogic";
const CORE::CString CWorkbenchStageView::ToggleUv = "uv";
const CORE::CString CWorkbenchStageView::ToggleShape = "shape";
const CORE::CString CWorkbenchStageView::ToggleUpAxis = "up";
const CORE::CString CWorkbenchStageView::TogglePlacement = "place";
const CORE::CString CWorkbenchStageView::TogglePresentation = "presentation";
const CORE::CString CWorkbenchStageView::TogglePhotobooth = "photobooth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
MicrosecondsSince( UInt64 startTick )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : ( MT::PrecisionTickCount() - startTick ) * 1000000 / resolution;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchStageView::SToggleSet::SToggleSet( void )
    : toggleIds()
    , skeletonChoiceCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchStageView::CWorkbenchStageView( CIWorkbenchStage& stage, COrbitController& controller )
    : CORE::CObservingNotifier()
    , m_stage( stage )
    , m_controller( controller )
    , m_context( GUCEF_NULL )
    , m_backend( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_chain()
    , m_homeHost( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_parked( false )
    , m_stageBound( false )
    , m_lastMoveTimeInUs( 0 )
    , m_lastBindTimeInUs( 0 )
    , m_bindCount( 0 )
    , m_allToggles()
    , m_toggleSets()
    , m_activeToggleSet()
    , m_cameras()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchStageView::~CWorkbenchStageView()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::Build( GUI::CGUIContext& context, GUI::CWidget& host, CIWorkbenchStageBackend& backend )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_viewport )
        return false;
    m_context = &context;
    m_backend = &backend;
    m_viewport = GUCEF_NEW GUI::CViewportForm( &context );
    if ( !m_viewport->Build( &host ) )
    {
        GUCEF_DELETE m_viewport;
        m_viewport = GUCEF_NULL;
        m_context = GUCEF_NULL;
        m_backend = GUCEF_NULL;
        return false;
    }
    m_homeHost = &host;
    m_host = &host;
    m_parked = false;
    TEventCallback resizedCallback( this, &CWorkbenchStageView::OnSurfaceResized );
    SubscribeTo( m_viewport, GUI::CViewportForm::SurfaceResizedEvent, resizedCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_viewport )
    {
        m_viewport->SetController( GUCEF_NULL );
        if ( m_stageBound && GUCEF_NULL != m_backend && GUCEF_NULL != m_viewport->GetSurface() )
            m_backend->UnbindSurface( *m_viewport->GetSurface() );
        GUCEF_DELETE m_viewport;
        m_viewport = GUCEF_NULL;
    }
    m_chain.Clear();
    m_stageBound = false;
    m_homeHost = GUCEF_NULL;
    m_host = GUCEF_NULL;
    m_context = GUCEF_NULL;
    m_backend = GUCEF_NULL;
    m_parked = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::IsBuilt( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_viewport;
}

/*-------------------------------------------------------------------------*/

GUI::CViewportForm*
CWorkbenchStageView::GetViewport( void ) const
{GUCEF_TRACE;

    return m_viewport;
}

/*-------------------------------------------------------------------------*/

GUI::CViewportControllerChain&
CWorkbenchStageView::GetControllerChain( void )
{GUCEF_TRACE;

    return m_chain;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::MoveTo( GUI::CWidget& host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport )
        return false;
    GUI::CWidget* root = m_viewport->GetRootWidget();
    if ( GUCEF_NULL == root )
        return false;
    const UInt64 start = MT::PrecisionTickCount();
    if ( &host != root->GetParentWidget() )
    {
        if ( !root->SetParentWidget( &host ) )
            return false;
        // it fills the host, below what the host shows over it (banners, empty states)
        root->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        root->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
        // the view goes first: what the host placed over it stays over it
        root->SendToBack();
    }
    root->SetVisibility( true );
    m_host = &host;
    m_parked = false;
    m_lastMoveTimeInUs = MicrosecondsSince( start );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::MoveHome( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_homeHost && MoveTo( *m_homeHost );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::Park( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport || GUCEF_NULL == m_viewport->GetRootWidget() )
        return;
    m_viewport->GetRootWidget()->SetVisibility( false );
    m_parked = true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::IsParked( void ) const
{GUCEF_TRACE;

    return m_parked;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchStageView::GetHost( void ) const
{GUCEF_TRACE;

    return m_host;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchStageView::GetHomeHost( void ) const
{GUCEF_TRACE;

    return m_homeHost;
}

/*-------------------------------------------------------------------------*/

UInt64
CWorkbenchStageView::GetLastMoveTimeInUs( void ) const
{GUCEF_TRACE;

    return m_lastMoveTimeInUs;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::BindStage( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport || GUCEF_NULL == m_viewport->GetSurface() || GUCEF_NULL == m_backend )
        return;
    UInt32 width = 0, height = 0;
    m_viewport->GetSurfaceSize( width, height );
    if ( 0 == width || 0 == height )
        return;
    const UInt64 start = MT::PrecisionTickCount();
    if ( !m_stage.Resize( width, height ) )
        return;
    m_stageBound = m_backend->BindStageToSurface( *m_viewport->GetSurface(), m_stage, GUI::CRect( 0, 0, (Int32) width, (Int32) height ) );
    m_stage.ApplyController( m_controller );
    m_stage.MarkDirty();
    m_lastBindTimeInUs = MicrosecondsSince( start );
    ++m_bindCount;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::IsStageBound( void ) const
{GUCEF_TRACE;

    return m_stageBound;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::IsDrawing( void ) const
{GUCEF_TRACE;

    // a view on a page that is not shown (such as the Image page) is still drawn: what the stage holds
    // is read from its render texture (thumbnails); a parked view is not
    return m_stageBound && !m_parked && GUCEF_NULL != m_viewport;
}

/*-------------------------------------------------------------------------*/

UInt64
CWorkbenchStageView::GetLastBindTimeInUs( void ) const
{GUCEF_TRACE;

    return m_lastBindTimeInUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchStageView::GetBindCount( void ) const
{GUCEF_TRACE;

    return m_bindCount;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::SetToggles( const GUI::CViewportForm::TToggleVector& toggles )
{GUCEF_TRACE;

    m_allToggles = toggles;
    ShowToggles();
}

/*-------------------------------------------------------------------------*/

const GUI::CViewportForm::TToggleVector&
CWorkbenchStageView::GetAllToggles( void ) const
{GUCEF_TRACE;

    return m_allToggles;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::SetToggleSet( const CORE::CString& providerId, const TToggleSet& toggleSet )
{GUCEF_TRACE;

    if ( providerId.IsNULLOrEmpty() )
        return false;
    m_toggleSets[ providerId ] = toggleSet;
    if ( providerId == m_activeToggleSet )
        ShowToggles();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::RemoveToggleSet( const CORE::CString& providerId )
{GUCEF_TRACE;

    TToggleSetMap::iterator i = m_toggleSets.find( providerId );
    if ( i == m_toggleSets.end() )
        return false;
    m_toggleSets.erase( i );
    if ( providerId == m_activeToggleSet )
    {
        m_activeToggleSet.Clear();
        ShowToggles();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::HasToggleSet( const CORE::CString& providerId ) const
{GUCEF_TRACE;

    return m_toggleSets.find( providerId ) != m_toggleSets.end();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::SetActiveToggleSet( const CORE::CString& providerId )
{GUCEF_TRACE;

    if ( !providerId.IsNULLOrEmpty() && !HasToggleSet( providerId ) )
        return false;
    if ( providerId == m_activeToggleSet )
        return true;
    m_activeToggleSet = providerId;
    ShowToggles();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStageView::GetActiveToggleSet( void ) const
{GUCEF_TRACE;

    return m_activeToggleSet;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::KeepCamera( const CORE::CString& providerId, const CORE::CString& assetPath )
{GUCEF_TRACE;

    SKeptCamera& kept = m_cameras[ providerId ];
    kept.assetPath = assetPath;
    kept.state = m_controller.GetState();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::RestoreCamera( const CORE::CString& providerId, const CORE::CString& assetPath )
{GUCEF_TRACE;

    TKeptCameraMap::const_iterator i = m_cameras.find( providerId );
    if ( i == m_cameras.end() || assetPath.IsNULLOrEmpty() || (*i).second.assetPath != assetPath )
        return false;
    const COrbitController::SCameraState& state = (*i).second.state;
    m_controller.SetTarget( state.target );
    m_controller.SetAngles( state.yaw, state.pitch );
    m_controller.SetDistance( state.distance );
    m_stage.ApplyController( m_controller );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageView::HasKeptCamera( const CORE::CString& providerId, const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    TKeptCameraMap::const_iterator i = m_cameras.find( providerId );
    return i != m_cameras.end() && !assetPath.IsNULLOrEmpty() && (*i).second.assetPath == assetPath;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::FrameCamera( void )
{GUCEF_TRACE;

    m_controller.Frame();
    m_stage.ApplyController( m_controller );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::FilterToggles( const GUI::CViewportForm::TToggleVector& toggles, const TToggleSet& toggleSet, GUI::CViewportForm::TToggleVector& shown )
{GUCEF_TRACE;

    shown.clear();
    for ( size_t i=0; i<toggles.size(); ++i )
    {
        const GUI::CViewportForm::TToggle& toggle = toggles[ i ];
        bool wanted = toggleSet.toggleIds.empty();
        for ( size_t t=0; t<toggleSet.toggleIds.size() && !wanted; ++t )
            wanted = toggleSet.toggleIds[ t ] == toggle.id;
        if ( !wanted )
            continue;
        shown.push_back( toggle );
        if ( ToggleBones == toggle.id && toggleSet.skeletonChoiceCount > 0 && (size_t) toggleSet.skeletonChoiceCount < toggle.choices.size() )
        {
            // the first choices keep their indices; a choice beyond them shows as the last one that is kept
            GUI::CViewportForm::TToggle& skeleton = shown.back();
            skeleton.choices.resize( (size_t) toggleSet.skeletonChoiceCount );
            if ( skeleton.choice >= toggleSet.skeletonChoiceCount )
                skeleton.choice = toggleSet.skeletonChoiceCount - 1;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::ShowToggles( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_viewport )
        return;
    // what the toggles of the set shown now say (the user or the application changed them) is the state of the full tool bar
    const GUI::CViewportForm::TToggleVector& shownNow = m_viewport->GetToggles();
    for ( size_t s=0; s<shownNow.size(); ++s )
    {
        for ( size_t a=0; a<m_allToggles.size(); ++a )
        {
            if ( m_allToggles[ a ].id != shownNow[ s ].id )
                continue;
            m_allToggles[ a ].checked = shownNow[ s ].checked;
            if ( shownNow[ s ].choice >= 0 && shownNow[ s ].choices.size() == m_allToggles[ a ].choices.size() )
                m_allToggles[ a ].choice = shownNow[ s ].choice;
            break;
        }
    }
    TToggleSetMap::const_iterator i = m_toggleSets.find( m_activeToggleSet );
    if ( m_activeToggleSet.IsNULLOrEmpty() || i == m_toggleSets.end() )
    {
        m_viewport->SetToggles( m_allToggles );
        return;
    }
    GUI::CViewportForm::TToggleVector shown;
    FilterToggles( m_allToggles, (*i).second, shown );
    m_viewport->SetToggles( shown );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageView::OnSurfaceResized( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    BindStage();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStageView::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchStageView";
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
