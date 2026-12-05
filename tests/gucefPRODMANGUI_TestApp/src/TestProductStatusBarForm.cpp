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
#include "TestProductStatusBarForm.h"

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
typedef PRODMANGUI::CProductStatusBarForm TBar;

namespace {

const PRODMANGUI::CProductTexts&
Texts( void )
{
    return PRODMANGUI::CPRODMANGuiGlobal::Instance()->GetTexts();
}

CORE::CString
MessageOf( const TStatus& status )
{
    return TBar::ComposeMessage( status, Texts() );
}

TStatus
InState( TStatus::TProductState state, const char* phase = "" )
{
    TStatus status = MakeStatus( "mygame", "My Game", state );
    status.SetPhaseText( phase );
    return status;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformProductStatusBarFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.ProductStatusBarForm" );

    GUCEF_TESTFW_TESTCASE( "The sentence of every phase: waiting for a source, applying, failed with the reason, retry in N seconds, and the others" )
    try
    {
        ASSERT_TRUE( "No product selected" == TBar::ComposeMessage( TStatus(), Texts() ) );

        ASSERT_TRUE( "Not installed" == MessageOf( InState( TStatus::PRODUCTSTATE_NOT_INSTALLED ) ) );
        TStatus paused = InState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
        paused.SetPaused( true );
        ASSERT_TRUE( "Paused" == MessageOf( paused ) );
        TStatus forSale = InState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
        forSale.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE );
        forSale.SetPriceText( "$9.99" );
        ASSERT_TRUE( "Not owned. Price: $9.99" == MessageOf( forSale ) );
        forSale.SetPriceText( "" );
        ASSERT_TRUE( "For sale" == MessageOf( forSale ) );
        TStatus locked = InState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
        locked.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_LOCKED );
        ASSERT_TRUE( "Not available to you" == MessageOf( locked ) );

        TStatus update = InState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
        ASSERT_TRUE( "Update available" == MessageOf( update ) );
        update.SetAvailableVersion( "2.0.0" );
        ASSERT_TRUE( "Version 2.0.0 is available" == MessageOf( update ) );
        update.SetPaused( true );
        ASSERT_TRUE( "Paused" == MessageOf( update ) );

        ASSERT_TRUE( "Waiting for its turn" == MessageOf( InState( TStatus::PRODUCTSTATE_QUEUED ) ) );
        ASSERT_TRUE( "Waiting for its turn" == MessageOf( InState( TStatus::PRODUCTSTATE_QUEUED, "waiting" ) ) );
        ASSERT_TRUE( "Downloading" == MessageOf( InState( TStatus::PRODUCTSTATE_DOWNLOADING, "downloading" ) ) );
        ASSERT_TRUE( "Downloading" == MessageOf( InState( TStatus::PRODUCTSTATE_DOWNLOADING ) ) );
        ASSERT_TRUE( "Checking for updates" == MessageOf( InState( TStatus::PRODUCTSTATE_VERIFYING, "checking" ) ) );
        ASSERT_TRUE( "Verifying the files" == MessageOf( InState( TStatus::PRODUCTSTATE_VERIFYING, "verifying" ) ) );
        ASSERT_TRUE( "Verifying the files" == MessageOf( InState( TStatus::PRODUCTSTATE_VERIFYING ) ) );
        ASSERT_TRUE( "Applying the update" == MessageOf( InState( TStatus::PRODUCTSTATE_APPLYING, "applying" ) ) );
        ASSERT_TRUE( "Applying the update" == MessageOf( InState( TStatus::PRODUCTSTATE_APPLYING ) ) );
        ASSERT_TRUE( "Repairing the installation" == MessageOf( InState( TStatus::PRODUCTSTATE_REPAIRING ) ) );
        ASSERT_TRUE( "Up to date" == MessageOf( InState( TStatus::PRODUCTSTATE_READY ) ) );
        ASSERT_TRUE( "Running" == MessageOf( InState( TStatus::PRODUCTSTATE_RUNNING ) ) );

        TStatus failed = InState( TStatus::PRODUCTSTATE_FAILED );
        ASSERT_TRUE( "Failed" == MessageOf( failed ) );
        failed.SetLastError( "no space left" );
        ASSERT_TRUE( "Failed: no space left" == MessageOf( failed ) );
        failed.SetRetryInMs( 4500 );
        ASSERT_TRUE( "Failed: no space left. Retry in 5 s" == MessageOf( failed ) );

        TStatus unavailable = InState( TStatus::PRODUCTSTATE_UNAVAILABLE, "waiting for a source" );
        ASSERT_TRUE( "Waiting for a source" == MessageOf( unavailable ) );
        unavailable.SetRetryInMs( 2500 );
        ASSERT_TRUE( "Waiting for a source, retry in 3 s" == MessageOf( unavailable ) );
        unavailable.SetRetryInMs( 125000 );
        ASSERT_TRUE( "Waiting for a source, retry in 2 min 05 s" == MessageOf( unavailable ) );

        // the version, the size and the details
        TStatus installed = InState( TStatus::PRODUCTSTATE_READY );
        ASSERT_TRUE( TBar::ComposeVersion( installed, Texts() ).IsNULLOrEmpty() );
        installed.SetChannel( "stable" );
        ASSERT_TRUE( "Channel stable" == TBar::ComposeVersion( installed, Texts() ) );
        installed.SetInstalledVersion( "1.2.3" );
        ASSERT_TRUE( "Version 1.2.3, channel stable" == TBar::ComposeVersion( installed, Texts() ) );
        installed.SetChannel( "" );
        ASSERT_TRUE( "Version 1.2.3" == TBar::ComposeVersion( installed, Texts() ) );
        ASSERT_TRUE( TBar::ComposeVersion( TStatus(), Texts() ).IsNULLOrEmpty() );

        TStatus offer = InState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
        ASSERT_TRUE( TBar::ComposeSize( offer, Texts() ).IsNULLOrEmpty() );
        offer.SetBytesTotal( 1288490189ULL );
        ASSERT_TRUE( "Download size 1.20 GB" == TBar::ComposeSize( offer, Texts() ) );
        TStatus idle = InState( TStatus::PRODUCTSTATE_READY );
        idle.SetBytesTotal( 1288490189ULL );
        ASSERT_TRUE( TBar::ComposeSize( idle, Texts() ).IsNULLOrEmpty() );

        TStatus transfer = MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 13002342ULL, 1288490189ULL, 3250585.0, 130000 );
        ASSERT_TRUE( "12.4 MB of 1.20 GB, 3.1 MB/s, 2 min 10 s left" == TBar::ComposeDetail( transfer, Texts(), false ) );
        ASSERT_TRUE( "3.1 MB/s, 2 min 10 s left" == TBar::ComposeDetail( transfer, Texts(), true ) );
        TStatus slow = MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 100, 1000, 0.0, -1 );
        ASSERT_TRUE( "100 B of 1000 B" == TBar::ComposeDetail( slow, Texts(), false ) && TBar::ComposeDetail( slow, Texts(), true ).IsNULLOrEmpty() );
        ASSERT_TRUE( TBar::ComposeDetail( idle, Texts(), false ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The full layout shows the lines, the progress bar and the details; the compact layout is one line" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TBar form( fixture.context );
            ASSERT_TRUE( form.Build() );
            fixture.Settle();
            ASSERT_TRUE( "No product selected" == form.GetMessageText() && !form.IsProgressShown() );

            TStatus status = MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 500, 1000, 3250585.0, 130000 );
            status.SetPhaseText( "downloading" );
            status.SetInstalledVersion( "1.2.3" );
            status.SetChannel( "stable" );
            form.SetStatus( status );
            fixture.Settle();
            ASSERT_TRUE( "Version 1.2.3, channel stable" == form.GetVersionText() );
            ASSERT_TRUE( "Download size 1000 B" == form.GetSizeText() );
            ASSERT_TRUE( "Downloading" == form.GetMessageText() );
            ASSERT_TRUE( "500 B of 1000 B, 3.1 MB/s, 2 min 10 s left" == form.GetDetailText() );
            ASSERT_TRUE( form.IsProgressShown() && form.GetProgressValue() > 49.9f && form.GetProgressValue() < 50.1f );
            ASSERT_TRUE( "Downloading" == TextOfWidget( form, "Message" ) && "Version 1.2.3, channel stable" == TextOfWidget( form, "Version" ) );
            ASSERT_TRUE( form.GetWidget( "Version" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) && form.GetWidget( "Size" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );

            // the lines are one below the other
            const GUI::CRect message = form.GetWidget( "Message" )->GetRect();
            const GUI::CRect bar = form.GetWidget( "Progress" )->GetRect();
            const GUI::CRect detail = form.GetWidget( "Detail" )->GetRect();
            const GUI::CRect version = form.GetWidget( "Version" )->GetRect();
            ASSERT_TRUE( version.top < message.top && message.top < bar.top && bar.top < detail.top );
            ASSERT_TRUE( form.GetPreferredHeight() >= detail.top + detail.height - form.GetRootWidget()->GetRect().top );

            form.SetLayoutMode( TBar::LAYOUT_COMPACT );
            fixture.Settle();
            ASSERT_TRUE( TBar::LAYOUT_COMPACT == form.GetLayoutMode() );
            ASSERT_FALSE( form.GetWidget( "Version" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) || form.GetWidget( "Size" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_TRUE( "3.1 MB/s, 2 min 10 s left" == form.GetDetailText() && "Downloading" == form.GetMessageText() );
            const GUI::CRect compactMessage = form.GetWidget( "Message" )->GetRect();
            const GUI::CRect compactBar = form.GetWidget( "Progress" )->GetRect();
            const GUI::CRect compactDetail = form.GetWidget( "Detail" )->GetRect();
            ASSERT_TRUE( compactBar.top >= compactMessage.top && compactBar.top < compactMessage.top + compactMessage.height );
            ASSERT_TRUE( compactMessage.left + compactMessage.width <= compactBar.left && compactBar.left + compactBar.width <= compactDetail.left + 1 );
            ASSERT_TRUE( form.GetPreferredHeight() < 30 && form.IsProgressShown() );

            // at rest the bar and the details are gone
            form.SetStatus( MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_READY ) );
            fixture.Settle();
            ASSERT_TRUE( !form.IsProgressShown() && form.GetDetailText().IsNULLOrEmpty() && "Up to date" == form.GetMessageText() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A failure is said in words and in colour, the accent colours the bar, a status that did not change touches nothing, and the form builds in a placeholder" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            GUI::CWidget* holder = fixture.context->CreateWidget( "Panel", "Holder", GUCEF_NULL );
            ASSERT_TRUE( GUCEF_NULL != holder );
            holder->SetProperty( "Position", "0,20 0,20" );
            holder->SetProperty( "Size", "0,400 0,90" );
            fixture.context->ShowRoot( holder, false );
            TBar form( fixture.context );
            ASSERT_TRUE( form.Build( holder ) );

            TStatus failed = MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_FAILED );
            failed.SetLastError( "no space left" );
            form.SetStatus( failed );
            fixture.Settle();
            GUI::CWidget* message = form.GetWidget( "Message" );
            ASSERT_TRUE( "Failed: no space left" == message->GetProperty( GUI::EWidgetProperty_Text ) );
            const GUI::CColour failedColour = message->GetColourProperty( GUI::EWidgetProperty_TextColour );
            ASSERT_TRUE( failedColour.r > failedColour.g + 40 );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( failedColour, GUI::CColour( 24, 26, 32, 255 ) ) >= 4.5f );
            form.SetStatus( MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_READY ) );
            ASSERT_TRUE( message->GetColourProperty( GUI::EWidgetProperty_TextColour ).g > 200 );

            // the bar of the accent
            ASSERT_FALSE( form.SetAccentColourText( "nope" ) );
            ASSERT_TRUE( form.SetAccentColourText( "#00B050" ) );
            form.SetStatus( MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 1, 10, 100.0, 1000 ) );
            GUI::CWidget* bar = form.GetWidget( "Progress" );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( bar->GetColourProperty( GUI::EWidgetProperty_BarColour ), bar->GetColourProperty( GUI::EWidgetProperty_BackgroundColour ) ) >= 3.0f );

            // nothing changed, nothing is touched
            const UInt32 applied = form.GetApplyCount();
            form.SetStatus( MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 1, 10, 100.0, 1000 ) );
            ASSERT_TRUE( applied == form.GetApplyCount() );
            form.SetStatus( MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 2, 10, 100.0, 1000 ) );
            ASSERT_TRUE( applied + 1 == form.GetApplyCount() );

            // in the place it was given
            fixture.Settle();
            const GUI::CRect rect = form.GetRootWidget()->GetRect();
            ASSERT_TRUE( rect.left >= 20 && rect.top >= 20 && rect.width <= 400 && rect.height <= 90 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
