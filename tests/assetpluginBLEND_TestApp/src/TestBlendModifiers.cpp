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

#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBlendHelpers.h"
#include "TestBlendModifiers.h"

#include "assetpluginBLEND_CBlendInstanceFlags.h"
#include "assetpluginBLEND_CBlendSideName.h"
#include "assetpluginBLEND_CBlendMeshCutter.h"
#include "assetpluginBLEND_CBlendMeshEditor.h"
#include "assetpluginBLEND_CBlendInstanceOrientation.h"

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

/** ModifierData.type of the modifiers of the tests */
static const Int32 TypeSubsurf = 1;
static const Int32 TypeMirror = 5;
static const Int32 TypeArray = 12;
static const Int32 TypeDisplace = 14;
static const Int32 TypeBevel = 24;
static const Int32 TypeSolidify = 33;
static const Int32 TypeWeightedNormal = 54;

/** A file with scene objects, written and imported */
class CModFile
{
    public:

    CModFile( const CORE::CString& folder, UInt32 version = 402 )
        : m_folder( folder )
        , m_builder( MakeOptions( version ) )
        , m_objects()
    {
        MakeWorkFolder( folder );
    }

    CTestBlendBuilder& Builder( void ) { return m_builder; }

    UInt64 AddObject( const CORE::CString& name, Int32 type = 0, UInt64 data = 0, UInt64 parent = 0 )
    {
        m_objects.push_back( m_builder.AddObject( name, type, data, parent ) );
        return m_objects.back();
    }

    /** A modifier struct of the kind with its type and mode (3: viewport and render) set */
    CTestStruct Modifier( const char* structName, Int32 type, Int32 mode = 3 )
    {
        CTestStruct modifier( m_builder.File().GetSdna(), structName, m_builder.GetOptions().isLittleEndian );
        // the plain ModifierData has the fields itself, the other structs embed it
        const bool isPlain = 0 == strcmp( "ModifierData", structName );
        modifier.Int( isPlain ? "type" : "modifier.type", type ).Int( isPlain ? "mode" : "modifier.mode", mode );
        return modifier;
    }

    bool Import( CAssetScene& scene, CConversionReport& report, Int32 width = 0, Int32 height = 0 )
    {
        if ( width > 0 )
            m_builder.SetResolution( width, height );
        CORE::CDynamicBuffer bytes;
        FinishScene( m_builder, m_objects, bytes );
        return WriteAndImport( m_folder, bytes, scene, report );
    }

    private:

    static CTestBlendOptions MakeOptions( UInt32 version )
    {
        CTestBlendOptions options;
        options.version = version;
        return options;
    }

    private:

    CORE::CString m_folder;
    CTestBlendBuilder m_builder;
    TAddressVector m_objects;
};

/** The first submesh of the mesh of a node; NULL without one */
const CAssetSubMesh*
SubMeshOf( const CAssetScene& scene, Int32 node )
{
    if ( node < 0 || scene.nodes[ (size_t) node ].mesh < 0 )
        return GUCEF_NULL;
    const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ (size_t) node ].mesh ];
    return mesh.subMeshes.empty() ? GUCEF_NULL : &mesh.subMeshes[ 0 ];
}

UInt32
TrianglesOf( const CAssetScene& scene, Int32 node )
{
    const CAssetSubMesh* sub = SubMeshOf( scene, node );
    return GUCEF_NULL == sub ? 0 : sub->GetTriangleCount();
}

bool
BoundsOf( const CAssetScene& scene, Int32 node, Float32* minimum, Float32* maximum )
{
    const CAssetSubMesh* sub = SubMeshOf( scene, node );
    if ( GUCEF_NULL == sub || sub->positions.empty() )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        minimum[ c ] = maximum[ c ] = sub->positions[ c ];
    for ( size_t v=0; v+2<sub->positions.size(); v+=3 )
        for ( UInt32 c=0; c<3; ++c )
        {
            if ( sub->positions[ v + c ] < minimum[ c ] ) minimum[ c ] = sub->positions[ v + c ];
            if ( sub->positions[ v + c ] > maximum[ c ] ) maximum[ c ] = sub->positions[ v + c ];
        }
    return true;
}

bool
HasPosition( const CAssetScene& scene, Int32 node, Float32 x, Float32 y, Float32 z, Float32 tolerance = 1e-4f )
{
    const CAssetSubMesh* sub = SubMeshOf( scene, node );
    if ( GUCEF_NULL == sub )
        return false;
    for ( size_t v=0; v+2<sub->positions.size(); v+=3 )
        if ( Near( sub->positions[ v ], x, tolerance ) && Near( sub->positions[ v + 1 ], y, tolerance ) && Near( sub->positions[ v + 2 ], z, tolerance ) )
            return true;
    return false;
}

/** Whether the triangles from 'first' up to 'end' have their front side away from the centre */
bool
FaceOutward( const CAssetSubMesh& sub, UInt32 first, UInt32 end, Float32 cx, Float32 cy, Float32 cz )
{
    for ( UInt32 t=first; t<end; ++t )
    {
        const UInt32 i[ 3 ] = { sub.indices[ (size_t) t * 3 ], sub.indices[ (size_t) t * 3 + 1 ], sub.indices[ (size_t) t * 3 + 2 ] };
        Float32 p[ 3 ][ 3 ];
        for ( UInt32 k=0; k<3; ++k )
            for ( UInt32 c=0; c<3; ++c )
                p[ k ][ c ] = sub.positions[ (size_t) i[ k ] * 3 + c ];
        const Float32 a[ 3 ] = { p[ 1 ][ 0 ] - p[ 0 ][ 0 ], p[ 1 ][ 1 ] - p[ 0 ][ 1 ], p[ 1 ][ 2 ] - p[ 0 ][ 2 ] };
        const Float32 b[ 3 ] = { p[ 2 ][ 0 ] - p[ 0 ][ 0 ], p[ 2 ][ 1 ] - p[ 0 ][ 1 ], p[ 2 ][ 2 ] - p[ 0 ][ 2 ] };
        const Float32 n[ 3 ] = { a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ], a[ 2 ] * b[ 0 ] - a[ 0 ] * b[ 2 ], a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ] };
        const Float32 d[ 3 ] = { ( p[ 0 ][ 0 ] + p[ 1 ][ 0 ] + p[ 2 ][ 0 ] ) / 3.0f - cx, ( p[ 0 ][ 1 ] + p[ 1 ][ 1 ] + p[ 2 ][ 1 ] ) / 3.0f - cy, ( p[ 0 ][ 2 ] + p[ 1 ][ 2 ] + p[ 2 ][ 2 ] ) / 3.0f - cz };
        if ( n[ 0 ] * d[ 0 ] + n[ 1 ] * d[ 1 ] + n[ 2 ] * d[ 2 ] <= 0.0f )
            return false;
    }
    return true;
}

CTestMeshData
ShiftedCube( Float32 x )
{
    CTestMeshData cube = CTestMeshData::Cube();
    for ( size_t v=0; v+2<cube.positions.size(); v+=3 )
        cube.positions[ v ] += x;
    return cube;
}

CTestMeshData
Plane( void )
{
    CTestMeshData plane;
    plane.AddVertex( -1.0f, -1.0f, 0.0f );
    plane.AddVertex( 1.0f, -1.0f, 0.0f );
    plane.AddVertex( 1.0f, 1.0f, 0.0f );
    plane.AddVertex( -1.0f, 1.0f, 0.0f );
    plane.AddFace( 0, 1, 2, 3 );
    return plane;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestBlendMirrorAndArray( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mirror and array modifiers: the mirrored copy has its winding flipped, a modifier that is not for renders is left out, and the array steps by a constant and a relative offset" )
    try
    {
        CModFile file( "modmirrorarray" );
        const UInt64 mesh = file.Builder().AddMesh( "Shifted", ShiftedCube( 2.0f ) );
        const UInt64 pivot = file.AddObject( "Pivot" );

        const UInt64 mirrored = file.AddObject( "MirroredX", 1, mesh );
        CTestStruct mirror = file.Modifier( "MirrorModifierData", TypeMirror );
        mirror.Int( "flag", 1 << 3 );
        file.Builder().AddObjectModifier( mirrored, mirror );

        const UInt64 both = file.AddObject( "MirroredXY", 1, mesh );
        CTestStruct bothMirror = file.Modifier( "MirrorModifierData", TypeMirror );
        bothMirror.Int( "flag", ( 1 << 3 ) | ( 1 << 4 ) );
        file.Builder().AddObjectModifier( both, bothMirror );

        const UInt64 viewportOnly = file.AddObject( "ViewportOnly", 1, mesh );
        CTestStruct hiddenMirror = file.Modifier( "MirrorModifierData", TypeMirror, 1 );
        hiddenMirror.Int( "flag", 1 << 3 );
        file.Builder().AddObjectModifier( viewportOnly, hiddenMirror );

        const UInt64 about = file.AddObject( "AboutObject", 1, mesh );
        CTestStruct aboutMirror = file.Modifier( "MirrorModifierData", TypeMirror );
        aboutMirror.Int( "flag", 1 << 3 ).Pointer( "mirror_ob", pivot );
        file.Builder().AddObjectModifier( about, aboutMirror );

        const UInt64 plain = file.AddObject( "Plain", 1, mesh );
        (void) plain;

        const UInt64 relative = file.AddObject( "Relative", 1, file.Builder().AddMesh( "Cube", CTestMeshData::Cube() ) );
        CTestStruct relativeArray = file.Modifier( "ArrayModifierData", TypeArray );
        const Float32 relativeScale[ 3 ] = { 1.5f, 0.0f, 0.0f };
        relativeArray.Int( "fit_type", 0 ).Int( "offset_type", 2 ).Int( "count", 3 ).Floats( "scale", relativeScale, 3 );
        file.Builder().AddObjectModifier( relative, relativeArray );

        const UInt64 constant = file.AddObject( "Constant", 1, file.Builder().AddMesh( "Cube2", CTestMeshData::Cube() ) );
        CTestStruct constantArray = file.Modifier( "ArrayModifierData", TypeArray );
        const Float32 constantOffset[ 3 ] = { 2.0f, 0.0f, 0.0f };
        constantArray.Int( "fit_type", 0 ).Int( "offset_type", 1 ).Int( "count", 2 ).Floats( "offset", constantOffset, 3 );
        file.Builder().AddObjectModifier( constant, constantArray );

        const UInt64 fitted = file.AddObject( "Fitted", 1, file.Builder().AddMesh( "Cube3", CTestMeshData::Cube() ) );
        CTestStruct fitArray = file.Modifier( "ArrayModifierData", TypeArray );
        fitArray.Int( "fit_type", 1 ).Int( "offset_type", 1 ).Float( "length", 6.5 ).Floats( "offset", constantOffset, 3 );
        file.Builder().AddObjectModifier( fitted, fitArray );
        (void) hiddenMirror; (void) viewportOnly;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 mirroredNode = scene.FindNode( "MirroredX" );
        REQUIRE( mirroredNode >= 0 );
        Float32 minimum[ 3 ], maximum[ 3 ];
        REQUIRE( 24 == TrianglesOf( scene, mirroredNode ) && BoundsOf( scene, mirroredNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -2.5f ) && Near( maximum[ 0 ], 2.5f ) && Near( minimum[ 1 ], -0.5f ) && Near( maximum[ 1 ], 0.5f ) );
        const CAssetSubMesh* sub = SubMeshOf( scene, mirroredNode );
        ASSERT_TRUE( FaceOutward( *sub, 0, 12, 2.0f, 0.0f, 0.0f ) && FaceOutward( *sub, 12, 24, -2.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( 48 == TrianglesOf( scene, scene.FindNode( "MirroredXY" ) ) );
        ASSERT_TRUE( 12 == TrianglesOf( scene, scene.FindNode( "ViewportOnly" ) ) && 12 == TrianglesOf( scene, scene.FindNode( "Plain" ) ) );
        // a mirror object at the origin gives the plane of the object itself
        ASSERT_TRUE( 24 == TrianglesOf( scene, scene.FindNode( "AboutObject" ) ) && !ReportHasItem( report, REPORTITEM_SKIPPED, "about another object" ) );
        // the object without modifiers keeps the mesh that is shared with the others
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Plain" ) ].mesh != scene.nodes[ (size_t) mirroredNode ].mesh );

        // 3 copies, 1.5 times the size of the cube apart: from -0.5 to 0.5 + 3
        const Int32 relativeNode = scene.FindNode( "Relative" );
        REQUIRE( 36 == TrianglesOf( scene, relativeNode ) && BoundsOf( scene, relativeNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -0.5f ) && Near( maximum[ 0 ], 3.5f ) );
        REQUIRE( 24 == TrianglesOf( scene, scene.FindNode( "Constant" ) ) && BoundsOf( scene, scene.FindNode( "Constant" ), minimum, maximum ) );
        ASSERT_TRUE( Near( maximum[ 0 ], 2.5f ) );
        // 6.5 long in steps of 2: 3 copies
        REQUIRE( 36 == TrianglesOf( scene, scene.FindNode( "Fitted" ) ) && BoundsOf( scene, scene.FindNode( "Fitted" ), minimum, maximum ) );
        ASSERT_TRUE( Near( maximum[ 0 ], 4.5f ) );
        (void) mirrored; (void) both; (void) about; (void) relative; (void) constant; (void) fitted;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendSolidify( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Solidify modifier: a second surface behind the first at the thickness with its winding reversed, a rim along the open edges, and the direction of the offset" )
    try
    {
        CModFile file( "modsolidify" );
        const UInt64 mesh = file.Builder().AddMesh( "Plane", Plane() );
        const UInt64 inward = file.AddObject( "Inward", 1, mesh );
        CTestStruct inwardModifier = file.Modifier( "SolidifyModifierData", TypeSolidify );
        inwardModifier.Float( "offset", 0.2 ).Float( "offset_fac", -1.0 ).Int( "flag", 1 );
        file.Builder().AddObjectModifier( inward, inwardModifier );

        const UInt64 centred = file.AddObject( "Centred", 1, mesh );
        CTestStruct centredModifier = file.Modifier( "SolidifyModifierData", TypeSolidify );
        centredModifier.Float( "offset", 0.2 ).Float( "offset_fac", 0.0 ).Int( "flag", 1 );
        file.Builder().AddObjectModifier( centred, centredModifier );

        const UInt64 noRim = file.AddObject( "NoRim", 1, mesh );
        CTestStruct noRimModifier = file.Modifier( "SolidifyModifierData", TypeSolidify );
        noRimModifier.Float( "offset", 0.2 ).Float( "offset_fac", -1.0 ).Int( "flag", 0 );
        file.Builder().AddObjectModifier( noRim, noRimModifier );

        const UInt64 closed = file.AddObject( "Closed", 1, file.Builder().AddMesh( "Cube", CTestMeshData::Cube() ) );
        CTestStruct closedModifier = file.Modifier( "SolidifyModifierData", TypeSolidify );
        closedModifier.Float( "offset", 0.1 ).Float( "offset_fac", -1.0 ).Int( "flag", 1 );
        file.Builder().AddObjectModifier( closed, closedModifier );
        (void) inward; (void) centred; (void) noRim; (void) closed;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        Float32 minimum[ 3 ], maximum[ 3 ];
        const Int32 inwardNode = scene.FindNode( "Inward" );
        // 2 triangles of the surface, 2 of the shell, 4 quads of the rim
        REQUIRE( 12 == TrianglesOf( scene, inwardNode ) && BoundsOf( scene, inwardNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 2 ], -0.2f ) && Near( maximum[ 2 ], 0.0f ) && Near( minimum[ 0 ], -1.0f ) && Near( maximum[ 0 ], 1.0f ) );
        const CAssetSubMesh* sub = SubMeshOf( scene, inwardNode );
        // the surface faces up, the shell down
        ASSERT_TRUE( FaceOutward( *sub, 0, 2, 0.0f, 0.0f, -1.0f ) && FaceOutward( *sub, 2, 4, 0.0f, 0.0f, 1.0f ) );
        REQUIRE( 12 == TrianglesOf( scene, scene.FindNode( "Centred" ) ) && BoundsOf( scene, scene.FindNode( "Centred" ), minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 2 ], -0.1f ) && Near( maximum[ 2 ], 0.1f ) );
        ASSERT_TRUE( 4 == TrianglesOf( scene, scene.FindNode( "NoRim" ) ) );
        // a closed mesh has no open edges and so no rim
        ASSERT_TRUE( 24 == TrianglesOf( scene, scene.FindNode( "Closed" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendSubdivision( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Subdivision surface modifier: Catmull-Clark by the render levels on the quads of the file, with smooth normals for a smooth mesh and flat ones for a flat mesh" )
    try
    {
        CModFile file( "modsubdivision" );
        const UInt64 flatMesh = file.Builder().AddMesh( "FlatCube", CTestMeshData::Cube() );
        CTestMeshData smoothCube = CTestMeshData::Cube();
        smoothCube.smooth.assign( 6, 1 );
        const UInt64 smoothMesh = file.Builder().AddMesh( "SmoothCube", smoothCube );

        const UInt64 flat = file.AddObject( "Flat", 1, flatMesh );
        CTestStruct once = file.Modifier( "SubsurfModifierData", TypeSubsurf );
        once.Int( "subdivType", 0 ).Int( "levels", 1 ).Int( "renderLevels", 1 );
        file.Builder().AddObjectModifier( flat, once );

        const UInt64 smooth = file.AddObject( "Smooth", 1, smoothMesh );
        CTestStruct twice = file.Modifier( "SubsurfModifierData", TypeSubsurf );
        twice.Int( "subdivType", 0 ).Int( "levels", 1 ).Int( "renderLevels", 2 );
        file.Builder().AddObjectModifier( smooth, twice );

        const UInt64 simple = file.AddObject( "Simple", 1, flatMesh );
        CTestStruct simpleModifier = file.Modifier( "SubsurfModifierData", TypeSubsurf );
        simpleModifier.Int( "subdivType", 1 ).Int( "renderLevels", 1 );
        file.Builder().AddObjectModifier( simple, simpleModifier );
        (void) flat; (void) smooth; (void) simple;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // 6 quads become 24 quads of two triangles
        const Int32 flatNode = scene.FindNode( "Flat" );
        REQUIRE( 48 == TrianglesOf( scene, flatNode ) );
        // a corner of the cube moves to 5/9 of its distance, the middle of a face stays on the face
        ASSERT_TRUE( HasPosition( scene, flatNode, 5.0f / 18.0f, 5.0f / 18.0f, -5.0f / 18.0f ) && HasPosition( scene, flatNode, 0.5f, 0.0f, 0.0f ) );
        const CAssetSubMesh* flatSub = SubMeshOf( scene, flatNode );
        Float32 length = sqrtf( flatSub->normals[ 0 ] * flatSub->normals[ 0 ] + flatSub->normals[ 1 ] * flatSub->normals[ 1 ] + flatSub->normals[ 2 ] * flatSub->normals[ 2 ] );
        ASSERT_TRUE( Near( length, 1.0f, 1e-4f ) );
        // flat: the vertex count is that of separate quads, 4 per quad
        ASSERT_TRUE( 96 == flatSub->GetVertexCount() );

        const Int32 smoothNode = scene.FindNode( "Smooth" );
        REQUIRE( 192 == TrianglesOf( scene, smoothNode ) );
        const CAssetSubMesh* smoothSub = SubMeshOf( scene, smoothNode );
        // smooth: the vertices are shared, a closed quad mesh with 96 faces has 98 vertices
        ASSERT_TRUE( 98 == smoothSub->GetVertexCount() );
        bool isOutward = true;
        for ( size_t v=0; v<smoothSub->GetVertexCount(); ++v )
        {
            const Float32 dot = smoothSub->normals[ v * 3 ] * smoothSub->positions[ v * 3 ] + smoothSub->normals[ v * 3 + 1 ] * smoothSub->positions[ v * 3 + 1 ] + smoothSub->normals[ v * 3 + 2 ] * smoothSub->positions[ v * 3 + 2 ];
            isOutward = isOutward && dot > 0.0f;
        }
        ASSERT_TRUE( isOutward );

        ASSERT_TRUE( 12 == TrianglesOf( scene, scene.FindNode( "Simple" ) ) && ReportHasItem( report, REPORTITEM_SKIPPED, "simple type" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendOtherModifiers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Displace and weighted normal modifiers, and the modifiers that are not evaluated: the base mesh is exported and they are reported" )
    try
    {
        CModFile file( "modother" );
        const UInt64 mesh = file.Builder().AddMesh( "Cube", CTestMeshData::Cube() );
        CTestMeshData smoothCube = CTestMeshData::Cube();
        smoothCube.smooth.assign( 6, 1 );
        const UInt64 smoothMesh = file.Builder().AddMesh( "SmoothCube", smoothCube );

        const UInt64 displaced = file.AddObject( "Displaced", 1, mesh );
        CTestStruct displace = file.Modifier( "DisplaceModifierData", TypeDisplace );
        displace.Float( "strength", 0.5 ).Float( "midlevel", 0.5 ).Int( "direction", 3 );
        file.Builder().AddObjectModifier( displaced, displace );

        const UInt64 textured = file.AddObject( "Textured", 1, mesh );
        CTestStruct texturedDisplace = file.Modifier( "DisplaceModifierData", TypeDisplace );
        CTestStruct cloudsTexture = file.Builder().IdStruct( "Tex", "TE", "Clouds" );
        cloudsTexture.Int( "type", 1 );
        texturedDisplace.Float( "strength", 0.5 ).Float( "midlevel", 0.5 ).Int( "direction", 3 ).Pointer( "texture", file.Builder().File().AddStruct( "TE", cloudsTexture ) );
        file.Builder().AddObjectModifier( textured, texturedDisplace );

        const UInt64 weighted = file.AddObject( "Weighted", 1, smoothMesh );
        CTestStruct weightedNormal = file.Modifier( "WeightedNormalModifierData", TypeWeightedNormal );
        weightedNormal.Int( "mode", 0 ).Int( "weight", 50 );
        file.Builder().AddObjectModifier( weighted, weightedNormal );

        const UInt64 beveled = file.AddObject( "Beveled", 1, mesh );
        CTestStruct bevel = file.Modifier( "ModifierData", TypeBevel );
        bevel.Text( "name", "Bevel" );
        file.Builder().AddObjectModifier( beveled, bevel );

        const UInt64 stacked = file.AddObject( "Stacked", 1, mesh );
        CTestStruct stackedMirror = file.Modifier( "MirrorModifierData", TypeMirror );
        stackedMirror.Int( "flag", 1 << 3 );
        file.Builder().AddObjectModifier( stacked, stackedMirror );
        CTestStruct stackedDisplace = file.Modifier( "DisplaceModifierData", TypeDisplace );
        stackedDisplace.Float( "strength", 1.0 ).Float( "midlevel", 0.0 ).Int( "direction", 2 );
        file.Builder().AddObjectModifier( stacked, stackedDisplace );
        (void) weighted; (void) beveled;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // the cube moves by 0.25 along the normals of its corners, (1,1,1) / sqrt( 3 )
        const Float32 corner = 0.5f + 0.25f / sqrtf( 3.0f );
        const Int32 displacedNode = scene.FindNode( "Displaced" );
        REQUIRE( 12 == TrianglesOf( scene, displacedNode ) );
        ASSERT_TRUE( HasPosition( scene, displacedNode, corner, corner, corner ) && HasPosition( scene, displacedNode, -corner, corner, -corner ) );
        ASSERT_TRUE( 12 == TrianglesOf( scene, scene.FindNode( "Textured" ) ) && HasPosition( scene, scene.FindNode( "Textured" ), 0.5f, 0.5f, 0.5f ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "clouds texture" ) );

        const CAssetSubMesh* weightedSub = SubMeshOf( scene, scene.FindNode( "Weighted" ) );
        REQUIRE( GUCEF_NULL != weightedSub && 12 == weightedSub->GetTriangleCount() );
        bool isUnit = true;
        for ( size_t v=0; v<weightedSub->GetVertexCount(); ++v )
        {
            const Float32 length = sqrtf( weightedSub->normals[ v * 3 ] * weightedSub->normals[ v * 3 ] + weightedSub->normals[ v * 3 + 1 ] * weightedSub->normals[ v * 3 + 1 ] + weightedSub->normals[ v * 3 + 2 ] * weightedSub->normals[ v * 3 + 2 ] );
            isUnit = isUnit && Near( length, 1.0f, 1e-4f );
        }
        ASSERT_TRUE( isUnit );

        // a modifier that is not evaluated: the base mesh and a report with its name
        ASSERT_TRUE( 12 == TrianglesOf( scene, scene.FindNode( "Beveled" ) ) && ReportHasItem( report, REPORTITEM_SKIPPED, "Bevel" ) );

        // the order of the stack: mirrored, then moved up by 1 along Z
        const Int32 stackedNode = scene.FindNode( "Stacked" );
        Float32 minimum[ 3 ], maximum[ 3 ];
        REQUIRE( 24 == TrianglesOf( scene, stackedNode ) && BoundsOf( scene, stackedNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 2 ], 0.5f ) && Near( maximum[ 2 ], 1.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** A 2x2 24 bit BMP: the bottom row (first in the file) holds black and white, the top row white and black */
GUCEF::vector< UInt8 >
CheckerBmp( void )
{
    const UInt8 header[ 54 ] = { 'B', 'M', 70, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 1, 0, 24, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    const UInt8 rows[ 16 ] = { 0, 0, 0, 255, 255, 255, 0, 0,   255, 255, 255, 0, 0, 0, 0, 0 };
    GUCEF::vector< UInt8 > bytes( header, header + 54 );
    bytes.insert( bytes.end(), rows, rows + 16 );
    return bytes;
}

CTestMeshData
SmallPlane( void )
{
    CTestMeshData plane;
    plane.AddVertex( -0.5f, -0.5f, 0.0f );
    plane.AddVertex( 0.5f, -0.5f, 0.0f );
    plane.AddVertex( 0.5f, 0.5f, 0.0f );
    plane.AddVertex( -0.5f, 0.5f, 0.0f );
    plane.AddFace( 0, 1, 2, 3 );
    return plane;
}

CAssetSubMesh
Triangle( void )
{
    CAssetSubMesh sub;
    const Float32 positions[ 9 ] = { 0, 0, 0,  2, 0, 0,  0, 2, 0 };
    sub.positions.assign( positions, positions + 9 );
    const Float32 normals[ 9 ] = { 0, 0, 1,  0, 0, 1,  0, 0, 1 };
    sub.normals.assign( normals, normals + 9 );
    const UInt32 indices[ 3 ] = { 0, 1, 2 };
    sub.indices.assign( indices, indices + 3 );
    sub.influencesPerVertex = 2;
    const UInt32 joints[ 6 ] = { 0, 0,  1, 0,  0, 0 };
    const Float32 weights[ 6 ] = { 1.0f, 0.0f,  1.0f, 0.0f,  1.0f, 0.0f };
    sub.joints.assign( joints, joints + 6 );
    sub.weights.assign( weights, weights + 6 );
    CAssetMorphTarget target;
    target.name = "Lift";
    const Float32 deltas[ 9 ] = { 0, 0, 0,  1, 0, 2,  0, 0, 0 };
    target.positionDeltas.assign( deltas, deltas + 9 );
    sub.morphTargets.push_back( target );
    return sub;
}

}

static void
TestBlendModifierEditing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Modifier editing: the names of the other side, a mirrored copy that carries joints, weights and morph deltas, and the cut at a plane that interpolates them" )
    try
    {
        ASSERT_TRUE( "arm.R" == CBlendSideName::Flipped( "arm.L" ) && "L_hand" != CBlendSideName::Flipped( "L_hand" ) && "R_hand" == CBlendSideName::Flipped( "L_hand" ) );
        ASSERT_TRUE( "RightArm" == CBlendSideName::Flipped( "LeftArm" ) && "leg_left.001" == CBlendSideName::Flipped( "leg_right.001" ) && "spine" == CBlendSideName::Flipped( "spine" ) );
        CORE::CString flipped;
        ASSERT_FALSE( CBlendSideName::Flip( "Rail", flipped ) || CBlendSideName::Flip( "hand", flipped ) );
        ASSERT_TRUE( CBlendSideName::Flip( "bone-R", flipped ) && "bone-L" == flipped );

        // a copy through a mirror in x: positions and deltas follow, the winding turns, the joints are renamed
        CAssetSubMesh sub = Triangle();
        const CAssetSubMesh original = sub;
        CBlendMeshEditor::TUInt32Vector faces( 1, 0 );
        const CBlendMeshEditor::TUInt32Vector originalFaces = faces;
        MATH::TFloat32Matrix4D mirror;
        mirror( 0, 0 ) = -1.0f;
        mirror( 0, 3 ) = 4.0f;
        CBlendMeshEditor::TUInt32Vector jointMap;
        jointMap.push_back( 1 );
        jointMap.push_back( 0 );
        CBlendMeshEditor::AppendTransformedCopy( sub, faces, original, originalFaces, mirror, false, false, &jointMap );
        REQUIRE( 6 == sub.GetVertexCount() && 2 == sub.GetTriangleCount() && 2 == faces.size() && faces[ 1 ] != faces[ 0 ] );
        ASSERT_TRUE( Near( sub.positions[ 3 * 4 ], 2.0f ) && Near( sub.positions[ 3 * 4 + 1 ], 0.0f ) );     // the corner at x = 2 goes to 4 - 2
        ASSERT_TRUE( sub.indices[ 3 ] == 3 && sub.indices[ 4 ] == 5 && sub.indices[ 5 ] == 4 );                // the winding turned
        ASSERT_TRUE( 12 == sub.joints.size() && 1 == sub.joints[ 6 ] && 0 == sub.joints[ 8 ] );                // joint 0 became 1, joint 1 became 0
        ASSERT_TRUE( 12 == sub.weights.size() && Near( sub.weights[ 6 ], 1.0f ) );
        REQUIRE( 1 == sub.morphTargets.size() && 18 == sub.morphTargets[ 0 ].positionDeltas.size() );
        ASSERT_TRUE( Near( sub.morphTargets[ 0 ].positionDeltas[ 12 ], -1.0f ) && Near( sub.morphTargets[ 0 ].positionDeltas[ 14 ], 2.0f ) );
        ASSERT_TRUE( 6 == sub.normals.size() / 3 && Near( sub.normals[ 3 * 3 + 2 ], -1.0f ) == false && Near( sub.normals[ 3 * 3 + 2 ], 1.0f ) );

        // the cut at x = 1: one triangle is left, its new corners are halfway the edges with the weights and deltas halfway
        CAssetSubMesh cut = Triangle();
        CBlendMeshEditor::TUInt32Vector cutFaces( 1, 7 );
        CBlendMeshEditor::TUInt32Vector origins;
        origins.push_back( 0 ); origins.push_back( 1 ); origins.push_back( 2 );
        const Float32 normal[ 3 ] = { 1.0f, 0.0f, 0.0f };
        ASSERT_TRUE( 1 == CBlendMeshCutter::KeepPositiveSide( cut, cutFaces, &origins, normal, -1.0f, 0.001f ) );
        REQUIRE( 3 == cut.GetVertexCount() && 1 == cut.GetTriangleCount() && 1 == cutFaces.size() && 7 == cutFaces[ 0 ] && 3 == origins.size() );
        bool hasWeight = false, hasDelta = false, hasOnPlane = false;
        for ( UInt32 v=0; v<3; ++v )
        {
            if ( Near( cut.positions[ v * 3 ], 1.0f ) && Near( cut.positions[ v * 3 + 1 ], 0.0f ) )
            {
                hasOnPlane = true;
                hasWeight = Near( cut.weights[ v * 2 ], 0.5f ) && Near( cut.weights[ v * 2 + 1 ], 0.5f ) && cut.joints[ v * 2 ] != cut.joints[ v * 2 + 1 ];
                hasDelta = Near( cut.morphTargets[ 0 ].positionDeltas[ v * 3 + 2 ], 1.0f );
            }
        }
        ASSERT_TRUE( hasOnPlane && hasWeight && hasDelta );
        // everything on the negative side is gone
        CAssetSubMesh gone = Triangle();
        CBlendMeshEditor::TUInt32Vector goneFaces( 1, 0 );
        const Float32 farNormal[ 3 ] = { -1.0f, 0.0f, 0.0f };
        CBlendMeshCutter::KeepPositiveSide( gone, goneFaces, GUCEF_NULL, farNormal, -3.0f, 0.001f );
        ASSERT_TRUE( 0 == gone.GetTriangleCount() && 0 == gone.GetVertexCount() && goneFaces.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendModifierObjects( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mirror about an object, bisect, and array by an offset object: the matrices of the objects of the file decide where the copies go" )
    try
    {
        CModFile file( "modobjects" );
        const Float32 noRotation[ 3 ] = { 0, 0, 0 };
        const Float32 unitScale[ 3 ] = { 1, 1, 1 };

        // a pivot at x = 1: the cube at x = 2 gets a copy at x = 0
        const UInt64 pivot = file.AddObject( "Pivot" );
        const Float32 pivotLocation[ 3 ] = { 1, 0, 0 };
        file.Builder().PlaceObject( pivot, pivotLocation, noRotation, 1, unitScale );
        const UInt64 shifted = file.Builder().AddMesh( "Shifted", ShiftedCube( 2.0f ) );
        const UInt64 about = file.AddObject( "AboutPivot", 1, shifted );
        CTestStruct aboutMirror = file.Modifier( "MirrorModifierData", TypeMirror );
        aboutMirror.Int( "flag", 1 << 3 ).Pointer( "mirror_ob", pivot );
        file.Builder().AddObjectModifier( about, aboutMirror );

        // a pivot turned a quarter around z: its y axis is the x axis of the world
        const UInt64 turned = file.AddObject( "Turned" );
        const Float32 quarter[ 3 ] = { 0, 0, 1.5707964f };
        file.Builder().PlaceObject( turned, noRotation, quarter, 1, unitScale );
        const UInt64 aboutTurned = file.AddObject( "AboutTurned", 1, shifted );
        CTestStruct turnedMirror = file.Modifier( "MirrorModifierData", TypeMirror );
        turnedMirror.Int( "flag", 1 << 4 ).Pointer( "mirror_ob", turned );
        file.Builder().AddObjectModifier( aboutTurned, turnedMirror );

        // the bisect keeps the half at the positive side and mirrors it: a whole cube again, with corners on the plane
        const UInt64 cube = file.Builder().AddMesh( "Cube", CTestMeshData::Cube() );
        const UInt64 bisected = file.AddObject( "Bisected", 1, cube );
        CTestStruct bisect = file.Modifier( "MirrorModifierData", TypeMirror );
        bisect.Int( "flag", ( 1 << 3 ) | ( 1 << 8 ) );
        file.Builder().AddObjectModifier( bisected, bisect );
        const UInt64 bisectedFlipped = file.AddObject( "BisectedFlipped", 1, cube );
        CTestStruct flipped = file.Modifier( "MirrorModifierData", TypeMirror );
        flipped.Int( "flag", ( 1 << 3 ) | ( 1 << 8 ) | ( 1 << 11 ) );
        file.Builder().AddObjectModifier( bisectedFlipped, flipped );
        const UInt64 shiftedBisect = file.AddObject( "BisectedOffCentre", 1, shifted );
        CTestStruct offCentre = file.Modifier( "MirrorModifierData", TypeMirror );
        offCentre.Int( "flag", ( 1 << 3 ) | ( 1 << 8 ) );
        file.Builder().AddObjectModifier( shiftedBisect, offCentre );

        // an offset object at x = 3: three copies, 3 apart
        const UInt64 offsetObject = file.AddObject( "Offset" );
        const Float32 offsetLocation[ 3 ] = { 3, 0, 0 };
        file.Builder().PlaceObject( offsetObject, offsetLocation, noRotation, 1, unitScale );
        const UInt64 arrayed = file.AddObject( "Arrayed", 1, cube );
        CTestStruct array = file.Modifier( "ArrayModifierData", TypeArray );
        array.Int( "fit_type", 0 ).Int( "offset_type", 4 ).Int( "count", 3 ).Pointer( "offset_ob", offsetObject );
        file.Builder().AddObjectModifier( arrayed, array );
        (void) about; (void) aboutTurned; (void) bisected; (void) bisectedFlipped; (void) shiftedBisect; (void) arrayed;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        Float32 minimum[ 3 ], maximum[ 3 ];

        const Int32 aboutNode = scene.FindNode( "AboutPivot" );
        REQUIRE( 24 == TrianglesOf( scene, aboutNode ) && BoundsOf( scene, aboutNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -0.5f ) && Near( maximum[ 0 ], 2.5f ) && HasPosition( scene, aboutNode, 0.5f, 0.5f, 0.5f ) );
        const CAssetSubMesh* aboutSub = SubMeshOf( scene, aboutNode );
        ASSERT_TRUE( FaceOutward( *aboutSub, 12, 24, 0.0f, 0.0f, 0.0f ) );

        const Int32 turnedNode = scene.FindNode( "AboutTurned" );
        REQUIRE( 24 == TrianglesOf( scene, turnedNode ) && BoundsOf( scene, turnedNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -2.5f, 1e-3f ) && Near( maximum[ 0 ], 2.5f, 1e-3f ) && Near( minimum[ 1 ], -0.5f, 1e-3f ) && Near( maximum[ 1 ], 0.5f, 1e-3f ) );

        // the cube without its negative half has 4 faces cut in two and the face at x = 0.5: mirrored it spans the cube again
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            const Int32 node = scene.FindNode( 0 == variant ? "Bisected" : "BisectedFlipped" );
            REQUIRE( TrianglesOf( scene, node ) > 12 && BoundsOf( scene, node, minimum, maximum ) );
            ASSERT_TRUE( Near( minimum[ 0 ], -0.5f ) && Near( maximum[ 0 ], 0.5f ) && HasPosition( scene, node, 0.0f, 0.5f, 0.5f ) && HasPosition( scene, node, 0.0f, -0.5f, -0.5f ) );
        }
        // the cube at x = 2 is wholly on the kept side: it stays and gets its mirror image at x = -2
        const Int32 offCentreNode = scene.FindNode( "BisectedOffCentre" );
        REQUIRE( 24 == TrianglesOf( scene, offCentreNode ) && BoundsOf( scene, offCentreNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -2.5f ) && Near( maximum[ 0 ], 2.5f ) );

        const Int32 arrayNode = scene.FindNode( "Arrayed" );
        REQUIRE( 36 == TrianglesOf( scene, arrayNode ) && BoundsOf( scene, arrayNode, minimum, maximum ) );
        ASSERT_TRUE( Near( minimum[ 0 ], -0.5f ) && Near( maximum[ 0 ], 6.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendDisplaceAndSolidifyDetails( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Displace by an image texture and a vertex group, and solidify with a vertex group and an even thickness" )
    try
    {
        CModFile file( "moddetails" );

        // an image of 2x2 pixels (black, white, white, black from the bottom left), mapped over the local x and y of the object
        const GUCEF::vector< UInt8 > bmp = CheckerBmp();
        const UInt64 image = file.Builder().AddImage( "Checker", "//checker.bmp", &bmp, 0, "Non-Color" );
        CTestStruct texture = file.Builder().IdStruct( "Tex", "TE", "CheckerTexture" );
        texture.Int( "type", 8 ).Int( "imaflag", 0 ).Int( "extend", 3 ).Pointer( "ima", image );
        const UInt64 textureBlock = file.Builder().File().AddStruct( "TE", texture );
        const UInt64 textured = file.AddObject( "Textured", 1, file.Builder().AddMesh( "SmallPlane", SmallPlane() ) );
        CTestStruct displace = file.Modifier( "DisplaceModifierData", TypeDisplace );
        displace.Float( "strength", 2.0 ).Float( "midlevel", 0.5 ).Int( "direction", 2 ).Int( "texmapping", 0 ).Pointer( "texture", textureBlock );
        file.Builder().AddObjectModifier( textured, displace );

        // the weights of a vertex group scale the displacement
        CTestMeshData grouped = SmallPlane();
        grouped.hasVertexGroups = true;
        grouped.groupNames.push_back( "Lift" );
        const Float32 weights[ 4 ] = { 1.0f, 0.5f, 0.0f, 1.0f };
        for ( UInt32 v=0; v<4; ++v )
            grouped.vertexWeights.push_back( GUCEF::vector< Float32 >( 1, weights[ v ] ) );
        const UInt64 groupedMesh = file.Builder().AddMesh( "Grouped", grouped );
        const UInt64 lifted = file.AddObject( "Lifted", 1, groupedMesh );
        CTestStruct lift = file.Modifier( "DisplaceModifierData", TypeDisplace );
        lift.Float( "strength", 2.0 ).Float( "midlevel", 0.0 ).Int( "direction", 2 ).Text( "defgrp_name", "Lift" );
        file.Builder().AddObjectModifier( lifted, lift );

        // solidify: the thickness factor of the group, and the even thickness of a cube
        const UInt64 thick = file.AddObject( "Thick", 1, groupedMesh );
        CTestStruct solid = file.Modifier( "SolidifyModifierData", 33 );
        solid.Float( "offset", 1.0 ).Float( "offset_fac", -1.0 ).Text( "defgrp_name", "Lift" );
        file.Builder().AddObjectModifier( thick, solid );
        const UInt64 even = file.AddObject( "Even", 1, file.Builder().AddMesh( "EvenCube", CTestMeshData::Cube() ) );
        CTestStruct evenSolid = file.Modifier( "SolidifyModifierData", 33 );
        evenSolid.Float( "offset", 0.2 ).Float( "offset_fac", 1.0 ).Int( "flag", 1 << 2 );
        file.Builder().AddObjectModifier( even, evenSolid );
        (void) lifted; (void) thick; (void) even;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 texturedNode = scene.FindNode( "Textured" );
        REQUIRE( 2 == TrianglesOf( scene, texturedNode ) );
        ASSERT_TRUE( HasPosition( scene, texturedNode, -0.5f, -0.5f, -1.0f ) && HasPosition( scene, texturedNode, 0.5f, -0.5f, 1.0f ) );
        ASSERT_TRUE( HasPosition( scene, texturedNode, 0.5f, 0.5f, -1.0f ) && HasPosition( scene, texturedNode, -0.5f, 0.5f, 1.0f ) );

        const Int32 liftedNode = scene.FindNode( "Lifted" );
        REQUIRE( 2 == TrianglesOf( scene, liftedNode ) );
        ASSERT_TRUE( HasPosition( scene, liftedNode, -0.5f, -0.5f, 2.0f ) && HasPosition( scene, liftedNode, 0.5f, -0.5f, 1.0f ) );
        ASSERT_TRUE( HasPosition( scene, liftedNode, 0.5f, 0.5f, 0.0f ) && HasPosition( scene, liftedNode, -0.5f, 0.5f, 2.0f ) );

        // the shell behind the surface: the thickness 1 times the weights of the vertices
        const Int32 thickNode = scene.FindNode( "Thick" );
        REQUIRE( 4 == TrianglesOf( scene, thickNode ) );
        ASSERT_TRUE( HasPosition( scene, thickNode, -0.5f, -0.5f, -1.0f ) && HasPosition( scene, thickNode, 0.5f, -0.5f, -0.5f ) && HasPosition( scene, thickNode, 0.5f, 0.5f, 0.0f ) );

        // every face around a corner is offset by 0.2: the corner moves 0.2 along each axis
        const Int32 evenNode = scene.FindNode( "Even" );
        ASSERT_TRUE( HasPosition( scene, evenNode, 0.7f, 0.7f, 0.7f, 1e-3f ) && HasPosition( scene, evenNode, -0.7f, 0.7f, -0.7f, 1e-3f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendLightsAndCameras( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Lights and cameras: the types with their units and angles, the field of view from the lens and the sensor fit, and the child node that turns Blender's -Z forward to the forward axis of the model" )
    try
    {
        CModFile file( "lightscameras" );
        CTestBlendBuilder& builder = file.Builder();

        CTestStruct point = builder.IdStruct( "Lamp", "LA", "PointData" );
        point.Int( "type", 0 ).Float( "r", 1.0 ).Float( "g", 0.5 ).Float( "b", 0.25 ).Float( "energy", 1000.0 ).Float( "radius", 0.1 );
        file.AddObject( "PointLight", 10, builder.File().AddStruct( "LA", point ) );
        CTestStruct sun = builder.IdStruct( "Lamp", "LA", "SunData" );
        sun.Int( "type", 1 ).Float( "r", 1.0 ).Float( "g", 1.0 ).Float( "b", 1.0 ).Float( "energy", 3.0 );
        file.AddObject( "SunLight", 10, builder.File().AddStruct( "LA", sun ) );
        CTestStruct spot = builder.IdStruct( "Lamp", "LA", "SpotData" );
        spot.Int( "type", 2 ).Float( "energy", 100.0 ).Float( "spotsize", 1.0 ).Float( "spotblend", 0.5 );
        file.AddObject( "SpotLight", 10, builder.File().AddStruct( "LA", spot ) );
        CTestStruct area = builder.IdStruct( "Lamp", "LA", "AreaData" );
        area.Int( "type", 4 ).Float( "energy", 50.0 ).Int( "area_shape", 1 ).Float( "area_size", 2.0 ).Float( "area_sizey", 3.0 );
        file.AddObject( "AreaLight", 10, builder.File().AddStruct( "LA", area ) );

        CTestStruct lens = builder.IdStruct( "Camera", "CA", "LensData" );
        lens.Int( "type", 0 ).Float( "lens", 50.0 ).Float( "sensor_x", 36.0 ).Float( "sensor_y", 24.0 ).Float( "clipsta", 0.25 ).Float( "clipend", 200.0 ).Int( "sensor_fit", 0 );
        file.AddObject( "LensCamera", 11, builder.File().AddStruct( "CA", lens ) );
        CTestStruct vertical = builder.IdStruct( "Camera", "CA", "VerticalData" );
        vertical.Int( "type", 0 ).Float( "lens", 50.0 ).Float( "sensor_x", 36.0 ).Float( "sensor_y", 24.0 ).Int( "sensor_fit", 2 ).Float( "shiftx", 0.1 );
        file.AddObject( "VerticalCamera", 11, builder.File().AddStruct( "CA", vertical ) );
        CTestStruct ortho = builder.IdStruct( "Camera", "CA", "OrthoData" );
        ortho.Int( "type", 1 ).Float( "ortho_scale", 10.0 ).Float( "clipsta", 0.5 ).Float( "clipend", 50.0 );
        file.AddObject( "OrthoCamera", 11, builder.File().AddStruct( "CA", ortho ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report, 1920, 1080 ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 4 == scene.lights.size() && 3 == scene.cameras.size() );

        // the light is on a child node that turns -90 degrees about X: it shines along the forward axis of the model
        const Int32 pointNode = scene.FindNode( "PointLight_light" );
        REQUIRE( pointNode >= 0 && scene.nodes[ (size_t) pointNode ].parent == scene.FindNode( "PointLight" ) && scene.nodes[ (size_t) pointNode ].light >= 0 );
        const CAssetLight& pointLight = scene.lights[ (size_t) scene.nodes[ (size_t) pointNode ].light ];
        ASSERT_TRUE( ASSETCONVERTER::LIGHTTYPE_POINT == pointLight.type && Near( pointLight.colour[ 1 ], 0.5f ) && Near( pointLight.intensity, 1000.0f * 683.0f / ( 4.0f * 3.14159265f ), 1.0f ) && Near( pointLight.sourceRadius, 0.1f ) );
        const MATH::TFloat32Quaternion& rotation = scene.nodes[ (size_t) pointNode ].transform.rotation;
        ASSERT_TRUE( Near( rotation.x, -0.70710678f, 1e-4f ) && Near( rotation.w, 0.70710678f, 1e-4f ) && Near( rotation.y, 0.0f ) && Near( rotation.z, 0.0f ) );

        const CAssetLight& sunLight = scene.lights[ (size_t) scene.nodes[ (size_t) scene.FindNode( "SunLight_light" ) ].light ];
        ASSERT_TRUE( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == sunLight.type && Near( sunLight.intensity, 3.0f ) );
        const CAssetLight& spotLight = scene.lights[ (size_t) scene.nodes[ (size_t) scene.FindNode( "SpotLight_light" ) ].light ];
        ASSERT_TRUE( ASSETCONVERTER::LIGHTTYPE_SPOT == spotLight.type && Near( spotLight.outerConeAngle, 0.5f ) && Near( spotLight.innerConeAngle, 0.25f ) );
        const CAssetLight& areaLight = scene.lights[ (size_t) scene.nodes[ (size_t) scene.FindNode( "AreaLight_light" ) ].light ];
        ASSERT_TRUE( ASSETCONVERTER::LIGHTTYPE_RECT == areaLight.type && Near( areaLight.sourceWidth, 2.0f ) && Near( areaLight.sourceHeight, 3.0f ) );

        // the lens: 2 atan( 18 / 50 ) over the horizontal axis of a landscape image
        const CAssetCamera& lensCamera = scene.cameras[ (size_t) scene.nodes[ (size_t) scene.FindNode( "LensCamera_camera" ) ].camera ];
        ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == lensCamera.projection && Near( lensCamera.horizontalFov, 2.0f * atanf( 18.0f / 50.0f ), 1e-4f ) );
        ASSERT_TRUE( Near( lensCamera.nearClip, 0.25f ) && Near( lensCamera.farClip, 200.0f ) && Near( lensCamera.aspectRatio, 1920.0f / 1080.0f, 1e-4f ) && Near( lensCamera.focalLength, 50.0f ) );
        // the vertical sensor fit: 2 atan( 12 / 50 ) over the height
        const CAssetCamera& verticalCamera = scene.cameras[ (size_t) scene.nodes[ (size_t) scene.FindNode( "VerticalCamera_camera" ) ].camera ];
        ASSERT_TRUE( Near( verticalCamera.horizontalFov, CAssetCamera::GetHorizontalFovFromVertical( 2.0f * atanf( 12.0f / 50.0f ), 1920.0f / 1080.0f ), 1e-4f ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "lens shift" ) );
        const CAssetCamera& orthoCamera = scene.cameras[ (size_t) scene.nodes[ (size_t) scene.FindNode( "OrthoCamera_camera" ) ].camera ];
        ASSERT_TRUE( CAssetCamera::PROJECTION_ORTHOGRAPHIC == orthoCamera.projection && Near( orthoCamera.orthoWidth, 10.0f ) );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_SKIPPED, "objects of this type are not read" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendCollectionInstances( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Collection instances: the objects of the collection are nodes below the instance, the meshes are shared, and a nested instance is expanded too" )
    try
    {
        CModFile file( "collectioninstances" );
        CTestBlendBuilder& builder = file.Builder();
        const UInt64 mesh = builder.AddMesh( "Cube", CTestMeshData::Cube() );

        // the collections are not part of the scene: only the instances show them
        const UInt64 part = builder.AddObject( "Part", 1, mesh, 0 );
        const Float32 location[ 3 ] = { 1.0f, 0.0f, 0.0f }, rotation[ 3 ] = { 0, 0, 0 }, one[ 3 ] = { 1, 1, 1 };
        builder.PlaceObject( part, location, rotation, 1, one );
        TAddressVector partObjects, none;
        partObjects.push_back( part );
        const UInt64 parts = builder.AddCollection( "Parts", partObjects, none, 0 );

        const UInt64 nestedInstance = builder.AddObject( "NestedInstance", 0, 0, 0 );
        builder.ObjectStruct( nestedInstance ).Int( "transflag", 0x100 ).Pointer( "instance_collection", parts );
        TAddressVector nestedObjects;
        nestedObjects.push_back( nestedInstance );
        const UInt64 nested = builder.AddCollection( "Nested", nestedObjects, none, 0 );

        const UInt64 first = file.AddObject( "First", 0 );
        builder.ObjectStruct( first ).Int( "transflag", 0x100 ).Pointer( "instance_collection", parts );
        const Float32 up[ 3 ] = { 0.0f, 0.0f, 5.0f };
        builder.PlaceObject( first, up, rotation, 1, one );
        const UInt64 second = file.AddObject( "Second", 0 );
        builder.ObjectStruct( second ).Int( "transflag", 0x100 ).Pointer( "instance_collection", parts );
        const Float32 down[ 3 ] = { 0.0f, 0.0f, -5.0f };
        builder.PlaceObject( second, down, rotation, 1, one );
        const UInt64 third = file.AddObject( "Third", 0 );
        builder.ObjectStruct( third ).Int( "transflag", 0x100 ).Pointer( "instance_collection", nested );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // the instances, each with the node of the collection and the part below it; the nested instance has its own too
        const Int32 firstNode = scene.FindNode( "First" ), secondNode = scene.FindNode( "Second" ), thirdNode = scene.FindNode( "Third" );
        REQUIRE( firstNode >= 0 && secondNode >= 0 && thirdNode >= 0 );
        UInt32 partNodes = 0;
        Int32 firstPart = -1, secondPart = -1;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( "Part" == scene.nodes[ n ].name )
            {
                ++partNodes;
                const Int32 collectionNode = scene.nodes[ n ].parent;
                REQUIRE( collectionNode >= 0 && "Parts" == scene.nodes[ (size_t) collectionNode ].name );
                if ( scene.nodes[ (size_t) collectionNode ].parent == firstNode )
                    firstPart = (Int32) n;
                if ( scene.nodes[ (size_t) collectionNode ].parent == secondNode )
                    secondPart = (Int32) n;
            }
        ASSERT_TRUE( 3 == partNodes );
        REQUIRE( firstPart >= 0 && secondPart >= 0 );
        const MATH::TFloat32Matrix4D firstWorld = scene.GetWorldMatrix( (UInt32) firstPart ), secondWorld = scene.GetWorldMatrix( (UInt32) secondPart );
        ASSERT_TRUE( Near( firstWorld( 0, 3 ), 1.0f ) && Near( firstWorld( 2, 3 ), 5.0f ) && Near( secondWorld( 0, 3 ), 1.0f ) && Near( secondWorld( 2, 3 ), -5.0f ) );
        ASSERT_TRUE( scene.nodes[ (size_t) firstPart ].mesh >= 0 && scene.nodes[ (size_t) firstPart ].mesh == scene.nodes[ (size_t) secondPart ].mesh && 1 == scene.meshes.size() );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_SKIPPED, "instances of collections are not read" ) );
        // one prefab per collection that was expanded: its root node is the node of the collection of the first expansion
        ASSERT_TRUE( 2 == scene.prefabs.size() );
        REQUIRE( !scene.prefabs.empty() );
        ASSERT_TRUE( "Parts" == scene.prefabs[ 0 ].name && scene.prefabs[ 0 ].rootNode < scene.nodes.size() && "Parts" == scene.nodes[ scene.prefabs[ 0 ].rootNode ].name );
        (void) nested;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendPointInstancing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Instancing tables and orientation: the bits per generation of the file, and the rotations that Blender gives to instances at vertices and faces" )
    try
    {
        const CBlendInstanceFlags legacy( 279 ), modern( 402 );
        ASSERT_TRUE( legacy.IsLegacy() && !modern.IsLegacy() );
        ASSERT_TRUE( CBlendInstanceFlags::KIND_VERTICES == legacy.GetKind( 1 << 9 ) && CBlendInstanceFlags::KIND_VERTICES == modern.GetKind( 1 << 9 ) );
        ASSERT_TRUE( CBlendInstanceFlags::KIND_FACES == legacy.GetKind( 1 << 13 ) && CBlendInstanceFlags::KIND_FACES == modern.GetKind( 1 << 13 ) );
        ASSERT_TRUE( CBlendInstanceFlags::KIND_COLLECTION == modern.GetKind( 1 << 8 ) && CBlendInstanceFlags::KIND_FRAMES == legacy.GetKind( 1 << 8 ) && CBlendInstanceFlags::KIND_COLLECTION == legacy.GetKind( 1 << 12 ) );
        ASSERT_TRUE( CBlendInstanceFlags::KIND_NONE == modern.GetKind( 1 << 2 ) );
        ASSERT_TRUE( 0 == modern.GetUnknownBits( ( 1 << 2 ) | ( 1 << 9 ) | ( 1 << 10 ) ) && 0 != modern.GetUnknownBits( 1 << 3 ) );
        ASSERT_TRUE( modern.IsParticleInstancing( 1 << 15 ) && modern.IsRotationUsed( 1 << 10 ) && modern.IsFaceScaleUsed( 1 << 14 ) );

        // the Z axis on the normal and the X axis along the first edge
        const MATH::TFloat32Quaternion face = CBlendInstanceOrientation::TriToQuat( MATH::TFloat32Vector3D( 0, 0, 0 ), MATH::TFloat32Vector3D( 0, 1, 0 ), MATH::TFloat32Vector3D( 0, 0, 1 ) );
        const MATH::TFloat32Vector3D x = face.Rotate( MATH::TFloat32Vector3D( 1, 0, 0 ) ), z = face.Rotate( MATH::TFloat32Vector3D( 0, 0, 1 ) );
        ASSERT_TRUE( Near( x.x, 0.0f ) && Near( x.y, 1.0f ) && Near( z.z, 1.0f ) );
        const MATH::TFloat32Quaternion tilted = CBlendInstanceOrientation::TriToQuat( MATH::TFloat32Vector3D( 0, 0, 0 ), MATH::TFloat32Vector3D( 1, 0, 0 ), MATH::TFloat32Vector3D( 1, 0, 0 ) );
        const MATH::TFloat32Vector3D tz = tilted.Rotate( MATH::TFloat32Vector3D( 0, 0, 1 ) );
        ASSERT_TRUE( Near( tz.x, 1.0f ) && Near( tz.y, 0.0f ) && Near( tz.z, 0.0f ) );

        // the default track axis +Y is turned along the vector, the up axis Z is kept up
        const MATH::TFloat32Quaternion track = CBlendInstanceOrientation::VecToQuat( MATH::TFloat32Vector3D( 0, 0, 1 ), 1, 2 );
        const MATH::TFloat32Vector3D y = track.Rotate( MATH::TFloat32Vector3D( 0, 1, 0 ) );
        ASSERT_TRUE( Near( y.x, 0.0f ) && Near( y.y, 0.0f ) && Near( y.z, 1.0f ) );
        const MATH::TFloat32Quaternion negative = CBlendInstanceOrientation::VecToQuat( MATH::TFloat32Vector3D( 1, 0, 0 ), 4, 2 );
        const MATH::TFloat32Vector3D ny = negative.Rotate( MATH::TFloat32Vector3D( 0, -1, 0 ) );
        ASSERT_TRUE( Near( ny.x, 1.0f ) && Near( ny.y, 0.0f ) && Near( ny.z, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Point instancing: the child of a mesh is an instance batch at its vertices (turned to the normal with the rotation option) or at its faces, the child has no place of its own, and particles are reported" )
    try
    {
        for ( UInt32 mode=0; mode<2; ++mode )
        {
            const bool isVertices = 0 == mode;
            CModFile file( "pointinstances" );
            CTestBlendBuilder& builder = file.Builder();
            const UInt64 hostMesh = builder.AddMesh( "HostMesh", CTestMeshData::Cube() );
            const UInt64 markerMesh = builder.AddMesh( "MarkerMesh", CTestMeshData::Cube() );
            const UInt64 host = file.AddObject( "Host", 1, hostMesh, 0 );
            builder.ObjectStruct( host ).Int( "transflag", isVertices ? ( ( 1 << 9 ) | ( 1 << 10 ) ) : ( ( 1 << 13 ) | ( 1 << 14 ) ) );
            file.AddObject( "Marker", 1, markerMesh, host );
            const UInt64 emitter = file.AddObject( "Emitter", 0, 0, 0 );
            builder.ObjectStruct( emitter ).Int( "transflag", ( 1 << 15 ) | ( 1 << 3 ) );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            const Int32 hostNode = scene.FindNode( "Host" );
            REQUIRE( hostNode >= 0 && 1 == scene.instanceBatches.size() );
            const CAssetInstanceBatch& batch = scene.instanceBatches[ 0 ];
            ASSERT_TRUE( (Int32) batch.node == hostNode && batch.mesh >= 0 && "Marker" == batch.name );
            ASSERT_TRUE( batch.GetInstanceCount() == ( isVertices ? 8u : 6u ) );
            // the child shows only through its instances
            const Int32 markerNode = scene.FindNode( "Marker" );
            ASSERT_TRUE( markerNode < 0 || scene.nodes[ (size_t) markerNode ].mesh < 0 );
            UInt32 aligned = 0;
            for ( UInt32 i=0; i<batch.GetInstanceCount(); ++i )
            {
                Float32 t[ 3 ], r[ 4 ], s[ 3 ];
                batch.GetInstance( i, t, r, s );
                const MATH::TFloat32Vector3D position( t[ 0 ], t[ 1 ], t[ 2 ] );
                const MATH::TFloat32Vector3D direction = position * ( 1.0f / position.GetLength() );
                const MATH::TFloat32Quaternion rotation = MATH::TFloat32Quaternion::FromXYZW( r[ 0 ], r[ 1 ], r[ 2 ], r[ 3 ] );
                if ( isVertices )
                {
                    // the vertex normal of a cube corner points away from the centre; the tracked Y axis is turned along it
                    const MATH::TFloat32Vector3D y = rotation.Rotate( MATH::TFloat32Vector3D( 0, 1, 0 ) );
                    ASSERT_TRUE( Near( position.GetLength(), 0.8660254f ) );
                    if ( y.Dot( direction ) > 0.999f )
                        ++aligned;
                }
                else
                {
                    const MATH::TFloat32Vector3D z = rotation.Rotate( MATH::TFloat32Vector3D( 0, 0, 1 ) );
                    ASSERT_TRUE( Near( position.GetLength(), 0.5f ) && Near( s[ 0 ], 1.0f ) && Near( s[ 1 ], 1.0f ) && Near( s[ 2 ], 1.0f ) );
                    if ( z.Dot( direction ) > 0.999f )
                        ++aligned;
                }
            }
            ASSERT_TRUE( aligned == batch.GetInstanceCount() );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "particles" ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_WARNING, "does not know" ) && ReportHasItem( report, REPORTITEM_WARNING, "not verified" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The objects of the settings test: a mirrored cube, a cube subdivided twice, and a cube that is hidden in renders */
static void
FillSettingsFile( CModFile& file )
{
    const UInt64 mesh = file.Builder().AddMesh( "Cube", ShiftedCube( 2.0f ) );
    const UInt64 mirrored = file.AddObject( "Mirrored", 1, mesh );
    CTestStruct mirror = file.Modifier( "MirrorModifierData", TypeMirror );
    mirror.Int( "flag", 1 << 3 );
    file.Builder().AddObjectModifier( mirrored, mirror );
    const UInt64 subdivided = file.AddObject( "Subdivided", 1, file.Builder().AddMesh( "Cube2", CTestMeshData::Cube() ) );
    CTestStruct subdivision = file.Modifier( "SubsurfModifierData", TypeSubsurf );
    subdivision.Int( "subdivType", 0 ).Int( "renderLevels", 2 );
    file.Builder().AddObjectModifier( subdivided, subdivision );
    const UInt64 hidden = file.AddObject( "HiddenObject", 1, mesh );
    file.Builder().SetObjectRestriction( hidden, 1 << 2 );
}

static void
SetBlendSetting( CAssetScene& scene, const char* name, Int32 value )
{
    CORE::CDataNode* own = scene.settings.FindOrAddChild( "blend", GUCEF_DATATYPE_OBJECT );
    own->SetAttribute( name, value );
}

static void
TestBlendImporterSettings( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Settings: the defaults evaluate the modifiers and leave out what is hidden in renders, the settings switch the evaluation off, cap the subdivision levels and export the hidden objects, and the report names the generation and the modifiers that are not evaluated" )
    try
    {
        {
            CModFile file( "settingsdefault" );
            FillSettingsFile( file );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 24 == TrianglesOf( scene, scene.FindNode( "Mirrored" ) ) && 192 == TrianglesOf( scene, scene.FindNode( "Subdivided" ) ) && scene.FindNode( "HiddenObject" ) < 0 );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "generation 4.x" ) && ReportHasItem( report, REPORTITEM_INFO, "0 modifier(s) not evaluated" ) );
        }
        {
            CModFile file( "settingsoff" );
            FillSettingsFile( file );
            CAssetScene scene;
            CConversionReport report;
            SetBlendSetting( scene, "evaluateModifiers", 0 );
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 12 == TrianglesOf( scene, scene.FindNode( "Mirrored" ) ) && 12 == TrianglesOf( scene, scene.FindNode( "Subdivided" ) ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "2 modifier(s) not evaluated" ) && ReportHasItem( report, REPORTITEM_SKIPPED, "Mirrored" ) );
        }
        {
            CModFile file( "settingscap" );
            FillSettingsFile( file );
            CAssetScene scene;
            CConversionReport report;
            SetBlendSetting( scene, "subdivisionLevelsCap", 1 );
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 48 == TrianglesOf( scene, scene.FindNode( "Subdivided" ) ) && 24 == TrianglesOf( scene, scene.FindNode( "Mirrored" ) ) );
        }
        {
            CModFile file( "settingshidden" );
            FillSettingsFile( file );
            CAssetScene scene;
            CConversionReport report;
            SetBlendSetting( scene, "exportHiddenObjects", 1 );
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( scene.FindNode( "HiddenObject" ) >= 0 && 12 == TrianglesOf( scene, scene.FindNode( "HiddenObject" ) ) );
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
PerformBlendModifierTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Modifiers" );

    TestBlendMirrorAndArray();
    TestBlendSolidify();
    TestBlendSubdivision();
    TestBlendOtherModifiers();
    TestBlendModifierEditing();
    TestBlendModifierObjects();
    TestBlendDisplaceAndSolidifyDetails();
    TestBlendLightsAndCameras();
    TestBlendCollectionInstances();
    TestBlendPointInstancing();
    TestBlendImporterSettings();
}

/*-------------------------------------------------------------------------*/
