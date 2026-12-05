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

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CSetKeyCommand.h"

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

CSetKeyCommand::CSetKeyCommand( const CORE::CString& target, const MATH::TFloat32Quaternion& rotation, Float32 time, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_target( target )
    , m_channel( ANIMATIONTRACKCHANNEL_ROTATION )
    , m_chainSample( chainSample )
    , m_time( time )
    , m_valid( true )
    , m_done( false )
    , m_before()
{GUCEF_TRACE;

    m_value[ 0 ] = rotation.x;
    m_value[ 1 ] = rotation.y;
    m_value[ 2 ] = rotation.z;
    m_value[ 3 ] = rotation.w;
}

/*-------------------------------------------------------------------------*/

CSetKeyCommand::CSetKeyCommand( const CORE::CString& target, TAnimationTrackChannel channel, const MATH::TFloat32Vector3D& value, Float32 time, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_time( time )
    , m_valid( ANIMATIONTRACKCHANNEL_TRANSLATION == channel || ANIMATIONTRACKCHANNEL_SCALE == channel )
    , m_done( false )
    , m_before()
{GUCEF_TRACE;

    m_value[ 0 ] = value.x;
    m_value[ 1 ] = value.y;
    m_value[ 2 ] = value.z;
    m_value[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSetKeyCommand::CSetKeyCommand( const CORE::CString& curve, Float32 value, Float32 time )
    : CIAnimationEditCommand()
    , m_target( curve )
    , m_channel( ANIMATIONTRACKCHANNEL_SCALAR )
    , m_chainSample( -1 )
    , m_time( time )
    , m_valid( true )
    , m_done( false )
    , m_before()
{GUCEF_TRACE;

    m_value[ 0 ] = value;
    m_value[ 1 ] = m_value[ 2 ] = m_value[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSetKeyCommand::CSetKeyCommand( const CORE::CString& target, TAnimationTrackChannel channel, const CPose& pose, UInt32 bone, Float32 time, Int32 chainSample )
    : CIAnimationEditCommand()
    , m_target( target )
    , m_channel( channel )
    , m_chainSample( chainSample )
    , m_time( time )
    , m_valid( bone < pose.GetBoneCount() && ANIMATIONTRACKCHANNEL_SCALAR != channel )
    , m_done( false )
    , m_before()
{GUCEF_TRACE;

    m_value[ 0 ] = m_value[ 1 ] = m_value[ 2 ] = m_value[ 3 ] = 0.0f;
    if ( !m_valid )
        return;
    if ( ANIMATIONTRACKCHANNEL_ROTATION == channel )
    {
        const MATH::TFloat32Quaternion& q = pose.GetRotation( bone );
        m_value[ 0 ] = q.x;
        m_value[ 1 ] = q.y;
        m_value[ 2 ] = q.z;
        m_value[ 3 ] = q.w;
        return;
    }
    const MATH::TFloat32Vector3D v = ANIMATIONTRACKCHANNEL_TRANSLATION == channel ? pose.GetTranslation( bone ) : pose.GetScale( bone );
    m_value[ 0 ] = v.x;
    m_value[ 1 ] = v.y;
    m_value[ 2 ] = v.z;
}

/*-------------------------------------------------------------------------*/

CSetKeyCommand::~CSetKeyCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSetKeyCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_valid )
        return false;
    m_before = editor.GetTracks();
    m_done = editor.SetKey( m_target, m_channel, m_chainSample, m_time, m_value );
    if ( !m_done )
        editor.SetTracks( m_before );
    return m_done;
}

/*-------------------------------------------------------------------------*/

bool
CSetKeyCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    editor.NoteChange( m_target, m_time, m_time );
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSetKeyCommand::GetDescription( void ) const
{GUCEF_TRACE;

    return "Set key of " + m_target + " " + ToString( m_channel ) + " at " + CORE::ToString( m_time );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
