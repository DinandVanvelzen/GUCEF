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

#ifndef GUCEF_ANIMATION_CSWINGTWIST_H
#define GUCEF_ANIMATION_CSWINGTWIST_H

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

#ifndef GUCEF_ANIMATION_CJOINTLIMIT_H
#include "gucefANIMATION_CJointLimit.h"
#define GUCEF_ANIMATION_CJOINTLIMIT_H
#endif /* GUCEF_ANIMATION_CJOINTLIMIT_H ? */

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
 *  Decomposition of a rotation into a swing and a twist about an axis, and the clamping of both to a CJointLimit.
 *
 *  rotation = swing * twist: the twist, a rotation about the twist axis, is applied first; the swing, a rotation about
 *  an axis perpendicular to the twist axis, then tilts that axis. Both results have a non-negative w.
 *
 *  The two half-angles of a swing cone belong to two directions perpendicular to the twist axis (the swing basis):
 *  'first' is the swing reference with its part along the axis removed and 'second' is axis x first. The default swing
 *  reference is +Y, or +Z for a twist axis that is (nearly) parallel to Y; for the twist axis +X the basis is +Y, +Z.
 *  The half-angle 'swingFirst' limits how far the axis tilts towards +-first, 'swingSecond' towards +-second. Between
 *  those the boundary is an ellipse in the plane of tan( angle / 4 ); a swing outside it is scaled back radially, so
 *  the direction of the tilt is kept.
 *
 *  The rotations are expected to be of unit length (they are normalised), the axes do not have to be. Every function
 *  is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSwingTwist
{
    public:

    /**
     *  Splits 'rotation' into swing * twist about 'twistAxis'. For a swing of 180 degrees the twist is not defined and
     *  the identity is returned for it. False, with the swing set to the rotation and the twist to the identity, when
     *  the axis has no direction.
     */
    static bool Decompose( const MATH::TFloat32Quaternion& rotation   ,
                           const MATH::TFloat32Vector3D& twistAxis    ,
                           MATH::TFloat32Quaternion& swing            ,
                           MATH::TFloat32Quaternion& twist            ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** swing * twist */
    static MATH::TFloat32Quaternion Compose( const MATH::TFloat32Quaternion& swing ,
                                             const MATH::TFloat32Quaternion& twist ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The signed angle in radians, in ( -pi, pi ], of a rotation about 'twistAxis' (right-hand rule) */
    static Float32 GetTwistAngle( const MATH::TFloat32Quaternion& twist   ,
                                  const MATH::TFloat32Vector3D& twistAxis ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The angle in radians, in [0, pi], by which a swing tilts its twist axis */
    static Float32 GetSwingAngle( const MATH::TFloat32Quaternion& swing ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The swing basis of an axis, see the class description. False when the axis has no direction */
    static bool GetSwingBasis( const MATH::TFloat32Vector3D& twistAxis      ,
                               const MATH::TFloat32Vector3D& swingReference ,
                               MATH::TFloat32Vector3D& first                ,
                               MATH::TFloat32Vector3D& second               ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The default swing reference of an axis */
    static MATH::TFloat32Vector3D GetDefaultSwingReference( const MATH::TFloat32Vector3D& twistAxis ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  'rotation' limited to the swing cone and twist range of 'limit', with the default swing reference. A rotation
     *  within the limit, a limit that is not enabled and an axis without direction return 'rotation' unchanged. The
     *  result is on the same hemisphere as the input.
     */
    static MATH::TFloat32Quaternion Clamp( const MATH::TFloat32Quaternion& rotation ,
                                           const MATH::TFloat32Vector3D& twistAxis  ,
                                           const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** As above with a swing reference that sets the direction of the first half-angle */
    static MATH::TFloat32Quaternion Clamp( const MATH::TFloat32Quaternion& rotation    ,
                                           const MATH::TFloat32Vector3D& twistAxis     ,
                                           const MATH::TFloat32Vector3D& swingReference,
                                           const CJointLimit& limit                    ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  A joint limit prepared once for a twist axis and swing reference: the unit axis, the swing basis and the bounds
     *  of the quick test IsWithin(), which needs no trigonometry.
     */
    struct GUCEF_ANIMATION_PUBLIC_CPP SPreparedLimit
    {
        MATH::TFloat32Vector3D axis;        /**< the unit twist axis */
        MATH::TFloat32Vector3D first;       /**< the swing basis */
        MATH::TFloat32Vector3D second;
        Float32 extentFirst;                /**< tan( swingFirst / 4 ) */
        Float32 extentSecond;               /**< tan( swingSecond / 4 ) */
        Float32 swingScaleFirst;            /**< 1 / tan( swingFirst / 4 ) */
        Float32 swingScaleSecond;           /**< 1 / tan( swingSecond / 4 ) */
        Float32 twistTangentMinimum;        /**< tan of the lowest half twist angle the quick test accepts */
        Float32 twistTangentMaximum;        /**< tan of the highest half twist angle the quick test accepts */
        bool unlimited;                     /**< Clamp() returns every rotation unchanged: the limit is not enabled or the axis has no direction */
        bool testable;                      /**< the quick test applies; false for a flat cone and twist ranges that reach +-pi */

        SPreparedLimit( void );
    };

    /** Prepares 'limit' about 'twistAxis' with 'swingReference' for IsWithin(); see Clamp() for the arguments */
    static void PrepareLimit( const MATH::TFloat32Vector3D& twistAxis      ,
                              const MATH::TFloat32Vector3D& swingReference ,
                              const CJointLimit& limit                     ,
                              SPreparedLimit& prepared                     ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  A quick, conservative test: true only when Clamp() with the arguments of the prepared limit returns 'rotation'
     *  unchanged, so that the call can be skipped. False when the rotation is beyond or near the limit, or when the
     *  quick test does not apply: then Clamp() decides. Rotations need not be of unit length.
     */
    static bool IsWithin( const MATH::TFloat32Quaternion& rotation ,
                          const SPreparedLimit& prepared           ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  As Clamp() with the axis, swing reference and limit of the prepared limit, with the same result, but without
     *  the work of the preparation and with the quick test first. 'limit' is the limit 'prepared' was made of.
     */
    static MATH::TFloat32Quaternion Clamp( const MATH::TFloat32Quaternion& rotation ,
                                           const SPreparedLimit& prepared           ,
                                           const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    /** Clamp() for a unit axis, its swing basis and the swing extents of the limit */
    static MATH::TFloat32Quaternion ClampAbout( const MATH::TFloat32Quaternion& rotation ,
                                                const MATH::TFloat32Vector3D& axis       ,
                                                const MATH::TFloat32Vector3D& first      ,
                                                const MATH::TFloat32Vector3D& second     ,
                                                Float32 extentFirst                      ,
                                                Float32 extentSecond                     ,
                                                const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    CSwingTwist( void );                                /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSWINGTWIST_H ? */
