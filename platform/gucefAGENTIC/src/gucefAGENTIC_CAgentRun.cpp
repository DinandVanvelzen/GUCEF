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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefAGENTIC_CAgentRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

CAgentRun::CAgentRun( void )
    : WEB::CIHttpClientCancelQuery()
    , maxModelCalls( 6 )
    , maxToolCalls( 12 )
    , maxTotalTokens( 0 )
    , maxDurationInMs( 180000 )
    , m_lock()
    , m_outer( GUCEF_NULL )
    , m_cancelled( false )
{
}

/*-------------------------------------------------------------------------*/

CAgentRun::~CAgentRun()
{
}

/*-------------------------------------------------------------------------*/

void
CAgentRun::SetOuterCancelQuery( const WEB::CIHttpClientCancelQuery* query )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_outer = query;
}

/*-------------------------------------------------------------------------*/

void
CAgentRun::Cancel( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancelled = true;
}

/*-------------------------------------------------------------------------*/

bool
CAgentRun::IsCancelRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancelled || ( GUCEF_NULL != m_outer && m_outer->IsCancelRequested() );
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
