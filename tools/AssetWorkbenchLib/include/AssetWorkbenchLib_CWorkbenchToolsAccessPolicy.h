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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSACCESSPOLICY_H
#include "gucefASSETSTORE_CAssetToolsAccessPolicy.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSACCESSPOLICY_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSACCESSPOLICY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The access policy of a server that carries the session tools of the workbench (CWorkbenchToolCatalogue) and, while a store is
 *  connected, the asset tools (ASSETSTORE::CAssetToolSet). The exposure in force is that of the asset tool context when there is
 *  one, else that of the session tools (the same exposure file):
 *
 *  - mcpEnabled false hides every tool; deniedTools hides a tool whatever the rest says;
 *  - a session tool of the group "read" is visible; one of the groups "session", "rig", "anim" and "publish" when the host enabled its
 *    group (CWorkbenchToolRuntime::SSettings::groups), the exposure enables it (version 2) or names it in allowedWriteTools;
 *  - a tool the tool profile in force does not name is hidden (ASSETSTORE::CAssetToolsProfile);
 *  - when the host enabled the group "publish", the asset tools of that group (asset_history, revision_get,
 *    revision_make_current) are offered too: the publications of the working copies need them;
 *  - a prompt is visible with the tools it cannot do without (ASSETSTORE::CAssetToolPrompt), as this policy shows them;
 *  - every other tool, resource and subscription is decided by ASSETSTORE::CAssetToolsAccessPolicy.
 *
 *  Visibility does not depend on the principal.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolsAccessPolicy : public COM::CIMcpAccessPolicy
{
    public:

    /** 'assetContext' may be GUCEF_NULL: no asset tool set is registered */
    CWorkbenchToolsAccessPolicy( const CWorkbenchToolRuntimePtr& runtime, ASSETSTORE::CAssetToolContext* assetContext );

    virtual ~CWorkbenchToolsAccessPolicy() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a tool of the workbench is visible under the exposure and the groups of the runtime */
    static bool IsWorkbenchToolVisible( const ASSETSTORE::CAssetToolsExposure& exposure, const CWorkbenchToolRuntime& runtime, const CORE::CString& name );

    /** Whether a tool of the workbench is enabled by the exposure and the groups of the runtime, whatever the tool profile */
    static bool IsWorkbenchToolEnabled( const ASSETSTORE::CAssetToolsExposure& exposure, const CWorkbenchToolRuntime& runtime, const CORE::CString& name );

    virtual bool IsVisibilityPrincipalDependent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsToolVisible( const COM::CMcpPrincipal& principal, const COM::CMcpToolEntry& tool ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpAccessDecision AuthorizeToolCall( const COM::CMcpRequestContext& context ,
                                                       const COM::CMcpToolEntry& tool          ,
                                                       const CORE::CDataNode& arguments        ,
                                                       CORE::CString& reason                   ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsResourceVisible( const COM::CMcpPrincipal& principal, const CORE::CString& uri ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpAccessDecision AuthorizeResourceRead( const COM::CMcpRequestContext& context, const CORE::CString& uri, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsPromptVisible( const COM::CMcpPrincipal& principal, const COM::CMcpPromptEntry& prompt ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpAccessDecision AuthorizePromptGet( const COM::CMcpRequestContext& context, const COM::CMcpPromptEntry& prompt, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpAccessDecision AuthorizeSubscription( const COM::CMcpRequestContext& context, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The profile that has an enabled tool the tool profile in force leaves out; empty for any other hidden tool */
    virtual CORE::CString GetHiddenToolReason( const COM::CMcpPrincipal& principal, const COM::CMcpToolEntry& tool ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True with a local tool profile (CAssetToolsProfile::IsLocal()): its tools/list is the compact one */
    virtual bool IsToolListCompact( const COM::CMcpPrincipal& principal ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchToolsAccessPolicy( const CWorkbenchToolsAccessPolicy& src );
    CWorkbenchToolsAccessPolicy& operator=( const CWorkbenchToolsAccessPolicy& src );

    ASSETSTORE::CAssetToolContext& GetExposureContext( void ) const;

    /** Whether the tool is an asset tool of the publications that the groups of the host enable */
    bool IsHostPublicationTool( const CORE::CString& name ) const;

    /** job_cancel is shown for the session jobs while a group that starts them (session, rig, anim) is enabled */
    bool IsSessionJobCancelVisible( void ) const;

    /** Whether a group that starts session jobs enables job_cancel, whatever the tool profile */
    bool IsSessionJobCancelEnabled( const ASSETSTORE::CAssetToolsExposure& exposure ) const;

    CWorkbenchToolRuntimePtr m_runtime;
    ASSETSTORE::CAssetToolContext* m_assetContext;
    ASSETSTORE::CAssetToolsAccessPolicy* m_assetPolicy;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H ? */
