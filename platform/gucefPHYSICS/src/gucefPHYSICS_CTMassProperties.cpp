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

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTMassProperties.h"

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
CTMassProperties< T >::CTMassProperties( void )
    : m_mass( TMathTraits::One() )
    , m_centreOfMass()
    , m_inertia( TMatrix3::Identity() )
    , m_principalInertia( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() )
    , m_principalRotation()
{GUCEF_TRACE;

    SetUnitSphereFallback();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >::CTMassProperties( const CTMassProperties& src )
    : m_mass( src.m_mass )
    , m_centreOfMass( src.m_centreOfMass )
    , m_inertia( src.m_inertia )
    , m_principalInertia( src.m_principalInertia )
    , m_principalRotation( src.m_principalRotation )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >::~CTMassProperties()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >&
CTMassProperties< T >::operator=( const CTMassProperties& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_mass = src.m_mass;
        m_centreOfMass = src.m_centreOfMass;
        m_inertia = src.m_inertia;
        m_principalInertia = src.m_principalInertia;
        m_principalRotation = src.m_principalRotation;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::operator==( const CTMassProperties& other ) const
{GUCEF_TRACE;

    return m_mass == other.m_mass &&
           m_centreOfMass == other.m_centreOfMass &&
           m_inertia == other.m_inertia &&
           m_principalInertia == other.m_principalInertia &&
           m_principalRotation == other.m_principalRotation;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::operator!=( const CTMassProperties& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMassProperties< T >::SetUnitSphereFallback( void )
{GUCEF_TRACE;

    const T diag = TKindTraits::FromFloat64( 0.4 );
    m_mass = TMathTraits::One();
    m_centreOfMass = TVector3();
    m_inertia = TMatrix3::Scale( TVector3( diag, diag, diag ) );
    m_principalInertia = TVector3( diag, diag, diag );
    m_principalRotation = TQuaternion::Identity();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::IsValid( void ) const
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    if ( !TMathTraits::IsFinite( m_mass ) || !( m_mass > zero ) )
        return false;
    if ( !m_centreOfMass.IsFinite() || !m_inertia.IsFinite() || !m_principalInertia.IsFinite() || !m_principalRotation.IsFinite() )
        return false;
    if ( m_principalInertia.x < zero || m_principalInertia.y < zero || m_principalInertia.z < zero )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::ScaleByDensity( const T& density )
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    if ( !TMathTraits::IsFinite( density ) || !( density > zero ) )
        return false;
    m_mass = m_mass * density;
    m_inertia = m_inertia * density;
    m_principalInertia = m_principalInertia * density;
    return IsValid();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CTMassProperties< T >::ScaledByDensity( const T& density ) const
{GUCEF_TRACE;

    CTMassProperties result( *this );
    result.ScaleByDensity( density );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::UpdatePrincipalFrame( void )
{GUCEF_TRACE;

    MATH::CTMatrix3D< Float64 > inertia64;
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            inertia64( r, c ) = TKindTraits::ToFloat64( m_inertia( r, c ) );
    }

    MATH::CTVector3D< Float64 > principal64;
    MATH::CTQuaternion< Float64 > rot64;
    if ( !CMassPropertiesFunctions::ComputePrincipalFrameFloat64( inertia64, principal64, rot64 ) )
        return false;

    m_principalInertia = TVector3( TKindTraits::FromFloat64( principal64.x ),
                                   TKindTraits::FromFloat64( principal64.y ),
                                   TKindTraits::FromFloat64( principal64.z ) );
    m_principalRotation = TQuaternion::FromXYZW( TKindTraits::FromFloat64( rot64.x ),
                                                 TKindTraits::FromFloat64( rot64.y ),
                                                 TKindTraits::FromFloat64( rot64.z ),
                                                 TKindTraits::FromFloat64( rot64.w ) );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !node.SetAttribute( CORE::CString( "mass" ), MATH::ComponentToVariant( m_mass ), false ) )
        return false;

    CORE::CDataNode* comNode = node.FindOrAddChild( "centreOfMass", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* inertiaNode = node.FindOrAddChild( "inertia", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* principalNode = node.FindOrAddChild( "principalInertia", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* rotNode = node.FindOrAddChild( "principalRotation", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == comNode || GUCEF_NULL == inertiaNode || GUCEF_NULL == principalNode || GUCEF_NULL == rotNode )
        return false;

    comNode->SetName( "centreOfMass" );
    inertiaNode->SetName( "inertia" );
    principalNode->SetName( "principalInertia" );
    rotNode->SetName( "principalRotation" );

    return m_centreOfMass.Serialize( *comNode, settings ) &&
           m_inertia.Serialize( *inertiaNode, settings ) &&
           m_principalInertia.Serialize( *principalNode, settings ) &&
           m_principalRotation.Serialize( *rotNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMassProperties< T >::Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* massAttr = node.GetAttribute( "mass" );
    const CORE::CDataNode* comNode = node.FindChild( "centreOfMass" );
    const CORE::CDataNode* inertiaNode = node.FindChild( "inertia" );
    const CORE::CDataNode* principalNode = node.FindChild( "principalInertia" );
    const CORE::CDataNode* rotNode = node.FindChild( "principalRotation" );
    if ( GUCEF_NULL == massAttr || GUCEF_NULL == comNode || GUCEF_NULL == inertiaNode ||
         GUCEF_NULL == principalNode || GUCEF_NULL == rotNode )
    {
        return false;
    }

    CTMassProperties parsed;
    if ( !MATH::ComponentFromVariant( massAttr->second, parsed.m_mass ) ||
         !parsed.m_centreOfMass.Deserialize( *comNode, settings ) ||
         !parsed.m_inertia.Deserialize( *inertiaNode, settings ) ||
         !parsed.m_principalInertia.Deserialize( *principalNode, settings ) ||
         !parsed.m_principalRotation.Deserialize( *rotNode, settings ) )
    {
        return false;
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTMassProperties< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTMassProperties< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTMassProperties< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
