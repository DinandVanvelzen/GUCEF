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

#ifndef GUCEF_ANIMATION_CMIRRORPOSECOMMAND_H
#define GUCEF_ANIMATION_CMIRRORPOSECOMMAND_H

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

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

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

class CRigProfile;

/**
 *  Mirror pose: mirrors the keys of a time range [ from, to ] across the YZ plane of role
 *  space (+X is the character's left): a rotation (x, y, z, w) becomes (x, -y, -z, w), a translation (x, y, z) becomes
 *  (-x, y, z), tangents alike, scales and scalar curves stay; then the keys of the mirror-pair roles of the profile
 *  (LeftHand and RightHand) change places. Keys outside the range stay. When the range covers the whole clip the
 *  root motion is mirrored as well (x and yaw negated).
 *
 *  A role space clip mirrors directly: mirroring twice gives the clip back exactly. A skeleton space clip mirrors
 *  through the rig mapping of its skeleton: CRetargeter takes it to role space, it is mirrored there and baked back,
 *  and the baked keys in the range (at the frame rate of the clip) replace the keys of the clip in the range; that
 *  path is exact up to the sampling of the bake.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMirrorPoseCommand : public CIAnimationEditCommand
{
    public:

    /** For a role space clip; from == to mirrors the pose at one time */
    CMirrorPoseCommand( Float32 from, Float32 to );

    /** For a skeleton space clip of 'skeleton', through its rig mapping (the profile of its first binding) */
    CMirrorPoseCommand( Float32 from, Float32 to, const TSkeletonDefinitionPtr& skeleton, const TRigMappingPtr& mapping );

    virtual ~CMirrorPoseCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The mirror of a value of a channel ('in' and 'out' may be the same) */
    static void MirrorValue( TAnimationTrackChannel channel, const Float32* in, Float32* out );

    /**
     *  Mirrors the role space tracks of the editor in [ from, to ] with the mirror pairs of the profile.
     *
     *  @param changed  receives the targets whose keys changed, may be NULL
     */
    static void MirrorRoleTracks( CAnimationClipEditor& editor, const CRigProfile& profile, Float32 from, Float32 to, CORE::CString::StringSet* changed );

    private:

    bool DoSkeletonSpace( CAnimationClipEditor& editor );

    void MirrorRootMotion( CAnimationClipEditor& editor ) const;

    void NoteChanges( CAnimationClipEditor& editor ) const;

    Float32 m_from;
    Float32 m_to;
    TSkeletonDefinitionPtr m_skeleton;
    TRigMappingPtr m_mapping;
    bool m_done;
    CAnimationClipEditor::TTrackVector m_before;
    CRootMotionTrack m_rootMotionBefore;
    bool m_rootMotionMirrored;
    CORE::CString::StringSet m_changed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMIRRORPOSECOMMAND_H ? */
