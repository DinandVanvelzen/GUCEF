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

#include "gucefPHYSICS_CTPhysicsSphereShape.h"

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
CTPhysicsSphereShape< T >::CTPhysicsSphereShape( void )
    : TBase( PHYSICSSHAPE_SPHERE )
    , m_radius( TBase::TMathTraits::One() )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsSphereShape< T >::CTPhysicsSphereShape( const T& radius )
    : TBase( PHYSICSSHAPE_SPHERE )
    , m_radius( radius )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsSphereShape< T >::CTPhysicsSphereShape( const CTPhysicsSphereShape& src )
    : TBase( src )
    , m_radius( src.m_radius )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsSphereShape< T >::~CTPhysicsSphereShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsSphereShape< T >&
CTPhysicsSphereShape< T >::operator=( const CTPhysicsSphereShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_radius = src.m_radius;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsSphereShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    const T r = m_radius > TBase::TMathTraits::Zero() ? m_radius : TBase::TMathTraits::Zero();
    TBase::SetConvexRadius( r );
    TBase::SetLocalBounds( TAabb3( TPoint3( -r, -r, -r ), TPoint3( r, r, r ) ) );

    bool degenerate = false;
    TBase::SetUnitMassProperties( CMassPropertiesFunctions::ComputeSphere< T >( m_radius, TBase::TMathTraits::One(), &degenerate ) );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( degenerate )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsSphereShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsSphereShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsSphereShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsSphereShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsSphereShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    return TBase::SerializeBase( domRootNode, settings ) &&
           TBase::WriteScalar( domRootNode, "radius", m_radius );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsSphereShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    T parsedRadius = TBase::TMathTraits::Zero();
    if ( !TBase::ReadScalar( domRootNode, "radius", parsedRadius ) )
        return false;
    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;
    m_radius = parsedRadius;
    if ( !TBase::IsCookedDataCurrent() )
        RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsSphereShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsSphereShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsSphereShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
