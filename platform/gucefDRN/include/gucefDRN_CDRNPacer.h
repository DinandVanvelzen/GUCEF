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

#ifndef GUCEF_DRN_CDRNPACER_H
#define GUCEF_DRN_CDRNPACER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns a rate into the bytes that may leave at this moment. Credit grows with time, up to what the rate gives for one
 *  pulse, and at least two packets, so that packets leave evenly and a pause does not become a burst. The first flight
 *  is the one exception: what Reset() grants may leave at once.
 *
 *  Whole bytes and millionths of a byte are kept, so the bytes that leave follow the rate exactly over any time as long
 *  as the passes are no further apart than the pulse and take what there is.
 *
 *  Packets that have to go without credit are owed, up to what the rate gives in a second: more than that is forgiven, so
 *  that data is not held back for long after a time of nothing but such packets.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPacer
{
    public:

    CDRNPacer( void );

    /**
     *  Begins with full credit
     *  @param maxPacketSize of a full packet
     *  @param initialPackets what may leave at once at the start
     *  @param pulseUs the longest time between two passes, at most a second
     */
    void Reset( UInt64 now, UInt32 maxPacketSize, UInt32 initialPackets, UInt32 pulseUs );

    /** The same values, changed while running */
    void SetLimits( UInt32 maxPacketSize, UInt32 pulseUs );

    /**
     *  @param bytesPerSecond the rate since the call before, DRN_UNLIMITED = no limit, 0 = nothing. Rates above 2^40 are
     *         no limit
     *  @return the bytes that may leave now, 0 when more left than was allowed. A packet may be larger than what is left
     */
    UInt32 GetCredit( UInt64 now, UInt64 bytesPerSecond );

    /** A packet leaves; also one that had to go without credit, such as an acknowledgement: it is paid for later */
    void Take( UInt32 bytes );

    /**
     *  When there is credit for so many bytes at the rate of the last GetCredit(), DRN_TIME_NEVER at a rate of 0. More
     *  than what credit can grow to counts as that much
     */
    UInt64 GetNextTime( UInt32 bytes ) const;

    private:

    Int64 GetMaxCredit( UInt64 bytesPerSecond ) const;
    Int64 GetMaxOwed( UInt64 bytesPerSecond ) const;

    Int64 m_credit;                 /**< below 0: owed */
    UInt64 m_remainder;             /**< of a byte, in millionths */
    UInt64 m_time;                  /**< of the last GetCredit() */
    UInt64 m_bytesPerSecond;
    UInt64 m_firstFlight;           /**< what is left of the grant of Reset() */
    UInt32 m_maxPacketSize;
    UInt32 m_pulseUs;
    bool m_hasRate;                 /**< GetCredit() was called since Reset() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPACER_H ? */
