/*
 *  assetpluginFBX: the weights of the shapes of a blend channel with in-between shapes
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

#include "assetpluginFBX_CFbxInBetweenWeights.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace FBX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CFbxInBetweenWeights::Map( const TFloatVector& targetWeights, Float32 channelWeight, TFloatVector& out )
{GUCEF_TRACE;

    const size_t count = targetWeights.size();
    out.assign( count, 0.0f );
    if ( 0 == count )
        return;

    // at or below the first shape, and the only shape of a channel without in-betweens
    if ( 1 == count || channelWeight <= targetWeights[ 0 ] )
    {
        if ( targetWeights[ 0 ] > 0.0f )
            out[ 0 ] = channelWeight / targetWeights[ 0 ];
        return;
    }

    // above the last shape: the last shape continues the slope of the last segment
    const size_t last = count - 1;
    if ( channelWeight >= targetWeights[ last ] )
    {
        const Float32 span = targetWeights[ last ] - targetWeights[ last - 1 ];
        if ( span > 0.0f )
            out[ last ] = ( channelWeight - targetWeights[ last - 1 ] ) / span;
        else
            out[ last ] = 1.0f;
        return;
    }

    // between two shapes
    for ( size_t i=1; i<count; ++i )
    {
        if ( channelWeight < targetWeights[ i ] )
        {
            const Float32 span = targetWeights[ i ] - targetWeights[ i - 1 ];
            const Float32 part = span > 0.0f ? ( channelWeight - targetWeights[ i - 1 ] ) / span : 1.0f;
            out[ i - 1 ] = 1.0f - part;
            out[ i ] = part;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFbxInBetweenWeights::AddCrossings( const TFloatVector& targetWeights, const TFloatVector& sampleTimes, const TFloatVector& sampleWeights, TFloatVector& times )
{GUCEF_TRACE;

    const size_t samples = sampleTimes.size() < sampleWeights.size() ? sampleTimes.size() : sampleWeights.size();
    for ( size_t s=1; s<samples; ++s )
    {
        const Float32 t0 = sampleTimes[ s - 1 ];
        const Float32 t1 = sampleTimes[ s ];
        const Float32 w0 = sampleWeights[ s - 1 ];
        const Float32 w1 = sampleWeights[ s ];
        if ( w0 == w1 || t1 <= t0 )
            continue;
        const Float32 low = w0 < w1 ? w0 : w1;
        const Float32 high = w0 < w1 ? w1 : w0;
        for ( size_t k=0; k<targetWeights.size(); ++k )
        {
            const Float32 target = targetWeights[ k ];
            if ( target <= low || target >= high )
                continue;
            const Float32 time = t0 + ( target - w0 ) / ( w1 - w0 ) * ( t1 - t0 );

            // keep 'times' sorted and unique
            size_t at = 0;
            while ( at < times.size() && times[ at ] < time )
                ++at;
            const bool near = ( at < times.size() && fabsf( times[ at ] - time ) < 1e-6f ) || ( at > 0 && fabsf( times[ at - 1 ] - time ) < 1e-6f );
            if ( !near )
                times.insert( times.begin() + at, time );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FBX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
