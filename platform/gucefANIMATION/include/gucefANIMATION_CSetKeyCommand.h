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

#ifndef GUCEF_ANIMATION_CSETKEYCOMMAND_H
#define GUCEF_ANIMATION_CSETKEYCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#include "gucefANIMATION_CIAnimationEditCommand.h"
#define GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#endif /* GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#include "gucefANIMATION_CAnimationClipEditor.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPose;

/**
 *  Sets or inserts a key of a bone, role or curve channel at a time, from a value or
 *  from the current pose; a target without a track of the channel gets a linear keyed track.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSetKeyCommand : public CIAnimationEditCommand
{
    public:

    /** A rotation key */
    CSetKeyCommand( const CORE::CString& target, const MATH::TFloat32Quaternion& rotation, Float32 time, Int32 chainSample = -1 );

    /** A translation or scale key ('channel') */
    CSetKeyCommand( const CORE::CString& target, TAnimationTrackChannel channel, const MATH::TFloat32Vector3D& value, Float32 time, Int32 chainSample = -1 );

    /** A key of a scalar curve */
    CSetKeyCommand( const CORE::CString& curve, Float32 value, Float32 time );

    /** A key of 'channel' (rotation, translation or scale) with the value of bone 'bone' of the pose */
    CSetKeyCommand( const CORE::CString& target, TAnimationTrackChannel channel, const CPose& pose, UInt32 bone, Float32 time, Int32 chainSample = -1 );

    virtual ~CSetKeyCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_target;
    TAnimationTrackChannel m_channel;
    Int32 m_chainSample;
    Float32 m_time;
    Float32 m_value[ 4 ];
    bool m_valid;
    bool m_done;
    CAnimationClipEditor::TTrackVector m_before;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSETKEYCOMMAND_H ? */
