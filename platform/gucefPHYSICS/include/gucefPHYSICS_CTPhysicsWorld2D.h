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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD2D_H
#define GUCEF_PHYSICS_CTPHYSICSWORLD2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY2D_H
#include "gucefPHYSICS_CTPhysicsBody2D.h"
#define GUCEF_PHYSICS_CTPHYSICSBODY2D_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODY2D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H
#include "gucefPHYSICS_CTPhysicsAreaEffector2D.h"
#define GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H
#endif /* GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H ? */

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

enum EPhysicsJoint2DType
{
    PHYSICSJOINT2D_FIXED = 0  ,
    PHYSICSJOINT2D_REVOLUTE   ,
    PHYSICSJOINT2D_PRISMATIC  ,
    PHYSICSJOINT2D_DISTANCE   ,
    PHYSICSJOINT2D_MOTOR      ,
    PHYSICSJOINT2D_WHEEL      ,
    PHYSICSJOINT2D_GEAR       ,
    PHYSICSJOINT2D_PULLEY     ,
    PHYSICSJOINT2D_TARGET
};
typedef enum EPhysicsJoint2DType TPhysicsJoint2DType;

// GUCEF_STRUCT_JUSTIFIED: descriptor for all 9 native 2D joint types (design §26.2)
template < typename T >
struct SPhysicsJoint2DDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector2D< T > TVector2;

    TPhysicsJoint2DType m_type;
    SPhysicsObjectId m_bodyA;
    SPhysicsObjectId m_bodyB;
    TVector2 m_localAnchorA;
    TVector2 m_localAnchorB;
    TVector2 m_localAxisA;
    TVector2 m_targetPos;
    TVector2 m_groundAnchorA;
    TVector2 m_groundAnchorB;
    T m_restLength;
    T m_ratio;
    T m_maxLength;
    T m_frequencyHz;
    T m_dampingRatio;
    T m_motorSpeed;
    T m_maxMotorForce;
    bool m_enableMotor;
    T m_lowerLimit;
    T m_upperLimit;
    bool m_enableLimit;
    SPhysicsObjectId m_jointRefA;
    SPhysicsObjectId m_jointRefB;

    SPhysicsJoint2DDesc( TPhysicsJoint2DType type = PHYSICSJOINT2D_DISTANCE )
        : m_type( type )
        , m_bodyA( SPhysicsObjectId::Invalid() )
        , m_bodyB( SPhysicsObjectId::Invalid() )
        , m_localAnchorA()
        , m_localAnchorB()
        , m_localAxisA( TMathTraits::One(), TMathTraits::Zero() )
        , m_targetPos()
        , m_groundAnchorA()
        , m_groundAnchorB()
        , m_restLength( TMathTraits::One() )
        , m_ratio( TMathTraits::One() )
        , m_maxLength( TMathTraits::FromInt32( 10 ) )
        , m_frequencyHz( TMathTraits::Zero() )
        , m_dampingRatio( CTPhysicsKindTraits< T >::FromFloat64( 0.5 ) )
        , m_motorSpeed( TMathTraits::Zero() )
        , m_maxMotorForce( TMathTraits::FromInt32( 100 ) )
        , m_enableMotor( false )
        , m_lowerLimit( TMathTraits::Zero() )
        , m_upperLimit( TMathTraits::Zero() )
        , m_enableLimit( false )
        , m_jointRefA( SPhysicsObjectId::Invalid() )
        , m_jointRefB( SPhysicsObjectId::Invalid() )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: 2D raycast hit result
template < typename T, typename TPosition = T >
struct SPhysicsRayHit2D
{
    SPhysicsObjectId m_bodyId;
    MATH::CTVector2D< TPosition > m_point;
    MATH::CTVector2D< T > m_normal;
    T m_distance;
    bool m_hit;

    SPhysicsRayHit2D( void )
        : m_bodyId( SPhysicsObjectId::Invalid() )
        , m_point()
        , m_normal()
        , m_distance( MATH::CTNumericTraits< T >::Zero() )
        , m_hit( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: 2D contact report emitted per step
template < typename T >
struct SPhysicsContact2DRecord
{
    SPhysicsObjectId m_bodyA;
    SPhysicsObjectId m_bodyB;
    MATH::CTVector2D< T > m_point;
    MATH::CTVector2D< T > m_normal;
    T m_normalImpulse;
    T m_tangentImpulse;

    SPhysicsContact2DRecord( void )
        : m_bodyA( SPhysicsObjectId::Invalid() )
        , m_bodyB( SPhysicsObjectId::Invalid() )
        , m_point()
        , m_normal()
        , m_normalImpulse( MATH::CTNumericTraits< T >::Zero() )
        , m_tangentImpulse( MATH::CTNumericTraits< T >::Zero() )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Dedicated native 2D rigid-body physics world with circle/capsule/box/polygon/
 *  segment/chain colliders, one-way platforms, 9 2D joint types, area effectors,
 *  deterministic queries, snapshots, and Q32.32 bit-exact lockstep (design §26).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWorld2D
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector2D< T > TVector2;
    typedef MATH::CTVector2D< TPosition > TPosVector2;
    typedef CTPhysicsCollider2D< T > TCollider2D;
    typedef SPhysicsBody2DDesc< T, TPosition > TBodyDesc;
    typedef SPhysicsJoint2DDesc< T > TJointDesc;
    typedef CTPhysicsAreaEffector2D< T, TPosition > TAreaEffector;
    typedef SPhysicsRayHit2D< T, TPosition > TRayHit;
    typedef SPhysicsContact2DRecord< T > TContactRecord;

    CTPhysicsWorld2D( void );
    ~CTPhysicsWorld2D();

    void Clear( void );

    void SetGravity( const TVector2& g ) { m_gravity = g; }
    const TVector2& GetGravity( void ) const { return m_gravity; }
    void SetSubStepCount( UInt32 n ) { m_subSteps = ( n > 0U ) ? n : 1U; }
    void SetVelocityIterations( UInt32 n ) { m_velIters = ( n > 0U ) ? n : 1U; }

    SPhysicsObjectId AddBody( const TBodyDesc& desc );
    bool RemoveBody( const SPhysicsObjectId& id );
    UInt32 GetBodyCount( void ) const;
    UInt32 GetBodySlotCount( void ) const { return static_cast< UInt32 >( m_alive.size() ); }
    bool IsBodyValid( const SPhysicsObjectId& id ) const;
    SPhysicsObjectId GetBodyIdAtSlot( UInt32 slotIdx ) const;

    TPosVector2 GetBodyPosition( const SPhysicsObjectId& id ) const;
    void SetBodyPosition( const SPhysicsObjectId& id, const TPosVector2& pos );
    T GetBodyAngle( const SPhysicsObjectId& id ) const;
    void SetBodyAngle( const SPhysicsObjectId& id, const T& angle );
    TVector2 GetBodyLinearVelocity( const SPhysicsObjectId& id ) const;
    void SetBodyLinearVelocity( const SPhysicsObjectId& id, const TVector2& v );
    T GetBodyAngularVelocity( const SPhysicsObjectId& id ) const;
    void SetBodyAngularVelocity( const SPhysicsObjectId& id, const T& w );
    void AddBodyForce( const SPhysicsObjectId& id, const TVector2& f );
    void AddBodyTorque( const SPhysicsObjectId& id, const T& tau );
    void AddBodyImpulse( const SPhysicsObjectId& id, const TVector2& imp );

    SPhysicsObjectId AddJoint( const TJointDesc& desc );
    bool RemoveJoint( const SPhysicsObjectId& id );
    UInt32 GetJointCount( void ) const;
    void SetJointTarget( const SPhysicsObjectId& id, const TVector2& targetPos );

    UInt32 AddAreaEffector( const TAreaEffector& eff );
    void ClearAreaEffectors( void );

    void Step( const T& dt );

    bool RayCast( const TPosVector2& origin,
                  const TVector2& dir,
                  const T& maxDist,
                  TRayHit& outHit,
                  UInt64 layerMask = 0xFFFFFFFFFFFFFFFFULL ) const;

    void OverlapCircle( const TPosVector2& center,
                        const T& radius,
                        GUCEF::vector< SPhysicsObjectId >& outBodies,
                        UInt64 layerMask = 0xFFFFFFFFFFFFFFFFULL ) const;

    const GUCEF::vector< TContactRecord >& GetStepContacts( void ) const { return m_stepContacts; }
    const GUCEF::vector< SPhysicsAreaEvent2DRecord >& GetAreaEvents( void ) const { return m_areaEvents; }

    bool WriteState( CORE::CDynamicBuffer& out ) const;
    bool ReadState( const CORE::CDynamicBuffer& in );
    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: internal 2D contact manifold record
    struct SManifold2D
    {
        UInt32 idxA;
        UInt32 idxB;
        TVector2 normal;
        TVector2 point;
        T penetration;
        T friction;
        T restitution;
    };

    // GUCEF_STRUCT_JUSTIFIED: internal 2D joint record
    struct SJointRecord2D
    {
        TJointDesc desc;
        UInt32 generation;
        T refAngle;
        bool alive;
    };

    static TVector2 Rotate2D( const TVector2& v, const T& angle );
    void SolvePairContacts( UInt32 idxA, UInt32 idxB, const T& h, GUCEF::vector< SManifold2D >& outManifolds );
    void SolveShapeVsSegment( UInt32 idxDyn,
                              UInt32 idxStat,
                              const TVector2& p0,
                              const TVector2& p1,
                              bool useGhosts,
                              const TVector2& ghostPrev,
                              const TVector2& ghostNext,
                              bool isOneWay,
                              const TVector2& oneWayNormal,
                              bool isSensor,
                              const T& fric,
                              const T& rest,
                              GUCEF::vector< SManifold2D >& outManifolds );
    void ApplyManifoldImpulse( const SManifold2D& m, const T& h );
    void SolveJoint( const SJointRecord2D& j, const T& h );

    TVector2 m_gravity;
    UInt32 m_subSteps;
    UInt32 m_velIters;
    UInt32 m_nextEffectorId;

    GUCEF::vector< TPosition > m_posX;
    GUCEF::vector< TPosition > m_posY;
    GUCEF::vector< T > m_angle;
    GUCEF::vector< T > m_vx;
    GUCEF::vector< T > m_vy;
    GUCEF::vector< T > m_omega;
    GUCEF::vector< T > m_invMass;
    GUCEF::vector< T > m_invInertia;
    GUCEF::vector< T > m_forceX;
    GUCEF::vector< T > m_forceY;
    GUCEF::vector< T > m_torque;
    GUCEF::vector< T > m_linDamp;
    GUCEF::vector< T > m_angDamp;
    GUCEF::vector< T > m_gravScale;
    GUCEF::vector< TPhysicsBodyType > m_bodyType;
    GUCEF::vector< UInt8 > m_fixedRot;
    GUCEF::vector< UInt8 > m_alive;
    GUCEF::vector< UInt32 > m_generation;
    GUCEF::vector< UInt64 > m_userIds;
    GUCEF::vector< TCollider2D > m_colliders;

    GUCEF::vector< SJointRecord2D > m_joints;
    GUCEF::vector< TAreaEffector > m_areaEffectors;
    GUCEF::vector< UInt64 > m_prevEffectorOverlaps;
    GUCEF::vector< UInt64 > m_currEffectorOverlaps;
    GUCEF::vector< TContactRecord > m_stepContacts;
    GUCEF::vector< SPhysicsAreaEvent2DRecord > m_areaEvents;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD2D_H ? */
