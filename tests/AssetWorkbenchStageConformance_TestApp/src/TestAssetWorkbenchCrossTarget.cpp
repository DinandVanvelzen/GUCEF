/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#include "gucefASSETSTORE.h"
#include "AssetConverterLib.h"
#include "AssetStoreConverterHook.h"

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#include "AssetWorkbenchLib_CWorkbenchTargetWindow.h"
#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#include "AssetWorkbenchLib_COrbitController.h"
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CThumbnailProvider.h"
#include "AssetWorkbenchLib_CPhotoboothCommandLine.h"
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#include "AssetWorkbenchLib_CPhotoboothFiles.h"
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#include "AssetWorkbenchLib_CCookedOutputResolver.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestAssetWorkbenchConformance.h"
#include "TestAssetWorkbenchAssets.h"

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A frame callback that does nothing: the frame is drawn for the callbacks the backend holds, those of the target windows */
class CTargetFrameIdle : public CIStageFrameCallback
{
    public:

    CTargetFrameIdle( void ) : CIStageFrameCallback() {}

    virtual void OnStageFrameStarted( Float32 ) GUCEF_VIRTUAL_OVERRIDE {}
};

/** The usable targets and a folder with a model of the tests, mounted, for the cases of the target windows */
class CTargetWindowFixture
{
    public:

    CWorkbenchStageBackendRegistry& registry;
    CAssetMounter mounter;
    CORE::CString::StringVector targets;
    CORE::CString dir;
    bool mounted;

    CTargetWindowFixture( const CORE::CString& name )
        : registry( CWorkbenchGlobal::Instance()->GetStageBackendRegistry() ), mounter(), targets(), dir(), mounted( false )
    {GUCEF_TRACE;

        CORE::CString::StringVector registered;
        GetRegisteredTestTargets( registered );
        for ( UInt32 i=0; i<registered.size(); ++i )
        {
            CORE::CString problem;
            CIWorkbenchStageBackend* backend = registry.TryGet( registered[ i ] );
            if ( GUCEF_NULL != backend && backend->CheckUsable( STAGEUSE_WINDOWS, problem ) && !backend->GetGuiDriverName().IsNULLOrEmpty() )
                targets.push_back( registered[ i ] );
        }
        dir = MakeCleanTestDir( name );
        mounted = WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && mounter.Mount( "xtw", dir );
    }

    ~CTargetWindowFixture()
    {GUCEF_TRACE;

        mounter.UnmountAll();
    }

    void Settings( CWorkbenchTargetWindowSet& windows ) const
    {GUCEF_TRACE;

        GUI::CVideoSettings settings;
        settings.SetResolution( 640, 400, 32 );
        settings.SetFullscreenState( false );
        settings.SetVSyncState( false );
        settings.SetRenderer( GetTestRenderer() );
        settings.SetFrequency( TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() ? 0 : 60 );
        windows.SetWindowSettings( settings, TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() );
        windows.SetInputEnabled( false );
    }
};

/** Draws frames of the window, so that its stage renders what it holds */
bool
DrawTargetFrames( CWorkbenchTargetWindow& window, UInt32 count )
{GUCEF_TRACE;

    // a window whose line could not be built has no backend
    CIWorkbenchStageBackend* backend = window.GetBackend();
    if ( GUCEF_NULL == backend )
        return false;
    CTargetFrameIdle idle;
    for ( UInt32 i=0; i<count; ++i )
        if ( !backend->DrawFrame( window.GetWindow(), idle ) )
            return false;
    return true;
}

bool
SamePicture( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{GUCEF_TRACE;

    if ( a.IsNULL() || b.IsNULL() || a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() )
        return false;
    const UInt8* x = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* y = static_cast< const UInt8* >( b->GetDataPtr() );
    const size_t total = (size_t) a->GetPixelCount() * 4;
    size_t different = 0;
    for ( size_t i=0; i<total; ++i )
        if ( x[ i ] != y[ i ] )
            ++different;
    if ( 0 != different )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SamePicture: " << (UInt64) different << " of " << (UInt64) total << " bytes differ" );
    return 0 == different;
}

bool
SameCamera( const COrbitController::SCameraState& a, const COrbitController::SCameraState& b )
{GUCEF_TRACE;

    return fabsf( a.yaw - b.yaw ) < 0.0001f && fabsf( a.pitch - b.pitch ) < 0.0001f && fabsf( a.distance - b.distance ) < 0.0001f &&
           fabsf( a.target.x - b.target.x ) < 0.0001f && fabsf( a.target.y - b.target.y ) < 0.0001f && fabsf( a.target.z - b.target.z ) < 0.0001f;
}

}

static void
TestBackendsRegistered( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: every stage backend that the test bootstrap file loaded is registered under its own cook target, with its own window backend and GUI driver; one that cannot be used says what is missing" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        ASSERT_TRUE( !targets.empty() && targets.size() == registry.GetBackendCount() );

        CORE::CString::StringSet windowBackends;
        CORE::CString::StringSet guiDrivers;
        UInt32 usableTargets = 0;
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CIWorkbenchStageBackend* backend = registry.TryGet( targets[ i ] );
            ASSERT_TRUE( GUCEF_NULL != backend && targets[ i ] == backend->GetCookTarget() );
            ASSERT_TRUE( !backend->GetDisplayName().IsNULLOrEmpty() && !backend->GetWindowBackendName().IsNULLOrEmpty() && !backend->GetGuiDriverName().IsNULLOrEmpty() );
            ASSERT_TRUE( windowBackends.end() == windowBackends.find( backend->GetWindowBackendName() ) && guiDrivers.end() == guiDrivers.find( backend->GetGuiDriverName() ) );
            windowBackends.insert( backend->GetWindowBackendName() );
            guiDrivers.insert( backend->GetGuiDriverName() );

            CORE::CString problem;
            if ( backend->CheckUsable( STAGEUSE_WINDOWS, problem ) )
            {
                // the window backend of the line is registered in the window manager of the GUI
                ASSERT_FALSE( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( backend->GetWindowBackendName() ).IsNULL() );
                ++usableTargets;
            }
            else
            {
                // a line that lacks its window backend, GUI driver or render system is registered and says which
                ASSERT_FALSE( problem.IsNULLOrEmpty() );
            }
        }
        ASSERT_TRUE( usableTargets > 0 );
        ASSERT_TRUE( GUCEF_NULL != registry.TryGetDefault() );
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
TestRenderSystemPair( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: every line draws with the renderer that the environment chose for it (GUCEF_TEST_OGRE_RENDERER, GUCEF_TEST_OGRENEXT_RENDERER), also when the lines have different ones, and the lines keep them after the windows of the other line were made" )
    try
    {
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        const CORE::CString before = GetTestTarget();

        CORE::CString::StringSet active;
        UInt32 checked = 0;
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CORE::CString problem;
            CIWorkbenchStageBackend* backend = registry.TryGet( targets[ i ] );
            if ( GUCEF_NULL == backend || !backend->CheckUsable( STAGEUSE_WINDOWS, problem ) )
                continue;
            ASSERT_TRUE( SetTestTarget( targets[ i ] ) );
            ASSERT_FALSE( GetMainTestWindow().IsNULL() );

            // the render system of a line is the one of its first window; later windows of the line (also those of the target windows
            // and the captures, which ask for the renderer of the test settings) are made on it
            const CORE::CString asked = GetTestRendererOfTarget( targets[ i ] );
            const CORE::CString name = backend->GetActiveRendererName();
            const bool wantsVulkan = asked.Equals( "Vulkan", false );
            ASSERT_TRUE( name.HasSubstr( wantsVulkan ? "Vulkan" : "OpenGL" ) >= 0 );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Cross target: the cook target " << targets[ i ] << " draws with \"" << name << "\" (asked for " << asked << ")" );
            active.insert( targets[ i ] + "=" + name );
            ++checked;
        }
        ASSERT_TRUE( checked > 0 && active.size() == checked );

        // both lines in one process: the second line's window did not change the render system of the first
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CIWorkbenchStageBackend* backend = registry.TryGet( targets[ i ] );
            if ( GUCEF_NULL == backend )
                continue;
            const CORE::CString name = backend->GetActiveRendererName();
            if ( !name.IsNULLOrEmpty() )
                ASSERT_TRUE( active.end() != active.find( targets[ i ] + "=" + name ) );
        }
        SetTestTarget( before );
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
TestSecondBackendRefused( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a second backend for a cook target that has one is refused and the registered backend stays" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        ASSERT_TRUE( !targets.empty() );
        CIWorkbenchStageBackend* registered = registry.TryGet( targets[ 0 ] );
        ASSERT_TRUE( GUCEF_NULL != registered );
        ASSERT_FALSE( registry.Register( *registered ) );
        ASSERT_TRUE( registered == registry.TryGet( targets[ 0 ] ) && targets.size() == registry.GetBackendCount() );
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
TestStartTargetOfLoadedBackends( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: the start target is the one asked for when its backend is loaded, and the other loaded one, with a note, when it is not" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        ASSERT_TRUE( !targets.empty() );
        CWorkbenchStartTargetResolver resolver;
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CORE::CString problem;
            if ( !registry.TryGet( targets[ i ] )->CheckUsable( STAGEUSE_WINDOWS, problem ) )
                continue;
            ASSERT_TRUE( resolver.Resolve( registry, targets[ i ], "" ) );
            ASSERT_TRUE( targets[ i ] == resolver.GetTarget() && !resolver.IsFallback() && resolver.GetNotes().empty() );
        }

        // a target of the workbench whose backend is not loaded falls back to a loaded one
        const char* const known[] = { "ogre", "ogrenext" };
        for ( UInt32 i=0; i<2; ++i )
        {
            if ( GUCEF_NULL != registry.TryGet( known[ i ] ) )
                continue;
            ASSERT_TRUE( resolver.Resolve( registry, known[ i ], "" ) );
            ASSERT_TRUE( resolver.IsFallback() && 1 == resolver.GetNotes().size() && known[ i ] == resolver.GetRequestedTarget() );
            ASSERT_FALSE( resolver.Resolve( registry, known[ i ], "", STAGEUSE_WINDOWS, false ) );
        }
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
TestUnusableTargetIsNotOffered( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a target whose backend cannot be used for windows is not chosen as the start target, with a note that names the reason, and is refused when there is no fallback" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        CWorkbenchStartTargetResolver resolver;
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CORE::CString problem;
            if ( registry.TryGet( targets[ i ] )->CheckUsable( STAGEUSE_WINDOWS, problem ) )
                continue;
            ASSERT_FALSE( resolver.Resolve( registry, targets[ i ], "", STAGEUSE_WINDOWS, false ) );
            // another loaded target that can be used takes its place
            bool otherUsable = false;
            for ( UInt32 j=0; j<targets.size(); ++j )
            {
                CORE::CString otherProblem;
                otherUsable = otherUsable || ( j != i && registry.TryGet( targets[ j ] )->CheckUsable( STAGEUSE_WINDOWS, otherProblem ) );
            }
            if ( otherUsable )
            {
                ASSERT_TRUE( resolver.Resolve( registry, targets[ i ], "" ) );
                ASSERT_TRUE( resolver.IsFallback() && targets[ i ] != resolver.GetTarget() && !resolver.GetNotes().empty() );
            }
        }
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
TestCapabilitiesDecideModesAndTools( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: for every registered target the modes, display modes and tools that need a capability are offered exactly when its backend has the capability, and the answers name the target and the capability" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        ASSERT_FALSE( targets.empty() );
        const char* const modes[] = { "catalog", "import", "photobooth", "animator", "rigging", "effects" };
        const char* const tools[] = { "session_info", "view_capture", "mode_set", "rig_edit", "rig_pose_test", "rig_inspect", "clip_preview", "clip_generate" };
        for ( UInt32 t=0; t<targets.size(); ++t )
        {
            CIWorkbenchStageBackend* backend = registry.TryGet( targets[ t ] );
            ASSERT_TRUE( GUCEF_NULL != backend );
            for ( UInt32 i=0; i<sizeof( modes ) / sizeof( modes[ 0 ] ); ++i )
            {
                CStageCapabilities::ECapability needed = CStageCapabilities::CAPABILITY_COUNT;
                const bool needsOne = CWorkbenchCapabilityGate::GetWorkspaceRequirement( modes[ i ], needed );
                CORE::CString message;
                const bool offered = CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, modes[ i ], message );
                ASSERT_TRUE( offered == ( !needsOne || backend->GetCapabilities().Has( needed ) ) );
                ASSERT_TRUE( offered == message.IsNULLOrEmpty() );
                if ( !offered )
                    ASSERT_TRUE( message.HasSubstr( targets[ t ] ) >= 0 && message.HasSubstr( CStageCapabilities::GetName( needed ) ) >= 0 );
            }
            for ( UInt32 i=0; i<sizeof( tools ) / sizeof( tools[ 0 ] ); ++i )
            {
                CStageCapabilities::ECapability needed = CStageCapabilities::CAPABILITY_COUNT;
                const bool needsOne = CWorkbenchCapabilityGate::GetToolRequirement( tools[ i ], needed );
                CORE::CDataNode arguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                CORE::CString message;
                const bool runs = CWorkbenchCapabilityGate::CheckToolCall( backend, &registry, tools[ i ], arguments, message );
                ASSERT_TRUE( runs == ( !needsOne || backend->GetCapabilities().Has( needed ) ) );
                if ( !runs )
                    ASSERT_TRUE( message.HasSubstr( targets[ t ] ) >= 0 && message.HasSubstr( CStageCapabilities::GetName( needed ) ) >= 0 );
            }

            // a call for another target: one that is loaded has no window in this workbench yet, one that is not loaded is said not to be
            for ( UInt32 o=0; o<targets.size(); ++o )
            {
                CORE::CDataNode arguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                arguments.SetAttribute( "cookTarget", targets[ o ] );
                CORE::CString message;
                const bool runs = CWorkbenchCapabilityGate::CheckToolCall( backend, &registry, "session_info", arguments, message );
                ASSERT_TRUE( runs == ( o == t ) );
                ASSERT_TRUE( runs || message.HasSubstr( "has no window" ) >= 0 );
            }
            CORE::CDataNode unloaded( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            unloaded.SetAttribute( "cookTarget", "nosuchtarget" );
            CORE::CString message;
            ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( backend, &registry, "view_capture", unloaded, message ) );
            ASSERT_TRUE( "target nosuchtarget is not loaded in this workbench" == message );
        }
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

static void
TestTargetWindowToggle( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a target window toggled ogre -> ogrenext -> ogre keeps its asset, camera, view and display mode, is a new line every time and, back on the first target, draws the same picture as before" )
    try
    {
        CTargetWindowFixture fixture( "xtw_toggle" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.size() < 2 )
            GUCEF_TESTFW_SKIP( "fewer than two cook targets can make windows" );
        const CORE::CString first = fixture.targets[ 0 ];
        const CORE::CString second = fixture.targets[ 1 ];

        CWorkbenchTargetWindowSet windows( fixture.registry, fixture.mounter );
        fixture.Settings( windows );
        CORE::CString problem;
        CWorkbenchTargetWindow* window = windows.Show( first, "xtw/model.gltf", problem );
        ASSERT_TRUE( GUCEF_NULL != window && window->IsOpen() && first == window->GetCookTarget() );
        if ( GUCEF_NULL == window )
            return;
        ASSERT_TRUE( "xtw/model.gltf" == window->GetShownPath() && 1 == window->GetBuildCount() && 1 == windows.GetCount() );
        const bool loadedOnFirst = window->IsAssetLoaded();


        // a camera of the user, a view and a display mode
        COrbitController::SVector3 aim;
        aim.x = 0.25f; aim.y = 0.5f; aim.z = 0.0f;
        window->GetController().SetTarget( aim );
        window->GetController().SetAngles( 0.7f, 0.3f );
        window->GetController().SetDistance( 7.5f );
        window->SetDisplayMode( CModelView::DISPLAYMODE_WIREFRAME );
        const COrbitController::SCameraState camera = window->GetController().GetState();
        ASSERT_TRUE( DrawTargetFrames( *window, 12 ) );
        IMAGE::TPixelMapPtr before;
        ASSERT_TRUE( window->GetStage()->ReadPixels( before ) && !before.IsNULL() );

        // the other line: the same window state on its own platform window
        ASSERT_TRUE( window->SwitchTarget( second, problem ) );
        ASSERT_TRUE( window->IsOpen() && second == window->GetCookTarget() && 2 == window->GetBuildCount() && 1 == windows.GetCount() );
        ASSERT_TRUE( "xtw/model.gltf" == window->GetShownPath() && CModelView::DISPLAYMODE_WIREFRAME == window->GetDisplayMode() );
        ASSERT_TRUE( SameCamera( camera, window->GetController().GetState() ) || !window->IsAssetLoaded() );
        ASSERT_TRUE( DrawTargetFrames( *window, 4 ) );
        IMAGE::TPixelMapPtr between;
        ASSERT_TRUE( window->GetStage()->ReadPixels( between ) && !between.IsNULL() );
        ASSERT_TRUE( between->GetWidthInPixels() > 0 && between->GetHeightInPixels() > 0 );

        // and back
        ASSERT_TRUE( window->SwitchTarget( first, problem ) );
        ASSERT_TRUE( first == window->GetCookTarget() && 3 == window->GetBuildCount() && "xtw/model.gltf" == window->GetShownPath() );
        ASSERT_TRUE( window->IsAssetLoaded() == loadedOnFirst && CModelView::DISPLAYMODE_WIREFRAME == window->GetDisplayMode() );
        if ( loadedOnFirst )
            ASSERT_TRUE( SameCamera( camera, window->GetController().GetState() ) );
        ASSERT_TRUE( DrawTargetFrames( *window, 12 ) );
        IMAGE::TPixelMapPtr after;
        ASSERT_TRUE( window->GetStage()->ReadPixels( after ) && !after.IsNULL() );
        ASSERT_TRUE( SamePicture( before, after ) );

        // a target that does not exist leaves the window where it was
        ASSERT_FALSE( window->SwitchTarget( "nothing", problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && window->IsOpen() && first == window->GetCookTarget() && 1 == windows.GetCount() );
        ASSERT_TRUE( DrawTargetFrames( *window, 2 ) );

        // a window that is asked to close goes with the next Update()
        ASSERT_TRUE( 0 == windows.Update() && 1 == windows.GetCount() );
        windows.CloseAll();
        ASSERT_TRUE( 0 == windows.GetCount() );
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

/** Gives the tests the event of a window context that its platform window sends when the user closes the window */
class CWindowCloseButton : public GUI::CWindowContext
{
    public:

    static void Press( GUI::CWindowContext& window )
    {GUCEF_TRACE;

        bool ( CORE::CNotifier::*notify )( const CORE::CEvent&, CORE::CICloneable* ) const = &CWindowCloseButton::NotifyObservers;
        ( window.*notify )( GUI::CWindowContext::WindowContextCloseRequestEvent, GUCEF_NULL );
    }
};

/**
 *  A store location with one pack whose model is cooked by the cookers of both lines, each into the cooked area of its target,
 *  mounted writable and enabled for both targets while an object lives. The plugins of the conversion are gone after Cook()
 */
class CCookedStoreFixture
{
    public:

    CCookedStoreFixture( void )
        : m_mounted( false )
        , m_configured( false )
    {GUCEF_TRACE;}

    ~CCookedStoreFixture()
    {GUCEF_TRACE;

        CORE::CString problem;
        if ( m_configured )
            ASSETSTORE::CAssetStoreGlobal::Instance()->ApplyRevisionConfiguration( CORE::CDataNode(), problem );
        if ( m_mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ArchiveName() );
    }

    static CORE::CString ModelPath( void ) { return "xtwstore/original/disk/Props/box.gltf"; }

    bool Cook( CORE::CString& problem )
    {GUCEF_TRACE;

        const CORE::CString dir = MakeCleanTestDir( "xtw_store" );
        m_mounted = WriteTestFile( dir + "/original/disk/Props/box.gltf", BuildTestGltf() ) &&
                    WriteTestPng( dir + "/original/disk/Props/checker.png", 16, 16 ) &&
                    VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( ArchiveName(), dir, VFS::CVFS::FileSystemArchiveTypeName, "xtwstore", true, false, dir );
        if ( !m_mounted )
        {
            problem = "the store cannot be mounted";
            return false;
        }

        CORE::CDataNode configuration( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* row = configuration.AddChild( "targets", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        row->SetAttribute( "targetId", "ogrenext" );
        row->SetAttribute( "enabled", true );
        m_configured = ASSETSTORE::CAssetStoreGlobal::Instance()->ApplyRevisionConfiguration( configuration, problem );
        if ( !m_configured )
            return false;

        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const char* const plugins[ 3 ] = { "assetpluginGLTF", "assetcookerOGRE", "assetcookerOGRENEXT" };
        bool loaded = true;
        for ( UInt32 p=0; p<3; ++p )
            loaded = ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ] + "_d", "crosstargetcook", true ) ||
                       pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ], "crosstargetcook", true )           ) && loaded;
        const bool cooked = loaded && Convert( problem );
        if ( !loaded )
            problem = "the plugins of the conversion are not there";
        pluginControl.UnloadPluginGroup( "crosstargetcook" );
        pluginControl.ClearMetaDataFromGroup( "crosstargetcook" );
        return cooked;
    }

    private:

    static CORE::CString ArchiveName( void ) { return "crosstarget/store"; }

    static bool Convert( CORE::CString& problem )
    {GUCEF_TRACE;

        ASSETSTORECONVERTER::CPipelineConverterHook hook;
        ASSETSTORECONVERTER::CConverterHookSettings settings = hook.GetSettings();
        settings.cookTargets.clear();
        settings.cookTargets.push_back( "ogre" );
        settings.cookTargets.push_back( "ogrenext" );
        hook.SetSettings( settings );

        ASSETSTORE::CAssetConversionRequest request;
        request.pack.m_packId = "Props";
        request.pack.m_sourceId = "disk";
        request.pack.m_title = "Props";
        request.pack.m_licence.m_licenceClass = "attribution";
        request.pack.m_licence.m_name = "CC BY 4.0";
        request.sourceVfsPath = "xtwstore/original/disk/Props";
        request.convertedVfsFolder = "xtwstore/intermediate/disk/Props";
        request.convertedPathPrefix = "intermediate/disk/Props";
        request.cookedVfsFolder = "xtwstore/gucef-ogre3d/disk/Props";
        request.cookedPathPrefix = "gucef-ogre3d";
        request.cookedResourcePath = "disk/Props";
        request.targetEntries.push_back( ASSETSTORE::CAssetConversionTargetEntry( "ogre", request.cookedVfsFolder, "gucef-ogre3d", "disk/Props" ) );
        request.targetEntries.push_back( ASSETSTORE::CAssetConversionTargetEntry( "ogrenext", "xtwstore/gucef-ogrenext/disk/Props", "gucef-ogrenext", "disk/Props" ) );

        ASSETSTORE::TAssetRecordVector assets;
        ASSETSTORE::CAssetRecord asset;
        asset.m_assetId = "asCrossTargetBox";
        asset.m_packId = "Props";
        asset.m_name = "box";
        asset.m_kind = "model";
        asset.m_sourceFormat = "gltf";
        asset.m_originalPath = "box.gltf";
        assets.push_back( asset );
        ASSETSTORE::CAssetConversionOutcome outcome;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, outcome ) && 0 == outcome.record.failedCount )
            return true;
        problem = "the conversion failed: " + outcome.message;
        return false;
    }

    bool m_mounted;
    bool m_configured;

    private:

    CCookedStoreFixture( const CCookedStoreFixture& src );                /**< not implemented */
    CCookedStoreFixture& operator=( const CCookedStoreFixture& src );     /**< not implemented */
};

/** The part, in 1/1000, of the pixels in the middle half of the pictures whose colours differ visibly */
UInt32
GetDifferentShare( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{GUCEF_TRACE;

    if ( a.IsNULL() || b.IsNULL() || a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() || a->GetWidthInPixels() < 4 || a->GetHeightInPixels() < 4 )
        return 0;
    const UInt8* x = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* y = static_cast< const UInt8* >( b->GetDataPtr() );
    const UInt32 width = a->GetWidthInPixels();
    const UInt32 height = a->GetHeightInPixels();
    size_t different = 0;
    size_t total = 0;
    for ( UInt32 v=height/4; v<height*3/4; ++v )
        for ( UInt32 u=width/4; u<width*3/4; ++u )
        {
            const size_t at = ( (size_t) v * width + u ) * 4;
            int difference = 0;
            for ( int c=0; c<3; ++c )
                difference += x[ at + c ] > y[ at + c ] ? x[ at + c ] - y[ at + c ] : y[ at + c ] - x[ at + c ];
            ++total;
            if ( difference > 24 )
                ++different;
        }
    return (UInt32) ( different * 1000 / total );
}

/** The picture of the stage of a target window after a few frames */
bool
ReadTargetPicture( CWorkbenchTargetWindow& window, IMAGE::TPixelMapPtr& picture )
{GUCEF_TRACE;

    return DrawTargetFrames( window, 8 ) && window.GetStage()->ReadPixels( picture ) && !picture.IsNULL();
}

/** Uses the toggle of the target in the tool bar of the window, as the user does */
bool
PickTarget( CWorkbenchTargetWindow& window, const CORE::CString& cookTarget )
{GUCEF_TRACE;

    GUI::CViewportForm* viewport = GUCEF_NULL != window.GetStageView() ? window.GetStageView()->GetViewport() : GUCEF_NULL;
    if ( GUCEF_NULL == viewport )
        return false;
    CIWorkbenchStageBackend* backend = CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( cookTarget );
    if ( GUCEF_NULL == backend )
        return false;
    const GUI::CViewportForm::TToggleVector& toggles = viewport->GetToggles();
    for ( size_t t=0; t<toggles.size(); ++t )
        if ( CWorkbenchTargetWindow::ToggleTarget == toggles[ t ].id )
            for ( size_t c=0; c<toggles[ t ].choices.size(); ++c )
                if ( backend->GetDisplayName() == toggles[ t ].choices[ c ] )
                    return viewport->SetToggleChoice( CWorkbenchTargetWindow::ToggleTarget, (Int32) c );
    return false;
}

}

/*-------------------------------------------------------------------------*/

static void
TestCookedModelInBothTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a model of a store that both cookers cooked is shown from the cooked mesh of its own target in a window of each target, the target toggle of the tool bar remakes a window on the other line with the model of that line, the choice taken back does nothing, and the close button closes the window" )
    try
    {
        CTargetWindowFixture fixture( "xtw_cooked" );
        ASSERT_TRUE( fixture.mounted );
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.size() < 2 )
            GUCEF_TESTFW_SKIP( "fewer than two cook targets can make windows" );

        CORE::CString problem;
        CCookedStoreFixture store;
        const bool cooked = store.Cook( problem );
        if ( !cooked )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestCookedModelInBothTargets: " << problem );
        ASSERT_TRUE( cooked );
        ASSERT_TRUE( fixture.mounter.AdoptStoreLocation( "xtwstore" ) );

        CWorkbenchTargetWindowSet windows( fixture.registry, fixture.mounter );
        fixture.Settings( windows );
        CWorkbenchTargetWindow* shown[ 2 ] = { GUCEF_NULL, GUCEF_NULL };
        IMAGE::TPixelMapPtr empty[ 2 ];
        IMAGE::TPixelMapPtr pictures[ 2 ];
        for ( UInt32 t=0; t<2; ++t )
        {
            const CORE::CString& target = fixture.targets[ t ];

            // the source stands for the cooked output of the area of the target
            CORE::CString group, relative;
            ASSERT_TRUE( CAssetCapture::ResolveModelSource( fixture.mounter, *fixture.registry.TryGet( target ), CCookedStoreFixture::ModelPath(), target, true, true, group, relative ) );
            // the model has two meshes: its cooked output is a scene, and what takes no scene gets the source
            ASSERT_TRUE( CAssetTypeResolver::IsCookedScene( relative ) );
            CORE::CString meshRelative;
            ASSERT_TRUE( CAssetCapture::ResolveModelSource( fixture.mounter, *fixture.registry.TryGet( target ), CCookedStoreFixture::ModelPath(), target, true, false, group, meshRelative ) && meshRelative.EndsWith( ".gltf" ) );
            CCookedOutputResolver::SOptions options;
            options.cookTarget = target;
            CCookedOutputResolver::SCookedOutput output;
            CCookedOutputResolver::ResolveInStore( CCookedStoreFixture::ModelPath(), CORE::CString::Empty, options, output );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestCookedModelInBothTargets: the source of " << target << " is " << relative << ", the cooked file " << output.mainFile << " " << output.reason );
            ASSERT_TRUE( output.IsCurrent() && 0 <= output.mainFile.HasSubstr( "/" + CCookedOutputResolver::GetKnownArea( target ) + "/", true ) );

            shown[ t ] = windows.Show( target, CORE::CString::Empty, problem );
            ASSERT_TRUE( GUCEF_NULL != shown[ t ] );
            if ( GUCEF_NULL == shown[ t ] )
                return;
            ASSERT_TRUE( ReadTargetPicture( *shown[ t ], empty[ t ] ) );
            ASSERT_TRUE( shown[ t ]->ShowAsset( CCookedStoreFixture::ModelPath(), problem ) && shown[ t ]->IsAssetLoaded() );
        }
        for ( UInt32 t=0; t<2; ++t )
        {
            ASSERT_TRUE( ReadTargetPicture( *shown[ t ], pictures[ t ] ) );
            const UInt32 share = GetDifferentShare( empty[ t ], pictures[ t ] );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestCookedModelInBothTargets: The cooked model covers " << share << " of 1000 pixels in the middle of the window of " << fixture.targets[ t ] );
            ASSERT_TRUE( share > 50 );
        }

        // a choice that is taken back before it is applied leaves the window as it is
        CWorkbenchTargetWindow& window = *shown[ 0 ];
        const UInt32 builds = window.GetBuildCount();
        ASSERT_TRUE( PickTarget( window, fixture.targets[ 1 ] ) && fixture.targets[ 1 ] == window.GetPendingTarget() );
        ASSERT_TRUE( PickTarget( window, fixture.targets[ 0 ] ) && window.GetPendingTarget().IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == windows.Update() && builds == window.GetBuildCount() );

        // the toggle of the tool bar: applied by the next Update(), with the model as the other cooker cooked it
        ASSERT_TRUE( PickTarget( window, fixture.targets[ 1 ] ) && fixture.targets[ 0 ] == window.GetCookTarget() );
        ASSERT_TRUE( 1 == windows.Update() && fixture.targets[ 1 ] == window.GetCookTarget() && builds + 1 == window.GetBuildCount() );
        ASSERT_TRUE( window.GetPendingTarget().IsNULLOrEmpty() && window.IsAssetLoaded() && CCookedStoreFixture::ModelPath() == window.GetShownPath() );
        IMAGE::TPixelMapPtr switched;
        ASSERT_TRUE( ReadTargetPicture( window, switched ) );
        ASSERT_TRUE( GetDifferentShare( empty[ 1 ], switched ) > 50 && GetDifferentShare( pictures[ 1 ], switched ) < 20 );

        // the close button: the window goes with the next Update(), the other one stays
        ASSERT_TRUE( 2 == windows.GetCount() && !window.IsCloseRequested() );
        CWindowCloseButton::Press( *window.GetWindow() );
        ASSERT_TRUE( window.IsCloseRequested() && 2 == windows.GetCount() );
        ASSERT_TRUE( 1 == windows.Update() && 1 == windows.GetCount() && shown[ 1 ] == windows.GetWindow( 0 ) );
        ASSERT_TRUE( DrawTargetFrames( *shown[ 1 ], 2 ) );
        windows.CloseAll();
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
TestTargetWindowsBothLines( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a main window and a target window of every usable target draw at the same time, the link to the camera of the main window moves the target windows with it" )
    try
    {
        CTargetWindowFixture fixture( "xtw_both" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.empty() )
            GUCEF_TESTFW_SKIP( "no cook target can make windows" );

        CWorkbenchTargetWindowSet windows( fixture.registry, fixture.mounter );
        fixture.Settings( windows );
        COrbitController mainCamera;
        windows.SetCameraSource( &mainCamera );

        CORE::CString problem;
        for ( UInt32 i=0; i<fixture.targets.size(); ++i )
        {
            CWorkbenchTargetWindow* window = windows.Show( fixture.targets[ i ], "xtw/model.gltf", problem );
            ASSERT_TRUE( GUCEF_NULL != window && window->IsOpen() && fixture.targets[ i ] == window->GetCookTarget() );
        }
        ASSERT_TRUE( fixture.targets.size() == windows.GetCount() );
        for ( UInt32 i=0; i<fixture.targets.size(); ++i )
            ASSERT_TRUE( 1 == windows.GetCountForTarget( fixture.targets[ i ] ) );

        // the camera of the main window leads the windows that are linked to it
        mainCamera.SetAngles( 1.1f, 0.4f );
        mainCamera.SetDistance( 5.0f );
        for ( UInt32 i=0; i<windows.GetCount(); ++i )
        {
            ASSERT_FALSE( windows.GetWindow( i )->IsLinkCamera() );
            windows.GetWindow( i )->SetLinkCamera( true );
            ASSERT_TRUE( windows.GetWindow( i )->IsLinkCamera() );
        }

        // every target has its main window too: it draws while the target windows of both lines are open
        CORE::CString::StringVector registered;
        GetRegisteredTestTargets( registered );
        for ( UInt32 t=0; t<registered.size(); ++t )
        {
            if ( !SetTestTarget( registered[ t ] ) || GetMainTestWindow().IsNULL() )
                continue;
            ASSERT_TRUE( RenderTestWindowFrame( GUCEF_NULL ) );
            for ( UInt32 i=0; i<windows.GetCount(); ++i )
            {
                CWorkbenchTargetWindow* window = windows.GetWindow( i );
                ASSERT_TRUE( DrawTargetFrames( *window, 3 ) );
                IMAGE::TPixelMapPtr picture;
                ASSERT_TRUE( window->GetStage()->ReadPixels( picture ) && !picture.IsNULL() );
                ASSERT_TRUE( picture->GetWidthInPixels() > 0 && picture->GetHeightInPixels() > 0 );
                if ( window->IsAssetLoaded() )
                    ASSERT_TRUE( fabsf( window->GetController().GetYaw() - 1.1f ) < 0.0001f && fabsf( window->GetController().GetDistance() - 5.0f ) < 0.0001f );
            }
        }
        SetTestTarget( fixture.targets[ 0 ] );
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
TestTargetWindowsEnd( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: the windows of a target close when its backend unregisters, the others stay; a set that is destroyed with windows of both targets open closes them and the main windows keep drawing" )
    try
    {
        CTargetWindowFixture fixture( "xtw_end" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.size() < 2 )
            GUCEF_TESTFW_SKIP( "fewer than two cook targets can make windows" );
        const CORE::CString first = fixture.targets[ 0 ];
        const CORE::CString second = fixture.targets[ 1 ];
        CIWorkbenchStageBackend* secondBackend = fixture.registry.TryGet( second );
        ASSERT_TRUE( GUCEF_NULL != secondBackend );

        CORE::CString problem;
        {
            CWorkbenchTargetWindowSet windows( fixture.registry, fixture.mounter );
            fixture.Settings( windows );
            ASSERT_TRUE( GUCEF_NULL != windows.Show( first, "xtw/model.gltf", problem ) );
            ASSERT_TRUE( GUCEF_NULL != windows.Show( second, "xtw/model.gltf", problem ) );
            ASSERT_TRUE( GUCEF_NULL != windows.Show( second, CORE::CString::Empty, problem ) );
            ASSERT_TRUE( 3 == windows.GetCount() && 1 == windows.GetCountForTarget( first ) && 2 == windows.GetCountForTarget( second ) );

            // the backend of the second target goes: its windows go with it, the first stays and draws
            ASSERT_TRUE( fixture.registry.Unregister( *secondBackend ) );
            ASSERT_TRUE( 1 == windows.GetCount() && 0 == windows.GetCountForTarget( second ) && 1 == windows.GetCountForTarget( first ) );
            ASSERT_TRUE( GUCEF_NULL != windows.GetWindow( 0 ) && DrawTargetFrames( *windows.GetWindow( 0 ), 2 ) );
            ASSERT_TRUE( fixture.registry.Register( *secondBackend ) );
            ASSERT_TRUE( GUCEF_NULL != windows.Show( second, CORE::CString::Empty, problem ) && 2 == windows.GetCount() );
        }

        // the set is gone with its windows: the main windows and the backends still work
        CTargetWindowFixture again( "xtw_end_again" );
        ASSERT_TRUE( again.targets.size() == fixture.targets.size() );
        for ( UInt32 t=0; t<again.targets.size(); ++t )
            if ( SetTestTarget( again.targets[ t ] ) && !GetMainTestWindow().IsNULL() )
                ASSERT_TRUE( RenderTestWindowFrame( GUCEF_NULL ) );
        SetTestTarget( first );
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

/** The targets that can capture, a folder with a model and a picture, mounted, for the cases of the captures of both targets */
class CCaptureTargetFixture
{
    public:

    CWorkbenchStageBackendRegistry& registry;
    CAssetMounter mounter;
    CORE::CString::StringVector targets;
    CORE::CString dir;
    bool mounted;

    explicit CCaptureTargetFixture( const CORE::CString& name )
        : registry( CWorkbenchGlobal::Instance()->GetStageBackendRegistry() ), mounter(), targets(), dir(), mounted( false )
    {GUCEF_TRACE;

        CORE::CString::StringVector registered;
        GetRegisteredTestTargets( registered );
        for ( UInt32 i=0; i<registered.size(); ++i )
        {
            CORE::CString problem;
            CIWorkbenchStageBackend* backend = registry.TryGet( registered[ i ] );
            if ( GUCEF_NULL != backend && backend->CheckUsable( STAGEUSE_CAPTURES, problem ) )
                targets.push_back( registered[ i ] );
        }
        dir = MakeCleanTestDir( name );
        mounted = WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/picture.png", 64, 64 ) && mounter.Mount( "xcp", dir );
    }

    ~CCaptureTargetFixture()
    {GUCEF_TRACE;

        mounter.UnmountAll();
    }

    void Settings( CWorkbenchCapturePass& pass ) const
    {GUCEF_TRACE;

        GUI::CVideoSettings settings;
        settings.SetResolution( 320, 240, 32 );
        settings.SetFullscreenState( false );
        settings.SetVSyncState( false );
        settings.SetRenderer( GetTestRenderer() );
        settings.SetFrequency( 0 );
        pass.SetWindowSettings( settings, TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() );
    }
};

/** Whether the backend reads a glTF model of the VFS on its own */
bool
ReadsGltfDirectly( const CIWorkbenchStageBackend& backend )
{GUCEF_TRACE;

    CORE::CString::StringSet extensions;
    const_cast< CIWorkbenchStageBackend& >( backend ).GetDirectModelExtensions( extensions );
    return extensions.find( "gltf" ) != extensions.end() || extensions.find( ".gltf" ) != extensions.end();
}

/** The sheet shows the picture of the test: its left half and its right half are different colours */
bool
ShowsTestPicture( const IMAGE::TPixelMapPtr& sheet )
{GUCEF_TRACE;

    if ( sheet.IsNULL() || sheet->GetWidthInPixels() < 8 || sheet->GetHeightInPixels() < 8 || sheet->GetPixelStorageFormat() != IMAGE::PSF_RGBA )
        return false;
    const UInt32 width = sheet->GetWidthInPixels();
    const UInt32 height = sheet->GetHeightInPixels();
    const UInt8* data = static_cast< const UInt8* >( sheet->GetDataPtr() );
    const UInt8* left = data + ( (size_t) ( height / 2 ) * width + width / 4 ) * 4;
    const UInt8* right = data + ( (size_t) ( height / 2 ) * width + ( width * 3 ) / 4 ) * 4;
    UInt32 difference = 0;
    for ( int c=0; c<3; ++c )
        difference += (UInt32) ( left[ c ] > right[ c ] ? left[ c ] - right[ c ] : right[ c ] - left[ c ] );
    return difference > 100;
}

}

static void
TestCapturesAlternate( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: captures of every target that can capture alternate in one process, each draws with the backend of its own target on a hidden window that is released after its pass, the sheets of one picture show it on both, and a second pass of each target draws the same sheet" )
    try
    {
        CCaptureTargetFixture fixture( "xcp_alternate" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.empty() )
            GUCEF_TESTFW_SKIP( "no cook target can capture" );

        CWorkbenchCapturePass pass( fixture.registry, GUCEF_NULL, 128 );
        fixture.Settings( pass );
        CORE::CString::StringVector order;
        for ( UInt32 i=0; i<fixture.targets.size(); ++i )
            order.push_back( fixture.targets[ fixture.targets.size() - 1 - i ] );

        // every target twice: the second pass makes the hidden window again after the first one, the only window of the line in some runs, has gone
        const size_t targetCount = order.size();
        for ( size_t i=0; i<targetCount; ++i )
            order.push_back( order[ i ] );
        GUCEF::vector< IMAGE::TPixelMapPtr > firstSheets;

        UInt32 sheetWidth = 0;
        for ( UInt32 i=0; i<order.size(); ++i )
        {
            CORE::CString problem;
            {
                const bool opened = pass.Open( order[ i ], problem );
                ASSERT_TRUE( opened );
                if ( !opened )
                    return;
            }
            ASSERT_TRUE( pass.IsHiddenWindowOpen() && GUCEF_NULL != pass.GetCapture() && order[ i ] == pass.GetCookTarget() );
            if ( GUCEF_NULL == pass.GetCapture() )
                break;
            ASSERT_TRUE( order[ i ] == pass.GetCapture()->GetBackend().GetCookTarget() && pass.GetCapture()->IsInitialized() );

            IMAGE::TPixelMapPtr sheet;
            ASSERT_TRUE( pass.GetCapture()->CaptureContactSheet( fixture.mounter, "xcp/picture.png", sheet ) );
            ASSERT_TRUE( ShowsTestPicture( sheet ) );
            if ( i < targetCount )
                firstSheets.push_back( sheet );
            else
                ASSERT_TRUE( SamePicture( firstSheets[ i - targetCount ], sheet ) );
            if ( 0 == sheetWidth )
                sheetWidth = sheet->GetWidthInPixels();
            ASSERT_TRUE( sheetWidth == sheet->GetWidthInPixels() );

            // a model that the line reads on its own is drawn by that line; a line that cannot read the source refuses it and the pass goes on
            IMAGE::TPixelMapPtr modelSheet;
            const bool drawn = pass.GetCapture()->CaptureContactSheet( fixture.mounter, "xcp/model.gltf", modelSheet );
            if ( ReadsGltfDirectly( pass.GetCapture()->GetBackend() ) )
            {
                ASSERT_TRUE( drawn && !modelSheet.IsNULL() && sheetWidth == modelSheet->GetWidthInPixels() );
            }

            pass.Close();
            ASSERT_TRUE( !pass.IsHiddenWindowOpen() && GUCEF_NULL == pass.GetCapture() );
        }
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
TestThumbnailsOfBothTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: the thumbnails of both targets are rendered by their own backends and live side by side in one cache folder under distinct file names" )
    try
    {
        CCaptureTargetFixture fixture( "xcp_thumbnails" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.empty() )
            GUCEF_TESTFW_SKIP( "no cook target can capture" );

        const CORE::CString cache = MakeCleanTestDir( "xcp_thumbnails_cache" );
        const CORE::CString hash = CThumbnailProvider::HashContent( "xcp/picture.png" );
        ASSERT_TRUE( 64 == hash.Length() );

        CORE::CString::StringVector names;
        for ( UInt32 i=0; i<fixture.targets.size(); ++i )
        {
            CWorkbenchCapturePass pass( fixture.registry, GUCEF_NULL, 128 );
            fixture.Settings( pass );
            CORE::CString problem;
            {
                const bool opened = pass.Open( fixture.targets[ i ], problem );
                ASSERT_TRUE( opened );
                if ( !opened )
                    return;
            }
            {
                CThumbnailProvider provider( fixture.mounter, *pass.GetCapture() );
                provider.SetCacheFolder( cache );
                provider.RequestThumbnail( "xcp/picture.png", 64 );
                UInt32 answered = 0;
                for ( UInt32 round=0; round<50 && 0 == answered; ++round )
                    answered = provider.Update( 100 );
                ASSERT_TRUE( 1 == answered && 1 == provider.GetRenderCount() && 0 == provider.GetFailureCount() );
            }
            const CORE::CString name = CThumbnailProvider::MakeCacheFileName( hash, 64, fixture.targets[ i ] );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( cache, name ) ) );
            for ( UInt32 n=0; n<names.size(); ++n )
                ASSERT_TRUE( names[ n ] != name );
            names.push_back( name );
            pass.Close();
            ASSERT_FALSE( pass.IsHiddenWindowOpen() );
        }

        // the second request of a target is answered from its own file, no render
        for ( UInt32 i=0; i<fixture.targets.size(); ++i )
        {
            CWorkbenchCapturePass pass( fixture.registry, GUCEF_NULL, 128 );
            fixture.Settings( pass );
            CORE::CString problem;
            {
                const bool opened = pass.Open( fixture.targets[ i ], problem );
                ASSERT_TRUE( opened );
                if ( !opened )
                    return;
            }
            CThumbnailProvider provider( fixture.mounter, *pass.GetCapture() );
            provider.SetCacheFolder( cache );
            provider.RequestThumbnail( "xcp/picture.png", 64 );
            UInt32 answered = 0;
            for ( UInt32 round=0; round<50 && 0 == answered; ++round )
                answered = provider.Update( 100 );
            ASSERT_TRUE( 1 == answered && 1 == provider.GetCacheHitCount() && 0 == provider.GetRenderCount() );
        }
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
TestPhotoOfOtherTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: a photo whose settings name the other cook target is taken in the same process on a hidden window of that target's backend, writes its files and a sidecar with the cook target, and the hidden window is released after the pass; a target that is not loaded writes nothing and says so" )
    try
    {
        CCaptureTargetFixture fixture( "xcp_photo" );
        if ( !fixture.mounted )
            ERRORHERE;
        if ( GetTestWindowMode() == TESTWINDOWMODE_NONE )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( fixture.targets.size() < 2 )
            GUCEF_TESTFW_SKIP( "fewer than two cook targets can capture" );

        CWorkbenchPreferences preferences;
        CPhotoboothLimits limits;
        UInt32 taken = 0;
        for ( UInt32 m=0; m<fixture.targets.size(); ++m )
        {
            for ( UInt32 o=0; o<fixture.targets.size(); ++o )
            {
                if ( m == o )
                    continue;
                const CORE::CString main = fixture.targets[ m ];
                const CORE::CString other = fixture.targets[ o ];
                CIWorkbenchStageBackend* otherBackend = fixture.registry.TryGet( other );
                if ( GUCEF_NULL == otherBackend || !ReadsGltfDirectly( *otherBackend ) )
                    continue;

                // the capture of the window of the application is the one of the main target
                CWorkbenchCapturePass mainPass( fixture.registry, GUCEF_NULL, 128 );
                fixture.Settings( mainPass );
                CORE::CString problem;
                {
                    const bool opened = mainPass.Open( main, problem );
                    ASSERT_TRUE( opened );
                    if ( !opened )
                        return;
                }
                CWorkbenchCapturePass pass( fixture.registry, mainPass.GetCapture(), 128 );
                fixture.Settings( pass );

                CPhotoboothSettings settings;
                settings.width = 96;
                settings.height = 64;
                settings.supersample = 1;
                settings.cookTarget = other;
                settings.outputFolder = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( "xcp_photo_out_" + main + "_" + other ) );
                const CORE::CString settingsFile = fixture.dir + "/photo_" + main + "_" + other + ".json";
                CORE::CDataNode tree;
                ASSERT_TRUE( settings.SaveConfig( tree ) && CPhotoboothFiles::SaveJson( settingsFile, tree, problem ) );

                CPhotoboothCommandLine command;
                command.settingsFile = settingsFile;
                command.model = "xcp/model.gltf";
                CPhotoboothResult result;
                ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == command.Run( fixture.mounter, *mainPass.GetCapture(), preferences, limits, result, &pass ) );
                ASSERT_TRUE( result.success && other == result.cookTarget && !result.files.empty() );
                ASSERT_FALSE( pass.IsHiddenWindowOpen() );
                ASSERT_TRUE( GUCEF_NULL == pass.GetCapture() );

                bool sidecarChecked = false;
                for ( size_t f=0; f<result.files.size(); ++f )
                {
                    ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( result.outputFolder, result.files[ f ].name ) ) );
                    if ( result.files[ f ].name.HasSubstr( ".json" ) < 0 )
                        continue;
                    CORE::CDynamicBuffer content;
                    ASSERT_TRUE( content.LoadContentFromFile( CORE::CombinePath( result.outputFolder, result.files[ f ].name ) ) );
                    const CORE::CString text( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
                    const Int32 at = text.HasSubstr( "cookTarget" );
                    ASSERT_TRUE( at >= 0 && text.SubstrFromRange( at, at + 40 + other.Length() ).HasSubstr( other ) >= 0 );
                    sidecarChecked = true;
                }
                ASSERT_TRUE( sidecarChecked );
                ++taken;
            }
        }
        if ( 0 == taken )
            GUCEF_TESTFW_SKIP( "no cook target reads a glTF model on its own" );

        // a target that is not loaded: the photo is not taken with another target, nothing is written, and the reason says why
        CWorkbenchCapturePass mainPass( fixture.registry, GUCEF_NULL, 128 );
        fixture.Settings( mainPass );
        CORE::CString problem;
        {
            const bool opened = mainPass.Open( fixture.targets[ 0 ], problem );
            ASSERT_TRUE( opened );
            if ( !opened )
                return;
        }
        CPhotoboothSettings settings;
        settings.width = 96;
        settings.height = 64;
        settings.supersample = 1;
        settings.cookTarget = "nothing";
        settings.outputFolder = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( "xcp_photo_out_nothing" ) );
        const CORE::CString settingsFile = fixture.dir + "/photo_nothing.json";
        CORE::CDataNode tree;
        ASSERT_TRUE( settings.SaveConfig( tree ) && CPhotoboothFiles::SaveJson( settingsFile, tree, problem ) );
        CPhotoboothCommandLine command;
        command.settingsFile = settingsFile;
        command.model = "xcp/model.gltf";
        CPhotoboothResult result;
        CWorkbenchCapturePass pass( fixture.registry, mainPass.GetCapture(), 128 );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitFailed == command.Run( fixture.mounter, *mainPass.GetCapture(), preferences, limits, result, &pass ) );
        ASSERT_TRUE( "target nothing is not loaded in this workbench" == result.problem && result.files.empty() && !pass.IsHiddenWindowOpen() );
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchCrossTargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchStage.CrossTarget" );

    TestBackendsRegistered();
    TestRenderSystemPair();
    TestSecondBackendRefused();
    TestStartTargetOfLoadedBackends();
    TestUnusableTargetIsNotOffered();
    TestCapabilitiesDecideModesAndTools();
    TestTargetWindowToggle();
    TestCookedModelInBothTargets();
    TestTargetWindowsBothLines();
    // the captures after it draw with the windows of both targets gone
    TestTargetWindowsEnd();
    TestCapturesAlternate();
    TestThumbnailsOfBothTargets();
    TestPhotoOfOtherTarget();
}

/*-------------------------------------------------------------------------*/
