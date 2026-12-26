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

#include "gucefDRN_CDRNPacer.h"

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

/** Rates above this one are no limit, which keeps the products within 64 bits */
static const UInt64 MaxLimitedRate = (UInt64) 1 << 40;

static const UInt32 MaxPulseUs = 1000000;
static const UInt32 MaxPacedPacketSize = 1 << 24;

/** The most that is ever owed, whatever the rate */
static const Int64 MaxOwedBytes = (Int64) 1 << 41;

/*-------------------------------------------------------------------------*/

CDRNPacer::CDRNPacer( void )
    : m_credit( 0 )
    , m_remainder( 0 )
    , m_time( 0 )
    , m_bytesPerSecond( 0 )
    , m_firstFlight( 0 )
    , m_maxPacketSize( 1200 )
    , m_pulseUs( 5000 )
    , m_hasRate( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNPacer::Reset( UInt64 now, UInt32 maxPacketSize, UInt32 initialPackets, UInt32 pulseUs )
{GUCEF_TRACE;

    SetLimits( maxPacketSize, pulseUs );
    UInt64 flight = (UInt64) m_maxPacketSize * initialPackets;
    m_firstFlight = flight < MaxLimitedRate ? flight : MaxLimitedRate;
    m_credit = (Int64) m_firstFlight;
    m_remainder = 0;
    m_time = now;
    m_bytesPerSecond = 0;
    m_hasRate = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNPacer::SetLimits( UInt32 maxPacketSize, UInt32 pulseUs )
{GUCEF_TRACE;

    m_maxPacketSize = maxPacketSize < MaxPacedPacketSize ? maxPacketSize : MaxPacedPacketSize;
    m_pulseUs = pulseUs < MaxPulseUs ? pulseUs : MaxPulseUs;
}

/*-------------------------------------------------------------------------*/

Int64
CDRNPacer::GetMaxCredit( UInt64 bytesPerSecond ) const
{GUCEF_TRACE;

    // rounded up: what a whole pulse earns, with the remainder, never exceeds it
    Int64 pulse = (Int64) ( ( bytesPerSecond * m_pulseUs + 999999 ) / 1000000 );
    Int64 least = (Int64) DRN_MIN_PACKETS_PER_ROUND * m_maxPacketSize;
    return pulse > least ? pulse : least;
}

/*-------------------------------------------------------------------------*/

Int64
CDRNPacer::GetMaxOwed( UInt64 bytesPerSecond ) const
{GUCEF_TRACE;

    Int64 least = GetMaxCredit( bytesPerSecond );
    return (Int64) bytesPerSecond > least ? (Int64) bytesPerSecond : least;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPacer::GetCredit( UInt64 now, UInt64 bytesPerSecond )
{GUCEF_TRACE;

    UInt64 elapsed = 0;
    if ( now > m_time )
    {
        elapsed = now - m_time;
        m_time = now;
    }
    m_bytesPerSecond = bytesPerSecond;
    m_hasRate = true;
    if ( bytesPerSecond > MaxLimitedRate )
    {
        m_credit = 0;
        m_remainder = 0;
        m_firstFlight = 0;
        return GUCEF_UINT32MAX;
    }
    if ( 0 == bytesPerSecond )
        return 0;

    Int64 maxCredit = GetMaxCredit( bytesPerSecond );
    Int64 highest = (Int64) m_firstFlight > maxCredit ? (Int64) m_firstFlight : maxCredit;
    if ( m_credit > highest )
    {
        // the rate went down
        m_credit = highest;
        m_remainder = 0;
    }
    Int64 maxOwed = GetMaxOwed( bytesPerSecond );
    if ( m_credit < -maxOwed )
        m_credit = -maxOwed;

    if ( m_credit < maxCredit )
    {
        // the time is compared first: a long pause times a high rate does not fit in 64 bits
        UInt64 need = (UInt64) ( maxCredit - m_credit );
        UInt64 fillsUs = ( ( need + 1 ) * 1000000 - m_remainder + bytesPerSecond - 1 ) / bytesPerSecond;
        if ( elapsed >= fillsUs )
        {
            m_credit = maxCredit;
            m_remainder = 0;
        }
        else
        {
            UInt64 earned = bytesPerSecond * elapsed + m_remainder;
            m_credit += (Int64) ( earned / 1000000 );
            m_remainder = earned % 1000000;
            if ( m_credit > maxCredit )
            {
                m_credit = maxCredit;
                m_remainder = 0;
            }
        }
    }
    if ( m_credit <= 0 )
        return 0;
    return m_credit < (Int64) GUCEF_UINT32MAX ? (UInt32) m_credit : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

void
CDRNPacer::Take( UInt32 bytes )
{GUCEF_TRACE;

    if ( m_hasRate && m_bytesPerSecond > MaxLimitedRate )
        return;
    m_firstFlight = m_firstFlight > bytes ? m_firstFlight - bytes : 0;
    m_credit -= bytes;
    if ( m_credit < -MaxOwedBytes )
        m_credit = -MaxOwedBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPacer::GetNextTime( UInt32 bytes ) const
{GUCEF_TRACE;

    if ( m_hasRate && m_bytesPerSecond > MaxLimitedRate )
        return m_time;
    if ( m_hasRate && 0 == m_bytesPerSecond )
        return DRN_TIME_NEVER;
    if ( m_credit >= (Int64) bytes )
        return m_time;
    if ( 0 == m_bytesPerSecond )
        return DRN_TIME_NEVER;

    Int64 target = GetMaxCredit( m_bytesPerSecond );
    if ( (Int64) bytes < target )
        target = bytes;
    Int64 maxOwed = GetMaxOwed( m_bytesPerSecond );
    Int64 credit = m_credit < -maxOwed ? -maxOwed : m_credit;
    if ( credit >= target )
        return m_time;
    UInt64 missing = (UInt64) ( target - credit ) * 1000000 - m_remainder;
    return m_time + ( missing + m_bytesPerSecond - 1 ) / m_bytesPerSecond;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
