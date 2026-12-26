/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  A datagram channel in memory without threads and without sockets: what is sent waits at the other end until
 *  CFuzzDRNNetwork::Pump() hands it over. A channel without another end takes everything that is sent on it
 */
class CFuzzDRNChannel : public DRN::CIDRNChannel
{
    public:

    static const char* const TypeName;
    static const UInt32 MaxPacketSize = 4096;

    CFuzzDRNChannel( void );
    virtual ~CFuzzDRNChannel();

    virtual bool Connect( const DRN::CDRNEndpoint& remote ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const DRN::CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual DRN::CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the channel connected without another end; what it sends is kept as the last packet and counted */
    void OpenAlone( const DRN::CDRNEndpoint& remote );

    /** The other end, set on both ends of a connection */
    void Join( CFuzzDRNChannel* peer, const DRN::CDRNEndpoint& remote, bool isAccepted );

    /** Whether a listener made the channel */
    bool IsAccepted( void ) const;

    /** Waits for the next Pump(), as if it came from the other end */
    void Enqueue( const void* data, UInt32 size );

    /** Hands over one packet to the owner of the channel now, false when the channel went */
    bool Inject( const void* data, UInt32 size );

    /** Announces what is due and hands over what waits. False when the channel went */
    bool Pump( void );

    bool HasWork( void ) const;

    UInt32 GetSentCount( void ) const;
    const CORE::CDynamicBuffer& GetLastSent( void ) const;

    private:

    bool Deliver( const void* data, UInt32 size );

    DRN::CDRNChannelCapabilities m_capabilities;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    DRN::CDRNEndpoint m_remote;
    CFuzzDRNChannel* m_peer;
    bool m_isAlone;
    bool m_isAccepted;
    bool m_connected;
    bool m_announceConnected;
    bool m_announceDisconnected;
    GUCEF::vector< CORE::CDynamicBuffer > m_queue;
    CORE::CDynamicBuffer m_delivering;
    CORE::CDynamicBuffer m_view;
    DRN::CDRNPacketEventData m_eventData;
    CORE::CDynamicBuffer m_lastSent;
    UInt32 m_sentCount;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H ? */
