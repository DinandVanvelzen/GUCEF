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

#ifndef GUCEF_DRN_CDRNLEADERRANKING_H
#define GUCEF_DRN_CDRNLEADERRANKING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERFIGURES_H
#include "gucefDRN_CDRNLeaderFigures.h"
#define GUCEF_DRN_CDRNLEADERFIGURES_H
#endif /* GUCEF_DRN_CDRNLEADERFIGURES_H ? */

#ifndef GUCEF_DRN_CDRNLEADERROSTER_H
#include "gucefDRN_CDRNLeaderRoster.h"
#define GUCEF_DRN_CDRNLEADERROSTER_H
#endif /* GUCEF_DRN_CDRNLEADERROSTER_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSCORE_H
#include "gucefDRN_CDRNLeaderScore.h"
#define GUCEF_DRN_CDRNLEADERSCORE_H
#endif /* GUCEF_DRN_CDRNLEADERSCORE_H ? */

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

/**
 *  The formula that ranks who becomes leader: whole numbers in, whole numbers out, the same on every node. The numbers
 *  of the formula and who is relay-only are in the roster. No network, no clock.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderRanking
{
    public:

    /**
     *  Ranks the eligible nodes whose figures are given, best first.
     *  A link counts by the worse report of its two ends, and not at all when one end does not report it or did not
     *  measure it. It counts as incoming for the end that accepted it, when both ends say so.
     *  It counts as incoming for the other end too when the end that accepted it reports that it could reach that one.
     *  @param figures one entry per node, in any order; nodes that are not in the roster do not count, nor does one with
     *                 several entries. Those that are not eligible count for the network of the others
     *  @return false when nobody can be ranked, or the numbers of the formula do not go together
     */
    static bool Compute( const CDRNLeaderRoster& roster, const TDRNLeaderFiguresVector& figures, TDRNLeaderScoreVector& ranking );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERRANKING_H ? */
