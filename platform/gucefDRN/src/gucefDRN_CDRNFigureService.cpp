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

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucefDRN_CDRNFigureService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 ProbesPerMeasurement = 4;
static const UInt32 MinProbeIntervalMs = 50;
static const UInt32 MaxAddedFigure = 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNFigureService::CReachTry::CReachTry( void )
    : connector()
    , isReachable( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNFigureService::CDRNFigureService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_figureSource( GUCEF_NULL )
    , m_figures()
    , m_tries()
    , m_ramMiB( 0 )
    , m_cores( 0 )
    , m_slowMHz( 0 )
    , m_fastMHz( 0 )
    , m_nextSend( 0 )
    , m_lastSent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNFigureService::~CDRNFigureService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::ReadMachine( void )
{GUCEF_TRACE;

    if ( 0 != m_cores )
        return;
    m_cores = CORE::GetLogicalCPUCount();
    if ( 0 == m_cores )
        m_cores = 1;
    CORE::TGlobalMemoryUsageInfo memory;
    memset( &memory, 0, sizeof( memory ) );
    if ( OSWRAP_TRUE == CORE::GetGlobalMemoryUsage( &memory ) )
    {
        UInt64 ramMiB = memory.totalPhysicalMemoryInBytes / ( 1024 * 1024 );
        m_ramMiB = ramMiB < 0xFFFFFFFFUL ? (UInt32) ramMiB : 0xFFFFFFFFUL;
    }
    CORE::GetCpuCoreMaxClocks( m_slowMHz, m_fastMHz );
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::StartProbe( UInt32 peerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    CDRNPeerLink* link = GUCEF_NULL == member || member->isLocal ? GUCEF_NULL : m_session->GetAnyLink( *member );
    if ( GUCEF_NULL == link )
        return;
    UInt32 intervalMs = m_session->m_settings.m_leaderElection.m_measureIntervalMs / ProbesPerMeasurement;
    link->SetProbeInterval( intervalMs > MinProbeIntervalMs ? intervalMs : MinProbeIntervalMs );
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::StartTry( UInt32 peerId, CReachTry& reachTry )
{GUCEF_TRACE;

    // a member that hides its address is not looked for, and one that may only be reached through a relay is not reached
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( m_session->m_settings.m_relayOnly || m_session->m_meshLinks->IsMemberRelayOnly( peerId ) )
        return;
    CDRNEndpointList known;
    known.FromString( member->endpoints );
    CDRNEndpointList direct;
    for ( UInt32 i=0; i<known.GetCount(); ++i )
    {
        if ( CDRNEndpoint::ChannelTypeRelay != known.Get( i ).GetChannelType() && m_session->m_meshLinks->IsEndpointAllowed( known.Get( i ) ) )
            direct.Add( known.Get( i ) );
    }
    if ( !direct.IsEmpty() )
        reachTry.connector = m_session->m_node->Connect( direct );
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::EndTry( CReachTry& reachTry )
{GUCEF_TRACE;

    if ( reachTry.connector.IsNULL() )
        return;
    reachTry.connector->Cancel();
    CDRNPeerLinkPtr link = reachTry.connector->GetLink();
    if ( !link.IsNULL() && !link->IsClosed() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, "only to see whether it can be made" );
    reachTry.connector.Unlink();
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::CheckTries( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->GetMember( i );
        if ( GUCEF_NULL == member || member->isLocal || !member->known )
            continue;
        TReachTryMap::iterator found = m_tries.find( i );
        if ( m_tries.end() == found )
        {
            if ( m_session->m_meshLinks->IsReachedByMember( i ) )
                StartTry( i, m_tries[ i ] );
            continue;
        }
        CReachTry& reachTry = (*found).second;
        if ( reachTry.connector.IsNULL() || !reachTry.connector->IsDone() )
            continue;

        // somebody else can listen at the address by now
        CDRNPeerLinkPtr link = reachTry.connector->GetLink();
        reachTry.isReachable = reachTry.connector->HasSucceeded() && !link.IsNULL() && link->GetRemoteNodeId() == member->nodeId;
        EndTry( reachTry );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNFigureService::AreValid( UInt32 fromPeerId, const CDRNLeaderFigures& figures )
{GUCEF_TRACE;

    if ( figures.m_peerId != fromPeerId )
        return false;
    UInt32 previous = 0;
    for ( UInt32 i=0; i<figures.m_links.size(); ++i )
    {
        UInt32 peerId = figures.m_links[ i ].m_peerId;
        if ( peerId <= previous || peerId > DRN_MAX_PEER_ID || peerId == fromPeerId )
            return false;
        previous = peerId;
    }
    for ( CIDRNLeaderFigureSource::TFigureMap::const_iterator i=figures.m_added.begin(); i!=figures.m_added.end(); ++i )
    {
        if ( (*i).first.IsNULLOrEmpty() || (*i).second > MaxAddedFigure )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNFigureService::OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNLeaderFigures figures;
    if ( DRN_SESSION_FIGURES != opcode || !figures.Read( reader ) || !AreValid( fromPeerId, figures ) )
        return false;
    // passed on by a member they can arrive when the sender is not known yet, or is no member any more
    if ( GUCEF_NULL != m_session->GetMember( fromPeerId ) )
        m_figures[ fromPeerId ] = figures;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::OnPartTick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( nodeNow < m_nextSend )
        return;
    m_nextSend = nodeNow + (UInt64) m_session->m_settings.m_leaderElection.m_measureIntervalMs * 1000;
    ReadMachine();
    CheckTries();

    CDRNLeaderFigures figures;
    GetLocalFigures( figures );
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    figures.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    if ( payload.GetDataSize() == m_lastSent.GetDataSize() &&
         0 == memcmp( payload.GetConstBufferPtr(), m_lastSent.GetConstBufferPtr(), payload.GetDataSize() ) )
        return;
    if ( m_session->SendPartMessageToAll( DRN_SESSION_FIGURES, payload ) > 0 )
        m_lastSent = payload;
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::OnPartReset( void )
{GUCEF_TRACE;

    m_figures.clear();
    for ( TReachTryMap::iterator i=m_tries.begin(); i!=m_tries.end(); ++i )
        EndTry( (*i).second );
    m_tries.clear();
    m_nextSend = 0;
    m_lastSent.Clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::OnMemberJoined( UInt32 peerId )
{GUCEF_TRACE;

    StartProbe( peerId );
    m_lastSent.Clear();     // it has none of them
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::OnMemberRemoved( UInt32 peerId, UInt32 /* reason */ )
{GUCEF_TRACE;

    m_figures.erase( peerId );
    TReachTryMap::iterator found = m_tries.find( peerId );
    if ( m_tries.end() == found )
        return;
    EndTry( (*found).second );
    m_tries.erase( found );
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    StartProbe( peerId );
    m_lastSent.Clear();     // it may have missed some
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::SetFigureSource( CIDRNLeaderFigureSource* source )
{GUCEF_TRACE;

    m_figureSource = source;
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::AddLink( UInt32 peerId, const CDRNPeerLink& link, CDRNLeaderFigures& figures ) const
{GUCEF_TRACE;

    CIDRNChannelPtr channel = link.GetChannel();
    if ( channel.IsNULL() )
        return;
    CDRNLeaderLinkFigures entry;
    entry.m_peerId = peerId;
    entry.m_channelType = channel->GetChannelType();
    if ( CDRNEndpoint::ChannelTypeRelay == entry.m_channelType )
        entry.m_channelType = channel->GetRemoteEndpoint().GetParams().GetValueAlways( "via", CORE::CVariant( CDRNEndpoint::ChannelTypeUdp ) ).AsString( CDRNEndpoint::ChannelTypeUdp, true );
    if ( entry.m_channelType.ByteSize() > DRN_MAX_LEADER_CHANNEL_TYPES + 1 )
        entry.m_channelType.Clear();      // the others would refuse all figures because of it
    entry.m_isDirect = !channel->IsRelayed();
    entry.m_isIncoming = m_session->m_meshLinks->IsReachedByMember( peerId );
    TReachTryMap::const_iterator reachTry = m_tries.find( peerId );
    entry.m_isOtherReachable = entry.m_isIncoming && m_tries.end() != reachTry && (*reachTry).second.isReachable;
    entry.m_hasSample = link.GetProbeRtt( entry.m_rttUs, entry.m_varianceUs );
    if ( !entry.m_hasSample )
    {
        entry.m_rttUs = 0;
        entry.m_varianceUs = 0;
    }
    entry.m_lossPermille = link.GetLossPermille();
    figures.m_links.push_back( entry );
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::AddFiguresOfApplication( CDRNLeaderFigures& figures ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_figureSource )
        return;
    CIDRNLeaderFigureSource::TFigureMap added;
    m_figureSource->GetFigures( added );
    for ( CIDRNLeaderFigureSource::TFigureMap::const_iterator i=added.begin(); i!=added.end() && figures.m_added.size() < DRN_MAX_LEADER_FIGURES; ++i )
    {
        if ( (*i).first.IsNULLOrEmpty() || (*i).first.ByteSize() > DRN_MAX_LEADERSHIP_NAME + 1 )
            continue;
        figures.m_added[ (*i).first ] = (*i).second < MaxAddedFigure ? (*i).second : MaxAddedFigure;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::GetLocalFigures( CDRNLeaderFigures& figures ) const
{GUCEF_TRACE;

    figures = CDRNLeaderFigures();
    figures.m_peerId = m_session->m_localPeerId;
    figures.m_isEligible = m_session->m_settings.m_leaderElection.m_eligible;
    figures.m_ramMiB = m_ramMiB;
    figures.m_cores = m_cores;
    figures.m_slowMHz = m_slowMHz;
    figures.m_fastMHz = m_fastMHz;
    for ( UInt32 i=0; i<m_session->m_members.size() && figures.m_links.size() < DRN_MAX_ROSTER_MEMBERS; ++i )
    {
        const CDRNSession::CMember* member = m_session->GetMember( i );
        if ( GUCEF_NULL == member || member->isLocal || !member->known )
            continue;
        const CDRNPeerLink* link = m_session->GetAnyLink( *member );
        if ( GUCEF_NULL != link )
            AddLink( i, *link, figures );
    }
    AddFiguresOfApplication( figures );
}

/*-------------------------------------------------------------------------*/

bool
CDRNFigureService::GetFigures( UInt32 peerId, CDRNLeaderFigures& figures ) const
{GUCEF_TRACE;

    if ( 0 != peerId && peerId == m_session->m_localPeerId )
    {
        GetLocalFigures( figures );
        return true;
    }
    TFiguresMap::const_iterator found = m_figures.find( peerId );
    if ( m_figures.end() == found )
        return false;
    figures = (*found).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNFigureService::GetAllFigures( TDRNLeaderFiguresVector& figures ) const
{GUCEF_TRACE;

    figures.clear();
    if ( !m_session->IsElectionOn() )
        return;
    bool isLocalIn = false;
    CDRNLeaderFigures local;
    GetLocalFigures( local );
    figures.reserve( m_figures.size() + 1 );
    for ( TFiguresMap::const_iterator i=m_figures.begin(); i!=m_figures.end(); ++i )
    {
        if ( !isLocalIn && (*i).first > local.m_peerId )
        {
            figures.push_back( local );
            isLocalIn = true;
        }
        figures.push_back( (*i).second );
    }
    if ( !isLocalIn )
        figures.push_back( local );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
