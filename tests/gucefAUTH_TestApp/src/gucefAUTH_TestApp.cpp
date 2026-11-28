/*
 *  gucefAUTH_TestApp: Application for testing gucefAUTH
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
#include <signal.h>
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_AUTH_H
#include "gucefAUTH.h"
#define GUCEF_AUTH_H
#endif /* GUCEF_AUTH_H ? */

#include "TestPump.h"
#include "TestAccountRef.h"
#include "TestAuthTypes.h"
#include "TestSettings.h"
#include "TestAccountProfile.h"
#include "TestCredentialStore.h"
#include "TestCredentialStoreKeyFile.h"
#include "TestKeyring.h"
#include "TestLinkStore.h"
#include "TestDescriptors.h"
#include "TestAuthManager.h"
#include "TestMailOAuth.h"
#include "TestAccessTokenKeeper.h"
#include "TestWebSessionSignIn.h"
#include "TestOpenId2Backend.h"
#include "TestUnavailableProviders.h"
#include "TestJwt.h"
#include "TestOAuth2Protocol.h"
#include "TestOAuth2Flows.h"
#include "TestOAuth2Tls.h"
#include "TestOAuth2Verify.h"
#include "TestSealedFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether a group of tests runs: all do, unless the environment variable GUCEF_AUTH_TESTS names some */
static bool
RunGroup( const char* name )
{
    const char* selected = getenv( "GUCEF_AUTH_TESTS" );
    return GUCEF_NULL == selected || '\0' == selected[ 0 ] || GUCEF_NULL != strstr( selected, name );
}

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    // A peer that goes away in the middle of a handshake (the tests of certificates that are not trusted) must not end the process
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    signal( SIGPIPE, SIG_IGN );
    #endif

    try
    {
        // Initialize systems
        CORE::CCoreGlobal::Instance();
        COMCORE::CComCoreGlobal::Instance();
        AUTH::CAuthGlobal::Instance();

        // The credential store seals with xchacha20-poly1305 and the links are signed with ed25519: both come from codecspluginMONOCYPHER.
        // The link store and the settings are written as json: dstorepluginJSONPARSER
        LoadTestPlugin( "codecspluginMONOCYPHER" );
        JsonCodecAvailable();

        // The credential store and link store tests start this application again as a second process that writes into a
        // store: it runs no tests, writes no log and no results
        if ( IsCredentialStoreHelperRun() )
        {
            int helperExitCode = RunCredentialStoreHelper();
            CORE::CCoreGlobal::Instance()->GetTaskManager().RequestAllThreadsToStop( true, false, 5000 );
            CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );
            return helperExitCode;
        }
        if ( IsLinkStoreHelperRun() )
        {
            int helperExitCode = RunLinkStoreHelper();
            CORE::CCoreGlobal::Instance()->GetTaskManager().RequestAllThreadsToStop( true, false, 5000 );
            CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );
            return helperExitCode;
        }

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefAUTH_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefAUTH_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // The module has no OpenID 2.0 provider of its own: this is the backend of the tests, registered the way a plugin registers one
        CTestOpenId2Backend openId2Backend;
        SetTestOpenId2Backend( &openId2Backend );

        // GUCEF_AUTH_TESTS holds the names of the groups to run, all of them when it is empty
        if ( RunGroup( "AccountRef" ) )     PerformAccountRefTests();
        if ( RunGroup( "AuthTypes" ) )      PerformAuthTypesTests();
        if ( RunGroup( "Settings" ) )       PerformSettingsTests();
        if ( RunGroup( "AccountProfile" ) ) PerformAccountProfileTests();
        if ( RunGroup( "SealedFile" ) )     PerformSealedFileTests();
        if ( RunGroup( "CredentialStore" ) ) PerformCredentialStoreTests();
        if ( RunGroup( "CredentialKeyFile" ) ) PerformCredentialStoreKeyFileTests();
        if ( RunGroup( "Keyring" ) )        PerformKeyringTests();
        if ( RunGroup( "LinkStore" ) )      PerformLinkStoreTests();
        if ( RunGroup( "Descriptors" ) )    PerformDescriptorTests();
        if ( RunGroup( "AuthManager" ) )    PerformAuthManagerTests();
        if ( RunGroup( "UnavailableProviders" ) ) PerformUnavailableProviderTests();
        if ( RunGroup( "MailOAuth" ) )      PerformMailOAuthTests();
        if ( RunGroup( "AccessTokenKeeper" ) ) PerformAccessTokenKeeperTests();
        if ( RunGroup( "WebSessionSignIn" ) ) PerformWebSessionSignInTests();

        // The login engine over https with the native HTTP client backend, which has to be the only one there: before the plugin is loaded again
        if ( RunGroup( "OAuth2Tls" ) )      PerformOAuth2TlsTests();

        // The HTTP client for https is the plugin httpclientpluginCURL, as in the shipped game; the group above has loaded it when it ran
        HttpsBackendAvailable();

        if ( RunGroup( "Jwt" ) )            PerformJwtTests();
        if ( RunGroup( "OAuth2Protocol" ) ) PerformOAuth2ProtocolTests();
        if ( RunGroup( "OAuth2Flows" ) )    PerformOAuth2FlowTests();
        if ( RunGroup( "OAuth2Verify" ) )   PerformOAuth2VerifyTests();

        // The HTTP client of the login engine keeps the backend of the plugin it used: it lets go of it before the plugin goes
        AUTH::CAuthGlobal::Instance()->GetOAuth2Engine()->ReleaseHttpBackends();

        // The threads of the pools end here, not at the end of the process: what a TLS library keeps per thread is released when they do
        CORE::CCoreGlobal::Instance()->GetTaskManager().RequestAllThreadsToStop( true, false, 5000 );
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "https" );

        // The backend of the tests goes the way a plugin takes its backend away
        SetTestOpenId2Backend( GUCEF_NULL );

        // The factories of the plugins the tests loaded go away with them, before the global systems do
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefAUTH_TestApp_Results.xml" );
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

/*-------------------------------------------------------------------------*/
