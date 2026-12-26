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

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsCompoundShape.h"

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
CTPhysicsCompoundShape< T >::CTPhysicsCompoundShape( void )
    : TBase( PHYSICSSHAPE_COMPOUND )
    , m_children()
    , m_bvhNodes()
    , m_bvhPrimitives()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCompoundShape< T >::CTPhysicsCompoundShape( const GUCEF::vector< SChild >& children )
    : TBase( PHYSICSSHAPE_COMPOUND )
    , m_children()
    , m_bvhNodes()
    , m_bvhPrimitives()
{GUCEF_TRACE;

    SetChildren( children );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCompoundShape< T >::CTPhysicsCompoundShape( const CTPhysicsCompoundShape& src )
    : TBase( src )
    , m_children( src.m_children )
    , m_bvhNodes( src.m_bvhNodes )
    , m_bvhPrimitives( src.m_bvhPrimitives )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCompoundShape< T >::~CTPhysicsCompoundShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCompoundShape< T >&
CTPhysicsCompoundShape< T >::operator=( const CTPhysicsCompoundShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_children = src.m_children;
        m_bvhNodes = src.m_bvhNodes;
        m_bvhPrimitives = src.m_bvhPrimitives;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCompoundShape< T >::SetChildren( const GUCEF::vector< SChild >& children )
{GUCEF_TRACE;

    for ( size_t i = 0; i < children.size(); ++i )
    {
        if ( children[ i ].shape.IsNULL() )
            return false;
    }
    m_children = children;
    RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCompoundShape< T >::SupportsDynamicBody( void ) const
{GUCEF_TRACE;

    if ( m_children.empty() )
        return false;
    for ( size_t i = 0; i < m_children.size(); ++i )
    {
        if ( m_children[ i ].shape.IsNULL() || !m_children[ i ].shape->SupportsDynamicBody() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTPhysicsCompoundShape< T >::TAabb3
CTPhysicsCompoundShape< T >::TransformAabb( const TAabb3& localBounds, const TTransform3& transform )
{
    if ( localBounds.IsEmpty() )
        return TAabb3();
    TAabb3 result;
    for ( UInt32 c = 0; c < 8; ++c )
        result = result.ExpandedToInclude( transform.TransformPoint( localBounds.GetCorner( c ) ) );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCompoundShape< T >::BuildBvhRecursive( UInt32 begin, UInt32 end )
{
    const UInt32 nodeIndex = static_cast< UInt32 >( m_bvhNodes.size() );
    SBvhNode node;
    for ( UInt32 i = begin; i < end; ++i )
        node.bounds = node.bounds.Merged( m_children[ m_bvhPrimitives[ i ] ].localBounds );

    const UInt32 count = end - begin;
    if ( count <= 2 )
    {
        node.offset = begin;
        node.count = count;
        m_bvhNodes.push_back( node );
        return;
    }

    node.offset = 0;
    node.count = 0;
    m_bvhNodes.push_back( node );

    const TVector3 ext = node.bounds.GetExtents();
    const UInt32 axis = ext.GetMaxComponentIndex();

    /* Partition around midpoint along the longest extent axis (insertion sort for deterministic small arrays) */
    for ( UInt32 i = begin + 1; i < end; ++i )
    {
        const UInt32 key = m_bvhPrimitives[ i ];
        const T keyVal = m_children[ key ].localBounds.GetCentre().GetComponent( axis );
        UInt32 k = i;
        while ( k > begin && keyVal < m_children[ m_bvhPrimitives[ k - 1 ] ].localBounds.GetCentre().GetComponent( axis ) )
        {
            m_bvhPrimitives[ k ] = m_bvhPrimitives[ k - 1 ];
            --k;
        }
        m_bvhPrimitives[ k ] = key;
    }

    const UInt32 mid = begin + count / 2;
    BuildBvhRecursive( begin, mid );
    const UInt32 secondChildIndex = static_cast< UInt32 >( m_bvhNodes.size() );
    m_bvhNodes[ nodeIndex ].offset = secondChildIndex;
    BuildBvhRecursive( mid, end );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCompoundShape< T >::BuildChildBvh( void )
{GUCEF_TRACE;

    m_bvhNodes.clear();
    m_bvhPrimitives.clear();
    const UInt32 count = static_cast< UInt32 >( m_children.size() );
    if ( 0 == count )
        return;

    m_bvhPrimitives.reserve( count );
    for ( UInt32 i = 0; i < count; ++i )
        m_bvhPrimitives.push_back( i );

    BuildBvhRecursive( 0, count );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCompoundShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    TAabb3 totalBounds;
    GUCEF::vector< typename TBase::TMassProps > childProps;
    GUCEF::vector< TTransform3 > childTransforms;
    childProps.reserve( m_children.size() );
    childTransforms.reserve( m_children.size() );

    for ( size_t i = 0; i < m_children.size(); ++i )
    {
        if ( m_children[ i ].shape.IsNULL() )
            continue;
        m_children[ i ].localBounds = TransformAabb( m_children[ i ].shape->GetLocalBounds(), m_children[ i ].localTransform );
        totalBounds = totalBounds.Merged( m_children[ i ].localBounds );
        childProps.push_back( m_children[ i ].shape->GetUnitMassProperties() );
        childTransforms.push_back( m_children[ i ].localTransform );
    }

    TBase::SetConvexRadius( TBase::TMathTraits::Zero() );
    TBase::SetLocalBounds( totalBounds );
    BuildChildBvh();

    bool degenerate = false;
    TBase::SetUnitMassProperties( CMassPropertiesFunctions::CombineCompound< T >(
        childProps.empty() ? GUCEF_NULL : &childProps[ 0 ],
        childTransforms.empty() ? GUCEF_NULL : &childTransforms[ 0 ],
        static_cast< UInt32 >( childProps.size() ),
        &degenerate ) );

    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( degenerate )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsCompoundShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsCompoundShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsCompoundShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsCompoundShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCompoundShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    CORE::CDataNode* childrenNode = domRootNode.FindOrAddChild( "children", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == childrenNode )
        return false;
    childrenNode->SetName( "children" );

    for ( size_t i = 0; i < m_children.size(); ++i )
    {
        if ( m_children[ i ].shape.IsNULL() )
            return false;
        CORE::CDataNode* childNode = childrenNode->AddChild( "child", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == childNode )
            return false;

        CORE::CDataNode* xfNode = childNode->FindOrAddChild( "localTransform", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* shapeNode = childNode->FindOrAddChild( "shape", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == xfNode || GUCEF_NULL == shapeNode )
            return false;
        xfNode->SetName( "localTransform" );
        shapeNode->SetName( "shape" );
        if ( !m_children[ i ].localTransform.Serialize( *xfNode, settings ) ||
             !m_children[ i ].shape->Serialize( *shapeNode, settings ) )
        {
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsCompoundShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                          const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* childrenNode = domRootNode.FindChild( "children" );
    if ( GUCEF_NULL == childrenNode )
        return false;

    GUCEF::vector< SChild > parsedChildren;
    CORE::CDataNode::const_iterator it = childrenNode->ConstBegin();
    while ( it != childrenNode->ConstEnd() )
    {
        const CORE::CDataNode* childNode = ( *it );
        const CORE::CDataNode* xfNode = childNode->FindChild( "localTransform" );
        const CORE::CDataNode* shapeNode = childNode->FindChild( "shape" );
        if ( GUCEF_NULL == xfNode || GUCEF_NULL == shapeNode )
            return false;

        TTransform3 xf;
        if ( !xf.Deserialize( *xfNode, settings ) )
            return false;

        TPhysicsShapePtr childShape = TBase::CreateFromDataNode( *shapeNode, settings );
        if ( childShape.IsNULL() )
            return false;

        parsedChildren.push_back( SChild( childShape, xf ) );
        ++it;
    }

    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;

    m_children.swap( parsedChildren );
    if ( !TBase::IsCookedDataCurrent() )
    {
        RecomputeDerived();
    }
    else
    {
        const UInt32 savedVersion = TBase::GetCookedFormatVersion();
        const UInt32 savedFlags = TBase::GetFlags();
        const TAabb3 savedBounds = TBase::GetLocalBounds();
        const typename TBase::TMassProps savedMass = TBase::GetUnitMassProperties();
        for ( size_t i = 0; i < m_children.size(); ++i )
            m_children[ i ].localBounds = TransformAabb( m_children[ i ].shape->GetLocalBounds(), m_children[ i ].localTransform );
        BuildChildBvh();
        TBase::SetCookedFormatVersion( savedVersion );
        TBase::SetFlags( savedFlags );
        TBase::SetLocalBounds( savedBounds );
        TBase::SetUnitMassProperties( savedMass );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCompoundShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCompoundShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCompoundShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
