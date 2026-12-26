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

#include "gucefCOM_CMcpProtocolRevision_2025_11_25.h"

#ifndef GUCEF_COM_CMCPCHANNEL_H
#include "gucefCOM_CMcpChannel.h"
#define GUCEF_COM_CMCPCHANNEL_H
#endif /* GUCEF_COM_CMCPCHANNEL_H ? */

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

CMcpProtocolRevision_2025_11_25::CMcpProtocolRevision_2025_11_25( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpProtocolRevision_2025_11_25::~CMcpProtocolRevision_2025_11_25()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpProtocolRevision_2025_11_25::GetVersion( void ) const
{GUCEF_TRACE;

    return CMcpProtocolVersions::Version_2025_11_25;
}

/*-------------------------------------------------------------------------*/

EMcpProtocolEra
CMcpProtocolRevision_2025_11_25::GetEra( void ) const
{GUCEF_TRACE;

    return MCP_ERA_LEGACY;
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpProtocolRevision_2025_11_25::ClaimRequest( const SJsonRpcRequest& request, const CORE::CString* metaVersion, bool channelInSession ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != metaVersion )
        return 0;
    return request.method == CMcpMethods::Initialize || channelInSession ? 10 : 0;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::ReadRequestContext( CIMcpRevisionCall& call, const CORE::CDataNode* params, Int32& errorCode, CORE::CString& errorMessage ) const
{GUCEF_TRACE;

    const CMcpLegacySession* session = call.GetChannel().GetLegacySession();
    if ( GUCEF_NULL != session && call.GetMethod() != CMcpMethods::Initialize )
        call.GetMeta().SetForLegacy( session->protocolVersion, session->clientCapabilities, session->hasClientInfo ? &session->clientInfo : GUCEF_NULL );
    else
        call.GetMeta().SetForLegacy( GetVersion(), CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), GUCEF_NULL );

    const CORE::CDataNode* metaNode = GUCEF_NULL != params && GUCEF_DATATYPE_OBJECT == params->GetNodeType() ? params->FindChild( "_meta" ) : GUCEF_NULL;
    if ( GUCEF_NULL != metaNode )
    {
        const CORE::CDataNode::TKeyValuePair* token = metaNode->GetAttribute( CMcpMetaKeys::ProgressToken );
        if ( GUCEF_NULL != token )
            call.GetMeta().SetProgressToken( (*token).second );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::HandleMethod( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const
{GUCEF_TRACE;

    const CORE::CString& method = call.GetMethod();
    if ( method == CMcpMethods::Initialize )
    {
        HandleInitialize( call, params );
        return true;
    }
    if ( method == CMcpMethods::Ping )
    {
        CORE::CDataNode result( GUCEF_DATATYPE_OBJECT );
        call.SendResult( result );
        return true;
    }
    if ( ( method == CMcpMethods::ResourcesSubscribe || method == CMcpMethods::ResourcesUnsubscribe ) && call.GetServer().GetSettings().m_enableResources &&
         CMcpChannel::CHANNEL_STREAM == call.GetChannel().GetKind() && GUCEF_NULL != call.GetChannel().GetLegacySession() )
    {
        HandleSubscribe( call, params, method == CMcpMethods::ResourcesSubscribe );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::HasMethod( const CORE::CString& method ) const
{GUCEF_TRACE;

    return method == CMcpMethods::ToolsList || method == CMcpMethods::ToolsCall ||
           method == CMcpMethods::ResourcesList || method == CMcpMethods::ResourcesTemplatesList || method == CMcpMethods::ResourcesRead ||
           method == CMcpMethods::PromptsList || method == CMcpMethods::PromptsGet;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::IsClientCapable( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::GetClientHandshake( const CORE::CString& clientName, const CORE::CString& clientVersion, CORE::CString& method,
                                                     CORE::CDataNode& params, CORE::CString& doneNotification ) const
{GUCEF_TRACE;

    method = CMcpMethods::Initialize;
    doneNotification = CMcpMethods::NotificationInitialized;
    params = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    params.SetAttribute( "protocolVersion", CORE::CVariant( GetVersion() ) );
    params.AddChild( "capabilities", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* info = params.AddChild( "clientInfo", GUCEF_DATATYPE_OBJECT );
    info->SetAttribute( "name", CORE::CVariant( clientName ) );
    info->SetAttribute( "version", CORE::CVariant( clientVersion ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2025_11_25::HandleInitialize( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* version = GUCEF_NULL != params ? params->GetAttribute( "protocolVersion" ) : GUCEF_NULL;
    if ( GUCEF_NULL == version || !(*version).second.IsString() )
    {
        call.SendError( MCP_ERROR_INVALID_PARAMS, "Invalid params: protocolVersion must be a string" );
        return;
    }
    const CORE::CString requested = (*version).second.AsString();
    const CORE::CDataNode* capabilities = params->FindChild( "capabilities" );
    const CORE::CDataNode* clientInfo = params->FindChild( "clientInfo" );
    if ( GUCEF_NULL != params->GetAttribute( "capabilities" ) || GUCEF_NULL != params->GetAttribute( "clientInfo" ) ||
         ( GUCEF_NULL != capabilities && ( GUCEF_DATATYPE_OBJECT != capabilities->GetNodeType() || capabilities->HasValue() ) ) ||
         ( GUCEF_NULL != clientInfo && ( GUCEF_DATATYPE_OBJECT != clientInfo->GetNodeType() || clientInfo->HasValue() ) ) )
    {
        call.SendError( MCP_ERROR_INVALID_PARAMS, "Invalid params: capabilities and clientInfo must be objects" );
        return;
    }

    // the requested version when it is served, else the newest one with a handshake, as the lifecycle prescribes
    const CORE::CString negotiated = call.NegotiateSessionVersion( requested );
    const bool isStream = CMcpChannel::CHANNEL_STREAM == call.GetChannel().GetKind();
    if ( isStream )
    {
        CMcpLegacySession& session = call.OpenSession();
        session.protocolVersion = negotiated;
        if ( GUCEF_NULL != capabilities )
        {
            session.clientCapabilities = *capabilities;
            session.clientCapabilities.SetName( CORE::CString::Empty );
        }
        session.hasClientInfo = GUCEF_NULL != clientInfo && session.clientInfo.FromDataNode( *clientInfo );
    }

    const CMcpServerSettings& settings = call.GetServer().GetSettings();
    CORE::CDataNode result( GUCEF_DATATYPE_OBJECT );
    result.SetAttribute( "protocolVersion", CORE::CVariant( negotiated ) );
    CORE::CDataNode* serverCapabilities = result.AddChild( "capabilities", GUCEF_DATATYPE_OBJECT );
    if ( settings.m_enableTools )
        serverCapabilities->AddChild( "tools", GUCEF_DATATYPE_OBJECT )->SetAttribute( "listChanged", isStream );
    if ( settings.m_enableResources )
    {
        CORE::CDataNode* resources = serverCapabilities->AddChild( "resources", GUCEF_DATATYPE_OBJECT );
        resources->SetAttribute( "subscribe", isStream );
        resources->SetAttribute( "listChanged", isStream );
    }
    if ( settings.m_enablePrompts )
        serverCapabilities->AddChild( "prompts", GUCEF_DATATYPE_OBJECT )->SetAttribute( "listChanged", isStream );
    CORE::CString instructions;
    call.AddServerInfo( result, "serverInfo", instructions );
    if ( !instructions.IsNULLOrEmpty() )
        result.SetAttribute( "instructions", CORE::CVariant( instructions ) );

    call.GetMeta().SetForLegacy( negotiated, GUCEF_NULL != capabilities ? *capabilities : CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), GUCEF_NULL );
    call.SendResult( result );
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2025_11_25::HandleSubscribe( CIMcpRevisionCall& call, const CORE::CDataNode* params, bool subscribe ) const
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* uri = GUCEF_NULL != params ? params->GetAttribute( "uri" ) : GUCEF_NULL;
    if ( GUCEF_NULL == uri || !(*uri).second.IsString() )
    {
        call.SendError( MCP_ERROR_INVALID_PARAMS, "Invalid params: uri must be a string" );
        return;
    }
    CORE::CString target;
    CORE::CString problem;
    if ( !CMcpResourceRegistry::NormalizeUri( (*uri).second.AsString(), target, problem ) )
    {
        call.SetTarget( (*uri).second.AsString() );
        call.SendError( MCP_ERROR_INVALID_PARAMS, "Invalid params: the uri is refused: " + problem );
        return;
    }
    call.SetTarget( target );
    CMcpLegacySession* session = call.GetChannel().GetLegacySession();
    if ( subscribe )
    {
        CMcpResourceEntryPtr resource;
        CMcpResourceTemplateEntryPtr resourceTemplate;
        CORE::CValueList variables;
        if ( CMcpResourceRegistry::RESOLVE_NONE == call.GetServer().GetResourceRegistry().Resolve( target, resource, resourceTemplate, variables ) ||
             !call.IsResourceVisible( target ) )
        {
            CORE::CDataNode data( GUCEF_DATATYPE_OBJECT );
            data.SetAttribute( "uri", CORE::CVariant( target ) );
            call.SendError( GetResourceNotFoundCode(), "Resource not found", &data );
            return;
        }
        session->resourceSubscriptions.insert( target );
    }
    else
    {
        session->resourceSubscriptions.erase( target );
    }
    CORE::CDataNode result( GUCEF_DATATYPE_OBJECT );
    call.SendResult( result );
}

/*-------------------------------------------------------------------------*/

Int32
CMcpProtocolRevision_2025_11_25::GetResourceNotFoundCode( void ) const
{GUCEF_TRACE;

    return MCP_ERROR_LEGACY_RESOURCE_NOT_FOUND;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::SupportsInputRequired( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::CancelsExchangeRequestOnClose( void ) const
{GUCEF_TRACE;

    // a disconnect is not a cancellation: the request runs to its end and its result is dropped
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2025_11_25::TakesExchangeCancelNotification( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
