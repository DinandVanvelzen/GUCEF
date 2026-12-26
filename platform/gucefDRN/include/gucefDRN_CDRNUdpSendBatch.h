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

#ifndef GUCEF_DRN_CDRNUDPSENDBATCH_H
#define GUCEF_DRN_CDRNUDPSENDBATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#include "gucefCOMCORE_CUdpDatagram.h"
#define GUCEF_COMCORE_CUDPDATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */

#ifndef GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#include "gucefCOMCORE_CUdpIPv4Datagram.h"
#define GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPIPV4DATAGRAM_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace COMCORE {
class CUDPSocket;
}

namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a udp channel or listener sends, through a socket for IPv4 and one for IPv6.
 *
 *  Between Begin() and End(), a pass, the datagrams are copied into a buffer and leave together, those of each family
 *  in one call of their socket: at the End() of the outermost pass at the latest, earlier when the buffer is full.
 *  Outside a pass a datagram leaves at once. Sending never opens a socket: what is for a closed one is dropped.
 *
 *  A datagram the socket does not take is lost, as one that the network drops: it is counted and not sent again.
 *  Those behind it get their own attempt. One which is refused as larger than the path allows is also remembered
 *  until ClearRefused().
 *
 *  Used by one thread at a time, as its channel or listener. Nothing allocates once Prepare() was called.
 */
class GUCEF_DRN_EXPORT_CPP CDRNUdpSendBatch
{
    public:

    static const UInt32 MaxDatagrams = 64;            /**< per family */
    static const UInt32 BufferSize = 64 * 1024;       /**< holds the largest datagram */
    static const UInt32 MaxRefusals = 8;              /**< more in one flush are counted only */
    static const UInt32 SocketSendBufferSize = 256 * 1024;  /**< asked of the system: more than a full batch */

    /** What became of a datagram given to Send() */
    enum ESendResult
    {
        SendResultSent     = 0,     /**< taken by the socket, or waiting for the end of the pass */
        SendResultDropped  = 1,     /**< not sent */
        SendResultFailed   = 2      /**< not sent, and an observer of the error was told: nothing of the sender is to be touched */
    };
    typedef enum ESendResult TSendResult;

    CDRNUdpSendBatch( void );

    ~CDRNUdpSendBatch();

    /** Allocates the buffer */
    bool Prepare( void );

    /**
     *  A pass begins, passes nest. The sockets are those of the whole pass, either can be NULL. What waits from an
     *  outer pass leaves first
     *  @return false if this object was destroyed meanwhile, by an observer of a socket error
     */
    bool Begin( COMCORE::CUDPSocket* ipv4Socket, COMCORE::CUDPSocket* ipv6Socket );

    /**
     *  A pass ends, the datagrams of the outermost one leave
     *  @return false if this object was destroyed meanwhile
     */
    bool End( void );

    /** Sends what waits, the passes stay open. @return false if this object was destroyed meanwhile */
    bool Flush( void );

    /** Ends every pass and drops what waits, also while it is being sent. For a socket that is closed or re-used */
    void Reset( void );

    TSendResult Send( COMCORE::CUDPSocket& socket                ,
                      const COMCORE::CIPv4Address& destination   ,
                      const void* data                           ,
                      UInt32 size                                );

    TSendResult Send( COMCORE::CUDPSocket& socket                ,
                      const COMCORE::CIPAddress& destination     ,
                      const void* data                           ,
                      UInt32 size                                );

    /** For the error event of a socket: counts it if it is of a datagram that Send() is sending at once */
    void OnSocketError( void );

    bool IsCollecting( void ) const;

    /** Datagrams that were not sent */
    UInt32 GetFailedCount( void ) const;

    /** Calls of a socket that sent what waited in passes */
    UInt32 GetSendCallCount( void ) const;

    UInt32 GetRefusedCount( void ) const;

    const COMCORE::CIPAddress& GetRefusedDestination( UInt32 index ) const;

    UInt32 GetRefusedSize( UInt32 index ) const;

    void ClearRefused( void );

    COMCORE::CDestructionWatch::CWatchedObject& GetWatchedObject( void );

    private:

    CDRNUdpSendBatch( const CDRNUdpSendBatch& src );
    CDRNUdpSendBatch& operator=( const CDRNUdpSendBatch& src );

    template < class TAddress, class TDatagram >
    TSendResult Take( COMCORE::CUDPSocket& socket   ,
                      const TAddress& destination   ,
                      const void* data              ,
                      UInt32 size                   ,
                      TDatagram* waiting            ,
                      UInt32& waitingCount          );

    template < class TDatagram >
    TSendResult SendRun( COMCORE::CUDPSocket& socket, const TDatagram* datagrams, UInt32 count );

    CORE::CDynamicBuffer m_data;
    COMCORE::CUdpIPv4Datagram m_datagrams4[ MaxDatagrams ];
    COMCORE::CUdpDatagram m_datagrams6[ MaxDatagrams ];
    COMCORE::CUDPSocket* m_socket4;     /**< of the pass */
    COMCORE::CUDPSocket* m_socket6;     /**< of the pass */
    UInt32 m_count4;
    UInt32 m_count6;
    UInt32 m_used;
    UInt32 m_depth;
    UInt32 m_generation;                /**< counts the calls of Reset() */
    bool m_flushing;
    bool m_isSendingAtOnce;
    UInt32 m_failed;
    UInt32 m_sendCalls;
    COMCORE::CIPAddress m_refusedDestinations[ MaxRefusals ];
    UInt32 m_refusedSizes[ MaxRefusals ];
    UInt32 m_refusedCount;
    COMCORE::CDestructionWatch::CWatchedObject m_watchedObject;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNUDPSENDBATCH_H ? */
