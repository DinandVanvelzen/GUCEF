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

#ifndef GUCEF_AGENTIC_CTOOLLOOPAGENT_H
#define GUCEF_AGENTIC_CTOOLLOOPAGENT_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#include "gucefAGENTIC_CIAgent.h"
#include "gucefAGENTIC_CIChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  The agent loop: asks the model, calls the tools it asks for, gives it the results and asks again, until it answers
 *  without asking for a tool. With a sink the text is streamed.
 *
 *  A tool that fails, or that the model made up, is reported to the model, which can say so or try something else.
 *  After a result with content from outside (CIAgentToolProvider::ReturnsUntrustedContent()) only tools that return
 *  such content can still be called, and the result says readOutside. When a provider of the request can change
 *  things (CIAgentToolProvider::CanChangeThings()), the model does not see the text of the answers of the history
 *  marked fromOutside: a note stands in their place.
 */
class GUCEF_AGENTIC_EXPORT_CPP CToolLoopAgent : public CIAgent
{
    public:

    CToolLoopAgent( const CIChatModelPtr& model );
    virtual ~CToolLoopAgent() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Run( const CAgentRequest& request ,
                      CAgentRun& run               ,
                      CIAgentEventSink* sink       ,
                      CAgentResult& result         ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CIChatModelPtr m_model;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CTOOLLOOPAGENT_H ? */
