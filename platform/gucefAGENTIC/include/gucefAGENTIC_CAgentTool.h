/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_AGENTIC_CAGENTTOOL_H
#define GUCEF_AGENTIC_CAGENTTOOL_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#include "gucefAGENTIC_CIAgent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/** How a specialist agent is offered as a tool, and what one call of it may spend */
class GUCEF_AGENTIC_EXPORT_CPP CAgentToolSettings
{
    public:

    CORE::CString name;                 /**< of the tool */
    CORE::CString description;          /**< tells the asking model when to use it */
    CORE::CString questionDescription;  /**< of the one argument, "question" */
    CORE::CString systemPrompt;         /**< of the specialist. Today's date (UTC) is added to it */
    CORE::CString resultPreface;        /**< put in front of every answer; empty: nothing */
    UInt32 maxModelCalls;               /**< default 6 */
    UInt32 maxToolCalls;                /**< default 5 */
    UInt32 maxDurationInMs;             /**< default 120000 */

    CAgentToolSettings( void );

    /** The specialist that looks things up on the internet, for tools that search the web and read pages */
    static CAgentToolSettings WebLookup( void );

    /**
     *  The specialist that looks into the asset store of the owner, read only, for the tools store_search, store_asset,
     *  store_pack and render_sheet of the asset tools (tools/AssetToolsMcp)
     */
    static CAgentToolSettings AssetLookup( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  An agent offered to another agent as one tool: a specialist with a prompt and tools of its own.
 *
 *  A call starts a new conversation that holds only the question: the specialist sees nothing else of the asking
 *  conversation, and it can use the tools given here and no others. So whoever may use this tool gets the rights of
 *  those tools, and nothing the specialist reads reaches any other tool.
 *
 *  It returns untrusted content when one of its tools does. The pictures its tools make for the person come back with
 *  its answer (CallToolWithAttachments()); its own run already left out those of tools that may not show theirs
 *  (MayShowAttachments()), so what it returns may be shown.
 */
class GUCEF_AGENTIC_EXPORT_CPP CAgentTool : public CIAgentToolProvider
{
    public:

    CAgentTool( const CIAgentPtr& agent                 ,
                const TAgentToolProviderVector& tools   ,
                const CAgentToolSettings& settings      );

    virtual ~CAgentTool() GUCEF_VIRTUAL_OVERRIDE;

    /** False when none of the tools of the specialist can be listed: it could not do its work */
    virtual bool ListTools( TChatToolVector& tools, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CallTool( const CToolCall& call                              ,
                           const WEB::CIHttpClientCancelQuery* cancel         ,
                           CORE::CString& result                              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CallToolCounted( const CToolCall& call                       ,
                                  const WEB::CIHttpClientCancelQuery* cancel  ,
                                  CORE::CString& result                       ,
                                  UInt32& inputTokens                         ,
                                  UInt32& outputTokens                        ) GUCEF_VIRTUAL_OVERRIDE;

    /** The pictures the run of the specialist gathered become attachments */
    virtual bool CallToolWithAttachments( const CToolCall& call                       ,
                                          const WEB::CIHttpClientCancelQuery* cancel  ,
                                          CORE::CString& result                       ,
                                          UInt32& inputTokens                         ,
                                          UInt32& outputTokens                        ,
                                          TAgentAttachmentVector& attachments         ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReturnsUntrustedContent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: the run of the specialist applied the rule of each of its tools */
    virtual bool MayShowAttachments( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True when one of its tools can */
    virtual bool CanChangeThings( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool Ask( const CToolCall& call, const WEB::CIHttpClientCancelQuery* cancel, CORE::CString& result, UInt32& inputTokens,
              UInt32& outputTokens, TAgentAttachmentVector* attachments );

    CIAgentPtr m_agent;
    TAgentToolProviderVector m_tools;
    CAgentToolSettings m_settings;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CAGENTTOOL_H ? */
