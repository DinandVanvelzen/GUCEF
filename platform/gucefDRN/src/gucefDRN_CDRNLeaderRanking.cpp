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

    if ( !link.hasSample )
        return NoLinkCost;
    UInt64 cost = ( (UInt64) link.rttUs + 4 * (UInt64) link.varianceUs ) / 1000 + link.lossPermille;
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

    UInt64 machine = ( settings.ramWeight * GetPart( figures.ramMiB, settings.ramLimitMiB ) +
                       settings.coresWeight * GetPart( figures.cores, settings.coresLimit ) +
                       settings.slowClockWeight * GetPart( figures.slowMHz, settings.slowClockLimitMHz ) +
                       settings.fastClockWeight * GetPart( figures.fastMHz, settings.fastClockLimitMHz ) ) / 100;

    UInt64 weights = 0;
    UInt64 added = 0;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=settings.figureWeights.begin(); i!=settings.figureWeights.end(); ++i )
    {
        weights += (*i).second;
        CIDRNLeaderFigureSource::TFigureMap::const_iterator figure = figures.added.find( (*i).first );
        if ( figure != figures.added.end() )
            added += (UInt64) (*i).second * GetPart( (*figure).second, MaxPoints );
    }
    return (UInt32) ( ( ( 100 - weights ) * machine + added ) / 100 );
}

/*-------------------------------------------------------------------------*/

static bool
IsBefore( const CDRNLeaderFigures* a, const CDRNLeaderFigures* b )
{GUCEF_TRACE;

    return a->peerId < b->peerId;
}

/*-------------------------------------------------------------------------*/

static bool
IsBetter( const CDRNLeaderScore& a, const CDRNLeaderScore& b )
{GUCEF_TRACE;

    if ( a.score != b.score )
        return a.score > b.score;
    if ( a.network != b.network )
        return a.network > b.network;
    return a.peerId < b.peerId;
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
        if ( nodes[ middle ]->peerId < peerId )
            first = middle + 1;
        else
            end = middle;
    }
    return first < nodes.size() && nodes[ first ]->peerId == peerId ? first : (UInt32) nodes.size();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRanking::Compute( const CDRNLeaderRoster& roster, const TDRNLeaderFiguresVector& figures, TDRNLeaderScoreVector& ranking )
{GUCEF_TRACE;

    ranking.clear();
    const CDRNLeaderRankingSettings& settings = roster.ranking;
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
        while ( next < nodes.size() && nodes[ next ]->peerId == nodes[ i ]->peerId )
            ++next;
        if ( next == i + 1 && GUCEF_NULL != roster.FindMember( nodes[ i ]->peerId ) )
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
        const TDRNLeaderLinkFiguresVector& reported = nodes[ i ]->links;
        for ( UInt32 n=0; n<reported.size(); ++n )
        {
            UInt32 other = FindNode( nodes, reported[ n ].peerId );
            if ( other < count && other != i && GUCEF_NULL == links[ (size_t) i * count + other ] )
                links[ (size_t) i * count + other ] = &reported[ n ];
        }
    }

    for ( UInt32 i=0; i<count; ++i )
    {
        const CDRNLeaderRosterMember* member = roster.FindMember( nodes[ i ]->peerId );
        if ( !nodes[ i ]->isEligible || !member->isEligible )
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
                    UInt32 ownType = settings.GetChannelTypePoints( own->channelType );
                    UInt32 otherType = settings.GetChannelTypePoints( other->channelType );
                    bool isDirect = own->isDirect && other->isDirect;
                    // for the end that accepted the link, and for the one that the accepting end could reach as well
                    bool isIncoming = isDirect && ( ( own->isIncoming && !other->isIncoming ) ||
                                                    ( other->isIncoming && other->isOtherReachable ) );
                    points = ( (UInt64) settings.qualityWeight * ( 100000 / ( 100 + cost ) ) +
                               (UInt64) settings.typeWeight * ( ownType < otherType ? ownType : otherType ) +
                               (UInt64) settings.directWeight * ( isDirect ? MaxPoints : 0 ) +
                               (UInt64) settings.incomingWeight * ( isIncoming ? MaxPoints : 0 ) ) / 100;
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
            network = ( settings.worstLinkWeight * others * worst + settings.averageLinkWeight * sum ) /
                      ( ( (UInt64) settings.worstLinkWeight + settings.averageLinkWeight ) * others );
        }

        CDRNLeaderScore score;
        score.peerId = nodes[ i ]->peerId;
        score.isRelayOnly = member->isRelayOnly;
        if ( member->isRelayOnly )
            score.relayOnlyDeduction = settings.relayOnlyDeduction < network ? settings.relayOnlyDeduction : (UInt32) network;
        score.network = (UInt32) network - score.relayOnlyDeduction;
        score.node = GetNodePoints( settings, *nodes[ i ] );
        score.score = ( score.network / settings.networkStep ) * ( MaxPoints + 1 ) + score.node;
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
