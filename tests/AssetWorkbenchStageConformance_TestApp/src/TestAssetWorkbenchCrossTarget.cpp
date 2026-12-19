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

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestAssetWorkbenchConformance.h"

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

static void
TestBackendsRegistered( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cross target: every stage backend that the test bootstrap file loaded is registered under its own cook target, with its own window backend and GUI driver" )
    try
    {
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CORE::CString::StringVector targets;
        GetRegisteredTestTargets( targets );
        ASSERT_TRUE( !targets.empty() && targets.size() == registry.GetBackendCount() );

        CORE::CString::StringSet windowBackends;
        CORE::CString::StringSet guiDrivers;
        for ( UInt32 i=0; i<targets.size(); ++i )
        {
            CIWorkbenchStageBackend* backend = registry.TryGet( targets[ i ] );
            ASSERT_TRUE( GUCEF_NULL != backend && targets[ i ] == backend->GetCookTarget() );
            ASSERT_TRUE( !backend->GetDisplayName().IsNULLOrEmpty() && !backend->GetWindowBackendName().IsNULLOrEmpty() && !backend->GetGuiDriverName().IsNULLOrEmpty() );
            // the window backend of the line is registered in the window manager of the GUI
            ASSERT_FALSE( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( backend->GetWindowBackendName() ).IsNULL() );
            ASSERT_TRUE( windowBackends.end() == windowBackends.find( backend->GetWindowBackendName() ) && guiDrivers.end() == guiDrivers.find( backend->GetGuiDriverName() ) );
            windowBackends.insert( backend->GetWindowBackendName() );
            guiDrivers.insert( backend->GetGuiDriverName() );
        }
        ASSERT_TRUE( GUCEF_NULL != registry.TryGetDefault() );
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
PerformAssetWorkbenchCrossTargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchStage.CrossTarget" );

    TestBackendsRegistered();
    TestSecondBackendRefused();
    TestStartTargetOfLoadedBackends();
}

/*-------------------------------------------------------------------------*/
