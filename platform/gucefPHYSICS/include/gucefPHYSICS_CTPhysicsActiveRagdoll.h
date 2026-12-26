/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CTPHYSICSACTIVERAGDOLL_H
#define GUCEF_PHYSICS_CTPHYSICSACTIVERAGDOLL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H
#include "gucefPHYSICS_SPhysicsJointDriveParams.h"
#define GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H
#endif /* GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H
#include "gucefPHYSICS_CTPhysicsPoseAdapter.h"
#define GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSARTICULATION_H
#include "gucefPHYSICS_CTPhysicsArticulation.h"
#define GUCEF_PHYSICS_CTPHYSICSARTICULATION_H
#endif /* GUCEF_PHYSICS_CTPHYSICSARTICULATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Active ragdoll / physical animation controller (design §21.3).
 *  Zero dependency on gucefANIMATION: consumes poses exclusively via CTPhysicsPoseAdapter.
 *  Drives either a reduced-coordinate CTPhysicsArticulation or maximal-coordinate
 *  CTPhysicsWorld body pairs using PD torque control, gravity compensation, blend weights,
 *  pose matching, and transient hit-reaction weakening.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsActiveRagdoll
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef SPhysicsJointDriveParams< T > TDriveParams;
    typedef CTPhysicsPoseAdapter< T > TPoseAdapter;
    typedef CTPhysicsArticulation< T, TPosition > TArticulation;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTPhysicsActiveRagdoll( void );
    ~CTPhysicsActiveRagdoll();

    void Clear( void );

    /** Binds this controller to a reduced-coordinate articulation */
    void BindArticulation( TArticulation* articulation );

    /** Binds this controller to maximal-coordinate rigid body pairs in a world */
    void BindWorld( TWorld* world );

    /** Maps a pose bone index to an articulation link index with drive parameters */
    void AddArticulationBone( UInt32 boneIndex, UInt32 linkIndex, const TDriveParams& drive );

    /** Maps a pose bone index to a maximal-coordinate (parent, child) rigid body pair */
    void AddWorldBonePair( UInt32 boneIndex,
                           const SPhysicsObjectId& parentBodyId,
                           const SPhysicsObjectId& childBodyId,
                           const TDriveParams& drive );

    void SetGlobalBlendWeight( const T& weight );
    const T& GetGlobalBlendWeight( void ) const { return m_globalBlendWeight; }

    /** Transiently reduces angular stiffness on boneIndex and recovers linearly over weakenDuration */
    void ApplyHitReaction( UInt32 boneIndex, const T& weakenFactor, const T& weakenDuration );

    /** Returns current stiffness scale [0..1] for the given bone (1 when fully recovered) */
    T GetBoneStiffnessScale( UInt32 boneIndex ) const;

    /** Snaps articulation/world joint poses to the pose adapter and initializes feed-forward velocities */
    void MatchPose( const TPoseAdapter& pose, const T& dt );

    /** Evaluates PD torques + gravity compensation and applies them to bound articulation/world */
    void Update( const TPoseAdapter& pose, const T& dt, const TVector3& gravity );

    private:

    // GUCEF_STRUCT_JUSTIFIED: per-bone mapping and transient hit-reaction state
    struct SBoneBinding
    {
        UInt32 boneIndex;
        UInt32 linkIndex;
        SPhysicsObjectId parentBodyId;
        SPhysicsObjectId childBodyId;
        TDriveParams drive;
        T hitWeakenFactor;      /**< stiffness multiplier during hit reaction (0..1) */
        T hitTimerRemaining;    /**< seconds left before full recovery */
        T hitDuration;          /**< total duration of recovery */
        bool isArticulationLink;

        SBoneBinding( void )
            : boneIndex( 0U )
            , linkIndex( 0U )
            , parentBodyId( SPhysicsObjectId::Invalid() )
            , childBodyId( SPhysicsObjectId::Invalid() )
            , drive()
            , hitWeakenFactor( TMathTraits::One() )
            , hitTimerRemaining( TMathTraits::Zero() )
            , hitDuration( TMathTraits::Zero() )
            , isArticulationLink( false )
        {
        }
    };

    static TVector3 QuatErrorLog( const TQuat& qTarget, const TQuat& qCurrent );
    static T ClampScalar( const T& v, const T& lo, const T& hi );

    TArticulation* m_articulation;
    TWorld* m_world;
    T m_globalBlendWeight;
    GUCEF::vector< SBoneBinding > m_bones;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSACTIVERAGDOLL_H ? */
