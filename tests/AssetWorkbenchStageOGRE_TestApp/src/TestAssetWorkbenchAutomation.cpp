/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CIAssetCooker.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CRigEditDocument.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchAutomation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

namespace {

typedef CWorkbenchAutomationResult TResult;

const char* const AgentClient = "testagent";

static CORE::CString
AutoMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avauto";
}

static CORE::CString
AutoPath( const CORE::CString& relative )
{
    return "/" + AutoMount() + "/" + relative;
}

/** The workbench in the window of the tests with a folder that holds the test model */
class CAutomationFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    bool ready;

    explicit CAutomationFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        const CORE::CString dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !mounter.Mount( AutoMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CAutomationFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    void Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            shell->Update( 5 );
            window->RenderFrame( &pixels );
        }
    }

    /** Frames until the shell is not busy any more; false when it stays busy */
    bool WaitWhileBusy( void )
    {
        for ( UInt32 i=0; i<800 && shell->IsBusy(); ++i )
        {
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        Frames( 1 );
        return !shell->IsBusy();
    }
};

/** The importer of the rig tests: the model is read as the test tube (Bone0, Bone1, Bone2) */
class CAutoTubeImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "autotube"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( "model.gltf", false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestTubeScene( out, true );
        return true;
    }
};

/** The cooker of the rig tests: the display is the test glTF as the Assimp codec reads it */
class CAutoRigCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    CORE::CString group;
    CORE::CString mesh;

    virtual CORE::CString GetTargetName( void ) const { return "ogre"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Cook( const CORE::CString&, const CORE::CString&, const ASSETCONVERTER::CCookSettings&, ASSETCONVERTER::CConversionReport& ) { return false; }
    virtual bool BuildInMemory( const ASSETCONVERTER::CAssetScene&, const CORE::CDataNode& options, CORE::CDataNode& built, ASSETCONVERTER::CConversionReport& )
    {
        built.Clear();
        built.SetAttribute( "resourceGroup", group );
        CORE::CDataNode* entry = built.AddChild( "mesh" );
        entry->SetAttribute( "name", mesh );
        entry->SetAttribute( "skin", "0" );
        return !options.GetAttributeValue( "name" ).AsString().IsNULLOrEmpty();
    }
    virtual void ReleaseInMemory( const CORE::CDataNode& ) {}
};

/** Registers the importer and the cooker of the rig tests for the time of a scope */
class CRigPluginScope
{
    public:

    CAutoRigCooker* cooker;
    bool registered;

    CRigPluginScope( void )
        : cooker( GUCEF_NEW CAutoRigCooker() )
        , registered( false )
    {
        ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
        {
            GUCEF_DELETE cooker;
            cooker = GUCEF_NULL;
            return;
        }
        registered = registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CAutoTubeImporter() ) ) &&
                     registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) );
    }

    ~CRigPluginScope()
    {
        if ( !registered )
        {
            GUCEF_DELETE cooker;
            return;
        }
        ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        registry.UnregisterImporter( "autotube" );
        registry.UnregisterCooker( "ogre" );
    }

    private:

    CRigPluginScope( const CRigPluginScope& src );
    CRigPluginScope& operator=( const CRigPluginScope& src );
};

/** Opens the model of the fixture and starts a rig edit session in Bind mode on the test tube */
bool
StartRigSession( CAutomationFixture& fixture, CRigPluginScope& plugins, CWorkbenchAutomation& automation )
{
    CORE::CString relative;
    plugins.cooker->group = fixture.mounter.GetResourceGroup( AutoPath( "model.gltf" ), relative );
    plugins.cooker->mesh = relative;
    CRigEditSession::SPlace place;
    if ( !fixture.shell->GetRigEditPlace( AutoPath( "model.gltf" ), place ) )
        return false;
    if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
        CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );
    CORE::CString message;
    if ( TResult::STATUS_OK != automation.OpenAsset( AutoPath( "model.gltf" ), message ) )
        return false;
    fixture.Frames( 2 );
    if ( !TResult::IsSuccess( automation.StartRigEdit( CRigEditSession::MODE_BIND, message ) ) )
        return false;
    return fixture.WaitWhileBusy() && fixture.shell->GetRigEditSession().IsActive();
}

/** A command of the tests: reads the session or renames a bone, and says on which thread it ran */
class CTestAutomationCommand : public CWorkbenchAutomationCommand
{
    public:

    enum EWork { WORK_SESSION_INFO, WORK_RENAME };

    EWork work;
    CORE::CString from;
    CORE::CString to;
    TThreadId* ranOn;

    CTestAutomationCommand( EWork whatToDo, TThreadId* threadRecord )
        : CWorkbenchAutomationCommand( "test" )
        , work( whatToDo )
        , from()
        , to()
        , ranOn( threadRecord )
    {
    }

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF_NEW CTestAutomationCommand( *this );
    }

    virtual void Execute( CWorkbenchAutomation& automation, CWorkbenchAutomationResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != ranOn )
            *ranOn = MT::GetCurrentThreadID();
        if ( WORK_RENAME == work )
        {
            result.status = automation.RenameBone( from, to, result.message );
            return;
        }
        CWorkbenchAutomation::SSessionInfo info;
        result.status = automation.GetSessionInfo( info, result.message );
        result.values.SetAttribute( "openAsset", info.openAsset );
        result.values.SetAttribute( "author", info.author );
    }
};

/** What the task of the tests did on its thread of the pool */
struct SPosterRecord
{
    CWorkbenchAutomationInbox* inbox;
    CWorkbenchAutomation* automation;
    const CWorkbenchAutomationCommand* command;
    TThreadId postedOn;
    bool posted;
    TResult::EStatus directStatus;

    SPosterRecord( void )
        : inbox( GUCEF_NULL ), automation( GUCEF_NULL ), command( GUCEF_NULL ), postedOn( 0 ), posted( false ), directStatus( TResult::STATUS_OK ) {}
};

/** The data of the task: where its record is */
class CPosterTaskData : public CORE::CICloneable
{
    public:

    SPosterRecord* record;

    explicit CPosterTaskData( SPosterRecord* target ) : CORE::CICloneable(), record( target ) {}
    CPosterTaskData( const CPosterTaskData& src ) : CORE::CICloneable( src ), record( src.record ) {}
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CPosterTaskData( *this ); }
};

/** A task of the task manager that calls the facade directly (refused) and posts a command to the inbox, from its thread */
class CPosterTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        CPosterTaskData* data = task.IsNULL() ? GUCEF_NULL : static_cast< CPosterTaskData* >( task->GetTaskData() );
        if ( GUCEF_NULL == data || GUCEF_NULL == data->record )
            return true;
        SPosterRecord& record = *data->record;
        record.postedOn = MT::GetCurrentThreadID();
        CWorkbenchAutomation::SSessionInfo info;
        CORE::CString message;
        record.directStatus = record.automation->GetSessionInfo( info, message );
        record.posted = record.inbox->Post( *record.command );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
    }
};

const CORE::CString CPosterTaskConsumer::TaskType = "AssetWorkbenchLib_TestApp.AutomationPoster";

typedef CORE::CTFactory< CORE::CTaskConsumer, CPosterTaskConsumer, MT::CMutex > TPosterTaskConsumerFactory;

/** Whether a future ended, and how */
bool
FutureEnded( const CORE::CFutureResult& future, CORE::TTaskStatus& status )
{
    if ( !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult( 0 );
    status = task.IsNULL() ? CORE::TASKSTATUS_UNDEFINED : task->GetTaskStatus();
    return true;
}

/** The result a command completed its future with; NULL when there is none */
const CWorkbenchAutomationResult*
ResultOf( const CORE::CFutureResult& future, CORE::CTaskPtr& keep )
{
    keep = future.GetResult( 0 );
    return keep.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< CWorkbenchAutomationResult >( keep->GetTaskData() );
}

/** The condition of PulseUntil(): a future that ended */
struct SFutureEnded
{
    CORE::CFutureResult future;
    explicit SFutureEnded( const CORE::CFutureResult& f ) : future( f ) {}
    bool operator()( void ) const { return future.IsReady(); }
};

/** Keeps the lines the rig commands of the console log */
class CRigLineWatch : public CORE::CILogger
{
    public:

    CORE::CString::StringVector lines;

    CRigLineWatch( void ) : CORE::CILogger(), lines(), m_lock() { CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this ); }
    virtual ~CRigLineWatch() GUCEF_VIRTUAL_OVERRIDE { CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this ); }

    bool Has( const CORE::CString& words )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<lines.size(); ++i )
            if ( lines[ i ].HasSubstr( words, true ) >= 0 )
                return true;
        return false;
    }

    void Clear( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        lines.clear();
    }

    virtual void Log( const CORE::TLogMsgType, const Int32, const CORE::CString& logMessage, const TSystemThreadId, const CORE::CTimestamp& ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( logMessage.HasSubstr( "rig: ", true ) < 0 )
            return;
        MT::CScopeMutex lock( m_lock );
        lines.push_back( logMessage );
    }
    virtual void Log( const CORE::TLogMsgType t, const Int32 l, const CORE::CVariantStream& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m.ToString(), id, ts ); }
    virtual void LogWithoutFormatting( const CORE::TLogMsgType t, const Int32 l, const CORE::CString& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m, id, ts ); }
    virtual void LogWithoutFormatting( const CORE::TLogMsgType t, const Int32 l, const CORE::CVariantStream& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m.ToString(), id, ts ); }
    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void SetMinimalLogLevel( const Int32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    MT::CMutex m_lock;
};

}

/*-------------------------------------------------------------------------*/

static void
TestAutomationSession( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Automation: the facade opens an asset, tells the session, switches the mode, selects joints by name (unknown names refused), lists the joints, "
                           "takes a picture of the 3D view in memory; the author is the user unless an agent scope says otherwise" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAutomationFixture fixture( "automation_session" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchAutomation automation( *fixture.shell );
        CORE::CString message;
        ASSERT_TRUE( automation.IsOnMainThread() && !automation.IsAgent() && CRigEditHistory::UserAuthor == automation.GetAuthor() );

        ASSERT_TRUE( TResult::STATUS_INVALID_ARGUMENT == automation.OpenAsset( CORE::CString::Empty, message ) );
        ASSERT_TRUE( TResult::STATUS_OK == automation.OpenAsset( AutoPath( "model.gltf" ), message ) );
        fixture.Frames( 2 );
        CWorkbenchAutomation::SSessionInfo info;
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetSessionInfo( info, message ) );
        ASSERT_TRUE( AutoMount() + "/model.gltf" == info.openAsset && info.hasSkeleton && info.jointCount >= 2 && !info.rig.active && info.modes.size() >= 5 );

        ASSERT_TRUE( TResult::STATUS_NOT_FOUND == automation.SetMode( "nosuchmode", message ) );
        ASSERT_TRUE( TResult::STATUS_OK == automation.SetMode( CRiggingWorkspace::WorkspaceId, message ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetSessionInfo( info, message ) && CRiggingWorkspace::WorkspaceId == info.mode );

        CORE::CString::StringVector joints( 1, "Bone1" );
        ASSERT_TRUE( TResult::STATUS_OK == automation.SetSelection( joints, message ) );
        CORE::CString::StringVector selected;
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetSelection( selected, message ) && 1 == selected.size() && "Bone1" == selected[ 0 ] );
        ASSERT_TRUE( TResult::STATUS_NOT_FOUND == automation.SetSelection( CORE::CString::StringVector( 1, "NoSuchBone" ), message ) );
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetSelection( selected, message ) && 1 == selected.size() );
        ASSERT_TRUE( TResult::STATUS_OK == automation.SetSelection( CORE::CString::StringVector(), message ) );
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetSelection( selected, message ) && selected.empty() );

        CWorkbenchAutomation::TJointInfoVector list;
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetJoints( list, message ) && list.size() == info.jointCount );
        bool bone1HasParent = false;
        for ( size_t i=0; i<list.size(); ++i )
            if ( "Bone1" == list[ i ].name )
                bone1HasParent = "Bone0" == list[ i ].parent;
        ASSERT_TRUE( bone1HasParent );
        CWorkbenchAutomation::TPoint posed, rest;
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetJointPosition( "Bone1", posed, rest, message ) );
        ASSERT_TRUE( TResult::STATUS_NOT_FOUND == automation.GetJointPosition( "NoSuchBone", posed, rest, message ) );

        // a picture of the view as it is: in memory, no file, the view unchanged
        CPhotoboothResult picture;
        ASSERT_TRUE( TResult::STATUS_OK == automation.CaptureView( automation.MakeCaptureSettings( 96, 64 ), picture, message ) );
        ASSERT_TRUE( picture.success && !picture.picture.IsNULL() && 96 == picture.picture->GetWidthInPixels() && 64 == picture.picture->GetHeightInPixels() && picture.files.empty() );

        // the author of an agent scope, and back
        {
            CWorkbenchAutomation::CAuthorScope agent( automation, CWorkbenchAutomation::MakeAgentAuthor( AgentClient ) );
            ASSERT_TRUE( automation.IsAgent() && "agent:testagent" == automation.GetAuthor() );
        }
        ASSERT_TRUE( !automation.IsAgent() && CRigEditHistory::UserAuthor == automation.GetAuthor() );
        fixture.shell->CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAutomationRigAuthors( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Automation: rig edits of the facade are kept with their author (the user, an agent, automatic weights with the author of their start); "
                           "an agent undoes and redoes only its own steps (not-own-change otherwise), the user undoes any; the console lists the authors" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRigPluginScope plugins;
        if ( GUCEF_NULL == plugins.cooker )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        ASSERT_TRUE( plugins.registered );
        CAutomationFixture fixture( "automation_rig" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchAutomation automation( *fixture.shell );
        ASSERT_TRUE( StartRigSession( fixture, plugins, automation ) );
        CRigEditSession& session = fixture.shell->GetRigEditSession();
        const CRigEditHistory* history = session.GetHistory();
        const CORE::CString agent = CWorkbenchAutomation::MakeAgentAuthor( AgentClient );
        CORE::CString message;
        UInt32 done = 0;

        // the user inserts, the agent renames
        ASSERT_TRUE( TResult::STATUS_OK == automation.InsertBone( "Bone1", message ) && session.GetScene().FindNode( "Bone1_split" ) >= 0 );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == history->GetAuthor( 0 ) && CRigEditHistory::UserAuthor == session.GetUndoAuthor() );
        {
            CWorkbenchAutomation::CAuthorScope scope( automation, agent );
            ASSERT_TRUE( TResult::STATUS_OK == automation.RenameBone( "Bone1_split", "Mid", message ) && session.GetScene().FindNode( "Mid" ) >= 0 );
        }
        ASSERT_TRUE( 2 == history->GetOperationCount() && agent == history->GetAuthor( 1 ) && agent == session.GetUndoAuthor() );
        // the author of the session is back to the user after the call
        ASSERT_TRUE( CRigEditHistory::UserAuthor == session.GetAuthor() );
        ASSERT_TRUE( TResult::STATUS_FAILED == automation.RenameBone( "NoSuchBone", "Other", message ) && 2 == history->GetOperationCount() );

        // the agent undoes its own step, not the user's; redoes its own step
        {
            CWorkbenchAutomation::CAuthorScope scope( automation, agent );
            ASSERT_TRUE( TResult::STATUS_OK == automation.UndoRig( 5, done, message ) && 1 == done && session.GetScene().FindNode( "Mid" ) < 0 );
            ASSERT_TRUE( TResult::STATUS_NOT_OWN_CHANGE == automation.UndoRig( 1, done, message ) && 0 == done && session.GetScene().FindNode( "Bone1_split" ) >= 0 );
            ASSERT_TRUE( TResult::STATUS_OK == automation.RedoRig( 1, done, message ) && 1 == done && session.GetScene().FindNode( "Mid" ) >= 0 );
        }
        // the user undoes whatever is on top: the agent's rename, then the insert; and redoes them with their authors
        ASSERT_TRUE( TResult::STATUS_OK == automation.UndoRig( 2, done, message ) && 2 == done && 0 == session.GetOperationCount() );
        ASSERT_TRUE( TResult::STATUS_NOT_POSSIBLE == automation.UndoRig( 1, done, message ) );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == session.GetRedoAuthor() );
        {
            CWorkbenchAutomation::CAuthorScope scope( automation, agent );
            ASSERT_TRUE( TResult::STATUS_NOT_OWN_CHANGE == automation.RedoRig( 1, done, message ) );
        }
        ASSERT_TRUE( TResult::STATUS_OK == automation.RedoRig( 2, done, message ) && 2 == done && agent == session.GetUndoAuthor() );

        // operations of a document from the agent as one step; automatic weights keep the author of their start
        {
            CWorkbenchAutomation::CAuthorScope scope( automation, agent );
            CRigEditHistory::TOperationVector operations;
            operations.push_back( CRigEditOperations::MakeRenameBone( "Mid", "Knee" ) );
            operations.push_back( CRigEditOperations::MakeRenameBone( "Knee", "Hinge" ) );
            ASSERT_TRUE( TResult::STATUS_OK == automation.ApplyRigOperations( operations, message ) && session.GetScene().FindNode( "Hinge" ) >= 0 );
            ASSERT_TRUE( 4 == history->GetOperationCount() && agent == history->GetAuthor( 2 ) && agent == history->GetAuthor( 3 ) );
            ASSERT_TRUE( TResult::STATUS_STARTED == automation.AutoWeights( CORE::CString::StringVector( 1, "Hinge" ), message ) );
        }
        ASSERT_TRUE( fixture.WaitWhileBusy() && 5 == history->GetOperationCount() && agent == history->GetAuthor( 4 ) );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpAutoWeights == history->GetOperation( 4 )->GetAttributeValue( "op" ).AsString() );
        // the agent takes back its two steps (weights, then the renames whole)
        {
            CWorkbenchAutomation::CAuthorScope scope( automation, agent );
            ASSERT_TRUE( TResult::STATUS_OK == automation.UndoRig( 2, done, message ) && 2 == done && 2 == session.GetOperationCount() );
        }
        CWorkbenchAutomation::TRigEditEntryVector entries;
        ASSERT_TRUE( TResult::STATUS_OK == automation.GetRigEdits( entries, message ) && 5 == entries.size() );
        ASSERT_TRUE( entries[ 0 ].applied && CRigEditHistory::UserAuthor == entries[ 0 ].author && entries[ 1 ].applied && agent == entries[ 1 ].author && !entries[ 4 ].applied );

        // the console shows the author of the steps of an agent
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( *fixture.shell, console );
        CRigLineWatch watch;
        ASSERT_TRUE( commands.Run( "rig edits" ) );
        ASSERT_TRUE( watch.Has( "(agent:testagent)" ) );

        ASSERT_TRUE( TResult::STATUS_NOT_POSSIBLE == automation.StopRigEdit( false, message ) && session.IsActive() );
        ASSERT_TRUE( TResult::STATUS_OK == automation.StopRigEdit( true, message ) && !session.IsActive() );
        fixture.shell->CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAutomationClipAuthors( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Automation: the steps of the clip history are kept with their author; undo and redo tell the author of the step they would take" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAutomationFixture fixture( "automation_clip" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AutoPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_TRUE( GUCEF_NULL != animation );
        CClipAuthoring& authoring = animation->GetAuthoring();
        CORE::CString problem;
        ASSERT_TRUE( animation->NewClip( "authors", 1.0f, problem ) );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == authoring.GetAuthor() && authoring.GetUndoAuthor().IsNULLOrEmpty() );
        const CORE::CString agent = CWorkbenchAutomation::MakeAgentAuthor( AgentClient );
        authoring.SetAuthor( agent );
        ASSERT_TRUE( animation->KeyPose( true, CORE::CString::StringVector(), problem ) );
        ASSERT_TRUE( agent == authoring.GetUndoAuthor() );
        authoring.SetAuthor( CORE::CString::Empty );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == authoring.GetAuthor() );
        ASSERT_TRUE( animation->KeyPose( false, CORE::CString::StringVector( 1, "Bone1" ), problem ) );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == authoring.GetUndoAuthor() );
        ASSERT_TRUE( authoring.Undo() && agent == authoring.GetUndoAuthor() && CRigEditHistory::UserAuthor == authoring.GetRedoAuthor() );
        ASSERT_TRUE( authoring.Undo() && authoring.GetUndoAuthor().IsNULLOrEmpty() && agent == authoring.GetRedoAuthor() );
        ASSERT_TRUE( authoring.Redo() && agent == authoring.GetUndoAuthor() );
        authoring.Close();
        shell.CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAutomationInbox( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Automation: a task of the task manager is refused by the facade (wrong thread) and posts a command to the inbox without waiting; the command runs on the main "
                           "thread at the next pulse with its author, and its future ends with the result; a cancelled command is not run; a closed inbox cancels what waits and refuses new commands" )
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    TPosterTaskConsumerFactory factory;
    taskManager.RegisterTaskConsumerFactory( CPosterTaskConsumer::TaskType, &factory );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRigPluginScope plugins;
        if ( GUCEF_NULL == plugins.cooker )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        ASSERT_TRUE( plugins.registered );
        CAutomationFixture fixture( "automation_inbox" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchAutomation automation( *fixture.shell );
        ASSERT_TRUE( StartRigSession( fixture, plugins, automation ) );
        const TThreadId mainThread = MT::GetCurrentThreadID();
        CWorkbenchAutomationInbox inbox( automation );

        // posted from a task of a pool: the task does not wait, the main thread runs the command
        TThreadId ranOn = 0;
        CTestAutomationCommand info( CTestAutomationCommand::WORK_SESSION_INFO, &ranOn );
        info.SetAuthor( CWorkbenchAutomation::MakeAgentAuthor( AgentClient ) );
        const CORE::CFutureResult infoFuture = info.GetFuture();
        SPosterRecord record;
        record.inbox = &inbox;
        record.automation = &automation;
        record.command = &info;
        CPosterTaskData taskData( &record );
        CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "AssetWorkbenchLib_TestApp.Automation" );
        ASSERT_TRUE( !pool.IsNULL() );
        CORE::CFutureResult task = pool->QueueTask( CPosterTaskConsumer::TaskType, &taskData );
        ASSERT_TRUE( task.HasAFuture() );
        task.Await( 10000 );
        ASSERT_TRUE( record.posted && 0 != record.postedOn && mainThread != record.postedOn );
        ASSERT_TRUE( TResult::STATUS_WRONG_THREAD == record.directStatus );
        ASSERT_TRUE( 0 == ranOn && !infoFuture.IsReady() );
        ASSERT_TRUE( PulseUntil( SFutureEnded( infoFuture ) ) );
        CORE::TTaskStatus status = CORE::TASKSTATUS_UNDEFINED;
        ASSERT_TRUE( FutureEnded( infoFuture, status ) && CORE::TASKSTATUS_FINISHED == status );
        ASSERT_TRUE( mainThread == ranOn && 1 == inbox.GetExecutedCount() );
        CORE::CTaskPtr keep;
        const CWorkbenchAutomationResult* result = ResultOf( infoFuture, keep );
        ASSERT_TRUE( GUCEF_NULL != result && TResult::STATUS_OK == result->status );
        ASSERT_TRUE( AutoMount() + "/model.gltf" == result->values.GetAttributeValue( "openAsset" ).AsString() );
        ASSERT_TRUE( "agent:testagent" == result->values.GetAttributeValue( "author" ).AsString() );
        // the author was for the command only
        ASSERT_TRUE( CRigEditHistory::UserAuthor == automation.GetAuthor() );

        // an edit through the inbox carries the author of the command into the history
        CRigEditSession& session = fixture.shell->GetRigEditSession();
        CTestAutomationCommand rename( CTestAutomationCommand::WORK_RENAME, &ranOn );
        rename.from = "Bone2";
        rename.to = "Tip";
        rename.SetAuthor( CWorkbenchAutomation::MakeAgentAuthor( AgentClient ) );
        ASSERT_TRUE( inbox.Post( rename ) );
        ASSERT_TRUE( PulseUntil( SFutureEnded( rename.GetFuture() ) ) );
        result = ResultOf( rename.GetFuture(), keep );
        ASSERT_TRUE( GUCEF_NULL != result && TResult::STATUS_OK == result->status && session.GetScene().FindNode( "Tip" ) >= 0 );
        ASSERT_TRUE( "agent:testagent" == session.GetUndoAuthor() && CRigEditHistory::UserAuthor == session.GetAuthor() );

        // a command whose caller cancels it before its turn is not run
        TThreadId cancelledRanOn = 0;
        CTestAutomationCommand cancelled( CTestAutomationCommand::WORK_SESSION_INFO, &cancelledRanOn );
        ASSERT_TRUE( inbox.Post( cancelled ) );
        cancelled.GetFuture().RequestCancellation();
        ASSERT_TRUE( PulseUntil( SFutureEnded( cancelled.GetFuture() ) ) );
        ASSERT_TRUE( FutureEnded( cancelled.GetFuture(), status ) && CORE::TASKSTATUS_CANCELLED == status && 0 == cancelledRanOn );

        // closing cancels what waits and refuses new commands
        TThreadId lateRanOn = 0;
        CTestAutomationCommand waiting( CTestAutomationCommand::WORK_SESSION_INFO, &lateRanOn );
        ASSERT_TRUE( inbox.Post( waiting ) );
        inbox.Close();
        ASSERT_TRUE( inbox.IsClosed() && FutureEnded( waiting.GetFuture(), status ) && CORE::TASKSTATUS_CANCELLED == status );
        CTestAutomationCommand refused( CTestAutomationCommand::WORK_SESSION_INFO, &lateRanOn );
        ASSERT_FALSE( inbox.Post( refused ) );
        ASSERT_TRUE( FutureEnded( refused.GetFuture(), status ) && CORE::TASKSTATUS_CANCELLED == status );
        ASSERT_TRUE( 0 == lateRanOn && 2 == inbox.GetExecutedCount() );

        CORE::CString message;
        automation.StopRigEdit( true, message );
        fixture.shell->CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        taskManager.UnregisterTaskConsumerFactory( CPosterTaskConsumer::TaskType );
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    taskManager.UnregisterTaskConsumerFactory( CPosterTaskConsumer::TaskType );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAutomationConsole( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Automation: the rig, mode and open commands of the console work through the facade as before: select, where, edit, insert, rename, undo, redo, edits, save, "
                           "edit off refused with unsaved edits, discard; the user is their author" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRigPluginScope plugins;
        if ( GUCEF_NULL == plugins.cooker )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        ASSERT_TRUE( plugins.registered );
        CAutomationFixture fixture( "automation_console" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        CWorkbenchAutomation& automation = commands.GetAutomation();
        CRigLineWatch watch;
        CORE::CString relative;
        plugins.cooker->group = fixture.mounter.GetResourceGroup( AutoPath( "model.gltf" ), relative );
        plugins.cooker->mesh = relative;
        // the rig edit document of an earlier run is not read
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AutoPath( "model.gltf" ), place ) );
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );

        ASSERT_TRUE( commands.Run( "open " + AutoPath( "model.gltf" ) ) && AutoMount() + "/model.gltf" == shell.GetShownPath() );
        fixture.Frames( 2 );
        ASSERT_TRUE( commands.Run( "mode rigging" ) && CRiggingWorkspace::WorkspaceId == shell.GetFrame()->GetWorkspaces().GetActiveId() );
        ASSERT_TRUE( commands.Run( "rig select Bone1" ) && 1 == shell.GetRigSelection().GetSelected().size() );
        ASSERT_TRUE( commands.Run( "rig select NoSuchBone" ) && 1 == shell.GetRigSelection().GetSelected().size() );
        ASSERT_TRUE( commands.Run( "rig where Bone1" ) && watch.Has( "Bone1 in the model: posed" ) );
        // the camera frames a joint: the target is the place of the joint in the world, as the content node of the stage gives it
        ASSERT_TRUE( commands.Run( "rig frame Bone1 2 30 20" ) && watch.Has( "The camera looks at Bone1" ) );
        {
            CWorkbenchAutomation::TPoint jointPosed, jointRest;
            CORE::CString jointMessage;
            ASSERT_TRUE( TResult::STATUS_OK == automation.GetJointPosition( "Bone1", jointPosed, jointRest, jointMessage ) );
            const Ogre::Vector3 world = OgreStageOf( shell ).GetContentNode()->convertLocalToWorldPosition( Ogre::Vector3( jointPosed.x, jointPosed.y, jointPosed.z ) );
            const COrbitController::SVector3& target = shell.GetController().GetTarget();
            ASSERT_TRUE( fabsf( target.x - world.x ) < 1e-4f && fabsf( target.y - world.y ) < 1e-4f && fabsf( target.z - world.z ) < 1e-4f );
            ASSERT_TRUE( fabsf( shell.GetController().GetDistance() - 2.0f ) < 1e-4f );
        }
        ASSERT_TRUE( commands.Run( "rig edit bind" ) && fixture.WaitWhileBusy() );
        CRigEditSession& session = shell.GetRigEditSession();
        ASSERT_TRUE( session.IsActive() && CRigEditSession::MODE_BIND == session.GetMode() );
        ASSERT_TRUE( commands.Run( "rig insert Bone1" ) && session.GetScene().FindNode( "Bone1_split" ) >= 0 );
        ASSERT_TRUE( commands.Run( "rig rename Bone1_split Knee" ) && session.GetScene().FindNode( "Knee" ) >= 0 && 2 == session.GetOperationCount() );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == session.GetHistory()->GetAuthor( 0 ) && CRigEditHistory::UserAuthor == session.GetHistory()->GetAuthor( 1 ) );
        ASSERT_TRUE( commands.Run( "rig undo" ) && 1 == session.GetOperationCount() && watch.Has( "undo done;" ) );
        ASSERT_TRUE( commands.Run( "rig redo" ) && 2 == session.GetOperationCount() && watch.Has( "redo done;" ) );
        // move, place and rotate a joint: one bind operation each, the bind pose of the document has the joint where the command put it
        watch.Clear();
        {
            MATH::TFloat32Matrix4D bind;
            MATH::TFloat32Transform3D transform;
            ASSERT_TRUE( commands.Run( "rig place Bone1 0.5 1 0" ) && 3 == session.GetOperationCount() && watch.Has( "Bone1 place: posed" ) );
            ASSERT_TRUE( session.GetBindWorld( "Bone1", bind ) && ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bind, transform ) );
            ASSERT_TRUE( fabsf( transform.position.x - 0.5f ) < 1e-3f && fabsf( transform.position.y - 1.0f ) < 1e-3f && fabsf( transform.position.z ) < 1e-3f );
            ASSERT_TRUE( commands.Run( "rig move Bone1 0.25 0 0" ) && 4 == session.GetOperationCount() && watch.Has( "Bone1 move: posed" ) );
            ASSERT_TRUE( session.GetBindWorld( "Bone1", bind ) && ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bind, transform ) && fabsf( transform.position.x - 0.75f ) < 1e-3f );
            ASSERT_TRUE( commands.Run( "rig rotate Bone1 0 0 1 90" ) && 5 == session.GetOperationCount() );
            ASSERT_TRUE( commands.Run( "rig place Bone1" ) && 5 == session.GetOperationCount() && watch.Has( "Usage: rig place" ) );
            ASSERT_TRUE( commands.Run( "rig undo" ) && commands.Run( "rig undo" ) && commands.Run( "rig undo" ) && 2 == session.GetOperationCount() );
        }
        watch.Clear();
        ASSERT_TRUE( commands.Run( "rig edits" ) && watch.Has( "renameBone" ) && !watch.Has( "(agent:" ) );
        ASSERT_TRUE( commands.Run( "rig edit off" ) && session.IsActive() && watch.Has( "The rig edits are not saved" ) );
        ASSERT_TRUE( commands.Run( "rig save" ) && !session.IsModified() && watch.Has( "The rig edits are saved to" ) );
        ASSERT_TRUE( commands.Run( "rig rename Knee Elbow" ) && session.IsModified() );
        ASSERT_TRUE( commands.Run( "rig discard" ) && !session.IsActive() && watch.Has( "dropped; joint edit is off" ) );
        ASSERT_TRUE( CRigEditHistory::UserAuthor == automation.GetAuthor() );
        shell.CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchAutomationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Automation" );

    TestAutomationSession();
    TestAutomationRigAuthors();
    TestAutomationClipAuthors();
    TestAutomationInbox();
    TestAutomationConsole();
}

/*-------------------------------------------------------------------------*/
