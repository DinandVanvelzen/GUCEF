/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNNODESETTINGS_H
#define GUCEF_DRN_CDRNNODESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINTLIST_H
#include "gucefDRN_CDRNEndpointList.h"
#define GUCEF_DRN_CDRNENDPOINTLIST_H
#endif /* GUCEF_DRN_CDRNENDPOINTLIST_H ? */

#ifndef GUCEF_DRN_CIDRNAUTHENTICATOR_H
#include "gucefDRN_CIDRNAuthenticator.h"
#define GUCEF_DRN_CIDRNAUTHENTICATOR_H
#endif /* GUCEF_DRN_CIDRNAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNRELAYROUTESETTINGS_H
#include "gucefDRN_CDRNRelayRouteSettings.h"
#define GUCEF_DRN_CDRNRELAYROUTESETTINGS_H
#endif /* GUCEF_DRN_CDRNRELAYROUTESETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#include "gucefDRN_CDRNSecurityPolicy.h"
#define GUCEF_DRN_CDRNSECURITYPOLICY_H
#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNPLANSETTINGS_H
#include "gucefDRN_CDRNPlanSettings.h"
#define GUCEF_DRN_CDRNPLANSETTINGS_H
#endif /* GUCEF_DRN_CDRNPLANSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Settings of a CDRNNode, section "DRNNodeSettings" of a config
 */
class GUCEF_DRN_EXPORT_CPP CDRNNodeSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;
    static const CORE::CString DefaultThreadPoolName;   /**< "gucef.drn" */

    CORE::CString m_nodeId;                   /**< identifies the node, a random id by default */
    CORE::CString m_serviceName;              /**< peers of another service are refused, default "drn" */
    CDRNEndpointList m_listenEndpoints;       /**< listened on by Start() */
    bool m_relayEnabled;                      /**< offer the relay service (CDRNRelayService) */
    CORE::CString m_relayToken;               /**< the relay service wants this token in BIND, and the node binds with it; empty = none */
    UInt32 m_relayMaxBytesPerSecondPerRealm;  /**< what the relay service forwards per realm, 0 = no limit */
    UInt32 m_echoIntervalMs;                  /**< default 250 */
    UInt32 m_latencyUpdateIntervalMs;         /**< default 1000 */
    UInt32 m_handshakeTimeoutMs;              /**< per handshake step, default 5000 */
    UInt32 m_linkTimeoutMs;                   /**< default 10000 */
    UInt32 m_connectTimeoutMs;                /**< per endpoint candidate of the connector: for the first answer of the peer and again from there to the link, default 2000 */
    UInt32 m_connectAttemptDelayMs;           /**< the connector tries the next endpoint beside one that has not answered for this long, default 250; as long as connectTimeoutMs: one after another */
    UInt32 m_ackDelayMs;                      /**< datagram channels: longest wait before an acknowledgement goes out on its own, default 2 */
    UInt32 m_ackEveryPackets;                 /**< datagram channels: acknowledge at once after this many packets, whatever ackDelayMs says, default 16. To a peer that takes no ranges at the latest after 32: a packet tells it of the last 33. 0 = only after ackDelayMs */
    UInt32 m_minRetransmitTimeoutMs;          /**< datagram channels: shortest time without an acknowledgement after which a reliable message is sent again, default 50. It doubles while nothing at all is acknowledged */
    UInt32 m_pulseIntervalMs;                 /**< how often the node works while it has links or connectors, default 5 */
    UInt32 m_idlePulseIntervalMs;             /**< how often the node works without links and connectors, default 1000: traffic wakes it at once (sockets, WakeOwnThread()), this is for its timers (handshake windows, reaped channels) */
    bool m_ownThread;                         /**< run the node on a thread of its own, default false */
    CORE::CString m_threadPoolName;           /**< with ownThread: the task manager pool the node's dedicated task is set up on, default "gucef.drn" */
    UInt32 m_firstSequence;                   /**< first packet sequence of every link, default 1 (for tests of the wrap) */
    UInt8 m_protocolMinor;                    /**< the minor of protocol 2 the node announces, default DRN_PROTOCOL_VERSION_MINOR; a lower one makes it look like an older node to its peers (interoperation tests), not in the configuration */
    CDRNAuthSettings m_auth;                  /**< the authenticator, for accepting and by default for connecting */
    CDRNSecurityPolicy m_securityPolicy;      /**< the game's policy for the links: limits, channel types, authenticators, anomalies */
    CORE::CString m_staticPrivateKey;         /**< the node's static x25519 key in hex; empty: from staticKeyFile */
    CORE::CString m_staticKeyFile;            /**< file with the static key in hex, made when it does not exist; empty and no key: a new key per run */
    CDRNRelayRouteSettings m_relayRoute;      /**< which relay a link uses when both ends are bound at several */
    CDRNPlanSettings m_plan;                  /**< the machinery of the node's links: preset, machinery and values, section "Plan". Only the connection "main" and no channel of it: a node's links have one connection. Without any of them "balanced" */

    CDRNNodeSettings( void );
    CDRNNodeSettings( const CDRNNodeSettings& src );
    virtual ~CDRNNodeSettings();
    CDRNNodeSettings& operator=( const CDRNNodeSettings& src );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A random 16 character hex id, empty if the system has no randomness */
    static CORE::CString GenerateNodeId( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNNODESETTINGS_H ? */
