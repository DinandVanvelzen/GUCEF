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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageBackend.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#include "AssetWorkbenchLib_CWorkbenchApp.h"
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CAssetMounter.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectsFeature.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H
#include "AssetWorkbenchStageOGRE_COgreStageImageDecoder.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestStageBackend.h"
#include "TestAssetWorkbenchStageBackend.h"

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
#define NEEDS_WINDOW    if ( GetMainTestWindow().IsNULL() ) GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Counts the frames it is told about and adds up their times */
class CFrameCounter : public CIStageFrameCallback
{
    public:

    UInt32 frames;
    Float32 secondsTotal;

    CFrameCounter( void ) : CIStageFrameCallback(), frames( 0 ), secondsTotal( 0.0f ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++frames;
        secondsTotal += secondsSinceLastFrame;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestOgreBackendIdentity( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre backend: the library registers it for the cook target ogre; it names its line, its window backend and its GUI driver, and has all capabilities" )
    try
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        CIWorkbenchStageBackend* backend = global->GetStageBackendRegistry().TryGet( "ogre" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        ASSERT_TRUE( &GetOgreTestBackend() == backend );
        ASSERT_TRUE( "ogre" == backend->GetCookTarget() && "ogre" == COgreStageBackend::CookTarget && "Ogre" == backend->GetDisplayName() );
        ASSERT_TRUE( "Ogre" == backend->GetWindowBackendName() && "ImGuiOgre" == backend->GetGuiDriverName() );
        ASSERT_TRUE( CStageCapabilities::CAPABILITY_COUNT == backend->GetCapabilities().GetCount() );

        // a second backend for the cook target is refused
        CTestStageBackend other( "ogre", true );
        ASSERT_FALSE( global->GetStageBackendRegistry().Register( other ) );

        CORE::CString::StringSet scenes, materials, models;
        backend->GetDirectSceneExtensions( scenes );
        backend->GetMaterialExtensions( materials );
        backend->GetDirectModelExtensions( models );
        ASSERT_TRUE( 1 == scenes.size() && scenes.end() != scenes.find( "scene" ) );
        ASSERT_TRUE( 1 == materials.size() && materials.end() != materials.find( "material" ) );
        ASSERT_TRUE( models.end() != models.find( "mesh" ) && models.end() == models.find( "png" ) );

        CORE::CValueList params;
        backend->GetOffscreenWindowParameters( params );
        ASSERT_TRUE( params.GetKeyCount() >= 1 );

        // the resource locations and the image decoder are those of the line
        ASSERT_TRUE( 0 == dynamic_cast< COgreStageResourceLocations* >( &backend->GetResourceLocations() ) ? false : true );
        ASSERT_TRUE( 0 == dynamic_cast< COgreStageImageDecoder* >( &backend->GetImageDecoder() ) ? false : true );
        ASSERT_TRUE( GUCEF_NULL != dynamic_cast< COgreStageEffectsFeature* >( backend->GetEffectsFeature() ) );
        // a model that does not exist gives a prepared model that is invalid and says why; the backend takes it back
        CIStagePreparedModel* missing = backend->PrepareModel( "group", "name", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != missing );
        ASSERT_FALSE( missing->IsValid() );
        ASSERT_FALSE( missing->GetProblem().IsNULLOrEmpty() );
        backend->DiscardPrepared( missing );

        // a window that is not one of Ogre is not drawn
        CFrameCounter counter;
        GUI::TWindowContextPtr fake( GUCEF_NEW CTestStageWindow( "None" ) );
        ASSERT_FALSE( backend->DrawFrame( fake, counter ) );
        ASSERT_TRUE( 0 == counter.frames );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_FALSE( backend->CaptureWindowFrame( fake, pixels ) || backend->CaptureWindowFrame( GUI::TWindowContextPtr(), pixels ) );
        ASSERT_TRUE( pixels.IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOgreBackendFrames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre backend: it is usable for windows and captures, draws a frame of a window and tells the callback of that frame, once" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CORE::CString problem;
        ASSERT_TRUE( backend.CheckUsable( STAGEUSE_WINDOWS, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( backend.CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_TRUE( !backend.GetActiveRendererName().IsNULLOrEmpty() );
        ASSERT_TRUE( &backend == CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGetForWindow( GetMainTestWindow() ) );

        CFrameCounter counter;
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        ASSERT_TRUE( 1 == counter.frames );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        ASSERT_TRUE( 2 == counter.frames && counter.secondsTotal >= 0.0f );

        // without a window the Root alone draws
        CFrameCounter rootOnly;
        ASSERT_TRUE( backend.DrawFrame( GUI::TWindowContextPtr(), rootOnly ) );
        ASSERT_TRUE( 1 == rootOnly.frames );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: a callback that was added is told at every frame of the Root, also of a frame drawn for another callback, until it is removed" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CFrameCounter always, once;
        backend.AddFrameCallback( &always );
        backend.AddFrameCallback( &always );     // added again: still told once per frame
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 1 == always.frames && 1 == once.frames );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 2 == always.frames && 2 == once.frames );
        backend.RemoveFrameCallback( &always );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 2 == always.frames && 3 == once.frames );
        backend.RemoveFrameCallback( &always );  // removed again: nothing happens
        backend.RemoveFrameCallback( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: a frame of the window is read back as the picture of the whole window" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( backend.CaptureWindowFrame( GetMainTestWindow(), pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && pixels->GetWidthInPixels() == GetMainTestWindow()->GetWidth() && pixels->GetHeightInPixels() == GetMainTestWindow()->GetHeight() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: it makes the stage and the capture of a window draws with it, and gives the stage back" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CIWorkbenchStage* stage = backend.CreateStage( "BackendStage" );
        ASSERT_TRUE( GUCEF_NULL != stage );
        ASSERT_TRUE( stage->Initialize( 64, 64 ) && "BackendStage" == stage->GetName() );
        stage->MarkDirty();
        CFrameCounter counter;
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        backend.DestroyStage( stage );

        CAssetCapture capture( GetMainTestWindow(), backend );
        ASSERT_TRUE( &capture.GetBackend() == &backend && capture.GetWindow().GetPointerAlways() == GetMainTestWindow().GetPointerAlways() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && !pixels.IsNULL() && 64 == pixels->GetWidthInPixels() );
        capture.Shutdown();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStartTargetOfApp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Start target of the application: --cook-target ogrenext without that backend chooses the backend of ogre, and the report of the window has an entry that says why" )
    try
    {
        NEEDS_WINDOW;
        // the library registers ogre only: the registry of the process has no backend for ogrenext
        ASSERT_TRUE( GUCEF_NULL == CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( "ogrenext" ) );
        const char* arguments[] = { "AssetWorkbench", "--cook-target", "ogrenext" };
        CWorkbenchApp app( 3, const_cast< char** >( arguments ) );
        ASSERT_TRUE( app.ParseCommandLine() );
        ASSERT_TRUE( app.ChooseStartTarget() );
        ASSERT_TRUE( &GetOgreTestBackend() == app.GetBackend() );
        ASSERT_TRUE( 1 == app.GetStartTargetNotes().size() && app.GetStartTargetNotes()[ 0 ].HasSubstr( "ogrenext" ) >= 0 && app.GetStartTargetNotes()[ 0 ].HasSubstr( "opens on ogre" ) >= 0 );

        // the shell of a window made on that backend gets the entry
        GUI::TGuiContextPtr contextPtr = CreateWorkbenchContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        CAssetMounter mounter;
        CAssetCapture* capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), *app.GetBackend() );
        CWorkbenchShell* shell = GUCEF_NEW CWorkbenchShell( mounter );
        bool entryFound = false;
        bool backendOfShell = false;
        if ( capture->Initialize( 64 ) && shell->Initialize( *context, capture, MakeCleanTestDir( "start_target_cache" ) ) )
        {
            backendOfShell = app.GetBackend() == shell->GetBackend();
            GUI::CReportViewForm* report = shell->GetReport();
            const UInt32 before = report->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING );
            app.ReportStartTargetNotes( *shell );
            entryFound = report->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING ) == before + 1;
        }
        shell->Shutdown();
        GUCEF_DELETE shell;
        contextPtr.Unlink();
        capture->Shutdown();
        GUCEF_DELETE capture;
        ASSERT_TRUE( backendOfShell && entryFound );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageBackendTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageBackend" );

    TestOgreBackendIdentity();
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageBackendWindowTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageBackendWindow" );

    TestOgreBackendFrames();
    TestStartTargetOfApp();
}

/*-------------------------------------------------------------------------*/
