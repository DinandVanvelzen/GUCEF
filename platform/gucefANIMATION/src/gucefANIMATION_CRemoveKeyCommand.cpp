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

#include "gucefANIMATION_CRemoveKeyCommand.h"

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

CRemoveKeyCommand::CRemoveKeyCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 from, Float32 to, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_done( false )
    , m_before()
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRemoveKeyCommand::CRemoveKeyCommand( Float32 from, Float32 to )
    : CIAnimationEditCommand()
    , m_target()
    , m_channel( ANIMATIONTRACKCHANNEL_ROTATION )
    , m_chainSample( -1 )
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_done( false )
    , m_before()
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRemoveKeyCommand::~CRemoveKeyCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRemoveKeyCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    m_before = editor.GetTracks();
    m_changed.clear();
    const Float32 tolerance = CAnimationClipEditor::KeyTimeTolerance;
    UInt32 t = 0;
    while ( t < editor.GetTrackCount() )
    {
        const CAnimationClipEditor::STrack& current = editor.GetTrack( t );
        const bool selected = m_target.IsNULLOrEmpty() ||
                              ( current.target == m_target && current.channel == m_channel && current.chainSample == m_chainSample );
        bool inRange = false;
        for ( size_t k=0; selected && k<current.keys.size() && !inRange; ++k )
            inRange = current.keys[ k ].time >= m_from - tolerance && current.keys[ k ].time <= m_to + tolerance;
        if ( !inRange )
        {
            ++t;
            continue;
        }
        m_changed.insert( current.target );
        CAnimationClipEditor::STrack& track = editor.EditTrack( t );
        size_t k = 0;
        while ( k < track.keys.size() )
        {
            if ( track.keys[ k ].time >= m_from - tolerance && track.keys[ k ].time <= m_to + tolerance )
                track.keys.erase( track.keys.begin() + k );
            else
                ++k;
        }
        if ( track.keys.empty() )
        {
            editor.RemoveTrack( t );
            continue;
        }
        ++t;
    }
    m_done = !m_changed.empty();
    if ( !m_done )
    {
        editor.SetTracks( m_before );
        return false;
    }
    CORE::CString::StringSet::const_iterator i = m_changed.begin();
    while ( i != m_changed.end() )
    {
        editor.NoteChange( (*i), m_from, m_to );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRemoveKeyCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    CORE::CString::StringSet::const_iterator i = m_changed.begin();
    while ( i != m_changed.end() )
    {
        editor.NoteChange( (*i), m_from, m_to );
        ++i;
    }
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRemoveKeyCommand::GetDescription( void ) const
{GUCEF_TRACE;

    const CORE::CString what = m_target.IsNULLOrEmpty() ? CORE::CString( "every track" ) : m_target + " " + ToString( m_channel );
    return "Remove keys of " + what + " from " + CORE::ToString( m_from ) + " to " + CORE::ToString( m_to );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
