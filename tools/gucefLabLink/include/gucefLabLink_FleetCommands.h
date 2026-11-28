/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_FLEETCOMMANDS_H
#define GUCEF_LABLINK_FLEETCOMMANDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefLabLink_Settings.h"
#include "gucefLabLink_Store.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the commands of the fleet take besides their argument */
struct SFleetCommandOptions
{
    GUCEF::UInt32 pairSeconds;                  /**< --fleet-pair-seconds: how long the window is open; 0: the hub's default (300) */
    bool dryRun;                                /**< --dry-run: --fleet-order lists the nodes it would address and takes nothing on */
    GUCEF::UInt32 waitSeconds;                  /**< --fleet-wait: how long a command waits for the answer of the running hub */

    SFleetCommandOptions( void ) : pairSeconds( 0 ), dryRun( false ), waitSeconds( 30 ) {}
};

/**
 *  The options of the patch endpoint of the hub, and the commands of the fleet (cluster role), apart from the rest of
 *  the main program.
 *
 *  Service options (cluster):
 *    --no-patch                  no patch endpoint
 *    --patch-port N              the session listener, default 47814
 *    --patch-pairing-port N      the pairing listener (only while a window is open), default 47815
 *    --patch-listen ADDR         the address both bind to; default every address
 *    --patch-host HOST           the host name or address nodes are told to reach the hub at; default the cluster name
 *    --patch-repository DIR      the release repository the paired nodes read, shared read only as "releases"
 *
 *  The commands act on the running hub:
 *  each drops a request in the state directory (CFleetRequests), the hub carries it out within a moment and the
 *  command prints its answer, as --approve acts on the running hub through the approvals file.
 *
 *    --fleet-pair                opens a pairing window for one node (kind and role "fleet-node") and prints its
 *                                code and the line to give on the node; --fleet-pair-seconds N
 *    --fleet-devices             the devices that paired with the patch endpoint
 *    --fleet-revoke ID|NAME      revokes a device: its links are closed and it is refused from now on
 *    --fleet-nodes               the nodes: what each runs (product, channel, installed sequence and version) and its
 *                                state in every order
 *    --fleet-order FILE          takes the order document FILE on (JSON, see the README); with --dry-run it lists the
 *                                nodes the order would address and what each would do, and takes nothing on
 *    --fleet-status[=ORDER]      the state of every order, or of one
 *    --fleet-halt ORDER, --fleet-resume ORDER, --fleet-cancel ORDER
 *    --fleet-wait SECONDS        how long to wait for the hub, default 30
 */
class CFleetCommands
{
    public:

    /** Whether the option takes no value (a value after '=' is still taken: --fleet-status=ORDER) */
    static bool IsFlag( const GUCEF::CORE::CString& arg );

    /**
     *  Takes an option of the patch endpoint (--no-patch, --patch-port, ...) or a fleet option or command.
     *  @param command and commandArgument are set for a command
     *  @return false when the option is not one of these
     */
    static bool ParseOption( const GUCEF::CORE::CString& arg, const GUCEF::CORE::CString& value, SPatchSettings& patch, SFleetCommandOptions& options,
                             GUCEF::CORE::CString& command, GUCEF::CORE::CString& commandArgument );

    static bool IsCommand( const GUCEF::CORE::CString& command );

    /**
     *  Runs a command against the running hub of the state directory. The lines to print go to 'lines' (the code of a
     *  pairing window among them: the caller prints them and never logs them).
     *  @return the exit code: 0 done, 1 refused or no answer, 2 a usage error
     */
    static int Run( const CStore& store, const SFleetCommandOptions& options, const GUCEF::CORE::CString& command,
                    const GUCEF::CORE::CString& argument, GUCEF::CORE::CString::StringVector& lines );

    /** The lines of the usage text */
    static const char* Usage( void );

    /** The lines that show an answer of the hub to a request of the command */
    static void Describe( const GUCEF::CORE::CString& command, const GUCEF::CORE::CDataNode& answer, bool dryRun,
                          GUCEF::CORE::CString::StringVector& lines );

    private:

    CFleetCommands( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_FLEETCOMMANDS_H ? */
