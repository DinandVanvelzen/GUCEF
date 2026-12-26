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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  A packet on a simulated network
 */
class CSimulatedPacket
{
    public:

    UInt32 flow;                    /**< who it is counted for */
    UInt64 from;                    /**< an address as a number, whatever the test makes of it, 0 = not used */
    UInt64 to;                      /**< same */
    UInt8 packetKind;               /**< TDRNPacketKind the link gave it */
    UInt64 sendTime;                /**< in microseconds */
    UInt64 arrivalTime;
    UInt32 extraDelayUs;            /**< a filter can set it: later packets can overtake this one */
    CORE::CDynamicBuffer data;
    bool keepsOrder;                /**< a filter can set it: arrives no earlier than the ones before it that have it set */
    UInt32 copies;                  /**< a filter can raise it: that many more arrive */
    UInt32 copyDelayUs;             /**< each copy this much after the one before it */
    UInt64 lineEndNs;               /**< when the last byte leaves the shared line, kept by the CSimulatedBottleneck */

    CSimulatedPacket( void );

    const UInt8* GetData( void ) const;
    UInt32 GetSize( void ) const;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H ? */
