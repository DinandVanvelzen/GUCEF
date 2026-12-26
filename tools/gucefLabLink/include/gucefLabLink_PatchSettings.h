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

#ifndef GUCEF_LABLINK_PATCHSETTINGS_H
#define GUCEF_LABLINK_PATCHSETTINGS_H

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

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The session listener of the patch endpoint of the hub (gucef.patch) */
static const GUCEF::UInt16 DefaultPatchPort = 47814;

/** Its pairing listener, which listens only while a pairing window is open */
static const GUCEF::UInt16 DefaultPatchPairingPort = 47815;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The patch endpoint of the hub (cluster role): the force push of the fleet (gucef.patch, GUPPatchingService on the
 *  nodes) on a remote service host of its own, beside the lab endpoint; see the README of the tool. On unless
 *  switched off. The defaults are those the service runs with; the tests bind to loopback and make the times short.
 */
struct SPatchSettings
{
    bool enabled;                               /**< --no-patch switches it off */
    GUCEF::UInt16 port;                         /**< --patch-port: the session listener */
    GUCEF::UInt16 pairingPort;                  /**< --patch-pairing-port: the pairing listener */
    GUCEF::CORE::CString listenAddress;         /**< --patch-listen: the address both listeners bind to; empty: every address */
    GUCEF::CORE::CString host;                  /**< --patch-host: the host name or address nodes reach the hub at; empty: the cluster name */
    GUCEF::CORE::CString repositoryDir;         /**< --patch-repository: shared read only with the paired nodes; empty: no share */
    GUCEF::CORE::CString machinery;             /**< --patch-machinery: the DRN machinery of the links of the session listener; empty: that of the remote service host, "throughput" */
    bool lanDiscovery;                          /**< announce _gucef-patch._tcp on the local network; off with --no-mdns and --no-broadcast */

    GUCEF::UInt32 linkTimeoutMs;                /**< DRN link timeout of the listeners */
    GUCEF::UInt32 echoIntervalMs;               /**< DRN echo interval */
    GUCEF::UInt32 tickIntervalMs;               /**< how often the host expires sessions and ends the pairing listener */
    GUCEF::UInt32 drainSeconds;                 /**< how long running calls get when the hub stops */
    GUCEF::UInt32 pollIntervalSecs;             /**< what the nodes are told as their poll interval; 0 lets them keep theirs */
    GUCEF::UInt64 commandRetryIntervalMs;       /**< a prepare or apply without a report is sent again after this */
    GUCEF::UInt32 callTimeoutMs;                /**< of the calls the hub makes of a node */
    GUCEF::UInt32 busyRetryMs;                  /**< a node that answered busy is asked again after this */
    GUCEF::UInt32 parkTimeoutMs;                /**< a command for a node that is not bound waits this long */
    GUCEF::UInt32 bindWaitMs;                   /**< how long a new session of a node gets to bind gucef.patch */
    GUCEF::UInt32 requestIntervalMs;            /**< how often the hub looks for commands of the command line */
    GUCEF::UInt32 saveIntervalMs;               /**< how often the orders are written when they changed */
    GUCEF::UInt32 retryStartMs;                 /**< a patch endpoint that did not start is tried again after this */

    SPatchSettings( void )
        : enabled( true )
        , port( DefaultPatchPort )
        , pairingPort( DefaultPatchPairingPort )
        , listenAddress()
        , host()
        , repositoryDir()
        , machinery()
        , lanDiscovery( true )
        , linkTimeoutMs( 15000 )
        , echoIntervalMs( 1000 )
        , tickIntervalMs( 250 )
        , drainSeconds( 5 )
        , pollIntervalSecs( 0 )
        , commandRetryIntervalMs( 60000 )
        , callTimeoutMs( 30000 )
        , busyRetryMs( 5000 )
        , parkTimeoutMs( 10000 )
        , bindWaitMs( 5000 )
        , requestIntervalMs( 250 )
        , saveIntervalMs( 1000 )
        , retryStartMs( 60000 )
    {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_PATCHSETTINGS_H ? */
