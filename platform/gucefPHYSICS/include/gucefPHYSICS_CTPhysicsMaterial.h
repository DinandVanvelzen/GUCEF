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

#ifndef GUCEF_PHYSICS_CTPHYSICSMATERIAL_H
#define GUCEF_PHYSICS_CTPHYSICSMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Surface and bulk material properties for a physics collider (design §5.4).
 *  Defaults: friction 0.6, restitution 0, rollingResistance 0, density 1000 kg/m^3,
 *  userMaterialId 0, frictionCombine geometric mean, restitutionCombine maximum.
 *  Pair combine rule precedence: MAX > MULTIPLY > MIN > AVERAGE > GEOMETRIC_MEAN.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsMaterial
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;

    T m_friction;
    T m_restitution;
    T m_rollingResistance;
    T m_density;
    UInt32 m_userMaterialId;
    TPhysicsCombineRule m_frictionCombine;
    TPhysicsCombineRule m_restitutionCombine;

    CTPhysicsMaterial( void );
    CTPhysicsMaterial( const CTPhysicsMaterial& src );
    ~CTPhysicsMaterial();

    CTPhysicsMaterial& operator=( const CTPhysicsMaterial& src );

    bool operator==( const CTPhysicsMaterial& other ) const;
    bool operator!=( const CTPhysicsMaterial& other ) const;

    /** Resets all fields to design §5.4 defaults */
    void ResetToDefaults( void );

    /** Returns the winning combine rule (higher enumerator value wins: MAX > MULTIPLY > MIN > AVERAGE > GEOMETRIC_MEAN) */
    static TPhysicsCombineRule ResolveCombineRule( TPhysicsCombineRule ruleA, TPhysicsCombineRule ruleB );

    /** Combines two scalar values under the given combine rule */
    static T CombineValues( const T& valueA, const T& valueB, TPhysicsCombineRule rule );

    /** Combines friction of two materials using the higher-precedence friction combine rule */
    static T CombineFriction( const CTPhysicsMaterial& matA, const CTPhysicsMaterial& matB );

    /** Combines restitution of two materials using the higher-precedence restitution combine rule */
    static T CombineRestitution( const CTPhysicsMaterial& matA, const CTPhysicsMaterial& matB );

    /** DataNode serialization */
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

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMaterial< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMaterial< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMaterial< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSMATERIAL_H ? */
