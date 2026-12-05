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

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#define GUCEF_ANIMATION_CBONEMASK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

class CSkeletonDefinition;

/*-------------------------------------------------------------------------*/

/**
 *  A weight in [0, 1] per bone of one skeleton, used by the masked blends of CPoseBlender (the per-bone weight
 *  multiplies the blend or additive weight). A mask is built when it is bound to a skeleton, from the names or roles
 *  of a mask definition; the building functions allocate only in Reset(), reading the weights is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBoneMask
{
    public:

    CBoneMask( void );

    /** As Reset( boneCount, weight ) */
    CBoneMask( UInt32 boneCount, Float32 weight );

    /** Sizes the mask and gives every bone 'weight' (clamped to [0, 1]) */
    void Reset( UInt32 boneCount, Float32 weight );

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 0 for a bone out of range */
    Float32 GetWeight( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'weight' is clamped to [0, 1]; false for a bone out of range */
    bool SetWeight( UInt32 bone, Float32 weight );

    /**
     *  Gives 'bone' and all its descendants in 'skeleton' the weight 'weight'. With 'falloffBones' > 0 the weight fades
     *  in along the chain: a bone d levels below 'bone' gets weight * min( 1, ( d + 1 ) / ( falloffBones + 1 ) ).
     *  False when the bone is out of range or the skeleton has another bone count than the mask.
     */
    bool SetSubtreeWeight( const CSkeletonDefinition& skeleton, UInt32 bone, Float32 weight, UInt32 falloffBones );

    /** Every weight w becomes 1 - w (the lower body of an upper-body mask) */
    void Invert( void );

    /** The weights, GetBoneCount() of them; NULL for an empty mask */
    const Float32* GetWeights( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TFloat32Vector m_weights;
    TUInt32Vector m_depth;      /**< scratch of SetSubtreeWeight(), kept so repeated calls do not allocate */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */
