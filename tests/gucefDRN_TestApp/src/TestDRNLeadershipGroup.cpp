/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestDRNLeadershipGroup.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNSessionTestAccess.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Counts the messages of the application a session gets */
class CTestDRNAppMessageCounter : public CORE::CObserver
{
    public:

    CTestDRNAppMessageCounter( void ) : CORE::CObserver(), count( 0 ) {}
    virtual ~CTestDRNAppMessageCounter() { SignalUpcomingObserverDestruction(); }

    UInt32 count;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::AppMessageEvent == eventid )
            ++count;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLeadershipGroup::CIdlePart::CIdlePart( void )
    : DRN::CIDRNSessionPart()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipGroup::CIdlePart::~CIdlePart()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::CIdlePart::OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, DRN::CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipGroup::CIdlePart::OnPartTick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipGroup::CIdlePart::OnPartReset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipGroup::CTestDRNLeadershipGroup( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType )
    : CTestDRNLeadershipDriver::CPump()
    , nodeSettings()
    , sessionSettings()
    , channelParams()
    , driver( *this )
    , m_idleRoster()
    , m_idleLeader()
    , m_channelType( channelType )
    , m_nodes()
    , m_sessions()
    , m_endpoints()
    , m_isAway()
{GUCEF_TRACE;

    nodeSettings.m_echoIntervalMs = 50;
    nodeSettings.m_pulseIntervalMs = 1;
    sessionSettings.m_sessionName = name;
    sessionSettings.m_topology = topology;
    sessionSettings.m_leaderElection.m_enabled = true;
}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipGroup::~CTestDRNLeadershipGroup()
{GUCEF_TRACE;

    CDRNLossyChannel::ClearBlocked();
    for ( UInt32 i=0; i<m_nodes.size(); ++i )
    {
        m_nodes[ i ]->Stop();
        GUCEF_DELETE m_nodes[ i ];
    }
}

/*-------------------------------------------------------------------------*/

DRN::CDRNSession&
CTestDRNLeadershipGroup::operator[]( UInt32 index )
{GUCEF_TRACE;

    return *m_sessions[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLeadershipGroup::GetSize( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sessions.size();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipGroup::PumpNodes( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::Prepare( void )
{GUCEF_TRACE;

    DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
    node->SetSettings( nodeSettings );
    m_nodes.push_back( node );
    m_endpoints.push_back( DRNTEST::LoopbackEndpoint( m_channelType, DRNTEST::NextTestPort(), channelParams ) );
    m_sessions.push_back( node->CreateSession() );
    DRN::CDRNSessionTestAccess::SwapPart( *m_sessions.back(), DRN::DRN_SESSION_ROSTER, &m_idleRoster );
    DRN::CDRNSessionTestAccess::SwapPart( *m_sessions.back(), DRN::DRN_SESSION_SUSPECT, &m_idleLeader );      // the driver changes the leader
    m_isAway.push_back( false );
    return node->Listen( m_endpoints.back() );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::Host( void )
{GUCEF_TRACE;

    if ( !m_sessions[ 0 ]->Host( sessionSettings ) )
        return false;
    driver.AddSession( *m_sessions[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::Join( UInt32 index, UInt32 atIndex )
{GUCEF_TRACE;

    UInt32 memberCount = m_sessions[ atIndex ]->GetMemberCount();
    if ( !m_sessions[ index ]->Join( DRN::CDRNEndpointList( m_endpoints[ atIndex ] ), sessionSettings ) )
        return false;
    while ( DRN::CDRNSession::SESSIONSTATE_JOINING == m_sessions[ index ]->GetState() )
    {
        // the session has a timeout of its own
        PumpNodes();
        MT::ThreadDelay( 1 );
    }
    if ( !m_sessions[ index ]->IsActive() )
        return false;
    driver.AddSession( *m_sessions[ index ] );
    return WaitUntilLinked( memberCount + 1 );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::Start( UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !Prepare() || !( 0 == i ? Host() : Join( i ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::AreLinked( UInt32 memberCount )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        if ( DRN::CDRNSession::SESSIONSTATE_JOINING == m_sessions[ i ]->GetState() )
            return false;
        if ( m_isAway[ i ] || !m_sessions[ i ]->IsActive() )
            continue;
        if ( m_sessions[ i ]->GetMemberCount() != memberCount )
            return false;
        for ( UInt32 n=0; n<m_sessions.size(); ++n )
        {
            if ( n != i && !m_isAway[ n ] && m_sessions[ n ]->IsActive() &&
                 !DRN::CDRNSessionTestAccess::IsLinked( *m_sessions[ i ], m_sessions[ n ]->GetLocalPeerId() ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::WaitUntilLinked( UInt32 memberCount, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( !AreLinked( memberCount ) )
    {
        if ( DRN::CDRNClock::NowInMilliseconds() >= end )
            return false;
        PumpNodes();
        MT::ThreadDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::TakeAway( UInt32 index )
{GUCEF_TRACE;

    m_isAway[ index ] = true;
    return driver.TakeAway( *m_sessions[ index ] );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::IsAway( UInt32 index ) const
{GUCEF_TRACE;

    return m_isAway[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipGroup::IsDataFlowing( UInt32 timeoutInMs )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > here;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        if ( !m_isAway[ i ] && m_sessions[ i ]->IsActive() )
            here.push_back( i );
    }
    CTestDRNAppMessageCounter counter;
    for ( UInt32 i=0; i<here.size(); ++i )
        counter.SubscribeTo( m_sessions[ here[ i ] ] );
    for ( UInt32 i=0; i<here.size(); ++i )
    {
        for ( UInt32 n=0; n<here.size(); ++n )
        {
            if ( n != i && !m_sessions[ here[ i ] ]->SendAppMessage( m_sessions[ here[ n ] ]->GetLocalPeerId(), DRN::DRN_LANE_RELIABLE_ORDERED, "data", 4 ) )
                return false;
        }
    }
    return DRNTEST::PumpUntil( counter.count, (UInt32) ( here.size() * ( here.size() - 1 ) ), timeoutInMs );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipGroup::Block( UInt32 fromIndex, UInt32 toIndex, bool isBlocked )
{GUCEF_TRACE;

    CDRNLossyChannel::SetBlocked( m_endpoints[ fromIndex ].GetPort(), m_endpoints[ toIndex ].GetPort(), isBlocked );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipGroup::BlockPair( UInt32 indexA, UInt32 indexB, bool isBlocked )
{GUCEF_TRACE;

    Block( indexA, indexB, isBlocked );
    Block( indexB, indexA, isBlocked );
}
