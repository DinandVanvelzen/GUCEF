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

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */


using namespace GUCEF;

#include "DVCPPOSWRAP.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestAssetWorkbenchConformance.h"
#include "TestAssetWorkbenchRenderComparison.h"
#include "TestAssetWorkbenchFraming.h"
#include "TestAssetWorkbenchChangeSet.h"
#include "TestAssetWorkbenchChangesUi.h"
#include "TestAssetWorkbenchJobs.h"
#include "TestAssetWorkbenchSources.h"
#include "TestAssetWorkbenchSignIn.h"
#include "TestAssetWorkbenchOpen.h"
#include "TestAssetWorkbenchLoading.h"
#include "TestAssetWorkbenchReduction.h"
#include "TestAssetWorkbenchSurfaceInspection.h"
#include "TestAssetWorkbenchSettings.h"
#include "TestAssetWorkbenchServerSettings.h"
#include "TestAssetWorkbenchModes.h"
#include "TestAssetWorkbenchLayout.h"
#include "TestAssetWorkbenchPackDesigner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef void ( *TSuiteFunction )( void );

/** A suite and the name of the environment variable that selects it alone: GUCEF_TEST_ONLY_<name>=1 */
class CSuiteEntry
{
    public:

    const char* name;
    TSuiteFunction run;
};

const CSuiteEntry g_suites[] =
{
    { "CONFORMANCE", PerformAssetWorkbenchConformanceTests },
    { "FRAMING", PerformAssetWorkbenchFramingTests },
    { "CHANGESET", PerformAssetWorkbenchChangeSetTests },
    { "CHANGESUI", PerformAssetWorkbenchChangesUiTests },
    { "JOBS", PerformAssetWorkbenchJobTests },
    { "SOURCES", PerformAssetWorkbenchSourcesTests },
    { "SIGNIN", PerformAssetWorkbenchSignInTests },
    { "OPEN", PerformAssetWorkbenchOpenTests },
    { "LOADING", PerformAssetWorkbenchLoadingTests },
    { "REDUCTION", PerformAssetWorkbenchReductionTests },
    { "SURFACEINSPECTION", PerformAssetWorkbenchSurfaceInspectionTests },
    { "SETTINGS", PerformAssetWorkbenchSettingsTests },
    { "SERVERSETTINGS", PerformAssetWorkbenchServerSettingsTests },
    { "MODES", PerformAssetWorkbenchModeTests },
    { "LAYOUT", PerformAssetWorkbenchLayoutTests },
    { "PACKDESIGNER", PerformAssetWorkbenchPackDesignerTests },
};

const UInt32 g_suiteCount = sizeof( g_suites ) / sizeof( g_suites[ 0 ] );

/** The suites that the environment selects: GUCEF_TEST_ONLY_<name>=1; empty when it selects none */
void
GetSelectedSuites( GUCEF::vector< const CSuiteEntry* >& selected )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_suiteCount; ++i )
    {
        const CORE::CString variable = CORE::CString( "GUCEF_TEST_ONLY_" ) + g_suites[ i ].name;
        if ( !GUCEF::TESTFW::GetEnvVar( variable.C_String() ).empty() )
            selected.push_back( &g_suites[ i ] );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      APPLICATION                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "AssetWorkbenchStageConformance_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the modules, as every application using them has to do
        VFS::CVfsGlobal::Instance();
        IMAGE::CImageGlobal::Instance();
        GUI::CGuiGlobal::Instance();
        COMCORE::CComCoreGlobal::Instance();
        ASSETSTORE::CAssetStoreGlobal::Instance();

        // what an earlier run left (it keeps its files when it fails) does not add up
        RemoveTestData();

        // the pack indexes of the packs the tests open are kept in a folder of the tests, which starts empty
        {
            CORE::CString cache = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( cache, "AssetWorkbenchLib_TestApp_Work" );
            CORE::AppendToPath( cache, "PackIndexCache" );
            if ( CORE::DirExists( cache ) )
                CORE::DeleteDir( cache, true );
            CORE::CreateDirs( cache );
            CORE::SetEnv( CORE::CString( "GUCEF_PACKINDEX_CACHE" ), cache );
        }

        GUCEF_TESTFW_INIT( "AssetWorkbenchStageConformance_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        {
            // the plugins of the test bootstrap file: the support libraries, drivers and engine plugins of the lines and their stage backends
            GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Setup" );
            GUCEF_TESTFW_TESTCASE( "Setup: the plugins of the test bootstrap file load and at least one stage backend registers itself" )
            try
            {
                GUCEF_TESTFW_ASSERT_TRUE( SetUpWorkbenchTests() );
            }
            catch ( ... )
            {
                GUCEF_TESTFW_ERRORHERE;
            }
            GUCEF_TESTFW_TESTCASE_END
        }

        // GUCEF_TEST_ONLY_<name>=1 runs only the suite of that name, GUCEF_TEST_REPEAT=<n> runs the selection n times
        GUCEF::vector< const CSuiteEntry* > selected;
        GetSelectedSuites( selected );
        const CORE::CString repeatText = CORE::CString( GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_REPEAT" ).c_str() );
        const UInt32 repeats = CORE::StringToUInt32( repeatText, 1 ) > 0 ? CORE::StringToUInt32( repeatText, 1 ) : 1;
        {
            // the suites run once for every cook target that has a backend: the one that is not usable here is reported and skipped
            CORE::CString::StringVector targets;
            GetRegisteredTestTargets( targets );
            // GUCEF_TEST_ONLY_RENDERCOMPARISON=1 runs only the comparison of the lines, GUCEF_TEST_ONLY_CROSSTARGET=1 only the cases of several targets (after the suites that are named)
            const bool onlyComparison = !GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_ONLY_RENDERCOMPARISON" ).empty();
            const bool onlyCrossTarget = !GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_ONLY_CROSSTARGET" ).empty();
            if ( onlyComparison || ( onlyCrossTarget && selected.empty() ) )
                targets.clear();
            for ( UInt32 t=0; t<targets.size(); ++t )
            {
                CORE::CString problem;
                if ( !SetTestTarget( targets[ t ] ) )
                    continue;
                if ( !IsTestTargetUsable( targets[ t ], problem ) )
                {
                    // without a GUI driver the suites of the shell cannot run for the target, the conformance cases of the stage can
                    CORE::CString stageProblem;
                    if ( IsTestTargetUsableForStage( targets[ t ], stageProblem ) )
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "The cook target " << targets[ t ] << " is tested with the conformance cases of the stage only: " << problem );
                        bool conformanceSelected = selected.empty();
                        for ( UInt32 i=0; i<selected.size(); ++i )
                            conformanceSelected = conformanceSelected || PerformAssetWorkbenchConformanceTests == selected[ i ]->run;
                        if ( conformanceSelected )
                            PerformAssetWorkbenchConformanceTests();
                    }
                    else
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "The cook target " << targets[ t ] << " is not tested: " << problem );
                    }
                    continue;
                }

                if ( !selected.empty() )
                {
                    for ( UInt32 repeat=0; repeat<repeats; ++repeat )
                    {
                        for ( UInt32 i=0; i<selected.size(); ++i )
                            selected[ i ]->run();
                    }
                }
                else
                if ( GetMainTestWindow().IsNULL() )
                {
                    // there is no window for the tests (no X server to make one on, or the rendering tests are switched off): the suites that need one say so
                    // in one skipped case, the others run
                    PerformAssetWorkbenchFramingTests();
                    PerformAssetWorkbenchModeTests();
                    PerformAssetWorkbenchChangeSetTests();
                    PerformAssetWorkbenchChangesUiTests();
                    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Windows" );
                    GUCEF_TESTFW_TESTCASE( "Windows: the suites that need a window are skipped" )
                    GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
                    GUCEF_TESTFW_TESTCASE_END
                }
                else
                {
                    for ( UInt32 i=0; i<g_suiteCount; ++i )
                        g_suites[ i ].run();
                }
            }
            // the cases that need the backends of all targets in one process
            if ( onlyCrossTarget || ( selected.empty() && !onlyComparison ) )
            {
                for ( UInt32 repeat=0; repeat<( onlyCrossTarget ? repeats : 1 ); ++repeat )
                    PerformAssetWorkbenchCrossTargetTests();
            }
            if ( onlyComparison || ( selected.empty() && !onlyCrossTarget ) )
                PerformAssetWorkbenchRenderComparisonTests();
        }
        TearDownWorkbenchTests();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "AssetWorkbenchStageConformance_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );

        // a run that passed leaves nothing behind but its log and results; the files of one that failed stay for the diagnosis
        if ( 0 == GUCEF_TESTFW_EXITCODE )
        {
            if ( !RemoveTestData() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "The test data below " << GetTestWorkDir() << " cannot be removed" );
            }
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "The test data stays below " << GetTestWorkDir() );
        }

        CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
