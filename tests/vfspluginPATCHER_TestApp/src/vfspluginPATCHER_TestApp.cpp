/*
 *  vfspluginPATCHER_TestApp: tests of the release view VFS plugin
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

/* the test framework implementation is compiled as part of this file */
#define GUCEF_TESTFW_IMPL

#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#include "vfspluginPATCHER_CPatcherViewGlobal.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H ? */

#include "TestPatcherViewUtils.h"
#include "TestPatcherViewMounting.h"
#include "TestPatcherViewReading.h"
#include "TestPatcherViewRefresh.h"
#include "TestPatcherViewScale.h"
#include "TestPatcherViewConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Logs the events of the test framework and flushes the log, so that the log shows how far a run got */
static void
PatcherViewTestEventCallback( GUCEF::TESTFW::ETestEvent eventType ,
                              const char* suiteName               ,
                              const char* caseName                ,
                              const char* message                 ,
                              const char* file                    ,
                              GUCEF::Int32 line                   ,
                              GUCEF::UInt32 failureCount          ,
                              void* userData                      )
{GUCEF_TRACE;

    GUCEF::TESTFW::TestFrameworkLogCallback( eventType, suiteName, caseName, message, file, line, failureCount, userData );
    GUCEF::CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/

/** Whether the group is to run: the groups can be named on the command line (mounting, reading, refresh, scale, conformance), all of them by default */
static bool
RunGroup( int argc, char** argv, const char* name )
{GUCEF_TRACE;

    if ( argc < 2 )
        return true;
    for ( int i=1; i<argc; ++i )
    {
        if ( 0 == strcmp( argv[ i ], name ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        CORE::CCoreGlobal::Instance();

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "vfspluginPATCHER_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the modules, as every application using them has to do; the plugin is linked, its global registers the archive type
        VFS::CVfsGlobal::Instance();
        VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Instance();

        // Ed25519 comes from codecspluginMONOCYPHER, JSON from dstorepluginJSONPARSER, zlib from codecspluginZLIB
        PatcherViewTest::LoadTestPlugin( "codecspluginMONOCYPHER" );
        PatcherViewTest::LoadTestPlugin( "dstorepluginJSONPARSER" );
        PatcherViewTest::LoadTestPlugin( "codecspluginZLIB" );
        if ( !PatcherViewTest::AreRequiredCodecsAvailable() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "vfspluginPATCHER_TestApp: the ed25519, json or zlib codec is not available: the tests cannot pass" );

        GUCEF_TESTFW_INIT( "vfspluginPATCHER_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( PatcherViewTestEventCallback, GUCEF_NULL );

        if ( RunGroup( argc, argv, "mounting" ) )       PerformPatcherViewMountingTests();
        if ( RunGroup( argc, argv, "reading" ) )        PerformPatcherViewReadingTests();
        if ( RunGroup( argc, argv, "refresh" ) )        PerformPatcherViewRefreshTests();
        if ( RunGroup( argc, argv, "scale" ) )          PerformPatcherViewScaleTests();
        if ( RunGroup( argc, argv, "conformance" ) )    PerformPatcherViewConformanceTests();

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "vfspluginPATCHER_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        const int exitCode = GUCEF_TESTFW_EXITCODE;

        VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return exitCode;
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
