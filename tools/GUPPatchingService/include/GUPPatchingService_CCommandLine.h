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

#ifndef GUPPATCHINGSERVICE_CCOMMANDLINE_H
#define GUPPATCHINGSERVICE_CCOMMANDLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The command line of the tool: an optional verb with an optional target, options of the form key=value and the
 *  switches --console, --help and --verbose.
 *
 *      GUPPatchingService [--console] [configPath=<file>] [bootstrapConfigPath=<file>] [logFile=<file>] [minimalLogLevel=<n>]
 *      GUPPatchingService check|update|verify|repair|status [<target>|all] [options]
 *      GUPPatchingService apply-self-update <target> [options]
 *      GUPPatchingService validate [options]
 *      GUPPatchingService launch <target> [options]
 *      GUPPatchingService pair --hub <host:port|discover> (--code <code> | --code-env <variable>) [--name <device name>]
 *                              [--hub-key <64 hex digits>] [--save-hub <host:port>] [options]
 *
 *  The verb apply-self-update is the helper that the resident service starts outside its own control group to replace
 *  itself (a target with selfUpdate): it is the verb update of that target, which applies instead of handing over.
 *  Without a verb the tool is the resident service. "all" (or no target) is every target. The arguments come from
 *  CORE::GetProcessArguments(), so they are the same on every platform; a Windows service started by the service
 *  control manager may get none (its configuration is then the default file, see the README).
 */
class CCommandLine
{
    public:

    enum EVerb
    {
        VERB_NONE = 0   ,   /**< the resident service */
        VERB_CHECK      ,
        VERB_UPDATE     ,
        VERB_VERIFY     ,
        VERB_REPAIR     ,
        VERB_STATUS     ,
        VERB_VALIDATE   ,
        VERB_LAUNCH     ,
        VERB_PAIR           /**< pairs the node with a fleet hub once and keeps the device credentials */
    };
    typedef enum EVerb TVerb;

    TVerb verb;
    CORE::CString target;               /**< empty for every target */
    CORE::CString configPath;
    CORE::CString bootstrapConfigPath;
    CORE::CString logFile;
    Int32 minimalLogLevel;              /**< -1 when not given */
    bool help;
    bool verbose;                       /**< the log lines on the console too, not only the answers of a verb */
    bool applySelfUpdate;               /**< the verb apply-self-update: the helper of a self update, the verb update of one target that applies it itself */
    CORE::CString hub;                  /**< pair: "host:port" of the hub's pairing listener or "discover" */
    CORE::CString code;                 /**< pair: the one-time pairing code; a secret, never logged */
    CORE::CString deviceName;           /**< pair: the name of the device at the hub; empty for the default */
    CORE::CString codeEnvironment;      /**< pair: the environment variable that holds the code instead of the command line (which every user of the machine can read); the code is taken from it */
    CORE::CString hubKey;               /**< pair: the static key of the hub the pairing has to prove (64 hex digits); empty: the one of the settings */
    CORE::CString saveHub;              /**< pair: "host:port" of the session listener of the hub: after a pairing the section Hub of the settings file is enabled with it and the key */

    CCommandLine( void );

    /**
     *  Reads the arguments (without the program path)
     *
     *  @param error receives why the arguments are no command line of the tool
     */
    bool Parse( const CORE::CString::StringVector& arguments, CORE::CString& error );

    /** Whether the verb works on every target */
    bool IsAllTargets( void ) const;

    static const char* VerbToString( TVerb verb );

    /** The usage text, one line per entry */
    static void GetUsage( CORE::CString::StringVector& lines );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CCOMMANDLINE_H ? */
