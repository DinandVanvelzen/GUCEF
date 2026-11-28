/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVERCALL_H
#include "gucefCOMCORE_CRpcServerCall.h"
#define GUCEF_COMCORE_CRPCSERVERCALL_H
#endif /* GUCEF_COMCORE_CRPCSERVERCALL_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#include "gucefPRODMAN_CFleetNodeService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetNodeService::CFleetNodeService( CIFleetNodeHandler& handler, const CIFleetHubVerifier* hubVerifier )
    : COMCORE::CRpcServiceImpl()
    , m_lock()
    , m_handler( handler )
    , m_hubVerifier( hubVerifier )
    , m_calls( 0 )
    , m_refusals( 0 )
    , m_handlerFailures( 0 )
{GUCEF_TRACE;

    BindMethod( "Prepare", GUCEF_NEW THandler( this, &CFleetNodeService::OnPrepare ) );
    BindMethod( "Apply", GUCEF_NEW THandler( this, &CFleetNodeService::OnApply ) );
    BindMethod( "Abort", GUCEF_NEW THandler( this, &CFleetNodeService::OnAbort ) );
    BindMethod( "GetStatus", GUCEF_NEW THandler( this, &CFleetNodeService::OnGetStatus ) );
}

/*-------------------------------------------------------------------------*/

CFleetNodeService::~CFleetNodeService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFleetNodeService::SetHubVerifier( const CIFleetHubVerifier* hubVerifier )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_hubVerifier = hubVerifier;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeService::RegisterWith( COMCORE::CRpcEndpoint& endpoint          ,
                                 const COMCORE::CRpcContractPtr& contract ,
                                 COMCORE::TRpcExecutionMode mode          )
{GUCEF_TRACE;

    if ( contract.IsNULL() )
        return false;
    return endpoint.RegisterService( contract, CFleetContract::NodeServiceName, this, mode );
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetNodeService::GetCallCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_calls;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetNodeService::GetRefusedCallCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_refusals;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetNodeService::GetHandlerFailureCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_handlerFailures;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeService::CountCall( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_calls;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeService::CountRefusal( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_refusals;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeService::CountHandlerFailure( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_handlerFailures;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeService::Refuse( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    CountCall();
    const CIFleetHubVerifier* verifier = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        verifier = m_hubVerifier;
    }
    if ( GUCEF_NULL == verifier )
        return false;

    bool expected = false;
    try
    {
        expected = verifier->IsExpectedHub( call.GetPrincipal() );
    }
    catch ( ... )
    {
        expected = false;
    }
    if ( expected )
        return false;

    CountRefusal();
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeService: Refused a call of " << call.GetPrincipal().subject <<
        ": not the hub this node takes commands from" );
    call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "not the hub this node takes commands from" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetNodeService::OnOrderCommand( COMCORE::CRpcServerCall& call, TFleetCommandType type )
{GUCEF_TRACE;

    if ( Refuse( call ) )
        return COMCORE::RPC_HANDLER_DONE;

    CFleetCommand command;
    if ( !CFleetContract::ReadOrderRequest( call.GetRequest(), type, CORE::CString::Empty, command ) )
    {
        CountRefusal();
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "a command needs an order id" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    CORE::CString reason;
    TFleetNodeDecision decision = FLEETDECISION_BUSY;
    try
    {
        if ( FLEETCOMMAND_APPLY == type )
            decision = m_handler.OnApply( command, reason );
        else
            decision = m_handler.OnPrepare( command, reason );
    }
    catch ( ... )
    {
        CountHandlerFailure();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeService: The handler failed on " << command.ToString() );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INTERNAL, "the node could not take the command" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteDecisionResponse( decision, reason, response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetNodeService::OnPrepare( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    return OnOrderCommand( call, FLEETCOMMAND_PREPARE );
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetNodeService::OnApply( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    return OnOrderCommand( call, FLEETCOMMAND_APPLY );
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetNodeService::OnAbort( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    if ( Refuse( call ) )
        return COMCORE::RPC_HANDLER_DONE;

    const CORE::CString orderId = CFleetContract::ReadAbortRequest( call.GetRequest() );
    if ( orderId.IsNULLOrEmpty() )
    {
        CountRefusal();
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "an abort needs an order id" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    CORE::CString reason;
    TFleetNodeDecision decision = FLEETDECISION_BUSY;
    try
    {
        decision = m_handler.OnAbort( orderId, reason );
    }
    catch ( ... )
    {
        CountHandlerFailure();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeService: The handler failed on the abort of order " << orderId );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INTERNAL, "the node could not take the abort" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteDecisionResponse( decision, reason, response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetNodeService::OnGetStatus( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    if ( Refuse( call ) )
        return COMCORE::RPC_HANDLER_DONE;

    TFleetNodeOrderStatusVector orders;
    TFleetNodeTargetVector targets;
    try
    {
        m_handler.GetStatus( orders, targets );
    }
    catch ( ... )
    {
        CountHandlerFailure();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeService: The handler failed to give its status" );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INTERNAL, "the node could not give its status" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteGetStatusResponse( orders, targets, response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
