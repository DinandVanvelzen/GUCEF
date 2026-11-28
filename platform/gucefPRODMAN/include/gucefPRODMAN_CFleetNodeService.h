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

#ifndef GUCEF_PRODMAN_CFLEETNODESERVICE_H
#define GUCEF_PRODMAN_CFLEETNODESERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVICEIMPL_H
#include "gucefCOMCORE_CRpcServiceImpl.h"
#define GUCEF_COMCORE_CRPCSERVICEIMPL_H
#endif /* GUCEF_COMCORE_CRPCSERVICEIMPL_H ? */

#ifndef GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#include "gucefCOMCORE_CTRpcMethodHandler.h"
#define GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#endif /* GUCEF_COMCORE_CTRPCMETHODHANDLER_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_COMCORE_CRPCENDPOINT_H
#endif /* GUCEF_COMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#include "gucefPRODMAN_CIFleetNodeHandler.h"
#define GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#endif /* GUCEF_PRODMAN_CIFLEETNODEHANDLER_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H
#include "gucefPRODMAN_CIFleetHubVerifier.h"
#define GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H
#endif /* GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The node side of the commands a hub pushes: the service gucef.patch.Node, hosted by the node on the session it opened
 *  to the hub (RPC is symmetric: the hub calls over that same session). Every call is answered at once with the
 *  decision of the handler; the work runs elsewhere and reports through CFleetNodeLink.
 *
 *  Register it on the node's endpoint before the endpoint starts (RegisterWith()), so that the HELLO offers the contract
 *  and the hub finds the node. By default every call of the session's peer is taken, since the transport authenticated
 *  the session; with a hub verifier every call of another principal is refused (PERMISSION_DENIED). Calls without an
 *  order id are refused (INVALID_ARGUMENT); an exception of the handler is answered INTERNAL.
 *
 *  Neither the handler nor the verifier is owned; both outlive the service.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeService : public COMCORE::CRpcServiceImpl
{
    public:

    typedef COMCORE::CTRpcMethodHandler< CFleetNodeService > THandler;

    explicit CFleetNodeService( CIFleetNodeHandler& handler, const CIFleetHubVerifier* hubVerifier = GUCEF_NULL );

    virtual ~CFleetNodeService() GUCEF_VIRTUAL_OVERRIDE;

    /** GUCEF_NULL: take every call of the session's peer */
    void SetHubVerifier( const CIFleetHubVerifier* hubVerifier );

    /**
     *  Registers this service as the Node service of the contract on the endpoint, before it starts. The handler of
     *  this service returns fast, so the protocol thread (the default) runs it.
     */
    bool RegisterWith( COMCORE::CRpcEndpoint& endpoint                                            ,
                       const COMCORE::CRpcContractPtr& contract                                   ,
                       COMCORE::TRpcExecutionMode mode = COMCORE::RPC_EXECUTION_CALLING_THREAD   );

    /** Diagnostics */
    UInt64 GetCallCount( void ) const;
    UInt64 GetRefusedCallCount( void ) const;      /**< refused before the handler: the verifier, a request without an order id */
    UInt64 GetHandlerFailureCount( void ) const;   /**< the handler threw */

    private:

    COMCORE::TRpcHandlerResult OnPrepare( COMCORE::CRpcServerCall& call );
    COMCORE::TRpcHandlerResult OnApply( COMCORE::CRpcServerCall& call );
    COMCORE::TRpcHandlerResult OnAbort( COMCORE::CRpcServerCall& call );
    COMCORE::TRpcHandlerResult OnGetStatus( COMCORE::CRpcServerCall& call );

    COMCORE::TRpcHandlerResult OnOrderCommand( COMCORE::CRpcServerCall& call, TFleetCommandType type );
    bool Refuse( COMCORE::CRpcServerCall& call );
    void CountCall( void );
    void CountRefusal( void );
    void CountHandlerFailure( void );

    CFleetNodeService( const CFleetNodeService& src );              /**< not implemented */
    CFleetNodeService& operator=( const CFleetNodeService& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    CIFleetNodeHandler& m_handler;
    const CIFleetHubVerifier* m_hubVerifier;
    UInt64 m_calls;
    UInt64 m_refusals;
    UInt64 m_handlerFailures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODESERVICE_H ? */
