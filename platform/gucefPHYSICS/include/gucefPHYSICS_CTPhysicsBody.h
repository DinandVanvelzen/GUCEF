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

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY_H
#define GUCEF_PHYSICS_CTPHYSICSBODY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTGEOSPACE_H
#include "gucefGEOMETRY_CTGeoSpace.h"
#define GUCEF_GEOMETRY_CTGEOSPACE_H
#endif /* GUCEF_GEOMETRY_CTGEOSPACE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H
#include "gucefPHYSICS_CTPhysicsCollider.h"
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#include "gucefPHYSICS_CTPhysicsBodyDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODYDESC_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H
#include "gucefPHYSICS_CTPhysicsBodyReplicationState.h"
#define GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H ? */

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

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Rigid-body node deriving from GEOMETRY::CTGeoSpace< TPosition > (design §3.4, §3.5, §4.3).
 *  Owned by the caller; registered with at most one CTPhysicsWorld at a time.
 *  Its destructor removes it from the world automatically.
 *  Stores the first collider inline; additional colliders live in the world's overflow collider pool.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsBody : public GEOMETRY::CTGeoSpace< TPosition >
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef GEOMETRY::CTGeoSpace< TPosition > TSpace;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTMassProperties< T > TMassProps;
    typedef CTPhysicsCollider< T > TCollider;
    typedef CTPhysicsColliderDesc< T > TColliderDesc;

    enum { InvalidSolverSet = GUCEF_UINT32MAX };

    CTPhysicsBody( void );
    explicit CTPhysicsBody( const typename TSpace::TTransform& localTransform );
    virtual ~CTPhysicsBody() GUCEF_VIRTUAL_OVERRIDE;

    /*---- Registration & identity ----*/

    SPhysicsObjectId GetId( void ) const { return m_id; }
    TWorld* GetWorld( void ) const { return m_world; }
    bool IsInWorld( void ) const { return GUCEF_NULL != m_world && m_id.IsValid(); }
    TPhysicsBodyType GetBodyType( void ) const { return m_bodyType; }

    UInt64 GetUserId( void ) const { return m_userId; }
    void SetUserId( UInt64 userId ) { m_userId = userId; }

    UInt32 GetSolverSetIndex( void ) const;

    /*---- Colliders ----*/

    TPhysicsResult AddCollider( const TColliderDesc& desc, SPhysicsObjectId* outColliderId = GUCEF_NULL );
    TPhysicsResult RemoveCollider( const SPhysicsObjectId& colliderId );
    UInt32 GetColliderCount( void ) const;
    const TCollider* GetCollider( UInt32 index ) const;

    /*---- Transform & motion ----*/

    TPhysicsResult SetTransform( const TTransform& simSpaceTransform );
    TTransform GetTransform( void ) const;

    TPhysicsResult SetLinearVelocity( const TVector3& velocity );
    TVector3 GetLinearVelocity( void ) const;

    TPhysicsResult SetAngularVelocity( const TVector3& angularVelocity );
    TVector3 GetAngularVelocity( void ) const;

    TPhysicsResult AddForce( const TVector3& force );
    TPhysicsResult AddTorque( const TVector3& torque );
    TPhysicsResult AddImpulse( const TVector3& impulse );
    TPhysicsResult AddImpulseAtPoint( const TVector3& impulse, const TPosPoint3& simSpacePoint );

    TPhysicsResult SetKinematicTarget( const TTransform& targetTransform, const T& timeStep );

    /*---- Mass & dynamics settings ----*/

    TPhysicsResult SetMassProperties( const TMassProps& massProperties );
    TMassProps GetMassProperties( void ) const;

    TPhysicsResult SetDofMask( UInt32 dofMask );
    UInt32 GetDofMask( void ) const;

    TPhysicsResult SetGravityScale( const T& gravityScale );
    T GetGravityScale( void ) const;

    TPhysicsResult SetLinearDamping( const T& damping );
    T GetLinearDamping( void ) const;

    TPhysicsResult SetAngularDamping( const T& damping );
    T GetAngularDamping( void ) const;

    TPhysicsResult SetFlags( UInt32 flags );
    UInt32 GetFlags( void ) const;

    TPhysicsResult SetMotionQuality( TPhysicsMotionQuality motionQuality );
    TPhysicsMotionQuality GetMotionQuality( void ) const;

    TPhysicsResult SetEnabled( bool enabled );
    bool IsEnabled( void ) const;

    TPhysicsResult WakeUp( void );
    TPhysicsResult PutToSleep( void );
    bool IsSleeping( void ) const;

    /*---- Replication hooks (design §14.5) ----*/

    TPhysicsResult SetAuthority( TPhysicsAuthority authority );
    TPhysicsAuthority GetAuthority( void ) const;

    TPhysicsResult GetReplicationState( CTPhysicsBodyReplicationState< T, TPosition >& outState ) const;
    TPhysicsResult ApplyReplicationState( const CTPhysicsBodyReplicationState< T, TPosition >& state,
                                          TPhysicsReplicationApplyMode mode,
                                          const T& correctionAlpha = CTPhysicsKindTraits< T >::FromFloat64( 0.25 ) );

    protected:

    /** Intrusive CGeoSpace hook: queues a teleport/sync-in when modified outside world sync-out */
    virtual void OnWorldPlacementInvalidated( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CTPhysicsWorld< T, TPosition >;

    void AttachToWorld( TWorld* world, const SPhysicsObjectId& id, TPhysicsBodyType bodyType, UInt64 userId );
    void DetachFromWorld( void );

    CTPhysicsBody( const CTPhysicsBody& src );
    CTPhysicsBody& operator=( const CTPhysicsBody& src );

    TWorld* m_world;
    SPhysicsObjectId m_id;
    TPhysicsBodyType m_bodyType;
    UInt64 m_userId;
    bool m_hasInlineCollider;
    TCollider m_inlineCollider;
    GUCEF::vector< UInt32 > m_overflowColliderIndices;
    TTransform m_kinematicTarget;
    TVector3 m_kinematicTargetLinearVelocity;
    TVector3 m_kinematicTargetAngularVelocity;
    bool m_hasKinematicTarget;
    typename TSpace::TTransform m_lastKinematicNodeTransform;
    bool m_hasLastKinematicNodeTransform;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBody< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSBODY_H ? */
