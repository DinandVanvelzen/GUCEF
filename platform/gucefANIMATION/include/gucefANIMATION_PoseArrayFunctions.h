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

#ifndef GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H
#define GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Free functions over contiguous arrays of rotations (unit quaternions) and of 3D vectors padded to 4 components
 *      (translations, scales; the w component is carried along and has no meaning). They are the building blocks of
 *      CPoseBlender and serve any array of transforms (snapshot interpolation of networked objects, camera blends).
 *
 *      All functions are realtime-safe, take any count (0 does nothing) and allow 'out' to be one of the inputs;
 *      partial overlap is not permitted. Rotation blends take the shorter arc (the sign of the second rotation is
 *      flipped per element when the two lie on opposite hemispheres). The vector arithmetic runs through the
 *      CTVector4Ops SIMD backend of gucefMATH, the quaternion products and normalisation through CTQuaternionOps.
 *
 *      The 'Weighted' variants take a weight per element (a bone mask) that multiplies the global weight; an element
 *      with an effective weight of 0 is the first input exactly.
 */

/** out[ i ] = Nlerp( a[ i ], b[ i ], t ): exact a at t = 0 */
GUCEF_ANIMATION_PUBLIC_CPP void
BlendRotationsNlerp( const MATH::TFloat32Quaternion* a, const MATH::TFloat32Quaternion* b, Float32 t, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = Nlerp( a[ i ], b[ i ], t * weights[ i ] ) */
GUCEF_ANIMATION_PUBLIC_CPP void
BlendRotationsNlerpWeighted( const MATH::TFloat32Quaternion* a, const MATH::TFloat32Quaternion* b, const Float32* weights, Float32 t, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = Slerp( a[ i ], b[ i ], t ) along the shorter arc */
GUCEF_ANIMATION_PUBLIC_CPP void
BlendRotationsSlerp( const MATH::TFloat32Quaternion* a, const MATH::TFloat32Quaternion* b, Float32 t, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = Slerp( a[ i ], b[ i ], t * weights[ i ] ) */
GUCEF_ANIMATION_PUBLIC_CPP void
BlendRotationsSlerpWeighted( const MATH::TFloat32Quaternion* a, const MATH::TFloat32Quaternion* b, const Float32* weights, Float32 t, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = a[ i ] ( 1 - t ) + b[ i ] t: exact a at t = 0 and exact b at t = 1 */
GUCEF_ANIMATION_PUBLIC_CPP void
LerpVectors( const MATH::TFloat32Vector4D* a, const MATH::TFloat32Vector4D* b, Float32 t, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** LerpVectors with the factor t * weights[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
LerpVectorsWeighted( const MATH::TFloat32Vector4D* a, const MATH::TFloat32Vector4D* b, const Float32* weights, Float32 t, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/**
 *  accumulator[ i ] += weight * in[ i ], with the sign of in[ i ] flipped when it lies on the other hemisphere than
 *  reference[ i ]. The accumulator holds unnormalised 4-vectors; NormalizeRotations() makes rotations of them.
 */
GUCEF_ANIMATION_PUBLIC_CPP void
AccumulateRotations( const MATH::TFloat32Quaternion* reference, const MATH::TFloat32Quaternion* in, Float32 weight, MATH::TFloat32Quaternion* accumulator, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** accumulator[ i ] += weight * in[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
AccumulateVectors( const MATH::TFloat32Vector4D* in, Float32 weight, MATH::TFloat32Vector4D* accumulator, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = in[ i ] * factor */
GUCEF_ANIMATION_PUBLIC_CPP void
ScaleVectors( const MATH::TFloat32Vector4D* in, Float32 factor, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = in[ i ] normalised; a zero or non-finite element becomes the identity */
GUCEF_ANIMATION_PUBLIC_CPP void
NormalizeRotations( const MATH::TFloat32Quaternion* in, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = Slerp( identity, delta[ i ], weight ) * base[ i ]: exact base at weight 0 */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveRotations( const MATH::TFloat32Quaternion* base, const MATH::TFloat32Quaternion* delta, Float32 weight, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** ApplyAdditiveRotations with the weight weight * weights[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveRotationsWeighted( const MATH::TFloat32Quaternion* base, const MATH::TFloat32Quaternion* delta, const Float32* weights, Float32 weight, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = base[ i ] + weight * delta[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveTranslations( const MATH::TFloat32Vector4D* base, const MATH::TFloat32Vector4D* delta, Float32 weight, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** ApplyAdditiveTranslations with the weight weight * weights[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveTranslationsWeighted( const MATH::TFloat32Vector4D* base, const MATH::TFloat32Vector4D* delta, const Float32* weights, Float32 weight, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** out[ i ] = base[ i ] * lerp( 1, delta[ i ], weight ) per component */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveScales( const MATH::TFloat32Vector4D* base, const MATH::TFloat32Vector4D* delta, Float32 weight, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/** ApplyAdditiveScales with the weight weight * weights[ i ] */
GUCEF_ANIMATION_PUBLIC_CPP void
ApplyAdditiveScalesWeighted( const MATH::TFloat32Vector4D* base, const MATH::TFloat32Vector4D* delta, const Float32* weights, Float32 weight, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/**
 *  The additive deltas that take 'reference' to 'pose' (the inverse of the ApplyAdditive functions at weight 1):
 *  rotations delta = pose * conjugate( reference ), translations pose - reference, scales pose / reference per
 *  component (a zero reference component gives a delta of 1)
 */
GUCEF_ANIMATION_PUBLIC_CPP void
ComputeAdditiveRotations( const MATH::TFloat32Quaternion* pose, const MATH::TFloat32Quaternion* reference, MATH::TFloat32Quaternion* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

GUCEF_ANIMATION_PUBLIC_CPP void
ComputeAdditiveTranslations( const MATH::TFloat32Vector4D* pose, const MATH::TFloat32Vector4D* reference, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

GUCEF_ANIMATION_PUBLIC_CPP void
ComputeAdditiveScales( const MATH::TFloat32Vector4D* pose, const MATH::TFloat32Vector4D* reference, MATH::TFloat32Vector4D* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H ? */
