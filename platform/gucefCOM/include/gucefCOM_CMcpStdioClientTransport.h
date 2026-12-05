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

#ifndef GUCEF_COM_CMCPSTDIOCLIENTTRANSPORT_H
#define GUCEF_COM_CMCPSTDIOCLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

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
 *  The client transport "stdio": the server is a program the transport starts, which reads messages on its standard
 *  input and writes them on its standard output. The program and its arguments are command and commandArguments of the
 *  settings. Its standard error is that of this process. The program is ended when the transport goes.
 */
class GUCEF_COM_PUBLIC_CPP CMcpStdioClientTransport : public CMcpLineClientTransport
{
    public:

    CMcpStdioClientTransport( void );

    virtual ~CMcpStdioClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( const CMcpClientSettings& settings, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendMessageText( const CORE::CString& messageText ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CProcess* m_process;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPSTDIOCLIENTTRANSPORT_H ? */
