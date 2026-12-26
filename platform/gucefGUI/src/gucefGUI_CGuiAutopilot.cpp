/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CINPUTMODALITYTRACKER_H
#include "gucefGUI_CInputModalityTracker.h"
#define GUCEF_GUI_CINPUTMODALITYTRACKER_H
#endif /* GUCEF_GUI_CINPUTMODALITYTRACKER_H ? */

#include "gucefGUI_CGuiAutopilot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CGuiAutopilot::StepStartedEvent = "GUCEF::GUI::CGuiAutopilot::StepStartedEvent";
const CORE::CEvent CGuiAutopilot::StepCompletedEvent = "GUCEF::GUI::CGuiAutopilot::StepCompletedEvent";
const CORE::CEvent CGuiAutopilot::StepFailedEvent = "GUCEF::GUI::CGuiAutopilot::StepFailedEvent";
const CORE::CEvent CGuiAutopilot::ChoreographyCompletedEvent = "GUCEF::GUI::CGuiAutopilot::ChoreographyCompletedEvent";
const CORE::CEvent CGuiAutopilot::ChoreographyAbortedEvent = "GUCEF::GUI::CGuiAutopilot::ChoreographyAbortedEvent";

static const Float64 AUTOPILOT_CLICK_HOLD_MS = 40.0;
static const Float64 AUTOPILOT_DOUBLE_CLICK_GAP_MS = 60.0;
static const Float64 AUTOPILOT_KEY_HOLD_MS = 30.0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CInputPreviewAdapter IMPLEMENTATION                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiAutopilot::CInputPreviewAdapter::CInputPreviewAdapter( CGuiAutopilot& owner )
    : m_owner( owner )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::CInputPreviewAdapter::PreviewMouseMove( Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( m_owner.m_injectingSynthetic || m_owner.m_state != STATE_PLAYING )
        return false;

    m_owner.m_lastRealPointerX = x;
    m_owner.m_lastRealPointerY = y;
    m_owner.m_hasRealPointerPos = true;

    return !m_owner.m_settings.IsPointInPassthroughRect( x, y );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::CInputPreviewAdapter::PreviewMouseButton( TMouseButton button, bool down )
{GUCEF_TRACE;

    (void) button;
    (void) down;

    if ( m_owner.m_injectingSynthetic || m_owner.m_state != STATE_PLAYING )
        return false;

    const Int32 px = m_owner.m_hasRealPointerPos ? m_owner.m_lastRealPointerX :
                     ( GUCEF_NULL != m_owner.m_context ? m_owner.m_context->GetPointerX() : 0 );
    const Int32 py = m_owner.m_hasRealPointerPos ? m_owner.m_lastRealPointerY :
                     ( GUCEF_NULL != m_owner.m_context ? m_owner.m_context->GetPointerY() : 0 );

    return !m_owner.m_settings.IsPointInPassthroughRect( px, py );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::CInputPreviewAdapter::PreviewMouseWheel( Int32 delta )
{GUCEF_TRACE;

    (void) delta;

    if ( m_owner.m_injectingSynthetic || m_owner.m_state != STATE_PLAYING )
        return false;

    const Int32 px = m_owner.m_hasRealPointerPos ? m_owner.m_lastRealPointerX :
                     ( GUCEF_NULL != m_owner.m_context ? m_owner.m_context->GetPointerX() : 0 );
    const Int32 py = m_owner.m_hasRealPointerPos ? m_owner.m_lastRealPointerY :
                     ( GUCEF_NULL != m_owner.m_context ? m_owner.m_context->GetPointerY() : 0 );

    return !m_owner.m_settings.IsPointInPassthroughRect( px, py );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::CInputPreviewAdapter::PreviewKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers )
{GUCEF_TRACE;

    (void) modifiers;

    if ( m_owner.m_injectingSynthetic || m_owner.m_state != STATE_PLAYING )
        return false;

    if ( m_owner.m_settings.IsPauseKey( keyCode ) )
    {
        if ( down )
            m_owner.RequestPause();
        return false;
    }

    if ( m_owner.m_settings.IsKeyAllowed( keyCode ) )
        return false;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::CInputPreviewAdapter::PreviewText( const CString& text )
{GUCEF_TRACE;

    (void) text;

    if ( m_owner.m_injectingSynthetic || m_owner.m_state != STATE_PLAYING )
        return false;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CGuiAutopilot IMPLEMENTATION                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CGuiAutopilot::RegisterEvents( void )
{GUCEF_TRACE;

    StepStartedEvent.Initialize();
    StepCompletedEvent.Initialize();
    StepFailedEvent.Initialize();
    ChoreographyCompletedEvent.Initialize();
    ChoreographyAbortedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CGuiAutopilot::CGuiAutopilot( void )
    : CORE::CObservingNotifier()
    , m_context( GUCEF_NULL )
    , m_pulseGenerator()
    , m_modalityTracker( GUCEF_NULL )
    , m_annotationPresenter( GUCEF_NULL )
    , m_callbackHandler( GUCEF_NULL )
    , m_settings()
    , m_defaultLocator()
    , m_locators()
    , m_valueGestures()
    , m_fittsModel()
    , m_linearModel()
    , m_pointer()
    , m_typing()
    , m_previewAdapter( *this )
    , m_previewRegistered( false )
    , m_injectingSynthetic( false )
    , m_lastRealPointerX( 0 )
    , m_lastRealPointerY( 0 )
    , m_hasRealPointerPos( false )
    , m_state( STATE_IDLE )
    , m_choreography()
    , m_currentStepIndex( 0 )
    , m_inlineSteps()
    , m_inlineStepIndex( 0 )
    , m_executingInline( false )
    , m_stepStartedEmitted( false )
    , m_pauseRequested( false )
    , m_phase( PHASE_BEGIN )
    , m_phaseElapsedMs( 0.0 )
    , m_pulseResidualMs( 0.0 )
    , m_actionSubStage( 0 )
    , m_mouseButtonHeld( MOUSEBUTTON_NONE )
    , m_annotationShown( false )
    , m_bringIntoViewAttempted( false )
    , m_targetWidth( 1 )
    , m_lastFailureReason()
{GUCEF_TRACE;

    RegisterEvents();
    UpdateMotionModel();
}

/*-------------------------------------------------------------------------*/

CGuiAutopilot::~CGuiAutopilot()
{GUCEF_TRACE;

    ReleaseHeldMouseButton();
    if ( m_annotationShown && GUCEF_NULL != m_annotationPresenter )
    {
        m_annotationPresenter->HideAnnotation();
        m_annotationShown = false;
    }
    UnregisterPreview();
    if ( !m_pulseGenerator.IsNULL() )
    {
        UnsubscribeFrom( m_pulseGenerator.GetPointerAlways() );
        m_pulseGenerator.Unlink();
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetContext( CGUIContext* context )
{GUCEF_TRACE;

    if ( m_context == context )
        return;

    ReleaseHeldMouseButton();
    UnregisterPreview();
    m_context = context;
    m_defaultLocator.SetContext( context );
    m_hasRealPointerPos = false;
    if ( m_state == STATE_PLAYING )
        RegisterPreview();
}

/*-------------------------------------------------------------------------*/

CGUIContext*
CGuiAutopilot::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    if ( !m_pulseGenerator.IsNULL() )
        UnsubscribeFrom( m_pulseGenerator.GetPointerAlways() );

    m_pulseGenerator = pulseGenerator;

    if ( !m_pulseGenerator.IsNULL() )
    {
        TEventCallback callback( this, &CGuiAutopilot::OnPulse );
        SubscribeTo( m_pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, callback );
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetInputModalityTracker( CInputModalityTracker* tracker )
{GUCEF_TRACE;

    m_modalityTracker = tracker;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetAnnotationPresenter( CIGuiAnnotationPresenter* presenter )
{GUCEF_TRACE;

    m_annotationPresenter = presenter;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetCallbackHandler( CCallbackHandler* handler )
{GUCEF_TRACE;

    m_callbackHandler = handler;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetSettings( const CGuiAutopilotSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    UpdateMotionModel();
}

/*-------------------------------------------------------------------------*/

const CGuiAutopilotSettings&
CGuiAutopilot::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CGuiAutopilotSettings&
CGuiAutopilot::GetSettings( void )
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetSpeedMultiplier( Float32 speedMultiplier )
{GUCEF_TRACE;

    m_settings.m_speedMultiplier = speedMultiplier > 0.0f ? speedMultiplier : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SetSkipPresentation( bool skipPresentation )
{GUCEF_TRACE;

    m_settings.m_skipPresentation = skipPresentation;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::AddLocator( CIGuiTargetLocator* locator )
{GUCEF_TRACE;

    if ( GUCEF_NULL == locator )
        return;
    for ( UInt32 i = 0; i < (UInt32) m_locators.size(); ++i )
    {
        if ( m_locators[ i ] == locator )
            return;
    }
    m_locators.push_back( locator );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::RemoveLocator( CIGuiTargetLocator* locator )
{GUCEF_TRACE;

    for ( TLocatorVector::iterator i = m_locators.begin(); i != m_locators.end(); ++i )
    {
        if ( ( *i ) == locator )
        {
            m_locators.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::AddValueGesture( CIGuiValueGesture* gesture )
{GUCEF_TRACE;

    if ( GUCEF_NULL == gesture )
        return;
    for ( UInt32 i = 0; i < (UInt32) m_valueGestures.size(); ++i )
    {
        if ( m_valueGestures[ i ] == gesture )
            return;
    }
    m_valueGestures.push_back( gesture );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::RemoveValueGesture( CIGuiValueGesture* gesture )
{GUCEF_TRACE;

    for ( TGestureVector::iterator i = m_valueGestures.begin(); i != m_valueGestures.end(); ++i )
    {
        if ( ( *i ) == gesture )
        {
            m_valueGestures.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::RegisterPreview( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_context && !m_previewRegistered )
    {
        m_context->AddInputPreview( &m_previewAdapter );
        m_previewRegistered = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::UnregisterPreview( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_context && m_previewRegistered )
    {
        m_context->RemoveInputPreview( &m_previewAdapter );
    }
    m_previewRegistered = false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::UpdateMotionModel( void )
{GUCEF_TRACE;

    if ( m_settings.m_motionModelKind == CGuiAutopilotSettings::MOTIONMODEL_LINEAR )
        m_pointer.SetMotionModel( &m_linearModel );
    else
        m_pointer.SetMotionModel( &m_fittsModel );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::OnPulse( CORE::CNotifier* notifier    ,
                        const CORE::CEvent& eventId  ,
                        CORE::CICloneable* eventData )
{GUCEF_TRACE;

    (void) notifier;
    (void) eventId;

    if ( m_state != STATE_PLAYING || GUCEF_NULL == eventData )
        return;

    CORE::CPulseData* pulseData = static_cast< CORE::CPulseData* >( eventData );
    m_pulseResidualMs += pulseData->GetUpdateDeltaInMilliSecs();
    if ( m_pulseResidualMs >= 1.0 )
    {
        const UInt32 wholeMs = (UInt32) m_pulseResidualMs;
        m_pulseResidualMs -= (Float64) wholeMs;
        Step( wholeMs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::Start( const CGuiChoreography& choreography )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return false;

    ReleaseHeldMouseButton();
    if ( m_annotationShown && GUCEF_NULL != m_annotationPresenter )
    {
        m_annotationPresenter->HideAnnotation();
        m_annotationShown = false;
    }

    UpdateMotionModel();
    m_pointer.CancelMove();
    m_pointer.SetPosition( m_context->GetPointerX(), m_context->GetPointerY() );
    m_typing.Cancel();

    m_choreography = choreography;
    m_currentStepIndex = 0;
    m_inlineSteps.Clear();
    m_inlineStepIndex = 0;
    m_executingInline = false;
    m_stepStartedEmitted = false;
    m_pauseRequested = false;
    m_phase = PHASE_BEGIN;
    m_phaseElapsedMs = 0.0;
    m_pulseResidualMs = 0.0;
    m_actionSubStage = 0;
    m_bringIntoViewAttempted = false;
    m_lastFailureReason.Clear();

    if ( m_choreography.GetStepCount() == 0 )
    {
        m_state = STATE_COMPLETED;
        UnregisterPreview();
        NotifyObservers( ChoreographyCompletedEvent );
        return true;
    }

    m_state = STATE_PLAYING;
    RegisterPreview();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::RequestPause( void )
{GUCEF_TRACE;

    if ( m_state == STATE_PLAYING )
        m_pauseRequested = true;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::Resume( void )
{GUCEF_TRACE;

    if ( m_state != STATE_PAUSED )
        return;

    m_pauseRequested = false;
    m_state = STATE_PLAYING;
    RegisterPreview();
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::Abort( void )
{GUCEF_TRACE;

    if ( m_state != STATE_PLAYING && m_state != STATE_PAUSED )
        return;

    ReleaseHeldMouseButton();
    if ( m_annotationShown && GUCEF_NULL != m_annotationPresenter )
    {
        m_annotationPresenter->HideAnnotation();
        m_annotationShown = false;
    }

    m_pointer.CancelMove();
    m_typing.Cancel();
    m_executingInline = false;
    m_inlineSteps.Clear();
    m_inlineStepIndex = 0;
    m_pauseRequested = false;
    m_state = STATE_ABORTED;
    UnregisterPreview();
    NotifyObservers( ChoreographyAbortedEvent );
}

/*-------------------------------------------------------------------------*/

CGuiAutopilot::TState
CGuiAutopilot::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiAutopilot::GetCurrentStepIndex( void ) const
{GUCEF_TRACE;

    return m_currentStepIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiAutopilot::GetStepCount( void ) const
{GUCEF_TRACE;

    return m_choreography.GetStepCount();
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::IsPauseRequested( void ) const
{GUCEF_TRACE;

    return m_pauseRequested;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiAutopilot::GetLastFailureReason( void ) const
{GUCEF_TRACE;

    return m_lastFailureReason;
}

/*-------------------------------------------------------------------------*/

const CSyntheticPointer&
CGuiAutopilot::GetSyntheticPointer( void ) const
{GUCEF_TRACE;

    return m_pointer;
}

/*-------------------------------------------------------------------------*/

Float32
CGuiAutopilot::EffectiveSpeed( void ) const
{GUCEF_TRACE;

    return m_settings.m_speedMultiplier > 0.0f ? m_settings.m_speedMultiplier : 1.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiAutopilot::EffectiveTimeoutMs( const CGuiChoreographyStep& step ) const
{GUCEF_TRACE;

    return step.GetTimeoutMs() > 0 ? step.GetTimeoutMs() : m_settings.m_defaultWaitTimeoutMs;
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::LocateTarget( const CGuiTarget& target, bool allowBringIntoView, CRect& rectOut, bool& visibleOut )
{GUCEF_TRACE;

    rectOut = CRect();
    visibleOut = false;

    if ( target.GetKind() == CGuiTarget::TARGETKIND_POINT )
    {
        rectOut = CRect( target.GetPointX(), target.GetPointY(), 1, 1 );
        visibleOut = true;
        return true;
    }

    if ( target.GetKind() == CGuiTarget::TARGETKIND_NONE )
        return false;

    CIGuiTargetLocator* matched = GUCEF_NULL;
    if ( target.GetKind() == CGuiTarget::TARGETKIND_WIDGET_PATH )
    {
        matched = &m_defaultLocator;
    }
    else if ( target.GetKind() == CGuiTarget::TARGETKIND_LOCATOR_KEY )
    {
        const CString& scheme = target.GetScheme();
        for ( UInt32 i = 0; i < (UInt32) m_locators.size(); ++i )
        {
            if ( m_locators[ i ]->CanLocate( scheme ) )
            {
                matched = m_locators[ i ];
                break;
            }
        }
        if ( GUCEF_NULL == matched && m_defaultLocator.CanLocate( scheme ) )
            matched = &m_defaultLocator;
    }

    if ( GUCEF_NULL == matched )
        return false;

    if ( !matched->Locate( target, rectOut, visibleOut ) )
        return false;

    if ( !visibleOut && allowBringIntoView && !m_bringIntoViewAttempted )
    {
        m_bringIntoViewAttempted = true;
        if ( matched->BringIntoView( target ) )
            matched->Locate( target, rectOut, visibleOut );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::ComputeAnchorPoint( const CRect& rect, const CGuiTarget& target, Int32& outX, Int32& outY ) const
{GUCEF_TRACE;

    if ( target.GetKind() == CGuiTarget::TARGETKIND_POINT )
    {
        outX = target.GetPointX();
        outY = target.GetPointY();
        return true;
    }

    if ( rect.width <= 0 || rect.height <= 0 )
    {
        outX = rect.left;
        outY = rect.top;
        return false;
    }

    Int32 ax = rect.left + (Int32) ( (Float32) rect.width * target.GetAnchorX() );
    Int32 ay = rect.top + (Int32) ( (Float32) rect.height * target.GetAnchorY() );
    if ( ax >= rect.Right() )
        ax = rect.Right() - 1;
    if ( ay >= rect.Bottom() )
        ay = rect.Bottom() - 1;
    if ( ax < rect.left )
        ax = rect.left;
    if ( ay < rect.top )
        ay = rect.top;
    outX = ax;
    outY = ay;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::ResolveTargetPoint( const CGuiTarget& target, Int32& outX, Int32& outY, UInt32& outWidth, bool& visibleOut )
{GUCEF_TRACE;

    CRect rect;
    if ( !LocateTarget( target, true, rect, visibleOut ) )
        return false;

    outWidth = rect.width > 0 ? (UInt32) rect.width : 1u;
    ComputeAnchorPoint( rect, target, outX, outY );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilot::IsWaitConditionMet( const CGuiChoreographyStep& step )
{GUCEF_TRACE;

    switch ( step.GetConditionKind() )
    {
        case CGuiChoreographyStep::WAITCOND_TARGET_VISIBLE:
        {
            CRect rect;
            bool visible = false;
            return LocateTarget( step.GetTarget(), false, rect, visible ) && visible;
        }
        case CGuiChoreographyStep::WAITCOND_FORM_OPEN:
        {
            if ( GUCEF_NULL == m_context )
                return false;
            const CGUIContext::TWidgetVector& roots = m_context->GetRootWidgets();
            for ( UInt32 i = 0; i < (UInt32) roots.size(); ++i )
            {
                if ( roots[ i ]->GetName() == step.GetConditionParam() && roots[ i ]->IsEffectivelyVisible() )
                    return true;
            }
            return false;
        }
        case CGuiChoreographyStep::WAITCOND_CUSTOM:
        default:
        {
            if ( GUCEF_NULL == m_callbackHandler )
                return false;
            return m_callbackHandler->EvaluateWaitCondition( step.GetConditionParam(), step );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SendSyntheticMouseMove( Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;

    m_injectingSynthetic = true;
    m_context->InjectMouseMove( x, y );
    m_injectingSynthetic = false;

    if ( GUCEF_NULL != m_modalityTracker )
        m_modalityTracker->NoteInput( INPUTMODALITY_MOUSE );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SendSyntheticMouseButton( TMouseButton button, bool down )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;

    m_injectingSynthetic = true;
    m_context->InjectMouseButton( button, down );
    m_injectingSynthetic = false;

    if ( down )
        m_mouseButtonHeld = button;
    else if ( m_mouseButtonHeld == button )
        m_mouseButtonHeld = MOUSEBUTTON_NONE;

    if ( GUCEF_NULL != m_modalityTracker )
        m_modalityTracker->NoteInput( INPUTMODALITY_MOUSE );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SendSyntheticMouseWheel( Int32 delta )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;

    m_injectingSynthetic = true;
    m_context->InjectMouseWheel( delta );
    m_injectingSynthetic = false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SendSyntheticKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;

    m_injectingSynthetic = true;
    m_context->InjectKey( keyCode, down, modifiers );
    m_injectingSynthetic = false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::SendSyntheticText( const CString& text )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context || text.IsNULLOrEmpty() )
        return;

    m_injectingSynthetic = true;
    m_context->InjectText( text );
    m_injectingSynthetic = false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::ReleaseHeldMouseButton( void )
{GUCEF_TRACE;

    if ( m_mouseButtonHeld != MOUSEBUTTON_NONE && GUCEF_NULL != m_context )
    {
        TMouseButton held = m_mouseButtonHeld;
        m_mouseButtonHeld = MOUSEBUTTON_NONE;
        m_injectingSynthetic = true;
        m_context->InjectMouseButton( held, false );
        m_injectingSynthetic = false;
    }
    m_mouseButtonHeld = MOUSEBUTTON_NONE;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::FailCurrentStep( const CString& reason )
{GUCEF_TRACE;

    ReleaseHeldMouseButton();
    if ( m_annotationShown && GUCEF_NULL != m_annotationPresenter )
    {
        m_annotationPresenter->HideAnnotation();
        m_annotationShown = false;
    }

    m_pointer.CancelMove();
    m_typing.Cancel();
    m_executingInline = false;
    m_inlineSteps.Clear();
    m_inlineStepIndex = 0;
    m_lastFailureReason = reason;
    m_state = STATE_FAILED;
    UnregisterPreview();

    CORE::TCloneableString data( reason );
    NotifyObservers( StepFailedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::CompleteSubStep( void )
{GUCEF_TRACE;

    ReleaseHeldMouseButton();
    m_pointer.CancelMove();
    m_typing.Cancel();
    m_phase = PHASE_BEGIN;
    m_phaseElapsedMs = 0.0;
    m_actionSubStage = 0;
    m_bringIntoViewAttempted = false;

    ++m_inlineStepIndex;
    if ( m_inlineStepIndex >= m_inlineSteps.GetStepCount() )
    {
        m_executingInline = false;
        m_inlineSteps.Clear();
        m_inlineStepIndex = 0;
        CompleteCurrentStep();
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::CompleteCurrentStep( void )
{GUCEF_TRACE;

    ReleaseHeldMouseButton();
    if ( m_annotationShown && GUCEF_NULL != m_annotationPresenter )
    {
        m_annotationPresenter->HideAnnotation();
        m_annotationShown = false;
    }

    m_pointer.CancelMove();
    m_typing.Cancel();
    m_phase = PHASE_BEGIN;
    m_phaseElapsedMs = 0.0;
    m_actionSubStage = 0;
    m_bringIntoViewAttempted = false;
    m_stepStartedEmitted = false;

    const UInt32 completedIndex = m_currentStepIndex;
    ++m_currentStepIndex;

    CORE::TCloneableUInt32 data( completedIndex );
    NotifyObservers( StepCompletedEvent, &data );

    if ( m_state != STATE_PLAYING )
        return;

    if ( m_currentStepIndex >= m_choreography.GetStepCount() )
    {
        m_pauseRequested = false;
        m_state = STATE_COMPLETED;
        UnregisterPreview();
        NotifyObservers( ChoreographyCompletedEvent );
        return;
    }

    if ( m_pauseRequested )
    {
        m_pauseRequested = false;
        m_state = STATE_PAUSED;
        UnregisterPreview();
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::Step( UInt32 deltaMs )
{GUCEF_TRACE;

    if ( m_state != STATE_PLAYING || GUCEF_NULL == m_context )
        return;

    if ( m_currentStepIndex >= m_choreography.GetStepCount() )
    {
        m_state = STATE_COMPLETED;
        UnregisterPreview();
        NotifyObservers( ChoreographyCompletedEvent );
        return;
    }

    if ( !m_stepStartedEmitted )
    {
        m_stepStartedEmitted = true;
        CORE::TCloneableUInt32 data( m_currentStepIndex );
        NotifyObservers( StepStartedEvent, &data );
        if ( m_state != STATE_PLAYING )
            return;
    }

    if ( m_executingInline && m_inlineStepIndex < m_inlineSteps.GetStepCount() )
    {
        TickActiveStep( m_inlineSteps.GetStep( m_inlineStepIndex ), true, deltaMs );
    }
    else
    {
        TickActiveStep( m_choreography.GetStep( m_currentStepIndex ), false, deltaMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilot::TickActiveStep( const CGuiChoreographyStep& step, bool isInlineSubStep, UInt32 deltaMs )
{GUCEF_TRACE;

    const Float32 speed = EffectiveSpeed();
    const bool skip = m_settings.m_skipPresentation;
    const UInt32 seed = m_choreography.GetSeed() ^ ( ( m_currentStepIndex + 1u ) * 2654435761u );

    switch ( step.GetType() )
    {
        case CGuiChoreographyStep::STEP_NONE:
        {
            if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
            return;
        }

        case CGuiChoreographyStep::STEP_MOVE_TO:
        case CGuiChoreographyStep::STEP_CLICK:
        case CGuiChoreographyStep::STEP_DOUBLE_CLICK:
        case CGuiChoreographyStep::STEP_RIGHT_CLICK:
        {
            if ( m_phase == PHASE_BEGIN || m_phase == PHASE_WAIT_TARGET )
            {
                if ( m_phase == PHASE_BEGIN )
                {
                    m_phase = PHASE_WAIT_TARGET;
                    m_phaseElapsedMs = 0.0;
                    m_bringIntoViewAttempted = false;
                }
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_targetWidth = tw;
                    m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                    m_phase = PHASE_MOVING;
                    m_phaseElapsedMs = 0.0;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                    {
                        FailCurrentStep( "Target could not be resolved before timeout" );
                    }
                    return;
                }
            }

            if ( m_phase == PHASE_MOVING )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );

                if ( !m_pointer.IsMoving() )
                {
                    if ( step.GetType() == CGuiChoreographyStep::STEP_MOVE_TO )
                    {
                        if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                        return;
                    }
                    m_phase = PHASE_ACTING;
                    m_phaseElapsedMs = 0.0;
                    m_actionSubStage = 0;
                }
                else
                {
                    return;
                }
            }

            if ( m_phase == PHASE_ACTING )
            {
                const TMouseButton button = ( step.GetType() == CGuiChoreographyStep::STEP_RIGHT_CLICK )
                                                ? MOUSEBUTTON_RIGHT
                                                : MOUSEBUTTON_LEFT;

                if ( skip )
                {
                    SendSyntheticMouseButton( button, true );
                    SendSyntheticMouseButton( button, false );
                    if ( step.GetType() == CGuiChoreographyStep::STEP_DOUBLE_CLICK )
                    {
                        SendSyntheticMouseButton( button, true );
                        SendSyntheticMouseButton( button, false );
                    }
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                    return;
                }

                if ( m_actionSubStage == 0 )
                {
                    SendSyntheticMouseButton( button, true );
                    m_actionSubStage = 1;
                    m_phaseElapsedMs = 0.0;
                    return;
                }

                m_phaseElapsedMs += (Float64) deltaMs;
                const Float64 holdMs = AUTOPILOT_CLICK_HOLD_MS / (Float64) speed;
                const Float64 gapMs = AUTOPILOT_DOUBLE_CLICK_GAP_MS / (Float64) speed;

                if ( m_actionSubStage == 1 && m_phaseElapsedMs >= holdMs )
                {
                    SendSyntheticMouseButton( button, false );
                    if ( step.GetType() != CGuiChoreographyStep::STEP_DOUBLE_CLICK )
                    {
                        if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                        return;
                    }
                    m_actionSubStage = 2;
                    m_phaseElapsedMs = 0.0;
                    return;
                }

                if ( m_actionSubStage == 2 && m_phaseElapsedMs >= gapMs )
                {
                    SendSyntheticMouseButton( button, true );
                    m_actionSubStage = 3;
                    m_phaseElapsedMs = 0.0;
                    return;
                }

                if ( m_actionSubStage == 3 && m_phaseElapsedMs >= holdMs )
                {
                    SendSyntheticMouseButton( button, false );
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                    return;
                }
            }
            return;
        }

        case CGuiChoreographyStep::STEP_DRAG:
        {
            if ( m_phase == PHASE_BEGIN || m_phase == PHASE_WAIT_TARGET )
            {
                if ( m_phase == PHASE_BEGIN )
                {
                    m_phase = PHASE_WAIT_TARGET;
                    m_phaseElapsedMs = 0.0;
                    m_bringIntoViewAttempted = false;
                }
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                    m_phase = PHASE_MOVING;
                    m_phaseElapsedMs = 0.0;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                        FailCurrentStep( "Drag source target could not be resolved before timeout" );
                    return;
                }
            }

            if ( m_phase == PHASE_MOVING )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );

                if ( !m_pointer.IsMoving() )
                {
                    SendSyntheticMouseButton( MOUSEBUTTON_LEFT, true );
                    m_phase = PHASE_SECONDARY_WAIT;
                    m_phaseElapsedMs = 0.0;
                    m_bringIntoViewAttempted = false;
                }
                else
                {
                    return;
                }
            }

            if ( m_phase == PHASE_SECONDARY_WAIT )
            {
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetSecondaryTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_pointer.PlanMoveTo( tx, ty, tw, seed ^ 0x9E3779B9u, speed, skip );
                    m_phase = PHASE_SECONDARY_MOVE;
                    m_phaseElapsedMs = 0.0;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                        FailCurrentStep( "Drag destination target could not be resolved before timeout" );
                    return;
                }
            }

            if ( m_phase == PHASE_SECONDARY_MOVE )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );

                if ( !m_pointer.IsMoving() )
                {
                    SendSyntheticMouseButton( MOUSEBUTTON_LEFT, false );
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                }
            }
            return;
        }

        case CGuiChoreographyStep::STEP_WHEEL:
        {
            if ( step.GetTarget().GetKind() != CGuiTarget::TARGETKIND_NONE )
            {
                if ( m_phase == PHASE_BEGIN || m_phase == PHASE_WAIT_TARGET )
                {
                    if ( m_phase == PHASE_BEGIN )
                    {
                        m_phase = PHASE_WAIT_TARGET;
                        m_phaseElapsedMs = 0.0;
                        m_bringIntoViewAttempted = false;
                    }
                    Int32 tx = 0, ty = 0;
                    UInt32 tw = 1;
                    bool visible = false;
                    if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                    {
                        m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                        m_phase = PHASE_MOVING;
                    }
                    else
                    {
                        m_phaseElapsedMs += (Float64) deltaMs;
                        if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                            FailCurrentStep( "Wheel target could not be resolved before timeout" );
                        return;
                    }
                }
                if ( m_phase == PHASE_MOVING )
                {
                    Int32 px = 0, py = 0;
                    if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                        SendSyntheticMouseMove( px, py );
                    if ( m_pointer.IsMoving() )
                        return;
                }
            }
            SendSyntheticMouseWheel( step.GetDelta() );
            if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
            return;
        }

        case CGuiChoreographyStep::STEP_TYPE_TEXT:
        {
            if ( m_phase == PHASE_BEGIN )
            {
                if ( step.GetTarget().GetKind() != CGuiTarget::TARGETKIND_NONE )
                {
                    m_phase = PHASE_WAIT_TARGET;
                    m_phaseElapsedMs = 0.0;
                    m_bringIntoViewAttempted = false;
                }
                else
                {
                    if ( step.GetReplaceExisting() )
                    {
                        SendSyntheticKey( INPUT::KEYCODE_A, true, INPUT::KEYMOD_CTRL );
                        SendSyntheticKey( INPUT::KEYCODE_A, false, INPUT::KEYMOD_CTRL );
                        if ( step.GetText().IsNULLOrEmpty() )
                        {
                            SendSyntheticKey( INPUT::KEYCODE_BACK, true, 0 );
                            SendSyntheticKey( INPUT::KEYCODE_BACK, false, 0 );
                        }
                    }
                    m_typing.Begin( step.GetText(), seed, speed, skip, step.GetReplaceExisting() );
                    m_phase = PHASE_ACTING;
                }
            }

            if ( m_phase == PHASE_WAIT_TARGET )
            {
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                    m_phase = PHASE_MOVING;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                        FailCurrentStep( "TypeText target could not be resolved before timeout" );
                    return;
                }
            }

            if ( m_phase == PHASE_MOVING )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );
                if ( m_pointer.IsMoving() )
                    return;

                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, true );
                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, false );
                if ( step.GetReplaceExisting() )
                {
                    SendSyntheticKey( INPUT::KEYCODE_A, true, INPUT::KEYMOD_CTRL );
                    SendSyntheticKey( INPUT::KEYCODE_A, false, INPUT::KEYMOD_CTRL );
                    if ( step.GetText().IsNULLOrEmpty() )
                    {
                        SendSyntheticKey( INPUT::KEYCODE_BACK, true, 0 );
                        SendSyntheticKey( INPUT::KEYCODE_BACK, false, 0 );
                    }
                }
                m_typing.Begin( step.GetText(), seed, speed, skip, step.GetReplaceExisting() );
                m_phase = PHASE_ACTING;
            }

            if ( m_phase == PHASE_ACTING )
            {
                CString chunk;
                if ( m_typing.Advance( deltaMs, speed, skip, chunk ) )
                    SendSyntheticText( chunk );
                if ( !m_typing.IsActive() )
                {
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                }
            }
            return;
        }

        case CGuiChoreographyStep::STEP_SET_VALUE:
        {
            if ( !isInlineSubStep && m_phase == PHASE_BEGIN )
            {
                for ( UInt32 i = 0; i < (UInt32) m_valueGestures.size(); ++i )
                {
                    if ( m_valueGestures[ i ]->CanHandle( step.GetTarget() ) )
                    {
                        CGuiChoreography generated;
                        if ( m_valueGestures[ i ]->BuildGesture( step.GetTarget(), step.GetValue(), generated ) &&
                             generated.GetStepCount() > 0 )
                        {
                            m_inlineSteps = generated;
                            m_inlineStepIndex = 0;
                            m_executingInline = true;
                            m_phase = PHASE_BEGIN;
                            TickActiveStep( m_inlineSteps.GetStep( 0 ), true, deltaMs );
                            return;
                        }
                    }
                }

                m_phase = PHASE_WAIT_TARGET;
                m_phaseElapsedMs = 0.0;
                m_bringIntoViewAttempted = false;
            }

            if ( m_phase == PHASE_WAIT_TARGET )
            {
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                    m_phase = PHASE_MOVING;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                        FailCurrentStep( "SetValue target could not be resolved before timeout" );
                    return;
                }
            }

            if ( m_phase == PHASE_MOVING )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );
                if ( m_pointer.IsMoving() )
                    return;

                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, true );
                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, false );
                SendSyntheticKey( INPUT::KEYCODE_A, true, INPUT::KEYMOD_CTRL );
                SendSyntheticKey( INPUT::KEYCODE_A, false, INPUT::KEYMOD_CTRL );
                if ( step.GetValue().IsNULLOrEmpty() )
                {
                    SendSyntheticKey( INPUT::KEYCODE_BACK, true, 0 );
                    SendSyntheticKey( INPUT::KEYCODE_BACK, false, 0 );
                }
                m_typing.Begin( step.GetValue(), seed, speed, skip, true );
                m_phase = PHASE_ACTING;
            }

            if ( m_phase == PHASE_ACTING )
            {
                CString chunk;
                if ( m_typing.Advance( deltaMs, speed, skip, chunk ) )
                    SendSyntheticText( chunk );
                if ( !m_typing.IsActive() )
                {
                    SendSyntheticKey( INPUT::KEYCODE_RETURN, true, 0 );
                    SendSyntheticKey( INPUT::KEYCODE_RETURN, false, 0 );
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                }
            }
            return;
        }

        case CGuiChoreographyStep::STEP_KEY_PRESS:
        {
            if ( m_phase == PHASE_BEGIN )
            {
                if ( step.GetTarget().GetKind() != CGuiTarget::TARGETKIND_NONE )
                {
                    m_phase = PHASE_WAIT_TARGET;
                    m_phaseElapsedMs = 0.0;
                    m_bringIntoViewAttempted = false;
                }
                else
                {
                    m_phase = PHASE_ACTING;
                    m_actionSubStage = 0;
                    m_phaseElapsedMs = 0.0;
                }
            }

            if ( m_phase == PHASE_WAIT_TARGET )
            {
                Int32 tx = 0, ty = 0;
                UInt32 tw = 1;
                bool visible = false;
                if ( ResolveTargetPoint( step.GetTarget(), tx, ty, tw, visible ) && visible )
                {
                    m_pointer.PlanMoveTo( tx, ty, tw, seed, speed, skip );
                    m_phase = PHASE_MOVING;
                }
                else
                {
                    m_phaseElapsedMs += (Float64) deltaMs;
                    if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                        FailCurrentStep( "KeyPress target could not be resolved before timeout" );
                    return;
                }
            }

            if ( m_phase == PHASE_MOVING )
            {
                Int32 px = 0, py = 0;
                if ( m_pointer.Advance( deltaMs, speed, skip, px, py ) )
                    SendSyntheticMouseMove( px, py );
                if ( m_pointer.IsMoving() )
                    return;

                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, true );
                SendSyntheticMouseButton( MOUSEBUTTON_LEFT, false );
                m_phase = PHASE_ACTING;
                m_actionSubStage = 0;
                m_phaseElapsedMs = 0.0;
            }

            if ( m_phase == PHASE_ACTING )
            {
                if ( skip )
                {
                    SendSyntheticKey( step.GetKeyCode(), true, step.GetModifiers() );
                    SendSyntheticKey( step.GetKeyCode(), false, step.GetModifiers() );
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                    return;
                }
                if ( m_actionSubStage == 0 )
                {
                    SendSyntheticKey( step.GetKeyCode(), true, step.GetModifiers() );
                    m_actionSubStage = 1;
                    m_phaseElapsedMs = 0.0;
                    return;
                }
                m_phaseElapsedMs += (Float64) deltaMs;
                if ( m_phaseElapsedMs >= AUTOPILOT_KEY_HOLD_MS / (Float64) speed )
                {
                    SendSyntheticKey( step.GetKeyCode(), false, step.GetModifiers() );
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                }
            }
            return;
        }

        case CGuiChoreographyStep::STEP_WAIT_FOR:
        {
            if ( IsWaitConditionMet( step ) )
            {
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                return;
            }
            m_phaseElapsedMs += (Float64) deltaMs;
            if ( m_phaseElapsedMs >= (Float64) EffectiveTimeoutMs( step ) )
                FailCurrentStep( "WaitFor condition timed out" );
            return;
        }

        case CGuiChoreographyStep::STEP_PAUSE:
        {
            if ( skip || step.GetDurationMs() == 0 )
            {
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                return;
            }
            m_phaseElapsedMs += (Float64) deltaMs;
            if ( m_phaseElapsedMs >= (Float64) step.GetDurationMs() / (Float64) speed )
            {
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
            }
            return;
        }

        case CGuiChoreographyStep::STEP_ANNOTATE:
        {
            if ( GUCEF_NULL == m_annotationPresenter )
            {
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                return;
            }
            if ( m_phase == PHASE_BEGIN )
            {
                CRect rect;
                bool visible = false;
                if ( step.GetTarget().GetKind() != CGuiTarget::TARGETKIND_NONE )
                    LocateTarget( step.GetTarget(), false, rect, visible );
                const UInt32 duration = skip ? 0u : (UInt32) ( (Float64) step.GetDurationMs() / (Float64) speed );
                m_annotationPresenter->ShowAnnotation( step.GetText(), rect, duration );
                m_annotationShown = true;
                m_phase = PHASE_ACTING;
                m_phaseElapsedMs = 0.0;
                if ( skip || duration == 0 )
                {
                    m_annotationPresenter->HideAnnotation();
                    m_annotationShown = false;
                    if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
                }
                return;
            }
            m_phaseElapsedMs += (Float64) deltaMs;
            if ( m_phaseElapsedMs >= (Float64) step.GetDurationMs() / (Float64) speed )
            {
                m_annotationPresenter->HideAnnotation();
                m_annotationShown = false;
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
            }
            return;
        }

        case CGuiChoreographyStep::STEP_INVOKE:
        {
            if ( GUCEF_NULL != m_callbackHandler && m_callbackHandler->OnInvoke( step.GetCallbackId(), step ) )
            {
                if ( isInlineSubStep ) CompleteSubStep(); else CompleteCurrentStep();
            }
            else
            {
                FailCurrentStep( "Invoke callback missing or returned false: " + step.GetCallbackId() );
            }
            return;
        }

        default:
        {
            FailCurrentStep( "Unsupported choreography step type" );
            return;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
