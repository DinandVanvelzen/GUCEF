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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefANIMATION_CTimeWindowEventCollector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of times below 'value' ( or not above it, with 'includeEqual' ) in an ascending list */
UInt32
CountBelow( const Float32* times, UInt32 count, Float64 value, bool includeEqual ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 low = 0;
    UInt32 high = count;
    while ( low < high )
    {
        const UInt32 middle = low + ( high - low ) / 2;
        const Float64 time = times[ middle ];
        if ( time < value || ( includeEqual && time == value ) )
            low = middle + 1;
        else
            high = middle;
    }
    return low;
}

/*-------------------------------------------------------------------------*/

/** Appends the indices of the times of one window, in the order of crossing */
void
Append( const Float32* times, UInt32 count, Float64 from, Float64 to, bool forward, bool includeFrom ,
        UInt32* indices, UInt32 capacity, UInt32& found                                             ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // [ first, end ) is the part of the list inside the window
    const UInt32 first = forward ? CountBelow( times, count, from, !includeFrom ) : CountBelow( times, count, to, false );
    const UInt32 end = forward ? CountBelow( times, count, to, true ) : CountBelow( times, count, from, includeFrom );
    for ( UInt32 n=first; n<end; ++n )
    {
        if ( found < capacity && GUCEF_NULL != indices )
            indices[ found ] = forward ? n : end - 1 - ( n - first );
        if ( found < 0xFFFFFFFFU )
            ++found;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CTimeWindowEventCollector::CollectWindow( const Float32* times, UInt32 count           ,
                                          Float64 from, Float64 to, bool includeFrom  ,
                                          UInt32* indices, UInt32 capacity            ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 found = 0;
    if ( GUCEF_NULL != times )
        Append( times, count, from, to, to >= from, includeFrom, indices, capacity, found );
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimeWindowEventCollector::CollectAdvance( const Float32* times, UInt32 count      ,
                                           Float64 rangeStart, Float64 rangeEnd   ,
                                           TAnimationLoopMode mode                ,
                                           Float64& position, Float64 delta       ,
                                           Int32& direction                       ,
                                           UInt32* indices, UInt32 capacity       ,
                                           bool includeStart                      ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == times )
        count = 0;
    if ( GUCEF_NULL == indices )
        capacity = 0;
    if ( !( 0.0 == delta - delta ) )
        delta = 0.0;

    // brought into the range, also when it is not a number
    if ( !( position >= rangeStart ) )
        position = rangeStart;
    else
    if ( position > rangeEnd )
        position = rangeEnd;

    UInt32 found = 0;
    const Float64 length = rangeEnd - rangeStart;
    const bool pingPong = ANIMATIONLOOPMODE_PINGPONG == mode;
    const Float64 movement = pingPong && direction < 0 ? -delta : delta;
    if ( !( length > 0.0 ) || 0.0 == movement )
    {
        if ( includeStart )
            Append( times, count, position, position, true, true, indices, capacity, found );
        return found;
    }

    bool forward = movement > 0.0;
    bool includeFrom = includeStart;
    Float64 remaining = forward ? movement : -movement;
    for ( ;; )
    {
        const Float64 boundary = forward ? rangeEnd : rangeStart;
        const Float64 distance = forward ? boundary - position : position - boundary;
        if ( remaining <= distance )
        {
            Float64 target = forward ? position + remaining : position - remaining;
            if ( forward ? target > boundary : target < boundary )
                target = boundary;
            Append( times, count, position, target, forward, includeFrom, indices, capacity, found );
            position = target;
            return found;
        }

        Append( times, count, position, boundary, forward, includeFrom, indices, capacity, found );
        remaining -= distance;

        if ( ANIMATIONLOOPMODE_LOOP == mode )
        {
            position = forward ? rangeStart : rangeEnd;
            includeFrom = true;
        }
        else
        if ( pingPong )
        {
            position = boundary;
            includeFrom = false;
            forward = !forward;
            direction = direction < 0 ? 1 : -1;
        }
        else
        {
            position = boundary;
            return found;
        }

        // whole cycles that cannot add results are only counted, so the cost does not grow with the size of the move
        const Float64 cycle = pingPong ? 2.0 * length : length;
        if ( remaining > cycle )
        {
            UInt32 perCycle = 0;
            for ( UInt32 i=0; i<count; ++i )
            {
                const Float64 time = times[ i ];
                if ( time < rangeStart || time > rangeEnd )
                    continue;
                if ( !pingPong )
                    ++perCycle;
                else
                    perCycle += ( time > rangeStart && time < rangeEnd ) ? 2 : 1;
            }
            if ( 0 == perCycle || found >= capacity )
            {
                Float64 cycles = floor( remaining / cycle );
                if ( cycles * cycle >= remaining )
                    cycles -= 1.0;
                if ( cycles > 0.0 )
                {
                    const Float64 total = static_cast< Float64 >( found ) + cycles * static_cast< Float64 >( perCycle );
                    found = total < 4294967295.0 ? static_cast< UInt32 >( total ) : 0xFFFFFFFFU;
                    remaining -= cycles * cycle;
                    if ( !( remaining >= 0.0 && remaining <= cycle ) )
                        remaining = cycle;      // the move was too large for the precision of a Float64
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
