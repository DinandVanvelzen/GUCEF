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

#ifndef GUCEF_AGENTIC_CAGENTRUN_H
#define GUCEF_AGENTIC_CAGENTRUN_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  One request an agent is working on: what it may spend, and the way to end it early. Cancel() can be called from any
 *  thread while the agent runs.
 */
class GUCEF_AGENTIC_EXPORT_CPP CAgentRun : public WEB::CIHttpClientCancelQuery
{
    public:

    UInt32 maxModelCalls;               /**< default 6: how often the model is asked before the run gives up */
    UInt32 maxToolCalls;                /**< default 12: over the whole run */
    UInt32 maxTotalTokens;              /**< 0 (default): no limit. Once passed the model is not asked again */
    UInt32 maxDurationInMs;             /**< default 180000: once passed neither model nor tool is started again; 0: no limit */

    CAgentRun( void );
    virtual ~CAgentRun() GUCEF_VIRTUAL_OVERRIDE;

    /** Also ends the run when this says so; it has to outlive the run. GUCEF_NULL: none */
    void SetOuterCancelQuery( const WEB::CIHttpClientCancelQuery* query );

    void Cancel( void );

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAgentRun( const CAgentRun& src );
    CAgentRun& operator=( const CAgentRun& src );

    mutable MT::CMutex m_lock;
    const WEB::CIHttpClientCancelQuery* m_outer;
    bool m_cancelled;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CAGENTRUN_H ? */
