/*
 *  assetpluginMAX_TestApp: tests of the importer of 3ds Max files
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

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"
#include "assetpluginMAX_Ids.h"

#include "TestMaxSupport.h"
#include "TestMaxWriter.h"
#include "TestMaxImport.h"

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::MAX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

static const Float32 HalfPi = 1.57079632679f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Writes the file model.max of the builder in the work folder and imports it with the importer "max" */
static bool
ImportBuilt( CTestMaxBuilder& builder, const CORE::CString& folder, CAssetScene& scene, CConversionReport& report, CTestMaxBuilder::EDamage damage = CTestMaxBuilder::DAMAGE_NONE )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "max", importer ) )
        return false;
    if ( !builder.BuildToFile( WorkDiskPath( folder + "/model.max" ), damage ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, "work/" + folder, "work/" + folder + "_inter" ) )
        return false;
    return importer->Import( "work/" + folder + "/model.max", context, scene, report );
}

/*-------------------------------------------------------------------------*/

/** Two quads that share an edge, the second one tilted; uv coordinates that follow the positions */
static CTestMaxPolySpec
MakeTwoQuads( UInt32 smoothingA, UInt32 smoothingB, UInt16 materialA, UInt16 materialB )
{
    CTestMaxPolySpec spec;
    spec.AddVertex( 0, 0, 0 );
    spec.AddVertex( 1, 0, 0 );
    spec.AddVertex( 1, 1, 0 );
    spec.AddVertex( 0, 1, 0 );
    spec.AddVertex( 2, 0, 1 );
    spec.AddVertex( 2, 1, 1 );
    const UInt32 first[ 4 ] = { 0, 1, 2, 3 };
    const UInt32 second[ 4 ] = { 1, 4, 5, 2 };
    spec.AddPolygon( first, 4, smoothingA, materialA );
    spec.AddPolygon( second, 4, smoothingB, materialB );
    CTestMaxChannelSpec channel;
    channel.channel = 1;
    for ( UInt32 v=0; v<6; ++v )
    {
        channel.values.push_back( spec.positions[ v * 3 ] / 2.0f );
        channel.values.push_back( spec.positions[ v * 3 + 1 ] * 0.75f );
        channel.values.push_back( 0.0f );
    }
    channel.faces.push_back( vector< UInt32 >( first, first + 4 ) );
    channel.faces.push_back( vector< UInt32 >( second, second + 4 ) );
    spec.channels.push_back( channel );
    return spec;
}

/*-------------------------------------------------------------------------*/

/** Two triangles that share the edge from (1,0,0) to (1,1,0), the second one tilted; uv coordinates that follow the positions */
static CTestMaxMeshSpec
MakeTwoTriangles( UInt32 smoothingA, UInt32 smoothingB, UInt16 materialA, UInt16 materialB )
{
    CTestMaxMeshSpec spec;
    spec.AddVertex( 0, 0, 0 );
    spec.AddVertex( 1, 0, 0 );
    spec.AddVertex( 1, 1, 0 );
    spec.AddVertex( 2, 0, 1 );
    spec.AddFace( 0, 1, 2, smoothingA, materialA );
    spec.AddFace( 1, 3, 2, smoothingB, materialB );
    CTestMaxChannelSpec channel;
    channel.channel = 1;
    for ( UInt32 v=0; v<4; ++v )
    {
        channel.values.push_back( spec.positions[ v * 3 ] / 2.0f );
        channel.values.push_back( spec.positions[ v * 3 + 1 ] * 0.75f );
        channel.values.push_back( 0.0f );
    }
    const UInt32 first[ 3 ] = { 0, 1, 2 };
    const UInt32 second[ 3 ] = { 1, 3, 2 };
    channel.faces.push_back( vector< UInt32 >( first, first + 3 ) );
    channel.faces.push_back( vector< UInt32 >( second, second + 3 ) );
    spec.channels.push_back( channel );
    return spec;
}

/*-------------------------------------------------------------------------*/

static Int32
FindVertex( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, Int32 startAt = 0 )
{
    for ( UInt32 v=(UInt32) startAt; v<subMesh.GetVertexCount(); ++v )
        if ( Near( subMesh.positions[ v*3 ], x ) && Near( subMesh.positions[ v*3+1 ], y ) && Near( subMesh.positions[ v*3+2 ], z ) )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

static void
TestPluginEntry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer \"max\" is registered, takes .max files only, declares the model kind and recognises a folder of .max files as a model pack" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "max", importer ) );
        ASSERT_TRUE( "max" == importer->GetName() && 1 == importer->GetVersion() );
        CAssetPackContext any;
        ASSERT_TRUE( importer->CanImport( "pack/tower.max", any ) && importer->CanImport( "pack/TOWER.MAX", any ) );
        ASSERT_FALSE( importer->CanImport( "pack/tower.maxscript", any ) || importer->CanImport( "pack/tower.fbx", any ) || importer->CanImport( "pack/max", any ) );

        TAssetFileKindVector declared;
        importer->GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:test" );
        ASSERT_TRUE( ASSETKIND_MODEL == kinds.GetKindOfPath( "a.max" ) );

        CAssetPackListing listing;
        listing.AddFile( "models/tower.max" );
        listing.AddFile( "models/tower.tif" );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer->RecognisePack( listing, profile ) && "model-pack" == profile.packType );
        CAssetPackListing other;
        other.AddFile( "models/tower.png" );
        CAssetPackProfile none;
        ASSERT_FALSE( importer->RecognisePack( other, none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMeshAndNormals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: an Editable Poly becomes triangles along its diagonals; polygons that share a smoothing group share a smooth normal at their shared vertices, "
                           "polygons without one keep their own; the V axis of the map channel is flipped" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            // 0: the same smoothing group, 1: different groups, 2: the same group with 14 byte chunk headers
            CTestMaxBuilder builder;
            builder.SetLongHeaders( 2 == variant );
            const Int32 root = builder.AddRoot();
            const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Int32 poly = builder.AddEditablePoly( MakeTwoQuads( 1, 1 == variant ? 2 : 1, 0, 0 ) );
            builder.AddNode( "Plate", root, builder.AddTransformController( zero, zero, one, false ), poly, -1 );

            const CORE::CString folder = "mesh" + CORE::UInt32ToString( variant );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            REQUIRE( 1 == scene.nodes.size() && 1 == scene.meshes.size() );
            ASSERT_TRUE( "Plate" == scene.nodes[ 0 ].name && 0 == scene.nodes[ 0 ].mesh && "Plate" == scene.meshes[ 0 ].name );
            REQUIRE( 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 4 == subMesh.GetTriangleCount() && -1 == subMesh.materialIndex && 1 == subMesh.GetUvSetCount() && subMesh.HasNormals() );

            // the vertices of the shared edge are split when the groups differ
            ASSERT_TRUE( subMesh.GetVertexCount() == ( 1 == variant ? 8u : 6u ) );
            // the first quad is flat: the normal of its own corner is +Z
            const Int32 corner = FindVertex( subMesh, 0, 0, 0 );
            REQUIRE( corner >= 0 );
            ASSERT_TRUE( Near( subMesh.normals[ corner*3 ], 0.0f ) && Near( subMesh.normals[ corner*3+1 ], 0.0f ) && Near( subMesh.normals[ corner*3+2 ], 1.0f ) );
            // the corner of the tilted quad is normal to it: (-1, 0, 2) / sqrt( 5 ) rotated: the plane through (1,0,0), (2,0,1), (1,1,0) has the normal (-1,0,1)/sqrt(2)
            const Int32 tilted = FindVertex( subMesh, 2, 0, 1 );
            REQUIRE( tilted >= 0 );
            ASSERT_TRUE( Near( subMesh.normals[ tilted*3 ], -0.70710678f, 1e-4f ) && Near( subMesh.normals[ tilted*3+2 ], 0.70710678f, 1e-4f ) );
            // the shared vertex: smooth (the two normals added) or one of the two
            const Int32 shared = FindVertex( subMesh, 1, 0, 0 );
            REQUIRE( shared >= 0 );
            if ( 1 == variant )
            {
                const Int32 sharedAgain = FindVertex( subMesh, 1, 0, 0, shared + 1 );
                REQUIRE( sharedAgain >= 0 );
                const Float32 zA = subMesh.normals[ shared*3+2 ];
                const Float32 zB = subMesh.normals[ sharedAgain*3+2 ];
                ASSERT_TRUE( ( Near( zA, 1.0f ) && Near( zB, 0.70710678f, 1e-4f ) ) || ( Near( zB, 1.0f ) && Near( zA, 0.70710678f, 1e-4f ) ) );
            }
            else
            {
                // the sum of (0,0,1) and (-1,0,1)/sqrt(2) normalised: area weighted: the second quad has the area sqrt( 2 ), so x = -1 / sqrt( 5 ), z = 2 / sqrt( 5 )
                ASSERT_TRUE( Near( subMesh.normals[ shared*3 ], -0.4472136f, 1e-4f ) && Near( subMesh.normals[ shared*3+2 ], 0.8944272f, 1e-4f ) && Near( subMesh.normals[ shared*3+1 ], 0.0f ) );
                ASSERT_TRUE( -1 == FindVertex( subMesh, 1, 0, 0, shared + 1 ) );
            }
            // the uv of the vertex (2,1,1) is (1, 0.75), so V is 0.25 once flipped
            const Int32 far = FindVertex( subMesh, 2, 1, 1 );
            REQUIRE( far >= 0 );
            ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ far*2 ], 1.0f ) && Near( subMesh.uvSets[ 0 ][ far*2+1 ], 0.25f ) );
            // every index is a vertex of the sub mesh
            for ( size_t i=0; i<subMesh.indices.size(); ++i )
                ASSERT_TRUE( subMesh.indices[ i ] < subMesh.GetVertexCount() );
            // the axes and the unit of 3ds Max, the importer that read the scene
            ASSERT_TRUE( MATH::SIGNEDAXIS_POSITIVE_X == scene.coordinateSystem.GetRightAxis() && MATH::SIGNEDAXIS_POSITIVE_Z == scene.coordinateSystem.GetUpAxis() &&
                         MATH::SIGNEDAXIS_POSITIVE_Y == scene.coordinateSystem.GetForwardAxis() );
            ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 39.3700787f, 1e-3f ) );
            ASSERT_TRUE( "max" == scene.provenance.importerName && 1 == scene.provenance.importerVersion && "max" == scene.provenance.sourceFormat && "model" == scene.name );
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
TestEditableMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Mesh: faces become triangles, faces that share a smoothing group share a smooth normal, the face material ids select the sub meshes by material id, "
                           "the V axis of the map channel is flipped, 14 byte chunk headers give the same result" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            // 0: the same smoothing group, 1: different groups, 2: the same group with 14 byte chunk headers and two material ids
            CTestMaxBuilder builder;
            builder.SetLongHeaders( 2 == variant );
            const Int32 root = builder.AddRoot();
            Int32 material = -1;
            if ( 2 == variant )
            {
                const Float32 red[ 3 ] = { 0.8f, 0.1f, 0.1f };
                const Float32 blue[ 3 ] = { 0.1f, 0.1f, 0.8f };
                vector< Int32 > ids;
                ids.push_back( 0 );
                ids.push_back( 1 );
                vector< Int32 > subs;
                subs.push_back( builder.AddStandardMaterial( "Red", red, 1.0f, false, -1 ) );
                subs.push_back( builder.AddStandardMaterial( "Blue", blue, 1.0f, false, -1 ) );
                material = builder.AddMultiMaterial( "Pair", ids, subs );
            }
            builder.AddNode( "Plate", root, -1, builder.AddEditableMesh( MakeTwoTriangles( 1, 1 == variant ? 2 : 1, 0, 2 == variant ? 1 : 0 ) ), material );

            const CORE::CString folder = "editablemesh" + CORE::UInt32ToString( variant );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            REQUIRE( 1 == scene.nodes.size() && 1 == scene.meshes.size() );
            ASSERT_TRUE( 2 == scene.meshes[ 0 ].GetTriangleCount() );
            if ( 2 == variant )
            {
                REQUIRE( 2 == scene.meshes[ 0 ].subMeshes.size() && 2 == scene.materials.size() );
                ASSERT_TRUE( 1 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() && 1 == scene.meshes[ 0 ].subMeshes[ 1 ].GetTriangleCount() );
                ASSERT_TRUE( 0 == scene.meshes[ 0 ].subMeshes[ 0 ].materialIndex && 1 == scene.meshes[ 0 ].subMeshes[ 1 ].materialIndex );
                ASSERT_TRUE( 3 == scene.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() && FindVertex( scene.meshes[ 0 ].subMeshes[ 0 ], 0, 0, 0 ) >= 0 && FindVertex( scene.meshes[ 0 ].subMeshes[ 1 ], 2, 0, 1 ) >= 0 );
                continue;
            }
            REQUIRE( 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( -1 == subMesh.materialIndex && 1 == subMesh.GetUvSetCount() && subMesh.HasNormals() && subMesh.masks.empty() );
            ASSERT_TRUE( subMesh.GetVertexCount() == ( 1 == variant ? 6u : 4u ) );

            const Int32 flat = FindVertex( subMesh, 0, 0, 0 );
            REQUIRE( flat >= 0 );
            ASSERT_TRUE( Near( subMesh.normals[ flat*3 ], 0.0f ) && Near( subMesh.normals[ flat*3+1 ], 0.0f ) && Near( subMesh.normals[ flat*3+2 ], 1.0f ) );
            const Int32 tilted = FindVertex( subMesh, 2, 0, 1 );
            REQUIRE( tilted >= 0 );
            ASSERT_TRUE( Near( subMesh.normals[ tilted*3 ], -0.70710678f, 1e-4f ) && Near( subMesh.normals[ tilted*3+2 ], 0.70710678f, 1e-4f ) );
            const Int32 shared = FindVertex( subMesh, 1, 0, 0 );
            REQUIRE( shared >= 0 );
            if ( 1 == variant )
                ASSERT_TRUE( FindVertex( subMesh, 1, 0, 0, shared + 1 ) >= 0 );
            else
                ASSERT_TRUE( Near( subMesh.normals[ shared*3 ], -0.4472136f, 1e-4f ) && Near( subMesh.normals[ shared*3+2 ], 0.8944272f, 1e-4f ) && -1 == FindVertex( subMesh, 1, 0, 0, shared + 1 ) );
            // the uv of the vertex (1,1,0) is (0.5, 0.75): V is 0.25 once flipped
            const Int32 corner = FindVertex( subMesh, 1, 1, 0 );
            REQUIRE( corner >= 0 );
            ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ corner*2 ], 0.5f ) && Near( subMesh.uvSets[ 0 ][ corner*2+1 ], 0.25f ) );
            for ( size_t i=0; i<subMesh.indices.size(); ++i )
                ASSERT_TRUE( subMesh.indices[ i ] < subMesh.GetVertexCount() );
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
TestEditableMeshChannels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Mesh: several map channels become texture coordinate sets in order of the channel number, the vertex colour (channel 0) and the vertex alpha (channel -2) "
                           "become the masks of the vertices (RGBA), the vertex illumination channel is reported, a map channel that does not match the faces is left out and reported" )
    try
    {
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        CTestMaxMeshSpec spec = MakeTwoTriangles( 1, 1, 0, 0 );
        // the second texture coordinate set: u and v swapped
        CTestMaxChannelSpec second = spec.channels[ 0 ];
        second.channel = 2;
        for ( size_t v=0; v<second.values.size(); v+=3 )
        {
            const Float32 u = second.values[ v ];
            second.values[ v ] = second.values[ v + 1 ];
            second.values[ v + 1 ] = u;
        }
        // the colour: one colour per face, so the shared vertices are split; the alpha: one value for the mesh
        CTestMaxChannelSpec colour;
        colour.channel = 0;
        const Float32 colours[ 6 ] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        colour.values.assign( colours, colours + 6 );
        const UInt32 colourFirst[ 3 ] = { 0, 0, 0 };
        const UInt32 colourSecond[ 3 ] = { 1, 1, 1 };
        colour.faces.push_back( vector< UInt32 >( colourFirst, colourFirst + 3 ) );
        colour.faces.push_back( vector< UInt32 >( colourSecond, colourSecond + 3 ) );
        CTestMaxChannelSpec alpha;
        alpha.channel = -2;
        const Float32 alphas[ 3 ] = { 0.5f, 0.5f, 0.5f };
        alpha.values.assign( alphas, alphas + 3 );
        const UInt32 alphaFaces[ 3 ] = { 0, 0, 0 };
        alpha.faces.push_back( vector< UInt32 >( alphaFaces, alphaFaces + 3 ) );
        alpha.faces.push_back( vector< UInt32 >( alphaFaces, alphaFaces + 3 ) );
        CTestMaxChannelSpec illumination = alpha;
        illumination.channel = -1;
        // a channel with a map face that is not there
        CTestMaxChannelSpec broken = second;
        broken.channel = 3;
        broken.faces[ 1 ][ 0 ] = 9;
        // the channel order in the file is not the order of the numbers
        spec.channels.clear();
        spec.channels.push_back( second );
        spec.channels.push_back( colour );
        spec.channels.push_back( alpha );
        spec.channels.push_back( illumination );
        spec.channels.push_back( broken );
        CTestMaxChannelSpec first = MakeTwoTriangles( 1, 1, 0, 0 ).channels[ 0 ];
        spec.channels.push_back( first );
        builder.AddNode( "Plate", root, -1, builder.AddEditableMesh( spec ), -1 );

        MakeWorkFolder( "meshchannels" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "meshchannels", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 1 == report.GetItemCount( REPORTITEM_WARNING ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "map faces of the channel 3 use a map vertex that is not there" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "map channel -1 (vertex illumination) is not converted" ) );
        REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 2 == subMesh.GetUvSetCount() && 2 == subMesh.GetTriangleCount() );
        // the colour differs per face, the shared vertices are split
        ASSERT_TRUE( 6 == subMesh.GetVertexCount() && 6 * 4 == subMesh.masks.size() && subMesh.colours.empty() );
        // the vertex (2,0,1): u of the first set 1, v 0 (flipped 1); the second set swaps them: u 0, v 1 (flipped 0); the colour of the second face, alpha 0.5
        const Int32 tilted = FindVertex( subMesh, 2, 0, 1 );
        REQUIRE( tilted >= 0 );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ tilted*2 ], 1.0f ) && Near( subMesh.uvSets[ 0 ][ tilted*2+1 ], 1.0f ) );
        ASSERT_TRUE( Near( subMesh.uvSets[ 1 ][ tilted*2 ], 0.0f ) && Near( subMesh.uvSets[ 1 ][ tilted*2+1 ], 0.0f ) );
        ASSERT_TRUE( Near( subMesh.masks[ tilted*4 ], 0.0f ) && Near( subMesh.masks[ tilted*4+1 ], 0.0f ) && Near( subMesh.masks[ tilted*4+2 ], 1.0f ) && Near( subMesh.masks[ tilted*4+3 ], 0.5f ) );
        const Int32 flat = FindVertex( subMesh, 0, 0, 0 );
        REQUIRE( flat >= 0 );
        ASSERT_TRUE( Near( subMesh.masks[ flat*4 ], 1.0f ) && Near( subMesh.masks[ flat*4+1 ], 0.0f ) && Near( subMesh.masks[ flat*4+2 ], 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEditableMeshNormals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Mesh: specified normals replace the normals of the smoothing groups (one per corner, vertices with different normals are split), "
                           "a list without an explicit normal is ignored, a list that does not fit the faces is left out and reported" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            // 0: specified, 1: no normal is explicit, 2: the normals of one face are not there
            CTestMaxBuilder builder;
            const Int32 root = builder.AddRoot();
            CTestMaxMeshSpec spec = MakeTwoTriangles( 1, 1, 0, 0 );
            const Float32 normals[ 6 ] = { 0.0f, 0.0f, 1.0f, 0.0f, 0.6f, 0.8f };
            spec.normals.assign( normals, normals + 6 );
            const UInt32 corners[ 6 ] = { 0, 1, 0, 0, 1, 0 };
            spec.normalFaces.assign( corners, corners + 6 );
            if ( 1 == variant )
            {
                spec.explicitNormals.push_back( false );
                spec.explicitNormals.push_back( false );
            }
            if ( 2 == variant )
                spec.normalFaces[ 5 ] = 7;
            builder.AddNode( "Plate", root, -1, builder.AddEditableMesh( spec ), -1 );

            const CORE::CString folder = "meshnormals" + CORE::UInt32ToString( variant );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && ( 2 == variant ? 1u : 0u ) == report.GetItemCount( REPORTITEM_WARNING ) );
            if ( 2 == variant )
                ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "the normals are derived from the smoothing groups" ) );
            REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            if ( 0 == variant )
            {
                // the corners: face 0 (0,1,0), face 1 (0,1,0) of the two normals: the vertex (1,0,0) has both, (2,1,0)... has the first
                ASSERT_TRUE( 5 == subMesh.GetVertexCount() );
                const Int32 tilted = FindVertex( subMesh, 2, 0, 1 );
                REQUIRE( tilted >= 0 );
                ASSERT_TRUE( Near( subMesh.normals[ tilted*3 ], 0.0f ) && Near( subMesh.normals[ tilted*3+1 ], 0.6f ) && Near( subMesh.normals[ tilted*3+2 ], 0.8f ) );
                const Int32 sharedFirst = FindVertex( subMesh, 1, 0, 0 );
                const Int32 sharedSecond = FindVertex( subMesh, 1, 0, 0, sharedFirst + 1 );
                REQUIRE( sharedFirst >= 0 && sharedSecond >= 0 );
                ASSERT_TRUE( Near( subMesh.normals[ sharedFirst*3+2 ], 0.8f ) && Near( subMesh.normals[ sharedSecond*3+2 ], 1.0f ) );
            }
            else
            {
                // the smoothing groups decide
                ASSERT_TRUE( 4 == subMesh.GetVertexCount() );
                const Int32 tilted = FindVertex( subMesh, 2, 0, 1 );
                REQUIRE( tilted >= 0 );
                ASSERT_TRUE( Near( subMesh.normals[ tilted*3 ], -0.70710678f, 1e-4f ) && Near( subMesh.normals[ tilted*3+2 ], 0.70710678f, 1e-4f ) );
            }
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
TestEditableMeshDamage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Mesh: a face that uses a vertex that is not there is reported for that node only, a texture vertex chunk in a layout that is not read is reported, "
                           "an Editable Mesh below a modifier is converted and the modifier reported" )
    try
    {
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        CTestMaxMeshSpec broken = MakeTwoTriangles( 1, 1, 0, 0 );
        broken.faces[ 4 ] = 40;
        builder.AddNode( "Broken", root, -1, builder.AddEditableMesh( broken ), -1 );
        CTestMaxMeshSpec legacy = MakeTwoTriangles( 1, 1, 0, 0 );
        legacy.writeLegacyTextureVertices = true;
        builder.AddNode( "Legacy", root, -1, builder.AddEditableMesh( legacy ), -1 );
        builder.AddNode( "Modified", root, -1, builder.AddDerivedObject( builder.AddEditableMesh( MakeTwoTriangles( 1, 1, 0, 0 ) ), "Turbosmooth" ), -1 );

        MakeWorkFolder( "meshdamage" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "meshdamage", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 2 == report.GetItemCount( REPORTITEM_WARNING ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "uses the vertex 40 of 4" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "texture vertices of the Editable Mesh are in a layout that is not read" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "modifier \"Turbosmooth\" is not evaluated" ) );
        REQUIRE( 3 == scene.nodes.size() && 2 == scene.meshes.size() );
        ASSERT_TRUE( scene.nodes[ 0 ].mesh < 0 && scene.nodes[ 1 ].mesh >= 0 && scene.nodes[ 2 ].mesh >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPolygonsAndMaterialIds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: a polygon of more than four corners is cut along its diagonals, one without diagonals into a fan (reported); polygons with different material ids "
                           "become sub meshes; a polygon with the unknown field 0x10 still parses" )
    try
    {
        CTestMaxPolySpec spec;
        spec.writeUnknownWord = true;
        // a pentagon in the XY plane, convex, and a triangle on top of it
        const Float32 ring[ 5 ][ 3 ] = { { 0, 0, 0 }, { 2, 0, 0 }, { 3, 1, 0 }, { 1, 2, 0 }, { -1, 1, 0 } };
        for ( UInt32 v=0; v<5; ++v )
            spec.AddVertex( ring[ v ][ 0 ], ring[ v ][ 1 ], ring[ v ][ 2 ] );
        spec.AddVertex( 5, 5, 5 );
        spec.AddVertex( 6, 5, 5 );
        const UInt32 pentagon[ 5 ] = { 0, 1, 2, 3, 4 };
        const UInt32 triangle[ 3 ] = { 0, 5, 6 };
        spec.AddPolygon( pentagon, 5, 1, 0 );
        spec.diagonals[ 0 ].push_back( 0 );
        spec.diagonals[ 0 ].push_back( 2 );
        spec.diagonals[ 0 ].push_back( 0 );
        spec.diagonals[ 0 ].push_back( 3 );
        spec.AddPolygon( triangle, 3, 1, 3 );
        // a second pentagon without diagonals
        spec.AddVertex( 10, 0, 0 );
        spec.AddVertex( 12, 0, 0 );
        spec.AddVertex( 13, 1, 0 );
        spec.AddVertex( 11, 2, 0 );
        spec.AddVertex( 9, 1, 0 );
        const UInt32 fan[ 5 ] = { 7, 8, 9, 10, 11 };
        spec.AddPolygon( fan, 5, 1, 0 );

        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        builder.AddNode( "Shapes", root, -1, builder.AddEditablePoly( spec ), -1 );
        MakeWorkFolder( "polygons" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "polygons", scene, report ) );
        REQUIRE( 1 == scene.meshes.size() );
        // two sub meshes: no material (ids 0, 0 and the triangle with id 3: all -1, since there are no materials) - one sub mesh holds all of them
        ASSERT_TRUE( 1 == scene.meshes[ 0 ].subMeshes.size() );
        // 3 + 1 + 3 triangles
        ASSERT_TRUE( 7 == scene.meshes[ 0 ].GetTriangleCount() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "1 polygons have no stored triangulation" ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHierarchy( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Nodes: the hierarchy follows the parent of each node, whatever the order of the objects; position, Euler rotation (x, then y, then z about the fixed axes) "
                           "and scale come from the controllers" )
    try
    {
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        const Float32 position[ 3 ] = { 1.0f, 2.0f, 3.0f };
        const Float32 turnZ[ 3 ] = { 0.0f, 0.0f, HalfPi };
        const Float32 scale[ 3 ] = { 2.0f, 3.0f, 4.0f };
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
        const Float32 turnXY[ 3 ] = { HalfPi, HalfPi, 0.0f };

        // the child object comes before its parent in the scene: its parent is set once the parent exists
        const Int32 childController = builder.AddTransformController( zero, turnXY, one, false );
        const Int32 parentController = builder.AddTransformController( position, turnZ, scale, false );
        const Int32 child = builder.AddNode( "Child", root, childController, -1, -1 );
        const Int32 parentIndex = builder.AddNode( "Parent", root, parentController, -1, -1 );
        ASSERT_TRUE( child < parentIndex );
        CTestMaxChunk* parentChunk = builder.GetObject( child ).FindChild( ChunkNodeParent );
        REQUIRE( GUCEF_NULL != parentChunk );
        parentChunk->data = CTestMaxBytes().U32( (UInt32) parentIndex ).U32( 0 ).GetBuffer();

        MakeWorkFolder( "hierarchy" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "hierarchy", scene, report ) );
        REQUIRE( 2 == scene.nodes.size() );
        ASSERT_TRUE( 1 == scene.rootNodes.size() && 0 == scene.rootNodes[ 0 ] );
        ASSERT_TRUE( "Parent" == scene.nodes[ 0 ].name && -1 == scene.nodes[ 0 ].parent && "Child" == scene.nodes[ 1 ].name && 0 == scene.nodes[ 1 ].parent );

        const MATH::TFloat32Transform3D& parentTransform = scene.nodes[ 0 ].transform;
        ASSERT_TRUE( Near( parentTransform.position.x, 1.0f ) && Near( parentTransform.position.y, 2.0f ) && Near( parentTransform.position.z, 3.0f ) );
        ASSERT_TRUE( Near( parentTransform.scale.x, 2.0f ) && Near( parentTransform.scale.y, 3.0f ) && Near( parentTransform.scale.z, 4.0f ) );
        ASSERT_TRUE( Near( parentTransform.rotation.x, 0.0f ) && Near( parentTransform.rotation.y, 0.0f ) && Near( parentTransform.rotation.z, 0.70710678f, 1e-4f ) && Near( parentTransform.rotation.w, 0.70710678f, 1e-4f ) );

        // x first, then y: the vector (1,2,3) turned the same way by the two quarter turns one after the other
        const MATH::CTQuaternion< Float32 > aboutX = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 1, 0, 0 ) ), MATH::CTRadian< Float32 >( HalfPi ) );
        const MATH::CTQuaternion< Float32 > aboutY = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0, 1, 0 ) ), MATH::CTRadian< Float32 >( HalfPi ) );
        const MATH::CTVector3D< Float32 > probe( 1.0f, 2.0f, 3.0f );
        const MATH::CTVector3D< Float32 > expected = aboutY * ( aboutX * probe );
        const MATH::CTVector3D< Float32 > turned = scene.nodes[ 1 ].transform.rotation * probe;
        ASSERT_TRUE( Near( turned.x, expected.x, 1e-4f ) && Near( turned.y, expected.y, 1e-4f ) && Near( turned.z, expected.z, 1e-4f ) );
        ASSERT_TRUE( Near( scene.nodes[ 1 ].transform.scale.x, 1.0f ) && Near( scene.nodes[ 1 ].transform.position.x, 0.0f ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMaterials( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: a Multi/Sub-Object material gives a sub mesh per sub material by material id (an id that is not listed wraps around); Standard materials "
                           "give diffuse colour, opacity (blended), two sided and the bitmap, found by its file name next to the file or elsewhere in the pack" )
    try
    {
        const CORE::CString folder = "materials";
        MakeWorkFolder( folder );
        WriteWorkFile( folder + "/glass.tif", "TIFF", 4 );
        WriteWorkFile( folder + "/textures/wood.tif", "TIFF", 4 );
        WriteWorkFile( folder + "/other/wood.tif", "OTHER", 5 );

        CTestMaxBuilder builder;
        UInt8 glassId[ 16 ];
        UInt8 woodId[ 16 ];
        CTestMaxBuilder::MakeIdentifier( 11, glassId );
        CTestMaxBuilder::MakeIdentifier( 12, woodId );
        builder.AddAssetRecord( glassId, "D:\\art\\maps\\glass.tif", "C:\\Users\\artist\\scenes\\glass.tif" );
        builder.AddAssetRecord( woodId, "..\\maps\\wood.tif", "C:\\Users\\artist\\scenes\\maps\\wood.tif" );

        CTestMaxPlacementSpec plain;
        const Float32 red[ 3 ] = { 0.8f, 0.1f, 0.1f };
        const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
        const Float32 brown[ 3 ] = { 0.4f, 0.3f, 0.2f };
        const Int32 redMaterial = builder.AddStandardMaterial( "Red", red, 1.0f, false, -1 );
        const Int32 glassMaterial = builder.AddStandardMaterial( "Glass", grey, 0.4f, true, builder.AddBitmap( glassId, plain ) );
        const Int32 woodMaterial = builder.AddStandardMaterial( "Wood", brown, 1.0f, false, builder.AddBitmap( woodId, plain ) );
        vector< Int32 > ids;
        ids.push_back( 0 );
        ids.push_back( 1 );
        ids.push_back( 2 );
        vector< Int32 > subs;
        subs.push_back( redMaterial );
        subs.push_back( glassMaterial );
        subs.push_back( woodMaterial );
        const Int32 multi = builder.AddMultiMaterial( "Tower", ids, subs );

        // the material ids of the polygons: 0 and 1 on the two quads, 4 (wraps to 1) on a triangle
        CTestMaxPolySpec spec = MakeTwoQuads( 1, 1, 0, 1 );
        spec.AddVertex( 9, 9, 9 );
        const UInt32 triangle[ 3 ] = { 0, 1, 6 };
        spec.AddPolygon( triangle, 3, 0, 4 );
        spec.channels[ 0 ].faces.push_back( vector< UInt32 >( triangle, triangle + 3 ) );
        spec.channels[ 0 ].faces.back()[ 2 ] = 5;
        const Int32 root = builder.AddRoot();
        builder.AddNode( "Tower", root, -1, builder.AddEditablePoly( spec ), multi );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, folder, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        REQUIRE( 3 == scene.materials.size() );
        ASSERT_TRUE( "Red" == scene.materials[ 0 ].name && "Glass" == scene.materials[ 1 ].name && "Wood" == scene.materials[ 2 ].name );
        ASSERT_TRUE( Near( scene.materials[ 0 ].baseColorFactor[ 0 ], 0.8f ) && Near( scene.materials[ 0 ].baseColorFactor[ 1 ], 0.1f ) && Near( scene.materials[ 0 ].baseColorFactor[ 3 ], 1.0f ) );
        ASSERT_TRUE( ALPHAMODE_OPAQUE == scene.materials[ 0 ].alphaMode && !scene.materials[ 0 ].doubleSided && !scene.materials[ 0 ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( ALPHAMODE_BLEND == scene.materials[ 1 ].alphaMode && Near( scene.materials[ 1 ].baseColorFactor[ 3 ], 0.4f ) && scene.materials[ 1 ].doubleSided );
        ASSERT_TRUE( 0.0f == scene.materials[ 0 ].metallicFactor && Near( scene.materials[ 0 ].roughnessFactor, 1.0f ) );

        // the textures: the file next to the .max file, and the nearest file of that name in the pack
        REQUIRE( 2 == scene.textures.size() );
        ASSERT_TRUE( scene.materials[ 1 ].baseColorTexture.IsUsed() && scene.materials[ 2 ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( "work/materials/glass.tif" == scene.textures[ scene.materials[ 1 ].baseColorTexture.textureIndex ].sources[ 0 ] );
        const CORE::CString woodPath = scene.textures[ scene.materials[ 2 ].baseColorTexture.textureIndex ].sources[ 0 ];
        ASSERT_TRUE( "work/materials/textures/wood.tif" == woodPath || "work/materials/other/wood.tif" == woodPath );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == scene.textures[ 0 ].usage && 0 == scene.materials[ 1 ].baseColorTexture.texCoord && !scene.materials[ 1 ].baseColorTexture.hasTransform );
        bool dependsOnGlass = false;
        for ( size_t d=0; d<scene.dependencies.size(); ++d )
            dependsOnGlass = dependsOnGlass || "work/materials/glass.tif" == scene.dependencies[ d ];
        ASSERT_TRUE( dependsOnGlass );
        bool referencesGlass = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
            referencesGlass = referencesGlass || ( scene.references[ r ].IsResolved() && "work/materials/glass.tif" == scene.references[ r ].target && CAssetReference::KindUsesTexture == scene.references[ r ].kind );
        ASSERT_TRUE( referencesGlass );

        // the sub meshes: the quads with id 0 and 1 and the triangle with id 4, which wraps to the second sub material (id 4 % 3 = 1)
        REQUIRE( 1 == scene.meshes.size() && 2 == scene.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 0 == scene.meshes[ 0 ].subMeshes[ 0 ].materialIndex && 2 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
        ASSERT_TRUE( 1 == scene.meshes[ 0 ].subMeshes[ 1 ].materialIndex && 3 == scene.meshes[ 0 ].subMeshes[ 1 ].GetTriangleCount() );

        // a single Standard material on the node: no ids
        CTestMaxBuilder single;
        const Int32 singleRoot = single.AddRoot();
        const Int32 only = single.AddStandardMaterial( "Only", red, 1.0f, false, -1 );
        single.AddNode( "Single", singleRoot, -1, single.AddEditablePoly( MakeTwoQuads( 1, 1, 7, 9 ) ), only );
        MakeWorkFolder( "singlemat" );
        CAssetScene singleScene;
        CConversionReport singleReport;
        REQUIRE( ImportBuilt( single, "singlemat", singleScene, singleReport ) );
        REQUIRE( 1 == singleScene.materials.size() && 1 == singleScene.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 0 == singleScene.meshes[ 0 ].subMeshes[ 0 ].materialIndex && 4 == singleScene.meshes[ 0 ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPlacementAndMissingTextures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Textures: the map channel selects the texture coordinate set, offset, tiling and angle of the Placement become the texture transform; a bitmap whose file "
                           "is not in the pack, or that has no asset record, is reported and leaves its slot empty" )
    try
    {
        const CORE::CString folder = "placement";
        MakeWorkFolder( folder );
        WriteWorkFile( folder + "/tiles.tif", "TIFF", 4 );

        CTestMaxBuilder builder;
        UInt8 tilesId[ 16 ];
        UInt8 missingId[ 16 ];
        UInt8 noRecordId[ 16 ];
        CTestMaxBuilder::MakeIdentifier( 21, tilesId );
        CTestMaxBuilder::MakeIdentifier( 22, missingId );
        CTestMaxBuilder::MakeIdentifier( 23, noRecordId );
        builder.AddAssetRecord( tilesId, "tiles.tif", "" );
        builder.AddAssetRecord( missingId, "D:\\gone\\nowhere.tif", "C:\\gone\\nowhere.tif" );

        CTestMaxPlacementSpec moved;
        moved.channel = 2;
        moved.offsetU = 0.5f;
        moved.offsetV = 0.25f;
        moved.tilingU = 2.0f;
        moved.tilingV = 3.0f;
        moved.angle = 0.5f;
        const CTestMaxPlacementSpec plain;
        const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
        const Int32 tiled = builder.AddStandardMaterial( "Tiled", grey, 1.0f, false, builder.AddBitmap( tilesId, moved ) );
        const Int32 missing = builder.AddStandardMaterial( "Missing", grey, 1.0f, false, builder.AddBitmap( missingId, plain ) );
        const Int32 noRecord = builder.AddStandardMaterial( "NoRecord", grey, 1.0f, false, builder.AddBitmap( noRecordId, plain ) );
        vector< Int32 > ids;
        ids.push_back( 0 );
        ids.push_back( 1 );
        ids.push_back( 2 );
        vector< Int32 > subs;
        subs.push_back( tiled );
        subs.push_back( missing );
        subs.push_back( noRecord );
        const Int32 multi = builder.AddMultiMaterial( "Set", ids, subs );
        const Int32 root = builder.AddRoot();
        builder.AddNode( "Nodes", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 1 ) ), multi );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, folder, scene, report ) );
        REQUIRE( 3 == scene.materials.size() && 1 == scene.textures.size() );

        const CAssetTextureReference& reference = scene.materials[ 0 ].baseColorTexture;
        ASSERT_TRUE( reference.IsUsed() && 1 == reference.texCoord && reference.hasTransform );
        ASSERT_TRUE( Near( reference.offset[ 0 ], 0.5f ) && Near( reference.offset[ 1 ], -0.25f ) && Near( reference.tiling[ 0 ], 2.0f ) && Near( reference.tiling[ 1 ], 3.0f ) && Near( reference.rotation, -0.5f ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "Placement" ) );

        ASSERT_FALSE( scene.materials[ 1 ].baseColorTexture.IsUsed() || scene.materials[ 2 ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "nowhere.tif is not in the pack" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "no file in the asset records" ) );
        bool unresolved = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
            unresolved = unresolved || ( !scene.references[ r ].IsResolved() && "D:\\gone\\nowhere.tif" == scene.references[ r ].via );
        ASSERT_TRUE( unresolved );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestObjectOffsetAndInstances( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Nodes: the object offset of a node moves the vertices of its mesh and not its children; nodes with the same object and material share one mesh" )
    try
    {
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        const Int32 poly = builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) );
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
        const Float32 away[ 3 ] = { 5.0f, 0.0f, -2.0f };
        builder.AddNode( "First", root, builder.AddTransformController( zero, zero, one, false ), poly, -1 );
        builder.AddNode( "Second", root, builder.AddTransformController( away, zero, one, false ), poly, -1 );
        const Int32 shifted = builder.AddNode( "Shifted", root, -1, poly, -1 );
        builder.SetNodeOffsetPosition( shifted, away );

        MakeWorkFolder( "offset" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "offset", scene, report ) );
        REQUIRE( 3 == scene.nodes.size() );
        // the first two share a mesh, the third has an own mesh with moved vertices
        REQUIRE( 2 == scene.meshes.size() );
        ASSERT_TRUE( 0 == scene.nodes[ 0 ].mesh && 0 == scene.nodes[ 1 ].mesh && 1 == scene.nodes[ 2 ].mesh );
        ASSERT_TRUE( Near( scene.nodes[ 1 ].transform.position.x, 5.0f ) && Near( scene.nodes[ 2 ].transform.position.x, 0.0f ) );
        ASSERT_TRUE( FindVertex( scene.meshes[ 0 ].subMeshes[ 0 ], 0, 0, 0 ) >= 0 );
        ASSERT_TRUE( FindVertex( scene.meshes[ 1 ].subMeshes[ 0 ], 5, 0, -2 ) >= 0 && FindVertex( scene.meshes[ 1 ].subMeshes[ 0 ], 0, 0, 0 ) < 0 );
        ASSERT_TRUE( FindVertex( scene.meshes[ 1 ].subMeshes[ 0 ], 7, 1, -1 ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestReportedContent( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Report: what is not converted is named with the reason (other geometry, cameras, lights, modifiers, other material classes, animation keys, other streams), "
                           "the base object of a derived object is converted" )
    try
    {
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
        const Float32 keyed[ 3 ] = { 6.0f, 0.0f, 0.0f };

        builder.AddNode( "Mesh", root, -1, builder.AddOtherObject( "Teapot", SuperClassGeometry, 0x12 ), -1 );
        builder.AddNode( "Sphere", root, -1, builder.AddOtherObject( "Sphere", SuperClassGeometry, 0x11 ), -1 );
        builder.AddNode( "Eye", root, -1, builder.AddOtherObject( "Target Camera", SuperClassCamera, 0x1001 ), -1 );
        builder.AddNode( "Lamp", root, -1, builder.AddOtherObject( "Omni Light", SuperClassLight, 0x1002 ), -1 );
        builder.AddNode( "Spline", root, -1, builder.AddOtherObject( "Line", SuperClassShape, 0x1003 ), -1 );
        builder.AddNode( "Dummy", root, -1, builder.AddOtherObject( "Dummy", SuperClassHelper, 0x1004 ), -1 );
        builder.AddNode( "Skinned", root, builder.AddTransformController( keyed, zero, one, true ), builder.AddDerivedObject( builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), "Skin" ), -1 );
        const Int32 physical = builder.AddOtherObject( "Physical Material", SuperClassMaterial, 0x3D6F5F94 );
        builder.AddNode( "Shiny", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), physical );

        MakeWorkFolder( "reported" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "reported", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 8 == scene.nodes.size() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "geometry of the class \"Teapot\"" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "geometry of the class \"Sphere\"" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "\"Target Camera\"" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "\"Omni Light\"" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "\"Line\"" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "\"Dummy\"" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "modifier \"Skin\" is not evaluated" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "material class \"Physical Material\" is not converted" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "animation keys of a Bezier Float controller are not read" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Config, VideoPostQueue" ) );

        // the skinned node has its base mesh and the fixed value of the keyed axis; the shiny one has a mesh with the default material
        REQUIRE( 2 == scene.meshes.size() && 1 == scene.materials.size() );
        ASSERT_TRUE( "Skinned" == scene.nodes[ 6 ].name && scene.nodes[ 6 ].mesh >= 0 && Near( scene.nodes[ 6 ].transform.position.x, 6.0f ) );
        ASSERT_TRUE( "Shiny" == scene.nodes[ 7 ].name && scene.nodes[ 7 ].mesh >= 0 && 0 == scene.meshes[ scene.nodes[ 7 ].mesh ].subMeshes[ 0 ].materialIndex );
        ASSERT_TRUE( Near( scene.materials[ 0 ].baseColorFactor[ 0 ], 1.0f ) && "Physical Material" == scene.materials[ 0 ].source.shaderName );
        ASSERT_TRUE( scene.nodes[ 0 ].mesh < 0 && scene.nodes[ 2 ].mesh < 0 && scene.nodes[ 5 ].mesh < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDamagedFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Damaged files: a file that is no compound file, a compound file without the Scene or ClassDirectory3 stream, and a Scene that is cut off are errors with a reason; "
                           "damaged asset records and a missing FileAssetMetaData3 stream give a warning and the rest is converted; a polygon with a vertex that is not there leaves its node without a mesh" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "max", importer ) );

        // not a compound file
        {
            MakeWorkFolder( "notcfb" );
            const char* const bytes = "this is not a compound file at all, only text that is long enough to look like a header block";
            REQUIRE( WriteWorkFile( "notcfb/model.max", bytes, (UInt32) strlen( bytes ) ) );
            CAssetPackContext context;
            REQUIRE( OpenPackContext( context, "work/notcfb", "work/notcfb_inter" ) );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( importer->Import( "work/notcfb/model.max", context, scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 && 0 == scene.nodes.size() );
        }

        const CTestMaxBuilder::EDamage damages[ 3 ] = { CTestMaxBuilder::DAMAGE_NO_SCENE, CTestMaxBuilder::DAMAGE_NO_CLASSES, CTestMaxBuilder::DAMAGE_SCENE_TRUNCATED };
        for ( UInt32 d=0; d<3; ++d )
        {
            CTestMaxBuilder builder;
            const Int32 root = builder.AddRoot();
            builder.AddNode( "Box", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
            const CORE::CString folder = "damaged" + CORE::UInt32ToString( d );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBuilt( builder, folder, scene, report, damages[ d ] ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 && 0 == scene.meshes.size() );
            if ( 2 == d )
                ASSERT_TRUE( CountReportItems( report, REPORTITEM_ERROR, "Scene" ) >= 1 );
        }

        // the asset records are damaged or missing: a warning, the mesh is converted
        const CTestMaxBuilder::EDamage assetDamages[ 2 ] = { CTestMaxBuilder::DAMAGE_ASSETS_TRUNCATED, CTestMaxBuilder::DAMAGE_NO_ASSETS };
        for ( UInt32 d=0; d<2; ++d )
        {
            CTestMaxBuilder builder;
            UInt8 first[ 16 ];
            UInt8 second[ 16 ];
            CTestMaxBuilder::MakeIdentifier( 31, first );
            CTestMaxBuilder::MakeIdentifier( 32, second );
            builder.AddAssetRecord( first, "a.tif", "C:\\a\\a.tif" );
            builder.AddAssetRecord( second, "b.tif", "C:\\a\\b.tif" );
            const Int32 root = builder.AddRoot();
            builder.AddNode( "Box", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
            const CORE::CString folder = "assets" + CORE::UInt32ToString( d );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report, assetDamages[ d ] ) );
            ASSERT_TRUE( 1 == scene.meshes.size() && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, 0 == d ? "ends inside a record" : "no FileAssetMetaData3 stream" ) );
        }

        // a polygon that uses a vertex that is not there
        {
            CTestMaxPolySpec spec = MakeTwoQuads( 1, 1, 0, 0 );
            spec.polygons[ 1 ][ 2 ] = 90;
            CTestMaxBuilder builder;
            const Int32 root = builder.AddRoot();
            builder.AddNode( "Broken", root, -1, builder.AddEditablePoly( spec ), -1 );
            builder.AddNode( "Fine", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
            MakeWorkFolder( "brokenpoly" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "brokenpoly", scene, report ) );
            REQUIRE( 2 == scene.nodes.size() && 1 == scene.meshes.size() );
            ASSERT_TRUE( scene.nodes[ 0 ].mesh < 0 && scene.nodes[ 1 ].mesh >= 0 );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "vertex 90" ) );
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
TestRepeatedImports( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Repeated imports: the same file imported twice, and two files imported one inside the other's scope, give the same result and give the same result each time" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "max", importer ) );
        CTestMaxBuilder builder;
        const Int32 root = builder.AddRoot();
        builder.AddNode( "Box", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
        MakeWorkFolder( "repeat/sub" );
        REQUIRE( builder.BuildToFile( WorkDiskPath( "repeat/sub/one.max" ), CTestMaxBuilder::DAMAGE_NONE ) );
        REQUIRE( builder.BuildToFile( WorkDiskPath( "repeat/two.max" ), CTestMaxBuilder::DAMAGE_NONE ) );
        CAssetPackContext context;
        REQUIRE( OpenPackContext( context, "work/repeat", "work/repeat_inter" ) );

        for ( UInt32 i=0; i<3; ++i )
        {
            CAssetScene sceneA;
            CAssetScene sceneB;
            CConversionReport reportA;
            CConversionReport reportB;
            ASSERT_TRUE( importer->Import( "work/repeat/sub/one.max", context, sceneA, reportA ) );
            ASSERT_TRUE( importer->Import( "work/repeat/two.max", context, sceneB, reportB ) );
            ASSERT_TRUE( 1 == sceneA.meshes.size() && 1 == sceneB.meshes.size() && sceneA.meshes[ 0 ].GetTriangleCount() == sceneB.meshes[ 0 ].GetTriangleCount() );
            ASSERT_TRUE( "one" == sceneA.name && "two" == sceneB.name );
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
TestSceneRootVersions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene versions: the chunk that holds the objects has a different identifier per version of the program that saved the file; every identifier that is read gives the same scene, "
                           "any other identifier is refused with the identifiers found and the ones that are read" )
    try
    {
        const UInt16 known[] = { 0x2011, 0x2013, 0x2017, 0x2019, 0x2020, 0x2021, 0x2022, 0x2023, 0x2029 };
        for ( UInt32 k=0; k<sizeof( known ) / sizeof( known[ 0 ] ); ++k )
        {
            CTestMaxBuilder builder;
            builder.SetObjectListId( known[ k ] );
            const Int32 root = builder.AddRoot();
            const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            builder.AddNode( "Plate", root, builder.AddTransformController( zero, zero, one, false ), builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
            const CORE::CString folder = "root" + CORE::UInt32ToString( k );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            REQUIRE( 1 == scene.nodes.size() && 1 == scene.meshes.size() );
            ASSERT_TRUE( "Plate" == scene.nodes[ 0 ].name && 4 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
        }

        const UInt16 unknown[] = { 0x2003, 0x2012 };
        for ( UInt32 u=0; u<sizeof( unknown ) / sizeof( unknown[ 0 ] ); ++u )
        {
            CTestMaxBuilder builder;
            builder.SetObjectListId( unknown[ u ] );
            const Int32 root = builder.AddRoot();
            builder.AddNode( "Plate", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
            const CORE::CString folder = "unknownroot" + CORE::UInt32ToString( u );
            MakeWorkFolder( folder );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == scene.nodes.size() );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, 0 == u ? "the top chunks are 0x2003" : "the top chunks are 0x2012" ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, "0x2011, 0x2013, 0x2017, 0x2019, 0x2020, 0x2021, 0x2022, 0x2023 or 0x2029" ) );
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
TestGzipStreams( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gzip streams: a Scene and ClassDirectory3 stream that are gzip wrapped (any scene version, with materials and a bitmap through FileAssetMetaData2) give the same result as plain streams; "
                           "a wrapped stream that is cut off is an error that names the stream" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CTestMaxBuilder builder;
            builder.SetGzipStreams( 1 == variant );
            builder.SetAssetRecordVersion2( 1 == variant );
            builder.SetObjectListId( 1 == variant ? 0x2013 : 0x2029 );
            const CORE::CString folder = "gzip" + CORE::UInt32ToString( variant );
            MakeWorkFolder( folder );
            WriteWorkFile( folder + "/skin.tif", "TIFF", 4 );
            UInt8 skinId[ 16 ];
            CTestMaxBuilder::MakeIdentifier( 41, skinId );
            builder.AddAssetRecord( skinId, "skin.tif", "C:\\art\\skin.tif" );
            const CTestMaxPlacementSpec plain;
            const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
            const Int32 material = builder.AddStandardMaterial( "Skin", grey, 1.0f, false, builder.AddBitmap( skinId, plain ) );
            const Int32 root = builder.AddRoot();
            builder.AddNode( "Body", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), material );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            REQUIRE( 1 == scene.nodes.size() && 1 == scene.meshes.size() && 1 == scene.materials.size() && 1 == scene.textures.size() );
            ASSERT_TRUE( "Body" == scene.nodes[ 0 ].name && "Skin" == scene.materials[ 0 ].name && scene.materials[ 0 ].baseColorTexture.IsUsed() );
            ASSERT_TRUE( 4 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
        }

        CTestMaxBuilder builder;
        builder.SetGzipStreams( true );
        const Int32 root = builder.AddRoot();
        builder.AddNode( "Body", root, -1, builder.AddEditablePoly( MakeTwoQuads( 1, 1, 0, 0 ) ), -1 );
        MakeWorkFolder( "gzipcut" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_FALSE( ImportBuilt( builder, "gzipcut", scene, report, CTestMaxBuilder::DAMAGE_GZIP_CUT ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, "the stream Scene: the gzip wrapping of the stream cannot be decoded" ) && 0 == scene.nodes.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformMaxImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginMAX.Import" );

    TestPluginEntry();
    TestMeshAndNormals();
    TestEditableMesh();
    TestEditableMeshChannels();
    TestEditableMeshNormals();
    TestEditableMeshDamage();
    TestPolygonsAndMaterialIds();
    TestHierarchy();
    TestMaterials();
    TestPlacementAndMissingTextures();
    TestObjectOffsetAndInstances();
    TestReportedContent();
    TestDamagedFiles();
    TestRepeatedImports();
    TestSceneRootVersions();
    TestGzipStreams();
}

/*-------------------------------------------------------------------------*/
