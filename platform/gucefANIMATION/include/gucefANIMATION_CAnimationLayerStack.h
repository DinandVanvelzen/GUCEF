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

#ifndef GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H
#define GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H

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
 *  A base pose with layers on top, applied in order. Each layer has a mode, a weight in
 *  [0, 1] and an optional bone mask:
 *  - ANIMATIONLAYERMODE_OVERRIDE blends the pose so far towards the layer pose by the weight, per bone times the mask;
 *  - ANIMATIONLAYERMODE_ADDITIVE applies the layer pose, a delta pose (CPoseBlender::MakeAdditive), with the weight,
 *    per bone times the mask.
 *  "Shoot while running" is the locomotion pose as base, an override layer with an upper-body mask and an additive aim
 *  offset. The masks are not owned: they must outlive their use and fit the skeleton of the poses.
 *  SetLayerCount() allocates; everything else is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationLayerStack
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SLayer
    {
        TAnimationLayerMode mode;
        Float32 weight;             /**< in [0, 1] */
        const CBoneMask* mask;      /**< NULL for every bone at full weight */

        SLayer( void );
    };

    CAnimationLayerStack( void );

    /** Sizes the stack; new layers are override layers of weight 1 without a mask. Allocates */
    void SetLayerCount( UInt32 count );

    UInt32 GetLayerCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False for an index out of range; the weight is clamped to [0, 1] */
    bool SetLayer( UInt32 index, TAnimationLayerMode mode, Float32 weight, const CBoneMask* mask = GUCEF_NULL ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False for an index out of range; the weight is clamped to [0, 1] */
    bool SetLayerWeight( UInt32 index, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetLayerCount() */
    const SLayer& GetLayer( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    TRotationBlendMode GetRotationBlendMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Applies one layer to the pose so far. A layer of weight 0 changes nothing.
     *
     *  @return false, changing nothing, for an index out of range or poses and mask of different bone counts
     */
    bool ApplyLayer( UInt32 index, const CPose& layerPose, CPose& inOut ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  out = base with every layer applied in order. 'layerPoses' holds GetLayerCount() poses; a NULL pose skips its
     *  layer. 'out' may be 'base'.
     *
     *  @return false when a pose or mask does not fit; 'out' then holds the layers applied before it
     */
    bool Apply( const CPose& base, const CPose* const* layerPoses, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< SLayer > TLayerVector;

    TLayerVector m_layers;
    TRotationBlendMode m_rotationMode;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H ? */
