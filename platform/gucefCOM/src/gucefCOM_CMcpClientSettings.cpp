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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#include "gucefCOM_CIMcpClientTransport.h"
#define GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#endif /* GUCEF_COM_CIMCPCLIENTTRANSPORT_H ? */

#include "gucefCOM_CMcpClientSettings.h"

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

const CORE::CString CMcpClientSettings::TokenFileModeOwnerOnly = "owner-only";
const CORE::CString CMcpClientSettings::TokenFileModeMountedSecret = "mounted-secret";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpClientSettings::CMcpClientSettings( void )
    : CORE::CIConfigurable()
    , transportType( "streamable-http" )
    , url()
    , command()
    , commandArguments()
    , protocolVersions()
    , caBundlePath()
    , tokenFile()
    , tokenFileMode( TokenFileModeOwnerOnly )
    , connectTimeoutMs( 10000 )
    , requestTimeoutMs( 30000 )
    , maxResponseBytes( 1048576 )
    , maxListPages( 100 )
    , allowPlainHttp( false )
    , requestProgress( false )
    , threadPoolName( "mcp-client" )
    , clientName( "gucef-mcp-client" )
    , clientVersion( "1.0" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientSettings::CMcpClientSettings( const CMcpClientSettings& src )
    : CORE::CIConfigurable( src )
    , transportType( src.transportType )
    , url( src.url )
    , command( src.command )
    , commandArguments( src.commandArguments )
    , protocolVersions( src.protocolVersions )
    , caBundlePath( src.caBundlePath )
    , tokenFile( src.tokenFile )
    , tokenFileMode( src.tokenFileMode )
    , connectTimeoutMs( src.connectTimeoutMs )
    , requestTimeoutMs( src.requestTimeoutMs )
    , maxResponseBytes( src.maxResponseBytes )
    , maxListPages( src.maxListPages )
    , allowPlainHttp( src.allowPlainHttp )
    , requestProgress( src.requestProgress )
    , threadPoolName( src.threadPoolName )
    , clientName( src.clientName )
    , clientVersion( src.clientVersion )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientSettings::~CMcpClientSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientSettings&
CMcpClientSettings::operator=( const CMcpClientSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        transportType = src.transportType;
        url = src.url;
        command = src.command;
        commandArguments = src.commandArguments;
        protocolVersions = src.protocolVersions;
        caBundlePath = src.caBundlePath;
        tokenFile = src.tokenFile;
        tokenFileMode = src.tokenFileMode;
        connectTimeoutMs = src.connectTimeoutMs;
        requestTimeoutMs = src.requestTimeoutMs;
        maxResponseBytes = src.maxResponseBytes;
        maxListPages = src.maxListPages;
        allowPlainHttp = src.allowPlainHttp;
        requestProgress = src.requestProgress;
        threadPoolName = src.threadPoolName;
        clientName = src.clientName;
        clientVersion = src.clientVersion;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientSettings::IsUsable( CORE::CString& problem ) const
{GUCEF_TRACE;

    // what a transport added later needs, it checks itself when it is configured
    const CORE::CString lowerUrl = url.Lowercase();
    if ( transportType == CIMcpClientTransport::StreamableHttpTransportName && !lowerUrl.StartsWith( "http://" ) && !lowerUrl.StartsWith( "https://" ) )
    {
        problem = "the url must start with http:// or https://";
        return false;
    }
    if ( transportType.IsNULLOrEmpty() )
    {
        problem = "transportType must not be empty";
        return false;
    }
    if ( tokenFileMode != TokenFileModeOwnerOnly && tokenFileMode != TokenFileModeMountedSecret )
    {
        problem = "tokenFileMode must be \"" + TokenFileModeOwnerOnly + "\" or \"" + TokenFileModeMountedSecret + "\"";
        return false;
    }
    if ( 0 == requestTimeoutMs || 0 == connectTimeoutMs || 0 == maxResponseBytes || 0 == maxListPages )
    {
        problem = "connectTimeoutMs, requestTimeoutMs, maxResponseBytes and maxListPages must be larger than 0";
        return false;
    }
    if ( threadPoolName.IsNULLOrEmpty() || clientName.IsNULLOrEmpty() || clientVersion.IsNULLOrEmpty() )
    {
        problem = "threadPoolName, clientName and clientVersion must not be empty";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    cfg.SetAttribute( "transportType", CORE::CVariant( transportType ) );
    cfg.SetAttribute( "url", CORE::CVariant( url ) );
    cfg.SetAttribute( "command", CORE::CVariant( command ) );
    for ( int l=0; l<2; ++l )
    {
        const char* name = 0 == l ? "commandArguments" : "protocolVersions";
        const CORE::CString::StringVector& values = 0 == l ? commandArguments : protocolVersions;
        cfg.DelChild( name );
        if ( values.empty() )
            continue;
        CORE::CDataNode* node = cfg.AddChild( name, GUCEF_DATATYPE_ARRAY );
        for ( size_t v=0; v<values.size(); ++v )
            node->AddValueAsChild( CORE::CVariant( values[ v ] ) );
    }
    cfg.SetAttribute( "caBundlePath", CORE::CVariant( caBundlePath ) );
    cfg.SetAttribute( "tokenFile", CORE::CVariant( tokenFile ) );
    cfg.SetAttribute( "tokenFileMode", CORE::CVariant( tokenFileMode ) );
    cfg.SetAttribute( "connectTimeoutMs", connectTimeoutMs );
    cfg.SetAttribute( "requestTimeoutMs", requestTimeoutMs );
    cfg.SetAttribute( "maxResponseBytes", maxResponseBytes );
    cfg.SetAttribute( "maxListPages", maxListPages );
    cfg.SetAttribute( "allowPlainHttp", allowPlainHttp );
    cfg.SetAttribute( "requestProgress", requestProgress );
    cfg.SetAttribute( "threadPoolName", CORE::CVariant( threadPoolName ) );
    cfg.SetAttribute( "clientName", CORE::CVariant( clientName ) );
    cfg.SetAttribute( "clientVersion", CORE::CVariant( clientVersion ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    CMcpClientSettings loaded( *this );
    loaded.transportType = cfg.GetAttributeValueOrChildValueByName( "transportType" ).AsString( transportType, true );
    loaded.url = cfg.GetAttributeValueOrChildValueByName( "url" ).AsString( url, true );
    loaded.command = cfg.GetAttributeValueOrChildValueByName( "command" ).AsString( command, true );
    CORE::CString::StringVector list;
    if ( cfg.GetStringListByName( "commandArguments", list ) )
        loaded.commandArguments = list;
    if ( cfg.GetStringListByName( "protocolVersions", list ) )
        loaded.protocolVersions = list;
    loaded.caBundlePath = cfg.GetAttributeValueOrChildValueByName( "caBundlePath" ).AsString( caBundlePath, true );
    loaded.tokenFile = cfg.GetAttributeValueOrChildValueByName( "tokenFile" ).AsString( tokenFile, true );
    loaded.tokenFileMode = cfg.GetAttributeValueOrChildValueByName( "tokenFileMode" ).AsString( tokenFileMode, true );
    loaded.connectTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "connectTimeoutMs" ).AsUInt32( connectTimeoutMs, true );
    loaded.requestTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "requestTimeoutMs" ).AsUInt32( requestTimeoutMs, true );
    loaded.maxResponseBytes = cfg.GetAttributeValueOrChildValueByName( "maxResponseBytes" ).AsUInt32( maxResponseBytes, true );
    loaded.maxListPages = cfg.GetAttributeValueOrChildValueByName( "maxListPages" ).AsUInt32( maxListPages, true );
    loaded.allowPlainHttp = cfg.GetAttributeValueOrChildValueByName( "allowPlainHttp" ).AsBool( allowPlainHttp, true );
    loaded.requestProgress = cfg.GetAttributeValueOrChildValueByName( "requestProgress" ).AsBool( requestProgress, true );
    loaded.threadPoolName = cfg.GetAttributeValueOrChildValueByName( "threadPoolName" ).AsString( threadPoolName, true );
    loaded.clientName = cfg.GetAttributeValueOrChildValueByName( "clientName" ).AsString( clientName, true );
    loaded.clientVersion = cfg.GetAttributeValueOrChildValueByName( "clientVersion" ).AsString( clientVersion, true );

    CORE::CString problem;
    if ( !loaded.IsUsable( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClientSettings: The settings are refused: " << problem );
        return false;
    }
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpClientSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::COM::CMcpClientSettings";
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
