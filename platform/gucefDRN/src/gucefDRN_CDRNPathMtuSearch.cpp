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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#include "gucefDRN_CDRNPathMtuSearch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNPathMtuSearch::CDRNPathMtuSearch( void )
    : m_ceiling( (UInt64) BaseSize + 1 )
    , m_nextTime( DRN_TIME_NEVER )
    , m_smallSince( 0 )
    , m_size( BaseSize )
    , m_maxSize( BaseSize )
    , m_testSize( 0 )
    , m_failures( 0 )
    , m_overdue( 0 )
    , m_lostSize( 0 )
    , m_losses( 0 )
    , m_smallArrivals( 0 )
    , m_testTaken( false )
    , m_testInFlight( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** now + delay, which never becomes DRN_TIME_NEVER */
static UInt64
TimeAfter( UInt64 now, UInt32 delay )
{GUCEF_TRACE;

    return now < DRN_TIME_NEVER - 1 - delay ? now + delay : DRN_TIME_NEVER - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPathMtuSearch::GetBaseSize( void ) const
{GUCEF_TRACE;

    return m_maxSize < DRN_DEFAULT_DATAGRAM_SIZE ? m_maxSize : DRN_DEFAULT_DATAGRAM_SIZE;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPathMtuSearch::GetNextCandidate( void ) const
{GUCEF_TRACE;

    // m_size < m_ceiling always holds, except for a maxSize of 0
    UInt32 base = GetBaseSize();
    if ( m_size < base && base < m_ceiling )
        return base;
    if ( m_size < FirstTestSize && FirstTestSize <= m_maxSize && FirstTestSize < m_ceiling )
        return FirstTestSize;
    if ( m_size < m_maxSize && m_ceiling > m_maxSize )
        return m_maxSize;

    UInt64 range = m_ceiling - m_size;
    UInt32 gain = m_size >> 7;
    if ( gain < MinGain )
        gain = MinGain;
    if ( range <= gain )
        return 0;

    // at most double: far below a large limit of the interface, halving would spend most tests on sizes far too large
    UInt64 step = range / 2;
    if ( step > m_size && m_size > 0 )
        step = m_size;
    return (UInt32) ( m_size + step );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::Continue( UInt64 now, UInt64 due )
{GUCEF_TRACE;

    m_testSize = GetNextCandidate();
    m_failures = 0;
    m_overdue = 0;
    m_testTaken = false;
    m_testInFlight = false;

    if ( 0 != m_testSize )
        m_nextTime = due;
    else
        m_nextTime = m_size < m_maxSize ? TimeAfter( now, SearchIntervalUs ) : DRN_TIME_NEVER;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::StartSearch( UInt64 now )
{GUCEF_TRACE;

    m_ceiling = (UInt64) m_maxSize + 1;
    Continue( now, now );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::ForgetLosses( void )
{GUCEF_TRACE;

    m_lostSize = 0;
    m_losses = 0;
    m_smallArrivals = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::Reset( UInt64 now, UInt32 maxSize )
{GUCEF_TRACE;

    m_maxSize = maxSize;
    m_size = GetBaseSize();
    ForgetLosses();
    StartSearch( now );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPathMtuSearch::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::FailTest( UInt64 now, UInt64 due )
{GUCEF_TRACE;

    m_testInFlight = false;
    if ( ++m_failures >= TestsBeforeFail )
    {
        m_ceiling = m_testSize;
        Continue( now, due );
    }
    else
    {
        m_nextTime = due;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNPathMtuSearch::TakeTest( UInt64 now, UInt32& size )
{GUCEF_TRACE;

    if ( DRN_TIME_NEVER == m_nextTime || now < m_nextTime )
        return false;

    if ( 0 == m_testSize )
    {
        StartSearch( now );
    }
    else
    if ( m_testInFlight )
    {
        ++m_overdue;
        FailTest( now, now );
    }
    if ( 0 == m_testSize || now < m_nextTime )
        return false;

    m_testInFlight = true;
    m_testTaken = true;
    m_nextTime = TimeAfter( now, ResultTimeoutUs );
    size = m_testSize;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::OnTestResult( UInt64 now, UInt32 size, bool arrived )
{GUCEF_TRACE;

    if ( !m_testTaken || size != m_testSize )
        return;

    if ( arrived )
    {
        // also one that was given up: it got through all the same
        m_size = size;
        ForgetLosses();
        Continue( now, now );
        return;
    }

    if ( !m_testInFlight )
        return;
    if ( m_overdue > 0 )
    {
        // taken to be of a test that was counted when it timed out. Should it be of the present one, that one times out
        --m_overdue;
        return;
    }
    FailTest( now, TimeAfter( now, RetryDelayUs ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::OnPacketResult( UInt64 now, UInt32 size, bool arrived )
{GUCEF_TRACE;

    if ( size <= BaseSize )
    {
        if ( arrived && 0 != m_lostSize )
        {
            if ( 0 == m_smallArrivals )
            {
                // only what is lost from here on was lost on a path that carries something
                m_smallSince = now;
                m_losses = 0;
            }
            if ( m_smallArrivals < BlackHoleSmall )
                ++m_smallArrivals;
        }
        return;
    }

    if ( arrived )
    {
        // a smaller one that arrives says nothing about the larger ones that were lost
        if ( size >= m_lostSize )
            ForgetLosses();
        return;
    }

    // one above the present size is left over from before the size went down
    if ( size > m_size )
        return;

    if ( 0 == m_lostSize || size < m_lostSize )
        m_lostSize = size;
    if ( m_losses < BlackHoleLosses )
        ++m_losses;

    if ( m_losses >= BlackHoleLosses && m_smallArrivals >= BlackHoleSmall &&
         now >= m_smallSince && now - m_smallSince >= BlackHoleTimeUs )
    {
        m_size = GetBaseSize();
        ForgetLosses();
        m_ceiling = (UInt64) m_maxSize + 1;
        m_testSize = 0;
        m_testTaken = false;
        m_testInFlight = false;
        m_nextTime = TimeAfter( now, BlackHoleWaitUs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNPathMtuSearch::WantsSmallPacket( void ) const
{GUCEF_TRACE;

    return 0 != m_lostSize && m_smallArrivals < BlackHoleSmall;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::OnTooLarge( UInt64 now, UInt32 size )
{GUCEF_TRACE;

    if ( 0 == size || size >= m_ceiling )
        return;
    m_ceiling = size;

    if ( size <= m_size )
    {
        UInt32 base = GetBaseSize();
        m_size = size > base ? base : size - 1;
        ForgetLosses();
    }
    else
    if ( 0 == m_testSize || m_testSize < size )
    {
        return;
    }
    Continue( now, now );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMtuSearch::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    Reset( now, m_maxSize );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPathMtuSearch::GetNextTime( void ) const
{GUCEF_TRACE;

    return m_nextTime;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
