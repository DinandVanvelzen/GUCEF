/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPmGuiFixtures.h"
#include "TestProductActionForm.h"

using namespace GUCEF;
using namespace PmGuiTest;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef PRODMAN::CProductStatus TStatus;

namespace {

/** One state of a product and what its button shows */
class CStateCase
{
    public:

    TStatus status;
    CORE::CString label;
    bool enabled;
    bool progress;
    TStatus::TProductAction action;

    CStateCase( const TStatus& s, const char* l, bool e, bool p, TStatus::TProductAction a = TStatus::PRODUCTACTION_INSTALL )
        : status( s ), label( l ), enabled( e ), progress( p ), action( a ) {}
};

TStatus
Make( TStatus::TProductState state, UInt32 mask, bool paused = false, const char* price = "", PRODMAN::CIEntitlementProvider::TEntitlementState entitlement = PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED, TStatus::TProductState lastKnown = TStatus::PRODUCTSTATE_READY )
{
    TStatus status = MakeStatus( "mygame", "My Game", state, mask );
    status.SetPaused( paused );
    status.SetPriceText( price );
    status.SetEntitlement( entitlement );
    status.SetLastKnownState( TStatus::PRODUCTSTATE_UNAVAILABLE == state ? lastKnown : state );
    if ( TStatus::IsBusyState( state ) )
    {
        status.SetBytesTotal( 1000 );
        status.SetBytesDone( 500 );
    }
    return status;
}

void
BuildCases( GUCEF::vector< CStateCase >& cases )
{
    typedef PRODMAN::CIEntitlementProvider TRights;
    const TStatus::TProductAction INSTALL = TStatus::PRODUCTACTION_INSTALL;
    const TStatus::TProductAction UPDATE = TStatus::PRODUCTACTION_UPDATE;
    const TStatus::TProductAction PLAY = TStatus::PRODUCTACTION_PLAY;
    const TStatus::TProductAction PAUSE = TStatus::PRODUCTACTION_PAUSE;
    const TStatus::TProductAction RESUME = TStatus::PRODUCTACTION_RESUME;
    const TStatus::TProductAction RETRY = TStatus::PRODUCTACTION_RETRY;
    const TStatus::TProductAction REPAIR = TStatus::PRODUCTACTION_REPAIR;
    const TStatus::TProductAction BUY = TStatus::PRODUCTACTION_BUY;

    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( INSTALL ) ), "Install", true, false, INSTALL ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( RESUME ), true ), "Resume", true, false, RESUME ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, 0 ), "Install", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( BUY ), false, "$9.99", TRights::ENTITLEMENT_PURCHASABLE ), "Buy for $9.99", true, false, BUY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( BUY ), false, "", TRights::ENTITLEMENT_PURCHASABLE ), "Buy", true, false, BUY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, 0, false, "$9.99", TRights::ENTITLEMENT_PURCHASABLE ), "Locked", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, 0, false, "", TRights::ENTITLEMENT_LOCKED ), "Locked", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( UPDATE, PLAY, REPAIR ) ), "Update", true, false, UPDATE ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( RESUME, PLAY ), true ), "Resume", true, false, RESUME ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( PLAY ) ), "Play", true, false, PLAY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_QUEUED, Mask( PAUSE ) ), "Pause", true, true, PAUSE ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_DOWNLOADING, Mask( PAUSE ) ), "Pause", true, true, PAUSE ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_VERIFYING, Mask( PAUSE ) ), "Pause", true, true, PAUSE ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_REPAIRING, Mask( PAUSE ) ), "Pause", true, true, PAUSE ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_DOWNLOADING, 0 ), "Downloading", false, true ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_QUEUED, 0 ), "Queued", false, true ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_APPLYING, 0 ), "Applying", false, true ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_READY, Mask( PLAY, REPAIR ) ), "Play", true, false, PLAY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_READY, Mask( REPAIR ) ), "Ready", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ), "Playing", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_FAILED, Mask( RETRY, REPAIR ) ), "Retry", true, false, RETRY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_FAILED, Mask( REPAIR ) ), "Repair", true, false, REPAIR ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_FAILED, 0 ), "Failed", false, false ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UNAVAILABLE, Mask( RETRY, PLAY ), false, "", TRights::ENTITLEMENT_OWNED, TStatus::PRODUCTSTATE_READY ), "Play", true, false, PLAY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UNAVAILABLE, Mask( RETRY, PLAY ), false, "", TRights::ENTITLEMENT_OWNED, TStatus::PRODUCTSTATE_NOT_INSTALLED ), "Retry", true, false, RETRY ) );
    cases.push_back( CStateCase( Make( TStatus::PRODUCTSTATE_UNAVAILABLE, 0 ), "Unavailable", false, false ) );
}

/** The colour property of a widget */
GUI::CColour
ColourOf( GUI::CWidget* widget, GUI::EWidgetProperty property )
{
    return widget->GetColourProperty( property );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformProductActionFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.ProductActionForm" );

    GUCEF_TESTFW_TESTCASE( "Every state: the label, whether the button is enabled, whether the progress is part of it, and an enabled button invokes its action: the event and the sink" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );
            CFakeActionSink sink;
            form.SetActionSink( &sink );
            CActionLog invoked( &form, PRODMANGUI::CProductActionForm::ActionInvokedEvent );
            CActionLog failed( &form, PRODMANGUI::CProductActionForm::ActionFailedEvent );

            GUCEF::vector< CStateCase > cases;
            BuildCases( cases );
            ASSERT_TRUE( cases.size() >= 26 );
            UInt32 expectedCalls = 0;
            for ( UInt32 i=0; i<(UInt32) cases.size(); ++i )
            {
                const CStateCase& stateCase = cases[ i ];
                form.SetStatus( stateCase.status );
                fixture.Settle();
                if ( !( stateCase.label == form.GetButtonText() ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Case " << i << ": the label is \"" << form.GetButtonText() << "\", expected \"" << stateCase.label << "\"" );
                ASSERT_TRUE( stateCase.label == form.GetButtonText() );
                ASSERT_TRUE( stateCase.label == form.GetView().GetLabel() );
                ASSERT_TRUE( stateCase.enabled == form.IsButtonEnabled() );
                ASSERT_TRUE( stateCase.enabled == form.GetView().HasAction() );
                ASSERT_TRUE( form.IsButtonVisible() );
                ASSERT_TRUE( stateCase.progress == form.IsProgressVisible() );
                if ( stateCase.progress && !stateCase.status.GetProductId().IsNULLOrEmpty() )
                    ASSERT_TRUE( form.GetProgressValue() > 49.9f && form.GetProgressValue() < 50.1f );

                // a disabled button says why
                if ( !stateCase.enabled )
                    ASSERT_FALSE( form.GetButtonTooltip().IsNULLOrEmpty() );
                else
                    ASSERT_TRUE( form.GetButtonTooltip().IsNULLOrEmpty() );

                const UInt32 callsBefore = sink.GetCallCount();
                const bool done = form.Invoke();
                if ( stateCase.enabled )
                {
                    ASSERT_TRUE( done );
                    ++expectedCalls;
                    ASSERT_TRUE( callsBefore + 1 == sink.GetCallCount() );
                    ASSERT_TRUE( stateCase.action == sink.actions.back() && "mygame" == sink.productIds.back() );
                    ASSERT_TRUE( expectedCalls == invoked.GetCount() );
                    ASSERT_TRUE( stateCase.action == invoked.actions.back() && "mygame" == invoked.productIds.back() && invoked.reasons.back().IsNULLOrEmpty() );
                    if ( TStatus::PRODUCTACTION_PLAY == stateCase.action )
                        form.SetLaunching( false );
                }
                else
                {
                    ASSERT_FALSE( done );
                    ASSERT_TRUE( callsBefore == sink.GetCallCount() && expectedCalls == invoked.GetCount() );
                }
            }
            ASSERT_TRUE( 0 == failed.GetCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The button works with the pointer and with the keyboard, and the focus ring marks where the keyboard is" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );
            CFakeActionSink sink;
            form.SetActionSink( &sink );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) ) );
            fixture.Settle();

            ClickWidget( fixture.context, form.GetButton() );
            ASSERT_TRUE( 1 == sink.GetCallCount() && TStatus::PRODUCTACTION_INSTALL == sink.actions[ 0 ] );

            // the keyboard: focus, the ring, Enter (a click gave the button the focus: take it away first)
            fixture.context->SetFocus( GUCEF_NULL );
            ASSERT_FALSE( form.IsFocusRingShown() );
            ASSERT_TRUE( fixture.context->SetFocus( form.GetButton() ) );
            ASSERT_TRUE( form.GetButton()->HasFocus() && form.IsFocusRingShown() );
            fixture.context->InjectKey( INPUT::KEYCODE_RETURN, true, 0 );
            fixture.context->InjectKey( INPUT::KEYCODE_RETURN, false, 0 );
            ASSERT_TRUE( 2 == sink.GetCallCount() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_ACCEPT );
            ASSERT_TRUE( 3 == sink.GetCallCount() );
            fixture.context->SetFocus( GUCEF_NULL );
            ASSERT_FALSE( form.IsFocusRingShown() );

            // a button that has no action cannot be used by either
            form.SetStatus( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ) );
            fixture.Settle();
            ClickWidget( fixture.context, form.GetButton() );
            ASSERT_TRUE( 3 == sink.GetCallCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Launching: Play shows Launching until the product runs, the launch fails or the time is up; a sink that refuses is told to the shell" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );
            CFakeActionSink sink;
            form.SetActionSink( &sink );
            CActionLog failed( &form, PRODMANGUI::CProductActionForm::ActionFailedEvent );
            const TStatus ready = Make( TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) );

            form.SetStatus( ready );
            ASSERT_TRUE( "Play" == form.GetButtonText() && !form.IsLaunching() );
            ASSERT_TRUE( form.Invoke() );
            ASSERT_TRUE( form.IsLaunching() && "Launching" == form.GetButtonText() && !form.IsButtonEnabled() );
            ASSERT_FALSE( form.Invoke() );
            ASSERT_TRUE( 1 == sink.GetCallCount() );

            // the product runs
            form.SetStatus( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ) );
            ASSERT_TRUE( !form.IsLaunching() && "Playing" == form.GetButtonText() && !form.IsButtonEnabled() );

            // it went away again
            form.SetStatus( ready );
            ASSERT_TRUE( "Play" == form.GetButtonText() );

            // the launch times out
            form.SetLaunchTimeoutMs( 5000 );
            ASSERT_TRUE( form.Invoke() && form.IsLaunching() );
            form.Update( 4999 );
            ASSERT_TRUE( form.IsLaunching() && "Launching" == form.GetButtonText() );
            form.Update( 1 );
            ASSERT_TRUE( !form.IsLaunching() && "Play" == form.GetButtonText() );

            // a sink that refuses: no launching, and the reason goes to the shell
            sink.accept = false;
            ASSERT_FALSE( form.Invoke() );
            ASSERT_TRUE( !form.IsLaunching() && "Play" == form.GetButtonText() );
            ASSERT_TRUE( 1 == failed.GetCount() && TStatus::PRODUCTACTION_PLAY == failed.actions[ 0 ] && "mygame" == failed.productIds[ 0 ] && "the fake sink refuses" == failed.reasons[ 0 ] );

            // no sink and no manager: the form only tells the shell
            form.SetActionSink( GUCEF_NULL );
            CActionLog invoked( &form, PRODMANGUI::CProductActionForm::ActionInvokedEvent );
            ASSERT_TRUE( form.Invoke() );
            ASSERT_TRUE( 1 == invoked.GetCount() && 3 == sink.GetCallCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hidden and disabled rules, the override of a word, and the table of texts" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );

            // no product: nothing to press
            ASSERT_FALSE( form.IsButtonVisible() && form.IsButtonEnabled() );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ) );
            ASSERT_TRUE( form.IsButtonVisible() );
            form.ClearStatus();
            ASSERT_FALSE( form.IsButtonVisible() );
            ASSERT_FALSE( form.GetView().IsVisible() );

            // a strip without room for a disabled button
            form.SetHideWhenDisabled( true );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ) );
            ASSERT_FALSE( form.IsButtonVisible() );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) ) );
            ASSERT_TRUE( form.IsButtonVisible() );
            form.SetHideWhenDisabled( false );

            // the word of an action can be another
            form.SetTextOverride( TStatus::PRODUCTACTION_UPDATE, "Update now" );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) ) );
            ASSERT_TRUE( "Update now" == form.GetButtonText() );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) ) );
            ASSERT_TRUE( "Install" == form.GetButtonText() );
            form.SetTextOverride( TStatus::PRODUCTACTION_UPDATE, CORE::CString::Empty );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) ) );
            ASSERT_TRUE( "Update" == form.GetButtonText() );

            // no string of the form: a translation in the table shows
            PRODMANGUI::CProductTexts& texts = PRODMANGUI::CPRODMANGuiGlobal::Instance()->GetTexts();
            ASSERT_TRUE( texts.SetByKey( "action.update", "Aktualisieren" ) && texts.SetByKey( "why.running", "Das Spiel laeuft" ) );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) ) );
            ASSERT_TRUE( "Aktualisieren" == form.GetButtonText() );
            form.SetStatus( Make( TStatus::PRODUCTSTATE_RUNNING, 0 ) );
            ASSERT_TRUE( "Das Spiel laeuft" == form.GetButtonTooltip() );
            texts.Reset();
            form.SetStatus( Make( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) ) );
            ASSERT_TRUE( "Update" == form.GetButtonText() );

            // the text size is the one of the theme
            ASSERT_TRUE( "Test" == form.GetButton()->GetProperty( GUI::EWidgetProperty_Font ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colours: the accent fills the button and the bar, and the text stays readable in every state, accent or not" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );
            const TStatus install = Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) );
            const TStatus running = Make( TStatus::PRODUCTSTATE_RUNNING, 0 );
            const TStatus busy = Make( TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) );

            // the theme alone
            form.SetStatus( install );
            fixture.Settle();
            GUI::CWidget* button = form.GetButton();
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), ColourOf( button, GUI::EWidgetProperty_TextColour ) ) >= 4.5f );
            form.SetStatus( running );
            fixture.Settle();
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), ColourOf( button, GUI::EWidgetProperty_TextColour ) ) >= 4.5f );

            // the accent of the content pack
            ASSERT_FALSE( form.SetAccentColourText( "blue-ish" ) );
            ASSERT_TRUE( form.SetAccentColourText( "#3366CC" ) && form.GetAccentColour().IsSet() );
            const char* accents[] = { "#3366CC", "#FFD400", "#101010", "#FFFFFF", "#808080", "#00B050" };
            for ( UInt32 a=0; a<6; ++a )
            {
                ASSERT_TRUE( form.SetAccentColourText( accents[ a ] ) );
                GUI::CColour accent;
                ASSERT_TRUE( GUI::CColour::FromString( accents[ a ], accent ) );
                form.SetStatus( install );
                fixture.Settle();
                ASSERT_TRUE( SameColour( accent, ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), 0 ) );
                ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), ColourOf( button, GUI::EWidgetProperty_TextColour ) ) >= 4.5f );
                form.SetStatus( running );
                ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), ColourOf( button, GUI::EWidgetProperty_TextColour ) ) >= 4.5f );
                form.SetStatus( busy );
                GUI::CWidget* bar = form.GetProgressBar();
                ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( bar, GUI::EWidgetProperty_BarColour ), ColourOf( bar, GUI::EWidgetProperty_BackgroundColour ) ) >= 3.0f );
            }

            // hover and press make the fill another, and the text stays readable
            ASSERT_TRUE( form.SetAccentColourText( "#3366CC" ) );
            form.SetStatus( install );
            fixture.Settle();
            const GUI::CColour plain = ColourOf( button, GUI::EWidgetProperty_BackgroundColour );
            const GUI::CRect& rect = button->GetRect();
            fixture.context->InjectMouseMove( rect.left + rect.width / 2, rect.top + rect.height / 2 );
            ASSERT_TRUE( !( plain == ColourOf( button, GUI::EWidgetProperty_BackgroundColour ) ) );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( ColourOf( button, GUI::EWidgetProperty_BackgroundColour ), ColourOf( button, GUI::EWidgetProperty_TextColour ) ) >= 4.5f );
            fixture.context->InjectMouseMove( 5, 900 );
            ASSERT_TRUE( plain == ColourOf( button, GUI::EWidgetProperty_BackgroundColour ) );

            // no accent: the theme again decides the fill (the text is a readable one either way)
            ASSERT_TRUE( form.SetAccentColourText( CORE::CString::Empty ) && !form.GetAccentColour().IsSet() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The progress bar is part of the button, the form builds in a placeholder, and nothing leaks" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            {
                GUI::CWidget* holder = fixture.context->CreateWidget( "Panel", "Holder", GUCEF_NULL );
                ASSERT_TRUE( GUCEF_NULL != holder );
                holder->SetProperty( "Position", "0,40 0,40" );
                holder->SetProperty( "Size", "0,240 0,60" );
                fixture.context->ShowRoot( holder, false );
                PRODMANGUI::CProductActionForm form( fixture.context );
                ASSERT_TRUE( form.Build( holder ) );
                form.SetStatus( Make( TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
                fixture.Settle();

                // the bar lies on the button
                const GUI::CRect button = form.GetButton()->GetRect();
                const GUI::CRect bar = form.GetProgressBar()->GetRect();
                ASSERT_TRUE( form.IsProgressVisible() && bar.width > 0 && bar.height >= 4 );
                ASSERT_TRUE( bar.left >= button.left && bar.left + bar.width <= button.left + button.width && bar.top >= button.top && bar.top + bar.height <= button.top + button.height );
                ASSERT_TRUE( button.left >= 40 && button.top >= 40 && button.width <= 240 );
                ASSERT_TRUE( form.GetProgressValue() > 49.9f && form.GetProgressValue() < 50.1f );

                // the progress follows without making the rest again
                const UInt32 applied = form.GetApplyCount();
                form.SetStatus( Make( TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
                ASSERT_TRUE( applied == form.GetApplyCount() );
                TStatus more = Make( TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) );
                more.SetBytesDone( 900 );
                form.SetStatus( more );
                ASSERT_TRUE( applied + 1 == form.GetApplyCount() && form.GetProgressValue() > 89.9f );
            }
            fixture.Settle();
            for ( UInt32 i=0; i<10; ++i )
                fixture.context->FlushChanges();
            // the placeholder is still there; what the form made went with it
            ASSERT_TRUE( fixture.WidgetCount() <= fixture.widgetsBefore + 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Language: a switch of the language shows the texts of the new language on the button and the status bar without a change of the status" )
    try
    {
        GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
        const CORE::CString languageBefore = strings.GetLanguage();
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            PRODMANGUI::CProductActionForm form( fixture.context );
            ASSERT_TRUE( form.Build() );
            PRODMANGUI::CProductStatusBarForm bar( fixture.context );
            ASSERT_TRUE( bar.Build() );
            const TStatus status = Make( TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) );
            form.SetStatus( status );
            bar.SetStatus( status );
            fixture.Settle();
            ASSERT_TRUE( "Install" == form.GetButtonText() && "Not installed" == bar.GetMessageText() );

            GUI::CLocalizedStrings::TTextMap german;
            german[ "action.install" ] = "Installieren";
            german[ "status.msg.notInstalled" ] = "Nicht installiert";
            strings.AddTable( "de", german );
            // loaded for a language that is not current: nothing changes
            ASSERT_TRUE( "Install" == form.GetButtonText() );

            ASSERT_TRUE( strings.SetLanguage( "de" ) );
            fixture.Settle();
            ASSERT_TRUE( "Installieren" == form.GetButtonText() && "Installieren" == form.GetView().GetLabel() );
            ASSERT_TRUE( "Nicht installiert" == bar.GetMessageText() );

            // texts that arrive for the language that is current show at once
            german[ "action.install" ] = "Jetzt installieren";
            strings.AddTable( "de", german );
            fixture.Settle();
            ASSERT_TRUE( "Jetzt installieren" == form.GetButtonText() );

            ASSERT_TRUE( strings.SetLanguage( "en" ) );
            fixture.Settle();
            ASSERT_TRUE( "Install" == form.GetButtonText() && "Not installed" == bar.GetMessageText() );
        }
        strings.SetTable( "de", GUI::CLocalizedStrings::TTextMap() );
        strings.SetLanguage( languageBefore );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
