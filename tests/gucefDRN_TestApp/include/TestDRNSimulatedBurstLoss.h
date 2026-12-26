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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#include "TestDRNSimulatedPacketFilter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  Loss in bursts after Gilbert and Elliott: the path is in a good or a bad state, each with a loss rate of its own, and
 *  may change its state with every packet. With the loss rates 0 and 1 a burst lasts 1 / badToGood packets on average and
 *  goodToBad / ( goodToBad + badToGood ) of all packets are lost.
 */
class CSimulatedBurstLoss : public CSimulatedPacketFilter
{
    public:

    CSimulatedBurstLoss( void );

    /** All 0 to 1, the two first ones are chances per packet. The path starts in the good state */
    void Configure( Float64 goodToBad, Float64 badToGood, Float64 lossGood = 0.0, Float64 lossBad = 1.0 );

    void SetSeed( UInt32 seed );

    UInt64 GetPacketsLost( void ) const;

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSimulatedRandom m_random;
    Float64 m_goodToBad;
    Float64 m_badToGood;
    Float64 m_lossGood;
    Float64 m_lossBad;
    bool m_bad;
    UInt64 m_lost;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H ? */
