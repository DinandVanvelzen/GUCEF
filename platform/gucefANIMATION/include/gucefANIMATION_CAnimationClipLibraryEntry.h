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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H
#define GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#include "gucefANIMATION_CAnimationClipInfo.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPINFO_H ? */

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

/**
 *  A clip as CAnimationClipLibrary knows it: where it is and what it is, without its keys.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClipLibraryEntry
{
    public:

    CORE::CString path;                         /**< the VFS path of the .gucanim file */
    CORE::CString root;                         /**< the root of the library it was found under */
    CAnimationClipInfo info;                    /**< as the file has it */
    CORE::CString::StringVector tagPaths;       /**< the tags of 'info' in their normal form (CAnimationTagVocabulary::NormalizeTagPath()) */
    UInt32 fileFlags;                           /**< CGucAnimBinaryCodec::EFileFlag */
    UInt32 rootMotionFlags;                     /**< CRootMotionTrack::ROOTMOTIONFLAG_*, 0 without root motion */
    UInt64 fileSize;
    UInt64 modificationTimeMs;

    CAnimationClipLibraryEntry( void );

    bool HasRootMotion( void ) const;

    bool IsAdditive( void ) const;

    bool IsRoleSpace( void ) const;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable entry of a clip library */
typedef CORE::CTSharedPtr< const CAnimationClipLibraryEntry, MT::CMutex > TAnimationClipLibraryEntryPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H ? */
