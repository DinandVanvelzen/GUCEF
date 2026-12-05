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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CMoveKeysCommand.h"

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

CMoveKeysCommand::CMoveKeysCommand( Float32 from, Float32 to, Float32 offset, bool ripple )
    : CIAnimationEditCommand()
    , m_target()
    , m_channel( ANIMATIONTRACKCHANNEL_ROTATION )
    , m_chainSample( -1 )
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_offset( offset )
    , m_ripple( ripple )
    , m_done( false )
    , m_before()
    , m_durationBefore( 0.0f )
    , m_changeEnd( 0.0f )
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMoveKeysCommand::CMoveKeysCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 from, Float32 to, Float32 offset, bool ripple, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_offset( offset )
    , m_ripple( ripple )
    , m_done( false )
    , m_before()
    , m_durationBefore( 0.0f )
    , m_changeEnd( 0.0f )
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMoveKeysCommand::~CMoveKeysCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMoveKeysCommand::NoteChanges( CAnimationClipEditor& editor ) const
{GUCEF_TRACE;

    const Float32 from = m_offset < 0.0f ? m_from + m_offset : m_from;
    CORE::CString::StringSet::const_iterator i = m_changed.begin();
    while ( i != m_changed.end() )
    {
        editor.NoteChange( (*i), from, m_changeEnd );
        ++i;
    }
    if ( m_ripple )
        editor.NoteInfoChange();
}

/*-------------------------------------------------------------------------*/

bool
CMoveKeysCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    const Float32 tolerance = CAnimationClipEditor::KeyTimeTolerance;
    if ( !( m_offset - m_offset == 0.0f ) || m_from + m_offset < -tolerance )
        return false;

    m_before = editor.GetTracks();
    m_durationBefore = editor.GetInfo().duration;
    m_changed.clear();
    m_changeEnd = m_offset > 0.0f ? m_to + m_offset : m_to;
    for ( UInt32 t=0; t<editor.GetTrackCount(); ++t )
    {
        const CAnimationClipEditor::STrack& current = editor.GetTrack( t );
        if ( !m_target.IsNULLOrEmpty() &&
             !( current.target == m_target && current.channel == m_channel && current.chainSample == m_chainSample ) )
            continue;

        CAnimationClipEditor::TKeyVector moved;
        CAnimationClipEditor::TKeyVector kept;
        for ( size_t k=0; k<current.keys.size(); ++k )
        {
            const CAnimationClipEditor::SKey& key = current.keys[ k ];
            const bool inRange = key.time >= m_from - tolerance && key.time <= m_to + tolerance;
            const bool after = key.time > m_to + tolerance;
            if ( inRange || ( m_ripple && after ) )
            {
                CAnimationClipEditor::SKey shifted = key;
                shifted.time = key.time + m_offset;
                if ( shifted.time < 0.0f )
                    shifted.time = 0.0f;
                if ( shifted.time > m_changeEnd )
                    m_changeEnd = shifted.time;
                moved.push_back( shifted );
            }
            else
            {
                kept.push_back( key );
            }
        }
        if ( moved.empty() )
            continue;

        m_changed.insert( current.target );
        CAnimationClipEditor::STrack& track = editor.EditTrack( t );
        track.keys = kept;
        // moved keys replace the keys they land on
        for ( size_t k=0; k<moved.size(); ++k )
            track.SetKey( moved[ k ] );
    }
    if ( m_changed.empty() )
    {
        editor.SetTracks( m_before );
        return false;
    }
    if ( m_ripple )
    {
        Float32 duration = m_durationBefore + m_offset;
        editor.GetInfo().duration = duration > 0.0f ? duration : 0.0f;
    }
    m_done = true;
    NoteChanges( editor );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMoveKeysCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    editor.GetInfo().duration = m_durationBefore;
    NoteChanges( editor );
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMoveKeysCommand::GetDescription( void ) const
{GUCEF_TRACE;

    const CORE::CString what = m_target.IsNULLOrEmpty() ? CORE::CString( "every track" ) : m_target + " " + ToString( m_channel );
    return "Move keys of " + what + " from " + CORE::ToString( m_from ) + " to " + CORE::ToString( m_to ) + " by " + CORE::ToString( m_offset ) +
           ( m_ripple ? " with ripple" : "" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
