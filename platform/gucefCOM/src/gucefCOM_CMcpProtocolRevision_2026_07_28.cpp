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

#include "gucefCOM_CMcpProtocolRevision_2026_07_28.h"

#ifndef GUCEF_COM_CMCPREQUESTMETA_H
#include "gucefCOM_CMcpRequestMeta.h"
#define GUCEF_COM_CMCPREQUESTMETA_H
#endif /* GUCEF_COM_CMCPREQUESTMETA_H ? */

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

CMcpProtocolRevision_2026_07_28::CMcpProtocolRevision_2026_07_28( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpProtocolRevision_2026_07_28::~CMcpProtocolRevision_2026_07_28()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpProtocolRevision_2026_07_28::GetVersion( void ) const
{GUCEF_TRACE;

    return CMcpProtocolVersions::Version_2026_07_28;
}

/*-------------------------------------------------------------------------*/

EMcpProtocolEra
CMcpProtocolRevision_2026_07_28::GetEra( void ) const
{GUCEF_TRACE;

    return MCP_ERA_MODERN;
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpProtocolRevision_2026_07_28::ClaimRequest( const SJsonRpcRequest& request, const CORE::CString* metaVersion, bool channelInSession ) const
{GUCEF_TRACE;

    // a request that names a version in _meta is of this kind whatever else the channel did, also when the version is
    // not served: it is answered with the versions that are. The weakest claim answers a request nothing else claims
    if ( GUCEF_NULL != metaVersion )
        return *metaVersion == GetVersion() ? 100 : 50;
    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::ReadRequestContext( CIMcpRevisionCall& call, const CORE::CDataNode* params, Int32& errorCode, CORE::CString& errorMessage ) const
{GUCEF_TRACE;

    const CORE::CDataNode* metaNode = GUCEF_NULL;
    bool metaIsScalar = false;
    if ( GUCEF_NULL != params && GUCEF_DATATYPE_OBJECT == params->GetNodeType() )
    {
        metaNode = params->FindChild( "_meta" );
        metaIsScalar = GUCEF_NULL != params->GetAttribute( "_meta" );
    }

    CORE::CString metaError;
    const CMcpRequestMeta::EParseResult parsed = metaIsScalar ? CMcpRequestMeta::META_MALFORMED : call.GetMeta().Parse( metaNode, metaError );
    if ( metaIsScalar )
        metaError = "_meta must be an object";
    if ( CMcpRequestMeta::META_OK == parsed )
        return true;

    errorCode = MCP_ERROR_INVALID_PARAMS;
    if ( CMcpRequestMeta::META_NO_PROTOCOL_VERSION == parsed )
        errorMessage = "Invalid params: _meta with \"" + CMcpMetaKeys::ProtocolVersion + "\" and \"" + CMcpMetaKeys::ClientCapabilities + "\" is required";
    else
        errorMessage = "Invalid params: " + metaError;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2026_07_28::GetHeaderRules( const CORE::CString& method, CMcpHeaderRules& rules ) const
{GUCEF_TRACE;

    rules.requireRoutingHeaders = true;
    rules.errorsSetStatus = true;
    rules.answersWithEventStream = method == CMcpMethods::SubscriptionsListen;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::HasMethod( const CORE::CString& method ) const
{GUCEF_TRACE;

    return method == CMcpMethods::ServerDiscover || method == CMcpMethods::ToolsList || method == CMcpMethods::ToolsCall ||
           method == CMcpMethods::ResourcesList || method == CMcpMethods::ResourcesTemplatesList || method == CMcpMethods::ResourcesRead ||
           method == CMcpMethods::PromptsList || method == CMcpMethods::PromptsGet || method == CMcpMethods::SubscriptionsListen ||
           method == CMcpMethods::TasksGet || method == CMcpMethods::TasksUpdate || method == CMcpMethods::TasksCancel;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::IsClientCapable( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2026_07_28::PrepareClientRequest( const CORE::CDataNode& meta, CORE::CDataNode& params, bool& routingHeaders ) const
{GUCEF_TRACE;

    params.DelChild( "_meta" );
    CORE::CDataNode* node = params.AddChild( meta );
    node->SetName( "_meta" );
    node->SetAttribute( CMcpMetaKeys::ProtocolVersion, CORE::CVariant( GetVersion() ) );
    routingHeaders = true;
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2026_07_28::FinishResult( CORE::CDataNode& result, const CORE::CDataNode* serverInfo ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == result.GetAttribute( "resultType" ) )
        result.SetAttribute( "resultType", CORE::CVariant( CMcpResultType::Complete ) );
    if ( GUCEF_NULL == serverInfo )
        return;

    CORE::CDataNode* meta = result.FindChild( "_meta" );
    if ( GUCEF_NULL == meta )
        meta = result.AddChild( "_meta", GUCEF_DATATYPE_OBJECT );
    meta->DelChild( CMcpMetaKeys::ServerInfo );
    CORE::CDataNode* info = meta->AddChild( *serverInfo );
    info->SetName( CMcpMetaKeys::ServerInfo );
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevision_2026_07_28::AddCacheHints( CORE::CDataNode& result, UInt32 ttlMs, EMcpCacheScope scope ) const
{GUCEF_TRACE;

    result.SetAttribute( "ttlMs", (UInt64) ttlMs );
    result.SetAttribute( "cacheScope", CORE::CVariant( McpCacheScopeToString( scope ) ) );
}

/*-------------------------------------------------------------------------*/

Int32
CMcpProtocolRevision_2026_07_28::GetResourceNotFoundCode( void ) const
{GUCEF_TRACE;

    return MCP_ERROR_INVALID_PARAMS;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::SupportsInputRequired( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::CancelsExchangeRequestOnClose( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevision_2026_07_28::TakesExchangeCancelNotification( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
