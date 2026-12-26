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

#ifndef GUCEF_PHYSICS_CTMASSPROPERTIES_H
#define GUCEF_PHYSICS_CTMASSPROPERTIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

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
namespace CORE {
class CDataNode;
class CDataNodeSerializableSettings;
}
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Rigid-body mass properties in the body/shape local frame (design §5.3):
 *  mass, centreOfMass, 3x3 inertia tensor about the centre of mass, principal
 *  inertia diagonal, and principalRotation (body frame to principal frame).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTMassProperties
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTMatrix3D< T > TMatrix3;
    typedef MATH::CTQuaternion< T > TQuaternion;

    T m_mass;
    TVector3 m_centreOfMass;
    TMatrix3 m_inertia;
    TVector3 m_principalInertia;
    TQuaternion m_principalRotation;

    CTMassProperties( void );
    CTMassProperties( const CTMassProperties& src );
    ~CTMassProperties();

    CTMassProperties& operator=( const CTMassProperties& src );

    bool operator==( const CTMassProperties& other ) const;
    bool operator!=( const CTMassProperties& other ) const;

    /** Resets to unit mass, zero COM and unit-sphere inertia (2/5 * I) */
    void SetUnitSphereFallback( void );

    /** True when mass > 0, all components are finite, and principal inertia is non-negative */
    bool IsValid( void ) const;

    /** Scales mass, inertia and principal inertia by 'density' (returns false without modifying if density <= 0) */
    bool ScaleByDensity( const T& density );

    /** Returns a copy scaled by 'density' */
    CTMassProperties ScaledByDensity( const T& density ) const;

    /** Recomputes principalInertia and principalRotation from m_inertia using Float64 Jacobi eigendecomposition */
    bool UpdatePrincipalFrame( void );

    /** DataNode serialization (exact round-trip for floats and exact decimal strings for fixed point) */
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

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTMassProperties< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTMassProperties< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTMassProperties< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTMASSPROPERTIES_H ? */
