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

#include "gucefIMAGE_CSpritePlayer.h"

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

CSpritePlayer::CSpritePlayer( void )
    : m_animation( GUCEF_NULL )
    , m_mode( MODE_ONCE )
    , m_index( 0 )
    , m_timeInFrame( 0 )
    , m_direction( 0 )
    , m_atStart( true )
    , m_finished( false )
    , m_passed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpritePlayer::~CSpritePlayer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpritePlayer::SetAnimation( const CSpriteAnimation* animation )
{GUCEF_TRACE;

    m_animation = GUCEF_NULL != animation && animation->GetFrameCount() > 0 ? animation : GUCEF_NULL;
    if ( GUCEF_NULL == m_animation || m_direction >= m_animation->GetDirectionCount() )
        m_direction = 0;
    m_mode = GUCEF_NULL != m_animation && m_animation->IsLooping() ? MODE_LOOP : MODE_ONCE;
    Restart();
}

/*-------------------------------------------------------------------------*/

const CSpriteAnimation*
CSpritePlayer::GetAnimation( void ) const
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

void
CSpritePlayer::SetMode( EMode mode )
{GUCEF_TRACE;

    if ( mode == m_mode )
        return;
    m_index = GetFrame();
    m_mode = mode;
    m_finished = false;
}

/*-------------------------------------------------------------------------*/

CSpritePlayer::EMode
CSpritePlayer::GetMode( void ) const
{GUCEF_TRACE;

    return m_mode;
}

/*-------------------------------------------------------------------------*/

void
CSpritePlayer::Restart( void )
{GUCEF_TRACE;

    m_index = 0;
    m_timeInFrame = 0;
    m_atStart = true;
    m_finished = false;
    m_passed.clear();
    if ( GUCEF_NULL != m_animation )
        m_passed.reserve( m_animation->GetEvents().size() );
}

/*-------------------------------------------------------------------------*/

bool
CSpritePlayer::SetFrame( UInt32 frame )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_animation || frame >= m_animation->GetFrameCount() )
        return false;
    m_index = frame;
    m_timeInFrame = 0;
    m_atStart = false;
    m_finished = false;
    m_passed.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpritePlayer::SetDirection( UInt32 direction )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_animation || direction >= m_animation->GetDirectionCount() )
        return false;
    m_direction = direction;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpritePlayer::SetAngle( Float32 degrees )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_animation )
        m_direction = m_animation->GetDirectionForAngle( degrees );
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetRoundLength( void ) const
{GUCEF_TRACE;

    const UInt32 frames = m_animation->GetFrameCount();
    return MODE_PINGPONG == m_mode && frames > 1 ? 2 * frames - 2 : frames;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetFrameOfRound( UInt32 index ) const
{GUCEF_TRACE;

    const UInt32 frames = m_animation->GetFrameCount();
    return index < frames ? index : 2 * frames - 2 - index;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetRoundDurationInMs( void ) const
{GUCEF_TRACE;

    const UInt32 frames = m_animation->GetFrameCount();
    const UInt32 total = m_animation->GetTotalDurationInMs();
    if ( MODE_PINGPONG != m_mode || frames < 2 )
        return total;
    return 2 * total - m_animation->GetFrameDurationInMs( 0 ) - m_animation->GetFrameDurationInMs( frames - 1 );
}

/*-------------------------------------------------------------------------*/

void
CSpritePlayer::PassEventsOf( UInt32 frame )
{GUCEF_TRACE;

    const CSpriteAnimation::TEventVector& events = m_animation->GetEvents();
    for ( size_t i=0; i<events.size() && events[ i ].frame <= frame; ++i )
    {
        if ( events[ i ].frame != frame )
            continue;
        bool passed = false;
        for ( size_t p=0; p<m_passed.size() && !passed; ++p )
            passed = m_passed[ p ] == (UInt32) i;
        if ( !passed )
            m_passed.push_back( (UInt32) i );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpritePlayer::Step( UInt32 deltaInMs )
{GUCEF_TRACE;

    m_passed.clear();
    if ( GUCEF_NULL == m_animation )
        return false;
    const UInt32 before = GetFrame();
    if ( m_atStart )
    {
        m_atStart = false;
        PassEventsOf( before );
    }
    if ( m_finished )
        return false;

    // of many rounds one is walked, which passes all events, and then what is left of the time
    UInt32 left = deltaInMs;
    const UInt32 round = GetRoundDurationInMs();
    if ( MODE_ONCE != m_mode && left >= round )
        left = round + left % round;

    const UInt32 length = GetRoundLength();
    for ( ;; )
    {
        const UInt32 remaining = m_animation->GetFrameDurationInMs( GetFrameOfRound( m_index ) ) - m_timeInFrame;
        if ( left < remaining )
        {
            m_timeInFrame += left;
            break;
        }
        left -= remaining;
        if ( MODE_ONCE == m_mode && m_index + 1 >= length )
        {
            m_timeInFrame += remaining;
            m_finished = true;
            break;
        }
        m_timeInFrame = 0;
        m_index = ( m_index + 1 ) % length;
        PassEventsOf( GetFrameOfRound( m_index ) );
    }
    return before != GetFrame();
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetFrame( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_animation ? GetFrameOfRound( m_index ) : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

bool
CSpritePlayer::IsFinished( void ) const
{GUCEF_TRACE;

    return m_finished;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpritePlayer::GetPassedEventCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_passed.size();
}

/*-------------------------------------------------------------------------*/

const CSpriteAnimation::SEvent*
CSpritePlayer::GetPassedEvent( UInt32 index ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_animation || index >= (UInt32) m_passed.size() || m_passed[ index ] >= (UInt32) m_animation->GetEvents().size() )
        return GUCEF_NULL;
    return &m_animation->GetEvents()[ m_passed[ index ] ];
}

/*-------------------------------------------------------------------------*/

const CSpriteSheet::SFrame*
CSpritePlayer::GetPicture( const CSpriteSheet& sheet ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_animation ? sheet.GetFrame( m_direction, GetFrame() ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
