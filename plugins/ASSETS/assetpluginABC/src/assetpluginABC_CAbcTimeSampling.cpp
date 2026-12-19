/*
 *  assetpluginABC: CAbcTimeSampling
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

#include <string.h>
#include <float.h>

#include "assetpluginABC_CAbcTimeSampling.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcTimeSampling::CAbcTimeSampling( void )
    : m_times( 1, 0.0 )
    , m_timePerCycle( 1.0 )
    , m_isAcyclic( false )
    , m_maxSampleCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcTimeSampling::~CAbcTimeSampling()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAbcTimeSampling::Set( const GUCEF::vector< Float64 >& storedTimes, Float64 timePerCycle, bool isAcyclic, UInt32 maxSampleCount )
{GUCEF_TRACE;

    m_times = storedTimes;
    if ( m_times.empty() )
        m_times.push_back( 0.0 );
    m_timePerCycle = timePerCycle;
    m_isAcyclic = isAcyclic;
    m_maxSampleCount = maxSampleCount;
}

/*-------------------------------------------------------------------------*/

Float64
CAbcTimeSampling::GetSampleTime( UInt64 sampleIndex ) const
{GUCEF_TRACE;

    if ( m_isAcyclic )
        return sampleIndex < m_times.size() ? m_times[ (size_t) sampleIndex ] : m_times.back();
    const UInt64 perCycle = m_times.size();
    return m_times[ (size_t) ( sampleIndex % perCycle ) ] + m_timePerCycle * (Float64) ( sampleIndex / perCycle );
}

/*-------------------------------------------------------------------------*/

bool
CAbcTimeSampling::IsAcyclic( void ) const
{GUCEF_TRACE;

    return m_isAcyclic;
}

/*-------------------------------------------------------------------------*/

bool
CAbcTimeSampling::IsUniform( void ) const
{GUCEF_TRACE;

    return !m_isAcyclic && 1 == m_times.size();
}

/*-------------------------------------------------------------------------*/

Float64
CAbcTimeSampling::GetTimePerCycle( void ) const
{GUCEF_TRACE;

    return m_timePerCycle;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcTimeSampling::GetStoredTimeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_times.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcTimeSampling::GetMaxSampleCount( void ) const
{GUCEF_TRACE;

    return m_maxSampleCount;
}

/*-------------------------------------------------------------------------*/

bool
CAbcTimeSampling::ParseTable( const GUCEF::vector< UInt8 >& bytes, GUCEF::vector< CAbcTimeSampling >& samplings, CORE::CString& error )
{GUCEF_TRACE;

    samplings.clear();
    // the time of a cycle that marks an acyclic sampling: the largest 64 bit float divided by 32
    const Float64 acyclicCycleTime = DBL_MAX / 32.0;
    size_t position = 0;
    while ( position < bytes.size() )
    {
        if ( position + 16 > bytes.size() )
        {
            error = "The table of time samplings ends inside an entry";
            return false;
        }
        UInt32 maxSampleCount = 0;
        Float64 timePerCycle = 0.0;
        UInt32 storedCount = 0;
        memcpy( &maxSampleCount, &bytes[ position ], 4 );
        memcpy( &timePerCycle, &bytes[ position + 4 ], 8 );
        memcpy( &storedCount, &bytes[ position + 12 ], 4 );
        position += 16;
        if ( storedCount < 1 || (UInt64) storedCount * 8 > bytes.size() - position )
        {
            error = "The table of time samplings has an entry without times or with more times than it holds";
            return false;
        }
        GUCEF::vector< Float64 > times( storedCount );
        memcpy( &times[ 0 ], &bytes[ position ], (size_t) storedCount * 8 );
        position += (size_t) storedCount * 8;
        CAbcTimeSampling sampling;
        sampling.Set( times, timePerCycle, timePerCycle >= acyclicCycleTime, maxSampleCount );
        samplings.push_back( sampling );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
