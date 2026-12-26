/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#include "TestDRNSimulatedPacket.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/** For both the mapping and the filtering of a CSimulatedNat (RFC 4787) */
enum TSimulatedNatBehaviour
{
    SIMNAT_ENDPOINT_INDEPENDENT = 0,
    SIMNAT_ADDRESS_DEPENDENT,
    SIMNAT_ADDRESS_AND_PORT_DEPENDENT
};

/**
 *  A router that translates addresses. An address is a number made of a host and a port; the hosts of a test are all
 *  different, also the ones behind different routers.
 *  Mapping: which packets of one inside address leave with the same public port. Filtering: who may send to that port.
 *  Endpoint independent: anybody; address dependent: a host the inside sent to; address and port dependent: an address the
 *  inside sent to. Only packets going out keep a mapping alive.
 */
class CSimulatedNat
{
    public:

    static UInt64 MakeAddress( UInt32 host, UInt16 port );
    static UInt32 GetHost( UInt64 address );
    static UInt16 GetPort( UInt64 address );

    CSimulatedNat( void );

    void SetPublicHost( UInt32 host );
    UInt32 GetPublicHost( void ) const;

    void AddInsideHost( UInt32 host );
    bool IsInside( UInt32 host ) const;

    void SetBehaviour( TSimulatedNatBehaviour mapping, TSimulatedNatBehaviour filtering );

    /** Whether a packet of the inside to the public address comes back in. Off by default */
    void SetHairpin( bool hairpin );
    bool HasHairpin( void ) const;

    /** A mapping ends when nothing went out for longer than this, 0 = never */
    void SetMappingTimeout( UInt64 timeoutUs );

    /** All mappings end; what goes out next gets another public port */
    void Rebind( void );

    /** Rebind() at that time; the calls are made in the order of their times */
    void AddRebind( UInt64 atTime );

    /** The source of the packet becomes the public address of its mapping */
    void TranslateOutgoing( UInt64 now, CSimulatedPacket& packet );

    /** The destination of the packet becomes the inside address; false when the router drops it */
    bool TranslateIncoming( UInt64 now, CSimulatedPacket& packet );

    UInt32 GetMappingCount( UInt64 now );

    /** Packets that came in and were not let through */
    UInt64 GetPacketsRefused( void ) const;

    private:

    class CMapping
    {
        public:
        UInt64 inside;
        UInt64 remoteKey;                           /**< what of the destination the mapping depends on */
        UInt64 lastOutgoing;
        UInt16 port;
        GUCEF::vector< UInt64 > destinations;       /**< what the inside sent to */
    };

    void Advance( UInt64 now );

    UInt32 m_publicHost;
    GUCEF::vector< UInt32 > m_insideHosts;
    TSimulatedNatBehaviour m_mappingBehaviour;
    TSimulatedNatBehaviour m_filteringBehaviour;
    bool m_hairpin;
    UInt64 m_timeoutUs;
    GUCEF::vector< CMapping > m_mappings;
    GUCEF::vector< UInt64 > m_rebinds;
    UInt32 m_nextRebind;
    UInt16 m_nextPort;
    UInt64 m_refused;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H ? */
