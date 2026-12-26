/*
 *  gucefMULTIPLAY_TestApp: Application for testing gucefMULTIPLAY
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_MULTIPLAY_H
#include "gucefMULTIPLAY.h"
#define GUCEF_MULTIPLAY_H
#endif /* GUCEF_MULTIPLAY_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTPASSIVEURLSERVERLISTPROVIDER_H
#include "TestPassiveUrlServerListProvider.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTPASSIVEURLSERVERLISTPROVIDER_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTPASSIVEURLSERVERLISTPROVIDER_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTSERVERLIST_H
#include "TestServerList.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTSERVERLIST_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTSERVERLIST_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTLISTINGS_H
#include "TestListings.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTLISTINGS_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTLISTINGS_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTLOBBY_H
#include "TestLobby.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTLOBBY_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTLOBBY_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTIDENTITY_H
#include "TestIdentity.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTIDENTITY_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTIDENTITY_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTAUTHIDENTITY_H
#include "TestAuthIdentity.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTAUTHIDENTITY_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTAUTHIDENTITY_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTIRCCHAT_H
#include "TestIrcChat.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTIRCCHAT_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTIRCCHAT_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTGUCEFLOBBY_H
#include "TestGucefLobby.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTGUCEFLOBBY_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTGUCEFLOBBY_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHMODEL_H
#include "TestMatchModel.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHMODEL_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHMODEL_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDECISIONS_H
#include "TestMatchDecisions.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDECISIONS_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDECISIONS_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDRAFT_H
#include "TestMatchDraft.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDRAFT_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHDRAFT_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHCONTAINER_H
#include "TestMatchContainer.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHCONTAINER_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHCONTAINER_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHBOOK_H
#include "TestMatchBook.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHBOOK_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHBOOK_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTMATCHALERTS_H
#include "TestMatchAlerts.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTMATCHALERTS_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTMATCHALERTS_H ? */

#ifndef GUCEF_MULTIPLAY_TESTAPP_TESTASYNCLOBBY_H
#include "TestAsyncLobby.h"
#define GUCEF_MULTIPLAY_TESTAPP_TESTASYNCLOBBY_H
#endif /* GUCEF_MULTIPLAY_TESTAPP_TESTASYNCLOBBY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Whether the test suite with the given Perform...Tests() function name should be run. By default all are; when the
 *  environment variable GUCEF_TEST_ONLY_SUITES holds a comma separated list, only the Perform...Tests() functions
 *  whose name contains one of the entries (case insensitive) are run. Without the variable, or empty, everything runs.
 *      GUCEF_TEST_ONLY_SUITES=GucefLobby ./gucefMULTIPLAY_TestApp
 */
static bool
IsSuiteEnabled( const char* suiteFunctionName )
{GUCEF_TRACE;

    static const GUCEF::CORE::CString filter = GUCEF::CORE::GetEnv( "GUCEF_TEST_ONLY_SUITES" ).Uppercase();
    if ( filter.IsNULLOrEmpty() )
        return true;

    const GUCEF::CORE::CString name = GUCEF::CORE::CString( suiteFunctionName ).Uppercase();
    GUCEF::CORE::CString::StringVector entries = filter.ParseElements( ',', false );
    for ( size_t i=0; i<entries.size(); ++i )
        if ( !entries[ i ].IsNULLOrEmpty() && name.HasSubstr( entries[ i ] ) >= 0 )
            return true;
    return false;
}

#define RUN_SUITE( suiteFunction )  if ( IsSuiteEnabled( #suiteFunction ) ) suiteFunction()

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        // Initialize systems
        CORE::CCoreGlobal::Instance();
        COMCORE::CComCoreGlobal::Instance();

        // DRN links are encrypted by default: x25519 and the ciphers come from codecspluginMONOCYPHER
        {
            #ifdef GUCEF_DEBUG_MODE
            const char* cryptoPlugins[ 2 ] = { "$MODULEDIR$/codecspluginMONOCYPHER_d", "$MODULEDIR$/codecspluginMONOCYPHER" };
            #else
            const char* cryptoPlugins[ 2 ] = { "$MODULEDIR$/codecspluginMONOCYPHER", "$MODULEDIR$/codecspluginMONOCYPHER_d" };
            #endif
            CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
            if ( !pluginControl.AddPluginFromDir( cryptoPlugins[ 0 ], "test", true ) )
                pluginControl.AddPluginFromDir( cryptoPlugins[ 1 ], "test", true );
        }

        // As a child process of the tests the test app can be a lobby server and nothing else
        if ( argc > 2 && 0 == strcmp( argv[ 1 ], GUCEF_MULTIPLAY_TESTAPP_LOBBYSERVER_ONLY_ARG ) )
            return RunLobbyServerOnly( argv[ 2 ] );
        SetTestAppExecutable( argv[ 0 ] );

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefMULTIPLAY_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefMULTIPLAY_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        RUN_SUITE( PerformPassiveUrlServerListProviderTests );
        RUN_SUITE( PerformServerListTests );
        RUN_SUITE( PerformListingTests );
        RUN_SUITE( PerformLobbyTests );
        RUN_SUITE( PerformIdentityTests );
        RUN_SUITE( PerformAuthIdentityTests );
        RUN_SUITE( PerformIrcChatTests );
        RUN_SUITE( PerformGucefLobbyTests );
        RUN_SUITE( PerformGucefLobbyAuthTests );
        RUN_SUITE( PerformMatchModelTests );
        RUN_SUITE( PerformMatchDecisionTests );
        RUN_SUITE( PerformMatchDraftTests );
        RUN_SUITE( PerformMatchContainerTests );
        RUN_SUITE( PerformMatchBookTests );
        RUN_SUITE( PerformMatchAlertTests );
        RUN_SUITE( PerformAsyncLobbyTests );

        // The factories of the plugins the tests loaded go away with them, before the global systems do
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefMULTIPLAY_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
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
