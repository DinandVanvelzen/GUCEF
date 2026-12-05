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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefAGENTIC_CToolLoopAgent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

namespace {

/** What the model sees of an answer of the history that was written after content from outside was read */
const char* OutsideAnswerNote = "(An answer based on content from outside, such as web pages. It is left out here: "
                                "look it up again when it is needed.)";

/*-------------------------------------------------------------------------*/

/** Passes the text of the model on to the sink of the agent. A space keeps apart what is said before and after a tool */
class CTextForwarder : public CIChatDeltaSink
{
    public:

    CTextForwarder( CIAgentEventSink& sink ) : separate( false ), m_sink( sink ) {}

    virtual bool OnChatDelta( const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( separate )
        {
            separate = false;
            if ( !m_sink.OnAgentText( " " ) )
                return false;
        }
        return m_sink.OnAgentText( text );
    }

    bool separate;

    private:

    CIAgentEventSink& m_sink;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CToolLoopAgent::CToolLoopAgent( const CIChatModelPtr& model )
    : CIAgent()
    , m_model( model )
{
}

/*-------------------------------------------------------------------------*/

CToolLoopAgent::~CToolLoopAgent()
{
}

/*-------------------------------------------------------------------------*/

bool
CToolLoopAgent::Run( const CAgentRequest& request ,
                     CAgentRun& run               ,
                     CIAgentEventSink* sink       ,
                     CAgentResult& result         )
{GUCEF_TRACE;

    result = CAgentResult();
    if ( m_model.IsNULL() )
    {
        result.error = "there is no model";
        return false;
    }

    CChatRequest conversation( request.system, request.messages );
    typedef std::map< CORE::CString, CIAgentToolProviderPtr > TToolMap;
    TToolMap providerOfTool;
    TAgentToolProviderVector providers( request.tools );

    // what was read from outside in an earlier request lives on in the answer written after it: a request that can
    // change things does not get to see that text, so it cannot be steered by it
    bool canChangeThings = false;
    for ( size_t i=0; i<providers.size() && !canChangeThings; ++i )
        canChangeThings = !providers[ i ].IsNULL() && providers[ i ]->CanChangeThings();
    if ( canChangeThings )
    {
        for ( size_t i=0; i<conversation.messages.size(); ++i )
        {
            CChatMessage& message = conversation.messages[ i ];
            if ( message.fromOutside && CChatMessage::RoleAssistant == message.role )
            {
                message.content = OutsideAnswerNote;
                message.vendorContent.Clear();
                message.toolCalls.clear();
            }
        }
    }
    for ( size_t i=0; i<providers.size(); ++i )
    {
        if ( providers[ i ].IsNULL() )
            continue;
        TChatToolVector offered;
        CORE::CString error;
        if ( !providers[ i ]->ListTools( offered, error ) )
        {
            // the question may not need them: the agent goes on without
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefAGENTIC: Tools are not available: " + error );
            continue;
        }
        for ( size_t t=0; t<offered.size(); ++t )
        {
            // of two tools with one name the first counts
            if ( providerOfTool.insert( std::make_pair( offered[ t ].name, providers[ i ] ) ).second )
                conversation.tools.push_back( offered[ t ] );
        }
    }

    const UInt64 startedAt = MT::PrecisionTickCount();
    const Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
    CTextForwarder* forwarder = GUCEF_NULL != sink ? GUCEF_NEW CTextForwarder( *sink ) : GUCEF_NULL;
    UInt32 toolCalls = 0;
    bool succeeded = false;
    bool readUntrusted = false;     // text from outside is part of the conversation

    for ( UInt32 modelCall=0; ; ++modelCall )
    {
        if ( run.IsCancelRequested() )
        {
            result.error = "the request was cancelled";
            break;
        }
        if ( modelCall >= run.maxModelCalls )
        {
            result.error = "the model kept asking for tools without coming to an answer";
            break;
        }
        if ( modelCall > 0 && run.maxTotalTokens > 0 && result.inputTokens + result.outputTokens >= run.maxTotalTokens )
        {
            result.error = "the request used up its tokens";
            break;
        }
        if ( run.maxDurationInMs > 0 && ( MT::PrecisionTickCount() - startedAt ) / ticksPerMs >= run.maxDurationInMs )
        {
            result.error = "the request took too long";
            break;
        }

        CChatModelResult reply;
        const bool answered = GUCEF_NULL != forwarder ? m_model->ChatStream( conversation, *forwarder, &run, reply )
                                                      : m_model->Chat( conversation, reply );
        result.inputTokens += reply.inputTokens;
        result.outputTokens += reply.outputTokens;
        if ( !reply.model.IsNULLOrEmpty() )
            result.model = reply.model;
        if ( !reply.answer.IsNULLOrEmpty() )
        {
            if ( !result.answer.IsNULLOrEmpty() )
                result.answer += " ";
            result.answer += reply.answer;
        }
        if ( !answered )
        {
            result.refused = reply.refused;
            result.error = reply.error;
            break;
        }
        if ( reply.toolCalls.empty() )
        {
            succeeded = true;
            break;
        }

        // every call gets a result, also those that are not made: the APIs insist
        conversation.messages.push_back( reply.ToMessage() );
        // the calls of one reply were all asked for before any of their results were read
        bool readsUntrusted = false;
        for ( size_t i=0; i<reply.toolCalls.size(); ++i )
        {
            const CToolCall& call = reply.toolCalls[ i ];
            CORE::CString output;
            bool worked = false;
            TToolMap::iterator tool = providerOfTool.find( call.name );
            if ( tool == providerOfTool.end() )
                output = "There is no tool with the name " + call.name;
            else
            if ( toolCalls >= run.maxToolCalls )
                output = "No more tools can be called for this request: answer with what is known";
            else
            if ( readUntrusted && !(*tool).second->ReturnsUntrustedContent() )
            {
                output = "This tool cannot be used after content from outside was read. Answer with what is known; the person can ask for it in a new message";
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefAGENTIC: Tool " + call.name + " is refused: content from outside was read in this request" );
            }
            else
            if ( run.IsCancelRequested() )
                output = "The request was cancelled";
            else
            {
                ++toolCalls;
                result.toolsUsed.push_back( call.name );
                if ( GUCEF_NULL != sink )
                    sink->OnAgentToolStarted( call );
                TAgentAttachmentVector made;
                worked = (*tool).second->CallToolWithAttachments( call, &run, output, result.inputTokens, result.outputTokens, made );
                // also the reason of a failure can quote what was read
                const bool fromOutside = (*tool).second->ReturnsUntrustedContent();
                readsUntrusted = readsUntrusted || fromOutside;
                // what a stranger made is not shown to the person
                if ( worked && (*tool).second->MayShowAttachments() )
                    result.attachments.insert( result.attachments.end(), made.begin(), made.end() );
                if ( GUCEF_NULL != sink )
                    sink->OnAgentToolDone( call, worked );
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefAGENTIC: Tool " + call.name + ( worked ? " was called" : " failed" ) );
            }
            conversation.messages.push_back( CChatMessage::ToolResult( call.id, output, !worked ) );
        }
        readUntrusted = readUntrusted || readsUntrusted;
        if ( GUCEF_NULL != forwarder && !result.answer.IsNULLOrEmpty() )
            forwarder->separate = true;
    }

    result.readOutside = readUntrusted;
    GUCEF_DELETE forwarder;
    return succeeded;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
