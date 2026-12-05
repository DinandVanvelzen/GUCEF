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

#ifndef GUCEF_ANIMATION_CPASTEPOSECOMMAND_H
#define GUCEF_ANIMATION_CPASTEPOSECOMMAND_H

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

class CBoneMask;
class CPose;
class CSkeletonDefinition;

/**
 *  Paste pose: keys at a time for every bone of a skeleton space clip, or for the bones
 *  a mask weighs above 0, from a CPose of the skeleton (copy pose is taking a CPose, from a player or the editor's
 *  clip). Rotations always; translations and scales as asked. The command keeps its own copy of the values.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CPastePoseCommand : public CIAnimationEditCommand
{
    public:

    /**
     *  @param mask         NULL for every bone; else the bones with a weight above 0
     *  @param translations also keys of the translation channel
     *  @param scales       also keys of the scale channel
     */
    CPastePoseCommand( const CPose& pose                    ,
                       const CSkeletonDefinition& skeleton  ,
                       Float32 time                         ,
                       const CBoneMask* mask = GUCEF_NULL   ,
                       bool translations = true             ,
                       bool scales = false                  );

    virtual ~CPastePoseCommand() GUCEF_VIRTUAL_OVERRIDE;

    /** Refused for a role space clip and a pose of another bone count than the skeleton */
    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SBoneKeys
    {
        CORE::CString bone;
        Float32 rotation[ 4 ];
        Float32 translation[ 3 ];
        Float32 scale[ 3 ];
    };
    typedef GUCEF::vector< SBoneKeys > TBoneKeysVector;

    void NoteChanges( CAnimationClipEditor& editor ) const;

    TBoneKeysVector m_bones;
    Float32 m_time;
    bool m_translations;
    bool m_scales;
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

#endif /* GUCEF_ANIMATION_CPASTEPOSECOMMAND_H ? */
