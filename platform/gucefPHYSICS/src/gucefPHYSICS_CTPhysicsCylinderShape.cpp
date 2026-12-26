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

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsCylinderShape.h"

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
CTPhysicsCylinderShape< T >::CTPhysicsCylinderShape( void )
    : TBase( PHYSICSSHAPE_CYLINDER )
    , m_radius( TBase::TKindTraits::FromFloat64( 0.5 ) )
    , m_halfHeight( TBase::TKindTraits::FromFloat64( 0.5 ) )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCylinderShape< T >::CTPhysicsCylinderShape( const T& radius, const T& halfHeight, const T& convexRadius )
    : TBase( PHYSICSSHAPE_CYLINDER )
    , m_radius( radius )
    , m_halfHeight( halfHeight )
{GUCEF_TRACE;

    TBase::SetConvexRadius( convexRadius > TBase::TMathTraits::Zero() ? convexRadius : TBase::TMathTraits::Zero() );
    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCylinderShape< T >::CTPhysicsCylinderShape( const CTPhysicsCylinderShape& src )
    : TBase( src )
    , m_radius( src.m_radius )
    , m_halfHeight( src.m_halfHeight )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCylinderShape< T >::~CTPhysicsCylinderShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCylinderShape< T >&
CTPhysicsCylinderShape< T >::operator=( const CTPhysicsCylinderShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_radius = src.m_radius;
        m_halfHeight = src.m_halfHeight;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCylinderShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    const T zero = TBase::TMathTraits::Zero();
    const T r = m_radius > zero ? m_radius : zero;
    const T hh = m_halfHeight > zero ? m_halfHeight : zero;
    TBase::SetLocalBounds( TAabb3( TPoint3( -r, -hh, -r ), TPoint3( r, hh, r ) ) );

    bool degenerate = false;
    TBase::SetUnitMassProperties( CMassPropertiesFunctions::ComputeCylinder< T >( m_radius, m_halfHeight, TBase::TMathTraits::One(), &degenerate ) );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( degenerate )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsCylinderShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsCylinderShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsCylinderShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsCylinderShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCylinderShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    return TBase::SerializeBase( domRootNode, settings ) &&
           TBase::WriteScalar( domRootNode, "radius", m_radius ) &&
           TBase::WriteScalar( domRootNode, "halfHeight", m_halfHeight );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCylinderShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                          const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    T parsedRadius = TBase::TMathTraits::Zero();
    T parsedHalfHeight = TBase::TMathTraits::Zero();
    if ( !TBase::ReadScalar( domRootNode, "radius", parsedRadius ) ||
         !TBase::ReadScalar( domRootNode, "halfHeight", parsedHalfHeight ) )
    {
        return false;
    }
    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;
    m_radius = parsedRadius;
    m_halfHeight = parsedHalfHeight;
    if ( !TBase::IsCookedDataCurrent() )
        RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCylinderShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCylinderShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCylinderShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
