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

#include "gucefPHYSICS_CTPhysicsBoxShape.h"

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
CTPhysicsBoxShape< T >::CTPhysicsBoxShape( void )
    : TBase( PHYSICSSHAPE_BOX )
    , m_halfExtents( TBase::TKindTraits::FromFloat64( 0.5 ),
                     TBase::TKindTraits::FromFloat64( 0.5 ),
                     TBase::TKindTraits::FromFloat64( 0.5 ) )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsBoxShape< T >::CTPhysicsBoxShape( const TVector3& halfExtents, const T& convexRadius )
    : TBase( PHYSICSSHAPE_BOX )
    , m_halfExtents( halfExtents )
{GUCEF_TRACE;

    TBase::SetConvexRadius( convexRadius > TBase::TMathTraits::Zero() ? convexRadius : TBase::TMathTraits::Zero() );
    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsBoxShape< T >::CTPhysicsBoxShape( const CTPhysicsBoxShape& src )
    : TBase( src )
    , m_halfExtents( src.m_halfExtents )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsBoxShape< T >::~CTPhysicsBoxShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsBoxShape< T >&
CTPhysicsBoxShape< T >::operator=( const CTPhysicsBoxShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_halfExtents = src.m_halfExtents;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsBoxShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    const T zero = TBase::TMathTraits::Zero();
    const T hx = m_halfExtents.x > zero ? m_halfExtents.x : zero;
    const T hy = m_halfExtents.y > zero ? m_halfExtents.y : zero;
    const T hz = m_halfExtents.z > zero ? m_halfExtents.z : zero;
    TBase::SetLocalBounds( TAabb3( TPoint3( -hx, -hy, -hz ), TPoint3( hx, hy, hz ) ) );

    bool degenerate = false;
    TBase::SetUnitMassProperties( CMassPropertiesFunctions::ComputeBox< T >( m_halfExtents, TBase::TMathTraits::One(), &degenerate ) );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( degenerate )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsBoxShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsBoxShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsBoxShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsBoxShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsBoxShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                   const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;
    CORE::CDataNode* heNode = domRootNode.FindOrAddChild( "halfExtents", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == heNode )
        return false;
    heNode->SetName( "halfExtents" );
    return m_halfExtents.Serialize( *heNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsBoxShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* heNode = domRootNode.FindChild( "halfExtents" );
    if ( GUCEF_NULL == heNode )
        return false;
    TVector3 parsedHe;
    if ( !parsedHe.Deserialize( *heNode, settings ) )
        return false;
    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;
    m_halfExtents = parsedHe;
    if ( !TBase::IsCookedDataCurrent() )
        RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsBoxShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsBoxShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsBoxShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
