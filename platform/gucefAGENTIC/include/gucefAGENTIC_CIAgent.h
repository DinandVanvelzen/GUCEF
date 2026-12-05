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

#ifndef GUCEF_AGENTIC_CIAGENT_H
#define GUCEF_AGENTIC_CIAGENT_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#include "gucefAGENTIC_CAgentRun.h"
#include "gucefAGENTIC_CIAgentToolProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/** What an agent is asked to do */
class GUCEF_AGENTIC_EXPORT_CPP CAgentRequest
{
    public:

    CORE::CString system;
    TChatMessageVector messages;        /**< the conversation, ending with what is asked now */
    TAgentToolProviderVector tools;     /**< what may be used for this request: the rights of who asks */

    CAgentRequest( void );
};

/*-------------------------------------------------------------------------*/

/** What came of it */
class GUCEF_AGENTIC_EXPORT_CPP CAgentResult
{
    public:

    CORE::CString answer;               /**< everything the agent said */
    CORE::CString model;                /**< the model that answered last */
    CORE::CString error;                /**< why there is no complete answer */
    bool refused;                       /**< the model declined */
    UInt32 inputTokens;                 /**< over all calls of the model */
    UInt32 outputTokens;
    CORE::CString::StringVector toolsUsed;     /**< the names, in the order they were called */
    bool readOutside;                   /**< a result of a provider with ReturnsUntrustedContent() was read: the answer may carry what it said */
    TAgentAttachmentVector attachments; /**< what the tools made for the person, such as pictures, in the order they came */

    CAgentResult( void );
};

/*-------------------------------------------------------------------------*/

/** Follows an agent while it works. Called on the thread of the run */
class GUCEF_AGENTIC_EXPORT_CPP CIAgentEventSink
{
    public:

    virtual ~CIAgentEventSink();

    /** The next piece of what the agent says. False: stop, nothing more is wanted */
    virtual bool OnAgentText( const CORE::CString& text ) = 0;

    virtual void OnAgentToolStarted( const CToolCall& call );

    virtual void OnAgentToolDone( const CToolCall& call, bool succeeded );
};

/*-------------------------------------------------------------------------*/

/** Takes a request and works on it until there is an answer */
class GUCEF_AGENTIC_EXPORT_CPP CIAgent
{
    public:

    virtual ~CIAgent();

    /**
     *  Blocks until the run is over: call it from a worker thread.
     *  @param sink  GUCEF_NULL: nothing is followed, only the result counts
     *  @return false with result.error when there is no complete answer; result.answer holds what was said
     */
    virtual bool Run( const CAgentRequest& request ,
                      CAgentRun& run               ,
                      CIAgentEventSink* sink       ,
                      CAgentResult& result         ) = 0;
};
typedef CORE::CTSharedPtr< CIAgent, MT::CMutex > CIAgentPtr;

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CIAGENT_H ? */
