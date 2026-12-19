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

#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#include "AssetWorkbenchLib_CWorkbenchApp.h"
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchLib_CWorkbenchTargetWindow.h"
#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#include "AssetWorkbenchLib_CThumbnailProvider.h"
#include "AssetWorkbenchLib_CAutoThumbnailStore.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestStageBackend.h"
#include "TestAssetWorkbenchTargets.h"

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
#define NEEDS_WINDOW    if ( GetMainTestWindow().IsNULL() ) GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
HasNote( const CWorkbenchStartTargetResolver& resolver, const char* text )
{
    for ( size_t i=0; i<resolver.GetNotes().size(); ++i )
        if ( resolver.GetNotes()[ i ].HasSubstr( text ) >= 0 )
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
TestStartTargetChoice( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Start target: without a request the window opens on ogre; the command line goes over the settings; the names are taken in any letter case" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && &ogre == resolver.GetBackend() && !resolver.IsFallback() && resolver.GetNotes().empty() && resolver.GetProblem().IsNULLOrEmpty() );

        ASSERT_TRUE( resolver.Resolve( registry, "", "ogrenext" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && &ogrenext == resolver.GetBackend() && resolver.GetNotes().empty() );

        ASSERT_TRUE( resolver.Resolve( registry, "ogre", "ogrenext" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.GetNotes().empty() );

        ASSERT_TRUE( resolver.Resolve( registry, " OgreNext ", "ogre" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && "ogrenext" == resolver.GetRequestedTarget() && resolver.GetNotes().empty() );

        ASSERT_TRUE( CWorkbenchStartTargetResolver::IsKnownTarget( "OGRE" ) && CWorkbenchStartTargetResolver::IsKnownTarget( "ogrenext" ) );
        ASSERT_FALSE( CWorkbenchStartTargetResolver::IsKnownTarget( "vulkan" ) || CWorkbenchStartTargetResolver::IsKnownTarget( "" ) );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a value that names no cook target is reported and ignored, the next source is taken" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "--cook-target vulkan" ) );

        ASSERT_TRUE( resolver.Resolve( registry, "", "bogus" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "startCookTarget" ) && HasNote( resolver, "bogus" ) );

        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "ogrenext" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && !resolver.IsFallback() );

        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "bogus" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 2 == resolver.GetNotes().size() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a target without a registered backend opens on the other one, with a note that names the target and the reason" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && &ogre == resolver.GetBackend() && resolver.IsFallback() && "ogrenext" == resolver.GetRequestedTarget() );
        ASSERT_TRUE( 1 == resolver.GetNotes().size() && HasNote( resolver, "ogrenext" ) && HasNote( resolver, "no stage backend is registered" ) && HasNote( resolver, "opens on ogre" ) );

        // the setting has the same fallback
        ASSERT_TRUE( resolver.Resolve( registry, "", "ogrenext" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.IsFallback() && 1 == resolver.GetNotes().size() );

        // a new Resolve() starts afresh
        ASSERT_TRUE( resolver.Resolve( registry, "ogre", "" ) );
        ASSERT_TRUE( !resolver.IsFallback() && resolver.GetNotes().empty() );
        ASSERT_TRUE( registry.Unregister( ogre ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a backend that cannot make windows gives way to the other one with its reason; with none usable the start fails with the message of the design" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.IsFallback() && HasNote( resolver, "switched off" ) && HasNote( resolver, "Test ogrenext" ) );

        // the other way round
        ogre.SetUsable( false );
        ogrenext.SetUsable( true );
        ASSERT_TRUE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && resolver.IsFallback() && "ogre" == resolver.GetRequestedTarget() );

        ogrenext.SetUsable( false );
        ASSERT_FALSE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( resolver.GetTarget().IsNULLOrEmpty() && GUCEF_NULL == resolver.GetBackend() );
        ASSERT_TRUE( "no stage backend is usable (AssetWorkbenchStageOGRE and AssetWorkbenchStageOGRENEXT did not load or lack their window and GUI plugins; see the log)" == resolver.GetProblem() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );

        CWorkbenchStageBackendRegistry empty;
        ASSERT_FALSE( resolver.Resolve( empty, "ogre", "" ) );
        ASSERT_TRUE( resolver.GetProblem().HasSubstr( "no stage backend is usable" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a capture is made by the backend of its target or not at all, and the settings do not apply to it" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_FALSE( resolver.Resolve( registry, "ogrenext", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( resolver.GetProblem().HasSubstr( "ogrenext" ) >= 0 && resolver.GetProblem().HasSubstr( "switched off" ) >= 0 && GUCEF_NULL == resolver.GetBackend() );
        ASSERT_TRUE( resolver.Resolve( registry, "", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && !resolver.IsFallback() );
        ogrenext.SetUsable( true );
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBackendOfWindow( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Registry: the backend of a window is the one whose window backend made it (the GRAPHICS_API of the window); another window and no window have none" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        GUI::TWindowContextPtr ogreWindow( GUCEF_NEW CTestStageWindow( "TestLine-ogre" ) );
        GUI::TWindowContextPtr nextWindow( GUCEF_NEW CTestStageWindow( "TestLine-ogrenext" ) );
        GUI::TWindowContextPtr plainWindow( GUCEF_NEW CTestStageWindow( "None" ) );
        GUI::TWindowContextPtr unknownWindow( GUCEF_NEW CTestStageWindow( "" ) );
        ASSERT_TRUE( &ogre == registry.TryGetForWindow( ogreWindow ) );
        ASSERT_TRUE( &ogrenext == registry.TryGetForWindow( nextWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( plainWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( unknownWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( GUI::TWindowContextPtr() ) );
        ASSERT_TRUE( registry.Unregister( ogrenext ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( nextWindow ) && &ogre == registry.TryGetForWindow( ogreWindow ) );
        ASSERT_TRUE( registry.Unregister( ogre ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAppCookTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Command line: --cook-target is read as it is given, also a value that names no cook target; it needs its value" )
    try
    {
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target", "ogrenext", "--renderer", "OpenGL" };
            CWorkbenchApp app( 5, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() );
            ASSERT_TRUE( "ogrenext" == app.GetCookTarget() && "OpenGL" == app.GetRenderer() && app.GetOpenLocations().empty() );
        }
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target", "vulkan" };
            CWorkbenchApp app( 3, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() && "vulkan" == app.GetCookTarget() );
        }
        {
            const char* arguments[] = { "AssetWorkbench" };
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() && app.GetCookTarget().IsNULLOrEmpty() );
        }
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target" };
            CWorkbenchApp app( 2, const_cast< char** >( arguments ) );
            ASSERT_FALSE( app.ParseCommandLine() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: startCookTarget is ogre by default, read from the section AssetWorkbench, written back, and a value that names no cook target is kept but not taken" )
    try
    {
        const char* arguments[] = { "AssetWorkbench" };
        {
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( "ogre" == app.GetStartCookTarget() );

            CORE::CDataNode saved;
            ASSERT_TRUE( app.SaveConfig( saved ) );
            const CORE::CDataNode* section = saved.FindChild( "AssetWorkbench" );
            ASSERT_TRUE( GUCEF_NULL != section && "ogre" == section->GetAttributeValueOrChildValueByName( "startCookTarget" ).AsString( "", true ) );

            ASSERT_TRUE( app.SetStartCookTarget( " OgreNext " ) && "ogrenext" == app.GetStartCookTarget() );
            ASSERT_FALSE( app.SetStartCookTarget( "vulkan" ) || app.SetStartCookTarget( "" ) );
            ASSERT_TRUE( "ogrenext" == app.GetStartCookTarget() );
            CORE::CDataNode changed;
            ASSERT_TRUE( app.SaveConfig( changed ) );
            ASSERT_TRUE( "ogrenext" == changed.FindChild( "AssetWorkbench" )->GetAttributeValueOrChildValueByName( "startCookTarget" ).AsString( "", true ) );
        }
        {
            CORE::CDataNode config;
            CORE::CDataNode* section = config.Structure( "AssetWorkbench", '/' );
            section->SetAttribute( "startCookTarget", "ogrenext" );
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.LoadConfig( config ) );
            ASSERT_TRUE( "ogrenext" == app.GetStartCookTarget() );

            // the way back: what was written is read again
            CORE::CDataNode written;
            ASSERT_TRUE( app.SaveConfig( written ) );
            CWorkbenchApp again( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( again.LoadConfig( written ) && "ogrenext" == again.GetStartCookTarget() );
        }
        {
            // an unknown value is kept as it is and ignored when the target is chosen
            CORE::CDataNode config;
            config.Structure( "AssetWorkbench", '/' )->SetAttribute( "startCookTarget", "bogus" );
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.LoadConfig( config ) && "bogus" == app.GetStartCookTarget() );
            CTestStageBackend ogre( "ogre", true );
            CWorkbenchStageBackendRegistry registry;
            ASSERT_TRUE( registry.Register( ogre ) );
            CWorkbenchStartTargetResolver resolver;
            ASSERT_TRUE( resolver.Resolve( registry, app.GetCookTarget(), app.GetStartCookTarget() ) );
            ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "bogus" ) );
            ASSERT_TRUE( registry.Unregister( ogre ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestRecordingBackends( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test backend: two instances stand for the cook targets ogre and ogrenext, answer what the test sets and record what they are asked" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) && 2 == registry.GetBackendCount() );
        ASSERT_TRUE( &ogre == registry.TryGet( "ogre" ) && &ogrenext == registry.TryGet( "ogrenext" ) && &ogre == registry.TryGetDefault() );
        ASSERT_TRUE( "Test ogre" == ogre.GetDisplayName() && "Test ogrenext" == ogrenext.GetDisplayName() );
        ASSERT_TRUE( "TestLine-ogre" == ogre.GetWindowBackendName() && "TestGui-ogrenext" == ogrenext.GetGuiDriverName() );

        // the usability is the answer of each instance, and every question is counted
        CORE::CString problem;
        ASSERT_TRUE( ogre.CheckUsable( STAGEUSE_WINDOWS, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_FALSE( ogrenext.CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "switched off" ) >= 0 );
        ogrenext.SetUsable( true );
        ASSERT_TRUE( ogrenext.CheckUsable( STAGEUSE_WINDOWS, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == ogre.GetUsableChecks() && 2 == ogrenext.GetUsableChecks() );

        // the capabilities of one instance are not those of the other
        ogrenext.Capabilities().Clear();
        ogre.Capabilities().SetAll();
        ASSERT_FALSE( ogre.GetCapabilities() == ogrenext.GetCapabilities() );

        // the settings of the shadows and the callbacks of the frames reach the instance they were given to
        ogre.SetShadowTextureFormat( STAGESHADOWFORMAT_FLOAT32_R );
        ogre.SetShadowCasterDepthBias( 0.25f, 1.5f );
        ASSERT_TRUE( STAGESHADOWFORMAT_FLOAT32_R == ogre.GetLastShadowFormat() && 0.25f == ogre.GetLastConstantBias() && 1.5f == ogre.GetLastSlopeBias() );
        ASSERT_TRUE( STAGESHADOWFORMAT_DEPTH16 == ogrenext.GetLastShadowFormat() );

        class CCounter : public CIStageFrameCallback
        {
            public:
            CCounter( void ) : CIStageFrameCallback() {}
            virtual void OnStageFrameStarted( Float32 ) GUCEF_VIRTUAL_OVERRIDE {}
        } counter;
        ogre.AddFrameCallback( &counter );
        ogre.AddFrameCallback( &counter );
        ogrenext.AddFrameCallback( &counter );
        ASSERT_TRUE( 2 == ogre.GetFrameCallbackCount() && 1 == ogrenext.GetFrameCallbackCount() );
        ogre.RemoveFrameCallback( &counter );
        ASSERT_TRUE( 1 == ogre.GetFrameCallbackCount() );
        ASSERT_FALSE( ogre.DrawFrame( GUI::TWindowContextPtr(), counter ) );
        ASSERT_TRUE( 1 == ogre.GetFramesRequested() && 0 == ogrenext.GetFramesRequested() );

        // a stage is not made: the instance counts the request and answers NULL
        ASSERT_TRUE( GUCEF_NULL == ogrenext.CreateStage( "NoStage" ) && 1 == ogrenext.GetStagesRequested() && 0 == ogre.GetStagesRequested() );

        // what the neutral code takes from a backend is the answer of an empty line
        ASSERT_FALSE( ogre.GetResourceLocations().IsAvailable() );
        CStageDecodedImage image;
        ASSERT_FALSE( ogre.GetImageDecoder().Read( "none.png", image, problem ) );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStartTargetOrder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Start target: the target that is chosen does not depend on the order in which the two backends registered, and the default backend is the one of ogre" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", true );
        CWorkbenchStartTargetResolver resolver;
        {
            CWorkbenchStageBackendRegistry registry;
            ASSERT_TRUE( registry.Register( ogrenext ) && registry.Register( ogre ) );
            ASSERT_TRUE( &ogre == registry.TryGetDefault() );
            ASSERT_TRUE( resolver.Resolve( registry, "", "" ) && "ogre" == resolver.GetTarget() && !resolver.IsFallback() );
            ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "" ) && "ogrenext" == resolver.GetTarget() );
            CORE::CString::StringVector targets;
            registry.GetTargets( targets );
            ASSERT_TRUE( 2 == targets.size() && "ogrenext" == targets[ 0 ] && "ogre" == targets[ 1 ] );
            ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
        }
        {
            CWorkbenchStageBackendRegistry registry;
            ASSERT_TRUE( registry.Register( ogrenext ) );
            ASSERT_TRUE( &ogrenext == registry.TryGetDefault() );
            // a request for the target that has no backend gets the other, and the default resource locations come from the backend that is there
            ASSERT_TRUE( resolver.Resolve( registry, "ogre", "" ) && "ogrenext" == resolver.GetTarget() && resolver.IsFallback() );
            ASSERT_TRUE( &registry.GetDefaultResourceLocations() == &ogrenext.GetResourceLocations() );
            ASSERT_TRUE( registry.Unregister( ogrenext ) );
            ASSERT_TRUE( GUCEF_NULL == registry.TryGetDefault() && !registry.GetDefaultResourceLocations().IsAvailable() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

static void
TestTargetWindowsWithoutLine( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Target windows: a window of a target without a backend, one whose backend cannot make windows and one whose window backend does not exist is not opened, says why and leaves nothing open" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        CAssetMounter mounter( ogre.GetResourceLocations() );
        ASSERT_TRUE( registry.Register( ogre ) );
        CWorkbenchTargetWindowSet windows( registry, mounter );
        CORE::CString problem;

        ASSERT_TRUE( GUCEF_NULL == windows.Show( "ogrenext", CORE::CString::Empty, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && problem.HasSubstr( "ogrenext" ) >= 0 );

        ASSERT_TRUE( registry.Register( ogrenext ) );
        problem.Clear();
        ASSERT_TRUE( GUCEF_NULL == windows.Show( "ogrenext", CORE::CString::Empty, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && problem.HasSubstr( "switched off" ) >= 0 );

        // usable on paper, but the test window backend is not one of the window manager
        ogrenext.SetUsable( true );
        problem.Clear();
        ASSERT_TRUE( GUCEF_NULL == windows.Show( "ogrenext", CORE::CString::Empty, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == windows.GetCount() && 0 == windows.GetCountForTarget( "ogrenext" ) && 0 == windows.Update() );
        ASSERT_TRUE( 0 == windows.CloseTarget( "ogrenext" ) );
        ASSERT_TRUE( 0 == ogrenext.GetStagesRequested() );

        // a window that was never opened is closed without harm and has no state to give
        CWorkbenchTargetWindow closed( registry, mounter, "closed" );
        ASSERT_FALSE( closed.IsOpen() );
        ASSERT_TRUE( closed.GetCookTarget().IsNULLOrEmpty() && !closed.IsAssetLoaded() && !closed.IsLinkCamera() );
        ASSERT_FALSE( closed.SwitchTarget( "nothing", problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        closed.Close();
        ASSERT_FALSE( closed.IsOpen() );

        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCapturePassRefusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capture pass: a capture for a target that has no backend, one that cannot capture and one whose window backend does not exist is refused with the reason and leaves no window open; the target of the capture of the application and the empty target give that capture" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CTestStageBackend ogrenext( "ogrenext", true );
        ogrenext.SetCapturesUsable( false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) );
        CAssetCapture own( GUI::TWindowContextPtr(), ogre );

        CWorkbenchCapturePass pass( registry, &own, 256 );
        CORE::CString problem;

        // the target of the capture of the application, in any letter case, and no target at all: that capture, no hidden window
        ASSERT_TRUE( pass.Open( CORE::CString::Empty, problem ) && &own == pass.GetCapture() && "ogre" == pass.GetCookTarget() && !pass.IsHiddenWindowOpen() );
        ASSERT_TRUE( pass.Open( "OGRE", problem ) && &own == pass.GetCapture() && !pass.IsHiddenWindowOpen() );
        pass.Close();
        ASSERT_TRUE( GUCEF_NULL == pass.GetCapture() && pass.GetCookTarget().IsNULLOrEmpty() );

        // a target without a backend: never another target's render
        ASSERT_FALSE( pass.Open( "ogrenext", problem ) );
        ASSERT_TRUE( CWorkbenchCapturePass::MakeNotLoadedProblem( "ogrenext", CORE::CString::Empty ) == problem && "target ogrenext is not loaded in this workbench" == problem );
        ASSERT_TRUE( GUCEF_NULL == pass.GetCapture() && !pass.IsHiddenWindowOpen() );

        // a backend that cannot capture says what is missing
        ASSERT_TRUE( registry.Register( ogrenext ) );
        ASSERT_FALSE( pass.Open( "ogrenext", problem ) );
        ASSERT_TRUE( problem.HasSubstr( "target ogrenext is not loaded in this workbench: " ) == 0 && problem.HasSubstr( "makes no captures" ) >= 0 );
        ASSERT_TRUE( GUCEF_NULL == pass.GetCapture() && !pass.IsHiddenWindowOpen() );

        // usable on paper, but the test window backend is not one of the window manager
        ogrenext.SetCapturesUsable( true );
        ASSERT_FALSE( pass.Open( "ogrenext", problem ) );
        ASSERT_TRUE( problem.HasSubstr( "TestLine-ogrenext" ) >= 0 );
        ASSERT_TRUE( GUCEF_NULL == pass.GetCapture() && !pass.IsHiddenWindowOpen() && 0 == ogrenext.GetStagesRequested() );

        // without a capture of the application every target needs a window of its own
        CWorkbenchCapturePass bare( registry, GUCEF_NULL, 256 );
        ASSERT_FALSE( bare.Open( CORE::CString::Empty, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( bare.Open( "ogre", problem ) );

        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothCookTargetSetting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth settings: the cook target is empty by default, is written only when it is set, comes back in lower case and is kept when a file does not name it" )
    try
    {
        CPhotoboothSettings settings;
        ASSERT_TRUE( settings.cookTarget.IsNULLOrEmpty() );
        CORE::CDataNode tree;
        ASSERT_TRUE( settings.SaveConfig( tree ) );
        const CORE::CDataNode* section = tree.FindChild( CPhotoboothSettings::ConfigSectionName );
        ASSERT_TRUE( GUCEF_NULL != section && "none" == section->GetAttributeValueOrChildValueByName( "cookTarget" ).AsString( "none", true ) );

        settings.cookTarget = "ogrenext";
        CORE::CDataNode withTarget;
        ASSERT_TRUE( settings.SaveConfig( withTarget ) );
        section = withTarget.FindChild( CPhotoboothSettings::ConfigSectionName );
        ASSERT_TRUE( GUCEF_NULL != section && "ogrenext" == section->GetAttributeValueOrChildValueByName( "cookTarget" ).AsString( "none", true ) );

        CPhotoboothSettings read;
        CORE::CString reason;
        ASSERT_TRUE( read.Load( withTarget, reason ) && "ogrenext" == read.cookTarget );

        CORE::CDataNode upper;
        ASSERT_TRUE( settings.SaveConfig( upper ) );
        upper.FindChild( CPhotoboothSettings::ConfigSectionName )->SetAttribute( "cookTarget", CORE::CString( "OgreNext" ) );
        CPhotoboothSettings readUpper;
        ASSERT_TRUE( readUpper.Load( upper, reason ) && "ogrenext" == readUpper.cookTarget );

        // a file that does not name the target keeps the target the settings had
        CPhotoboothSettings keep;
        keep.cookTarget = "ogre";
        ASSERT_TRUE( keep.Load( tree, reason ) && "ogre" == keep.cookTarget );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestThumbnailNamesPerTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Thumbnails: the cache files of the real and of the automatic thumbnails of the two targets are distinct, those of ogre keep their names, and the store answers for its own target only" )
    try
    {
        const CORE::CString ogre = CThumbnailProvider::MakeCacheFileName( "abc", 64, "ogre" );
        const CORE::CString next = CThumbnailProvider::MakeCacheFileName( "abc", 64, "ogrenext" );
        ASSERT_TRUE( ogre == CThumbnailProvider::MakeCacheFileName( "abc", 64 ) && ogre != next );
        ASSERT_TRUE( next == CThumbnailProvider::MakeCacheFileName( "abc", 64, "OgreNext" ) );
        ASSERT_TRUE( CAutoThumbnailStore::MakeFileName( "abc", 64 ) == CAutoThumbnailStore::MakeFileName( "abc", 64, "ogre" ) );
        ASSERT_TRUE( CAutoThumbnailStore::MakeFileName( "abc", 64, "ogre" ) != CAutoThumbnailStore::MakeFileName( "abc", 64, "ogrenext" ) );
        ASSERT_TRUE( CAutoThumbnailStore::IsAutoFileName( CAutoThumbnailStore::MakeFileName( "abc", 64, "ogrenext" ) ) );

        const CORE::CString folder = MakeCleanTestDir( "thumbnail_targets" );
        CAutoThumbnailStore store;
        store.SetFolder( folder );
        store.SetCookTarget( "OgreNext" );
        ASSERT_TRUE( "ogrenext" == store.GetCookTarget() );
        ASSERT_TRUE( WriteTestFile( folder + "/" + CAutoThumbnailStore::MakeFileName( "abc", 64, "ogrenext" ), "x" ) );
        ASSERT_TRUE( store.Has( "abc", 64 ) );
        store.SetCookTarget( "ogre" );
        ASSERT_FALSE( store.Has( "abc", 64 ) );
        store.SetCookTarget( "ogrenext" );
        ASSERT_FALSE( store.HasRealThumbnail( "abc", 64 ) );
        ASSERT_TRUE( WriteTestFile( folder + "/" + next, "x" ) );
        ASSERT_TRUE( store.HasRealThumbnail( "abc", 64 ) );
        store.SetCookTarget( "ogre" );
        ASSERT_FALSE( store.HasRealThumbnail( "abc", 64 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchTargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageBackend" );

    TestStartTargetChoice();
    TestBackendOfWindow();
    TestAppCookTarget();
    TestRecordingBackends();
    TestStartTargetOrder();
    TestTargetWindowsWithoutLine();
    TestCapturePassRefusals();
    TestPhotoboothCookTargetSetting();
    TestThumbnailNamesPerTarget();
}

/*-------------------------------------------------------------------------*/
