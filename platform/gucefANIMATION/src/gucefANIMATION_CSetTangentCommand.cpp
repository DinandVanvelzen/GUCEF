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

#ifndef GUCEF_MATH_EASINGFUNCTIONS_H
#include "gucefMATH_EasingFunctions.h"
#define GUCEF_MATH_EASINGFUNCTIONS_H
#endif /* GUCEF_MATH_EASINGFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CSetTangentCommand.h"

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

CSetTangentCommand::CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, TAnimationTrackEncoding interpolation, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_mode( MODE_INTERPOLATION )
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_interpolation( interpolation )
    , m_time( 0.0f )
    , m_easing()
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        m_inTangent[ c ] = m_outTangent[ c ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSetTangentCommand::CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 time, const Float32* inTangent, const Float32* outTangent, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_mode( MODE_EXPLICIT )
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_interpolation( ANIMATIONTRACKENCODING_KEYED_CUBIC )
    , m_time( time )
    , m_easing()
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

    const UInt32 components = CAnimationClipEditor::GetComponentCount( channel );
    for ( UInt32 c=0; c<4; ++c )
    {
        m_inTangent[ c ] = c < components && GUCEF_NULL != inTangent ? inTangent[ c ] : 0.0f;
        m_outTangent[ c ] = c < components && GUCEF_NULL != outTangent ? outTangent[ c ] : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CSetTangentCommand::CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 time, const CORE::CString& easing, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_mode( MODE_EASE )
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_interpolation( ANIMATIONTRACKENCODING_KEYED_CUBIC )
    , m_time( time )
    , m_easing( easing )
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        m_inTangent[ c ] = m_outTangent[ c ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSetTangentCommand::~CSetTangentCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSetTangentCommand::SetAutomaticTangents( CAnimationClipEditor::STrack& track )
{GUCEF_TRACE;

    const UInt32 components = track.GetComponentCount();
    const size_t count = track.keys.size();
    for ( size_t k=0; k<count; ++k )
    {
        CAnimationClipEditor::SKey& key = track.keys[ k ];
        const size_t previous = k > 0 ? k - 1 : k;
        const size_t next = k + 1 < count ? k + 1 : k;
        const Float32 span = track.keys[ next ].time - track.keys[ previous ].time;
        for ( UInt32 c=0; c<4; ++c )
        {
            Float32 slope = 0.0f;
            if ( c < components && span > 0.0f )
                slope = ( track.keys[ next ].value[ c ] - track.keys[ previous ].value[ c ] ) / span;
            key.inTangent[ c ] = slope;
            key.outTangent[ c ] = slope;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSetTangentCommand::MakeCubic( CAnimationClipEditor::STrack& track )
{GUCEF_TRACE;

    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == track.interpolation )
        return;
    track.interpolation = ANIMATIONTRACKENCODING_KEYED_CUBIC;
    SetAutomaticTangents( track );
}

/*-------------------------------------------------------------------------*/

bool
CSetTangentCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    const Int32 index = editor.FindTrack( m_target, m_channel, m_chainSample );
    if ( index < 0 )
        return false;
    const CAnimationClipEditor::STrack& current = editor.GetTrack( static_cast< UInt32 >( index ) );
    if ( current.keys.empty() )
        return false;

    MATH::TEasingFunction easing = MATH::EASING_LINEAR;
    Int32 key = -1;
    switch ( m_mode )
    {
        case MODE_INTERPOLATION:
        {
            if ( ANIMATIONTRACKENCODING_KEYED_LINEAR != m_interpolation && ANIMATIONTRACKENCODING_KEYED_STEP != m_interpolation &&
                 ANIMATIONTRACKENCODING_KEYED_CUBIC != m_interpolation )
                return false;
            m_changeFrom = current.keys[ 0 ].time;
            m_changeTo = current.keys[ current.keys.size() - 1 ].time;
            break;
        }
        case MODE_EXPLICIT:
        {
            key = current.FindKey( m_time );
            if ( key < 0 )
                return false;
            m_changeFrom = key > 0 ? current.keys[ key - 1 ].time : current.keys[ key ].time;
            m_changeTo = (size_t) key + 1 < current.keys.size() ? current.keys[ key + 1 ].time : current.keys[ key ].time;
            break;
        }
        case MODE_EASE:
        {
            key = current.FindKey( m_time );
            if ( key < 0 || (size_t) key + 1 >= current.keys.size() || !EasingFromString( m_easing, easing ) )
                return false;
            m_changeFrom = current.keys[ key ].time;
            m_changeTo = current.keys[ key + 1 ].time;
            break;
        }
    }

    m_before = editor.GetTracks();
    CAnimationClipEditor::STrack& track = editor.EditTrack( static_cast< UInt32 >( index ) );
    const UInt32 components = track.GetComponentCount();
    switch ( m_mode )
    {
        case MODE_INTERPOLATION:
        {
            if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == m_interpolation )
                MakeCubic( track );
            else
                track.interpolation = m_interpolation;
            break;
        }
        case MODE_EXPLICIT:
        {
            MakeCubic( track );
            for ( UInt32 c=0; c<components; ++c )
            {
                track.keys[ key ].inTangent[ c ] = m_inTangent[ c ];
                track.keys[ key ].outTangent[ c ] = m_outTangent[ c ];
            }
            break;
        }
        case MODE_EASE:
        {
            MakeCubic( track );
            // the slopes of the easing function at the ends of its unit interval
            const Float32 h = 1.0e-3f;
            const Float32 startSlope = ( MATH::Ease( easing, h ) - MATH::Ease( easing, 0.0f ) ) / h;
            const Float32 endSlope = ( MATH::Ease( easing, 1.0f ) - MATH::Ease( easing, 1.0f - h ) ) / h;
            CAnimationClipEditor::SKey& first = track.keys[ key ];
            CAnimationClipEditor::SKey& second = track.keys[ key + 1 ];
            const Float32 span = second.time - first.time;
            for ( UInt32 c=0; c<components; ++c )
            {
                const Float32 slope = span > 0.0f ? ( second.value[ c ] - first.value[ c ] ) / span : 0.0f;
                first.outTangent[ c ] = startSlope * slope;
                second.inTangent[ c ] = endSlope * slope;
            }
            break;
        }
    }
    m_done = true;
    editor.NoteChange( m_target, m_changeFrom, m_changeTo );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSetTangentCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    editor.NoteChange( m_target, m_changeFrom, m_changeTo );
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSetTangentCommand::GetDescription( void ) const
{GUCEF_TRACE;

    switch ( m_mode )
    {
        case MODE_INTERPOLATION: return "Set the interpolation of " + m_target + " " + ToString( m_channel ) + " to " + ToString( m_interpolation );
        case MODE_EXPLICIT: return "Set the tangents of " + m_target + " " + ToString( m_channel ) + " at " + CORE::ToString( m_time );
        default: return "Ease " + m_target + " " + ToString( m_channel ) + " from " + CORE::ToString( m_time ) + " with " + m_easing;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
