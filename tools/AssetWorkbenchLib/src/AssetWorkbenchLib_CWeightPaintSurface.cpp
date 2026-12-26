/*
 *  AssetWorkbenchLib: the surface the weight paint brush works on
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

#include <algorithm>

#include "AssetWorkbenchLib_CWeightPaintSurface.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CWeightPaintSurface::WeldTolerance = 1e-5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A skew direction for the sweep of the weld: few vertices of a regular model share their place along it, as they do along an axis */
const Float64 SweepX = 1.0;
const Float64 SweepY = 0.7548776662;
const Float64 SweepZ = 0.5698402910;
const Float64 SweepLength = 1.3796;

/** A vertex and its place along the sweep */
struct SSwept
{
    Float64 along;
    UInt32 vertex;
    bool operator<( const SSwept& o ) const
    {
        return along < o.along || ( !( o.along < along ) && vertex < o.vertex );
    }
};

UInt32
FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 vertex )
{
    while ( parent[ vertex ] != vertex )
    {
        parent[ vertex ] = parent[ parent[ vertex ] ];
        vertex = parent[ vertex ];
    }
    return vertex;
}

/** Collects the welded vertices of the triangles of a box that lie within the radius */
struct SBallVisitor
{
    const CWeightPaintSurface::TMesh* mesh;
    CWeightPaintSurface::TPoint centre;
    Float32 radius;
    UInt32* stamps;
    UInt32 stamp;
    UInt32* welds;
    Float32* distances;
    UInt32 count;

    bool Visit( UInt32 triangle )
    {
        for ( UInt32 e=0; e<3; ++e )
        {
            const UInt32 v = mesh->indices[ 3 * (size_t) triangle + e ];
            if ( stamps[ v ] == stamp )
                continue;
            stamps[ v ] = stamp;
            const Float32 distance = ( mesh->vertices[ v ] - centre ).GetLength();
            if ( distance < radius )
            {
                welds[ count ] = v;
                distances[ count ] = distance;
                ++count;
            }
        }
        return true;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWeightPaintSurface::CWeightPaintSurface( void )
    : m_meshIndex( 0 )
    , m_spans()
    , m_positions()
    , m_indices()
    , m_weldOf()
    , m_weldStart()
    , m_weldVertices()
    , m_rest()
    , m_mesh()
    , m_bvh()
    , m_geodesic()
    , m_queryWelds()
    , m_queryDistances()
    , m_stamps()
    , m_stamp( 0 )
    , m_queryCount( 0 )
    , m_size( 0.0f )
    , m_built( false )
    , m_posed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSurface::Clear( void )
{GUCEF_TRACE;

    m_geodesic.Clear();
    m_bvh.Clear();
    m_mesh.Clear();
    m_spans.clear();
    m_positions.clear();
    m_indices.clear();
    m_weldOf.clear();
    m_weldStart.clear();
    m_weldVertices.clear();
    m_rest.clear();
    m_queryWelds.clear();
    m_queryDistances.clear();
    m_stamps.clear();
    m_stamp = 0;
    m_queryCount = 0;
    m_size = 0.0f;
    m_built = false;
    m_posed = false;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::Capture( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    if ( mesh >= (UInt32) scene.m_meshes.size() )
    {
        problem = "the scene has no such mesh";
        return false;
    }
    m_meshIndex = mesh;
    const ASSETCONVERTER::CAssetMesh& source = scene.m_meshes[ mesh ];
    size_t vertexCount = 0;
    size_t indexCount = 0;
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        vertexCount += source.subMeshes[ s ].GetVertexCount();
        indexCount += source.subMeshes[ s ].m_indices.size();
    }
    if ( 0 == vertexCount || 0 == indexCount )
    {
        problem = "the mesh has no triangles";
        return false;
    }
    m_positions.reserve( vertexCount * 3 );
    m_indices.reserve( indexCount );
    UInt32 first = 0;
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = source.subMeshes[ s ];
        SSpan span;
        span.first = first;
        span.count = subMesh.GetVertexCount();
        span.paintable = subMesh.IsSkinned();
        m_spans.push_back( span );
        m_positions.insert( m_positions.end(), subMesh.m_positions.begin(), subMesh.m_positions.begin() + (size_t) span.count * 3 );
        for ( size_t t=0; t+2<subMesh.m_indices.size(); t+=3 )
        {
            if ( subMesh.m_indices[ t ] >= span.count || subMesh.m_indices[ t + 1 ] >= span.count || subMesh.m_indices[ t + 2 ] >= span.count )
                continue;
            m_indices.push_back( first + subMesh.m_indices[ t ] );
            m_indices.push_back( first + subMesh.m_indices[ t + 1 ] );
            m_indices.push_back( first + subMesh.m_indices[ t + 2 ] );
        }
        first += span.count;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::Build( CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 count = (UInt32) ( m_positions.size() / 3 );
    if ( 0 == count )
    {
        problem = "no geometry was captured";
        return false;
    }
    // sweep along a skew direction: every pair within the tolerance is linked; a group welds into its vertex of lowest index
    GUCEF::vector< SSwept > swept( count );
    GUCEF::vector< UInt32 > parent( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32* p = &m_positions[ (size_t) i * 3 ];
        swept[ i ].along = SweepX * p[ 0 ] + SweepY * p[ 1 ] + SweepZ * p[ 2 ];
        swept[ i ].vertex = i;
        parent[ i ] = i;
    }
    std::sort( swept.begin(), swept.end() );
    const Float32 squared = WeldTolerance * WeldTolerance;
    const Float64 reach = WeldTolerance * SweepLength;
    for ( UInt32 k=1; k<count; ++k )
    {
        const UInt32 v = swept[ k ].vertex;
        const Float32* p = &m_positions[ (size_t) v * 3 ];
        for ( UInt32 j=k; j>0; --j )
        {
            if ( reach < swept[ k ].along - swept[ j - 1 ].along )
                break;
            const UInt32 u = swept[ j - 1 ].vertex;
            const Float32* q = &m_positions[ (size_t) u * 3 ];
            const Float32 dx = p[ 0 ] - q[ 0 ], dy = p[ 1 ] - q[ 1 ], dz = p[ 2 ] - q[ 2 ];
            if ( squared < dx*dx + dy*dy + dz*dz )
                continue;
            const UInt32 ru = FindRoot( parent, u );
            const UInt32 rv = FindRoot( parent, v );
            if ( ru < rv )
                parent[ rv ] = ru;
            else if ( rv < ru )
                parent[ ru ] = rv;
        }
    }
    GUCEF::vector< SSwept >().swap( swept );
    // the roots in index order are the welded vertices
    GUCEF::vector< UInt32 > order( count, 0 );
    m_weldOf.resize( count );
    m_mesh.Clear();
    for ( UInt32 v=0; v<count; ++v )
    {
        const UInt32 root = FindRoot( parent, v );
        if ( root == v )
        {
            order[ v ] = (UInt32) m_mesh.vertices.size();
            m_mesh.vertices.push_back( TPoint( m_positions[ (size_t) v * 3 ], m_positions[ (size_t) v * 3 + 1 ], m_positions[ (size_t) v * 3 + 2 ] ) );
        }
        m_weldOf[ v ] = root;
    }
    for ( UInt32 v=0; v<count; ++v )
        m_weldOf[ v ] = order[ m_weldOf[ v ] ];
    const UInt32 weldCount = (UInt32) m_mesh.vertices.size();
    m_weldStart.assign( (size_t) weldCount + 1, 0 );
    for ( UInt32 v=0; v<count; ++v )
        ++m_weldStart[ m_weldOf[ v ] + 1 ];
    for ( UInt32 w=0; w<weldCount; ++w )
        m_weldStart[ w + 1 ] += m_weldStart[ w ];
    m_weldVertices.resize( count );
    GUCEF::vector< UInt32 > fill( m_weldStart.begin(), m_weldStart.end() - 1 );
    for ( UInt32 v=0; v<count; ++v )
        m_weldVertices[ fill[ m_weldOf[ v ] ]++ ] = v;
    m_mesh.indices.reserve( m_indices.size() );
    for ( size_t t=0; t+2<m_indices.size(); t+=3 )
    {
        const UInt32 a = m_weldOf[ m_indices[ t ] ];
        const UInt32 b = m_weldOf[ m_indices[ t + 1 ] ];
        const UInt32 c = m_weldOf[ m_indices[ t + 2 ] ];
        if ( a == b || b == c || c == a )
            continue;
        m_mesh.indices.push_back( a );
        m_mesh.indices.push_back( b );
        m_mesh.indices.push_back( c );
    }
    GUCEF::vector< Float32 >().swap( m_positions );
    GUCEF::vector< UInt32 >().swap( m_indices );
    if ( m_mesh.indices.empty() || !m_bvh.Build( m_mesh ) || !m_geodesic.Build( m_mesh ) )
    {
        problem = "the surface of the mesh cannot be built";
        return false;
    }
    m_rest = m_mesh.vertices;
    m_queryWelds.assign( weldCount, 0 );
    m_queryDistances.assign( weldCount, 0.0f );
    m_stamps.assign( weldCount, 0 );
    m_stamp = 0;
    m_size = m_bvh.GetBounds().GetExtents().GetLength();
    m_built = true;
    m_posed = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::IsBuilt( void ) const
{GUCEF_TRACE;

    return m_built;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetMeshIndex( void ) const
{GUCEF_TRACE;

    return m_meshIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_weldOf.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return m_mesh.GetTriangleCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetWeldCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mesh.vertices.size();
}

/*-------------------------------------------------------------------------*/

const CWeightPaintSurface::TSpanVector&
CWeightPaintSurface::GetSpans( void ) const
{GUCEF_TRACE;

    return m_spans;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::IsPaintable( UInt32 vertex ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_spans.size(); ++s )
        if ( vertex >= m_spans[ s ].first && vertex - m_spans[ s ].first < m_spans[ s ].count )
            return m_spans[ s ].paintable;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetWeldOf( UInt32 vertex ) const
{GUCEF_TRACE;

    return m_weldOf[ vertex ];
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetWeldVertexCount( UInt32 weld ) const
{GUCEF_TRACE;

    return m_weldStart[ weld + 1 ] - m_weldStart[ weld ];
}

/*-------------------------------------------------------------------------*/

const UInt32*
CWeightPaintSurface::GetWeldVertices( UInt32 weld ) const
{GUCEF_TRACE;

    return &m_weldVertices[ m_weldStart[ weld ] ];
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetTriangleWeld( UInt32 triangle, UInt32 corner ) const
{GUCEF_TRACE;

    return m_mesh.indices[ 3 * (size_t) triangle + corner ];
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetNeighbourCount( UInt32 weld ) const
{GUCEF_TRACE;

    return m_geodesic.GetNeighbourCount( weld );
}

/*-------------------------------------------------------------------------*/

const UInt32*
CWeightPaintSurface::GetNeighbours( UInt32 weld ) const
{GUCEF_TRACE;

    return m_geodesic.GetNeighbours( weld );
}

/*-------------------------------------------------------------------------*/

const CWeightPaintSurface::TPoint&
CWeightPaintSurface::GetRestPosition( UInt32 weld ) const
{GUCEF_TRACE;

    return m_rest[ weld ];
}

/*-------------------------------------------------------------------------*/

const CWeightPaintSurface::TPoint&
CWeightPaintSurface::GetPosition( UInt32 weld ) const
{GUCEF_TRACE;

    return m_mesh.vertices[ weld ];
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSurface::SetPosition( UInt32 weld, const TPoint& position )
{GUCEF_TRACE;

    m_mesh.vertices[ weld ] = position;
    m_posed = true;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSurface::Refit( void )
{GUCEF_TRACE;

    if ( m_built )
        m_bvh.Refit();
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSurface::ResetPositions( void )
{GUCEF_TRACE;

    if ( !m_posed )
        return;
    for ( size_t w=0; w<m_rest.size(); ++w )
        m_mesh.vertices[ w ] = m_rest[ w ];
    m_posed = false;
    Refit();
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::IsPosed( void ) const
{GUCEF_TRACE;

    return m_posed;
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintSurface::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::Pick( const TRay& ray, SHit& hit ) const
{GUCEF_TRACE;

    if ( !m_built )
        return false;
    TBvh::TRayHit result;
    if ( !m_bvh.RayCast( ray, MATH::CTNumericTraits< Float32 >::Max(), result ) )
        return false;
    hit.triangle = (UInt32) result.featureIndex;
    hit.point = result.point;
    TVector unit;
    hit.normal = result.normal.TryNormalize( unit, 0.0f ) ? unit : result.normal;
    if ( hit.normal.Dot( ray.direction.AsVector() ) > 0.0f )
        hit.normal = -hit.normal;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSurface::FindNearest( const TPoint& near, SHit& hit ) const
{GUCEF_TRACE;

    if ( !m_built )
        return false;
    TBvh::TClosestPoint closest;
    if ( !m_bvh.GetClosestPoint( near, MATH::CTNumericTraits< Float32 >::Max(), closest ) )
        return false;
    hit.triangle = closest.triangle;
    hit.point = closest.point;
    hit.normal = m_bvh.GetFaceNormal( closest.triangle );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::Query( const SHit& hit, Float32 radius, bool alongSurface )
{GUCEF_TRACE;

    m_queryCount = 0;
    if ( !m_built || hit.triangle >= m_mesh.GetTriangleCount() || !( radius > 0.0f ) )
        return 0;
    if ( alongSurface )
    {
        m_geodesic.ComputeFromSurfacePoint( hit.triangle, hit.point, radius );
        const UInt32 touched = m_geodesic.GetTouchedCount();
        for ( UInt32 i=0; i<touched; ++i )
        {
            const UInt32 w = m_geodesic.GetTouched( i );
            if ( !m_geodesic.IsReached( w ) || !( m_geodesic.GetDistance( w ) < radius ) )
                continue;
            m_queryWelds[ m_queryCount ] = w;
            m_queryDistances[ m_queryCount ] = m_geodesic.GetDistance( w );
            ++m_queryCount;
        }
        return m_queryCount;
    }
    ++m_stamp;
    SBallVisitor visitor;
    visitor.mesh = &m_mesh;
    visitor.centre = hit.point;
    visitor.radius = radius;
    visitor.stamps = &m_stamps[ 0 ];
    visitor.stamp = m_stamp;
    visitor.welds = &m_queryWelds[ 0 ];
    visitor.distances = &m_queryDistances[ 0 ];
    visitor.count = 0;
    const TVector reach( radius, radius, radius );
    m_bvh.QueryBox( TBvh::TBox( hit.point - reach, hit.point + reach ), visitor );
    m_queryCount = visitor.count;
    return m_queryCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetQueryCount( void ) const
{GUCEF_TRACE;

    return m_queryCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintSurface::GetQueryWeld( UInt32 index ) const
{GUCEF_TRACE;

    return m_queryWelds[ index ];
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintSurface::GetQueryDistance( UInt32 index ) const
{GUCEF_TRACE;

    return m_queryDistances[ index ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
