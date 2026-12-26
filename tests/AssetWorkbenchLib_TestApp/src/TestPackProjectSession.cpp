/*
 *  AssetWorkbenchLib_TestApp: Tests of the open pack project and its history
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#include "AssetConverterLib_CPackProjectOperationRequest.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#include "TestAssetWorkbenchSupport.h"
#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H
#include "AssetWorkbenchLib_CPackCredentialKeySource.h"
#define ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H
#endif /* ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H ? */

#include "TestPackProjectSession.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------*/

static const char* const PoolProjectPlugins = "PackProjectTestPlugins";

/*-------------------------------------------------------------------------*/

static CORE::CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( CORE::DirExists( path ) )
            return path;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static bool
CopyTree( const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;

    CORE::CreateDirs( to );
    CORE::CFileSystemIterator entry;
    if ( !entry.FindFirst( from ) )
        return false;
    do
    {
        const CORE::CString name = entry.GetResourceName();
        if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
            continue;
        const CORE::CString source = from + "/" + name;
        const CORE::CString target = to + "/" + name;
        if ( entry.IsADirectory() ? !CopyTree( source, target ) : !CORE::CopyFile( source, target, true ) )
            return false;
    }
    while ( entry.FindNext() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackSessionBench::LoadBuildPlugins( void )
{GUCEF_TRACE;

    static bool isLoaded = false;
    if ( isLoaded )
        return true;
    AUDIO::CAudioGlobal::Instance();     // the registry of the plugins for audio codecs
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[] = { "codecspluginZSTD", "vfspluginGUPPACK", "imgpluginFreeImage", "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "audiocodecpluginOGG", "audiocodecpluginFLAC" };
    for ( size_t i=0; i<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !pluginControl.AddPluginFromDir( path + "_d", PoolProjectPlugins, true ) && !pluginControl.AddPluginFromDir( path, PoolProjectPlugins, true ) )
            return false;
    }
    isLoaded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

CPackSessionBench::CPackSessionBench( void )
    : CORE::CObserver()
    , session()
    , result()
    , folder()
    , lastMessage()
    , projectChanges( 0 )
    , planChanges( 0 )
    , finishedOperations( 0 )
    , finishedPublications( 0 )
    , messages( 0 )
{GUCEF_TRACE;

    SubscribeTo( &session );
}

/*-------------------------------------------------------------------------*/

CPackSessionBench::~CPackSessionBench()
{GUCEF_TRACE;

    session.Shutdown();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CPackSessionBench::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CPackProjectSession::ProjectChangedEvent == eventId )
        ++projectChanges;
    else
    if ( CPackProjectSession::PlanChangedEvent == eventId )
        ++planChanges;
    else
    if ( CPackProjectSession::OperationFinishedEvent == eventId )
        ++finishedOperations;
    else
    if ( CPackProjectSession::PublishFinishedEvent == eventId )
        ++finishedPublications;
    else
    if ( CPackProjectSession::MessageEvent == eventId )
    {
        ++messages;
        lastMessage = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackSessionBench::GetProjectFile( void ) const
{GUCEF_TRACE;

    return folder + "/example.packproject.json";
}

/*-------------------------------------------------------------------------*/

bool
CPackSessionBench::SetUp( const CORE::CString& name, UInt32 extraItems )
{GUCEF_TRACE;

    const CORE::CString example = FindExampleFolder();
    folder = MakeCleanTestDir( "pack_" + name );
    if ( example.IsNULLOrEmpty() || !CopyTree( example, folder ) )
        return false;
    if ( extraItems > 0 )
    {
        CORE::CString text;
        CORE::CString items;
        if ( !CORE::LoadTextFileAsString( GetProjectFile(), text ) )
            return false;
        for ( UInt32 i=0; i<extraItems; ++i )
        {
            const CORE::CString number = CORE::UInt32ToString( i );
            items += "{\"id\":\"extra-" + number + "\",\"type\":\"image\",\"placements\":[{\"pack\":\"base\",\"path\":\"extra/group" + CORE::UInt32ToString( i / 100 ) + "/picture-" + number + ".dds\",\"format\":\"auto\"}]},";
        }
        text = text.ReplaceSubstr( "\"items\": [", "\"items\": [" + items );
        if ( !CORE::WriteStringAsTextFile( GetProjectFile(), text, true, "\n" ) )
            return false;
    }
    TPackProjectProblemVector problems;
    const bool isOpen = session.OpenFile( GetProjectFile(), problems );
    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackSessionBench: " << problems[ p ].GetText() );
    return isOpen;
}

/*-------------------------------------------------------------------------*/

bool
CPackSessionBench::Run( const CORE::CString& operation, const CORE::CString& argumentsAsJson, const CORE::CString& author )
{GUCEF_TRACE;

    CORE::CDataNode arguments;
    result = CPackProjectOperationResult();
    if ( !CCanonicalJson::Parse( argumentsAsJson, arguments ) )
        return false;
    const bool success = session.RunOperation( operation, arguments, author, result );
    if ( !success )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackSessionBench: " << operation << ": " << result.GetCode() << ": " << result.GetMessage() );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackSessionBench::EditItem( const CORE::CString& changeAsJson )
{GUCEF_TRACE;

    return Run( CPackProjectOperations::ItemsEdit, "{\"apply\":true,\"operations\":[" + changeAsJson + "]}" );
}

/*-------------------------------------------------------------------------*/

bool
CPackSessionBench::Edit( const CORE::CString& changeAsJson )
{GUCEF_TRACE;

    return Run( CPackProjectOperations::Edit, "{\"apply\":true,\"operations\":[" + changeAsJson + "]}" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackSessionBench::GetText( void ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    session.GetProject().Serialize( document, CORE::CDataNodeSerializableSettings() );
    return CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

/** An edit of a tool: it runs in a thread of a pool */
class CToolEditTask : public CORE::CTaskConsumer
{
    public:

    CPackProjectSession* session;
    CORE::CString json;
    volatile bool success;

    CToolEditTask( void )
        : CORE::CTaskConsumer()
        , session( GUCEF_NULL )
        , json()
        , success( false )
    {GUCEF_TRACE;

    }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CPackProjectOperationRequest request;
        CPackProjectOperationResult result;
        request.SetOperation( CPackProjectOperations::ItemsEdit );
        request.SetAuthor( "an assistant" );
        request.SetMayWrite( true );
        if ( CCanonicalJson::Parse( json, request.GetArguments() ) )
            success = CPackProjectOperations( *session ).Run( request, result );
        if ( !success )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSessionTests: " << result.GetMessage() );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return "PackProjectToolEdit";
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectSessionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PackProjectSession" );

    GUCEF_TESTFW_TESTCASE( "A project of the disk opens, is edited by operations, undone, done again, saved and opened again" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "history" ) );
            REQUIRE( bench.session.IsOpen() && !bench.session.IsModified() && !bench.session.CanUndo() );
            REQUIRE( 8 == bench.session.GetProject().GetItems().size() );
            const CORE::CString original = bench.GetText();

            const char* const edits[] = {
                "{\"action\":\"change\",\"id\":\"frame\",\"item\":{\"notes\":\"the border\",\"placements\":[{\"pack\":\"base\",\"path\":\"ui/frame.png\",\"format\":\"png\"}]}}",
                "{\"action\":\"add\",\"id\":\"panel\",\"item\":{\"type\":\"image\",\"placements\":[{\"pack\":\"base\",\"path\":\"ui/panel.dds\"}]}}",
                "{\"action\":\"remove\",\"id\":\"readme\"}",
                "{\"action\":\"unlink\",\"id\":\"checker\"}" };
            CORE::CString::StringVector states;
            states.push_back( original );
            for ( size_t e=0; e<sizeof( edits ) / sizeof( edits[ 0 ] ); ++e )
            {
                REQUIRE( bench.EditItem( edits[ e ] ) );
                states.push_back( bench.GetText() );
                REQUIRE( states[ e ] != states[ e + 1 ] );
            }
            REQUIRE( bench.Edit( "{\"set\":\"pack\",\"id\":\"extra\",\"value\":{\"variants\":[\"desktop/modern\"]}}" ) );
            states.push_back( bench.GetText() );
            REQUIRE( bench.Edit( "{\"set\":\"variant\",\"parent\":\"desktop\",\"id\":\"modern\",\"value\":{\"overrides\":{\"textures\":{\"maxDimension\":512}}}}" ) );
            states.push_back( bench.GetText() );
            REQUIRE( bench.Edit( "{\"set\":\"settings\",\"value\":{\"view\":{\"pixelSizeAtNearest\":0.25}}}" ) );
            states.push_back( bench.GetText() );
            REQUIRE( states[ states.size() - 1 ] != states[ states.size() - 2 ] );
            REQUIRE( bench.session.IsModified() );
            for ( size_t s=states.size() - 1; s>0; --s )
            {
                REQUIRE( bench.session.GetUndoText().HasSubstr( "user", true ) >= 0 );
                REQUIRE( bench.session.Undo() );
                REQUIRE( states[ s - 1 ] == bench.GetText() );
            }
            REQUIRE( !bench.session.IsModified() && !bench.session.CanUndo() && !bench.session.Undo() );
            for ( size_t s=1; s<states.size(); ++s )
            {
                REQUIRE( bench.session.Redo() );
                REQUIRE( states[ s ] == bench.GetText() );
            }
            REQUIRE( bench.session.IsModified() && !bench.session.CanRedo() );

            TPackProjectProblemVector problems;
            REQUIRE( bench.session.Save( problems ) && !bench.session.IsModified() );
            REQUIRE( bench.session.Undo() && bench.session.IsModified() );
            REQUIRE( bench.session.Redo() && !bench.session.IsModified() );
            const CORE::CString file = bench.GetProjectFile();
            bench.session.Close();
            REQUIRE( !bench.session.IsOpen() );
            REQUIRE( bench.session.OpenFile( file, problems ) );
            REQUIRE( states.back() == bench.GetText() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Save does not write over a file that something else changed" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "conflict" ) );
            CORE::CString text;
            REQUIRE( CORE::LoadTextFileAsString( bench.GetProjectFile(), text ) );
            const CORE::CString other = text.ReplaceSubstr( "for a second surface", "for another surface" );
            REQUIRE( other != text && CORE::WriteStringAsTextFile( bench.GetProjectFile(), other, true, "\n" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"frame\",\"item\":{\"notes\":\"mine\"}}" ) );
            TPackProjectProblemVector problems;
            REQUIRE( !bench.session.Save( problems ) && !problems.empty() && bench.session.IsModified() );
            CORE::CString present;
            REQUIRE( CORE::LoadTextFileAsString( bench.GetProjectFile(), present ) );
            REQUIRE( present.HasSubstr( "for another surface", true ) > 0 && present.HasSubstr( "mine", true ) < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An asset that the workbench shows is linked in the background, traced, told and undone; a wrong type is refused with the reason" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "link" ) );
            CAssetMounter mounter;
            CORE::CString point;
            REQUIRE( mounter.MountUnique( bench.folder + "/articles", point ) );
            bench.session.SetMounter( &mounter );
            REQUIRE( bench.EditItem( "{\"action\":\"add\",\"id\":\"alert\",\"item\":{\"type\":\"audio\",\"placements\":[{\"pack\":\"base\",\"path\":\"sounds/alert.ogg\"}]}}" ) );
            CORE::CString::StringVector open;
            bench.session.GetOpenItems( open );
            REQUIRE( 2 == open.size() );
            bench.session.SetLookingFor( "alert" );

            CORE::CString message;
            REQUIRE( CPackProjectSession::ASSETMARK_LINKED == bench.session.GetAssetMark( point + "/sounds/click.wav" ) );
            REQUIRE( bench.session.LinkShownAsset( point + "/sounds/click.wav", "alert", message ) );
            REQUIRE( bench.session.GetProject().FindItem( "alert" )->GetLink().GetAssetPath().IsNULLOrEmpty() );
            REQUIRE( bench.session.WaitUntilIdle( 30000 ) );
            const CPackProjectItem* alert = bench.session.GetProject().FindItem( "alert" );
            REQUIRE( GUCEF_NULL != alert && "sounds/click.wav" == alert->GetLink().GetAssetPath() && 64 == alert->GetLink().GetSha256().Length() );
            REQUIRE( 0 == bench.lastMessage.HasSubstr( "Linked. Traced to original click.wav", true ) );
            // the next open item is looked for
            REQUIRE( "intro" == bench.session.GetLookingFor() );
            REQUIRE( bench.session.Undo() && bench.session.GetProject().FindItem( "alert" )->GetLink().GetAssetPath().IsNULLOrEmpty() );

            // a plan writes what it derived into the project
            REQUIRE( bench.session.WaitUntilIdle( 30000 ) );
            const UInt32 before = bench.messages;
            const CORE::CString text = bench.GetText();
            REQUIRE( bench.session.LinkShownAsset( point + "/pictures/frame.png", "alert", message ) );
            REQUIRE( bench.session.WaitUntilIdle( 30000 ) );
            REQUIRE( bench.messages == before + 1 && 0 == bench.lastMessage.HasSubstr( "Not linked: ", true ) && bench.lastMessage.Length() > 20 );
            REQUIRE( text == bench.GetText() );

            // what no mount holds is told at once
            REQUIRE( !bench.session.LinkShownAsset( "elsewhere/frame.png", "checker", message ) && message.HasSubstr( "Configuration", true ) > 0 );

            REQUIRE( bench.session.AddShownAssetAsItem( point + "/texts/readme.txt", CORE::CString::Empty, message ) && bench.session.WaitUntilIdle( 30000 ) );
            REQUIRE( 10 == bench.session.GetProject().GetItems().size() && 0 == bench.lastMessage.HasSubstr( "Added as ", true ) );
            bench.session.Shutdown();
            mounter.UnmountAll();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "What was saved without a project waits in the tray of the user until a project takes it over" )
        try
        {
            CAssetMounter mounter;
            CORE::CString point;
            CORE::CString message;
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "tray" ) );
            const CORE::CString file = bench.GetProjectFile();
            bench.session.Close();
            REQUIRE( mounter.MountUnique( bench.folder, point ) );
            bench.session.SetMounter( &mounter );
            REQUIRE( bench.session.SaveShownAssetForLater( point + "/articles/sounds/tone.wav", "a hum", message ) );
            REQUIRE( bench.session.SaveShownAssetForLater( point + "/needs.csv", "no mount holds it", message ) );
            REQUIRE( 2 == bench.session.GetTray().size() && 2 == bench.session.GetUserTray().size() );
            REQUIRE( CPackProjectSession::ASSETMARK_SAVED == bench.session.GetAssetMark( point + "/articles/sounds/tone.wav" ) );

            TPackProjectProblemVector problems;
            REQUIRE( bench.session.OpenFile( file, problems ) );
            REQUIRE( 1 == bench.session.GetTray().size() && 2 == bench.session.GetUserTray().size() );
            REQUIRE( 1 == bench.session.TakeOverUserTray( message ) );
            REQUIRE( bench.session.WaitUntilIdle( 30000 ) );
            REQUIRE( 2 == bench.session.GetTray().size() && 1 == bench.session.GetUserTray().size() );
            CORE::CString savedId;
            for ( size_t t=0; t<bench.session.GetTray().size(); ++t )
                if ( "a hum" == bench.session.GetTray()[ t ].GetNote() )
                    savedId = bench.session.GetTray()[ t ].GetId();
            REQUIRE( !savedId.IsNULLOrEmpty() );
            REQUIRE( bench.session.AddSavedAssetAsItem( savedId, "base", message ) && bench.session.WaitUntilIdle( 30000 ) );
            REQUIRE( 9 == bench.session.GetProject().GetItems().size() );
            REQUIRE( bench.session.RemoveSavedAsset( "checker-later", message ) );
            REQUIRE( bench.session.Undo() );
            bench.session.Shutdown();
            mounter.UnmountAll();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An edit of a tool in another thread appears with the next pulse, has its author and can be undone" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "tool" ) );
            const CORE::CString before = bench.GetText();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "PackProjectTestTools", true );
            CORE::CTSharedPtr< CToolEditTask, MT::CMutex > task( GUCEF_NEW CToolEditTask() );
            task->session = &bench.session;
            task->json = "{\"project\":\"" + bench.session.GetProjectPath() + "\",\"apply\":true,\"operations\":[{\"action\":\"change\",\"id\":\"tone\",\"item\":{\"notes\":\"of a tool\"}}]}";
            REQUIRE( !pool.IsNULL() && !pool->StartTaskWithConsumer( task ).HasNoFuture() );
            for ( UInt32 i=0; i<500 && !task->success; ++i )
                MT::PrecisionDelay( 10 );
            REQUIRE( task->success );
            // nothing the user interface reads changes before the pulse
            REQUIRE( before == bench.GetText() );
            const UInt32 changes = bench.projectChanges;
            bench.session.Update();
            REQUIRE( changes + 1 == bench.projectChanges && "of a tool" == bench.session.GetProject().FindItem( "tone" )->GetNotes() );
            REQUIRE( bench.session.GetUndoText().HasSubstr( "an assistant", true ) >= 0 );
            CORE::CString saved;
            REQUIRE( CORE::LoadTextFileAsString( bench.GetProjectFile(), saved ) && saved.HasSubstr( "of a tool", true ) < 0 );
            REQUIRE( bench.session.Undo() && before == bench.GetText() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A project that is opened again has the same place in the VFS, as its path is a part of the keys of conversions" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "reopen" ) );
            const CORE::CString file = bench.session.GetProjectDiskPath();
            const CORE::CString place = bench.session.GetProjectPath();
            REQUIRE( !file.IsNULLOrEmpty() && !place.IsNULLOrEmpty() );
            for ( UInt32 i=0; i<3; ++i )
            {
                TPackProjectProblemVector problems;
                REQUIRE( bench.session.OpenFile( file, problems ) );
                REQUIRE( bench.session.IsOpen() );
                REQUIRE( place == bench.session.GetProjectPath() );
            }

            // a file that cannot be read leaves the open project and its place as they are
            TPackProjectProblemVector problems;
            REQUIRE( !bench.session.OpenFile( bench.folder + "/no-such-file.json", problems ) );
            REQUIRE( !problems.empty() && bench.session.IsOpen() && place == bench.session.GetProjectPath() );
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"readme\",\"item\":{\"notes\":\"after opening again\"}}" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The plan follows an edit, a build runs in the background, and a script repeats the last actions" )
        try
        {
            REQUIRE( CPackSessionBench::LoadBuildPlugins() );
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "build" ) );
            // the model needs a cooker, which this program has none of
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"cube\"}" ) );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) );
            REQUIRE( bench.session.IsPlanCurrent() && 2 == bench.session.GetPlan().GetOutputs().size() );
            REQUIRE( PACKITEMSTATUS_OPEN == bench.session.GetItemStatus( "intro" ) );
            const UInt32 undoneBefore = bench.session.CanUndo() ? 1 : 0;

            CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
            CORE::CString reason;
            REQUIRE( bench.session.BeginBuild( arguments, reason ) && bench.session.IsBuilding() );
            REQUIRE( !bench.session.BeginBuild( arguments, reason ) && !reason.IsNULLOrEmpty() );
            // the project can be edited meanwhile
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"readme\",\"item\":{\"notes\":\"during the build\"}}" ) );
            REQUIRE( bench.session.WaitUntilIdle( 120000 ) );
            if ( !bench.session.GetBuildResult().IsSuccess() )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSessionTests: " << bench.session.GetBuildResult().GetMessage() );
            REQUIRE( bench.session.GetBuildResult().IsSuccess() );
            REQUIRE( CORE::FileExists( bench.folder + "/build/example-base-desktop-modern.guppack" ) );
            CORE::CString::StringVector steps;
            bench.session.GetBuildSteps( steps );
            EPackBuildStepState state;
            CORE::CString text;
            REQUIRE( steps.size() > 5 && bench.session.GetBuildStepState( steps[ 0 ], state, text ) );
            REQUIRE( 1 == undoneBefore && "during the build" == bench.session.GetProject().FindItem( "readme" )->GetNotes() );

            CORE::CString script;
            bench.session.CopyLastActionsAsScript( script );
            CORE::CDataNode parsed;
            REQUIRE( CCanonicalJson::Parse( script, parsed ) );
            REQUIRE( "gucef-pack-script" == CPackProject::ReadText( parsed, "format" ) );
            const CORE::CDataNode* scriptSteps = parsed.FindChild( "steps" );
            UInt32 stepCount = 0;
            REQUIRE( GUCEF_NULL != scriptSteps );
            for ( CORE::CDataNode::const_iterator s = scriptSteps->ConstBegin(); s != scriptSteps->ConstEnd(); ++s )
                ++stepCount;
            REQUIRE( 3 == stepCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A publication runs in the place of a build, asks before it replaces, and is in the script when it was done" )
        try
        {
            REQUIRE( CPackSessionBench::LoadBuildPlugins() );
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "publish" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"cube\"}" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"intro\"}" ) );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) );
            CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
            CORE::CString reason;

            // without a store and without a folder there is no place for it
            REQUIRE( bench.session.BeginPublish( arguments, reason ) && bench.session.IsBuilding() && bench.session.IsPublishing() );
            REQUIRE( !bench.session.BeginBuild( arguments, reason ) && !reason.IsNULLOrEmpty() );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) && !bench.session.GetPublishResult().IsSuccess() );
            const CORE::CString store = bench.folder + "/location";
            CORE::CreateDirs( store );
            bench.session.SetPublishFolder( store );
            REQUIRE( bench.session.BeginBuild( arguments, reason ) && !bench.session.IsPublishing() );
            REQUIRE( bench.session.WaitUntilIdle( 120000 ) && bench.session.GetBuildResult().IsSuccess() );
            REQUIRE( bench.session.BeginPublish( arguments, reason ) && bench.session.WaitUntilIdle( 60000 ) );
            if ( !bench.session.GetPublishResult().IsSuccess() )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSessionTests: " << bench.session.GetPublishResult().GetMessage() );
            REQUIRE( bench.session.GetPublishResult().IsSuccess() && bench.session.GetBuildResult().IsSuccess() );
            const CORE::CString readme = store + "/projects/example/sources/articles/texts/readme.txt";
            REQUIRE( CORE::FileExists( store + "/projects/example/packages/desktop/modern/assets.guppack" ) && CORE::FileExists( readme ) );

            REQUIRE( CORE::WriteStringAsTextFile( readme, "changed by hand" ) );
            REQUIRE( bench.session.BeginPublish( arguments, reason ) && bench.session.WaitUntilIdle( 60000 ) );
            REQUIRE( CPackProjectOperationResult::CodeExists == bench.session.GetPublishResult().GetCode() );
            REQUIRE( bench.session.BeginReplacingPublish( reason ) && bench.session.WaitUntilIdle( 60000 ) );
            REQUIRE( bench.session.GetPublishResult().IsSuccess() && 4 == bench.finishedPublications );
            REQUIRE( CORE::FileExists( store + "/generations/projects/example/previous/sources/articles/texts/readme.txt" ) );

            // the two that were done, not the ones that were refused
            CORE::CString script;
            CORE::CDataNode parsed;
            bench.session.CopyLastActionsAsScript( script );
            REQUIRE( CCanonicalJson::Parse( script, parsed ) && GUCEF_NULL != parsed.FindChild( "steps" ) );
            UInt32 published = 0;
            const CORE::CDataNode* steps = parsed.FindChild( "steps" );
            for ( CORE::CDataNode::const_iterator s = steps->ConstBegin(); s != steps->ConstEnd(); ++s )
                published += CPackProjectOperations::Publish == CPackProject::ReadText( *(*s), "op" ) ? 1 : 0;
            REQUIRE( 2 == published );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An idle session does nothing, and an edit of a project of 10,000 items stays quick" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "large", 10000 ) );
            REQUIRE( bench.session.WaitUntilIdle( 120000 ) );
            const UInt32 changes = bench.projectChanges + bench.planChanges + bench.finishedOperations;
            for ( UInt32 i=0; i<100; ++i )
                bench.session.Update();
            REQUIRE( changes == bench.projectChanges + bench.planChanges + bench.finishedOperations && !bench.session.IsBusy() );

            const UInt64 start = MT::PrecisionTickCount();
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"extra-5000\",\"item\":{\"notes\":\"one of many\"}}" ) );
            const UInt64 edited = MT::PrecisionTickCount();
            REQUIRE( bench.session.Undo() );
            const UInt64 undone = MT::PrecisionTickCount();
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectSessionTests: of 10,000 items an edit takes " << MT::PrecisionTimerTicksToMs( edited - start ) << " ms and an undo " << MT::PrecisionTimerTicksToMs( undone - edited ) << " ms" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The keys of packs are kept in the credential store: a key is made once, found by its name, and never in a text of the project" )
        try
        {
            AUTH::CMemoryCredentialStore store;
            CPackCredentialKeySource source( store );
            CPackBuildKeyRequest request;
            request.SetName( "test-key" );
            request.SetPurpose( PACKKEYPURPOSE_CONTENT );
            CORE::CSecureBuffer secret;
            CORE::CString reason;
            REQUIRE( PACKKEYANSWER_UNKNOWN == source.GetSecret( request, secret, reason ) );
            UInt8 bytes[ 32 ];
            for ( UInt32 b=0; b<32; ++b )
                bytes[ b ] = (UInt8) ( 200 - b );
            CORE::CSecureBuffer key( 32 );
            REQUIRE( key.Append( bytes, 31 ) && !source.StoreKey( "test-key", key, reason ) );
            REQUIRE( key.Append( bytes + 31, 1 ) && source.StoreKey( "test-key", key, reason ) );
            REQUIRE( !source.StoreKey( "test-key", key, reason ) && !reason.IsNULLOrEmpty() );
            REQUIRE( PACKKEYANSWER_FOUND == source.GetSecret( request, secret, reason ) );
            REQUIRE( 32 == secret.GetSize() && 0 == memcmp( secret.GetData(), bytes, 32 ) );
            REQUIRE( !source.IsDevelopmentKey( request ) );
            request.SetName( "development-key" );
            REQUIRE( PACKKEYANSWER_FOUND == source.StoreSecret( request, key, true, reason ) && source.IsDevelopmentKey( request ) );

            // through the operation of the session
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "keys" ) );
            const char* const make = "{\"pack\":\"base\",\"signingKey\":\"made\",\"purpose\":\"signing\",\"development\":true,\"apply\":true}";
            REQUIRE( !bench.Run( CPackProjectOperations::KeyCreate, make ) );
            bench.session.SetCredentialStore( &store );
            REQUIRE( bench.Run( CPackProjectOperations::KeyCreate, make ) );
            request.SetName( "made" );
            REQUIRE( PACKKEYANSWER_FOUND == source.GetSecret( request, secret, reason ) && 32 == secret.GetSize() );
            const CORE::CString hex = CORE::ConvertBytesToLowerHexString( secret.GetData(), secret.GetSize() );
            CORE::CDataNode answer;
            REQUIRE( bench.result.Serialize( answer ) );
            REQUIRE( bench.GetText().HasSubstr( hex ) < 0 && CCanonicalJson::ToJson( answer ).HasSubstr( hex ) < 0 );
            bench.session.SetCredentialStore( GUCEF_NULL );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
