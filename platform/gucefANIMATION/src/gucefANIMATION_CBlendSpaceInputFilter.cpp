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

#include "gucefANIMATION_CBlendSpaceInputFilter.h"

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

CBlendSpaceInputFilter::CBlendSpaceInputFilter( void )
    : m_type( TYPE_NONE )
    , m_time( 0.0 )
    , m_dampingRatio( 1.0 )
    , m_maxSpeed( 0.0 )
    , m_ageClock()
    , m_values()
    , m_first( 0 )
    , m_count( 0 )
    , m_now( 0.0 )
    , m_value( 0.0 )
    , m_rate( 0.0 )
    , m_primed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceInputFilter::Setup( EType type, Float32 time, Float32 dampingRatio, Float32 maxSpeed, UInt32 maxSamples )
{GUCEF_TRACE;

    m_type = type;
    m_time = time > 0.0f ? static_cast< Float64 >( time ) : 0.0;
    m_dampingRatio = dampingRatio >= 0.0f ? static_cast< Float64 >( dampingRatio ) : 0.0;
    m_maxSpeed = maxSpeed > 0.0f ? static_cast< Float64 >( maxSpeed ) : 0.0;
    if ( maxSamples < 1 )
        maxSamples = 1;
    m_ageClock.assign( maxSamples, 0.0 );
    m_values.assign( maxSamples, 0.0 );
    m_first = 0;
    m_count = 0;
    m_now = 0.0;
    m_value = 0.0;
    m_rate = 0.0;
    m_primed = false;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceInputFilter::Reset( Float32 value )
{GUCEF_TRACE;

    m_now = 0.0;
    m_value = value;
    m_rate = 0.0;
    m_first = 0;
    m_count = 0;
    if ( !m_values.empty() )
    {
        m_ageClock[ 0 ] = 0.0;
        m_values[ 0 ] = value;
        m_count = 1;
    }
    m_primed = true;
}

/*-------------------------------------------------------------------------*/

CBlendSpaceInputFilter::EType
CBlendSpaceInputFilter::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceInputFilter::IsActive( void ) const
{GUCEF_TRACE;

    return TYPE_NONE != m_type && m_time > 0.0;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceInputFilter::FromString( const CORE::CString& name, EType& type )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    if ( lower == "none" )
        type = TYPE_NONE;
    else if ( lower == "average" )
        type = TYPE_AVERAGE;
    else if ( lower == "linear" )
        type = TYPE_LINEAR;
    else if ( lower == "cubic" )
        type = TYPE_CUBIC;
    else if ( lower == "easeinout" )
        type = TYPE_EASEINOUT;
    else if ( lower == "exponential" )
        type = TYPE_EXPONENTIAL;
    else if ( lower == "springdamper" )
        type = TYPE_SPRINGDAMPER;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceInputFilter::IntegrateSpring( Float32 input, Float64 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // x: the displacement of the value from the input, r: its rate; x'' = -omega^2 x - 2 zeta omega x'
    const Float64 omega = 6.283185307179586 / m_time;
    const Float64 zeta = m_dampingRatio;
    const Float64 x0 = m_value - static_cast< Float64 >( input );
    const Float64 r0 = m_rate;
    Float64 x = 0.0;
    Float64 r = 0.0;

    if ( fabs( zeta - 1.0 ) < 1.0e-4 )
    {
        const Float64 decay = exp( -omega * deltaTime );
        const Float64 c = r0 + omega * x0;
        x = ( x0 + c * deltaTime ) * decay;
        r = ( r0 - omega * c * deltaTime ) * decay;
    }
    else if ( zeta < 1.0 )
    {
        const Float64 a = zeta * omega;
        const Float64 b = omega * sqrt( 1.0 - zeta * zeta );
        const Float64 cosine = cos( b * deltaTime );
        const Float64 sine = sin( b * deltaTime );
        const Float64 decay = exp( -a * deltaTime );
        const Float64 bigB = ( r0 + a * x0 ) / b;
        x = decay * ( x0 * cosine + bigB * sine );
        r = decay * ( ( -a * x0 + b * bigB ) * cosine + ( -a * bigB - b * x0 ) * sine );
    }
    else
    {
        const Float64 root = omega * sqrt( zeta * zeta - 1.0 );
        const Float64 s1 = -zeta * omega + root;
        const Float64 s2 = -zeta * omega - root;
        const Float64 c2 = ( r0 - s1 * x0 ) / ( s2 - s1 );
        const Float64 c1 = x0 - c2;
        const Float64 e1 = exp( s1 * deltaTime );
        const Float64 e2 = exp( s2 * deltaTime );
        x = c1 * e1 + c2 * e2;
        r = s1 * c1 * e1 + s2 * c2 * e2;
    }

    if ( m_maxSpeed > 0.0 )
    {
        if ( r > m_maxSpeed )
            r = m_maxSpeed;
        else if ( r < -m_maxSpeed )
            r = -m_maxSpeed;
        // the value moves at most as fast as the limit within the step
        const Float64 moved = x - x0;
        const Float64 limit = m_maxSpeed * deltaTime;
        if ( moved > limit )
            x = x0 + limit;
        else if ( moved < -limit )
            x = x0 - limit;
    }
    m_value = static_cast< Float64 >( input ) + x;
    m_rate = r;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceInputFilter::Update( Float32 input, Float32 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsActive() )
        return input;
    if ( !m_primed )
        Reset( input );
    const Float64 dt = deltaTime > 0.0f ? static_cast< Float64 >( deltaTime ) : 0.0;

    if ( TYPE_EXPONENTIAL == m_type )
    {
        m_value += ( static_cast< Float64 >( input ) - m_value ) * ( 1.0 - exp( -dt / m_time ) );
        return static_cast< Float32 >( m_value );
    }
    if ( TYPE_SPRINGDAMPER == m_type )
    {
        if ( dt > 0.0 )
            IntegrateSpring( input, dt );
        return static_cast< Float32 >( m_value );
    }

    // the window types
    const UInt32 capacity = static_cast< UInt32 >( m_values.size() );
    m_now += dt;
    if ( m_count == capacity )
    {
        m_first = ( m_first + 1 ) % capacity;
        --m_count;
    }
    const UInt32 slot = ( m_first + m_count ) % capacity;
    m_ageClock[ slot ] = m_now;
    m_values[ slot ] = static_cast< Float64 >( input );
    ++m_count;
    while ( m_count > 1 && m_now - m_ageClock[ m_first ] >= m_time - 1.0e-6 )
    {
        m_first = ( m_first + 1 ) % capacity;
        --m_count;
    }

    Float64 weightSum = 0.0;
    Float64 valueSum = 0.0;
    for ( UInt32 i=0; i<m_count; ++i )
    {
        const UInt32 at = ( m_first + i ) % capacity;
        const Float64 alpha = 1.0 - ( m_now - m_ageClock[ at ] ) / m_time;
        Float64 c = 1.0;
        switch ( m_type )
        {
            case TYPE_LINEAR:   c = alpha; break;
            case TYPE_CUBIC:    c = alpha * alpha * alpha; break;
            case TYPE_EASEINOUT: c = alpha * alpha * ( 3.0 - 2.0 * alpha ); break;
            default:            break;
        }
        weightSum += c;
        valueSum += c * m_values[ at ];
    }
    m_value = weightSum > 0.0 ? valueSum / weightSum : static_cast< Float64 >( input );
    return static_cast< Float32 >( m_value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
