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

#ifndef GUCEF_AGENTIC_COPENAICHATMODEL_H
#define GUCEF_AGENTIC_COPENAICHATMODEL_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#include "gucefAGENTIC_CHttpChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/** A chat completions API in the style of OpenAI: Google Gemini, xAI Grok and others */
class GUCEF_AGENTIC_EXPORT_CPP COpenAiCompatibleChatModel : public CHttpChatModel
{
    public:

    COpenAiCompatibleChatModel( const CChatModelSettings& settings );
    virtual ~COpenAiCompatibleChatModel() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual const char* GetPath( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void BuildRequest( const CChatRequest& request, bool stream, CORE::CDataNode& body, CORE::CString::StringMap& headers ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ParseResponse( const CORE::CDataNode& response, CChatModelResult& result, CORE::CString& stopReason ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CChatStreamState* CreateStreamState( CIChatDeltaSink& sink, CChatModelResult& result ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsOutOfTokens( const CORE::CString& stopReason ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the limit on the length of the answer */
    virtual const char* GetMaxTokensName( void ) const;

    /** What a vendor adds to the body of a request */
    virtual void AddVendorMembers( bool stream, CORE::CDataNode& body ) const;
};

/*-------------------------------------------------------------------------*/

/** The OpenAI API */
class GUCEF_AGENTIC_EXPORT_CPP COpenAiChatModel : public COpenAiCompatibleChatModel
{
    public:

    COpenAiChatModel( const CChatModelSettings& settings );
    virtual ~COpenAiChatModel() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual const char* GetMaxTokensName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddVendorMembers( bool stream, CORE::CDataNode& body ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** llama.cpp llama-server */
class GUCEF_AGENTIC_EXPORT_CPP CLlamaCppChatModel : public COpenAiCompatibleChatModel
{
    public:

    CLlamaCppChatModel( const CChatModelSettings& settings );
    virtual ~CLlamaCppChatModel() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void AddVendorMembers( bool stream, CORE::CDataNode& body ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_COPENAICHATMODEL_H ? */
