/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#include "animpluginOGRE_ogreV1.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREV1_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns an Ogre 1.x animation of a skeleton (OgreV1Names::TOgreV1Animation) into a skeleton-bound clip (bones by name).
 *
 *  Ogre stores the keys of a skeleton animation as offsets from the binding pose and applies them as
 *  pos = bind.pos + key.translate, rot = bind.rot * key.rotation, scale = bind.scale * key.scale; the clip holds the
 *  absolute locals that gives. The bind is the initial state of the bones of the skeleton the animation belongs to.
 *
 *  A track of an animation with linear interpolation whose keys start at 0 and end at the length of the animation
 *  converts key for key: every operation above maps the interpolation of the offsets onto the same interpolation of
 *  the absolute values (left multiplication by the bind rotation keeps nlerp, slerp and the shorter arc), so the clip
 *  samples exactly as Ogre does. Other tracks are baked: spline interpolation (Ogre's Catmull-Rom and squad have no key
 *  form in gucefANIMATION), keys that do not span the animation (what plays outside them is taken from Ogre: 14 holds the
 *  first and the last key, Ogre 1.x before it interpolates from the last key back to the first) and tracks
 *  that turn the long way round. Baking samples Ogre's own interpolation at a uniform rate, exact at the samples.
 *
 *  Channels whose offsets are the identity at every key are left out: the binding of a skeleton-bound clip fills
 *  untracked bones with the bind pose, which is the same value. Ogre's rotation interpolation (linear: nlerp,
 *  spherical: slerp) is reported as the rotation blend mode a player of the clip should use.
 */
class GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP COgreClipImporter
{
    public:

    /** The default rate in frames per second at which tracks that do not convert key for key are baked */
    static const Float32 DefaultBakeRate;

    struct GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP SImportInfo
    {
        ANIMATION::TRotationBlendMode rotationBlendMode;    /**< the interpolation of the rotations Ogre uses for the animation */
        UInt32 convertedTracks;                             /**< node tracks converted key for key */
        UInt32 bakedTracks;                                 /**< node tracks baked */
        UInt32 skippedTracks;                               /**< node tracks without a bone or without keys */

        SImportInfo( void );
    };

    /**
     *  Fills 'out' with the animation of the skeleton; 'definition', when given, names the skeleton in the info of the
     *  clip (id and content hash). False, 'out' cleared and 'error' saying why, when no track gives a valid track.
     *  'bakeRate' 0 means DefaultBakeRate
     */
    static bool Import( const OgreV1Names::TOgreV1Animation& animation                  ,
                        const OgreV1Names::TOgreV1Skeleton& skeleton                    ,
                        ANIMATION::CAnimationClip& out                                  ,
                        const ANIMATION::CSkeletonDefinition* definition = GUCEF_NULL   ,
                        SImportInfo* info = GUCEF_NULL                                  ,
                        Float32 bakeRate = 0.0f                                         ,
                        CORE::CString* error = GUCEF_NULL                               );

    private:

    COgreClipImporter( void );      /**< not implemented: the class has static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */
