/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include <cmath>

#include "gucefGUI_CFittsBezierMotionModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

class CFittsBezierXorShift32
{
    public:

    explicit CFittsBezierXorShift32( UInt32 seed )
        : m_state( 0 != seed ? seed : 0x6D2B79F5u )
    {
    }

    UInt32 NextUInt32( void )
    {
        UInt32 x = m_state;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        m_state = x;
        return x;
    }

    /** Returns a float in [-1, 1] */
    Float32 NextSignedFloat( void )
    {
        return ( (Float32) ( NextUInt32() & 0x00FFFFFFu ) / (Float32) 0x007FFFFFu ) - 1.0f;
    }

    private:

    UInt32 m_state;
};

class CFittsBezierMathHelpers
{
    public:

    static Int32 RoundToInt32( Float64 value )
    {
        return (Int32) ( value < 0.0 ? value - 0.5 : value + 0.5 );
    }

    static Float64 EaseInOutCubic( Float64 t )
    {
        return t * t * ( 3.0 - 2.0 * t );
    }

    static Float64 EvalCubicBezier( Float64 p0, Float64 p1, Float64 p2, Float64 p3, Float64 t )
    {
        const Float64 u = 1.0 - t;
        return u * u * u * p0 +
               3.0 * u * u * t * p1 +
               3.0 * u * t * t * p2 +
               t * t * t * p3;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFittsBezierMotionModel::CFittsBezierMotionModel( void )
    : CPointerMotionModel()
    , m_baseMs( 80.0f )
    , m_slopeMs( 95.0f )
    , m_minDurationMs( 40 )
    , m_maxDurationMs( 2000 )
    , m_overshootThreshold( 180.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFittsBezierMotionModel::CFittsBezierMotionModel( Float32 baseMs        ,
                                                  Float32 slopeMs       ,
                                                  UInt32 minDurationMs  ,
                                                  UInt32 maxDurationMs  ,
                                                  Float32 overshootDist )
    : CPointerMotionModel()
    , m_baseMs( baseMs )
    , m_slopeMs( slopeMs )
    , m_minDurationMs( minDurationMs )
    , m_maxDurationMs( maxDurationMs )
    , m_overshootThreshold( overshootDist )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFittsBezierMotionModel::~CFittsBezierMotionModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFittsBezierMotionModel::SetFittsParameters( Float32 baseMs, Float32 slopeMs )
{GUCEF_TRACE;

    m_baseMs = baseMs;
    m_slopeMs = slopeMs;
}

/*-------------------------------------------------------------------------*/

Float32
CFittsBezierMotionModel::GetBaseMs( void ) const
{GUCEF_TRACE;

    return m_baseMs;
}

/*-------------------------------------------------------------------------*/

Float32
CFittsBezierMotionModel::GetSlopeMs( void ) const
{GUCEF_TRACE;

    return m_slopeMs;
}

/*-------------------------------------------------------------------------*/

void
CFittsBezierMotionModel::SetDurationBounds( UInt32 minDurationMs, UInt32 maxDurationMs )
{GUCEF_TRACE;

    m_minDurationMs = minDurationMs;
    m_maxDurationMs = maxDurationMs >= minDurationMs ? maxDurationMs : minDurationMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CFittsBezierMotionModel::GetMinDurationMs( void ) const
{GUCEF_TRACE;

    return m_minDurationMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CFittsBezierMotionModel::GetMaxDurationMs( void ) const
{GUCEF_TRACE;

    return m_maxDurationMs;
}

/*-------------------------------------------------------------------------*/

void
CFittsBezierMotionModel::SetOvershootThreshold( Float32 distancePx )
{GUCEF_TRACE;

    m_overshootThreshold = distancePx;
}

/*-------------------------------------------------------------------------*/

Float32
CFittsBezierMotionModel::GetOvershootThreshold( void ) const
{GUCEF_TRACE;

    return m_overshootThreshold;
}

/*-------------------------------------------------------------------------*/

UInt32
CFittsBezierMotionModel::ComputeDurationMs( Int32 fromX             ,
                                            Int32 fromY             ,
                                            Int32 toX               ,
                                            Int32 toY               ,
                                            UInt32 targetWidth      ,
                                            Float32 speedMultiplier ,
                                            bool skipPresentation   ) const
{GUCEF_TRACE;

    if ( skipPresentation )
        return 0;

    const Float64 dx = (Float64) ( toX - fromX );
    const Float64 dy = (Float64) ( toY - fromY );
    const Float64 distance = std::sqrt( dx * dx + dy * dy );
    if ( distance <= 0.0 )
        return 0;

    const Float64 width = (Float64) ( targetWidth > 0 ? targetWidth : 1 );
    const Float64 id = std::log( 1.0 + distance / width ) / std::log( 2.0 );
    Float64 duration = (Float64) m_baseMs + (Float64) m_slopeMs * id;
    if ( duration < (Float64) m_minDurationMs )
        duration = (Float64) m_minDurationMs;
    if ( duration > (Float64) m_maxDurationMs )
        duration = (Float64) m_maxDurationMs;

    const Float64 speed = (Float64) SanitizeSpeed( speedMultiplier );
    const Float64 scaled = duration / speed;
    if ( scaled < 1.0 )
        return 1;
    return (UInt32) ( scaled + 0.5 );
}

/*-------------------------------------------------------------------------*/

void
CFittsBezierMotionModel::PlanPath( Int32 fromX                     ,
                                   Int32 fromY                     ,
                                   Int32 toX                       ,
                                   Int32 toY                       ,
                                   UInt32 targetWidth              ,
                                   UInt32 seed                     ,
                                   Float32 speedMultiplier         ,
                                   bool skipPresentation           ,
                                   TMotionSampleVector& samplesOut ) const
{GUCEF_TRACE;

    samplesOut.clear();

    if ( skipPresentation )
    {
        samplesOut.push_back( SMotionSample( toX, toY, 0 ) );
        return;
    }

    const Float64 dx = (Float64) ( toX - fromX );
    const Float64 dy = (Float64) ( toY - fromY );
    const Float64 distance = std::sqrt( dx * dx + dy * dy );
    const UInt32 durationMs = ComputeDurationMs( fromX, fromY, toX, toY, targetWidth, speedMultiplier, false );
    if ( distance <= 0.0 || 0 == durationMs )
    {
        samplesOut.push_back( SMotionSample( toX, toY, 0 ) );
        return;
    }

    const Float32 speed = SanitizeSpeed( speedMultiplier );
    UInt32 stepCount = durationMs / 16u;
    if ( stepCount < 4u )
        stepCount = 4u;
    if ( stepCount > 64u )
        stepCount = 64u;
    if ( speed >= 8.0f )
    {
        stepCount = stepCount > 2u ? 2u : stepCount;
    }

    CFittsBezierXorShift32 rng( seed );
    const Float64 dirX = dx / distance;
    const Float64 dirY = dy / distance;
    const Float64 perpX = -dirY;
    const Float64 perpY = dirX;

    Float64 maxOffset = distance * 0.18;
    if ( maxOffset > 60.0 )
        maxOffset = 60.0;
    const Float64 offset1 = (Float64) rng.NextSignedFloat() * maxOffset;
    const Float64 offset2 = (Float64) rng.NextSignedFloat() * maxOffset;

    const bool useOvershoot = ( distance > (Float64) m_overshootThreshold ) && ( speed < 8.0f ) && ( stepCount >= 6u );
    Float64 aimX = (Float64) toX;
    Float64 aimY = (Float64) toY;
    if ( useOvershoot )
    {
        const Float64 overshootMag = 4.0 + ( (Float64) ( rng.NextUInt32() % 1000u ) / 1000.0 ) * 8.0;
        aimX += dirX * overshootMag;
        aimY += dirY * overshootMag;
    }

    const Float64 p0x = (Float64) fromX;
    const Float64 p0y = (Float64) fromY;
    const Float64 p1x = p0x + ( aimX - p0x ) * 0.30 + perpX * offset1;
    const Float64 p1y = p0y + ( aimY - p0y ) * 0.30 + perpY * offset1;
    const Float64 p2x = p0x + ( aimX - p0x ) * 0.72 + perpX * offset2;
    const Float64 p2y = p0y + ( aimY - p0y ) * 0.72 + perpY * offset2;

    samplesOut.reserve( stepCount );

    const UInt32 mainSteps = useOvershoot ? ( stepCount - 2u ) : stepCount;
    const Float64 mainDuration = useOvershoot ? ( (Float64) durationMs * 0.85 ) : (Float64) durationMs;

    for ( UInt32 i = 1; i <= mainSteps; ++i )
    {
        const Float64 rawT = (Float64) i / (Float64) mainSteps;
        const Float64 easedT = CFittsBezierMathHelpers::EaseInOutCubic( rawT );
        const Float64 sx = CFittsBezierMathHelpers::EvalCubicBezier( p0x, p1x, p2x, aimX, easedT );
        const Float64 sy = CFittsBezierMathHelpers::EvalCubicBezier( p0y, p1y, p2y, aimY, easedT );
        const UInt32 st = ( !useOvershoot && i == stepCount ) ? durationMs : (UInt32) ( rawT * mainDuration + 0.5 );
        samplesOut.push_back( SMotionSample( CFittsBezierMathHelpers::RoundToInt32( sx ), CFittsBezierMathHelpers::RoundToInt32( sy ), st ) );
    }

    if ( useOvershoot )
    {
        const Float64 settleMidX = ( aimX + (Float64) toX ) * 0.5;
        const Float64 settleMidY = ( aimY + (Float64) toY ) * 0.5;
        const UInt32 settleMidTime = (UInt32) ( (Float64) durationMs * 0.925 + 0.5 );
        samplesOut.push_back( SMotionSample( CFittsBezierMathHelpers::RoundToInt32( settleMidX ), CFittsBezierMathHelpers::RoundToInt32( settleMidY ), settleMidTime ) );
        samplesOut.push_back( SMotionSample( toX, toY, durationMs ) );
    }
    else if ( !samplesOut.empty() )
    {
        samplesOut.back().x = toX;
        samplesOut.back().y = toY;
        samplesOut.back().timeMs = durationMs;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
