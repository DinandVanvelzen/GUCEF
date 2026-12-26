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

#include "gucefDRN_CDRNInstantRunoff.h"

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

/** The place of a candidate in the candidates, which are in ascending order; their number when it is not there */
static UInt32
FindCandidate( const TDRNPeerIdVector& candidates, UInt32 peerId )
{GUCEF_TRACE;

    TDRNPeerIdVector::const_iterator found = std::lower_bound( candidates.begin(), candidates.end(), peerId );
    return found != candidates.end() && *found == peerId ? (UInt32) ( found - candidates.begin() ) : (UInt32) candidates.size();
}

/*-------------------------------------------------------------------------*/

bool
CDRNInstantRunoff::Count( const TDRNLeaderBallotVector& ballots, const TDRNPeerIdVector& candidates, UInt64 sumOfNumbers, CDRNRunoffResult& result )
{GUCEF_TRACE;

    result = CDRNRunoffResult();

    TDRNPeerIdVector in( candidates );
    std::sort( in.begin(), in.end() );
    in.erase( std::unique( in.begin(), in.end() ), in.end() );
    if ( in.empty() || ballots.empty() )
        return false;

    // who is out does not come back, so in each list the first place that can still count only moves on
    GUCEF::vector< UInt32 > places( ballots.size(), 0 );
    while ( true )
    {
        result.m_counts.push_back( CDRNRunoffCount() );
        CDRNRunoffCount& count = result.m_counts.back();
        count.m_candidates = in;
        count.m_votes.resize( in.size(), 0 );
        for ( UInt32 i=0; i<ballots.size(); ++i )
        {
            const TDRNPeerIdVector& list = ballots[ i ].m_ranking;
            UInt32 place = (UInt32) in.size();
            while ( places[ i ] < list.size() && ( place = FindCandidate( in, list[ places[ i ] ] ) ) == in.size() )
                ++places[ i ];
            if ( places[ i ] < list.size() )
                ++count.m_votes[ place ];
            else
                ++count.m_exhausted;
        }

        UInt32 total = (UInt32) ballots.size() - count.m_exhausted;
        UInt32 fewest = count.m_votes[ 0 ];
        for ( UInt32 i=0; i<in.size(); ++i )
        {
            if ( 1 == in.size() || (UInt64) count.m_votes[ i ] * 2 > total )
            {
                result.m_winnerPeerId = in[ i ];
                return true;
            }
            if ( count.m_votes[ i ] < fewest )
                fewest = count.m_votes[ i ];
        }

        UInt32 tied = (UInt32) std::count( count.m_votes.begin(), count.m_votes.end(), fewest );
        UInt32 skip = (UInt32) ( sumOfNumbers % tied );
        UInt32 out = 0;
        while ( count.m_votes[ out ] != fewest || skip-- > 0 )
            ++out;
        count.m_outPeerId = in[ out ];
        in.erase( in.begin() + out );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
