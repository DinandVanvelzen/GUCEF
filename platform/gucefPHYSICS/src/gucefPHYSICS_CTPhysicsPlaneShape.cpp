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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPHYSICS_CTPhysicsPlaneShape.h"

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
CTPhysicsPlaneShape< T >::CTPhysicsPlaneShape( void )
    : TBase( PHYSICSSHAPE_PLANE )
    , m_normal( TBase::TMathTraits::Zero(), TBase::TMathTraits::One(), TBase::TMathTraits::Zero() )
    , m_offset( TBase::TMathTraits::Zero() )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsPlaneShape< T >::CTPhysicsPlaneShape( const TVector3& normal, const T& offset )
    : TBase( PHYSICSSHAPE_PLANE )
    , m_normal( normal )
    , m_offset( offset )
{GUCEF_TRACE;

    RecomputeDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsPlaneShape< T >::CTPhysicsPlaneShape( const CTPhysicsPlaneShape& src )
    : TBase( src )
    , m_normal( src.m_normal )
    , m_offset( src.m_offset )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsPlaneShape< T >::~CTPhysicsPlaneShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsPlaneShape< T >&
CTPhysicsPlaneShape< T >::operator=( const CTPhysicsPlaneShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_normal = src.m_normal;
        m_offset = src.m_offset;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsPlaneShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    TVector3 unitNormal;
    if ( !m_normal.TryNormalize( unitNormal, TBase::TMathTraits::Zero() ) )
    {
        m_normal = TVector3( TBase::TMathTraits::Zero(), TBase::TMathTraits::One(), TBase::TMathTraits::Zero() );
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTPhysicsPlaneShape: Zero or invalid normal; defaulting to +Y" );
    }
    else
    {
        m_normal = unitNormal;
    }

    TBase::SetConvexRadius( TBase::TMathTraits::Zero() );
    TBase::SetLocalBounds( TAabb3() );
    typename TBase::TMassProps fallback;
    fallback.SetUnitSphereFallback();
    TBase::SetUnitMassProperties( fallback );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsPlaneShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsPlaneShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsPlaneShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsPlaneShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsPlaneShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;
    CORE::CDataNode* normalNode = domRootNode.FindOrAddChild( "normal", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == normalNode )
        return false;
    normalNode->SetName( "normal" );
    return m_normal.Serialize( *normalNode, settings ) &&
           TBase::WriteScalar( domRootNode, "offset", m_offset );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsPlaneShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                       const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* normalNode = domRootNode.FindChild( "normal" );
    if ( GUCEF_NULL == normalNode )
        return false;
    TVector3 parsedNormal;
    T parsedOffset = TBase::TMathTraits::Zero();
    if ( !parsedNormal.Deserialize( *normalNode, settings ) ||
         !TBase::ReadScalar( domRootNode, "offset", parsedOffset ) )
    {
        return false;
    }
    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;
    m_normal = parsedNormal;
    m_offset = parsedOffset;
    if ( !TBase::IsCookedDataCurrent() )
        RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsPlaneShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsPlaneShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsPlaneShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
