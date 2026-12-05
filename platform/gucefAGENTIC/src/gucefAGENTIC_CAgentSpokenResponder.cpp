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

#include "gucefAGENTIC_CAgentSpokenResponder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

namespace {

class CTurnCancelQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    CTurnCancelQuery( const SPEECH::TSpeechCancelTokenPtr& token ) : m_token( token ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return !m_token.IsNULL() && m_token->IsCancelled(); }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
};

/*-------------------------------------------------------------------------*/

class CSpeakingEvents : public CIAgentEventSink
{
    public:

    CSpeakingEvents( SPEECH::ISpokenAnswerSink& sink, const CORE::CString& waitText )
        : m_sink( sink ), m_waitText( waitText ), m_said( false )
    {
    }

    virtual bool OnAgentText( const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_said = true;
        return m_sink.OnAnswerText( text );
    }

    virtual void OnAgentToolStarted( const CToolCall& call ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( m_said || m_waitText.IsNULLOrEmpty() )
            return;
        m_said = true;
        // the space ends the sentence, so it is spoken at once
        m_sink.OnAnswerText( m_waitText + " " );
    }

    private:

    SPEECH::ISpokenAnswerSink& m_sink;
    const CORE::CString m_waitText;
    bool m_said;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CAgentSpokenResponder::CAgentSpokenResponder( CIAgent& agent, const CAgentRequest& request )
    : SPEECH::ISpokenConversationResponder()
    , m_agent( agent )
    , m_request( request )
    , m_result()
    , m_waitText( "One moment." )
    , m_refusalText( "Sorry, I can't help with that one." )
{
}

/*-------------------------------------------------------------------------*/

CAgentSpokenResponder::~CAgentSpokenResponder()
{
}

/*-------------------------------------------------------------------------*/

void
CAgentSpokenResponder::SetWaitText( const CORE::CString& text )
{GUCEF_TRACE;

    m_waitText = text;
}

/*-------------------------------------------------------------------------*/

void
CAgentSpokenResponder::SetRefusalText( const CORE::CString& text )
{GUCEF_TRACE;

    m_refusalText = text;
}

/*-------------------------------------------------------------------------*/

bool
CAgentSpokenResponder::Respond( const SPEECH::CSpokenTurn& turn              ,
                                SPEECH::ISpokenAnswerSink& sink              ,
                                const SPEECH::TSpeechCancelTokenPtr& cancel  ,
                                CORE::CString& error                         )
{GUCEF_TRACE;

    CTurnCancelQuery cancelQuery( cancel );
    CAgentRun run;
    run.SetOuterCancelQuery( &cancelQuery );
    CSpeakingEvents events( sink, m_waitText );
    const bool complete = m_agent.Run( m_request, run, &events, m_result );
    if ( m_result.refused && m_result.answer.IsNULLOrEmpty() )
    {
        sink.OnAnswerText( m_refusalText );
        return true;
    }
    if ( !complete || m_result.answer.IsNULLOrEmpty() )
    {
        error = m_result.error.IsNULLOrEmpty() ? CORE::CString( "the model gave no answer" ) : m_result.error;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAgentSpokenResponder::OnAnswerHeard( UInt64 turnId, const CORE::CString& heardText, bool interrupted )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CAgentSpokenResponder::OnTurnDropped( UInt64 turnId )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CAgentResult&
CAgentSpokenResponder::GetResult( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
