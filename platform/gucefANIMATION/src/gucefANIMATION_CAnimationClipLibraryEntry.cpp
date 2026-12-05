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

#include "gucefANIMATION_CAnimationClipLibraryEntry.h"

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

CAnimationClipLibraryEntry::CAnimationClipLibraryEntry( void )
    : path()
    , root()
    , info()
    , tagPaths()
    , fileFlags( 0 )
    , rootMotionFlags( 0 )
    , fileSize( 0 )
    , modificationTimeMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibraryEntry::HasRootMotion( void ) const
{GUCEF_TRACE;

    return 0 != rootMotionFlags;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibraryEntry::IsAdditive( void ) const
{GUCEF_TRACE;

    return ANIMATIONADDITIVEKIND_NONE != info.additiveKind;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibraryEntry::IsRoleSpace( void ) const
{GUCEF_TRACE;

    return ANIMATIONCLIPSPACE_ROLE == info.space;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
