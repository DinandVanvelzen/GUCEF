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

#ifndef GUCEF_AGENTIC_CAGENTSPOKENRESPONDER_H
#define GUCEF_AGENTIC_CAGENTSPOKENRESPONDER_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_SPEECH_CSPOKENCONVERSATION_H
#include "gucefSPEECH_CSpokenConversation.h"
#define GUCEF_SPEECH_CSPOKENCONVERSATION_H
#endif /* GUCEF_SPEECH_CSPOKENCONVERSATION_H ? */

#include "gucefAGENTIC_CIAgent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  An agent as the answerer of a spoken conversation: one request, answered aloud as the agent writes it. When the
 *  agent turns to a tool before it said anything, it says so first, as a caller hears nothing while the tool runs.
 */
class GUCEF_AGENTIC_EXPORT_CPP CAgentSpokenResponder : public SPEECH::ISpokenConversationResponder
{
    public:

    /** @param agent  has to outlive this object */
    CAgentSpokenResponder( CIAgent& agent, const CAgentRequest& request );
    virtual ~CAgentSpokenResponder() GUCEF_VIRTUAL_OVERRIDE;

    /** What is said before a tool, default "One moment."; empty: nothing */
    void SetWaitText( const CORE::CString& text );

    /** What is said when the model declines */
    void SetRefusalText( const CORE::CString& text );

    virtual bool Respond( const SPEECH::CSpokenTurn& turn              ,
                          SPEECH::ISpokenAnswerSink& sink              ,
                          const SPEECH::TSpeechCancelTokenPtr& cancel  ,
                          CORE::CString& error                         ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnAnswerHeard( UInt64 turnId, const CORE::CString& heardText, bool interrupted ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTurnDropped( UInt64 turnId ) GUCEF_VIRTUAL_OVERRIDE;

    /** What came of the run of Respond() */
    const CAgentResult& GetResult( void ) const;

    private:

    CAgentSpokenResponder( const CAgentSpokenResponder& src );
    CAgentSpokenResponder& operator=( const CAgentSpokenResponder& src );

    CIAgent& m_agent;
    CAgentRequest m_request;
    CAgentResult m_result;
    CORE::CString m_waitText;
    CORE::CString m_refusalText;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CAGENTSPOKENRESPONDER_H ? */
