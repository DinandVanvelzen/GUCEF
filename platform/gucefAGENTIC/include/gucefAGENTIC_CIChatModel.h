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

#ifndef GUCEF_AGENTIC_CICHATMODEL_H
#define GUCEF_AGENTIC_CICHATMODEL_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

#include "gucefAGENTIC_ChatTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/** Takes an answer while the model writes it */
class GUCEF_AGENTIC_EXPORT_CPP CIChatDeltaSink
{
    public:

    virtual ~CIChatDeltaSink();

    /** The next piece of the answer. False: stop, nothing more is wanted */
    virtual bool OnChatDelta( const CORE::CString& text ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  A language model that can be asked one thing at a time. The calls block for as long as the model takes: make them
 *  from a worker thread. They can be made from several threads at once.
 *  A call succeeds when the model gave text, asked for tools, or both.
 */
class GUCEF_AGENTIC_EXPORT_CPP CIChatModel
{
    public:

    virtual ~CIChatModel();

    /** @return false with the reason in result.error when there is no answer */
    virtual bool Chat( const CChatRequest& request, CChatModelResult& result ) = 0;

    /**
     *  Chat() with the text handed to the sink piece by piece as the model writes it (server-sent events).
     *  @param cancel  asked while the request runs; GUCEF_NULL: none
     *  @return false with the reason in result.error when there is no complete answer: also when the sink said stop or
     *          the request was cancelled. result.answer holds what arrived
     */
    virtual bool ChatStream( const CChatRequest& request                        ,
                             CIChatDeltaSink& sink                              ,
                             const WEB::CIHttpClientCancelQuery* cancel         ,
                             CChatModelResult& result                           ) = 0;
};
typedef CORE::CTSharedPtr< CIChatModel, MT::CMutex > CIChatModelPtr;

/*-------------------------------------------------------------------------*/

/** Whether CreateChatModel() knows the vendor */
GUCEF_AGENTIC_EXPORT_CPP bool IsKnownChatVendor( const CORE::CString& vendor );

/**
 *  The model that the settings name; a null pointer for an unknown vendor.
 *  Needs the JSON codec plugin and, for https, the TLS support of gucefWEB.
 */
GUCEF_AGENTIC_EXPORT_CPP CIChatModelPtr CreateChatModel( const CChatModelSettings& settings );

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CICHATMODEL_H ? */
