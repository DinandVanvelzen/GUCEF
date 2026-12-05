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

#ifndef GUCEF_ANIMATION_CSETTANGENTCOMMAND_H
#define GUCEF_ANIMATION_CSETTANGENTCOMMAND_H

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

/**
 *  Tangents of a track, in one of three forms:
 *  - the interpolation of the whole track: linear, step or cubic; a track that becomes cubic gets automatic tangents
 *    (central differences, one-sided at the ends);
 *  - explicit incoming and outgoing tangents (slopes per second) of the key at a time; the track becomes cubic;
 *  - an ease preset by easing function name ("EaseInQuad", "EaseOutCubic", "Linear", ...) for the segment that starts
 *    at the key at a time: its outgoing tangent and the incoming tangent of the next key get the slopes of the easing
 *    function at its ends times the slope of the segment; the track becomes cubic.
 *  Tangents of rotation tracks are slopes of the raw quaternion components, as in glTF cubic spline keys.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSetTangentCommand : public CIAnimationEditCommand
{
    public:

    /** The interpolation of the track: ANIMATIONTRACKENCODING_KEYED_LINEAR, _STEP or _CUBIC */
    CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, TAnimationTrackEncoding interpolation, Int32 chainSample = -1 );

    /** Explicit tangents of the key at 'time': component counts of the channel each */
    CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 time, const Float32* inTangent, const Float32* outTangent, Int32 chainSample = -1 );

    /** An ease preset for the segment that starts at the key at 'time' */
    CSetTangentCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 time, const CORE::CString& easing, Int32 chainSample = -1 );

    virtual ~CSetTangentCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Central difference tangents for every key of the track */
    static void SetAutomaticTangents( CAnimationClipEditor::STrack& track );

    private:

    enum EMode
    {
        MODE_INTERPOLATION = 0  ,
        MODE_EXPLICIT           ,
        MODE_EASE
    };

    /** The track made cubic, with automatic tangents when it was not cubic before */
    static void MakeCubic( CAnimationClipEditor::STrack& track );

    EMode m_mode;
    CORE::CString m_target;
    TAnimationTrackChannel m_channel;
    Int32 m_chainSample;
    TAnimationTrackEncoding m_interpolation;
    Float32 m_time;
    Float32 m_inTangent[ 4 ];
    Float32 m_outTangent[ 4 ];
    CORE::CString m_easing;
    bool m_done;
    CAnimationClipEditor::TTrackVector m_before;
    Float32 m_changeFrom;
    Float32 m_changeTo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSETTANGENTCOMMAND_H ? */
