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

#ifndef GUCEF_AGENTIC_CANTHROPICCHATMODEL_H
#define GUCEF_AGENTIC_CANTHROPICCHATMODEL_H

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

/**
 *  The Anthropic Messages API. An answer with tool calls keeps its content blocks (thinking included) in
 *  vendorContent: the API takes them back only unchanged.
 */
class GUCEF_AGENTIC_EXPORT_CPP CAnthropicChatModel : public CHttpChatModel
{
    public:

    CAnthropicChatModel( const CChatModelSettings& settings );
    virtual ~CAnthropicChatModel() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual const char* GetPath( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void BuildRequest( const CChatRequest& request, bool stream, CORE::CDataNode& body, CORE::CString::StringMap& headers ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ParseResponse( const CORE::CDataNode& response, CChatModelResult& result, CORE::CString& stopReason ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CChatStreamState* CreateStreamState( CIChatDeltaSink& sink, CChatModelResult& result ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsOutOfTokens( const CORE::CString& stopReason ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CANTHROPICCHATMODEL_H ? */
