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

#include "gucefANIMATION_CBlendSpace1D.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendSpace1D::CBlendSpace1D( void )
    : m_positions()
    , m_sorted()
    , m_order()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace1D::Build( const Float32* positions, UInt32 count )
{GUCEF_TRACE;

    Clear();
    if ( GUCEF_NULL == positions || 0 == count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        // refuses NaN and infinities
        if ( !( fabsf( positions[ i ] ) <= 3.0e38f ) )
            return false;
    }

    m_positions.assign( positions, positions + count );
    m_order.resize( count );
    m_sorted.resize( count );

    // insertion sort, stable: equal positions keep their input order (sample counts are small)
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 j = i;
        while ( j > 0 && m_positions[ m_order[ j - 1 ] ] > positions[ i ] )
        {
            m_order[ j ] = m_order[ j - 1 ];
            --j;
        }
        m_order[ j ] = i;
    }
    for ( UInt32 i=0; i<count; ++i )
        m_sorted[ i ] = m_positions[ m_order[ i ] ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpace1D::Clear( void )
{GUCEF_TRACE;

    m_positions.clear();
    m_sorted.clear();
    m_order.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace1D::GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_positions.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpace1D::GetPosition( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( sample < m_positions.size() );
    return m_positions[ sample ];
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpace1D::GetMinimum( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_sorted.empty() ? 0.0f : m_sorted.front();
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpace1D::GetMaximum( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_sorted.empty() ? 0.0f : m_sorted.back();
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace1D::ComputeWeights( Float32 x, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_positions.size() );
    if ( 0 == count || GUCEF_NULL == weights )
        return 0;
    for ( UInt32 i=0; i<count; ++i )
        weights[ i ] = 0.0f;

    // NaN fails both tests and lands on the lowest sample
    if ( !( x > m_sorted[ 0 ] ) )
    {
        weights[ m_order[ 0 ] ] = 1.0f;
        return 1;
    }
    if ( x >= m_sorted[ count - 1 ] )
    {
        // the first sample at the highest position
        UInt32 last = count - 1;
        while ( last > 0 && m_sorted[ last - 1 ] == m_sorted[ count - 1 ] )
            --last;
        weights[ m_order[ last ] ] = 1.0f;
        return 1;
    }

    // the segment [ m_sorted[ low ], m_sorted[ low + 1 ] ) that holds x, by bisection
    UInt32 low = 0;
    UInt32 high = count - 1;
    while ( high - low > 1 )
    {
        const UInt32 middle = ( low + high ) / 2;
        if ( m_sorted[ middle ] <= x )
            low = middle;
        else
            high = middle;
    }
    // of equal positions at the low end the first takes the weight
    UInt32 first = low;
    while ( first > 0 && m_sorted[ first - 1 ] == m_sorted[ low ] )
        --first;

    const Float32 span = m_sorted[ high ] - m_sorted[ low ];
    const Float32 t = span > 0.0f ? ( x - m_sorted[ low ] ) / span : 0.0f;
    if ( t <= 0.0f )
    {
        weights[ m_order[ first ] ] = 1.0f;
        return 1;
    }
    weights[ m_order[ first ] ] = 1.0f - t;
    weights[ m_order[ high ] ] = t;
    return 2;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
