/*
 *  AssetConverterLib: splits the root motion of a converted clip off its root role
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

#ifndef ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H
#define ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace ANIMATION {
    class CAnimationClip;
    class CSkeletonDefinition;
    class CRigMapping;
    class CRigProfile;
    class CRetargetBinding;
    class CRootMotionTrack;
}

namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Root motion extraction at import: per sample of a role space clip the planar
 *  translation (XZ), the vertical translation (Y) and the yaw of the motion source are split from the root role of the
 *  profile (its height role when the root role has no track) into the root motion track of the clip, in heights of the
 *  source as the translations of the role. The motion source is the root motion bone of the mapping when that moves,
 *  else the root role itself. The root role keeps the rest: pitch, roll and the place it has in the first frame, so
 *  that the root motion applied to what remains gives the source again.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetRootMotionExtractor
{
    public:

    enum EMode
    {
        MODE_OFF = 0    ,       /**< stays on the root role */
        MODE_ON         ,       /**< split off */
        MODE_AUTO               /**< split off when the clip ends further from its start than the threshold */
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        EMode planar;                   /**< "xz", default auto */
        EMode vertical;                 /**< "y", default off: jumps and crouches stay on the root role */
        EMode yaw;                      /**< "yaw", default auto */
        Float32 planarThreshold;        /**< "xzThreshold": heights, default 0.1 */
        Float32 verticalThreshold;      /**< "yThreshold": heights, default 0.1 */
        Float32 yawThreshold;           /**< "yawThreshold": degrees, default 10 */
        bool lockFirstFrame;            /**< "lockFirstFrame": the root role keeps its place of the first frame (default), else that of the reference pose */

        SSettings( void );
    };

    /** Reads the members named above; the modes are "off", "on", "auto" or a boolean. Members that are absent keep their value */
    static void ReadSettings( const CORE::CDataNode& node, SSettings& settings );

    /**
     *  Splits the root motion off a role space clip that CRetargeter::ToRoleSpace() made of 'skeletonClip', sampled at
     *  the frame rate of 'roleClip'.
     *
     *  @param binding  the retarget binding of the profile on the skeleton the clip came from
     *  @return true when something was split off; 'roleClip' is unchanged otherwise
     */
    static bool Extract( const ANIMATION::CAnimationClip& skeletonClip      ,
                         const ANIMATION::CSkeletonDefinition& skeleton     ,
                         const ANIMATION::CRigMapping& mapping              ,
                         const ANIMATION::CRigProfile& profile              ,
                         const ANIMATION::CRetargetBinding& binding         ,
                         const SSettings& settings                          ,
                         ANIMATION::CAnimationClip& roleClip                );

    /**
     *  Splits the root motion off a role space clip that did not come from a skeleton, such as a decoded muscle space
     *  clip: the motion source is the root role itself.
     *
     *  @param rootPlace    the place of the root role in the reference pose, in the profile frame and heights of the
     *                      source; the translations of the role are offsets from it in the same units
     *  @return true when something was split off; 'roleClip' is unchanged otherwise
     */
    static bool ExtractFromRoleClip( const ANIMATION::CRigProfile& profile      ,
                                     const MATH::TFloat32Vector3D& rootPlace    ,
                                     const SSettings& settings                  ,
                                     ANIMATION::CAnimationClip& roleClip        );

    /**
     *  For the clips of further profiles of a composite mapping: turns the rotations of the roles without an animated
     *  parent role back by the yaw that was split off the clip of the first profile, so that the yaw is not applied
     *  twice when both play together.
     */
    static bool RemoveYaw( const ANIMATION::CRootMotionTrack& motion    ,
                           const ANIMATION::CRigProfile& profile        ,
                           ANIMATION::CAnimationClip& roleClip          );

    /** What was split off: "none", "xz", "xz+yaw", "full", or the parts joined by '+' */
    static CORE::CString Describe( const ANIMATION::CRootMotionTrack& motion );

    private:

    CAssetRootMotionExtractor( void );
    ~CAssetRootMotionExtractor();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H ? */
