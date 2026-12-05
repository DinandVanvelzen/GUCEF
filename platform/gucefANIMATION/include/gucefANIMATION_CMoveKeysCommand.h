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

#ifndef GUCEF_ANIMATION_CMOVEKEYSCOMMAND_H
#define GUCEF_ANIMATION_CMOVEKEYSCOMMAND_H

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
 *  Moves the keys in a time range [ from, to ] by an offset, of every track or of one.
 *  Moved keys replace keys they land on. With ripple the keys after the range move along and the duration of the clip
 *  changes by the offset. Refused when a key would move before 0 or the range holds no key.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMoveKeysCommand : public CIAnimationEditCommand
{
    public:

    /** The keys of every track */
    CMoveKeysCommand( Float32 from, Float32 to, Float32 offset, bool ripple = false );

    /** The keys of one track */
    CMoveKeysCommand( const CORE::CString& target, TAnimationTrackChannel channel, Float32 from, Float32 to, Float32 offset, bool ripple = false, Int32 chainSample = -1 );

    virtual ~CMoveKeysCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void NoteChanges( CAnimationClipEditor& editor ) const;

    CORE::CString m_target;                 /**< empty for every track */
    TAnimationTrackChannel m_channel;
    Int32 m_chainSample;
    Float32 m_from;
    Float32 m_to;
    Float32 m_offset;
    bool m_ripple;
    bool m_done;
    CAnimationClipEditor::TTrackVector m_before;
    Float32 m_durationBefore;
    Float32 m_changeEnd;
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

#endif /* GUCEF_ANIMATION_CMOVEKEYSCOMMAND_H ? */
