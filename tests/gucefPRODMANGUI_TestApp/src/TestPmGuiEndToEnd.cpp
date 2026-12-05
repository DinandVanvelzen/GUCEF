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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestPmGuiFixtures.h"
#include "TestPmGuiRig.h"
#include "TestPmGuiEndToEnd.h"

using namespace GUCEF;
using namespace PmGuiTest;
using namespace PmRig;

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
typedef GUI::CITransferQueueModel TModel;

namespace {

/** What the forms showed while the manager worked */
class CSeen
{
    public:

    CORE::CString::StringSet labels;
    CORE::CString::StringSet messages;
    GUCEF::vector< TModel::ETransferState > queueStates;
    bool progressShown;
    Float32 maxProgress;

    CSeen( void ) : labels(), messages(), queueStates(), progressShown( false ), maxProgress( 0.0f ) {}

    bool SawLabel( const char* label ) const { return labels.find( label ) != labels.end(); }

    bool SawMessage( const char* message ) const { return messages.find( message ) != messages.end(); }

    bool SawQueueState( TModel::ETransferState state ) const
    {
        for ( UInt32 i=0; i<(UInt32) queueStates.size(); ++i )
            if ( state == queueStates[ i ] )
                return true;
        return false;
    }
};

/** Looks at the forms now and remembers what they show */
void
Look( CSeen& seen, PRODMANGUI::CProductActionForm& action, PRODMANGUI::CProductStatusBarForm& bar, const PRODMANGUI::CUpdateQueueModel& queue, const char* productId )
{
    seen.labels.insert( action.GetButtonText() );
    seen.messages.insert( bar.GetMessageText() );
    if ( action.IsProgressVisible() )
    {
        seen.progressShown = true;
        if ( action.GetProgressValue() > seen.maxProgress )
            seen.maxProgress = action.GetProgressValue();
    }
    TModel::TEntryVector entries;
    queue.GetEntries( entries );
    for ( UInt32 i=0; i<(UInt32) entries.size(); ++i )
        if ( entries[ i ].id == productId )
            seen.queueStates.push_back( entries[ i ].state );
}

/** Pumps the manager and the forms until the condition holds, remembering what the forms show on the way */
class CIdle
{
    public:
    virtual ~CIdle() {}
    virtual bool IsMet( void ) = 0;
};

class CInstalledIs : public CIdle
{
    public:
    CInstalledIs( CProductRig& rig, const char* id, UInt64 sequence ) : m_rig( rig ), m_id( id ), m_sequence( sequence ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        PRODMAN::CInstalledProduct record;
        return m_rig.installed->Find( m_id, record ) && m_sequence == record.GetInstalledSequence() && TStatus::PRODUCTSTATE_READY == m_rig.StatusOf( m_id ).GetState();
    }
    private:
    CProductRig& m_rig;
    CORE::CString m_id;
    UInt64 m_sequence;
};

class CBannerIs : public CIdle
{
    public:
    CBannerIs( TBanner& banner, TBanner::TBannerState state ) : m_banner( banner ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_state == m_banner.GetBannerState(); }
    private:
    TBanner& m_banner;
    TBanner::TBannerState m_state;
};

class CStateIs : public CIdle
{
    public:
    CStateIs( CProductRig& rig, const char* id, TStatus::TProductState state ) : m_rig( rig ), m_id( id ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_state == m_rig.StatusOf( m_id ).GetState(); }
    private:
    CProductRig& m_rig;
    CORE::CString m_id;
    TStatus::TProductState m_state;
};

bool
PumpUntil( CProductRig& rig, CFormFixture& fixture, CIdle& condition, UInt32 timeoutMs, CSeen* seen = GUCEF_NULL,
           PRODMANGUI::CProductActionForm* action = GUCEF_NULL, PRODMANGUI::CProductStatusBarForm* bar = GUCEF_NULL, const PRODMANGUI::CUpdateQueueModel* queue = GUCEF_NULL, const char* productId = "" )
{
    const UInt64 end = MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        rig.Pump();
        fixture.context->FlushChanges();
        if ( GUCEF_NULL != seen && GUCEF_NULL != action && GUCEF_NULL != bar && GUCEF_NULL != queue )
            Look( *seen, *action, *bar, *queue, productId );
        if ( condition.IsMet() )
        {
            // the events of the last change reach the forms on the next pulse
            rig.Pump();
            rig.Pump();
            return true;
        }
        if ( MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPmGuiEndToEndTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.EndToEnd" );

    GUCEF_TESTFW_LONG_TESTCASE( "A product is installed and played through the forms on a real product manager: button, status line, list and queue follow it" )
    try
    {
        ASSERT_TRUE( PrepareCodecs() );
        CProductRig rig( "Flow" );
        ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1, 4, 100000 ) ) );
        ASSERT_TRUE( rig.dlcSource.Publish( "mygame-dlc", "stable", 1, MakeReleaseFiles( 1 ) ) );
        TReleaseFileVector otherFiles = MakeReleaseFiles( 1 );
        otherFiles.push_back( CReleaseFile( "bad.sh", "this is not a program" ) );
        ASSERT_TRUE( rig.otherSource.Publish( "other", "stable", 1, otherFiles ) );
        CORE::CString reason;
        ASSERT_TRUE( rig.Start( rig.MakeCatalogue(), reason ) );

        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            GUI::CWidget* actionHolder = fixture.context->CreateWidget( "Panel", "ActionHolder", GUCEF_NULL );
            actionHolder->SetProperty( "Position", "0,10 0,10" );
            actionHolder->SetProperty( "Size", "0,260 0,56" );
            fixture.context->ShowRoot( actionHolder, false );
            GUI::CWidget* barHolder = fixture.context->CreateWidget( "Panel", "BarHolder", GUCEF_NULL );
            barHolder->SetProperty( "Position", "0,10 0,80" );
            barHolder->SetProperty( "Size", "0,520 0,90" );
            fixture.context->ShowRoot( barHolder, false );
            GUI::CWidget* listHolder = fixture.context->CreateWidget( "Panel", "ListHolder", GUCEF_NULL );
            listHolder->SetProperty( "Position", "0,10 0,200" );
            listHolder->SetProperty( "Size", "0,360 0,300" );
            fixture.context->ShowRoot( listHolder, false );

            PRODMANGUI::CProductActionForm action( fixture.context );
            PRODMANGUI::CProductStatusBarForm bar( fixture.context );
            PRODMANGUI::CProductListForm list( fixture.context );
            PRODMANGUI::CUpdateQueueModel queue;
            ASSERT_TRUE( action.Build( actionHolder ) && bar.Build( barHolder ) && list.Build( listHolder ) );
            CStringLog launchedLog( rig.manager, PRODMAN::CProductManager::ProductLaunchedEvent );

            action.SetProductManager( rig.manager );
            action.SetProductId( "mygame" );
            bar.SetProductManager( rig.manager );
            bar.SetProductId( "mygame" );
            list.SetProductManager( rig.manager );
            queue.SetProductManager( rig.manager );
            CSeen seen;

            // the catalogue is in: the list has the game with its add-on, the button offers the install
            CStateIs notInstalled( rig, "mygame", TStatus::PRODUCTSTATE_NOT_INSTALLED );
            ASSERT_TRUE( PumpUntil( rig, fixture, notInstalled, 10000 ) );
            fixture.Settle();
            ASSERT_TRUE( 3 == list.GetProductCount() && 3 == list.GetVisibleProductCount() );
            ASSERT_TRUE( "mygame" == list.GetVisibleProductId( 0 ) && "mygame-dlc" == list.GetVisibleProductId( 1 ) && "other" == list.GetVisibleProductId( 2 ) );
            ASSERT_TRUE( PRODMANGUI::CProductListForm::BADGE_NOT_INSTALLED == list.GetBadge( "mygame" ) );
            ASSERT_TRUE( "Install" == action.GetButtonText() && action.IsButtonEnabled() && "Not installed" == bar.GetMessageText() );
            ASSERT_TRUE( 0 == queue.GetEntryCount() );

            // the player presses Install: the sink of the form calls the manager
            ClickWidget( fixture.context, action.GetButton() );
            PRODMAN::CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target );
            CSlowReadHook slow( 80 );
            target->GetUpdater().SetReadHook( &slow );
            CInstalledIs installedOne( rig, "mygame", 1 );
            ASSERT_TRUE( PumpUntil( rig, fixture, installedOne, 60000, &seen, &action, &bar, &queue, "mygame" ) );
            target->GetUpdater().SetReadHook( GUCEF_NULL );
            fixture.Settle();

            ASSERT_TRUE( seen.SawLabel( "Pause" ) );
            ASSERT_TRUE( seen.progressShown && seen.maxProgress > 0.0f );
            ASSERT_TRUE( seen.SawMessage( "Downloading" ) );
            ASSERT_TRUE( seen.SawQueueState( TModel::TRANSFERSTATE_RUNNING ) );

            // installed: Play, up to date, a badge, an entry that is done
            ASSERT_TRUE( "Play" == action.GetButtonText() && action.IsButtonEnabled() && !action.IsProgressVisible() );
            ASSERT_TRUE( "Up to date" == bar.GetMessageText() && "Version 1.0.1, channel stable" == bar.GetVersionText() );
            ASSERT_TRUE( PRODMANGUI::CProductListForm::BADGE_READY == list.GetBadge( "mygame" ) && "Ready" == list.GetBadgeShownText( "mygame" ) );
            ASSERT_TRUE( 1 == queue.GetEntryCount() && queue.HasEntry( "mygame" ) );
            TModel::TEntryVector entries;
            queue.GetEntries( entries );
            ASSERT_TRUE( TModel::TRANSFERSTATE_DONE == entries[ 0 ].state && "My Game" == entries[ 0 ].name && "Install" == entries[ 0 ].kind );

            // the add-on can be installed now that its parent is: the list selects it, the button follows
            ASSERT_TRUE( PRODMANGUI::CProductListForm::BADGE_NOT_INSTALLED == list.GetBadge( "mygame-dlc" ) );
            ClickWidget( fixture.context, list.GetRowWidget( "mygame-dlc" ) );
            ASSERT_TRUE( "mygame-dlc" == list.GetSelectedProductId() );
            action.SetProductId( list.GetSelectedProductId() );
            bar.SetProductId( list.GetSelectedProductId() );
            ASSERT_TRUE( "Install" == action.GetButtonText() && action.IsButtonEnabled() && "mygame-dlc" == action.GetProductId() );
            action.SetProductId( "mygame" );
            bar.SetProductId( "mygame" );
            ASSERT_TRUE( "Play" == action.GetButtonText() );

            // Play: the process starts through the manager, the button says Launching and then Playing
            ClickWidget( fixture.context, action.GetButton() );
            ASSERT_TRUE( action.IsLaunching() && "Launching" == action.GetButtonText() );
            CStateIs running( rig, "mygame", TStatus::PRODUCTSTATE_RUNNING );
            ASSERT_TRUE( PumpUntil( rig, fixture, running, 30000 ) );
            ASSERT_TRUE( "Playing" == action.GetButtonText() && !action.IsButtonEnabled() && !action.IsLaunching() );
            ASSERT_TRUE( PRODMANGUI::CProductListForm::BADGE_RUNNING == list.GetBadge( "mygame" ) && "Running" == bar.GetMessageText() );
            ASSERT_TRUE( 1 <= launchedLog.GetCount() );

            // it stops again
            rig.running.SetRunning( "mygame", true );
            rig.PumpFor( 60 );
            rig.running.SetRunning( "mygame", false );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( PumpUntil( rig, fixture, ready, 30000 ) );
            ASSERT_TRUE( "Play" == action.GetButtonText() && action.IsButtonEnabled() );

            // a product that cannot be started: the manager says so with its launch event, the button tells the shell and goes back to Play
            ASSERT_TRUE( rig.manager->Install( "other", "", "", reason ) );
            CInstalledIs installedOther( rig, "other", 1 );
            ASSERT_TRUE( PumpUntil( rig, fixture, installedOther, 60000 ) );
            action.SetProductId( "other" );
            CActionLog launchFailed( &action, PRODMANGUI::CProductActionForm::ActionFailedEvent );
            ASSERT_TRUE( "Play" == action.GetButtonText() && action.IsButtonEnabled() );
            ClickWidget( fixture.context, action.GetButton() );
            const UInt64 failEnd = MonotonicMs() + 20000;
            while ( 0 == launchFailed.GetCount() && MonotonicMs() < failEnd )
            {
                rig.Pump();
                fixture.context->FlushChanges();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( 1 <= launchFailed.GetCount() && TStatus::PRODUCTACTION_PLAY == launchFailed.actions[ 0 ] && "other" == launchFailed.productIds[ 0 ] && "launch failed" == launchFailed.reasons[ 0 ] );
            CStateIs readyAgain( rig, "other", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( PumpUntil( rig, fixture, readyAgain, 30000 ) );
            ASSERT_TRUE( !action.IsLaunching() && "Play" == action.GetButtonText() && action.IsButtonEnabled() );
            action.SetProductId( "mygame" );

            // the queue form of gucefGUI over the model, and Remove takes the done entry away
            GUI::CTransferQueueForm queueForm( fixture.context );
            ASSERT_TRUE( queueForm.Build( "Updates" ) );
            queueForm.SetModel( &queue );
            queueForm.Refresh();
            ASSERT_TRUE( 2 == queueForm.GetEntryCount() && queueForm.IsActionShown( "mygame", TModel::TRANSFERACTION_REMOVE ) && !queueForm.IsActionShown( "mygame", TModel::TRANSFERACTION_PAUSE ) );
            ASSERT_TRUE( queueForm.RequestAction( "mygame", TModel::TRANSFERACTION_REMOVE ) );
            queueForm.Refresh();
            ASSERT_TRUE( 1 == queueForm.GetEntryCount() && 1 == queue.GetEntryCount() && queue.HasEntry( "other" ) );
            ASSERT_TRUE( queueForm.RequestAction( "other", TModel::TRANSFERACTION_REMOVE ) );
            queueForm.Refresh();
            ASSERT_TRUE( 0 == queueForm.GetEntryCount() && 0 == queue.GetEntryCount() );
            queueForm.SetModel( GUCEF_NULL );

            // the manager goes before the forms: they let go of it
            rig.Teardown();
            ASSERT_TRUE( GUCEF_NULL == action.GetProductManager() && GUCEF_NULL == bar.GetProductManager() && GUCEF_NULL == list.GetProductManager() && GUCEF_NULL == queue.GetProductManager() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The update banner of a program that updates itself: the offer, the download with Pause, and Restart now once the release is applied" )
    try
    {
        ASSERT_TRUE( PrepareCodecs() );
        CProductRig rig( "Banner" );
        rig.manager->SetCheckIntervalMs( 150 );
        ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
        ASSERT_TRUE( rig.dlcSource.Publish( "mygame-dlc", "stable", 1, MakeReleaseFiles( 1 ) ) );
        ASSERT_TRUE( rig.otherSource.Publish( "other", "stable", 1, MakeReleaseFiles( 1 ) ) );
        CORE::CString reason;
        ASSERT_TRUE( rig.Start( rig.MakeCatalogue(), reason ) );
        ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
        CInstalledIs installedOne( rig, "mygame", 1 );
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            ASSERT_TRUE( PumpUntil( rig, fixture, installedOne, 60000 ) );

            TBanner banner( fixture.context );
            ASSERT_TRUE( banner.Build() );
            CFakeClock clock;
            banner.SetClock( &clock );
            banner.SetProductManager( rig.manager );
            banner.SetProductId( "mygame" );
            banner.SetRunningVersion( "1.0.1" );
            CStringLog restart( &banner, TBanner::RestartRequestedEvent );
            ASSERT_TRUE( TBanner::BANNER_HIDDEN == banner.GetBannerState() && !banner.IsBannerShown() );

            // the next release comes out: the check finds it and the banner offers it
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 2, MakeReleaseFiles( 2, 4, 100000 ) ) );
            CBannerIs offered( banner, TBanner::BANNER_AVAILABLE );
            ASSERT_TRUE( PumpUntil( rig, fixture, offered, 30000 ) );
            fixture.Settle();
            ASSERT_TRUE( banner.IsBannerShown() && "Version 1.0.2 is available" == banner.GetMessageText() && "Update now" == banner.GetActionForm().GetButtonText() );

            // Update now: the manager fetches it, the banner shows the transfer with Pause
            ClickWidget( fixture.context, banner.GetActionForm().GetButton() );
            PRODMAN::CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target );
            CSlowReadHook slow( 60 );
            target->GetUpdater().SetReadHook( &slow );
            CBannerIs downloading( banner, TBanner::BANNER_DOWNLOADING );
            ASSERT_TRUE( PumpUntil( rig, fixture, downloading, 30000 ) );
            fixture.Settle();
            ASSERT_TRUE( banner.IsWidgetShown( "StatusHolder" ) && banner.IsWidgetShown( "ActionHolder" ) && !banner.IsWidgetShown( "Later" ) );

            // applied under the program that still runs the old release: restart
            CBannerIs ready( banner, TBanner::BANNER_READY );
            ASSERT_TRUE( PumpUntil( rig, fixture, ready, 60000 ) );
            target->GetUpdater().SetReadHook( GUCEF_NULL );
            fixture.Settle();
            ASSERT_TRUE( banner.IsBannerShown() && banner.IsWidgetShown( "Restart" ) && "2" == CORE::ToString( rig.StatusOf( "mygame" ).GetInstalledSequence() ) );
            ClickWidget( fixture.context, banner.GetButton( "Restart" ) );
            ASSERT_TRUE( 1 == restart.GetCount() && "mygame" == restart.GetLast() );

            // the program restarted on the new release: the strip is gone
            banner.SetRunningVersion( "1.0.2" );
            ASSERT_TRUE( TBanner::BANNER_HIDDEN == banner.GetBannerState() && !banner.IsBannerShown() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: the button, the status line, the list and the banner draw what they say through the software renderer" )
    try
    {
        // the button with the accent of a content pack
        {
            CFormFixture fixture;
            ASSERT_TRUE( GUCEF_NULL != fixture.context );
            if ( GUCEF_NULL != fixture.context )
            {
                PRODMANGUI::CProductActionForm action( fixture.context );
                ASSERT_TRUE( action.Build() );
                ASSERT_TRUE( action.SetAccentColourText( "#3366CC" ) );
                action.SetStatus( MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) ) );
                fixture.Settle();
                IMAGE::TPixelMapPtr frame = CaptureFrame( fixture.context );
                ASSERT_TRUE( !frame.IsNULL() );
                const GUI::CRect button = action.GetButton()->GetRect();
                ASSERT_TRUE( SameColour( GUI::CColour( 51, 102, 204, 255 ), PixelOf( frame, button.left + 8, button.top + button.height / 2 ), 3 ) );
                ASSERT_TRUE( CountColours( frame, button ) >= 2 );                      // the fill and the letters
                WriteShot( frame, "PmGui_ActionForm_Install" );

                // a transfer: the bar lies on the button, filled to half
                action.SetStatus( MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 500, 1000, 1000.0, 1000 ) );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                const GUI::CRect bar = action.GetProgressBar()->GetRect();
                const GUI::CColour barColour = action.GetProgressBar()->GetColourProperty( GUI::EWidgetProperty_BarColour );
                const GUI::CColour trackColour = action.GetProgressBar()->GetColourProperty( GUI::EWidgetProperty_BackgroundColour );
                ASSERT_TRUE( SameColour( barColour, PixelOf( frame, bar.left + 6, bar.top + bar.height / 2 ), 3 ) );
                ASSERT_TRUE( SameColour( trackColour, PixelOf( frame, bar.left + bar.width - 6, bar.top + bar.height / 2 ), 3 ) );
                WriteShot( frame, "PmGui_ActionForm_Download" );

                // not to be pressed: the fill of a disabled button
                action.SetStatus( MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_RUNNING ) );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                ASSERT_TRUE( SameColour( action.GetAccentColour().GetDisabledColour(), PixelOf( frame, button.left + 8, button.top + button.height / 2 ), 3 ) );

                // the ring of the keyboard
                action.SetStatus( MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) ) );
                fixture.context->SetFocus( action.GetButton() );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                const GUI::CRect root = action.GetRootWidget()->GetRect();
                ASSERT_TRUE( SameColour( PRODMANGUI::CAccentColour::GetFocusRingColour( GUI::CColour( 51, 102, 204, 255 ) ), PixelOf( frame, root.left + 1, root.top + root.height / 2 ), 3 ) );
                WriteShot( frame, "PmGui_ActionForm_Focus" );
            }
        }

        // the status line
        {
            CFormFixture fixture;
            ASSERT_TRUE( GUCEF_NULL != fixture.context );
            if ( GUCEF_NULL != fixture.context )
            {
                PRODMANGUI::CProductStatusBarForm bar( fixture.context );
                ASSERT_TRUE( bar.Build() );
                TStatus status = MakeTransfer( "mygame", "My Game", TStatus::PRODUCTSTATE_DOWNLOADING, 500, 1000, 3250585.0, 130000 );
                status.SetPhaseText( "downloading" );
                bar.SetStatus( status );
                fixture.Settle();
                IMAGE::TPixelMapPtr frame = CaptureFrame( fixture.context );
                ASSERT_TRUE( !frame.IsNULL() );
                const GUI::CRect progress = bar.GetWidget( "Progress" )->GetRect();
                const GUI::CColour barColour = bar.GetWidget( "Progress" )->GetColourProperty( GUI::EWidgetProperty_BarColour );
                const GUI::CColour trackColour = bar.GetWidget( "Progress" )->GetColourProperty( GUI::EWidgetProperty_BackgroundColour );
                ASSERT_TRUE( SameColour( barColour, PixelOf( frame, progress.left + 6, progress.top + progress.height / 2 ), 3 ) );
                ASSERT_TRUE( SameColour( trackColour, PixelOf( frame, progress.left + progress.width - 6, progress.top + progress.height / 2 ), 3 ) );
                ASSERT_TRUE( CountColours( frame, bar.GetWidget( "Message" )->GetRect() ) >= 2 );     // letters on the surface
                ASSERT_TRUE( CountColours( frame, bar.GetWidget( "Detail" )->GetRect() ) >= 2 );
                WriteShot( frame, "PmGui_StatusBarForm_Full" );
                bar.SetLayoutMode( PRODMANGUI::CProductStatusBarForm::LAYOUT_COMPACT );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                WriteShot( frame, "PmGui_StatusBarForm_Compact" );
                ASSERT_TRUE( CountColours( frame, bar.GetWidget( "Message" )->GetRect() ) >= 2 );
            }
        }

        // the list
        {
            CFormFixture fixture;
            ASSERT_TRUE( GUCEF_NULL != fixture.context );
            if ( GUCEF_NULL != fixture.context )
            {
                PRODMANGUI::CProductListForm list( fixture.context );
                ASSERT_TRUE( list.Build() );
                TStatus game = MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) );
                TStatus other = MakeStatus( "other", "Other Game", TStatus::PRODUCTSTATE_FAILED, Mask( TStatus::PRODUCTACTION_RETRY ) );
                TStatus::TVector statuses;
                statuses.push_back( game );
                statuses.push_back( other );
                list.SetProducts( statuses );
                ASSERT_TRUE( list.SelectProduct( "mygame" ) );
                fixture.Settle();
                fixture.context->InjectMouseMove( 1200, 900 );          // the pointer is not over a row
                IMAGE::TPixelMapPtr frame = CaptureFrame( fixture.context );
                ASSERT_TRUE( !frame.IsNULL() );
                const GUI::CRect selected = list.GetRowWidget( "mygame" )->GetRect();
                const GUI::CRect plain = list.GetRowWidget( "other" )->GetRect();
                ASSERT_TRUE( SameColour( GUI::CColour( 52, 92, 160, 255 ), PixelOf( frame, selected.left + 4, selected.top + 4 ), 3 ) );
                ASSERT_TRUE( SameColour( GUI::CColour( 40, 44, 54, 255 ), PixelOf( frame, plain.left + 4, plain.top + 4 ), 3 ) );
                const GUI::CRect pill = list.GetRowWidget( "mygame" )->GetChildWidget( "BadgeBox" )->GetRect();
                ASSERT_TRUE( SameColour( PRODMANGUI::CProductListForm::GetBadgeColour( PRODMANGUI::CProductListForm::BADGE_UPDATE_AVAILABLE ), PixelOf( frame, pill.left + 2, pill.top + 2 ), 3 ) );
                const GUI::CRect failedPill = list.GetRowWidget( "other" )->GetChildWidget( "BadgeBox" )->GetRect();
                ASSERT_TRUE( SameColour( PRODMANGUI::CProductListForm::GetBadgeColour( PRODMANGUI::CProductListForm::BADGE_FAILED ), PixelOf( frame, failedPill.left + 2, failedPill.top + 2 ), 3 ) );
                ASSERT_TRUE( CountColours( frame, pill ) >= 2 );                        // the word on the pill
                WriteShot( frame, "PmGui_ProductListForm_List" );

                list.SetStyle( PRODMANGUI::CProductListForm::STYLE_RAIL );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                const GUI::CRect railPill = list.GetRowWidget( "other" )->GetChildWidget( "BadgeBox" )->GetRect();
                ASSERT_TRUE( SameColour( PRODMANGUI::CProductListForm::GetBadgeColour( PRODMANGUI::CProductListForm::BADGE_FAILED ), PixelOf( frame, railPill.left + 1, railPill.top + 1 ), 3 ) );
                WriteShot( frame, "PmGui_ProductListForm_Rail" );
            }
        }

        // the banner
        {
            CFormFixture fixture;
            ASSERT_TRUE( GUCEF_NULL != fixture.context );
            if ( GUCEF_NULL != fixture.context )
            {
                TBanner banner( fixture.context );
                ASSERT_TRUE( banner.Build() );
                TStatus offer = MakeStatus( "self", "The Program", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) );
                offer.SetInstalledSequence( 1 );
                offer.SetAvailableSequence( 2 );
                offer.SetAvailableVersion( "2.0.0" );
                banner.SetStatus( offer );
                fixture.Settle();
                IMAGE::TPixelMapPtr frame = CaptureFrame( fixture.context );
                ASSERT_TRUE( !frame.IsNULL() );
                const GUI::CRect root = banner.GetRootWidget()->GetRect();
                ASSERT_TRUE( root.width > 400 && root.height >= 30 );
                ASSERT_TRUE( SameColour( GUI::CColour( 36, 40, 50, 255 ), PixelOf( frame, root.left + 4, root.top + root.height - 4 ), 3 ) );
                ASSERT_TRUE( CountColours( frame, banner.GetWidget( "Message" )->GetRect() ) >= 2 );
                const GUI::CRect laterRect = banner.GetButton( "Later" )->GetRect();
                ASSERT_TRUE( CountColours( frame, laterRect ) >= 2 );
                WriteShot( frame, "PmGui_UpdateBannerForm_Available" );

                banner.SetUpdateStaged( true );
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                const GUI::CRect restart = banner.GetButton( "Restart" )->GetRect();
                ASSERT_TRUE( SameColour( banner.GetButton( "Restart" )->GetColourProperty( GUI::EWidgetProperty_BackgroundColour ), PixelOf( frame, restart.left + 5, restart.top + restart.height / 2 ), 3 ) );
                WriteShot( frame, "PmGui_UpdateBannerForm_Ready" );
                banner.SetUpdateStaged( false );

                // hidden: the surface under it shows
                banner.ClearStatus();
                fixture.Settle();
                frame = CaptureFrame( fixture.context );
                ASSERT_FALSE( SameColour( GUI::CColour( 36, 40, 50, 255 ), PixelOf( frame, root.left + 4, root.top + root.height - 4 ), 0 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
