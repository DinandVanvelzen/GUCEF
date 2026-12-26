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

#ifndef GUCEF_GUI_CGUIAUTOPILOT_H
#define GUCEF_GUI_CGUIAUTOPILOT_H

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

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_GUI_CGUICHOREOGRAPHY_H
#include "gucefGUI_CGuiChoreography.h"
#define GUCEF_GUI_CGUICHOREOGRAPHY_H
#endif /* GUCEF_GUI_CGUICHOREOGRAPHY_H ? */

#ifndef GUCEF_GUI_CLINEARMOTIONMODEL_H
#include "gucefGUI_CLinearMotionModel.h"
#define GUCEF_GUI_CLINEARMOTIONMODEL_H
#endif /* GUCEF_GUI_CLINEARMOTIONMODEL_H ? */

#ifndef GUCEF_GUI_CSYNTHETICPOINTER_H
#include "gucefGUI_CSyntheticPointer.h"
#define GUCEF_GUI_CSYNTHETICPOINTER_H
#endif /* GUCEF_GUI_CSYNTHETICPOINTER_H ? */

#ifndef GUCEF_GUI_CSYNTHETICTYPING_H
#include "gucefGUI_CSyntheticTyping.h"
#define GUCEF_GUI_CSYNTHETICTYPING_H
#endif /* GUCEF_GUI_CSYNTHETICTYPING_H ? */

#ifndef GUCEF_GUI_CIGUIINPUTPREVIEW_H
#include "gucefGUI_CIGuiInputPreview.h"
#define GUCEF_GUI_CIGUIINPUTPREVIEW_H
#endif /* GUCEF_GUI_CIGUIINPUTPREVIEW_H ? */

#ifndef GUCEF_GUI_CWIDGETPATHLOCATOR_H
#include "gucefGUI_CWidgetPathLocator.h"
#define GUCEF_GUI_CWIDGETPATHLOCATOR_H
#endif /* GUCEF_GUI_CWIDGETPATHLOCATOR_H ? */

#ifndef GUCEF_GUI_CIGUIVALUEGESTURE_H
#include "gucefGUI_CIGuiValueGesture.h"
#define GUCEF_GUI_CIGUIVALUEGESTURE_H
#endif /* GUCEF_GUI_CIGUIVALUEGESTURE_H ? */

#ifndef GUCEF_GUI_CIGUIANNOTATIONPRESENTER_H
#include "gucefGUI_CIGuiAnnotationPresenter.h"
#define GUCEF_GUI_CIGUIANNOTATIONPRESENTER_H
#endif /* GUCEF_GUI_CIGUIANNOTATIONPRESENTER_H ? */

#ifndef GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H
#include "gucefGUI_CGuiAutopilotSettings.h"
#define GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H
#endif /* GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;
class CInputModalityTracker;

/**
 *  Plays back a CGuiChoreography against a CGUIContext using synthetic pointer
 *  motion and typing, pluggable target locators and value gestures, and input
 *  arbitration via CGUIContext's preview hooks.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiAutopilot : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent StepStartedEvent;             /**< CORE::TCloneableUInt32: choreography step index */
    static const CORE::CEvent StepCompletedEvent;           /**< CORE::TCloneableUInt32: choreography step index */
    static const CORE::CEvent StepFailedEvent;              /**< CORE::TCloneableString: failure reason */
    static const CORE::CEvent ChoreographyCompletedEvent;
    static const CORE::CEvent ChoreographyAbortedEvent;

    static void RegisterEvents( void );

    enum EState
    {
        STATE_IDLE = 0,
        STATE_PLAYING,
        STATE_PAUSED,
        STATE_COMPLETED,
        STATE_FAILED,
        STATE_ABORTED
    };
    typedef enum EState TState;

    /** Callback interface for STEP_INVOKE and WAITCOND_CUSTOM steps */
    class GUCEF_GUI_PUBLIC_CPP CCallbackHandler
    {
        public:

        virtual ~CCallbackHandler() {}

        virtual bool OnInvoke( const CString& callbackId, const CGuiChoreographyStep& step )
        {
            (void) callbackId;
            (void) step;
            return false;
        }

        virtual bool EvaluateWaitCondition( const CString& conditionParam, const CGuiChoreographyStep& step )
        {
            (void) conditionParam;
            (void) step;
            return false;
        }
    };

    CGuiAutopilot( void );

    virtual ~CGuiAutopilot();

    void SetContext( CGUIContext* context );

    CGUIContext* GetContext( void ) const;

    void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator );

    void SetInputModalityTracker( CInputModalityTracker* tracker );

    void SetAnnotationPresenter( CIGuiAnnotationPresenter* presenter );

    void SetCallbackHandler( CCallbackHandler* handler );

    void SetSettings( const CGuiAutopilotSettings& settings );

    const CGuiAutopilotSettings& GetSettings( void ) const;

    CGuiAutopilotSettings& GetSettings( void );

    /** Updates playback speed; takes effect on the next sample */
    void SetSpeedMultiplier( Float32 speedMultiplier );

    void SetSkipPresentation( bool skipPresentation );

    /** Registers a target locator (not owned) */
    void AddLocator( CIGuiTargetLocator* locator );

    void RemoveLocator( CIGuiTargetLocator* locator );

    /** Registers a custom value gesture handler (not owned) */
    void AddValueGesture( CIGuiValueGesture* gesture );

    void RemoveValueGesture( CIGuiValueGesture* gesture );

    /** Starts playing choreography from step 0 */
    bool Start( const CGuiChoreography& choreography );

    /** Requests a clean pause at the next step boundary (never mid-click) */
    void RequestPause( void );

    /** Resumes playback when paused */
    void Resume( void );

    /** Immediately aborts playback and releases any held mouse button */
    void Abort( void );

    /** Advances playback by deltaMs milliseconds */
    void Step( UInt32 deltaMs );

    TState GetState( void ) const;

    UInt32 GetCurrentStepIndex( void ) const;

    UInt32 GetStepCount( void ) const;

    bool IsPauseRequested( void ) const;

    const CString& GetLastFailureReason( void ) const;

    const CSyntheticPointer& GetSyntheticPointer( void ) const;

    private:

    class CInputPreviewAdapter : public CIGuiInputPreview
    {
        public:

        explicit CInputPreviewAdapter( CGuiAutopilot& owner );

        virtual bool PreviewMouseMove( Int32 x, Int32 y ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool PreviewMouseButton( TMouseButton button, bool down ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool PreviewMouseWheel( Int32 delta ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool PreviewKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool PreviewText( const CString& text ) GUCEF_VIRTUAL_OVERRIDE;

        private:

        CGuiAutopilot& m_owner;
    };

    friend class CInputPreviewAdapter;

    enum EStepPhase
    {
        PHASE_BEGIN = 0,
        PHASE_WAIT_TARGET,
        PHASE_MOVING,
        PHASE_ACTING,
        PHASE_SECONDARY_WAIT,
        PHASE_SECONDARY_MOVE,
        PHASE_SECONDARY_ACT
    };

    typedef CORE::CTEventHandlerFunctor< CGuiAutopilot > TEventCallback;
    typedef GUCEF::vector< CIGuiTargetLocator* > TLocatorVector;
    typedef GUCEF::vector< CIGuiValueGesture* > TGestureVector;

    void OnPulse( CORE::CNotifier* notifier    ,
                  const CORE::CEvent& eventId  ,
                  CORE::CICloneable* eventData );

    void RegisterPreview( void );
    void UnregisterPreview( void );

    void UpdateMotionModel( void );

    bool LocateTarget( const CGuiTarget& target, bool allowBringIntoView, CRect& rectOut, bool& visibleOut );
    bool ComputeAnchorPoint( const CRect& rect, const CGuiTarget& target, Int32& outX, Int32& outY ) const;
    bool ResolveTargetPoint( const CGuiTarget& target, Int32& outX, Int32& outY, UInt32& outWidth, bool& visibleOut );
    bool IsWaitConditionMet( const CGuiChoreographyStep& step );

    void SendSyntheticMouseMove( Int32 x, Int32 y );
    void SendSyntheticMouseButton( TMouseButton button, bool down );
    void SendSyntheticMouseWheel( Int32 delta );
    void SendSyntheticKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers );
    void SendSyntheticText( const CString& text );
    void ReleaseHeldMouseButton( void );

    void FailCurrentStep( const CString& reason );
    void CompleteCurrentStep( void );
    void CompleteSubStep( void );
    void TickActiveStep( const CGuiChoreographyStep& step, bool isInlineSubStep, UInt32 deltaMs );
    UInt32 EffectiveTimeoutMs( const CGuiChoreographyStep& step ) const;
    Float32 EffectiveSpeed( void ) const;

    CGuiAutopilot( const CGuiAutopilot& src );
    CGuiAutopilot& operator=( const CGuiAutopilot& src );

    private:

    CGUIContext* m_context;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    CInputModalityTracker* m_modalityTracker;
    CIGuiAnnotationPresenter* m_annotationPresenter;
    CCallbackHandler* m_callbackHandler;
    CGuiAutopilotSettings m_settings;
    CWidgetPathLocator m_defaultLocator;
    TLocatorVector m_locators;
    TGestureVector m_valueGestures;
    CFittsBezierMotionModel m_fittsModel;
    CLinearMotionModel m_linearModel;
    CSyntheticPointer m_pointer;
    CSyntheticTyping m_typing;
    CInputPreviewAdapter m_previewAdapter;
    bool m_previewRegistered;
    bool m_injectingSynthetic;
    Int32 m_lastRealPointerX;
    Int32 m_lastRealPointerY;
    bool m_hasRealPointerPos;

    TState m_state;
    CGuiChoreography m_choreography;
    UInt32 m_currentStepIndex;
    CGuiChoreography m_inlineSteps;
    UInt32 m_inlineStepIndex;
    bool m_executingInline;
    bool m_stepStartedEmitted;
    bool m_pauseRequested;
    EStepPhase m_phase;
    Float64 m_phaseElapsedMs;
    Float64 m_pulseResidualMs;
    UInt32 m_actionSubStage;
    TMouseButton m_mouseButtonHeld;
    bool m_annotationShown;
    bool m_bringIntoViewAttempted;
    UInt32 m_targetWidth;
    CString m_lastFailureReason;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUIAUTOPILOT_H ? */
