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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H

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
 *  A delay that varies: every packet gets 0 to maxExtraUs more, each value as likely. With keepOrder no packet arrives
 *  before one that entered the path earlier, without it they overtake each other.
 */
class CSimulatedJitter : public CSimulatedPacketFilter
{
    public:

    CSimulatedJitter( void );

    void Configure( UInt32 maxExtraUs, bool keepOrder );

    void SetSeed( UInt32 seed );

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSimulatedRandom m_random;
    UInt32 m_maxExtraUs;
    bool m_keepOrder;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H ? */
