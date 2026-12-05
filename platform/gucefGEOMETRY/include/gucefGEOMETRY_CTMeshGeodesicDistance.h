/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Approximate geodesic (surface) distance over the vertices of a triangle mesh from one or more seed vertices.
 *
 *  Graph
 *  - Build reads the edge graph of the mesh (vertices joined by triangle edges, compressed adjacency) and the triangles
 *    around every vertex. Weld the mesh by position first (CTTriangleMesh::Weld): vertices split along UV seams are
 *    separate graph nodes, so an unwelded mesh falls apart into many components. The mesh must outlive the object and
 *    keep its triangles; after its vertices move (same triangles) call Build again.
 *
 *  Propagation
 *  - Dijkstra order with a binary heap (decrease-key) over preallocated arrays. A vertex is updated along each edge
 *    (distance + edge length) and, when two corners of a triangle are final, by unfolding that triangle: the virtual
 *    point source at the two known distances is placed in the plane of the triangle and the straight line through
 *    the opposite edge is used when it crosses that edge (a one-triangle fast marching update). The smaller value wins.
 *    Edge-only Dijkstra overestimates distances across a regular triangulation by up to about 8%; the triangle update
 *    brings regular meshes within about 1 to 2%. SetTriangleUpdates( false ) gives plain edge Dijkstra.
 *  - Seeds carry an initial distance (ComputeFromSurfacePoint seeds the three corners of a triangle with their straight
 *    distance to a point on it).
 *  - Stop rules: maxDistance (vertices further away are reported unreached), and targets: once every target vertex is
 *    final, propagation continues to the largest target distance plus 'extraDistance' and stops. Vertices that are not
 *    final when propagation stops report GetUnreachedDistance() (the largest value of the kind), as do vertices of
 *    other connected components.
 *
 *  Memory and threads
 *  - Build allocates; the queries reuse the arrays sized by Build and do not allocate. One query at a time per object
 *    (the workspace is part of the object); the distances stay valid until the next query. Run a query on a task of
 *    the task manager for large meshes; the class itself starts no threads.
 *  - Kinds: Float32 and Float64 are exported.
 */
template < typename T >
class GUCEF_GEOMETRY_TEMPLATE_PUBLIC CTMeshGeodesicDistance
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef CTTriangleMesh< T > TMesh;

    CTMeshGeodesicDistance( void );

    /** Builds the graph of 'mesh' (see the class comment); false and a cleared object for an invalid mesh */
    bool Build( const TMesh& mesh );

    /** Back to the state of a default object */
    void Clear( void );

    GUCEF_GEOMETRY_FORCE_INLINE bool IsBuilt( void ) const { return GUCEF_NULL != m_mesh; }
    GUCEF_GEOMETRY_FORCE_INLINE const TMesh* GetMesh( void ) const { return m_mesh; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetVertexCount( void ) const { return (UInt32) m_distance.size(); }

    /** The vertices joined to 'vertex' by an edge */
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetNeighbourCount( UInt32 vertex ) const { return m_neighbourStart[ vertex + 1 ] - m_neighbourStart[ vertex ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const UInt32* GetNeighbours( UInt32 vertex ) const { return m_neighbours.empty() ? GUCEF_NULL : &m_neighbours[ m_neighbourStart[ vertex ] ]; }

    /** The triangles that use 'vertex' */
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetVertexTriangleCount( UInt32 vertex ) const { return m_triangleStart[ vertex + 1 ] - m_triangleStart[ vertex ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const UInt32* GetVertexTriangles( UInt32 vertex ) const { return m_vertexTriangles.empty() ? GUCEF_NULL : &m_vertexTriangles[ m_triangleStart[ vertex ] ]; }

    /** Use the triangle unfolding update (default true) or plain edge Dijkstra */
    GUCEF_GEOMETRY_FORCE_INLINE void SetTriangleUpdates( bool enabled ) { m_triangleUpdates = enabled; }
    GUCEF_GEOMETRY_FORCE_INLINE bool GetTriangleUpdates( void ) const { return m_triangleUpdates; }

    /** Distances from the seed vertices (initial distance 0) up to maxDistance; returns the number of vertices reached */
    UInt32 Compute( const UInt32* seeds, UInt32 seedCount, const T& maxDistance );

    /** Distances from a point on triangle 'triangle' up to maxDistance; returns the number of vertices reached */
    UInt32 ComputeFromSurfacePoint( UInt32 triangle, const TPoint& point, const T& maxDistance );

    /** Distances from the seeds until every target is final, then 'extraDistance' further; returns the number of vertices reached */
    UInt32 ComputeUntilReached( const UInt32* seeds, UInt32 seedCount, const UInt32* targets, UInt32 targetCount, const T& extraDistance );

    /** Step-wise query: BeginQuery, AddSeed and AddTarget as needed, then Run (the convenience members above use these) */
    void BeginQuery( void );
    void AddSeed( UInt32 vertex, const T& initialDistance );
    void AddTarget( UInt32 vertex );
    UInt32 Run( const T& maxDistance, const T& extraDistance );

    /** The distance of a vertex from the last query; GetUnreachedDistance() when it was not reached */
    GUCEF_GEOMETRY_FORCE_INLINE const T& GetDistance( UInt32 vertex ) const { return m_distance[ vertex ]; }
    GUCEF_GEOMETRY_FORCE_INLINE bool IsReached( UInt32 vertex ) const { return m_distance[ vertex ] < TTraits::Max(); }

    /** The vertices the last query wrote to: every reached vertex is among them (test IsReached()) */
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetTouchedCount( void ) const { return m_touchedCount; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetTouched( UInt32 index ) const { return m_touched[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const T* GetDistances( void ) const { return m_distance.empty() ? GUCEF_NULL : &m_distance[ 0 ]; }

    /** The distance reported for unreached vertices */
    static GUCEF_GEOMETRY_FORCE_INLINE T GetUnreachedDistance( void ) { return TTraits::Max(); }

    /**
     *  The distance at C from a point source that is at distance dA from A and dB from B, unfolded into the plane of
     *  triangle ABC: GetUnreachedDistance() when no such source exists on the far side of AB or when the straight line
     *  from it to C does not cross segment AB.
     */
    static T UnfoldTriangle( const TPoint& a, const TPoint& b, const TPoint& c, const T& dA, const T& dB );

    private:

    enum
    {
        StateFinal = 1 ,
        StateTarget = 2 ,
        StateTouched = 4
    };

    static GUCEF_GEOMETRY_FORCE_INLINE UInt32 NotInHeap( void ) { return 0xFFFFFFFF; }

    void Relax( UInt32 vertex, const T& distance );
    void Touch( UInt32 vertex );
    void HeapPush( UInt32 vertex );
    void HeapSiftUp( UInt32 slot );
    void HeapSiftDown( UInt32 slot );
    UInt32 HeapPop( void );

    const TMesh* m_mesh;
    GUCEF::vector< UInt32 > m_neighbourStart;
    GUCEF::vector< UInt32 > m_neighbours;
    GUCEF::vector< T > m_neighbourLength;
    GUCEF::vector< UInt32 > m_triangleStart;
    GUCEF::vector< UInt32 > m_vertexTriangles;
    GUCEF::vector< T > m_distance;
    GUCEF::vector< UInt32 > m_heap;
    GUCEF::vector< UInt32 > m_heapSlot;
    GUCEF::vector< UInt8 > m_state;
    GUCEF::vector< UInt32 > m_touched;      /**< the vertices a query wrote to: the next one resets these only */
    UInt32 m_touchedCount;
    UInt32 m_heapSize;
    UInt32 m_targetCount;
    bool m_triangleUpdates;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTMeshGeodesicDistance< T >::CTMeshGeodesicDistance( void )
    : m_mesh( GUCEF_NULL )
    , m_neighbourStart()
    , m_neighbours()
    , m_neighbourLength()
    , m_triangleStart()
    , m_vertexTriangles()
    , m_distance()
    , m_heap()
    , m_heapSlot()
    , m_state()
    , m_touched()
    , m_touchedCount( 0 )
    , m_heapSize( 0 )
    , m_targetCount( 0 )
    , m_triangleUpdates( true )
{
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::Clear( void )
{
    m_mesh = GUCEF_NULL;
    m_neighbourStart.clear();
    m_neighbours.clear();
    m_neighbourLength.clear();
    m_triangleStart.clear();
    m_vertexTriangles.clear();
    m_distance.clear();
    m_heap.clear();
    m_heapSlot.clear();
    m_state.clear();
    m_touched.clear();
    m_touchedCount = 0;
    m_heapSize = 0;
    m_targetCount = 0;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTMeshGeodesicDistance< T >::Build( const TMesh& mesh )
{
    Clear();
    if ( !mesh.IsValid() )
        return false;

    const UInt32 vertexCount = mesh.GetVertexCount();
    const UInt32 triangleCount = mesh.GetTriangleCount();

    /* undirected edges as ( low << 32 ) | high, sorted and unique */
    GUCEF::vector< UInt64 > edges;
    edges.reserve( 3 * (size_t) triangleCount );
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        for ( UInt32 e=0; e<3; ++e )
        {
            const UInt32 from = mesh.indices[ 3 * (size_t) t + e ];
            const UInt32 to = mesh.indices[ 3 * (size_t) t + ( e + 1 ) % 3 ];
            if ( from == to )
                continue;
            const UInt64 low = from < to ? from : to;
            const UInt64 high = from < to ? to : from;
            edges.push_back( ( low << 32 ) | high );
        }
    }
    std::sort( edges.begin(), edges.end() );
    edges.erase( std::unique( edges.begin(), edges.end() ), edges.end() );

    /* compressed adjacency, both directions */
    m_neighbourStart.assign( (size_t) vertexCount + 1, 0 );
    for ( size_t i=0; i<edges.size(); ++i )
    {
        ++m_neighbourStart[ (UInt32) ( edges[ i ] >> 32 ) + 1 ];
        ++m_neighbourStart[ (UInt32) ( edges[ i ] & 0xFFFFFFFF ) + 1 ];
    }
    for ( UInt32 v=0; v<vertexCount; ++v )
        m_neighbourStart[ v + 1 ] += m_neighbourStart[ v ];
    m_neighbours.resize( 2 * edges.size() );
    m_neighbourLength.resize( 2 * edges.size() );
    GUCEF::vector< UInt32 > fill( m_neighbourStart.begin(), m_neighbourStart.end() - 1 );
    for ( size_t i=0; i<edges.size(); ++i )
    {
        const UInt32 a = (UInt32) ( edges[ i ] >> 32 );
        const UInt32 b = (UInt32) ( edges[ i ] & 0xFFFFFFFF );
        const T length = ( mesh.vertices[ a ] - mesh.vertices[ b ] ).GetLength();
        m_neighbours[ fill[ a ] ] = b;
        m_neighbourLength[ fill[ a ] ] = length;
        ++fill[ a ];
        m_neighbours[ fill[ b ] ] = a;
        m_neighbourLength[ fill[ b ] ] = length;
        ++fill[ b ];
    }

    /* the triangles around every vertex */
    m_triangleStart.assign( (size_t) vertexCount + 1, 0 );
    for ( size_t i=0; i<mesh.indices.size(); ++i )
        ++m_triangleStart[ mesh.indices[ i ] + 1 ];
    for ( UInt32 v=0; v<vertexCount; ++v )
        m_triangleStart[ v + 1 ] += m_triangleStart[ v ];
    m_vertexTriangles.resize( mesh.indices.size() );
    fill.assign( m_triangleStart.begin(), m_triangleStart.end() - 1 );
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        for ( UInt32 e=0; e<3; ++e )
        {
            const UInt32 v = mesh.indices[ 3 * (size_t) t + e ];
            m_vertexTriangles[ fill[ v ]++ ] = t;
        }
    }

    m_distance.assign( vertexCount, GetUnreachedDistance() );
    m_heap.assign( vertexCount, 0 );
    m_heapSlot.assign( vertexCount, NotInHeap() );
    m_state.assign( vertexCount, 0 );
    m_touched.assign( vertexCount, 0 );
    m_touchedCount = 0;
    m_heapSize = 0;
    m_targetCount = 0;
    m_mesh = &mesh;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTMeshGeodesicDistance< T >::UnfoldTriangle( const TPoint& a, const TPoint& b, const TPoint& c, const T& dA, const T& dB )
{
    const TVector ab = b - a;
    const T length = ab.GetLength();
    if ( !( TTraits::Zero() < length ) )
        return GetUnreachedDistance();
    const TVector e = ab / length;
    const TVector ac = c - a;
    const T cx = e.Dot( ac );
    const T cy = ( ac - e * cx ).GetLength();
    if ( !( TTraits::Zero() < cy ) )
        return GetUnreachedDistance();

    /* the source S on the far side of AB: |SA| = dA, |SB| = dB */
    const T sx = ( dA * dA - dB * dB + length * length ) / ( TTraits::Two() * length );
    const T h2 = dA * dA - sx * sx;
    if ( h2 < TTraits::Zero() )
        return GetUnreachedDistance();
    const T sy = -TTraits::Sqrt( h2 );

    /* the line S -> C must cross AB within the segment */
    const T t = -sy / ( cy - sy );
    const T crossing = sx + t * ( cx - sx );
    if ( crossing < TTraits::Zero() || crossing > length )
        return GetUnreachedDistance();
    const T dx = cx - sx;
    const T dy = cy - sy;
    return TTraits::Sqrt( dx * dx + dy * dy );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::HeapSiftUp( UInt32 slot )
{
    const UInt32 vertex = m_heap[ slot ];
    const T distance = m_distance[ vertex ];
    while ( slot > 0 )
    {
        const UInt32 parent = ( slot - 1 ) / 2;
        const UInt32 parentVertex = m_heap[ parent ];
        if ( !( distance < m_distance[ parentVertex ] ) )
            break;
        m_heap[ slot ] = parentVertex;
        m_heapSlot[ parentVertex ] = slot;
        slot = parent;
    }
    m_heap[ slot ] = vertex;
    m_heapSlot[ vertex ] = slot;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::HeapSiftDown( UInt32 slot )
{
    const UInt32 vertex = m_heap[ slot ];
    const T distance = m_distance[ vertex ];
    for ( ;; )
    {
        UInt32 child = 2 * slot + 1;
        if ( child >= m_heapSize )
            break;
        if ( child + 1 < m_heapSize && m_distance[ m_heap[ child + 1 ] ] < m_distance[ m_heap[ child ] ] )
            ++child;
        const UInt32 childVertex = m_heap[ child ];
        if ( !( m_distance[ childVertex ] < distance ) )
            break;
        m_heap[ slot ] = childVertex;
        m_heapSlot[ childVertex ] = slot;
        slot = child;
    }
    m_heap[ slot ] = vertex;
    m_heapSlot[ vertex ] = slot;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::HeapPush( UInt32 vertex )
{
    m_heap[ m_heapSize ] = vertex;
    m_heapSlot[ vertex ] = m_heapSize;
    ++m_heapSize;
    HeapSiftUp( m_heapSize - 1 );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTMeshGeodesicDistance< T >::HeapPop( void )
{
    const UInt32 top = m_heap[ 0 ];
    m_heapSlot[ top ] = NotInHeap();
    --m_heapSize;
    if ( 0 < m_heapSize )
    {
        m_heap[ 0 ] = m_heap[ m_heapSize ];
        m_heapSlot[ m_heap[ 0 ] ] = 0;
        HeapSiftDown( 0 );
    }
    return top;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::Relax( UInt32 vertex, const T& distance )
{
    if ( 0 != ( m_state[ vertex ] & StateFinal ) || !( distance < m_distance[ vertex ] ) )
        return;
    Touch( vertex );
    m_distance[ vertex ] = distance;
    if ( NotInHeap() == m_heapSlot[ vertex ] )
        HeapPush( vertex );
    else
        HeapSiftUp( m_heapSlot[ vertex ] );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::Touch( UInt32 vertex )
{
    if ( 0 != ( m_state[ vertex ] & StateTouched ) )
        return;
    m_state[ vertex ] |= StateTouched;
    m_touched[ m_touchedCount++ ] = vertex;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::BeginQuery( void )
{
    /* only what the query before wrote to: the cost of a query follows the area it reaches, not the size of the mesh */
    for ( UInt32 i=0; i<m_touchedCount; ++i )
    {
        const UInt32 v = m_touched[ i ];
        m_distance[ v ] = GetUnreachedDistance();
        m_heapSlot[ v ] = NotInHeap();
        m_state[ v ] = 0;
    }
    m_touchedCount = 0;
    m_heapSize = 0;
    m_targetCount = 0;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::AddSeed( UInt32 vertex, const T& initialDistance )
{
    if ( vertex >= GetVertexCount() )
        return;
    Relax( vertex, initialDistance < TTraits::Zero() ? TTraits::Zero() : initialDistance );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshGeodesicDistance< T >::AddTarget( UInt32 vertex )
{
    if ( vertex >= GetVertexCount() || 0 != ( m_state[ vertex ] & StateTarget ) )
        return;
    Touch( vertex );
    m_state[ vertex ] |= StateTarget;
    ++m_targetCount;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTMeshGeodesicDistance< T >::Run( const T& maxDistance, const T& extraDistance )
{
    if ( !IsBuilt() )
        return 0;

    const TMesh& mesh = *m_mesh;
    UInt32 pendingTargets = m_targetCount;
    T stopDistance = GetUnreachedDistance();
    UInt32 reached = 0;
    while ( 0 < m_heapSize )
    {
        const UInt32 u = m_heap[ 0 ];
        const T du = m_distance[ u ];
        if ( du > maxDistance || du > stopDistance )
            break;
        HeapPop();
        m_state[ u ] |= StateFinal;
        ++reached;
        if ( 0 != ( m_state[ u ] & StateTarget ) && 0 < pendingTargets )
        {
            --pendingTargets;
            if ( 0 == pendingTargets )
                stopDistance = du + extraDistance;
        }

        /* along the edges */
        const UInt32 end = m_neighbourStart[ u + 1 ];
        for ( UInt32 i=m_neighbourStart[ u ]; i<end; ++i )
            Relax( m_neighbours[ i ], du + m_neighbourLength[ i ] );

        /* across the triangles with a second final corner */
        if ( m_triangleUpdates )
        {
            const UInt32 triangleEnd = m_triangleStart[ u + 1 ];
            for ( UInt32 i=m_triangleStart[ u ]; i<triangleEnd; ++i )
            {
                const UInt32 t = m_vertexTriangles[ i ];
                UInt32 a = mesh.indices[ 3 * (size_t) t ];
                UInt32 b = mesh.indices[ 3 * (size_t) t + 1 ];
                UInt32 c = mesh.indices[ 3 * (size_t) t + 2 ];
                /* rotate so that u is the first corner */
                if ( b == u )
                {
                    b = c;
                    c = a;
                    a = u;
                }
                else if ( c == u )
                {
                    c = b;
                    b = a;
                    a = u;
                }
                const bool finalB = 0 != ( m_state[ b ] & StateFinal );
                const bool finalC = 0 != ( m_state[ c ] & StateFinal );
                if ( finalB && !finalC )
                    Relax( c, UnfoldTriangle( mesh.vertices[ a ], mesh.vertices[ b ], mesh.vertices[ c ], du, m_distance[ b ] ) );
                else if ( finalC && !finalB )
                    Relax( b, UnfoldTriangle( mesh.vertices[ a ], mesh.vertices[ c ], mesh.vertices[ b ], du, m_distance[ c ] ) );
            }
        }
    }

    /* what is not final was not reached */
    for ( UInt32 i=0; i<m_touchedCount; ++i )
    {
        const UInt32 v = m_touched[ i ];
        if ( 0 == ( m_state[ v ] & StateFinal ) )
            m_distance[ v ] = GetUnreachedDistance();
        m_heapSlot[ v ] = NotInHeap();
    }
    m_heapSize = 0;
    return reached;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTMeshGeodesicDistance< T >::Compute( const UInt32* seeds, UInt32 seedCount, const T& maxDistance )
{
    if ( !IsBuilt() )
        return 0;
    BeginQuery();
    for ( UInt32 i=0; i<seedCount; ++i )
        AddSeed( seeds[ i ], TTraits::Zero() );
    return Run( maxDistance, TTraits::Zero() );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTMeshGeodesicDistance< T >::ComputeFromSurfacePoint( UInt32 triangle, const TPoint& point, const T& maxDistance )
{
    if ( !IsBuilt() || triangle >= m_mesh->GetTriangleCount() )
        return 0;
    BeginQuery();
    for ( UInt32 e=0; e<3; ++e )
    {
        const UInt32 v = m_mesh->indices[ 3 * (size_t) triangle + e ];
        AddSeed( v, ( m_mesh->vertices[ v ] - point ).GetLength() );
    }
    return Run( maxDistance, TTraits::Zero() );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTMeshGeodesicDistance< T >::ComputeUntilReached( const UInt32* seeds, UInt32 seedCount, const UInt32* targets, UInt32 targetCount, const T& extraDistance )
{
    if ( !IsBuilt() )
        return 0;
    BeginQuery();
    for ( UInt32 i=0; i<seedCount; ++i )
        AddSeed( seeds[ i ], TTraits::Zero() );
    for ( UInt32 i=0; i<targetCount; ++i )
        AddTarget( targets[ i ] );
    return Run( GetUnreachedDistance(), extraDistance );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTMeshGeodesicDistance< Float32 > )
GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTMeshGeodesicDistance< Float64 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */
