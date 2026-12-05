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

#ifndef GUCEF_AGENTIC_CHTTPCHATMODEL_H
#define GUCEF_AGENTIC_CHTTPCHATMODEL_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#include "gucefAGENTIC_CIChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  Follows the events of one streamed answer. A vendor implements OnEvent() and Complete()
 */
class GUCEF_AGENTIC_EXPORT_CPP CChatStreamState
{
    public:

    CChatStreamState( CIChatDeltaSink& sink, CChatModelResult& result );
    virtual ~CChatStreamState();

    /** One event of the stream. False: stop reading */
    virtual bool OnEvent( const CORE::CDataNode& event ) = 0;

    /** The stream is over: moves the tool calls into the result */
    virtual void Complete( void ) = 0;

    bool ended;                         /**< the stream said it is complete */
    bool stopped;                       /**< the sink wants no more */
    CORE::CString stopReason;
    CORE::CString failure;
    CORE::CString refusal;

    protected:

    bool Deliver( const CORE::CString& piece );
    void TakeUsage( const CORE::CDataNode* usage, const char* input, const char* output );

    CIChatDeltaSink& m_sink;
    CChatModelResult& m_result;

    private:

    CChatStreamState( const CChatStreamState& src );
    CChatStreamState& operator=( const CChatStreamState& src );
};

/*-------------------------------------------------------------------------*/

/** A model behind an HTTP API that takes JSON and answers with JSON or with server-sent events */
class GUCEF_AGENTIC_EXPORT_CPP CHttpChatModel : public CIChatModel
{
    public:

    CHttpChatModel( const CChatModelSettings& settings );
    virtual ~CHttpChatModel() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Chat( const CChatRequest& request, CChatModelResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ChatStream( const CChatRequest& request                        ,
                             CIChatDeltaSink& sink                              ,
                             const WEB::CIHttpClientCancelQuery* cancel         ,
                             CChatModelResult& result                           ) GUCEF_VIRTUAL_OVERRIDE;

    const CChatModelSettings& GetSettings( void ) const;

    protected:

    /** The part of the URL after the base URL */
    virtual const char* GetPath( void ) const = 0;

    virtual void BuildRequest( const CChatRequest& request        ,
                               bool stream                        ,
                               CORE::CDataNode& body              ,
                               CORE::CString::StringMap& headers  ) const = 0;

    /** Fills in the result from a response that is not streamed; false with result.error */
    virtual bool ParseResponse( const CORE::CDataNode& response, CChatModelResult& result, CORE::CString& stopReason ) const = 0;

    virtual CChatStreamState* CreateStreamState( CIChatDeltaSink& sink, CChatModelResult& result ) const = 0;

    /** Whether the stop reason says the model ran out of tokens, so a tool call may be cut off */
    virtual bool IsOutOfTokens( const CORE::CString& stopReason ) const = 0;

    private:

    /** The checks both ways of asking share, once the whole answer is in */
    bool CheckAnswer( const CORE::CString& stopReason, CChatModelResult& result ) const;

    CChatModelSettings m_settings;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CHTTPCHATMODEL_H ? */
