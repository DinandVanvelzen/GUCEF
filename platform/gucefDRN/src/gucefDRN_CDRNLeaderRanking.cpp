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

#include <algorithm>

#include "gucefDRN_CDRNLeaderRanking.h"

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

/** What a link costs that an end does not report, or without a sample: above every cost that counts */
static const UInt32 NoLinkCost = GUCEF_UINT32MAX;

/** More than this makes no difference to the quality of a link */
static const UInt64 MaxLinkCost = 10000;

static const UInt32 MaxPoints = 1000;

/*-------------------------------------------------------------------------*/

static UInt32
GetLinkCost( const CDRNLeaderLinkFigures& link )
{GUCEF_TRACE;

    if ( !link.m_hasSample )
        return NoLinkCost;
    UInt64 cost = ( (UInt64) link.m_rttUs + 4 * (UInt64) link.m_varianceUs ) / 1000 + link.m_lossPermille;
    return (UInt32) ( cost < MaxLinkCost ? cost : MaxLinkCost );
}

/*-------------------------------------------------------------------------*/

/** 0 to 1000: how much of the limit the value is */
static UInt64
GetPart( UInt32 value, UInt32 limit )
{GUCEF_TRACE;

    return (UInt64) ( value < limit ? value : limit ) * MaxPoints / limit;
}

/*-------------------------------------------------------------------------*/

/** The machine and the figures of the application together, 0 to 1000 */
static UInt32
GetNodePoints( const CDRNLeaderRankingSettings& settings, const CDRNLeaderFigures& figures )
{GUCEF_TRACE;

    UInt64 machine = ( settings.m_ramWeight * GetPart( figures.m_ramMiB, settings.m_ramLimitMiB ) +
                       settings.m_coresWeight * GetPart( figures.m_cores, settings.m_coresLimit ) +
                       settings.m_slowClockWeight * GetPart( figures.m_slowMHz, settings.m_slowClockLimitMHz ) +
                       settings.m_fastClockWeight * GetPart( figures.m_fastMHz, settings.m_fastClockLimitMHz ) ) / 100;

    UInt64 weights = 0;
    UInt64 added = 0;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=settings.m_figureWeights.begin(); i!=settings.m_figureWeights.end(); ++i )
    {
        weights += (*i).second;
        CIDRNLeaderFigureSource::TFigureMap::const_iterator figure = figures.m_added.find( (*i).first );
        if ( figure != figures.m_added.end() )
            added += (UInt64) (*i).second * GetPart( (*figure).second, MaxPoints );
    }
    return (UInt32) ( ( ( 100 - weights ) * machine + added ) / 100 );
}

/*-------------------------------------------------------------------------*/

static bool
IsBefore( const CDRNLeaderFigures* a, const CDRNLeaderFigures* b )
{GUCEF_TRACE;

    return a->m_peerId < b->m_peerId;
}

/*-------------------------------------------------------------------------*/

static bool
IsBetter( const CDRNLeaderScore& a, const CDRNLeaderScore& b )
{GUCEF_TRACE;

    if ( a.m_score != b.m_score )
        return a.m_score > b.m_score;
    if ( a.m_network != b.m_network )
        return a.m_network > b.m_network;
    return a.m_peerId < b.m_peerId;
}

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< const CDRNLeaderFigures* > TFiguresPtrVector;

/** The place of a node in the nodes, which are in ascending order of peer id; their number when it is not there */
static UInt32
FindNode( const TFiguresPtrVector& nodes, UInt32 peerId )
{GUCEF_TRACE;

    UInt32 first = 0;
    UInt32 end = (UInt32) nodes.size();
    while ( first < end )
    {
        UInt32 middle = first + ( end - first ) / 2;
        if ( nodes[ middle ]->m_peerId < peerId )
            first = middle + 1;
        else
            end = middle;
    }
    return first < nodes.size() && nodes[ first ]->m_peerId == peerId ? first : (UInt32) nodes.size();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRanking::Compute( const CDRNLeaderRoster& roster, const TDRNLeaderFiguresVector& figures, TDRNLeaderScoreVector& ranking )
{GUCEF_TRACE;

    ranking.clear();
    const CDRNLeaderRankingSettings& settings = roster.m_ranking;
    if ( !settings.IsValid() )
        return false;

    // the nodes in ascending order of peer id, so that the order of the figures makes no difference
    TFiguresPtrVector nodes;
    nodes.reserve( figures.size() );
    for ( UInt32 i=0; i<figures.size(); ++i )
        nodes.push_back( &figures[ i ] );
    std::sort( nodes.begin(), nodes.end(), IsBefore );
    UInt32 count = 0;
    for ( UInt32 i=0; i<nodes.size(); )
    {
        // of two entries for one node neither is known to be the right one
        UInt32 next = i + 1;
        while ( next < nodes.size() && nodes[ next ]->m_peerId == nodes[ i ]->m_peerId )
            ++next;
        if ( next == i + 1 && GUCEF_NULL != roster.FindMember( nodes[ i ]->m_peerId ) )
            nodes[ count++ ] = nodes[ i ];
        i = next;
    }
    nodes.resize( count );
    if ( 0 == count )
        return false;

    // per pair what the one node, the row, reports of its link with the other one
    GUCEF::vector< const CDRNLeaderLinkFigures* > links( (size_t) count * count, (const CDRNLeaderLinkFigures*) GUCEF_NULL );
    for ( UInt32 i=0; i<count; ++i )
    {
        const TDRNLeaderLinkFiguresVector& reported = nodes[ i ]->m_links;
        for ( UInt32 n=0; n<reported.size(); ++n )
        {
            UInt32 other = FindNode( nodes, reported[ n ].m_peerId );
            if ( other < count && other != i && GUCEF_NULL == links[ (size_t) i * count + other ] )
                links[ (size_t) i * count + other ] = &reported[ n ];
        }
    }

    for ( UInt32 i=0; i<count; ++i )
    {
        const CDRNLeaderRosterMember* member = roster.FindMember( nodes[ i ]->m_peerId );
        if ( !nodes[ i ]->m_isEligible || !member->m_isEligible )
            continue;

        UInt64 worst = MaxPoints;
        UInt64 sum = 0;
        for ( UInt32 n=0; n<count; ++n )
        {
            if ( n == i )
                continue;
            UInt64 points = 0;
            const CDRNLeaderLinkFigures* own = links[ (size_t) i * count + n ];
            const CDRNLeaderLinkFigures* other = links[ (size_t) n * count + i ];
            if ( GUCEF_NULL != own && GUCEF_NULL != other )
            {
                UInt32 ownCost = GetLinkCost( *own );
                UInt32 otherCost = GetLinkCost( *other );
                UInt32 cost = ownCost > otherCost ? ownCost : otherCost;
                if ( NoLinkCost != cost )
                {
                    UInt32 ownType = settings.GetChannelTypePoints( own->m_channelType );
                    UInt32 otherType = settings.GetChannelTypePoints( other->m_channelType );
                    bool isDirect = own->m_isDirect && other->m_isDirect;
                    // for the end that accepted the link, and for the one that the accepting end could reach as well
                    bool isIncoming = isDirect && ( ( own->m_isIncoming && !other->m_isIncoming ) ||
                                                    ( other->m_isIncoming && other->m_isOtherReachable ) );
                    points = ( (UInt64) settings.m_qualityWeight * ( 100000 / ( 100 + cost ) ) +
                               (UInt64) settings.m_typeWeight * ( ownType < otherType ? ownType : otherType ) +
                               (UInt64) settings.m_directWeight * ( isDirect ? MaxPoints : 0 ) +
                               (UInt64) settings.m_incomingWeight * ( isIncoming ? MaxPoints : 0 ) ) / 100;
                }
            }
            sum += points;
            if ( points < worst )
                worst = points;
        }

        UInt64 network = MaxPoints;
        if ( count > 1 )
        {
            UInt64 others = count - 1;
            network = ( settings.m_worstLinkWeight * others * worst + settings.m_averageLinkWeight * sum ) /
                      ( ( (UInt64) settings.m_worstLinkWeight + settings.m_averageLinkWeight ) * others );
        }

        CDRNLeaderScore score;
        score.m_peerId = nodes[ i ]->m_peerId;
        score.m_isRelayOnly = member->m_isRelayOnly;
        if ( member->m_isRelayOnly )
            score.m_relayOnlyDeduction = settings.m_relayOnlyDeduction < network ? settings.m_relayOnlyDeduction : (UInt32) network;
        score.m_network = (UInt32) network - score.m_relayOnlyDeduction;
        score.m_node = GetNodePoints( settings, *nodes[ i ] );
        score.m_score = ( score.m_network / settings.m_networkStep ) * ( MaxPoints + 1 ) + score.m_node;
        ranking.push_back( score );
    }
    std::sort( ranking.begin(), ranking.end(), IsBetter );
    return !ranking.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
