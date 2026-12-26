/*
 *  gucefASSETSTORE_TestApp: tests of the gucefASSETSTORE module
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

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#ifndef TESTASSETSTORESUPPORT_H
#include "TestAssetStoreSupport.h"
#define TESTASSETSTORESUPPORT_H
#endif /* TESTASSETSTORESUPPORT_H ? */

#include "TestPackStorageLayout.h"
#include "TestPackIndex.h"
#ifndef TESTSTORAGESCAN_H
#include "TestStorageScan.h"
#define TESTSTORAGESCAN_H
#endif /* TESTSTORAGESCAN_H ? */

#ifndef TESTREPROCESS_H
#include "TestReprocess.h"
#define TESTREPROCESS_H
#endif /* TESTREPROCESS_H ? */

#ifndef TESTREVISIONS_H
#include "TestRevisions.h"
#define TESTREVISIONS_H
#endif /* TESTREVISIONS_H ? */

#ifndef TESTREVISIONSERVICE_H
#include "TestRevisionService.h"
#define TESTREVISIONSERVICE_H
#endif /* TESTREVISIONSERVICE_H ? */

#ifndef TESTCURATIONSERVICE_H
#include "TestCurationService.h"
#define TESTCURATIONSERVICE_H
#endif /* TESTCURATIONSERVICE_H ? */

#include "TestNormalisation.h"
#include "TestDownloads.h"
#include "TestLibraryFileSystemAccess.h"
#include "TestImageCache.h"
#include "TestPrimaryStore.h"
#include "TestConversion.h"
#include "TestWebSignIn.h"
#include "TestAssetStoreService.h"
#include "TestAssetToolsMcp.h"
#include "TestAssetStoreRemoteService.h"
#include "TestRemoteAssetShares.h"
#include "TestAssetStoreShare.h"
#include "TestAssetStorePluginLoader.h"
#include "TestLibrarySync.h"
#include "TestServiceSettings.h"
#include "TestAssetToolsMcpRemote.h"
#include "TestPackProjectTools.h"
#include "TestFileSearch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;
    try
    {
        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefASSETSTORE_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger consoleOut;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( consoleOut.GetLogger() );

        CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

        GUCEF_TESTFW_INIT( "gucefASSETSTORE_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // the module, the codecs and the database backends
        ASSETSTORE::CAssetStoreGlobal::Instance();
        // what an earlier run left (it keeps its files when it fails) does not add up
        ASSETSTORETEST::RemoveTestData();
        ASSETSTORETEST::SetUpTestEnvironment();

        // GUCEF_TEST_ASSETTOOLS_ONLY=1 runs the suites of the asset tool set only (repeated runs of those suites);
        // GUCEF_TEST_ASSETSTORE_REMOTE_ONLY=1 the suites of the remote service, =faults its fault suite, =share the share of the files through the DRN resource facility, =live its live smoke suite
        const char* toolsOnly = ::getenv( "GUCEF_TEST_ASSETTOOLS_ONLY" );
        const char* remoteOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_REMOTE_ONLY" );
        // GUCEF_TEST_ASSETSTORE_SYNC_ONLY=1 runs the suites of the library sync only
        const char* syncOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_SYNC_ONLY" );
        // GUCEF_TEST_ASSETSTORE_REPROCESS_ONLY=1 runs the suites of the reprocessing of packs only
        const char* reprocessOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_REPROCESS_ONLY" );
        // GUCEF_TEST_ASSETSTORE_SCAN_ONLY=1 runs the suites of the storage scan only
        const char* scanOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_SCAN_ONLY" );
        // GUCEF_TEST_ASSETSTORE_SETTINGS_ONLY=1 runs the suites of the run-time settings of the service only
        const char* settingsOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_SETTINGS_ONLY" );
        // GUCEF_TEST_ASSETSTORE_REVISIONS_ONLY=1 runs the suites of the asset revisions only
        const char* revisionsOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_REVISIONS_ONLY" );
        // GUCEF_TEST_ASSETSTORE_CURATION_ONLY=1 runs the suites of the curation of the catalogue only
        const char* curationOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_CURATION_ONLY" );
        // GUCEF_TEST_ASSETSTORE_FILESEARCH_ONLY=1 runs the suites of the search for files only
        const char* fileSearchOnly = ::getenv( "GUCEF_TEST_ASSETSTORE_FILESEARCH_ONLY" );
        const CORE::CString remoteSelection = GUCEF_NULL != remoteOnly ? CORE::CString( remoteOnly ) : CORE::CString::Empty;
        if ( GUCEF_NULL != fileSearchOnly && '1' == fileSearchOnly[ 0 ] )
        {
            PerformFileSearchTests();
            PerformFileSearchPostgreSqlTests();
            PerformFileSearchRemoteTests();
        }
        else
        if ( GUCEF_NULL != curationOnly && '1' == curationOnly[ 0 ] )
        {
            PerformCurationServiceUnitTests();
            PerformCurationServiceVfsTablesTests();
            PerformCurationServicePostgreSqlTests();
        }
        else
        if ( GUCEF_NULL != revisionsOnly && '1' == revisionsOnly[ 0 ] )
        {
            PerformRevisionUnitTests();
            PerformRevisionVfsTablesTests();
            PerformRevisionPostgreSqlTests();
            PerformRevisionServiceUnitTests();
            PerformRevisionServiceVfsTablesTests();
            PerformRevisionServicePostgreSqlTests();
        }
        else
        if ( GUCEF_NULL != settingsOnly && '1' == settingsOnly[ 0 ] )
        {
            PerformServiceSettingsUnitTests();
            PerformServiceSettingsVfsTablesTests();
            PerformServiceSettingsPostgreSqlTests();
        }
        else
        if ( GUCEF_NULL != scanOnly && '1' == scanOnly[ 0 ] )
        {
            PerformStorageScanVfsTablesTests();
            PerformStorageScanPostgreSqlTests();
        }
        else
        if ( GUCEF_NULL != reprocessOnly && '1' == reprocessOnly[ 0 ] )
        {
            PerformReprocessVfsTablesTests();
            PerformReprocessPostgreSqlTests();
        }
        else
        if ( GUCEF_NULL != syncOnly && '1' == syncOnly[ 0 ] )
        {
            PerformLibrarySyncUnitTests();
            PerformLibrarySyncVfsTablesTests();
            PerformLibrarySyncPostgreSqlTests();
        }
        else
        if ( "live" == remoteSelection )
        {
            PerformAssetStoreRemoteLiveSmokeTests();
        }
        else
        if ( "share" == remoteSelection )
        {
            PerformAssetStoreShareTests();
        }
        else
        if ( "shares" == remoteSelection )
        {
            PerformAssetStoreRemoteSharesTests();
        }
        else
        if ( "faults" == remoteSelection )
        {
            PerformAssetStoreRemoteFaultTests();
            PerformAssetStoreRemoteSignInRoleTests();
        }
        else
        if ( "files" == remoteSelection )
        {
            PerformAssetStoreRemoteSharesTests();
            PerformAssetStoreShareTests();
        }
        else
        if ( "1" == remoteSelection )
        {
            PerformAssetStoreRemoteUnitTests();
            PerformAssetStoreRemoteServiceVfsTablesTests();
            PerformAssetStoreRemoteServicePostgreSqlTests();
            PerformAssetStoreRemoteFaultTests();
            PerformAssetStoreRemoteSignInRoleTests();
            PerformAssetStoreRemoteSharesTests();
            PerformAssetStoreShareTests();
            PerformAssetStoreRemoteLiveSmokeTests();
        }
        else
        if ( GUCEF_NULL != toolsOnly && '1' == toolsOnly[ 0 ] )
        {
            PerformAssetToolsMcpFakeTests();
            PerformAssetToolsMcpLocalTests();
            PerformAssetToolsMcpRemoteUnitTests();
            PerformAssetToolsMcpRemoteVfsTablesTests();
            PerformAssetToolsMcpRemotePostgreSqlTests();
            PerformPackProjectToolTests();
        }
        else
        {
            PerformPackStorageLayoutTests();
            PerformNormalisationTests();
            PerformDownloadTests();
            PerformLibraryFileSystemAccessTests();
            PerformImageCacheTests();
            PerformAssetStorePluginLoaderTests();
            PerformPrimaryStoreVfsTablesTests();
            PerformPrimaryStorePostgreSqlTests();
            PerformFileSearchTests();
            PerformFileSearchPostgreSqlTests();
            PerformFileSearchRemoteTests();
            PerformPackIndexVfsTablesTests();
            PerformPackIndexPostgreSqlTests();
            PerformReprocessVfsTablesTests();
            PerformReprocessPostgreSqlTests();
            PerformRevisionUnitTests();
            PerformRevisionVfsTablesTests();
            PerformRevisionPostgreSqlTests();
            PerformRevisionServiceUnitTests();
            PerformRevisionServiceVfsTablesTests();
            PerformRevisionServicePostgreSqlTests();
            PerformCurationServiceUnitTests();
            PerformCurationServiceVfsTablesTests();
            PerformCurationServicePostgreSqlTests();
            PerformStorageScanVfsTablesTests();
            PerformStorageScanPostgreSqlTests();
            PerformConversionVfsTablesTests();
            PerformConversionPostgreSqlTests();
            PerformWebSignInTests();
            PerformAssetStoreServiceUnitTests();
            PerformAssetStoreServiceVfsTablesTests();
            PerformAssetStoreServicePostgreSqlTests();
            PerformLibrarySyncUnitTests();
            PerformLibrarySyncVfsTablesTests();
            PerformLibrarySyncPostgreSqlTests();
            PerformServiceSettingsUnitTests();
            PerformServiceSettingsVfsTablesTests();
            PerformServiceSettingsPostgreSqlTests();
            PerformAssetStoreRemoteUnitTests();
            PerformAssetStoreRemoteServiceVfsTablesTests();
            PerformAssetStoreRemoteServicePostgreSqlTests();
            PerformAssetStoreRemoteFaultTests();
            PerformAssetStoreRemoteSignInRoleTests();
            PerformAssetStoreRemoteSharesTests();
            PerformAssetStoreShareTests();
            PerformAssetStoreRemoteLiveSmokeTests();
            PerformAssetToolsMcpFakeTests();
            PerformAssetToolsMcpLocalTests();
            PerformAssetToolsMcpRemoteUnitTests();
            PerformAssetToolsMcpRemoteVfsTablesTests();
            PerformAssetToolsMcpRemotePostgreSqlTests();
            PerformPackProjectToolTests();
        }

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefASSETSTORE_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        ASSETSTORETEST::TearDownTestEnvironment();
        // a run that passed leaves nothing behind; the files of one that failed stay for the diagnosis
        if ( 0 == GUCEF_TESTFW_EXITCODE )
        {
            if ( !ASSETSTORETEST::RemoveTestData() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "The test data below " << ASSETSTORETEST::TestRootDirectory() << " cannot be removed" );
            }
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "The test data stays below " << ASSETSTORETEST::TestRootDirectory() );
        }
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
