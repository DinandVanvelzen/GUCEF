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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#include "TestDRNSimulatedPacketFilter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#include "TestDRNSimulatedNat.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  The routers of a simulated network, as one filter of the lines its packets cross: every address is made with
 *  CSimulatedNat::MakeAddress, a host behind no router is public. What goes out is translated when it is sent, what comes
 *  in when it arrives. Packets between two hosts behind one router stay inside; a private address cannot be reached from
 *  elsewhere. A receiver finds its own address in 'to' and what it can answer to in 'from'.
 */
class CSimulatedNatNetwork : public CSimulatedPacketFilter
{
    public:

    CSimulatedNatNetwork( void );

    /** Not owned, outlives the use of this object */
    void AddNat( CSimulatedNat& nat );

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnDelivery( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSimulatedNat* FindByInsideHost( UInt32 host ) const;

    GUCEF::vector< CSimulatedNat* > m_nats;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H ? */
