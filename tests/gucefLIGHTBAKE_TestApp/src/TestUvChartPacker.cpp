/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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

#include <utility>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H
#include "gucefLIGHTBAKE_CBakeParallelRunner.h"
#define GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H
#endif /* GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H ? */

#ifndef GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H
#include "gucefLIGHTBAKE_CIBakeWorkProcessor.h"
#define GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H
#endif /* GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H ? */

#include "TestUvChartPacker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A mesh as the packer takes it */
class CTestArticle
{
    public:

    UInt32 AddVertex( const TVector3& position, const TVector3& normal, const TVector2& uv )
    {
        m_positions.push_back( position );
        m_normals.push_back( normal );
        m_uvs.push_back( uv );
        return (UInt32) ( m_positions.size() - 1 );
    }

    void AddTriangle( UInt32 a, UInt32 b, UInt32 c, Float32 weight )
    {
        m_indices.push_back( a );
        m_indices.push_back( b );
        m_indices.push_back( c );
        m_weights.push_back( weight );
    }

    /** A quad with vertices of its own, its normal that of its plane and its texture coordinates from 'uvLow' to 'uvHigh' */
    void AddQuad( const TVector3& a, const TVector3& b, const TVector3& c, const TVector3& d, const TVector2& uvLow, const TVector2& uvHigh, Float32 weight )
    {
        const TVector3 normal = ( b - a ).Cross( c - a ).Normalized();
        const UInt32 first = AddVertex( a, normal, uvLow );
        AddVertex( b, normal, TVector2( uvHigh.x, uvLow.y ) );
        AddVertex( c, normal, uvHigh );
        AddVertex( d, normal, TVector2( uvLow.x, uvHigh.y ) );
        AddTriangle( first, first + 1, first + 2, weight );
        AddTriangle( first, first + 2, first + 3, weight );
    }

    /** A flat rectangle in the plane z = 0 whose texture coordinates are its place in texels */
    void AddPlate( Float32 x, Float32 y, Float32 width, Float32 height, Float32 weight )
    {
        AddQuad( TVector3( x, y, 0.0f ), TVector3( x + width, y, 0.0f ), TVector3( x + width, y + height, 0.0f ), TVector3( x, y + height, 0.0f ),
                 TVector2( x, y ), TVector2( x + width, y + height ), weight );
    }

    /** A box with six sides of their own; the top has the weight 'top', the bottom 'bottom', the others 1 */
    void AddBox( const TVector3& centre, const TVector3& half, Float32 top, Float32 bottom )
    {
        const TVector2 low( 0.0f, 0.0f );
        const TVector2 high( 1.0f, 1.0f );
        TVector3 p[ 8 ];
        for ( UInt32 i=0; i<8; ++i )
            p[ i ] = TVector3( centre.x + ( 0 != ( i & 1 ) ? half.x : -half.x ), centre.y + ( 0 != ( i & 2 ) ? half.y : -half.y ), centre.z + ( 0 != ( i & 4 ) ? half.z : -half.z ) );
        AddQuad( p[ 2 ], p[ 6 ], p[ 7 ], p[ 3 ], low, high, top );
        AddQuad( p[ 0 ], p[ 1 ], p[ 5 ], p[ 4 ], low, high, bottom );
        AddQuad( p[ 0 ], p[ 4 ], p[ 6 ], p[ 2 ], low, high, 1.0f );
        AddQuad( p[ 1 ], p[ 3 ], p[ 7 ], p[ 5 ], low, high, 1.0f );
        AddQuad( p[ 0 ], p[ 2 ], p[ 3 ], p[ 1 ], low, high, 1.0f );
        AddQuad( p[ 4 ], p[ 5 ], p[ 7 ], p[ 6 ], low, high, 1.0f );
    }

    /** A smooth ball with shared vertices */
    void AddBall( const TVector3& centre, Float32 radius, UInt32 rings )
    {
        const UInt32 sides = rings * 2;
        const UInt32 first = (UInt32) m_positions.size();
        for ( UInt32 r=0; r<=rings; ++r )
        {
            const Float64 polar = MATH::CTMathConstants< Float64 >::Pi() * r / rings;
            const UInt32 count = 0 == r || rings == r ? 1 : sides;
            for ( UInt32 s=0; s<count; ++s )
            {
                const Float64 turn = MATH::CTMathConstants< Float64 >::TwoPi() * s / sides;
                const TVector3 normal( (Float32) ( sin( polar ) * cos( turn ) ), (Float32) cos( polar ), (Float32) ( sin( polar ) * sin( turn ) ) );
                AddVertex( centre + normal * radius, normal, TVector2( (Float32) s, (Float32) r ) );
            }
        }
        const UInt32 last = (UInt32) m_positions.size() - 1;
        for ( UInt32 s=0; s<sides; ++s )
        {
            const UInt32 next = ( s + 1 ) % sides;
            AddTriangle( first, first + 1 + next, first + 1 + s, 1.0f );
            for ( UInt32 r=0; r+2<rings; ++r )
            {
                const UInt32 ring = first + 1 + r * sides;
                AddTriangle( ring + s, ring + next, ring + sides + s, 1.0f );
                AddTriangle( ring + next, ring + sides + next, ring + sides + s, 1.0f );
            }
            AddTriangle( last, last - sides + s, last - sides + next, 1.0f );
        }
    }

    /** The side of a tube with 'sides' flat faces around the y axis, every face with vertices and a normal of its own, and two caps */
    void AddFacetedTube( UInt32 sides )
    {
        const TVector2 low( 0.0f, 0.0f );
        const TVector2 high( 1.0f, 1.0f );
        const UInt32 top = AddVertex( TVector3( 0.0f, 1.0f, 0.0f ), TVector3( 0.0f, 1.0f, 0.0f ), low );
        const UInt32 bottom = AddVertex( TVector3( 0.0f, -1.0f, 0.0f ), TVector3( 0.0f, -1.0f, 0.0f ), low );
        for ( UInt32 s=0; s<sides; ++s )
        {
            const Float64 a = MATH::CTMathConstants< Float64 >::TwoPi() * s / sides;
            const Float64 b = MATH::CTMathConstants< Float64 >::TwoPi() * ( ( s + 1 ) % sides ) / sides;
            const Float32 ax = (Float32) cos( a );
            const Float32 az = (Float32) sin( a );
            const Float32 bx = (Float32) cos( b );
            const Float32 bz = (Float32) sin( b );
            AddQuad( TVector3( ax, -1.0f, az ), TVector3( ax, 1.0f, az ), TVector3( bx, 1.0f, bz ), TVector3( bx, -1.0f, bz ), low, high, 1.0f );
            const UInt32 topA = AddVertex( TVector3( ax, 1.0f, az ), TVector3( 0.0f, 1.0f, 0.0f ), low );
            const UInt32 topB = AddVertex( TVector3( bx, 1.0f, bz ), TVector3( 0.0f, 1.0f, 0.0f ), low );
            AddTriangle( top, topB, topA, 1.0f );
            const UInt32 bottomA = AddVertex( TVector3( ax, -1.0f, az ), TVector3( 0.0f, -1.0f, 0.0f ), low );
            const UInt32 bottomB = AddVertex( TVector3( bx, -1.0f, bz ), TVector3( 0.0f, -1.0f, 0.0f ), low );
            AddTriangle( bottom, bottomA, bottomB, 1.0f );
        }
    }

    void Scale( Float32 factor )
    {
        for ( size_t v=0; v<m_positions.size(); ++v )
            m_positions[ v ] = m_positions[ v ] * factor;
    }

    void SetNormal( UInt32 vertex, const TVector3& normal )     { m_normals[ vertex ] = normal; }
    void SetUv( UInt32 vertex, const TVector2& uv )             { m_uvs[ vertex ] = uv; }

    bool AddTo( CUvChartPacker& packer, bool withUvs ) const
    {
        return packer.AddMesh( m_positions, m_normals, withUvs ? m_uvs : CUvChartPacker::TVector2Vector(), m_indices, m_weights );
    }

    UInt32 GetTriangleCount( void ) const                       { return (UInt32) ( m_indices.size() / 3 ); }
    UInt32 GetIndex( UInt32 triangle, UInt32 corner ) const     { return m_indices[ (size_t) triangle * 3 + corner ]; }
    const TVector3& GetPosition( UInt32 vertex ) const          { return m_positions[ vertex ]; }
    const TVector3& GetNormal( UInt32 vertex ) const            { return m_normals[ vertex ]; }
    const TVector2& GetUv( UInt32 vertex ) const                { return m_uvs[ vertex ]; }

    Float64 GetArea( UInt32 triangle ) const
    {
        const TVector3& a = m_positions[ GetIndex( triangle, 0 ) ];
        return 0.5 * ( m_positions[ GetIndex( triangle, 1 ) ] - a ).Cross( m_positions[ GetIndex( triangle, 2 ) ] - a ).GetLength();
    }

    private:

    CUvChartPacker::TVector3Vector m_positions;
    CUvChartPacker::TVector3Vector m_normals;
    CUvChartPacker::TVector2Vector m_uvs;
    CUvChartPacker::TUInt32Vector m_indices;
    CUvChartPacker::TFloatVector m_weights;
};

/*-------------------------------------------------------------------------*/

/** A triangle of a layout in the texels of its page */
class CLaidTriangle
{
    public:

    CLaidTriangle( const CUvChartPacker& packer, const CUvAtlasMesh& mesh, UInt32 triangle, UInt32 island )
        : m_page( mesh.GetTrianglePage( triangle ) )
        , m_island( island )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const TVector2& uv = mesh.GetLightmapUv( mesh.GetIndex( triangle, c ) );
            m_x[ c ] = (Float64) uv.x * packer.GetPageWidth();
            m_y[ c ] = (Float64) uv.y * packer.GetPageHeight();
        }
    }

    UInt32 GetPage( void ) const                { return m_page; }
    UInt32 GetIsland( void ) const              { return m_island; }
    Float64 GetX( UInt32 corner ) const         { return m_x[ corner ]; }
    Float64 GetY( UInt32 corner ) const         { return m_y[ corner ]; }
    Float64 GetLowX( void ) const               { return MATH::CTNumericTraits< Float64 >::Min( m_x[ 0 ], MATH::CTNumericTraits< Float64 >::Min( m_x[ 1 ], m_x[ 2 ] ) ); }
    Float64 GetLowY( void ) const               { return MATH::CTNumericTraits< Float64 >::Min( m_y[ 0 ], MATH::CTNumericTraits< Float64 >::Min( m_y[ 1 ], m_y[ 2 ] ) ); }
    Float64 GetHighX( void ) const              { return MATH::CTNumericTraits< Float64 >::Max( m_x[ 0 ], MATH::CTNumericTraits< Float64 >::Max( m_x[ 1 ], m_x[ 2 ] ) ); }
    Float64 GetHighY( void ) const              { return MATH::CTNumericTraits< Float64 >::Max( m_y[ 0 ], MATH::CTNumericTraits< Float64 >::Max( m_y[ 1 ], m_y[ 2 ] ) ); }

    /** Positive or negative by the direction the corners go around */
    Float64 GetSignedArea( void ) const
    {
        return 0.5 * ( ( m_x[ 1 ] - m_x[ 0 ] ) * ( m_y[ 2 ] - m_y[ 0 ] ) - ( m_y[ 1 ] - m_y[ 0 ] ) * ( m_x[ 2 ] - m_x[ 0 ] ) );
    }

    /** How far the point is inside the triangle, negative outside */
    Float64 GetDepth( Float64 x, Float64 y ) const
    {
        const Float64 side = GetSignedArea() < 0.0 ? -1.0 : 1.0;
        Float64 depth = 1.0e+30;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 d = ( c + 1 ) % 3;
            const Float64 dx = m_x[ d ] - m_x[ c ];
            const Float64 dy = m_y[ d ] - m_y[ c ];
            const Float64 length = sqrt( dx * dx + dy * dy );
            if ( length <= 0.0 )
                return -1.0e+30;
            depth = MATH::CTNumericTraits< Float64 >::Min( depth, side * ( dx * ( y - m_y[ c ] ) - dy * ( x - m_x[ c ] ) ) / length );
        }
        return depth;
    }

    /** The least distance between the outlines of the triangles, which do not cross */
    Float64 GetDistance( const CLaidTriangle& other ) const
    {
        Float64 best = 1.0e+30;
        for ( UInt32 c=0; c<3; ++c )
        {
            for ( UInt32 e=0; e<3; ++e )
            {
                best = MATH::CTNumericTraits< Float64 >::Min( best, GetEdgeDistance( e, other.m_x[ c ], other.m_y[ c ] ) );
                best = MATH::CTNumericTraits< Float64 >::Min( best, other.GetEdgeDistance( e, m_x[ c ], m_y[ c ] ) );
            }
        }
        return best;
    }

    private:

    Float64 GetEdgeDistance( UInt32 edge, Float64 x, Float64 y ) const
    {
        const UInt32 next = ( edge + 1 ) % 3;
        const Float64 dx = m_x[ next ] - m_x[ edge ];
        const Float64 dy = m_y[ next ] - m_y[ edge ];
        const Float64 squared = dx * dx + dy * dy;
        Float64 t = squared > 0.0 ? ( ( x - m_x[ edge ] ) * dx + ( y - m_y[ edge ] ) * dy ) / squared : 0.0;
        t = MATH::CTNumericTraits< Float64 >::Min( 1.0, MATH::CTNumericTraits< Float64 >::Max( 0.0, t ) );
        const Float64 px = m_x[ edge ] + t * dx - x;
        const Float64 py = m_y[ edge ] + t * dy - y;
        return sqrt( px * px + py * py );
    }

    UInt32 m_page;
    UInt32 m_island;
    Float64 m_x[ 3 ];
    Float64 m_y[ 3 ];
};

typedef GUCEF::vector< CLaidTriangle > TLaidTriangles;

/*-------------------------------------------------------------------------*/

/** The triangles of all meshes; triangles of a mesh that share a place on a page are on one island. Returns the number of islands */
UInt32
Collect( const CUvChartPacker& packer, TLaidTriangles& triangles )
{
    triangles.clear();
    UInt32 islands = 0;
    for ( UInt32 m=0; m<packer.GetMeshCount(); ++m )
    {
        const CUvAtlasMesh& mesh = packer.GetMesh( m );
        GUCEF::vector< UInt32 > labels( mesh.GetVertexCount() );
        GUCEF::vector< UInt32 > representatives( mesh.GetVertexCount() );
        for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
            labels[ v ] = v;
        GUCEF::map< std::pair< UInt32, std::pair< Float32, Float32 > >, UInt32 > places;
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt32 vertex = mesh.GetIndex( t, c );
                const TVector2& uv = mesh.GetLightmapUv( vertex );
                const std::pair< UInt32, std::pair< Float32, Float32 > > place( mesh.GetTrianglePage( t ), std::pair< Float32, Float32 >( uv.x, uv.y ) );
                if ( places.find( place ) == places.end() )
                    places[ place ] = vertex;
                representatives[ vertex ] = places[ place ];
            }
        }
        for ( bool isChanged=true; isChanged; )
        {
            isChanged = false;
            for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
            {
                UInt32 lowest = labels[ representatives[ mesh.GetIndex( t, 0 ) ] ];
                for ( UInt32 c=1; c<3; ++c )
                    lowest = labels[ representatives[ mesh.GetIndex( t, c ) ] ] < lowest ? labels[ representatives[ mesh.GetIndex( t, c ) ] ] : lowest;
                for ( UInt32 c=0; c<3; ++c )
                {
                    UInt32& label = labels[ representatives[ mesh.GetIndex( t, c ) ] ];
                    isChanged = isChanged || label != lowest;
                    label = lowest;
                }
            }
        }
        GUCEF::map< UInt32, UInt32 > numbers;
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            const UInt32 label = labels[ representatives[ mesh.GetIndex( t, 0 ) ] ];
            if ( numbers.find( label ) == numbers.end() )
                numbers[ label ] = islands++;
            triangles.push_back( CLaidTriangle( packer, mesh, t, numbers[ label ] ) );
        }
    }
    return islands;
}

/*-------------------------------------------------------------------------*/

/** Whether every triangle has the vertices of its source at its corners and lies inside its page */
bool
IsComplete( const CUvChartPacker& packer, UInt32 meshIndex, const CTestArticle& article )
{
    const CUvAtlasMesh& mesh = packer.GetMesh( meshIndex );
    if ( mesh.GetTriangleCount() != article.GetTriangleCount() )
        return false;
    for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
    {
        if ( mesh.GetTrianglePage( t ) >= packer.GetPageCount() )
            return false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = mesh.GetIndex( t, c );
            if ( vertex >= mesh.GetVertexCount() || mesh.GetSourceVertex( vertex ) != article.GetIndex( t, c ) )
                return false;
            const TVector2& uv = mesh.GetLightmapUv( vertex );
            if ( !( uv.x >= 0.0f && uv.x <= 1.0f && uv.y >= 0.0f && uv.y <= 1.0f ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The number of texels whose centre is inside more than one triangle */
UInt32
CountOverlaps( const CUvChartPacker& packer, const TLaidTriangles& triangles )
{
    const UInt32 width = packer.GetPageWidth();
    const UInt32 height = packer.GetPageHeight();
    GUCEF::vector< UInt8 > texels( (size_t) width * height * packer.GetPageCount(), 0 );
    UInt32 overlaps = 0;
    for ( size_t i=0; i<triangles.size(); ++i )
    {
        const CLaidTriangle& triangle = triangles[ i ];
        for ( UInt32 y=(UInt32) triangle.GetLowY(); y<height && y<=triangle.GetHighY(); ++y )
        {
            for ( UInt32 x=(UInt32) triangle.GetLowX(); x<width && x<=triangle.GetHighX(); ++x )
            {
                if ( triangle.GetDepth( x + 0.5, y + 0.5 ) < 0.01 )
                    continue;
                UInt8& texel = texels[ ( (size_t) triangle.GetPage() * height + y ) * width + x ];
                overlaps += texel;
                texel = 1;
            }
        }
    }
    return overlaps;
}

/*-------------------------------------------------------------------------*/

/** The least distance in texels between two islands on one page */
Float64
GetIslandDistance( const TLaidTriangles& triangles )
{
    Float64 best = 1.0e+30;
    for ( size_t a=0; a<triangles.size(); ++a )
    {
        for ( size_t b=a+1; b<triangles.size(); ++b )
        {
            if ( triangles[ a ].GetIsland() != triangles[ b ].GetIsland() && triangles[ a ].GetPage() == triangles[ b ].GetPage() )
                best = MATH::CTNumericTraits< Float64 >::Min( best, triangles[ a ].GetDistance( triangles[ b ] ) );
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** The texels per unit of length of a triangle */
Float64
GetDensity( const CTestArticle& article, UInt32 triangle, const CLaidTriangle& laid )
{
    return sqrt( fabs( laid.GetSignedArea() ) / article.GetArea( triangle ) );
}

/*-------------------------------------------------------------------------*/

bool
IsSamePlace( const TVector3& a, const TVector3& b )
{
    return ( a - b ).GetLength() < 1.0e-5f;
}

/*-------------------------------------------------------------------------*/

/** The number of edges with normals more than 'degrees' apart that lie inside an island, and in 'softInside' the other ones inside islands */
UInt32
CountHardEdgesInside( const CTestArticle& article, const TLaidTriangles& triangles, Float64 degrees, UInt32& softInside )
{
    const Float64 limit = cos( degrees * MATH::CTMathConstants< Float64 >::Pi() / 180.0 );
    UInt32 hardInside = 0;
    softInside = 0;
    for ( UInt32 a=0; a<article.GetTriangleCount(); ++a )
    {
        for ( UInt32 b=a+1; b<article.GetTriangleCount(); ++b )
        {
            if ( triangles[ a ].GetIsland() != triangles[ b ].GetIsland() )
                continue;
            UInt32 shared = 0;
            bool isHard = false;
            for ( UInt32 i=0; i<3; ++i )
            {
                for ( UInt32 j=0; j<3; ++j )
                {
                    const UInt32 p = article.GetIndex( a, i );
                    const UInt32 q = article.GetIndex( b, j );
                    if ( !IsSamePlace( article.GetPosition( p ), article.GetPosition( q ) ) )
                        continue;
                    ++shared;
                    isHard = isHard || article.GetNormal( p ).Dot( article.GetNormal( q ) ) < limit;
                }
            }
            if ( 2 != shared )
                continue;
            hardInside += isHard ? 1 : 0;
            softInside += isHard ? 0 : 1;
        }
    }
    return hardInside;
}

/*-------------------------------------------------------------------------*/

bool
IsSameResult( const CUvChartPacker& a, const CUvChartPacker& b )
{
    if ( a.GetPageCount() != b.GetPageCount() || a.GetPageWidth() != b.GetPageWidth() || a.GetPageHeight() != b.GetPageHeight() ||
         a.GetChartCount() != b.GetChartCount() || a.GetMeshCount() != b.GetMeshCount() || a.GetCover() != b.GetCover()          )
        return false;
    for ( UInt32 m=0; m<a.GetMeshCount(); ++m )
    {
        const CUvAtlasMesh& p = a.GetMesh( m );
        const CUvAtlasMesh& q = b.GetMesh( m );
        if ( p.GetVertexCount() != q.GetVertexCount() || p.GetTriangleCount() != q.GetTriangleCount() )
            return false;
        for ( UInt32 v=0; v<p.GetVertexCount(); ++v )
        {
            if ( p.GetSourceVertex( v ) != q.GetSourceVertex( v ) || p.GetLightmapUv( v ).x != q.GetLightmapUv( v ).x || p.GetLightmapUv( v ).y != q.GetLightmapUv( v ).y )
                return false;
        }
        for ( UInt32 t=0; t<p.GetTriangleCount(); ++t )
        {
            if ( p.GetTrianglePage( t ) != q.GetTrianglePage( t ) || p.GetIndex( t, 0 ) != q.GetIndex( t, 0 ) ||
                 p.GetIndex( t, 1 ) != q.GetIndex( t, 1 ) || p.GetIndex( t, 2 ) != q.GetIndex( t, 2 )          )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CTestArticle
MakeMixedArticle( void )
{
    CTestArticle article;
    article.AddBall( TVector3( 0.0f, 0.0f, 0.0f ), 1.0f, 8 );
    article.AddBox( TVector3( 3.0f, 0.0f, 0.0f ), TVector3( 0.8f, 0.5f, 0.3f ), 1.0f, 1.0f );
    article.AddBox( TVector3( 5.0f, 0.0f, 0.0f ), TVector3( 0.2f, 1.0f, 0.1f ), 1.0f, 1.0f );
    return article;
}

/*-------------------------------------------------------------------------*/

/** Makes the same layout in every item */
class CLayoutProcessor : public CIBakeWorkProcessor
{
    public:

    CLayoutProcessor( const CTestArticle& article, CUvChartPacker* packers, bool* results )
        : CIBakeWorkProcessor()
        , m_article( &article )
        , m_packers( packers )
        , m_results( results )
    {
    }

    virtual ~CLayoutProcessor() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void ProcessItem( UInt32 itemIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString problem;
        m_packers[ itemIndex ].SetPageSize( 256 );
        m_packers[ itemIndex ].SetHardEdgeAngle( 60.0f );
        m_results[ itemIndex ] = m_article->AddTo( m_packers[ itemIndex ], false ) && m_packers[ itemIndex ].Generate( GUCEF_NULL, problem );
    }

    private:

    CLayoutProcessor( const CLayoutProcessor& src );
    CLayoutProcessor& operator=( const CLayoutProcessor& src );

    const CTestArticle* m_article;
    CUvChartPacker* m_packers;
    bool* m_results;
};

}

/*-------------------------------------------------------------------------*/

void
PerformUvChartPackerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "UvChartPacker" );

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: new islands fill one page of the size asked for, without overlaps and with the padding between them" )
    try
    {
        const CTestArticle article = MakeMixedArticle();
        const UInt32 pageSizes[ 3 ] = { 100, 256, 600 };
        for ( UInt32 i=0; i<12; ++i )
        {
            const UInt32 padding = 1 + i % 4;
            CUvChartPacker packer;
            packer.SetPageSize( pageSizes[ i / 4 ] );
            packer.SetPadding( padding );
            packer.SetHardEdgeAngle( 60.0f );
            ASSERT_TRUE( article.AddTo( packer, false ) );
            CORE::CString problem;
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            ASSERT_TRUE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 1 == packer.GetPageCount() );
            ASSERT_TRUE( pageSizes[ i / 4 ] == packer.GetPageWidth() );
            ASSERT_TRUE( pageSizes[ i / 4 ] == packer.GetPageHeight() );
            ASSERT_TRUE( 1 == packer.GetMeshCount() );
            ASSERT_TRUE( IsComplete( packer, 0, article ) );

            TLaidTriangles triangles;
            ASSERT_TRUE( packer.GetChartCount() == Collect( packer, triangles ) );
            ASSERT_TRUE( 0 == CountOverlaps( packer, triangles ) );
            ASSERT_TRUE( GetIslandDistance( triangles ) >= (Float64) padding );

            // the cover is the area of the triangles
            Float64 area = 0.0;
            for ( size_t t=0; t<triangles.size(); ++t )
                area += fabs( triangles[ t ].GetSignedArea() );
            const Float64 cover = area / ( (Float64) pageSizes[ i / 4 ] * pageSizes[ i / 4 ] );
            ASSERT_TRUE( fabs( cover - packer.GetCover() ) < 5.0 / pageSizes[ i / 4 ] );
            ASSERT_TRUE( packer.GetCover() > 0.35f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: block aligned islands start at the blocks of 4 x 4 texels" )
    try
    {
        const CTestArticle article = MakeMixedArticle();
        for ( UInt32 padding=0; padding<6; ++padding )
        {
            CUvChartPacker packer;
            packer.SetPageSize( 256 );
            packer.SetPadding( padding );
            packer.SetIsBlockAligned( true );
            ASSERT_TRUE( article.AddTo( packer, false ) );
            CORE::CString problem;
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );

            TLaidTriangles triangles;
            const UInt32 islands = Collect( packer, triangles );
            ASSERT_TRUE( GetIslandDistance( triangles ) >= (Float64) padding );
            GUCEF::vector< Float64 > lowX( islands, 1.0e+30 );
            GUCEF::vector< Float64 > lowY( islands, 1.0e+30 );
            for ( size_t t=0; t<triangles.size(); ++t )
            {
                const UInt32 island = triangles[ t ].GetIsland();
                lowX[ island ] = MATH::CTNumericTraits< Float64 >::Min( lowX[ island ], triangles[ t ].GetLowX() );
                lowY[ island ] = MATH::CTNumericTraits< Float64 >::Min( lowY[ island ], triangles[ t ].GetLowY() );
            }
            for ( UInt32 i=0; i<islands; ++i )
            {
                // the first texel of an island has its centre on the edge of the island
                ASSERT_TRUE( 0 == ( (UInt32) floor( lowX[ i ] + 0.01 ) ) % 4 );
                ASSERT_TRUE( 0 == ( (UInt32) floor( lowY[ i ] + 0.01 ) ) % 4 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: weights set the texels per length of islands, on one page and with a density" )
    try
    {
        CTestArticle article;
        article.AddBox( TVector3( 0.0f, 0.0f, 0.0f ), TVector3( 1.0f, 1.2f, 0.9f ), 1.3f, 0.5f );
        for ( UInt32 i=0; i<2; ++i )
        {
            CUvChartPacker packer;
            packer.SetPageSize( 512 );
            packer.SetHardEdgeAngle( 60.0f );
            packer.SetTexelsPerUnit( 0 == i ? 0.0f : 100.0f );
            ASSERT_TRUE( article.AddTo( packer, false ) );
            CORE::CString problem;
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            TLaidTriangles triangles;
            Collect( packer, triangles );
            ASSERT_TRUE( 12 == triangles.size() );
            // the sides 2 to 5 have the weight 1
            const Float64 plain = 0 == i ? GetDensity( article, 4, triangles[ 4 ] ) : 100.0;
            for ( UInt32 t=0; t<12; ++t )
            {
                const Float64 weight = t < 2 ? 1.3 : ( t < 4 ? 0.5 : 1.0 );
                ASSERT_TRUE( fabs( GetDensity( article, t, triangles[ t ] ) / plain / weight - 1.0 ) < 0.1 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: edges above the angle are borders of islands and edges below it need not be" )
    try
    {
        CTestArticle article;
        article.AddFacetedTube( 16 );   // 22.5 degrees between faces, 90 at the caps
        for ( UInt32 i=0; i<2; ++i )
        {
            CUvChartPacker packer;
            packer.SetPageSize( 256 );
            packer.SetHardEdgeAngle( 60.0f );
            packer.SetTexelsPerUnit( 0 == i ? 0.0f : 20.0f );
            ASSERT_TRUE( article.AddTo( packer, false ) );
            CORE::CString problem;
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            TLaidTriangles triangles;
            const UInt32 islands = Collect( packer, triangles );
            ASSERT_TRUE( IsComplete( packer, 0, article ) );
            UInt32 softInside = 0;
            ASSERT_TRUE( 0 == CountHardEdgesInside( article, triangles, 60.0, softInside ) );
            ASSERT_TRUE( islands >= 3 && islands < 12 );

            // with a small angle every face is an island
            packer.SetHardEdgeAngle( 10.0f );
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            ASSERT_TRUE( Collect( packer, triangles ) >= 18 );
            ASSERT_TRUE( 0 == CountHardEdgesInside( article, triangles, 10.0, softInside ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: a hard edge that ends inside a flat surface is a border too" )
    try
    {
        // 6 x 6 cells in a plane; the cells left and right of a few edges have normals of their own there
        CTestArticle article;
        const TVector3 up( 0.0f, 0.0f, 1.0f );
        GUCEF::vector< UInt32 > vertices;
        for ( UInt32 y=0; y<=6; ++y )
        {
            for ( UInt32 x=0; x<=6; ++x )
                vertices.push_back( article.AddVertex( TVector3( (Float32) x, (Float32) y, 0.0f ), up, TVector2( 0.0f, 0.0f ) ) );
        }
        for ( UInt32 y=0; y<6; ++y )
        {
            for ( UInt32 x=0; x<6; ++x )
            {
                UInt32 a = vertices[ y * 7 + x ];
                const UInt32 b = vertices[ y * 7 + x + 1 ];
                const UInt32 c = vertices[ ( y + 1 ) * 7 + x + 1 ];
                UInt32 d = vertices[ ( y + 1 ) * 7 + x ];
                if ( 3 == x && ( 2 == y || 4 == y ) )
                {
                    a = article.AddVertex( article.GetPosition( a ), TVector3( 1.0f, 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
                    d = article.AddVertex( article.GetPosition( d ), TVector3( 1.0f, 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
                }
                article.AddTriangle( a, b, c, 1.0f );
                article.AddTriangle( a, c, d, 1.0f );
            }
        }
        CUvChartPacker packer;
        packer.SetPageSize( 256 );
        packer.SetHardEdgeAngle( 60.0f );
        ASSERT_TRUE( article.AddTo( packer, false ) );
        CORE::CString problem;
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        TLaidTriangles triangles;
        Collect( packer, triangles );
        ASSERT_TRUE( IsComplete( packer, 0, article ) );
        ASSERT_TRUE( 0 == CountOverlaps( packer, triangles ) );
        UInt32 softInside = 0;
        ASSERT_TRUE( 0 == CountHardEdgesInside( article, triangles, 60.0, softInside ) );
        ASSERT_TRUE( softInside > 40 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: a page that is too small is refused with the reason" )
    try
    {
        CTestArticle article;
        for ( UInt32 i=0; i<40; ++i )
            article.AddBox( TVector3( 3.0f * i, 0.0f, 0.0f ), TVector3( 1.0f, 1.0f, 1.0f ), 1.0f, 1.0f );
        for ( UInt32 i=0; i<2; ++i )
        {
            CUvChartPacker packer;
            packer.SetLayout( 0 == i ? CUvChartPacker::LAYOUT_NEW : CUvChartPacker::LAYOUT_PACK_ISLANDS );
            packer.SetPageSize( 32 );
            packer.SetPadding( 2 );
            packer.SetHardEdgeAngle( 60.0f );
            CTestArticle mesh = article;
            for ( UInt32 v=0; 1==i && v<240*4; ++v )
                mesh.SetUv( v, mesh.GetUv( v ) + TVector2( 2.0f * ( v / 4 ), 0.0f ) );
            ASSERT_TRUE( mesh.AddTo( packer, 1 == i ) );
            CORE::CString problem;
            ASSERT_FALSE( packer.Generate( GUCEF_NULL, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == packer.GetMeshCount() );
            ASSERT_TRUE( 0 == packer.GetPageCount() );
            packer.SetPageSize( 0 );
            ASSERT_FALSE( packer.Generate( GUCEF_NULL, problem ) );
            packer.SetPageSize( 256 );
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            ASSERT_TRUE( 240 == packer.GetChartCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: islands of several textures keep their shape and their size relative to each other" )
    try
    {
        // two meshes whose islands have the same coordinates, as islands of two textures have
        CTestArticle articles[ 2 ];
        articles[ 0 ].AddPlate( 0.0f, 0.0f, 200.0f, 100.0f, 1.0f );
        articles[ 0 ].AddPlate( 0.0f, 120.0f, 60.0f, 90.0f, 1.0f );
        articles[ 0 ].AddPlate( 100.0f, 120.0f, 100.0f, 80.0f, 0.5f );
        articles[ 1 ].AddPlate( 0.0f, 0.0f, 200.0f, 100.0f, 1.0f );
        articles[ 1 ].AddPlate( 0.0f, 200.0f, 50.0f, 150.0f, 1.0f );
        CUvChartPacker packer;
        packer.SetLayout( CUvChartPacker::LAYOUT_PACK_ISLANDS );
        packer.SetPageSize( 512 );
        packer.SetPadding( 2 );
        ASSERT_TRUE( articles[ 0 ].AddTo( packer, true ) );
        ASSERT_TRUE( articles[ 1 ].AddTo( packer, true ) );
        CORE::CString problem;
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( 1 == packer.GetPageCount() && 512 == packer.GetPageWidth() );
        ASSERT_TRUE( 5 == packer.GetChartCount() );
        ASSERT_TRUE( IsComplete( packer, 0, articles[ 0 ] ) );
        ASSERT_TRUE( IsComplete( packer, 1, articles[ 1 ] ) );

        TLaidTriangles triangles;
        ASSERT_TRUE( 5 == Collect( packer, triangles ) );
        ASSERT_TRUE( 0 == CountOverlaps( packer, triangles ) );
        ASSERT_TRUE( GetIslandDistance( triangles ) >= 2.0 );
        const Float64 plain = GetDensity( articles[ 0 ], 0, triangles[ 0 ] );
        ASSERT_TRUE( plain > 1.5 );     // the page is larger than the islands
        for ( UInt32 m=0; m<2; ++m )
        {
            for ( UInt32 t=0; t<articles[ m ].GetTriangleCount(); ++t )
            {
                const CLaidTriangle& laid = triangles[ ( 0 == m ? 0 : 6 ) + t ];
                const Float64 weight = 0 == m && t >= 4 ? 0.5 : 1.0;
                ASSERT_TRUE( fabs( GetDensity( articles[ m ], t, laid ) / plain / weight - 1.0 ) < 0.03 );
                ASSERT_TRUE( laid.GetSignedArea() > 0.0 );      // turned, not mirrored
            }
        }

        // a value above 0 is texels of the page per texel of the source
        packer.SetTexelsPerUnit( 0.5f );
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        Collect( packer, triangles );
        ASSERT_TRUE( fabs( GetDensity( articles[ 0 ], 0, triangles[ 0 ] ) - 0.5 ) < 0.02 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: islands that share the texels of their texture stay on each other" )
    try
    {
        CTestArticle article;
        article.AddPlate( 0.0f, 0.0f, 64.0f, 32.0f, 1.0f );
        // the other half of a symmetric article: a place of its own, the same texels
        article.AddQuad( TVector3( 0.0f, 0.0f, 9.0f ), TVector3( 64.0f, 0.0f, 9.0f ), TVector3( 64.0f, 32.0f, 9.0f ), TVector3( 0.0f, 32.0f, 9.0f ),
                         TVector2( 0.0f, 0.0f ), TVector2( 64.0f, 32.0f ), 1.0f );
        article.AddPlate( 0.0f, 40.0f, 64.0f, 20.0f, 1.0f );
        CUvChartPacker packer;
        packer.SetLayout( CUvChartPacker::LAYOUT_PACK_ISLANDS );
        packer.SetPageSize( 128 );
        ASSERT_TRUE( article.AddTo( packer, true ) );
        CORE::CString problem;
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( 2 == packer.GetChartCount() );
        const CUvAtlasMesh& mesh = packer.GetMesh( 0 );
        for ( UInt32 t=0; t<2; ++t )
        {
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( mesh.GetLightmapUv( mesh.GetIndex( t, c ) ) == mesh.GetLightmapUv( mesh.GetIndex( t + 2, c ) ) );
        }
        // the two islands fill the width of the page: the one that is there twice does not make the others smaller, and counts once
        TLaidTriangles triangles;
        Collect( packer, triangles );
        ASSERT_TRUE( GetDensity( article, 0, triangles[ 0 ] ) > 1.8 );
        ASSERT_TRUE( packer.GetCover() < 0.85f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: the unit of a mesh does not matter for a page that is filled" )
    try
    {
        // triangles of the small mesh are far below the limits that xatlas has for areas
        const CTestArticle article = MakeMixedArticle();
        CTestArticle small = article;
        small.Scale( 1.0f / 4096.0f );
        CUvChartPacker packers[ 2 ];
        CORE::CString problem;
        for ( UInt32 i=0; i<2; ++i )
        {
            packers[ i ].SetPageSize( 256 );
            packers[ i ].SetHardEdgeAngle( 60.0f );
            ASSERT_TRUE( ( 0 == i ? article : small ).AddTo( packers[ i ], false ) );
            ASSERT_TRUE( packers[ i ].Generate( GUCEF_NULL, problem ) );
        }
        ASSERT_TRUE( IsSameResult( packers[ 0 ], packers[ 1 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: triangles without area or with numbers that are not finite stay in the result and cover nothing" )
    try
    {
        CTestArticle article;
        article.AddPlate( 0.0f, 0.0f, 10.0f, 10.0f, 1.0f );
        article.AddTriangle( 0, 1, 1, 1.0f );
        article.AddTriangle( 2, 2, 2, 1.0f );
        const UInt32 middle = article.AddVertex( TVector3( 5.0f, 0.0f, 0.0f ), TVector3( 0.0f, 0.0f, 1.0f ), TVector2( 5.0f, 0.0f ) );
        article.AddTriangle( 0, middle, 1, 1.0f );
        const Float32 infinite = MATH::CTNumericTraits< Float32 >::Max() * 10.0f;
        const UInt32 broken = article.AddVertex( TVector3( infinite, infinite - infinite, 0.0f ), TVector3( 0.0f, 0.0f, 1.0f ), TVector2( infinite - infinite, 0.0f ) );
        article.AddTriangle( 1, broken, 2, 1.0f );
        article.AddTriangle( broken, broken, broken, 1.0f );
        for ( UInt32 i=0; i<3; ++i )
        {
            CUvChartPacker packer;
            packer.SetPageSize( 64 );
            packer.SetLayout( 1 == i ? CUvChartPacker::LAYOUT_PACK_ISLANDS : CUvChartPacker::LAYOUT_NEW );
            packer.SetTexelsPerUnit( 2 == i ? 4.0f : 0.0f );
            packer.SetHardEdgeAngle( 0 == i ? 60.0f : 180.0f );
            ASSERT_TRUE( article.AddTo( packer, 1 == i ) );
            CORE::CString problem;
            ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
            ASSERT_TRUE( IsComplete( packer, 0, article ) );
            const CUvAtlasMesh& mesh = packer.GetMesh( 0 );
            for ( UInt32 t=2; t<article.GetTriangleCount(); ++t )
            {
                const CLaidTriangle laid( packer, mesh, t, 0 );
                ASSERT_TRUE( fabs( laid.GetSignedArea() ) < 1.0e-3 );
            }
            // a corner of the plate gives the first one its place
            ASSERT_TRUE( mesh.GetLightmapUv( mesh.GetIndex( 2, 0 ) ) == mesh.GetLightmapUv( mesh.GetIndex( 0, 0 ) ) );
        }

        CTestArticle flat;
        flat.AddVertex( TVector3( 0.0f, 0.0f, 0.0f ), TVector3( 0.0f, 0.0f, 1.0f ), TVector2( 0.0f, 0.0f ) );
        flat.AddTriangle( 0, 0, 0, 1.0f );
        CUvChartPacker packer;
        ASSERT_TRUE( flat.AddTo( packer, false ) );
        CORE::CString problem;
        ASSERT_FALSE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: a density gives as many pages as it needs, none larger than the page size" )
    try
    {
        CTestArticle article;
        for ( UInt32 i=0; i<6; ++i )
            article.AddBox( TVector3( 3.0f * i, 0.0f, 0.0f ), TVector3( 1.0f, 1.0f, 1.0f ), 1.0f, 1.0f );
        CUvChartPacker packer;
        packer.SetPageSize( 100 );
        packer.SetPadding( 2 );
        packer.SetHardEdgeAngle( 60.0f );
        packer.SetTexelsPerUnit( 16.0f );
        ASSERT_TRUE( article.AddTo( packer, false ) );
        CORE::CString problem;
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( packer.GetPageCount() >= 4 );
        ASSERT_TRUE( packer.GetPageWidth() <= 100 && packer.GetPageHeight() <= 100 );
        ASSERT_TRUE( IsComplete( packer, 0, article ) );
        TLaidTriangles triangles;
        ASSERT_TRUE( 36 == Collect( packer, triangles ) );
        ASSERT_TRUE( 0 == CountOverlaps( packer, triangles ) );
        for ( UInt32 t=0; t<article.GetTriangleCount(); ++t )
            ASSERT_TRUE( fabs( GetDensity( article, t, triangles[ t ] ) / 16.0 - 1.0 ) < 0.05 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: the same input gives the same bytes, again and with many tasks at once" )
    try
    {
        const CTestArticle article = MakeMixedArticle();
        CUvChartPacker reference;
        reference.SetPageSize( 256 );
        reference.SetHardEdgeAngle( 60.0f );
        ASSERT_TRUE( article.AddTo( reference, false ) );
        CORE::CString problem;
        ASSERT_TRUE( reference.Generate( GUCEF_NULL, problem ) );

        CUvChartPacker packers[ 8 ];
        bool results[ 8 ] = { false, false, false, false, false, false, false, false };
        CLayoutProcessor processor( article, packers, results );
        const CBakeParallelRunner runner;
        ASSERT_TRUE( 8 == runner.Run( 8, processor, 4, GUCEF_NULL ) );
        for ( UInt32 i=0; i<8; ++i )
        {
            ASSERT_TRUE( results[ i ] );
            ASSERT_TRUE( IsSameResult( reference, packers[ i ] ) );
        }
        ASSERT_TRUE( packers[ 0 ].Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( IsSameResult( reference, packers[ 0 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvChartPacker: input that does not fit together is refused and a set flag stops the layout" )
    try
    {
        CUvChartPacker::TVector3Vector positions( 3 );
        positions[ 1 ] = TVector3( 1.0f, 0.0f, 0.0f );
        positions[ 2 ] = TVector3( 0.0f, 1.0f, 0.0f );
        const CUvChartPacker::TVector3Vector noNormals;
        const CUvChartPacker::TVector3Vector twoNormals( 2 );
        const CUvChartPacker::TVector2Vector noUvs;
        const CUvChartPacker::TVector2Vector twoUvs( 2 );
        CUvChartPacker::TUInt32Vector indices;
        indices.push_back( 0 );
        indices.push_back( 1 );
        CUvChartPacker::TFloatVector weights;
        CUvChartPacker packer;
        CORE::CString problem;
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( 0 == packer.GetPageCount() );

        ASSERT_FALSE( packer.AddMesh( positions, noNormals, noUvs, indices, weights ) );
        indices.push_back( 3 );
        ASSERT_FALSE( packer.AddMesh( positions, noNormals, noUvs, indices, weights ) );
        indices[ 2 ] = 2;
        ASSERT_FALSE( packer.AddMesh( positions, twoNormals, noUvs, indices, weights ) );
        ASSERT_FALSE( packer.AddMesh( positions, noNormals, twoUvs, indices, weights ) );
        weights.push_back( 0.0f );
        ASSERT_FALSE( packer.AddMesh( positions, noNormals, noUvs, indices, weights ) );
        weights[ 0 ] = 1.0f;
        weights.push_back( 1.0f );
        ASSERT_FALSE( packer.AddMesh( positions, noNormals, noUvs, indices, weights ) );
        weights.pop_back();
        ASSERT_TRUE( packer.AddMesh( positions, noNormals, noUvs, indices, weights ) );
        // a mesh without triangles keeps its number
        ASSERT_TRUE( packer.AddMesh( noNormals, noNormals, noUvs, CUvChartPacker::TUInt32Vector(), CUvChartPacker::TFloatVector() ) );
        ASSERT_TRUE( 0 == packer.GetMeshCount() );

        MT::CTAtomic< bool > cancel( true );
        ASSERT_FALSE( packer.Generate( &cancel, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( 2 == packer.GetMeshCount() );
        ASSERT_TRUE( 1 == packer.GetMesh( 0 ).GetTriangleCount() );
        ASSERT_TRUE( 0 == packer.GetMesh( 1 ).GetTriangleCount() );

        packer.SetLayout( CUvChartPacker::LAYOUT_PACK_ISLANDS );
        ASSERT_FALSE( packer.Generate( GUCEF_NULL, problem ) );     // no coordinates to take islands from
        ASSERT_TRUE( 0 == packer.GetMeshCount() );
        packer.SetLayout( CUvChartPacker::LAYOUT_NEW );
        packer.Clear();
        ASSERT_TRUE( packer.Generate( GUCEF_NULL, problem ) );
        ASSERT_TRUE( 0 == packer.GetMeshCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
