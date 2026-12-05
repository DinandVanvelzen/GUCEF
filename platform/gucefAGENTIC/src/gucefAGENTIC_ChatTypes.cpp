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

#include "gucefAGENTIC_ChatTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

const CORE::CString CChatMessage::RoleUser = "user";
const CORE::CString CChatMessage::RoleAssistant = "assistant";
const CORE::CString CChatMessage::RoleTool = "tool";

/*-------------------------------------------------------------------------*/

CChatTool::CChatTool( void )
    : name()
    , description()
    , inputSchema( GUCEF_DATATYPE_OBJECT )
{
}

/*-------------------------------------------------------------------------*/

CAgentAttachment::CAgentAttachment( void )
    : mimeType()
    , description()
    , data()
{
}

/*-------------------------------------------------------------------------*/

CChatMessage::CChatMessage( void )
    : role()
    , content()
    , toolCalls()
    , toolCallId()
    , isError( false )
    , vendorContent()
    , fromOutside( false )
{
}

/*-------------------------------------------------------------------------*/

CChatMessage::CChatMessage( const CORE::CString& messageRole, const CORE::CString& messageContent )
    : role( messageRole )
    , content( messageContent )
    , toolCalls()
    , toolCallId()
    , isError( false )
    , vendorContent()
    , fromOutside( false )
{
}

/*-------------------------------------------------------------------------*/

CChatMessage
CChatMessage::ToolResult( const CORE::CString& callId, const CORE::CString& resultText, bool failed )
{GUCEF_TRACE;

    CChatMessage message( RoleTool, resultText );
    message.toolCallId = callId;
    message.isError = failed;
    return message;
}

/*-------------------------------------------------------------------------*/

CChatRequest::CChatRequest( void )
    : system()
    , messages()
    , tools()
{
}

/*-------------------------------------------------------------------------*/

CChatRequest::CChatRequest( const CORE::CString& systemText, const TChatMessageVector& conversation )
    : system( systemText )
    , messages( conversation )
    , tools()
{
}

/*-------------------------------------------------------------------------*/

CChatModelSettings::CChatModelSettings( void )
    : vendor()
    , baseUrl()
    , model()
    , apiKey()
    , effort()
    , maxTokens( 4096 )
    , thinking( false )
    , timeoutInMs( 300000 )
{
}

/*-------------------------------------------------------------------------*/

CChatModelResult::CChatModelResult( void )
    : answer()
    , toolCalls()
    , vendorContent()
    , model()
    , error()
    , refused( false )
    , inputTokens( 0 )
    , outputTokens( 0 )
{
}

/*-------------------------------------------------------------------------*/

CChatMessage
CChatModelResult::ToMessage( void ) const
{GUCEF_TRACE;

    CChatMessage message( CChatMessage::RoleAssistant, answer );
    message.toolCalls = toolCalls;
    message.vendorContent = vendorContent;
    return message;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
