/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#include "CUDPMasterSocket.h"

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CUDPMasterSocket::UDPMasterSocketErrorEvent = "GUCEF::COMCORE::CUDPMasterSocket::UDPMasterSocketErrorEvent";
const CORE::CEvent CUDPMasterSocket::UDPMasterSocketClosedEvent = "GUCEF::COMCORE::CUDPMasterSocket::UDPMasterSocketClosedEvent";
const CORE::CEvent CUDPMasterSocket::UDPMasterSocketOpenedEvent = "GUCEF::COMCORE::CUDPMasterSocket::UDPMasterSocketOpenedEvent";
const CORE::CEvent CUDPMasterSocket::UDPChannelCreatedEvent = "GUCEF::COMCORE::CUDPMasterSocket::UDPChannelCreatedEvent";
const CORE::CEvent CUDPMasterSocket::UDPChannelToBeDestroyedEvent = "GUCEF::COMCORE::CUDPMasterSocket::UDPChannelToBeDestroyedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUDPMasterSocket::RegisterEvents( void )
{GUCEF_TRACE;

    UDPMasterSocketErrorEvent.Initialize();
    UDPMasterSocketClosedEvent.Initialize();
    UDPMasterSocketOpenedEvent.Initialize();
    UDPChannelCreatedEvent.Initialize();
    UDPChannelToBeDestroyedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/
    
CUDPMasterSocket::CUDPMasterSocket( const CORE::PulseGeneratorPtr& pulseGenerator ,
                                    bool blocking                                 )
    : CObservingNotifier()        ,
      m_udpSocket( GUCEF_NEW CUDPSocket( pulseGenerator, blocking ) ) ,
      m_channelMap() ,
      m_maxNrOfChannels( DefaultMaxNrOfChannels ) ,
      m_nrOfDroppedPackets( 0 ) ,
      m_isDroppingNewSources( false ) ,
      m_isBeingDestroyed( false ) ,
      m_destructionWatches() ,
      m_notificationDepth( 0 ) ,
      m_destroyedChannels()
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeTo( m_udpSocket );
}

/*-------------------------------------------------------------------------*/
    
CUDPMasterSocket::CUDPMasterSocket( bool blocking )
    : CObservingNotifier()    ,
      m_udpSocket( GUCEF_NEW CUDPSocket( blocking ) ) ,
      m_channelMap() ,
      m_maxNrOfChannels( DefaultMaxNrOfChannels ) ,
      m_nrOfDroppedPackets( 0 ) ,
      m_isDroppingNewSources( false ) ,
      m_isBeingDestroyed( false ) ,
      m_destructionWatches() ,
      m_notificationDepth( 0 ) ,
      m_destroyedChannels()
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeTo( m_udpSocket );
}

/*-------------------------------------------------------------------------*/
    
CUDPMasterSocket::~CUDPMasterSocket()
{GUCEF_TRACE;

    m_isBeingDestroyed = true;
    m_destructionWatches.SignalDestruction();

    m_udpSocket->Close( false );
    DestroyAllChannels();
    DeleteDestroyedChannels();

    // Waits for the end of the notification when one of its packets led to this
    m_udpSocket->ScheduleForDestruction();
}

/*-------------------------------------------------------------------------*/
    
bool
CUDPMasterSocket::IsActive( void ) const
{GUCEF_TRACE;

    return m_udpSocket->IsActive();
}

/*-------------------------------------------------------------------------*/
    
bool
CUDPMasterSocket::Open( void )
{GUCEF_TRACE;

    return m_udpSocket->Open();
}

/*-------------------------------------------------------------------------*/
      
bool
CUDPMasterSocket::Open( UInt16 port )
{GUCEF_TRACE;

    return m_udpSocket->Open( port );
}

/*-------------------------------------------------------------------------*/
    
bool
CUDPMasterSocket::Open( const CORE::CString& localaddr ,
                        UInt16 port                    )
{GUCEF_TRACE;

    return m_udpSocket->Open( localaddr ,
                             port      );
}

/*-------------------------------------------------------------------------*/
               
bool
CUDPMasterSocket::Open( const CIPAddress& localaddr )
{GUCEF_TRACE;

    return m_udpSocket->Open( localaddr );
}

/*-------------------------------------------------------------------------*/

UInt16
CUDPMasterSocket::GetPort( void ) const
{GUCEF_TRACE;

    return m_udpSocket->GetPort();
}

/*-------------------------------------------------------------------------*/
    
void
CUDPMasterSocket::Close( bool force /* = false */ )
{GUCEF_TRACE;

    return m_udpSocket->Close( force );
}

/*-------------------------------------------------------------------------*/
                           
bool
CUDPMasterSocket::IsBlocking( void ) const
{GUCEF_TRACE;

    return m_udpSocket->IsBlocking();
}

/*-------------------------------------------------------------------------*/    

CUDPChannel*
CUDPMasterSocket::GetChannelForAddress( const CIPv4Address& remoteAddr )
{GUCEF_TRACE;

    return GetChannelForAddress( CIPAddress( remoteAddr ) );
}

/*-------------------------------------------------------------------------*/

CUDPChannel*
CUDPMasterSocket::GetChannelForAddress( const CIPAddress& remoteAddr )
{GUCEF_TRACE;

    TChannelMap::iterator i = m_channelMap.find( remoteAddr );
    if ( i != m_channelMap.end() )
    {
        return (*i).second;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CUDPChannel*
CUDPMasterSocket::ReserveChannelForAddress( const CIPv4Address& remoteAddr )
{GUCEF_TRACE;

    return ReserveChannelForAddress( CIPAddress( remoteAddr ) );
}

/*-------------------------------------------------------------------------*/

CUDPChannel*
CUDPMasterSocket::ReserveChannelForAddress( const CIPAddress& remoteAddr )
{GUCEF_TRACE;

    // Check for an existing channel for the given address
    CUDPChannel* channel = GetChannelForAddress( remoteAddr );
    if ( GUCEF_NULL != channel || m_isBeingDestroyed )
        return channel;

    // Reserve a new channel for the given address. A copy of it: the parameter can be part of what an observer destroys
    const CIPAddress address( remoteAddr );
    channel = GUCEF_NEW CUDPChannel( *this, address );
    m_channelMap.insert( std::pair< const CIPAddress, CUDPChannel* >( address, channel ) );

    // An observer may destroy the channel, or this object
    UDPChannelCreatedEventData eData( channel );
    return Notify( UDPChannelCreatedEvent, &eData ) ? GetChannelForAddress( address ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUDPMasterSocket::Notify( const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CDestructionWatch watch( m_destructionWatches );
    ++m_notificationDepth;
    try
    {
        NotifyObservers( eventId, eventData );
    }
    catch ( ... )
    {
        if ( !watch.IsDestroyed() )
            --m_notificationDepth;
        throw;
    }
    if ( watch.IsDestroyed() )
        return false;

    if ( 0 == --m_notificationDepth )
        DeleteDestroyedChannels();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUDPMasterSocket::DestroyChannel( CUDPChannel* channel )
{GUCEF_TRACE;

    // An event of this object that is raised while another one is delivered is delivered after that one: the channel
    // in it has to exist until then
    channel->m_parentSocket = GUCEF_NULL;
    m_destroyedChannels.push_back( channel );
    if ( 0 == m_notificationDepth )
        DeleteDestroyedChannels();
}

/*-------------------------------------------------------------------------*/

void
CUDPMasterSocket::DeleteDestroyedChannels( void )
{GUCEF_TRACE;

    while ( !m_destroyedChannels.empty() )
    {
        // A channel that is busy notifying an observer that led to this is deleted once it is done with that
        CUDPChannel* channel = m_destroyedChannels.back();
        m_destroyedChannels.pop_back();
        channel->ScheduleForDestruction();
    }
}

/*-------------------------------------------------------------------------*/

bool
CUDPMasterSocket::DestroyChannelForAddress( const CIPv4Address& remoteAddr )
{GUCEF_TRACE;

    return DestroyChannelForAddress( CIPAddress( remoteAddr ) );
}

/*-------------------------------------------------------------------------*/

bool
CUDPMasterSocket::DestroyChannelForAddress( const CIPAddress& remoteAddr )
{GUCEF_TRACE;

    TChannelMap::iterator i = m_channelMap.find( remoteAddr );
    if ( i != m_channelMap.end() )
    {
        // Not to be found anymore before observers hear of it: they can destroy channels, or this object
        CUDPChannel* channel = (*i).second;
        m_channelMap.erase( i );

        UDPChannelToBeDestroyedEventData eData( channel );
        if ( Notify( UDPChannelToBeDestroyedEvent, &eData ) )
            DestroyChannel( channel );
        else
        {
            channel->m_parentSocket = GUCEF_NULL;
            channel->ScheduleForDestruction();
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUDPMasterSocket::DestroyAllChannels( void )
{GUCEF_TRACE;

    // Not to be found anymore before observers hear of it: they can destroy channels, or this object
    TChannelMap channels;
    channels.swap( m_channelMap );

    CDestructionWatch watch( m_destructionWatches );
    for ( TChannelMap::iterator i = channels.begin(); i != channels.end(); ++i )
    {
        CUDPChannel* channel = (*i).second;
        UDPChannelToBeDestroyedEventData eData( channel );
        if ( !watch.IsDestroyed() && Notify( UDPChannelToBeDestroyedEvent, &eData ) )
            DestroyChannel( channel );
        else
        {
            channel->m_parentSocket = GUCEF_NULL;
            channel->ScheduleForDestruction();
        }
    }
}

/*-------------------------------------------------------------------------*/

CUDPChannel*
CUDPMasterSocket::GetChannelForPacketFrom( const CIPAddress& remoteAddr )
{GUCEF_TRACE;

    CUDPChannel* channel = GetChannelForAddress( remoteAddr );
    if ( GUCEF_NULL != channel )
        return channel;

    // Whoever sends can put any source address in a packet, so new ones do not get channels without an end
    const UInt32 nrOfChannels = GetNrOfChannels();
    if ( nrOfChannels >= m_maxNrOfChannels )
    {
        ++m_nrOfDroppedPackets;
        if ( !m_isDroppingNewSources )
        {
            m_isDroppingNewSources = true;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPMasterSocket(" << CORE::PointerToString( this ) << "): There are " << nrOfChannels
                << " channels, " << m_maxNrOfChannels << " is the maximum: packets of new sources are dropped" );
        }
        return GUCEF_NULL;
    }

    // Some room has to come free first, or channels that come and go at the maximum would each give a line in the log
    if ( nrOfChannels < m_maxNrOfChannels - m_maxNrOfChannels / 8 )
        m_isDroppingNewSources = false;
    return ReserveChannelForAddress( remoteAddr );
}

/*-------------------------------------------------------------------------*/

void
CUDPMasterSocket::SetMaxNrOfChannels( UInt32 maxNrOfChannels )
{GUCEF_TRACE;

    m_maxNrOfChannels = maxNrOfChannels;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPMasterSocket::GetMaxNrOfChannels( void ) const
{GUCEF_TRACE;

    return m_maxNrOfChannels;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPMasterSocket::GetNrOfChannels( void ) const
{GUCEF_TRACE;

    return (UInt32) m_channelMap.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CUDPMasterSocket::GetNrOfDroppedPackets( void ) const
{GUCEF_TRACE;

    return m_nrOfDroppedPackets;
}

/*-------------------------------------------------------------------------*/

void
CUDPMasterSocket::OnNotify( CORE::CNotifier* notifier                 ,
                            const CORE::CEvent& eventid               ,
                            CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    // Mandatory: call the base class implementation
    CObservingNotifier::OnNotify( notifier  ,
                                  eventid   ,
                                  eventdata );
    
    // We only accept messages from our own UDP socket
    if ( notifier == m_udpSocket )
    {
        if ( eventid == CUDPSocket::UDPPacketsRecievedEvent )
        {
            // convert eventdata into something usable
            CUDPSocket::UDPPacketsRecievedEventData* eData = static_cast< CUDPSocket::UDPPacketsRecievedEventData* >( eventdata );
            const CUDPSocket::TUdpPacketsRecievedEventData& data = eData->GetData();
            
            // The packets belong to our socket: they are gone as well when an observer deletes this object
            CDestructionWatch watch( m_destructionWatches );
            for ( UInt32 p=0; p<data.packetsReceived; ++p )
            {
                // Obtain a channel for the given peer address
                CUDPChannel* channel = GetChannelForPacketFrom( data.packets[ p ].sourceIPAddress );
                if ( watch.IsDestroyed() )
                    return;
                if ( GUCEF_NULL == channel )
                    continue;

                // Force the channel to notify to its clients
                // Because the data buffer link will only live inside this scope it is safe to
                // link to the already linked buffer
                CORE::TConstLinkedCloneableBuffer buffer( &data.packets[ p ].dataBuffer.GetData() );
                channel->DoNotifyObservers( CUDPChannel::UDPPacketReceivedEvent ,
                                            &buffer                             );
                if ( watch.IsDestroyed() )
                    return;
            }
        }
        else
        if ( eventid == CUDPSocket::UDPSocketErrorEvent )
        {
            Notify( UDPMasterSocketErrorEvent, eventdata );
        }
        else
        if ( eventid == CUDPSocket::UDPSocketClosedEvent )
        {
            Notify( UDPMasterSocketClosedEvent, eventdata );
        }
        else
        if ( eventid == CUDPSocket::UDPSocketOpenedEvent )
        {
            Notify( UDPMasterSocketOpenedEvent, eventdata );
        }                
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUDPMasterSocket::SendPacketTo( const CORE::CString& DNSName ,
                                UInt16 port                  ,
                                const void* data             , 
                                UInt16 dataSize              )
{GUCEF_TRACE;

    return m_udpSocket->SendPacketTo( DNSName  ,
                                     port     ,
                                     data     ,
                                     dataSize );    
}

/*-------------------------------------------------------------------------*/

Int32
CUDPMasterSocket::SendPacketTo( const CIPAddress& dest ,
                                const void* data       ,
                                UInt16 datasize        )
{GUCEF_TRACE;

    return m_udpSocket->SendPacketTo( dest     ,
                                     data     ,
                                     datasize );
}

/*-------------------------------------------------------------------------*/

Int32
CUDPMasterSocket::SendPacketTo( const CIPv4Address& dest ,
                                const void* data       , 
                                UInt16 datasize        )
{GUCEF_TRACE;

    return m_udpSocket->SendPacketTo( dest     ,
                                     data     ,
                                     datasize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/