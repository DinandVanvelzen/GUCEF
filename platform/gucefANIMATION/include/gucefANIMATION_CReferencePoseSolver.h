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


#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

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
class CRigProfileRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Computes the reference corrections of a mapping: per mapped bone the local rotation
 *  that turns its bind pose into the reference pose of its profile (A-pose to T-pose, a lowered head raised).
 *
 *  A correction C of bone b applies after its bind rotation: reference local rotation = bind local rotation * C.
 *
 *  Bones are handled parent-first with the corrections of their ancestors applied. A bone of a role with a direction
 *  is turned by the smallest rotation that points it at the joints of its nearest mapped descendant roles with the
 *  same direction (the hand at the mean of the proximal finger joints, the upper arm at the lower arm), or else of its
 *  nearest mapped required descendant roles (the lower leg at the foot; a head is not pointed at its jaw), expressed in
 *  the model space of the skeleton through its axes (up, forward; left = up x forward). A hand with an index and a
 *  little, ring or middle finger then twists about its direction until the index lies forward of the others (palm
 *  down). Feet get no twist: the humanoid profile has a single toe role, so the joints of a foot do not define a sole
 *  plane. Every bone of a chain role but the last is pointed at the next along the chain's reference direction. Roles
 *  without a direction, bones without such descendants and derived roles get no correction.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CReferencePoseSolver
{
    public:

    typedef GUCEF::vector< MATH::TFloat32Transform3D > TTransformVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SAxes
    {
        MATH::TFloat32Vector3D up;          /**< the up axis of the profile space in the model space of the skeleton, default +Y */
        MATH::TFloat32Vector3D forward;     /**< the forward axis likewise, default +Z */

        SAxes( void );
    };

    CReferencePoseSolver( void );

    /**
     *  Replaces the corrections of 'mapping' with those of all its bindings.
     *
     *  @return false when a profile of a binding is not registered or a bone does not exist; 'mapping' is then unchanged
     */
    bool Solve( const CSkeletonDefinition& skeleton  ,
                const CRigProfileRegistry& profiles  ,
                const SAxes& axes                    ,
                CRigMapping& mapping                 ) const;

    /** As above with the axes that CSkeletonTopologyAnalyzer finds for the skeleton */
    bool Solve( const CSkeletonDefinition& skeleton  ,
                const CRigProfileRegistry& profiles  ,
                CRigMapping& mapping                 ) const;

    /**
     *  The model space transforms of the reference pose: the bind pose with the corrections applied. Bones without a
     *  correction keep their bind local transform.
     */
    static void GetReferenceModelPose( const CSkeletonDefinition& skeleton           ,
                                       const CRigMapping::TCorrectionMap& corrections ,
                                       TTransformVector& model                       );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */
