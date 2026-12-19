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
#include "TestLightmapRasteriser.h"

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

/** The scene of one lightmapped floor of 2 x 2 m: the quad, with the winding reversed when asked */
static CBakeScene
MakeFloorScene( bool isReversed, bool hasShadingNormals )
{
    CBakeScene scene;
    const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
    CBakeMesh mesh;
    const TVector3 shading = hasShadingNormals ? TVector3( 0.6f, 0.8f, 0.0f ) : TVector3( 0.0f, 0.0f, 0.0f );
    mesh.AddVertex( TVector3( -1.0f, 0.0f, -1.0f ), shading, TVector2( 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
    mesh.AddVertex( TVector3( -1.0f, 0.0f,  1.0f ), shading, TVector2( 0.0f, 1.0f ), TVector2( 0.0f, 1.0f ) );
    mesh.AddVertex( TVector3(  1.0f, 0.0f,  1.0f ), shading, TVector2( 1.0f, 1.0f ), TVector2( 1.0f, 1.0f ) );
    mesh.AddVertex( TVector3(  1.0f, 0.0f, -1.0f ), shading, TVector2( 1.0f, 0.0f ), TVector2( 1.0f, 0.0f ) );
    if ( isReversed )
    {
        mesh.AddTriangle( 0, 2, 1, material );
        mesh.AddTriangle( 0, 3, 2, material );
    }
    else
    {
        mesh.AddTriangle( 0, 1, 2, material );
        mesh.AddTriangle( 0, 2, 3, material );
    }
    mesh.SetHasNormals( hasShadingNormals );
    mesh.SetIsLightmapped( true );
    scene.AddMesh( mesh );
    return scene;
}

/*-------------------------------------------------------------------------*/

void
PerformLightmapRasteriserTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LightmapRasteriser" );

    GUCEF_TESTFW_TESTCASE( "LightmapRasteriser: texels get the world position, the normals and a coverage of 2 when the centre is inside and 1 when only touched" )
    try
    {
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 8.0f );
        settings.SetMaxPageSize( 128 );
        settings.SetPadding( 2 );

        // a triangle half the size of the floor quad: its diagonal edge cuts through texels
        CBakeScene scene;
        const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        CBakeMesh mesh;
        const TVector3 shading( 0.6f, 0.8f, 0.0f );
        mesh.AddVertex( TVector3( -1.0f, 0.0f, -1.0f ), shading, TVector2( 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
        mesh.AddVertex( TVector3( -1.0f, 0.0f,  1.0f ), shading, TVector2( 0.0f, 1.0f ), TVector2( 0.0f, 1.0f ) );
        mesh.AddVertex( TVector3(  1.0f, 0.0f,  1.0f ), shading, TVector2( 1.0f, 1.0f ), TVector2( 1.0f, 1.0f ) );
        mesh.AddTriangle( 0, 1, 2, material );
        mesh.SetHasNormals( true );
        mesh.SetIsLightmapped( true );
        scene.AddMesh( mesh );

        CUvAtlas atlas;
        ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );
        ASSERT_TRUE( 1 == atlas.GetPageCount() );

        CLightmapPage page;
        CLightmapRasteriser rasteriser;
        const UInt32 covered = rasteriser.Rasterise( scene, atlas, 0, true, true, page );
        ASSERT_TRUE( page.GetWidth() == atlas.GetPageWidth() && page.GetHeight() == atlas.GetPageHeight() );
        ASSERT_TRUE( page.HasDirection() && page.HasShadowMask() );

        UInt32 centre = 0, touched = 0;
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            const UInt8 coverage = page.GetCoverage( t );
            ASSERT_TRUE( coverage <= 2 );
            if ( 0 == coverage )
                continue;
            ( 2 == coverage ? centre : touched ) += 1;

            // the triangle is the half of the square with z >= x
            const TVector3 position = page.GetPosition( t );
            ASSERT_TRUE( fabsf( position.x ) <= 1.0001f && fabsf( position.z ) <= 1.0001f && fabsf( position.y ) <= 1.0e-4f );
            ASSERT_TRUE( position.z >= position.x - 1.0e-3f );
            const TVector3 geometric = page.GetGeometricNormal( t );
            ASSERT_TRUE( IsNear( geometric.y, 1.0, 1.0e-4, 1.0e-4 ) );
            const TVector3 normal = page.GetNormal( t );
            ASSERT_TRUE( IsNear( normal.x, 0.6, 1.0e-4, 1.0e-4 ) && IsNear( normal.y, 0.8, 1.0e-4, 1.0e-4 ) );
        }
        ASSERT_TRUE( covered == centre + touched );
        // 2 m2 at 64 texels per m2 is 128 texels of which the centre is inside
        ASSERT_TRUE( centre >= 100 && centre <= 160 );
        ASSERT_TRUE( touched > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapRasteriser: without shading normals the normal is the geometric normal and either winding is accepted" )
    try
    {
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 8.0f );
        settings.SetMaxPageSize( 128 );
        settings.SetPadding( 2 );

        UInt32 counts[ 2 ] = { 0, 0 };
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            const CBakeScene scene = MakeFloorScene( 1 == variant, false );
            CUvAtlas atlas;
            ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );
            CLightmapPage page;
            CLightmapRasteriser rasteriser;
            counts[ variant ] = rasteriser.Rasterise( scene, atlas, 0, false, false, page );
            ASSERT_FALSE( page.HasDirection() );
            ASSERT_FALSE( page.HasShadowMask() );
            for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
            {
                if ( !page.IsCovered( t ) )
                    continue;
                const TVector3 normal = page.GetNormal( t );
                const TVector3 geometric = page.GetGeometricNormal( t );
                ASSERT_TRUE( IsNear( normal.Dot( geometric ), 1.0, 1.0e-4, 1.0e-4 ) );
                ASSERT_TRUE( IsNear( fabsf( geometric.y ), 1.0, 1.0e-4, 1.0e-4 ) );
            }
        }
        ASSERT_TRUE( counts[ 0 ] > 0 );
        ASSERT_TRUE( counts[ 0 ] == counts[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapRasteriser: a page that holds no triangle stays empty" )
    try
    {
        CBakeSettings settings;
        const CBakeScene scene = MakeFloorScene( false, false );
        CUvAtlas atlas;
        ASSERT_TRUE( atlas.Generate( scene, settings, GUCEF_NULL ) );
        CLightmapPage page;
        CLightmapRasteriser rasteriser;
        // the atlas has one page: page 5 is empty
        ASSERT_TRUE( 0 == rasteriser.Rasterise( scene, atlas, 5, false, false, page ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
