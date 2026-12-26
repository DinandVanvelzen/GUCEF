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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <string.h>

#include "TestDRNAllocationCounter.h"
#include "TestDRNGridBenchmark.h"
#include "TestDRNGridTestAccess.h"
#include "TestDRNTestUtils.h"
#include "TestDRNGridLoad.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const GridName = "load";

/** Ages are counted up to this many frames */
static const UInt32 MaxAge = 4096;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGridLoad::CGridLoad( void )
    : channel( "udp" )
    , channelParams()
    , memberCount( 1 )
    , keyCount( 64 )
    , changedPercent( 100 )
    , maxBytesPerTick( 0 )
    , sendRateHz( 0 )
    , features( DRN::DRN_FEATURE_NONE )
    , isTyped( true )
    , isPlainMessage( false )
    , serverUsPerFrame( 0.0 )
    , bytesPerFrame( 0.0 )
    , allocations( 0 )
    , medianAge( 0 )
    , highAge( 0 )
    , longestWait( 0 )
    , m_pulses()
    , m_nodes()
    , m_sessions()
    , m_replicas()
    , m_grid( GUCEF_NULL )
    , m_written()
    , m_message()
    , m_nextKey( 0 )
    , m_frame( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGridLoad::~CGridLoad()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nodes.size(); ++i )
    {
        m_nodes[ i ]->Stop();
        GUCEF_DELETE m_nodes[ i ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CGridLoad::AddNode( void )
{GUCEF_TRACE;

    m_pulses.push_back( CORE::CPulseGenerator::CreateSharedObj() );
    m_nodes.push_back( GUCEF_NEW DRN::CDRNNode( m_pulses.back() ) );
    DRN::CDRNNodeSettings settings;
    settings.m_pulseIntervalMs = 1;
    if ( DRN::DRN_FEATURE_NONE != features )
        settings.m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
    settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = 0;
    if ( !m_nodes.back()->SetSettings( settings ) )
        return false;
    m_sessions.push_back( m_nodes.back()->CreateSession() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGridLoad::PulseMembers( void )
{GUCEF_TRACE;

    for ( size_t i=1; i<m_pulses.size(); ++i )
        m_pulses[ i ]->ForceDirectPulse();
}

/*-------------------------------------------------------------------------*/

bool
CGridLoad::Setup( void )
{GUCEF_TRACE;

    const DRN::CDRNEndpoint endpoint = LoopbackEndpoint( channel, NextTestPort(), channelParams );
    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.m_sessionName = GridName;
    sessionSettings.m_topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
    sessionSettings.m_maxMembers = memberCount + 1;
    if ( !AddNode() || !m_nodes[ 0 ]->Listen( endpoint ) || !m_sessions[ 0 ]->Host( sessionSettings ) )
        return false;

    m_written.resize( keyCount, m_frame );
    m_message.resize( keyCount, 0.0f );
    if ( !isPlainMessage )
    {
        DRN::CDRNDataGridSettings settings;
        settings.m_name = GridName;
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_capacity = keyCount;
        settings.m_sendRateHz = sendRateHz;
        settings.m_maxBytesPerTick = maxBytesPerTick;
        settings.m_notify = DRN::DRN_NOTIFY_POLL;
        if ( isTyped )
            settings.m_valueType = CORE::DATATABLE_TYPE_FLOAT32;
        m_grid = m_sessions[ 0 ]->CreateGrid( settings );
        if ( GUCEF_NULL == m_grid )
            return false;
        for ( UInt32 i=0; i<keyCount; ++i )
            m_grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Float32) m_frame ) );
    }

    for ( UInt32 i=1; i<=memberCount; ++i )
    {
        if ( !AddNode() || !m_sessions[ i ]->Join( DRN::CDRNEndpointList( endpoint ), sessionSettings ) )
            return false;
        if ( !isPlainMessage )
            m_sessions[ i ]->Subscribe( GridName );
        const UInt64 start = DRN::CDRNClock::NowInMicroseconds();
        while ( !m_sessions[ i ]->IsActive() || m_sessions[ 0 ]->GetMemberCount() != i + 1 )
        {
            if ( DRN::CDRNClock::NowInMicroseconds() - start > 10000000 )
                return false;
            m_pulses[ 0 ]->ForceDirectPulse();
            m_pulses[ i ]->ForceDirectPulse();
        }
    }
    if ( isPlainMessage )
        return true;

    const UInt64 start = DRN::CDRNClock::NowInMicroseconds();
    while ( m_replicas.size() < memberCount )
    {
        if ( DRN::CDRNClock::NowInMicroseconds() - start > 60000000 )
            return false;
        m_pulses[ 0 ]->ForceDirectPulse();
        PulseMembers();
        DRN::CDRNDataGrid* replica = m_sessions[ m_replicas.size() + 1 ]->FindGrid( GridName );
        if ( GUCEF_NULL != replica && replica->IsSnapshotComplete() && replica->GetKeyCount() == keyCount )
        {
            replica->SetNotifyMode( DRN::DRN_NOTIFY_POLL );
            m_replicas.push_back( replica );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGridLoad::WriteFrame( UInt32 frame )
{GUCEF_TRACE;

    // spread over the grid, no neighbours below 100 %
    const UInt32 changed = keyCount * changedPercent / 100 > 0 ? keyCount * changedPercent / 100 : 1;
    const UInt32 step = keyCount / changed;
    const CORE::CVariant value( (Float32) frame );
    for ( UInt32 i=0; i<changed; ++i )
    {
        const UInt32 index = ( m_nextKey + i * step ) % keyCount;
        if ( isPlainMessage )
            m_message[ index ] = (Float32) frame;
        else
            m_grid->SetValueByIndex( index, value );
        m_written[ index ] = frame;
    }
    if ( step > 1 )
        m_nextKey = ( m_nextKey + 1 ) % keyCount;
}

/*-------------------------------------------------------------------------*/

bool
CGridLoad::SendMessages( void )
{GUCEF_TRACE;

    static const UInt32 ValuesPerMessage = 270;     // one datagram, encrypted
    bool isSent = true;
    for ( UInt32 first=0; first<keyCount; first+=ValuesPerMessage )
    {
        const UInt32 count = keyCount - first < ValuesPerMessage ? keyCount - first : ValuesPerMessage;
        for ( UInt32 n=1; n<=memberCount; ++n )
            isSent = m_sessions[ 0 ]->SendAppMessage( n + 1, DRN::DRN_LANE_UNRELIABLE, &m_message[ first ], count * (UInt32) sizeof( Float32 ) ) && isSent;
    }
    return isSent;
}

/*-------------------------------------------------------------------------*/

bool
CGridLoad::Run( UInt32 warmUpFrames, UInt32 frames, UInt32 frameTimeUs, bool withAges )
{GUCEF_TRACE;

    GUCEF::vector< UInt64 > times;
    times.reserve( frames );
    GUCEF::vector< UInt64 > ages( MaxAge, 0 );
    TNumberVector seen( keyCount, 0 );
    TNumberVector arrived( keyCount, 0 );
    UInt64 ageCount = 0;
    UInt64 bytesBefore = 0;
    CORE::CVariant value;
    longestWait = 0;
    allocations = 0;
    for ( UInt32 n=0; n<warmUpFrames+frames; ++n )
    {
        if ( n == warmUpFrames && GUCEF_NULL != m_grid )
            bytesBefore = m_grid->GetBytesSent();
        const UInt64 frameStart = DRN::CDRNClock::NowInMicroseconds();
        ++m_frame;

        // the writes, a pulse that sends them, and later one that takes the acknowledgements
        StartAllocationCounting();
        UInt64 cpuStart = ThreadCpuTimeNs();
        WriteFrame( m_frame );
        if ( isPlainMessage && !SendMessages() )
        {
            StopAllocationCounting();
            return false;
        }
        m_pulses[ 0 ]->ForceDirectPulse();
        UInt64 cpu = ThreadCpuTimeNs() - cpuStart;
        UInt32 allocated = StopAllocationCounting();
        PulseMembers();
        StartAllocationCounting();
        cpuStart = ThreadCpuTimeNs();
        m_pulses[ 0 ]->ForceDirectPulse();
        cpu += ThreadCpuTimeNs() - cpuStart;
        allocated += StopAllocationCounting();
        if ( n >= warmUpFrames )
        {
            times.push_back( cpu );
            allocations += allocated;
        }

        do
        {
            PulseMembers();
            if ( frameTimeUs > 0 )
                m_pulses[ 0 ]->ForceDirectPulse();
        }
        while ( DRN::CDRNClock::NowInMicroseconds() - frameStart < frameTimeUs );

        for ( UInt32 i=0; withAges && i<keyCount; ++i )
        {
            const UInt32 has = m_replicas[ 0 ]->GetValueByIndex( i, value ) ? (UInt32) value.AsFloat32() : 0;
            if ( has != seen[ i ] )
            {
                if ( n >= warmUpFrames && 0 != arrived[ i ] && n - arrived[ i ] > longestWait )
                    longestWait = n - arrived[ i ];
                seen[ i ] = has;
                arrived[ i ] = n;
            }
            if ( n >= warmUpFrames )
            {
                // of a value that was not written again since, 0
                const UInt32 age = has == m_written[ i ] ? 0 : m_frame - has;
                ++ages[ age < MaxAge ? age : MaxAge - 1 ];
                ++ageCount;
            }
        }
    }

    std::sort( times.begin(), times.end() );
    serverUsPerFrame = times.empty() ? 0.0 : (Float64) times[ times.size() / 2 ] / 1000.0;
    bytesPerFrame = GUCEF_NULL != m_grid ? (Float64) ( m_grid->GetBytesSent() - bytesBefore ) / (Float64) ( frames * memberCount ) : (Float64) keyCount * 4.0;
    UInt64 below = 0;
    medianAge = MaxAge;
    highAge = MaxAge;
    for ( UInt32 i=0; withAges && i<MaxAge; ++i )
    {
        below += ages[ i ];
        if ( MaxAge == medianAge && below * 2 >= ageCount )
            medianAge = i;
        if ( MaxAge == highAge && below * 100 >= ageCount * 99 )
            highAge = i;
    }
    return !times.empty();
}

/*-------------------------------------------------------------------------*/

bool
CGridLoad::Settle( UInt32 timeoutInMs )
{GUCEF_TRACE;

    const UInt64 start = DRN::CDRNClock::NowInMicroseconds();
    size_t member = 0;
    UInt32 key = 0;
    CORE::CVariant value;
    while ( member < m_replicas.size() )
    {
        if ( DRN::CDRNClock::NowInMicroseconds() - start > (UInt64) timeoutInMs * 1000 )
            return false;
        m_pulses[ 0 ]->ForceDirectPulse();
        PulseMembers();
        while ( member < m_replicas.size() && m_replicas[ member ]->GetValueByIndex( key, value ) && (UInt32) value.AsFloat32() == m_written[ key ] )
        {
            if ( ++key == keyCount )
            {
                key = 0;
                ++member;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
