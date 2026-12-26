/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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

#ifndef TESTHOOKMEMBERS_H
#include "TestHookMembers.h"
#define TESTHOOKMEMBERS_H
#endif /* TESTHOOKMEMBERS_H ? */

#ifndef TESTHOOKREVISIONS_H
#include "TestHookRevisions.h"
#define TESTHOOKREVISIONS_H
#endif /* TESTHOOKREVISIONS_H ? */

#ifndef TESTHOOKTARGETS_H
#include "TestHookTargets.h"
#define TESTHOOKTARGETS_H
#endif /* TESTHOOKTARGETS_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#include "TestHookConversion.h"
#include "TestHookPackIndex.h"
#include "TestHookClipHarvest.h"
#include "TestPipelineOperations.h"
#include "TestRenderHook.h"
#include "TestPackProjectSchemas.h"
#include "TestStorePackSourceResolver.h"
#include "TestCookPhaseLock.h"
#include "TestStorePackBuild.h"
#include "TestPackProjectHook.h"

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
        CORE::AppendToPath( logFilename, "AssetStoreConverterHook_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger consoleOut;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( consoleOut.GetLogger() );

        CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

        GUCEF_TESTFW_INIT( "AssetStoreConverterHook_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // the module, the converter plugins and the database backends
        ASSETSTORE::CAssetStoreGlobal::Instance();
        // what an earlier run left (it keeps its files when it fails) does not add up
        HOOKTEST::RemoveTestData();
        const bool ready = HOOKTEST::SetUpTestEnvironment();
        GUCEF_TESTFW_TESTCASE( "Setup: the JSON, zlib, image and glTF plugins load" )
            GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
            try
            {
                GUCEF_TESTFW_ASSERT_TRUE( ready );
            }
            catch ( ... )
            {
                GUCEF_TESTFW_ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        // GUCEF_TEST_PACKPROJECT_ONLY=1 runs the suite of the pack projects through the programs only
        if ( ready && "1" == GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_PACKPROJECT_ONLY" ) )
            PerformPackProjectHookTests();
        else
        if ( ready )
        {
            PerformHookUnitTests();
            PerformPipelineOperationTests();
            PerformRenderHookTests();
            PerformHookPrimaryStoreVfsTablesTests();
            PerformHookPrimaryStorePostgreSqlTests();
            PerformHookPackIndexVfsTablesTests();
            PerformHookPackIndexPostgreSqlTests();
            PerformHookClipHarvestTests();
            PerformHookArchiveMemberTests();
            PerformHookRegenerationCacheTests();
            PerformHookRevisionTests();
            PerformHookOgreNextRevisionTests();
            PerformHookCookTargetTests();
            PerformPackProjectSchemaTests();
            PerformStorePackSourceResolverTests();
            PerformCookPhaseLockTests();
            PerformStorePackBuildTests();
            PerformPackProjectHookTests();
        }

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "AssetStoreConverterHook_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        HOOKTEST::TearDownTestEnvironment();
        // a run that passed leaves nothing behind; the files of one that failed stay for the diagnosis
        if ( 0 == GUCEF_TESTFW_EXITCODE )
        {
            if ( !HOOKTEST::RemoveTestData() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "The test data below " << HOOKTEST::TestRootDirectory() << " cannot be removed" );
            }
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "The test data stays below " << HOOKTEST::TestRootDirectory() );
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
