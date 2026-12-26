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

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H
#include "gucefPHYSICS_CTPhysicsColliderDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runtime collider record owned by a body (first collider inline, overflow in world pool)
 *  per design §3.4 and §4.3.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsCollider
{
    public:

    typedef T TValue;
    typedef CTPhysicsShape< T > TShape;
    typedef typename TShape::TPhysicsShapePtr TPhysicsShapePtr;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef CTPhysicsMaterial< T > TMaterial;
    typedef MATH::CTVector3D< T > TVector3;

    SPhysicsObjectId m_colliderId;
    SPhysicsObjectId m_bodyId;
    TPhysicsShapePtr m_shape;
    TTransform3 m_localTransform;
    TMaterial m_material;
    SPhysicsCollisionFilter m_filter;
    UInt32 m_flags;
    UInt64 m_userId;
    UInt32 m_broadphaseProxyKey;
    bool m_active;

    CTPhysicsCollider( void );
    CTPhysicsCollider( const CTPhysicsCollider& src );
    ~CTPhysicsCollider();

    CTPhysicsCollider& operator=( const CTPhysicsCollider& src );

    void Reset( void );
    void InitFromDesc( const SPhysicsObjectId& colliderId,
                       const SPhysicsObjectId& bodyId,
                       const CTPhysicsColliderDesc< T >& desc );

    bool IsSensor( void ) const { return 0 != ( m_flags & PHYSICSCOLLIDER_SENSOR ) || 0 != ( m_filter.flags & PHYSICSCOLLIDER_SENSOR ); }
    bool IsDisabled( void ) const { return !m_active || 0 != ( m_flags & PHYSICSCOLLIDER_DISABLED ) || 0 != ( m_filter.flags & PHYSICSCOLLIDER_DISABLED ); }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCollider< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCollider< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCollider< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDER_H ? */
