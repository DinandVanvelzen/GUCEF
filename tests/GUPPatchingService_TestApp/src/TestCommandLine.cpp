/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "GUPPatchingService_CCommandLine.h"

#include "TestCommandLine.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUPPATCHINGSERVICE;

namespace {

/** Parses the arguments, separated by '|' */
bool
ParseText( const char* text, CCommandLine& commandLine, CORE::CString& error )
{
    commandLine = CCommandLine();
    const CORE::CString::StringVector arguments = CORE::CString( text ).ParseElements( '|', false );
    return commandLine.Parse( arguments, error );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCommandLineTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService command line TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "CommandLine" );

    GUCEF_TESTFW_TESTCASE( "CommandLine: the service, the verbs, their targets and the options" )
    try
    {
        CCommandLine commandLine;
        CORE::CString error;
        ASSERT_TRUE( commandLine.Parse( CORE::CString::StringVector(), error ) );
        ASSERT_TRUE( CCommandLine::VERB_NONE == commandLine.verb && commandLine.IsAllTargets() && -1 == commandLine.minimalLogLevel );

        ASSERT_TRUE( ParseText( "--console|configPath=/etc/gup/caf\xC3\xA9.json", commandLine, error ) );
        ASSERT_TRUE( CCommandLine::VERB_NONE == commandLine.verb && commandLine.configPath == "/etc/gup/caf\xC3\xA9.json" );

        ASSERT_TRUE( ParseText( "UPDATE|svc|bootstrapConfigPath=b.ini|logFile=x=y.txt|minimalLogLevel=3|--verbose", commandLine, error ) );
        ASSERT_TRUE( CCommandLine::VERB_UPDATE == commandLine.verb && commandLine.target == "svc" && !commandLine.IsAllTargets() );
        ASSERT_TRUE( commandLine.bootstrapConfigPath == "b.ini" && commandLine.logFile == "x=y.txt" && 3 == commandLine.minimalLogLevel && commandLine.verbose );

        ASSERT_TRUE( ParseText( "check|all", commandLine, error ) && CCommandLine::VERB_CHECK == commandLine.verb && commandLine.IsAllTargets() );
        ASSERT_TRUE( ParseText( "verify", commandLine, error ) && CCommandLine::VERB_VERIFY == commandLine.verb && commandLine.IsAllTargets() );
        ASSERT_TRUE( ParseText( "repair|caf\xC3\xA9", commandLine, error ) && commandLine.target == "caf\xC3\xA9" );
        ASSERT_TRUE( ParseText( "status", commandLine, error ) && CCommandLine::VERB_STATUS == commandLine.verb );
        ASSERT_TRUE( ParseText( "validate", commandLine, error ) && CCommandLine::VERB_VALIDATE == commandLine.verb );
        ASSERT_TRUE( ParseText( "launch|game", commandLine, error ) && CCommandLine::VERB_LAUNCH == commandLine.verb && commandLine.target == "game" );
        ASSERT_TRUE( ParseText( "--help", commandLine, error ) && commandLine.help );
        ASSERT_TRUE( ParseText( "-h", commandLine, error ) && commandLine.help );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: the verb pair takes the hub, the code and the device name, as options with a value or as settings" )
    try
    {
        CCommandLine commandLine;
        CORE::CString error;
        ASSERT_TRUE( ParseText( "pair|--hub|hub.lab:47831|--code|K7QM-3XRD-9HTV-W2PA|--name|caf\xC3\xA9 node|configPath=c.json", commandLine, error ) );
        ASSERT_TRUE( CCommandLine::VERB_PAIR == commandLine.verb && commandLine.hub == "hub.lab:47831" && commandLine.code == "K7QM-3XRD-9HTV-W2PA" );
        ASSERT_TRUE( commandLine.deviceName == "caf\xC3\xA9 node" && commandLine.configPath == "c.json" );
        ASSERT_TRUE( ParseText( "pair|hub=discover|code=k7qm3xrd9htvw2pa", commandLine, error ) );
        ASSERT_TRUE( commandLine.hub == "discover" && commandLine.code == "k7qm3xrd9htvw2pa" && commandLine.deviceName.IsNULLOrEmpty() );
        ASSERT_TRUE( CORE::CString( CCommandLine::VerbToString( CCommandLine::VERB_PAIR ) ) == "pair" );

        // without the hub or the code, with a target, with a missing value, or the options with another verb
        ASSERT_FALSE( ParseText( "pair|--hub|hub.lab:47831", commandLine, error ) );
        ASSERT_TRUE( error.HasSubstr( "--code" ) >= 0 );
        ASSERT_FALSE( ParseText( "pair|--code|K7QM-3XRD-9HTV-W2PA", commandLine, error ) );
        ASSERT_FALSE( ParseText( "pair|svc|--hub|h:1|--code|K7QM-3XRD-9HTV-W2PA", commandLine, error ) );
        ASSERT_FALSE( ParseText( "pair|--hub|h:1|--code", commandLine, error ) );
        ASSERT_FALSE( ParseText( "update|--hub|h:1", commandLine, error ) );
        ASSERT_FALSE( ParseText( "status|code=K7QM-3XRD-9HTV-W2PA", commandLine, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: the verb pair can take the code from an environment variable, pin the key of the hub and name the session address to keep" )
    try
    {
        CCommandLine commandLine;
        CORE::CString error;
        CORE::SetEnvOverride( "GUPTEST_PAIRING_CODE", "K7QM-3XRD-9HTV-W2PA" );
        ASSERT_TRUE( ParseText( "pair|--hub|hub.lab:47815|--code-env|GUPTEST_PAIRING_CODE|--hub-key|0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef|--save-hub|hub.lab:47814|--name|lab-03", commandLine, error ) );
        ASSERT_TRUE( commandLine.code == "K7QM-3XRD-9HTV-W2PA" && commandLine.codeEnvironment == "GUPTEST_PAIRING_CODE" );
        ASSERT_TRUE( commandLine.hubKey.Length() == 64 && commandLine.saveHub == "hub.lab:47814" && commandLine.deviceName == "lab-03" );

        // a variable that holds nothing, a key that is no key, and the options of another verb
        ASSERT_FALSE( ParseText( "pair|--hub|hub.lab:47815|--code-env|GUPTEST_NO_SUCH_VARIABLE", commandLine, error ) );
        ASSERT_TRUE( error.HasSubstr( "--code-env" ) >= 0 );
        ASSERT_FALSE( ParseText( "pair|--hub|h:1|--code-env|GUPTEST_PAIRING_CODE|--hub-key|abc", commandLine, error ) );
        ASSERT_FALSE( ParseText( "status|--save-hub|h:1", commandLine, error ) );
        ASSERT_FALSE( ParseText( "status|--hub-key|0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef", commandLine, error ) );
        CORE::SetEnvOverride( "GUPTEST_PAIRING_CODE", "" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: what is not a command line of the tool is refused with the reason" )
    try
    {
        CCommandLine commandLine;
        CORE::CString error;
        ASSERT_FALSE( ParseText( "install", commandLine, error ) );
        ASSERT_TRUE( error.HasSubstr( "install" ) >= 0 );
        ASSERT_FALSE( ParseText( "update|a|b", commandLine, error ) );
        ASSERT_FALSE( ParseText( "--force", commandLine, error ) );
        ASSERT_FALSE( ParseText( "check|speed=fast", commandLine, error ) );
        ASSERT_FALSE( ParseText( "check|configPath=", commandLine, error ) );
        ASSERT_FALSE( ParseText( "check|minimalLogLevel=loud", commandLine, error ) );
        ASSERT_FALSE( ParseText( "launch", commandLine, error ) );
        ASSERT_FALSE( ParseText( "validate|svc", commandLine, error ) );
        ASSERT_FALSE( ParseText( "=value", commandLine, error ) );

        CORE::CString::StringVector usage;
        CCommandLine::GetUsage( usage );
        ASSERT_TRUE( usage.size() > 5 );
        ASSERT_TRUE( CORE::CString( CCommandLine::VerbToString( CCommandLine::VERB_REPAIR ) ) == "repair" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
