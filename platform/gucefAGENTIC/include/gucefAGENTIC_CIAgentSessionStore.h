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

#ifndef GUCEF_AGENTIC_CIAGENTSESSIONSTORE_H
#define GUCEF_AGENTIC_CIAGENTSESSIONSTORE_H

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

#include "gucefAGENTIC_ChatTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  Keeps conversations, so they outlive the process. A session is the text of a conversation: what the user said and
 *  what the agent answered. Tool calls and what a vendor attaches to an answer are not kept.
 *
 *  Safe to use from several threads.
 */
class GUCEF_AGENTIC_EXPORT_CPP CIAgentSessionStore
{
    public:

    virtual ~CIAgentSessionStore();

    /** The messages of a session; none for a session nothing is kept of. False when what is kept cannot be read */
    virtual bool Load( const CORE::CString& sessionKey, TChatMessageVector& messages ) = 0;

    /** Replaces what is kept of a session; without messages nothing of it is kept */
    virtual bool Save( const CORE::CString& sessionKey, const TChatMessageVector& messages ) = 0;

    /**
     *  The keys of the sessions something is kept of, so that an application can find and remove what belongs to one
     *  person. False when the store cannot list them (the default) or what is kept cannot be read
     */
    virtual bool ListKeys( CORE::CString::StringVector& sessionKeys );
};
typedef CORE::CTSharedPtr< CIAgentSessionStore, MT::CMutex > CIAgentSessionStorePtr;

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CIAGENTSESSIONSTORE_H ? */
