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

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#define GUCEF_ANIMATION_CPOSEBLENDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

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

/*-------------------------------------------------------------------------*/

/**
 *  Stateless blending of local poses (built on PoseArrayFunctions). Rotations take the shorter arc, nlerp or slerp
 *  per TRotationBlendMode; translations and scales are interpolated linearly. The flags of the output are the union of
 *  the flags of the sources that contribute.
 *
 *  All poses (and masks) must have the same bone count: otherwise false is returned, nothing is written and debug
 *  builds assert. 'out' may be one of the inputs except for BlendN. Every function is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CPoseBlender
{
    public:

    /** out = a at t = 0 (exactly), b at t = 1 */
    static bool Blend( const CPose& a                    ,
                       const CPose& b                    ,
                       Float32 t                         ,
                       CPose& out                        ,
                       TRotationBlendMode rotationMode   = ROTATIONBLENDMODE_NLERP ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The weighted average of 'count' poses: rotations accumulated with their signs aligned to the first source and
     *  normalised once, translations and scales divided by the sum of the weights. Sources with a weight of 0 are
     *  skipped; negative weights count as 0. False when no weight is positive. 'out' must not be a source.
     */
    static bool BlendN( const CPose* const* poses ,
                        const Float32* weights    ,
                        UInt32 count              ,
                        CPose& out                ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  out = base with 'additive' applied at 'weight': rotation Slerp( identity, delta, weight ) * base, translation
     *  base + weight * delta, scale base * lerp( 1, delta, weight ). Exactly base at weight 0, exact at weight 1.
     */
    static bool ApplyAdditive( const CPose& base     ,
                               const CPose& additive ,
                               Float32 weight        ,
                               CPose& out            ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Blend with the per-bone factor t * mask[ i ]: bones with a mask weight of 0 are a, exactly */
    static bool BlendMasked( const CPose& a                    ,
                             const CPose& b                    ,
                             const CBoneMask& mask             ,
                             Float32 t                         ,
                             CPose& out                        ,
                             TRotationBlendMode rotationMode   = ROTATIONBLENDMODE_NLERP ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** ApplyAdditive with the per-bone weight weight * mask[ i ] */
    static bool ApplyAdditiveMasked( const CPose& base     ,
                                     const CPose& additive ,
                                     const CBoneMask& mask ,
                                     Float32 weight        ,
                                     CPose& out            ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The additive pose that ApplyAdditive at weight 1 turns 'reference' into 'pose' with; flags are those of 'pose' */
    static bool MakeAdditive( const CPose& pose      ,
                              const CPose& reference ,
                              CPose& out             ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CPoseBlender( void );                               /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */
