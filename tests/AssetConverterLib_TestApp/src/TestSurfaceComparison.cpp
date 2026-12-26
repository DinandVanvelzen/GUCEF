/*
 *  AssetConverterLib_TestApp: how much two meshes look different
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#include "AssetConverterLib_CSurfaceComparison.h"
#define ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#endif /* ASSETCONVERTERLIB_CSURFACECOMPARISON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestSurfaceComparison.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CSurfaceComparison TComparison;
typedef CMaterialSurfaceSampler TSampler;

void
AddVertex( CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, Float32 nx, Float32 ny, Float32 nz, Float32 u, Float32 v )
{GUCEF_TRACE;

    subMesh.m_positions.push_back( x );
    subMesh.m_positions.push_back( y );
    subMesh.m_positions.push_back( z );
    subMesh.m_normals.push_back( nx );
    subMesh.m_normals.push_back( ny );
    subMesh.m_normals.push_back( nz );
    subMesh.m_uvSets[ 0 ].push_back( u );
    subMesh.m_uvSets[ 0 ].push_back( v );
}

/** A ball around the origin with smooth normals */
void
AddBall( CAssetMesh& mesh, Float32 radius, UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    for ( UInt32 r=0; r<=rows; ++r )
    {
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 down = 3.14159265f * (Float32) r / (Float32) rows;
            const Float32 turn = 6.28318531f * (Float32) c / (Float32) columns;
            const Float32 n[ 3 ] = { sinf( down ) * sinf( turn ), cosf( down ), sinf( down ) * cosf( turn ) };
            AddVertex( subMesh, radius * n[ 0 ], radius * n[ 1 ], radius * n[ 2 ], n[ 0 ], n[ 1 ], n[ 2 ], (Float32) c / (Float32) columns, (Float32) r / (Float32) rows );
        }
    }
    for ( UInt32 r=0; r<rows; ++r )
    {
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 a = r * ( columns + 1 ) + c;
            const UInt32 corners[ 6 ] = { a, a + columns + 1, a + columns + 2, a, a + columns + 2, a + 1 };
            subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
        }
    }
    subMesh.m_materialIndex = 0;
    mesh.subMeshes.push_back( subMesh );
}

/** A square with the middle at 'middle' that faces +X, +Y or +Z (axis 0, 1 or 2) */
void
AddSquare( CAssetMesh& mesh, UInt32 axis, Float32 x, Float32 y, Float32 z, Float32 halfSide )
{GUCEF_TRACE;

    static const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    static const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    CAssetSubMesh subMesh;
    for ( UInt32 c=0; c<4; ++c )
    {
        Float32 p[ 3 ] = { x, y, z };
        p[ ( axis + 1 ) % 3 ] += halfSide * corners[ c ][ 0 ];
        p[ ( axis + 2 ) % 3 ] += halfSide * corners[ c ][ 1 ];
        AddVertex( subMesh, p[ 0 ], p[ 1 ], p[ 2 ], 0 == axis ? 1.0f : 0.0f, 1 == axis ? 1.0f : 0.0f, 2 == axis ? 1.0f : 0.0f, 0.5f + 0.5f * corners[ c ][ 0 ], 0.5f - 0.5f * corners[ c ][ 1 ] );
    }
    subMesh.m_indices.assign( indices, indices + 6 );
    mesh.subMeshes.push_back( subMesh );
}

/** A surface of one rough colour */
TSampler::CSurface
Paint( Float32 r, Float32 g, Float32 b, Float32 opacity = 1.0f )
{GUCEF_TRACE;

    TSampler::CSurface surface;
    surface.baseColourFactor[ 0 ] = r;
    surface.baseColourFactor[ 1 ] = g;
    surface.baseColourFactor[ 2 ] = b;
    surface.baseColourFactor[ 3 ] = opacity;
    surface.metalnessFactor = 0.0f;
    return surface;
}

/** One view from the elevation at a distance where a pixel is 1 cm */
TComparison::CSettings
OneView( Float32 elevation, UInt32 directions = 1 )
{GUCEF_TRACE;

    TComparison::CSettings settings;
    settings.elevations.assign( 1, elevation );
    settings.directions = directions;
    settings.distances.assign( 1, 0.01f / settings.GetPixelSize( 1.0f ) );
    return settings;
}

/** Compares two meshes whose submeshes all have the same surface */
bool
ComparePainted( const CAssetMesh& source, const TSampler::CSurface& sourcePaint, const CAssetMesh& result, const TSampler::CSurface& resultPaint, const TComparison::CSettings& settings, TComparison::CResult& comparison )
{GUCEF_TRACE;

    TSampler a, b;
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
        a.AddSurface( sourcePaint );
    for ( size_t s=0; s<result.subMeshes.size(); ++s )
        b.AddSurface( resultPaint );
    CORE::CString problem;
    return a.SetGeometry( source ) && b.SetGeometry( result ) && TComparison::Compare( a, b, settings, comparison, problem );
}

/** The pixel at a place of a square picture, from the middle: +1 is the right or the upper border */
const UInt8*
PixelAt( const IMAGE::TPixelMapPtr& picture, Float32 right, Float32 up )
{GUCEF_TRACE;

    const Float32 half = 0.5f * (Float32) picture->GetWidthInPixels();
    const UInt32 x = (UInt32) ( half + right * half );
    const UInt32 y = (UInt32) ( half - up * half );
    return Texels( *picture ) + ( (size_t) y * picture->GetWidthInPixels() + x ) * 4;
}

bool
HaveSamePixels( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{GUCEF_TRACE;

    return !a.IsNULL() && !b.IsNULL() && a->GetTotalSizeInBytes() == b->GetTotalSizeInBytes() && 0 == memcmp( a->GetDataPtr(), b->GetDataPtr(), a->GetTotalSizeInBytes() );
}

/** Whether red, green or blue (0 to 2) is the only channel of the pixel that is bright */
bool
IsOnly( const UInt8* texel, UInt32 channel )
{GUCEF_TRACE;

    return 255 == texel[ 3 ] && texel[ channel ] > 100 && texel[ ( channel + 1 ) % 3 ] < 90 && texel[ ( channel + 2 ) % 3 ] < 90;
}

/** A scene with a red and a green material, and a ball with the red one */
void
MakeScene( CAssetScene& scene )
{GUCEF_TRACE;

    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetMaterial material;
        material.m_name = 0 == m ? "red" : "green";
        material.m_baseColorFactor[ 0 ] = 0 == m ? 0.8f : 0.1f;
        material.m_baseColorFactor[ 1 ] = 0 == m ? 0.1f : 0.8f;
        material.m_baseColorFactor[ 2 ] = 0.1f;
        scene.m_materials.push_back( material );
    }
    CAssetMesh mesh;
    AddBall( mesh, 0.5f, 24, 12 );
    scene.m_meshes.push_back( mesh );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSurfaceComparisonTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SurfaceComparison" );

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: equal meshes have the difference 0 in every view, and the picture has the size of the mesh on the screen" )
    try
    {
        CAssetMesh ball;
        AddBall( ball, 1.0f, 64, 32 );
        const TComparison::CSettings settings;
        TComparison::CResult comparison;
        ASSERT_TRUE( ComparePainted( ball, Paint( 0.5f, 0.4f, 0.3f ), ball, Paint( 0.5f, 0.4f, 0.3f ), settings, comparison ) );
        // 3 distances, 2 elevations, 8 directions
        ASSERT_TRUE( 48 == comparison.views.size() && 8 == comparison.directions );
        ASSERT_TRUE( 0.0f == comparison.difference && 0.0f == comparison.outlineDifference && 0.0f == comparison.localDifference && 0.0f == comparison.addedFlicker );
        ASSERT_TRUE( 0 == comparison.viewsAboveLimit && !comparison.IsAboveLimit() );
        bool areEqual = true, haveRightArea = true;
        for ( size_t v=0; v<comparison.views.size(); ++v )
        {
            const TComparison::CView& view = comparison.views[ v ];
            areEqual = areEqual && HaveSamePixels( view.source, view.result ) && view.sourceFlicker == view.resultFlicker;
            Float32 covered = 0.0f;
            for ( UInt32 i=0; i<view.source->GetPixelCount(); ++i )
                covered += (Float32) Texels( *view.source )[ i * 4 + 3 ] / 255.0f;
            haveRightArea = haveRightArea && Near( 3.14159f, covered * view.pixelSize * view.pixelSize, v < 32 ? 0.05f : 0.2f );
        }
        ASSERT_TRUE( areEqual );
        ASSERT_TRUE( haveRightArea );
        // 40 degrees and 1080 lines
        ASSERT_TRUE( Near( 0.01685f, comparison.views[ 0 ].pixelSize, 1e-4f ) && 25.0f == comparison.views[ 0 ].distance && 50.0f == comparison.views[ 0 ].elevation );
        ASSERT_TRUE( Near( 0.04044f, comparison.views[ 16 ].pixelSize, 1e-4f ) && 60.0f == comparison.views[ 16 ].distance && 65.0f == comparison.views[ 24 ].elevation );
        ASSERT_TRUE( Near( 0.1348f, comparison.views[ 47 ].pixelSize, 1e-3f ) && 200.0f == comparison.views[ 47 ].distance && 7 == comparison.views[ 47 ].direction );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: a removed part is above the limit, also a small one, and the report names the view" )
    try
    {
        CAssetMesh whole, body;
        AddBall( body, 1.0f, 48, 24 );
        whole = body;
        // a knob of a quarter of the size beside the body: 1/16 of its area
        CAssetMesh knob;
        AddBall( knob, 0.25f, 24, 12 );
        for ( size_t p=0; p<knob.subMeshes[ 0 ].m_positions.size(); p+=3 )
            knob.subMeshes[ 0 ].m_positions[ p ] += 1.2f;
        whole.subMeshes.push_back( knob.subMeshes[ 0 ] );
        const TComparison::CSettings settings;
        TComparison::CResult comparison;
        ASSERT_TRUE( ComparePainted( whole, Paint( 0.5f, 0.5f, 0.5f ), body, Paint( 0.5f, 0.5f, 0.5f ), settings, comparison ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: a lost knob: difference " << comparison.difference << ", outline " << comparison.outlineDifference << ", local " << comparison.localDifference << ", flicker " << comparison.addedFlicker );
        ASSERT_TRUE( comparison.IsAboveLimit() && comparison.localDifference > settings.maxLocalDifference );
        ASSERT_TRUE( comparison.outlineDifference > 0.02f && comparison.outlineDifference < 0.1f );
        ASSERT_TRUE( comparison.views[ 0 ].isAboveLimit );
        CConversionReport report;
        report.SelectAsset( "ball" );
        TComparison::Report( comparison, settings, "body", report );
        ASSERT_TRUE( 1 == report.GetEntries().size() && 1 == report.GetEntries()[ 0 ].items.size() );
        ASSERT_TRUE( REPORTITEM_WARNING == report.GetEntries()[ 0 ].items[ 0 ].kind && report.GetEntries()[ 0 ].items[ 0 ].message.HasSubstr( "above a limit, most at " ) >= 0 );
        ASSERT_TRUE( ComparePainted( body, Paint( 0.5f, 0.5f, 0.5f ), body, Paint( 0.5f, 0.5f, 0.5f ), settings, comparison ) );
        TComparison::Report( comparison, settings, "body", report );
        ASSERT_TRUE( 2 == report.GetEntries()[ 0 ].items.size() && REPORTITEM_WARNING != report.GetEntries()[ 0 ].items[ 1 ].kind );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: a good reduction is below the limit, a strong one differs more" )
    try
    {
        CAssetMesh dense, reduced, crude;
        AddBall( dense, 1.0f, 96, 48 );
        AddBall( reduced, 1.0f, 24, 12 );
        AddBall( crude, 1.0f, 6, 4 );
        const TComparison::CSettings settings;
        TComparison::CResult good, bad;
        ASSERT_TRUE( ComparePainted( dense, Paint( 0.5f, 0.5f, 0.5f ), reduced, Paint( 0.5f, 0.5f, 0.5f ), settings, good ) );
        ASSERT_TRUE( ComparePainted( dense, Paint( 0.5f, 0.5f, 0.5f ), crude, Paint( 0.5f, 0.5f, 0.5f ), settings, bad ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: 24 x 12: difference " << good.difference << ", outline " << good.outlineDifference << ", local " << good.localDifference << ", flicker " << good.addedFlicker );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: 6 x 4: difference " << bad.difference << ", outline " << bad.outlineDifference << ", local " << bad.localDifference << ", flicker " << bad.addedFlicker );
        ASSERT_TRUE( good.difference > 0.0f && !good.IsAboveLimit() );
        ASSERT_TRUE( bad.difference > good.difference && bad.IsAboveLimit() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: a small picture has more rays per pixel, and equal shapes of other triangles look alike at a distance" )
    try
    {
        TComparison::CSettings settings;
        ASSERT_TRUE( settings.GetSamplesPerSide( 16 ) > settings.GetSamplesPerSide( 128 ) && settings.GetSamplesPerSide( 128 ) >= settings.GetSamplesPerSide( 1024 ) );
        ASSERT_TRUE( settings.GetSamplesPerSide( 1 ) <= 8 && settings.GetSamplesPerSide( 4096 ) >= 1 );
        // the same ball of other triangles
        CAssetMesh ball, other;
        AddBall( ball, 1.0f, 96, 48 );
        AddBall( other, 1.0f, 90, 50 );
        TComparison::CResult comparison;
        ASSERT_TRUE( ComparePainted( ball, Paint( 0.5f, 0.4f, 0.3f ), other, Paint( 0.5f, 0.4f, 0.3f ), settings, comparison ) );
        Float32 farthest = 0.0f;
        for ( size_t v=0; v<comparison.views.size(); ++v )
            if ( 200.0f == comparison.views[ v ].distance )
                farthest = std::max( farthest, comparison.views[ v ].difference );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: equal shapes at a distance: " << farthest );
        ASSERT_TRUE( farthest < 0.02f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: directions start at +Z and go over +X, the elevation looks down, and the pictures are upright" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh, 2, 0.0f, 0.0f, 0.5f, 0.4f );
        AddSquare( mesh, 0, 0.5f, 0.0f, 0.0f, 0.4f );
        AddSquare( mesh, 1, 0.0f, 0.5f, 0.0f, 0.4f );
        // before the red one, at its right and upper border
        AddSquare( mesh, 2, 0.35f, 0.35f, 0.55f, 0.05f );
        TSampler sampler;
        sampler.AddSurface( Paint( 1.0f, 0.0f, 0.0f ) );
        sampler.AddSurface( Paint( 0.0f, 0.0f, 1.0f ) );
        sampler.AddSurface( Paint( 0.0f, 1.0f, 0.0f ) );
        sampler.AddSurface( Paint( 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        TComparison::CSettings settings = OneView( 0.0f, 4 );
        settings.elevations.push_back( 90.0f );
        TComparison::CResult comparison;
        CORE::CString problem;
        ASSERT_TRUE( TComparison::Compare( sampler, sampler, settings, comparison, problem ) && 8 == comparison.views.size() );
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 0 ].source, 0.0f, 0.0f ), 0 ) );
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 1 ].source, 0.0f, 0.0f ), 2 ) );
        // the back sides are not there
        ASSERT_TRUE( 0 == PixelAt( comparison.views[ 2 ].source, 0.0f, 0.0f )[ 3 ] && 0 == PixelAt( comparison.views[ 3 ].source, 0.0f, 0.0f )[ 3 ] );
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 4 ].source, 0.0f, 0.0f ), 1 ) );
        // the middle of the box around the mesh is ( 0.05, 0.05, 0.075 )
        const Float32 half = 0.5f * (Float32) comparison.views[ 0 ].side * comparison.views[ 0 ].pixelSize;
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 0 ].source, 0.3f / half, 0.3f / half ), 2 ) );
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 0 ].source, -0.3f / half, 0.3f / half ), 0 ) && IsOnly( PixelAt( comparison.views[ 0 ].source, 0.3f / half, -0.3f / half ), 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: cut-outs and blended surfaces let the ray through, a double sided one shows its back" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh, 2, 0.0f, 0.0f, 0.0f, 0.5f );
        AddSquare( mesh, 2, 0.0f, 0.0f, 0.2f, 0.5f );
        const TComparison::CSettings settings = OneView( 0.0f, 2 );
        TSampler open, cut, blended;
        TSampler::CSurface front = Paint( 0.0f, 0.0f, 1.0f, 0.4f );
        TSampler::CSurface back = Paint( 1.0f, 0.0f, 0.0f );
        back.doubleSided = true;
        open.AddSurface( back );
        open.AddSurface( front );
        front.alphaMode = ALPHAMODE_MASK;
        front.alphaCutoff = 0.5f;
        cut.AddSurface( back );
        cut.AddSurface( front );
        front.alphaMode = ALPHAMODE_BLEND;
        blended.AddSurface( back );
        blended.AddSurface( front );
        ASSERT_TRUE( open.SetGeometry( mesh ) && cut.SetGeometry( mesh ) && blended.SetGeometry( mesh ) );
        TComparison::CResult comparison;
        CORE::CString problem;
        ASSERT_TRUE( TComparison::Compare( open, cut, settings, comparison, problem ) );
        ASSERT_TRUE( IsOnly( PixelAt( comparison.views[ 0 ].source, 0.0f, 0.0f ), 2 ) && IsOnly( PixelAt( comparison.views[ 0 ].result, 0.0f, 0.0f ), 0 ) );
        ASSERT_TRUE( comparison.IsAboveLimit() && 0.0f == comparison.outlineDifference );
        // from behind only the double sided square is there, darker as the light comes from the front
        const UInt8* behind = PixelAt( comparison.views[ 1 ].source, 0.0f, 0.0f );
        ASSERT_TRUE( 255 == behind[ 3 ] && behind[ 0 ] > behind[ 2 ] && behind[ 0 ] < PixelAt( comparison.views[ 0 ].result, 0.0f, 0.0f )[ 0 ] );
        ASSERT_TRUE( TComparison::Compare( open, blended, settings, comparison, problem ) );
        const UInt8* mixed = PixelAt( comparison.views[ 0 ].result, 0.0f, 0.0f );
        ASSERT_TRUE( 255 == mixed[ 3 ] && mixed[ 0 ] > 60 && mixed[ 2 ] > 60 && mixed[ 0 ] > mixed[ 2 ] );

        // alone the blended square has its opacity in the picture
        CAssetMesh pane;
        AddSquare( pane, 2, 0.0f, 0.0f, 0.0f, 0.5f );
        ASSERT_TRUE( ComparePainted( pane, front, pane, Paint( 0.0f, 0.0f, 1.0f ), settings, comparison ) );
        ASSERT_TRUE( 102 == PixelAt( comparison.views[ 0 ].source, 0.0f, 0.0f )[ 3 ] );
        ASSERT_TRUE( Near( 0.6f, comparison.views[ 0 ].outlineDifference, 0.01f ) && 0.0f == comparison.views[ 1 ].outlineDifference );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: the light, the roughness, the metalness, the normals and the emission show" )
    try
    {
        CAssetMesh ball, flat;
        AddBall( ball, 0.5f, 48, 24 );
        flat = ball;
        flat.subMeshes[ 0 ].GenerateFlatNormals();
        const TComparison::CSettings settings = OneView( 30.0f );
        TComparison::CResult comparison;
        const TSampler::CSurface rough = Paint( 0.5f, 0.5f, 0.5f );
        TSampler::CSurface smooth = rough, metal = rough, lamp = rough;
        smooth.roughnessFactor = 0.2f;
        metal.metalnessFactor = 1.0f;
        lamp.emissionFactor[ 0 ] = 0.5f;
        ASSERT_TRUE( ComparePainted( ball, rough, ball, smooth, settings, comparison ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: a highlight: difference " << comparison.difference << ", local " << comparison.localDifference );
        ASSERT_TRUE( comparison.localDifference > 0.02f );
        ASSERT_TRUE( PixelAt( comparison.views[ 0 ].source, 0.0f, 0.4f )[ 0 ] > PixelAt( comparison.views[ 0 ].source, 0.0f, -0.4f )[ 0 ] + 40 );
        ASSERT_TRUE( ComparePainted( ball, rough, ball, metal, settings, comparison ) && comparison.difference > 0.05f );
        ASSERT_TRUE( ComparePainted( ball, rough, flat, rough, settings, comparison ) && comparison.difference > 0.0f && 0.0f == comparison.outlineDifference );
        ASSERT_TRUE( ComparePainted( ball, rough, ball, lamp, settings, comparison ) && comparison.difference > 0.05f );
        const UInt8* lit = PixelAt( comparison.views[ 0 ].result, 0.0f, -0.4f );
        ASSERT_TRUE( lit[ 0 ] > lit[ 1 ] + 40 && lit[ 1 ] == lit[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: a texture that is too fine for the screen flickers, with its mipmaps it does not" )
    try
    {
        CAssetMesh square;
        AddSquare( square, 1, 0.0f, 0.0f, 0.0f, 1.0f );
        static const UInt32 side = 512;
        IMAGE::TPixelMapPtr fine( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) );
        UInt32 random = 1;
        for ( UInt32 i=0; i<side * side; ++i )
        {
            random = random * 1664525 + 1013904223;
            static_cast< UInt8* >( fine->GetDataPtr() )[ i ] = 0 != ( random & 0x10000 ) ? 255 : 0;
        }
        TSampler steady, glittering;
        glittering.SetUsesMipmaps( false );
        TSampler::CSurface surface = Paint( 0.8f, 0.8f, 0.8f );
        surface.baseColour.picture = steady.AddPicture( fine );
        steady.AddSurface( surface );
        surface.baseColour.picture = glittering.AddPicture( fine );
        glittering.AddSurface( surface );
        ASSERT_TRUE( steady.SetGeometry( square ) && glittering.SetGeometry( square ) );
        TComparison::CSettings settings;
        settings.distances.assign( 1, 60.0f );
        TComparison::CResult comparison;
        CORE::CString problem;
        ASSERT_TRUE( TComparison::Compare( steady, glittering, settings, comparison, problem ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceComparison: no mipmaps: difference " << comparison.difference << ", local " << comparison.localDifference << ", flicker " << comparison.views[ 0 ].sourceFlicker << " and " << comparison.views[ 0 ].resultFlicker );
        ASSERT_TRUE( comparison.addedFlicker > settings.maxAddedFlicker && comparison.IsAboveLimit() );
        ASSERT_TRUE( TComparison::Compare( glittering, steady, settings, comparison, problem ) && 0.0f == comparison.addedFlicker );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: one thread and many give the same bytes, and values without pictures are the same" )
    try
    {
        CAssetMesh dense, crude;
        AddBall( dense, 1.0f, 32, 16 );
        AddBall( crude, 1.0f, 8, 6 );
        TComparison::CSettings settings;
        TComparison::CResult one, many, plain;
        settings.threadCount = 1;
        ASSERT_TRUE( ComparePainted( dense, Paint( 0.5f, 0.3f, 0.2f ), crude, Paint( 0.5f, 0.3f, 0.2f ), settings, one ) );
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( CORE::CTaskManager::DefaultThreadPoolName );
        ASSERT_FALSE( pool.IsNULL() );
        const Int32 oldMaximum = pool->GetDesiredMaxTotalNrOfThreads();
        const UInt32 oldMinimum = pool->GetDesiredMinNrOfWorkerThreads();
        pool->SetDesiredMaxTotalNrOfThreads( 8 );
        pool->SetDesiredMinNrOfWorkerThreads( 8 );
        ASSERT_TRUE( pool->GetActiveNrOfWorkerThreads() > 1 );
        settings.threadCount = 16;
        ASSERT_TRUE( ComparePainted( dense, Paint( 0.5f, 0.3f, 0.2f ), crude, Paint( 0.5f, 0.3f, 0.2f ), settings, many ) );
        pool->SetDesiredMinNrOfWorkerThreads( oldMinimum );
        pool->SetDesiredMaxTotalNrOfThreads( oldMaximum );
        settings.threadCount = 0;
        settings.keepsPictures = false;
        ASSERT_TRUE( ComparePainted( dense, Paint( 0.5f, 0.3f, 0.2f ), crude, Paint( 0.5f, 0.3f, 0.2f ), settings, plain ) );
        bool areEqual = one.views.size() == many.views.size() && one.views.size() == plain.views.size();
        for ( size_t v=0; areEqual && v<one.views.size(); ++v )
        {
            const TComparison::CView& a = one.views[ v ];
            const TComparison::CView& b = many.views[ v ];
            const TComparison::CView& c = plain.views[ v ];
            areEqual = HaveSamePixels( a.source, b.source ) && HaveSamePixels( a.result, b.result ) && c.source.IsNULL() && c.result.IsNULL() &&
                       a.difference == b.difference && a.localDifference == b.localDifference && a.resultFlicker == b.resultFlicker &&
                       a.difference == c.difference && a.localDifference == c.localDifference && a.resultFlicker == c.resultFlicker;
        }
        ASSERT_TRUE( areEqual );
        IMAGE::TPixelMapPtr sheet;
        CORE::CString problem;
        ASSERT_TRUE( !TComparison::MakeContactSheet( plain, 256, sheet, problem ) && sheet.IsNULL() && !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: a mesh that is larger than the largest picture gets larger pixels" )
    try
    {
        CAssetMesh ball;
        AddBall( ball, 1.0f, 24, 12 );
        TComparison::CSettings settings = OneView( 45.0f );
        settings.maxPictureSide = 64;
        TComparison::CResult comparison;
        ASSERT_TRUE( ComparePainted( ball, Paint( 1.0f, 1.0f, 1.0f ), ball, Paint( 1.0f, 1.0f, 1.0f ), settings, comparison ) );
        ASSERT_TRUE( 64 == comparison.views[ 0 ].side && comparison.views[ 0 ].pixelSize > 0.05f );
        ASSERT_TRUE( 255 == PixelAt( comparison.views[ 0 ].source, 0.0f, 0.0f )[ 3 ] && 0 == PixelAt( comparison.views[ 0 ].source, -0.99f, 0.0f )[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: the contact sheet has a column per direction and three rows for each distance and elevation, with frames around what is above the limit" )
    try
    {
        CAssetMesh ball;
        AddBall( ball, 0.5f, 24, 12 );
        TComparison::CSettings settings = OneView( 50.0f, 3 );
        settings.distances.push_back( 4.0f * settings.distances[ 0 ] );
        TComparison::CResult comparison;
        ASSERT_TRUE( ComparePainted( ball, Paint( 1.0f, 0.0f, 0.0f ), ball, Paint( 0.0f, 1.0f, 0.0f ), settings, comparison ) && 6 == comparison.viewsAboveLimit );
        comparison.views[ 1 ].isAboveLimit = false;
        comparison.views[ 4 ].isAboveLimit = false;
        IMAGE::TPixelMapPtr sheet;
        CORE::CString problem;
        const UInt32 gap = TComparison::SheetGap;
        const UInt32 cellSizes[ 2 ] = { 1000, 50 };
        for ( UInt32 s=0; s<2; ++s )
        {
            const UInt32 cell = cellSizes[ s ] < comparison.views[ 0 ].side ? cellSizes[ s ] : comparison.views[ 0 ].side;
            ASSERT_TRUE( TComparison::MakeContactSheet( comparison, cellSizes[ s ], sheet, problem ) );
            const UInt32 width = sheet->GetWidthInPixels();
            ASSERT_TRUE( 3 * ( cell + gap ) + gap == width && 6 * ( cell + gap ) + gap == sheet->GetHeightInPixels() );
            const UInt8* texels = Texels( *sheet );
            bool areRight = true;
            for ( UInt32 row=0; row<6; ++row )
            {
                const UInt8* middle = texels + ( (size_t) ( gap + row * ( cell + gap ) + cell / 2 ) * width + gap + cell / 2 ) * 4;
                areRight = areRight && ( 2 == row % 3 ? middle[ 0 ] > 100 && middle[ 1 ] > 100 : IsOnly( middle, row % 3 ) );
                const UInt8* corner = texels + ( (size_t) ( gap + row * ( cell + gap ) ) * width + gap ) * 4;
                areRight = areRight && corner[ 0 ] == ( 2 == row % 3 ? 0 : 96 );
            }
            ASSERT_TRUE( areRight );
            // the first view has a frame, the second has none of its own
            ASSERT_TRUE( texels[ 0 ] > 200 && texels[ 1 ] < 50 && 255 == texels[ 3 ] );
            ASSERT_TRUE( 0 == texels[ (size_t) ( gap + cell + gap + cell / 2 ) * 4 ] );
        }
        ASSERT_FALSE( TComparison::MakeContactSheet( TComparison::CResult(), 256, sheet, problem ) );
        ASSERT_FALSE( TComparison::MakeContactSheet( comparison, 0, sheet, problem ) );

        IMAGE::TPixelMapPtr difference;
        ASSERT_TRUE( TComparison::MakeDifference( *comparison.views[ 0 ].source, *comparison.views[ 0 ].source, difference ) && 0 == PixelAt( difference, 0.0f, 0.0f )[ 0 ] );
        ASSERT_FALSE( TComparison::MakeDifference( *comparison.views[ 0 ].source, *comparison.views[ 3 ].source, difference ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: the materials of scenes are used, and what cannot be drawn is refused with the reason" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        CAssetMesh green = scene.m_meshes[ 0 ];
        green.subMeshes[ 0 ].m_materialIndex = 1;
        TComparison::CSettings settings = OneView( 50.0f );
        TComparison::CResult comparison;
        CConversionReport report;
        CORE::CString problem;
        ASSERT_TRUE( TComparison::Compare( scene, scene.m_meshes[ 0 ], scene, scene.m_meshes[ 0 ], settings, comparison, report, problem ) && 0.0f == comparison.difference );
        ASSERT_TRUE( TComparison::Compare( scene, scene.m_meshes[ 0 ], scene, green, settings, comparison, report, problem ) && comparison.difference > 0.3f );
        ASSERT_TRUE( !TComparison::Compare( scene, scene.m_meshes[ 0 ], scene, CAssetMesh(), settings, comparison, report, problem ) && problem.HasSubstr( "the result cannot be drawn" ) >= 0 );
        ASSERT_TRUE( comparison.views.empty() );
        ASSERT_TRUE( !TComparison::Compare( scene, CAssetMesh(), scene, green, settings, comparison, report, problem ) && problem.HasSubstr( "the source cannot be drawn" ) >= 0 );
        CAssetMesh broken = green;
        broken.subMeshes[ 0 ].m_indices.assign( 3, 100000 );
        ASSERT_FALSE( TComparison::Compare( scene, green, scene, broken, settings, comparison, report, problem ) );
        broken = green;
        broken.subMeshes[ 0 ].m_positions[ 4 ] = sqrtf( -1.0f );
        ASSERT_TRUE( !TComparison::Compare( scene, green, scene, broken, settings, comparison, report, problem ) && problem.HasSubstr( "no number" ) >= 0 );
        TSampler empty;
        ASSERT_FALSE( TComparison::Compare( empty, empty, settings, comparison, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceComparison: settings that nothing can be drawn with are refused" )
    try
    {
        CORE::CString problem;
        ASSERT_TRUE( TComparison::CSettings().IsValid( problem ) );
        UInt32 refused = 0;
        for ( UInt32 i=0; i<14; ++i )
        {
            TComparison::CSettings settings;
            switch ( i )
            {
                case 0: settings.elevations.clear(); break;
                case 1: settings.elevations.push_back( 91.0f ); break;
                case 2: settings.directions = 0; break;
                case 3: settings.distances.clear(); break;
                case 4: settings.distances.push_back( 0.0f ); break;
                case 5: settings.distances.push_back( sqrtf( -1.0f ) ); break;
                case 6: settings.verticalFieldOfView = 180.0f; break;
                case 7: settings.screenHeight = 0; break;
                case 8: settings.maxPictureSide = 15; break;
                case 9: settings.samplesPerSide = 0; break;
                case 10: settings.samplesPerSide = 9; break;
                case 11: settings.towardsLight = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f ); break;
                case 12: settings.lightStrength = -1.0f; break;
                default: settings.ambientStrength = sqrtf( -1.0f ); break;
            }
            problem.Clear();
            if ( !settings.IsValid( problem ) && !problem.IsNULLOrEmpty() )
                ++refused;
        }
        ASSERT_TRUE( 14 == refused );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
