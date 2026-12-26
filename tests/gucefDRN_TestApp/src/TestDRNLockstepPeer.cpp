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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#include "TestDRNLossyChannel.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNLockstepPeer.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLockstepPeer::CIdlePart::CIdlePart( void )
    : DRN::CIDRNSessionPart()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepPeer::CIdlePart::~CIdlePart()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::CIdlePart::OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, DRN::CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::CIdlePart::OnPartTick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::CIdlePart::OnPartReset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepPeer::CTestDRNLockstepPeer( void )
    : CORE::CObserver()
    , nodeSettings()
    , session( GUCEF_NULL )
    , lockstep( GUCEF_NULL )
    , model()
    , elects( false )
    , electsItself( false )
    , isEligible( true )
    , maxContributionBytes( 0 )
    , closeInEvent( false )
    , closedInEvent( false )
    , frozen( false )
    , updateEveryMs( 0 )
    , commandsPerMille( 400 )
    , maxNoiseSize( 40 )
    , noise( 1 )
    , issuedCommands( 0 )
    , acceptedCount( 0 )
    , removedCount( 0 )
    , startedCount( 0 )
    , stalledCount( 0 )
    , resumedCount( 0 )
    , droppedMembers()
    , droppedAtTurn()
    , addedMembers()
    , addedAtTurn()
    , delays()
    , delayTurns()
    , logMembers()
    , desyncCount( 0 )
    , endedCount( 0 )
    , lastStall()
    , desync()
    , m_pulseGenerator( GUCEF_NEW CORE::CPulseGenerator() )
    , m_node( GUCEF_NULL )
    , m_ownEndpoint()
    , m_idleRoster()
    , m_lastCommandTurn( GUCEF_UINT32MAX )
    , m_nextWork( 0 )
{GUCEF_TRACE;

    nodeSettings.m_pulseIntervalMs = 1;
    nodeSettings.m_echoIntervalMs = 100;
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepPeer::~CTestDRNLockstepPeer()
{GUCEF_TRACE;

    Stop();
    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestDRNLockstepPeer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "CTestDRNLockstepPeer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::OpenLockstep( const DRN::CDRNLockstepSettings& settings, const CORE::CDynamicBuffer* rejoinToken )
{GUCEF_TRACE;

    if ( GUCEF_NULL == lockstep )
    {
        lockstep = &session->GetLockstep();
        SubscribeTo( lockstep );
    }
    return lockstep->Open( model, settings, "member", rejoinToken );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::SetElection( DRN::CDRNSessionSettings& settings ) const
{GUCEF_TRACE;

    settings.m_leaderElection.m_enabled = elects;
    settings.m_leaderElection.m_eligible = isEligible;
    if ( maxContributionBytes > 0 )
        settings.m_leaderElection.m_maxContributionBytes = maxContributionBytes;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::CreateSession( void )
{GUCEF_TRACE;

    m_node = GUCEF_NEW DRN::CDRNNode( m_pulseGenerator );
    m_node->SetSettings( nodeSettings );
    session = m_node->CreateSession();
    if ( elects && !electsItself )
        DRN::CDRNSessionTestAccess::SwapPart( *session, DRN::DRN_SESSION_ROSTER, &m_idleRoster );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::HostSessionOnly( const DRN::CDRNEndpoint& endpoint, const DRN::CDRNLockstepSettings& settings, DRN::TDRNTopology topology, bool enabled )
{GUCEF_TRACE;

    CreateSession();
    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.m_sessionName = "lockstep";
    sessionSettings.m_topology = topology;
    sessionSettings.m_lockstep = settings;
    sessionSettings.m_lockstep.SetIsEnabled( enabled );
    SetElection( sessionSettings );
    return m_node->Listen( endpoint ) && session->Host( sessionSettings );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::Host( const DRN::CDRNEndpoint& endpoint, const DRN::CDRNLockstepSettings& settings, DRN::TDRNTopology topology )
{GUCEF_TRACE;

    if ( !HostSessionOnly( endpoint, settings, topology ) )
        return false;
    // with the settings of the session
    lockstep = &session->GetLockstep();
    SubscribeTo( lockstep );
    return lockstep->Open( model, "host" );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::JoinSessionOnly( const DRN::CDRNEndpoint& endpoint, const DRN::CDRNEndpoint* ownEndpoint )
{GUCEF_TRACE;

    CreateSession();
    if ( GUCEF_NULL != ownEndpoint && !m_node->Listen( *ownEndpoint ) )
        return false;
    if ( GUCEF_NULL != ownEndpoint )
        m_ownEndpoint = *ownEndpoint;
    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.m_sessionName = "lockstep";
    SetElection( sessionSettings );
    return session->Join( DRN::CDRNEndpointList( endpoint ), sessionSettings );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::Join( const DRN::CDRNEndpoint& endpoint, const DRN::CDRNLockstepSettings& settings, const CORE::CDynamicBuffer* rejoinToken, const DRN::CDRNEndpoint* ownEndpoint )
{GUCEF_TRACE;

    return JoinSessionOnly( endpoint, ownEndpoint ) && OpenLockstep( settings, rejoinToken );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::JoinSessionAgain( const DRN::CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    session->Leave();
    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.m_sessionName = "lockstep";
    SetElection( sessionSettings );
    return session->Join( DRN::CDRNEndpointList( endpoint ), sessionSettings );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::Pump( void )
{GUCEF_TRACE;

    if ( frozen || GUCEF_NULL == m_node )
        return;
    if ( updateEveryMs > 0 )
    {
        UInt64 now = DRN::CDRNClock::NowInMilliseconds();
        if ( now < m_nextWork )
            return;
        m_nextWork = now + updateEveryMs;
    }
    m_pulseGenerator->ForceDirectPulse();
    if ( GUCEF_NULL == lockstep )
        return;
    if ( IsRunning() && commandsPerMille > 0 && lockstep->GetTurn() != m_lastCommandTurn )
    {
        m_lastCommandTurn = lockstep->GetTurn();
        noise = noise * 1103515245u + 12345u;
        if ( ( noise >> 16 ) % 1000 < commandsPerMille )
        {
            UInt32 count = 1 + ( noise >> 26 ) % 3;
            CORE::CDynamicBuffer command;
            for ( UInt32 i=0; i<count; ++i )
            {
                CTestDRNLockstepModel::MakeCommand( issuedCommands + 1, maxNoiseSize > 0 ? ( noise >> 12 ) % maxNoiseSize : 0, noise, command );
                if ( lockstep->IssueCommand( command.GetConstBufferPtr(), command.GetDataSize() ) )
                    ++issuedCommands;
            }
        }
    }
    lockstep->Update();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::Stop( bool silent )
{GUCEF_TRACE;

    if ( GUCEF_NULL != lockstep )
        UnsubscribeFrom( *lockstep );
    if ( silent && GUCEF_NULL != m_node )
    {
        // a channel that is closed first cannot tell anybody that the rest goes
        DRN::TDRNPeerLinkVector links;
        m_node->GetLinks( links );
        for ( size_t i=0; i<links.size(); ++i )
            if ( !links[ i ]->GetChannel().IsNULL() )
                links[ i ]->GetChannel()->Close();
    }
    lockstep = GUCEF_NULL;
    session = GUCEF_NULL;
    if ( GUCEF_NULL != m_node )
        m_node->Stop();
    GUCEF_DELETE m_node;
    m_node = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::IsRunning( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != lockstep && DRN::CDRNLockstep::LOCKSTEPSTATE_RUNNING == lockstep->GetState();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepPeer::HasEnded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != lockstep && DRN::CDRNLockstep::LOCKSTEPSTATE_ENDED == lockstep->GetState();
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepPeer::GetDroppedPacketCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    DRN::TDRNPeerLinkVector links;
    if ( GUCEF_NULL != m_node )
        m_node->GetLinks( links );
    for ( size_t i=0; i<links.size(); ++i )
    {
        DRN::CIDRNChannelPtr channel = links[ i ]->GetChannel();
        if ( !channel.IsNULL() && channel->GetClassTypeName() == CDRNLossyChannel::ClassTypeName() )
            count += static_cast< CDRNLossyChannel* >( channel.GetPointerAlways() )->GetDroppedCount();
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepPeer::GetRttUs( void ) const
{GUCEF_TRACE;

    UInt32 rtt = 0;
    DRN::TDRNPeerLinkVector links;
    if ( GUCEF_NULL != m_node )
        m_node->GetLinks( links );
    for ( size_t i=0; i<links.size(); ++i )
    {
        DRN::CDRNLatencyInfo latency;
        links[ i ]->GetLatencyInfo( latency );
        if ( latency.smoothedRtt > rtt )
            rtt = latency.smoothedRtt;
    }
    return rtt;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepPeer::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    typedef DRN::CDRNLockstep TSession;
    if ( notifier != static_cast< CORE::CNotifier* >( lockstep ) || GUCEF_NULL == lockstep )
        return;
    UInt32 value = 0;
    if ( GUCEF_NULL != eventData && TSession::StalledEvent != eventId && TSession::DesyncEvent != eventId )
        value = static_cast< CORE::TCloneableUInt32* >( eventData )->GetData();

    if ( TSession::MemberAcceptedEvent == eventId ) ++acceptedCount;
    else
    if ( TSession::MemberRemovedEvent == eventId ) ++removedCount;
    else
    if ( TSession::StartedEvent == eventId )
    {
        ++startedCount;
        if ( closeInEvent )
            closedInEvent = lockstep->Close();
    }
    else
    if ( TSession::StalledEvent == eventId )
    {
        ++stalledCount;
        lastStall = static_cast< DRN::CDRNLockstepStallEventData* >( eventData )->GetData();
    }
    else
    if ( TSession::ResumedEvent == eventId ) ++resumedCount;
    else
    if ( TSession::MemberDroppedEvent == eventId )
    {
        droppedMembers.push_back( value );
        droppedAtTurn.push_back( lockstep->GetTurn() );
    }
    else
    if ( TSession::MemberAddedEvent == eventId )
    {
        addedMembers.push_back( value );
        addedAtTurn.push_back( lockstep->GetTurn() );
    }
    else
    if ( TSession::InputDelayChangedEvent == eventId )
    {
        delays.push_back( value );
        delayTurns.push_back( lockstep->GetTurn() );
    }
    else
    if ( TSession::DesyncEvent == eventId )
    {
        ++desyncCount;
        desync = static_cast< DRN::CDRNLockstepDesyncEventData* >( eventData )->GetData();
    }
    else
    if ( TSession::MemberLogEvent == eventId ) logMembers.push_back( value );
    else
    if ( TSession::EndedEvent == eventId ) ++endedCount;
}

/*-------------------------------------------------------------------------*/
