/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H
#include "assetpluginBLEND_CBlendLoopNormalSpace.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H
#include "assetpluginBLEND_CBlendNormalCalculator.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H ? */

#include "TestBlendSupport.h"
#include "TestBlendWriter.h"
#include "TestBlendMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::BLEND;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

const Float32 Pi = 3.14159265f;

/** The UV of the corners of a quad: V up as Blender has it */
void
AddQuadUvs( GUCEF::vector< Float32 >& uvs, UInt32 faces )
{
    static const Float32 corner[ 8 ] = { 0, 0, 1, 0, 1, 1, 0, 1 };
    for ( UInt32 f=0; f<faces; ++f )
        for ( UInt32 c=0; c<8; ++c )
            uvs.push_back( corner[ c ] );
}

CTestMeshData
CubeWithUvs( void )
{
    CTestMeshData cube = CTestMeshData::Cube();
    AddQuadUvs( cube.uvs, 6 );
    return cube;
}

/** The first vertex at the position that has the normal; -1 for none */
Int32
FindCorner( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, Float32 nx, Float32 ny, Float32 nz )
{
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        if ( Near( subMesh.positions[ v*3 ], x ) && Near( subMesh.positions[ v*3+1 ], y ) && Near( subMesh.positions[ v*3+2 ], z ) &&
             Near( subMesh.normals[ v*3 ], nx, 1e-3f ) && Near( subMesh.normals[ v*3+1 ], ny, 1e-3f ) && Near( subMesh.normals[ v*3+2 ], nz, 1e-3f ) )
            return (Int32) v;
    }
    return -1;
}

/** Imports the box that the mesh makes; the first submesh is returned through the scene */
bool
ImportMesh( const CORE::CString& name, const CTestBlendOptions& options, const CTestMeshData& mesh, CAssetScene& scene, CConversionReport& report )
{
    CORE::CDynamicBuffer bytes;
    MakeBoxBlend( options, mesh, bytes );
    return ImportBlendBytes( name, "mesh.blend", bytes, scene, report ) && 1 == scene.meshes.size() && !scene.meshes[ 0 ].subMeshes.empty();
}

CTestBlendOptions
OptionsOf( ETestMeshLayout layout )
{
    CTestBlendOptions options;
    options.layout = layout;
    if ( MESHLAYOUT_POLYGON == layout )
        options.version = 306;
    else
    if ( MESHLAYOUT_TESSFACE == layout )
    {
        options.version = 262;
        options.pointerSize = 4;
    }
    return options;
}

/** Whether every triangle runs counter-clockwise around the normal of its first vertex */
bool
IsWindingKept( const CAssetSubMesh& subMesh )
{
    for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
    {
        const UInt32 a = subMesh.indices[ t*3 ], b = subMesh.indices[ t*3+1 ], c = subMesh.indices[ t*3+2 ];
        const Float32* pa = &subMesh.positions[ a*3 ]; const Float32* pb = &subMesh.positions[ b*3 ]; const Float32* pc = &subMesh.positions[ c*3 ];
        const Float32 e1[ 3 ] = { pb[ 0 ] - pa[ 0 ], pb[ 1 ] - pa[ 1 ], pb[ 2 ] - pa[ 2 ] };
        const Float32 e2[ 3 ] = { pc[ 0 ] - pa[ 0 ], pc[ 1 ] - pa[ 1 ], pc[ 2 ] - pa[ 2 ] };
        const Float32 cross[ 3 ] = { e1[ 1 ]*e2[ 2 ] - e1[ 2 ]*e2[ 1 ], e1[ 2 ]*e2[ 0 ] - e1[ 0 ]*e2[ 2 ], e1[ 0 ]*e2[ 1 ] - e1[ 1 ]*e2[ 0 ] };
        if ( cross[ 0 ] * subMesh.normals[ a*3 ] + cross[ 1 ] * subMesh.normals[ a*3+1 ] + cross[ 2 ] * subMesh.normals[ a*3+2 ] <= 0.0f )
            return false;
    }
    return true;
}

/** The signed area (seen from +Z) of a triangle of the submesh */
Float32
TriangleArea( const CAssetSubMesh& subMesh, UInt32 triangle )
{
    const UInt32 a = subMesh.indices[ triangle*3 ], b = subMesh.indices[ triangle*3+1 ], c = subMesh.indices[ triangle*3+2 ];
    const Float32* pa = &subMesh.positions[ a*3 ]; const Float32* pb = &subMesh.positions[ b*3 ]; const Float32* pc = &subMesh.positions[ c*3 ];
    return 0.5f * ( ( pb[ 0 ] - pa[ 0 ] ) * ( pc[ 1 ] - pa[ 1 ] ) - ( pb[ 1 ] - pa[ 1 ] ) * ( pc[ 0 ] - pa[ 0 ] ) );
}

Float32
Length( const Float32* v )
{
    return sqrtf( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestBlendMeshLayouts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layouts: the attribute layout (4.x), the polygon layout (2.63 to 3.5) and the tessface layout (up to 2.62) give the same cube with the V of the UV flipped" )
    try
    {
        static const ETestMeshLayout layouts[ 3 ] = { MESHLAYOUT_ATTRIBUTE, MESHLAYOUT_POLYGON, MESHLAYOUT_TESSFACE };
        for ( UInt32 l=0; l<3; ++l )
        {
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "layout" + CORE::UInt32ToString( l ), OptionsOf( layouts[ l ] ), CubeWithUvs(), scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            REQUIRE( 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( "BoxMesh" == scene.meshes[ 0 ].name );
            ASSERT_TRUE( 24 == subMesh.GetVertexCount() && 12 == subMesh.GetTriangleCount() && 72 == subMesh.normals.size() && 1 == subMesh.GetUvSetCount() );
            ASSERT_TRUE( IsWindingKept( subMesh ) );

            // the corner 0 of the face at -Z has the UV (0,0) of Blender, the corner 2 of it (1,1)
            const Int32 first = FindCorner( subMesh, -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f );
            const Int32 third = FindCorner( subMesh, 0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f );
            REQUIRE( first >= 0 && third >= 0 );
            ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ first * 2 ], 0.0f ) && Near( subMesh.uvSets[ 0 ][ first * 2 + 1 ], 1.0f ) );
            ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ third * 2 ], 1.0f ) && Near( subMesh.uvSets[ 0 ][ third * 2 + 1 ], 0.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendTriangulation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Triangulation: a concave polygon and concave quads become counter-clockwise triangles that cover exactly the face" )
    try
    {
        for ( UInt32 variant=0; variant<4; ++variant )
        {
            CTestMeshData mesh;
            Float32 expectedArea = 0.0f;
            UInt32 expectedTriangles = 0;
            if ( 0 == variant )
            {
                // a U: the notch of 2 by 2 is no part of the face
                static const Float32 outline[ 16 ] = { 0,0, 4,0, 4,3, 3,3, 3,1, 1,1, 1,3, 0,3 };
                GUCEF::vector< UInt32 > face;
                for ( UInt32 v=0; v<8; ++v )
                {
                    mesh.AddVertex( outline[ v*2 ], outline[ v*2+1 ], 0.0f );
                    face.push_back( v );
                }
                mesh.faces.push_back( face );
                mesh.slots.push_back( 0 );
                mesh.smooth.push_back( 0 );
                expectedArea = 8.0f;
                expectedTriangles = 6;
            }
            else
            {
                // a dart with its reflex vertex at (1,1); the variants start at another vertex so that the diagonal 0-2 is inside or outside
                static const Float32 outline[ 8 ] = { 0,0, 3,0, 1,1, 0,3 };
                for ( UInt32 v=0; v<4; ++v )
                {
                    const UInt32 at = ( v + variant - 1 ) % 4;
                    mesh.AddVertex( outline[ at*2 ], outline[ at*2+1 ], 0.0f );
                }
                mesh.AddFace( 0, 1, 2, 3 );
                expectedArea = 3.0f;
                expectedTriangles = 2;
            }

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "triangulation" + CORE::UInt32ToString( variant ), CTestBlendOptions(), mesh, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( expectedTriangles == subMesh.GetTriangleCount() );
            Float32 total = 0.0f;
            bool isInNotch = false;
            for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
            {
                const Float32 area = TriangleArea( subMesh, t );
                ASSERT_TRUE( area > 1e-4f );
                total += area;
                if ( 0 == variant )
                {
                    Float32 centre[ 2 ] = { 0.0f, 0.0f };
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        centre[ 0 ] += subMesh.positions[ subMesh.indices[ t*3+c ]*3 ] / 3.0f;
                        centre[ 1 ] += subMesh.positions[ subMesh.indices[ t*3+c ]*3+1 ] / 3.0f;
                    }
                    isInNotch = isInNotch || ( centre[ 0 ] > 1.0f && centre[ 0 ] < 3.0f && centre[ 1 ] > 1.0f );
                }
            }
            ASSERT_TRUE( Near( total, expectedArea, 1e-3f ) );
            ASSERT_FALSE( isInNotch );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendSmoothing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Smoothing: smooth faces share normals, flat and sharp edges and the smoothing angle of files before 4.1 split them, and 4.1 and later have no auto smooth" )
    try
    {
        const Float32 diagonal = 1.0f / sqrtf( 3.0f );

        // all faces smooth: the 8 vertices of the cube with the normal along the diagonal
        {
            CTestMeshData cube = CTestMeshData::Cube();
            for ( size_t f=0; f<cube.smooth.size(); ++f )
                cube.smooth[ f ] = 1;
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "smooth_all", CTestBlendOptions(), cube, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 8 == subMesh.GetVertexCount() && 12 == subMesh.GetTriangleCount() );
            for ( UInt32 v=0; v<8; ++v )
            {
                const Float32 sx = subMesh.positions[ v*3 ] > 0.0f ? 1.0f : -1.0f, sy = subMesh.positions[ v*3+1 ] > 0.0f ? 1.0f : -1.0f, sz = subMesh.positions[ v*3+2 ] > 0.0f ? 1.0f : -1.0f;
                ASSERT_TRUE( Near( subMesh.normals[ v*3 ], sx * diagonal, 1e-3f ) && Near( subMesh.normals[ v*3+1 ], sy * diagonal, 1e-3f ) && Near( subMesh.normals[ v*3+2 ], sz * diagonal, 1e-3f ) );
            }

            // the same with the 4.2 flag of auto smooth set: ignored there
            cube.hasAutoSmooth = true;
            cube.smoothAngle = 30.0f * Pi / 180.0f;
            CAssetScene ignored;
            CConversionReport ignoredReport;
            REQUIRE( ImportMesh( "smooth_ignored", CTestBlendOptions(), cube, ignored, ignoredReport ) );
            ASSERT_TRUE( 8 == ignored.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );

            // a file of 3.6 with auto smooth at 30 degrees: the 90 degree edges of the cube are split
            CAssetScene split;
            CConversionReport splitReport;
            REQUIRE( ImportMesh( "smooth_angle", OptionsOf( MESHLAYOUT_POLYGON ), cube, split, splitReport ) );
            ASSERT_TRUE( 24 == split.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );

            // and at 180 degrees nothing is split
            cube.smoothAngle = Pi;
            CAssetScene whole;
            CConversionReport wholeReport;
            REQUIRE( ImportMesh( "smooth_wide", OptionsOf( MESHLAYOUT_POLYGON ), cube, whole, wholeReport ) );
            ASSERT_TRUE( 8 == whole.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );

            // 3.6 without the flag: no angle limit
            cube.hasAutoSmooth = false;
            cube.smoothAngle = 30.0f * Pi / 180.0f;
            CAssetScene unflagged;
            CConversionReport unflaggedReport;
            REQUIRE( ImportMesh( "smooth_noflag", OptionsOf( MESHLAYOUT_POLYGON ), cube, unflagged, unflaggedReport ) );
            ASSERT_TRUE( 8 == unflagged.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );
        }

        // two smooth quads at a right angle: the 2 vertices of the shared edge have one normal, or two when the edge is marked sharp
        for ( UInt32 isSharp=0; isSharp<2; ++isSharp )
        {
            CTestMeshData fold;
            fold.AddVertex( 0, 0, 0 ); fold.AddVertex( 1, 0, 0 ); fold.AddVertex( 1, 1, 0 ); fold.AddVertex( 0, 1, 0 );
            fold.AddVertex( 1, 0, 1 ); fold.AddVertex( 1, 1, 1 );
            fold.AddFace( 0, 1, 2, 3 );
            fold.AddFace( 1, 2, 5, 4 );
            fold.smooth[ 0 ] = fold.smooth[ 1 ] = 1;
            if ( isSharp )
            {
                fold.sharpEdges.push_back( 1 );
                fold.sharpEdges.push_back( 2 );
            }
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "fold" + CORE::UInt32ToString( isSharp ), CTestBlendOptions(), fold, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( ( isSharp ? 8u : 6u ) == subMesh.GetVertexCount() && 4 == subMesh.GetTriangleCount() );
            const Float32 half = sqrtf( 0.5f );
            ASSERT_TRUE( isSharp ? ( FindCorner( subMesh, 1, 0, 0, 0, 0, 1 ) >= 0 && FindCorner( subMesh, 1, 0, 0, 1, 0, 0 ) >= 0 ) : FindCorner( subMesh, 1, 0, 0, half, 0, half ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNormalCalculator( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Normals: the calculator gives flat faces their face normal, weights the normal of a fan by the angles of its corners and splits at sharp edges" )
    try
    {
        // a cube of 6 quads
        const CTestMeshData cube = CTestMeshData::Cube();
        CBlendNormalCalculator::TFloatVector positions( cube.positions );
        CBlendNormalCalculator::TUInt32Vector offsets, corners, none;
        for ( size_t f=0; f<cube.faces.size(); ++f )
        {
            offsets.push_back( (UInt32) corners.size() );
            for ( size_t c=0; c<cube.faces[ f ].size(); ++c )
                corners.push_back( cube.faces[ f ][ c ] );
        }
        offsets.push_back( (UInt32) corners.size() );
        CBlendNormalCalculator::TUInt8Vector flat( 6, 0 ), smooth( 6, 1 );
        CBlendNormalCalculator::TInt16Vector noCustom;
        CBlendNormalCalculator calculator;

        CBlendNormalCalculator::TFloatVector normals;
        calculator.Calculate( positions, offsets, corners, flat, none, Pi, noCustom, normals );
        REQUIRE( 72 == normals.size() );
        for ( UInt32 c=0; c<24; ++c )
            ASSERT_TRUE( Near( Length( &normals[ c*3 ] ), 1.0f, 1e-4f ) );
        // the first face is the one at -Z
        ASSERT_TRUE( Near( normals[ 2 ], -1.0f, 1e-4f ) && Near( normals[ 0 ], 0.0f, 1e-4f ) );
        // the second face is the one at +Z
        ASSERT_TRUE( Near( normals[ 4*3 + 2 ], 1.0f, 1e-4f ) );

        calculator.Calculate( positions, offsets, corners, smooth, none, Pi, noCustom, normals );
        for ( UInt32 c=0; c<24; ++c )
            ASSERT_TRUE( Near( fabsf( normals[ c*3 ] ), 1.0f / sqrtf( 3.0f ), 1e-4f ) && Near( Length( &normals[ c*3 ] ), 1.0f, 1e-4f ) );

        // the angle between the faces of the cube is over 30 degrees: flat
        calculator.Calculate( positions, offsets, corners, smooth, none, 30.0f * Pi / 180.0f, noCustom, normals );
        ASSERT_TRUE( Near( normals[ 2 ], -1.0f, 1e-4f ) && Near( normals[ 4*3 + 2 ], 1.0f, 1e-4f ) );

        // a corner that is shared by three faces at a vertex gets the normal that weights the faces by their angles: equal here
        calculator.Calculate( positions, offsets, corners, smooth, none, 100.0f * Pi / 180.0f, noCustom, normals );
        ASSERT_TRUE( Near( fabsf( normals[ 0 ] ), 1.0f / sqrtf( 3.0f ), 1e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendCustomNormals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Custom normals: the space of a corner decodes the two numbers, and the file's custom normals replace the computed ones in files before 4.1 only with auto smooth" )
    try
    {
        typedef CBlendLoopNormalSpace::TVector TVector;
        CBlendLoopNormalSpace space;
        space.Define( TVector( 0, 0, 1 ), TVector( 1, 0, 0 ), TVector( 0, 1, 0 ), GUCEF_NULL );
        ASSERT_TRUE( space.IsValid() );
        const Int16 zero[ 2 ] = { 0, 0 };
        TVector decoded = space.Decode( zero );
        ASSERT_TRUE( Near( decoded.x, 0.0f ) && Near( decoded.y, 0.0f ) && Near( decoded.z, 1.0f ) );
        const Int16 alongRef[ 2 ] = { 32767, 0 };
        decoded = space.Decode( alongRef );
        ASSERT_TRUE( Near( decoded.x, 1.0f, 1e-3f ) && Near( decoded.y, 0.0f, 1e-3f ) && Near( decoded.z, 0.0f, 1e-3f ) );
        const Int16 diagonalUp[ 2 ] = { 16384, 32767 };
        decoded = space.Decode( diagonalUp );
        ASSERT_TRUE( Near( decoded.x, 0.0f, 2e-3f ) && Near( decoded.y, sqrtf( 0.5f ), 2e-3f ) && Near( decoded.z, sqrtf( 0.5f ), 2e-3f ) );

        // what is encoded is decoded
        static const Float32 targets[ 5 ][ 3 ] = { { 0.3f, 0.2f, 1.0f }, { -0.4f, 0.5f, 1.0f }, { 0.1f, -0.7f, 0.6f }, { 1.0f, 1.0f, 0.2f }, { -1.0f, -0.2f, -0.5f } };
        for ( UInt32 t=0; t<5; ++t )
        {
            TVector target( targets[ t ][ 0 ], targets[ t ][ 1 ], targets[ t ][ 2 ] );
            target = target.Normalized();
            Int16 data[ 2 ];
            space.Encode( target, data );
            const TVector back = space.Decode( data );
            ASSERT_TRUE( Near( back.x, target.x, 3e-3f ) && Near( back.y, target.y, 3e-3f ) && Near( back.z, target.z, 3e-3f ) );
        }

        // the file: the first corner of the face at -Z (vertex 0, its edges go to vertex 2, the next corner, and vertex 1, the previous corner)
        TVector target( 0.3f, 0.2f, -1.0f );
        target = target.Normalized();
        CBlendLoopNormalSpace cornerSpace;
        cornerSpace.Define( TVector( 0, 0, -1 ), TVector( 0, 1, 0 ), TVector( 1, 0, 0 ), GUCEF_NULL );
        Int16 data[ 2 ];
        cornerSpace.Encode( target, data );
        ASSERT_TRUE( 0 != data[ 0 ] );

        for ( UInt32 variant=0; variant<4; ++variant )
        {
            // 0: 4.2, 1: 3.6 with auto smooth, 2: 3.6 without it, 3: 4.2 with the numbers 0
            CTestMeshData cube = CTestMeshData::Cube();
            cube.customNormals.assign( 48, 0 );
            if ( 3 != variant )
            {
                cube.customNormals[ 0 ] = data[ 0 ];
                cube.customNormals[ 1 ] = data[ 1 ];
            }
            cube.hasAutoSmooth = 1 == variant;
            cube.smoothAngle = Pi;
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "custom" + CORE::UInt32ToString( variant ), OptionsOf( 0 == variant || 3 == variant ? MESHLAYOUT_ATTRIBUTE : MESHLAYOUT_POLYGON ), cube, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 24 == subMesh.GetVertexCount() );
            const Int32 tilted = FindCorner( subMesh, -0.5f, -0.5f, -0.5f, target.x, target.y, target.z );
            const Int32 plain = FindCorner( subMesh, -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f );
            if ( 0 == variant || 1 == variant )
                ASSERT_TRUE( tilted >= 0 && plain < 0 );
            else
                ASSERT_TRUE( plain >= 0 && tilted < 0 );
            // the other corners keep the normal of their face
            ASSERT_TRUE( FindCorner( subMesh, 0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendMeshAttributes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Attributes: material slots become submeshes, byte colours become linear floats, at most 4 UV maps are kept and what is not read is reported" )
    try
    {
        // two slots
        {
            CTestMeshData cube = CTestMeshData::Cube();
            cube.slotCount = 2;
            for ( UInt32 f=2; f<6; ++f )
                cube.slots[ f ] = 1;
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "slots", CTestBlendOptions(), cube, scene, report ) );
            REQUIRE( 2 == scene.meshes[ 0 ].subMeshes.size() );
            ASSERT_TRUE( 4 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() && 8 == scene.meshes[ 0 ].subMeshes[ 1 ].GetTriangleCount() );
        }

        // colours: sRGB bytes are linear floats, the alpha is kept
        {
            CTestMeshData cube = CTestMeshData::Cube();
            for ( UInt32 c=0; c<24; ++c )
            {
                cube.byteColours.push_back( 255 ); cube.byteColours.push_back( 128 ); cube.byteColours.push_back( 0 ); cube.byteColours.push_back( 255 );
            }
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "colours", CTestBlendOptions(), cube, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            REQUIRE( subMesh.colours.size() == (size_t) subMesh.GetVertexCount() * 4 );
            ASSERT_TRUE( Near( subMesh.colours[ 0 ], 1.0f, 2e-3f ) && Near( subMesh.colours[ 1 ], 0.2158f, 2e-3f ) && Near( subMesh.colours[ 2 ], 0.0f, 2e-3f ) && Near( subMesh.colours[ 3 ], 1.0f, 2e-3f ) );
        }

        // six UV maps: four are kept
        {
            CTestMeshData cube = CubeWithUvs();
            AddQuadUvs( cube.uvs2, 6 );
            for ( UInt32 s=0; s<4; ++s )
            {
                cube.moreUvs.push_back( GUCEF::vector< Float32 >() );
                AddQuadUvs( cube.moreUvs.back(), 6 );
            }
            cube.hasVertexGroups = true;
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportMesh( "uvmaps", CTestBlendOptions(), cube, scene, report ) );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( CAssetSubMesh::MaxUvSets == subMesh.GetUvSetCount() && 24 == subMesh.GetVertexCount() );
            // the maps beyond the fourth are reported
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_SKIPPED ) >= 1 && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformBlendMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Mesh" );

    TestBlendMeshLayouts();
    TestBlendTriangulation();
    TestBlendSmoothing();
    TestBlendNormalCalculator();
    TestBlendCustomNormals();
    TestBlendMeshAttributes();
}

/*-------------------------------------------------------------------------*/
