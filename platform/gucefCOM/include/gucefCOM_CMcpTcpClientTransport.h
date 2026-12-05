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

#ifndef GUCEF_COM_CMCPTCPCLIENTTRANSPORT_H
#define GUCEF_COM_CMCPTCPCLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_GUCEFCOMCORE_CTLSCLIENTCONNECTION_H
#include "gucefCOMCORE_CTlsClientConnection.h"
#define GUCEF_CORE_GUCEFCOMCORE_CTLSCLIENTCONNECTION_H
#endif /* GUCEF_CORE_GUCEFCOMCORE_CTLSCLIENTCONNECTION_H ? */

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
 *  The client transport "tcp": the line framing of stdio over TCP to the url "tcp://host:port", or over TLS for
 *  "tls://host:port" with caBundlePath as the only authorities trusted when given. Plain TCP goes to a loopback host only
 *  unless allowPlainHttp says otherwise. A bearer token travels in _meta of each request, as the server transport asks.
 *  The connection runs on a pulse generator of the transport, which the calling thread drives.
 */
class GUCEF_COM_PUBLIC_CPP CMcpTcpClientTransport : public CMcpLineClientTransport
{
    public:

    CMcpTcpClientTransport( void );

    virtual ~CMcpTcpClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "tcp://host:port" or "tls://host:port" as "host:port" and whether TLS is asked for */
    static bool SplitUrl( const CORE::CString& url, CORE::CString& hostAndPort, bool& useTls );

    protected:

    virtual bool CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( const CMcpClientSettings& settings, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool PrepareMessage( const SRequest& request, CORE::CString& messageText ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendMessageText( const CORE::CString& messageText ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CConnection;

    CConnection* m_connection;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPTCPCLIENTTRANSPORT_H ? */
