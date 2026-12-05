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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H
#define GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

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
 *  The data of CAnimationClipEditor::ClipChangedEvent: the clip the editor published, the targets (bones, roles,
 *  curves) whose tracks changed and the time range of the change; players of the clip rebind on it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClipChangedEventData : public CORE::CICloneable
{
    public:

    CAnimationClipChangedEventData( void );

    CAnimationClipChangedEventData( const CAnimationClipChangedEventData& src );

    virtual ~CAnimationClipChangedEventData() GUCEF_VIRTUAL_OVERRIDE;

    CAnimationClipChangedEventData& operator=( const CAnimationClipChangedEventData& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Forgets the targets and the range */
    void Reset( void );

    /** Adds a changed target (once) and widens the range to [ from, to ]; an empty target only widens the range */
    void AddChange( const CORE::CString& target, Float32 from, Float32 to );

    /** Marks a change of the clip info, events, markers or root motion */
    void SetInfoChanged( void );

    void SetClip( const TAnimationClipPtr& clip );

    void SetUndo( bool undo );

    /** The clip after the change */
    const TAnimationClipPtr& GetClip( void ) const;

    /** The targets whose tracks changed, sorted */
    const CORE::CString::StringSet& GetTargets( void ) const;

    /** Whether the change has a time range (track keys, events, markers) */
    bool HasTimeRange( void ) const;

    Float32 GetFrom( void ) const;

    Float32 GetTo( void ) const;

    /** Whether the info, events, markers or root motion changed */
    bool IsInfoChanged( void ) const;

    /** Whether the change is the undo of a command */
    bool IsUndo( void ) const;

    private:

    TAnimationClipPtr m_clip;
    CORE::CString::StringSet m_targets;
    bool m_hasRange;
    Float32 m_from;
    Float32 m_to;
    bool m_infoChanged;
    bool m_undo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H ? */
