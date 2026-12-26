/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CMCPREQUESTSTATESEALER_H
#include "gucefCOM_CMcpRequestStateSealer.h"
#define GUCEF_COM_CMCPREQUESTSTATESEALER_H
#endif /* GUCEF_COM_CMCPREQUESTSTATESEALER_H ? */

#include "gucefCOM_CMcpServerSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CMcpServerSettings::ConfigSectionName = "McpServer";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpServerSettings::CMcpServerSettings( void )
    : CORE::CIConfigurable()
    , m_serverName( "gucef-mcp-server" )
    , m_serverTitle()
    , m_serverVersion( "1.0.0" )
    , m_instructions()
    , m_includeServerInfo( true )
    , m_enableTools( true )
    , m_enableResources( true )
    , m_enablePrompts( true )
    , m_supportLegacy( true )
    , m_protocolRevisions()
    , m_discoverTtlMs( 3600000 )
    , m_listTtlMs( 60000 )
    , m_pageSize( 200 )
    , m_maxMessageBytes( 4194304 )
    , m_maxJsonDepth( 64 )
    , m_maxInFlightPerChannel( 16 )
    , m_maxInFlightTotal( 64 )
    , m_toolCallsPerSecond( 10 )
    , m_toolCallBurst( 20 )
    , m_progressMinIntervalMs( 100 )
    , m_maxRequestDurationMs( 300000 )
    , m_cancelGraceMs( 2000 )
    , m_requestStateTtlMs( 600000 )
    , m_requestStateKeyFile()
    , m_requestStateProtection( "auto" )
    , m_requestStateAeadCodecs( CMcpRequestStateSealer::DefaultAeadCodecTypes.ParseElements( ',', false ) )
    , m_maxSubscriptionsPerChannel( 8 )
    , m_maxSubscriptionsTotal( 64 )
    , m_maxResourceSubscriptionsPerListen( 256 )
    , m_sseKeepAliveMs( 15000 )
    , m_validateStructuredOutput( true )
    , m_threadPoolName( "gucef.mcp" )
    , m_stopOnStdinClosed( true )
    , m_transports( GUCEF_DATATYPE_ARRAY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMcpServerSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "serverName", CORE::CVariant( m_serverName ) );
    config.SetAttribute( "serverTitle", CORE::CVariant( m_serverTitle ) );
    config.SetAttribute( "serverVersion", CORE::CVariant( m_serverVersion ) );
    config.SetAttribute( "instructions", CORE::CVariant( m_instructions ) );
    config.SetAttribute( "requestStateKeyFile", CORE::CVariant( m_requestStateKeyFile ) );
    config.SetAttribute( "requestStateProtection", CORE::CVariant( m_requestStateProtection ) );
    config.SetAttribute( "threadPoolName", CORE::CVariant( m_threadPoolName ) );
    config.SetAttribute( "includeServerInfo", m_includeServerInfo );
    config.SetAttribute( "enableTools", m_enableTools );
    config.SetAttribute( "enableResources", m_enableResources );
    config.SetAttribute( "enablePrompts", m_enablePrompts );
    config.SetAttribute( "supportLegacy", m_supportLegacy );
    config.SetAttribute( "validateStructuredOutput", m_validateStructuredOutput );
    config.SetAttribute( "stopOnStdinClosed", m_stopOnStdinClosed );
    config.SetAttribute( "discoverTtlMs", m_discoverTtlMs );
    config.SetAttribute( "listTtlMs", m_listTtlMs );
    config.SetAttribute( "pageSize", m_pageSize );
    config.SetAttribute( "maxMessageBytes", m_maxMessageBytes );
    config.SetAttribute( "maxJsonDepth", m_maxJsonDepth );
    config.SetAttribute( "maxInFlightPerChannel", m_maxInFlightPerChannel );
    config.SetAttribute( "maxInFlightTotal", m_maxInFlightTotal );
    config.SetAttribute( "toolCallsPerSecond", m_toolCallsPerSecond );
    config.SetAttribute( "toolCallBurst", m_toolCallBurst );
    config.SetAttribute( "progressMinIntervalMs", m_progressMinIntervalMs );
    config.SetAttribute( "maxRequestDurationMs", m_maxRequestDurationMs );
    config.SetAttribute( "cancelGraceMs", m_cancelGraceMs );
    config.SetAttribute( "requestStateTtlMs", m_requestStateTtlMs );
    config.SetAttribute( "maxSubscriptionsPerChannel", m_maxSubscriptionsPerChannel );
    config.SetAttribute( "maxSubscriptionsTotal", m_maxSubscriptionsTotal );
    config.SetAttribute( "maxResourceSubscriptionsPerListen", m_maxResourceSubscriptionsPerListen );
    config.SetAttribute( "sseKeepAliveMs", m_sseKeepAliveMs );

    CORE::CString aeadCodecs;
    for ( size_t i=0; i<m_requestStateAeadCodecs.size(); ++i )
    {
        if ( i > 0 )
            aeadCodecs += ',';
        aeadCodecs += m_requestStateAeadCodecs[ i ];
    }
    config.SetAttribute( "requestStateAeadCodecs", CORE::CVariant( aeadCodecs ) );

    config.DelChild( "ProtocolRevisions" );
    if ( !m_protocolRevisions.empty() )
    {
        CORE::CDataNode* revisions = config.AddChild( "ProtocolRevisions", GUCEF_DATATYPE_OBJECT );
        for ( TRevisionSwitchMap::const_iterator i = m_protocolRevisions.begin(); i != m_protocolRevisions.end(); ++i )
            revisions->SetAttribute( (*i).first, (*i).second );
    }

    config.DelChild( "Transports" );
    if ( m_transports.HasChildren() )
    {
        CORE::CDataNode* node = config.AddChild( m_transports );
        node->SetName( "Transports" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpServerSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_serverName = config.GetAttributeValueOrChildValueByName( "serverName" ).AsString( m_serverName, true );
    m_serverTitle = config.GetAttributeValueOrChildValueByName( "serverTitle" ).AsString( m_serverTitle, true );
    m_serverVersion = config.GetAttributeValueOrChildValueByName( "serverVersion" ).AsString( m_serverVersion, true );
    m_instructions = config.GetAttributeValueOrChildValueByName( "instructions" ).AsString( m_instructions, true );
    m_requestStateKeyFile = config.GetAttributeValueOrChildValueByName( "requestStateKeyFile" ).AsString( m_requestStateKeyFile, true );
    m_requestStateProtection = config.GetAttributeValueOrChildValueByName( "requestStateProtection" ).AsString( m_requestStateProtection, true );
    m_threadPoolName = config.GetAttributeValueOrChildValueByName( "threadPoolName" ).AsString( m_threadPoolName, true );
    m_includeServerInfo = config.GetAttributeValueOrChildValueByName( "includeServerInfo" ).AsBool( m_includeServerInfo, true );
    m_enableTools = config.GetAttributeValueOrChildValueByName( "enableTools" ).AsBool( m_enableTools, true );
    m_enableResources = config.GetAttributeValueOrChildValueByName( "enableResources" ).AsBool( m_enableResources, true );
    m_enablePrompts = config.GetAttributeValueOrChildValueByName( "enablePrompts" ).AsBool( m_enablePrompts, true );
    m_supportLegacy = config.GetAttributeValueOrChildValueByName( "supportLegacy" ).AsBool( m_supportLegacy, true );
    m_validateStructuredOutput = config.GetAttributeValueOrChildValueByName( "validateStructuredOutput" ).AsBool( m_validateStructuredOutput, true );
    m_stopOnStdinClosed = config.GetAttributeValueOrChildValueByName( "stopOnStdinClosed" ).AsBool( m_stopOnStdinClosed, true );
    m_discoverTtlMs = config.GetAttributeValueOrChildValueByName( "discoverTtlMs" ).AsUInt32( m_discoverTtlMs, true );
    m_listTtlMs = config.GetAttributeValueOrChildValueByName( "listTtlMs" ).AsUInt32( m_listTtlMs, true );
    m_pageSize = config.GetAttributeValueOrChildValueByName( "pageSize" ).AsUInt32( m_pageSize, true );
    m_maxMessageBytes = config.GetAttributeValueOrChildValueByName( "maxMessageBytes" ).AsUInt32( m_maxMessageBytes, true );
    m_maxJsonDepth = config.GetAttributeValueOrChildValueByName( "maxJsonDepth" ).AsUInt32( m_maxJsonDepth, true );
    m_maxInFlightPerChannel = config.GetAttributeValueOrChildValueByName( "maxInFlightPerChannel" ).AsUInt32( m_maxInFlightPerChannel, true );
    m_maxInFlightTotal = config.GetAttributeValueOrChildValueByName( "maxInFlightTotal" ).AsUInt32( m_maxInFlightTotal, true );
    m_toolCallsPerSecond = config.GetAttributeValueOrChildValueByName( "toolCallsPerSecond" ).AsUInt32( m_toolCallsPerSecond, true );
    m_toolCallBurst = config.GetAttributeValueOrChildValueByName( "toolCallBurst" ).AsUInt32( m_toolCallBurst, true );
    m_progressMinIntervalMs = config.GetAttributeValueOrChildValueByName( "progressMinIntervalMs" ).AsUInt32( m_progressMinIntervalMs, true );
    m_maxRequestDurationMs = config.GetAttributeValueOrChildValueByName( "maxRequestDurationMs" ).AsUInt32( m_maxRequestDurationMs, true );
    m_cancelGraceMs = config.GetAttributeValueOrChildValueByName( "cancelGraceMs" ).AsUInt32( m_cancelGraceMs, true );
    m_requestStateTtlMs = config.GetAttributeValueOrChildValueByName( "requestStateTtlMs" ).AsUInt32( m_requestStateTtlMs, true );
    m_maxSubscriptionsPerChannel = config.GetAttributeValueOrChildValueByName( "maxSubscriptionsPerChannel" ).AsUInt32( m_maxSubscriptionsPerChannel, true );
    m_maxSubscriptionsTotal = config.GetAttributeValueOrChildValueByName( "maxSubscriptionsTotal" ).AsUInt32( m_maxSubscriptionsTotal, true );
    m_maxResourceSubscriptionsPerListen = config.GetAttributeValueOrChildValueByName( "maxResourceSubscriptionsPerListen" ).AsUInt32( m_maxResourceSubscriptionsPerListen, true );
    m_sseKeepAliveMs = config.GetAttributeValueOrChildValueByName( "sseKeepAliveMs" ).AsUInt32( m_sseKeepAliveMs, true );

    CORE::CString::StringVector aeadCodecs;
    if ( config.GetStringListByName( "requestStateAeadCodecs", aeadCodecs ) && !aeadCodecs.empty() )
        m_requestStateAeadCodecs = aeadCodecs;

    const CORE::CDataNode* revisionsNode = config.FindChild( "ProtocolRevisions" );
    if ( GUCEF_NULL != revisionsNode )
    {
        m_protocolRevisions.clear();
        for ( CORE::CDataNode::TAttributeMap::const_iterator i = revisionsNode->AttributeBegin(); i != revisionsNode->AttributeEnd(); ++i )
            m_protocolRevisions[ (*i).first ] = (*i).second.AsBool( true, true );
        for ( CORE::CDataNode::const_iterator i = revisionsNode->ConstBegin(); i != revisionsNode->ConstEnd(); ++i )
            m_protocolRevisions[ (*i)->GetName() ] = (*i)->GetValue().AsBool( true, true );
    }

    const CORE::CDataNode* transportsNode = config.FindChild( "Transports" );
    if ( GUCEF_NULL != transportsNode )
    {
        m_transports = *transportsNode;
        m_transports.SetName( CORE::CString::Empty );
    }

    CMcpRequestStateSealer::EProtection protection;
    return m_pageSize > 0 && CMcpRequestStateSealer::ParseProtection( m_requestStateProtection, protection );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpServerSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::COM::CMcpServerSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
