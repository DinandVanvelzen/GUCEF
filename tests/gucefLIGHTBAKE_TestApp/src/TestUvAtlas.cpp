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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#include "TestSceneBuilders.h"
#include "TestUvAtlas.h"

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
using namespace SceneBuilders;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A chart is a set of triangles that share output vertices: the union-find finds the chart of every triangle */
static UInt32
FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 i )
{
    while ( parent[ i ] != i )
    {
        parent[ i ] = parent[ parent[ i ] ];
        i = parent[ i ];
    }
    return i;
}

/*-------------------------------------------------------------------------*/

/** One triangle of the atlas in the texel space of its page */
class CAtlasTriangle
{
    public:

    CAtlasTriangle( void ) : m_page( 0 ), m_chart( 0 ) { for ( UInt32 i=0; i<3; ++i ) { m_x[ i ] = 0.0; m_y[ i ] = 0.0; } }

    UInt32 GetPage( void ) const                    { return m_page; }
    void SetPage( UInt32 page )                     { m_page = page; }
    UInt32 GetChart( void ) const                   { return m_chart; }
    void SetChart( UInt32 chart )                   { m_chart = chart; }
    Float64 GetX( UInt32 corner ) const             { return m_x[ corner ]; }
    Float64 GetY( UInt32 corner ) const             { return m_y[ corner ]; }
    void SetCorner( UInt32 corner, Float64 x, Float64 y )   { m_x[ corner ] = x; m_y[ corner ] = y; }

    private:

    UInt32 m_page;
    UInt32 m_chart;
    Float64 m_x[ 3 ];
    Float64 m_y[ 3 ];
};

/*-------------------------------------------------------------------------*/

static Float64
Cross2( Float64 ax, Float64 ay, Float64 bx, Float64 by, Float64 cx, Float64 cy )
{
    return ( bx - ax ) * ( cy - ay ) - ( by - ay ) * ( cx - ax );
}

/*-------------------------------------------------------------------------*/

static Float64
PointSegmentDistance( Float64 px, Float64 py, Float64 ax, Float64 ay, Float64 bx, Float64 by )
{
    const Float64 dx = bx - ax;
    const Float64 dy = by - ay;
    const Float64 length2 = dx * dx + dy * dy;
    Float64 t = length2 > 0.0 ? ( ( px - ax ) * dx + ( py - ay ) * dy ) / length2 : 0.0;
    if ( t < 0.0 ) t = 0.0;
    if ( t > 1.0 ) t = 1.0;
    const Float64 qx = ax + t * dx - px;
    const Float64 qy = ay + t * dy - py;
    return sqrt( qx * qx + qy * qy );
}

/*-------------------------------------------------------------------------*/

static bool
ContainsPoint( const CAtlasTriangle& t, Float64 px, Float64 py )
{
    const Float64 d0 = Cross2( t.GetX( 0 ), t.GetY( 0 ), t.GetX( 1 ), t.GetY( 1 ), px, py );
    const Float64 d1 = Cross2( t.GetX( 1 ), t.GetY( 1 ), t.GetX( 2 ), t.GetY( 2 ), px, py );
    const Float64 d2 = Cross2( t.GetX( 2 ), t.GetY( 2 ), t.GetX( 0 ), t.GetY( 0 ), px, py );
    const bool hasNegative = d0 < 0.0 || d1 < 0.0 || d2 < 0.0;
    const bool hasPositive = d0 > 0.0 || d1 > 0.0 || d2 > 0.0;
    return !( hasNegative && hasPositive );
}

/*-------------------------------------------------------------------------*/

/** The distance between two triangles in the plane: 0 when they touch or overlap */
static Float64
TriangleDistance( const CAtlasTriangle& a, const CAtlasTriangle& b )
{
    Float64 best = 1.0e+30;
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( ContainsPoint( b, a.GetX( i ), a.GetY( i ) ) || ContainsPoint( a, b.GetX( i ), b.GetY( i ) ) )
            return 0.0;
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        for ( UInt32 j=0; j<3; ++j )
        {
            const UInt32 j2 = ( j + 1 ) % 3;
            const UInt32 i2 = ( i + 1 ) % 3;
            Float64 d = PointSegmentDistance( a.GetX( i ), a.GetY( i ), b.GetX( j ), b.GetY( j ), b.GetX( j2 ), b.GetY( j2 ) );
            if ( d < best ) best = d;
            d = PointSegmentDistance( b.GetX( j ), b.GetY( j ), a.GetX( i ), a.GetY( i ), a.GetX( i2 ), a.GetY( i2 ) );
            if ( d < best ) best = d;
        }
    }
    // edges that cross have a zero distance
    for ( UInt32 i=0; i<3; ++i )
    {
        for ( UInt32 j=0; j<3; ++j )
        {
            const UInt32 i2 = ( i + 1 ) % 3;
            const UInt32 j2 = ( j + 1 ) % 3;
            const Float64 d1 = Cross2( a.GetX( i ), a.GetY( i ), a.GetX( i2 ), a.GetY( i2 ), b.GetX( j ), b.GetY( j ) );
            const Float64 d2 = Cross2( a.GetX( i ), a.GetY( i ), a.GetX( i2 ), a.GetY( i2 ), b.GetX( j2 ), b.GetY( j2 ) );
            const Float64 d3 = Cross2( b.GetX( j ), b.GetY( j ), b.GetX( j2 ), b.GetY( j2 ), a.GetX( i ), a.GetY( i ) );
            const Float64 d4 = Cross2( b.GetX( j ), b.GetY( j ), b.GetX( j2 ), b.GetY( j2 ), a.GetX( i2 ), a.GetY( i2 ) );
            if ( ( d1 * d2 < 0.0 ) && ( d3 * d4 < 0.0 ) )
                return 0.0;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** Collects the triangles of all atlased meshes in texel space with their chart ids; the chart ids are unique over the scene */
static void
CollectAtlasTriangles( const CUvAtlas& atlas, GUCEF::vector< CAtlasTriangle >& triangles, UInt32& chartCount )
{
    UInt32 chartBase = 0;
    triangles.clear();
    for ( UInt32 m=0; m<atlas.GetMeshCount(); ++m )
    {
        const CUvAtlasMesh& mesh = atlas.GetMesh( m );
        if ( !mesh.IsAtlased() )
            continue;
        GUCEF::vector< UInt32 > parent( mesh.GetVertexCount() );
        for ( UInt32 v=0; v<parent.size(); ++v )
            parent[ v ] = v;
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            const UInt32 r0 = FindRoot( parent, mesh.GetIndex( t, 0 ) );
            const UInt32 r1 = FindRoot( parent, mesh.GetIndex( t, 1 ) );
            const UInt32 r2 = FindRoot( parent, mesh.GetIndex( t, 2 ) );
            parent[ r1 ] = r0;
            parent[ FindRoot( parent, r2 ) ] = FindRoot( parent, r0 );
        }
        GUCEF::vector< UInt32 > chartOfRoot( mesh.GetVertexCount(), 0xFFFFFFFF );
        UInt32 localCharts = 0;
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            CAtlasTriangle tri;
            tri.SetPage( mesh.GetTrianglePage( t ) );
            const UInt32 root = FindRoot( parent, mesh.GetIndex( t, 0 ) );
            if ( 0xFFFFFFFF == chartOfRoot[ root ] )
                chartOfRoot[ root ] = localCharts++;
            tri.SetChart( chartBase + chartOfRoot[ root ] );
            for ( UInt32 c=0; c<3; ++c )
            {
                const TVector2& uv = mesh.GetLightmapUv( mesh.GetIndex( t, c ) );
                tri.SetCorner( c, (Float64) uv.x * atlas.GetPageWidth(), (Float64) uv.y * atlas.GetPageHeight() );
            }
            triangles.push_back( tri );
        }
        chartBase += localCharts;
    }
    chartCount = chartBase;
}

/*-------------------------------------------------------------------------*/

static CBakeScene
MakeRoomScene( UInt32 lightmappedMask )
{
    CBakeScene scene;
    const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
    const UInt32 materials[ 6 ] = { material, material, material, material, material, material };
    AddRoom( scene, 2.0f, materials, lightmappedMask );
    return scene;
}

/*-------------------------------------------------------------------------*/

void
PerformUvAtlasTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "UvAtlas" );

    GUCEF_TESTFW_TESTCASE( "UvAtlas: every triangle of a lightmapped mesh is placed inside its page and meshes that are not lightmapped are left out" )
    try
    {
        const CBakeScene scene = MakeRoomScene( 1 + 4 + 16 ); // -x, -y and -z walls
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 8.0f );
        settings.SetMaxPageSize( 256 );
        settings.SetPadding( 2 );

        CUvAtlas atlas;
        ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );
        ASSERT_TRUE( atlas.GetPageCount() >= 1 );
        ASSERT_TRUE( atlas.GetPageWidth() > 0 && atlas.GetPageWidth() <= 256 );
        ASSERT_TRUE( atlas.GetPageHeight() > 0 && atlas.GetPageHeight() <= 256 );
        ASSERT_TRUE( 6 == atlas.GetMeshCount() );

        for ( UInt32 m=0; m<6; ++m )
        {
            const CUvAtlasMesh& mesh = atlas.GetMesh( m );
            const bool isLightmapped = scene.GetMesh( m ).IsLightmapped();
            ASSERT_TRUE( isLightmapped == mesh.IsAtlased() );
            if ( !isLightmapped )
                continue;
            // the triangles keep their count and their vertices keep a source vertex of the mesh
            ASSERT_TRUE( scene.GetMesh( m ).GetTriangleCount() == mesh.GetTriangleCount() );
            for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
            {
                ASSERT_TRUE( mesh.GetSourceVertex( v ) < scene.GetMesh( m ).GetVertexCount() );
                const TVector2& uv = mesh.GetLightmapUv( v );
                ASSERT_TRUE( uv.x >= 0.0f && uv.x <= 1.0f && uv.y >= 0.0f && uv.y <= 1.0f );
            }
            for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
            {
                ASSERT_TRUE( mesh.GetTrianglePage( t ) < atlas.GetPageCount() );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( mesh.GetIndex( t, c ) < mesh.GetVertexCount() );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvAtlas: charts do not overlap and keep the padding between them" )
    try
    {
        const CBakeScene scene = MakeRoomScene( 63 );
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 8.0f );
        settings.SetMaxPageSize( 256 );
        settings.SetPadding( 3 );

        CUvAtlas atlas;
        ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );

        GUCEF::vector< CAtlasTriangle > triangles;
        UInt32 chartCount = 0;
        CollectAtlasTriangles( atlas, triangles, chartCount );
        ASSERT_TRUE( 12 == triangles.size() );
        ASSERT_TRUE( chartCount >= 6 );

        // triangles of different charts on one page: apart by the padding, within a texel of rasterisation slack
        Float64 smallest = 1.0e+30;
        for ( size_t a=0; a<triangles.size(); ++a )
        {
            for ( size_t b=a+1; b<triangles.size(); ++b )
            {
                if ( triangles[ a ].GetPage() != triangles[ b ].GetPage() || triangles[ a ].GetChart() == triangles[ b ].GetChart() )
                    continue;
                const Float64 d = TriangleDistance( triangles[ a ], triangles[ b ] );
                if ( d < smallest )
                    smallest = d;
            }
        }
        ASSERT_TRUE( smallest > 0.0 );
        ASSERT_TRUE( smallest >= (Float64) settings.GetPadding() - 1.0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvAtlas: charts have the texel density asked for and a small page limit spreads the charts over pages" )
    try
    {
        const CBakeScene scene = MakeRoomScene( 63 );
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 16.0f );
        settings.SetMaxPageSize( 64 );
        settings.SetPadding( 2 );

        CUvAtlas atlas;
        ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );
        // six walls of 4 x 4 m at 16 texels per metre are 64 x 64 texels each: one wall per page at least
        ASSERT_TRUE( atlas.GetPageCount() >= 6 );

        // the area of the triangles in texels over the area in metres is the density squared
        Float64 texelArea = 0.0;
        for ( UInt32 m=0; m<atlas.GetMeshCount(); ++m )
        {
            const CUvAtlasMesh& mesh = atlas.GetMesh( m );
            for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
            {
                ASSERT_TRUE( mesh.GetTrianglePage( t ) < atlas.GetPageCount() );
                const TVector2& a = mesh.GetLightmapUv( mesh.GetIndex( t, 0 ) );
                const TVector2& b = mesh.GetLightmapUv( mesh.GetIndex( t, 1 ) );
                const TVector2& c = mesh.GetLightmapUv( mesh.GetIndex( t, 2 ) );
                const Float64 area = 0.5 * fabs( Cross2( a.x, a.y, b.x, b.y, c.x, c.y ) ) * atlas.GetPageWidth() * atlas.GetPageHeight();
                texelArea += area;
            }
        }
        const Float64 metreArea = 6.0 * 16.0;
        const Float64 density = sqrt( texelArea / metreArea );
        ASSERT_TRUE( IsNear( density, 16.0, 0.15, 0.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UvAtlas: a cancel flag that is set stops the generation and a scene without lightmapped meshes yields no pages" )
    try
    {
        const CBakeScene scene = MakeRoomScene( 63 );
        CBakeSettings settings;
        MT::CTAtomic< bool > cancel( true );
        CUvAtlas atlas;
        ASSERT_FALSE( atlas.Generate( scene, settings, &cancel ) );

        const CBakeScene unlit = MakeRoomScene( 0 );
        CUvAtlas empty;
        ASSERT_TRUE( empty.Generate( unlit, settings, GUCEF_NULL ) );
        ASSERT_TRUE( 0 == empty.GetPageCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
