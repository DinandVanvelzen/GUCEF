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

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#define GUCEF_ANIMATION_CRETARGETER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#include "gucefANIMATION_CRetargetBinding.h"
#define GUCEF_ANIMATION_CRETARGETBINDING_H
#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */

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

class CAnimationClip;
class CSkeletonDefinition;
class CRigMapping;
class CRigProfileRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Retargeting through role space:
 *
 *  - ToRoleSpace(): a skeleton space clip of a mapped skeleton into a role space clip of one profile of the mapping
 *    (import and bake). Per mapped bone and chain bone role: Q_r(t) = G_s(t) * inverse( G_s^ref ) in the profile
 *    frame and q_r(t) = inverse( Q_parent(t) ) * Q_r(t), where roles the skeleton does not map are the identity relative
 *    to their parent role. Roles with a translation policy store their offset from the reference position (see
 *    CRetargetBinding for the units); root motion is divided by the height of the source. Derived roles store nothing.
 *  - Bind(): the CRetargetBinding that plays role space clips of a profile on a mapped skeleton (runtime).
 *  - Bake(): a role space clip into a skeleton space clip of one mapped skeleton: exactly what the runtime path
 *    gives at the sample times.
 *
 *  Sampling is uniform: round( duration * rate ) intervals over the duration, the rate being the argument, else the
 *  frame rate of the clip, else 30 per second. Events, sync markers and scalar curves are copied.
 *
 *  A mapping that binds several profiles (a humanoid upper body with a serpent tail) gives one role space clip and one
 *  binding per profile; the bones of the other profiles are not touched by them. The up and forward axes of a skeleton
 *  are those CSkeletonTopologyAnalyzer finds, as for CReferencePoseSolver, unless given. Not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRetargeter
{
    public:

    typedef CReferencePoseSolver::SAxes SAxes;

    /** The rate of sampling for clips that state none */
    static const Float32 DefaultSampleRate;

    explicit CRetargeter( const CRigProfileRegistry& profiles );

    /** The axes of the profile space in the model space of a skeleton, as CReferencePoseSolver finds them */
    static SAxes FindAxes( const CSkeletonDefinition& skeleton );

    /**
     *  @param profileId    the profile; empty for that of the first binding of the mapping
     *  @param axes         NULL to find them
     */
    bool Bind( const CORE::CString& profileId         ,
               const CSkeletonDefinition& skeleton    ,
               const CRigMapping& mapping             ,
               CRetargetBinding& binding              ,
               const SAxes* axes = GUCEF_NULL         ) const;

    /** As above into a new shared binding; NULL on failure */
    TRetargetBindingPtr Bind( const CORE::CString& profileId         ,
                              const CSkeletonDefinition& skeleton    ,
                              const CRigMapping& mapping             ,
                              const SAxes* axes = GUCEF_NULL         ) const;

    /**
     *  @param source       a skeleton space clip of 'skeleton'
     *  @param profileId    the profile of the result; empty for that of the first binding of the mapping
     *  @param roleClip     receives the role space clip
     *  @param sampleRate   samples per second, 0 for the rate of the clip
     *  @return false, leaving 'roleClip' unchanged, for a role space source or a mapping that does not fit
     */
    bool ToRoleSpace( const CAnimationClip& source          ,
                      const CSkeletonDefinition& skeleton   ,
                      const CRigMapping& mapping            ,
                      const CORE::CString& profileId        ,
                      CAnimationClip& roleClip              ,
                      Float32 sampleRate = 0.0f             ,
                      const SAxes* axes = GUCEF_NULL        ) const;

    /**
     *  @param roleClip     a role space clip of a profile 'mapping' binds
     *  @param baked        receives the skeleton space clip: rotation tracks for the bones the binding drives,
     *                      translation tracks for the bones it translates, constant tracks for undriven bones whose
     *                      reference local differs from their bind local; root motion scaled to the skeleton
     *  @return false, leaving 'baked' unchanged, for a skeleton space clip or a mapping that does not fit
     */
    bool Bake( const CAnimationClip& roleClip          ,
               const CSkeletonDefinition& skeleton     ,
               const CRigMapping& mapping              ,
               CAnimationClip& baked                   ,
               Float32 sampleRate = 0.0f               ,
               const SAxes* axes = GUCEF_NULL          ) const;

    private:

    CRetargeter( const CRetargeter& src );                  /**< not implemented */
    CRetargeter& operator=( const CRetargeter& src );       /**< not implemented */

    private:

    const CRigProfileRegistry& m_profiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */
