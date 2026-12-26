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

#ifndef GUCEF_DRN_CDRNPATHMTUSEARCH_H
#define GUCEF_DRN_CDRNPATHMTUSEARCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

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
 *  Finds the largest datagram that gets through a path, by test packets that are padded to a size. A test packet that is
 *  lost says nothing about congestion (CDRNLossRecovery::PACKETFLAG_SIZE_TEST).
 *
 *  The search begins at BaseSize, tests FirstTestSize, then the limit given to Reset(), and after a size failed it halves
 *  the range between the largest size that works and the smallest that failed, without ever testing more than double the
 *  size that works. It ends when at most
 *  max( MinGain, size / 128 ) bytes are left to win: under 1 % of the size, which keeps the number of tests low for
 *  large sizes. A size failed when TestsBeforeFail tests of it were lost. SearchIntervalUs after the search ended it
 *  begins again, from the size that works, to find a path that became better.
 *
 *  The size goes back to BaseSize when large packets stop arriving while small ones do (a black hole): at least
 *  BlackHoleSmall small packets arrive, and BlackHoleTimeUs after the first of them large packets are still lost,
 *  BlackHoleLosses or more of them, with none of at least their size arriving. After BlackHoleWaitUs the search begins
 *  again. A path that loses everything causes no drop, because no small packet arrives either.
 *
 *  Use: TakeTest() when GetNextTime() has come; a call of another method can change that time. Sizes are those of whole
 *  datagrams and times are microseconds of one monotonic clock. Nothing allocates. One thread at a time.
 *
 *  A result that is wrong cannot be told from a right one, so the caller has to see to it that:
 *  - a test is reported as arrived only when the peer acknowledged that very packet, authenticated where the link is
 *  - each test is reported as lost at most once
 *  - nothing is reported for tests that were taken before the last Reset() or OnPathChanged()
 *  - OnPacketResult() gets every ordinary packet that is acknowledged or declared lost, small ones included, and no test
 *  - small packets keep going out while WantsSmallPacket() says so: without them a black hole is not seen
 *  - OnTooLarge() is called for what the local channel refused, never for what a remote party says
 */
class GUCEF_DRN_EXPORT_CPP CDRNPathMtuSearch
{
    public:

    /** What every path has to carry */
    static const UInt32 BaseSize = DRN_DEFAULT_DATAGRAM_SIZE;
    /** The first size that is tested */
    static const UInt32 FirstTestSize = 1400;
    /** The search ends when no more than this, or 1/128 of the size when that is more, is left to win */
    static const UInt32 MinGain = 16;
    /** A size failed when this many tests of it were lost */
    static const UInt32 TestsBeforeFail = 4;
    /** A test of which nothing is heard for this long counts as lost */
    static const UInt32 ResultTimeoutUs = 5000000;
    /** Between a lost test and the next one, so that a short burst of loss does not take all tries */
    static const UInt32 RetryDelayUs = 100000;
    /** From the end of a search to the next one */
    static const UInt32 SearchIntervalUs = 600000000;
    /** From a black hole to the next search */
    static const UInt32 BlackHoleWaitUs = 30000000;
    static const UInt32 BlackHoleLosses = 10;
    static const UInt32 BlackHoleSmall = 3;
    static const UInt32 BlackHoleTimeUs = 1000000;

    CDRNPathMtuSearch( void );

    /**
     *  Begins at BaseSize, or maxSize when that is less
     *  @param maxSize what the network interface takes, sizes are those of whole datagrams
     */
    void Reset( UInt64 now, UInt32 maxSize );

    /** The size that works at present: no datagram may be larger, except a test */
    UInt32 GetSize( void ) const;

    /**
     *  A test packet is due
     *  @param size it has to be padded to it
     */
    bool TakeTest( UInt64 now, UInt32& size );

    /** What became of a test packet */
    void OnTestResult( UInt64 now, UInt32 size, bool arrived );

    /**
     *  What became of an ordinary packet: when those larger than BaseSize stop arriving while small ones do, the size
     *  goes back to BaseSize
     */
    void OnPacketResult( UInt64 now, UInt32 size, bool arrived );

    /** Large packets were lost and too few small ones are known to have arrived since to tell why */
    bool WantsSmallPacket( void ) const;

    /** The channel refused a datagram of this size as too large */
    void OnTooLarge( UInt64 now, UInt32 size );

    /** Another path: back to BaseSize, and the search begins again */
    void OnPathChanged( UInt64 now );

    /** When a test is due, DRN_TIME_NEVER = never */
    UInt64 GetNextTime( void ) const;

    private:

    UInt32 GetBaseSize( void ) const;
    UInt32 GetNextCandidate( void ) const;
    void StartSearch( UInt64 now );
    void Continue( UInt64 now, UInt64 due );
    void FailTest( UInt64 now, UInt64 due );
    void ForgetLosses( void );

    UInt64 m_ceiling;           /**< no size from here on is tried: the smallest that failed, or one above m_maxSize */
    UInt64 m_nextTime;          /**< of the test that is on its way: when it counts as lost */
    UInt64 m_smallSince;        /**< the first small packet that arrived after large ones were lost */
    UInt32 m_size;
    UInt32 m_maxSize;
    UInt32 m_testSize;          /**< the size being tested, 0 = no search at present */
    UInt32 m_failures;          /**< lost tests of m_testSize */
    UInt32 m_overdue;           /**< tests of m_testSize that timed out and may still be reported as lost */
    UInt32 m_lostSize;          /**< the smallest large packet lost, 0 = none */
    UInt32 m_losses;            /**< large packets lost since m_smallSince */
    UInt32 m_smallArrivals;     /**< since large packets were lost */
    bool m_testTaken;           /**< a test of m_testSize was taken */
    bool m_testInFlight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPATHMTUSEARCH_H ? */
