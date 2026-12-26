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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#include "gucefDRN_CDRNUdpSendBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNUdpSendBatch::CDRNUdpSendBatch( void )
    : m_data()
    , m_socket4( GUCEF_NULL )
    , m_socket6( GUCEF_NULL )
    , m_count4( 0 )
    , m_count6( 0 )
    , m_used( 0 )
    , m_depth( 0 )
    , m_generation( 0 )
    , m_flushing( false )
    , m_isSendingAtOnce( false )
    , m_failed( 0 )
    , m_sendCalls( 0 )
    , m_refusedCount( 0 )
    , m_watchedObject()
{GUCEF_TRACE;

    memset( m_refusedSizes, 0, sizeof( m_refusedSizes ) );
}

/*-------------------------------------------------------------------------*/

CDRNUdpSendBatch::~CDRNUdpSendBatch()
{GUCEF_TRACE;

    m_watchedObject.SignalDestruction();
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpSendBatch::Prepare( void )
{GUCEF_TRACE;

    return m_data.GetBufferSize() >= BufferSize || m_data.SetBufferSize( BufferSize, false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpSendBatch::Begin( COMCORE::CUDPSocket* ipv4Socket, COMCORE::CUDPSocket* ipv6Socket )
{GUCEF_TRACE;

    if ( 0 != m_depth && !Flush() )
        return false;
    m_socket4 = ipv4Socket;
    m_socket6 = ipv6Socket;
    ++m_depth;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpSendBatch::End( void )
{GUCEF_TRACE;

    if ( 0 == m_depth || 0 != --m_depth )
        return true;
    return Flush();
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpSendBatch::Reset( void )
{GUCEF_TRACE;

    ++m_generation;
    m_count4 = 0;
    m_count6 = 0;
    m_used = 0;
    m_depth = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpSendBatch::IsCollecting( void ) const
{GUCEF_TRACE;

    // an observer of a socket error can send while the datagrams leave, which must not touch them
    return 0 != m_depth && !m_flushing;
}

/*-------------------------------------------------------------------------*/

CDRNUdpSendBatch::TSendResult
CDRNUdpSendBatch::Send( COMCORE::CUDPSocket& socket              ,
                        const COMCORE::CIPv4Address& destination ,
                        const void* data                         ,
                        UInt32 size                              )
{GUCEF_TRACE;

    return Take( socket, destination, data, size, m_datagrams4, m_count4 );
}

/*-------------------------------------------------------------------------*/

CDRNUdpSendBatch::TSendResult
CDRNUdpSendBatch::Send( COMCORE::CUDPSocket& socket            ,
                        const COMCORE::CIPAddress& destination ,
                        const void* data                       ,
                        UInt32 size                            )
{GUCEF_TRACE;

    return Take( socket, destination, data, size, m_datagrams6, m_count6 );
}

/*-------------------------------------------------------------------------*/

template < class TAddress, class TDatagram >
CDRNUdpSendBatch::TSendResult
CDRNUdpSendBatch::Take( COMCORE::CUDPSocket& socket   ,
                        const TAddress& destination   ,
                        const void* data              ,
                        UInt32 size                   ,
                        TDatagram* waiting            ,
                        UInt32& waitingCount          )
{GUCEF_TRACE;

    // the socket would open itself to send
    if ( size > 0xFFFF || !socket.IsActive() )
    {
        ++m_failed;
        return SendResultDropped;
    }

    if ( IsCollecting() && size <= m_data.GetBufferSize() )
    {
        if ( waitingCount >= MaxDatagrams || m_used + size > m_data.GetBufferSize() )
        {
            if ( !Flush() )
                return SendResultFailed;
            if ( 0 == m_depth || !socket.IsActive() )
            {
                ++m_failed;
                return SendResultDropped;
            }
        }
        UInt8* copy = static_cast< UInt8* >( m_data.GetBufferPtr() ) + m_used;
        memcpy( copy, data, size );
        waiting[ waitingCount ].Set( destination, copy, (UInt16) size );
        m_used += size;
        ++waitingCount;
        return SendResultSent;
    }

    // a datagram that may be refused as too large goes by the call that says so
    if ( socket.GetDontFragment() )
    {
        TDatagram datagram( destination, data, (UInt16) size );
        return SendRun( socket, &datagram, 1 );
    }

    m_isSendingAtOnce = true;
    if ( static_cast< const COMCORE::CUDPSocket& >( socket ).SendPacketTo( destination, data, (UInt16) size ) >= 0 )
    {
        m_isSendingAtOnce = false;
        return SendResultSent;
    }
    return SendResultFailed;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpSendBatch::OnSocketError( void )
{GUCEF_TRACE;

    if ( m_isSendingAtOnce )
    {
        m_isSendingAtOnce = false;
        ++m_failed;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpSendBatch::Flush( void )
{GUCEF_TRACE;

    if ( m_flushing || ( 0 == m_count4 && 0 == m_count6 ) )
        return true;

    m_flushing = true;
    COMCORE::CDestructionWatch watch( m_watchedObject );
    if ( 0 != m_count4 && GUCEF_NULL != m_socket4 )
    {
        SendRun( *m_socket4, m_datagrams4, m_count4 );
        if ( watch.IsDestroyed() )
            return false;
    }
    // none are left after a Reset() from within the first call
    if ( 0 != m_count6 && GUCEF_NULL != m_socket6 )
    {
        SendRun( *m_socket6, m_datagrams6, m_count6 );
        if ( watch.IsDestroyed() )
            return false;
    }
    m_count4 = 0;
    m_count6 = 0;
    m_used = 0;
    m_flushing = false;
    return true;
}

/*-------------------------------------------------------------------------*/

static UInt32
SendThrough( const COMCORE::CUDPSocket& socket, const COMCORE::CUdpIPv4Datagram* datagrams, UInt32 count, COMCORE::CUDPSocket::TSendStatus& status )
{GUCEF_TRACE;

    return socket.SendIPv4Packets( datagrams, count, status );
}

/*-------------------------------------------------------------------------*/

static UInt32
SendThrough( const COMCORE::CUDPSocket& socket, const COMCORE::CUdpDatagram* datagrams, UInt32 count, COMCORE::CUDPSocket::TSendStatus& status )
{GUCEF_TRACE;

    return socket.SendPackets( datagrams, count, status );
}

/*-------------------------------------------------------------------------*/

template < class TDatagram >
CDRNUdpSendBatch::TSendResult
CDRNUdpSendBatch::SendRun( COMCORE::CUDPSocket& socket, const TDatagram* datagrams, UInt32 count )
{GUCEF_TRACE;

    COMCORE::CDestructionWatch watch( m_watchedObject );
    const UInt32 generation = m_generation;
    TSendResult result = SendResultSent;
    UInt32 done = 0;
    while ( done < count )
    {
        // an observer of the call before can have closed the socket
        if ( generation != m_generation || !socket.IsActive() )
        {
            m_failed += count - done;
            return SendResultDropped;
        }

        COMCORE::CUDPSocket::TSendStatus status = COMCORE::CUDPSocket::SendStatusOk;
        ++m_sendCalls;
        const UInt32 accepted = SendThrough( socket, datagrams + done, count - done, status );
        if ( watch.IsDestroyed() )
            return SendResultFailed;
        done += accepted;
        if ( done >= count || generation != m_generation )
            continue;

        // the first one that was not taken is given up, each one behind it gets its own attempt
        result = SendResultDropped;
        if ( COMCORE::CUDPSocket::SendStatusDatagramTooLarge == status && m_refusedCount < MaxRefusals )
        {
            m_refusedDestinations[ m_refusedCount ] = COMCORE::CIPAddress( datagrams[ done ].GetDestination() );
            m_refusedSizes[ m_refusedCount ] = datagrams[ done ].GetDataSize();
            ++m_refusedCount;
        }
        ++m_failed;
        ++done;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpSendBatch::GetFailedCount( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpSendBatch::GetSendCallCount( void ) const
{GUCEF_TRACE;

    return m_sendCalls;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpSendBatch::GetRefusedCount( void ) const
{GUCEF_TRACE;

    return m_refusedCount;
}

/*-------------------------------------------------------------------------*/

const COMCORE::CIPAddress&
CDRNUdpSendBatch::GetRefusedDestination( UInt32 index ) const
{GUCEF_TRACE;

    return m_refusedDestinations[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpSendBatch::GetRefusedSize( UInt32 index ) const
{GUCEF_TRACE;

    return m_refusedSizes[ index ];
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpSendBatch::ClearRefused( void )
{GUCEF_TRACE;

    m_refusedCount = 0;
}

/*-------------------------------------------------------------------------*/

COMCORE::CDestructionWatch::CWatchedObject&
CDRNUdpSendBatch::GetWatchedObject( void )
{GUCEF_TRACE;

    return m_watchedObject;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
