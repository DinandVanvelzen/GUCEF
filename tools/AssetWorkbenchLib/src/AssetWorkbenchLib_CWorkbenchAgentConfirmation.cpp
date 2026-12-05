/*
 *  AssetWorkbenchLib: the decisions of the person about the writes of the asset tools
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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#include "gucefASSETSTORE_CAssetToolCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentConfirmation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

bool
HasApplyArgument( const CORE::CDataNode& schema )
{
    const CORE::CDataNode* properties = schema.FindChild( "properties" );
    return GUCEF_NULL != properties && ( GUCEF_NULL != properties->FindChild( "apply" ) || GUCEF_NULL != properties->GetAttribute( "apply" ) );
}

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmation::SRequest::SRequest( void )
    : kind( KIND_HOLD )
    , context()
    , tool()
    , what()
    , arguments()
    , startedMs( 0 )
    , deferred( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmation::CWorkbenchAgentConfirmation( void )
    : ASSETSTORE::CIAssetToolConfirmation()
    , m_lock()
    , m_holdReason()
    , m_requests()
    , m_decisions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmation::~CWorkbenchAgentConfirmation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmation::IsWriteCall( const CORE::CString& toolName, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    const bool session = GUCEF_NULL != CWorkbenchToolCatalogue::Find( toolName );
    if ( session ? !CWorkbenchToolCatalogue::IsWriteTool( toolName ) : !ASSETSTORE::CAssetToolCatalogue::IsWriteTool( toolName ) )
        return false;
    const CORE::CDataNode schema = session ? CWorkbenchToolCatalogue::BuildInputSchema( toolName ) :
                                             ASSETSTORE::CAssetToolCatalogue::BuildInputSchema( toolName, GUCEF_NULL );
    return !HasApplyArgument( schema ) || arguments.GetAttributeValueOrChildValueByName( "apply" ).AsBool( false, true );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmation::TakeDecision( const COM::CMcpRequestContext& context, EKind kind, EVerdict& verdict, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_decisions.size(); ++i )
    {
        if ( m_decisions[ i ].kind != kind || m_decisions[ i ].context.GetPointerAlways() != &context )
            continue;
        verdict = m_decisions[ i ].verdict;
        code = m_decisions[ i ].code;
        reason = m_decisions[ i ].reason;
        m_decisions.erase( m_decisions.begin() + i );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmation::Add( const COM::CMcpRequestContext& context, EKind kind, const CORE::CString& toolName, const CORE::CString& what )
{GUCEF_TRACE;

    SRequest request;
    request.kind = kind;
    request.context = context.GetSharedPtr();
    request.tool = toolName;
    request.what = what;
    request.startedMs = CWorkbenchToolRuntime::NowMs();
    m_requests.push_back( request );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmation::EVerdict
CWorkbenchAgentConfirmation::Admit( const COM::CMcpRequestContext& context, const CORE::CString& toolName, const CORE::CDataNode& arguments,
                                    CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    // the session tools of the inbox have their turn rules there; the publication runs on the pool as the asset tools do
    if ( GUCEF_NULL != CWorkbenchToolCatalogue::Find( toolName ) && "revision_publish" != toolName && "changes_rebase" != toolName )
        return VERDICT_ALLOW;
    {
        MT::CScopeMutex lock( m_lock );
        // bounded: the main thread takes them every frame
        if ( m_started.size() < 64 )
            m_started.push_back( TStartedCall( context.GetSharedPtr(), toolName ) );
        EVerdict verdict = VERDICT_ALLOW;
        if ( TakeDecision( context, KIND_HOLD, verdict, code, reason ) )
            return verdict;
        if ( m_holdReason.IsNULLOrEmpty() )
            return VERDICT_ALLOW;
    }
    if ( !IsWriteCall( toolName, arguments ) )
        return VERDICT_ALLOW;
    MT::CScopeMutex lock( m_lock );
    if ( m_holdReason.IsNULLOrEmpty() )
        return VERDICT_ALLOW;
    Add( context, KIND_HOLD, toolName, m_holdReason );
    return VERDICT_LATER;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmation::EVerdict
CWorkbenchAgentConfirmation::Confirm( const COM::CMcpRequestContext& context, const CORE::CString& toolName, const CORE::CString& what,
                                      CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    EVerdict verdict = VERDICT_REFUSE;
    if ( TakeDecision( context, KIND_CONFIRM, verdict, code, reason ) )
        return verdict;
    Add( context, KIND_CONFIRM, toolName, what );
    return VERDICT_LATER;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmation::Defer( const COM::CMcpRequestContextPtr& context, const CORE::CString& toolName, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_requests.size(); ++i )
    {
        SRequest& request = m_requests[ i ];
        if ( request.deferred || request.context.GetPointerAlways() != context.GetPointerAlways() )
            continue;
        request.arguments = arguments;
        request.tool = toolName;
        request.deferred = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmation::SetHoldReason( const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_holdReason = reason;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmation::TakeDeferred( SRequest& request )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_requests.size(); ++i )
    {
        if ( !m_requests[ i ].deferred )
            continue;
        request = m_requests[ i ];
        m_requests.erase( m_requests.begin() + i );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmation::TakeStarted( COM::CMcpRequestContextPtr& context, CORE::CString& tool )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_started.empty() )
        return false;
    context = m_started.front().first;
    tool = m_started.front().second;
    m_started.erase( m_started.begin() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmation::Decide( const SRequest& request, EVerdict verdict, const CORE::CString& code, const CORE::CString& reason )
{GUCEF_TRACE;

    SDecision decision;
    decision.kind = request.kind;
    decision.context = request.context;
    decision.verdict = verdict;
    decision.code = code;
    decision.reason = reason;
    MT::CScopeMutex lock( m_lock );
    m_decisions.push_back( decision );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmation::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_requests.clear();
    m_decisions.clear();
    m_started.clear();
    m_holdReason.Clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
