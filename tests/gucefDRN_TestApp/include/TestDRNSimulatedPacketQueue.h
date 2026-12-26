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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H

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

/**
 *  Packets in the order of their arrival time, equal times in the order they were put in. Not the owner of the packets.
 *  Adding at the end and taking from the front cost the same however many there are.
 */
class CSimulatedPacketQueue
{
    public:

    CSimulatedPacketQueue( void );

    void Insert( CSimulatedPacket* packet );

    /** NULL = empty */
    CSimulatedPacket* GetFront( void ) const;

    void PopFront( void );

    UInt32 GetCount( void ) const;

    /** 0 = the front */
    CSimulatedPacket* Get( UInt32 index ) const;

    /** Restores the order after arrival times were changed */
    void Sort( void );

    private:

    void Grow( void );

    GUCEF::vector< CSimulatedPacket* > m_ring;     /**< the size is a power of 2 */
    UInt32 m_head;
    UInt32 m_count;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H ? */
