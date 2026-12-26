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

#ifndef GUCEF_PHYSICS_CTPHYSICSARTICULATION_H
#define GUCEF_PHYSICS_CTPHYSICSARTICULATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Joint types supported by Featherstone reduced-coordinate articulations (design §21.1) */
enum EPhysicsArticulationJointType
{
    ARTICULATIONJOINT_FIXED     = 0 ,
    ARTICULATIONJOINT_REVOLUTE  = 1 ,
    ARTICULATIONJOINT_PRISMATIC = 2 ,
    ARTICULATIONJOINT_SPHERICAL = 3
};
typedef enum EPhysicsArticulationJointType TPhysicsArticulationJointType;

// GUCEF_STRUCT_JUSTIFIED: value-type joint description for one articulation link
template < typename T >
struct SPhysicsArticulationJointDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;

    TPhysicsArticulationJointType m_type;
    TVector3 m_parentOffset;      /**< joint origin expressed in parent link frame */
    TQuat m_parentRotation;       /**< rotation from parent frame to joint frame */
    TVector3 m_axis;              /**< unit axis in joint frame (revolute / prismatic) */
    T m_lowerLimit[ 3 ];
    T m_upperLimit[ 3 ];
    bool m_hasLimits[ 3 ];
    T m_stiffness[ 3 ];
    T m_damping[ 3 ];
    T m_maxForce[ 3 ];
    T m_friction[ 3 ];
    T m_armature[ 3 ];

    SPhysicsArticulationJointDesc( void )
        : m_type( ARTICULATIONJOINT_REVOLUTE )
        , m_parentOffset()
        , m_parentRotation( TQuat::Identity() )
        , m_axis( TMathTraits::Zero(), TMathTraits::Zero(), TMathTraits::One() )
    {
        for ( UInt32 i = 0; i < 3U; ++i )
        {
            m_lowerLimit[ i ] = TMathTraits::Zero();
            m_upperLimit[ i ] = TMathTraits::Zero();
            m_hasLimits[ i ] = false;
            m_stiffness[ i ] = TMathTraits::Zero();
            m_damping[ i ] = TMathTraits::Zero();
            m_maxForce[ i ] = TMathTraits::FromInt32( 100000 );
            m_friction[ i ] = TMathTraits::Zero();
            m_armature[ i ] = TMathTraits::Zero();
        }
    }
};

// GUCEF_STRUCT_JUSTIFIED: value-type link description for one articulation rigid body
template < typename T >
struct SPhysicsArticulationLinkDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTMatrix3D< T > TMatrix3;

    Int32 m_parentIndex;          /**< -1 for root link; otherwise strictly < this link's index */
    T m_mass;
    TVector3 m_centerOfMass;      /**< COM offset in link frame */
    TMatrix3 m_inertiaAtCom;      /**< 3x3 symmetric rotational inertia tensor about COM */
    SPhysicsArticulationJointDesc< T > m_joint;

    SPhysicsArticulationLinkDesc( void )
        : m_parentIndex( -1 )
        , m_mass( TMathTraits::One() )
        , m_centerOfMass()
        , m_inertiaAtCom( TMatrix3::Identity() )
        , m_joint()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reduced-coordinate Featherstone Articulated Body Algorithm (ABA) tree solver (design §21.1).
 *  Links are stored in topological order (parentIndex < linkIndex). Eliminates linear joint
 *  drift under long chains and extreme mass ratios (100:1+). Provides exact O(N) forward
 *  dynamics (Step) and Recursive Newton-Euler inverse dynamics (ComputeInverseDynamics).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsArticulation
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTMatrix3D< T > TMatrix3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef SPhysicsArticulationLinkDesc< T > TLinkDesc;
    typedef SPhysicsArticulationJointDesc< T > TJointDesc;

    CTPhysicsArticulation( void );
    ~CTPhysicsArticulation();

    void Clear( void );
    void SetBaseTransform( const TTransform& worldTransform );
    const TTransform& GetBaseTransform( void ) const { return m_baseTransform; }

    /** Adds a link in topological order (parentIndex must be -1 or < current link count) */
    Int32 AddLink( const TLinkDesc& desc );
    UInt32 GetLinkCount( void ) const { return static_cast< UInt32 >( m_links.size() ); }
    UInt32 GetTotalDofCount( void ) const { return m_totalDofs; }
    UInt32 GetLinkDofOffset( UInt32 linkIndex ) const;
    UInt32 GetLinkDofCount( UInt32 linkIndex ) const;

    /* Generalized coordinates & drives */
    T GetJointPosition( UInt32 linkIndex, UInt32 dof = 0U ) const;
    T GetJointVelocity( UInt32 linkIndex, UInt32 dof = 0U ) const;
    T GetJointAcceleration( UInt32 linkIndex, UInt32 dof = 0U ) const;
    TQuat GetLinkLocalRotation( UInt32 linkIndex ) const;
    const TTransform& GetLinkWorldTransform( UInt32 linkIndex ) const;

    void SetJointPosition( UInt32 linkIndex, const T& value, UInt32 dof = 0U );
    void SetJointVelocity( UInt32 linkIndex, const T& value, UInt32 dof = 0U );
    void SetJointTorque( UInt32 linkIndex, const T& torque, UInt32 dof = 0U );
    void SetJointDriveTarget( UInt32 linkIndex, const T& targetPos, const T& targetVel, UInt32 dof = 0U );
    void SetJointDriveGains( UInt32 linkIndex, const T& stiffness, const T& damping, const T& maxForce, UInt32 dof = 0U );
    void SetLinkExternalWrench( UInt32 linkIndex, const TVector3& torqueWorld, const TVector3& forceWorld );
    void ClearExternalWrenches( void );
    void ClearJointTorques( void );

    /** Advances articulation by dt using O(N) Featherstone Articulated Body Algorithm */
    TPhysicsResult Step( const T& dt, const TVector3& gravity );

    /** Exact O(N) Recursive Newton-Euler inverse dynamics (tau needed to achieve qdd from q, qd) */
    TPhysicsResult ComputeInverseDynamics( const GUCEF::vector< T >& q,
                                           const GUCEF::vector< T >& qd,
                                           const GUCEF::vector< T >& qdd,
                                           const TVector3& gravity,
                                           GUCEF::vector< T >& outTorques ) const;

    /** Computes total mechanical energy (kinetic + gravitational potential) for stability checks */
    T ComputeTotalEnergy( const TVector3& gravity ) const;

    /** Deterministic bit-exact state hash over generalized coordinates, velocities, and link poses */
    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: 6D spatial vector [angular(0..2), linear(3..5)]
    struct SSpatialVec
    {
        TVector3 ang;
        TVector3 lin;
        SSpatialVec( void ) : ang(), lin() {}
        SSpatialVec( const TVector3& a, const TVector3& l ) : ang( a ), lin( l ) {}
    };

    // GUCEF_STRUCT_JUSTIFIED: dense 6x6 symmetric spatial inertia matrix
    struct SSpatialMat
    {
        T m[ 36 ];
        void SetZero( void )
        {
            const T z = TMathTraits::Zero();
            for ( UInt32 i = 0; i < 36U; ++i ) m[ i ] = z;
        }
    };

    // GUCEF_STRUCT_JUSTIFIED: internal per-link topological & dynamic working record
    struct SLinkData
    {
        TLinkDesc desc;
        UInt32 dofOffset;
        UInt32 dofCount;
        TQuat jointQuat;               /**< used for spherical 3-DOF joints to avoid gimbal lock */
        TTransform worldTransform;
        TMatrix3 rotP2C;               /**< maps parent frame vectors into child frame */
        TVector3 transP2C;             /**< child origin expressed in parent frame */
        SSpatialVec v;                 /**< spatial velocity in link frame */
        SSpatialVec a;                 /**< spatial acceleration in link frame */
        SSpatialVec c;                 /**< Coriolis / velocity-product accel in link frame */
        SSpatialVec pA;                /**< articulated bias force in link frame */
        SSpatialMat IA;                /**< articulated spatial inertia in link frame */
        SSpatialMat I0;                /**< rigid-body spatial inertia in link frame */
        SSpatialVec extWrench;         /**< external spatial wrench in world frame */
        TVector3 S[ 3 ];               /**< angular part of motion subspace columns */
        TVector3 Slin[ 3 ];            /**< linear part of motion subspace columns */
        SSpatialVec U[ 3 ];            /**< U = IA * S */
        T Dinv[ 9 ];                   /**< inverse of D = S^T * U + armature (1x1 or 3x3) */
        T u[ 3 ];                      /**< bias-free generalized force */
    };

    void UpdateKinematics( void );
    static T GetDofCountForType( TPhysicsArticulationJointType type );
    static void BuildRigidInertia( const TLinkDesc& desc, SSpatialMat& outI );
    static SSpatialVec CrossMotion( const SSpatialVec& a, const SSpatialVec& b );
    static SSpatialVec CrossForce( const SSpatialVec& a, const SSpatialVec& f );
    static SSpatialVec MulMatVec( const SSpatialMat& M, const SSpatialVec& x );
    static SSpatialVec TransformMotion( const TMatrix3& E, const TVector3& r, const SSpatialVec& x );
    static SSpatialVec TransformForceTranspose( const TMatrix3& E, const TVector3& r, const SSpatialVec& f );
    static void TransformInertiaTranspose( const TMatrix3& E, const TVector3& r, const SSpatialMat& Ia, SSpatialMat& outParentI );
    static bool InvertSmallMatrix( const T* mat, UInt32 n, T* outInv );
    static void UpdateJointAxesAndTransform( SLinkData& link, const T* q );

    TTransform m_baseTransform;
    GUCEF::vector< SLinkData > m_links;
    GUCEF::vector< T > m_q;
    GUCEF::vector< T > m_qd;
    GUCEF::vector< T > m_qdd;
    GUCEF::vector< T > m_tau;
    GUCEF::vector< T > m_driveTargetPos;
    GUCEF::vector< T > m_driveTargetVel;
    UInt32 m_totalDofs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSARTICULATION_H ? */
