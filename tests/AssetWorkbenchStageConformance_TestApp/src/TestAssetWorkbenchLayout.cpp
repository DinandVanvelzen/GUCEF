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

#include <stdlib.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "AssetWorkbenchLib.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "AssetWorkbenchLib_CRigTemplatesForm.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestWorkbenchLayoutProbe.h"

#include "TestAssetWorkbenchLayout.h"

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
LayoutMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avlayout";
}

/** The window sizes that are checked */
const UInt32 g_sizes[][ 2 ] = { { 1280, 720 }, { 1600, 900 }, { 1920, 1080 }, { 3440, 1440 } };
const UInt32 g_sizeCount = 4;

/**
 *  Recorded share of the window for the 3D view with the test model open, per size of g_sizes, in a window with a menu row and
 *  the report and transfer row below the views
 */
const Float32 g_baselineModelShare[] = { 0.176f, 0.204f, 0.246f, 0.287f };

/**
 *  Recorded reference shares the modes are compared with, per size of g_sizes: the share of the window for the 3D view with the
 *  test model in a single arrangement inside the frame of the modes, and the part of it that is free while a clip is authored
 *  with its form over the view
 */
const Float32 g_workbenchModelShare[] = { 0.267f, 0.312f, 0.357f, 0.402f };
const Float32 g_workbenchAuthoringFreeShare[] = { 0.035f, 0.057f, 0.106f, 0.236f };

/** The least share of the 3D view per mode at 1920 x 1080: the target of the mode less a tolerance of 10 % */
const Float32 g_targetCatalogViewer = 0.55f * 0.9f;
const Float32 g_targetPhotobooth = 0.65f * 0.9f;
const Float32 g_targetRigging = 0.54f * 0.9f;

/** The workbench in the window of the tests with the test model (a skeleton of three bones and the clip Wave) */
class CLayoutFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    CORE::CString modelName;
    bool ready;

    explicit CLayoutFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , modelName( "model.gltf" )
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) )
            return;
        if ( !mounter.Mount( LayoutMount(), dir ) )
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

    ~CLayoutFixture()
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

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            shell->Update( 5 );
            RenderTestWindowFrame( &pixels );
        }
        return pixels;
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

    /**
     *  Measures the situation at the sizes of g_sizes and at the size of the window (with its picture); false when a
     *  measurement could not be made. 'nativeResult' receives the measurement at the size of the window
     */
    bool MeasureSituation( const CORE::CString& situation, CWorkbenchLayoutProbe::TResult& nativeResult, CWorkbenchLayoutProbe::TResult* perSize = GUCEF_NULL )
    {
        bool measured = true;
        for ( UInt32 s=0; s<g_sizeCount; ++s )
        {
            context->SetLogicalResolution( g_sizes[ s ][ 0 ], g_sizes[ s ][ 1 ] );
            Frames( 3 );
            CWorkbenchLayoutProbe::TResult result;
            measured = CWorkbenchLayoutProbe::Measure( *shell, *context, situation, result ) && measured;
            CWorkbenchLayoutProbe::Record( GetTestRenderer(), result );
            if ( GUCEF_NULL != perSize )
                perSize[ s ] = result;
        }
        context->SetLogicalResolution( 0, 0 );
        // the pointer is parked outside the window: no tooltip covers the picture
        context->InjectMouseMove( -100, -100 );
        IMAGE::TPixelMapPtr pixels = Frames( 3 );
        measured = CWorkbenchLayoutProbe::Measure( *shell, *context, situation, nativeResult ) && measured;
        CWorkbenchLayoutProbe::Record( CORE::CString( GetTestRenderer() ) + " (window)", nativeResult );
        DumpPicture( pixels, "layout_" + situation + "_" + CORE::Int32ToString( nativeResult.width ) + "x" + CORE::Int32ToString( nativeResult.height ) );
        return measured;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestLayoutBaseline( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layout: the share of the 3D view and the layout lint of the window per situation (empty, a model in the Catalog as the window starts, the drawer, photobooth) at 1280 x 720 to 3440 x 1440, with a picture of each" )
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_baseline" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        fixture.Frames( 3 );
        CWorkbenchLayoutProbe::TResult result;

        // nothing is open
        ASSERT_TRUE( fixture.MeasureSituation( "empty", result ) );
        ASSERT_TRUE( result.surfaceShare > 0.0f );

        // a model, as the window starts: the grid of the Catalog with the model in its preview
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == shell.GetFrame()->GetWorkspaces().GetActiveId() );
        ASSERT_TRUE( shell.OpenAsset( "/" + LayoutMount() + "/" + fixture.modelName ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        CWorkbenchLayoutProbe::TResult perSize[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "model", result, perSize ) );
        ASSERT_TRUE( result.surfaceShare > 0.0f && result.freeShare > 0.0f );
        for ( UInt32 s=0; s<g_sizeCount; ++s )
            ASSERT_TRUE( 0 == perSize[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );

        // the drawer open on the page Messages takes its part of the height from the mode, and closes again
        ASSERT_TRUE( shell.ShowDrawer( CWorkbenchFrame::DRAWERPAGE_MESSAGES ) );
        ASSERT_TRUE( fixture.MeasureSituation( "drawer", result ) );
        ASSERT_TRUE( shell.GetFrame()->CloseDrawer() );
        fixture.Frames( 3 );

        // the photobooth
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionPhotobooth ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( fixture.MeasureSituation( "photobooth", result ) );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionPhotobooth ) );
        fixture.Frames( 3 );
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
TestLayoutCatalog( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layout: the Asset Catalog, in the grid with the preview of a model and in the viewer, at 1280 x 720 to 3440 x 1440: the share of the 3D view against the recorded reference share and the target share, the lint, a picture of each" )
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_catalog" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
        ASSERT_TRUE( GUCEF_NULL != catalog );
        if ( GUCEF_NULL == catalog )
            return;
        fixture.Frames( 3 );

        const CORE::CString modelPath = LayoutMount() + "/" + fixture.modelName;
        ASSERT_TRUE( shell.OpenAsset( "/" + modelPath ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        CWorkbenchLayoutProbe::TResult result;

        // the Catalog, in the grid: the folder of the model with the model selected, its preview at the right (the open showed the viewer)
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) && catalog->ShowGrid() );
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" + LayoutMount() ) );
        CORE::CString::StringVector names;
        names.push_back( fixture.modelName );
        browser->SelectNames( names );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        fixture.Frames( 3 );
        ASSERT_TRUE( CCatalogWorkspace::STATE_GRID == catalog->GetState() );
        ASSERT_TRUE( shell.GetStageView().GetHost() == catalog->GetPreviewHost() );
        CWorkbenchLayoutProbe::TResult grid[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "catalog-grid", result, grid ) );
        for ( UInt32 s=0; s<g_sizeCount; ++s )
            ASSERT_TRUE( grid[ s ].surfaceShare > 0.0f && ( 0 == grid[ s ].errors || g_sizes[ s ][ 0 ] < 1600 ) );

        // the viewer: the 3D view gets the centre; more room than the reference share, at every size
        ASSERT_TRUE( catalog->ShowViewer() );
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.GetStageView().GetHost() == catalog->GetViewerHost() );
        CWorkbenchLayoutProbe::TResult viewer[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "catalog-viewer", result, viewer ) );
        for ( UInt32 s=0; s<g_sizeCount; ++s )
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutCatalog: at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << " the 3D view has " << CWorkbenchLayoutProbe::Percent( g_workbenchModelShare[ s ] ) <<
                       " of the window as the recorded reference, " << CWorkbenchLayoutProbe::Percent( grid[ s ].surfaceShare ) << " as the preview of the Catalog grid and " <<
                       CWorkbenchLayoutProbe::Percent( viewer[ s ].surfaceShare ) << " in the Catalog viewer (" << CWorkbenchLayoutProbe::Percent( viewer[ s ].freeShare ) << " free)" );
            ASSERT_TRUE( viewer[ s ].surfaceShare > g_workbenchModelShare[ s ] );
            ASSERT_TRUE( g_sizes[ s ][ 0 ] < 1920 || viewer[ s ].surfaceShare >= g_targetCatalogViewer );
            ASSERT_TRUE( 0 == viewer[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
        }
        ASSERT_TRUE( catalog->ShowGrid() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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
TestLayoutPhotobooth( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layout: the Photobooth mode with a model, before and after its first picture (the shots strip), at 1280 x 720 to 3440 x 1440: the share of the 3D view against the recorded reference share and the target share, the lint, a picture of each" )
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_photobooth" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CPhotoboothWorkspace* photobooth = shell.GetPhotoboothWorkspace();
        ASSERT_TRUE( GUCEF_NULL != photobooth && GUCEF_NULL != shell.GetPhotobooth() );
        if ( GUCEF_NULL == photobooth || GUCEF_NULL == shell.GetPhotobooth() )
            return;
        CPhotoboothSettings& settings = shell.GetPreferences().photobooth;
        settings.outputFolder = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( "layout_photobooth_photos" ) );
        settings.width = 256;
        settings.height = 256;
        settings.supersample = 1;
        fixture.Frames( 3 );

        const CORE::CString modelPath = LayoutMount() + "/" + fixture.modelName;
        ASSERT_TRUE( shell.OpenAsset( "/" + modelPath ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        CWorkbenchLayoutProbe::TResult result;

        // the mode: the view in the centre, the panel at the right
        ASSERT_TRUE( workspaces.SwitchTo( CPhotoboothWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.GetStageView().GetHost() == photobooth->GetViewHost() && shell.GetPhotobooth()->IsOn() );
        CWorkbenchLayoutProbe::TResult mode[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "photobooth-mode", result, mode ) );

        // a picture: the shots strip opens below the view
        ASSERT_TRUE( shell.GetPhotobooth()->TakePicture() );
        CPhotoboothJob* job = shell.GetPhotobooth()->GetJob();
        for ( UInt32 i=0; i<4000 && job->IsBusy(); ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            fixture.Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( !job->IsBusy() && job->GetLastResult().success && 1 == photobooth->GetShownShotCount() );
        CWorkbenchLayoutProbe::TResult shots[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "photobooth-shots", result, shots ) );
        for ( UInt32 s=0; s<g_sizeCount; ++s )
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutPhotobooth: at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << " the 3D view has " << CWorkbenchLayoutProbe::Percent( g_workbenchModelShare[ s ] ) <<
                       " of the window as the recorded reference, " << CWorkbenchLayoutProbe::Percent( mode[ s ].surfaceShare ) << " in Photobooth and " <<
                       CWorkbenchLayoutProbe::Percent( shots[ s ].surfaceShare ) << " with the shots strip; lint errors " << mode[ s ].errors << " / " << shots[ s ].errors );
            ASSERT_TRUE( mode[ s ].surfaceShare > g_workbenchModelShare[ s ] );
            ASSERT_TRUE( g_sizes[ s ][ 0 ] < 1920 || ( mode[ s ].surfaceShare >= g_targetPhotobooth && shots[ s ].surfaceShare >= g_targetPhotobooth ) );
            ASSERT_TRUE( 0 == mode[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
            ASSERT_TRUE( 0 == shots[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
        }
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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
TestLayoutImport( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Layout: Import and Conversion on its pages Browse (the primary store), Jobs, Reports and Bulk at 1280 x 720 to 3440 x 1440: the lint, a picture of each" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_import" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString storeDir = MakeCleanTestDir( "layout_import_store" );
        CAssetSourcesSettings settings;
        settings.primaryStore.locations[ 0 ].vfsRoot = "avlayout/import";
        settings.primaryStore.locations[ 0 ].fileSystemPath = storeDir;
        settings.primaryStore.database.database = "avlayout/import/catalogue";
        ASSERT_TRUE( shell.InitializeSources( settings ) && GUCEF_NULL != shell.GetSources() );
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CImportWorkspace* import = shell.GetImportWorkspace();
        ASSERT_TRUE( GUCEF_NULL != import && GUCEF_NULL != shell.GetSources() );
        if ( GUCEF_NULL == import || GUCEF_NULL == shell.GetSources() )
            return;
        fixture.Frames( 3 );

        // a pack in the primary store, so that Browse has a result and the queue a job
        ASSERT_TRUE( shell.GetSources()->AddDiskPack( fixture.dir ) );
        ASSERT_TRUE( workspaces.SwitchTo( CImportWorkspace::WorkspaceId ) );
        ASSERT_TRUE( import->SelectSource( CAssetSourcesPane::PrimaryStoreId ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        fixture.Frames( 5 );
        const char* const situations[ CImportWorkspace::PAGE_COUNT ] = { "import-browse", "import-jobs", "import-reports", "import-bulk" };
        for ( UInt32 p=0; p<(UInt32) CImportWorkspace::PAGE_COUNT; ++p )
        {
            ASSERT_TRUE( import->ShowPage( static_cast< CImportWorkspace::EPage >( p ) ) );
            fixture.Frames( 3 );
            CWorkbenchLayoutProbe::TResult result;
            CWorkbenchLayoutProbe::TResult perSize[ g_sizeCount ];
            ASSERT_TRUE( fixture.MeasureSituation( situations[ p ], result, perSize ) );
            for ( UInt32 s=0; s<g_sizeCount; ++s )
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutImport: " << situations[ p ] << " at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << ": lint errors " << perSize[ s ].errors <<
                           ", warnings " << perSize[ s ].warnings );
                ASSERT_TRUE( 0 == perSize[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
            }
        }
        ASSERT_TRUE( import->ShowPage( CImportWorkspace::PAGE_BROWSE ) );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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
TestLayoutRigging( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layout: the Rigging mode with a model on its tabs Joint, Tool, Weights and Mapping at 1280 x 720 to 3440 x 1440: the share of the 3D view against the recorded reference share and the target share, the lint, a picture of each" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_rigging" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CRiggingWorkspace* rigging = shell.GetRiggingWorkspace();
        ASSERT_TRUE( GUCEF_NULL != rigging );
        if ( GUCEF_NULL == rigging )
            return;
        fixture.Frames( 3 );
        const CORE::CString modelPath = LayoutMount() + "/" + fixture.modelName;
        ASSERT_TRUE( shell.OpenAsset( "/" + modelPath ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        CWorkbenchLayoutProbe::TResult result;

        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.WaitWhileBusy();
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.GetStageView().GetHost() == rigging->GetViewHost() );
        const char* const situations[ CRiggingWorkspace::TAB_COUNT ] = { "rigging-joint", "rigging-tool", "rigging-weights", "rigging-mapping" };
        for ( UInt32 t=0; t<(UInt32) CRiggingWorkspace::TAB_COUNT; ++t )
        {
            ASSERT_TRUE( rigging->ShowTab( static_cast< CRiggingWorkspace::ETab >( t ) ) );
            fixture.Frames( 3 );
            CWorkbenchLayoutProbe::TResult perSize[ g_sizeCount ];
            ASSERT_TRUE( fixture.MeasureSituation( situations[ t ], result, perSize ) );
            for ( UInt32 s=0; s<g_sizeCount; ++s )
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutRigging: " << situations[ t ] << " at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << " the 3D view has " <<
                           CWorkbenchLayoutProbe::Percent( g_workbenchModelShare[ s ] ) << " of the window as the recorded reference and " << CWorkbenchLayoutProbe::Percent( perSize[ s ].surfaceShare ) <<
                           " in Rigging; lint errors " << perSize[ s ].errors << ", warnings " << perSize[ s ].warnings );
                ASSERT_TRUE( perSize[ s ].surfaceShare > g_workbenchModelShare[ s ] );
                ASSERT_TRUE( g_sizes[ s ][ 0 ] < 1920 || perSize[ s ].surfaceShare >= g_targetRigging );
                ASSERT_TRUE( 0 == perSize[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
            }
        }
        ASSERT_TRUE( rigging->ShowTab( CRiggingWorkspace::TAB_JOINT ) );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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
TestLayoutAnimator( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layout: the Animator mode with a model playing a graph (tab Graph) and authoring a clip with key tracks (tab Clip) at 1280 x 720 to 3440 x 1440: the share of the 3D view against the recorded reference share, the lint, a picture of each" )
    SkipWithoutWorkspace( CAnimatorWorkspace::WorkspaceId );
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_animator" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CAnimatorWorkspace* animator = shell.GetAnimatorWorkspace();
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_TRUE( GUCEF_NULL != animator && GUCEF_NULL != animation );
        if ( GUCEF_NULL == animator || GUCEF_NULL == animation )
            return;
        fixture.Frames( 3 );
        const CORE::CString modelPath = LayoutMount() + "/" + fixture.modelName;
        ASSERT_TRUE( shell.OpenAsset( "/" + modelPath ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        CWorkbenchLayoutProbe::TResult result;

        ASSERT_TRUE( workspaces.SwitchTo( CAnimatorWorkspace::WorkspaceId ) );
        fixture.WaitWhileBusy();
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.GetStageView().GetHost() == animator->GetViewHost() );

        // a graph plays (the serpent graph of a mapped model, else the first graph or procedural motion, else the first clip)
        const CModelAnimator::TSourceVector& sources = shell.GetModelView().GetAnimator().GetSources();
        Int32 graph = -1;
        for ( size_t i=0; i<sources.size(); ++i )
        {
            const bool isGraph = CModelAnimator::SOURCEKIND_GRAPH == sources[ i ].kind || CModelAnimator::SOURCEKIND_PROCEDURAL == sources[ i ].kind;
            if ( isGraph && ( graph < 0 || sources[ i ].name.HasSubstr( "serpent", false ) >= 0 ) )
                graph = (Int32) i;
        }
        if ( graph < 0 && !sources.empty() )
            graph = 0;
        ASSERT_TRUE( graph >= 0 && animator->PlaySource( graph ) );
        shell.GetTimeline()->SetLooping( true );
        shell.GetTimeline()->Play();
        ASSERT_TRUE( animator->ShowTab( CAnimatorWorkspace::TAB_GRAPH ) );
        fixture.Frames( 20 );
        CWorkbenchLayoutProbe::TResult playing[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "animator-graph", result, playing ) );

        // authoring: a new clip, every bone keyed, the key tracks below the view
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionNewClip ) );
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionKeyAll ) );
        shell.GetTimeline()->SetTime( 500 );
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionKeyAll ) );
        ASSERT_TRUE( animator->SetTrackFilter( GUI::CTimelineForm::TRACKFILTER_KEYED, CORE::CString::Empty ) );
        ASSERT_TRUE( animator->ShowTab( CAnimatorWorkspace::TAB_CLIP ) );
        fixture.Frames( 5 );
        ASSERT_TRUE( !shell.GetTimeline()->GetKeyTracks().empty() );
        CWorkbenchLayoutProbe::TResult authoring[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "animator-authoring", result, authoring ) );

        for ( UInt32 s=0; s<g_sizeCount; ++s )
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutAnimator: at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << " the 3D view has " << CWorkbenchLayoutProbe::Percent( g_workbenchAuthoringFreeShare[ s ] ) <<
                       " of the window free as the recorded authoring reference, " << CWorkbenchLayoutProbe::Percent( playing[ s ].surfaceShare ) << " in Animator playing a graph and " <<
                       CWorkbenchLayoutProbe::Percent( authoring[ s ].surfaceShare ) << " authoring; lint errors " << playing[ s ].errors << " / " << authoring[ s ].errors <<
                       ", warnings " << playing[ s ].warnings << " / " << authoring[ s ].warnings );
            // more free view than the authoring reference, with the time line of many rows besides; at 1920 x 1080 and above
            // the target share (33 % less a tolerance of 10 %)
            ASSERT_TRUE( playing[ s ].surfaceShare > g_workbenchAuthoringFreeShare[ s ] && authoring[ s ].surfaceShare > g_workbenchAuthoringFreeShare[ s ] );
            ASSERT_TRUE( g_sizes[ s ][ 0 ] < 1920 || ( playing[ s ].surfaceShare >= 0.297f && authoring[ s ].surfaceShare >= 0.297f ) );
            ASSERT_TRUE( 0 == playing[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
            ASSERT_TRUE( 0 == authoring[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
        }
        animation->CloseClip();
        animation->CloseAuthoringForm();
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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

/*-------------------------------------------------------------------------*/

namespace {

/** A source of a candidate of the synthetic rig templates document */
void
AddHarvestSource( CORE::CDataNode& sources, const char* pack, const char* title, const CORE::CString& clip, const CORE::CString& model, const char* licence, bool noMachineLearning )
{
    CORE::CDataNode* source = sources.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    source->SetAttribute( "packId", pack );
    source->SetAttribute( "packTitle", title );
    source->SetAttribute( "resource", "Models/hero.gltf" );
    source->SetAttribute( "model", model );
    source->SetAttribute( "clip", clip );
    source->SetAttribute( "space", "role" );
    source->SetAttribute( "profile", "humanoid" );
    source->SetAttribute( "noMachineLearning", noMachineLearning );
    CORE::CDataNode* licenceNode = source->AddChild( "licence", GUCEF_DATATYPE_OBJECT );
    licenceNode->SetAttribute( "id", CORE::CString( "lic-" ) + pack );
    licenceNode->SetAttribute( "name", licence );
    CORE::CString::StringVector restrictions;
    if ( noMachineLearning )
        restrictions.push_back( "noMachineLearning" );
    licenceNode->SetValuesOfChildByName( "restrictions", restrictions );
}

void
AddHarvestCandidate( CORE::CDataNode& candidates, const char* id, const CORE::CString& name, Float32 duration, bool loop, const char* tag, const CORE::CString& clip, const CORE::CString& model, bool twoSources )
{
    CORE::CDataNode* candidate = candidates.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    candidate->SetAttribute( "id", id );
    candidate->SetAttribute( "name", name );
    candidate->SetAttribute( "duration", duration );
    candidate->SetAttribute( "loop", loop );
    candidate->SetAttribute( "rootMotion", loop ? "xz" : "none" );
    candidate->SetAttribute( "proposedTag", tag );
    candidate->SetAttribute( "noMachineLearning", false );
    CORE::CDataNode* sources = candidate->AddChild( "sources", GUCEF_DATATYPE_ARRAY );
    AddHarvestSource( *sources, "pkdemo", "Demo Hero Pack", clip, model, "CC BY 4.0", false );
    if ( twoSources )
        AddHarvestSource( *sources, "pkdemo2", "Second Hero Pack", clip, model, "Standard Licence", true );
}

/** The document "rig-templates.json" of a harvest as the converter writes it, for clips that are there (the placeholders) */
bool
WriteHarvestDocument( const CORE::CString& path, const CORE::CString::StringVector& clips, const CORE::CString& model )
{
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", "gucef.rigTemplates" );
    document.SetAttribute( "version", (UInt32) 1 );
    document.SetAttribute( "producedUtc", "2026-12-05T12:00:00.000Z" );
    CORE::CDataNode* templates = document.AddChild( "templates", GUCEF_DATATYPE_ARRAY );

    CORE::CDataNode* humanoid = templates->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    humanoid->SetAttribute( "id", "t00c0ffee00c0ffee" );
    humanoid->SetAttribute( "profile", "humanoid" );
    humanoid->SetAttribute( "profileFit", 0.92f );
    humanoid->SetAttribute( "customProfileSeed", false );
    humanoid->SetAttribute( "bones", (UInt32) 22 );
    CORE::CDataNode* members = humanoid->AddChild( "members", GUCEF_DATATYPE_ARRAY );
    const char* const packs[] = { "pkdemo", "pkdemo2" };
    const char* const titles[] = { "Demo Hero Pack", "Second Hero Pack" };
    for ( UInt32 m=0; m<2; ++m )
    {
        CORE::CDataNode* member = members->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        member->SetAttribute( "packId", packs[ m ] );
        member->SetAttribute( "packTitle", titles[ m ] );
        member->SetAttribute( "resource", "Models/hero.gltf" );
        member->SetAttribute( "model", model );
        member->SetAttribute( "clips", (UInt32) 3 );
        if ( 0 == m )
            humanoid->AddChild( *member )->SetName( "representative" );
    }
    humanoid->AddChild( "neighbours", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* candidates = humanoid->AddChild( "candidates", GUCEF_DATATYPE_ARRAY );
    const char* const ids[] = { "a1a1a1a1a1a1a1a1", "b2b2b2b2b2b2b2b2", "c3c3c3c3c3c3c3c3", "d4d4d4d4d4d4d4d4" };
    const char* const tags[] = { "humanoid/locomotion/walk", "humanoid/locomotion/run", "humanoid/idle", "humanoid/emote/wave" };
    for ( UInt32 c=0; c<4 && c<clips.size(); ++c )
        AddHarvestCandidate( *candidates, ids[ c ], CORE::ExtractFilename( clips[ c ] ).CutChars( 8, false, 0 ), 1.0f + 0.25f * c, 0 == c % 2, tags[ c ], clips[ c ], model, 1 == c );

    CORE::CDataNode* creature = templates->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    creature->SetAttribute( "id", "t0badc0de0badc0d" );
    creature->SetAttribute( "profile", "" );
    creature->SetAttribute( "profileFit", 0.31f );
    creature->SetAttribute( "customProfileSeed", true );
    creature->SetAttribute( "bones", (UInt32) 41 );
    CORE::CDataNode* creatureMembers = creature->AddChild( "members", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* creatureMember = creatureMembers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    creatureMember->SetAttribute( "packId", "pkcreature" );
    creatureMember->SetAttribute( "packTitle", "Creature Pack" );
    creatureMember->SetAttribute( "resource", "Models/crawler.fbx" );
    creatureMember->SetAttribute( "model", model );
    creature->AddChild( *creatureMember )->SetName( "representative" );
    CORE::CDataNode* creatureCandidates = creature->AddChild( "candidates", GUCEF_DATATYPE_ARRAY );
    AddHarvestCandidate( *creatureCandidates, "e5e5e5e5e5e5e5e5", "Crawl", 2.0f, true, "", clips[ 0 ], model, false );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, document, "json", true );
}

}

/*-------------------------------------------------------------------------*/

static void
TestLayoutAnimatorTemplates( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Layout: the page Templates of the clip library side of Animator: the rig templates and candidates of the store, the decisions through the console, the harvest started in Import and Conversion; the lint at 1280 x 720 to 3440 x 1440, a picture of each" )
    SkipWithoutWorkspace( CAnimatorWorkspace::WorkspaceId );
    SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CLayoutFixture fixture( "layout_templates" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString storeDir = MakeCleanTestDir( "layout_templates_store" );
        CAssetSourcesSettings settings;
        settings.primaryStore.locations[ 0 ].vfsRoot = "avlayout/templates";
        settings.primaryStore.locations[ 0 ].fileSystemPath = storeDir;
        settings.primaryStore.database.database = "avlayout/templates/catalogue";
        ASSERT_TRUE( shell.InitializeSources( settings ) && GUCEF_NULL != shell.GetSources() );
        CWorkbenchPreferences preferences;
        CWorkbenchSettingsLayer layer( shell, preferences );
        ASSERT_TRUE( layer.Create() );
        CWorkbenchConsoleCommands* commands = layer.GetCommands();
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CAnimatorWorkspace* animator = shell.GetAnimatorWorkspace();
        CImportWorkspace* import = shell.GetImportWorkspace();
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_TRUE( GUCEF_NULL != animator && GUCEF_NULL != import && GUCEF_NULL != animation && GUCEF_NULL != commands );
        if ( GUCEF_NULL == animator || GUCEF_NULL == import || GUCEF_NULL == animation || GUCEF_NULL == commands )
            return;
        fixture.Frames( 3 );

        // a harvest of the store: role space clips (the humanoid placeholders) of two packs, the test model as the representative
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString modelPath = "/" + LayoutMount() + "/" + fixture.modelName;
        CORE::CString::StringVector clips;
        CORE::CString problem;
        ASSERT_TRUE( animation->WritePlaceholders( "avlayout/templates/intermediate/disk/Demo Hero Pack/Models/hero.clips", clips, problem ) && clips.size() >= 4 );
        if ( clips.size() < 4 )
            return;
        ASSERT_TRUE( WriteHarvestDocument( "avlayout/templates/intermediate/rig-templates.json", clips, modelPath ) );

        // the harvest job is started in Import and Conversion (a store without packs with clips harvests nothing)
        ASSERT_TRUE( commands->Run( "import harvest" ) );
        ASSERT_TRUE( import->IsActive() && CImportWorkspace::PAGE_JOBS == import->GetPage() );
        fixture.Frames( 3 );
        // the job of an empty store writes an empty document: the synthetic one is written again after it ends
        for ( UInt32 i=0; i<200; ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( WriteHarvestDocument( "avlayout/templates/intermediate/rig-templates.json", clips, modelPath ) );

        // the page Templates of Animator reads the templates; the console selects and decides
        ASSERT_TRUE( workspaces.SwitchTo( CAnimatorWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionTemplates ) && animator->IsTemplatesPageShown() );
        fixture.Frames( 3 );
        CRigTemplateHarvest& harvest = animator->GetHarvest();
        ASSERT_TRUE( commands->Run( "harvest refresh" ) );
        ASSERT_TRUE( harvest.IsHarvested() && 2 == harvest.GetTemplates().size() && 4 == harvest.GetCandidates().size() );
        ASSERT_TRUE( "Demo Hero Pack" == harvest.GetTemplates()[ 0 ].representativePack && 2 == harvest.GetTemplates()[ 0 ].members );
        ASSERT_TRUE( commands->Run( "harvest candidate 1" ) && 1 == harvest.GetSelectedCandidate() && 2 == harvest.GetSelectedCandidateData()->sources.size() );
        ASSERT_TRUE( commands->Run( "harvest tags humanoid/locomotion/jog,humanoid/gait/fast" ) );
        ASSERT_TRUE( 2 == harvest.GetSelectedCandidateData()->tags.size() && "humanoid/gait/fast" == harvest.GetSelectedCandidateData()->tags[ 1 ] );
        ASSERT_TRUE( commands->Run( "harvest candidate 2" ) && commands->Run( "harvest reject" ) && "rejected" == harvest.GetSelectedCandidateData()->state );
        ASSERT_TRUE( commands->Run( "harvest candidate 0" ) && commands->Run( "harvest accept" ) );
        const CORE::CString accepted = harvest.GetLastClip();
        ASSERT_TRUE( "accepted" == harvest.GetSelectedCandidateData()->state && vfs.FileExists( accepted ) );
        ASSERT_TRUE( accepted == "avlayout/templates/intermediate/clips/humanoid/locomotion/walk/" + harvest.GetSelectedCandidateData()->name + ".gucanim" );
        ASSERT_TRUE( commands->Run( "harvest accept" ) && harvest.GetStatus().HasSubstr( "accepted already" ) >= 0 );     // refused: accepted already
        // the accepted clip is a clip of the library
        ANIMATION::TAnimationClipLibraryEntryPtr entry;
        ASSERT_TRUE( animation->GetLibrary().TryGetClip( accepted, entry ) );
        ASSERT_TRUE( 1 == harvest.GetTemplates()[ 0 ].accepted && 1 == harvest.GetTemplates()[ 0 ].rejected );
        ASSERT_TRUE( commands->Run( "harvest select t0badc0de0badc0d" ) && 1 == harvest.GetCandidates().size() && harvest.GetSelectedTemplateData()->customProfileSeed );
        ASSERT_TRUE( commands->Run( "harvest select 0" ) && commands->Run( "harvest candidate run" ) );

        // the preview opens the representative model and plays the candidate once it is there
        ASSERT_TRUE( animator->PreviewCandidate( problem ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        fixture.Frames( 5 );
        ASSERT_TRUE( animator->GetPendingPreview().IsNULLOrEmpty() && "/" + shell.GetShownPath() == modelPath );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutTemplates: the preview says: " << animator->GetTemplatesForm()->GetStatus() );

        // the lint and the pictures of the page
        ASSERT_TRUE( animator->ShowLibraryPage( true ) );
        fixture.Frames( 3 );
        CWorkbenchLayoutProbe::TResult result;
        CWorkbenchLayoutProbe::TResult perSize[ g_sizeCount ];
        ASSERT_TRUE( fixture.MeasureSituation( "animator-templates", result, perSize ) );
        for ( UInt32 s=0; s<g_sizeCount; ++s )
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LayoutTemplates: at " << g_sizes[ s ][ 0 ] << "x" << g_sizes[ s ][ 1 ] << ": lint errors " << perSize[ s ].errors << ", warnings " << perSize[ s ].warnings );
            ASSERT_TRUE( 0 == perSize[ s ].errors || g_sizes[ s ][ 0 ] < 1600 );
        }
        ASSERT_TRUE( animator->ShowLibraryPage( false ) && !animator->IsTemplatesPageShown() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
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
PerformAssetWorkbenchLayoutTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Layout" );
    TestLayoutBaseline();
    TestLayoutCatalog();
    TestLayoutPhotobooth();
    TestLayoutImport();
    TestLayoutRigging();
    TestLayoutAnimator();
    TestLayoutAnimatorTemplates();
}

/*-------------------------------------------------------------------------*/
