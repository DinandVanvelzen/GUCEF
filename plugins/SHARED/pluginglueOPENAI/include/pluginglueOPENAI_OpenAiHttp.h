/*
 *  pluginglueOPENAI: Speech recognition and synthesis backends for the OpenAI audio API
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

#ifndef GUCEF_PLUGINGLUE_OPENAI_OPENAIHTTP_H
#define GUCEF_PLUGINGLUE_OPENAI_OPENAIHTTP_H

// shared by the backends of this library, not part of its interface

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_SPEECH_SPEECHTYPES_H
#include "gucefSPEECH_SpeechTypes.h"
#define GUCEF_SPEECH_SPEECHTYPES_H
#endif /* GUCEF_SPEECH_SPEECHTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OPENAIGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Lets a speech cancel token end an HTTP request */
class CSpeechHttpCancel : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CSpeechHttpCancel( const SPEECH::TSpeechCancelTokenPtr& token ) : m_token( token ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return SPEECH::IsSpeechCancelled( m_token ); }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Checks and completes the settings of an engine: the base URL without its last slash, the key from its variable */
bool PrepareEngineSettings( const SPEECH::CSpeechEngineSettings& settings, SPEECH::CSpeechEngineSettings& prepared, CORE::CString& error );

/** The URL, the key and the timeouts of a request to the engine. False when the URL is not valid */
bool PrepareEngineRequest( const SPEECH::CSpeechEngineSettings& settings ,
                           const CORE::CString& method                   ,
                           const CORE::CString& url                      ,
                           WEB::CHttpRequestData& request                ,
                           WEB::CHttpClientRequestOptions& options       );

/**
 *  What a request that did not succeed comes to.
 *  @param body  the body of an answer that is not a success, for the text of the error
 */
SPEECH::ESpeechError DescribeHttpFailure( const WEB::CHttpResponseData& response          ,
                                          const WEB::CHttpClientTransferInfo& transferInfo ,
                                          const CORE::CDynamicBuffer& body                 ,
                                          CORE::CString& error                             );

bool IsSuccessStatus( int statusCode );

/** The bytes of a buffer as text, at most 'maxBytes' */
CORE::CString BufferText( const CORE::CDynamicBuffer& buffer, UInt32 maxBytes );

bool ParseJson( const CORE::CDynamicBuffer& text, CORE::CDataNode& root );

bool WriteJson( const CORE::CDataNode& root, CORE::CDynamicBuffer& text );

/** GET of a JSON document of the engine. Blocks */
bool GetEngineJson( const SPEECH::CSpeechEngineSettings& settings ,
                    const CORE::CString& url                      ,
                    CORE::CDataNode& answer                       ,
                    CORE::CString& error                          );

/** GET {baseUrl}/models as an engine status */
bool ProbeModels( const SPEECH::CSpeechEngineSettings& settings, SPEECH::CSpeechEngineStatus& status );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OPENAIGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OPENAI_OPENAIHTTP_H ? */
