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
#include "TestUpdateBannerForm.h"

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
typedef PRODMANGUI::CUpdateBannerForm TBanner;

namespace {

/** The program itself, with release 2 known and release 1 installed */
TStatus
Offer( UInt64 availableSequence = 2 )
{
    TStatus status = MakeStatus( "self", "The Program", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE, TStatus::PRODUCTACTION_PLAY, TStatus::PRODUCTACTION_REPAIR ) );
    status.SetInstalledSequence( 1 );
    status.SetInstalledVersion( "1.0.0" );
    status.SetAvailableSequence( availableSequence );
    status.SetAvailableVersion( availableSequence == 2 ? "2.0.0" : "3.0.0" );
    status.SetChannel( "stable" );
    return status;
}

TStatus
Download( TStatus::TProductState state = TStatus::PRODUCTSTATE_DOWNLOADING )
{
    TStatus status = MakeTransfer( "self", "The Program", state, 500, 1000, 100.0, 5000 );
    status.SetInstalledSequence( 1 );
    status.SetInstalledVersion( "1.0.0" );
    status.SetAvailableSequence( 2 );
    status.SetAvailableVersion( "2.0.0" );
    status.SetPhaseText( "downloading" );
    return status;
}

/** The release is fetched and waits for the program to stop */
TStatus
Staged( void )
{
    TStatus status = Offer();
    status.SetActions( 0 );
    return status;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUpdateBannerFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.UpdateBannerForm" );

    GUCEF_TESTFW_TESTCASE( "The banner state follows the status: available, downloading, ready, failed, hidden" )
    try
    {
        ASSERT_TRUE( TBanner::BANNER_HIDDEN == TBanner::ComputeBannerState( TStatus(), "", false ) );
        ASSERT_TRUE( TBanner::BANNER_AVAILABLE == TBanner::ComputeBannerState( Offer(), "", false ) );
        ASSERT_TRUE( TBanner::BANNER_READY == TBanner::ComputeBannerState( Offer(), "", true ) );
        ASSERT_TRUE( TBanner::BANNER_READY == TBanner::ComputeBannerState( Offer(), "0.9.0", false ) );
        ASSERT_TRUE( TBanner::BANNER_AVAILABLE == TBanner::ComputeBannerState( Offer(), "1.0.0", false ) );
        ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == TBanner::ComputeBannerState( Download(), "1.0.0", false ) );
        ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == TBanner::ComputeBannerState( Download( TStatus::PRODUCTSTATE_QUEUED ), "1.0.0", false ) );
        ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == TBanner::ComputeBannerState( Download( TStatus::PRODUCTSTATE_APPLYING ), "1.0.0", false ) );
        TStatus paused = Offer();
        paused.SetPaused( true );
        ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == TBanner::ComputeBannerState( paused, "", false ) );

        TStatus failed = Offer();
        failed.SetState( TStatus::PRODUCTSTATE_FAILED );
        ASSERT_TRUE( TBanner::BANNER_FAILED == TBanner::ComputeBannerState( failed, "", true ) );

        // a program that runs while its release is known: the offer
        TStatus running = Offer();
        running.SetState( TStatus::PRODUCTSTATE_RUNNING );
        ASSERT_TRUE( TBanner::BANNER_AVAILABLE == TBanner::ComputeBannerState( running, "", false ) );
        running.SetAvailableSequence( 1 );
        ASSERT_TRUE( TBanner::BANNER_HIDDEN == TBanner::ComputeBannerState( running, "", false ) );
        TStatus ready = MakeStatus( "self", "The Program", TStatus::PRODUCTSTATE_READY );
        ASSERT_TRUE( TBanner::BANNER_HIDDEN == TBanner::ComputeBannerState( ready, "", false ) );
        TStatus offline = Offer();
        offline.SetState( TStatus::PRODUCTSTATE_UNAVAILABLE );
        offline.SetLastKnownState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
        ASSERT_TRUE( TBanner::BANNER_AVAILABLE == TBanner::ComputeBannerState( offline, "", false ) );
        offline.SetLastKnownState( TStatus::PRODUCTSTATE_READY );
        ASSERT_TRUE( TBanner::BANNER_HIDDEN == TBanner::ComputeBannerState( offline, "", false ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Available: the version, Update now, Later and What's new; Later hides the strip for the time on the clock it is given" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TBanner banner( fixture.context );
            ASSERT_TRUE( banner.Build() );
            CFakeClock clock;
            banner.SetClock( &clock );
            CFakeActionSink sink;
            banner.SetActionSink( &sink );
            CActionLog invoked( &banner, TBanner::ActionInvokedEvent );
            CStringLog whatsNew( &banner, TBanner::WhatsNewRequestedEvent );
            CStringLog later( &banner, TBanner::LaterChosenEvent );
            CStringLog restart( &banner, TBanner::RestartRequestedEvent );
            CEventCount changes( &banner, TBanner::BannerChangedEvent );

            fixture.Settle();
            ASSERT_TRUE( TBanner::BANNER_HIDDEN == banner.GetBannerState() && !banner.IsBannerShown() && !banner.GetRootWidget()->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_FALSE( banner.Later() || banner.RestartNow() );

            banner.SetStatus( Offer() );
            fixture.Settle();
            ASSERT_TRUE( TBanner::BANNER_AVAILABLE == banner.GetBannerState() && banner.IsBannerShown() && banner.GetRootWidget()->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_TRUE( "Version 2.0.0 is available" == banner.GetMessageText() && "Version 2.0.0 is available" == TextOfWidget( banner, "Message" ) );
            ASSERT_TRUE( banner.IsWidgetShown( "Message" ) && banner.IsWidgetShown( "ActionHolder" ) && banner.IsWidgetShown( "Later" ) && banner.IsWidgetShown( "WhatsNew" ) );
            ASSERT_FALSE( banner.IsWidgetShown( "StatusHolder" ) || banner.IsWidgetShown( "Restart" ) );
            ASSERT_TRUE( "Update now" == banner.GetActionForm().GetButtonText() && banner.GetActionForm().IsButtonEnabled() );
            ASSERT_TRUE( "Later" == TextOfWidget( banner, "Later" ) && "What's new" == TextOfWidget( banner, "WhatsNew" ) );
            ASSERT_TRUE( 1 <= changes.count );

            // the layout: the message, then the buttons in a row at the right, none over another
            const GUI::CRect message = banner.GetWidget( "Message" )->GetRect();
            const GUI::CRect action = banner.GetWidget( "ActionHolder" )->GetRect();
            const GUI::CRect laterRect = banner.GetWidget( "Later" )->GetRect();
            const GUI::CRect whatsNewRect = banner.GetWidget( "WhatsNew" )->GetRect();
            ASSERT_TRUE( message.left + message.width <= action.left && action.left + action.width <= laterRect.left && laterRect.left + laterRect.width <= whatsNewRect.left );
            ASSERT_TRUE( whatsNewRect.left + whatsNewRect.width <= banner.GetRootWidget()->GetRect().left + banner.GetRootWidget()->GetRect().width );
            ASSERT_TRUE( banner.GetActionForm().GetButton()->GetRect().width > 60 && banner.GetActionForm().GetButton()->GetRect().left >= action.left );

            // the buttons work: Update now goes to the action sink and to the shell, What's new to the shell only
            ClickWidget( fixture.context, banner.GetActionForm().GetButton() );
            ASSERT_TRUE( 1 == sink.GetCallCount() && TStatus::PRODUCTACTION_UPDATE == sink.actions[ 0 ] && "self" == sink.productIds[ 0 ] );
            ASSERT_TRUE( 1 == invoked.GetCount() && TStatus::PRODUCTACTION_UPDATE == invoked.actions[ 0 ] && "self" == invoked.productIds[ 0 ] );
            ClickWidget( fixture.context, banner.GetButton( "WhatsNew" ) );
            ASSERT_TRUE( 1 == whatsNew.GetCount() && "self" == whatsNew.GetLast() && 1 == sink.GetCallCount() );

            // Later: gone for four hours
            ASSERT_TRUE( TBanner::DefaultLaterDurationMs == banner.GetLaterDurationMs() && 14400000 == banner.GetLaterDurationMs() );
            ClickWidget( fixture.context, banner.GetButton( "Later" ) );
            ASSERT_TRUE( banner.IsLaterActive() && !banner.IsBannerShown() && 1 == later.GetCount() && "self" == later.GetLast() );
            ASSERT_TRUE( TBanner::BANNER_AVAILABLE == banner.GetBannerState() && !banner.GetRootWidget()->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_FALSE( banner.Later() );
            clock.Advance( 14400000 - 1 );
            banner.Update( 16 );
            ASSERT_TRUE( !banner.IsBannerShown() && banner.IsLaterActive() );
            clock.Advance( 1 );
            banner.Update( 16 );
            ASSERT_TRUE( banner.IsBannerShown() && !banner.IsLaterActive() && banner.GetRootWidget()->GetBoolProperty( GUI::EWidgetProperty_Visible ) );

            // the time is the application's to choose
            banner.SetLaterDurationMs( 1000 );
            ASSERT_TRUE( banner.Later() && !banner.IsBannerShown() && 2 == later.GetCount() );
            clock.Advance( 999 );
            banner.Update( 16 );
            ASSERT_FALSE( banner.IsBannerShown() );
            clock.Advance( 1 );
            fixture.Settle();       // the frame of the context lets the banner look at the clock
            ASSERT_TRUE( banner.IsBannerShown() );

            // a newer release than the one that was hidden shows it again at once
            ASSERT_TRUE( banner.Later() && !banner.IsBannerShown() );
            banner.SetStatus( Offer( 3 ) );
            ASSERT_TRUE( banner.IsBannerShown() && !banner.IsLaterActive() && "Version 3.0.0 is available" == banner.GetMessageText() );

            // and so does the start of the update by another way
            ASSERT_TRUE( banner.Later() && !banner.IsBannerShown() );
            banner.SetStatus( Download() );
            ASSERT_TRUE( banner.IsBannerShown() && TBanner::BANNER_DOWNLOADING == banner.GetBannerState() && !banner.IsLaterActive() );
            ASSERT_TRUE( 0 == restart.GetCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Downloading, paused, ready for the restart and failed: the status line, the progress, Pause, Resume, Restart now and Retry" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TBanner banner( fixture.context );
            ASSERT_TRUE( banner.Build() );
            CFakeClock clock;
            banner.SetClock( &clock );
            CFakeActionSink sink;
            banner.SetActionSink( &sink );
            CActionLog failedLog( &banner, TBanner::ActionFailedEvent );
            CStringLog restart( &banner, TBanner::RestartRequestedEvent );

            // downloading: the compact status line and Pause
            banner.SetStatus( Download() );
            fixture.Settle();
            ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == banner.GetBannerState() && banner.IsBannerShown() );
            ASSERT_TRUE( banner.IsWidgetShown( "StatusHolder" ) && banner.IsWidgetShown( "ActionHolder" ) );
            ASSERT_FALSE( banner.IsWidgetShown( "Message" ) || banner.IsWidgetShown( "Later" ) || banner.IsWidgetShown( "WhatsNew" ) || banner.IsWidgetShown( "Restart" ) );
            ASSERT_TRUE( PRODMANGUI::CProductStatusBarForm::LAYOUT_COMPACT == banner.GetStatusBarForm().GetLayoutMode() );
            ASSERT_TRUE( "Downloading" == banner.GetStatusBarForm().GetMessageText() && banner.GetStatusBarForm().IsProgressShown() && banner.GetStatusBarForm().GetProgressValue() > 49.9f );
            ASSERT_TRUE( "Pause" == banner.GetActionForm().GetButtonText() && banner.GetActionForm().IsProgressVisible() );
            ClickWidget( fixture.context, banner.GetActionForm().GetButton() );
            ASSERT_TRUE( 1 == sink.GetCallCount() && TStatus::PRODUCTACTION_PAUSE == sink.actions[ 0 ] );

            // paused: Resume
            TStatus paused = Offer();
            paused.SetPaused( true );
            paused.SetActions( Mask( TStatus::PRODUCTACTION_RESUME ) );
            banner.SetStatus( paused );
            fixture.Settle();
            ASSERT_TRUE( TBanner::BANNER_DOWNLOADING == banner.GetBannerState() && "Resume" == banner.GetActionForm().GetButtonText() && "Paused" == banner.GetStatusBarForm().GetMessageText() );
            ASSERT_TRUE( banner.IsWidgetShown( "StatusHolder" ) );

            // the download ends and the release waits: the banner saw it end, so the program only needs to restart
            banner.SetStatus( Download() );
            ASSERT_FALSE( banner.IsUpdateStaged() );
            banner.SetStatus( Staged() );
            fixture.Settle();
            ASSERT_TRUE( banner.IsUpdateStaged() && TBanner::BANNER_READY == banner.GetBannerState() && banner.IsBannerShown() );
            ASSERT_TRUE( banner.IsWidgetShown( "Message" ) && banner.IsWidgetShown( "Restart" ) );
            ASSERT_FALSE( banner.IsWidgetShown( "ActionHolder" ) || banner.IsWidgetShown( "StatusHolder" ) || banner.IsWidgetShown( "Later" ) );
            ASSERT_TRUE( "The update is ready: restart to finish it" == banner.GetMessageText() && "Restart now" == TextOfWidget( banner, "Restart" ) );
            ASSERT_TRUE( banner.RestartNow() );
            ASSERT_TRUE( 1 == restart.GetCount() && "self" == restart.GetLast() );
            ClickWidget( fixture.context, banner.GetButton( "Restart" ) );
            ASSERT_TRUE( 2 == restart.GetCount() );
            ASSERT_TRUE( 1 == sink.GetCallCount() );      // the restart is for the application to do: nothing reached the action sink

            // the release is applied and the program restarted: the offer is gone
            TStatus applied = MakeStatus( "self", "The Program", TStatus::PRODUCTSTATE_READY );
            applied.SetInstalledSequence( 2 );
            applied.SetInstalledVersion( "2.0.0" );
            applied.SetAvailableSequence( 2 );
            banner.SetStatus( applied );
            ASSERT_TRUE( !banner.IsUpdateStaged() && TBanner::BANNER_HIDDEN == banner.GetBannerState() && !banner.IsBannerShown() );

            // the version of the program that runs is the other way to know: applied under a program that runs the old release
            banner.SetRunningVersion( "1.0.0" );
            ASSERT_TRUE( TBanner::BANNER_READY == banner.GetBannerState() && banner.IsBannerShown() );
            banner.SetRunningVersion( "2.0.0" );
            ASSERT_TRUE( TBanner::BANNER_HIDDEN == banner.GetBannerState() );
            banner.SetRunningVersion( CORE::CString::Empty );

            // the application says so
            banner.SetStatus( Offer() );
            ASSERT_TRUE( TBanner::BANNER_AVAILABLE == banner.GetBannerState() );
            banner.SetUpdateStaged( true );
            ASSERT_TRUE( TBanner::BANNER_READY == banner.GetBannerState() && banner.IsUpdateStaged() );
            banner.SetUpdateStaged( false );
            ASSERT_TRUE( TBanner::BANNER_AVAILABLE == banner.GetBannerState() );

            // failed: the reason and Retry
            TStatus failed = Offer();
            failed.SetState( TStatus::PRODUCTSTATE_FAILED );
            failed.SetActions( Mask( TStatus::PRODUCTACTION_RETRY, TStatus::PRODUCTACTION_REPAIR ) );
            failed.SetLastError( "disk full" );
            banner.SetStatus( failed );
            fixture.Settle();
            ASSERT_TRUE( TBanner::BANNER_FAILED == banner.GetBannerState() && "The update failed: disk full" == banner.GetMessageText() );
            ASSERT_TRUE( banner.IsWidgetShown( "Message" ) && banner.IsWidgetShown( "ActionHolder" ) && "Retry" == banner.GetActionForm().GetButtonText() );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( banner.GetWidget( "Message" )->GetColourProperty( GUI::EWidgetProperty_TextColour ), banner.GetRootWidget()->GetColourProperty( GUI::EWidgetProperty_BackgroundColour ) ) >= 4.5f );
            sink.accept = false;
            ClickWidget( fixture.context, banner.GetActionForm().GetButton() );
            ASSERT_TRUE( 2 == sink.GetCallCount() && TStatus::PRODUCTACTION_RETRY == sink.actions[ 1 ] );
            ASSERT_TRUE( 1 == failedLog.GetCount() && TStatus::PRODUCTACTION_RETRY == failedLog.actions[ 0 ] );
            failed.SetLastError( "" );
            banner.SetStatus( failed );
            ASSERT_TRUE( "The update failed" == banner.GetMessageText() );

            // the product goes away: the strip too
            banner.ClearStatus();
            ASSERT_TRUE( !banner.IsBannerShown() && TBanner::BANNER_HIDDEN == banner.GetBannerState() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The banner builds in a placeholder, takes the accent, follows the keyboard, and leaves nothing behind" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            {
                GUI::CWidget* holder = fixture.context->CreateWidget( "Panel", "Holder", GUCEF_NULL );
                ASSERT_TRUE( GUCEF_NULL != holder );
                holder->SetProperty( "Position", "0,30 0,30" );
                holder->SetProperty( "Size", "0,640 0,60" );
                fixture.context->ShowRoot( holder, false );
                TBanner banner( fixture.context );
                ASSERT_TRUE( banner.Build( holder ) );
                CFakeActionSink sink;
                banner.SetActionSink( &sink );
                ASSERT_FALSE( banner.SetAccentColourText( "not a colour" ) );
                ASSERT_TRUE( banner.SetAccentColourText( "#00B050" ) );
                banner.SetStatus( Offer() );
                fixture.Settle();
                ASSERT_TRUE( banner.IsBannerShown() );
                const GUI::CRect root = banner.GetRootWidget()->GetRect();
                ASSERT_TRUE( root.left >= 30 && root.top >= 30 && root.width <= 640 && root.height <= 60 );

                // the keyboard reaches every button: Update now, Later and What's new
                CStringLog later( &banner, TBanner::LaterChosenEvent );
                CStringLog whatsNew( &banner, TBanner::WhatsNewRequestedEvent );
                ASSERT_TRUE( fixture.context->SetFocus( banner.GetActionForm().GetButton() ) && banner.GetActionForm().IsFocusRingShown() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_ACCEPT );
                ASSERT_TRUE( 1 == sink.GetCallCount() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_RIGHT );
                ASSERT_TRUE( banner.GetButton( "Later" )->HasFocus() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_RIGHT );
                ASSERT_TRUE( banner.GetButton( "WhatsNew" )->HasFocus() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_ACCEPT );
                ASSERT_TRUE( 1 == whatsNew.GetCount() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_LEFT );
                ASSERT_TRUE( banner.GetButton( "Later" )->HasFocus() );
                fixture.context->InjectNavigation( GUI::NAVIGATION_ACCEPT );
                ASSERT_TRUE( 1 == later.GetCount() && !banner.IsBannerShown() );
            }
            for ( UInt32 i=0; i<3; ++i )
                fixture.Settle();
            ASSERT_TRUE( fixture.WidgetCount() <= fixture.widgetsBefore + 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
