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

#ifndef GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#define GUCEF_PHYSICS_CTDEFORMABLESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsDeformableProxyType
{
    PHYSICSDEFORMABLEPROXY_SPHERE = 0 ,
    PHYSICSDEFORMABLEPROXY_CAPSULE    ,
    PHYSICSDEFORMABLEPROXY_BOX        ,
    PHYSICSDEFORMABLEPROXY_PLANE
};
typedef enum EPhysicsDeformableProxyType TPhysicsDeformableProxyType;

// GUCEF_STRUCT_JUSTIFIED: analytic collision proxy for deformable-vs-rigid contacts
template < typename T >
struct SPhysicsDeformableColliderProxy
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuaternion;

    TPhysicsDeformableProxyType m_type;
    SPhysicsObjectId m_bodyId;
    TVector3 m_center;
    TVector3 m_segmentA;
    TVector3 m_segmentB;
    TVector3 m_halfExtents;
    TVector3 m_normal;
    TQuaternion m_rotation;
    T m_radius;
    T m_friction;
    T m_invMass;
    TVector3 m_linearVelocity;
    TVector3 m_angularVelocity;

    SPhysicsDeformableColliderProxy( void )
        : m_type( PHYSICSDEFORMABLEPROXY_SPHERE )
        , m_bodyId( SPhysicsObjectId::Invalid() )
        , m_center()
        , m_segmentA()
        , m_segmentB( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
        , m_halfExtents( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() )
        , m_normal( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
        , m_rotation( TQuaternion::Identity() )
        , m_radius( TMathTraits::One() )
        , m_friction( CTPhysicsKindTraits< T >::FromFloat64( 0.4 ) )
        , m_invMass( TMathTraits::Zero() )
        , m_linearVelocity()
        , m_angularVelocity()
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: read-only animation proxy vertex target with zero gucefANIMATION dependency
template < typename T >
struct SPhysicsSkinTargetVertex
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_targetPosition;
    TVector3 m_backstopNormal;
    T m_pinWeight;
    T m_backstopRadius;

    SPhysicsSkinTargetVertex( void )
        : m_targetPosition()
        , m_backstopNormal( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
        , m_pinWeight( TMathTraits::Zero() )
        , m_backstopRadius( TMathTraits::Zero() )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: deterministic accumulated two-way impulse on a rigid body
template < typename T >
struct SPhysicsDeformableRigidImpulse
{
    typedef MATH::CTVector3D< T > TVector3;

    SPhysicsObjectId m_bodyId;
    TVector3 m_linearImpulse;
    TVector3 m_angularImpulse;
    TVector3 m_contactPointSum;
    UInt32 m_contactCount;

    SPhysicsDeformableRigidImpulse( void )
        : m_bodyId( SPhysicsObjectId::Invalid() )
        , m_linearImpulse()
        , m_angularImpulse()
        , m_contactPointSum()
        , m_contactCount( 0U )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Shared XPBD constraint solver utilities and deterministic two-way
 *  rigid-body impulse accumulator for deformables (design §23.1).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTDeformableSolver
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTQuaternion< T > TQuaternion;
    typedef SPhysicsDeformableColliderProxy< T > TColliderProxy;
    typedef SPhysicsDeformableRigidImpulse< T > TRigidImpulse;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTDeformableSolver( void );
    ~CTDeformableSolver();

    static T ClampScalar( const T& v, const T& lo, const T& hi );
    static T ComputeAlphaTilde( const T& compliance, const T& dt );
    static TQuaternion ScaleAndAddQuat( const TQuaternion& base, const TQuaternion& delta, const T& scale );

    static bool SolveDistanceConstraint( TVector3& pA,
                                         const T& invMassA,
                                         TVector3& pB,
                                         const T& invMassB,
                                         const T& restLen,
                                         const T& compliance,
                                         const T& dt,
                                         T& lambdaInOut );

    static bool SolveDihedralBendConstraint( TVector3& p0,
                                             const T& invM0,
                                             TVector3& p1,
                                             const T& invM1,
                                             TVector3& p2,
                                             const T& invM2,
                                             TVector3& p3,
                                             const T& invM3,
                                             const T& restAngle,
                                             const T& compliance,
                                             const T& dt,
                                             T& lambdaInOut );

    static bool SolvePointColliderContact( TVector3& posInOut,
                                           const TVector3& prevPos,
                                           const T& invMass,
                                           const T& thickness,
                                           const TColliderProxy& proxy,
                                           const T& dt,
                                           TVector3& outImpulseOnBody,
                                           TVector3& outContactPoint );

    static void SyncProxyFromWorld( const TWorld& world, TColliderProxy& proxy );

    void ClearRigidImpulses( void );
    void AccumulateRigidImpulse( const SPhysicsObjectId& bodyId, const TVector3& impulse, const TVector3& worldPoint );
    void FlushRigidImpulsesToWorld( TWorld& world );
    UInt32 GetAccumulatedBodyCount( void ) const { return static_cast< UInt32 >( m_rigidImpulses.size() ); }

    private:

    GUCEF::vector< TRigidImpulse > m_rigidImpulses;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTDeformableSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTDEFORMABLESOLVER_H ? */
