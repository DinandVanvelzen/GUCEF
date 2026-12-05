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

#ifndef GUCEF_AGENTIC_CIAGENTTOOLPROVIDER_H
#define GUCEF_AGENTIC_CIAGENTTOOLPROVIDER_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

#include "gucefAGENTIC_ChatTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  Tools an agent can use. The calls block: they are made from the thread of the run, several runs at once.
 *
 *  Who may use a provider is decided by whoever hands it to an agent: an agent can use every tool of the providers it
 *  was given.
 */
class GUCEF_AGENTIC_EXPORT_CPP CIAgentToolProvider
{
    public:

    virtual ~CIAgentToolProvider();

    /** Adds the tools to the vector. False with the reason when they cannot be listed */
    virtual bool ListTools( TChatToolVector& tools, CORE::CString& error ) = 0;

    /**
     *  Calls a tool that ListTools() named.
     *  @param cancel   asked while waiting for a long call; GUCEF_NULL: none
     *  @param result   what the model is told: the result, or why there is none
     *  @return false when the call failed
     */
    virtual bool CallTool( const CToolCall& call                              ,
                           const WEB::CIHttpClientCancelQuery* cancel         ,
                           CORE::CString& result                              ) = 0;

    /**
     *  CallTool() for a tool that uses a language model itself: it adds the tokens it used to the counts, so they are
     *  part of what the request spent. By default it is CallTool().
     */
    virtual bool CallToolCounted( const CToolCall& call                       ,
                                  const WEB::CIHttpClientCancelQuery* cancel  ,
                                  CORE::CString& result                       ,
                                  UInt32& inputTokens                         ,
                                  UInt32& outputTokens                        );

    /**
     *  CallToolCounted() for a tool that can also make files for the person, such as a picture: it adds them to
     *  'attachments'. By default it is CallToolCounted() and adds none.
     */
    virtual bool CallToolWithAttachments( const CToolCall& call                       ,
                                          const WEB::CIHttpClientCancelQuery* cancel  ,
                                          CORE::CString& result                       ,
                                          UInt32& inputTokens                         ,
                                          UInt32& outputTokens                        ,
                                          TAgentAttachmentVector& attachments         );

    /**
     *  True when the results carry text that strangers wrote, such as web pages: such text can hold instructions meant
     *  for the model. Once an agent has read such a result it calls no tool of a provider that says false (the default)
     *  for the rest of the request, so what it read cannot set anything else in motion.
     */
    virtual bool ReturnsUntrustedContent( void ) const;

    /**
     *  True when the files its tools make (CallToolWithAttachments()) may be shown to the person. By default only those
     *  of a provider without content from outside: a picture a stranger made is not shown. A provider whose text comes
     *  from outside but whose pictures do not, such as the asset store (the titles and descriptions of the packs are
     *  written by their sellers, the pictures are of the owner's own assets), says true; its text stays content from
     *  outside.
     */
    virtual bool MayShowAttachments( void ) const;

    /**
     *  True when a tool of the provider can change something outside the conversation, such as switching a light.
     *  A request with such a provider does not show the model the answers of the history that were written after
     *  content from outside was read (CChatMessage::fromOutside), so that text cannot set a change in motion in a later
     *  request either. Default false.
     */
    virtual bool CanChangeThings( void ) const;
};
typedef CORE::CTSharedPtr< CIAgentToolProvider, MT::CMutex > CIAgentToolProviderPtr;
typedef std::vector< CIAgentToolProviderPtr > TAgentToolProviderVector;

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CIAGENTTOOLPROVIDER_H ? */
