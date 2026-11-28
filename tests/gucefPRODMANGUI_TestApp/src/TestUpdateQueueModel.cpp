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
#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#include "gucefPRODMANGUI_CProductManagerActionSink.h"
#define GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H ? */

#include "TestUpdateQueueModel.h"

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
typedef GUI::CITransferQueueModel TModel;
typedef PRODMANGUI::CUpdateQueueModel TQueue;

namespace {

/** Takes the place of the file manager of the system for the length of a test and notes what it was asked to show */
class CRecordingFileManager : public CORE::CIFileManagerHandler
{
    public:

    CRecordingFileManager( void ) : CORE::CIFileManagerHandler(), result( true ), calls( 0 ), lastPath(), lastIsFile( true ), m_previous( CORE::SetFileManagerHandler( this ) ) {}

    virtual ~CRecordingFileManager() GUCEF_VIRTUAL_OVERRIDE { CORE::SetFileManagerHandler( m_previous ); }

    virtual bool ShowPath( const CORE::CString& nativePath, bool isFile ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        lastPath = nativePath;
        lastIsFile = isFile;
        return result;
    }

    bool result;
    UInt32 calls;
    CORE::CString lastPath;
    bool lastIsFile;

    private:

    CORE::CIFileManagerHandler* m_previous;
};

bool
Find( const TQueue& model, const char* id, TModel::TEntry& entry )
{
    TModel::TEntryVector entries;
    model.GetEntries( entries );
    for ( UInt32 i=0; i<(UInt32) entries.size(); ++i )
    {
        if ( entries[ i ].id == id )
        {
            entry = entries[ i ];
            return true;
        }
    }
    return false;
}

bool
Available( const TQueue& model, const char* id, TModel::ETransferAction action )
{
    TModel::TEntry entry;
    return Find( model, id, entry ) && model.IsActionAvailable( entry, action );
}

TStatus
Working( const char* id, TStatus::TProductState state, UInt32 mask )
{
    TStatus status = MakeStatus( id, id, state, mask );
    status.SetBytesTotal( 1000 );
    status.SetBytesDone( 250 );
    return status;
}

/** Every action of the transfer queue form as a letter: p(ause) r(esume) c(ancel) t(retry) x (remove) o(pen folder) */
CORE::CString
Offered( const TQueue& model, const char* id )
{
    static const char letters[] = "prctxo";
    CORE::CString offered;
    for ( UInt32 a=0; a<(UInt32) TModel::TRANSFERACTION_COUNT; ++a )
    {
        if ( Available( model, id, (TModel::ETransferAction) a ) )
        {
            const char letter[ 2 ] = { letters[ a ], 0 };
            offered += letter;
        }
    }
    return offered;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUpdateQueueModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.UpdateQueueModel" );

    GUCEF_TESTFW_TESTCASE( "Rows: one per product that works or waits, with the state, the bytes, the rate and the seconds left; products at rest have none" )
    try
    {
        TQueue model;
        CEventCount changed( &model, TModel::EntriesChangedEvent );

        TStatus::TVector statuses;
        statuses.push_back( Working( "queued", TStatus::PRODUCTSTATE_QUEUED, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        TStatus download = MakeTransfer( "download", "Big Game", TStatus::PRODUCTSTATE_DOWNLOADING, 400, 1000, 100.0, 6000 );
        download.SetInstalledVersion( "1.0.0" );
        download.SetAvailableVersion( "1.1.0" );
        download.SetChannel( "stable" );
        statuses.push_back( download );
        statuses.push_back( Working( "verify", TStatus::PRODUCTSTATE_VERIFYING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        statuses.push_back( Working( "apply", TStatus::PRODUCTSTATE_APPLYING, 0 ) );
        statuses.push_back( Working( "repair", TStatus::PRODUCTSTATE_REPAIRING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        TStatus paused = Working( "paused", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_RESUME ) );
        paused.SetPaused( true );
        statuses.push_back( paused );
        statuses.push_back( MakeStatus( "ready", "Ready", TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) ) );
        statuses.push_back( MakeStatus( "offline", "Offline", TStatus::PRODUCTSTATE_UNAVAILABLE, Mask( TStatus::PRODUCTACTION_RETRY ) ) );
        TStatus pausedNothing = MakeStatus( "paused-empty", "Empty", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_RESUME ) );
        pausedNothing.SetPaused( true );
        statuses.push_back( pausedNothing );
        TStatus failed = MakeStatus( "failed", "Failed Game", TStatus::PRODUCTSTATE_FAILED, Mask( TStatus::PRODUCTACTION_RETRY, TStatus::PRODUCTACTION_REPAIR ) );
        failed.SetLastError( "disk full" );
        statuses.push_back( failed );
        model.SetStatuses( statuses );

        ASSERT_TRUE( 1 == changed.count );
        ASSERT_TRUE( 7 == model.GetEntryCount() );
        ASSERT_FALSE( model.HasEntry( "ready" ) || model.HasEntry( "offline" ) || model.HasEntry( "paused-empty" ) );

        TModel::TEntry entry;
        ASSERT_TRUE( Find( model, "queued", entry ) && TModel::TRANSFERSTATE_QUEUED == entry.state && "Install" == entry.kind );
        ASSERT_TRUE( Find( model, "download", entry ) && TModel::TRANSFERSTATE_RUNNING == entry.state && "Update" == entry.kind && "Big Game" == entry.name );
        ASSERT_TRUE( 400 == entry.doneBytes && 1000 == entry.totalBytes && 100 == entry.bytesPerSecond && 6 == entry.secondsLeft && "1.1.0 (stable)" == entry.detail );
        ASSERT_TRUE( entry.GetProgress() > 0.39f && entry.GetProgress() < 0.41f );
        ASSERT_TRUE( Find( model, "verify", entry ) && TModel::TRANSFERSTATE_FINISHING == entry.state && "Verifying" == entry.stateText );
        ASSERT_TRUE( Find( model, "apply", entry ) && TModel::TRANSFERSTATE_FINISHING == entry.state && "Applying" == entry.stateText );
        ASSERT_TRUE( Find( model, "repair", entry ) && TModel::TRANSFERSTATE_RUNNING == entry.state && "Repairing" == entry.stateText && "Repair" == entry.kind );
        ASSERT_TRUE( Find( model, "paused", entry ) && TModel::TRANSFERSTATE_PAUSED == entry.state );
        ASSERT_TRUE( Find( model, "failed", entry ) && TModel::TRANSFERSTATE_FAILED == entry.state && "disk full" == entry.message );

        // the order is the order the work came in
        TModel::TEntryVector entries;
        model.GetEntries( entries );
        ASSERT_TRUE( "queued" == entries[ 0 ].id && "download" == entries[ 1 ].id && "failed" == entries[ 6 ].id );

        // the same statuses again: nothing changed
        const UInt32 count = changed.count;
        ASSERT_FALSE( model.UpdateStatus( download ) );
        ASSERT_TRUE( count == changed.count );

        // the work goes on: the bytes change the entry
        download.SetBytesDone( 800 );
        ASSERT_TRUE( model.UpdateStatus( download ) && count + 1 == changed.count );
        ASSERT_TRUE( Find( model, "download", entry ) && 800 == entry.doneBytes );

        // the source goes away in the middle of it: the entry waits and says so; a product that was never busy gets no entry
        TStatus away = MakeStatus( "download", "Big Game", TStatus::PRODUCTSTATE_UNAVAILABLE, Mask( TStatus::PRODUCTACTION_RETRY ) );
        away.SetRetryInMs( 3000 );
        ASSERT_TRUE( model.UpdateStatus( away ) );
        ASSERT_TRUE( Find( model, "download", entry ) && TModel::TRANSFERSTATE_QUEUED == entry.state && "Waiting for a source" == entry.stateText && "Waiting for a source, retry in 3 s" == entry.message );
        ASSERT_FALSE( model.UpdateStatus( MakeStatus( "never", "Never", TStatus::PRODUCTSTATE_UNAVAILABLE ) ) );

        // done
        ASSERT_TRUE( model.UpdateStatus( MakeStatus( "download", "Big Game", TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) ) ) );
        ASSERT_TRUE( Find( model, "download", entry ) && TModel::TRANSFERSTATE_DONE == entry.state && "finished" == entry.message && entry.IsEnded() );
        ASSERT_TRUE( 1.0f == entry.GetProgress() );

        // a product that left the catalogue
        statuses.erase( statuses.begin() );
        model.SetStatuses( statuses );
        ASSERT_FALSE( model.HasEntry( "queued" ) );
        ASSERT_TRUE( model.RemoveProduct( "failed" ) && !model.RemoveProduct( "failed" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Actions: what an entry offers follows its state and what the manager offers, and each action is a call of the sink" )
    try
    {
        TQueue model;
        CFakeActionSink sink;
        model.SetActionSink( &sink );
        ASSERT_TRUE( &sink == model.GetActionSink() );

        TStatus::TVector statuses;
        statuses.push_back( Working( "queued", TStatus::PRODUCTSTATE_QUEUED, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        statuses.push_back( Working( "running", TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        statuses.push_back( Working( "applying", TStatus::PRODUCTSTATE_APPLYING, 0 ) );
        TStatus paused = Working( "paused", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_RESUME, TStatus::PRODUCTACTION_PLAY ) );
        paused.SetPaused( true );
        statuses.push_back( paused );
        TStatus failed = MakeStatus( "failed", "Failed", TStatus::PRODUCTSTATE_FAILED, Mask( TStatus::PRODUCTACTION_RETRY, TStatus::PRODUCTACTION_REPAIR ) );
        failed.SetLastError( "no source" );
        statuses.push_back( failed );
        model.SetStatuses( statuses );

        ASSERT_TRUE( "pc" == Offered( model, "queued" ) );
        ASSERT_TRUE( "pc" == Offered( model, "running" ) );
        ASSERT_TRUE( Offered( model, "applying" ).IsNULLOrEmpty() );          // an apply cannot be stopped
        ASSERT_TRUE( "rc" == Offered( model, "paused" ) );
        ASSERT_TRUE( "tx" == Offered( model, "failed" ) );

        // pause, resume, retry
        ASSERT_TRUE( model.PerformAction( "running", TModel::TRANSFERACTION_PAUSE ) );
        ASSERT_TRUE( 1 == sink.GetCallCount() && "running" == sink.productIds[ 0 ] && TStatus::PRODUCTACTION_PAUSE == sink.actions[ 0 ] );
        ASSERT_TRUE( model.PerformAction( "paused", TModel::TRANSFERACTION_RESUME ) );
        ASSERT_TRUE( "paused" == sink.productIds[ 1 ] && TStatus::PRODUCTACTION_RESUME == sink.actions[ 1 ] );
        ASSERT_TRUE( model.PerformAction( "failed", TModel::TRANSFERACTION_RETRY ) );
        ASSERT_TRUE( "failed" == sink.productIds[ 2 ] && TStatus::PRODUCTACTION_RETRY == sink.actions[ 2 ] );

        // an action the entry does not offer is not carried out
        ASSERT_FALSE( model.PerformAction( "applying", TModel::TRANSFERACTION_PAUSE ) );
        ASSERT_FALSE( model.PerformAction( "queued", TModel::TRANSFERACTION_RESUME ) );
        ASSERT_FALSE( model.PerformAction( "queued", TModel::TRANSFERACTION_REMOVE ) );
        ASSERT_FALSE( model.PerformAction( "nothing", TModel::TRANSFERACTION_PAUSE ) );
        ASSERT_TRUE( 3 == sink.GetCallCount() );

        // a sink that refuses
        sink.accept = false;
        ASSERT_FALSE( model.PerformAction( "queued", TModel::TRANSFERACTION_PAUSE ) );
        ASSERT_TRUE( 4 == sink.GetCallCount() );
        sink.accept = true;

        // cancel is a pause and the entry is Cancelled; it can be tried again, which takes the work up again, or removed
        CEventCount changed( &model, TModel::EntriesChangedEvent );
        ASSERT_TRUE( model.PerformAction( "queued", TModel::TRANSFERACTION_CANCEL ) );
        ASSERT_TRUE( 5 == sink.GetCallCount() && TStatus::PRODUCTACTION_PAUSE == sink.actions[ 4 ] && 1 == changed.count );
        TModel::TEntry entry;
        ASSERT_TRUE( Find( model, "queued", entry ) && TModel::TRANSFERSTATE_CANCELLED == entry.state && entry.IsEnded() && "stopped by the player" == entry.message );
        // the manager says the product is paused now (and the work stays out of the list of the running)
        TStatus nowPaused = Working( "queued", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_RESUME ) );
        nowPaused.SetPaused( true );
        ASSERT_TRUE( model.UpdateStatus( nowPaused ) );
        ASSERT_TRUE( Find( model, "queued", entry ) && TModel::TRANSFERSTATE_CANCELLED == entry.state );
        ASSERT_TRUE( "tx" == Offered( model, "queued" ) );
        ASSERT_TRUE( model.PerformAction( "queued", TModel::TRANSFERACTION_RETRY ) );
        ASSERT_TRUE( 6 == sink.GetCallCount() && TStatus::PRODUCTACTION_RESUME == sink.actions[ 5 ] );
        // and it runs again
        ASSERT_TRUE( model.UpdateStatus( Working( "queued", TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) ) );
        ASSERT_TRUE( Find( model, "queued", entry ) && TModel::TRANSFERSTATE_RUNNING == entry.state );

        // cancelling what is paused needs no call of the manager
        ASSERT_TRUE( model.PerformAction( "paused", TModel::TRANSFERACTION_CANCEL ) );
        ASSERT_TRUE( 6 == sink.GetCallCount() );
        ASSERT_TRUE( Find( model, "paused", entry ) && TModel::TRANSFERSTATE_CANCELLED == entry.state );

        // remove: only what has ended; a failure that was removed stays away until the product is something else
        ASSERT_TRUE( model.PerformAction( "failed", TModel::TRANSFERACTION_REMOVE ) );
        ASSERT_FALSE( model.HasEntry( "failed" ) );
        ASSERT_FALSE( model.UpdateStatus( failed ) );
        ASSERT_FALSE( model.HasEntry( "failed" ) );
        ASSERT_FALSE( model.UpdateStatus( MakeStatus( "failed", "Failed", TStatus::PRODUCTSTATE_READY ) ) );
        ASSERT_TRUE( model.UpdateStatus( failed ) && model.HasEntry( "failed" ) );

        // done entries are removed too
        ASSERT_TRUE( model.UpdateStatus( MakeStatus( "running", "running", TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) ) ) );
        ASSERT_TRUE( "x" == Offered( model, "running" ) );
        ASSERT_TRUE( model.PerformAction( "running", TModel::TRANSFERACTION_REMOVE ) && !model.HasEntry( "running" ) );
        ASSERT_FALSE( model.UpdateStatus( MakeStatus( "running", "running", TStatus::PRODUCTSTATE_READY ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Open folder: the folder the application knows goes to the sink; without a sink nothing is carried out" )
    try
    {
        TQueue model;
        TStatus::TVector statuses;
        statuses.push_back( Working( "game", TStatus::PRODUCTSTATE_DOWNLOADING, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
        model.SetStatuses( statuses );
        ASSERT_TRUE( "pc" == Offered( model, "game" ) );
        model.SetProductFolder( "game", "/games/game" );
        ASSERT_TRUE( "pco" == Offered( model, "game" ) );
        TModel::TEntry entry;
        ASSERT_TRUE( Find( model, "game", entry ) && "/games/game" == entry.folder );

        // no sink, no manager: nothing can be paused; the folder is shown by the file manager of the system, the default of the model
        ASSERT_FALSE( model.PerformAction( "game", TModel::TRANSFERACTION_PAUSE ) );
        {
            CRecordingFileManager fileManager;
            ASSERT_TRUE( model.PerformAction( "game", TModel::TRANSFERACTION_OPEN_FOLDER ) );
            ASSERT_TRUE( 1 == fileManager.calls && "/games/game" == fileManager.lastPath );
            fileManager.result = false;
            ASSERT_FALSE( model.PerformAction( "game", TModel::TRANSFERACTION_OPEN_FOLDER ) );
            ASSERT_TRUE( 2 == fileManager.calls );

            // the sink of the manager on its own: an empty folder is refused before the file manager hears of it
            PRODMANGUI::CProductManagerActionSink managerSink;
            CORE::CString reason;
            ASSERT_FALSE( managerSink.OpenFolder( "game", CORE::CString::Empty, reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            ASSERT_TRUE( 2 == fileManager.calls );
            fileManager.result = true;
            ASSERT_TRUE( managerSink.OpenFolder( "game", "/games/other", reason ) );
            ASSERT_TRUE( 3 == fileManager.calls && "/games/other" == fileManager.lastPath );
        }

        CFakeActionSink sink;
        model.SetActionSink( &sink );
        ASSERT_TRUE( model.PerformAction( "game", TModel::TRANSFERACTION_OPEN_FOLDER ) );
        ASSERT_TRUE( 1 == sink.folders.size() && "/games/game" == sink.folders[ 0 ] && "game" == sink.folderProducts[ 0 ] && 0 == sink.GetCallCount() );
        sink.acceptFolder = false;
        ASSERT_FALSE( model.PerformAction( "game", TModel::TRANSFERACTION_OPEN_FOLDER ) );
        model.SetProductFolder( "game", CORE::CString::Empty );
        ASSERT_TRUE( "pc" == Offered( model, "game" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The transfer queue form of gucefGUI shows the model and its buttons reach the sink" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TQueue model;
            CFakeActionSink sink;
            model.SetActionSink( &sink );
            TStatus::TVector statuses;
            statuses.push_back( MakeTransfer( "game", "Big Game", TStatus::PRODUCTSTATE_DOWNLOADING, 400, 1000, 100.0, 6000 ) );
            statuses.push_back( Working( "other", TStatus::PRODUCTSTATE_QUEUED, Mask( TStatus::PRODUCTACTION_PAUSE ) ) );
            model.SetStatuses( statuses );

            GUI::CTransferQueueForm form( fixture.context );
            ASSERT_TRUE( form.Build( "Updates" ) );
            form.SetModel( &model );
            form.Refresh();
            fixture.Settle();
            form.Refresh();
            ASSERT_TRUE( 2 == form.GetEntryCount() && !form.IsEmptyStateShown() );
            ASSERT_TRUE( form.IsActionShown( "game", TModel::TRANSFERACTION_PAUSE ) && form.IsActionShown( "game", TModel::TRANSFERACTION_CANCEL ) && !form.IsActionShown( "game", TModel::TRANSFERACTION_RESUME ) );

            // a press of the button of the row: the model carries it out through the sink
            ASSERT_TRUE( form.RequestAction( "game", TModel::TRANSFERACTION_PAUSE ) );
            ASSERT_TRUE( 1 == sink.GetCallCount() && "game" == sink.productIds[ 0 ] && TStatus::PRODUCTACTION_PAUSE == sink.actions[ 0 ] );
            ASSERT_FALSE( form.RequestAction( "game", TModel::TRANSFERACTION_REMOVE ) );

            // the state follows: the buttons change with it
            TStatus paused = Working( "game", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_RESUME ) );
            paused.SetPaused( true );
            ASSERT_TRUE( model.UpdateStatus( paused ) );
            form.Refresh();
            fixture.Settle();
            ASSERT_TRUE( TModel::TRANSFERSTATE_PAUSED == form.GetEntry( (UInt32) form.FindEntryIndex( "game" ) ).state );
            ASSERT_TRUE( form.IsActionShown( "game", TModel::TRANSFERACTION_RESUME ) && !form.IsActionShown( "game", TModel::TRANSFERACTION_PAUSE ) );
            form.SetModel( GUCEF_NULL );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
