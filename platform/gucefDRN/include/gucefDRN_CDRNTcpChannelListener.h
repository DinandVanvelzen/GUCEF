/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNTCPCHANNELLISTENER_H
#define GUCEF_DRN_CDRNTCPCHANNELLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNCHANNELLISTENER_H
#include "gucefDRN_CIDRNChannelListener.h"
#define GUCEF_DRN_CIDRNCHANNELLISTENER_H
#endif /* GUCEF_DRN_CIDRNCHANNELLISTENER_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#include "CTCPServerConnection.h"
#define GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#endif /* GUCEF_COMCORE_CTCPSERVERCONNECTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace COMCORE {
class CTCPServerSocket;
class CIPAddress;
}

namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Accepts "tcp" channels. Endpoint parameter "maxConnections" (default 256) limits the number of connections.
 *  The host of the endpoint is not a bind address: the listener accepts on every interface, for IPv4 and IPv6,
 *  unless the endpoint parameter "bindAddress" names an IPv4 or IPv6 address to accept on alone, of its family only
 *  ("127.0.0.1" or "::1" for loopback clients). Each family has its own socket, on the same port, and
 *  "maxConnections" is the limit of both together. The parameter "ipv6=false" leaves the IPv6 one out; where it
 *  cannot be had the listener works for IPv4 and says so.
 *  Port 0 lets the system choose a free port; GetListenEndpoint() then carries the port that was bound.
 *  A socket which is lost is told as ListenerErrorEvent and opened again after a pause; IsListening() is true while
 *  one works.
 *  The listener must outlive the channels it accepted to keep them connected.
 */
class GUCEF_DRN_EXPORT_CPP CDRNTcpChannelListener : public CIDRNChannelListener
{
    public:

    CDRNTcpChannelListener( void );

    virtual ~CDRNTcpChannelListener();

    virtual bool Listen( const CDRNEndpoint& local ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void StopListening( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsListening( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CDRNEndpoint GetListenEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    /** Connections which were dropped because their source is not of the family of their socket */
    UInt32 GetForeignFamilyCount( void ) const;

    private:

    typedef GUCEF::vector< COMCORE::CTCPServerConnection* > TConnectionVector;

    /** Counts the connection if the limit of the listener allows one more */
    bool TakeConnectionSlot( COMCORE::CTCPServerConnection* connection );

    CDRNTcpChannelListener( const CDRNTcpChannelListener& src );
    CDRNTcpChannelListener& operator=( const CDRNTcpChannelListener& src );

    COMCORE::CTCPServerSocket* CreateServerSocket( void );

    bool OpenSockets( const CDRNEndpoint& local, const CORE::CString& bindAddress, UInt16 port );

    /** @return false if the socket does not listen, it makes no later attempts then */
    bool OpenSocket( COMCORE::CTCPServerSocket*& serverSocket, const COMCORE::CIPAddress& address );

    COMCORE::CTCPServerSocket* m_serverSocket;      /**< IPv4 */
    COMCORE::CTCPServerSocket* m_serverSocket6;     /**< IPv6 */
    UInt32 m_maxConnections;
    COMCORE::CDestructionWatch::CWatchedObject m_watchedObject;
    UInt32 m_foreignFamily;
    TConnectionVector m_connections;                /**< accepted, to hold one limit across two sockets */
    CORE::PulseGeneratorPtr m_pulseGenerator;
    CDRNEndpoint m_listenEndpoint;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNTCPCHANNELLISTENER_H ? */
