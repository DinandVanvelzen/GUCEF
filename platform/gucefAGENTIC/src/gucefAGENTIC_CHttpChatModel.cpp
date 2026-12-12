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

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CSSEEVENTREADER_H
#include "gucefWEB_CSseEventReader.h"
#define GUCEF_WEB_CSSEEVENTREADER_H
#endif /* GUCEF_WEB_CSSEEVENTREADER_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_HttpJson.h"
#include "gucefAGENTIC_CHttpChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

static const UInt32 StreamConnectTimeoutInMs = 10000;
static const UInt32 MaxStreamErrorBytes = 500;

/*-------------------------------------------------------------------------*/

CChatStreamState::CChatStreamState( CIChatDeltaSink& sink, CChatModelResult& result )
    : ended( false )
    , stopped( false )
    , stopReason()
    , failure()
    , refusal()
    , m_sink( sink )
    , m_result( result )
{
}

/*-------------------------------------------------------------------------*/

CChatStreamState::~CChatStreamState()
{
}

/*-------------------------------------------------------------------------*/

bool
CChatStreamState::Deliver( const CORE::CString& piece )
{GUCEF_TRACE;

    if ( piece.IsNULLOrEmpty() )
        return true;
    m_result.answer += piece;
    if ( m_sink.OnChatDelta( piece ) )
        return true;
    stopped = true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CChatStreamState::TakeUsage( const CORE::CDataNode* usage, const char* input, const char* output )
{GUCEF_TRACE;

    if ( GUCEF_NULL == usage )
        return;
    const UInt32 in = usage->GetAttributeValueOrChildValueByName( input ).AsUInt32();
    const UInt32 out = usage->GetAttributeValueOrChildValueByName( output ).AsUInt32();
    if ( in > 0 )
        m_result.inputTokens = in;
    if ( out > 0 )
        m_result.outputTokens = out;
}

/*-------------------------------------------------------------------------*/

namespace {

/** Hands the events of the stream to the vendor's state */
class CStreamEvents : public WEB::ISseEventHandler
{
    public:

    CStreamEvents( CChatStreamState& state ) : m_state( state ) {}

    virtual bool OnSseEvent( const CORE::CString& eventName, const CORE::CString& data ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( data == "[DONE]" )
        {
            m_state.ended = true;
            return true;
        }
        CORE::CDataNode event;
        if ( !COM::CJsonRpcEndpoint::ParseJsonText( data, event ) )
        {
            m_state.failure = "the answer stream holds an event that is not JSON";
            return false;
        }
        const CORE::CDataNode* error = event.FindChild( "error" );
        if ( GUCEF_NULL != error )
        {
            const CORE::CString message = error->GetAttributeValueOrChildValueByName( "message" ).AsString();
            if ( !message.IsNULLOrEmpty() )
            {
                m_state.failure = message;
                return false;
            }
        }
        return m_state.OnEvent( event );
    }

    private:

    CChatStreamState& m_state;
};

/*-------------------------------------------------------------------------*/

/** Feeds the body of a successful answer to the event reader as it arrives; any other body is kept for the error text */
class CStreamBody : public CORE::CIOAccess
{
    public:

    CStreamBody( const WEB::CHttpResponseData& response, WEB::CSseEventReader& reader )
        : CORE::CIOAccess(), errorBody(), m_response( response ), m_reader( reader ), m_received( 0 )
    {
    }

    virtual UInt32 Write( const void* srcdata, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 size = esize * elements;
        m_received += size;
        if ( m_response.statusCode < 200 || m_response.statusCode > 299 )
        {
            const UInt32 room = MaxStreamErrorBytes - errorBody.GetDataSize();
            if ( room > 0 && size > 0 )
                errorBody.CopyFrom( errorBody.GetDataSize(), size < room ? size : room, srcdata );
            return elements;
        }
        // a write that takes nothing ends the request
        return m_reader.Feed( srcdata, size ) ? elements : 0;
    }

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 Read( void*, UInt32, UInt32 ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_received; }
    virtual Int32 Seek( Int64, Int32 ) GUCEF_VIRTUAL_OVERRIDE { return -1; }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    CORE::CDynamicBuffer errorBody;

    private:

    const WEB::CHttpResponseData& m_response;
    WEB::CSseEventReader& m_reader;
    UInt64 m_received;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CHttpChatModel::CHttpChatModel( const CChatModelSettings& settings )
    : CIChatModel()
    , m_settings( settings )
{
}

/*-------------------------------------------------------------------------*/

CHttpChatModel::~CHttpChatModel()
{
}

/*-------------------------------------------------------------------------*/

const CChatModelSettings&
CHttpChatModel::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CHttpChatModel::CheckAnswer( const CORE::CString& stopReason, CChatModelResult& result ) const
{GUCEF_TRACE;

    if ( !result.toolCalls.empty() )
    {
        if ( IsOutOfTokens( stopReason ) )
        {
            result.toolCalls.clear();
            result.error = "the model used up its tokens in the middle of a tool call";
            return false;
        }
        return true;
    }
    if ( result.answer.IsNULLOrEmpty() )
    {
        result.error = "the answer is empty (stop reason " + stopReason + ")";
        if ( IsOutOfTokens( stopReason ) )
            result.error += ": the model used up its tokens, probably while thinking";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHttpChatModel::Chat( const CChatRequest& request, CChatModelResult& result )
{GUCEF_TRACE;

    result = CChatModelResult();
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringMap headers;
    BuildRequest( request, false, body, headers );

    // the conversation goes to the address of the settings and nowhere else: whoever decided where it may go (a model on
    // this network, say) decided that on this address, and a redirect would send it to another one
    CORE::CDataNode response;
    if ( !JsonExchange( "POST", m_settings.baseUrl + GetPath(), headers, &body, m_settings.timeoutInMs, response, result.error, GUCEF_NULL, false ) )
        return false;
    CORE::CString stopReason;
    if ( !ParseResponse( response, result, stopReason ) )
        return false;
    return CheckAnswer( stopReason, result );
}

/*-------------------------------------------------------------------------*/

bool
CHttpChatModel::ChatStream( const CChatRequest& request                  ,
                            CIChatDeltaSink& sink                        ,
                            const WEB::CIHttpClientCancelQuery* cancel   ,
                            CChatModelResult& result                     )
{GUCEF_TRACE;

    result = CChatModelResult();
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringMap headers;
    BuildRequest( request, true, body, headers );

    WEB::CHttpRequestData httpRequest;
    httpRequest.requestType = "POST";
    const CORE::CString url = m_settings.baseUrl + GetPath();
    if ( !httpRequest.SetUrl( url ) )
    {
        result.error = "invalid URL " + url;
        return false;
    }
    CORE::CString json;
    if ( !JsonToText( body, json ) )
    {
        result.error = "the request could not be written as JSON";
        return false;
    }
    httpRequest.content.CopyFrom( json.ByteSize() > 0 ? json.ByteSize() - 1 : 0, json.C_String() );
    httpRequest.contentRepresentation = "application/json";
    CORE::CString::StringMap::const_iterator h = headers.begin();
    while ( h != headers.end() )
    {
        httpRequest.otherHeaders[ (*h).first ] = (*h).second;
        ++h;
    }

    CORE::CTSharedPtr< CChatStreamState, MT::CMutex > state( CreateStreamState( sink, result ) );
    CStreamEvents events( *state );
    WEB::CSseEventReader reader( &events );
    WEB::CHttpResponseData response;
    CORE::CTSharedPtr< CStreamBody, MT::CMutex > streamBody( GUCEF_NEW CStreamBody( response, reader ) );

    WEB::CHttpClientRequestOptions options;
    options.connectTimeoutInMs = StreamConnectTimeoutInMs;
    options.totalTimeoutInMs = m_settings.timeoutInMs;
    options.responseBodySink = streamBody;
    options.cancelQuery = cancel;
    // to the address of the settings and nowhere else, as in Chat()
    options.followRedirects = false;

    WEB::CHTTPClient client;
    WEB::CHttpClientTransferInfo transferInfo;
    const bool executed = client.Execute( httpRequest, options, response, &transferInfo );

    if ( state->stopped )
    {
        result.error = "the answer was stopped";
        return false;
    }
    if ( transferInfo.wasCancelled )
    {
        result.error = "the answer was cancelled";
        return false;
    }
    if ( 0 != response.statusCode && ( response.statusCode < 200 || response.statusCode > 299 ) )
    {
        result.error = "HTTP status " + CORE::Int32ToString( response.statusCode );
        const CORE::CString text = BufferAsText( streamBody->errorBody, MaxStreamErrorBytes );
        if ( !text.IsNULLOrEmpty() )
            result.error += ": " + text;
        return false;
    }
    if ( !state->failure.IsNULLOrEmpty() )
    {
        result.error = state->failure;
        return false;
    }
    if ( reader.IsOverLimit() )
    {
        result.error = "an event of the answer stream is too large";
        return false;
    }
    if ( "refusal" == state->stopReason || !state->refusal.IsNULLOrEmpty() )
    {
        result.refused = true;
        result.error = "the model declined to answer";
        return false;
    }
    if ( !executed || ( !state->ended && state->stopReason.IsNULLOrEmpty() ) )
    {
        result.error = transferInfo.errorDescription.IsNULLOrEmpty() ? CORE::CString( "the answer broke off" ) : transferInfo.errorDescription;
        return false;
    }
    state->Complete();
    return CheckAnswer( state->stopReason, result );
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
