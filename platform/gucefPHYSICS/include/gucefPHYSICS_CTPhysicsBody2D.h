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

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY2D_H
#define GUCEF_PHYSICS_CTPHYSICSBODY2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_ETYPES_H
#include "gucefPHYSICS_ETypes.h"
#define GUCEF_PHYSICS_ETYPES_H
#endif /* GUCEF_PHYSICS_ETYPES_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H
#include "gucefPHYSICS_CTPhysicsCollider2D.h"
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: body descriptor for native CTPhysicsWorld2D (design §26.2)
template < typename T, typename TPosition = T >
struct SPhysicsBody2DDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector2D< T > TVector2;
    typedef MATH::CTVector2D< TPosition > TPosVector2;

    TPhysicsBodyType m_bodyType;
    TPosVector2 m_position;
    T m_angle;
    TVector2 m_linearVelocity;
    T m_angularVelocity;
    T m_linearDamping;
    T m_angularDamping;
    T m_gravityScale;
    bool m_fixedRotation;
    bool m_isBullet;
    UInt64 m_userId;
    CTPhysicsCollider2D< T > m_collider;

    SPhysicsBody2DDesc( TPhysicsBodyType bodyType = PHYSICSBODYTYPE_DYNAMIC )
        : m_bodyType( bodyType )
        , m_position()
        , m_angle( TMathTraits::Zero() )
        , m_linearVelocity()
        , m_angularVelocity( TMathTraits::Zero() )
        , m_linearDamping( TMathTraits::Zero() )
        , m_angularDamping( TMathTraits::Zero() )
        , m_gravityScale( TMathTraits::One() )
        , m_fixedRotation( false )
        , m_isBullet( false )
        , m_userId( 0ULL )
        , m_collider()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Lightweight caller-owned handle wrapper for a body in CTPhysicsWorld2D */
template < typename T, typename TPosition = T >
class CTPhysicsBody2D
{
    public:

    typedef MATH::CTVector2D< T > TVector2;
    typedef MATH::CTVector2D< TPosition > TPosVector2;

    CTPhysicsBody2D( void )
        : m_id( SPhysicsObjectId::Invalid() )
        , m_position()
        , m_angle( MATH::CTNumericTraits< T >::Zero() )
        , m_linearVelocity()
        , m_angularVelocity( MATH::CTNumericTraits< T >::Zero() )
    {
    }

    explicit CTPhysicsBody2D( const SPhysicsObjectId& id )
        : m_id( id )
        , m_position()
        , m_angle( MATH::CTNumericTraits< T >::Zero() )
        , m_linearVelocity()
        , m_angularVelocity( MATH::CTNumericTraits< T >::Zero() )
    {
    }

    const SPhysicsObjectId& GetId( void ) const { return m_id; }
    void SetId( const SPhysicsObjectId& id ) { m_id = id; }
    bool IsValid( void ) const { return m_id.IsValid(); }

    const TPosVector2& GetPosition( void ) const { return m_position; }
    void SetPosition( const TPosVector2& p ) { m_position = p; }
    const T& GetAngle( void ) const { return m_angle; }
    void SetAngle( const T& a ) { m_angle = a; }
    const TVector2& GetLinearVelocity( void ) const { return m_linearVelocity; }
    void SetLinearVelocity( const TVector2& v ) { m_linearVelocity = v; }
    const T& GetAngularVelocity( void ) const { return m_angularVelocity; }
    void SetAngularVelocity( const T& w ) { m_angularVelocity = w; }

    private:

    SPhysicsObjectId m_id;
    TPosVector2 m_position;
    T m_angle;
    TVector2 m_linearVelocity;
    T m_angularVelocity;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSBODY2D_H ? */
