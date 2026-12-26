/*
 *  AssetWorkbenchLib: the access policy of an MCP server with the session tools of the workbench and the asset tools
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

#ifndef GUCEF_COM_CMCPTOOLREGISTRY_H
#include "gucefCOM_CMcpToolRegistry.h"
#define GUCEF_COM_CMCPTOOLREGISTRY_H
#endif /* GUCEF_COM_CMCPTOOLREGISTRY_H ? */

#ifndef GUCEF_COM_CMCPJOBBRIDGE_H
#include "gucefCOM_CMcpJobBridge.h"
#define GUCEF_COM_CMCPJOBBRIDGE_H
#endif /* GUCEF_COM_CMCPJOBBRIDGE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#include "gucefASSETSTORE_CAssetToolCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#include "gucefASSETSTORE_CAssetToolPrompt.h"
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolsAccessPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchToolsAccessPolicy::CWorkbenchToolsAccessPolicy( const CWorkbenchToolRuntimePtr& runtime, ASSETSTORE::CAssetToolContext* assetContext )
    : COM::CIMcpAccessPolicy()
    , m_runtime( runtime )
    , m_assetContext( assetContext )
    , m_assetPolicy( GUCEF_NEW ASSETSTORE::CAssetToolsAccessPolicy( GUCEF_NULL != assetContext ? *assetContext : runtime->GetContext() ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolsAccessPolicy::~CWorkbenchToolsAccessPolicy()
{GUCEF_TRACE;

    GUCEF_DELETE m_assetPolicy;
    m_assetPolicy = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CAssetToolContext&
CWorkbenchToolsAccessPolicy::GetExposureContext( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_assetContext ? *m_assetContext : m_runtime->GetContext();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsWorkbenchToolVisible( const ASSETSTORE::CAssetToolsExposure& exposure, const CWorkbenchToolRuntime& runtime, const CORE::CString& name )
{GUCEF_TRACE;

    return ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, name ) && IsWorkbenchToolEnabled( exposure, runtime, name );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsWorkbenchToolEnabled( const ASSETSTORE::CAssetToolsExposure& exposure, const CWorkbenchToolRuntime& runtime, const CORE::CString& name )
{GUCEF_TRACE;

    if ( !exposure.m_mcpEnabled || exposure.IsDenied( name ) )
        return false;
    const CORE::CString group = CWorkbenchToolCatalogue::GetGroup( name );
    return CWorkbenchToolCatalogue::GroupRead == group || runtime.IsGroupEnabled( group ) || exposure.IsGroupEnabled( group ) ||
           exposure.IsAllowedWriteTool( name );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsHostPublicationTool( const CORE::CString& name ) const
{GUCEF_TRACE;

    // the history and restore tools of the asset tools belong to the publications: the host that enabled them offers them too
    if ( GUCEF_NULL == m_assetContext || !m_runtime->IsGroupEnabled( CWorkbenchToolCatalogue::GroupPublish ) ||
         CWorkbenchToolCatalogue::GroupPublish != ASSETSTORE::CAssetToolCatalogue::GetGroup( name ) )
        return false;
    const ASSETSTORE::CAssetToolsExposure exposure = GetExposureContext().GetExposure();
    CORE::CString refusal;
    return exposure.m_mcpEnabled && !exposure.IsDenied( name ) && ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, name ) &&
           !m_assetContext->IsToolUnavailable( name, refusal );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsSessionJobCancelVisible( void ) const
{GUCEF_TRACE;

    const ASSETSTORE::CAssetToolsExposure exposure = GetExposureContext().GetExposure();
    return ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, "job_cancel" ) && IsSessionJobCancelEnabled( exposure );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsSessionJobCancelEnabled( const ASSETSTORE::CAssetToolsExposure& exposure ) const
{GUCEF_TRACE;

    if ( !exposure.m_mcpEnabled || exposure.IsDenied( "job_cancel" ) )
        return false;
    const CORE::CString* const groups[ 3 ] = { &CWorkbenchToolCatalogue::GroupSession, &CWorkbenchToolCatalogue::GroupRig, &CWorkbenchToolCatalogue::GroupAnim };
    for ( UInt32 i=0; i<3; ++i )
        if ( m_runtime->IsGroupEnabled( *groups[ i ] ) || exposure.IsGroupEnabled( *groups[ i ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsToolListCompact( const COM::CMcpPrincipal& principal ) const
{GUCEF_TRACE;

    return ASSETSTORE::CAssetToolsProfile::IsLocal( GetExposureContext().GetExposure().m_profile );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsVisibilityPrincipalDependent( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsToolVisible( const COM::CMcpPrincipal& principal, const COM::CMcpToolEntry& tool ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != CWorkbenchToolCatalogue::Find( tool.descriptor.name ) )
        return IsWorkbenchToolVisible( GetExposureContext().GetExposure(), *m_runtime, tool.descriptor.name );
    if ( "job_cancel" == tool.descriptor.name && IsSessionJobCancelVisible() )
        return true;
    if ( IsHostPublicationTool( tool.descriptor.name ) )
        return true;
    return m_assetPolicy->IsToolVisible( principal, tool );
}

/*-------------------------------------------------------------------------*/

COM::EMcpAccessDecision
CWorkbenchToolsAccessPolicy::AuthorizeToolCall( const COM::CMcpRequestContext& context ,
                                                const COM::CMcpToolEntry& tool          ,
                                                const CORE::CDataNode& arguments        ,
                                                CORE::CString& reason                   ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != CWorkbenchToolCatalogue::Find( tool.descriptor.name ) )
    {
        if ( IsWorkbenchToolVisible( GetExposureContext().GetExposure(), *m_runtime, tool.descriptor.name ) )
            return COM::MCP_ACCESS_ALLOW;
        reason = "the tool is not enabled";
        return COM::MCP_ACCESS_HIDE;
    }
    if ( "job_cancel" == tool.descriptor.name )
    {
        // a session job is cancelled with the group of the tool that started it
        COM::CMcpJobBridge* bridge = GUCEF_NULL;
        CORE::CString taskTypeName;
        COM::CMcpJobInfo job;
        const CORE::CString jobId = arguments.GetAttributeValueOrChildValueByName( "jobId" ).AsString( CORE::CString::Empty, true );
        if ( m_runtime->GetJobHost( bridge, taskTypeName ) && COM::CMcpJobBridge::JOB_FOUND == bridge->GetJob( context.GetPrincipal(), jobId, job ) &&
             GUCEF_NULL != CWorkbenchToolCatalogue::Find( job.kind ) )
        {
            if ( IsWorkbenchToolVisible( GetExposureContext().GetExposure(), *m_runtime, job.kind ) )
                return COM::MCP_ACCESS_ALLOW;
            reason = "a job of " + job.kind + " is cancelled with the tool group " + CWorkbenchToolCatalogue::GetGroup( job.kind ) + ", which is not enabled";
            return COM::MCP_ACCESS_DENY;
        }
    }
    if ( IsHostPublicationTool( tool.descriptor.name ) )
        return COM::MCP_ACCESS_ALLOW;
    return m_assetPolicy->AuthorizeToolCall( context, tool, arguments, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchToolsAccessPolicy::GetHiddenToolReason( const COM::CMcpPrincipal& principal, const COM::CMcpToolEntry& tool ) const
{GUCEF_TRACE;

    const CORE::CString& name = tool.descriptor.name;
    const ASSETSTORE::CAssetToolsExposure exposure = GetExposureContext().GetExposure();
    if ( GUCEF_NULL != CWorkbenchToolCatalogue::Find( name ) )
    {
        if ( !ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, name ) && IsWorkbenchToolEnabled( exposure, *m_runtime, name ) )
            return ASSETSTORE::CAssetToolsProfile::GetNotInProfileReason( exposure.m_profile, name );
        return CORE::CString::Empty;
    }
    if ( "job_cancel" == name && !ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, name ) && IsSessionJobCancelEnabled( exposure ) )
        return ASSETSTORE::CAssetToolsProfile::GetNotInProfileReason( exposure.m_profile, name );
    if ( GUCEF_NULL != m_assetContext && !ASSETSTORE::CAssetToolsProfile::Contains( exposure.m_profile, name ) && exposure.m_mcpEnabled && !exposure.IsDenied( name ) &&
         m_runtime->IsGroupEnabled( CWorkbenchToolCatalogue::GroupPublish ) && CWorkbenchToolCatalogue::GroupPublish == ASSETSTORE::CAssetToolCatalogue::GetGroup( name ) )
        return ASSETSTORE::CAssetToolsProfile::GetNotInProfileReason( exposure.m_profile, name );
    return m_assetPolicy->GetHiddenToolReason( principal, tool );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsResourceVisible( const COM::CMcpPrincipal& principal, const CORE::CString& uri ) const
{GUCEF_TRACE;

    return m_assetPolicy->IsResourceVisible( principal, uri );
}

/*-------------------------------------------------------------------------*/

COM::EMcpAccessDecision
CWorkbenchToolsAccessPolicy::AuthorizeResourceRead( const COM::CMcpRequestContext& context, const CORE::CString& uri, CORE::CString& reason ) const
{GUCEF_TRACE;

    return m_assetPolicy->AuthorizeResourceRead( context, uri, reason );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolsAccessPolicy::IsPromptVisible( const COM::CMcpPrincipal& principal, const COM::CMcpPromptEntry& prompt ) const
{GUCEF_TRACE;

    if ( !GetExposureContext().GetExposure().m_mcpEnabled )
        return false;
    // a recipe is offered with the tools it cannot do without, as this policy shows them
    COM::CMcpServer* server = GetExposureContext().GetServer();
    return GUCEF_NULL == server || ASSETSTORE::CAssetToolPrompt::AreRequiredToolsOffered( *this, *server, principal, prompt );
}

/*-------------------------------------------------------------------------*/

COM::EMcpAccessDecision
CWorkbenchToolsAccessPolicy::AuthorizePromptGet( const COM::CMcpRequestContext& context, const COM::CMcpPromptEntry& prompt, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( !IsPromptVisible( context.GetPrincipal(), prompt ) )
    {
        reason = "the tools of the prompt are not offered";
        return COM::MCP_ACCESS_HIDE;
    }
    return COM::MCP_ACCESS_ALLOW;
}

/*-------------------------------------------------------------------------*/

COM::EMcpAccessDecision
CWorkbenchToolsAccessPolicy::AuthorizeSubscription( const COM::CMcpRequestContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    return m_assetPolicy->AuthorizeSubscription( context, reason );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
