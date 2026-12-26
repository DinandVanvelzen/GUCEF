/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETSTOREREMOTECONTRACTS_H
#include "gucefASSETSTORE_CAssetStoreRemoteContracts.h"
#define GUCEF_ASSETSTORE_CASSETSTOREREMOTECONTRACTS_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREREMOTECONTRACTS_H ? */

#include "gucefASSETSTORE_CRemoteAssetStoreServiceSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CRemoteAssetStoreServiceSettings::DefaultServiceType = "_gucef-assetstore._tcp";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const KnownKeys[] = { "endpoint", "credentialsDirectory", "credentialsKeyFile", "credentialsSlot", "clientKind", "clientVersion",
                                  "bulkChannels", "plan", "bulkPlan", "connectTimeoutMs", "eventWaitMs", "linkTimeoutMs", "echoIntervalMs", "reconnectBaseMs",
                                  "reconnectMaxMs", "autoReconnect", "lanDiscovery", "lanServiceType", "lanFindTimeoutMs",
                                  "mode" /* the viewer's choice of the implementation, "local" or "remote" */ };

bool
IsKnownKey( const CORE::CString& key )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<sizeof( KnownKeys ) / sizeof( KnownKeys[ 0 ] ); ++i )
        if ( key == KnownKeys[ i ] )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRemoteAssetStoreServiceSettings::CRemoteAssetStoreServiceSettings( void )
    : CORE::CIConfigurable()
    , m_endpoint()
    , m_credentialsDirectory()
    , m_credentialsKeyFile()
    , m_credentialsSlot( "assetstore" )
    , m_clientKind( "viewer" )
    , m_clientVersion( "0.1.0" )
    , m_bulkChannels( 1 )
    , m_plan()
    , m_bulkPlan()
    , m_connectTimeoutMs( 20000 )
    , m_eventWaitMs( 2000 )
    , m_linkTimeoutMs( 15000 )
    , m_echoIntervalMs( 1000 )
    , m_reconnectBaseMs( 500 )
    , m_reconnectMaxMs( 30000 )
    , m_autoReconnect( true )
    , m_lanDiscovery( true )
    , m_lanServiceType( DefaultServiceType )
    , m_lanFindTimeoutMs( 3000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CRemoteAssetStoreServiceSettings::GetHostAndPort( void ) const
{GUCEF_TRACE;

    CORE::CString hostAndPort = m_endpoint.Trim( true );
    const Int32 scheme = hostAndPort.HasSubstr( "://" );
    if ( scheme >= 0 )
        hostAndPort = hostAndPort.CutChars( (UInt32) scheme + 3, true );
    while ( !hostAndPort.IsNULLOrEmpty() && '/' == hostAndPort[ hostAndPort.Length() - 1 ] )
        hostAndPort = hostAndPort.CutChars( 1, false );
    return hostAndPort;
}

/*-------------------------------------------------------------------------*/

void
CRemoteAssetStoreServiceSettings::GetConnectionSettings( DRNUTILS::CRemoteServiceConnectionSettings& settings ) const
{GUCEF_TRACE;

    settings.clientKind = m_clientKind;
    settings.clientVersion = m_clientVersion;
    settings.wantedContracts.clear();
    settings.wantedContracts.push_back( CAssetStoreRemoteContracts::ControlContractName );
    settings.wantedContracts.push_back( CAssetStoreRemoteContracts::FilesContractName );
    settings.bulkContracts.clear();
    settings.bulkContracts.push_back( CAssetStoreRemoteContracts::FilesContractName );
    settings.bulkChannels = m_bulkChannels > 2 ? 2 : m_bulkChannels;
    settings.plan = m_plan;
    settings.bulkPlan = m_bulkPlan;
    settings.hostOverride = GetHostAndPort();
    settings.connectTimeoutMs = m_connectTimeoutMs;
    settings.linkTimeoutMs = m_linkTimeoutMs;
    settings.echoIntervalMs = m_echoIntervalMs;
    settings.reconnectBaseMs = m_reconnectBaseMs;
    settings.reconnectMaxMs = m_reconnectMaxMs;
    settings.autoReconnect = m_autoReconnect;
    settings.lanDiscovery = m_lanDiscovery;
    settings.lanDiscoveryFinder.serviceType = m_lanServiceType;
    settings.lanDiscoveryFinder.findTimeoutMs = m_lanFindTimeoutMs;
}

/*-------------------------------------------------------------------------*/

bool
CRemoteAssetStoreServiceSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    bool success = true;
    success = config.SetAttribute( "endpoint", m_endpoint ) && success;
    success = config.SetAttribute( "credentialsDirectory", m_credentialsDirectory ) && success;
    success = config.SetAttribute( "credentialsKeyFile", m_credentialsKeyFile ) && success;
    success = config.SetAttribute( "credentialsSlot", m_credentialsSlot ) && success;
    success = config.SetAttribute( "clientKind", m_clientKind ) && success;
    success = config.SetAttribute( "clientVersion", m_clientVersion ) && success;
    success = config.SetAttribute( "bulkChannels", m_bulkChannels ) && success;
    success = DRNUTILS::CRemoteServiceConnectionSettings::SavePlanSection( config, "plan", m_plan ) && success;
    success = DRNUTILS::CRemoteServiceConnectionSettings::SavePlanSection( config, "bulkPlan", m_bulkPlan ) && success;
    success = config.SetAttribute( "connectTimeoutMs", m_connectTimeoutMs ) && success;
    success = config.SetAttribute( "eventWaitMs", m_eventWaitMs ) && success;
    success = config.SetAttribute( "linkTimeoutMs", m_linkTimeoutMs ) && success;
    success = config.SetAttribute( "echoIntervalMs", m_echoIntervalMs ) && success;
    success = config.SetAttribute( "reconnectBaseMs", m_reconnectBaseMs ) && success;
    success = config.SetAttribute( "reconnectMaxMs", m_reconnectMaxMs ) && success;
    success = config.SetAttribute( "autoReconnect", m_autoReconnect ) && success;
    success = config.SetAttribute( "lanDiscovery", m_lanDiscovery ) && success;
    success = config.SetAttribute( "lanServiceType", m_lanServiceType ) && success;
    success = config.SetAttribute( "lanFindTimeoutMs", m_lanFindTimeoutMs ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CRemoteAssetStoreServiceSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = config.AttributeBegin(); a != config.AttributeEnd(); ++a )
    {
        if ( !IsKnownKey( (*a).first ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "RemoteAssetStoreServiceSettings: the setting \"" << (*a).first << "\" is not known" );
            return false;
        }
    }
    for ( CORE::CDataNode::const_iterator c = config.ConstBegin(); c != config.ConstEnd(); ++c )
    {
        if ( !IsKnownKey( (*c)->GetName() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "RemoteAssetStoreServiceSettings: the setting \"" << (*c)->GetName() << "\" is not known" );
            return false;
        }
    }
    if ( !DRNUTILS::CRemoteServiceConnectionSettings::LoadPlanSection( config, "plan", m_plan ) ||
         !DRNUTILS::CRemoteServiceConnectionSettings::LoadPlanSection( config, "bulkPlan", m_bulkPlan ) )
        return false;
    m_endpoint = config.GetAttributeValueOrChildValueByName( "endpoint" ).AsString( m_endpoint, true );
    m_credentialsDirectory = config.GetAttributeValueOrChildValueByName( "credentialsDirectory" ).AsString( m_credentialsDirectory, true );
    m_credentialsKeyFile = config.GetAttributeValueOrChildValueByName( "credentialsKeyFile" ).AsString( m_credentialsKeyFile, true );
    m_credentialsSlot = config.GetAttributeValueOrChildValueByName( "credentialsSlot" ).AsString( m_credentialsSlot, true );
    m_clientKind = config.GetAttributeValueOrChildValueByName( "clientKind" ).AsString( m_clientKind, true );
    m_clientVersion = config.GetAttributeValueOrChildValueByName( "clientVersion" ).AsString( m_clientVersion, true );
    m_bulkChannels = config.GetAttributeValueOrChildValueByName( "bulkChannels" ).AsUInt32( m_bulkChannels, true );
    m_connectTimeoutMs = config.GetAttributeValueOrChildValueByName( "connectTimeoutMs" ).AsUInt32( m_connectTimeoutMs, true );
    m_eventWaitMs = config.GetAttributeValueOrChildValueByName( "eventWaitMs" ).AsUInt32( m_eventWaitMs, true );
    m_linkTimeoutMs = config.GetAttributeValueOrChildValueByName( "linkTimeoutMs" ).AsUInt32( m_linkTimeoutMs, true );
    m_echoIntervalMs = config.GetAttributeValueOrChildValueByName( "echoIntervalMs" ).AsUInt32( m_echoIntervalMs, true );
    m_reconnectBaseMs = config.GetAttributeValueOrChildValueByName( "reconnectBaseMs" ).AsUInt32( m_reconnectBaseMs, true );
    m_reconnectMaxMs = config.GetAttributeValueOrChildValueByName( "reconnectMaxMs" ).AsUInt32( m_reconnectMaxMs, true );
    m_autoReconnect = config.GetAttributeValueOrChildValueByName( "autoReconnect" ).AsBool( m_autoReconnect, true );
    m_lanDiscovery = config.GetAttributeValueOrChildValueByName( "lanDiscovery" ).AsBool( m_lanDiscovery, true );
    m_lanServiceType = config.GetAttributeValueOrChildValueByName( "lanServiceType" ).AsString( m_lanServiceType, true );
    m_lanFindTimeoutMs = config.GetAttributeValueOrChildValueByName( "lanFindTimeoutMs" ).AsUInt32( m_lanFindTimeoutMs, true );
    if ( m_bulkChannels > 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "RemoteAssetStoreServiceSettings: bulkChannels is 0, 1 or 2" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRemoteAssetStoreServiceSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CRemoteAssetStoreServiceSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
