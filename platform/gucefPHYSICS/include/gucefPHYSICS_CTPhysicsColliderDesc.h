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

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H
#include "gucefPHYSICS_SPhysicsCollisionFilter.h"
#define GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H
#endif /* GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMATERIAL_H
#include "gucefPHYSICS_CTPhysicsMaterial.h"
#define GUCEF_PHYSICS_CTPHYSICSMATERIAL_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMATERIAL_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#include "gucefPHYSICS_CTPhysicsShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */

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
 *  Description of a collider attached to a rigid body (design §3.4, §4.3).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsColliderDesc
{
    public:

    typedef T TValue;
    typedef CTPhysicsShape< T > TShape;
    typedef typename TShape::TPhysicsShapePtr TPhysicsShapePtr;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef CTPhysicsMaterial< T > TMaterial;

    TPhysicsShapePtr m_shape;
    TTransform3 m_localTransform;
    TMaterial m_material;
    SPhysicsCollisionFilter m_filter;
    UInt32 m_flags;
    UInt64 m_userId;

    CTPhysicsColliderDesc( void );
    explicit CTPhysicsColliderDesc( const TPhysicsShapePtr& shape,
                                    const TTransform3& localTransform = TTransform3::Identity() );
    CTPhysicsColliderDesc( const CTPhysicsColliderDesc& src );
    ~CTPhysicsColliderDesc();

    CTPhysicsColliderDesc& operator=( const CTPhysicsColliderDesc& src );

    bool operator==( const CTPhysicsColliderDesc& other ) const;
    bool operator!=( const CTPhysicsColliderDesc& other ) const;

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

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsColliderDesc< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsColliderDesc< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsColliderDesc< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDERDESC_H ? */
