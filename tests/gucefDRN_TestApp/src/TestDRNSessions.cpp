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

#include <exception>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNLossyChannel.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNTestUtils.h"
#include "TestDRNSessions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

typedef GUCEF::vector< CORE::CString > TStringVector;

/*-------------------------------------------------------------------------*/

/**
 *  Counts the pulses of a pulse generator and remembers the threads they came on
 */
class CPulseThreadRecorder : public CORE::CObserver
{
    public:

    MT::CTAtomic< UInt32 > pulses;
    MT::CTAtomic< TThreadId > pulseThread;
    MT::CTAtomic< UInt32 > otherThreadPulses;

    CPulseThreadRecorder( void ) : CORE::CObserver(), pulses( 0 ), pulseThread( 0 ), otherThreadPulses( 0 ) {}
    virtual ~CPulseThreadRecorder() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CORE::CPulseGenerator::PulseEvent != eventid )
            return;
        const TThreadId thread = MT::GetCurrentThreadID();
        TThreadId expected = 0;
        if ( !pulseThread.CompareExchangeStrong( expected, thread ) && expected != thread )
            ++otherThreadPulses;
        ++pulses;
    }
};

/*-------------------------------------------------------------------------*/

/** Records what a session tells the application */
class CSessionRecorder : public CORE::CObserver
{
    public:

    CSessionRecorder( void )
        : joined( 0 ), joinFailed( 0 ), memberJoined( 0 ), memberLeft( 0 ), closed( 0 ), appMessages( 0 )
        , localPeerId( 0 ), closedReason( 0 ), joinFailedText(), appLog(), leftPeers(), eventThreadId( 0 ), wrongThreadEvents( 0 ), expectedThreadId( 0 )
    {}

    virtual ~CSessionRecorder() { SignalUpcomingObserverDestruction(); }

    UInt32 joined;
    UInt32 joinFailed;
    UInt32 memberJoined;
    UInt32 memberLeft;
    UInt32 closed;
    UInt32 appMessages;
    UInt32 localPeerId;
    UInt32 closedReason;
    CORE::CString joinFailedText;
    TStringVector appLog;
    GUCEF::vector< UInt32 > leftPeers;
    TThreadId eventThreadId;
    UInt32 wrongThreadEvents;
    TThreadId expectedThreadId;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( DRN::CDRNSession::JoinedEvent == eventid || DRN::CDRNSession::JoinFailedEvent == eventid ||
                DRN::CDRNSession::MemberJoinedEvent == eventid || DRN::CDRNSession::MemberLeftEvent == eventid ||
                DRN::CDRNSession::SessionClosedEvent == eventid || DRN::CDRNSession::AppMessageEvent == eventid ) )
            return;

        eventThreadId = MT::GetCurrentThreadID();
        if ( 0 != expectedThreadId && eventThreadId != expectedThreadId )
            ++wrongThreadEvents;

        if ( DRN::CDRNSession::JoinedEvent == eventid )
        {
            localPeerId = static_cast< CORE::TCloneableUInt32* >( eventdata )->GetData();
            ++joined;
        }
        else
        if ( DRN::CDRNSession::JoinFailedEvent == eventid )
        {
            joinFailedText = static_cast< CORE::TCloneableString* >( eventdata )->GetData();
            ++joinFailed;
        }
        else
        if ( DRN::CDRNSession::MemberJoinedEvent == eventid )
            ++memberJoined;
        else
        if ( DRN::CDRNSession::MemberLeftEvent == eventid )
        {
            leftPeers.push_back( static_cast< DRN::CDRNSessionMemberEventData* >( eventdata )->GetData().m_peerId );
            ++memberLeft;
        }
        else
        if ( DRN::CDRNSession::SessionClosedEvent == eventid )
        {
            closedReason = static_cast< CORE::TCloneableUInt32* >( eventdata )->GetData();
            ++closed;
        }
        else
        if ( DRN::CDRNSession::AppMessageEvent == eventid )
        {
            const DRN::CDRNAppMessage& message = static_cast< DRN::CDRNAppMessageEventData* >( eventdata )->GetData();
            CORE::CString text( static_cast< const char* >( message.m_payload.GetConstBufferPtr() ), message.m_payload.GetDataSize() );
            appLog.push_back( CORE::UInt32ToString( message.m_fromPeer ) + ">" + CORE::UInt32ToString( message.m_toPeer ) +
                              " lane " + CORE::UInt32ToString( message.m_lane ) + " " + text );
            ++appMessages;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** All recorders reached a count */
class CAllCondition : public CTestCondition
{
    public:
    enum TWhat { MEMBERS, DIRECT_LINKS, APP_MESSAGES, MEMBER_LEFT, CLOSED };
    CAllCondition( GUCEF::vector< DRN::CDRNSession* >& sessions, GUCEF::vector< CSessionRecorder* >& recorders, TWhat what, UInt32 expected, UInt32 first, UInt32 last )
        : m_sessions( sessions ), m_recorders( recorders ), m_what( what ), m_expected( expected ), m_first( first ), m_last( last ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( UInt32 i=m_first; i<=m_last; ++i )
        {
            UInt32 value = 0;
            switch ( m_what )
            {
                case MEMBERS: value = m_sessions[ i ]->GetMemberCount(); break;
                case DIRECT_LINKS: value = m_sessions[ i ]->GetDirectLinkCount(); break;
                case APP_MESSAGES: value = m_recorders[ i ]->appMessages; break;
                case MEMBER_LEFT: value = m_recorders[ i ]->memberLeft; break;
                case CLOSED: value = m_recorders[ i ]->closed; break;
            }
            if ( value < m_expected )
                return false;
        }
        return true;
    }
    private:
    GUCEF::vector< DRN::CDRNSession* >& m_sessions;
    GUCEF::vector< CSessionRecorder* >& m_recorders;
    TWhat m_what;
    UInt32 m_expected;
    UInt32 m_first;
    UInt32 m_last;
};

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinSorted( TStringVector values )
{
    std::sort( values.begin(), values.end() );
    CORE::CString result;
    for ( UInt32 i=0; i<values.size(); ++i )
        result += ( i > 0 ? "|" : "" ) + values[ i ];
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  The same scenario for every topology: N members join one after the other, every member sends a message to all
 *  and one to the next member, the last member leaves, then the host ends the session.
 *  @param minors the minor of the protocol that each member speaks, GUCEF_NULL = that of this node
 *  @return a description of what the application of every member saw, empty when a step did not complete
 */
static CORE::CString
RunSessionScenario( DRN::TDRNTopology topology, UInt32 peerCount, const CORE::CString& channelType, bool ownThread, CORE::CString& failedStep, const UInt8* minors = GUCEF_NULL )
{
    GUCEF::vector< DRN::CDRNNode* > nodes;
    GUCEF::vector< DRN::CDRNSession* > sessions;
    GUCEF::vector< CSessionRecorder* > recorders;
    GUCEF::vector< DRN::CDRNEndpoint > endpoints;
    CORE::CString result;
    TThreadId mainThreadId = MT::GetCurrentThreadID();
    CORE::CString sessionName = "arena-" + CORE::UInt32ToString( peerCount ) + "-" + CORE::UInt32ToString( (UInt32) topology );

    for ( UInt32 i=0; i<peerCount; ++i )
    {
        DRN::CDRNNodeSettings settings;
        settings.m_echoIntervalMs = 50;
        settings.m_pulseIntervalMs = 1;
        settings.m_ownThread = ownThread;
        settings.m_protocolMinor = GUCEF_NULL != minors ? minors[ i ] : settings.m_protocolMinor;
        DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
        node->SetSettings( settings );
        nodes.push_back( node );
        endpoints.push_back( LoopbackEndpoint( channelType, NextTestPort() ) );
        if ( !node->Listen( endpoints.back() ) )
            failedStep = "listen";
        sessions.push_back( node->CreateSession() );
        CSessionRecorder* recorder = GUCEF_NEW CSessionRecorder();
        recorder->expectedThreadId = mainThreadId;
        recorder->SubscribeTo( sessions.back() );
        recorders.push_back( recorder );
    }

    do
    {
        if ( !failedStep.IsNULLOrEmpty() )
            break;

        DRN::CDRNSessionSettings hostSettings;
        hostSettings.m_sessionName = sessionName;
        hostSettings.m_topology = topology;
        if ( !sessions[ 0 ]->Host( hostSettings ) )
        {
            failedStep = "host";
            break;
        }

        DRN::CDRNSessionSettings joinSettings;
        joinSettings.m_sessionName = sessionName;
        for ( UInt32 i=1; i<peerCount; ++i )
        {
            if ( !sessions[ i ]->Join( DRN::CDRNEndpointList( endpoints[ 0 ] ), joinSettings ) || !PumpUntil( recorders[ i ]->joined, 1, 10000 ) )
            {
                failedStep = "join " + CORE::UInt32ToString( i );
                break;
            }
        }
        if ( !failedStep.IsNULLOrEmpty() )
            break;

        CAllCondition allMembers( sessions, recorders, CAllCondition::MEMBERS, peerCount, 0, peerCount-1 );
        if ( !PumpUntil( allMembers, 10000 ) )
        {
            failedStep = "membership";
            break;
        }
        if ( DRN::DRN_TOPOLOGY_PEER_TO_PEER == topology )
        {
            CAllCondition mesh( sessions, recorders, CAllCondition::DIRECT_LINKS, peerCount-1, 0, peerCount-1 );
            if ( !PumpUntil( mesh, 10000 ) )
            {
                failedStep = "mesh";
                break;
            }
        }

        // every member to all, on the reliable ordered lane and on the unreliable one
        for ( UInt32 i=0; i<peerCount; ++i )
        {
            CORE::CString text = "hello from " + CORE::UInt32ToString( sessions[ i ]->GetLocalPeerId() );
            if ( !sessions[ i ]->SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, text.C_String(), text.Length() ) ||
                 !sessions[ i ]->SendAppMessage( 0, DRN::DRN_LANE_UNRELIABLE, text.C_String(), text.Length() ) )
                failedStep = "send to all";
        }
        CAllCondition toAll( sessions, recorders, CAllCondition::APP_MESSAGES, 2 * ( peerCount-1 ), 0, peerCount-1 );
        if ( !failedStep.IsNULLOrEmpty() || !PumpUntil( toAll, 10000 ) )
        {
            if ( failedStep.IsNULLOrEmpty() )
                failedStep = "receive to all";
            break;
        }

        // every member to the next one
        for ( UInt32 i=0; i<peerCount; ++i )
        {
            UInt32 to = sessions[ ( i + 1 ) % peerCount ]->GetLocalPeerId();
            CORE::CString text = "just for " + CORE::UInt32ToString( to );
            if ( !sessions[ i ]->SendAppMessage( to, DRN::DRN_LANE_RELIABLE_UNORDERED, text.C_String(), text.Length() ) )
                failedStep = "send to one";
        }
        CAllCondition toOne( sessions, recorders, CAllCondition::APP_MESSAGES, 2 * ( peerCount-1 ) + 1, 0, peerCount-1 );
        if ( !failedStep.IsNULLOrEmpty() || !PumpUntil( toOne, 10000 ) )
        {
            if ( failedStep.IsNULLOrEmpty() )
                failedStep = "receive to one";
            break;
        }
        PumpFor( 50 );

        // the last member leaves
        sessions[ peerCount-1 ]->Leave();
        CAllCondition left( sessions, recorders, CAllCondition::MEMBER_LEFT, 1, 0, peerCount-2 );
        if ( !PumpUntil( left, 10000 ) )
        {
            failedStep = "leave";
            break;
        }
        CAllCondition fewer( sessions, recorders, CAllCondition::MEMBERS, peerCount-1, 0, peerCount-2 );
        if ( !PumpUntil( fewer, 10000 ) )
        {
            failedStep = "member count after leave";
            break;
        }

        // the host ends the session
        sessions[ 0 ]->Leave();
        if ( peerCount > 2 )
        {
            CAllCondition ended( sessions, recorders, CAllCondition::CLOSED, 1, 1, peerCount-2 );
            if ( !PumpUntil( ended, 10000 ) )
            {
                failedStep = "session end";
                break;
            }
        }
        PumpFor( 50 );

        for ( UInt32 i=0; i<peerCount; ++i )
        {
            CSessionRecorder& recorder = *recorders[ i ];
            TStringVector left;
            for ( UInt32 n=0; n<recorder.leftPeers.size(); ++n )
                left.push_back( CORE::UInt32ToString( recorder.leftPeers[ n ] ) );
            result += "member " + CORE::UInt32ToString( 0 == i ? 1 : recorder.localPeerId ) +
                      " joined " + CORE::UInt32ToString( recorder.joined ) +
                      " saw " + CORE::UInt32ToString( recorder.memberJoined ) + " join" +
                      " [" + JoinSorted( recorder.appLog ) + "]" +
                      " left [" + JoinSorted( left ) + "]" +
                      " closed " + CORE::UInt32ToString( recorder.closed ) + " reason " + CORE::UInt32ToString( recorder.closedReason ) +
                      " wrong thread " + CORE::UInt32ToString( recorder.wrongThreadEvents ) + "\n";
        }
    }
    while ( false );

    for ( UInt32 i=0; i<peerCount; ++i )
    {
        GUCEF_DELETE recorders[ i ];
        nodes[ i ]->Stop();
        GUCEF_DELETE nodes[ i ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** Whether a session has the wanted number of direct links */
class CDirectLinksCondition : public CTestCondition
{
    public:
    CDirectLinksCondition( DRN::CDRNSession& session, UInt32 count ) : m_session( session ), m_count( count ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_session.GetDirectLinkCount() == m_count; }
    private:
    DRN::CDRNSession& m_session;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------*/

/** Whether a stream was read up to a number of entries, reading what is there */
class CStreamReadCondition : public CTestCondition
{
    public:
    CStreamReadCondition( DRN::CDRNDataStream& stream, UInt32& next, UInt32 end ) : inOrder( true ), m_stream( stream ), m_next( next ), m_end( end ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CDynamicBuffer entry;
        while ( m_stream.ReadNextEntry( entry ) )
        {
            UInt32 value = 0;
            if ( sizeof( value ) == entry.GetDataSize() )
                memcpy( &value, entry.GetConstBufferPtr(), sizeof( value ) );
            inOrder = inOrder && value == m_next;
            ++m_next;
        }
        return m_next >= m_end;
    }
    bool inOrder;
    private:
    DRN::CDRNDataStream& m_stream;
    UInt32& m_next;
    UInt32 m_end;
};

/*-------------------------------------------------------------------------*/

/** Lets everybody join, and ends the session when it is asked */
class CLeavingPolicy : public DRN::CDRNDefaultAccessPolicy
{
    public:

    CLeavingPolicy( void ) : DRN::CDRNDefaultAccessPolicy(), session( GUCEF_NULL ) {}
    virtual ~CLeavingPolicy() {}
    virtual bool MayJoin( const DRN::CDRNPeerLink& /* link */, const CORE::CString& /* sessionName */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        session->Leave();
        return true;
    }

    DRN::CDRNSession* session;
};

/*-------------------------------------------------------------------------*/

/** Ends the session when it hears that a member joined */
class CLeavingObserver : public CORE::CObserver
{
    public:

    CLeavingObserver( void ) : CORE::CObserver(), session( GUCEF_NULL ) {}
    virtual ~CLeavingObserver() { SignalUpcomingObserverDestruction(); }

    DRN::CDRNSession* session;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::MemberJoinedEvent == eventid )
            session->Leave();
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the members it hears of */
class CMemberCountingComponent : public DRN::CIDRNSessionComponent
{
    public:

    CMemberCountingComponent( void ) : DRN::CIDRNSessionComponent(), joined( 0 ) {}
    virtual ~CMemberCountingComponent() {}
    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE { return DRN::DRN_MSGCLASS_RPC; }
    virtual void OnSessionMessage( DRN::CDRNSession& /* session */, DRN::CDRNPeerLink& /* link */, UInt32 /* fromPeerId */, const DRN::CDRNLinkMessage& /* message */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnSessionTick( DRN::CDRNSession& /* session */, UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnMemberJoined( DRN::CDRNSession& /* session */, UInt32 /* peerId */ ) GUCEF_VIRTUAL_OVERRIDE { ++joined; }

    UInt32 joined;
};

/*-------------------------------------------------------------------------*/

/** Closes the session when a member is admitted */
class CClosingPart : public DRN::CIDRNSessionPart
{
    public:

    CClosingPart( void ) : DRN::CIDRNSessionPart(), session( GUCEF_NULL ), admitted( 0 ) {}
    virtual ~CClosingPart() {}
    virtual bool OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, DRN::CDRNWireReader& /* reader */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void OnPartTick( UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnMemberAdmitted( UInt32 /* peerId */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++admitted;
        DRN::CDRNSessionTestAccess::CloseByVote( *session, "test" );
    }

    DRN::CDRNSession* session;
    UInt32 admitted;
};

/*-------------------------------------------------------------------------*/

/** A session with a host (index 0, peer id 1) and members that join one by one, each on a node of its own */
class CTestSessionGroup
{
    public:

    CTestSessionGroup( void )
        : nodeSettings(), sessionSettings(), channelType( "tcp" ), nodes(), sessions(), recorders(), endpoints()
    {
        nodeSettings.m_echoIntervalMs = 50;
        nodeSettings.m_pulseIntervalMs = 1;
        sessionSettings.m_sessionName = "group";
        sessionSettings.m_topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER;
        sessionSettings.m_directLinkRetryMs = 100;
    }

    ~CTestSessionGroup()
    {
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            GUCEF_DELETE recorders[ i ];
            nodes[ i ]->Stop();
            GUCEF_DELETE nodes[ i ];
        }
    }

    /** A node that listens, with a session that is not used yet */
    UInt32 AddNode( void )
    {
        DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
        nodes.push_back( node );
        sessions.push_back( node->CreateSession() );
        recorders.push_back( GUCEF_NEW CSessionRecorder() );
        recorders.back()->SubscribeTo( sessions.back() );
        endpoints.push_back( LoopbackEndpoint( channelType, NextTestPort() ) );
        node->SetSettings( nodeSettings );
        node->Listen( endpoints.back() );
        return (UInt32) nodes.size() - 1;
    }

    /** A member joins at the endpoint (that of the host by default) */
    bool AddMember( const DRN::CDRNEndpoint* hostEndpoint = GUCEF_NULL )
    {
        UInt32 i = AddNode();
        return sessions[ i ]->Join( DRN::CDRNEndpointList( GUCEF_NULL != hostEndpoint ? *hostEndpoint : endpoints[ 0 ] ), sessionSettings ) &&
               PumpUntil( recorders[ i ]->joined, 1 );
    }

    /** The host and count-1 members, all linked with each other */
    bool Setup( UInt32 count )
    {
        if ( !sessions[ AddNode() ]->Host( sessionSettings ) )
            return false;
        for ( UInt32 i=1; i<count; ++i )
            if ( !AddMember() )
                return false;
        return IsComplete();
    }

    /** The process of a member ends without a word; true when the host lost the link with it */
    bool Vanish( UInt32 index )
    {
        const UInt32 peerId = sessions[ index ]->GetLocalPeerId();
        DRN::CDRNSessionTestAccess::CutLinks( *sessions[ index ] );
        nodes[ index ]->Stop();
        for ( UInt32 i=0; i<1000 && DRN::CDRNSessionTestAccess::IsLinked( *sessions[ 0 ], peerId ); ++i )
            PumpFor( 10 );
        return !DRN::CDRNSessionTestAccess::IsLinked( *sessions[ 0 ], peerId );
    }

    /** Waits until everybody knows everybody, in a mesh with direct links */
    bool IsComplete( void )
    {
        UInt32 count = (UInt32) sessions.size();
        CAllCondition members( sessions, recorders, CAllCondition::MEMBERS, count, 0, count-1 );
        CAllCondition links( sessions, recorders, CAllCondition::DIRECT_LINKS, count-1, 0, count-1 );
        return PumpUntil( members ) && ( DRN::DRN_TOPOLOGY_PEER_TO_PEER != sessionSettings.m_topology || PumpUntil( links ) );
    }

    /** Sends a session message to a member over the direct link with it, as a member that does not keep to the rules can */
    bool SendRaw( UInt32 from, UInt32 toPeerId, UInt32 opcode, DRN::CDRNWireWriter& writer, const CORE::CDynamicBuffer& payload )
    {
        DRN::CDRNPeerLinkPtr link = sessions[ from ]->GetLinkToMember( toPeerId );
        return !link.IsNULL() && link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, opcode, payload.GetConstBufferPtr(), writer.GetOffset() );
    }

    /** Whether a message of one member arrives at another one */
    bool CanTalk( UInt32 from, UInt32 to )
    {
        UInt32 before = recorders[ to ]->appMessages;
        return sessions[ from ]->SendAppMessage( sessions[ to ]->GetLocalPeerId(), DRN::DRN_LANE_RELIABLE_ORDERED, "x", 1 ) &&
               PumpUntil( recorders[ to ]->appMessages, before + 1 );
    }

    DRN::CDRNNodeSettings nodeSettings;
    DRN::CDRNSessionSettings sessionSettings;
    CORE::CString channelType;
    GUCEF::vector< DRN::CDRNNode* > nodes;
    GUCEF::vector< DRN::CDRNSession* > sessions;
    GUCEF::vector< CSessionRecorder* > recorders;
    GUCEF::vector< DRN::CDRNEndpoint > endpoints;

    private:

    CTestSessionGroup( const CTestSessionGroup& src );
    CTestSessionGroup& operator=( const CTestSessionGroup& src );
};

/*-------------------------------------------------------------------------*/

/** A node that speaks the session protocol by hand */
class CRawSessionEnd
{
    public:

    CRawSessionEnd( void ) : node(), recorder(), connector(), link(), result( 0 ), peerId( 0 ) { recorder.WatchNode( node ); }
    ~CRawSessionEnd() { connector.Unlink(); link.Unlink(); recorder.links.clear(); recorder.UnsubscribeAllFromObserver(); node.Stop(); }

    bool Connect( const DRN::CDRNEndpoint& endpoint )
    {
        link.Unlink();
        UInt32 before = recorder.operationalCount;
        connector = node.Connect( DRN::CDRNEndpointList( endpoint ) );
        if ( !PumpUntil( recorder.operationalCount, before + 1 ) )
            return false;
        link = connector->GetLink();
        return !link.IsNULL();
    }

    void SendJoin( const CORE::CString& sessionName, UInt32 claimedPeerId, UInt32 flags )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteString( sessionName );
        writer.WriteVarUInt32( claimedPeerId );
        writer.WriteVarUInt32( flags );
        writer.WriteString( "raw" );
        writer.WriteString( CORE::CString::Empty );
        link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN, payload.GetConstBufferPtr(), writer.GetOffset() );
    }

    /** Sends a JOIN and waits for the JOINED, false when none comes in the time */
    bool Join( const CORE::CString& sessionName, UInt32 claimedPeerId, UInt32 flags, UInt32 timeoutInMs = 3000 )
    {
        size_t from = recorder.messages.size();
        SendJoin( sessionName, claimedPeerId, flags );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( DRN::CDRNClock::NowInMilliseconds() < end )
        {
            PumpFor( 5 );
            for ( size_t i=from; i<recorder.messages.size(); ++i )
            {
                const CRecordedMessage& message = recorder.messages[ i ];
                if ( DRN::DRN_MSGCLASS_SESSION != message.msgClass || DRN::DRN_SESSION_JOINED != message.opcode )
                    continue;
                DRN::CDRNWireReader reader( message.payload );
                CORE::CString reason;
                return reader.ReadVarUInt32( result ) && reader.ReadString( reason ) && reader.ReadVarUInt32( peerId );
            }
        }
        return false;
    }

    DRN::CDRNNode node;
    CLinkRecorder recorder;
    DRN::CDRNConnectorPtr connector;
    DRN::CDRNPeerLinkPtr link;
    UInt32 result;
    UInt32 peerId;
};

/*-------------------------------------------------------------------------*/

static void
WriteMember( DRN::CDRNWireWriter& writer, UInt32 peerId, const CORE::CString& endpoints )
{
    writer.WriteVarUInt32( peerId );
    writer.WriteString( "made up" );
    writer.WriteString( endpoints );
}

/** A host that speaks the protocol by hand and answers a JOIN as it likes, with peer id 2 for the new member and 1 for itself */
class CRawHost
{
    public:

    CRawHost( void ) : node(), recorder(), endpoint( LoopbackEndpoint( "tcp", NextTestPort() ) ), member(), session( member.CreateSession() ), sessionRecorder()
    {
        recorder.WatchNode( node );
        sessionRecorder.SubscribeTo( session );
    }

    ~CRawHost() { recorder.links.clear(); recorder.UnsubscribeAllFromObserver(); member.Stop(); node.Stop(); }

    /** A member joins and gets this answer, with this epoch of the session */
    bool Answer( UInt64 sessionEpoch )
    {
        DRN::CDRNSessionSettings settings;
        settings.m_sessionName = "raw host";
        // the link is ready here first, so that this is said before the node refuses the JOIN
        if ( !node.Listen( endpoint ) || !session->Join( DRN::CDRNEndpointList( endpoint ), settings ) || !PumpUntil( recorder.operationalCount, 1 ) )
            return false;
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( DRN::DRN_JOIN_OK );
        writer.WriteString( CORE::CString::Empty );
        writer.WriteVarUInt32( 2 );
        writer.WriteVarUInt32( 0 );
        writer.WriteUInt8( (UInt8) DRN::DRN_TOPOLOGY_CLIENT_SERVER );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt64( sessionEpoch );
        return Send( DRN::DRN_SESSION_JOINED, writer, payload );
    }

    bool Send( UInt32 opcode, DRN::CDRNWireWriter& writer, const CORE::CDynamicBuffer& payload )
    {
        return recorder.links.back()->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, opcode, payload.GetConstBufferPtr(), writer.GetOffset() );
    }

    DRN::CDRNNode node;
    CLinkRecorder recorder;
    DRN::CDRNEndpoint endpoint;
    DRN::CDRNNode member;
    DRN::CDRNSession* session;
    CSessionRecorder sessionRecorder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNSessionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Sessions" );

    const UInt32 peerCounts[] = { 3, 8 };
    for ( UInt32 p=0; p<2; ++p )
    {
        UInt32 peerCount = peerCounts[ p ];
        const CORE::CString caseName = "Sessions: CLIENT_SERVER and PEER_TO_PEER with " + CORE::UInt32ToString( peerCount ) + " peers give the application the same results";
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        try
        {
            CORE::CString failedCs;
            CORE::CString clientServer = RunSessionScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, peerCount, "tcp", false, failedCs );
            ASSERT_TRUE( failedCs.IsNULLOrEmpty() );
            CORE::CString failedP2p;
            CORE::CString peerToPeer = RunSessionScenario( DRN::DRN_TOPOLOGY_PEER_TO_PEER, peerCount, "tcp", false, failedP2p );
            ASSERT_TRUE( failedP2p.IsNULLOrEmpty() );
            ASSERT_FALSE( clientServer.IsNULLOrEmpty() );
            ASSERT_TRUE( clientServer == peerToPeer );
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Session scenario with " << peerCount << " peers, as every member saw it:\n" << clientServer );
            if ( !failedCs.IsNULLOrEmpty() || !failedP2p.IsNULLOrEmpty() || clientServer != peerToPeer )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Session scenario, failed step \"" << failedCs << "\" / \"" << failedP2p << "\"\nCLIENT_SERVER:\n" << clientServer << "PEER_TO_PEER:\n" << peerToPeer );

            // what every member must have seen: the others' messages to all, the one meant for it
            for ( UInt32 i=0; i<peerCount; ++i )
            {
                UInt32 peerId = i + 1;
                UInt32 from = 0 == i ? peerCount : peerId - 1;
                CORE::CString expected = "just for " + CORE::UInt32ToString( peerId );
                ASSERT_TRUE( clientServer.HasSubstr( CORE::UInt32ToString( from ) + ">" + CORE::UInt32ToString( peerId ) + " lane 1 " + expected, true ) >= 0 );
                CORE::CString fromHost = "1>0 lane 0 hello from 1";
                ASSERT_TRUE( clientServer.HasSubstr( fromHost, true ) >= 0 );
            }
            ASSERT_TRUE( clientServer.HasSubstr( "wrong thread 1", true ) < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "Sessions: Nodes with and without the features of a link see the same, over udp, tcp and websocket, through the host and over links of their own" )
    try
    {
        REQUIRE_TRUE( EnsureHashCodecPluginLoaded() );
        static const char* const Channels[] = { "udp", "tcp", "websocket" };
        CORE::CString failed;
        const CORE::CString expected = RunSessionScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, 3, "udp", false, failed );
        REQUIRE_TRUE( failed.IsNULLOrEmpty() && !expected.IsNULLOrEmpty() );
        for ( UInt32 channel=0; channel<3; ++channel )
        {
            for ( UInt32 mix=0; mix<8; ++mix )
            {
                UInt8 minors[ 3 ];
                for ( UInt32 i=0; i<3; ++i )
                    minors[ i ] = 0 != ( mix & ( 1u << i ) ) ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
                failed = CORE::CString::Empty;
                ASSERT_TRUE( expected == RunSessionScenario( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 3, Channels[ channel ], false, failed, minors ) );
                ASSERT_TRUE( failed.IsNULLOrEmpty() );
                if ( 1 != mix && 6 != mix )
                    continue;
                ASSERT_TRUE( expected == RunSessionScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, 3, Channels[ channel ], false, failed, minors ) );
                ASSERT_TRUE( failed.IsNULLOrEmpty() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Joining a session that is not there fails, a full session refuses" )
    try
    {
        DRN::CDRNNode host;
        DRN::CDRNNode guest;
        DRN::CDRNNode third;
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "tcp", NextTestPort() );
        ASSERT_TRUE( host.Listen( endpoint ) );
        DRN::CDRNSession* hosted = host.CreateSession();
        DRN::CDRNSessionSettings settings;
        settings.m_sessionName = "small";
        settings.m_maxMembers = 2;
        ASSERT_TRUE( hosted->Host( settings ) );

        DRN::CDRNSession* wrongName = guest.CreateSession();
        CSessionRecorder wrongNameRecorder;
        wrongNameRecorder.SubscribeTo( wrongName );
        DRN::CDRNSessionSettings wrong;
        wrong.m_sessionName = "nonexistent";
        ASSERT_TRUE( wrongName->Join( DRN::CDRNEndpointList( endpoint ), wrong ) );
        ASSERT_TRUE( PumpUntil( wrongNameRecorder.joinFailed, 1 ) );
        ASSERT_FALSE( wrongName->IsActive() );

        DRN::CDRNSession* first = guest.CreateSession();
        CSessionRecorder firstRecorder;
        firstRecorder.SubscribeTo( first );
        ASSERT_TRUE( first->Join( DRN::CDRNEndpointList( endpoint ), settings ) );
        REQUIRE_TRUE( PumpUntil( firstRecorder.joined, 1 ) );
        ASSERT_TRUE( 2 == firstRecorder.localPeerId && 2 == first->GetMemberCount() );
        ASSERT_FALSE( first->IsSequencer() );
        ASSERT_TRUE( hosted->IsSequencer() );

        DRN::CDRNSession* tooMany = third.CreateSession();
        CSessionRecorder tooManyRecorder;
        tooManyRecorder.SubscribeTo( tooMany );
        ASSERT_TRUE( tooMany->Join( DRN::CDRNEndpointList( endpoint ), settings ) );
        ASSERT_TRUE( PumpUntil( tooManyRecorder.joinFailed, 1 ) );
        ASSERT_TRUE( 2 == hosted->GetMemberCount() );

        third.Stop();
        guest.Stop();
        host.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The session time of a member follows the host's clock" )
    try
    {
        DRN::CDRNNodeSettings settings;
        settings.m_echoIntervalMs = 20;
        settings.m_pulseIntervalMs = 1;
        DRN::CDRNNode host;
        DRN::CDRNNode member;
        ASSERT_TRUE( host.SetSettings( settings ) && member.SetSettings( settings ) );
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "lossy-udp", NextTestPort(), "?delay=15" );
        ASSERT_TRUE( host.Listen( endpoint ) );

        DRN::CDRNSession* hosted = host.CreateSession();
        DRN::CDRNSessionSettings sessionSettings;
        sessionSettings.m_sessionName = "timed";
        ASSERT_TRUE( hosted->Host( sessionSettings ) );
        PumpFor( 200 );     // the session clock is running before the member joins

        DRN::CDRNSession* joined = member.CreateSession();
        CSessionRecorder recorder;
        recorder.SubscribeTo( joined );
        ASSERT_TRUE( joined->Join( DRN::CDRNEndpointList( endpoint ), sessionSettings ) );
        REQUIRE_TRUE( PumpUntil( recorder.joined, 1 ) );
        PumpFor( 1000 );

        UInt64 hostTime = hosted->GetSessionTime();
        UInt64 memberTime = joined->GetSessionTime();
        Int64 difference = (Int64) memberTime - (Int64) hostTime;
        ASSERT_TRUE( hostTime > 1100000 );
        ASSERT_TRUE( difference > -8000 && difference < 8000 );

        member.Stop();
        host.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Nodes on threads of their own deliver the same results on the application's thread" )
    try
    {
        CORE::CString failedOwn;
        CORE::CString ownThread = RunSessionScenario( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 3, "udp", true, failedOwn );
        ASSERT_TRUE( failedOwn.IsNULLOrEmpty() );
        CORE::CString failedPulsed;
        CORE::CString pulsed = RunSessionScenario( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 3, "udp", false, failedPulsed );
        ASSERT_TRUE( failedPulsed.IsNULLOrEmpty() );
        ASSERT_FALSE( ownThread.IsNULLOrEmpty() );
        ASSERT_TRUE( ownThread == pulsed );
        ASSERT_TRUE( ownThread.HasSubstr( "wrong thread 0", true ) >= 0 );
        ASSERT_TRUE( ownThread.HasSubstr( "wrong thread 1", true ) < 0 );
        if ( !failedOwn.IsNULLOrEmpty() || ownThread != pulsed )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Own thread scenario, failed step \"" << failedOwn << "\" / \"" << failedPulsed << "\"\nOWN THREAD:\n" << ownThread << "PULSED:\n" << pulsed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A node on a thread of its own works while the application does not pulse" )
    try
    {
        DRN::CDRNNodeSettings settings;
        settings.m_ownThread = true;
        settings.m_echoIntervalMs = 20;
        DRN::CDRNNode nodeA;
        DRN::CDRNNode nodeB;
        ASSERT_TRUE( nodeA.SetSettings( settings ) && nodeB.SetSettings( settings ) );
        ASSERT_TRUE( nodeA.IsRunningOwnThread() && nodeB.IsRunningOwnThread() );
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "tcp", NextTestPort() );
        ASSERT_TRUE( nodeB.Listen( endpoint ) );
        DRN::CDRNConnectorPtr connector = nodeA.Connect( DRN::CDRNEndpointList( endpoint ) );

        // no pulses on this thread: the link comes up on the nodes' threads
        bool linked = false;
        for ( UInt32 i=0; i<500 && !linked; ++i )
        {
            MT::ThreadDelay( 10 );
            linked = 1 == nodeA.GetLinkCount( true ) && 1 == nodeB.GetLinkCount( true );
        }
        ASSERT_TRUE( linked );

        // the threading cannot change with links around
        settings.m_ownThread = false;
        ASSERT_FALSE( nodeA.SetSettings( settings ) );

        connector.Unlink();
        nodeA.Stop();
        nodeB.Stop();
        ASSERT_FALSE( nodeA.IsRunningOwnThread() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A node on a thread of its own runs as a dedicated task of the task manager, pulsed under the node lock" )
    try
    {
        CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
        DRN::CDRNNodeSettings defaults;
        ASSERT_TRUE( defaults.m_threadPoolName == "gucef.drn" );

        // a pool of its own for the test, so that the counts are the node's alone
        CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "drntest.nodetask" );
        ASSERT_FALSE( pool.IsNULL() );
        UInt32 dedicatedBefore = pool->GetActiveNrOfDedicatedThreads();

        DRN::CDRNNodeSettings settings;
        settings.m_ownThread = true;
        settings.m_threadPoolName = "drntest.nodetask";
        settings.m_idlePulseIntervalMs = 0;   // the pulse interval without links as well: the test looks at the pulses of a node that has none
        DRN::CDRNNode node;
        ASSERT_TRUE( node.SetSettings( settings ) );
        ASSERT_TRUE( node.IsRunningOwnThread() );
        ASSERT_TRUE( dedicatedBefore + 1 == pool->GetActiveNrOfDedicatedThreads() );

        // the node works on the pulse generator of that task's thread, and only there
        CORE::PulseGeneratorPtr nodePulse = node.GetPulseGenerator();
        ASSERT_FALSE( nodePulse.IsNULL() );
        ASSERT_TRUE( nodePulse != node.GetAppPulseGenerator() );
        CPulseThreadRecorder recorder;
        recorder.SubscribeTo( nodePulse.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
        for ( UInt32 i=0; i<200 && recorder.pulses.Load() < 20; ++i )
            MT::ThreadDelay( 5 );
        ASSERT_TRUE( recorder.pulses.Load() >= 20 );
        TThreadId nodeThread = recorder.pulseThread.Load();
        ASSERT_TRUE( 0 != nodeThread && MT::GetCurrentThreadID() != nodeThread );

        // an immediate pulse asked for from another thread is made on the node's thread, not on the asking one
        nodePulse->RequestImmediatePulse();
        MT::ThreadDelay( 20 );
        ASSERT_TRUE( 0 == recorder.otherThreadPulses.Load() );

        // the node pulses only while it holds its lock: holding the lock here holds the pulses
        {
            MT::CScopeMutex lock( node.GetLock() );
            UInt32 before = recorder.pulses.Load();
            MT::ThreadDelay( 50 );
            nodePulse->RequestImmediatePulse();
            MT::ThreadDelay( 50 );
            ASSERT_TRUE( before == recorder.pulses.Load() );
        }
        UInt32 afterLock = recorder.pulses.Load();
        for ( UInt32 i=0; i<200 && recorder.pulses.Load() == afterLock; ++i )
            MT::ThreadDelay( 5 );
        ASSERT_TRUE( recorder.pulses.Load() > afterLock );

        // stopping ends the task: the thread is gone from the pool
        recorder.UnsubscribeAllFromObserver();
        node.Stop();
        ASSERT_FALSE( node.IsRunningOwnThread() );
        bool released = false;
        for ( UInt32 i=0; i<400 && !released; ++i )
        {
            released = dedicatedBefore == pool->GetActiveNrOfDedicatedThreads();
            if ( !released )
                PumpFor( 5 );   // the pool learns of the thread's end through its pulse generator
        }
        ASSERT_TRUE( released );

        // a node with the default settings uses the pool "gucef.drn"
        settings.m_threadPoolName = defaults.m_threadPoolName;
        DRN::CDRNNode namedNode;
        ASSERT_TRUE( namedNode.SetSettings( settings ) );
        CORE::ThreadPoolPtr drnPool = taskManager.GetThreadPool( "gucef.drn" );
        ASSERT_FALSE( drnPool.IsNULL() );
        ASSERT_TRUE( drnPool->GetActiveNrOfDedicatedThreads() >= 1 );
        namedNode.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Sessions: A node whose thread does not end within the stop timeout keeps its task until the thread ended; the node is never left to a running task" )
    try
    {
        DRN::CDRNNodeSettings settings;
        settings.m_ownThread = true;
        settings.m_threadPoolName = "drntest.nodestop";
        settings.m_idlePulseIntervalMs = 0;   // the thread cycles at the pulse interval, so it waits for the node lock held below within a cycle (an idle node's thread waits for work outside its cycles and ends at once)
        DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
        REQUIRE_TRUE( node->SetSettings( settings ) && node->IsRunningOwnThread() );
        {
            // holding the node lock holds the node's thread in its next cycle: it cannot end while this thread stops it
            MT::CScopeMutex lock( node->GetLock() );
            MT::ThreadDelay( 50 );
            UInt64 start = DRN::CDRNClock::NowInMicroseconds();
            node->Stop();
            UInt64 tookMs = ( DRN::CDRNClock::NowInMicroseconds() - start ) / 1000;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sessions: stopping a node whose thread is held took " << tookMs << " ms" );
            ASSERT_TRUE( node->IsRunningOwnThread() );
        }

        // once the thread got the lock it ends, the next stop finds it ended and lets go of it
        node->Stop();
        ASSERT_FALSE( node->IsRunningOwnThread() );
        GUCEF_DELETE node;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Only the host's word changes the membership" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 4 ) );
        UInt32 linksBefore = group.nodes[ 2 ]->GetLinkCount();

        // member 2 tells member 3 what only the host may tell
        CORE::CDynamicBuffer payload;
        {
            DRN::CDRNWireWriter writer( payload );
            writer.WriteVarUInt32( 4 );
            writer.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
            ASSERT_TRUE( group.SendRaw( 1, 3, DRN::DRN_SESSION_MEMBER_REMOVED, writer, payload ) );
        }
        {
            DRN::CDRNWireWriter writer( payload );
            writer.WriteVarUInt32( 1 );
            writer.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
            ASSERT_TRUE( group.SendRaw( 1, 3, DRN::DRN_SESSION_MEMBER_REMOVED, writer, payload ) );
        }
        {
            DRN::CDRNWireWriter writer( payload );
            WriteMember( writer, 77, CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 1, 3, DRN::DRN_SESSION_MEMBER_ADDED, writer, payload ) );
        }
        {
            DRN::CDRNWireWriter writer( payload );
            writer.WriteVarUInt32( 1 );
            WriteMember( writer, 78, CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 1, 3, DRN::DRN_SESSION_MEMBER_LIST, writer, payload ) );
        }
        {
            DRN::CDRNWireWriter writer( payload );
            writer.WriteVarUInt32( 79 );
            writer.WriteString( DRN::CDRNEndpointList( group.endpoints[ 0 ] ).ToString() );
            ASSERT_TRUE( group.SendRaw( 1, 3, DRN::DRN_SESSION_CONNECT_TO, writer, payload ) );
        }
        ASSERT_TRUE( group.CanTalk( 1, 2 ) );
        PumpFor( 200 );
        ASSERT_TRUE( 0 == group.recorders[ 2 ]->memberLeft && 4 == group.sessions[ 2 ]->GetMemberCount() );
        ASSERT_TRUE( group.sessions[ 2 ]->HasMember( 1 ) && group.sessions[ 2 ]->HasMember( 4 ) );
        ASSERT_FALSE( group.sessions[ 2 ]->HasMember( 77 ) || group.sessions[ 2 ]->HasMember( 78 ) );
        ASSERT_TRUE( 1 == group.recorders[ 2 ]->joined && linksBefore == group.nodes[ 2 ]->GetLinkCount() );

        // and the host's word still does
        group.sessions[ 3 ]->Leave();
        ASSERT_TRUE( PumpUntil( group.recorders[ 2 ]->memberLeft, 1 ) );
        ASSERT_FALSE( group.sessions[ 2 ]->HasMember( 4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Who claims to be a member does not get its link" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_directLinkRetryMs = 0;
        REQUIRE_TRUE( group.Setup( 3 ) );
        DRN::CDRNPeerLinkPtr realLink = group.sessions[ 1 ]->GetLinkToMember( 3 );
        REQUIRE_TRUE( !realLink.IsNULL() );

        // at member 2: the later member, the host, member 2 itself
        const UInt32 claims[] = { 3, 1, 2 };
        for ( UInt32 i=0; i<3; ++i )
        {
            CRawSessionEnd raw;
            REQUIRE_TRUE( raw.Connect( group.endpoints[ 1 ] ) );
            ASSERT_TRUE( raw.Join( "group", claims[ i ], DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK != raw.result );
        }
        ASSERT_TRUE( realLink == group.sessions[ 1 ]->GetLinkToMember( 3 ) );
        ASSERT_TRUE( !realLink->IsClosed() && group.CanTalk( 1, 2 ) && group.CanTalk( 2, 1 ) );

        // at the host, which a member never links with a second time: a member there is and one there is not
        DRN::CDRNPeerLinkPtr hostLink = group.sessions[ 0 ]->GetLinkToMember( 3 );
        const UInt32 hostClaims[] = { 3, 50 };
        for ( UInt32 i=0; i<2; ++i )
        {
            CRawSessionEnd raw;
            REQUIRE_TRUE( raw.Connect( group.endpoints[ 0 ] ) );
            ASSERT_TRUE( raw.Join( "group", hostClaims[ i ], DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK != raw.result );
        }
        ASSERT_TRUE( hostLink == group.sessions[ 0 ]->GetLinkToMember( 3 ) && 2 == group.sessions[ 0 ]->GetDirectLinkCount() );

        // with the real link gone the place is still not free for another one
        realLink->Close();
        CDirectLinksCondition lost( *group.sessions[ 1 ], 1 );
        ASSERT_TRUE( PumpUntil( lost ) );
        {
            CRawSessionEnd raw;
            REQUIRE_TRUE( raw.Connect( group.endpoints[ 1 ] ) );
            ASSERT_TRUE( raw.Join( "group", 3, DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_DENIED == raw.result );
        }
        ASSERT_TRUE( 1 == group.sessions[ 1 ]->GetDirectLinkCount() && 3 == group.sessions[ 1 ]->GetMemberCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A session through the server takes no direct links" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
        REQUIRE_TRUE( group.Setup( 3 ) );
        for ( UInt32 i=0; i<2; ++i )
        {
            CRawSessionEnd raw;
            REQUIRE_TRUE( raw.Connect( group.endpoints[ i ] ) );
            ASSERT_TRUE( raw.Join( "group", 3, DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK != raw.result );
        }
        ASSERT_TRUE( 2 == group.sessions[ 0 ]->GetDirectLinkCount() && 1 == group.sessions[ 1 ]->GetDirectLinkCount() );
        ASSERT_TRUE( group.CanTalk( 1, 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: One link joins once" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 2 ) );
        CRawSessionEnd raw;
        REQUIRE_TRUE( raw.Connect( group.endpoints[ 0 ] ) );
        ASSERT_TRUE( raw.Join( "group", 0, 0 ) && DRN::DRN_JOIN_OK == raw.result && 3 == raw.peerId );
        ASSERT_TRUE( raw.Join( "group", 0, 0 ) && DRN::DRN_JOIN_OK != raw.result );
        ASSERT_TRUE( raw.Join( "group", 2, DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK != raw.result );
        ASSERT_TRUE( 3 == group.sessions[ 0 ]->GetMemberCount() );
        raw.link->Close();
        ASSERT_TRUE( PumpUntil( group.recorders[ 0 ]->memberLeft, 1 ) );
        PumpFor( 50 );
        ASSERT_TRUE( 2 == group.sessions[ 0 ]->GetMemberCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A claim that comes before the host announced the member waits for the host's word" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_directLinkRetryMs = 0;    // the first attempt has to do
        REQUIRE_TRUE( group.sessions[ group.AddNode() ]->Host( group.sessionSettings ) );

        // what the host tells member 2 takes long, member 3 is quick
        DRN::CDRNEndpoint slow = LoopbackEndpoint( "lossy-udp", NextTestPort(), "?delay=400" );
        REQUIRE_TRUE( group.nodes[ 0 ]->Listen( slow ) );
        REQUIRE_TRUE( group.AddMember( &slow ) );
        CRawSessionEnd raw;
        REQUIRE_TRUE( raw.Connect( group.endpoints[ 1 ] ) );
        raw.SendJoin( "group", 3, DRN::DRN_JOIN_FLAG_MESH );    // a stranger is first
        PumpFor( 50 );
        ASSERT_TRUE( 1 == group.sessions[ 1 ]->GetDirectLinkCount() );
        REQUIRE_TRUE( group.AddMember() );
        ASSERT_FALSE( group.sessions[ 1 ]->HasMember( 3 ) );
        ASSERT_TRUE( group.IsComplete() );
        ASSERT_TRUE( group.CanTalk( 1, 2 ) && group.CanTalk( 2, 1 ) );
        PumpFor( 100 );
        ASSERT_TRUE( raw.recorder.messages.size() > 0 );

        // a claim for a member that never comes is refused in the end
        CRawSessionEnd other;
        REQUIRE_TRUE( other.Connect( group.endpoints[ 1 ] ) );
        ASSERT_TRUE( other.Join( "group", 9, DRN::DRN_JOIN_FLAG_MESH, 10000 ) && DRN::DRN_JOIN_OK != other.result );
        ASSERT_TRUE( 2 == group.sessions[ 1 ]->GetDirectLinkCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A member of an older node is linked, and keeps its link" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 2 ) );

        // joins as a node that does not know of proofs, so nobody can expect one of it
        CRawSessionEnd old;
        REQUIRE_TRUE( old.Connect( group.endpoints[ 0 ] ) );
        REQUIRE_TRUE( old.Join( "group", 0, 0 ) && DRN::DRN_JOIN_OK == old.result && 3 == old.peerId );
        DRN::CDRNPeerLinkPtr oldHostLink = old.link;
        REQUIRE_TRUE( old.Connect( group.endpoints[ 1 ] ) );
        ASSERT_TRUE( old.Join( "group", 3, DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK == old.result && 2 == old.peerId );
        ASSERT_TRUE( 2 == group.sessions[ 1 ]->GetDirectLinkCount() );
        DRN::CDRNPeerLinkPtr link = group.sessions[ 1 ]->GetLinkToMember( 3 );

        CRawSessionEnd raw;
        REQUIRE_TRUE( raw.Connect( group.endpoints[ 1 ] ) );
        ASSERT_TRUE( raw.Join( "group", 3, DRN::DRN_JOIN_FLAG_MESH ) && DRN::DRN_JOIN_OK != raw.result );
        ASSERT_TRUE( link == group.sessions[ 1 ]->GetLinkToMember( 3 ) && !link->IsClosed() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A lost link between members is made again, whichever side lost it" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 4 ) );
        for ( UInt32 round=0; round<4; ++round )
        {
            // member 3 made the link with 2 and was linked to by 4
            UInt32 at = 0 == round % 2 ? 1 : 2;
            DRN::CDRNPeerLinkPtr link = group.sessions[ at ]->GetLinkToMember( 1 == at ? 3 : 2 );
            REQUIRE_TRUE( !link.IsNULL() );
            link->Close();
            CDirectLinksCondition lostThere( *group.sessions[ 3 - at ], 2 );
            CDirectLinksCondition lostHere( *group.sessions[ at ], 2 );
            ASSERT_TRUE( PumpUntil( lostHere ) && PumpUntil( lostThere ) );
            // meanwhile through the host
            ASSERT_TRUE( group.CanTalk( 1, 2 ) && group.CanTalk( 2, 1 ) );
            REQUIRE_TRUE( group.IsComplete() );
            ASSERT_TRUE( group.CanTalk( 1, 2 ) && group.CanTalk( 2, 1 ) );
            ASSERT_TRUE( link != group.sessions[ at ]->GetLinkToMember( 1 == at ? 3 : 2 ) );
        }
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( 0 == group.recorders[ i ]->memberLeft && 0 == group.recorders[ i ]->closed );

        // not after the member left
        group.sessions[ 1 ]->Leave();
        ASSERT_TRUE( PumpUntil( group.recorders[ 2 ]->memberLeft, 1 ) );
        UInt32 links = group.nodes[ 2 ]->GetLinkCount();
        PumpFor( 500 );
        ASSERT_TRUE( group.nodes[ 2 ]->GetLinkCount() <= links && 2 == group.sessions[ 2 ]->GetDirectLinkCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A link that only one side lost is replaced at once by the member that proves itself" )
    try
    {
        CTestSessionGroup group;
        group.channelType = "udp";
        REQUIRE_TRUE( group.Setup( 2 ) );
        group.nodeSettings.m_linkTimeoutMs = 1000;    // member 3 notices long before member 2
        REQUIRE_TRUE( group.AddMember() && group.IsComplete() );
        DRN::CDRNPeerLinkPtr oldLink = group.sessions[ 1 ]->GetLinkToMember( 3 );
        DRN::CDRNPeerLinkPtr lostLink = group.sessions[ 2 ]->GetLinkToMember( 2 );
        REQUIRE_TRUE( !oldLink.IsNULL() && !lostLink.IsNULL() );
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        lostLink->GetChannel()->Close();    // without a word to member 2
        CDirectLinksCondition lost( *group.sessions[ 2 ], 1 );
        ASSERT_TRUE( PumpUntil( lost ) );
        ASSERT_TRUE( oldLink == group.sessions[ 1 ]->GetLinkToMember( 3 ) );
        CDirectLinksCondition back( *group.sessions[ 2 ], 2 );
        ASSERT_TRUE( PumpUntil( back ) );
        ASSERT_TRUE( oldLink != group.sessions[ 1 ]->GetLinkToMember( 3 ) );
        ASSERT_TRUE( DRN::CDRNClock::NowInMilliseconds() - start < DRN::CDRNNodeSettings().m_linkTimeoutMs / 2 );
        ASSERT_TRUE( group.CanTalk( 1, 2 ) && group.CanTalk( 2, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A link between members that could not be made is tried again, unless the settings say not to" )
    try
    {
        for ( UInt32 round=0; round<2; ++round )
        {
            CTestSessionGroup group;
            if ( 1 == round )
            {
                group.sessionSettings.m_directLinkRetryMs = 0;
            }
            REQUIRE_TRUE( group.Setup( 2 ) );
            group.nodes[ 1 ]->StopListening();
            REQUIRE_TRUE( group.AddMember() );
            PumpFor( 500 );
            ASSERT_TRUE( 1 == group.sessions[ 2 ]->GetDirectLinkCount() );
            ASSERT_TRUE( group.CanTalk( 2, 1 ) && group.CanTalk( 1, 2 ) );
            REQUIRE_TRUE( group.nodes[ 1 ]->Listen( group.endpoints[ 1 ] ) );
            if ( 0 == round )
                ASSERT_TRUE( group.IsComplete() && group.CanTalk( 2, 1 ) && group.CanTalk( 1, 2 ) );
            else
            {
                PumpFor( 1000 );
                ASSERT_TRUE( 1 == group.sessions[ 2 ]->GetDirectLinkCount() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A stream goes on when the direct link with a subscriber is lost, and when it is back" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 3 ) );
        DRN::CDRNDataStreamSettings streamSettings;
        streamSettings.name = "numbers";
        streamSettings.backlogLimit = 16;
        streamSettings.retainedHistory = 64;    // what was on its way over the lost link comes from here
        streamSettings.notify = DRN::DRN_NOTIFY_POLL;
        DRN::CDRNDataStream* published = group.sessions[ 1 ]->CreateStream( streamSettings );
        REQUIRE_TRUE( GUCEF_NULL != published );
        PumpFor( 100 );
        REQUIRE_TRUE( group.sessions[ 2 ]->Subscribe( "numbers", 2 ) );
        DRN::CDRNDataStream* received = group.sessions[ 2 ]->FindStream( "numbers", 2 );
        REQUIRE_TRUE( GUCEF_NULL != received );
        PumpFor( 100 );

        UInt32 sent = 0;
        UInt32 next = 0;
        for ( UInt32 round=0; round<3; ++round )
        {
            // round 1: the link was lost, round 2: it is back
            if ( 1 == round )
                group.sessions[ 1 ]->GetLinkToMember( 3 )->Close();
            if ( 2 == round )
                ASSERT_TRUE( group.IsComplete() );
            UInt32 end = sent + 100;
            UInt64 deadline = DRN::CDRNClock::NowInMilliseconds() + 10000;
            CStreamReadCondition all( *received, next, end );
            while ( sent < end && DRN::CDRNClock::NowInMilliseconds() < deadline )
            {
                if ( published->CanAppend() && published->AppendEntry( &sent, sizeof( sent ) ) )
                    ++sent;
                PumpFor( 1 );
                all.IsMet();
            }
            ASSERT_TRUE( sent == end );
            ASSERT_TRUE( PumpUntil( all, 5000 ) && all.inOrder && next == end );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: What a host may not say about its members harms nothing" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 3 ) );
        const UInt32 ids[] = { 0, GUCEF_UINT32MAX, GUCEF_UINT32MAX - 1 };
        for ( UInt32 i=0; i<3; ++i )
        {
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter added( payload );
            WriteMember( added, ids[ i ], CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 0, 3, DRN::DRN_SESSION_MEMBER_ADDED, added, payload ) );
            DRN::CDRNWireWriter connectTo( payload );
            connectTo.WriteVarUInt32( ids[ i ] );
            connectTo.WriteString( DRN::CDRNEndpointList( group.endpoints[ 1 ] ).ToString() );
            ASSERT_TRUE( group.SendRaw( 0, 3, DRN::DRN_SESSION_CONNECT_TO, connectTo, payload ) );
            DRN::CDRNWireWriter list( payload );
            list.WriteVarUInt32( 1 );
            WriteMember( list, ids[ i ], CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 0, 3, DRN::DRN_SESSION_MEMBER_LIST, list, payload ) );
        }
        {
            // the host itself does not go this way
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter removed( payload );
            removed.WriteVarUInt32( 1 );
            removed.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
            ASSERT_TRUE( group.SendRaw( 0, 3, DRN::DRN_SESSION_MEMBER_REMOVED, removed, payload ) );
        }
        ASSERT_TRUE( group.CanTalk( 0, 2 ) && group.CanTalk( 2, 1 ) );
        ASSERT_TRUE( 3 == group.sessions[ 2 ]->GetMemberCount() && 0 == group.recorders[ 2 ]->memberLeft );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: One peer id does not decide how much memory the members take" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 2 ) );
        const UInt32 ids[] = { 0x10000, 16 * 1024 * 1024, 0xFFFF };
        for ( UInt32 i=0; i<3; ++i )
        {
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter added( payload );
            WriteMember( added, ids[ i ], CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 0, 2, DRN::DRN_SESSION_MEMBER_ADDED, added, payload ) );
            DRN::CDRNWireWriter list( payload );
            list.WriteVarUInt32( 1 );
            WriteMember( list, ids[ i ], CORE::CString::Empty );
            ASSERT_TRUE( group.SendRaw( 0, 2, DRN::DRN_SESSION_MEMBER_LIST, list, payload ) );
            PumpFor( 100 );
            ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetMemberSlotCount( *group.sessions[ 1 ] ) <= ( 2 == i ? 0x10000u : 16u ) );
            ASSERT_TRUE( ( 2 == i ? 3u : 2u ) == group.sessions[ 1 ]->GetMemberCount() );
        }
        ASSERT_TRUE( group.CanTalk( 0, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Texts about members have a limit" )
    try
    {
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 2 ) );
        CORE::CString large( "n" );
        while ( large.Length() < 100000 )
            large += CORE::CString( large );
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter list( payload );
        list.WriteVarUInt32( 1 );
        list.WriteVarUInt32( 7 );
        list.WriteString( large );
        list.WriteString( large );
        ASSERT_TRUE( group.SendRaw( 0, 2, DRN::DRN_SESSION_MEMBER_LIST, list, payload ) );
        DRN::CDRNWireWriter added( payload );
        added.WriteVarUInt32( 8 );
        added.WriteString( large );
        added.WriteString( large );
        ASSERT_TRUE( group.SendRaw( 0, 2, DRN::DRN_SESSION_MEMBER_ADDED, added, payload ) );
        CAllCondition members( group.sessions, group.recorders, CAllCondition::MEMBERS, 4, 1, 1 );
        ASSERT_TRUE( PumpUntil( members ) );
        DRN::TDRNSessionMemberInfoVector infos;
        group.sessions[ 1 ]->GetMembers( infos );
        ASSERT_TRUE( 4 == infos.size() );
        for ( UInt32 i=0; i<infos.size(); ++i )
            ASSERT_TRUE( infos[ i ].m_nodeId.Length() <= DRN::CDRNMeshLinks::MaxNodeIdSize );

        // and what a new member says of itself
        CRawSessionEnd raw;
        REQUIRE_TRUE( raw.Connect( group.endpoints[ 0 ] ) );
        DRN::CDRNWireWriter join( payload );
        join.WriteString( "group" );
        join.WriteVarUInt32( 0 );
        join.WriteVarUInt32( 0 );
        join.WriteString( large );
        join.WriteString( large );
        raw.link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN, payload.GetConstBufferPtr(), join.GetOffset() );
        CAllCondition joined( group.sessions, group.recorders, CAllCondition::MEMBERS, 3, 0, 0 );
        ASSERT_TRUE( PumpUntil( joined ) );
        group.sessions[ 0 ]->GetMembers( infos );
        for ( UInt32 i=0; i<infos.size(); ++i )
            ASSERT_TRUE( infos[ i ].m_nodeId.Length() <= DRN::CDRNMeshLinks::MaxNodeIdSize );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A list of members that breaks off is no list" )
    try
    {
        for ( UInt32 kind=0; kind<4; ++kind )
        {
            CRawHost host;
            REQUIRE_TRUE( host.Answer( 0 ) );
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter list( payload );
            if ( kind > 0 )
                list.WriteVarUInt32( 1 == kind ? 3 : 2 == kind ? GUCEF_UINT32MAX : 2 );
            for ( UInt32 i=0; i<2 && kind > 0; ++i )
                WriteMember( list, 1 + 2 * i, CORE::CString::Empty );
            ASSERT_TRUE( host.Send( DRN::DRN_SESSION_MEMBER_LIST, list, payload ) );
            if ( 3 == kind )
            {
                // a whole one, for comparison
                ASSERT_TRUE( PumpUntil( host.sessionRecorder.joined, 1 ) );
                ASSERT_TRUE( 3 == host.session->GetMemberCount() );
                continue;
            }
            ASSERT_TRUE( PumpUntil( host.sessionRecorder.joinFailed, 1 ) );
            ASSERT_TRUE( host.sessionRecorder.joinFailedText == "the list of members is damaged" );
            ASSERT_TRUE( 0 == host.sessionRecorder.joined && 0 == host.sessionRecorder.memberJoined );
            ASSERT_FALSE( host.session->IsActive() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A host with an epoch that cannot be is not joined" )
    try
    {
        const UInt64 epochs[] = { GUCEF_UINT64MAX / 2, GUCEF_UINT64MAX / 2 + 2, 1000000, 0 - (UInt64) 1000000 };
        for ( UInt32 i=0; i<4; ++i )
        {
            CRawHost host;
            REQUIRE_TRUE( host.Answer( epochs[ i ] ) );
            if ( i < 2 )
            {
                ASSERT_TRUE( PumpUntil( host.sessionRecorder.joinFailed, 1 ) );
                ASSERT_TRUE( host.sessionRecorder.joinFailedText == "an answer of the host that cannot be" );
                continue;
            }
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter list( payload );
            list.WriteVarUInt32( 0 );
            ASSERT_TRUE( host.Send( DRN::DRN_SESSION_MEMBER_LIST, list, payload ) );
            ASSERT_TRUE( PumpUntil( host.sessionRecorder.joined, 1 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: What is passed on for a member that is too slow does not pile up" )
    try
    {
        CTestSessionGroup group;
        group.channelType = "lossy-udp";
        group.nodeSettings.m_linkTimeoutMs = 120000;
        group.sessionSettings.m_topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
        REQUIRE_TRUE( group.Setup( 3 ) );
        CDRNLossyChannel::SetBlocked( group.endpoints[ 0 ].GetPort(), group.endpoints[ 2 ].GetPort(), true );
        CDRNLossyChannel::SetBlocked( group.endpoints[ 2 ].GetPort(), group.endpoints[ 0 ].GetPort(), true );
        CORE::CDynamicBuffer block;
        block.SetDataSize( 65536 );
        memset( block.GetBufferPtr(), 7, 65536 );
        DRN::CDRNPeerLinkPtr slow = group.sessions[ 0 ]->GetLinkToMember( 3 );
        REQUIRE_TRUE( !slow.IsNULL() );
        const UInt32 blocks = 240;      // 15 MiB, twice as much as may wait
        for ( UInt32 i=0; i<blocks; ++i )
        {
            // to all, so that the host sees how far it is
            ASSERT_TRUE( group.sessions[ 1 ]->SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, block ) );
            if ( 0 == i % 16 )
                PumpUntil( group.recorders[ 0 ]->appMessages, i, 30000 );
        }
        ASSERT_TRUE( PumpUntil( group.recorders[ 0 ]->appMessages, blocks, 60000 ) );
        ASSERT_TRUE( slow->GetKeptSendBytes() <= 9 * 1024 * 1024 );
        CDRNLossyChannel::ClearBlocked();
        ASSERT_TRUE( group.CanTalk( 1, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    CDRNLossyChannel::ClearBlocked();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The access policy ends the session while it is asked about a member" )
    try
    {
        CLeavingPolicy policy;
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 1 ) );
        policy.session = group.sessions[ 0 ];
        group.nodes[ 0 ]->SetAccessPolicy( &policy );
        UInt32 last = group.AddNode();
        REQUIRE_TRUE( group.sessions[ last ]->Join( DRN::CDRNEndpointList( group.endpoints[ 0 ] ), group.sessionSettings ) );
        REQUIRE_TRUE( PumpUntil( group.recorders[ 0 ]->closed, 1 ) );
        PumpFor( 300 );
        ASSERT_FALSE( group.sessions[ 0 ]->IsActive() );
        ASSERT_TRUE( 0 == group.sessions[ 0 ]->GetMemberCount() );
        ASSERT_TRUE( 0 == group.recorders[ 0 ]->memberJoined );
        ASSERT_TRUE( 0 == group.recorders[ last ]->joined );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The application ends the session when it hears of a new member" )
    try
    {
        CLeavingObserver observer;
        CMemberCountingComponent component;
        CTestSessionGroup group;
        REQUIRE_TRUE( group.Setup( 1 ) );
        observer.session = group.sessions[ 0 ];
        observer.SubscribeTo( group.sessions[ 0 ] );
        REQUIRE_TRUE( group.sessions[ 0 ]->RegisterComponent( &component ) );
        UInt32 last = group.AddNode();
        REQUIRE_TRUE( group.sessions[ last ]->Join( DRN::CDRNEndpointList( group.endpoints[ 0 ] ), group.sessionSettings ) );
        REQUIRE_TRUE( PumpUntil( group.recorders[ 0 ]->closed, 1 ) );
        PumpFor( 100 );
        ASSERT_FALSE( group.sessions[ 0 ]->IsActive() );
        ASSERT_TRUE( 0 == component.joined );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The session ends while a member is admitted" )
    try
    {
        CClosingPart part;
        CMemberCountingComponent component;
        CTestSessionGroup group;
        group.sessionSettings.m_leaderElection.m_enabled = true;
        REQUIRE_TRUE( group.Setup( 1 ) );
        part.session = group.sessions[ 0 ];
        DRN::CIDRNSessionPart* old = DRN::CDRNSessionTestAccess::SwapPart( *group.sessions[ 0 ], DRN::DRN_SESSION_SUSPECT, &part );
        REQUIRE_TRUE( GUCEF_NULL != old );
        REQUIRE_TRUE( group.sessions[ 0 ]->RegisterComponent( &component ) );
        UInt32 last = group.AddNode();
        bool isJoining = group.sessions[ last ]->Join( DRN::CDRNEndpointList( group.endpoints[ 0 ] ), group.sessionSettings );
        bool isClosed = isJoining && PumpUntil( group.recorders[ 0 ]->closed, 1 );
        PumpFor( 100 );
        DRN::CDRNSessionTestAccess::SwapPart( *group.sessions[ 0 ], DRN::DRN_SESSION_SUSPECT, old );
        ASSERT_TRUE( isClosed && 1 == part.admitted );
        ASSERT_TRUE( 0 == group.recorders[ 0 ]->memberJoined );
        ASSERT_TRUE( 0 == component.joined );
        ASSERT_TRUE( 0 == group.sessions[ 0 ]->GetMemberCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Members that join and vanish at once do not fill the session" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_leaderElection.m_enabled = true;
        group.sessionSettings.m_maxMembers = 5;
        group.sessionSettings.m_leaderElection.m_askAfterMs = 3000;
        REQUIRE_TRUE( group.Setup( 3 ) );
        UInt32 firstPeerId = 0;
        for ( UInt32 i=0; i<6; ++i )
        {
            REQUIRE_TRUE( group.AddMember() );
            PumpFor( 0 == i ? 200 : 400 );
            if ( 0 == i )
                firstPeerId = group.sessions.back()->GetLocalPeerId();
            REQUIRE_TRUE( group.Vanish( (UInt32) group.sessions.size() - 1 ) );
        }
        REQUIRE_TRUE( group.AddMember() );
        // the first of those that vanished is a member and has the time to come back, the others never were in the roster
        ASSERT_TRUE( 5 == group.sessions[ 0 ]->GetMemberCount() );
        ASSERT_TRUE( 0 != firstPeerId && group.sessions[ 0 ]->HasMember( firstPeerId ) );
        for ( UInt32 i=0; i<group.recorders[ 0 ]->leftPeers.size(); ++i )
            ASSERT_TRUE( firstPeerId != group.recorders[ 0 ]->leftPeers[ i ] );
        const UInt32 lastPeerId = group.sessions.back()->GetLocalPeerId();
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
        bool isNamed = false;
        while ( !isNamed && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            PumpFor( 20 );
            MT::CScopeMutex lock( group.nodes[ 0 ]->GetLock() );
            const DRN::CDRNLeaderRoster& roster = DRN::CDRNSessionTestAccess::GetRosterService( *group.sessions[ 0 ] ).GetRoster();
            isNamed = GUCEF_NULL != roster.FindMember( lastPeerId ) && GUCEF_NULL != roster.FindMember( firstPeerId );
        }
        ASSERT_TRUE( isNamed );
        CAllCondition others( group.sessions, group.recorders, CAllCondition::MEMBERS, 5, 1, 2 );
        ASSERT_TRUE( PumpUntil( others ) );
        ASSERT_TRUE( group.CanTalk( 0, (UInt32) group.sessions.size() - 1 ) );
        PumpFor( 200 );
        ASSERT_TRUE( 5 == group.sessions[ 1 ]->GetMemberCount() && 5 == group.sessions[ 2 ]->GetMemberCount() );
        ASSERT_TRUE( group.sessions[ 0 ]->IsSequencer() && 0 == group.recorders[ 0 ]->closed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: Members that were there for a while stay when they are lost and another one joins" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_leaderElection.m_enabled = true;
        group.sessionSettings.m_leaderElection.m_askAfterMs = 300;
        REQUIRE_TRUE( group.Setup( 5 ) );
        PumpFor( 1000 );
        REQUIRE_TRUE( group.Vanish( 3 ) && group.Vanish( 4 ) );
        REQUIRE_TRUE( group.AddMember() );
        ASSERT_TRUE( 6 == group.sessions[ 0 ]->GetMemberCount() );
        ASSERT_TRUE( group.recorders[ 0 ]->leftPeers.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: A session with a leader election has as many members as a roster" )
    try
    {
        CTestSessionGroup group;
        group.sessionSettings.m_leaderElection.m_enabled = true;
        REQUIRE_TRUE( group.Setup( 2 ) );
        const UInt32 before = DRN::CDRNSessionTestAccess::SetMemberCount( *group.sessions[ 0 ], DRN::DRN_MAX_ROSTER_MEMBERS );
        UInt32 last = group.AddNode();
        ASSERT_TRUE( group.sessions[ last ]->Join( DRN::CDRNEndpointList( group.endpoints[ 0 ] ), group.sessionSettings ) );
        ASSERT_TRUE( PumpUntil( group.recorders[ last ]->joinFailed, 1 ) );
        DRN::CDRNSessionTestAccess::SetMemberCount( *group.sessions[ 0 ], before );
        ASSERT_TRUE( group.AddMember() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The settings of the links between members survive a configuration" )
    try
    {
        DRN::CDRNSessionSettings settings;
        ASSERT_TRUE( 1000 == settings.m_directLinkRetryMs && 30000 == settings.m_directLinkRetryMaxMs );
        settings.m_directLinkRetryMs = 250;
        settings.m_directLinkRetryMaxMs = 7000;
        CORE::CDataNode config( "DRNSessionSettings" );
        ASSERT_TRUE( settings.SaveConfig( config ) );
        DRN::CDRNSessionSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( config ) );
        ASSERT_TRUE( 250 == loaded.m_directLinkRetryMs && 7000 == loaded.m_directLinkRetryMaxMs );
        DRN::CDRNSessionSettings copied;
        copied = loaded;
        ASSERT_TRUE( 250 == copied.m_directLinkRetryMs && 7000 == copied.m_directLinkRetryMaxMs );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
