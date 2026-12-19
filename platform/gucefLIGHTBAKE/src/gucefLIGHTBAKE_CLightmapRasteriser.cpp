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

#include "gucefLIGHTBAKE_CLightmapRasteriser.h"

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

/** A triangle of a page in texel coordinates with the data of its corners */
class CPageTriangle
{
    public:

    TVector2 uv[ 3 ];
    TVector3 position[ 3 ];
    TVector3 normal[ 3 ];
    TVector3 geometricNormal;
};

/*-------------------------------------------------------------------------*/

inline Float32
Cross2( const TVector2& a, const TVector2& b )
{
    return a.x * b.y - a.y * b.x;
}

/*-------------------------------------------------------------------------*/

/** The barycentric coordinates of the point of the triangle ( a, b, c ) nearest to p */
void
ClosestBarycentric( const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& p, Float32 ( &bary )[ 3 ] )
{
    const TVector2 ab = b - a;
    const TVector2 ac = c - a;
    const TVector2 ap = p - a;
    const Float32 d1 = ab.Dot( ap );
    const Float32 d2 = ac.Dot( ap );
    if ( d1 <= 0.0f && d2 <= 0.0f ) { bary[ 0 ] = 1.0f; bary[ 1 ] = 0.0f; bary[ 2 ] = 0.0f; return; }

    const TVector2 bp = p - b;
    const Float32 d3 = ab.Dot( bp );
    const Float32 d4 = ac.Dot( bp );
    if ( d3 >= 0.0f && d4 <= d3 ) { bary[ 0 ] = 0.0f; bary[ 1 ] = 1.0f; bary[ 2 ] = 0.0f; return; }

    const Float32 vc = d1 * d4 - d3 * d2;
    if ( vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f )
    {
        const Float32 t = d1 / ( d1 - d3 );
        bary[ 0 ] = 1.0f - t; bary[ 1 ] = t; bary[ 2 ] = 0.0f;
        return;
    }

    const TVector2 cp = p - c;
    const Float32 d5 = ab.Dot( cp );
    const Float32 d6 = ac.Dot( cp );
    if ( d6 >= 0.0f && d5 <= d6 ) { bary[ 0 ] = 0.0f; bary[ 1 ] = 0.0f; bary[ 2 ] = 1.0f; return; }

    const Float32 vb = d5 * d2 - d1 * d6;
    if ( vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f )
    {
        const Float32 t = d2 / ( d2 - d6 );
        bary[ 0 ] = 1.0f - t; bary[ 1 ] = 0.0f; bary[ 2 ] = t;
        return;
    }

    const Float32 va = d3 * d6 - d5 * d4;
    if ( va <= 0.0f && ( d4 - d3 ) >= 0.0f && ( d5 - d6 ) >= 0.0f )
    {
        const Float32 t = ( d4 - d3 ) / ( ( d4 - d3 ) + ( d5 - d6 ) );
        bary[ 0 ] = 0.0f; bary[ 1 ] = 1.0f - t; bary[ 2 ] = t;
        return;
    }

    const Float32 denominator = 1.0f / ( va + vb + vc );
    bary[ 1 ] = vb * denominator;
    bary[ 2 ] = vc * denominator;
    bary[ 0 ] = 1.0f - bary[ 1 ] - bary[ 2 ];
}

/*-------------------------------------------------------------------------*/

/** True when the unit square around 'centre' and the triangle share a point: separating axis test of the three edge normals; the box axes are covered by the caller's bounding box loop */
bool
SquareOverlapsTriangle( const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& centre )
{
    const TVector2 corners[ 3 ] = { a, b, c };
    for ( UInt32 i=0; i<3; ++i )
    {
        const TVector2& from = corners[ i ];
        const TVector2& to = corners[ ( i + 1 ) % 3 ];
        const TVector2& third = corners[ ( i + 2 ) % 3 ];
        const TVector2 edge = to - from;
        TVector2 normal( edge.y, -edge.x );
        // orient the normal away from the third corner
        if ( normal.Dot( third - from ) > 0.0f )
            normal = TVector2( -normal.x, -normal.y );
        const Float32 radius = 0.5f * ( fabsf( normal.x ) + fabsf( normal.y ) );
        const Float32 centreProjection = normal.Dot( centre );
        const Float32 edgeProjection = normal.Dot( from );
        const Float32 thirdProjection = normal.Dot( third );
        if ( centreProjection - radius > edgeProjection )
            return false;
        if ( centreProjection + radius < thirdProjection )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
StoreTexel( CLightmapPage& page, UInt32 texel, const CPageTriangle& triangle, const Float32 ( &rawBary )[ 3 ], UInt8 coverage )
{
    // a texel centre on the edge of the triangle lies on the surface of the neighbouring geometry too: it moves a hair
    // inside, so that the rays that start there do not begin inside that neighbour
    const Float32 minimumWeight = 2.0e-3f;
    Float32 bary[ 3 ] = { rawBary[ 0 ] > minimumWeight ? rawBary[ 0 ] : minimumWeight,
                          rawBary[ 1 ] > minimumWeight ? rawBary[ 1 ] : minimumWeight,
                          rawBary[ 2 ] > minimumWeight ? rawBary[ 2 ] : minimumWeight };
    const Float32 weightSum = bary[ 0 ] + bary[ 1 ] + bary[ 2 ];
    for ( UInt32 i=0; i<3; ++i )
        bary[ i ] /= weightSum;

    TVector3 position = triangle.position[ 0 ] * bary[ 0 ] + triangle.position[ 1 ] * bary[ 1 ] + triangle.position[ 2 ] * bary[ 2 ];
    TVector3 normal = triangle.normal[ 0 ] * bary[ 0 ] + triangle.normal[ 1 ] * bary[ 1 ] + triangle.normal[ 2 ] * bary[ 2 ];
    TVector3 unitNormal;
    if ( !normal.TryNormalize( unitNormal, 1.0e-8f ) || unitNormal.Dot( triangle.geometricNormal ) <= 0.0f )
        unitNormal = triangle.geometricNormal;
    page.SetPosition( texel, position );
    page.SetNormal( texel, unitNormal );
    page.SetGeometricNormal( texel, triangle.geometricNormal );
    page.SetCoverage( texel, coverage );
}

}

/*-------------------------------------------------------------------------*/

CLightmapRasteriser::CLightmapRasteriser( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightmapRasteriser::Rasterise( const CBakeScene& scene, const CUvAtlas& atlas, UInt32 pageIndex, bool hasDirection, bool hasShadowMask, CLightmapPage& page ) const
{GUCEF_TRACE;

    const UInt32 width = atlas.GetPageWidth();
    const UInt32 height = atlas.GetPageHeight();
    page.Initialize( width, height, hasDirection, hasShadowMask );

    // the triangles of the page, in the order of meshes and triangles
    GUCEF::vector< CPageTriangle > triangles;
    for ( UInt32 m=0; m<scene.GetMeshCount() && m<atlas.GetMeshCount(); ++m )
    {
        const CBakeMesh& mesh = scene.GetMesh( m );
        const CUvAtlasMesh& unwrap = atlas.GetMesh( m );
        if ( !unwrap.IsAtlased() )
            continue;
        for ( UInt32 t=0; t<unwrap.GetTriangleCount(); ++t )
        {
            if ( unwrap.GetTrianglePage( t ) != pageIndex )
                continue;
            CPageTriangle triangle;
            for ( UInt32 corner=0; corner<3; ++corner )
            {
                const UInt32 outputVertex = unwrap.GetIndex( t, corner );
                const UInt32 sourceVertex = unwrap.GetSourceVertex( outputVertex );
                const TVector2& uv = unwrap.GetLightmapUv( outputVertex );
                triangle.uv[ corner ] = TVector2( uv.x * (Float32) width, uv.y * (Float32) height );
                triangle.position[ corner ] = mesh.GetPosition( sourceVertex );
                triangle.normal[ corner ] = mesh.HasNormals() ? mesh.GetNormal( sourceVertex ) : TVector3( 0.0f, 0.0f, 0.0f );
            }
            const TVector3 cross = ( triangle.position[ 1 ] - triangle.position[ 0 ] ).Cross( triangle.position[ 2 ] - triangle.position[ 0 ] );
            if ( !cross.TryNormalize( triangle.geometricNormal, 1.0e-20f ) )
                continue;
            for ( UInt32 corner=0; corner<3; ++corner )
            {
                if ( !mesh.HasNormals() || triangle.normal[ corner ].IsZero() )
                    triangle.normal[ corner ] = triangle.geometricNormal;
            }
            triangles.push_back( triangle );
        }
    }

    // the texels the centre of which a triangle contains win over the texels a triangle only touches
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( size_t i=0; i<triangles.size(); ++i )
        {
            const CPageTriangle& triangle = triangles[ i ];
            const TVector2& a = triangle.uv[ 0 ];
            const TVector2& b = triangle.uv[ 1 ];
            const TVector2& c = triangle.uv[ 2 ];
            const Float32 area = Cross2( b - a, c - a );
            if ( 0.0f == area )
                continue;

            Float32 minX = a.x < b.x ? a.x : b.x; if ( c.x < minX ) minX = c.x;
            Float32 maxX = a.x > b.x ? a.x : b.x; if ( c.x > maxX ) maxX = c.x;
            Float32 minY = a.y < b.y ? a.y : b.y; if ( c.y < minY ) minY = c.y;
            Float32 maxY = a.y > b.y ? a.y : b.y; if ( c.y > maxY ) maxY = c.y;
            Int32 x0 = (Int32) floorf( minX - 0.5f );
            Int32 x1 = (Int32) ceilf( maxX + 0.5f );
            Int32 y0 = (Int32) floorf( minY - 0.5f );
            Int32 y1 = (Int32) ceilf( maxY + 0.5f );
            if ( x0 < 0 ) x0 = 0;
            if ( y0 < 0 ) y0 = 0;
            if ( x1 > (Int32) width - 1 ) x1 = (Int32) width - 1;
            if ( y1 > (Int32) height - 1 ) y1 = (Int32) height - 1;

            for ( Int32 y=y0; y<=y1; ++y )
            {
                for ( Int32 x=x0; x<=x1; ++x )
                {
                    const UInt32 texel = (UInt32) y * width + (UInt32) x;
                    const UInt8 existing = page.GetCoverage( texel );
                    if ( existing >= 2 || ( 1 == pass && existing >= 1 ) )
                        continue;

                    const TVector2 centre( (Float32) x + 0.5f, (Float32) y + 0.5f );
                    const Float32 w1 = Cross2( centre - a, c - a ) / area;
                    const Float32 w2 = Cross2( b - a, centre - a ) / area;
                    const Float32 w0 = 1.0f - w1 - w2;
                    // w1 is the weight of b: cross( p - a, c - a ) / cross( b - a, c - a )
                    const Float32 weightB = w1;
                    const Float32 weightC = w2;
                    const Float32 weightA = w0;
                    if ( 0 == pass )
                    {
                        if ( weightA >= 0.0f && weightB >= 0.0f && weightC >= 0.0f )
                        {
                            const Float32 bary[ 3 ] = { weightA, weightB, weightC };
                            StoreTexel( page, texel, triangle, bary, 2 );
                        }
                    }
                    else if ( SquareOverlapsTriangle( a, b, c, centre ) )
                    {
                        Float32 bary[ 3 ];
                        ClosestBarycentric( a, b, c, centre, bary );
                        StoreTexel( page, texel, triangle, bary, 1 );
                    }
                }
            }
        }
    }

    UInt32 covered = 0;
    for ( UInt32 texel=0; texel<page.GetTexelCount(); ++texel )
    {
        if ( page.IsCovered( texel ) )
            ++covered;
    }
    return covered;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
