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

#ifndef GUCEF_DRN_CDRNINSTANTRUNOFF_H
#define GUCEF_DRN_CDRNINSTANTRUNOFF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERBALLOT_H
#include "gucefDRN_CDRNLeaderBallot.h"
#define GUCEF_DRN_CDRNLEADERBALLOT_H
#endif /* GUCEF_DRN_CDRNLEADERBALLOT_H ? */

#ifndef GUCEF_DRN_CDRNRUNOFFRESULT_H
#include "gucefDRN_CDRNRunoffResult.h"
#define GUCEF_DRN_CDRNRUNOFFRESULT_H
#endif /* GUCEF_DRN_CDRNRUNOFFRESULT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Counts ranked lists: the last candidate goes out until one has more than half. No network, no clock */
class GUCEF_DRN_EXPORT_CPP CDRNInstantRunoff
{
    public:

    /**
     *  Exactly one candidate goes out per count. The order of the ballots makes no difference.
     *  @param ballots      one per member. A list without a candidate that is still in is exhausted, and no part of the half
     *  @param candidates   others in the lists do not count
     *  @param sumOfNumbers decides ties for the fewest votes: CDRNLeaderAggregate::GetSumOfNumbers()
     *  @return false when there is no candidate or no ballot. The last candidate left wins, also without a vote
     */
    static bool Count( const TDRNLeaderBallotVector& ballots, const TDRNPeerIdVector& candidates, UInt64 sumOfNumbers, CDRNRunoffResult& result );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNINSTANTRUNOFF_H ? */
