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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#include "TestDRNSimulatedPacketFilter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  A path that loses every datagram above a size without telling anybody. The size can change on a schedule.
 */
class CSimulatedDatagramLimit : public CSimulatedPacketFilter
{
    public:

    CSimulatedDatagramLimit( void );

    /** @param maxSize the largest datagram that gets through, 0 = any */
    void SetMaxSize( UInt32 maxSize );

    /** From that time on; the calls are made in the order of their times */
    void AddChange( UInt64 atTime, UInt32 maxSize );

    /** As of the last packet, for a test that models a path or a socket that does tell */
    UInt32 GetMaxSize( void ) const;

    UInt64 GetPacketsLost( void ) const;

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CChange
    {
        public:
        UInt64 atTime;
        UInt32 maxSize;
    };

    GUCEF::vector< CChange > m_changes;
    UInt32 m_nextChange;
    UInt32 m_maxSize;
    UInt64 m_lost;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H ? */
