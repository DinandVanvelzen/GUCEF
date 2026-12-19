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

#include "gucefINPUT_CStickResponse.h"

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

const Float32 CStickResponse::DefaultInnerDeadZone = 0.12f;
const Float32 CStickResponse::DefaultOuterDeadZone = 0.95f;
const Float32 CStickResponse::DefaultReleaseSpeedInThrowsPerSecond = 6.0f;
const UInt32 CStickResponse::DefaultReleaseFreezeInMicroseconds = 50000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStickResponse::CStickResponse( void )
    : m_innerDeadZone( DefaultInnerDeadZone )
    , m_outerDeadZone( DefaultOuterDeadZone )
    , m_releaseSpeed( DefaultReleaseSpeedInThrowsPerSecond )
    , m_releaseFreeze( DefaultReleaseFreezeInMicroseconds )
    , m_lastX( 0.0f )
    , m_lastY( 0.0f )
    , m_lastTime( 0 )
    , m_hasLast( false )
    , m_releasing( false )
    , m_releaseStart( 0 )
    , m_releaseDirX( 0.0f )
    , m_releaseDirY( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStickResponse::SetInnerDeadZone( Float32 innerDeadZone )
{GUCEF_TRACE;

    if ( innerDeadZone < 0.0f )
        innerDeadZone = 0.0f;
    if ( innerDeadZone > 0.9f )
        innerDeadZone = 0.9f;
    m_innerDeadZone = innerDeadZone;
    if ( m_outerDeadZone < m_innerDeadZone + 0.05f )
        m_outerDeadZone = m_innerDeadZone + 0.05f;
}

/*-------------------------------------------------------------------------*/

Float32
CStickResponse::GetInnerDeadZone( void ) const
{GUCEF_TRACE;

    return m_innerDeadZone;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::SetOuterDeadZone( Float32 outerDeadZone )
{GUCEF_TRACE;

    if ( outerDeadZone > 1.0f )
        outerDeadZone = 1.0f;
    if ( outerDeadZone < m_innerDeadZone + 0.05f )
        outerDeadZone = m_innerDeadZone + 0.05f;
    m_outerDeadZone = outerDeadZone;
}

/*-------------------------------------------------------------------------*/

Float32
CStickResponse::GetOuterDeadZone( void ) const
{GUCEF_TRACE;

    return m_outerDeadZone;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::SetReleaseSpeed( Float32 throwsPerSecond )
{GUCEF_TRACE;

    m_releaseSpeed = throwsPerSecond > 0.0f ? throwsPerSecond : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CStickResponse::GetReleaseSpeed( void ) const
{GUCEF_TRACE;

    return m_releaseSpeed;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::SetReleaseFreezeInMicroseconds( UInt32 freeze )
{GUCEF_TRACE;

    m_releaseFreeze = freeze;
}

/*-------------------------------------------------------------------------*/

UInt32
CStickResponse::GetReleaseFreezeInMicroseconds( void ) const
{GUCEF_TRACE;

    return m_releaseFreeze;
}

/*-------------------------------------------------------------------------*/

bool
CStickResponse::IsReleasing( void ) const
{GUCEF_TRACE;

    return m_releasing;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::Shape( Float32 rawX, Float32 rawY, Float32 curveExponent, Float32& processedX, Float32& processedY ) const
{GUCEF_TRACE;

    processedX = 0.0f;
    processedY = 0.0f;

    const Float32 magnitude = sqrtf( rawX * rawX + rawY * rawY );
    if ( magnitude <= m_innerDeadZone || magnitude <= 0.0f )
        return;

    Float32 scaled = ( magnitude - m_innerDeadZone ) / ( m_outerDeadZone - m_innerDeadZone );
    if ( scaled > 1.0f )
        scaled = 1.0f;
    if ( curveExponent > 0.0f && 1.0f != curveExponent )
        scaled = powf( scaled, curveExponent );

    processedX = rawX / magnitude * scaled;
    processedY = rawY / magnitude * scaled;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::Process( Float32 rawX, Float32 rawY, UInt64 timeInMicroseconds, Float32 curveExponent, CInputAxisSample& sample )
{GUCEF_TRACE;

    const Float32 magnitude = sqrtf( rawX * rawX + rawY * rawY );

    if ( m_hasLast && timeInMicroseconds > m_lastTime && !m_releasing )
    {
        const Float32 lastMagnitude = sqrtf( m_lastX * m_lastX + m_lastY * m_lastY );
        if ( lastMagnitude > m_innerDeadZone )
        {
            // the part of the new vector along the last direction; a stick that springs through the centre drops below zero
            const Float32 dirX = m_lastX / lastMagnitude;
            const Float32 dirY = m_lastY / lastMagnitude;
            const Float32 along = rawX * dirX + rawY * dirY;
            const Float32 seconds = (Float32) ( timeInMicroseconds - m_lastTime ) / 1000000.0f;
            const Float32 dropSpeed = ( lastMagnitude - along ) / seconds;
            if ( dropSpeed > m_releaseSpeed && along < lastMagnitude * 0.75f )
            {
                m_releasing = true;
                m_releaseStart = timeInMicroseconds;
                m_releaseDirX = dirX;
                m_releaseDirY = dirY;
            }
        }
    }

    if ( m_releasing )
    {
        const UInt64 sinceRelease = timeInMicroseconds >= m_releaseStart ? timeInMicroseconds - m_releaseStart : 0;
        const Float32 along = rawX * m_releaseDirX + rawY * m_releaseDirY;
        const Float32 lastMagnitude = sqrtf( m_lastX * m_lastX + m_lastY * m_lastY );
        bool stillReleasing = false;
        if ( sinceRelease < (UInt64) m_releaseFreeze )
            stillReleasing = true;
        else
        if ( magnitude > m_innerDeadZone && along < 0.0f &&
             ( magnitude <= lastMagnitude || sinceRelease < 2 * (UInt64) m_releaseFreeze ) )
        {
            // the overshoot on the opposite side: suppressed while it falls back
            stillReleasing = true;
        }

        m_releasing = stillReleasing;
    }

    Float32 processedX = 0.0f;
    Float32 processedY = 0.0f;
    if ( !m_releasing )
        Shape( rawX, rawY, curveExponent, processedX, processedY );

    sample.SetRaw( rawX, rawY );
    sample.SetProcessed( processedX, processedY );
    sample.SetDeadZones( m_innerDeadZone, m_outerDeadZone );
    sample.SetReleasing( m_releasing );
    sample.SetTimestampInMicroseconds( timeInMicroseconds );

    m_lastX = rawX;
    m_lastY = rawY;
    m_lastTime = timeInMicroseconds;
    m_hasLast = true;
}

/*-------------------------------------------------------------------------*/

void
CStickResponse::Reset( void )
{GUCEF_TRACE;

    m_lastX = 0.0f;
    m_lastY = 0.0f;
    m_lastTime = 0;
    m_hasLast = false;
    m_releasing = false;
    m_releaseStart = 0;
    m_releaseDirX = 0.0f;
    m_releaseDirY = 0.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
