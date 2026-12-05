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

#include "gucefANIMATION_CSetClipInfoCommand.h"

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

CSetClipInfoCommand::CSetClipInfoCommand( const CAnimationClipInfo& info )
    : CIAnimationEditCommand()
    , m_info( info )
    , m_rootMotion()
    , m_setRootMotion( false )
    , m_done( false )
    , m_infoBefore()
    , m_rootMotionBefore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSetClipInfoCommand::CSetClipInfoCommand( const CAnimationClipInfo& info, const CRootMotionTrack& rootMotion )
    : CIAnimationEditCommand()
    , m_info( info )
    , m_rootMotion( rootMotion )
    , m_setRootMotion( true )
    , m_done( false )
    , m_infoBefore()
    , m_rootMotionBefore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSetClipInfoCommand::~CSetClipInfoCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSetClipInfoCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !( m_info.duration >= 0.0f && m_info.duration <= 1.0e9f ) || !( m_info.frameRate >= 0.0f && m_info.frameRate <= 1.0e6f ) )
        return false;
    m_infoBefore = editor.GetInfo();
    m_rootMotionBefore = editor.GetRootMotion();

    CAnimationClipInfo info = m_info;
    info.space = m_infoBefore.space;
    info.profileId = m_infoBefore.profileId;
    info.skeletonId = m_infoBefore.skeletonId;
    info.skeletonHash = m_infoBefore.skeletonHash;
    editor.GetInfo() = info;
    if ( m_setRootMotion )
        editor.GetRootMotion() = m_rootMotion;
    m_done = true;
    editor.NoteInfoChange();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSetClipInfoCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.GetInfo() = m_infoBefore;
    editor.GetRootMotion() = m_rootMotionBefore;
    editor.NoteInfoChange();
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSetClipInfoCommand::GetDescription( void ) const
{GUCEF_TRACE;

    return "Set the clip info of " + m_info.name + ( m_setRootMotion ? " and its root motion" : "" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
