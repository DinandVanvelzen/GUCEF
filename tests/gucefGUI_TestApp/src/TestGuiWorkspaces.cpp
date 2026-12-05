/*
 *  gucefGUI_TestApp: GUCEF test application for the gucefGUI module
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

#include <stdlib.h>

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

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

namespace {

using namespace GUITEST;

/**
 *  A workspace of the tests: a splitter "<id>.Split" with a foldable panel "<id>.Left" in it, a location, a leave answer that
 *  the test sets, a count of everything the manager asks
 */
class CTestWorkspace : public GUI::CWorkspace
{
    public:

    UInt32 builds;
    UInt32 enters;
    UInt32 leaves;
    UInt32 leaveRequests;
    ELeaveAnswer answer;
    bool answerAtOnce;          /**< answers within OnLeaveRequested() (with AnswerLeave()) */
    bool answerAtOnceWith;
    CORE::CString lastPrevious;
    CORE::CString lastArgument;
    CORE::CString location;
    CORE::CString splitName;    /**< the name of its splitter; "<id>.Split" unless a test wants a clash */
    CORE::CString badge;
    CORE::CString state;
    UInt32 fixedPixels;         /**< not 0: the default keeps the first pane at this width */
    UInt32 actions;
    GUI::CSplitter* splitter;
    GUI::CFoldablePanel* left;

    CTestWorkspace( const CORE::CString& id, const CORE::CString& title, const CORE::CString& shortTitle )
        : GUI::CWorkspace( id, title, shortTitle )
        , builds( 0 ), enters( 0 ), leaves( 0 ), leaveRequests( 0 ), answer( LEAVE_NOW ), answerAtOnce( false ), answerAtOnceWith( true )
        , lastPrevious(), lastArgument(), location(), splitName( id + ".Split" ), badge(), state(), fixedPixels( 0 ), actions( 0 ), splitter( GUCEF_NULL ), left( GUCEF_NULL )
    {
        GetShortcuts().Bind( "test.action", INPUT::KEYCODE_K, 0 );
    }

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++builds;
        splitter = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", splitName, &root ) );
        if ( GUCEF_NULL == splitter )
            return false;
        splitter->SetProperty( "Size", "1,0 1,0" );
        left = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", GetId() + ".Left", splitter ) );
        context.CreateWidget( "Panel", GetId() + ".Centre", splitter );
        splitter->SetSplitRatio( 0.3f );
        return GUCEF_NULL != left;
    }

    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE
    {
        // a panel of a fixed share per class: narrow screens give the panel more of the width
        layout.Clear();
        if ( fixedPixels > 0 && width > 0 )
        {
            // a panel of a fixed width at every size
            layout.SetSplitRatio( splitName, (Float32) fixedPixels / (Float32) width );
            return;
        }
        const GUI::CWorkspaceManager::EResolutionClass resolutionClass = GUI::CWorkspaceManager::GetResolutionClass( width );
        layout.SetSplitRatio( splitName, GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == resolutionClass ? 0.25f :
                                         ( GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == resolutionClass ? 0.12f : 0.18f ) );
    }

    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE { return location; }

    virtual bool RestoreLocation( const CORE::CString& place ) GUCEF_VIRTUAL_OVERRIDE
    {
        location = place;
        return true;
    }

    void GoTo( const CORE::CString& place )
    {
        location = place;
        NotifyLocationChanged();
    }

    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++enters;
        lastPrevious = previousId;
        lastArgument = argument;
    }

    virtual ELeaveAnswer OnLeaveRequested( const CORE::CString& nextId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++leaveRequests;
        if ( answerAtOnce )
        {
            AnswerLeave( answerAtOnceWith );
            return LEAVE_ASKING;
        }
        return answer;
    }

    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE { ++leaves; }

    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE { return badge; }

    void SetBadge( const CORE::CString& text )
    {
        badge = text;
        NotifyBadgeChanged();
    }

    void Answer( bool leave ) { AnswerLeave( leave ); }

    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( "test.action" != actionId )
            return false;
        ++actions;
        return true;
    }

    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( state.IsNULLOrEmpty() )
            return false;
        node.SetAttribute( "value", state );
        return true;
    }

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CDataNode::TKeyValuePair* value = node.GetAttribute( "value" );
        state = GUCEF_NULL != value ? value->second.AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
        return true;
    }
};

/** A workspace that keeps one layout for every size of the window */
class CSingleLayoutWorkspace : public CTestWorkspace
{
    public:

    CSingleLayoutWorkspace( const CORE::CString& id, const CORE::CString& title ) : CTestWorkspace( id, title, title ) {}

    virtual bool HasLayoutPerResolutionClass( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/** A context with a deck host below a top bar and above a status strip, and three workspaces in a manager */
class CWorkspaceRig
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CWidget* deck;
    CTestWorkspace catalog;
    CTestWorkspace import;
    CTestWorkspace animator;
    GUI::CWorkspaceManager manager;

    CWorkspaceRig( void )
        : contextPtr( CreateFormContext() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), deck( GUCEF_NULL )
        , catalog( "catalog", "Catalog", "Catalog" ), import( "import", "Import and Conversion", "Import" ), animator( "animator", "Animator", "Animate" )
        , manager()
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->SetLogicalResolution( 1920, 1080 );
        screen = MakeScreen( context );
        deck = context->CreateWidget( "Panel", "Deck", screen );
        deck->SetProperty( "Position", "0,0 0,30" );
        deck->SetProperty( "Size", "1,0 1,-56" );
        manager.Attach( *context, *deck );
        manager.Add( catalog );
        manager.Add( import );
        manager.Add( animator );
        context->RenderFrame( 16 );
    }

    ~CWorkspaceRig()
    {
        manager.Detach();
    }
};

/** The scene of the top bar and the status strip at the size of a window, for the lint and the screenshot */
class CChromeScene : public CFormScene
{
    public:

    CTestWorkspace catalog;
    CTestWorkspace import;
    CTestWorkspace photo;
    CTestWorkspace animator;
    CTestWorkspace rigging;
    GUI::CWorkspaceManager manager;
    GUI::CWorkspaceSwitcherForm switcher;
    GUI::CStatusStripForm strip;
    GUI::CActivityService service;

    explicit CChromeScene( GUI::CGUIContext* context )
        : CFormScene()
        , catalog( "catalog", "Catalog", "Catalog" ), import( "import", "Import and Conversion", "Import" ), photo( "photobooth", "Photobooth", "Photo" )
        , animator( "animator", "Animator", "Animate" ), rigging( "rigging", "Rigging", "Rig" )
        , manager(), switcher( context ), strip( context ), service()
    {
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* top = context->CreateWidget( "Panel", "TopBar", screen );
        top->SetProperty( "Position", "0,0 0,0" );
        top->SetProperty( "Size", "1,0 0," + CORE::UInt32ToString( GUI::CWorkspaceSwitcherForm::GetPreferredHeight() ) );
        GUI::CWidget* deck = context->CreateWidget( "Panel", "Deck", screen );
        deck->SetProperty( "Position", "0,0 0,30" );
        deck->SetProperty( "Size", "1,0 1,-56" );
        GUI::CWidget* bottom = context->CreateWidget( "Panel", "StatusBar", screen );
        bottom->SetProperty( "Position", "0,0 1,-" + CORE::UInt32ToString( GUI::CStatusStripForm::GetPreferredHeight() ) );
        bottom->SetProperty( "Size", "1,0 0," + CORE::UInt32ToString( GUI::CStatusStripForm::GetPreferredHeight() ) );

        manager.Attach( *context, *deck );
        manager.Add( catalog );
        manager.Add( import );
        manager.Add( photo );
        manager.Add( animator );
        manager.Add( rigging );
        manager.SwitchTo( "animator" );
        animator.SetBadge( "*" );
        import.SetBadge( "2" );
        switcher.Build( top );
        switcher.SetManager( &manager );

        strip.AddCell( "jobs", "The jobs: click for the list" );
        strip.AddCell( "remote", "The connection to the store" );
        strip.AddCell( "messages", "Warnings and errors since the messages were last opened" );
        strip.Build( bottom );
        strip.SetCellText( "jobs", "Jobs: 1 running" );
        strip.SetCellText( "remote", "Remote: worker.lan connected" );
        strip.SetCellText( "messages", "Messages" );
        strip.SetCellBadge( "messages", "2" );
        service.SetThresholdInMs( 0 );
        strip.SetActivityService( &service );
        service.Attach( context );
        const UInt32 operation = service.Begin( "Converting Gribble pack", 0, true, true );
        service.SetProgress( operation, 0.42f );
        context->RenderFrame( 16 );
        context->RenderFrame( 16 );
    }

    virtual ~CChromeScene()
    {
        service.Detach();
        strip.SetActivityService( GUCEF_NULL );
        switcher.SetManager( GUCEF_NULL );
        manager.Detach();
    }
};

CFormScene*
BuildChromeScene( GUI::CGUIContext* context )
{
    return new CChromeScene( context );
}

/** Writes what the context shows to the folder GUCEF_TEST_FORM_DUMP names (nothing when it is not set) */
void
DumpScreen( GUI::CGUIContext* context, const CORE::CString& name )
{
    const char* dumpEnv = getenv( "GUCEF_TEST_FORM_DUMP" );
    if ( GUCEF_NULL == dumpEnv || '\0' == *dumpEnv )
        return;
    for ( UInt32 i=0; i<3; ++i )
        context->RenderFrame( 16 );
    IMAGE::TPixelMapPtr pixels;
    if ( !context->CaptureFrame( pixels ) || pixels.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Workspaces: no frame to write for " << name );
        return;
    }
    IMAGE::CImage image( pixels );
    const CORE::CString path = CORE::CombinePath( dumpEnv, name + ".png" );
    if ( image.Save( path, "png" ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Workspaces: wrote " << path );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Workspaces: could not write " << path );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiWorkspaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Workspaces" );

    GUCEF_TESTFW_TESTCASE( "Workspaces: A workspace is built on its first entry only, the deck shows the root of the active one, and the switch tells who came before and what it carries" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( 3 == rig.manager.GetCount() && &rig.import == rig.manager.GetAt( 1 ) && &rig.animator == rig.manager.Find( "animator" ) );
        ASSERT_FALSE( rig.manager.Add( rig.catalog ) );
        CTestWorkspace bad( "bad:id", "Bad", "" );
        ASSERT_FALSE( rig.manager.Add( bad ) );
        ASSERT_TRUE( GUCEF_NULL == rig.manager.GetActive() && !rig.catalog.IsBuilt() );
        ASSERT_FALSE( rig.manager.SwitchTo( "nothing" ) );

        CEventRecorder changing( &rig.manager, GUI::CWorkspaceManager::WorkspaceChangingEvent );
        CEventRecorder changed( &rig.manager, GUI::CWorkspaceManager::WorkspaceChangedEvent );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
        ASSERT_TRUE( &rig.catalog == rig.manager.GetActive() && 1 == rig.catalog.builds && 1 == rig.catalog.enters );
        ASSERT_TRUE( rig.catalog.GetRoot()->GetName() == "catalog.Root" && rig.catalog.GetRoot()->GetParentWidget() == rig.deck );
        ASSERT_TRUE( rig.catalog.GetRoot()->IsVisible() && 1 == changing.count && 1 == changed.count );
        ASSERT_TRUE( "catalog" == changed.Last< CORE::TCloneableString >()->GetData() );

        ASSERT_TRUE( rig.manager.SwitchTo( "animator", "/packs/gribble.glb" ) );
        ASSERT_TRUE( 1 == rig.catalog.leaves && !rig.catalog.GetRoot()->IsVisible() && rig.animator.GetRoot()->IsVisible() );
        ASSERT_TRUE( "catalog" == rig.animator.lastPrevious && "/packs/gribble.glb" == rig.animator.lastArgument );
        ASSERT_FALSE( rig.import.IsBuilt() );

        // back and forth: built once
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) && rig.manager.SwitchTo( "animator" ) );
        ASSERT_TRUE( 1 == rig.catalog.builds && 1 == rig.animator.builds && 2 == rig.animator.enters );
        // the same one again with an argument: entered again; without one nothing happens
        ASSERT_TRUE( rig.manager.SwitchTo( "animator", "/packs/other.glb" ) && 3 == rig.animator.enters && "/packs/other.glb" == rig.animator.lastArgument );
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) && 3 == rig.animator.enters );

        // the hidden roots take no input: a click on the deck reaches the root shown
        rig.context->FlushChanges();
        GUI::CWidget* hit = rig.context->HitTest( 900, 500 );
        bool inCatalog = false;
        for ( GUI::CWidget* w = hit; GUCEF_NULL != w; w = w->GetParentWidget() )
            inCatalog = inCatalog || w == rig.catalog.GetRoot();
        ASSERT_FALSE( inCatalog );

        // removed: the active one is left and its root hidden
        ASSERT_TRUE( rig.manager.Remove( "animator" ) && GUCEF_NULL == rig.manager.GetActive() && 2 == rig.manager.GetCount() );
        ASSERT_TRUE( !rig.animator.GetRoot()->IsVisible() && GUCEF_NULL == rig.animator.GetManager() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: A workspace may refuse to be left, or ask and answer later; a pending switch takes no other switch and can be cancelled" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
        CEventRecorder cancelled( &rig.manager, GUI::CWorkspaceManager::SwitchCancelledEvent );

        // refused: nothing changes
        rig.catalog.answer = GUI::CWorkspace::LEAVE_REFUSED;
        ASSERT_FALSE( rig.manager.SwitchTo( "import" ) );
        ASSERT_TRUE( &rig.catalog == rig.manager.GetActive() && 0 == rig.catalog.leaves && 1 == cancelled.count && !rig.import.IsBuilt() );
        ASSERT_TRUE( "import" == cancelled.Last< CORE::TCloneableString >()->GetData() );

        // asking: pending until the answer; no is a cancel
        rig.catalog.answer = GUI::CWorkspace::LEAVE_ASKING;
        ASSERT_TRUE( rig.manager.SwitchTo( "import" ) );
        ASSERT_TRUE( rig.manager.IsSwitchPending() && "import" == rig.manager.GetPendingId() && &rig.catalog == rig.manager.GetActive() );
        ASSERT_FALSE( rig.manager.SwitchTo( "animator" ) );
        rig.catalog.Answer( false );
        ASSERT_TRUE( !rig.manager.IsSwitchPending() && &rig.catalog == rig.manager.GetActive() && 2 == cancelled.count );

        // yes completes the switch
        ASSERT_TRUE( rig.manager.SwitchTo( "import" ) );
        rig.catalog.Answer( true );
        ASSERT_TRUE( !rig.manager.IsSwitchPending() && &rig.import == rig.manager.GetActive() && 1 == rig.catalog.leaves );

        // an answer nobody waits for is ignored
        rig.catalog.Answer( true );
        ASSERT_TRUE( &rig.import == rig.manager.GetActive() );

        // cancelled by the application: a late answer changes nothing
        rig.import.answer = GUI::CWorkspace::LEAVE_ASKING;
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) && rig.manager.CancelPendingSwitch() );
        ASSERT_FALSE( rig.manager.CancelPendingSwitch() );
        rig.import.Answer( true );
        ASSERT_TRUE( &rig.import == rig.manager.GetActive() && !rig.animator.IsBuilt() );

        // an answer given at once, within the question, counts as given
        rig.import.answerAtOnce = true;
        rig.import.answerAtOnceWith = true;
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) && &rig.animator == rig.manager.GetActive() && !rig.manager.IsSwitchPending() );
        rig.animator.answerAtOnce = true;
        rig.animator.answerAtOnceWith = false;
        ASSERT_FALSE( rig.manager.SwitchTo( "catalog" ) );
        ASSERT_TRUE( &rig.animator == rig.manager.GetActive() && !rig.manager.IsSwitchPending() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: Back and Forward go to the workspace and the place within it, through the leave protocol, and the history moves only when the switch happens" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
        rig.catalog.GoTo( "/textures" );
        rig.catalog.GoTo( "/models" );
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) );
        ASSERT_TRUE( 4 == rig.manager.GetHistory().GetCount() );

        ASSERT_TRUE( rig.manager.Back() && &rig.catalog == rig.manager.GetActive() && "/models" == rig.catalog.location );
        ASSERT_TRUE( rig.manager.Back() && "/textures" == rig.catalog.location && &rig.catalog == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.Forward() && rig.manager.Forward() && &rig.animator == rig.manager.GetActive() );
        ASSERT_FALSE( rig.manager.Forward() );
        ASSERT_TRUE( 4 == rig.manager.GetHistory().GetCount() );

        // a refused leave keeps the history where it was
        rig.animator.answer = GUI::CWorkspace::LEAVE_REFUSED;
        const Int32 before = rig.manager.GetHistory().GetCurrentIndex();
        ASSERT_FALSE( rig.manager.Back() );
        ASSERT_TRUE( before == rig.manager.GetHistory().GetCurrentIndex() );
        // a step through the history itself (a menu of it) goes the same way
        rig.manager.GetHistory().GoToIndex( 0 );
        ASSERT_TRUE( before == rig.manager.GetHistory().GetCurrentIndex() && &rig.animator == rig.manager.GetActive() );
        rig.animator.answer = GUI::CWorkspace::LEAVE_NOW;
        rig.manager.GetHistory().GoToIndex( 0 );
        ASSERT_TRUE( 0 == rig.manager.GetHistory().GetCurrentIndex() && &rig.catalog == rig.manager.GetActive() && rig.catalog.location.IsNULLOrEmpty() );

        // a step within the workspace shown asks nothing
        const UInt32 asked = rig.catalog.leaveRequests;
        ASSERT_TRUE( rig.manager.Forward() && 1 == rig.manager.GetHistory().GetCurrentIndex() && "/textures" == rig.catalog.location && asked == rig.catalog.leaveRequests );
        // asking: the history moves with the answer
        rig.catalog.answer = GUI::CWorkspace::LEAVE_ASKING;
        rig.manager.GetHistory().GoToIndex( 3 );
        ASSERT_TRUE( rig.manager.IsSwitchPending() && 1 == rig.manager.GetHistory().GetCurrentIndex() );
        rig.catalog.Answer( true );
        ASSERT_TRUE( 3 == rig.manager.GetHistory().GetCurrentIndex() && &rig.animator == rig.manager.GetActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: The layout is kept per workspace and per resolution class: the default of the class until the user shapes it, the user's in the class it was shaped in" )
    try
    {
        ASSERT_TRUE( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == GUI::CWorkspaceManager::GetResolutionClass( 1600 ) );
        ASSERT_TRUE( GUI::CWorkspaceManager::RESOLUTIONCLASS_STANDARD == GUI::CWorkspaceManager::GetResolutionClass( 1920 ) );
        ASSERT_TRUE( GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == GUI::CWorkspaceManager::GetResolutionClass( 3440 ) );
        GUI::CWorkspaceManager::EResolutionClass parsed = GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT;
        ASSERT_TRUE( GUI::CWorkspaceManager::StringToResolutionClass( "wide", parsed ) && GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == parsed );

        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        rig.manager.SetViewSize( 1920, 1024 );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
        ASSERT_TRUE( 0.18f == rig.catalog.splitter->GetSplitRatio() );
        CEventRecorder layoutChanged( &rig.manager, GUI::CWorkspaceManager::LayoutChangedEvent );

        // the user shapes the standard layout
        rig.catalog.splitter->SetSplitRatio( 0.4f );
        ASSERT_TRUE( 1 <= layoutChanged.count && rig.manager.HasUserLayout( "catalog", GUI::CWorkspaceManager::RESOLUTIONCLASS_STANDARD ) );
        // ultrawide: the wide default, not the stretched standard ratio
        rig.manager.SetViewSize( 3440, 1384 );
        ASSERT_TRUE( 0.12f == rig.catalog.splitter->GetSplitRatio() );
        ASSERT_FALSE( rig.manager.HasUserLayout( "catalog", GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE ) );
        // back: the user's layout of the class
        rig.manager.SetViewSize( 1920, 1024 );
        ASSERT_TRUE( 0.4f == rig.catalog.splitter->GetSplitRatio() );
        // the size of the deck host decides when no size is given
        rig.manager.SetViewSize( 0, 0 );
        rig.context->SetLogicalResolution( 1280, 720 );
        rig.context->RenderFrame( 16 );
        rig.context->RenderFrame( 16 );
        ASSERT_TRUE( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == rig.manager.GetCurrentResolutionClass() );
        ASSERT_TRUE( 0.25f == rig.catalog.splitter->GetSplitRatio() );
        rig.context->SetLogicalResolution( 1920, 1080 );
        rig.context->RenderFrame( 16 );
        rig.context->RenderFrame( 16 );
        ASSERT_TRUE( 0.4f == rig.catalog.splitter->GetSplitRatio() );

        // folds are part of it; a preset of the user is kept
        rig.catalog.left->SetFolded( true );
        ASSERT_TRUE( rig.manager.GetLayoutManager( "catalog" )->AddPresetFromCurrent( "Mine" ) );
        rig.catalog.state = "folder=/models";
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) );
        rig.animator.splitter->SetSplitRatio( 0.5f );

        // saved and loaded into another manager: the same layouts, presets, state and the active workspace
        CORE::CDataNode section( "Workspaces" );
        ASSERT_TRUE( rig.manager.Save( section ) );
        ASSERT_TRUE( GUCEF_NULL != section.FindChild( "catalog" ) && GUCEF_NULL != section.FindChild( "catalog" )->FindChild( "State" ) );

        CWorkspaceRig other;
        ASSERT_TRUE( other.manager.Load( section ) );
        ASSERT_TRUE( "animator" == other.manager.GetLoadedActiveId() && "folder=/models" == other.catalog.state );
        ASSERT_TRUE( other.manager.GetLayoutManager( "catalog" )->HasPreset( "Mine" ) && !other.manager.GetLayoutManager( "catalog" )->IsPresetBuiltIn( "Mine" ) );
        other.manager.SetViewSize( 1920, 1024 );
        ASSERT_TRUE( other.manager.SwitchTo( "catalog" ) );
        ASSERT_TRUE( 0.4f == other.catalog.splitter->GetSplitRatio() && other.catalog.left->IsFolded() );
        ASSERT_TRUE( other.manager.SwitchTo( "animator" ) && 0.5f == other.animator.splitter->GetSplitRatio() );
        // nothing of the import workspace was shaped: no layout written for it
        ASSERT_FALSE( other.manager.HasUserLayout( "import", GUI::CWorkspaceManager::RESOLUTIONCLASS_STANDARD ) );

        // a reset forgets the user's layout of the class
        ASSERT_TRUE( other.manager.ResetLayout( "animator" ) && 0.18f == other.animator.splitter->GetSplitRatio() );
        ASSERT_FALSE( other.manager.HasUserLayout( "animator", GUI::CWorkspaceManager::RESOLUTIONCLASS_STANDARD ) );

        // what was loaded for a workspace that is not there is written again
        CORE::CDataNode extra( "Workspaces" );
        CORE::CDataNode* ghost = extra.AddChild( "rigging" );
        ghost->AddChild( "State" )->SetAttribute( "value", "tab=weights" );
        other.manager.Load( extra );
        CORE::CDataNode again( "Workspaces" );
        ASSERT_TRUE( other.manager.Save( again ) && GUCEF_NULL != again.FindChild( "rigging" ) && GUCEF_NULL != again.FindChild( "rigging" )->FindChild( "State" ) );
        CTestWorkspace rigging( "rigging", "Rigging", "Rig" );
        ASSERT_TRUE( other.manager.Add( rigging ) && "tab=weights" == rigging.state );
        other.manager.Remove( "rigging" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: Within a resolution class the default of a workspace follows the size of the window (a panel of a fixed width stays so), until the user shapes the layout of the class" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        rig.catalog.fixedPixels = 320;
        rig.manager.SetViewSize( 1280, 720 );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
        ASSERT_TRUE( fabsf( rig.catalog.splitter->GetSplitRatio() - 0.25f ) < 0.0001f );
        // the same (compact) class at another size: the default of that size, not the ratio of the size before
        rig.manager.SetViewSize( 1600, 900 );
        ASSERT_TRUE( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == rig.manager.GetCurrentResolutionClass() );
        ASSERT_TRUE( fabsf( rig.catalog.splitter->GetSplitRatio() - 0.2f ) < 0.0001f );
        // shaped by the user: it stays when the size changes within the class
        rig.catalog.splitter->SetSplitRatio( 0.5f );
        ASSERT_TRUE( rig.manager.HasUserLayout( "catalog", GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT ) );
        rig.manager.SetViewSize( 1500, 900 );
        ASSERT_TRUE( 0.5f == rig.catalog.splitter->GetSplitRatio() );
        // another class follows its default for its size
        rig.manager.SetViewSize( 1920, 1080 );
        ASSERT_TRUE( fabsf( rig.catalog.splitter->GetSplitRatio() - 320.0f / 1920.0f ) < 0.0001f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: A workspace with one layout for every size keeps what the user shaped through the resolution classes and the switches; no default of a class is applied to it, a reset gives the layout as built" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        CSingleLayoutWorkspace single( "single", "Single" );
        ASSERT_TRUE( rig.manager.Add( single ) );
        rig.manager.SetViewSize( 1920, 1024 );
        ASSERT_TRUE( rig.manager.SwitchTo( "single" ) );
        ASSERT_TRUE( 0.3f == single.splitter->GetSplitRatio() );           // as built: GetDefaultLayout() (0.18 for standard) is not asked

        // shaped in the standard class, it stays so in the wide and the compact class, by the size of the deck as well
        single.splitter->SetSplitRatio( 0.4f );
        single.left->SetFolded( true );
        rig.manager.SetViewSize( 3440, 1384 );
        ASSERT_TRUE( 0.4f == single.splitter->GetSplitRatio() && single.left->IsFolded() );
        rig.manager.SetViewSize( 1280, 664 );
        ASSERT_TRUE( 0.4f == single.splitter->GetSplitRatio() && single.left->IsFolded() );
        rig.manager.SetViewSize( 0, 0 );
        rig.context->SetLogicalResolution( 3440, 1440 );
        rig.context->RenderFrame( 16 );
        rig.context->RenderFrame( 16 );
        ASSERT_TRUE( 0.4f == single.splitter->GetSplitRatio() && single.left->IsFolded() );

        // a switch away and back keeps it, while the other workspaces still get the layout of their class
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) && 0.12f == rig.catalog.splitter->GetSplitRatio() );
        ASSERT_TRUE( rig.manager.SwitchTo( "single" ) && 0.4f == single.splitter->GetSplitRatio() && single.left->IsFolded() );

        // a reset: the layout as built
        ASSERT_TRUE( rig.manager.ResetLayout( "single" ) );
        ASSERT_TRUE( 0.3f == single.splitter->GetSplitRatio() && !single.left->IsFolded() );
        rig.manager.Remove( "single" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: The names of the layout widgets must be unique in the window, and the manager says which are not" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) && rig.manager.SwitchTo( "import" ) );
        CORE::CString duplicates;
        ASSERT_TRUE( rig.manager.CheckUniqueLayoutNames( duplicates ) && duplicates.IsNULLOrEmpty() );
        rig.animator.splitName = "catalog.Split";
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) );
        ASSERT_FALSE( rig.manager.CheckUniqueLayoutNames( duplicates ) );
        ASSERT_TRUE( duplicates.HasSubstr( "catalog.Split" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: Ctrl+1 .. Ctrl+9 switch in the order of adding, Alt+Left and Alt+Right go back and forward, other keys go to the map of the active workspace only" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( "Ctrl+2" == rig.manager.GetSwitchShortcuts().GetShortcutText( GUI::CWorkspaceManager::GetSwitchActionId( "import" ) ) );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_2, INPUT::KEYMOD_CTRL ) && &rig.import == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_3, INPUT::KEYMOD_CTRL ) && &rig.animator == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_LEFT, INPUT::KEYMOD_ALT ) && &rig.import == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_ALT ) && &rig.animator == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_K, 0 ) && 1 == rig.animator.actions && 0 == rig.import.actions );
        ASSERT_FALSE( rig.manager.HandleKey( INPUT::KEYCODE_J, 0 ) );
        ASSERT_TRUE( rig.manager.HandleAction( GUI::CWorkspaceManager::GetSwitchActionId( "catalog" ) ) && &rig.catalog == rig.manager.GetActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: A key that types (a letter, Space, Delete without Ctrl or Alt) is not taken from the active workspace while a text field has the focus; chords with Ctrl, function keys and a read-only or hidden field do not stop it" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) );
        rig.animator.GetShortcuts().Bind( "test.space", INPUT::KEYCODE_SPACE, 0 );
        rig.animator.GetShortcuts().Bind( "test.f5", INPUT::KEYCODE_F5, 0 );
        ASSERT_TRUE( GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_K, 0 ) && GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_K, INPUT::KEYMOD_SHIFT ) );
        ASSERT_TRUE( GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_DELETE, 0 ) && GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_SPACE, 0 ) );
        ASSERT_FALSE( GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_K, INPUT::KEYMOD_CTRL ) || GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_F5, 0 ) ||
                      GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_ESCAPE, 0 ) || GUI::CWorkspaceManager::IsTypingKey( INPUT::KEYCODE_K, INPUT::KEYMOD_ALT ) );

        // a field in the workspace has the focus: K and Space are the field's, Ctrl+2 and F5 are still taken
        GUI::CWidget* field = rig.context->CreateWidget( "Editbox", "animator.Field", rig.animator.GetRoot() );
        ASSERT_TRUE( GUCEF_NULL != field );
        field->SetProperty( "Position", "0,10 0,10" );
        field->SetProperty( "Size", "0,200 0,24" );
        rig.context->RenderFrame( 16 );
        ASSERT_FALSE( rig.manager.IsTextEntryFocused() );
        ASSERT_TRUE( rig.context->SetFocus( field ) && rig.manager.IsTextEntryFocused() );
        ASSERT_FALSE( rig.manager.HandleKey( INPUT::KEYCODE_K, 0 ) );
        ASSERT_FALSE( rig.manager.HandleKey( INPUT::KEYCODE_K, INPUT::KEYMOD_SHIFT ) );
        ASSERT_FALSE( rig.manager.HandleKey( INPUT::KEYCODE_SPACE, 0 ) );
        ASSERT_TRUE( 0 == rig.animator.actions );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_F5, 0 ) );

        // read-only: nothing is typed, the workspace takes the key
        field->SetProperty( "ReadOnly", "true" );
        ASSERT_FALSE( rig.manager.IsTextEntryFocused() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_K, 0 ) && 1 == rig.animator.actions );
        field->SetProperty( "ReadOnly", "false" );

        // the focus elsewhere: the workspace takes the key again; Ctrl+2 switches while the field has the focus
        ASSERT_TRUE( rig.context->SetFocus( field ) && rig.manager.IsTextEntryFocused() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_2, INPUT::KEYMOD_CTRL ) && &rig.import == rig.manager.GetActive() );
        ASSERT_TRUE( rig.manager.SwitchTo( "animator" ) );
        rig.context->SetFocus( GUCEF_NULL );
        ASSERT_FALSE( rig.manager.IsTextEntryFocused() );
        ASSERT_TRUE( rig.manager.HandleKey( INPUT::KEYCODE_K, 0 ) && 2 == rig.animator.actions );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: A workspace that is destroyed is let go, also the active one" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        {
            CTestWorkspace temporary( "temporary", "Temporary", "" );
            ASSERT_TRUE( rig.manager.Add( temporary ) && rig.manager.SwitchTo( "temporary" ) );
        }
        ASSERT_TRUE( 3 == rig.manager.GetCount() && GUCEF_NULL == rig.manager.GetActive() && GUCEF_NULL == rig.manager.Find( "temporary" ) );
        ASSERT_TRUE( rig.manager.SwitchTo( "catalog" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspace switcher: a tab per workspace with its badge and its key in the tooltip, a click switches, a refusal keeps the tab of the workspace shown, short titles when narrow" )
    try
    {
        CWorkspaceRig rig;
        ASSERT_TRUE( GUCEF_NULL != rig.context );
        GUI::CWidget* top = rig.context->CreateWidget( "Panel", "Top", rig.screen );
        top->SetProperty( "Size", "1,0 0,30" );
        GUI::CWorkspaceSwitcherForm switcher;
        ASSERT_TRUE( switcher.Build( top ) );
        switcher.SetManager( &rig.manager );
        rig.manager.SwitchTo( "catalog" );
        rig.context->RenderFrame( 16 );
        GUI::CTabControl* tabs = switcher.GetTabControl();
        ASSERT_TRUE( GUCEF_NULL != tabs && 3 == tabs->GetTabCount() && 0 == tabs->GetActiveTab() );
        ASSERT_TRUE( "Import and Conversion" == switcher.GetTabText( 1 ) && !switcher.AreShortTitlesShown() );
        ASSERT_TRUE( "Animator (Ctrl+3)" == switcher.GetTabTooltip( 2 ) );
        const GUI::CRect third = tabs->GetTabRect( 2 );
        ASSERT_TRUE( "Animator (Ctrl+3)" == tabs->GetTooltipAt( third.left + third.width / 2, third.top + third.height / 2 ) );

        rig.animator.SetBadge( "*" );
        ASSERT_TRUE( "*" == tabs->GetTabBadge( 2 ) );

        // a click on a tab switches
        ClickAt( rig.context, tabs->GetRect().left + third.left + third.width / 2, tabs->GetRect().top + third.height / 2 );
        ASSERT_TRUE( &rig.animator == rig.manager.GetActive() && 2 == tabs->GetActiveTab() );

        // refused, or waiting for an answer: the tab of the workspace shown stays selected
        rig.animator.answer = GUI::CWorkspace::LEAVE_REFUSED;
        ASSERT_FALSE( switcher.ActivateTab( 0 ) );
        ASSERT_TRUE( 2 == tabs->GetActiveTab() );
        rig.animator.answer = GUI::CWorkspace::LEAVE_ASKING;
        ASSERT_TRUE( switcher.ActivateTab( 0 ) && 2 == tabs->GetActiveTab() );
        rig.animator.Answer( true );
        ASSERT_TRUE( 0 == tabs->GetActiveTab() );

        // narrow: the short titles
        rig.context->SetLogicalResolution( 1280, 720 );
        rig.context->RenderFrame( 16 );
        rig.context->RenderFrame( 16 );
        ASSERT_TRUE( switcher.AreShortTitlesShown() && "Import" == switcher.GetTabText( 1 ) );
        // a workspace added shows at once
        CTestWorkspace extra( "extra", "Extra", "" );
        rig.manager.Add( extra );
        ASSERT_TRUE( 4 == tabs->GetTabCount() );
        rig.manager.Remove( "extra" );
        ASSERT_TRUE( 3 == tabs->GetTabCount() );
        switcher.SetManager( GUCEF_NULL );
        ASSERT_TRUE( 0 == tabs->GetTabCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Status strip: the activity takes the room the cells leave, cells keep their order at the right end, a cell without text or badge takes no room, a click names the cell" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        context->SetLogicalResolution( 1600, 900 );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* bottom = context->CreateWidget( "Panel", "Bottom", screen );
        bottom->SetProperty( "Position", "0,0 1,-26" );
        bottom->SetProperty( "Size", "1,0 0,26" );
        GUI::CStatusStripForm strip;
        ASSERT_TRUE( strip.AddCell( "jobs", "Jobs" ) );
        ASSERT_TRUE( strip.Build( bottom ) );
        ASSERT_TRUE( strip.AddCell( "remote", "Remote", 120 ) && strip.AddCell( "messages", "Messages" ) );
        ASSERT_FALSE( strip.AddCell( "jobs" ) || strip.AddCell( "" ) || strip.AddCell( "a/b" ) );
        ASSERT_TRUE( 3 == strip.GetCellCount() );
        context->RenderFrame( 16 );
        // nothing to say: no room
        ASSERT_FALSE( strip.IsCellShown( "jobs" ) );
        ASSERT_TRUE( strip.GetCellRect( "jobs" ).IsEmpty() );
        const Int32 activityAlone = strip.GetWidget( "Activity" )->GetRect().width;

        strip.SetCellText( "jobs", "Jobs: 1 running" );
        strip.SetCellText( "remote", "Remote: on" );
        strip.SetCellBadge( "messages", "3" );
        context->RenderFrame( 16 );
        const GUI::CRect jobs = strip.GetCellRect( "jobs" );
        const GUI::CRect remote = strip.GetCellRect( "remote" );
        const GUI::CRect messages = strip.GetCellRect( "messages" );
        ASSERT_TRUE( !jobs.IsEmpty() && !remote.IsEmpty() && !messages.IsEmpty() );
        ASSERT_TRUE( jobs.Right() <= remote.left && remote.Right() <= messages.left && messages.Right() <= 1600 );
        ASSERT_TRUE( remote.width >= 120 && 26 == messages.height );
        ASSERT_TRUE( strip.GetWidget( "Activity" )->GetRect().width < activityAlone );
        ASSERT_TRUE( strip.GetWidget( "Activity" )->GetRect().Right() <= jobs.left );

        // hidden: the others close up
        strip.SetCellVisible( "remote", false );
        context->RenderFrame( 16 );
        ASSERT_TRUE( strip.GetCellRect( "remote" ).IsEmpty() && strip.GetCellRect( "jobs" ).Right() <= strip.GetCellRect( "messages" ).left );
        ASSERT_TRUE( strip.GetCellRect( "jobs" ).left > jobs.left );

        // a click on a cell names it
        CEventRecorder clicked( &strip, GUI::CStatusStripForm::CellClickedEvent );
        ClickWidget( context, strip.GetWidget( "Cell_messages" ) );
        ASSERT_TRUE( 1 == clicked.count && "messages" == clicked.Last< CORE::TCloneableString >()->GetData() );
        ASSERT_FALSE( strip.ClickCell( "remote" ) );
        ASSERT_TRUE( strip.RemoveCell( "jobs" ) && 2 == strip.GetCellCount() && GUCEF_NULL == strip.GetWidget( "Cell_jobs" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Status strip: cells that are too wide for the strip are narrowed, the widest first, so that all of them stay on screen; with room they have their full width again" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        context->SetLogicalResolution( 1600, 900 );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* bottom = context->CreateWidget( "Panel", "Bottom", screen );
        bottom->SetProperty( "Position", "0,0 1,-26" );
        bottom->SetProperty( "Size", "1,0 0,26" );
        GUI::CStatusStripForm strip;
        ASSERT_TRUE( strip.Build( bottom ) );
        ASSERT_TRUE( strip.AddCell( "source", "Source" ) && strip.AddCell( "store", "Store" ) && strip.AddCell( "agent", "Agent" ) && strip.AddCell( "short", "Short" ) );
        strip.SetCellText( "source", "Source: a pack with a long name in a folder of the library" );
        strip.SetCellText( "store", "Store: connected to the asset server at 127.0.0.1:12345" );
        strip.SetCellText( "agent", "Agent: waiting for the answer to a question about publishing" );
        strip.SetCellText( "short", "OK" );
        const char* const names[] = { "source", "store", "agent", "short" };

        // the application tells the strip that its size is known or changed
        context->RenderFrame( 16 );
        strip.Relayout();
        context->RenderFrame( 16 );
        const Int32 wide = strip.GetCellRect( "source" ).width;
        ASSERT_TRUE( wide > 200 && strip.GetCellRect( "short" ).Right() <= 1600 );

        bottom->SetProperty( "Size", "0,640 0,26" );
        context->RenderFrame( 16 );
        strip.Relayout();
        context->RenderFrame( 16 );
        Int32 right = 0;
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( strip.IsCellShown( names[ i ] ) );
            const GUI::CRect cell = strip.GetCellRect( names[ i ] );
            ASSERT_TRUE( !cell.IsEmpty() && cell.left >= right && cell.Right() <= 640 );
            right = cell.Right();
        }
        ASSERT_TRUE( strip.GetCellRect( "source" ).width < wide );
        ASSERT_TRUE( strip.GetCellRect( "short" ).width < 60 );
        ASSERT_TRUE( strip.GetWidget( "Activity" )->GetRect().width >= 100 );
        ASSERT_TRUE( strip.GetWidget( "Activity" )->GetRect().Right() <= strip.GetCellRect( "source" ).left );

        bottom->SetProperty( "Size", "1,0 0,26" );
        context->RenderFrame( 16 );
        strip.Relayout();
        context->RenderFrame( 16 );
        ASSERT_TRUE( strip.GetCellRect( "source" ).width == wide );
        ASSERT_TRUE( strip.GetCellRect( "short" ).Right() <= 1600 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Split button: a menu opened below a button (CPopupMenu::ShowAt()) gives the choice of the item, so no widget of its own is needed" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* button = context->CreateWidget( "Button", "Reprocess", screen );
        button->SetProperty( "Position", "0,100 0,100" );
        button->SetProperty( "Size", "0,120 0,30" );
        GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( context->CreateWidget( "PopupMenu", "Reprocess#Menu", GUCEF_NULL ) );
        ASSERT_TRUE( GUCEF_NULL != menu );
        GUI::CPopupMenu::TStringVector items;
        items.push_back( "Reprocess textures" );
        items.push_back( "Reprocess models" );
        menu->SetItems( items );
        CEventRecorder chosen( menu, GUI::CWidget::ItemActivatedEvent );
        context->FlushChanges();
        ASSERT_TRUE( menu->ShowAt( button->GetRect().left, button->GetRect().Bottom() ) );
        context->FlushChanges();
        ASSERT_TRUE( menu->GetRect().top >= button->GetRect().Bottom() - 1 );
        ClickAt( context, menu->GetRect().left + 10, menu->GetRect().top + menu->GetRowHeight() + menu->GetRowHeight() / 2 );
        ASSERT_TRUE( chosen.count >= 1 );
        GUI::CItemEventData* item = chosen.Last< GUI::CItemEventData >();
        ASSERT_TRUE( GUCEF_NULL != item && 1 == item->index );
        context->DestroyWidget( menu );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Workspaces: The top bar and the status strip at the sizes of a window, as pictures to look at (GUCEF_TEST_FORM_DUMP)" )
    try
    {
        const UInt32 widths[] = { 1280, 1600, 1920, 3440 };
        for ( UInt32 w=0; w<4; ++w )
        {
            GUI::TGuiContextPtr contextPtr = CreateNullContext();
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context );
            if ( GUCEF_NULL == context )
                break;
            context->SetLogicalResolution( widths[ w ], 3440 == widths[ w ] ? 1440 : ( 1280 == widths[ w ] ? 720 : widths[ w ] * 9 / 16 ) );
            ASSERT_TRUE( RegisterFormUiFont( context, 1.0f ) );
            CORE::CDataNode theme;
            GUI::BuildDarkTheme( theme, "Test" );
            context->SetTheme( theme );
            CChromeScene* scene = new CChromeScene( context );
            context->RenderFrame( 16 );
            ASSERT_TRUE( ( 1280 == widths[ w ] ) == scene->switcher.AreShortTitlesShown() );
            // the switcher shows every workspace, the strip every cell, nothing cut
            ASSERT_TRUE( 5 == scene->switcher.GetTabControl()->GetTabCount() );
            ASSERT_FALSE( scene->switcher.GetTabControl()->HasOverflow() );
            ASSERT_TRUE( scene->strip.IsCellShown( "jobs" ) && scene->strip.IsCellShown( "remote" ) && scene->strip.IsCellShown( "messages" ) );
            DumpScreen( context, "workspace_chrome_" + CORE::UInt32ToString( widths[ w ] ) );
            delete scene;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormLintBaseline( "WorkspaceChrome", &BuildChromeScene );
}

/*-------------------------------------------------------------------------*/
