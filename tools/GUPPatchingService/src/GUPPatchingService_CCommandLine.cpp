/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "GUPPatchingService_CCommandLine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    // ByteSize() counts the terminating null
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** Splits "key=value" at the first '='; false when there is none or the key is empty */
bool
SplitKeyValue( const CORE::CString& argument, CORE::CString& key, CORE::CString& value )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( argument );
    const char* chars = argument.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        if ( '=' == chars[ i ] )
        {
            if ( 0 == i )
                return false;
            key.Set( chars, i );
            value.Set( chars + i + 1, bytes - i - 1 );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
ParseVerb( const CORE::CString& text, CCommandLine::TVerb& verb, bool& applySelfUpdate )
{GUCEF_TRACE;

    // the helper of a self update is the verb update of one target that applies by itself
    if ( text.Equals( "apply-self-update", false ) )
    {
        verb = CCommandLine::VERB_UPDATE;
        applySelfUpdate = true;
        return true;
    }
    const CCommandLine::TVerb verbs[] = { CCommandLine::VERB_CHECK, CCommandLine::VERB_UPDATE, CCommandLine::VERB_VERIFY, CCommandLine::VERB_REPAIR,
                                          CCommandLine::VERB_STATUS, CCommandLine::VERB_VALIDATE, CCommandLine::VERB_LAUNCH, CCommandLine::VERB_PAIR };
    for ( UInt32 i=0; i<sizeof( verbs ) / sizeof( verbs[ 0 ] ); ++i )
    {
        if ( text.Equals( CCommandLine::VerbToString( verbs[ i ] ), false ) )
        {
            verb = verbs[ i ];
            return true;
        }
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCommandLine::CCommandLine( void )
    : verb( VERB_NONE )
    , target()
    , configPath()
    , bootstrapConfigPath()
    , logFile()
    , minimalLogLevel( -1 )
    , help( false )
    , verbose( false )
    , applySelfUpdate( false )
    , hub()
    , code()
    , deviceName()
    , codeEnvironment()
    , hubKey()
    , saveHub()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCommandLine::IsAllTargets( void ) const
{GUCEF_TRACE;

    return target.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const char*
CCommandLine::VerbToString( TVerb verb )
{GUCEF_TRACE;

    switch ( verb )
    {
        case VERB_CHECK: return "check";
        case VERB_UPDATE: return "update";
        case VERB_VERIFY: return "verify";
        case VERB_REPAIR: return "repair";
        case VERB_STATUS: return "status";
        case VERB_VALIDATE: return "validate";
        case VERB_LAUNCH: return "launch";
        case VERB_PAIR: return "pair";
        case VERB_NONE:
        default: return "service";
    }
}

/*-------------------------------------------------------------------------*/

bool
CCommandLine::Parse( const CORE::CString::StringVector& arguments, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    UInt32 positional = 0;
    for ( size_t i=0; i<arguments.size(); ++i )
    {
        const CORE::CString argument = arguments[ i ].Trim( true ).Trim( false );
        if ( argument.IsNULLOrEmpty() )
            continue;

        if ( argument.StartsWith( "-" ) )
        {
            if ( argument == "--console" )
                continue;
            if ( argument == "--help" || argument == "-h" || argument == "-?" )
            {
                help = true;
                continue;
            }
            if ( argument == "--verbose" )
            {
                verbose = true;
                continue;
            }
            if ( argument == "--hub" || argument == "--code" || argument == "--name" || argument == "--code-env" || argument == "--hub-key" || argument == "--save-hub" )
            {
                // the options of pair take the next argument as their value
                if ( i + 1 >= arguments.size() || arguments[ i + 1 ].Trim( true ).Trim( false ).IsNULLOrEmpty() )
                {
                    error = "the option " + argument + " needs a value";
                    return false;
                }
                const CORE::CString optionValue = arguments[ ++i ].Trim( true ).Trim( false );
                if ( argument == "--hub" )
                    hub = optionValue;
                else
                if ( argument == "--code" )
                    code = optionValue;
                else
                if ( argument == "--code-env" )
                    codeEnvironment = optionValue;
                else
                if ( argument == "--hub-key" )
                    hubKey = optionValue;
                else
                if ( argument == "--save-hub" )
                    saveHub = optionValue;
                else
                    deviceName = optionValue;
                continue;
            }
            error = "the option \"" + argument + "\" is not known";
            return false;
        }

        CORE::CString key;
        CORE::CString value;
        if ( SplitKeyValue( argument, key, value ) )
        {
            if ( key.Equals( "configPath", false ) )
                configPath = value;
            else
            if ( key.Equals( "bootstrapConfigPath", false ) )
                bootstrapConfigPath = value;
            else
            if ( key.Equals( "logFile", false ) )
                logFile = value;
            else
            if ( key.Equals( "hub", false ) )
                hub = value;
            else
            if ( key.Equals( "code", false ) )
                code = value;
            else
            if ( key.Equals( "name", false ) )
                deviceName = value;
            else
            if ( key.Equals( "minimalLogLevel", false ) )
            {
                minimalLogLevel = CORE::StringToInt32( value, -1 );
                if ( minimalLogLevel < 0 )
                {
                    error = "the minimalLogLevel \"" + value + "\" is not a number of 0 or more";
                    return false;
                }
            }
            else
            {
                error = "the setting \"" + key + "\" is not known";
                return false;
            }
            if ( value.IsNULLOrEmpty() )
            {
                error = "the setting \"" + key + "\" has no value";
                return false;
            }
            continue;
        }

        ++positional;
        if ( 1 == positional )
        {
            if ( !ParseVerb( argument, verb, applySelfUpdate ) )
            {
                error = "\"" + argument + "\" is not a verb: check, update, verify, repair, status, validate, launch, pair or apply-self-update";
                return false;
            }
        }
        else
        if ( 2 == positional )
        {
            if ( VERB_VALIDATE == verb || VERB_PAIR == verb )
            {
                error = "the verb " + CORE::CString( VerbToString( verb ) ) + " takes no target";
                return false;
            }
            target = argument.Equals( "all", false ) && VERB_LAUNCH != verb ? CORE::CString::Empty : argument;
        }
        else
        {
            error = "too many arguments: \"" + argument + "\"";
            return false;
        }
    }
    if ( applySelfUpdate && ( target.IsNULLOrEmpty() || target.Equals( "all", false ) ) && !help )
    {
        error = "the verb apply-self-update needs the target to update";
        return false;
    }
    if ( VERB_LAUNCH == verb && target.IsNULLOrEmpty() && !help )
    {
        error = "the verb launch needs a target";
        return false;
    }
    // the code from the environment of this process: nobody else can read it there as they can read a command line
    if ( VERB_PAIR == verb && !help && code.IsNULLOrEmpty() && !codeEnvironment.IsNULLOrEmpty() )
        code = CORE::GetEnv( codeEnvironment );
    if ( VERB_PAIR == verb && !help && ( hub.IsNULLOrEmpty() || code.IsNULLOrEmpty() ) )
    {
        error = "the verb pair needs --hub <host:port|discover> and --code <code> (or --code-env <variable> with the code in it)";
        return false;
    }
    if ( VERB_PAIR == verb && !help && !hubKey.IsNULLOrEmpty() && 64 != hubKey.Length() )
    {
        error = "--hub-key is the static key of the hub as 64 hexadecimal digits";
        return false;
    }
    if ( VERB_PAIR != verb && ( !hub.IsNULLOrEmpty() || !code.IsNULLOrEmpty() || !deviceName.IsNULLOrEmpty() || !codeEnvironment.IsNULLOrEmpty() ||
                                !hubKey.IsNULLOrEmpty() || !saveHub.IsNULLOrEmpty() ) )
    {
        error = "--hub, --code, --code-env, --hub-key, --save-hub and --name are options of the verb pair";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCommandLine::GetUsage( CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    lines.clear();
    lines.push_back( "Usage:" );
    lines.push_back( "  GUPPatchingService [--console] [options]                      the resident service: recovers, then updates by schedule" );
    lines.push_back( "  GUPPatchingService check [<target>|all] [options]             is a newer release there" );
    lines.push_back( "  GUPPatchingService update [<target>|all] [options]            prepare and apply now (no schedule or window, dependencies kept)" );
    lines.push_back( "  GUPPatchingService verify [<target>|all] [options]            rehash the install against its release" );
    lines.push_back( "  GUPPatchingService repair [<target>|all] [options]            verify, then fetch and apply what differs" );
    lines.push_back( "  GUPPatchingService status [<target>|all] [options]            the targets as JSON" );
    lines.push_back( "  GUPPatchingService apply-self-update <target> [options]       the helper of a self update: update the target, which is this service, from outside it" );
    lines.push_back( "  GUPPatchingService validate [options]                         check the settings and stop" );
    lines.push_back( "  GUPPatchingService launch <target> [options]                  start the product with its launch plan" );
    lines.push_back( "  GUPPatchingService pair --hub <host:port|discover> --code <code> [--name <device name>] [options]" );
    lines.push_back( "                                                                pair with a fleet hub once (the code of its pairing window)" );
    lines.push_back( "      --code-env <variable>     the code is in this environment variable, not on the command line" );
    lines.push_back( "      --hub-key <hex>           the hub has to prove this static key (64 hexadecimal digits)" );
    lines.push_back( "      --save-hub <host:port>    afterwards enable the section Hub of the settings file with this session address and the key" );
    lines.push_back( "Options:" );
    lines.push_back( "  configPath=<file>            the settings (default: GUPPatchingService.json beside the executable)" );
    lines.push_back( "  bootstrapConfigPath=<file>   the plugins (default: GUPPatchingService_bootstrap.ini beside the executable)" );
    lines.push_back( "  logFile=<file>               the log file; minimalLogLevel=<n> its level" );
    lines.push_back( "  --console                    run the service in the terminal; --verbose the log on the console; --help this text" );
    lines.push_back( "Exit codes: 0 done, 1 failed, 2 usage." );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
