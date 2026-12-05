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

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#include "gucefANIMATION_CBoneMask.h"
#define GUCEF_ANIMATION_CBONEMASK_H
#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CPastePoseCommand.h"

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

CPastePoseCommand::CPastePoseCommand( const CPose& pose                    ,
                                      const CSkeletonDefinition& skeleton  ,
                                      Float32 time                         ,
                                      const CBoneMask* mask                ,
                                      bool translations                    ,
                                      bool scales                          )
    : CIAnimationEditCommand()
    , m_bones()
    , m_time( time )
    , m_translations( translations )
    , m_scales( scales )
    , m_valid( pose.GetBoneCount() == skeleton.GetBoneCount() &&
               ( GUCEF_NULL == mask || mask->GetBoneCount() == skeleton.GetBoneCount() ) )
    , m_done( false )
    , m_before()
{GUCEF_TRACE;

    if ( !m_valid )
        return;
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        if ( GUCEF_NULL != mask && !( mask->GetWeight( b ) > 0.0f ) )
            continue;
        SBoneKeys keys;
        keys.bone = skeleton.GetBone( b ).name;
        const MATH::TFloat32Quaternion& q = pose.GetRotation( b );
        keys.rotation[ 0 ] = q.x;
        keys.rotation[ 1 ] = q.y;
        keys.rotation[ 2 ] = q.z;
        keys.rotation[ 3 ] = q.w;
        const MATH::TFloat32Vector3D t = pose.GetTranslation( b );
        keys.translation[ 0 ] = t.x;
        keys.translation[ 1 ] = t.y;
        keys.translation[ 2 ] = t.z;
        const MATH::TFloat32Vector3D s = pose.GetScale( b );
        keys.scale[ 0 ] = s.x;
        keys.scale[ 1 ] = s.y;
        keys.scale[ 2 ] = s.z;
        m_bones.push_back( keys );
    }
}

/*-------------------------------------------------------------------------*/

CPastePoseCommand::~CPastePoseCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPastePoseCommand::NoteChanges( CAnimationClipEditor& editor ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_bones.size(); ++b )
        editor.NoteChange( m_bones[ b ].bone, m_time, m_time );
}

/*-------------------------------------------------------------------------*/

bool
CPastePoseCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_valid || m_bones.empty() || ANIMATIONCLIPSPACE_ROLE == editor.GetInfo().space )
        return false;
    m_before = editor.GetTracks();
    bool ok = true;
    for ( size_t b=0; b<m_bones.size() && ok; ++b )
    {
        const SBoneKeys& keys = m_bones[ b ];
        ok = editor.SetKey( keys.bone, ANIMATIONTRACKCHANNEL_ROTATION, -1, m_time, keys.rotation );
        if ( ok && m_translations )
            ok = editor.SetKey( keys.bone, ANIMATIONTRACKCHANNEL_TRANSLATION, -1, m_time, keys.translation );
        if ( ok && m_scales )
            ok = editor.SetKey( keys.bone, ANIMATIONTRACKCHANNEL_SCALE, -1, m_time, keys.scale );
    }
    if ( !ok )
    {
        editor.SetTracks( m_before );
        return false;
    }
    m_done = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPastePoseCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    NoteChanges( editor );
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPastePoseCommand::GetDescription( void ) const
{GUCEF_TRACE;

    return "Paste a pose of " + CORE::ToString( static_cast< UInt32 >( m_bones.size() ) ) + " bones at " + CORE::ToString( m_time );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
