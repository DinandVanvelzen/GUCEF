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

#include "gucefPHYSICS_CTPhysicsMutableCompoundShape.h"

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
CTPhysicsMutableCompoundShape< T >::CTPhysicsMutableCompoundShape( void )
    : TBase( PHYSICSSHAPE_MUTABLE_COMPOUND )
    , m_children()
    , m_bvhNodes()
    , m_bvhPrimitives()
    , m_boundsDirty( false )
    , m_topologyDirty( false )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMutableCompoundShape< T >::CTPhysicsMutableCompoundShape( const GUCEF::vector< SChild >& children )
    : TBase( PHYSICSSHAPE_MUTABLE_COMPOUND )
    , m_children()
    , m_bvhNodes()
    , m_bvhPrimitives()
    , m_boundsDirty( false )
    , m_topologyDirty( false )
    , m_revision( 0 )
{GUCEF_TRACE;

    for ( size_t i = 0; i < children.size(); ++i )
    {
        if ( !children[ i ].shape.IsNULL() )
            m_children.push_back( children[ i ] );
    }
    RebuildDerived();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMutableCompoundShape< T >::CTPhysicsMutableCompoundShape( const CTPhysicsMutableCompoundShape& src )
    : TBase( src )
    , m_children( src.m_children )
    , m_bvhNodes( src.m_bvhNodes )
    , m_bvhPrimitives( src.m_bvhPrimitives )
    , m_boundsDirty( src.m_boundsDirty )
    , m_topologyDirty( src.m_topologyDirty )
    , m_revision( src.m_revision )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMutableCompoundShape< T >::~CTPhysicsMutableCompoundShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMutableCompoundShape< T >&
CTPhysicsMutableCompoundShape< T >::operator=( const CTPhysicsMutableCompoundShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_children = src.m_children;
        m_bvhNodes = src.m_bvhNodes;
        m_bvhPrimitives = src.m_bvhPrimitives;
        m_boundsDirty = src.m_boundsDirty;
        m_topologyDirty = src.m_topologyDirty;
        m_revision = src.m_revision;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTPhysicsMutableCompoundShape< T >::AddChild( const TPhysicsShapePtr& shape, const TTransform3& localTransform )
{GUCEF_TRACE;

    if ( shape.IsNULL() )
        return GUCEF_UINT32MAX;

    SChild child( shape, localTransform );
    child.localBounds = TransformAabb( shape->GetLocalBounds(), localTransform );
    const UInt32 index = static_cast< UInt32 >( m_children.size() );
    m_children.push_back( child );
    m_topologyDirty = true;
    m_boundsDirty = true;
    return index;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMutableCompoundShape< T >::RemoveChild( UInt32 index )
{GUCEF_TRACE;

    if ( index >= static_cast< UInt32 >( m_children.size() ) )
        return false;

    m_children.erase( m_children.begin() + static_cast< ptrdiff_t >( index ) );
    m_topologyDirty = true;
    m_boundsDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMutableCompoundShape< T >::ModifyChildTransform( UInt32 index, const TTransform3& localTransform )
{GUCEF_TRACE;

    if ( index >= static_cast< UInt32 >( m_children.size() ) )
        return false;

    m_children[ index ].localTransform = localTransform;
    if ( !m_children[ index ].shape.IsNULL() )
        m_children[ index ].localBounds = TransformAabb( m_children[ index ].shape->GetLocalBounds(), localTransform );
    m_boundsDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMutableCompoundShape< T >::ClearChildren( void )
{GUCEF_TRACE;

    m_children.clear();
    m_bvhNodes.clear();
    m_bvhPrimitives.clear();
    m_topologyDirty = true;
    m_boundsDirty = true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTPhysicsMutableCompoundShape< T >::TAabb3
CTPhysicsMutableCompoundShape< T >::TransformAabb( const TAabb3& localBounds, const TTransform3& transform )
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
CTPhysicsMutableCompoundShape< T >::BuildBvhRecursive( UInt32 begin, UInt32 end )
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
CTPhysicsMutableCompoundShape< T >::BuildChildBvh( void )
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
typename CTPhysicsMutableCompoundShape< T >::TAabb3
CTPhysicsMutableCompoundShape< T >::RefitBvhRecursive( UInt32 nodeIndex )
{
    SBvhNode& node = m_bvhNodes[ nodeIndex ];
    if ( node.count > 0 )
    {
        TAabb3 merged;
        for ( UInt32 i = 0; i < node.count; ++i )
            merged = merged.Merged( m_children[ m_bvhPrimitives[ node.offset + i ] ].localBounds );
        node.bounds = merged;
        return merged;
    }

    const TAabb3 leftBounds = RefitBvhRecursive( nodeIndex + 1 );
    const TAabb3 rightBounds = RefitBvhRecursive( node.offset );
    node.bounds = leftBounds.Merged( rightBounds );
    return node.bounds;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMutableCompoundShape< T >::RecomputeMassAndBounds( void )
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
        totalBounds = totalBounds.Merged( m_children[ i ].localBounds );
        childProps.push_back( m_children[ i ].shape->GetUnitMassProperties() );
        childTransforms.push_back( m_children[ i ].localTransform );
    }

    TBase::SetConvexRadius( TBase::TMathTraits::Zero() );
    TBase::SetLocalBounds( totalBounds );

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
void
CTPhysicsMutableCompoundShape< T >::CommitChanges( void )
{GUCEF_TRACE;

    if ( !m_boundsDirty && !m_topologyDirty )
        return;

    if ( m_topologyDirty || m_bvhNodes.empty() )
        BuildChildBvh();
    else
        RefitBvhRecursive( 0 );

    RecomputeMassAndBounds();
    m_topologyDirty = false;
    m_boundsDirty = false;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMutableCompoundShape< T >::RebuildDerived( void )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_children.size(); ++i )
    {
        if ( !m_children[ i ].shape.IsNULL() )
            m_children[ i ].localBounds = TransformAabb( m_children[ i ].shape->GetLocalBounds(), m_children[ i ].localTransform );
    }
    BuildChildBvh();
    RecomputeMassAndBounds();
    m_topologyDirty = false;
    m_boundsDirty = false;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMutableCompoundShape< T >::SupportsDynamicBody( void ) const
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
CORE::CICloneable*
CTPhysicsMutableCompoundShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsMutableCompoundShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsMutableCompoundShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsMutableCompoundShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMutableCompoundShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                                const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    if ( !domRootNode.SetAttribute( CORE::CString( "revision" ), m_revision ) )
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
CTPhysicsMutableCompoundShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                                  const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* childrenNode = domRootNode.FindChild( "children" );
    if ( GUCEF_NULL == childrenNode )
        return false;

    UInt32 parsedRevision = 0;
    if ( domRootNode.IsAttribute( "revision" ) && !TBase::ReadUInt32( domRootNode, "revision", parsedRevision ) )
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
    RebuildDerived();
    m_revision = parsedRevision;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
