/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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
#include <string.h>

#define GUCEF_TESTFW_IMPL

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

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#include "TestPatcherUtils.h"
#include "TestReleaseManifest.h"
#include "TestChannelPointer.h"
#include "TestSignedDocument.h"
#include "TestInstallState.h"
#include "TestReleasePlanner.h"
#include "TestRepositoryLayout.h"
#include "TestInstallStateStore.h"
#include "TestApplyTransaction.h"
#include "TestHealthProbes.h"
#include "TestReleasePublisher.h"
#include "TestPublisherVerify.h"
#include "TestInstallScanner.h"
#include "TestTransferStage.h"
#include "TestProductUpdater.h"
#include "TestKeyStatements.h"
#include "TestReleasePromoter.h"
#include "TestSourceTreeLinks.h"
#include "TestPackDelta.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether a group of tests runs: all do, unless the environment variable GUCEF_PATCHER_TESTS names some */
static bool
RunGroup( const char* name )
{
    const char* selected = getenv( "GUCEF_PATCHER_TESTS" );
    return GUCEF_NULL == selected || '\0' == selected[ 0 ] || GUCEF_NULL != strstr( selected, name );
}

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        CORE::CCoreGlobal::Instance();

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefPATCHER_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // Ed25519 comes from codecspluginMONOCYPHER, JSON from dstorepluginJSONPARSER; the binary data node codec is built in
        if ( !PatcherTest::IsSignatureCodecAvailable() )
            PatcherTest::LoadTestPlugin( "codecspluginMONOCYPHER" );
        if ( !PatcherTest::IsCodecAvailable( PatcherTest::JsonCodec ) )
            PatcherTest::LoadTestPlugin( "dstorepluginJSONPARSER" );
        // zlib for the blobs of the publisher, from codecspluginZLIB
        if ( !PATCHER::CReleaseBlobIO::IsZlibAvailable() )
            PatcherTest::LoadTestPlugin( "codecspluginZLIB" );
        if ( !PatcherTest::IsSignatureCodecAvailable() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "gucefPATCHER_TestApp: codecspluginMONOCYPHER is not available, the signature tests are skipped" );
        if ( !PatcherTest::IsCodecAvailable( PatcherTest::JsonCodec ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "gucefPATCHER_TestApp: dstorepluginJSONPARSER is not available, the JSON tests are skipped" );

        GUCEF_TESTFW_INIT( "gucefPATCHER_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // GUCEF_PATCHER_TESTS holds the names of the groups to run, all of them when it is empty
        if ( RunGroup( "ReleaseManifest" ) )    PerformReleaseManifestTests();
        if ( RunGroup( "ChannelPointer" ) )     PerformChannelPointerTests();
        if ( RunGroup( "SignedDocument" ) )     PerformSignedDocumentTests();
        if ( RunGroup( "InstallState" ) )       PerformInstallStateTests();
        if ( RunGroup( "ReleasePlanner" ) )     PerformReleasePlannerTests();
        if ( RunGroup( "RepositoryLayout" ) )   PerformRepositoryLayoutTests();
        if ( RunGroup( "InstallStateStore" ) )  PerformInstallStateStoreTests();
        if ( RunGroup( "ApplyTransaction" ) )   PerformApplyTransactionTests();
        if ( RunGroup( "HealthProbes" ) )       PerformHealthProbesTests();
        if ( RunGroup( "ReleasePublisher" ) )   PerformReleasePublisherTests();
        if ( RunGroup( "PublisherVerify" ) )    PerformPublisherVerifyTests();
        if ( RunGroup( "InstallScanner" ) )     PerformInstallScannerTests();
        if ( RunGroup( "TransferStage" ) )      PerformTransferStageTests();
        if ( RunGroup( "ProductUpdater" ) )     PerformProductUpdaterTests();
        if ( RunGroup( "KeyStatements" ) )      PerformKeyStatementTests();
        if ( RunGroup( "ReleasePromoter" ) )    PerformReleasePromoterTests();
        if ( RunGroup( "SourceTreeLinks" ) )    PerformSourceTreeLinksTests();
        if ( RunGroup( "PackDelta" ) )          PerformPackDeltaTests();

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefPATCHER_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        int exitCode = GUCEF_TESTFW_EXITCODE;

        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( &logger );
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );

        // the factories of the plugins the tests loaded go away with them, before the global systems do
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );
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
