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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNNodeSettings.h"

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

const CORE::CString CDRNNodeSettings::ClassTypeName = "GUCEF::DRN::CDRNNodeSettings";
const CORE::CString CDRNNodeSettings::DefaultThreadPoolName = "gucef.drn";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNNodeSettings::CDRNNodeSettings( void )
    : CORE::CIConfigurable()
    , m_nodeId( GenerateNodeId() )
    , m_serviceName( "drn" )
    , m_listenEndpoints()
    , m_relayEnabled( false )
    , m_relayToken()
    , m_relayMaxBytesPerSecondPerRealm( 0 )
    , m_echoIntervalMs( 250 )
    , m_latencyUpdateIntervalMs( 1000 )
    , m_handshakeTimeoutMs( 5000 )
    , m_linkTimeoutMs( 10000 )
    , m_connectTimeoutMs( 2000 )
    , m_connectAttemptDelayMs( 250 )
    , m_ackDelayMs( 2 )
    , m_ackEveryPackets( 16 )
    , m_minRetransmitTimeoutMs( 50 )
    , m_pulseIntervalMs( 5 )
    , m_idlePulseIntervalMs( 1000 )
    , m_ownThread( false )
    , m_threadPoolName( DefaultThreadPoolName )
    , m_firstSequence( 1 )
    , m_protocolMinor( DRN_PROTOCOL_VERSION_MINOR )
    , m_auth()
    , m_securityPolicy()
    , m_staticPrivateKey()
    , m_staticKeyFile()
    , m_relayRoute()
    , m_plan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNNodeSettings::CDRNNodeSettings( const CDRNNodeSettings& src )
    : CORE::CIConfigurable( src )
    , m_nodeId( src.m_nodeId )
    , m_serviceName( src.m_serviceName )
    , m_listenEndpoints( src.m_listenEndpoints )
    , m_relayEnabled( src.m_relayEnabled )
    , m_relayToken( src.m_relayToken )
    , m_relayMaxBytesPerSecondPerRealm( src.m_relayMaxBytesPerSecondPerRealm )
    , m_echoIntervalMs( src.m_echoIntervalMs )
    , m_latencyUpdateIntervalMs( src.m_latencyUpdateIntervalMs )
    , m_handshakeTimeoutMs( src.m_handshakeTimeoutMs )
    , m_linkTimeoutMs( src.m_linkTimeoutMs )
    , m_connectTimeoutMs( src.m_connectTimeoutMs )
    , m_connectAttemptDelayMs( src.m_connectAttemptDelayMs )
    , m_ackDelayMs( src.m_ackDelayMs )
    , m_ackEveryPackets( src.m_ackEveryPackets )
    , m_minRetransmitTimeoutMs( src.m_minRetransmitTimeoutMs )
    , m_pulseIntervalMs( src.m_pulseIntervalMs )
    , m_idlePulseIntervalMs( src.m_idlePulseIntervalMs )
    , m_ownThread( src.m_ownThread )
    , m_threadPoolName( src.m_threadPoolName )
    , m_firstSequence( src.m_firstSequence )
    , m_protocolMinor( src.m_protocolMinor )
    , m_auth( src.m_auth )
    , m_securityPolicy( src.m_securityPolicy )
    , m_staticPrivateKey( src.m_staticPrivateKey )
    , m_staticKeyFile( src.m_staticKeyFile )
    , m_relayRoute( src.m_relayRoute )
    , m_plan( src.m_plan )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNNodeSettings::~CDRNNodeSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNNodeSettings&
CDRNNodeSettings::operator=( const CDRNNodeSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        m_nodeId = src.m_nodeId;
        m_serviceName = src.m_serviceName;
        m_listenEndpoints = src.m_listenEndpoints;
        m_relayEnabled = src.m_relayEnabled;
        m_relayToken = src.m_relayToken;
        m_relayMaxBytesPerSecondPerRealm = src.m_relayMaxBytesPerSecondPerRealm;
        m_echoIntervalMs = src.m_echoIntervalMs;
        m_latencyUpdateIntervalMs = src.m_latencyUpdateIntervalMs;
        m_handshakeTimeoutMs = src.m_handshakeTimeoutMs;
        m_linkTimeoutMs = src.m_linkTimeoutMs;
        m_connectTimeoutMs = src.m_connectTimeoutMs;
        m_connectAttemptDelayMs = src.m_connectAttemptDelayMs;
        m_ackDelayMs = src.m_ackDelayMs;
        m_ackEveryPackets = src.m_ackEveryPackets;
        m_minRetransmitTimeoutMs = src.m_minRetransmitTimeoutMs;
        m_pulseIntervalMs = src.m_pulseIntervalMs;
        m_idlePulseIntervalMs = src.m_idlePulseIntervalMs;
        m_ownThread = src.m_ownThread;
        m_threadPoolName = src.m_threadPoolName;
        m_firstSequence = src.m_firstSequence;
        m_protocolMinor = src.m_protocolMinor;
        m_auth = src.m_auth;
        m_securityPolicy = src.m_securityPolicy;
        m_staticPrivateKey = src.m_staticPrivateKey;
        m_staticKeyFile = src.m_staticKeyFile;
        m_relayRoute = src.m_relayRoute;
        m_plan = src.m_plan;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNodeSettings::GenerateNodeId( void )
{GUCEF_TRACE;

    UInt8 bytes[ 8 ];
    if ( !CORE::CRandom::GetRandomBytes( bytes, sizeof( bytes ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNNodeSettings: No randomness for a node id" );
        return CORE::CString::Empty;
    }
    return CORE::Base16Encode( bytes, sizeof( bytes ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNodeSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "nodeId", m_nodeId ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "serviceName", m_serviceName ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayEnabled", m_relayEnabled ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayToken", m_relayToken ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayMaxBytesPerSecondPerRealm", m_relayMaxBytesPerSecondPerRealm ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "echoIntervalMs", m_echoIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "latencyUpdateIntervalMs", m_latencyUpdateIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "handshakeTimeoutMs", m_handshakeTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "linkTimeoutMs", m_linkTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "connectTimeoutMs", m_connectTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "connectAttemptDelayMs", m_connectAttemptDelayMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ackDelayMs", m_ackDelayMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ackEveryPackets", m_ackEveryPackets ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minRetransmitTimeoutMs", m_minRetransmitTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "pulseIntervalMs", m_pulseIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "idlePulseIntervalMs", m_idlePulseIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ownThread", m_ownThread ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "threadPoolName", m_threadPoolName ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "firstSequence", m_firstSequence ) && totalSuccess;
    if ( !m_staticPrivateKey.IsNULLOrEmpty() )
        totalSuccess = cfg.SetAttribute( "staticPrivateKey", m_staticPrivateKey ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "staticKeyFile", m_staticKeyFile ) && totalSuccess;

    CORE::CDataNode* listenNode = cfg.FindOrAddChild( "ListenEndpoints" );
    totalSuccess = GUCEF_NULL != listenNode && m_listenEndpoints.SaveConfig( *listenNode ) && totalSuccess;
    CORE::CDataNode* authNode = cfg.FindOrAddChild( "Auth" );
    totalSuccess = GUCEF_NULL != authNode && m_auth.SaveConfig( *authNode ) && totalSuccess;
    CORE::CDataNode* policyNode = cfg.FindOrAddChild( "SecurityPolicy" );
    totalSuccess = GUCEF_NULL != policyNode && m_securityPolicy.SaveConfig( *policyNode ) && totalSuccess;
    CORE::CDataNode* relayRouteNode = cfg.FindOrAddChild( "RelayRoute" );
    totalSuccess = GUCEF_NULL != relayRouteNode && m_relayRoute.SaveConfig( *relayRouteNode ) && totalSuccess;
    CORE::CDataNode* planNode = cfg.FindOrAddChild( "Plan" );
    totalSuccess = GUCEF_NULL != planNode && m_plan.SaveConfig( *planNode ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNodeSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_nodeId = cfg.GetAttributeValueOrChildValueByName( "nodeId" ).AsString( m_nodeId, true );
    m_serviceName = cfg.GetAttributeValueOrChildValueByName( "serviceName" ).AsString( m_serviceName, true );
    m_relayEnabled = cfg.GetAttributeValueOrChildValueByName( "relayEnabled" ).AsBool( m_relayEnabled, true );
    m_relayToken = cfg.GetAttributeValueOrChildValueByName( "relayToken" ).AsString( m_relayToken, true );
    m_relayMaxBytesPerSecondPerRealm = cfg.GetAttributeValueOrChildValueByName( "relayMaxBytesPerSecondPerRealm" ).AsUInt32( m_relayMaxBytesPerSecondPerRealm, true );
    m_echoIntervalMs = cfg.GetAttributeValueOrChildValueByName( "echoIntervalMs" ).AsUInt32( m_echoIntervalMs, true );
    m_latencyUpdateIntervalMs = cfg.GetAttributeValueOrChildValueByName( "latencyUpdateIntervalMs" ).AsUInt32( m_latencyUpdateIntervalMs, true );
    m_handshakeTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "handshakeTimeoutMs" ).AsUInt32( m_handshakeTimeoutMs, true );
    m_linkTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "linkTimeoutMs" ).AsUInt32( m_linkTimeoutMs, true );
    m_connectTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "connectTimeoutMs" ).AsUInt32( m_connectTimeoutMs, true );
    m_connectAttemptDelayMs = cfg.GetAttributeValueOrChildValueByName( "connectAttemptDelayMs" ).AsUInt32( m_connectAttemptDelayMs, true );
    m_ackDelayMs = cfg.GetAttributeValueOrChildValueByName( "ackDelayMs" ).AsUInt32( m_ackDelayMs, true );
    m_ackEveryPackets = cfg.GetAttributeValueOrChildValueByName( "ackEveryPackets" ).AsUInt32( m_ackEveryPackets, true );
    m_minRetransmitTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "minRetransmitTimeoutMs" ).AsUInt32( m_minRetransmitTimeoutMs, true );
    m_pulseIntervalMs = cfg.GetAttributeValueOrChildValueByName( "pulseIntervalMs" ).AsUInt32( m_pulseIntervalMs, true );
    m_idlePulseIntervalMs = cfg.GetAttributeValueOrChildValueByName( "idlePulseIntervalMs" ).AsUInt32( m_idlePulseIntervalMs, true );
    m_ownThread = cfg.GetAttributeValueOrChildValueByName( "ownThread" ).AsBool( m_ownThread, true );
    m_threadPoolName = cfg.GetAttributeValueOrChildValueByName( "threadPoolName" ).AsString( m_threadPoolName, true );
    if ( m_threadPoolName.IsNULLOrEmpty() )
        m_threadPoolName = DefaultThreadPoolName;
    m_firstSequence = cfg.GetAttributeValueOrChildValueByName( "firstSequence" ).AsUInt32( m_firstSequence, true );
    if ( 0 == m_firstSequence )
        m_firstSequence = 1;
    m_staticPrivateKey = cfg.GetAttributeValueOrChildValueByName( "staticPrivateKey" ).AsString( m_staticPrivateKey, true );
    m_staticKeyFile = cfg.GetAttributeValueOrChildValueByName( "staticKeyFile" ).AsString( m_staticKeyFile, true );

    const CORE::CDataNode* listenNode = cfg.FindChild( "ListenEndpoints" );
    if ( GUCEF_NULL != listenNode )
        m_listenEndpoints.LoadConfig( *listenNode );
    const CORE::CDataNode* authNode = cfg.FindChild( "Auth" );
    if ( GUCEF_NULL != authNode )
        m_auth.LoadConfig( *authNode );
    const CORE::CDataNode* policyNode = cfg.FindChild( "SecurityPolicy" );
    if ( GUCEF_NULL != policyNode )
        m_securityPolicy.LoadConfig( *policyNode );
    const CORE::CDataNode* relayRouteNode = cfg.FindChild( "RelayRoute" );
    if ( GUCEF_NULL != relayRouteNode && !m_relayRoute.LoadConfig( *relayRouteNode ) )
        return false;
    const CORE::CDataNode* planNode = cfg.FindChild( "Plan" );
    if ( GUCEF_NULL != planNode && !m_plan.LoadConfig( *planNode ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNNodeSettings::GetClassTypeName( void ) const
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
