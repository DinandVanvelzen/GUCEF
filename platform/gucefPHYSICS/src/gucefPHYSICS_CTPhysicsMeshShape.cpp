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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#include "gucefPHYSICS_CTPhysicsMeshShape.h"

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
CTPhysicsMeshShape< T >::CTPhysicsMeshShape( void )
    : TBase( PHYSICSSHAPE_MESH )
    , m_vertices()
    , m_indices()
    , m_activeEdgeFlags()
    , m_bvhNodes()
    , m_bvhPrimitives()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMeshShape< T >::CTPhysicsMeshShape( const GUCEF::vector< TPoint3 >& vertices,
                                             const GUCEF::vector< UInt32 >& indices )
    : TBase( PHYSICSSHAPE_MESH )
    , m_vertices()
    , m_indices()
    , m_activeEdgeFlags()
    , m_bvhNodes()
    , m_bvhPrimitives()
{GUCEF_TRACE;

    SetMeshData( vertices, indices );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMeshShape< T >::CTPhysicsMeshShape( const CTPhysicsMeshShape& src )
    : TBase( src )
    , m_vertices( src.m_vertices )
    , m_indices( src.m_indices )
    , m_activeEdgeFlags( src.m_activeEdgeFlags )
    , m_bvhNodes( src.m_bvhNodes )
    , m_bvhPrimitives( src.m_bvhPrimitives )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMeshShape< T >::~CTPhysicsMeshShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsMeshShape< T >&
CTPhysicsMeshShape< T >::operator=( const CTPhysicsMeshShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_vertices = src.m_vertices;
        m_indices = src.m_indices;
        m_activeEdgeFlags = src.m_activeEdgeFlags;
        m_bvhNodes = src.m_bvhNodes;
        m_bvhPrimitives = src.m_bvhPrimitives;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMeshShape< T >::SetMeshData( const GUCEF::vector< TPoint3 >& vertices,
                                      const GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    if ( 0 != ( indices.size() % 3 ) )
        return false;
    const UInt32 vCount = static_cast< UInt32 >( vertices.size() );
    for ( size_t i = 0; i < indices.size(); ++i )
    {
        if ( indices[ i ] >= vCount )
            return false;
    }

    m_vertices = vertices;
    m_indices = indices;
    RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt8
CTPhysicsMeshShape< T >::GetTriangleActiveEdgeFlags( UInt32 triangleIndex ) const
{
    if ( triangleIndex >= m_activeEdgeFlags.size() )
        return 0;
    return m_activeEdgeFlags[ triangleIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMeshShape< T >::IsEdgeActive( UInt32 triangleIndex, UInt32 edgeIndex ) const
{
    if ( triangleIndex >= m_activeEdgeFlags.size() || edgeIndex >= 3 )
        return false;
    return 0 != ( m_activeEdgeFlags[ triangleIndex ] & static_cast< UInt8 >( 1u << edgeIndex ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMeshShape< T >::EdgeRefLess( const SEdgeRef& a, const SEdgeRef& b )
{
    if ( a.vMin != b.vMin )
        return a.vMin < b.vMin;
    if ( a.vMax != b.vMax )
        return a.vMax < b.vMax;
    if ( a.triangle != b.triangle )
        return a.triangle < b.triangle;
    return a.edgeIndex < b.edgeIndex;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMeshShape< T >::SortEdgeRefs( GUCEF::vector< SEdgeRef >& edges )
{
    /* Iterative in-place heapsort for deterministic ordering without std::sort */
    const size_t n = edges.size();
    if ( n < 2 )
        return;

    for ( size_t start = n / 2; start > 0; --start )
    {
        size_t root = start - 1;
        while ( true )
        {
            const size_t left = 2 * root + 1;
            if ( left >= n )
                break;
            size_t swapIdx = root;
            if ( EdgeRefLess( edges[ swapIdx ], edges[ left ] ) )
                swapIdx = left;
            const size_t right = left + 1;
            if ( right < n && EdgeRefLess( edges[ swapIdx ], edges[ right ] ) )
                swapIdx = right;
            if ( swapIdx == root )
                break;
            const SEdgeRef tmp = edges[ root ];
            edges[ root ] = edges[ swapIdx ];
            edges[ swapIdx ] = tmp;
            root = swapIdx;
        }
    }

    for ( size_t end = n; end > 1; --end )
    {
        const size_t last = end - 1;
        const SEdgeRef tmp = edges[ 0 ];
        edges[ 0 ] = edges[ last ];
        edges[ last ] = tmp;

        size_t root = 0;
        while ( true )
        {
            const size_t left = 2 * root + 1;
            if ( left >= last )
                break;
            size_t swapIdx = root;
            if ( EdgeRefLess( edges[ swapIdx ], edges[ left ] ) )
                swapIdx = left;
            const size_t right = left + 1;
            if ( right < last && EdgeRefLess( edges[ swapIdx ], edges[ right ] ) )
                swapIdx = right;
            if ( swapIdx == root )
                break;
            const SEdgeRef sTmp = edges[ root ];
            edges[ root ] = edges[ swapIdx ];
            edges[ swapIdx ] = sTmp;
            root = swapIdx;
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMeshShape< T >::BuildBvhInternal( void )
{GUCEF_TRACE;

    m_bvhNodes.clear();
    m_bvhPrimitives.clear();
    const UInt32 triCount = GetTriangleCount();
    if ( 0 == triCount || m_vertices.empty() )
        return;

    /* Build using GEOMETRY::CTMeshBvh< Float64 > so Float32, Float64 and TFixed32_32 share identical topology */
    typedef CTPhysicsKindTraits< T > TTraits;
    GEOMETRY::CTTriangleMesh< Float64 > geoMesh;
    geoMesh.Reserve( static_cast< UInt32 >( m_vertices.size() ), triCount );
    for ( size_t v = 0; v < m_vertices.size(); ++v )
    {
        geoMesh.AddVertex( MATH::CTPoint3D< Float64 >( TTraits::ToFloat64( m_vertices[ v ].x ),
                                                       TTraits::ToFloat64( m_vertices[ v ].y ),
                                                       TTraits::ToFloat64( m_vertices[ v ].z ) ) );
    }
    for ( UInt32 t = 0; t < triCount; ++t )
    {
        geoMesh.AddTriangle( m_indices[ 3 * static_cast< size_t >( t ) ],
                             m_indices[ 3 * static_cast< size_t >( t ) + 1 ],
                             m_indices[ 3 * static_cast< size_t >( t ) + 2 ] );
    }

    GEOMETRY::CTMeshBvh< Float64 > geoBvh;
    if ( !geoBvh.Build( geoMesh ) )
        return;

    const UInt32 nodeCount = geoBvh.GetNodeCount();
    m_bvhNodes.resize( nodeCount );
    for ( UInt32 i = 0; i < nodeCount; ++i )
    {
        const GEOMETRY::CTMeshBvh< Float64 >::SNode& srcNode = geoBvh.GetNode( i );
        m_bvhNodes[ i ].offset = srcNode.offset;
        m_bvhNodes[ i ].count = srcNode.count;
    }

    const UInt32 primCount = geoBvh.GetPrimitiveCount();
    m_bvhPrimitives.resize( primCount );
    for ( UInt32 i = 0; i < primCount; ++i )
        m_bvhPrimitives[ i ] = geoBvh.GetPrimitive( i );

    RefitBvhBoundsBottomUp();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMeshShape< T >::RefitBvhBoundsBottomUp( void )
{GUCEF_TRACE;

    for ( size_t n = m_bvhNodes.size(); n > 0; --n )
    {
        SBvhNode& node = m_bvhNodes[ n - 1 ];
        if ( node.count > 0 )
        {
            TAabb3 bounds;
            for ( UInt32 i = 0; i < node.count; ++i )
            {
                const UInt32 tri = m_bvhPrimitives[ node.offset + i ];
                const size_t base = 3 * static_cast< size_t >( tri );
                bounds = bounds.ExpandedToInclude( m_vertices[ m_indices[ base ] ] );
                bounds = bounds.ExpandedToInclude( m_vertices[ m_indices[ base + 1 ] ] );
                bounds = bounds.ExpandedToInclude( m_vertices[ m_indices[ base + 2 ] ] );
            }
            node.bounds = bounds;
        }
        else if ( n < m_bvhNodes.size() && node.offset < m_bvhNodes.size() )
        {
            node.bounds = m_bvhNodes[ n ].bounds.Merged( m_bvhNodes[ node.offset ].bounds );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMeshShape< T >::ComputeActiveEdgeFlags( void )
{GUCEF_TRACE;

    const UInt32 triCount = GetTriangleCount();
    m_activeEdgeFlags.assign( triCount, 0 );
    if ( 0 == triCount || m_vertices.empty() )
        return;

    typedef CTPhysicsKindTraits< T > TTraits;
    GUCEF::vector< MATH::CTVector3D< Float64 > > normals( triCount );
    GUCEF::vector< MATH::CTPoint3D< Float64 > > centroids( triCount );

    for ( UInt32 t = 0; t < triCount; ++t )
    {
        const size_t base = 3 * static_cast< size_t >( t );
        const TPoint3& p0 = m_vertices[ m_indices[ base ] ];
        const TPoint3& p1 = m_vertices[ m_indices[ base + 1 ] ];
        const TPoint3& p2 = m_vertices[ m_indices[ base + 2 ] ];
        const MATH::CTVector3D< Float64 > a( TTraits::ToFloat64( p0.x ), TTraits::ToFloat64( p0.y ), TTraits::ToFloat64( p0.z ) );
        const MATH::CTVector3D< Float64 > b( TTraits::ToFloat64( p1.x ), TTraits::ToFloat64( p1.y ), TTraits::ToFloat64( p1.z ) );
        const MATH::CTVector3D< Float64 > c( TTraits::ToFloat64( p2.x ), TTraits::ToFloat64( p2.y ), TTraits::ToFloat64( p2.z ) );
        centroids[ t ] = MATH::CTPoint3D< Float64 >( ( a.x + b.x + c.x ) / 3.0,
                                                     ( a.y + b.y + c.y ) / 3.0,
                                                     ( a.z + b.z + c.z ) / 3.0 );
        const MATH::CTVector3D< Float64 > cr = ( b - a ).Cross( c - a );
        const Float64 len = cr.GetLength();
        if ( len > 0.0 )
            normals[ t ] = cr / len;
    }

    GUCEF::vector< SEdgeRef > edges;
    edges.reserve( 3 * static_cast< size_t >( triCount ) );
    for ( UInt32 t = 0; t < triCount; ++t )
    {
        const size_t base = 3 * static_cast< size_t >( t );
        for ( UInt8 e = 0; e < 3; ++e )
        {
            const UInt32 u = m_indices[ base + e ];
            const UInt32 v = m_indices[ base + ( ( e + 1 ) % 3 ) ];
            SEdgeRef ref;
            ref.vMin = u < v ? u : v;
            ref.vMax = u < v ? v : u;
            ref.triangle = t;
            ref.edgeIndex = e;
            edges.push_back( ref );
        }
    }

    SortEdgeRefs( edges );

    const Float64 coplanarCos = 0.999;
    const Float64 concaveTol = 1e-6;
    size_t i = 0;
    while ( i < edges.size() )
    {
        size_t j = i + 1;
        while ( j < edges.size() &&
                edges[ j ].vMin == edges[ i ].vMin &&
                edges[ j ].vMax == edges[ i ].vMax )
        {
            ++j;
        }

        const size_t sharedCount = j - i;
        if ( 2 != sharedCount )
        {
            /* Boundary or non-manifold edge: active */
            for ( size_t k = i; k < j; ++k )
                m_activeEdgeFlags[ edges[ k ].triangle ] |= static_cast< UInt8 >( 1u << edges[ k ].edgeIndex );
        }
        else
        {
            const UInt32 tA = edges[ i ].triangle;
            const UInt32 tB = edges[ i + 1 ].triangle;
            const MATH::CTVector3D< Float64 >& nA = normals[ tA ];
            const MATH::CTVector3D< Float64 >& nB = normals[ tB ];
            const Float64 dot = nA.Dot( nB );
            if ( dot < coplanarCos )
            {
                const TPoint3& pEdge = m_vertices[ edges[ i ].vMin ];
                const MATH::CTPoint3D< Float64 > ep( TTraits::ToFloat64( pEdge.x ),
                                                     TTraits::ToFloat64( pEdge.y ),
                                                     TTraits::ToFloat64( pEdge.z ) );
                const Float64 sideB = ( centroids[ tB ] - ep ).Dot( nA );
                /* Convex edge: centroid of B lies strictly behind A's plane */
                if ( sideB < -concaveTol )
                {
                    m_activeEdgeFlags[ tA ] |= static_cast< UInt8 >( 1u << edges[ i ].edgeIndex );
                    m_activeEdgeFlags[ tB ] |= static_cast< UInt8 >( 1u << edges[ i + 1 ].edgeIndex );
                }
            }
        }
        i = j;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsMeshShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    if ( !m_vertices.empty() )
        TBase::SetLocalBounds( TAabb3::FromPoints( &m_vertices[ 0 ], static_cast< UInt32 >( m_vertices.size() ) ) );
    else
        TBase::SetLocalBounds( TAabb3() );

    BuildBvhInternal();
    ComputeActiveEdgeFlags();

    typename TBase::TMassProps fallback;
    fallback.SetUnitSphereFallback();
    TBase::SetUnitMassProperties( fallback );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );

    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA | PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED;
    if ( 0 == GetTriangleCount() )
    {
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTPhysicsMeshShape: Mesh has zero triangles" );
    }
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsMeshShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsMeshShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsMeshShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsMeshShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMeshShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                    const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    CORE::CDataNode* vertsNode = domRootNode.FindOrAddChild( "vertices", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == vertsNode )
        return false;
    vertsNode->SetName( "vertices" );
    for ( size_t i = 0; i < m_vertices.size(); ++i )
    {
        CORE::CDataNode* ptNode = vertsNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == ptNode || !m_vertices[ i ].Serialize( *ptNode, settings ) )
            return false;
    }

    CORE::CString idxText;
    for ( size_t i = 0; i < m_indices.size(); ++i )
    {
        if ( i > 0 )
            idxText += ",";
        idxText += CORE::UInt32ToString( m_indices[ i ] );
    }
    if ( !domRootNode.SetAttribute( CORE::CString( "indices" ), idxText ) )
        return false;

    CORE::CString edgeText;
    for ( size_t i = 0; i < m_activeEdgeFlags.size(); ++i )
    {
        if ( i > 0 )
            edgeText += ",";
        edgeText += CORE::UInt32ToString( static_cast< UInt32 >( m_activeEdgeFlags[ i ] ) );
    }
    return domRootNode.SetAttribute( CORE::CString( "activeEdgeFlags" ), edgeText );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsMeshShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* vertsNode = domRootNode.FindChild( "vertices" );
    const CORE::CDataNode::TKeyValuePair* idxAttr = domRootNode.GetAttribute( "indices" );
    if ( GUCEF_NULL == vertsNode || GUCEF_NULL == idxAttr )
        return false;

    GUCEF::vector< TPoint3 > parsedVerts;
    CORE::CDataNode::const_iterator it = vertsNode->ConstBegin();
    while ( it != vertsNode->ConstEnd() )
    {
        TPoint3 pt;
        if ( !pt.Deserialize( *( *it ), settings ) )
            return false;
        parsedVerts.push_back( pt );
        ++it;
    }

    GUCEF::vector< UInt32 > parsedIndices;
    const CORE::CString idxStr = idxAttr->second.AsString();
    if ( !idxStr.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector parts = idxStr.ParseElements( ',', false );
        if ( 0 != ( parts.size() % 3 ) )
            return false;
        parsedIndices.reserve( parts.size() );
        for ( size_t i = 0; i < parts.size(); ++i )
        {
            const UInt32 idx = CORE::StringToUInt32( parts[ i ], GUCEF_UINT32MAX );
            if ( idx >= parsedVerts.size() )
                return false;
            parsedIndices.push_back( idx );
        }
    }

    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;

    m_vertices.swap( parsedVerts );
    m_indices.swap( parsedIndices );

    const UInt32 savedVersion = TBase::GetCookedFormatVersion();
    const bool needRecook = !TBase::IsCookedDataCurrent();
    if ( needRecook )
    {
        RecomputeDerived();
    }
    else
    {
        const UInt32 savedFlags = TBase::GetFlags();
        const TAabb3 savedBounds = TBase::GetLocalBounds();
        BuildBvhInternal();
        const CORE::CDataNode::TKeyValuePair* edgeAttr = domRootNode.GetAttribute( "activeEdgeFlags" );
        const UInt32 triCount = GetTriangleCount();
        bool loadedEdges = false;
        if ( GUCEF_NULL != edgeAttr && 0 != ( savedFlags & PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED ) )
        {
            const CORE::CString edgeStr = edgeAttr->second.AsString();
            if ( 0 == triCount && edgeStr.IsNULLOrEmpty() )
            {
                m_activeEdgeFlags.clear();
                loadedEdges = true;
            }
            else if ( !edgeStr.IsNULLOrEmpty() )
            {
                const CORE::CString::StringVector eParts = edgeStr.ParseElements( ',', false );
                if ( eParts.size() == triCount )
                {
                    m_activeEdgeFlags.resize( triCount );
                    for ( size_t i = 0; i < triCount; ++i )
                        m_activeEdgeFlags[ i ] = static_cast< UInt8 >( CORE::StringToUInt32( eParts[ i ], EDGEFLAG_ALL ) & EDGEFLAG_ALL );
                    loadedEdges = true;
                }
            }
        }
        if ( !loadedEdges )
            ComputeActiveEdgeFlags();

        TBase::SetCookedFormatVersion( savedVersion );
        TBase::SetFlags( savedFlags | PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED );
        TBase::SetLocalBounds( savedBounds );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMeshShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMeshShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsMeshShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
