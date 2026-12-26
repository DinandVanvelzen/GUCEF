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

#ifndef GUCEF_DRN_CDRNSESSIONSETTINGS_H
#define GUCEF_DRN_CDRNSESSIONSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINTLIST_H
#include "gucefDRN_CDRNEndpointList.h"
#define GUCEF_DRN_CDRNENDPOINTLIST_H
#endif /* GUCEF_DRN_CDRNENDPOINTLIST_H ? */

#ifndef GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#include "gucefDRN_CDRNLeaderElectionSettings.h"
#define GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#include "gucefDRN_CDRNLockstepSettings.h"
#define GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#include "gucefDRN_CDRNSecurityPolicy.h"
#define GUCEF_DRN_CDRNSECURITYPOLICY_H
#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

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
 *  Settings of a CDRNSession, section "DRNSessionSettings" of a config.
 *  The topology is decided by the host; a joining member takes it from the host.
 */
class GUCEF_DRN_EXPORT_CPP CDRNSessionSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    CORE::CString m_sessionName;
    TDRNTopology m_topology;                  /**< CLIENT_SERVER (default) or PEER_TO_PEER */
    UInt32 m_maxMembers;                      /**< 0 = no limit */
    CDRNEndpointList m_advertisedEndpoints;   /**< where other members can reach this one, empty = the node's advertised endpoints */
    UInt32 m_joinTimeoutMs;                   /**< default 10000 */
    UInt32 m_directLinkRetryMs;               /**< PEER_TO_PEER: a link with another member that failed or was lost is tried again after this long, twice as long after every attempt that fails; default 1000, 0 = not at all */
    UInt32 m_directLinkRetryMaxMs;            /**< PEER_TO_PEER: the longest time between two attempts, default 30000 */
    UInt32 m_maxBytesPerTickPerLink;          /**< what the grids and streams may send over one link in one tick, 0 = no limit */
    UInt32 m_maxBytesPerSecondPerLink;        /**< what the grids and streams may send over one link on average, 0 = no limit */
    bool m_publishLatency;                    /**< the sequencer publishes the round trip time to every member in the grid "drn.latency" */
    UInt32 m_latencyPublishIntervalMs;        /**< default 1000 */
    CDRNSecurityPolicy m_securityPolicy;      /**< the game's policy for the session: relay only, encryption, who may join over what */
    CDRNLockstepSettings m_lockstep;          /**< the members stay in step when enabled (CDRNSession::GetLockstep()); a joining member takes from the host whether they do */
    CDRNLeaderElectionSettings m_leaderElection;  /**< the session goes on with another leader when it loses its host; a joining member takes from the host whether it does */
    bool m_relayOnly;                         /**< this member links through relays only, so that no other member learns its address; default false. Unlike CDRNSecurityPolicy::relayOnly it is the choice of one member and no part of the policy */
    bool m_allowRelayOnlyMembers;             /**< of the host: whether members with relayOnly may join; default true */

    CDRNSessionSettings( void );
    CDRNSessionSettings( const CDRNSessionSettings& src );
    virtual ~CDRNSessionSettings();
    CDRNSessionSettings& operator=( const CDRNSessionSettings& src );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static CORE::CString TopologyToString( TDRNTopology topology );
    static TDRNTopology StringToTopology( const CORE::CString& topology, TDRNTopology defaultTopology );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSESSIONSETTINGS_H ? */
