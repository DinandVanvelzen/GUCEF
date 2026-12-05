/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H
#define GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which of a list of ascending times are crossed when a play position moves: the events of a clip, but also cues of
 *  any other timeline. The results are indices into the list in the order of crossing (descending when time runs
 *  backward).
 *
 *  A move forward from t0 to t1 crosses (t0, t1], a move backward [t1, t0). A move that passes the end of a looping
 *  range is split there: after the wrap the range includes its start, so a time at a wrap fires exactly once. A
 *  position that lands exactly on the end of a range stays there; the wrap happens with the next move that goes
 *  further. A scrub is not a move: set the position without calling the collector.
 *
 *  'indices' receives at most 'capacity' results. Every function returns the number of times crossed, which can be
 *  higher than the capacity. Realtime-safe, also for a move of very many loops.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTimeWindowEventCollector
{
    public:

    /**
     *  One window without wrapping: (from, to] when 'to' is higher than 'from', [to, from) when it is lower.
     *
     *  @param includeFrom  also takes the times equal to 'from' (the first move of a playback that starts there)
     */
    static UInt32 CollectWindow( const Float32* times, UInt32 count           ,
                                 Float64 from, Float64 to, bool includeFrom  ,
                                 UInt32* indices, UInt32 capacity            ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Moves a play position by 'delta' seconds within [rangeStart, rangeEnd] under a loop mode and collects the times
     *  crossed on the way; times outside the range are never collected.
     *
     *  @param mode          once and clamp-forever stop at the end of the range
     *  @param position      the play position, updated; brought into the range first
     *  @param direction     the ping-pong direction, +1 or -1, updated at every turn; other modes leave it unchanged
     *  @param includeStart  also takes the times equal to the position moved from
     */
    static UInt32 CollectAdvance( const Float32* times, UInt32 count              ,
                                  Float64 rangeStart, Float64 rangeEnd           ,
                                  TAnimationLoopMode mode                        ,
                                  Float64& position, Float64 delta               ,
                                  Int32& direction                               ,
                                  UInt32* indices, UInt32 capacity               ,
                                  bool includeStart = false                      ) GUCEF_ANIMATION_REALTIME_CONTEXT;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H ? */
