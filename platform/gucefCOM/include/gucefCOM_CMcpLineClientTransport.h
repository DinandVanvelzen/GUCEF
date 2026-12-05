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

#ifndef GUCEF_COM_CMCPLINECLIENTTRANSPORT_H
#define GUCEF_COM_CMCPLINECLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#include "gucefCOM_CIMcpClientTransport.h"
#define GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#endif /* GUCEF_COM_CIMCPCLIENTTRANSPORT_H ? */

#ifndef GUCEF_COM_CMCPCLIENTSETTINGS_H
#include "gucefCOM_CMcpClientSettings.h"
#define GUCEF_COM_CMCPCLIENTSETTINGS_H
#endif /* GUCEF_COM_CMCPCLIENTSETTINGS_H ? */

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
 *  The client side of a transport that carries one JSON-RPC message at a time over a connection that stays: a child
 *  process, a TCP connection, an RPC stream. Requests are made one after another. The connection is made for the first
 *  request and again after it was lost; a request of a session of an earlier connection ends with SEND_SESSION_LOST.
 *  Derived classes make the connection and carry the bytes.
 */
class GUCEF_COM_PUBLIC_CPP CMcpLineClientTransport : public CIMcpClientTransport
{
    public:

    CMcpLineClientTransport( void );

    virtual ~CMcpLineClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Configure( const CMcpClientSettings& settings, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SendRequest( const SRequest& request, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** Whether the transport can work with the settings, with the reason when not */
    virtual bool CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const = 0;

    /** Makes the connection within the connect timeout of the settings */
    virtual bool Connect( const CMcpClientSettings& settings, SResponse& response ) = 0;

    virtual bool IsConnected( void ) = 0;

    /** Ends the connection; safe to call without one. A derived class also does this in its destructor */
    virtual void Disconnect( void ) = 0;

    /** The text to send for a request, which a transport with credentials of its own adds them to */
    virtual bool PrepareMessage( const SRequest& request, CORE::CString& messageText ) const;

    /** Sends one message; no line end is part of it */
    virtual bool SendMessageText( const CORE::CString& messageText ) = 0;

    /**
     *  Waits at most 'waitInMs' for data and appends what came to 'buffer', each message ended by a new line.
     *  @return false when the connection ended
     */
    virtual bool Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs ) = 0;

    private:

    CMcpLineClientTransport( const CMcpLineClientTransport& src );
    CMcpLineClientTransport& operator=( const CMcpLineClientTransport& src );

    /** The response among the complete lines of the buffer, which are consumed */
    bool TakeResponse( const CORE::CString& requestIdText, CORE::CString& messageText );

    MT::CMutex m_lock;
    CMcpClientSettings m_settings;
    bool m_configured;
    CORE::CDynamicBuffer m_buffer;
    UInt32 m_connectionNumber;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPLINECLIENTTRANSPORT_H ? */
