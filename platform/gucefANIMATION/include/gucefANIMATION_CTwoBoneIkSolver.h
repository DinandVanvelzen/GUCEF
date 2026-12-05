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

#ifndef GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#define GUCEF_ANIMATION_CTWOBONEIKSOLVER_H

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

/**
 *  Analytic inverse kinematics of a chain of two bones:
 *  an upper joint, a middle joint and an end, as a leg (hip, knee, ankle) or an arm (shoulder, elbow, wrist). The
 *  angles of the triangle come from the law of cosines; the chain bends in its current plane, or towards a pole point
 *  when one is given, and turns as a whole so the end lies on the line to the target.
 *
 *  Everything is in one space (model space). The result is two rotations to put in front of the model rotations of the
 *  upper and the middle bone: new upper rotation = upperDelta * old upper rotation, new middle rotation =
 *  midDelta * old middle rotation; the joints move along with them.
 *
 *  A target beyond reach gives the fully extended chain pointing at the target; one closer than the difference of
 *  the bone lengths gives the most folded chain. Soft reach ('softness' > 0) eases the last share 'softness' of the
 *  reach in exponentially so the knee does not snap straight. Realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTwoBoneIkSolver
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SResult
    {
        MATH::TFloat32Quaternion upperDelta;
        MATH::TFloat32Quaternion midDelta;
        MATH::TFloat32Vector3D midPosition;     /**< where the middle joint ends up */
        MATH::TFloat32Vector3D endPosition;     /**< where the end ends up */
        bool reachable;                         /**< whether the target was within reach */

        SResult( void );
    };

    /**
     *  @param upper    the position of the upper joint
     *  @param mid      the position of the middle joint
     *  @param end      the position of the end
     *  @param target   where the end should go
     *  @param pole     a point the middle joint should bend towards; NULL to keep the current bend plane
     *  @param softness the share of the reach over which soft reach eases in, 0 for none, at most 0.5
     *  @return false, with identity rotations, for a chain or target without length
     */
    static bool Solve( const MATH::TFloat32Vector3D& upper  ,
                       const MATH::TFloat32Vector3D& mid    ,
                       const MATH::TFloat32Vector3D& end    ,
                       const MATH::TFloat32Vector3D& target ,
                       const MATH::TFloat32Vector3D* pole   ,
                       Float32 softness                     ,
                       SResult& result                      ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CTwoBoneIkSolver( void );                                       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTWOBONEIKSOLVER_H ? */
