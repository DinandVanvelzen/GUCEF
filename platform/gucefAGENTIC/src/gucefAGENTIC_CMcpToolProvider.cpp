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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_CMcpToolProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

const UInt32 CMcpToolProvider::DefaultMaxResultBytes = 16384;
const UInt32 CMcpToolProvider::DefaultListMaxAgeInMs = 300000;
const UInt32 CMcpToolProvider::MaxAttachmentBytes = 33554432;

static const UInt32 TaskPollIntervalInMs = 1000;
static const UInt32 MaxTaskWaitInMs = 120000;

/*-------------------------------------------------------------------------*/

CMcpToolProvider::CMcpToolProvider( const COM::CMcpClientPtr& client, bool allowChanges )
    : CIAgentToolProvider()
    , m_lock()
    , m_client( client )
    , m_allowChanges( allowChanges )
    , m_untrusted( false )
    , m_picturesShown( false )
    , m_onlyTools()
    , m_maxResultBytes( DefaultMaxResultBytes )
    , m_tools()
    , m_listedAtTicks( 0 )
{
}

/*-------------------------------------------------------------------------*/

CMcpToolProvider::~CMcpToolProvider()
{
}

/*-------------------------------------------------------------------------*/

void
CMcpToolProvider::SetOnlyTools( const CORE::CString::StringSet& names )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_onlyTools = names;
    m_listedAtTicks = 0;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolProvider::SetResultsAreUntrusted( bool untrusted )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_untrusted = untrusted;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::ReturnsUntrustedContent( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_untrusted;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolProvider::SetPicturesAreShown( bool shown )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_picturesShown = shown;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::MayShowAttachments( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_untrusted || m_picturesShown;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::CanChangeThings( void ) const
{GUCEF_TRACE;

    return m_allowChanges;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolProvider::SetMaxResultBytes( UInt32 maxBytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxResultBytes = maxBytes;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::RefreshList( CORE::CString& error )
{GUCEF_TRACE;

    const UInt64 now = MT::PrecisionTickCount();
    if ( 0 != m_listedAtTicks && ( now - m_listedAtTicks ) / ( MT::PrecisionTimerResolution() / 1000.0 ) < DefaultListMaxAgeInMs )
        return true;

    CORE::CDataNode list;
    COM::CMcpClientToolResult outcome;
    if ( m_client.IsNULL() || !m_client->ListTools( list, outcome ) )
    {
        error = m_client.IsNULL() ? CORE::CString( "there is no client" ) : outcome.errorMessage;
        return false;
    }

    TChatToolVector tools;
    const CORE::CDataNode* entry = list.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CChatTool tool;
        tool.name = entry->GetAttributeValue( "name" ).AsString();
        tool.description = entry->GetAttributeValue( "description" ).AsString();
        const CORE::CDataNode* schema = entry->FindChild( "inputSchema" );
        if ( GUCEF_NULL != schema )
            tool.inputSchema = *schema;
        else
            tool.inputSchema.SetAttribute( "type", CORE::CString( "object" ) );
        const CORE::CDataNode* annotations = entry->FindChild( "annotations" );
        const bool readOnly = GUCEF_NULL != annotations && annotations->GetAttributeValue( "readOnlyHint" ).AsBool( false, true );
        entry = entry->GetNext();

        if ( tool.name.IsNULLOrEmpty() || ( !readOnly && !m_allowChanges ) )
            continue;
        if ( !m_onlyTools.empty() && m_onlyTools.end() == m_onlyTools.find( tool.name ) )
            continue;
        tools.push_back( tool );
    }
    m_tools.swap( tools );
    m_listedAtTicks = now;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::ListTools( TChatToolVector& tools, CORE::CString& error )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !RefreshList( error ) )
        return false;
    tools.insert( tools.end(), m_tools.begin(), m_tools.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMcpToolProvider::Shorten( const CORE::CString& text ) const
{GUCEF_TRACE;

    const std::string& all = text.STL_String();
    if ( all.size() <= m_maxResultBytes )
        return text;
    // not inside a UTF-8 character
    size_t length = m_maxResultBytes;
    while ( length > 0 && 0x80 == ( (unsigned char) all[ length ] & 0xC0 ) )
        --length;
    return CORE::CString( all.substr( 0, length ) + "\n(the rest is cut off)" );
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::CallTool( const CToolCall& call                              ,
                            const WEB::CIHttpClientCancelQuery* cancel         ,
                            CORE::CString& result                              )
{GUCEF_TRACE;

    return Call( call, cancel, result, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::CallToolWithAttachments( const CToolCall& call                       ,
                                           const WEB::CIHttpClientCancelQuery* cancel  ,
                                           CORE::CString& result                       ,
                                           UInt32& inputTokens                         ,
                                           UInt32& outputTokens                        ,
                                           TAgentAttachmentVector& attachments         )
{GUCEF_TRACE;

    return Call( call, cancel, result, &attachments );
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpToolProvider::ImagesOfContent( const CORE::CDataNode& content, TAgentAttachmentVector& attachments )
{GUCEF_TRACE;

    UInt32 added = 0;
    const CORE::CDataNode* block = content.GetFirstChild();
    while ( GUCEF_NULL != block )
    {
        const CORE::CDataNode& item = *block;
        block = block->GetNext();
        if ( "image" != item.GetAttributeValue( "type" ).AsString() )
            continue;
        const CORE::CString mimeType = item.GetAttributeValue( "mimeType" ).AsString().Lowercase();
        if ( "image/png" != mimeType && "image/jpeg" != mimeType && "image/webp" != mimeType && "image/gif" != mimeType )
            continue;
        const CORE::CString data = item.GetAttributeValue( "data" ).AsString();
        // base64 is 4 characters per 3 bytes
        if ( data.IsNULLOrEmpty() || data.ByteSize() / 4 * 3 > MaxAttachmentBytes + 3 )
            continue;
        CAgentAttachment attachment;
        attachment.mimeType = mimeType;
        if ( 0 == attachment.data.CopyAndDecodeBase64From( data, 0 ) || attachment.data.GetDataSize() > MaxAttachmentBytes )
            continue;
        const CORE::CDataNode* meta = item.FindChild( "annotations" );
        if ( GUCEF_NULL != meta )
            attachment.description = meta->GetAttributeValue( "description" ).AsString();
        attachments.push_back( attachment );
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolProvider::Call( const CToolCall& call                              ,
                        const WEB::CIHttpClientCancelQuery* cancel         ,
                        CORE::CString& result                              ,
                        TAgentAttachmentVector* attachments                )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString error;
        if ( !RefreshList( error ) )
        {
            result = "The tool cannot be reached: " + error;
            return false;
        }
        bool offered = false;
        for ( size_t i=0; i<m_tools.size() && !offered; ++i )
            offered = m_tools[ i ].name == call.name;
        if ( !offered )
        {
            result = "There is no tool with the name " + call.name;
            return false;
        }
    }

    CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
    if ( !call.arguments.IsNULLOrEmpty() &&
         ( !COM::CJsonRpcEndpoint::ParseJsonText( call.arguments, arguments ) || GUCEF_DATATYPE_OBJECT != arguments.GetNodeType() ) )
    {
        result = "The arguments are not a JSON object";
        return false;
    }

    COM::CMcpClientToolResult outcome;
    if ( !m_client->CallTool( call.name, arguments, outcome ) )
    {
        result = "The call failed: " + outcome.errorMessage;
        return false;
    }

    // a server can turn a long call into a task
    if ( outcome.isTask )
    {
        const CORE::CString taskId = outcome.taskId;
        UInt32 waited = 0;
        while ( !outcome.IsTaskFinal() )
        {
            if ( waited >= MaxTaskWaitInMs || ( GUCEF_NULL != cancel && cancel->IsCancelRequested() ) )
            {
                COM::CMcpClientToolResult ignored;
                m_client->CancelTask( taskId, ignored );
                result = "The call did not finish in time";
                return false;
            }
            MT::PrecisionDelay( TaskPollIntervalInMs );
            waited += TaskPollIntervalInMs;
            if ( !m_client->GetTask( taskId, outcome ) )
            {
                result = "The call failed: " + outcome.errorMessage;
                return false;
            }
        }
        if ( !outcome.hasToolResult )
        {
            result = "The call " + outcome.taskStatus + ": " + outcome.taskStatusMessage;
            return false;
        }
    }

    CORE::CString text = outcome.text;
    if ( text.IsNULLOrEmpty() && outcome.hasStructuredContent )
        COM::CJsonRpcEndpoint::ToJsonText( outcome.structuredContent, text );
    UInt32 images = 0;
    if ( GUCEF_NULL != attachments && !outcome.isError )
        images = ImagesOfContent( outcome.content, *attachments );
    if ( text.IsNULLOrEmpty() && images > 0 )
        text = images > 1 ? "The pictures are shown to the person." : "The picture is shown to the person.";
    result = Shorten( text );
    return !outcome.isError;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
