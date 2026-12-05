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

#ifndef GUCEF_ANIMATION_CSETCLIPINFOCOMMAND_H
#define GUCEF_ANIMATION_CSETCLIPINFOCOMMAND_H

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
 *  Sets the info of the clip: name, duration, frame rate, loop, additive settings, tags,
 *  licence and source; the space, profile and skeleton of the clip stay, since the tracks depend on them. Optionally
 *  the root motion track (extraction settings and samples) as well.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSetClipInfoCommand : public CIAnimationEditCommand
{
    public:

    explicit CSetClipInfoCommand( const CAnimationClipInfo& info );

    CSetClipInfoCommand( const CAnimationClipInfo& info, const CRootMotionTrack& rootMotion );

    virtual ~CSetClipInfoCommand() GUCEF_VIRTUAL_OVERRIDE;

    /** Refused for a negative or non-finite duration or frame rate */
    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAnimationClipInfo m_info;
    CRootMotionTrack m_rootMotion;
    bool m_setRootMotion;
    bool m_done;
    CAnimationClipInfo m_infoBefore;
    CRootMotionTrack m_rootMotionBefore;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSETCLIPINFOCOMMAND_H ? */
