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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMaterial< T >::CTPhysicsMaterial( void )
    : m_friction()
    , m_restitution()
    , m_rollingResistance()
    , m_density()
    , m_userMaterialId( 0 )
    , m_frictionCombine( PHYSICSCOMBINE_GEOMETRIC_MEAN )
    , m_restitutionCombine( PHYSICSCOMBINE_MAXIMUM )
{GUCEF_TRACE;

    ResetToDefaults();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMaterial< T >::CTPhysicsMaterial( const CTPhysicsMaterial& src )
    : m_friction( src.m_friction )
    , m_restitution( src.m_restitution )
    , m_rollingResistance( src.m_rollingResistance )
    , m_density( src.m_density )
    , m_userMaterialId( src.m_userMaterialId )
    , m_frictionCombine( src.m_frictionCombine )
    , m_restitutionCombine( src.m_restitutionCombine )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMaterial< T >::~CTPhysicsMaterial()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMaterial< T >&
CTPhysicsMaterial< T >::operator=( const CTPhysicsMaterial& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_friction = src.m_friction;
        m_restitution = src.m_restitution;
        m_rollingResistance = src.m_rollingResistance;
        m_density = src.m_density;
        m_userMaterialId = src.m_userMaterialId;
        m_frictionCombine = src.m_frictionCombine;
        m_restitutionCombine = src.m_restitutionCombine;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::operator==( const CTPhysicsMaterial& other ) const
{GUCEF_TRACE;

    return m_friction == other.m_friction &&
           m_restitution == other.m_restitution &&
           m_rollingResistance == other.m_rollingResistance &&
           m_density == other.m_density &&
           m_userMaterialId == other.m_userMaterialId &&
           m_frictionCombine == other.m_frictionCombine &&
           m_restitutionCombine == other.m_restitutionCombine;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::operator!=( const CTPhysicsMaterial& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMaterial< T >::ResetToDefaults( void )
{GUCEF_TRACE;

    m_friction = TKindTraits::FromFloat64( 0.6 );
    m_restitution = TMathTraits::Zero();
    m_rollingResistance = TMathTraits::Zero();
    m_density = TMathTraits::FromInt32( 1000 );
    m_userMaterialId = 0;
    m_frictionCombine = PHYSICSCOMBINE_GEOMETRIC_MEAN;
    m_restitutionCombine = PHYSICSCOMBINE_MAXIMUM;
}

/*-------------------------------------------------------------------------*/

template < typename T >
TPhysicsCombineRule
CTPhysicsMaterial< T >::ResolveCombineRule( TPhysicsCombineRule ruleA, TPhysicsCombineRule ruleB )
{GUCEF_TRACE;

    return static_cast< Int32 >( ruleA ) >= static_cast< Int32 >( ruleB ) ? ruleA : ruleB;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTPhysicsMaterial< T >::CombineValues( const T& valueA, const T& valueB, TPhysicsCombineRule rule )
{GUCEF_TRACE;

    switch ( rule )
    {
        case PHYSICSCOMBINE_AVERAGE:
            return ( valueA + valueB ) * TMathTraits::Half();
        case PHYSICSCOMBINE_MINIMUM:
            return TMathTraits::Min( valueA, valueB );
        case PHYSICSCOMBINE_MULTIPLY:
            return valueA * valueB;
        case PHYSICSCOMBINE_MAXIMUM:
            return TMathTraits::Max( valueA, valueB );
        case PHYSICSCOMBINE_GEOMETRIC_MEAN:
        default:
        {
            const T product = valueA * valueB;
            if ( !( product > TMathTraits::Zero() ) )
                return TMathTraits::Zero();
            return TMathTraits::Sqrt( product );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTPhysicsMaterial< T >::CombineFriction( const CTPhysicsMaterial& matA, const CTPhysicsMaterial& matB )
{GUCEF_TRACE;

    const TPhysicsCombineRule rule = ResolveCombineRule( matA.m_frictionCombine, matB.m_frictionCombine );
    return CombineValues( matA.m_friction, matB.m_friction, rule );
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTPhysicsMaterial< T >::CombineRestitution( const CTPhysicsMaterial& matA, const CTPhysicsMaterial& matB )
{GUCEF_TRACE;

    const TPhysicsCombineRule rule = ResolveCombineRule( matA.m_restitutionCombine, matB.m_restitutionCombine );
    return CombineValues( matA.m_restitution, matB.m_restitution, rule );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    return node.SetAttribute( CORE::CString( "friction" ), MATH::ComponentToVariant( m_friction ), false ) &&
           node.SetAttribute( CORE::CString( "restitution" ), MATH::ComponentToVariant( m_restitution ), false ) &&
           node.SetAttribute( CORE::CString( "rollingResistance" ), MATH::ComponentToVariant( m_rollingResistance ), false ) &&
           node.SetAttribute( CORE::CString( "density" ), MATH::ComponentToVariant( m_density ), false ) &&
           node.SetAttribute( CORE::CString( "userMaterialId" ), m_userMaterialId ) &&
           node.SetAttribute( CORE::CString( "frictionCombine" ), static_cast< UInt32 >( m_frictionCombine ) ) &&
           node.SetAttribute( CORE::CString( "restitutionCombine" ), static_cast< UInt32 >( m_restitutionCombine ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMaterial< T >::Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    CTPhysicsMaterial parsed( *this );

    const CORE::CDataNode::TKeyValuePair* frictionAttr = node.GetAttribute( "friction" );
    const CORE::CDataNode::TKeyValuePair* restitutionAttr = node.GetAttribute( "restitution" );
    const CORE::CDataNode::TKeyValuePair* rollingAttr = node.GetAttribute( "rollingResistance" );
    const CORE::CDataNode::TKeyValuePair* densityAttr = node.GetAttribute( "density" );
    const CORE::CDataNode::TKeyValuePair* userIdAttr = node.GetAttribute( "userMaterialId" );
    const CORE::CDataNode::TKeyValuePair* frictionCombineAttr = node.GetAttribute( "frictionCombine" );
    const CORE::CDataNode::TKeyValuePair* restitutionCombineAttr = node.GetAttribute( "restitutionCombine" );

    if ( GUCEF_NULL != frictionAttr && !MATH::ComponentFromVariant( frictionAttr->second, parsed.m_friction ) )
        return false;
    if ( GUCEF_NULL != restitutionAttr && !MATH::ComponentFromVariant( restitutionAttr->second, parsed.m_restitution ) )
        return false;
    if ( GUCEF_NULL != rollingAttr && !MATH::ComponentFromVariant( rollingAttr->second, parsed.m_rollingResistance ) )
        return false;
    if ( GUCEF_NULL != densityAttr && !MATH::ComponentFromVariant( densityAttr->second, parsed.m_density ) )
        return false;
    if ( GUCEF_NULL != userIdAttr )
    {
        const UInt64 v = userIdAttr->second.AsUInt64( GUCEF_UINT64MAX );
        if ( v > GUCEF_UINT32MAX )
            return false;
        parsed.m_userMaterialId = static_cast< UInt32 >( v );
    }
    if ( GUCEF_NULL != frictionCombineAttr )
    {
        const UInt64 v = frictionCombineAttr->second.AsUInt64( GUCEF_UINT64MAX );
        if ( v > static_cast< UInt64 >( PHYSICSCOMBINE_MAXIMUM ) )
            return false;
        parsed.m_frictionCombine = static_cast< TPhysicsCombineRule >( v );
    }
    if ( GUCEF_NULL != restitutionCombineAttr )
    {
        const UInt64 v = restitutionCombineAttr->second.AsUInt64( GUCEF_UINT64MAX );
        if ( v > static_cast< UInt64 >( PHYSICSCOMBINE_MAXIMUM ) )
            return false;
        parsed.m_restitutionCombine = static_cast< TPhysicsCombineRule >( v );
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMaterial< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMaterial< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMaterial< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
