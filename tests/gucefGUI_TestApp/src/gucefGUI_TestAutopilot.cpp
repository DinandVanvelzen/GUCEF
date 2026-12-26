/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestAutopilot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

class CSimpleEventCounter : public CORE::CObserver
{
    public:

    CORE::CEvent targetEvent;
    UInt32 count;
    CORE::CString lastString;

    explicit CSimpleEventCounter( const CORE::CEvent& eventToCount )
        : CORE::CObserver()
        , targetEvent( eventToCount )
        , count( 0 )
        , lastString()
    {
    }

    virtual ~CSimpleEventCounter()
    {
        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier    ,
                           const CORE::CEvent& eventId  ,
                           CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) notifier;
        if ( eventId != targetEvent )
            return;

        ++count;
        if ( eventId == GUI::CGuiAutopilot::StepFailedEvent && GUCEF_NULL != eventData )
        {
            CORE::TCloneableString* strData = static_cast< CORE::TCloneableString* >( eventData );
            lastString = strData->GetData();
        }
    }
};

class CTestKeyObserver : public CORE::CObserver
{
    public:

    GUCEF::vector< INPUT::KeyCode > keysDown;
    GUCEF::vector< CORE::CString > texts;
    UInt32 mouseDownCount;

    CTestKeyObserver( void )
        : CORE::CObserver()
        , keysDown()
        , texts()
        , mouseDownCount( 0 )
    {
    }

    virtual ~CTestKeyObserver()
    {
        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier    ,
                           const CORE::CEvent& eventId  ,
                           CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) notifier;
        if ( GUCEF_NULL == eventData )
            return;

        if ( eventId == GUI::CWidget::KeyDownEvent )
        {
            GUI::CKeyEventData* keyData = static_cast< GUI::CKeyEventData* >( eventData );
            if ( keyData->phase == GUI::EVENTPHASE_TARGET )
                keysDown.push_back( keyData->keyCode );
        }
        else if ( eventId == GUI::CWidget::TextInputEvent )
        {
            GUI::CTextEventData* textData = static_cast< GUI::CTextEventData* >( eventData );
            if ( textData->phase == GUI::EVENTPHASE_TARGET )
                texts.push_back( textData->text );
        }
        else if ( eventId == GUI::CWidget::MouseDownEvent )
        {
            GUI::CPointerEventData* ptrData = static_cast< GUI::CPointerEventData* >( eventData );
            if ( ptrData->phase == GUI::EVENTPHASE_TARGET )
                ++mouseDownCount;
        }
    }
};

class CStaticEntryLocator : public GUI::CIGuiTargetLocator
{
    public:

    GUI::CWidget* widget;

    explicit CStaticEntryLocator( GUI::CWidget* w )
        : widget( w )
    {
    }

    virtual bool CanLocate( const CORE::CString& scheme ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return scheme == "entry";
    }

    virtual bool Locate( const GUI::CGuiTarget& target, GUI::CRect& rectOut, bool& visibleOut ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == widget || target.GetKey() != "details" )
            return false;
        rectOut = widget->GetRect();
        visibleOut = widget->IsEffectivelyVisible();
        return true;
    }
};

class CAutopilotScene
{
    public:

    GUI::CWidget* root;
    GUI::CButton* confirmButton;
    GUI::CButton* passthroughButton;
    GUI::CEditbox* editbox;
    GUI::CSpinner* spinner;

    explicit CAutopilotScene( GUI::CGUIContext& context )
        : root( GUCEF_NULL )
        , confirmButton( GUCEF_NULL )
        , passthroughButton( GUCEF_NULL )
        , editbox( GUCEF_NULL )
        , spinner( GUCEF_NULL )
    {
        root = context.CreateWidget( "Panel", "Panel", GUCEF_NULL );
        root->SetProperty( "Size", "1,0 1,0" );

        confirmButton = static_cast< GUI::CButton* >( context.CreateWidget( "Button", "ConfirmButton", root ) );
        confirmButton->SetProperty( "Position", "0,20 0,20" );
        confirmButton->SetProperty( "Size", "0,120 0,40" );

        passthroughButton = static_cast< GUI::CButton* >( context.CreateWidget( "Button", "PassButton", root ) );
        passthroughButton->SetProperty( "Position", "0,400 0,20" );
        passthroughButton->SetProperty( "Size", "0,100 0,40" );

        editbox = static_cast< GUI::CEditbox* >( context.CreateWidget( "Editbox", "NameField", root ) );
        editbox->SetProperty( "Position", "0,20 0,100" );
        editbox->SetProperty( "Size", "0,200 0,30" );

        spinner = static_cast< GUI::CSpinner* >( context.CreateWidget( "Spinner", "CountSpinner", root ) );
        spinner->SetProperty( "Position", "0,20 0,160" );
        spinner->SetProperty( "Size", "0,140 0,30" );
        spinner->SetProperty( "Min", "0" );
        spinner->SetProperty( "Max", "100" );
        spinner->SetProperty( "Value", "10" );

        context.ShowRoot( root, false );
        context.FlushChanges();
    }

    static void Drive( GUI::CGuiAutopilot& autopilot, UInt32 stepDeltaMs, UInt32 maxTicks )
    {
        for ( UInt32 i = 0; i < maxTicks && autopilot.GetState() == GUI::CGuiAutopilot::STATE_PLAYING; ++i )
            autopilot.Step( stepDeltaMs );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiAutopilotTests( void )
{GUCEF_TRACE;

    {
    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Autopilot" );

    GUCEF_TESTFW_TESTCASE( "C3: Click button by widget path fires click event once" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );
        CSimpleEventCounter clickCounter( GUI::CButton::ButtonClickedEvent );
        scene.confirmButton->Subscribe( &clickCounter, GUI::CButton::ButtonClickedEvent );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        autopilot.SetSkipPresentation( true );

        GUI::CGuiChoreography choreo;
        choreo.SetName( "ClickTest" );
        GUI::CGuiChoreographyStep clickStep( GUI::CGuiChoreographyStep::STEP_CLICK );
        clickStep.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton" ) );
        choreo.AddStep( clickStep );

        ASSERT_TRUE( autopilot.Start( choreo ) );
        CAutopilotScene::Drive( autopilot, 16, 20 );

        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_COMPLETED );
        ASSERT_TRUE( clickCounter.count == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C3: TypeText fills edit box using custom locator key" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );
        CStaticEntryLocator entryLocator( scene.editbox );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        autopilot.AddLocator( &entryLocator );

        GUI::CGuiChoreography choreo;
        choreo.SetName( "TypeTest" );
        choreo.SetSeed( 101u );
        GUI::CGuiChoreographyStep typeStep( GUI::CGuiChoreographyStep::STEP_TYPE_TEXT );
        typeStep.SetTarget( GUI::CGuiTarget::FromLocatorKey( "entry:details" ) );
        typeStep.SetText( "alpha" );
        choreo.AddStep( typeStep );

        ASSERT_TRUE( autopilot.Start( choreo ) );
        CAutopilotScene::Drive( autopilot, 50, 100 );

        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_COMPLETED );
        ASSERT_TRUE( scene.editbox->GetText() == "alpha" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C3: SetValue updates spinner and replaces edit box value" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );
        scene.editbox->SetText( "old" );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        autopilot.SetSkipPresentation( true );

        GUI::CGuiChoreography choreo;
        choreo.SetName( "SetValueTest" );
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_SET_VALUE );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/CountSpinner" ) );
            s.SetValue( "42" );
            choreo.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_SET_VALUE );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/NameField" ) );
            s.SetValue( "new_val" );
            choreo.AddStep( s );
        }

        ASSERT_TRUE( autopilot.Start( choreo ) );
        CAutopilotScene::Drive( autopilot, 16, 40 );

        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_COMPLETED );
        ASSERT_TRUE( scene.spinner->GetValueInt32() == 42 );
        ASSERT_TRUE( scene.editbox->GetText() == "new_val" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C3: Input arbitration consumes real input except allowed keys and passthrough rects" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );
        CSimpleEventCounter confirmClicks( GUI::CButton::ButtonClickedEvent );
        CSimpleEventCounter passClicks( GUI::CButton::ButtonClickedEvent );
        scene.confirmButton->Subscribe( &confirmClicks, GUI::CButton::ButtonClickedEvent );
        scene.passthroughButton->Subscribe( &passClicks, GUI::CButton::ButtonClickedEvent );

        CTestKeyObserver keyObserver;
        scene.editbox->Subscribe( &keyObserver, GUI::CWidget::KeyDownEvent );
        scene.editbox->Subscribe( &keyObserver, GUI::CWidget::TextInputEvent );
        context->SetFocus( scene.editbox );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        autopilot.GetSettings().AddAllowedKey( INPUT::KEYCODE_F1 );
        autopilot.GetSettings().AddPassthroughRect( scene.passthroughButton->GetRect() );

        GUI::CGuiChoreography choreo;
        GUI::CGuiChoreographyStep pauseStep( GUI::CGuiChoreographyStep::STEP_PAUSE );
        pauseStep.SetDurationMs( 2000 );
        choreo.AddStep( pauseStep );

        ASSERT_TRUE( autopilot.Start( choreo ) );
        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_PLAYING );

        // Real pointer click outside passthrough rect is consumed
        context->InjectMouseMove( 60, 35 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( confirmClicks.count == 0 );

        // Real pointer click inside passthrough rect passes through
        context->InjectMouseMove( 450, 35 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( passClicks.count == 1 );

        // Re-focus editbox after click on passthrough button and test key arbitration
        context->SetFocus( scene.editbox );
        context->InjectKey( INPUT::KEYCODE_B, true, 0 );
        context->InjectKey( INPUT::KEYCODE_B, false, 0 );
        context->InjectText( "blocked" );
        ASSERT_TRUE( keyObserver.keysDown.empty() );
        ASSERT_TRUE( keyObserver.texts.empty() );

        context->InjectKey( INPUT::KEYCODE_F1, true, 0 );
        context->InjectKey( INPUT::KEYCODE_F1, false, 0 );
        ASSERT_TRUE( keyObserver.keysDown.size() == 1 );
        ASSERT_TRUE( keyObserver.keysDown[ 0 ] == INPUT::KEYCODE_F1 );

        autopilot.Abort();
        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_ABORTED );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C3: Pause requested mid-click waits for step boundary with no button held" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );
        CSimpleEventCounter clickCounter( GUI::CButton::ButtonClickedEvent );
        scene.confirmButton->Subscribe( &clickCounter, GUI::CButton::ButtonClickedEvent );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        autopilot.GetSettings().AddPauseKey( INPUT::KEYCODE_SPACE );

        GUI::CGuiChoreography choreo;
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_CLICK );
            s.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/ConfirmButton" ) );
            choreo.AddStep( s );
        }
        {
            GUI::CGuiChoreographyStep s( GUI::CGuiChoreographyStep::STEP_PAUSE );
            s.SetDurationMs( 500 );
            choreo.AddStep( s );
        }

        ASSERT_TRUE( autopilot.Start( choreo ) );

        // Advance until mouse button is pressed down during the click step
        for ( UInt32 i = 0; i < 60 && !context->IsAnyMouseButtonDown(); ++i )
            autopilot.Step( 16 );
        ASSERT_TRUE( context->IsAnyMouseButtonDown() );
        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_PLAYING );

        // Request pause via pause key mid-click
        context->InjectKey( INPUT::KEYCODE_SPACE, true, 0 );
        context->InjectKey( INPUT::KEYCODE_SPACE, false, 0 );
        ASSERT_TRUE( autopilot.IsPauseRequested() );
        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_PLAYING );

        // Next ticks finish the click step, release the button, then pause before step 1
        CAutopilotScene::Drive( autopilot, 25, 20 );
        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_PAUSED );
        ASSERT_FALSE( context->IsAnyMouseButtonDown() );
        ASSERT_TRUE( clickCounter.count == 1 );
        ASSERT_TRUE( autopilot.GetCurrentStepIndex() == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "C3: Missing target fails with StepFailedEvent after timeout" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );

        CAutopilotScene scene( *context );

        GUI::CGuiAutopilot autopilot;
        autopilot.SetContext( context );
        CSimpleEventCounter failedCounter( GUI::CGuiAutopilot::StepFailedEvent );
        autopilot.Subscribe( &failedCounter, GUI::CGuiAutopilot::StepFailedEvent );

        GUI::CGuiChoreography choreo;
        GUI::CGuiChoreographyStep missingStep( GUI::CGuiChoreographyStep::STEP_CLICK );
        missingStep.SetTarget( GUI::CGuiTarget::FromWidgetPath( "Panel/DoesNotExist" ) );
        missingStep.SetTimeoutMs( 100 );
        choreo.AddStep( missingStep );

        ASSERT_TRUE( autopilot.Start( choreo ) );
        CAutopilotScene::Drive( autopilot, 30, 10 );

        ASSERT_TRUE( autopilot.GetState() == GUI::CGuiAutopilot::STATE_FAILED );
        ASSERT_TRUE( failedCounter.count == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    }
}

/*-------------------------------------------------------------------------*/
