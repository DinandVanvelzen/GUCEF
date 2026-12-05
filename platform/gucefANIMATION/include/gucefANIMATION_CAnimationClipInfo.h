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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#define GUCEF_ANIMATION_CANIMATIONCLIPINFO_H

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

/**
 *  What a clip is, without its keys: enough to list and choose clips.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClipInfo
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;

    CORE::CString name;
    Float32 duration;                           /**< seconds */
    Float32 frameRate;                          /**< frames per second of the source, 0 when unknown */
    bool loop;                                  /**< whether the clip is meant to loop */
    TAnimationAdditiveKind additiveKind;
    Float32 additiveReferenceTime;              /**< the reference time of ANIMATIONADDITIVEKIND_REFERENCE_FRAME */
    CORE::CString additiveReferenceClip;        /**< the reference of ANIMATIONADDITIVEKIND_REFERENCE_CLIP */
    TAnimationClipSpace space;
    CORE::CString profileId;                    /**< the rig profile of a role space clip */
    CORE::CString skeletonId;                   /**< the skeleton a skeleton space clip was authored for */
    UInt64 skeletonHash;                        /**< CSkeletonDefinition::GetContentHash() of it, 0 when unknown */
    TStringVector tags;                         /**< tag paths such as "humanoid/locomotion/run" */
    CORE::CString licence;                      /**< licence id */
    CORE::CString source;                       /**< where the clip came from */

    CAnimationClipInfo( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIPINFO_H ? */
