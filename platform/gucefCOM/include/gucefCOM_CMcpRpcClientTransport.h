/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CMCPRPCCLIENTTRANSPORT_H
#define GUCEF_COM_CMCPRPCCLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_GUCEFCOMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_CORE_GUCEFCOMCORE_CRPCENDPOINT_H
#endif /* GUCEF_CORE_GUCEFCOMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_CORE_GUCEFCOMCORE_CRPCCONTRACTREGISTRY_H
#include "gucefCOMCORE_CRpcContractRegistry.h"
#define GUCEF_CORE_GUCEFCOMCORE_CRPCCONTRACTREGISTRY_H
#endif /* GUCEF_CORE_GUCEFCOMCORE_CRPCCONTRACTREGISTRY_H ? */

#ifndef GUCEF_COM_CMCPRPCRELAY_H
#include "gucefCOM_CMcpRpcRelay.h"
#define GUCEF_COM_CMCPRPCRELAY_H
#endif /* GUCEF_COM_CMCPRPCRELAY_H ? */

#ifndef GUCEF_COM_CMCPLINECLIENTTRANSPORT_H
#include "gucefCOM_CMcpLineClientTransport.h"
#define GUCEF_COM_CMCPLINECLIENTTRANSPORT_H
#endif /* GUCEF_COM_CMCPLINECLIENTTRANSPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The client transport "rpc": MCP over a stream of gucef.mcp.Session/Exchange, to an RPC host at "rpc://host:port", or
 *  with TLS "rpcs://host:port" and caBundlePath as the only authorities trusted when given. The RPC endpoint runs on a
 *  pulse generator of the transport, which the calling thread drives.
 */
class GUCEF_COM_PUBLIC_CPP CMcpRpcClientTransport : public CMcpLineClientTransport
{
    public:

    CMcpRpcClientTransport( void );

    virtual ~CMcpRpcClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( const CMcpClientSettings& settings, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendMessageText( const CORE::CString& messageText ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    COMCORE::CRpcContractRegistry* m_contracts;
    COMCORE::CIRpcTransportPtr m_rpcTransport;
    COMCORE::CRpcEndpointPtr m_endpoint;
    CMcpRpcRelay* m_relay;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPRPCCLIENTTRANSPORT_H ? */
