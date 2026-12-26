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

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#define GUCEF_PHYSICS_CTPHYSICSBODYDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTMASSPROPERTIES_H
#include "gucefPHYSICS_CTMassProperties.h"
#define GUCEF_PHYSICS_CTMASSPROPERTIES_H
#endif /* GUCEF_PHYSICS_CTMASSPROPERTIES_H ? */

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
 *  Body creation description for CTPhysicsWorld::AddBody (design §3.4, §4.3, §6.12).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsBodyDesc
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTMassProperties< T > TMassProps;
    typedef CTPhysicsColliderDesc< T > TColliderDesc;

    TPhysicsBodyType m_bodyType;
    TTransform m_initialTransform;
    bool m_useNodeTransform;
    TVector3 m_linearVelocity;
    TVector3 m_angularVelocity;
    T m_linearDamping;
    T m_angularDamping;
    T m_gravityScale;
    UInt32 m_dofMask;
    TPhysicsMotionQuality m_motionQuality;
    UInt32 m_flags;
    TPhysicsAuthority m_authority;
    bool m_overrideMassProperties;
    TMassProps m_massProperties;
    UInt64 m_userId;
    GUCEF::vector< TColliderDesc > m_colliders;

    CTPhysicsBodyDesc( void );
    explicit CTPhysicsBodyDesc( TPhysicsBodyType bodyType );
    CTPhysicsBodyDesc( const CTPhysicsBodyDesc& src );
    ~CTPhysicsBodyDesc();

    CTPhysicsBodyDesc& operator=( const CTPhysicsBodyDesc& src );

    void AddCollider( const TColliderDesc& colliderDesc );
    void ResetToDefaults( void );

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
    bool Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const;
    bool Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSBODYDESC_H ? */
