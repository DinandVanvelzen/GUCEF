/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include "gucefINPUT_CStickDirectionFilter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CStickDirectionFilter::DefaultTakeThreshold = 0.5f;
const Float32 CStickDirectionFilter::DefaultKeepThreshold = 0.35f;
const Float32 CStickDirectionFilter::DefaultAngularHysteresisInDegrees = 8.0f;
const UInt32 CStickDirectionFilter::DefaultRepeatDelayInMilliseconds = 400;
const UInt32 CStickDirectionFilter::DefaultRepeatIntervalInMilliseconds = 90;

namespace {

/** The centre angle of each direction, counter-clockwise from right, with up at 90 degrees */
Float32
CentreAngleOf( EInputStickDirection direction )
{GUCEF_TRACE;

    switch ( direction )
    {
        case INPUTSTICKDIRECTION_RIGHT: return 0.0f;
        case INPUTSTICKDIRECTION_UP_RIGHT: return 45.0f;
        case INPUTSTICKDIRECTION_UP: return 90.0f;
        case INPUTSTICKDIRECTION_UP_LEFT: return 135.0f;
        case INPUTSTICKDIRECTION_LEFT: return 180.0f;
        case INPUTSTICKDIRECTION_DOWN_LEFT: return 225.0f;
        case INPUTSTICKDIRECTION_DOWN: return 270.0f;
        case INPUTSTICKDIRECTION_DOWN_RIGHT: return 315.0f;
        default: return 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

Float32
AngleDistance( Float32 a, Float32 b )
{GUCEF_TRACE;

    Float32 d = fmodf( fabsf( a - b ), 360.0f );
    return d > 180.0f ? 360.0f - d : d;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStickDirectionFilter::CStickDirectionFilter( void )
    : m_takeThreshold( DefaultTakeThreshold )
    , m_keepThreshold( DefaultKeepThreshold )
    , m_angularHysteresis( DefaultAngularHysteresisInDegrees )
    , m_sectorCount( 4 )
    , m_repeatDelay( DefaultRepeatDelayInMilliseconds )
    , m_repeatInterval( DefaultRepeatIntervalInMilliseconds )
    , m_direction( INPUTSTICKDIRECTION_NONE )
    , m_releasedDirection( INPUTSTICKDIRECTION_NONE )
    , m_nextRepeat( 0 )
    , m_pressed( false )
    , m_repeated( false )
    , m_released( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStickDirectionFilter::SetThresholds( Float32 take, Float32 keep )
{GUCEF_TRACE;

    if ( keep > take )
        keep = take;
    m_takeThreshold = take;
    m_keepThreshold = keep;
}

/*-------------------------------------------------------------------------*/

Float32 CStickDirectionFilter::GetTakeThreshold( void ) const {GUCEF_TRACE; return m_takeThreshold; }
Float32 CStickDirectionFilter::GetKeepThreshold( void ) const {GUCEF_TRACE; return m_keepThreshold; }
void CStickDirectionFilter::SetAngularHysteresisInDegrees( Float32 degrees ) {GUCEF_TRACE; m_angularHysteresis = degrees > 0.0f ? degrees : 0.0f; }
Float32 CStickDirectionFilter::GetAngularHysteresisInDegrees( void ) const {GUCEF_TRACE; return m_angularHysteresis; }
void CStickDirectionFilter::SetSectorCount( UInt32 sectorCount ) {GUCEF_TRACE; m_sectorCount = 8 == sectorCount ? 8 : 4; }
UInt32 CStickDirectionFilter::GetSectorCount( void ) const {GUCEF_TRACE; return m_sectorCount; }
UInt32 CStickDirectionFilter::GetRepeatDelayInMilliseconds( void ) const {GUCEF_TRACE; return m_repeatDelay; }
UInt32 CStickDirectionFilter::GetRepeatIntervalInMilliseconds( void ) const {GUCEF_TRACE; return m_repeatInterval; }
EInputStickDirection CStickDirectionFilter::GetDirection( void ) const {GUCEF_TRACE; return m_direction; }
bool CStickDirectionFilter::HasPressed( void ) const {GUCEF_TRACE; return m_pressed; }
bool CStickDirectionFilter::HasRepeated( void ) const {GUCEF_TRACE; return m_repeated; }
bool CStickDirectionFilter::HasReleased( void ) const {GUCEF_TRACE; return m_released; }
EInputStickDirection CStickDirectionFilter::GetReleasedDirection( void ) const {GUCEF_TRACE; return m_releasedDirection; }

/*-------------------------------------------------------------------------*/

void
CStickDirectionFilter::SetRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds )
{GUCEF_TRACE;

    m_repeatDelay = delayInMilliseconds;
    m_repeatInterval = intervalInMilliseconds > 0 ? intervalInMilliseconds : 1;
}

/*-------------------------------------------------------------------------*/

EInputStickDirection
CStickDirectionFilter::SectorOf( Float32 angleInDegrees, Float32 widening ) const
{GUCEF_TRACE;

    static const EInputStickDirection four[ 4 ] =
        { INPUTSTICKDIRECTION_RIGHT, INPUTSTICKDIRECTION_UP, INPUTSTICKDIRECTION_LEFT, INPUTSTICKDIRECTION_DOWN };
    static const EInputStickDirection eight[ 8 ] =
        { INPUTSTICKDIRECTION_RIGHT, INPUTSTICKDIRECTION_UP_RIGHT, INPUTSTICKDIRECTION_UP, INPUTSTICKDIRECTION_UP_LEFT,
          INPUTSTICKDIRECTION_LEFT, INPUTSTICKDIRECTION_DOWN_LEFT, INPUTSTICKDIRECTION_DOWN, INPUTSTICKDIRECTION_DOWN_RIGHT };

    const Float32 halfSector = 180.0f / (Float32) m_sectorCount;

    // the held direction keeps its sector widened by the hysteresis
    if ( INPUTSTICKDIRECTION_NONE != m_direction && widening > 0.0f )
    {
        if ( AngleDistance( angleInDegrees, CentreAngleOf( m_direction ) ) <= halfSector + widening )
            return m_direction;
    }

    const EInputStickDirection* table = 8 == m_sectorCount ? eight : four;
    UInt32 best = 0;
    Float32 bestDistance = 361.0f;
    for ( UInt32 i=0; i<m_sectorCount; ++i )
    {
        const Float32 distance = AngleDistance( angleInDegrees, CentreAngleOf( table[ i ] ) );
        if ( distance < bestDistance )
        {
            bestDistance = distance;
            best = i;
        }
    }
    return table[ best ];
}

/*-------------------------------------------------------------------------*/

void
CStickDirectionFilter::Update( Float32 x, Float32 y, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    m_pressed = false;
    m_repeated = false;
    m_released = false;
    m_releasedDirection = INPUTSTICKDIRECTION_NONE;

    const Float32 magnitude = sqrtf( x * x + y * y );
    const Float32 threshold = INPUTSTICKDIRECTION_NONE == m_direction ? m_takeThreshold : m_keepThreshold;

    EInputStickDirection direction = INPUTSTICKDIRECTION_NONE;
    if ( magnitude >= threshold && magnitude > 0.0f )
    {
        // screen convention: y positive down, so up is the negative y
        Float32 angle = atan2f( -y, x ) * 57.29578f;
        if ( angle < 0.0f )
            angle += 360.0f;
        direction = SectorOf( angle, m_angularHysteresis );

        // a new direction (not the held one) needs the take threshold
        if ( direction != m_direction && INPUTSTICKDIRECTION_NONE != m_direction && magnitude < m_takeThreshold )
            direction = m_direction;
    }

    if ( direction != m_direction )
    {
        if ( INPUTSTICKDIRECTION_NONE != m_direction )
        {
            m_released = true;
            m_releasedDirection = m_direction;
        }
        m_direction = direction;
        if ( INPUTSTICKDIRECTION_NONE != direction )
        {
            m_pressed = true;
            m_nextRepeat = timeInMicroseconds + (UInt64) m_repeatDelay * 1000;
        }
        return;
    }

    if ( INPUTSTICKDIRECTION_NONE != m_direction && m_repeatDelay > 0 && timeInMicroseconds >= m_nextRepeat )
    {
        m_repeated = true;
        m_nextRepeat += (UInt64) m_repeatInterval * 1000;
        if ( m_nextRepeat <= timeInMicroseconds )
            m_nextRepeat = timeInMicroseconds + (UInt64) m_repeatInterval * 1000;
    }
}

/*-------------------------------------------------------------------------*/

void
CStickDirectionFilter::Reset( void )
{GUCEF_TRACE;

    m_direction = INPUTSTICKDIRECTION_NONE;
    m_releasedDirection = INPUTSTICKDIRECTION_NONE;
    m_nextRepeat = 0;
    m_pressed = false;
    m_repeated = false;
    m_released = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
