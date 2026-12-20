/*
 *  AssetWorkbenchStageConformance_TestApp: tests that the stages of the asset workbench behave the same on every engine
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

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#include <math.h>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef GUCEF_GUI_CTEXTBOX_H
#include "gucefGUI_CTextbox.h"
#define GUCEF_GUI_CTEXTBOX_H
#endif /* GUCEF_GUI_CTEXTBOX_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CEffectsWorkspace.h"
#include "AssetWorkbenchLib_CEffectLayerForm.h"
#include "AssetWorkbenchLib_CSocketEditorForm.h"

#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestAssetWorkbenchAssets.h"

#include "TestAssetWorkbenchModes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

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

CORE::CString
ModesMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/modes";
}

/** Observes an asset context: counts its events, and refuses the changes while 'veto' is set */
class CContextObserver : public CORE::CObserver
{
    public:

    CWorkbenchAssetContext& context;
    bool veto;
    UInt32 changing;
    UInt32 changed;
    UInt32 dirty;
    UInt32 loadState;
    UInt32 recent;
    CORE::CString lastChanging;
    CORE::CString lastChanged;

    explicit CContextObserver( CWorkbenchAssetContext& observed )
        : CORE::CObserver()
        , context( observed )
        , veto( false )
        , changing( 0 )
        , changed( 0 )
        , dirty( 0 )
        , loadState( 0 )
        , recent( 0 )
        , lastChanging()
        , lastChanged()
    {
        SubscribeTo( &observed );
    }

    virtual ~CContextObserver()
    {
        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
        if ( CWorkbenchAssetContext::AssetChangingEvent == id )
        {
            ++changing;
            lastChanging = GUCEF_NULL != path ? path->GetData() : CORE::CString::Empty;
            if ( veto )
                context.VetoChange( "the test holds the asset" );
        }
        else
        if ( CWorkbenchAssetContext::AssetChangedEvent == id )
        {
            ++changed;
            lastChanged = GUCEF_NULL != path ? path->GetData() : CORE::CString::Empty;
        }
        else
        if ( CWorkbenchAssetContext::DirtyStateChangedEvent == id )
            ++dirty;
        else
        if ( CWorkbenchAssetContext::LoadStateChangedEvent == id )
            ++loadState;
        else
        if ( CWorkbenchAssetContext::RecentAssetsChangedEvent == id )
            ++recent;
    }
};

/** The workbench in the window of the tests with the test model (three bones, the clip Wave) mounted */
class CModesFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    explicit CModesFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestFile( dir + "/second.gltf", BuildTestGltf() ) || !WriteTestFile( dir + "/notes.txt", "notes" ) )
            return;
        if ( !mounter.Mount( ModesMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter, &GetTestBackend() );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CModesFixture()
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
        // the pulse delivers what the threads of the pools finished (the state of a model of the store, a background open)
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        for ( UInt32 i=0; i<count; ++i )
        {
            pulseGenerator->ForceDirectPulse();
            shell->Update( 5 );
            RenderTestWindowFrame( GUCEF_NULL );
        }
    }

    bool WaitWhileBusy( void )
    {
        for ( UInt32 i=0; i<4000 && shell->IsBusy(); ++i )
        {
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        Frames( 1 );
        return !shell->IsBusy();
    }

    /** Waits until the asset is shown and nothing is busy: a double click on a model of the store works out its state on a thread first */
    bool WaitUntilShown( const CORE::CString& name )
    {
        for ( UInt32 i=0; i<2000; ++i )
        {
            if ( !shell->IsBusy() && shell->GetAssetContext().GetShownPath().HasSubstr( name, false ) >= 0 )
                return true;
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        return false;
    }

    GUI::CWorkspaceManager& Workspaces( void )
    {
        return shell->GetFrame()->GetWorkspaces();
    }

    /** The browser in the folder of the models, with the file selected; its index in the listing, -1 when it is not there */
    Int32 SelectInBrowser( const CORE::CString& name )
    {
        GUI::CContentBrowserForm* browser = shell->GetBrowser();
        if ( !browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" + ModesMount() ) )
            return -1;
        CORE::CString::StringVector names;
        names.push_back( name );
        browser->SelectNames( names );
        for ( UInt32 i=0; i<browser->GetListedCount(); ++i )
            if ( browser->GetListedItem( i ).path.HasSubstr( name, false ) >= 0 )
                return (Int32) i;
        return -1;
    }
};

bool
IsBelow( const GUI::CWidget* widget, const GUI::CWidget* ancestor )
{
    for ( const GUI::CWidget* w=widget; GUCEF_NULL != w; w=w->GetParentWidget() )
        if ( w == ancestor )
            return true;
    return false;
}

UInt64
MicrosecondsSince( UInt64 startTick )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : ( MT::PrecisionTickCount() - startTick ) * 1000000 / resolution;
}

bool
HasItemAction( const GUI::TContextMenuItemVector& actions, const CORE::CString& id )
{
    for ( size_t i=0; i<actions.size(); ++i )
        if ( actions[ i ].id == id )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestAssetContext( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Asset context: a change is asked first and an observer can refuse it, the documents tell when they become dirty or clean, the recent assets keep 12, newest first, and come back from the settings" )
    try
    {
        CWorkbenchAssetContext context;
        CContextObserver observer( context );

        // asking: the next path is told; a veto refuses with the reason; only within the request
        ASSERT_TRUE( context.RequestChange( "store/a.glb" ) );
        ASSERT_TRUE( 1 == observer.changing && "store/a.glb" == observer.lastChanging );
        ASSERT_TRUE( context.GetVetoReason().IsNULLOrEmpty() );
        observer.veto = true;
        ASSERT_FALSE( context.RequestChange( "store/b.glb" ) );
        ASSERT_TRUE( "the test holds the asset" == context.GetVetoReason() );
        ASSERT_FALSE( context.IsAskingChange() );
        context.VetoChange( "outside a request" );
        observer.veto = false;
        ASSERT_TRUE( context.RequestChange( "store/b.glb" ) );
        ASSERT_TRUE( context.GetVetoReason().IsNULLOrEmpty() );

        // what is shown: told once per change; the recent assets take what is opened
        context.SetShown( "store/a.glb", ASSETKIND_MODEL, true );
        ASSERT_TRUE( 1 == observer.changed && "store/a.glb" == observer.lastChanged && context.HasShown() );
        context.SetShown( "store/a.glb", ASSETKIND_MODEL, true );
        ASSERT_TRUE( 1 == observer.changed );
        context.SetShownKind( ASSETKIND_FOLDER );
        ASSERT_TRUE( 2 == observer.changed && ASSETKIND_FOLDER == context.GetShownKind() );
        context.ClearShown( false );
        ASSERT_TRUE( 2 == observer.changed && !context.HasShown() );
        context.SetShown( "store/b.glb", ASSETKIND_MODEL, true );
        context.ClearShown( true );
        ASSERT_TRUE( 4 == observer.changed && observer.lastChanged.IsNULLOrEmpty() );

        // the load state
        context.SetLoadState( CWorkbenchAssetContext::LOADSTATE_LOADING );
        context.SetLoadState( CWorkbenchAssetContext::LOADSTATE_LOADING );
        context.SetLoadState( CWorkbenchAssetContext::LOADSTATE_FAILED, "broken" );
        ASSERT_TRUE( 2 == observer.loadState && "broken" == context.GetLoadProblem() );
        context.SetLoadState( CWorkbenchAssetContext::LOADSTATE_LOADED, "ignored" );
        ASSERT_TRUE( context.GetLoadProblem().IsNULLOrEmpty() );

        // dirty documents: only a change is told
        ASSERT_FALSE( context.IsAnyDirty() );
        context.SetDirty( CWorkbenchAssetContext::DOCUMENT_RIG, true );
        context.SetDirty( CWorkbenchAssetContext::DOCUMENT_RIG, true );
        ASSERT_TRUE( 1 == observer.dirty && context.IsDirty( CWorkbenchAssetContext::DOCUMENT_RIG ) && !context.IsDirty( CWorkbenchAssetContext::DOCUMENT_CLIP ) );
        context.SetDirty( CWorkbenchAssetContext::DOCUMENT_CLIP, true );
        context.SetDirty( CWorkbenchAssetContext::DOCUMENT_RIG, false );
        ASSERT_TRUE( 3 == observer.dirty && context.IsAnyDirty() );
        context.SetDirty( CWorkbenchAssetContext::DOCUMENT_CLIP, false );
        ASSERT_FALSE( context.IsAnyDirty() );
        ASSERT_TRUE( "rig" == CWorkbenchAssetContext::DocumentToString( CWorkbenchAssetContext::DOCUMENT_RIG ) );

        // recent assets: newest first, once each, at most 12
        ASSERT_TRUE( 2 == context.GetRecentAssets().size() && "store/b.glb" == context.GetRecentAssets()[ 0 ] );
        for ( UInt32 i=0; i<20; ++i )
            context.AddRecentAsset( "store/m" + CORE::UInt32ToString( i ) + ".glb" );
        context.AddRecentAsset( "store/m15.glb" );
        const CORE::CString::StringVector& recent = context.GetRecentAssets();
        ASSERT_TRUE( (size_t) CWorkbenchAssetContext::MaxRecentAssets == recent.size() );
        ASSERT_TRUE( "store/m15.glb" == recent[ 0 ] && "store/m19.glb" == recent[ 1 ] );
        UInt32 m15 = 0;
        for ( size_t i=0; i<recent.size(); ++i )
            m15 += "store/m15.glb" == recent[ i ] ? 1 : 0;
        ASSERT_TRUE( 1 == m15 );

        // the settings round trip
        CORE::CDataNode section( "AssetWorkbench" );
        ASSERT_TRUE( context.SaveRecentAssets( section ) );
        CWorkbenchAssetContext loaded;
        ASSERT_TRUE( loaded.LoadRecentAssets( section ) );
        ASSERT_TRUE( loaded.GetRecentAssets() == context.GetRecentAssets() );
        ASSERT_TRUE( context.RemoveRecentAsset( "store/m15.glb" ) && !context.RemoveRecentAsset( "store/m15.glb" ) );
        context.ClearRecentAssets();
        ASSERT_TRUE( context.GetRecentAssets().empty() );
        CORE::CDataNode empty( "AssetWorkbench" );
        ASSERT_FALSE( loaded.LoadRecentAssets( empty ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestToggleSets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage view: a toggle set shows its toggles in the order of the full tool bar and keeps the first choices of Skeleton with their indices" )
    try
    {
        GUI::CViewportForm::TToggleVector all;
        all.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::ToggleGrid, "Grid", "", true ) );
        GUI::CViewportForm::TToggle bones( CWorkbenchStageView::ToggleBones, "Skeleton", "" );
        for ( UInt32 i=0; i<(UInt32) CWorkbenchStageView::SKELETONCHOICE_COUNT; ++i )
            bones.choices.push_back( "choice" + CORE::UInt32ToString( i ) );
        bones.choice = (Int32) CWorkbenchStageView::SKELETONCHOICE_BIND;
        all.push_back( bones );
        all.push_back( GUI::CViewportForm::TToggle( CWorkbenchStageView::TogglePhotobooth, "Photobooth", "", false ) );

        CWorkbenchStageView::TToggleSet set;
        set.toggleIds.push_back( CWorkbenchStageView::ToggleBones );
        set.toggleIds.push_back( CWorkbenchStageView::ToggleGrid );
        set.skeletonChoiceCount = (Int32) CWorkbenchStageView::SKELETONCHOICE_JOINTS;
        GUI::CViewportForm::TToggleVector shown;
        CWorkbenchStageView::FilterToggles( all, set, shown );
        ASSERT_TRUE( 2 == shown.size() );
        ASSERT_TRUE( CWorkbenchStageView::ToggleGrid == shown[ 0 ].id && CWorkbenchStageView::ToggleBones == shown[ 1 ].id );
        ASSERT_TRUE( 3 == shown[ 1 ].choices.size() && "choice2" == shown[ 1 ].choices[ 2 ] );
        ASSERT_TRUE( 2 == shown[ 1 ].choice );

        // the empty set is the full tool bar
        CWorkbenchStageView::FilterToggles( all, CWorkbenchStageView::TToggleSet(), shown );
        ASSERT_TRUE( 3 == shown.size() && (size_t) CWorkbenchStageView::SKELETONCHOICE_COUNT == shown[ 1 ].choices.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestReparentAndHiddenWorkspace( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage view: the 3D view starts in the Catalog, goes home parked in a mode without a view and comes back with its draw surface, its tool bar events and its input; the hidden home of the forms takes no input; the cost of a switch is measured" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_reparent" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CWorkbenchStageView& stageView = shell.GetStageView();
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        fixture.Frames( 3 );
        // the window starts in the Catalog: the 3D view is in its preview from the start
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && catalog->IsBuilt() );
        GUI::CWidget* preview = catalog->GetPreviewHost();
        ASSERT_TRUE( stageView.GetHost() == preview && stageView.GetHost() != stageView.GetHomeHost() && stageView.IsStageBound() );
        // a request to show an asset shows it in the viewer of the Catalog; the grid has it in its preview
        ASSERT_TRUE( shell.OpenAsset( "/" + ModesMount() + "/model.gltf" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( CCatalogWorkspace::STATE_VIEWER == catalog->GetState() && stageView.GetHost() == catalog->GetViewerHost() );
        ASSERT_TRUE( catalog->ShowGrid() );
        fixture.Frames( 3 );
        const UInt32 bindsBefore = stageView.GetBindCount();

        // the first entry builds Import and Conversion, which has no 3D view: the view goes home, parked
        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( workspaces.SwitchTo( CImportWorkspace::WorkspaceId ) );
        const UInt64 firstEntryUs = MicrosecondsSince( start );
        fixture.Frames( 3 );
        ASSERT_TRUE( stageView.GetHost() == stageView.GetHomeHost() && stageView.IsParked() );

        // the home of the forms: hidden, its widgets are not effectively visible and take no pointer input
        GUI::CWidget* home = shell.GetFormHome();
        ASSERT_TRUE( GUCEF_NULL != home && !home->IsVisible() );
        GUI::CWidget* scenePage = shell.GetSceneBrowser()->GetRootWidget();
        ASSERT_TRUE( IsBelow( scenePage, home ) && !scenePage->IsEffectivelyVisible() );
        ASSERT_TRUE( IsBelow( shell.GetBrowser()->GetRootWidget(), home ) && !shell.GetBrowser()->GetRootWidget()->IsEffectivelyVisible() );
        const GUI::CRect sceneRect = scenePage->GetRect();
        GUI::CWidget* hit = fixture.context->HitTest( sceneRect.left + sceneRect.width / 2, sceneRect.top + sceneRect.height / 2 );
        ASSERT_TRUE( !IsBelow( hit, home ) );

        // back in the Catalog: the view is in its preview again, with the surface inside it and its texture of that size
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( stageView.GetHost() == preview && IsBelow( stageView.GetViewport()->GetRootWidget(), preview ) && !stageView.IsParked() );
        const GUI::CRect surface = stageView.GetViewport()->GetSurfaceRect();
        const GUI::CRect previewRect = preview->GetRect();
        ASSERT_TRUE( surface.width > 0 && surface.height > 0 );
        ASSERT_TRUE( surface.left >= previewRect.left && surface.Right() <= previewRect.Right() && surface.top >= previewRect.top && surface.Bottom() <= previewRect.Bottom() );
        ASSERT_TRUE( stageView.GetBindCount() >= bindsBefore && stageView.IsStageBound() && stageView.IsDrawing() );
        ASSERT_TRUE( CCatalogWorkspace::PreviewToggleSet == stageView.GetActiveToggleSet() );
        ASSERT_TRUE( stageView.GetViewport()->GetToggles().size() <= 3 && stageView.GetViewport()->GetToggleWidget( CWorkbenchStageView::ToggleDisplay ) != GUCEF_NULL );

        // the tool bar still talks to the shell: Display wireframe on the model
        ASSERT_TRUE( stageView.GetViewport()->SetToggleChoice( CWorkbenchStageView::ToggleDisplay, (Int32) CModelView::DISPLAYMODE_WIREFRAME ) );
        ASSERT_TRUE( CModelView::DISPLAYMODE_WIREFRAME == shell.GetModelView().GetDisplayMode() );
        ASSERT_TRUE( stageView.GetViewport()->SetToggleChoice( CWorkbenchStageView::ToggleDisplay, 0 ) );

        // input on the surface still reaches the camera: a drag orbits
        const Float32 yawBefore = shell.GetController().GetYaw();
        fixture.context->InjectMouseMove( surface.left + surface.width / 2, surface.top + surface.height / 2 );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        fixture.context->InjectMouseMove( surface.left + surface.width / 2 + 40, surface.top + surface.height / 2 );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        fixture.Frames( 1 );
        ASSERT_TRUE( shell.GetController().GetYaw() != yawBefore );
        // what the Catalog borrowed from the home is shown in the Catalog
        ASSERT_TRUE( shell.GetBrowser()->GetRootWidget()->IsEffectivelyVisible() && IsBelow( shell.GetBrowser()->GetRootWidget(), catalog->GetRoot() ) );
        ASSERT_TRUE( IsBelow( shell.GetInspector()->GetRootWidget(), catalog->GetRoot() ) );
        ASSERT_TRUE( shell.GetAssetContext().GetShownPath().HasSubstr( "model.gltf", false ) >= 0 );

        // the view presets move the camera of the stage; the four views preset divides the surface in four views
        ASSERT_TRUE( stageView.IsStageBound() && stageView.IsDrawing() );
        ASSERT_TRUE( shell.ApplyViewPreset( "Front" ) && "Front" == shell.GetViewPresetLabel() );
        const Float32 frontYaw = shell.GetController().GetYaw();
        ASSERT_TRUE( shell.ApplyViewPreset( "Side" ) && "Side" == shell.GetViewPresetLabel() && shell.GetController().GetYaw() != frontYaw );
        ASSERT_TRUE( shell.ApplyViewPreset( "Top" ) && "Top" == shell.GetViewPresetLabel() );
        ASSERT_TRUE( shell.ApplyViewPreset( "Four views" ) && 4 == shell.GetStage().GetViewCount() );
        fixture.Frames( 3 );
        ASSERT_TRUE( stageView.IsStageBound() && stageView.IsDrawing() );
        ASSERT_TRUE( shell.ApplyViewPreset( "Frame" ) && 1 == shell.GetStage().GetViewCount() );
        fixture.Frames( 3 );
        ASSERT_FALSE( shell.ApplyViewPreset( "No such preset" ) );

        // the cost of a switch (the switch itself, and with the frame that lays out and resizes the texture)
        const UInt32 rounds = 10;
        UInt64 switchTotal = 0, switchMax = 0, frameTotal = 0, frameMax = 0;
        for ( UInt32 i=0; i<rounds*2; ++i )
        {
            const CORE::CString target = 0 == i % 2 ? CImportWorkspace::WorkspaceId : CCatalogWorkspace::WorkspaceId;
            start = MT::PrecisionTickCount();
            ASSERT_TRUE( workspaces.SwitchTo( target ) );
            const UInt64 switchUs = MicrosecondsSince( start );
            fixture.Frames( 1 );
            const UInt64 frameUs = MicrosecondsSince( start );
            switchTotal += switchUs;
            frameTotal += frameUs;
            switchMax = switchUs > switchMax ? switchUs : switchMax;
            frameMax = frameUs > frameMax ? frameUs : frameMax;
        }
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "ModeSwitch: first entry of Import and Conversion (build) " << firstEntryUs / 1000 << " ms (manager: " << workspaces.GetLastBuildTimeInMs() <<
                   " ms build); a switch " << switchTotal / ( rounds * 2 ) << " us on average, " << switchMax << " us at most; with the next frame " << frameTotal / ( rounds * 2 ) / 1000 <<
                   " ms on average, " << frameMax / 1000 << " ms at most; the move of the 3D view " << stageView.GetLastMoveTimeInUs() << " us, the resize and bind of the render texture " <<
                   stageView.GetLastBindTimeInUs() << " us (" << GetTestRenderer() << ")" );
        ASSERT_TRUE( switchTotal / ( rounds * 2 ) < 50000 );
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
TestCatalogGridAndViewer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Catalog: a click shows the preview and the handoffs of the kind, the menu of the browser has them, a double click opens the viewer in the Catalog, Esc goes back to the grid, Reveal finds the asset, the Catalog keeps its own camera" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_catalog" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        ASSERT_TRUE( 0 == workspaces.GetIndexOf( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        fixture.Frames( 3 );
        ASSERT_TRUE( CCatalogWorkspace::STATE_GRID == catalog->GetState() );

        // a click on a model: the preview opens it, the handoffs of a model are there, the menu of the browser has them
        const Int32 modelIndex = fixture.SelectInBrowser( "model.gltf" );
        ASSERT_TRUE( modelIndex >= 0 && fixture.WaitWhileBusy() );
        ASSERT_TRUE( shell.GetAssetContext().GetShownPath().HasSubstr( "model.gltf", false ) >= 0 );
        ASSERT_TRUE( CWorkbenchAssetContext::LOADSTATE_LOADED == shell.GetAssetContext().GetLoadState() );
        for ( UInt32 h=0; h<(UInt32) CCatalogWorkspace::HANDOFF_COUNT; ++h )
            ASSERT_TRUE( catalog->IsHandoffShown( static_cast< CCatalogWorkspace::EHandoff >( h ) ) );
        const GUI::TContextMenuItemVector& actions = shell.GetBrowser()->GetItemActions();
        ASSERT_TRUE( HasItemAction( actions, CCatalogWorkspace::ActionPhotobooth ) && HasItemAction( actions, CCatalogWorkspace::ActionAnimator ) &&
                     HasItemAction( actions, CCatalogWorkspace::ActionRigging ) && HasItemAction( actions, CCatalogWorkspace::ActionReveal ) );
        // a file the viewer does not show: no handoffs
        fixture.SelectInBrowser( "notes.txt" );
        fixture.Frames( 1 );
        ASSERT_FALSE( catalog->IsHandoffShown( CCatalogWorkspace::HANDOFF_RIGGING ) );
        ASSERT_FALSE( HasItemAction( shell.GetBrowser()->GetItemActions(), CCatalogWorkspace::ActionRigging ) );
        // the recent assets have the model
        ASSERT_TRUE( !shell.GetAssetContext().GetRecentAssets().empty() && shell.GetAssetContext().GetRecentAssets()[ 0 ].HasSubstr( "model.gltf", false ) >= 0 );

        // a double click: the viewer, in the Catalog
        fixture.SelectInBrowser( "second.gltf" );
        const Int32 secondIndex = fixture.SelectInBrowser( "second.gltf" );
        ASSERT_TRUE( secondIndex >= 0 && shell.GetBrowser()->ActivateItem( (UInt32) secondIndex ) );
        const bool settled = fixture.WaitUntilShown( "second.gltf" );
        if ( !settled )
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "CatalogGrid: busy: opening " << shell.IsOpening() << ", rig " << shell.GetRigEditSession().IsBusy() << ", animation " << ( shell.GetAnimation()->IsBusy() ? 1 : 0 ) );
        ASSERT_TRUE( settled );
        fixture.Frames( 3 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( CCatalogWorkspace::STATE_VIEWER == catalog->GetState() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == catalog->GetViewerHost() && CCatalogWorkspace::ViewerToggleSet == shell.GetStageView().GetActiveToggleSet() );
        ASSERT_TRUE( shell.GetAssetContext().GetShownPath().HasSubstr( "second.gltf", false ) >= 0 );
        ASSERT_TRUE( 0 == catalog->GetLocation().HasSubstr( "viewer:" ) );

        // its own camera: kept for the asset while another mode is shown, framed for an asset it has not seen
        shell.GetController().SetAngles( 1.0f, 0.3f );
        const Float32 catalogYaw = shell.GetController().GetYaw();
        ASSERT_TRUE( workspaces.SwitchTo( CImportWorkspace::WorkspaceId ) );
        shell.GetController().SetAngles( -1.0f, 0.1f );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( catalogYaw == shell.GetController().GetYaw() );
        ASSERT_TRUE( CCatalogWorkspace::STATE_VIEWER == catalog->GetState() );

        // Esc: the grid again, the browser where it was
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_ESCAPE, 0 ) );
        fixture.Frames( 1 );
        ASSERT_TRUE( CCatalogWorkspace::STATE_GRID == catalog->GetState() && shell.GetStageView().GetHost() == catalog->GetPreviewHost() );
        ASSERT_TRUE( CAssetMounter::NormalizePath( shell.GetBrowser()->GetCurrentDirectory() ) == ModesMount() );
        // Esc in the grid is not taken by the Catalog
        ASSERT_FALSE( catalog->HandleAction( CCatalogWorkspace::ActionGrid ) );

        // Reveal: from another folder back to the asset, selected
        ASSERT_TRUE( shell.GetBrowser()->NavigateTo( CWorkbenchShell::VfsRootName, "/" + CAssetMounter::LocalStoreRoot ) );
        ASSERT_TRUE( catalog->HandleAction( CCatalogWorkspace::ActionReveal ) );
        ASSERT_TRUE( CAssetMounter::NormalizePath( shell.GetBrowser()->GetCurrentDirectory() ) == ModesMount() );
        const CORE::CString::StringVector selected = shell.GetBrowser()->GetSelectedPaths();
        ASSERT_TRUE( 1 == selected.size() && selected[ 0 ].HasSubstr( "second.gltf", false ) >= 0 );

        // the console: the state, the viewer of a path
        ASSERT_TRUE( catalog->ShowViewer( ModesMount() + "/model.gltf" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( CCatalogWorkspace::STATE_VIEWER == catalog->GetState() && shell.GetAssetContext().GetShownPath().HasSubstr( "model.gltf", false ) >= 0 );
        ASSERT_FALSE( catalog->ShowViewer( ModesMount() + "/notes.txt" ) );

        // the manager keeps the Catalog as the active workspace in the settings, and its state
        CORE::CDataNode section( "Workspaces" );
        ASSERT_TRUE( workspaces.Save( section ) );
        GUI::CWorkspaceManager loaded;
        ASSERT_TRUE( loaded.Load( section ) && CCatalogWorkspace::WorkspaceId == loaded.GetLoadedActiveId() );

        // a veto of the asset context keeps what is shown
        CContextObserver observer( shell.GetAssetContext() );
        observer.veto = true;
        const CORE::CString before = shell.GetAssetContext().GetShownPath();
        shell.OpenAssetInteractive( ModesMount() + "/second.gltf" );
        fixture.WaitWhileBusy();
        ASSERT_TRUE( before == shell.GetAssetContext().GetShownPath() && 1 == observer.changing );
        observer.veto = false;
        ASSERT_TRUE( catalog->ShowGrid() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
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
TestCatalogHandoffs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Catalog: Open in Photobooth goes to the Photobooth mode, Rigging to the Rigging mode (which starts the joint edit of the rest pose), Animator to the Animator mode; a handoff that does not apply says why" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_handoffs" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        CORE::CString problem;

        // nothing to hand over yet; a text file has no handoff
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( catalog->Handoff( CCatalogWorkspace::HANDOFF_RIGGING, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        fixture.SelectInBrowser( "notes.txt" );
        problem.Clear();
        ASSERT_FALSE( catalog->Handoff( CCatalogWorkspace::HANDOFF_PHOTOBOOTH, problem ) );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() );

        // Photobooth: the selected model is opened and shown in the Photobooth mode; off goes back to the Catalog
        fixture.SelectInBrowser( "model.gltf" );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( catalog->HandleAction( CCatalogWorkspace::ActionPhotobooth ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CPhotoboothWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( GUCEF_NULL != shell.GetPhotobooth() && shell.GetPhotobooth()->IsOn() );

        // the engine of the photo: that of the window, or another target that can draw captures; a target that is not loaded stays visible
        CPhotoboothForm& boothForm = *shell.GetPhotobooth()->GetForm();
        boothForm.SetSectionExpanded( CPhotoboothForm::SECTION_OUTPUT, true );
        CORE::CString::StringVector otherTargets;
        GetRegisteredTestTargets( otherTargets );
        GUI::CWidget* engine = boothForm.GetWidget( "CookTarget" );
        ASSERT_TRUE( GUCEF_NULL != engine && 0 == engine->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );
        for ( size_t t=0; t<otherTargets.size(); ++t )
        {
            CORE::CString reason;
            if ( otherTargets[ t ] == GetTestTarget() || !CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( otherTargets[ t ] )->CheckUsable( STAGEUSE_CAPTURES, reason ) )
                continue;
            ASSERT_TRUE( engine->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "1" ) );
            fixture.Frames( 1 );
            ASSERT_TRUE( otherTargets[ t ] == boothForm.GetSettings().cookTarget && otherTargets[ t ] == shell.GetPreferences().photobooth.cookTarget );
            ASSERT_TRUE( engine->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "0" ) );
            fixture.Frames( 1 );
            ASSERT_TRUE( boothForm.GetSettings().cookTarget.IsNULLOrEmpty() );
            break;
        }
        CPhotoboothSettings missingEngine = boothForm.GetSettings();
        missingEngine.cookTarget = "nosuchtarget";
        boothForm.SetSettings( missingEngine );
        ASSERT_TRUE( engine->GetProperty( GUI::EWidgetProperty_Items ).HasSubstr( "nosuchtarget" ) >= 0 && engine->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) > 0 );
        missingEngine.cookTarget.Clear();
        boothForm.SetSettings( missingEngine );
        ASSERT_TRUE( 0 == engine->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );
        ASSERT_TRUE( shell.GetAssetContext().GetShownPath().HasSubstr( "model.gltf", false ) >= 0 );
        ASSERT_TRUE( shell.GetStageView().GetHost() == shell.GetPhotoboothWorkspace()->GetViewHost() );
        ASSERT_TRUE( shell.GetPhotobooth()->SetOn( false ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && !shell.GetPhotobooth()->IsOn() );

        // Animator: the Animator mode with the model in its view
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( catalog->Handoff( CCatalogWorkspace::HANDOFF_ANIMATOR, problem ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && shell.GetAnimatorWorkspace()->IsActive() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == shell.GetAnimatorWorkspace()->GetViewHost() );

        // Rigging: the Rigging mode, joint edit of the rest pose on the model (Bind)
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( catalog->Handoff( CCatalogWorkspace::HANDOFF_RIGGING, problem ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() && shell.GetRiggingWorkspace()->IsActive() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == shell.GetRiggingWorkspace()->GetViewHost() );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "CatalogHandoffs: rigging: " << problem << "; session active " << shell.GetRigEditSession().IsActive() << ", problem " << shell.GetRigEditSession().GetProblem() << ", shown " << shell.GetAssetContext().GetShownPath() );
        // joint edit of the rest pose was started on the model: the test glTF has no importer of the converter, so the session says why it cannot edit it
        ASSERT_TRUE( ( shell.GetRigEditSession().IsActive() && CRigEditSession::MODE_BIND == shell.GetRigEditSession().GetMode() ) || !shell.GetRigEditSession().GetProblem().IsNULLOrEmpty() );
        if ( shell.GetRigEditSession().IsActive() )
            ASSERT_TRUE( shell.StopJointEdit( false ) );
        fixture.Frames( 2 );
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

namespace {

/** Photos of the Photobooth tests: small, into a folder of the test */
void
PreparePhotos( CWorkbenchShell& shell, const CORE::CString& name )
{
    CPhotoboothSettings& settings = shell.GetPreferences().photobooth;
    settings.outputFolder = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( name + "_photos" ) );
    settings.width = 96;
    settings.height = 64;
    settings.supersample = 1;
}

/** Frames until no photo is taken and Take all is done; false after about twenty seconds */
bool
WaitForPhotos( CModesFixture& fixture, CPhotoboothWorkspace& photobooth )
{
    CPhotoboothJob* job = fixture.shell->GetPhotobooth()->GetJob();
    for ( UInt32 i=0; i<4000 && ( job->IsBusy() || photobooth.IsTakingAll() || fixture.shell->IsBusy() ); ++i )
    {
        fixture.Frames( 1 );
        MT::ThreadDelay( 5 );
    }
    fixture.Frames( 1 );
    return !job->IsBusy() && !photobooth.IsTakingAll();
}

bool
IsInside( const GUI::CWidget* widget, const GUI::CWidget* container )
{
    if ( GUCEF_NULL == widget || GUCEF_NULL == container )
        return false;
    const GUI::CRect inner = widget->GetRect();
    const GUI::CRect outer = container->GetRect();
    return !inner.IsEmpty() && inner.left >= outer.left && inner.top >= outer.top && inner.left + inner.width <= outer.left + outer.width &&
           inner.top + inner.height <= outer.top + outer.height;
}

}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the mode holds the photobooth: Ctrl+P from the Catalog, F12 and Ctrl+F12 enter it, Ctrl+F12 goes back to the mode before; the view and the panel are borrowed and given back; Take picture stays in view; the framing is kept per asset and in the settings" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_photobooth" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        PreparePhotos( shell, "modes_photobooth" );
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        CPhotoboothWorkspace* photobooth = shell.GetPhotoboothWorkspace();
        CPhotoboothMode* booth = shell.GetPhotobooth();
        ASSERT_TRUE( GUCEF_NULL != photobooth && GUCEF_NULL != booth );
        if ( GUCEF_NULL == photobooth || GUCEF_NULL == booth )
            return;
        ASSERT_TRUE( workspaces.GetIndexOf( CPhotoboothWorkspace::WorkspaceId ) > workspaces.GetIndexOf( CCatalogWorkspace::WorkspaceId ) );

        // Ctrl+P on a model of the Catalog: the mode, the photobooth on, the view in the centre, the panel at the right
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( fixture.SelectInBrowser( "model.gltf" ) >= 0 && fixture.WaitWhileBusy() );
        const CORE::CString model = shell.GetAssetContext().GetShownPath();
        ASSERT_TRUE( model.HasSubstr( "model.gltf", false ) >= 0 );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_P, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CPhotoboothWorkspace::WorkspaceId == workspaces.GetActiveId() && booth->IsOn() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == photobooth->GetViewHost() );
        ASSERT_TRUE( CPhotoboothWorkspace::ToggleSet == shell.GetStageView().GetActiveToggleSet() );
        ASSERT_TRUE( IsBelow( booth->GetForm()->GetRootWidget(), photobooth->GetRightPanel() ) && booth->GetForm()->GetRootWidget()->IsEffectivelyVisible() );
        ASSERT_FALSE( photobooth->GetEmptyState()->IsVisible() );
        ASSERT_TRUE( photobooth->GetQueuePanel()->IsFolded() );

        // Take picture and the output folder are docked at the bottom of the panel, in view at every size
        const UInt32 sizes[ 3 ][ 2 ] = { { 1280, 720 }, { 1600, 900 }, { 3440, 1440 } };
        for ( UInt32 s=0; s<3; ++s )
        {
            fixture.context->SetLogicalResolution( sizes[ s ][ 0 ], sizes[ s ][ 1 ] );
            fixture.Frames( 3 );
            ASSERT_TRUE( IsInside( booth->GetForm()->GetWidget( "Take" ), photobooth->GetRightPanel() ) );
            ASSERT_TRUE( IsInside( booth->GetForm()->GetWidget( "OpenFolder" ), photobooth->GetRightPanel() ) );
            ASSERT_TRUE( booth->GetForm()->GetWidget( "OpenFolder" )->GetRect().top == booth->GetForm()->GetWidget( "FolderLabel" )->GetRect().top );
        }
        fixture.context->SetLogicalResolution( 0, 0 );
        fixture.Frames( 2 );

        // a picture: a shot of the asset, the strip opens, the framing is kept with it
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        ASSERT_TRUE( WaitForPhotos( fixture, *photobooth ) );
        ASSERT_TRUE( booth->GetJob()->GetLastResult().success );
        ASSERT_TRUE( 1 == photobooth->GetShots().size() && 1 == photobooth->GetShownShotCount() );
        ASSERT_TRUE( !photobooth->GetShots()[ 0 ].thumbnail.IsNULL() && 96 == photobooth->GetShots()[ 0 ].width );
        ASSERT_TRUE( photobooth->HasFraming( model ) );

        // Ctrl+F12: back to the Catalog with the view and the panel given back
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && !booth->IsOn() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == catalog->GetPreviewHost() );
        ASSERT_FALSE( IsBelow( booth->GetForm()->GetRootWidget(), photobooth->GetRightPanel() ) );
        ASSERT_TRUE( 0.0f == shell.GetStage().GetViewFrameAspect() );

        // F12 outside: the mode, no picture
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CPhotoboothWorkspace::WorkspaceId == workspaces.GetActiveId() && booth->IsOn() && !booth->GetJob()->IsBusy() );
        ASSERT_TRUE( 1 == photobooth->GetShots().size() );

        // the framing is the mode's, per asset: another asset and back brings it back
        shell.GetController().SetAngles( 0.7f, 0.25f );
        const Float32 framedYaw = shell.GetController().GetYaw();
        ASSERT_TRUE( shell.OpenAssetInteractive( ModesMount() + "/second.gltf" ) && fixture.WaitUntilShown( "second.gltf" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == photobooth->GetShownShotCount() && 1 == photobooth->GetShots().size() );
        shell.GetController().SetAngles( -0.4f, 0.1f );
        ASSERT_TRUE( shell.OpenAssetInteractive( model ) && fixture.WaitUntilShown( "model.gltf" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( fabsf( shell.GetController().GetYaw() - framedYaw ) < 0.001f );
        ASSERT_TRUE( 1 == photobooth->GetShownShotCount() );

        // the framings go into the settings and come back
        CORE::CDataNode state( "State" );
        ASSERT_TRUE( photobooth->SaveState( state ) );
        CPhotoboothWorkspace loaded( shell );
        ASSERT_TRUE( loaded.LoadState( state ) && loaded.HasFraming( model ) && loaded.HasFraming( ModesMount() + "/second.gltf" ) );

        // the toolbar toggle of the photobooth goes back too
        ASSERT_TRUE( shell.GetViewport()->SetToggleChecked( "photobooth", false ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && !booth->IsOn() );
        ASSERT_TRUE( workspaces.SwitchTo( CPhotoboothWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( booth->IsOn() && !photobooth->GetEmptyState()->IsVisible() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( booth->IsOn() );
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
TestPhotoboothQueue( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a multi-selection of the Catalog is the queue: Prev and Next, Page Up and Page Down, Take all writes a picture of every asset with progress, the console works the queue" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_photoqueue" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        PreparePhotos( shell, "modes_photoqueue" );
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        CPhotoboothWorkspace* photobooth = shell.GetPhotoboothWorkspace();

        // three selected, two of them models: the queue of two, the first opened
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( shell.GetBrowser()->NavigateTo( CWorkbenchShell::VfsRootName, "/" + ModesMount() ) );
        CORE::CString::StringVector names;
        names.push_back( "model.gltf" );
        names.push_back( "second.gltf" );
        names.push_back( "notes.txt" );
        shell.GetBrowser()->SelectNames( names );
        fixture.Frames( 2 );
        ASSERT_TRUE( 2 == catalog->GetSelectedPhotoPaths().size() );
        ASSERT_TRUE( HasItemAction( shell.GetBrowser()->GetItemActions(), CCatalogWorkspace::ActionPhotobooth ) );
        CORE::CString problem;
        ASSERT_TRUE( catalog->Handoff( CCatalogWorkspace::HANDOFF_PHOTOBOOTH, problem ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( CPhotoboothWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( 2 == photobooth->GetQueue().size() && 0 == photobooth->GetQueueIndex() );
        ASSERT_TRUE( !photobooth->GetQueuePanel()->IsFolded() && "2" == photobooth->GetBadge() );

        // Next and Prev, also by the keys
        ASSERT_TRUE( photobooth->Next() && fixture.WaitUntilShown( "second.gltf" ) && 1 == photobooth->GetQueueIndex() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_PGUP, 0 ) && fixture.WaitUntilShown( "model.gltf" ) && 0 == photobooth->GetQueueIndex() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_PGDOWN, 0 ) && fixture.WaitUntilShown( "second.gltf" ) );

        // Take all: one picture per asset, in turn, with an operation of the activity service
        ASSERT_TRUE( photobooth->TakeAll() );
        ASSERT_TRUE( photobooth->IsTakingAll() && shell.GetActivityService().GetActiveCount() > 0 );
        ASSERT_TRUE( WaitForPhotos( fixture, *photobooth ) );
        ASSERT_TRUE( 2 == photobooth->GetTakeAllWritten() && 0 == photobooth->GetTakeAllFailed() );
        ASSERT_TRUE( 2 == photobooth->GetShots().size() );
        ASSERT_TRUE( photobooth->GetShots()[ 0 ].assetPath != photobooth->GetShots()[ 1 ].assetPath );
        for ( UInt32 i=0; i<2; ++i )
            ASSERT_TRUE( CORE::FileExists( photobooth->GetShots()[ i ].filePath ) );

        // a Take all that is cancelled stops
        ASSERT_TRUE( photobooth->TakeAll() );
        photobooth->CancelTakeAll();
        ASSERT_FALSE( photobooth->IsTakingAll() );
        WaitForPhotos( fixture, *photobooth );

        // the console: the list, next, a queue of paths, clear
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( commands.Run( "photo queue" ) );
        ASSERT_TRUE( GUCEF_NULL != output && output->GetTextAsString().HasSubstr( "Queue: 2 assets" ) >= 0 );
        ASSERT_TRUE( commands.Run( "photo queue next" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( commands.Run( "photo queue set " + ModesMount() + "/second.gltf; " + ModesMount() + "/notes.txt" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( 1 == photobooth->GetQueue().size() && photobooth->GetQueuePanel()->IsFolded() );
        ASSERT_TRUE( commands.Run( "photo queue clear" ) && photobooth->GetQueue().empty() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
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
TestImportMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Import: Ctrl+2 shows Import and Conversion with the sources at the left, the page of the sources without its own list in Browse, the jobs, the reports and the bulk forms as pages, the details with Convert and the Reprocess split button; the console works it; leaving gives every form back" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_import" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString storeDir = fixture.dir + "_store";
        CORE::CreateDirs( storeDir );
        CAssetSourcesSettings settings;
        settings.primaryStore.locations[ 0 ].vfsRoot = "avmodes/import";
        settings.primaryStore.locations[ 0 ].fileSystemPath = storeDir;
        settings.primaryStore.database.database = "avmodes/import/catalogue";
        ASSERT_TRUE( shell.InitializeSources( settings ) && GUCEF_NULL != shell.GetSources() );
        if ( GUCEF_NULL == shell.GetSources() )
            return;
        CAssetSourcesPane* pane = shell.GetSources();
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CImportWorkspace* import = shell.GetImportWorkspace();
        ASSERT_TRUE( GUCEF_NULL != import );
        if ( GUCEF_NULL == import )
            return;

        // the order of the modes: Catalog, Import, Photobooth (Ctrl+1, Ctrl+2, Ctrl+3)
        ASSERT_TRUE( 0 == workspaces.GetIndexOf( CCatalogWorkspace::WorkspaceId ) && 1 == workspaces.GetIndexOf( CImportWorkspace::WorkspaceId ) &&
                     2 == workspaces.GetIndexOf( CPhotoboothWorkspace::WorkspaceId ) );
        GUI::CWidget* paneHome = pane->GetHost()->GetParentWidget();
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_2, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CImportWorkspace::WorkspaceId == workspaces.GetActiveId() && import->IsActive() );

        // the forms of the shell in the mode
        ASSERT_TRUE( IsBelow( pane->GetHost(), import->GetPageHost( CImportWorkspace::PAGE_BROWSE ) ) && !pane->IsStoreListShown() );
        ASSERT_TRUE( IsBelow( shell.GetInspector()->GetRootWidget(), import->GetDetailsPanel() ) );
        ASSERT_TRUE( GUCEF_NULL != shell.GetJobsForm() && IsBelow( shell.GetJobsForm()->GetRootWidget(), import->GetPageHost( CImportWorkspace::PAGE_JOBS ) ) );
        ASSERT_TRUE( "false" == shell.GetJobsForm()->GetRootWidget()->GetProperty( GUI::EWidgetProperty_TitleVisible ) );
        ASSERT_TRUE( IsBelow( shell.GetBulkConversionForm()->GetRootWidget(), import->GetPageHost( CImportWorkspace::PAGE_BULK ) ) );
        ASSERT_TRUE( IsBelow( shell.GetLibrarySyncForm()->GetRootWidget(), import->GetPageHost( CImportWorkspace::PAGE_BULK ) ) );
        ASSERT_TRUE( IsBelow( shell.GetJobsForm()->GetReportForm()->GetRootWidget(), import->GetPageHost( CImportWorkspace::PAGE_REPORTS ) ) );

        // the sources: the primary store is a line; choosing it shows Browse
        ASSERT_TRUE( !import->GetSourceLines().empty() );
        ASSERT_TRUE( import->SelectSource( CAssetSourcesPane::PrimaryStoreId ) );
        ASSERT_TRUE( CImportWorkspace::PAGE_BROWSE == import->GetPage() && "browse:primary" == import->GetLocation() );

        // the pages, also by the console
        ASSERT_TRUE( import->ShowPage( CImportWorkspace::PAGE_JOBS ) && shell.GetJobsForm()->GetRootWidget()->IsEffectivelyVisible() );
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( commands.Run( "import reports" ) && CImportWorkspace::PAGE_REPORTS == import->GetPage() );
        ASSERT_TRUE( commands.Run( "import bulk" ) && CImportWorkspace::PAGE_BULK == import->GetPage() );
        ASSERT_TRUE( shell.GetBulkConversionForm()->GetRootWidget()->IsEffectivelyVisible() );
        ASSERT_TRUE( commands.Run( "import" ) && GUCEF_NULL != output && output->GetTextAsString().HasSubstr( "Import and Conversion: shown" ) >= 0 );
        ASSERT_TRUE( commands.Run( "import source primary" ) && CImportWorkspace::PAGE_BROWSE == import->GetPage() );

        // the actions of the details need a pack; the menu of Reprocess has every reprocess step and redo
        CORE::CString problem;
        ASSERT_FALSE( import->ConvertSelected( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        GUI::TContextMenuItemVector items;
        CImportWorkspace::GetReprocessItems( items );
        ASSERT_TRUE( items.size() == (size_t) CWorkbenchReprocessActions::REPROCESS_COUNT + 1 + (size_t) CWorkbenchRedoActions::REDO_COUNT );
        for ( size_t i=0; i<items.size(); ++i )
        {
            CWorkbenchReprocessActions::EReprocessAction reprocess;
            CWorkbenchRedoActions::ERedoAction redo;
            ASSERT_TRUE( items[ i ].separator || CWorkbenchReprocessActions::ParseActionId( items[ i ].id, reprocess ) || CWorkbenchRedoActions::ParseActionId( items[ i ].id, redo ) );
        }
        ASSERT_TRUE( import->GetReprocessButton()->IsEffectivelyVisible() && import->GetReprocessMenuButton()->IsEffectivelyVisible() );

        // a folder added to the primary store is a job of the queue of the primary store
        ASSERT_TRUE( pane->AddDiskPack( fixture.dir ) );
        bool queued = false;
        for ( UInt32 i=0; i<400 && !queued; ++i )
        {
            fixture.Frames( 1 );
            import->Update();
            queued = !import->GetQueueLines().empty();
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( queued );
        fixture.WaitWhileBusy();

        // leaving gives everything back as it was
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( pane->GetHost()->GetParentWidget() == paneHome && pane->IsStoreListShown() );
        ASSERT_FALSE( shell.GetJobsForm()->IsOpen() );
        ASSERT_FALSE( IsBelow( shell.GetJobsForm()->GetRootWidget(), import->GetPageHost( CImportWorkspace::PAGE_JOBS ) ) );
        ASSERT_FALSE( "false" == shell.GetJobsForm()->GetRootWidget()->GetProperty( GUI::EWidgetProperty_TitleVisible ) );
        ASSERT_TRUE( shell.ShowJobs() && shell.GetJobsForm()->GetRootWidget()->IsEffectivelyVisible() );
        shell.GetJobsForm()->Close();
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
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
TestRiggingMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Rigging: the Rigging mode holds the bone tree, the 3D view with its own tool bar and status line, and the tabs Joint (the inspector), Tool (the chain options docked), Weights (the brush panel and the legend docked) and Mapping (the rig mapping, roles grouped by profile); the document keys are the mode's; the console works it; leaving gives every form back" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_rigging" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CRiggingWorkspace* rigging = shell.GetRiggingWorkspace();
        ASSERT_TRUE( GUCEF_NULL != rigging );
        if ( GUCEF_NULL == rigging )
            return;

        // the order of the modes: Catalog, Import, Photobooth, Animator, Rigging (Ctrl+5), and no other
        ASSERT_TRUE( 4 == workspaces.GetIndexOf( CRiggingWorkspace::WorkspaceId ) && 6 == workspaces.GetCount() );

        // where the forms of the shell are at home
        GUI::CWidget* treeHome = shell.GetSceneBrowser()->GetRootWidget()->GetParentWidget()->GetParentWidget();
        GUI::CWidget* chainHome = shell.GetChainFormHost()->GetParentWidget();
        GUI::CWidget* mappingHome = shell.GetAnimation()->GetMappingHost()->GetParentWidget();

        // without an asset: the empty state over the view
        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( rigging->IsActive() && rigging->GetEmptyState()->IsVisible() && !rigging->GetViewHost()->IsVisible() );
        ASSERT_TRUE( "Rig" == rigging->GetMenuTitle() );

        // a model: the forms of the shell are in the mode
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( shell.OpenAsset( "/" + ModesMount() + "/model.gltf" ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.WaitWhileBusy();
        fixture.Frames( 3 );
        ASSERT_TRUE( !rigging->GetEmptyState()->IsVisible() && rigging->GetViewHost()->IsVisible() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == rigging->GetViewHost() && CRiggingWorkspace::ToggleSet == shell.GetStageView().GetActiveToggleSet() );
        ASSERT_TRUE( IsBelow( shell.GetSceneBrowser()->GetRootWidget(), rigging->GetBonesPanel() ) && CWorkbenchShell::SkeletonRootName == shell.GetSceneBrowser()->GetCurrentRootName() );
        ASSERT_TRUE( !rigging->GetNoSkeletonState()->IsVisible() );
        ASSERT_TRUE( IsBelow( shell.GetInspector()->GetRootWidget(), rigging->GetTabHost( CRiggingWorkspace::TAB_JOINT ) ) );
        ASSERT_TRUE( IsBelow( shell.GetChainFormHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_TOOL ) ) );
        ASSERT_TRUE( IsBelow( shell.GetWeightPaint()->GetPanelHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_WEIGHTS ) ) );
        ASSERT_TRUE( IsBelow( shell.GetWeightPaint()->GetLegendHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_WEIGHTS ) ) );
        ASSERT_TRUE( IsBelow( shell.GetAnimation()->GetMappingHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_MAPPING ) ) );
        ASSERT_TRUE( rigging->GetToolbar()->IsEffectivelyVisible() && rigging->GetEditModeControl()->IsEffectivelyVisible() );
        ASSERT_TRUE( GUCEF_NULL != rigging->GetToolbarButton( CRiggingWorkspace::ActionAddChain ) && GUCEF_NULL != rigging->GetToolbarButton( CWorkbenchShell::ActionDocumentUndo ) );
        ASSERT_FALSE( rigging->GetStatusText().IsNULLOrEmpty() );
        ASSERT_TRUE( rigging->GetStatusLine()->GetProperty( GUI::EWidgetProperty_Text ).HasSubstr( rigging->GetStatusText() ) >= 0 );
        // this application has no importer of the converter for the test glTF: the joint edit says why it cannot start
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RiggingMode: status: " << rigging->GetStatusText() << "; session active " << shell.GetRigEditSession().IsActive() );

        // the tabs; Mapping fills its page with the mapping, the roles grouped by profile
        ASSERT_TRUE( rigging->ShowTab( CRiggingWorkspace::TAB_MAPPING ) && "mapping" == rigging->GetLocation() );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.GetAnimation()->IsMappingFormShown() && shell.GetAnimation()->GetMappingHost()->IsEffectivelyVisible() );
        CORE::CString::StringVector rows;
        shell.GetAnimation()->GetMappingForm()->GetRows( rows );
        for ( size_t r=0; r<rows.size(); ++r )
            ASSERT_TRUE( rows[ r ].HasChar( '.' ) > 0 );
        ASSERT_TRUE( rigging->RestoreLocation( "tool" ) && CRiggingWorkspace::TAB_TOOL == rigging->GetTab() );
        ASSERT_FALSE( rigging->RestoreLocation( "nonsense" ) );

        // the console: a tab and a tool of the mode, from another mode too
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        ASSERT_TRUE( commands.Run( "rig tab weights" ) && CRiggingWorkspace::TAB_WEIGHTS == rigging->GetTab() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( commands.Run( "rig tab joint" ) && CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() && CRiggingWorkspace::TAB_JOINT == rigging->GetTab() );
        ASSERT_TRUE( commands.Run( "rig tool select" ) && CRiggingWorkspace::TOOL_SELECT == rigging->GetActiveTool() );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        commands.Run( "rig tab nonsense" );
        ASSERT_TRUE( GUCEF_NULL != output && output->GetTextAsString().HasSubstr( "rig tab <joint" ) >= 0 );

        // the document keys belong to the mode: in the Catalog Ctrl+Z is nobody's
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL ) );

        // leaving gave everything back
        ASSERT_TRUE( shell.GetSceneBrowser()->GetRootWidget()->GetParentWidget()->GetParentWidget() == treeHome );
        ASSERT_TRUE( shell.GetChainFormHost()->GetParentWidget() == chainHome && shell.GetAnimation()->GetMappingHost()->GetParentWidget() == mappingHome );
        ASSERT_FALSE( IsBelow( shell.GetInspector()->GetRootWidget(), rigging->GetTabHost( CRiggingWorkspace::TAB_JOINT ) ) );
        ASSERT_TRUE( shell.GetStageView().GetHost() != rigging->GetViewHost() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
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
TestAnimatorMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animator: the Animator mode holds the clips of the model and the library, the 3D view with its own tool bar, the time line docked below it (no clip list, the track filter, rows that fill the height) and the tabs Clip, Graph and Rig; "
                           "a click plays a source; authoring keys, undoes and saves with the keys of the mode; letter keys are not taken from a text field; the Rig tab links to Rigging; leaving gives every form and the options of the time line back" )
    SkipWithoutWorkspace( CAnimatorWorkspace::WorkspaceId );
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_animator" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CAnimatorWorkspace* animator = shell.GetAnimatorWorkspace();
        CWorkbenchAnimation* animation = shell.GetAnimation();
        GUI::CTimelineForm* timeline = shell.GetTimeline();
        ASSERT_TRUE( GUCEF_NULL != animator && GUCEF_NULL != animation && GUCEF_NULL != timeline );
        if ( GUCEF_NULL == animator || GUCEF_NULL == animation || GUCEF_NULL == timeline )
            return;

        // the order of the modes: Animator is Ctrl+4, before Rigging
        ASSERT_TRUE( 3 == workspaces.GetIndexOf( CAnimatorWorkspace::WorkspaceId ) && 4 == workspaces.GetIndexOf( CRiggingWorkspace::WorkspaceId ) );
        ASSERT_TRUE( "Clip" == animator->GetMenuTitle() );

        // where the forms of the shell are at home
        GUI::CWidget* timelineHome = timeline->GetRootWidget()->GetParentWidget();
        GUI::CWidget* libraryHome = animation->GetLibraryHost()->GetParentWidget();
        GUI::CWidget* authoringHome = animation->GetAuthoringHost()->GetParentWidget();
        GUI::CWidget* panelHome = animation->GetPanelHost()->GetParentWidget();
        ASSERT_TRUE( timeline->IsClipListShown() );

        // without an asset (Ctrl+4): the empty state over the view
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_4, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && animator->IsActive() );
        ASSERT_TRUE( animator->GetEmptyState()->IsVisible() && !animator->GetViewHost()->IsVisible() );

        // a model: the forms of the shell are docked in the mode, nothing over the 3D view
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( shell.OpenAsset( "/" + ModesMount() + "/model.gltf" ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_4, INPUT::KEYMOD_CTRL ) );
        fixture.WaitWhileBusy();
        fixture.Frames( 3 );
        ASSERT_TRUE( !animator->GetEmptyState()->IsVisible() && animator->GetViewHost()->IsVisible() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == animator->GetViewHost() && CAnimatorWorkspace::ToggleSet == shell.GetStageView().GetActiveToggleSet() );
        ASSERT_TRUE( IsBelow( timeline->GetRootWidget(), animator->GetTimelineHost() ) );
        ASSERT_TRUE( !timeline->IsClipListShown() && timeline->IsTrackFilterShown() && 0 == timeline->GetMaxShownTrackRows() );
        ASSERT_TRUE( IsBelow( animation->GetLibraryHost(), animator->GetLibraryHost() ) && animation->GetLibraryHost()->IsEffectivelyVisible() );
        ASSERT_TRUE( IsBelow( animation->GetAuthoringHost(), animator->GetTabHost( CAnimatorWorkspace::TAB_CLIP ) ) );
        ASSERT_TRUE( IsBelow( animation->GetPanelHost(), animator->GetTabHost( CAnimatorWorkspace::TAB_GRAPH ) ) );
        ASSERT_TRUE( animation->IsDocked( animation->GetLibraryHost() ) && !animation->IsDocked( animation->GetMappingHost() ) );
        ASSERT_TRUE( GUCEF_NULL != animator->GetToolbarButton( CAnimatorWorkspace::ActionKey ) && GUCEF_NULL != animator->GetToolbarButton( CWorkbenchShell::ActionDocumentSave ) );
        ASSERT_TRUE( animator->GetToolbar()->IsEffectivelyVisible() );
        // docked, the library has no Close and the animation panel no buttons that open forms over the view
        ASSERT_TRUE( !animation->GetLibraryForm()->GetWidget( "Close" )->IsVisible() && animation->GetLibraryForm()->GetWidget( "Rescan" )->IsVisible() );
        ASSERT_TRUE( !animation->GetPanel()->GetWidget( "MapRig" )->IsVisible() && !animation->GetPanel()->GetWidget( "Library" )->IsVisible() );

        // the Clips panel lists the sources of the model; a click plays one (a graph shows the tab Graph)
        const CModelAnimator& modelAnimator = shell.GetModelView().GetAnimator();
        ASSERT_TRUE( modelAnimator.IsAttached() && !modelAnimator.GetSources().empty() );
        GUI::CListbox* sources = GUI::CWidget::As< GUI::CListbox >( animator->GetSourcesList() );
        ASSERT_TRUE( GUCEF_NULL != sources && sources->GetItems().size() == modelAnimator.GetSources().size() );
        const Int32 wave = modelAnimator.FindSource( "Wave" );
        ASSERT_TRUE( wave >= 0 && sources->GetItems()[ wave ].HasSubstr( "Wave" ) == 0 );
        ASSERT_TRUE( animator->PlaySource( wave ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( wave == modelAnimator.GetSelected() && wave == sources->GetSelectedIndex() && wave == timeline->GetSelectedClip() );
        ASSERT_TRUE( animation->GetPanelHost()->IsVisible() );
        // nothing is authored: the time line keeps the room of its transport, the 3D view gets the rest
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AnimatorMode: time line " << animator->GetTimelineHost()->GetRect().height << " px, it asks for " << timeline->GetPreferredHeight() );
        ASSERT_TRUE( animator->GetTimelineHost()->GetRect().height <= (Int32) timeline->GetPreferredHeight() + 2 );

        // the Rig tab: the summary of the mapping, nothing to edit
        ASSERT_TRUE( animator->ShowTab( CAnimatorWorkspace::TAB_RIG ) && "rig" == animator->GetLocation() );
        fixture.Frames( 2 );
        ASSERT_TRUE( animator->GetRigSummary().HasSubstr( "Mapping" ) == 0 );
        ASSERT_TRUE( animator->RestoreLocation( "clip" ) && CAnimatorWorkspace::TAB_CLIP == animator->GetTab() );
        ASSERT_FALSE( animator->RestoreLocation( "nonsense" ) );

        // authoring: a new clip (Ctrl+N), Shift+K keys every bone, the key tracks show; the mode is marked
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_N, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( animation->GetAuthoring().IsOpen() && animation->GetAuthoringHost()->IsEffectivelyVisible() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_K, INPUT::KEYMOD_SHIFT ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( animation->IsClipModified() && "*" == animator->GetBadge() );
        ASSERT_TRUE( !timeline->GetKeyTracks().empty() && timeline->AreKeyTracksShown() );
        // the key tracks get their room below the view
        ASSERT_TRUE( animator->GetTimelineHost()->GetRect().height > 150 );

        // a text field with the focus keeps the letter keys: K types, it keys nothing
        GUI::CWidget* nameField = animation->GetAuthoringForm()->GetWidget( "ClipName" );
        ASSERT_TRUE( GUCEF_NULL != nameField && fixture.context->SetFocus( nameField ) );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_K, 0 ) );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_SPACE, 0 ) );
        fixture.context->SetFocus( GUCEF_NULL );

        // the document keys are the clip's: undo, redo, save into the library
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_Y, INPUT::KEYMOD_CTRL ) );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL ) );
        for ( UInt32 i=0; i<400 && animation->IsBusy(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        fixture.Frames( 2 );
        ASSERT_TRUE( !animation->IsClipModified() && animator->GetBadge().IsNULLOrEmpty() );

        // the filter of the key tracks, also by the console; the tab by the console from another mode
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        ASSERT_TRUE( commands.Run( "anim tracks all" ) && GUI::CTimelineForm::TRACKFILTER_ALL == timeline->GetTrackFilter() );
        ASSERT_TRUE( timeline->GetFilteredTracks().size() == timeline->GetKeyTracks().size() );
        ASSERT_TRUE( commands.Run( "anim tracks selected" ) && GUI::CTimelineForm::TRACKFILTER_SELECTED == timeline->GetTrackFilter() );
        ASSERT_TRUE( timeline->GetFilteredTracks().empty() );
        ASSERT_TRUE( commands.Run( "anim tracks keyed" ) && GUI::CTimelineForm::TRACKFILTER_KEYED == timeline->GetTrackFilter() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( commands.Run( "anim tab graph" ) && CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && CAnimatorWorkspace::TAB_GRAPH == animator->GetTab() );
        fixture.Frames( 2 );
        ASSERT_TRUE( GUI::CTimelineForm::TRACKFILTER_KEYED == timeline->GetTrackFilter() );

        // Fix mapping: Rigging on its tab Mapping with the same asset; Ctrl+4 comes back
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionFixMapping ) );
        fixture.WaitWhileBusy();
        fixture.Frames( 2 );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() && CRiggingWorkspace::TAB_MAPPING == shell.GetRiggingWorkspace()->GetTab() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_4, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() );
        if ( shell.GetRigEditSession().IsActive() )
            ASSERT_TRUE( shell.StopJointEdit( false ) );

        // the clip ends; the camera of the mode was kept for the asset when it was left
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionCloseClip ) && !animation->GetAuthoring().IsOpen() );
        ASSERT_TRUE( shell.GetStageView().HasKeptCamera( CAnimatorWorkspace::WorkspaceId, shell.GetAssetContext().GetShownPath() ) );

        // leaving gives everything back; in the Catalog Ctrl+Z is nobody's
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) );
        ASSERT_TRUE( timeline->GetRootWidget()->GetParentWidget() == timelineHome && timeline->IsClipListShown() && !timeline->IsTrackFilterShown() );
        ASSERT_TRUE( animation->GetLibraryHost()->GetParentWidget() == libraryHome && !animation->GetLibraryHost()->IsVisible() );
        ASSERT_TRUE( animation->GetLibraryForm()->GetWidget( "Close" )->IsVisible() && animation->GetPanel()->GetWidget( "MapRig" )->IsVisible() );
        ASSERT_TRUE( animation->GetAuthoringHost()->GetParentWidget() == authoringHome && animation->GetPanelHost()->GetParentWidget() == panelHome );
        ASSERT_TRUE( shell.GetStageView().GetHost() != animator->GetViewHost() );

        // the tab and the filter go into the settings and come back
        CORE::CDataNode state( "State" );
        ASSERT_TRUE( animator->SaveState( state ) );
        CAnimatorWorkspace loaded( shell );
        ASSERT_TRUE( loaded.LoadState( state ) && CAnimatorWorkspace::TAB_GRAPH == loaded.GetTab() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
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
TestModeNavigation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Navigation: the global menus and the task menu of the mode, the action tables and keys per mode, F9 to F11 on the panels of the mode, the mode console family, "
                           "the help topic of each mode, the handoff of a path to a mode and the question for an asset whose original is gone" )
    SkipWithoutWorkspace( CAnimatorWorkspace::WorkspaceId );
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_navigation" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();

        // the menus: the global ones always, the task menu of the mode that is shown
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        CORE::CString::StringVector paths = shell.GetMenuPaths();
        CORE::CString all;
        for ( size_t i=0; i<paths.size(); ++i )
            all += paths[ i ] + "\n";
        ASSERT_TRUE( all.HasSubstr( "File/Quit\n" ) >= 0 && all.HasSubstr( "Edit/Copy VFS path\n" ) >= 0 && all.HasSubstr( "View/Focus view   F11\n" ) >= 0 );
        ASSERT_TRUE( all.HasSubstr( "Mode/Asset Catalog   Ctrl+1\n" ) >= 0 && all.HasSubstr( "Mode/Back" ) >= 0 && all.HasSubstr( "Help/Help of this mode\n" ) >= 0 );
        ASSERT_TRUE( all.HasSubstr( "Asset/Open in Photobooth   Ctrl+P\n" ) >= 0 && all.HasSubstr( "Asset/Re-index pack\n" ) >= 0 && all.HasSubstr( "Clip/" ) < 0 && all.HasSubstr( "Rig/" ) < 0 );
        // the items of the task menus of the other modes are found where they are
        ASSERT_TRUE( "Jobs/Re-analyse" == shell.GetMenuPathOfAction( "Redo:reanalyse" ) && "Asset/Pack presentation" == shell.GetMenuPathOfAction( "PackPresentation" ) );
        ASSERT_TRUE( shell.GetMenuPaths().size() == paths.size() );
        ASSERT_TRUE( shell.ActivateMenuPath( "Mode/Animator   Ctrl+4" ) && CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() );
        fixture.Frames( 2 );
        all.Clear();
        paths = shell.GetMenuPaths();
        for ( size_t i=0; i<paths.size(); ++i )
            all += paths[ i ] + "\n";
        ASSERT_TRUE( all.HasSubstr( "Clip/Key posed   K\n" ) >= 0 && all.HasSubstr( "Asset/" ) < 0 );
        ASSERT_FALSE( shell.ActivateMenuPath( "Nothing/Such" ) );

        // help: the root of the mode has the topic of the mode, the documents are valid
        GUI::CWorkspace* animator = workspaces.GetActive();
        ASSERT_TRUE( GUCEF_NULL != animator->GetRoot() && "workbench.animator" == animator->GetRoot()->GetProperty( GUI::EWidgetProperty_HelpTopic ) );
        CWorkbenchHelp help;
        CORE::CString::StringVector problems;
        ASSERT_TRUE( help.Validate( problems ) && problems.empty() );
        ASSERT_TRUE( "workbench.rigging" == CWorkbenchShell::GetModeHelpTopic( CRiggingWorkspace::WorkspaceId ) && CWorkbenchHelp::TopicOverview == CWorkbenchShell::GetModeHelpTopic( "nonsense" ) );

        // the action tables: one per mode, bound in the map of the mode; the same chord in two modes is no conflict
        ASSERT_TRUE( 6 == CWorkbenchShell::GetModeActionTableCount() );
        CORE::CString modeId, title;
        UInt32 count = 0;
        for ( UInt32 m=0; m<CWorkbenchShell::GetModeActionTableCount(); ++m )
        {
            const CWorkbenchShell::TActionInfo* actions = CWorkbenchShell::GetModeActionTable( m, modeId, title, count );
            GUI::CWorkspace* workspace = workspaces.Find( modeId );
            ASSERT_TRUE( GUCEF_NULL != actions && count > 0 && GUCEF_NULL != workspace );
            for ( UInt32 i=0; i<count && GUCEF_NULL != workspace; ++i )
                ASSERT_TRUE( CORE::CString( actions[ i ].actionId ) == workspace->GetShortcuts().FindAction( actions[ i ].defaultKey, actions[ i ].defaultModifiers ) );
        }
        ASSERT_TRUE( "rigging.addbone" == workspaces.Find( CRiggingWorkspace::WorkspaceId )->GetShortcuts().FindAction( INPUT::KEYCODE_B, 0 ) );
        // the chords the user changed come back per scope: the mode's to the mode, the global ones to the global map
        CWorkbenchPreferences preferences;
        preferences.shortcuts.push_back( "rigging.addbone=N" );
        preferences.shortcuts.push_back( "file=Ctrl+P" );
        GUI::CKeyboardShortcutMap modeMap, globalMap;
        ASSERT_TRUE( 1 == preferences.ApplyShortcuts( modeMap, CRiggingWorkspace::WorkspaceId ) && "rigging.addbone" == modeMap.FindAction( INPUT::KEYCODE_N, 0 ) );
        ASSERT_TRUE( 1 == preferences.ApplyShortcuts( globalMap ) && "file" == globalMap.FindAction( INPUT::KEYCODE_P, INPUT::KEYMOD_CTRL ) );

        // Rigging: a letter picks a tool
        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        CRiggingWorkspace* rigging = shell.GetRiggingWorkspace();
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_Q, 0 ) && CRiggingWorkspace::TOOL_SELECT == rigging->GetActiveTool() );

        // F10, F11 and Shift+F11 on the panels of the Catalog
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        ASSERT_TRUE( !catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F10, 0 ) && catalog->GetRightPanel()->IsFolded() && shell.IsModePanelFolded( "Right" ) );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F10, 0 ) && !catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F11, 0 ) && catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F11, 0 ) && !catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.FoldModePanels( "Right", 1 ) && catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F11, INPUT::KEYMOD_SHIFT ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !catalog->GetRightPanel()->IsFolded() );

        // the console: mode, back and forward, recent, panel, layout
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( GUCEF_NULL != output );
        ASSERT_TRUE( commands.Run( "mode" ) && output->GetTextAsString().HasSubstr( "Not saved: nothing" ) >= 0 );
        ASSERT_TRUE( commands.Run( "mode back" ) && CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( commands.Run( "mode forward" ) && CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( commands.Run( "mode panel right fold" ) && catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( commands.Run( "mode panel right unfold" ) && !catalog->GetRightPanel()->IsFolded() );
        ASSERT_TRUE( commands.Run( "mode panel nowhere" ) && output->GetTextAsString().HasSubstr( "Usage: mode panel" ) >= 0 );
        ASSERT_TRUE( commands.Run( "mode layout save mine" ) && commands.Run( "mode layout list" ) && output->GetTextAsString().HasSubstr( "  mine" ) >= 0 );
        ASSERT_TRUE( commands.Run( "mode layout reset" ) && output->GetTextAsString().HasSubstr( "is its default again" ) >= 0 );

        // a path to a mode: opened and shown; the recent assets list it
        ASSERT_TRUE( commands.Run( "mode rigging " + ModesMount() + "/model.gltf" ) && fixture.WaitUntilShown( "model.gltf" ) );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( commands.Run( "mode recent" ) && output->GetTextAsString().HasSubstr( "  1 " ) >= 0 && output->GetTextAsString().HasSubstr( "model.gltf" ) >= 0 );
        ASSERT_TRUE( commands.Run( "mode recent 9" ) && output->GetTextAsString().HasSubstr( "There is no recent asset 9" ) >= 0 );

        // an asset whose file is gone: the question, which Cancel answers without a change
        CWorkbenchHandoff* handoff = shell.GetHandoff();
        ASSERT_TRUE( GUCEF_NULL != handoff );
        ASSERT_TRUE( CWorkbenchHandoff::IsOriginalGone( ModesMount() + "/gone.gltf" ) && !CWorkbenchHandoff::IsOriginalGone( ModesMount() + "/model.gltf" ) );
        ASSERT_TRUE( commands.Run( "mode animator " + ModesMount() + "/gone.gltf" ) );
        ASSERT_TRUE( CWorkbenchHandoff::QUESTION_ORIGINAL_GONE == handoff->GetQuestion() && handoff->GetQuestionText().HasSubstr( "gone.gltf has no converted file and its original is not kept" ) == 0 );
        ASSERT_TRUE( GUCEF_NULL != handoff->GetDialog() && handoff->GetDialog()->IsOpen() );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "(the dialog asks)" ) >= 0 );
        handoff->GetDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO );
        ASSERT_TRUE( CWorkbenchHandoff::QUESTION_NONE == handoff->GetQuestion() && CWorkbenchHandoff::WAIT_NONE == handoff->GetWait() );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() );
        // Reprocess and continue without a pack to reprocess: said, and nothing waits
        ASSERT_TRUE( handoff->HandOff( CAnimatorWorkspace::WorkspaceId, ModesMount() + "/gone.gltf" ) );
        ASSERT_TRUE( handoff->Answer( CWorkbenchHandoff::ANSWER_CONTINUE ) == false && !handoff->GetProblem().IsNULLOrEmpty() && CWorkbenchHandoff::WAIT_NONE == handoff->GetWait() );
        // a handoff of an item of a store without a service is refused with the reason
        ASSERT_FALSE( handoff->HandOffStoreItem( CAnimatorWorkspace::WorkspaceId, "fakesrc", "item", "Item" ) );

        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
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
TestEffectsMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: the Effects mode is the sixth (Ctrl+6): the mode switches to it and back, the 3D view is borrowed and given back, its tab forms are built and the console and the menu of the modes reach it" )
    SkipWithoutWorkspace( CEffectsWorkspace::WorkspaceId );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CModesFixture fixture( "modes_effects" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( GUCEF_NULL != effects );
        if ( GUCEF_NULL == effects )
            return;
        ASSERT_TRUE( 5 == workspaces.GetIndexOf( CEffectsWorkspace::WorkspaceId ) && 6 == workspaces.GetCount() );
        GUI::CWidget* homeOfView = shell.GetStageView().GetHost();

        ASSERT_TRUE( workspaces.SwitchTo( CEffectsWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CEffectsWorkspace::WorkspaceId == workspaces.GetActiveId() && effects->IsActive() );
        ASSERT_TRUE( GUCEF_NULL != effects->GetLayerForm() && GUCEF_NULL != effects->GetSocketForm() && !effects->GetLayerForm()->HasEffect() );
        ASSERT_TRUE( shell.GetStageView().GetHost() != homeOfView );

        // out and in again, and by the menu of the modes
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !effects->IsActive() && shell.GetStageView().GetHost() == homeOfView );
        const CORE::CString::StringVector paths = shell.GetMenuPaths();
        bool found = false;
        for ( size_t i=0; i<paths.size(); ++i )
            found = found || paths[ i ].HasSubstr( "Mode/Effects   Ctrl+6" ) >= 0;
        ASSERT_TRUE( found );
        ASSERT_TRUE( shell.ActivateMenuPath( "Mode/Effects   Ctrl+6" ) && CEffectsWorkspace::WorkspaceId == workspaces.GetActiveId() );
        fixture.Frames( 2 );
        ASSERT_TRUE( effects->IsActive() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !effects->IsActive() && CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() );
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
PerformAssetWorkbenchModeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Modes" );
    TestAssetContext();
    TestToggleSets();
    TestReparentAndHiddenWorkspace();
    TestCatalogGridAndViewer();
    TestCatalogHandoffs();
    TestPhotoboothMode();
    TestPhotoboothQueue();
    TestImportMode();
    TestRiggingMode();
    TestAnimatorMode();
    TestEffectsMode();
    TestModeNavigation();
}

/*-------------------------------------------------------------------------*/
