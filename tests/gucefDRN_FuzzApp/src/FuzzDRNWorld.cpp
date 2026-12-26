/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#include <string.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#include "FuzzDRNWorld.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#include "FuzzDRNChannel.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H
#include "FuzzDRNResourceProvider.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNWorld::CFuzzDRNWorld( void )
    : m_kind( KIND_SESSION )
    , m_isStarted( false )
    , m_round( 0 )
    , m_inbox( GUCEF_NULL )
    , m_rpcListener()
    , m_rpcHost( GUCEF_NULL )
    , m_rpcClient()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        m_nodes[ i ] = GUCEF_NULL;
        m_sessions[ i ] = GUCEF_NULL;
    }
    m_recorders[ 0 ] = GUCEF_NULL;
    m_recorders[ 1 ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNWorld::~CFuzzDRNWorld()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::IsStarted( void ) const
{GUCEF_TRACE;

    return m_isStarted;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::Step( UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        CFuzzDRNEnvironment::AdvanceTime( 5 );
        CFuzzDRNEnvironment::Pulse();
        CFuzzDRNNetwork::Pump();
        CFuzzDRNEnvironment::Pulse();
        CFuzzDRNNetwork::Pump();
    }
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::Start( TKind kind, TFuzzDRNMessageRecordVector* records )
{GUCEF_TRACE;

    Stop();
    m_kind = kind;
    m_round = 0;
    m_inbox = GUCEF_NEW CFuzzDRNInbox();

    DRN::CDRNNodeSettings nodeSettings;
    nodeSettings.m_echoIntervalMs = 50;
    nodeSettings.m_pulseIntervalMs = 1;
    // a leader election is only held over encrypted links
    if ( KIND_ELECTION != kind )
    {
        nodeSettings.m_securityPolicy.m_requireEncryption = false;
        nodeSettings.m_securityPolicy.m_ciphers.clear();
    }
    else
    if ( !CFuzzDRNEnvironment::HasCrypto() )
        return false;
    nodeSettings.m_securityPolicy.m_limits.m_maxMessagesPerSecond = 100000000;
    nodeSettings.m_securityPolicy.m_limits.m_maxBytesPerSecond = 2000000000;
    nodeSettings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = 1000000;

    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.m_sessionName = "fuzz";
    sessionSettings.m_publishLatency = false;
    if ( KIND_ELECTION == kind )
        sessionSettings.m_leaderElection.m_enabled = true;
    if ( KIND_LOCKSTEP == kind )
        sessionSettings.m_lockstep.SetIsEnabled( true );

    DRN::CDRNEndpoint hostEndpoint( "fuzz://127.0.0.1:1000" );
    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        m_nodes[ i ] = GUCEF_NEW DRN::CDRNNode( CFuzzDRNEnvironment::GetPulseGenerator() );
        m_nodes[ i ]->SetSettings( nodeSettings );
        if ( GUCEF_NULL != records && i < 2 )
        {
            m_recorders[ i ] = GUCEF_NEW CFuzzDRNRecorder( *records, 0 == i );
            m_recorders[ i ]->Watch( *m_nodes[ i ] );
        }
        DRN::CDRNEndpoint endpoint( "fuzz://127.0.0.1:" + CORE::UInt32ToString( 1000 + i ) );
        if ( !m_nodes[ i ]->Listen( endpoint ) )
            return false;
        m_sessions[ i ] = m_nodes[ i ]->CreateSession();
        if ( 0 == i )
        {
            if ( !m_sessions[ 0 ]->Host( sessionSettings ) )
                return false;
        }
        else
        {
            DRN::CDRNSessionSettings joinSettings;
            joinSettings.m_sessionName = sessionSettings.m_sessionName;
            joinSettings.m_publishLatency = false;
            if ( !m_sessions[ i ]->Join( DRN::CDRNEndpointList( hostEndpoint ), joinSettings ) )
                return false;
            for ( UInt32 n=0; n<200 && !( m_sessions[ i ]->IsActive() && m_sessions[ i ]->GetMemberCount() == i+1 ); ++n )
                Step();
            if ( !m_sessions[ i ]->IsActive() )
                return false;
        }
        m_inbox->Watch( *m_sessions[ i ] );
    }
    Step( 4 );
    for ( UInt32 i=0; i<NodeCount; ++i )
        if ( !m_sessions[ i ]->IsActive() || m_sessions[ i ]->GetMemberCount() != NodeCount )
            return false;

    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        DRN::CDRNResourceTransferSettings resources = m_sessions[ i ]->GetResources().GetSettings();
        resources.allowUnprotectedLinks = true;
        m_sessions[ i ]->GetResources().SetSettings( resources );
    }
    if ( !m_sessions[ 0 ]->GetResources().RegisterProvider( "files", DRN::CIDRNResourceProviderPtr( GUCEF_NEW CFuzzDRNResourceProvider() ),
             DRN::CDRNResourceShareRules( DRN::CDRNResourceShareRules::WholeProvider, DRN::CDRNResourceShareRules::AnyRole ) ) )
        return false;

    // an RPC server on the host and a client on the first member
    COMCORE::CRpcHostSettings rpcSettings;
    rpcSettings.endpointSettings.nodeName = "fuzz-server";
    m_rpcHost = GUCEF_NEW COMCORE::CRpcHost( CFuzzDRNEnvironment::GetPulseGenerator(), rpcSettings );
    // the links of an unencrypted world have no packet protection
    DRN::CDRNRpcTransportSettings transportSettings;
    transportSettings.requireProtectedLink = false;
    m_rpcListener = CORE::CTSharedPtr< DRN::CDRNRpcTransportListener, MT::CMutex >( GUCEF_NEW DRN::CDRNRpcTransportListener( *m_sessions[ 0 ], transportSettings ) );
    COMCORE::CIRpcTransportListenerPtr listenerPtr;
    listenerPtr = m_rpcListener;
    if ( !m_rpcHost->AddListener( listenerPtr ) || !m_rpcListener->Listen( CORE::CUri() ) )
        return false;
    COMCORE::CRpcEndpointSettings clientSettings;
    clientSettings.nodeName = "fuzz-client";
    m_rpcClient = COMCORE::CRpcEndpoint::Create( CFuzzDRNEnvironment::GetPulseGenerator(), clientSettings );
    CORE::CTSharedPtr< DRN::CDRNRpcTransport, MT::CMutex > clientTransport( GUCEF_NEW DRN::CDRNRpcTransport( *m_sessions[ 1 ], HostPeer, transportSettings ) );
    if ( clientTransport->Connect( CORE::CUri() ) )
    {
        COMCORE::CIRpcTransportPtr transportPtr;
        transportPtr = clientTransport;
        m_rpcClient->Start( transportPtr, true );
    }

    if ( !Publish() )
        return false;
    Step( 4 );
    Subscribe();
    Step( 4 );

    if ( KIND_LOCKSTEP == kind )
    {
        for ( UInt32 i=0; i<NodeCount; ++i )
        {
            if ( !m_sessions[ i ]->GetLockstep().Open( m_lockstepClients[ i ], "member" + CORE::UInt32ToString( i ) ) )
                return false;
            Step( 4 );
        }
        CORE::CDynamicBuffer runData;
        runData.CopyFrom( 3, "run" );
        for ( UInt32 n=0; n<50 && !m_sessions[ 0 ]->GetLockstep().Start( runData ); ++n )
            Step( 2 );
    }

    m_isStarted = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::Stop( void )
{GUCEF_TRACE;

    m_isStarted = false;
    if ( !m_rpcClient.IsNULL() )
        m_rpcClient->Close( false );
    m_rpcClient.Unlink();
    if ( !m_rpcListener.IsNULL() )
        m_rpcListener->StopListening();
    GUCEF_DELETE m_rpcHost;
    m_rpcHost = GUCEF_NULL;
    m_rpcListener.Unlink();
    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        if ( GUCEF_NULL != m_sessions[ i ] && KIND_LOCKSTEP == m_kind )
            m_sessions[ i ]->GetLockstep().Close();
    }
    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        if ( GUCEF_NULL != m_nodes[ i ] )
        {
            m_nodes[ i ]->Stop();
            GUCEF_DELETE m_nodes[ i ];
        }
        m_nodes[ i ] = GUCEF_NULL;
        m_sessions[ i ] = GUCEF_NULL;
    }
    GUCEF_DELETE m_recorders[ 0 ];
    GUCEF_DELETE m_recorders[ 1 ];
    m_recorders[ 0 ] = GUCEF_NULL;
    m_recorders[ 1 ] = GUCEF_NULL;
    GUCEF_DELETE m_inbox;
    m_inbox = GUCEF_NULL;
    CFuzzDRNNetwork::Pump();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::Publish( void )
{GUCEF_TRACE;

    static const char* const gridNames[] = { "state", "votes", "fast", "own", "ownfast" };
    static const UInt32 gridNodes[] = { 0, 0, 0, 1, 1 };
    static const DRN::TDRNAuthority gridAuthorities[] = { DRN::DRN_AUTHORITY_HOST, DRN::DRN_AUTHORITY_PROPOSAL_VOTE, DRN::DRN_AUTHORITY_HOST, DRN::DRN_AUTHORITY_OWNER, DRN::DRN_AUTHORITY_OWNER };
    for ( UInt32 i=0; i<5; ++i )
    {
        DRN::CDRNDataGridSettings settings;
        settings.m_name = gridNames[ i ];
        settings.m_authority = gridAuthorities[ i ];
        settings.m_reliable = 2 != i && 4 != i;
        settings.m_deltaAgainstAck = !settings.m_reliable;
        settings.m_sendRateHz = 0;
        settings.m_capacity = 16;
        settings.m_votePolicy.timeoutMs = 200;
        settings.SetQuantisation( CORE::CVariant( "speed" ), DRN::CDRNQuantisation( 2, 0 ) );
        if ( GUCEF_NULL == m_sessions[ gridNodes[ i ] ]->CreateGrid( settings ) )
            return false;
    }
    for ( UInt32 i=0; i<2; ++i )
    {
        DRN::CDRNDataStreamSettings settings;
        settings.name = 0 == i ? "log" : "ownlog";
        settings.epoch = 77;
        settings.notify = DRN::DRN_NOTIFY_POLL;
        if ( GUCEF_NULL == m_sessions[ i ]->CreateStream( settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::Subscribe( void )
{GUCEF_TRACE;

    static const char* const hostItems[] = { "state", "votes", "fast", "log" };
    static const char* const memberItems[] = { "own", "ownfast", "ownlog" };
    for ( UInt32 i=0; i<4; ++i )
    {
        m_sessions[ 1 ]->Subscribe( hostItems[ i ], HostPeer );
        m_sessions[ 2 ]->Subscribe( hostItems[ i ], HostPeer );
    }
    for ( UInt32 i=0; i<3; ++i )
        m_sessions[ 0 ]->Subscribe( memberItems[ i ], MemberPeer );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::SetSome( UInt32 at, const CORE::CString& name, UInt32 owner )
{GUCEF_TRACE;

    DRN::CDRNDataGrid* grid = m_sessions[ at ]->FindGrid( name, owner );
    if ( GUCEF_NULL == grid )
        return;
    grid->SetValue( CORE::CVariant( "speed" ), CORE::CVariant( (Float32) ( 1.5f * (Float32) m_round ) ) );
    grid->SetValue( CORE::CVariant( (UInt32) 7 ), CORE::CVariant( (UInt32) ( 100000 + m_round ) ) );
    grid->SetValue( CORE::CVariant( "text" ), CORE::CVariant( "round " + CORE::ToString( m_round ) ) );
    if ( 0 == m_round % 2 )
        grid->RemoveKey( CORE::CVariant( "passing" ) );
    else
        grid->SetValue( CORE::CVariant( "passing" ), CORE::CVariant( (Int32) -5 ) );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::Append( UInt32 at, const CORE::CString& name, UInt32 owner )
{GUCEF_TRACE;

    DRN::CDRNDataStream* stream = m_sessions[ at ]->FindStream( name, owner );
    if ( GUCEF_NULL != stream )
        stream->AppendEntry( "entry", 5 );
    DRN::CDRNDataStream* replica = m_sessions[ 1 - at ]->FindStream( name, owner );
    CORE::CDynamicBuffer entry;
    while ( GUCEF_NULL != replica && replica->ReadNextEntry( entry ) ) {}
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::AskNamespace( void )
{GUCEF_TRACE;

    UInt32 id = 1000 + 10 * m_round;
    CORE::CDynamicBuffer buffer;
    for ( UInt32 i=0; i<6; ++i )
    {
        DRN::CDRNWireWriter writer( buffer );
        UInt32 opcode = DRN::DRN_RES_NS_HELLO;
        switch ( i )
        {
            case 0: DRN::CDRNNamespaceCodec::WriteHelloRequest( writer, id, DRN::DRN_NS_VERSION, 0 ); break;
            case 1: opcode = DRN::DRN_RES_NS_SHARES; DRN::CDRNNamespaceCodec::WriteSharesRequest( writer, id+1 ); break;
            case 2:
            {
                opcode = DRN::DRN_RES_NS_STAT;
                DRN::CDRNNamespaceCodec::WriteStatRequestHeader( writer, id+2, "files", 2 );
                DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "some.bin", CORE::CString::Empty );
                DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "missing.bin", "r1" );
                break;
            }
            case 3: opcode = DRN::DRN_RES_NS_LIST; DRN::CDRNNamespaceCodec::WriteListRequest( writer, id+3, "files", CORE::CString::Empty, CORE::CString::Empty, 100, CORE::CString::Empty ); break;
            case 4: opcode = DRN::DRN_RES_NS_OPEN_ARCHIVE; DRN::CDRNNamespaceCodec::WriteOpenArchiveRequest( writer, id+4, "files", "some.bin", "r1" ); break;
            default: opcode = DRN::DRN_RES_NS_CLOSE_ARCHIVE; DRN::CDRNNamespaceCodec::WriteCloseArchiveRequest( writer, id+5, "files", "some.bin" ); break;
        }
        Send( true, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RESOURCE, opcode, buffer.GetConstBufferPtr(), writer.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::CallRpc( void )
{GUCEF_TRACE;

    if ( m_rpcClient.IsNULL() )
        return;
    COMCORE::CRpcMethodRef method;
    COMCORE::CRpcStatus status;
    if ( m_rpcClient->ResolveMethod( "gucef.rpc.Reflection/ListContracts", method, status ) )
        m_rpcClient->CallAsync( method, m_rpcClient->NewRequest( method ) );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWorld::DoTraffic( UInt32 rounds )
{GUCEF_TRACE;

    for ( UInt32 n=0; n<rounds; ++n )
    {
        ++m_round;
        SetSome( 0, "state", HostPeer );
        SetSome( 0, "fast", HostPeer );
        SetSome( 1, "own", MemberPeer );
        SetSome( 1, "ownfast", MemberPeer );
        Append( 0, "log", HostPeer );
        Append( 1, "ownlog", MemberPeer );

        DRN::CDRNDataGrid* otherVotes = m_sessions[ 2 ]->FindGrid( "votes", HostPeer );
        if ( GUCEF_NULL != otherVotes )
            otherVotes->SetValue( CORE::CVariant( "other motion" ), CORE::CVariant( m_round ) );
        DRN::CDRNDataGrid* votes = m_sessions[ 1 ]->FindGrid( "votes", HostPeer );
        if ( GUCEF_NULL != votes )
        {
            votes->SetValue( CORE::CVariant( "motion" ), CORE::CVariant( m_round ) );
            votes->CastVote( m_round, true );
        }

        UInt8 data[ 3000 ];
        memset( data, 0x41, sizeof( data ) );
        m_sessions[ 1 ]->SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, data, 40 );
        m_sessions[ 1 ]->SendAppMessage( HostPeer, DRN::DRN_LANE_RELIABLE_UNORDERED, data, 3000 );
        m_sessions[ 0 ]->SendAppMessage( MemberPeer, DRN::DRN_LANE_UNRELIABLE, data, 40 );
        if ( 0 == n )
        {
            CORE::CDynamicBuffer bulk;
            bulk.CopyFrom( 700, data );
            m_sessions[ 1 ]->GetBulkTransfers().OfferData( HostPeer, "up", bulk );
            m_sessions[ 0 ]->GetBulkTransfers().OfferData( MemberPeer, "down", bulk );
            m_sessions[ 1 ]->GetResources().Fetch( HostPeer, "files", "some.bin", DRN::CIDRNResourceSinkPtr( GUCEF_NEW DRN::CDRNMemoryResourceSink() ) );
            m_sessions[ 1 ]->GetResources().Fetch( HostPeer, "files", "missing.bin", DRN::CIDRNResourceSinkPtr( GUCEF_NEW DRN::CDRNMemoryResourceSink() ) );
        }
        AskNamespace();
        CallRpc();
        if ( KIND_LOCKSTEP == m_kind )
        {
            for ( UInt32 t=0; t<10; ++t )
            {
                for ( UInt32 i=0; i<NodeCount; ++i )
                {
                    m_sessions[ i ]->GetLockstep().IssueCommand( "go", 2 );
                    m_sessions[ i ]->GetLockstep().Update();
                }
                Step( 4 );
            }
        }
        Step( 6 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::Send( bool toHost, UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* data, UInt32 size )
{GUCEF_TRACE;

    DRN::CDRNSession* from = m_sessions[ toHost ? 1 : 0 ];
    return from->SendToMember( toHost ? HostPeer : MemberPeer, lane, msgClass, opcode, data, size );
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::Expect( UInt32 from, UInt32 toPeer )
{GUCEF_TRACE;

    UInt32 before = m_inbox->GetCount();
    if ( !m_sessions[ from ]->SendAppMessage( toPeer, DRN::DRN_LANE_RELIABLE_UNORDERED, "still", 5 ) )
        return false;
    for ( UInt32 i=0; i<300; ++i )
    {
        Step();
        if ( m_inbox->GetCount() > before )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::IsStillServing( CORE::CString& why )
{GUCEF_TRACE;

    DRN::CDRNPeerLinkPtr atBystander = m_sessions[ 2 ]->GetLinkToMember( HostPeer );
    if ( !m_sessions[ 0 ]->IsActive() || atBystander.IsNULL() || !atBystander->IsOperational() )
    {
        why = "the host lost a member that sent nothing";
        return false;
    }
    if ( !Expect( 2, HostPeer ) )
    {
        why = "a message of a member that sent nothing does not arrive";
        return false;
    }
    DRN::CDRNPeerLinkPtr atHost = m_sessions[ 0 ]->GetLinkToMember( MemberPeer );
    DRN::CDRNPeerLinkPtr atMember = m_sessions[ 1 ]->GetLinkToMember( HostPeer );
    if ( !atHost.IsNULL() && !atMember.IsNULL() && atHost->IsOperational() && atMember->IsOperational() &&
         m_sessions[ 1 ]->IsActive() && m_sessions[ 0 ]->HasMember( MemberPeer ) && !Expect( 1, HostPeer ) )
    {
        why = "the link stayed up but a valid message is not taken";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNWorld::IsUntouched( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<NodeCount; ++i )
        if ( !m_sessions[ i ]->IsActive() || m_sessions[ i ]->GetMemberCount() != NodeCount )
            return false;
    DRN::CDRNPeerLinkPtr atHost = m_sessions[ 0 ]->GetLinkToMember( MemberPeer );
    return !atHost.IsNULL() && atHost->IsOperational();
}

}; /* namespace DRNFUZZ */
