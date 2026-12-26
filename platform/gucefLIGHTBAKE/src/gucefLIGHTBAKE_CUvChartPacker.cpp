/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include <math.h>
#include <stdarg.h>
#include <stdio.h>

#include <algorithm>

#include "xatlas.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefLIGHTBAKE_CUvChartPacker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTNumericTraits< Float64 > TFloat64Traits;

const UInt32 NO_CHART = 0xFFFFFFFF;

/** The side of the texture that the shapes of new islands are read from, in texels: large enough that whole texels hardly stretch them */
const Float64 SHAPE_PAGE_SIZE = 2048.0;

/** The scale of a page that is filled is found to this factor */
const Float64 SCALE_PRECISION = 1.01;

/** The largest page, in places for an island per side, where all places are tried */
const Float64 MAX_EXHAUSTIVE_PLACES_PER_SIDE = 512.0;

/** xatlas counts with squares of the side of a page in 32 bits */
const UInt32 MAX_PADDED_PAGE_SIZE = 32767;

/*-------------------------------------------------------------------------*/

/** Forwards the messages of xatlas to the GUCEF log */
int
XatlasPrint( const char* format, ... )
{
    char buffer[ 512 ];
    va_list arguments;
    va_start( arguments, format );
    const int length = vsnprintf( buffer, sizeof( buffer ), format, arguments );
    va_end( arguments );
    GUCEF_LOG( CORE::LOGLEVEL_EVERYTHING, "xatlas: " << buffer );
    return length;
}

/*-------------------------------------------------------------------------*/

/** The print function of xatlas is one for the process: it is set once, when the module is loaded, and never while layouts are made */
class CXatlasPrintInstaller
{
    public:

    CXatlasPrintInstaller( void ) { xatlas::SetPrint( &XatlasPrint, false ); }
};

const CXatlasPrintInstaller g_xatlasPrintInstaller;

/*-------------------------------------------------------------------------*/

bool
IsCancelled( const MT::CTAtomic< bool >* cancelFlag )
{
    return GUCEF_NULL != cancelFlag && cancelFlag->Load();
}

/*-------------------------------------------------------------------------*/

bool
XatlasProgress( xatlas::ProgressCategory, int, void* userData )
{
    return !IsCancelled( static_cast< const MT::CTAtomic< bool >* >( userData ) );
}

/*-------------------------------------------------------------------------*/

/** Owns an xatlas atlas for the duration of a generation */
class CXatlasScope
{
    public:

    CXatlasScope( const MT::CTAtomic< bool >* cancelFlag )
        : m_atlas( xatlas::Create() )
    {
        xatlas::SetProgressCallback( m_atlas, &XatlasProgress, const_cast< MT::CTAtomic< bool >* >( cancelFlag ) );
    }

    ~CXatlasScope() { xatlas::Destroy( m_atlas ); }

    xatlas::Atlas* Get( void ) const { return m_atlas; }

    private:

    CXatlasScope( const CXatlasScope& );
    CXatlasScope& operator=( const CXatlasScope& );

    xatlas::Atlas* m_atlas;
};

/*-------------------------------------------------------------------------*/

Float64
GetTriangleArea2D( const TVector2& a, const TVector2& b, const TVector2& c )
{
    const MATH::TFloat64Vector2D ab( (Float64) b.x - a.x, (Float64) b.y - a.y );
    const MATH::TFloat64Vector2D ac( (Float64) c.x - a.x, (Float64) c.y - a.y );
    return 0.5 * TFloat64Traits::Abs( ab.Cross( ac ) );
}

/*-------------------------------------------------------------------------*/

/** Sets of connected things, by index */
class CConnectedSets
{
    public:

    CConnectedSets( size_t count )
        : m_parents( count )
    {
        for ( size_t i=0; i<count; ++i )
            m_parents[ i ] = (UInt32) i;
    }

    UInt32 Find( UInt32 i )
    {
        while ( m_parents[ i ] != i )
        {
            m_parents[ i ] = m_parents[ m_parents[ i ] ];
            i = m_parents[ i ];
        }
        return i;
    }

    /** The lowest index of a set represents it */
    void Unite( UInt32 a, UInt32 b )
    {
        a = Find( a );
        b = Find( b );
        if ( a < b )
            m_parents[ b ] = a;
        else
            m_parents[ a ] = b;
    }

    private:

    GUCEF::vector< UInt32 > m_parents;
};

/*-------------------------------------------------------------------------*/

/** The meshes that were added, as the packer holds them */
class CSourceMeshes
{
    public:

    CSourceMeshes( const GUCEF::vector< CUvChartPacker::TVector3Vector >& positions ,
                   const GUCEF::vector< CUvChartPacker::TVector3Vector >& normals   ,
                   const GUCEF::vector< CUvChartPacker::TVector2Vector >& uvs       ,
                   const GUCEF::vector< CUvChartPacker::TUInt32Vector >& indices    ,
                   const GUCEF::vector< CUvChartPacker::TFloatVector >& weights     )
        : m_positions( positions )
        , m_normals( normals )
        , m_uvs( uvs )
        , m_indices( indices )
        , m_weights( weights )
    {
    }

    size_t GetCount( void ) const                                               { return m_positions.size(); }
    UInt32 GetVertexCount( size_t mesh ) const                                  { return (UInt32) m_positions[ mesh ].size(); }
    UInt32 GetTriangleCount( size_t mesh ) const                                { return (UInt32) ( m_indices[ mesh ].size() / 3 ); }
    bool HasNormals( size_t mesh ) const                                        { return !m_normals[ mesh ].empty(); }
    bool HasUvs( size_t mesh ) const                                            { return !m_uvs[ mesh ].empty(); }
    const TVector3& GetPosition( size_t mesh, UInt32 vertex ) const             { return m_positions[ mesh ][ vertex ]; }
    const TVector3& GetNormal( size_t mesh, UInt32 vertex ) const               { return m_normals[ mesh ][ vertex ]; }
    const TVector2& GetUv( size_t mesh, UInt32 vertex ) const                   { return m_uvs[ mesh ][ vertex ]; }
    UInt32 GetIndex( size_t mesh, UInt32 triangle, UInt32 corner ) const        { return m_indices[ mesh ][ (size_t) triangle * 3 + corner ]; }
    Float32 GetWeight( size_t mesh, UInt32 triangle ) const                     { return m_weights[ mesh ].empty() ? 1.0f : m_weights[ mesh ][ triangle ]; }

    bool HasWeights( void ) const
    {
        for ( size_t m=0; m<m_weights.size(); ++m )
        {
            if ( !m_weights[ m ].empty() )
                return true;
        }
        return false;
    }

    /** Whether all numbers that the triangle uses are finite */
    bool IsFinite( size_t mesh, UInt32 triangle ) const
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = GetIndex( mesh, triangle, c );
            if ( !GetPosition( mesh, vertex ).IsFinite()                         ||
                 ( HasNormals( mesh ) && !GetNormal( mesh, vertex ).IsFinite() ) ||
                 ( HasUvs( mesh ) && !GetUv( mesh, vertex ).IsFinite() )          )
                return false;
        }
        return true;
    }

    /** The area of the triangle on the surface, 0 for one that is not finite */
    Float64 GetArea( size_t mesh, UInt32 triangle ) const
    {
        if ( !IsFinite( mesh, triangle ) )
            return 0.0;
        const TVector3& a = GetPosition( mesh, GetIndex( mesh, triangle, 0 ) );
        const TVector3& b = GetPosition( mesh, GetIndex( mesh, triangle, 1 ) );
        const TVector3& c = GetPosition( mesh, GetIndex( mesh, triangle, 2 ) );
        const MATH::TFloat64Vector3D ab( (Float64) b.x - a.x, (Float64) b.y - a.y, (Float64) b.z - a.z );
        const MATH::TFloat64Vector3D ac( (Float64) c.x - a.x, (Float64) c.y - a.y, (Float64) c.z - a.z );
        return 0.5 * ab.Cross( ac ).GetLength();
    }

    /** The area of the triangle in its texture coordinates, 0 for one that is not finite */
    Float64 GetUvArea( size_t mesh, UInt32 triangle ) const
    {
        if ( !HasUvs( mesh ) || !IsFinite( mesh, triangle ) )
            return 0.0;
        const TVector2& a = GetUv( mesh, GetIndex( mesh, triangle, 0 ) );
        const TVector2& b = GetUv( mesh, GetIndex( mesh, triangle, 1 ) );
        const TVector2& c = GetUv( mesh, GetIndex( mesh, triangle, 2 ) );
        return GetTriangleArea2D( a, b, c );
    }

    private:

    CSourceMeshes( const CSourceMeshes& );
    CSourceMeshes& operator=( const CSourceMeshes& );

    const GUCEF::vector< CUvChartPacker::TVector3Vector >& m_positions;
    const GUCEF::vector< CUvChartPacker::TVector3Vector >& m_normals;
    const GUCEF::vector< CUvChartPacker::TVector2Vector >& m_uvs;
    const GUCEF::vector< CUvChartPacker::TUInt32Vector >& m_indices;
    const GUCEF::vector< CUvChartPacker::TFloatVector >& m_weights;
};

/*-------------------------------------------------------------------------*/

/**
 *  The triangles of all meshes with the islands they are on. The vertices and triangles of the meshes follow each other. Coordinates are
 *  in texels.
 */
class CChartLayout
{
    public:

    CChartLayout( void ) : m_sources(), m_uvs(), m_charts(), m_pages(), m_corners(), m_vertexEnds(), m_triangleEnds(), m_chartCount( 0 ) {}

    void Clear( void )
    {
        m_sources.clear();
        m_uvs.clear();
        m_charts.clear();
        m_pages.clear();
        m_corners.clear();
        m_vertexEnds.clear();
        m_triangleEnds.clear();
        m_chartCount = 0;
    }

    void AddVertex( UInt32 source, const TVector2& uv, UInt32 chart, UInt32 page )
    {
        m_sources.push_back( source );
        m_uvs.push_back( uv );
        m_charts.push_back( chart );
        m_pages.push_back( page );
    }

    /** The corner is an index over the vertices of all meshes */
    void AddCorner( UInt32 vertex )                                             { m_corners.push_back( vertex ); }

    /** Ends the mesh that the vertices and corners since the previous one belong to */
    void EndMesh( void )
    {
        m_vertexEnds.push_back( (UInt32) m_sources.size() );
        m_triangleEnds.push_back( (UInt32) ( m_corners.size() / 3 ) );
    }

    UInt32 GetVertexCount( void ) const                                         { return (UInt32) m_sources.size(); }
    UInt32 GetTriangleCount( void ) const                                       { return (UInt32) ( m_corners.size() / 3 ); }
    UInt32 GetVertexBegin( size_t mesh ) const                                  { return 0 == mesh ? 0 : m_vertexEnds[ mesh - 1 ]; }
    UInt32 GetVertexEnd( size_t mesh ) const                                    { return m_vertexEnds[ mesh ]; }
    UInt32 GetTriangleBegin( size_t mesh ) const                                { return 0 == mesh ? 0 : m_triangleEnds[ mesh - 1 ]; }
    UInt32 GetTriangleEnd( size_t mesh ) const                                  { return m_triangleEnds[ mesh ]; }

    UInt32 GetSource( UInt32 vertex ) const                                     { return m_sources[ vertex ]; }
    const TVector2& GetUv( UInt32 vertex ) const                                { return m_uvs[ vertex ]; }
    void SetUv( UInt32 vertex, const TVector2& uv )                             { m_uvs[ vertex ] = uv; }
    const GUCEF::vector< TVector2 >& GetUvs( void ) const                       { return m_uvs; }
    UInt32 GetChart( UInt32 vertex ) const                                      { return m_charts[ vertex ]; }
    void SetChart( UInt32 vertex, UInt32 chart )                                { m_charts[ vertex ] = chart; }
    UInt32 GetPage( UInt32 vertex ) const                                       { return m_pages[ vertex ]; }
    void SetPage( UInt32 vertex, UInt32 page )                                  { m_pages[ vertex ] = page; }
    UInt32 GetCorner( UInt32 triangle, UInt32 corner ) const                    { return m_corners[ (size_t) triangle * 3 + corner ]; }

    UInt32 GetChartCount( void ) const                                          { return m_chartCount; }
    void SetChartCount( UInt32 count )                                          { m_chartCount = count; }

    /** The island that all corners of the triangle are on, NO_CHART when there is none */
    UInt32 GetTriangleChart( UInt32 triangle ) const
    {
        const UInt32 chart = m_charts[ GetCorner( triangle, 0 ) ];
        return m_charts[ GetCorner( triangle, 1 ) ] == chart && m_charts[ GetCorner( triangle, 2 ) ] == chart ? chart : NO_CHART;
    }

    Float64 GetTriangleArea( UInt32 triangle ) const
    {
        const TVector2& a = m_uvs[ GetCorner( triangle, 0 ) ];
        const TVector2& b = m_uvs[ GetCorner( triangle, 1 ) ];
        const TVector2& c = m_uvs[ GetCorner( triangle, 2 ) ];
        return GetTriangleArea2D( a, b, c );
    }

    /** The area of every island as the sum of its triangles */
    void GetChartAreas( GUCEF::vector< Float64 >& areas ) const
    {
        areas.assign( m_chartCount, 0.0 );
        for ( UInt32 t=0; t<GetTriangleCount(); ++t )
        {
            const UInt32 chart = GetTriangleChart( t );
            if ( NO_CHART != chart )
                areas[ chart ] += GetTriangleArea( t );
        }
    }

    private:

    GUCEF::vector< UInt32 > m_sources;
    GUCEF::vector< TVector2 > m_uvs;
    GUCEF::vector< UInt32 > m_charts;
    GUCEF::vector< UInt32 > m_pages;
    GUCEF::vector< UInt32 > m_corners;
    GUCEF::vector< UInt32 > m_vertexEnds;
    GUCEF::vector< UInt32 > m_triangleEnds;
    UInt32 m_chartCount;
};

/*-------------------------------------------------------------------------*/

/** Orders the vertices of a mesh by position, equal positions by index */
class CPositionLess
{
    public:

    CPositionLess( const CSourceMeshes& meshes, size_t mesh ) : m_meshes( &meshes ), m_mesh( mesh ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const TVector3& p = m_meshes->GetPosition( m_mesh, a );
        const TVector3& q = m_meshes->GetPosition( m_mesh, b );
        if ( p.x != q.x ) return p.x < q.x;
        if ( p.y != q.y ) return p.y < q.y;
        if ( p.z != q.z ) return p.z < q.z;
        return a < b;
    }

    private:

    const CSourceMeshes* m_meshes;
    size_t m_mesh;
};

/*-------------------------------------------------------------------------*/

/** Orders the vertices of a mesh by texture coordinate, equal coordinates by index */
class CUvLess
{
    public:

    CUvLess( const CSourceMeshes& meshes, size_t mesh ) : m_meshes( &meshes ), m_mesh( mesh ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const TVector2& p = m_meshes->GetUv( m_mesh, a );
        const TVector2& q = m_meshes->GetUv( m_mesh, b );
        if ( p.x != q.x ) return p.x < q.x;
        if ( p.y != q.y ) return p.y < q.y;
        return a < b;
    }

    private:

    const CSourceMeshes* m_meshes;
    size_t m_mesh;
};

/*-------------------------------------------------------------------------*/

/** The side of a triangle between two places, with the vertices the triangle has there */
class CTriangleEdge
{
    public:

    CTriangleEdge( UInt32 triangle, UInt32 placeA, UInt32 vertexA, UInt32 placeB, UInt32 vertexB )
        : m_lowPlace( placeA < placeB ? placeA : placeB )
        , m_highPlace( placeA < placeB ? placeB : placeA )
        , m_lowVertex( placeA < placeB ? vertexA : vertexB )
        , m_highVertex( placeA < placeB ? vertexB : vertexA )
        , m_triangle( triangle )
    {
    }

    UInt32 GetLowVertex( void ) const                                           { return m_lowVertex; }
    UInt32 GetHighVertex( void ) const                                          { return m_highVertex; }
    UInt32 GetTriangle( void ) const                                            { return m_triangle; }
    bool IsSamePlace( const CTriangleEdge& other ) const                        { return m_lowPlace == other.m_lowPlace && m_highPlace == other.m_highPlace; }

    bool operator<( const CTriangleEdge& other ) const
    {
        if ( m_lowPlace != other.m_lowPlace ) return m_lowPlace < other.m_lowPlace;
        if ( m_highPlace != other.m_highPlace ) return m_highPlace < other.m_highPlace;
        return m_triangle < other.m_triangle;
    }

    private:

    UInt32 m_lowPlace;
    UInt32 m_highPlace;
    UInt32 m_lowVertex;
    UInt32 m_highVertex;
    UInt32 m_triangle;
};

/*-------------------------------------------------------------------------*/

/**
 *  The edges of a mesh that are borders of islands because of their normals.
 *
 *  xatlas takes every difference of normals for a seam, however small, and does not look at normals inside a plane. So it gets normals
 *  that are equal over soft edges and differ over hard ones, and groups of triangles that no island may cross. What is left, islands
 *  that reach around the end of a hard edge, is cut by SplitCharts().
 */
class CHardEdges
{
    public:

    CHardEdges( void ) : m_hardPairs(), m_softPairs(), m_normals(), m_groups() {}

    void Find( const CSourceMeshes& meshes, size_t mesh, Float32 degrees )
    {
        const UInt32 vertexCount = meshes.GetVertexCount( mesh );
        const UInt32 triangleCount = meshes.GetTriangleCount( mesh );
        CConnectedSets corners( vertexCount );
        CConnectedSets triangles( triangleCount );

        GUCEF::vector< UInt32 > order;
        order.reserve( vertexCount );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            if ( meshes.GetPosition( mesh, v ).IsFinite() )
                order.push_back( v );
        }
        std::sort( order.begin(), order.end(), CPositionLess( meshes, mesh ) );
        GUCEF::vector< UInt32 > places( vertexCount, 0 );
        for ( size_t i=1; i<order.size(); ++i )
        {
            const bool isSame = meshes.GetPosition( mesh, order[ i ] ) == meshes.GetPosition( mesh, order[ i - 1 ] );
            places[ order[ i ] ] = places[ order[ i - 1 ] ] + ( isSame ? 0 : 1 );
        }

        GUCEF::vector< CTriangleEdge > edges;
        edges.reserve( (size_t) triangleCount * 3 );
        for ( UInt32 t=0; t<triangleCount; ++t )
        {
            if ( meshes.GetArea( mesh, t ) <= 0.0 )
                continue;
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt32 a = meshes.GetIndex( mesh, t, c );
                const UInt32 b = meshes.GetIndex( mesh, t, ( c + 1 ) % 3 );
                edges.push_back( CTriangleEdge( t, places[ a ], a, places[ b ], b ) );
            }
        }
        std::sort( edges.begin(), edges.end() );

        const Float64 limit = cos( MATH::CTMathConstants< Float64 >::Pi() * degrees / 180.0 ) - 1.0e-6;
        for ( size_t first=0; first<edges.size(); ++first )
        {
            for ( size_t second=first+1; second<edges.size() && edges[ first ].IsSamePlace( edges[ second ] ); ++second )
            {
                const CTriangleEdge& a = edges[ first ];
                const CTriangleEdge& b = edges[ second ];
                const bool isHard = meshes.HasNormals( mesh ) &&
                                    ( IsApart( meshes, mesh, a.GetLowVertex(), b.GetLowVertex(), limit )   ||
                                      IsApart( meshes, mesh, a.GetHighVertex(), b.GetHighVertex(), limit )  );
                if ( isHard )
                {
                    m_hardPairs.push_back( a.GetTriangle() );
                    m_hardPairs.push_back( b.GetTriangle() );
                    continue;
                }
                m_softPairs.push_back( a.GetTriangle() );
                m_softPairs.push_back( b.GetTriangle() );
                corners.Unite( a.GetLowVertex(), b.GetLowVertex() );
                corners.Unite( a.GetHighVertex(), b.GetHighVertex() );
                triangles.Unite( a.GetTriangle(), b.GetTriangle() );
            }
        }

        m_groups.resize( triangleCount );
        for ( UInt32 t=0; t<triangleCount; ++t )
            m_groups[ t ] = triangles.Find( t );

        // one direction for each set of vertices at a place, spread over half a circle
        m_normals.assign( vertexCount, TVector3( 1.0f, 0.0f, 0.0f ) );
        GUCEF::vector< UInt32 > sets;
        for ( size_t begin=0, end=0; begin<order.size(); begin=end )
        {
            sets.clear();
            for ( end=begin; end<order.size() && places[ order[ end ] ] == places[ order[ begin ] ]; ++end )
                sets.push_back( corners.Find( order[ end ] ) );
            std::sort( sets.begin(), sets.end() );
            sets.erase( std::unique( sets.begin(), sets.end() ), sets.end() );
            for ( size_t i=begin; i<end; ++i )
            {
                const size_t set = std::lower_bound( sets.begin(), sets.end(), corners.Find( order[ i ] ) ) - sets.begin();
                const Float64 angle = 3.0 * (Float64) set / (Float64) sets.size();
                m_normals[ order[ i ] ] = TVector3( (Float32) cos( angle ), (Float32) sin( angle ), 0.0f );
            }
        }
    }

    /** Per vertex, for xatlas */
    const GUCEF::vector< TVector3 >& GetNormals( void ) const                   { return m_normals; }

    /** Per triangle: triangles of different groups are never on one island */
    const GUCEF::vector< UInt32 >& GetGroups( void ) const                      { return m_groups; }

    /** Whether an island of the layout has a hard edge inside it */
    bool HasHardEdgeInside( const CChartLayout& layout, size_t mesh ) const
    {
        const UInt32 begin = layout.GetTriangleBegin( mesh );
        for ( size_t i=0; i<m_hardPairs.size(); i+=2 )
        {
            const UInt32 chart = layout.GetTriangleChart( begin + m_hardPairs[ i ] );
            if ( NO_CHART != chart && chart == layout.GetTriangleChart( begin + m_hardPairs[ i + 1 ] ) )
                return true;
        }
        return false;
    }

    /** Makes the islands of the layout the groups, after dividing them so that none has a hard edge inside it */
    void SplitCharts( const CChartLayout& layout, size_t mesh )
    {
        const UInt32 triangleCount = (UInt32) m_groups.size();
        const UInt32 begin = layout.GetTriangleBegin( mesh );
        GUCEF::vector< UInt32 > hardBegins, hardNeighbours, softBegins, softNeighbours;
        ListNeighbours( m_hardPairs, triangleCount, hardBegins, hardNeighbours );
        ListNeighbours( m_softPairs, triangleCount, softBegins, softNeighbours );

        m_groups.assign( triangleCount, NO_CHART );
        GUCEF::vector< UInt32 > queue;
        for ( UInt32 seed=0; seed<triangleCount; ++seed )
        {
            if ( NO_CHART != m_groups[ seed ] )
                continue;
            m_groups[ seed ] = seed;
            const UInt32 chart = layout.GetTriangleChart( begin + seed );
            if ( NO_CHART == chart )
                continue;
            queue.assign( 1, seed );
            for ( size_t next=0; next<queue.size(); ++next )
            {
                const UInt32 triangle = queue[ next ];
                for ( UInt32 i=softBegins[ triangle ]; i<softBegins[ triangle + 1 ]; ++i )
                {
                    const UInt32 candidate = softNeighbours[ i ];
                    if ( NO_CHART != m_groups[ candidate ] || layout.GetTriangleChart( begin + candidate ) != chart )
                        continue;
                    bool isBehindHardEdge = false;
                    for ( UInt32 h=hardBegins[ candidate ]; h<hardBegins[ candidate + 1 ] && !isBehindHardEdge; ++h )
                        isBehindHardEdge = m_groups[ hardNeighbours[ h ] ] == seed;
                    if ( isBehindHardEdge )
                        continue;
                    m_groups[ candidate ] = seed;
                    queue.push_back( candidate );
                }
            }
        }
    }

    private:

    static bool IsApart( const CSourceMeshes& meshes, size_t mesh, UInt32 a, UInt32 b, Float64 limit )
    {
        if ( a == b )
            return false;
        const TVector3& p = meshes.GetNormal( mesh, a );
        const TVector3& q = meshes.GetNormal( mesh, b );
        const MATH::TFloat64Vector3D wideP( p.x, p.y, p.z );
        const MATH::TFloat64Vector3D wideQ( q.x, q.y, q.z );
        const Float64 lengths = wideP.GetLength() * wideQ.GetLength();
        return lengths > 0.0 && wideP.Dot( wideQ ) < limit * lengths;
    }

    /** The neighbours of triangle t are those from begins[ t ] up to begins[ t + 1 ] */
    static void ListNeighbours( const GUCEF::vector< UInt32 >& pairs, UInt32 triangleCount, GUCEF::vector< UInt32 >& begins, GUCEF::vector< UInt32 >& neighbours )
    {
        begins.assign( (size_t) triangleCount + 1, 0 );
        for ( size_t i=0; i<pairs.size(); ++i )
            ++begins[ (size_t) pairs[ i ] + 1 ];
        for ( UInt32 t=0; t<triangleCount; ++t )
            begins[ t + 1 ] += begins[ t ];
        neighbours.resize( pairs.size() );
        GUCEF::vector< UInt32 > next( begins );
        for ( size_t i=0; i<pairs.size(); ++i )
            neighbours[ next[ pairs[ i ] ]++ ] = pairs[ i ^ 1 ];
    }

    GUCEF::vector< UInt32 > m_hardPairs;
    GUCEF::vector< UInt32 > m_softPairs;
    GUCEF::vector< TVector3 > m_normals;
    GUCEF::vector< UInt32 > m_groups;
};

/*-------------------------------------------------------------------------*/

TVector3
FiniteOrZero( const TVector3& v, Float32 scale )
{
    return v.IsFinite() ? TVector3( v.x * scale, v.y * scale, v.z * scale ) : TVector3( 0.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

/** Hands a mesh to xatlas, which copies it. 'hardEdges' is GUCEF_NULL when normals are only a hint */
bool
AddMeshToXatlas( xatlas::Atlas* atlas          ,
                 const CSourceMeshes& meshes   ,
                 size_t mesh                   ,
                 Float32 positionScale         ,
                 Float32 uvScale               ,
                 const CHardEdges* hardEdges   ,
                 CORE::CString& problem        )
{GUCEF_TRACE;

    const UInt32 vertexCount = meshes.GetVertexCount( mesh );
    const UInt32 triangleCount = meshes.GetTriangleCount( mesh );
    GUCEF::vector< TVector3 > positions( vertexCount );
    GUCEF::vector< TVector3 > normals;
    GUCEF::vector< TVector2 > uvs;
    GUCEF::vector< UInt32 > indices( (size_t) triangleCount * 3, 0 );
    for ( UInt32 v=0; v<vertexCount; ++v )
        positions[ v ] = FiniteOrZero( meshes.GetPosition( mesh, v ), positionScale );
    if ( GUCEF_NULL == hardEdges && meshes.HasNormals( mesh ) )
    {
        normals.resize( vertexCount );
        for ( UInt32 v=0; v<vertexCount; ++v )
            normals[ v ] = FiniteOrZero( meshes.GetNormal( mesh, v ), 1.0f );
    }
    if ( meshes.HasUvs( mesh ) )
    {
        uvs.resize( vertexCount );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const TVector2& uv = meshes.GetUv( mesh, v );
            uvs[ v ] = uv.IsFinite() ? TVector2( uv.x * uvScale, uv.y * uvScale ) : TVector2( 0.0f, 0.0f );
        }
    }
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        // three equal corners are a triangle that xatlas leaves out
        for ( UInt32 c=0; c<3 && meshes.IsFinite( mesh, t ); ++c )
            indices[ (size_t) t * 3 + c ] = meshes.GetIndex( mesh, t, c );
    }

    xatlas::MeshDecl declaration;
    declaration.vertexPositionData = &positions[ 0 ];
    declaration.vertexPositionStride = sizeof( TVector3 );
    declaration.vertexCount = vertexCount;
    if ( GUCEF_NULL != hardEdges )
    {
        declaration.vertexNormalData = &hardEdges->GetNormals()[ 0 ];
        declaration.vertexNormalStride = sizeof( TVector3 );
        declaration.faceMaterialData = &hardEdges->GetGroups()[ 0 ];
    }
    else
    if ( !normals.empty() )
    {
        declaration.vertexNormalData = &normals[ 0 ];
        declaration.vertexNormalStride = sizeof( TVector3 );
    }
    if ( !uvs.empty() )
    {
        declaration.vertexUvData = &uvs[ 0 ];
        declaration.vertexUvStride = sizeof( TVector2 );
    }
    declaration.indexData = &indices[ 0 ];
    declaration.indexCount = (UInt32) indices.size();
    declaration.indexFormat = xatlas::IndexFormat::UInt32;

    const xatlas::AddMeshError error = xatlas::AddMesh( atlas, declaration );
    if ( xatlas::AddMeshError::Success == error )
        return true;
    problem = "mesh ";
    problem += CORE::UInt32ToString( (UInt32) mesh );
    problem += " was rejected by xatlas: ";
    problem += xatlas::StringForEnum( error );
    return false;
}

/*-------------------------------------------------------------------------*/

/** Grows islands on the meshes and packs them with the options of xatlas */
bool
MakeCharts( const CSourceMeshes& meshes            ,
            Float32 positionScale                  ,
            Float32 uvScale                        ,
            Float32 hardEdgeAngle                  ,
            const xatlas::PackOptions& packOptions ,
            const MT::CTAtomic< bool >* cancelFlag ,
            CChartLayout& layout                   ,
            UInt32& pageCount                      ,
            UInt32& pageWidth                      ,
            UInt32& pageHeight                     ,
            CORE::CString& problem                 )
{GUCEF_TRACE;

    xatlas::ChartOptions chartOptions;
    for ( size_t m=0; m<meshes.GetCount(); ++m )
        chartOptions.useInputMeshUvs |= meshes.GetTriangleCount( m ) > 0 && meshes.HasUvs( m );

    GUCEF::vector< CHardEdges > hardEdges;
    if ( hardEdgeAngle < 180.0f )
    {
        chartOptions.normalSeamWeight = 1001.0f;    // above 1000 xatlas never crosses a seam of normals
        hardEdges.resize( meshes.GetCount() );
        for ( size_t m=0; m<meshes.GetCount(); ++m )
            hardEdges[ m ].Find( meshes, m, hardEdgeAngle );
    }

    // the second run has the islands of the first as groups, without a hard edge inside any
    for ( UInt32 run=0; run<2; ++run )
    {
        CXatlasScope scope( cancelFlag );
        xatlas::Atlas* atlas = scope.Get();
        for ( size_t m=0; m<meshes.GetCount(); ++m )
        {
            if ( 0 == meshes.GetTriangleCount( m ) )
                continue;
            if ( !AddMeshToXatlas( atlas, meshes, m, positionScale, uvScale, hardEdges.empty() ? GUCEF_NULL : &hardEdges[ m ], problem ) )
                return false;
        }
        xatlas::AddMeshJoin( atlas );
        xatlas::Generate( atlas, chartOptions, packOptions );
        if ( IsCancelled( cancelFlag ) )
        {
            problem = "the layout was cancelled";
            return false;
        }
        if ( 0 == atlas->width || 0 == atlas->height || 0 == atlas->atlasCount )
        {
            problem = "xatlas found no islands on the meshes";
            return false;
        }

        layout.Clear();
        UInt32 added = 0;
        for ( size_t m=0; m<meshes.GetCount(); ++m )
        {
            if ( meshes.GetTriangleCount( m ) > 0 )
            {
                const xatlas::Mesh& output = atlas->meshes[ added++ ];
                const UInt32 vertexBegin = layout.GetVertexCount();
                for ( UInt32 v=0; v<output.vertexCount; ++v )
                {
                    const xatlas::Vertex& vertex = output.vertexArray[ v ];
                    layout.AddVertex( vertex.xref, TVector2( vertex.uv[ 0 ], vertex.uv[ 1 ] ),
                                      vertex.chartIndex < 0 ? NO_CHART : (UInt32) vertex.chartIndex, vertex.atlasIndex < 0 ? 0 : (UInt32) vertex.atlasIndex );
                }
                for ( UInt32 i=0; i<output.indexCount; ++i )
                    layout.AddCorner( vertexBegin + output.indexArray[ i ] );
            }
            layout.EndMesh();
        }
        layout.SetChartCount( atlas->chartCount );
        pageCount = atlas->atlasCount;
        pageWidth = atlas->width;
        pageHeight = atlas->height;

        bool isSplitNeeded = false;
        for ( size_t m=0; m<hardEdges.size() && !isSplitNeeded; ++m )
            isSplitNeeded = hardEdges[ m ].HasHardEdgeInside( layout, m );
        if ( !isSplitNeeded )
            break;
        for ( size_t m=0; m<hardEdges.size(); ++m )
            hardEdges[ m ].SplitCharts( layout, m );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Takes the islands of the texture coordinates: triangles that share a coordinate are on one island */
void
FindCharts( const CSourceMeshes& meshes, CChartLayout& layout )
{GUCEF_TRACE;

    layout.Clear();
    UInt32 chartCount = 0;
    GUCEF::vector< UInt32 > order;
    GUCEF::vector< UInt32 > chartOfSet;
    for ( size_t m=0; m<meshes.GetCount(); ++m )
    {
        const UInt32 vertexCount = meshes.GetVertexCount( m );
        const UInt32 triangleCount = meshes.GetTriangleCount( m );
        const UInt32 vertexBegin = layout.GetVertexCount();
        CConnectedSets sets( vertexCount );
        order.clear();
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            layout.AddVertex( v, meshes.GetUv( m, v ), NO_CHART, 0 );
            if ( meshes.GetUv( m, v ).IsFinite() )
                order.push_back( v );
        }
        std::sort( order.begin(), order.end(), CUvLess( meshes, m ) );
        for ( size_t i=1; i<order.size(); ++i )
        {
            if ( meshes.GetUv( m, order[ i ] ) == meshes.GetUv( m, order[ i - 1 ] ) )
                sets.Unite( order[ i ], order[ i - 1 ] );
        }
        for ( UInt32 t=0; t<triangleCount; ++t )
        {
            for ( UInt32 c=0; c<3; ++c )
                layout.AddCorner( vertexBegin + meshes.GetIndex( m, t, c ) );
            if ( meshes.GetUvArea( m, t ) <= 0.0 )
                continue;
            sets.Unite( meshes.GetIndex( m, t, 0 ), meshes.GetIndex( m, t, 1 ) );
            sets.Unite( meshes.GetIndex( m, t, 0 ), meshes.GetIndex( m, t, 2 ) );
        }
        layout.EndMesh();

        chartOfSet.assign( vertexCount, NO_CHART );
        for ( UInt32 t=0; t<triangleCount; ++t )
        {
            if ( meshes.GetUvArea( m, t ) <= 0.0 )
                continue;
            const UInt32 set = sets.Find( meshes.GetIndex( m, t, 0 ) );
            if ( NO_CHART == chartOfSet[ set ] )
                chartOfSet[ set ] = chartCount++;
            for ( UInt32 c=0; c<3; ++c )
                layout.SetChart( vertexBegin + meshes.GetIndex( m, t, c ), chartOfSet[ set ] );
        }
    }
    layout.SetChartCount( chartCount );
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives every island the size its weight asks for, times 'density'. With 'isBySurface' the size is that of its triangles on the surface,
 *  otherwise the one it has.
 */
void
ScaleCharts( const CSourceMeshes& meshes, bool isBySurface, Float64 density, CChartLayout& layout )
{GUCEF_TRACE;

    const UInt32 chartCount = layout.GetChartCount();
    GUCEF::vector< Float64 > uvAreas;
    GUCEF::vector< Float64 > surfaceAreas( chartCount, 0.0 );
    GUCEF::vector< Float64 > weighted( chartCount, 0.0 );
    GUCEF::vector< Float64 > weightSums( chartCount, 0.0 );
    GUCEF::vector< UInt32 > triangleCounts( chartCount, 0 );
    layout.GetChartAreas( uvAreas );
    for ( size_t m=0; m<meshes.GetCount(); ++m )
    {
        const UInt32 begin = layout.GetTriangleBegin( m );
        for ( UInt32 t=begin; t<layout.GetTriangleEnd( m ); ++t )
        {
            const UInt32 chart = layout.GetTriangleChart( t );
            if ( NO_CHART == chart )
                continue;
            const Float64 area = meshes.GetArea( m, t - begin );
            const Float64 weight = meshes.GetWeight( m, t - begin );
            surfaceAreas[ chart ] += area;
            weighted[ chart ] += area * weight;
            weightSums[ chart ] += weight;
            ++triangleCounts[ chart ];
        }
    }

    GUCEF::vector< Float64 > scales( chartCount, 0.0 );
    for ( UInt32 c=0; c<chartCount; ++c )
    {
        if ( 0 == triangleCounts[ c ] || uvAreas[ c ] <= 0.0 )
            continue;
        const Float64 weight = surfaceAreas[ c ] > 0.0 ? weighted[ c ] / surfaceAreas[ c ] : weightSums[ c ] / triangleCounts[ c ];
        scales[ c ] = density * weight * ( isBySurface ? sqrt( surfaceAreas[ c ] / uvAreas[ c ] ) : 1.0 );
    }

    // coordinates from the corner of the island keep their precision
    GUCEF::vector< Float64 > lowX( chartCount, 1.0e+300 );
    GUCEF::vector< Float64 > lowY( chartCount, 1.0e+300 );
    for ( UInt32 v=0; v<layout.GetVertexCount(); ++v )
    {
        const UInt32 chart = layout.GetChart( v );
        if ( NO_CHART == chart )
            continue;
        lowX[ chart ] = TFloat64Traits::Min( lowX[ chart ], layout.GetUv( v ).x );
        lowY[ chart ] = TFloat64Traits::Min( lowY[ chart ], layout.GetUv( v ).y );
    }
    for ( UInt32 v=0; v<layout.GetVertexCount(); ++v )
    {
        const UInt32 chart = layout.GetChart( v );
        if ( NO_CHART == chart || scales[ chart ] <= 0.0 )
        {
            layout.SetUv( v, TVector2( 0.0f, 0.0f ) );
            continue;
        }
        layout.SetUv( v, TVector2( (Float32) ( ( layout.GetUv( v ).x - lowX[ chart ] ) * scales[ chart ] ),
                                   (Float32) ( ( layout.GetUv( v ).y - lowY[ chart ] ) * scales[ chart ] ) ) );
    }
}

/*-------------------------------------------------------------------------*/

/** Places the islands of a layout, which keep their size relative to each other, with one scale for all */
class CChartPlacer
{
    public:

    CChartPlacer( const CChartLayout& layout, const xatlas::PackOptions& options, const MT::CTAtomic< bool >* cancelFlag )
        : m_layout( &layout )
        , m_options( options )
        , m_cancelFlag( cancelFlag )
        , m_scope( cancelFlag )
        , m_areas()
        , m_placed()
    {
        // one mesh for all: xatlas finds the islands again by their number, equal coordinates of two islands do not join them
        GUCEF::vector< UInt32 > indices( (size_t) layout.GetTriangleCount() * 3, 0 );
        GUCEF::vector< UInt32 > charts( layout.GetTriangleCount(), NO_CHART );
        for ( UInt32 t=0; t<layout.GetTriangleCount(); ++t )
        {
            charts[ t ] = layout.GetTriangleChart( t );
            for ( UInt32 c=0; c<3 && NO_CHART != charts[ t ]; ++c )
                indices[ (size_t) t * 3 + c ] = layout.GetCorner( t, c );
        }
        xatlas::UvMeshDecl declaration;
        declaration.vertexUvData = &layout.GetUvs()[ 0 ];
        declaration.vertexStride = sizeof( TVector2 );
        declaration.vertexCount = layout.GetVertexCount();
        declaration.indexData = &indices[ 0 ];
        declaration.indexCount = (UInt32) indices.size();
        declaration.indexFormat = xatlas::IndexFormat::UInt32;
        declaration.faceMaterialData = &charts[ 0 ];
        if ( xatlas::AddMeshError::Success == xatlas::AddUvMesh( m_scope.Get(), declaration ) )
            xatlas::ComputeCharts( m_scope.Get() );
        layout.GetChartAreas( m_areas );
    }

    /** Packs with 'scale'. False when xatlas made no page */
    bool Place( Float64 scale )
    {
        m_options.texelsPerUnit = (Float32) scale;
        xatlas::PackCharts( m_scope.Get(), m_options );
        const xatlas::Atlas* atlas = m_scope.Get();
        if ( IsCancelled( m_cancelFlag ) || 0 == atlas->atlasCount || 0 == atlas->width || 0 == atlas->height || 1 != atlas->meshCount )
            return false;
        m_placed = *m_layout;
        const xatlas::Mesh& output = atlas->meshes[ 0 ];
        for ( UInt32 v=0; v<output.vertexCount; ++v )
        {
            const xatlas::Vertex& vertex = output.vertexArray[ v ];
            m_placed.SetUv( v, TVector2( vertex.uv[ 0 ], vertex.uv[ 1 ] ) );
            m_placed.SetChart( v, vertex.chartIndex < 0 ? NO_CHART : (UInt32) vertex.chartIndex );
            m_placed.SetPage( v, vertex.atlasIndex < 0 ? 0 : (UInt32) vertex.atlasIndex );
        }
        m_placed.SetChartCount( atlas->chartCount );
        return true;
    }

    /** Whether the last Place() put everything on one page without shrinking an island that is larger than the page */
    bool IsOnePage( Float64 scale ) const
    {
        if ( 1 != m_scope.Get()->atlasCount )
            return false;
        GUCEF::vector< Float64 > before( m_areas.size(), 0.0 );
        GUCEF::vector< Float64 > after( m_areas.size(), 0.0 );
        for ( UInt32 t=0; t<m_layout->GetTriangleCount(); ++t )
        {
            const UInt32 chart = m_layout->GetTriangleChart( t );
            if ( NO_CHART == chart || NO_CHART == m_placed.GetTriangleChart( t ) )
                continue;
            before[ chart ] += m_layout->GetTriangleArea( t ) * scale * scale;
            after[ chart ] += m_placed.GetTriangleArea( t );
        }
        for ( size_t c=0; c<before.size(); ++c )
        {
            if ( after[ c ] < before[ c ] * 0.98 )
                return false;
        }
        return true;
    }

    const CChartLayout& GetPlaced( void ) const                                 { return m_placed; }
    UInt32 GetPageCount( void ) const                                           { return m_scope.Get()->atlasCount; }
    UInt32 GetPageWidth( void ) const                                           { return m_scope.Get()->width; }
    UInt32 GetPageHeight( void ) const                                          { return m_scope.Get()->height; }

    /** Finds the largest scale that puts everything on one page. False when there is none that leaves the largest island a texel */
    bool FillPage( CChartLayout& best, CORE::CString& problem )
    {
        const Float64 page = m_options.resolution;
        const Float64 padding = 2.0 * m_options.padding;
        Float64 largest = 0.0;
        Float64 total = 0.0;
        Float64 sides = 0.0;
        Float64 count = 0.0;
        for ( size_t c=0; c<m_areas.size(); ++c )
        {
            if ( m_areas[ c ] <= 0.0 )
                continue;
            largest = TFloat64Traits::Max( largest, m_areas[ c ] );
            total += m_areas[ c ];
            sides += sqrt( m_areas[ c ] );
            count += 1.0;
        }
        if ( largest <= 0.0 )
        {
            problem = "the islands have no area";
            return false;
        }

        // An island of the area a takes at least ( sqrt( a ) + padding )^2 with the padding around it, whatever its shape, and the page has
        // the padding once around it: islands that do not lie on themselves fit at no larger scale than the one where that fills the page.
        const Float64 room = ( page + padding ) * ( page + padding ) - padding * padding * count;
        const Float64 smallestScale = 1.0 / sqrt( largest );
        bool isFound = false;
        if ( room > 0.0 )
        {
            const Float64 half = padding * sides;
            const Float64 bound = room / ( half + sqrt( half * half + total * room ) );
            Float64 scale = TFloat64Traits::Max( bound * 0.9, smallestScale );
            Float64 step = 0.88;
            Float64 fits = 0.0;

            // Random places are tried first. Then all places, which often gives a larger scale, where there are not too many of them
            const Float64 placesPerSide = m_options.blockAlign ? page / 4.0 : page;
            const UInt32 wayCount = placesPerSide <= MAX_EXHAUSTIVE_PLACES_PER_SIDE ? 2 : 1;
            for ( UInt32 way=0; way<wayCount; ++way )
            {
                if ( 1 == way )
                {
                    m_options.bruteForce = true;
                    scale = isFound ? fits * 1.06 : smallestScale;
                    step = 0.97;
                }
                Float64 fails = 0.0;
                while ( !isFound || fails <= 0.0 || fails > fits * SCALE_PRECISION )
                {
                    const bool isPlaced = Place( scale );
                    if ( IsCancelled( m_cancelFlag ) )
                    {
                        problem = "the layout was cancelled";
                        return false;
                    }
                    if ( isPlaced && IsOnePage( scale ) )
                    {
                        best = m_placed;
                        fits = scale;
                        isFound = true;
                    }
                    else
                    {
                        fails = scale;
                        if ( scale <= smallestScale )
                            break;
                    }

                    if ( isFound && fails > 0.0 )
                        scale = sqrt( fits * fails );
                    else
                    {
                        scale = isFound ? scale / step : TFloat64Traits::Max( scale * step, smallestScale );
                        step = TFloat64Traits::Max( step * step, 0.25 );
                    }
                }
            }
        }
        if ( isFound )
            return true;
        problem = CORE::UInt32ToString( (UInt32) count );
        problem += " islands do not fit on a page of ";
        problem += CORE::UInt32ToString( m_options.resolution );
        problem += " texels";
        return false;
    }

    private:

    CChartPlacer( const CChartPlacer& );
    CChartPlacer& operator=( const CChartPlacer& );

    const CChartLayout* m_layout;
    xatlas::PackOptions m_options;
    const MT::CTAtomic< bool >* m_cancelFlag;
    CXatlasScope m_scope;
    GUCEF::vector< Float64 > m_areas;
    CChartLayout m_placed;
};

/*-------------------------------------------------------------------------*/

/** The number of texels of a page with their centre inside a triangle */
UInt64
CountCoveredTexels( const CChartLayout& layout, UInt32 page, UInt32 width, UInt32 height, GUCEF::vector< UInt8 >& texels )
{GUCEF_TRACE;

    texels.assign( (size_t) width * height, 0 );
    UInt64 covered = 0;
    for ( UInt32 t=0; t<layout.GetTriangleCount(); ++t )
    {
        if ( NO_CHART == layout.GetTriangleChart( t ) || layout.GetPage( layout.GetCorner( t, 0 ) ) != page )
            continue;
        Float64 lowY = height;
        Float64 highY = 0.0;
        for ( UInt32 c=0; c<3; ++c )
        {
            lowY = TFloat64Traits::Min( lowY, layout.GetUv( layout.GetCorner( t, c ) ).y );
            highY = TFloat64Traits::Max( highY, layout.GetUv( layout.GetCorner( t, c ) ).y );
        }
        highY = TFloat64Traits::Min( highY, height );
        for ( UInt32 y=(UInt32) ceil( TFloat64Traits::Max( lowY - 0.5, 0.0 ) ); y + 0.5 <= highY; ++y )
        {
            // the part of the row between the edges that cross it
            const Float64 rowY = y + 0.5;
            Float64 left = width;
            Float64 right = 0.0;
            for ( UInt32 c=0; c<3; ++c )
            {
                const TVector2& a = layout.GetUv( layout.GetCorner( t, c ) );
                const TVector2& b = layout.GetUv( layout.GetCorner( t, ( c + 1 ) % 3 ) );
                if ( a.y == b.y || rowY < TFloat64Traits::Min( a.y, b.y ) || rowY > TFloat64Traits::Max( a.y, b.y ) )
                    continue;
                const Float64 x = a.x + ( (Float64) b.x - a.x ) * ( rowY - a.y ) / ( (Float64) b.y - a.y );
                left = TFloat64Traits::Min( left, x );
                right = TFloat64Traits::Max( right, x );
            }
            right = TFloat64Traits::Min( right, width );
            for ( UInt32 x=(UInt32) ceil( TFloat64Traits::Max( left - 0.5, 0.0 ) ); x + 0.5 <= right; ++x )
            {
                UInt8& texel = texels[ (size_t) y * width + x ];
                covered += 0 == texel ? 1 : 0;
                texel = 1;
            }
        }
    }
    return covered;
}

}

/*-------------------------------------------------------------------------*/

CUvChartPacker::CUvChartPacker( void )
    : m_layout( LAYOUT_NEW )
    , m_pageSize( 1024 )
    , m_texelsPerUnit( 0.0f )
    , m_padding( 2 )
    , m_isBlockAligned( false )
    , m_hardEdgeAngle( 180.0f )
    , m_sourcePositions()
    , m_sourceNormals()
    , m_sourceUvs()
    , m_sourceIndices()
    , m_sourceWeights()
    , m_meshes()
    , m_pageCount( 0 )
    , m_pageWidth( 0 )
    , m_pageHeight( 0 )
    , m_chartCount( 0 )
    , m_cover( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUvChartPacker::~CUvChartPacker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUvChartPacker::AddMesh( const TVector3Vector& positions ,
                         const TVector3Vector& normals   ,
                         const TVector2Vector& uvs       ,
                         const TUInt32Vector& indices    ,
                         const TFloatVector& weights     )
{GUCEF_TRACE;

    if ( ( !normals.empty() && normals.size() != positions.size() ) ||
         ( !uvs.empty() && uvs.size() != positions.size() )         ||
         0 != indices.size() % 3                                    ||
         ( !weights.empty() && weights.size() != indices.size() / 3 ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvChartPacker: mesh " << (UInt32) m_sourcePositions.size() << " has arrays whose sizes do not fit each other" );
        return false;
    }
    for ( size_t i=0; i<indices.size(); ++i )
    {
        if ( indices[ i ] >= positions.size() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvChartPacker: mesh " << (UInt32) m_sourcePositions.size() << " has an index outside its vertices" );
            return false;
        }
    }
    for ( size_t i=0; i<weights.size(); ++i )
    {
        if ( !( weights[ i ] > 0.0f ) || !MATH::CTNumericTraits< Float32 >::IsFinite( weights[ i ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvChartPacker: mesh " << (UInt32) m_sourcePositions.size() << " has a weight that is not above 0" );
            return false;
        }
    }

    ClearResult();
    m_sourcePositions.push_back( positions );
    m_sourceNormals.push_back( normals );
    m_sourceUvs.push_back( uvs );
    m_sourceIndices.push_back( indices );
    m_sourceWeights.push_back( weights );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUvChartPacker::ClearResult( void )
{GUCEF_TRACE;

    m_meshes.clear();
    m_pageCount = 0;
    m_pageWidth = 0;
    m_pageHeight = 0;
    m_chartCount = 0;
    m_cover = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CUvChartPacker::Clear( void )
{GUCEF_TRACE;

    ClearResult();
    m_sourcePositions.clear();
    m_sourceNormals.clear();
    m_sourceUvs.clear();
    m_sourceIndices.clear();
    m_sourceWeights.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUvChartPacker::Generate( const MT::CTAtomic< bool >* cancelFlag, CORE::CString& problem )
{GUCEF_TRACE;

    ClearResult();
    problem.Clear();

    const CSourceMeshes meshes( m_sourcePositions, m_sourceNormals, m_sourceUvs, m_sourceIndices, m_sourceWeights );
    UInt64 triangleCount = 0;
    UInt64 vertexCount = 0;
    Float64 surfaceArea = 0.0;
    Float64 uvArea = 0.0;
    for ( size_t m=0; m<meshes.GetCount(); ++m )
    {
        if ( LAYOUT_PACK_ISLANDS == m_layout && !meshes.HasUvs( m ) && meshes.GetTriangleCount( m ) > 0 )
        {
            problem = "mesh ";
            problem += CORE::UInt32ToString( (UInt32) m );
            problem += " has no texture coordinates to take islands from";
            return false;
        }
        triangleCount += meshes.GetTriangleCount( m );
        vertexCount += meshes.GetVertexCount( m );
        for ( UInt32 t=0; t<meshes.GetTriangleCount( m ); ++t )
        {
            surfaceArea += meshes.GetArea( m, t );
            uvArea += meshes.GetUvArea( m, t );
        }
    }
    if ( IsCancelled( cancelFlag ) )
    {
        problem = "the layout was cancelled";
        return false;
    }
    if ( 0 == triangleCount )
    {
        m_meshes.resize( meshes.GetCount() );
        return true;    // nothing to lay out: no pages
    }
    // xatlas keeps its padding around every island, so between two of them it is there twice
    const UInt32 islandPadding = m_padding / 2 + m_padding % 2;
    if ( 0 == m_pageSize || m_pageSize > MAX_PADDED_PAGE_SIZE || islandPadding > ( MAX_PADDED_PAGE_SIZE - m_pageSize ) / 2 )
    {
        problem = "a page of ";
        problem += CORE::UInt32ToString( m_pageSize );
        problem += " texels with a padding of ";
        problem += CORE::UInt32ToString( m_padding );
        problem += " is not possible";
        return false;
    }
    if ( triangleCount * 3 >= NO_CHART || vertexCount + triangleCount * 3 >= NO_CHART )
    {
        problem = "the meshes have too many triangles";
        return false;
    }
    if ( ( LAYOUT_PACK_ISLANDS == m_layout ? uvArea : surfaceArea ) <= 0.0 )
    {
        problem = "no triangle has an area";
        return false;
    }

    xatlas::PackOptions packOptions;
    packOptions.resolution = m_pageSize;
    packOptions.maxChartSize = m_pageSize;
    packOptions.padding = islandPadding;
    packOptions.blockAlign = m_isBlockAligned;
    packOptions.bilinear = true;
    packOptions.bruteForce = false;
    packOptions.createImage = false;

    const bool isOnePage = !( m_texelsPerUnit > 0.0f );
    CChartLayout layout;
    if ( LAYOUT_NEW == m_layout && !isOnePage && !meshes.HasWeights() )
    {
        packOptions.texelsPerUnit = m_texelsPerUnit;
        if ( !MakeCharts( meshes, 1.0f, 1.0f, m_hardEdgeAngle, packOptions, cancelFlag, layout, m_pageCount, m_pageWidth, m_pageHeight, problem ) )
        {
            ClearResult();
            return false;
        }
    }
    else
    {
        // first the shapes of the islands, then their sizes, then their places
        CChartLayout shapes;
        if ( LAYOUT_NEW == m_layout )
        {
            // xatlas compares areas with fixed limits: a triangle has the mean area 1 for it, whatever the unit of the mesh is
            xatlas::PackOptions shapeOptions;
            shapeOptions.texelsPerUnit = (Float32) ( SHAPE_PAGE_SIZE / sqrt( (Float64) triangleCount ) );
            shapeOptions.maxChartSize = (UInt32) SHAPE_PAGE_SIZE * 2;
            shapeOptions.bilinear = false;
            shapeOptions.rotateCharts = false;
            const Float32 positionScale = (Float32) sqrt( triangleCount / surfaceArea );
            const Float32 uvScale = uvArea > 0.0 ? (Float32) sqrt( triangleCount / uvArea ) : 1.0f;
            UInt32 unused = 0;
            if ( !MakeCharts( meshes, positionScale, uvScale, m_hardEdgeAngle, shapeOptions, cancelFlag, shapes, unused, unused, unused, problem ) )
                return false;
        }
        else
        {
            FindCharts( meshes, shapes );
            packOptions.rotateCharts = false;   // xatlas mirrors an island when it turns it by a right angle
        }

        // for one page the islands have the area of the page together at the scale 1
        const Float64 density = isOnePage ? m_pageSize / sqrt( LAYOUT_NEW == m_layout ? surfaceArea : uvArea ) : m_texelsPerUnit;
        ScaleCharts( meshes, LAYOUT_NEW == m_layout, density, shapes );

        CChartPlacer placer( shapes, packOptions, cancelFlag );
        if ( isOnePage )
        {
            if ( !placer.FillPage( layout, problem ) )
                return false;
            m_pageCount = 1;
            m_pageWidth = m_pageSize;
            m_pageHeight = m_pageSize;
        }
        else
        {
            if ( !placer.Place( 1.0 ) )
            {
                problem = IsCancelled( cancelFlag ) ? "the layout was cancelled" : "xatlas could not place the islands";
                return false;
            }
            layout = placer.GetPlaced();
            m_pageCount = placer.GetPageCount();
            m_pageWidth = placer.GetPageWidth();
            m_pageHeight = placer.GetPageHeight();
        }
    }
    m_chartCount = layout.GetChartCount();

    UInt64 covered = 0;
    GUCEF::vector< UInt8 > texels;
    for ( UInt32 p=0; p<m_pageCount; ++p )
        covered += CountCoveredTexels( layout, p, m_pageWidth, m_pageHeight, texels );
    m_cover = (Float32) ( (Float64) covered / ( (Float64) m_pageWidth * m_pageHeight * m_pageCount ) );

    const Float32 inverseWidth = 1.0f / (Float32) m_pageWidth;
    const Float32 inverseHeight = 1.0f / (Float32) m_pageHeight;
    m_meshes.resize( meshes.GetCount() );
    GUCEF::vector< UInt32 > resultVertices( layout.GetVertexCount(), NO_CHART );
    GUCEF::vector< UInt32 > placedVertices;
    for ( size_t m=0; m<meshes.GetCount(); ++m )
    {
        CUvAtlasMesh& result = m_meshes[ m ];
        const UInt32 triangleBegin = layout.GetTriangleBegin( m );
        const UInt32 triangleEnd = layout.GetTriangleEnd( m );
        bool isAllPlaced = true;
        for ( UInt32 t=triangleBegin; t<triangleEnd; ++t )
        {
            const bool isPlaced = NO_CHART != layout.GetTriangleChart( t );
            isAllPlaced = isAllPlaced && isPlaced;
            for ( UInt32 c=0; c<3 && isPlaced; ++c )
                resultVertices[ layout.GetCorner( t, c ) ] = 0;
        }
        for ( UInt32 v=layout.GetVertexBegin( m ); v<layout.GetVertexEnd( m ); ++v )
        {
            if ( NO_CHART == resultVertices[ v ] )
                continue;
            resultVertices[ v ] = (UInt32) result.m_sourceVertices.size();
            result.m_sourceVertices.push_back( layout.GetSource( v ) );
            result.m_uvs.push_back( TVector2( layout.GetUv( v ).x * inverseWidth, layout.GetUv( v ).y * inverseHeight ) );
        }
        if ( !isAllPlaced )
        {
            // a vertex of the layout for every source vertex that has one
            placedVertices.assign( meshes.GetVertexCount( m ), NO_CHART );
            for ( UInt32 v=layout.GetVertexEnd( m ); v>layout.GetVertexBegin( m ); --v )
            {
                if ( NO_CHART != resultVertices[ v - 1 ] )
                    placedVertices[ layout.GetSource( v - 1 ) ] = v - 1;
            }
        }
        result.m_triangles.reserve( (size_t) ( triangleEnd - triangleBegin ) * 3 );
        result.m_pages.reserve( triangleEnd - triangleBegin );
        for ( UInt32 t=triangleBegin; t<triangleEnd; ++t )
        {
            if ( NO_CHART != layout.GetTriangleChart( t ) )
            {
                for ( UInt32 c=0; c<3; ++c )
                    result.m_triangles.push_back( resultVertices[ layout.GetCorner( t, c ) ] );
                result.m_pages.push_back( layout.GetPage( layout.GetCorner( t, 0 ) ) );
                continue;
            }
            UInt32 neighbour = NO_CHART;
            for ( UInt32 c=0; c<3 && NO_CHART == neighbour; ++c )
                neighbour = placedVertices[ meshes.GetIndex( m, t - triangleBegin, c ) ];
            const TVector2 uv = NO_CHART == neighbour ? TVector2( 0.0f, 0.0f ) : result.m_uvs[ resultVertices[ neighbour ] ];
            for ( UInt32 c=0; c<3; ++c )
            {
                result.m_triangles.push_back( (UInt32) result.m_sourceVertices.size() );
                result.m_sourceVertices.push_back( meshes.GetIndex( m, t - triangleBegin, c ) );
                result.m_uvs.push_back( uv );
            }
            result.m_pages.push_back( NO_CHART == neighbour ? 0 : layout.GetPage( neighbour ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
