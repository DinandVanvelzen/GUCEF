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

#include "gucefAGENTIC_CIAgent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

bool
CIAgentToolProvider::CallToolCounted( const CToolCall& call                       ,
                                      const WEB::CIHttpClientCancelQuery* cancel  ,
                                      CORE::CString& result                       ,
                                      UInt32& inputTokens                         ,
                                      UInt32& outputTokens                        )
{GUCEF_TRACE;

    return CallTool( call, cancel, result );
}

/*-------------------------------------------------------------------------*/

bool
CIAgentToolProvider::CallToolWithAttachments( const CToolCall& call                       ,
                                              const WEB::CIHttpClientCancelQuery* cancel  ,
                                              CORE::CString& result                       ,
                                              UInt32& inputTokens                         ,
                                              UInt32& outputTokens                        ,
                                              TAgentAttachmentVector& attachments         )
{GUCEF_TRACE;

    return CallToolCounted( call, cancel, result, inputTokens, outputTokens );
}

/*-------------------------------------------------------------------------*/

bool
CIAgentToolProvider::ReturnsUntrustedContent( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAgentToolProvider::MayShowAttachments( void ) const
{GUCEF_TRACE;

    return !ReturnsUntrustedContent();
}

/*-------------------------------------------------------------------------*/

bool
CIAgentToolProvider::CanChangeThings( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CIAgentToolProvider::~CIAgentToolProvider()
{
}

/*-------------------------------------------------------------------------*/

CAgentRequest::CAgentRequest( void )
    : system()
    , messages()
    , tools()
{
}

/*-------------------------------------------------------------------------*/

CAgentResult::CAgentResult( void )
    : answer()
    , model()
    , error()
    , refused( false )
    , inputTokens( 0 )
    , outputTokens( 0 )
    , toolsUsed()
    , readOutside( false )
    , attachments()
{
}

/*-------------------------------------------------------------------------*/

CIAgentEventSink::~CIAgentEventSink()
{
}

/*-------------------------------------------------------------------------*/

void
CIAgentEventSink::OnAgentToolStarted( const CToolCall& call )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CIAgentEventSink::OnAgentToolDone( const CToolCall& call, bool succeeded )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CIAgent::~CIAgent()
{
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
