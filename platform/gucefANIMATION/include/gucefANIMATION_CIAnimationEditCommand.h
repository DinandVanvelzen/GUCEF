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

#ifndef GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#define GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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

class CAnimationClipEditor;

/**
 *  One change of a clip in a CAnimationClipEditor. Commands are executed through the
 *  editor (CAnimationClipEditor::Execute() and Undo()), which publishes the new clip and notifies the change after
 *  each; the caller's command stack keeps the commands for undo and redo. Do() keeps what Undo() needs to restore
 *  the exact previous state, so a command can be done, undone and done again (redo) any number of times, as long as
 *  the commands after it on the stack were undone first.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIAnimationEditCommand
{
    public:

    CIAnimationEditCommand( void );

    virtual ~CIAnimationEditCommand();

    /** Applies the change; false, changing nothing, when it does not apply to the clip of the editor */
    virtual bool Do( CAnimationClipEditor& editor ) = 0;

    /** Restores the state before the last Do(); false when Do() did not succeed */
    virtual bool Undo( CAnimationClipEditor& editor ) = 0;

    /** For menus and the history of the command stack */
    virtual CORE::CString GetDescription( void ) const = 0;

    private:

    CIAnimationEditCommand( const CIAnimationEditCommand& src );            /**< not implemented */
    CIAnimationEditCommand& operator=( const CIAnimationEditCommand& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H ? */
