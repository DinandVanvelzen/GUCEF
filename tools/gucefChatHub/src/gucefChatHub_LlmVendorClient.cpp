/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_WEB_CSSEEVENTREADER_H
#include "gucefWEB_CSseEventReader.h"
#define GUCEF_WEB_CSSEEVENTREADER_H
#endif /* GUCEF_WEB_CSSEEVENTREADER_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#include "gucefChatHub_HttpJson.h"
#include "gucefChatHub_LlmVendorClient.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* AnthropicApiVersion = "2026-10-21";
/** server-side fallback to another model when a safety classifier declines a request */
static const char* AnthropicFallbackBeta = "server-side-fallback-2026-07-01";

static const UInt32 StreamConnectTimeoutInMs = 10000;
static const UInt32 MaxStreamErrorBytes = 500;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

SLlmSettings::SLlmSettings( void )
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

SLlmResult::SLlmResult( void )
    : answer()
    , model()
    , error()
    , refused( false )
    , inputTokens( 0 )
    , outputTokens( 0 )
{
}

/*-------------------------------------------------------------------------*/

bool
IsKnownVendor( const CORE::CString& vendor )
{
    return "anthropic" == vendor || "openai" == vendor || "openai-compatible" == vendor || "llamacpp" == vendor;
}

/*-------------------------------------------------------------------------*/

static bool
PostJson( const CORE::CString& url                ,
          const CORE::CString::StringMap& headers ,
          const CORE::CDataNode& body             ,
          UInt32 timeoutInMs                      ,
          CORE::CDataNode& root                   ,
          CORE::CString& error                    )
{
    return JsonExchange( "POST", url, headers, &body, timeoutInMs, root, error );
}

/*-------------------------------------------------------------------------*/

static void
AddMessage( CORE::CDataNode& messages, const CORE::CString& role, const CORE::CString& content )
{
    CORE::CDataNode* message = messages.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    message->SetAttribute( "role", role );
    message->SetAttribute( "content", content );
}

/*-------------------------------------------------------------------------*/

static void
BuildAnthropicRequest( const SLlmSettings& settings          ,
                       const CORE::CString& system           ,
                       const TChatTurnVector& turns          ,
                       CORE::CDataNode& body                 ,
                       CORE::CString::StringMap& headers     )
{
    body.SetAttribute( "model", settings.model );
    body.SetAttribute( "max_tokens", settings.maxTokens );
    if ( !system.IsNULLOrEmpty() )
        body.SetAttribute( "system", system );
    CORE::CDataNode* messages = body.AddChild( "messages", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<turns.size(); ++i )
        AddMessage( *messages, turns[ i ].role, turns[ i ].content );
    if ( !settings.effort.IsNULLOrEmpty() )
    {
        CORE::CDataNode* outputConfig = body.AddChild( "output_config", GUCEF_DATATYPE_OBJECT );
        outputConfig->SetAttribute( "effort", settings.effort );
    }
    // a request a safety classifier declines is answered by a fallback model the API picks
    body.SetAttribute( "fallbacks", CORE::CString( "default" ) );

    headers[ "x-api-key" ] = settings.apiKey;
    headers[ "anthropic-version" ] = AnthropicApiVersion;
    headers[ "anthropic-beta" ] = AnthropicFallbackBeta;
}

/*-------------------------------------------------------------------------*/

static bool
ChatAnthropic( const SLlmSettings& settings ,
               const CORE::CString& system  ,
               const TChatTurnVector& turns ,
               SLlmResult& result           )
{
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringMap headers;
    BuildAnthropicRequest( settings, system, turns, body, headers );

    CORE::CDataNode response;
    if ( !PostJson( settings.baseUrl + "/messages", headers, body, settings.timeoutInMs, response, result.error ) )
        return false;

    result.model = response.GetAttributeValue( "model" ).AsString();
    const CORE::CDataNode* usage = response.FindChild( "usage" );
    if ( GUCEF_NULL != usage )
    {
        result.inputTokens = usage->GetAttributeValue( "input_tokens" ).AsUInt32();
        result.outputTokens = usage->GetAttributeValue( "output_tokens" ).AsUInt32();
    }

    // the answer is the text blocks of the content; thinking blocks are left out
    CORE::CString answer;
    const CORE::CDataNode* content = response.FindChild( "content" );
    const CORE::CDataNode* block = GUCEF_NULL != content ? content->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != block )
    {
        if ( "text" == block->GetAttributeValue( "type" ).AsString() )
            answer += block->GetAttributeValue( "text" ).AsString();
        block = block->GetNext();
    }

    const CORE::CString stopReason = response.GetAttributeValue( "stop_reason" ).AsString();
    if ( "refusal" == stopReason )
    {
        result.refused = true;
        result.error = "the model declined to answer";
        return false;
    }
    if ( answer.IsNULLOrEmpty() )
    {
        result.error = "the answer is empty (stop reason " + stopReason + ")";
        return false;
    }
    result.answer = answer;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
BuildOpenAiRequest( const SLlmSettings& settings          ,
                    const CORE::CString& system           ,
                    const TChatTurnVector& turns          ,
                    CORE::CDataNode& body                 ,
                    CORE::CString::StringMap& headers     )
{
    if ( !settings.model.IsNULLOrEmpty() )
        body.SetAttribute( "model", settings.model );
    // OpenAI's own API takes max_completion_tokens, the compatible APIs max_tokens
    body.SetAttribute( "openai" == settings.vendor ? "max_completion_tokens" : "max_tokens", settings.maxTokens );
    CORE::CDataNode* messages = body.AddChild( "messages", GUCEF_DATATYPE_ARRAY );
    if ( !system.IsNULLOrEmpty() )
        AddMessage( *messages, "system", system );
    for ( size_t i=0; i<turns.size(); ++i )
        AddMessage( *messages, turns[ i ].role, turns[ i ].content );
    if ( "llamacpp" == settings.vendor )
    {
        CORE::CDataNode* templateArgs = body.AddChild( "chat_template_kwargs", GUCEF_DATATYPE_OBJECT );
        templateArgs->SetAttribute( "enable_thinking", CORE::CVariant( settings.thinking ) );
    }

    if ( !settings.apiKey.IsNULLOrEmpty() )
        headers[ "Authorization" ] = "Bearer " + settings.apiKey;
}

/*-------------------------------------------------------------------------*/

static bool
ChatOpenAiStyle( const SLlmSettings& settings ,
                 const CORE::CString& system  ,
                 const TChatTurnVector& turns ,
                 SLlmResult& result           )
{
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringMap headers;
    BuildOpenAiRequest( settings, system, turns, body, headers );

    CORE::CDataNode response;
    if ( !PostJson( settings.baseUrl + "/chat/completions", headers, body, settings.timeoutInMs, response, result.error ) )
        return false;

    result.model = response.GetAttributeValue( "model" ).AsString();
    const CORE::CDataNode* usage = response.FindChild( "usage" );
    if ( GUCEF_NULL != usage )
    {
        result.inputTokens = usage->GetAttributeValue( "prompt_tokens" ).AsUInt32();
        result.outputTokens = usage->GetAttributeValue( "completion_tokens" ).AsUInt32();
    }

    const CORE::CDataNode* choices = response.FindChild( "choices" );
    const CORE::CDataNode* choice = GUCEF_NULL != choices ? choices->GetFirstChild() : GUCEF_NULL;
    const CORE::CDataNode* reply = GUCEF_NULL != choice ? choice->FindChild( "message" ) : GUCEF_NULL;
    if ( GUCEF_NULL == reply )
    {
        result.error = "the response has no message";
        return false;
    }
    const CORE::CString refusal = reply->GetAttributeValue( "refusal" ).AsString();
    if ( !refusal.IsNULLOrEmpty() )
    {
        result.refused = true;
        result.error = "the model declined to answer: " + refusal;
        return false;
    }
    result.answer = reply->GetAttributeValue( "content" ).AsString();
    if ( result.answer.IsNULLOrEmpty() )
    {
        result.error = "the answer is empty";
        if ( choice->GetAttributeValue( "finish_reason" ).AsString() == "length" )
            result.error += " (the model used up its tokens, probably while thinking)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The events of a streamed answer, of either API */
class CAnswerStream : public WEB::ISseEventHandler
{
    public:

    CAnswerStream( bool anthropic, ILlmDeltaSink& sink, SLlmResult& result )
        : ended( false ), stopped( false ), stopReason(), failure(), refusal()
        , m_anthropic( anthropic ), m_sink( sink ), m_result( result )
    {
    }

    virtual bool OnSseEvent( const CORE::CString& eventName, const CORE::CString& data ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( data == "[DONE]" )
        {
            ended = true;
            return true;
        }
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        {
            failure = "the JSON codec is not available";
            return false;
        }
        CORE::CDynamicBuffer text;
        text.CopyFrom( data.ByteSize() > 0 ? data.ByteSize() - 1 : 0, data.C_String() );
        CORE::CDynamicBufferAccess access( text );
        CORE::CDataNode event;
        if ( !codec->BuildDataTree( &event, &access ) )
        {
            failure = "the answer stream holds an event that is not JSON";
            return false;
        }
        const CORE::CDataNode* error = event.FindChild( "error" );
        if ( GUCEF_NULL != error )
        {
            const CORE::CString message = error->GetAttributeValueOrChildValueByName( "message" ).AsString();
            if ( !message.IsNULLOrEmpty() )
            {
                failure = message;
                return false;
            }
        }
        return m_anthropic ? OnAnthropicEvent( event ) : OnOpenAiEvent( event );
    }

    bool ended;                     /**< the stream said it is complete */
    bool stopped;                   /**< the sink wants no more */
    CORE::CString stopReason;
    CORE::CString failure;
    CORE::CString refusal;

    private:

    bool Deliver( const CORE::CString& piece )
    {
        if ( piece.IsNULLOrEmpty() )
            return true;
        m_result.answer += piece;
        if ( m_sink.OnLlmDelta( piece ) )
            return true;
        stopped = true;
        return false;
    }

    void TakeUsage( const CORE::CDataNode* usage, const char* input, const char* output )
    {
        if ( GUCEF_NULL == usage )
            return;
        const UInt32 in = usage->GetAttributeValueOrChildValueByName( input ).AsUInt32();
        const UInt32 out = usage->GetAttributeValueOrChildValueByName( output ).AsUInt32();
        if ( in > 0 )
            m_result.inputTokens = in;
        if ( out > 0 )
            m_result.outputTokens = out;
    }

    bool OnAnthropicEvent( const CORE::CDataNode& event )
    {
        const CORE::CString type = event.GetAttributeValue( "type" ).AsString();
        if ( "message_start" == type )
        {
            const CORE::CDataNode* message = event.FindChild( "message" );
            if ( GUCEF_NULL != message )
            {
                m_result.model = message->GetAttributeValue( "model" ).AsString();
                TakeUsage( message->FindChild( "usage" ), "input_tokens", "output_tokens" );
            }
        }
        else
        if ( "content_block_delta" == type )
        {
            const CORE::CDataNode* delta = event.FindChild( "delta" );
            // only text is the answer; thinking is left out
            if ( GUCEF_NULL != delta && "text_delta" == delta->GetAttributeValue( "type" ).AsString() )
                return Deliver( delta->GetAttributeValue( "text" ).AsString() );
        }
        else
        if ( "message_delta" == type )
        {
            const CORE::CDataNode* delta = event.FindChild( "delta" );
            if ( GUCEF_NULL != delta )
                stopReason = delta->GetAttributeValue( "stop_reason" ).AsString();
            TakeUsage( event.FindChild( "usage" ), "input_tokens", "output_tokens" );
        }
        else
        if ( "message_stop" == type )
            ended = true;
        return true;
    }

    bool OnOpenAiEvent( const CORE::CDataNode& event )
    {
        const CORE::CString model = event.GetAttributeValue( "model" ).AsString();
        if ( !model.IsNULLOrEmpty() )
            m_result.model = model;
        TakeUsage( event.FindChild( "usage" ), "prompt_tokens", "completion_tokens" );
        const CORE::CDataNode* choices = event.FindChild( "choices" );
        const CORE::CDataNode* choice = GUCEF_NULL != choices ? choices->GetFirstChild() : GUCEF_NULL;
        if ( GUCEF_NULL == choice )
            return true;
        const CORE::CString finish = choice->GetAttributeValueOrChildValueByName( "finish_reason" ).AsString();
        if ( !finish.IsNULLOrEmpty() && finish != "null" )
            stopReason = finish;
        const CORE::CDataNode* delta = choice->FindChild( "delta" );
        if ( GUCEF_NULL == delta )
            return true;
        const CORE::CString declined = delta->GetAttributeValue( "refusal" ).AsString();
        if ( !declined.IsNULLOrEmpty() && declined != "null" )
            refusal += declined;
        const CORE::CVariant content = delta->GetAttributeValue( "content" );
        return content.IsString() ? Deliver( content.AsString() ) : true;
    }

    bool m_anthropic;
    ILlmDeltaSink& m_sink;
    SLlmResult& m_result;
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

/*-------------------------------------------------------------------------*/

bool
ChatStream( const SLlmSettings& settings                  ,
            const CORE::CString& system                   ,
            const TChatTurnVector& turns                  ,
            ILlmDeltaSink& sink                           ,
            const WEB::CIHttpClientCancelQuery* cancel    ,
            SLlmResult& result                            )
{GUCEF_TRACE;

    result = SLlmResult();
    if ( !IsKnownVendor( settings.vendor ) )
    {
        result.error = "unknown vendor " + settings.vendor;
        return false;
    }
    const bool anthropic = "anthropic" == settings.vendor;

    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringMap headers;
    if ( anthropic )
        BuildAnthropicRequest( settings, system, turns, body, headers );
    else
        BuildOpenAiRequest( settings, system, turns, body, headers );
    body.SetAttribute( "stream", CORE::CVariant( true ) );
    if ( "openai" == settings.vendor || "llamacpp" == settings.vendor )
    {
        CORE::CDataNode* streamOptions = body.AddChild( "stream_options", GUCEF_DATATYPE_OBJECT );
        streamOptions->SetAttribute( "include_usage", CORE::CVariant( true ) );
    }

    WEB::CHttpRequestData request;
    request.requestType = "POST";
    const CORE::CString url = settings.baseUrl + ( anthropic ? "/messages" : "/chat/completions" );
    if ( !request.SetUrl( url ) )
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
    request.content.CopyFrom( json.ByteSize() > 0 ? json.ByteSize() - 1 : 0, json.C_String() );
    request.contentRepresentation = "application/json";
    CORE::CString::StringMap::const_iterator h = headers.begin();
    while ( h != headers.end() )
    {
        request.otherHeaders[ (*h).first ] = (*h).second;
        ++h;
    }

    CAnswerStream events( anthropic, sink, result );
    WEB::CSseEventReader reader( &events );
    WEB::CHttpResponseData response;
    CORE::CTSharedPtr< CStreamBody, MT::CMutex > streamBody( GUCEF_NEW CStreamBody( response, reader ) );

    WEB::CHttpClientRequestOptions options;
    options.connectTimeoutInMs = StreamConnectTimeoutInMs;
    options.totalTimeoutInMs = settings.timeoutInMs;
    options.responseBodySink = streamBody;
    options.cancelQuery = cancel;

    WEB::CHTTPClient client;
    WEB::CHttpClientTransferInfo transferInfo;
    const bool executed = client.Execute( request, options, response, &transferInfo );

    if ( events.stopped )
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
    if ( !events.failure.IsNULLOrEmpty() )
    {
        result.error = events.failure;
        return false;
    }
    if ( reader.IsOverLimit() )
    {
        result.error = "an event of the answer stream is too large";
        return false;
    }
    if ( "refusal" == events.stopReason || !events.refusal.IsNULLOrEmpty() )
    {
        result.refused = true;
        result.error = "the model declined to answer";
        return false;
    }
    if ( !executed || ( !events.ended && events.stopReason.IsNULLOrEmpty() ) )
    {
        result.error = transferInfo.errorDescription.IsNULLOrEmpty() ? CORE::CString( "the answer broke off" ) : transferInfo.errorDescription;
        return false;
    }
    if ( result.answer.IsNULLOrEmpty() )
    {
        result.error = "the answer is empty (stop reason " + events.stopReason + ")";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Chat( const SLlmSettings& settings ,
      const CORE::CString& system  ,
      const TChatTurnVector& turns ,
      SLlmResult& result           )
{GUCEF_TRACE;

    result = SLlmResult();
    if ( "anthropic" == settings.vendor )
        return ChatAnthropic( settings, system, turns, result );
    if ( IsKnownVendor( settings.vendor ) )
        return ChatOpenAiStyle( settings, system, turns, result );
    result.error = "unknown vendor " + settings.vendor;
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
