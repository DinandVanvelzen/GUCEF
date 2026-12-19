/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefIMAGE_CSpriteAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteAnimation::CSpriteAnimation( void )
    : m_name()
    , m_durations()
    , m_totalDuration( 0 )
    , m_directions( 0 )
    , m_loops( false )
    , m_events()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteAnimation::CSpriteAnimation( const CSpriteAnimation& src )
    : m_name( src.m_name )
    , m_durations( src.m_durations )
    , m_totalDuration( src.m_totalDuration )
    , m_directions( src.m_directions )
    , m_loops( src.m_loops )
    , m_events( src.m_events )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteAnimation::~CSpriteAnimation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteAnimation&
CSpriteAnimation::operator=( const CSpriteAnimation& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_name = src.m_name;
        m_durations = src.m_durations;
        m_totalDuration = src.m_totalDuration;
        m_directions = src.m_directions;
        m_loops = src.m_loops;
        m_events = src.m_events;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteAnimation::Set( const CORE::CString& name, const TUInt32Vector& durationsInMs, UInt32 directions, bool loops, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( durationsInMs.empty() || durationsInMs.size() > (size_t) MAX_FRAMES || directions < 1 || directions > (UInt32) MAX_DIRECTIONS ||
         durationsInMs.size() * directions > (size_t) MAX_PICTURES )
    {
        reason = CORE::UInt32ToString( (UInt32) durationsInMs.size() ) + " frames in " + CORE::UInt32ToString( directions ) + " directions is not an animation: it has 1 to " +
                 CORE::UInt32ToString( MAX_FRAMES ) + " frames, 1 to " + CORE::UInt32ToString( MAX_DIRECTIONS ) + " directions and at most " + CORE::UInt32ToString( MAX_PICTURES ) + " pictures";
        return false;
    }
    UInt32 total = 0;
    for ( size_t i=0; i<durationsInMs.size(); ++i )
    {
        if ( durationsInMs[ i ] < 1 || durationsInMs[ i ] > (UInt32) MAX_FRAME_DURATION_MS )
        {
            reason = "frame " + CORE::UInt32ToString( (UInt32) i ) + " lasts " + CORE::UInt32ToString( durationsInMs[ i ] ) + " ms, not 1 to " + CORE::UInt32ToString( MAX_FRAME_DURATION_MS );
            return false;
        }
        total += durationsInMs[ i ];
    }
    m_name = name;
    m_durations = durationsInMs;
    m_totalDuration = total;
    m_directions = directions;
    m_loops = loops;
    m_events.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSpriteAnimation::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteAnimation::GetFrameCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_durations.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteAnimation::GetFrameDurationInMs( UInt32 frame ) const
{GUCEF_TRACE;

    return frame < (UInt32) m_durations.size() ? m_durations[ frame ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteAnimation::GetTotalDurationInMs( void ) const
{GUCEF_TRACE;

    return m_totalDuration;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteAnimation::GetDirectionCount( void ) const
{GUCEF_TRACE;

    return m_directions;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteAnimation::GetDirectionForAngle( Float32 degrees ) const
{GUCEF_TRACE;

    // the comparison is false for what is not a number as well
    if ( m_directions < 2 || !( degrees > -1.0e9f && degrees < 1.0e9f ) )
        return 0;
    Float64 turn = fmod( (Float64) degrees, 360.0 );
    if ( turn < 0.0 )
        turn += 360.0;
    return (UInt32) floor( turn * m_directions / 360.0 + 0.5 ) % m_directions;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteAnimation::IsLooping( void ) const
{GUCEF_TRACE;

    return m_loops;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteAnimation::IsSameCourse( const CSpriteAnimation& other ) const
{GUCEF_TRACE;

    return m_directions == other.m_directions && m_loops == other.m_loops && m_durations == other.m_durations && m_name == other.m_name;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteAnimation::AddEvent( const CORE::CString& name, UInt32 frame )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || frame >= (UInt32) m_durations.size() || m_events.size() >= (size_t) MAX_EVENTS )
        return false;
    SEvent added;
    added.name = name;
    added.frame = frame;
    TEventVector::iterator place = m_events.begin();
    while ( place != m_events.end() && (*place).frame <= frame )
        ++place;
    m_events.insert( place, added );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpriteAnimation::ClearEvents( void )
{GUCEF_TRACE;

    m_events.clear();
}

/*-------------------------------------------------------------------------*/

const CSpriteAnimation::TEventVector&
CSpriteAnimation::GetEvents( void ) const
{GUCEF_TRACE;

    return m_events;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
