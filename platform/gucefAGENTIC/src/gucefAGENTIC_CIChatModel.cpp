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

#include "gucefAGENTIC_CAnthropicChatModel.h"
#include "gucefAGENTIC_COpenAiChatModel.h"
#include "gucefAGENTIC_CIChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

CIChatDeltaSink::~CIChatDeltaSink()
{
}

/*-------------------------------------------------------------------------*/

CIChatModel::~CIChatModel()
{
}

/*-------------------------------------------------------------------------*/

bool
IsKnownChatVendor( const CORE::CString& vendor )
{GUCEF_TRACE;

    return "anthropic" == vendor || "openai" == vendor || "openai-compatible" == vendor || "llamacpp" == vendor;
}

/*-------------------------------------------------------------------------*/

CIChatModelPtr
CreateChatModel( const CChatModelSettings& settings )
{GUCEF_TRACE;

    CIChatModelPtr model;
    if ( "anthropic" == settings.vendor )
        model = CIChatModelPtr( GUCEF_NEW CAnthropicChatModel( settings ) );
    else
    if ( "openai" == settings.vendor )
        model = CIChatModelPtr( GUCEF_NEW COpenAiChatModel( settings ) );
    else
    if ( "openai-compatible" == settings.vendor )
        model = CIChatModelPtr( GUCEF_NEW COpenAiCompatibleChatModel( settings ) );
    else
    if ( "llamacpp" == settings.vendor )
        model = CIChatModelPtr( GUCEF_NEW CLlamaCppChatModel( settings ) );
    return model;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
