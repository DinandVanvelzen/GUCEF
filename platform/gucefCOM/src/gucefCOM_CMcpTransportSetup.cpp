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

#include "gucefCOM_CMcpTransportSetup.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CMcpTransportSetup::ConfigOption = "--mcp-config";
const CORE::CString CMcpTransportSetup::TransportOption = "--mcp-transport";

/*-------------------------------------------------------------------------*/

CMcpTransportSetup::CMcpTransportSetup( void )
    : m_configFile()
    , m_transports()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::IsOption( const CORE::CString& argument )
{GUCEF_TRACE;

    return argument == ConfigOption || argument == TransportOption;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::ConsumeArgument( const CORE::CString& argument, const CORE::CString& value, CORE::CString& problem )
{GUCEF_TRACE;

    if ( value.IsNULLOrEmpty() )
    {
        problem = argument + " needs a value";
        return false;
    }
    if ( argument == ConfigOption )
    {
        if ( !m_configFile.IsNULLOrEmpty() )
        {
            problem = ConfigOption + " is given twice";
            return false;
        }
        m_configFile = value;
        return true;
    }
    if ( argument == TransportOption )
    {
        CORE::CDataNode entry( GUCEF_DATATYPE_OBJECT );
        if ( !ParseTransport( value, entry, problem ) )
            return false;
        m_transports.push_back( value );
        return true;
    }
    problem = "unknown option " + argument;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::HasAny( void ) const
{GUCEF_TRACE;

    return !m_configFile.IsNULLOrEmpty() || !m_transports.empty();
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::ParseTransport( const CORE::CString& text, CORE::CDataNode& entry, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = text.ParseElements( ',', false );
    if ( parts.empty() || parts[ 0 ].IsNULLOrEmpty() || parts[ 0 ].HasChar( '=' ) >= 0 )
    {
        problem = "a transport is given as type[,key=value...]";
        return false;
    }
    entry.Clear();
    entry.SetNodeType( GUCEF_DATATYPE_OBJECT );
    entry.SetAttribute( "type", CORE::CVariant( parts[ 0 ] ) );
    for ( size_t i=1; i<parts.size(); ++i )
    {
        const Int32 split = parts[ i ].HasChar( '=' );
        if ( split < 1 )
        {
            problem = "\"" + parts[ i ] + "\" of transport " + parts[ 0 ] + " is not key=value";
            return false;
        }
        const CORE::CString key = parts[ i ].SubstrToChar( '=', true );
        const CORE::CString value = parts[ i ].CutChars( key.Length() + 1, true );
        if ( key == "type" || GUCEF_NULL != entry.GetAttribute( key ) || GUCEF_NULL != entry.FindChild( key ) )
        {
            problem = "\"" + key + "\" is given twice for transport " + parts[ 0 ];
            return false;
        }
        if ( value.HasChar( ';' ) >= 0 )
        {
            CORE::CDataNode* list = entry.AddChild( key, GUCEF_DATATYPE_ARRAY );
            const CORE::CString::StringVector values = value.ParseElements( ';', false );
            for ( size_t v=0; v<values.size(); ++v )
                if ( !values[ v ].IsNULLOrEmpty() )
                    list->AddValueAsChild( CORE::CVariant( values[ v ] ) );
        }
        else
        {
            entry.SetAttribute( key, CORE::CVariant( value ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::ApplyToSettings( CMcpServerSettings& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !m_configFile.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer content;
        if ( !content.LoadContentFromFile( m_configFile ) )
        {
            problem = "the configuration file " + m_configFile + " cannot be read";
            return false;
        }
        CORE::CDataNode root;
        const CORE::CString text( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
        if ( !CJsonRpcEndpoint::ParseJsonText( text, root ) )
        {
            problem = "the configuration file " + m_configFile + " is not JSON";
            return false;
        }
        const CORE::CDataNode* section = root.FindChild( CMcpServerSettings::ConfigSectionName );
        if ( !settings.LoadConfig( GUCEF_NULL != section ? *section : root ) )
        {
            problem = "the " + CMcpServerSettings::ConfigSectionName + " section of " + m_configFile + " is not valid";
            return false;
        }
    }

    for ( size_t i=0; i<m_transports.size(); ++i )
    {
        CORE::CDataNode entry( GUCEF_DATATYPE_OBJECT );
        if ( !ParseTransport( m_transports[ i ], entry, problem ) )
            return false;
        settings.m_transports.AddChild( entry );
    }

    // a type nothing registered would only show once the server makes its transports, and then without the choices
    for ( CORE::CDataNode::const_iterator i = settings.m_transports.ConstBegin(); i != settings.m_transports.ConstEnd(); ++i )
    {
        const CORE::CString type = (*i)->GetAttributeValueOrChildValueByName( "type" ).AsString( CORE::CString::Empty, true );
        CMcpTransportFactory::TKeySet types;
        CComGlobal::Instance()->GetMcpTransportFactory().ObtainKeySet( types );
        if ( types.end() == types.find( type ) )
        {
            CORE::CString known;
            for ( CMcpTransportFactory::TKeySet::const_iterator t = types.begin(); t != types.end(); ++t )
                known += ( known.IsNULLOrEmpty() ? "" : ", " ) + (*t);
            problem = "there is no transport of type \"" + type + "\"; there is: " + known;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTransportSetup::Apply( CMcpServer& server, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !HasAny() )
        return true;
    CMcpServerSettings settings( server.GetSettings() );
    if ( !ApplyToSettings( settings, problem ) )
        return false;
    if ( !server.SetSettings( settings ) || !server.CreateConfiguredTransports() )
    {
        problem = "the server cannot use the configuration; its log says why";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMcpTransportSetup::GetUsage( void )
{GUCEF_TRACE;

    return "  --mcp-config <file>                  a JSON file with the McpServer section: transports, protocol revisions and limits\n"
           "  --mcp-transport <type>[,key=value]   serve one more transport: stdio, tcp, rpc, streamable-http (TLS when a certificate\n"
           "                                       and key are given); the keys are those of the transport, ';' separates a list\n";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
