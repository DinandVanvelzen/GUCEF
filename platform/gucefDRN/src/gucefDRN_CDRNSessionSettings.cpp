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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNSessionSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNSessionSettings::ClassTypeName = "GUCEF::DRN::CDRNSessionSettings";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNSessionSettings::CDRNSessionSettings( void )
    : CORE::CIConfigurable()
    , m_sessionName()
    , m_topology( DRN_TOPOLOGY_CLIENT_SERVER )
    , m_maxMembers( 0 )
    , m_advertisedEndpoints()
    , m_joinTimeoutMs( 10000 )
    , m_directLinkRetryMs( 1000 )
    , m_directLinkRetryMaxMs( 30000 )
    , m_maxBytesPerTickPerLink( 0 )
    , m_maxBytesPerSecondPerLink( 0 )
    , m_publishLatency( false )
    , m_latencyPublishIntervalMs( 1000 )
    , m_securityPolicy()
    , m_lockstep()
    , m_leaderElection()
    , m_relayOnly( false )
    , m_allowRelayOnlyMembers( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSessionSettings::CDRNSessionSettings( const CDRNSessionSettings& src )
    : CORE::CIConfigurable( src )
    , m_sessionName( src.m_sessionName )
    , m_topology( src.m_topology )
    , m_maxMembers( src.m_maxMembers )
    , m_advertisedEndpoints( src.m_advertisedEndpoints )
    , m_joinTimeoutMs( src.m_joinTimeoutMs )
    , m_directLinkRetryMs( src.m_directLinkRetryMs )
    , m_directLinkRetryMaxMs( src.m_directLinkRetryMaxMs )
    , m_maxBytesPerTickPerLink( src.m_maxBytesPerTickPerLink )
    , m_maxBytesPerSecondPerLink( src.m_maxBytesPerSecondPerLink )
    , m_publishLatency( src.m_publishLatency )
    , m_latencyPublishIntervalMs( src.m_latencyPublishIntervalMs )
    , m_securityPolicy( src.m_securityPolicy )
    , m_lockstep( src.m_lockstep )
    , m_leaderElection( src.m_leaderElection )
    , m_relayOnly( src.m_relayOnly )
    , m_allowRelayOnlyMembers( src.m_allowRelayOnlyMembers )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSessionSettings::~CDRNSessionSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSessionSettings&
CDRNSessionSettings::operator=( const CDRNSessionSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        m_sessionName = src.m_sessionName;
        m_topology = src.m_topology;
        m_maxMembers = src.m_maxMembers;
        m_advertisedEndpoints = src.m_advertisedEndpoints;
        m_joinTimeoutMs = src.m_joinTimeoutMs;
        m_directLinkRetryMs = src.m_directLinkRetryMs;
        m_directLinkRetryMaxMs = src.m_directLinkRetryMaxMs;
        m_maxBytesPerTickPerLink = src.m_maxBytesPerTickPerLink;
        m_maxBytesPerSecondPerLink = src.m_maxBytesPerSecondPerLink;
        m_publishLatency = src.m_publishLatency;
        m_latencyPublishIntervalMs = src.m_latencyPublishIntervalMs;
        m_securityPolicy = src.m_securityPolicy;
        m_lockstep = src.m_lockstep;
        m_leaderElection = src.m_leaderElection;
        m_relayOnly = src.m_relayOnly;
        m_allowRelayOnlyMembers = src.m_allowRelayOnlyMembers;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNSessionSettings::TopologyToString( TDRNTopology topology )
{GUCEF_TRACE;

    return DRN_TOPOLOGY_PEER_TO_PEER == topology ? "PEER_TO_PEER" : "CLIENT_SERVER";
}

/*-------------------------------------------------------------------------*/

TDRNTopology
CDRNSessionSettings::StringToTopology( const CORE::CString& topology, TDRNTopology defaultTopology )
{GUCEF_TRACE;

    CORE::CString lower = topology.Lowercase();
    if ( lower == "peer_to_peer" || lower == "p2p" )
        return DRN_TOPOLOGY_PEER_TO_PEER;
    if ( lower == "client_server" )
        return DRN_TOPOLOGY_CLIENT_SERVER;
    return defaultTopology;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSessionSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "sessionName", m_sessionName ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "topology", TopologyToString( m_topology ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxMembers", m_maxMembers ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "joinTimeoutMs", m_joinTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "directLinkRetryMs", m_directLinkRetryMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "directLinkRetryMaxMs", m_directLinkRetryMaxMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxBytesPerTickPerLink", m_maxBytesPerTickPerLink ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxBytesPerSecondPerLink", m_maxBytesPerSecondPerLink ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "publishLatency", m_publishLatency ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "latencyPublishIntervalMs", m_latencyPublishIntervalMs ) && totalSuccess;
    CORE::CDataNode* endpointsNode = cfg.FindOrAddChild( "AdvertisedEndpoints" );
    totalSuccess = GUCEF_NULL != endpointsNode && m_advertisedEndpoints.SaveConfig( *endpointsNode ) && totalSuccess;
    CORE::CDataNode* policyNode = cfg.FindOrAddChild( "SecurityPolicy" );
    totalSuccess = GUCEF_NULL != policyNode && m_securityPolicy.SaveConfig( *policyNode ) && totalSuccess;
    CORE::CDataNode* lockstepNode = cfg.FindOrAddChild( "Lockstep" );
    totalSuccess = GUCEF_NULL != lockstepNode && m_lockstep.SaveConfig( *lockstepNode ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayOnly", m_relayOnly ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "allowRelayOnlyMembers", m_allowRelayOnlyMembers ) && totalSuccess;
    CORE::CDataNode* electionNode = cfg.FindOrAddChild( "LeaderElection" );
    totalSuccess = GUCEF_NULL != electionNode && m_leaderElection.SaveConfig( *electionNode ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSessionSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_sessionName = cfg.GetAttributeValueOrChildValueByName( "sessionName" ).AsString( m_sessionName, true );
    m_topology = StringToTopology( cfg.GetAttributeValueOrChildValueByName( "topology" ).AsString( TopologyToString( m_topology ), true ), m_topology );
    m_maxMembers = cfg.GetAttributeValueOrChildValueByName( "maxMembers" ).AsUInt32( m_maxMembers, true );
    m_joinTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "joinTimeoutMs" ).AsUInt32( m_joinTimeoutMs, true );
    m_directLinkRetryMs = cfg.GetAttributeValueOrChildValueByName( "directLinkRetryMs" ).AsUInt32( m_directLinkRetryMs, true );
    m_directLinkRetryMaxMs = cfg.GetAttributeValueOrChildValueByName( "directLinkRetryMaxMs" ).AsUInt32( m_directLinkRetryMaxMs, true );
    m_maxBytesPerTickPerLink = cfg.GetAttributeValueOrChildValueByName( "maxBytesPerTickPerLink" ).AsUInt32( m_maxBytesPerTickPerLink, true );
    m_maxBytesPerSecondPerLink = cfg.GetAttributeValueOrChildValueByName( "maxBytesPerSecondPerLink" ).AsUInt32( m_maxBytesPerSecondPerLink, true );
    m_publishLatency = cfg.GetAttributeValueOrChildValueByName( "publishLatency" ).AsBool( m_publishLatency, true );
    m_latencyPublishIntervalMs = cfg.GetAttributeValueOrChildValueByName( "latencyPublishIntervalMs" ).AsUInt32( m_latencyPublishIntervalMs, true );
    const CORE::CDataNode* endpointsNode = cfg.FindChild( "AdvertisedEndpoints" );
    if ( GUCEF_NULL != endpointsNode )
        m_advertisedEndpoints.LoadConfig( *endpointsNode );
    const CORE::CDataNode* policyNode = cfg.FindChild( "SecurityPolicy" );
    if ( GUCEF_NULL != policyNode )
        m_securityPolicy.LoadConfig( *policyNode );
    const CORE::CDataNode* lockstepNode = cfg.FindChild( "Lockstep" );
    bool isGood = GUCEF_NULL == lockstepNode || m_lockstep.LoadConfig( *lockstepNode );
    m_relayOnly = cfg.GetAttributeValueOrChildValueByName( "relayOnly" ).AsBool( m_relayOnly, true );
    m_allowRelayOnlyMembers = cfg.GetAttributeValueOrChildValueByName( "allowRelayOnlyMembers" ).AsBool( m_allowRelayOnlyMembers, true );
    const CORE::CDataNode* electionNode = cfg.FindChild( "LeaderElection" );
    return ( GUCEF_NULL == electionNode || m_leaderElection.LoadConfig( *electionNode ) ) && isGood;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNSessionSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
