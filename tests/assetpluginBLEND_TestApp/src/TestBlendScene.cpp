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

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetNormaliser.h"
#include "AssetConverterLib_CAssetSceneSummary.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "TestBlendSupport.h"
#include "TestBlendWriter.h"
#include "TestBlendHelpers.h"
#include "TestBlendScene.h"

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
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

const Float32 QuarterTurn = 1.57079633f;

/** Where the node puts the point, in the space of the file */
MATH::TFloat32Point3D
WorldPoint( const CAssetScene& scene, Int32 node, Float32 x, Float32 y, Float32 z )
{
    return scene.GetWorldMatrix( (UInt32) node ) * MATH::TFloat32Point3D( x, y, z );
}

bool
IsAt( const MATH::TFloat32Point3D& point, Float32 x, Float32 y, Float32 z )
{
    const bool isAt = Near( point.x, x, 1e-4f ) && Near( point.y, y, 1e-4f ) && Near( point.z, z, 1e-4f );
    if ( !isAt )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The point is at (" << point.x << ", " << point.y << ", " << point.z << "), expected (" << x << ", " << y << ", " << z << ")" );
    return isAt;
}

void
Place( CTestBlendBuilder& builder, UInt64 object, Float32 lx, Float32 ly, Float32 lz, Int32 mode, Float32 r0, Float32 r1, Float32 r2, Float32 r3, Float32 sx, Float32 sy, Float32 sz )
{
    const Float32 location[ 3 ] = { lx, ly, lz };
    const Float32 rotation[ 4 ] = { r0, r1, r2, r3 };
    const Float32 scale[ 3 ] = { sx, sy, sz };
    builder.PlaceObject( object, location, rotation, mode, scale );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestBlendImporterRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer \"blend\" is registered with its version, takes .blend files only and declares the file kinds of the backups" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "blend", importer ) );
        ASSERT_TRUE( 2 == importer->GetVersion() );
        CAssetPackContext context;
        ASSERT_TRUE( importer->CanImport( "pack/model.blend", context ) && importer->CanImport( "pack/MODEL.BLEND", context ) );
        ASSERT_FALSE( importer->CanImport( "pack/model.blend1", context ) || importer->CanImport( "pack/model.fbx", context ) || importer->CanImport( "pack/model", context ) );

        TAssetFileKindVector declared;
        importer->GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:test" );
        ASSERT_TRUE( ASSETKIND_MODEL == kinds.GetKindOfPath( "a.blend" ) );
        ASSERT_TRUE( ASSETKIND_MODEL != kinds.GetKindOfPath( "a.blend1" ) && ASSETKIND_MODEL != kinds.GetKindOfPath( "a.blend2" ) );

        // the defaults of the settings and the post-processors
        CORE::CDataNode settings;
        importer->GetDefaultSettings( settings );
        const CORE::CDataNode* own = settings.FindChild( "blend" );
        REQUIRE( GUCEF_NULL != own );
        ASSERT_TRUE( !own->GetAttributeValue( "exportHiddenObjects" ).AsBool( true, true ) && own->GetAttributeValue( "evaluateModifiers" ).AsBool( false, true ) && 0 == own->GetAttributeValue( "subdivisionLevelsCap" ).AsInt32( 1, true ) );
        CORE::CString::StringVector processors;
        importer->GetDefaultPostProcessors( processors );
        REQUIRE( 4 == processors.size() );
        ASSERT_TRUE( "NameHints" == processors[ 0 ] && "GenerateTangents" == processors[ 1 ] && "PruneEmptyNodes" == processors[ 2 ] && "MergeIdenticalMaterials" == processors[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendTransforms( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Transforms: location, scale, Euler orders and quaternions of an object become its node transform, a parent inverse is part of the local transform" )
    try
    {
        CTestBlendOptions options;
        CTestBlendBuilder builder( options );
        const UInt64 mesh = builder.AddMesh( "M", CTestMeshData::Cube() );
        TAddressVector objects;
        const char* const names[ 6 ] = { "Xyz", "Zyx", "Xzy", "Quat", "Placed", "Combined" };
        for ( UInt32 n=0; n<6; ++n )
            objects.push_back( builder.AddObject( names[ n ], 1, mesh, 0 ) );
        Place( builder, objects[ 0 ], 0, 0, 0, 1, QuarterTurn, QuarterTurn, 0, 0, 1, 1, 1 );
        Place( builder, objects[ 1 ], 0, 0, 0, 6, QuarterTurn, QuarterTurn, 0, 0, 1, 1, 1 );
        Place( builder, objects[ 2 ], 0, 0, 0, 2, QuarterTurn, QuarterTurn, QuarterTurn, 0, 1, 1, 1 );
        Place( builder, objects[ 3 ], 0, 0, 0, 0, 0.70710678f, 0, 0, 0.70710678f, 1, 1, 1 );
        Place( builder, objects[ 4 ], 1, 2, 3, 1, 0, 0, 0, 0, 1, 2, 3 );
        Place( builder, objects[ 5 ], 1, 2, 3, 1, QuarterTurn, QuarterTurn, 0, 0, 1, 2, 3 );
        CORE::CDynamicBuffer bytes;
        FinishScene( builder, objects, bytes );

        MakeWorkFolder( "transforms" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( WriteAndImport( "transforms", bytes, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_APPROXIMATION ) );
        REQUIRE( 6 == scene.nodes.size() );
        // the rotation of the Euler order XYZ turns X first, then Y: Z goes to -Y
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Xyz" ), 0, 0, 1 ), 0, -1, 0 ) );
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Zyx" ), 0, 0, 1 ), 1, 0, 0 ) );
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Xzy" ), 0, 0, 1 ), 0, 0, -1 ) );
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Quat" ), 1, 0, 0 ), 0, 1, 0 ) );
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Placed" ), 1, 1, 1 ), 2, 4, 6 ) );
        ASSERT_TRUE( IsAt( WorldPoint( scene, scene.FindNode( "Combined" ), 0, 0, 1 ), 1, -1, 3 ) );
        // one mesh serves the 6 objects
        ASSERT_TRUE( 1 == scene.meshes.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendParents( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Parents: the node of a child hangs below the node of its parent with the parent inverse in its local transform; a parent outside the view layer is an empty node" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            CTestBlendOptions options;
            CTestBlendBuilder builder( options );
            const UInt64 mesh = builder.AddMesh( "M", CTestMeshData::Cube() );
            const UInt64 parent = builder.AddObject( "Parent", 0, 0, 0 );
            const UInt64 child = builder.AddObject( "Child", 1, mesh, parent );
            Place( builder, parent, 10, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1 );
            Place( builder, child, 1, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1 );
            if ( 1 == variant )
            {
                const Float32 inverse[ 16 ] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, -10,0,0,1 };
                builder.SetParentInverse( child, inverse );
            }
            TAddressVector objects;
            if ( 2 != variant )
                objects.push_back( parent );
            objects.push_back( child );
            CORE::CDynamicBuffer bytes;
            FinishScene( builder, objects, bytes );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBlendBytes( "parents" + CORE::UInt32ToString( variant ), "scene.blend", bytes, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            REQUIRE( 2 == scene.nodes.size() && 1 == scene.rootNodes.size() );
            const Int32 parentNode = scene.FindNode( "Parent" );
            const Int32 childNode = scene.FindNode( "Child" );
            REQUIRE( parentNode >= 0 && childNode >= 0 );
            ASSERT_TRUE( scene.nodes[ (size_t) childNode ].parent == parentNode && scene.rootNodes[ 0 ] == (UInt32) parentNode );
            ASSERT_TRUE( scene.nodes[ (size_t) childNode ].mesh >= 0 && scene.nodes[ (size_t) parentNode ].mesh < 0 );
            // the world position of the child: 10 + 1, or 1 when the parent inverse takes the parent's place out
            ASSERT_TRUE( IsAt( WorldPoint( scene, childNode, 0, 0, 0 ), 1 == variant ? 1.0f : 11.0f, 0, 0 ) );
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
TestBlendUnitsAndNormalisation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Units: the scale of the unit settings is the units per metre, the source is Z up and Y forward, and the normalised scene is metres with Y up that glTF can export" )
    try
    {
        CTestBlendOptions options;
        CTestBlendBuilder builder( options );
        const UInt64 mesh = builder.AddMesh( "M", CTestMeshData::Cube() );
        const UInt64 object = builder.AddObject( "Box", 1, mesh, 0 );
        Place( builder, object, 1, 2, 3, 1, 0, 0, 0, 0, 1, 1, 1 );
        TAddressVector objects;
        objects.push_back( object );
        CORE::CDynamicBuffer bytes;
        FinishScene( builder, objects, bytes, 0.01f );

        MakeWorkFolder( "units" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( WriteAndImport( "units", bytes, scene, report ) );
        ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 100.0f, 1e-3f ) );
        ASSERT_TRUE( MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, scene.coordinateSystem.GetUnitsPerMetre() ) == scene.coordinateSystem );
        ASSERT_TRUE( NORMALMAPCONVENTION_OPENGL == scene.normalMapConvention );

        scene.name = "unitsbox";
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( scene.coordinateSystem == MATH::CCoordinateSystem::GucefDefault() );
        CAssetSceneSummary summary;
        summary.Compute( scene );
        REQUIRE( summary.hasBounds );
        // a cube of one unit of 1 cm, 3 cm up
        for ( UInt32 axis=0; axis<3; ++axis )
            ASSERT_TRUE( Near( summary.boundsMax[ axis ] - summary.boundsMin[ axis ], 0.01f, 1e-5f ) );
        ASSERT_TRUE( Near( ( summary.boundsMax[ 1 ] + summary.boundsMin[ 1 ] ) * 0.5f, 0.03f, 1e-5f ) );
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        bool isWindingKept = true;
        for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
        {
            const UInt32 a = subMesh.indices[ t*3 ], b = subMesh.indices[ t*3+1 ], c = subMesh.indices[ t*3+2 ];
            const Float32* pa = &subMesh.positions[ a*3 ]; const Float32* pb = &subMesh.positions[ b*3 ]; const Float32* pc = &subMesh.positions[ c*3 ];
            const Float32 e1[ 3 ] = { pb[ 0 ] - pa[ 0 ], pb[ 1 ] - pa[ 1 ], pb[ 2 ] - pa[ 2 ] };
            const Float32 e2[ 3 ] = { pc[ 0 ] - pa[ 0 ], pc[ 1 ] - pa[ 1 ], pc[ 2 ] - pa[ 2 ] };
            const Float32 cross[ 3 ] = { e1[ 1 ]*e2[ 2 ] - e1[ 2 ]*e2[ 1 ], e1[ 2 ]*e2[ 0 ] - e1[ 0 ]*e2[ 2 ], e1[ 0 ]*e2[ 1 ] - e1[ 1 ]*e2[ 0 ] };
            isWindingKept = isWindingKept && cross[ 0 ] * subMesh.normals[ a*3 ] + cross[ 1 ] * subMesh.normals[ a*3+1 ] + cross[ 2 ] * subMesh.normals[ a*3+2 ] > 0.0f;
        }
        ASSERT_TRUE( isWindingKept );

        // the glTF of it reads back with the same triangles
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        CAssetPluginRegistry& registry = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        REQUIRE( registry.TryGetImporter( "gltf", importer ) && registry.TryGetExporter( "gltf", exporter ) );
        MakeWorkFolder( "exported" );
        CConversionReport exportReport;
        REQUIRE( exporter->Export( scene, "work/exported", exportReport ) );
        CAssetPackContext context;
        REQUIRE( OpenPackContext( context, "work/exported", "work/exported/inter" ) );
        CAssetScene reread;
        CConversionReport rereadReport;
        REQUIRE( importer->Import( "work/exported/unitsbox.gltf", context, reread, rereadReport ) );
        REQUIRE( 1 == reread.meshes.size() && 1 == reread.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 12 == reread.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() && 24 == reread.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendMaterialsAndImages( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: the base colour, metallic and roughness of the Principled BSDF, an image that is packed in the file or on disk, and what is missing" )
    try
    {
        MakeWorkFolder( "materials" );
        ASSERT_TRUE( WriteTestPng( "work/materials/tex/ext.png", 4, 4, 0, 255, 0, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/materials/packed_source.png", 4, 4, 255, 0, 0, 255 ) );
        CORE::CDynamicBuffer png;
        REQUIRE( ReadVfsBytes( "work/materials/packed_source.png", png ) && png.GetDataSize() > 8 );
        const UInt8* pngBytes = static_cast< const UInt8* >( png.GetConstBufferPtr() );
        const GUCEF::vector< UInt8 > pngContent( pngBytes, pngBytes + png.GetDataSize() );

        CTestBlendOptions options;
        CTestBlendBuilder builder( options );
        const UInt64 packedImage = builder.AddImage( "Packed", "//textures\\inside", &pngContent );
        const UInt64 externalImage = builder.AddImage( "External", "//tex/ext.png", GUCEF_NULL );
        const UInt64 lostImage = builder.AddImage( "Lost", "//tex/gone.png", GUCEF_NULL );
        const UInt64 painted = builder.AddMaterial( "Painted", 0.5f, 0.25f, 1.0f, packedImage, true );
        const UInt64 outside = builder.AddMaterial( "Outside", 0.1f, 0.2f, 0.3f, externalImage, true );
        const UInt64 missing = builder.AddMaterial( "Missing", 0.9f, 0.8f, 0.7f, lostImage, true );
        const UInt64 plain = builder.AddMaterial( "Plain", 0.1f, 0.2f, 0.3f );
        const char* const names[ 4 ] = { "A", "B", "C", "D" };
        const UInt64 materials[ 4 ] = { painted, outside, missing, plain };
        TAddressVector objects;
        for ( UInt32 m=0; m<4; ++m )
        {
            TAddressVector slot;
            slot.push_back( materials[ m ] );
            objects.push_back( builder.AddObject( names[ m ], 1, builder.AddMesh( CORE::CString( "Mesh" ) + names[ m ], CTestMeshData::Cube(), slot ), 0 ) );
        }
        CORE::CDynamicBuffer bytes;
        FinishScene( builder, objects, bytes );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( WriteAndImport( "materials", bytes, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 4 == scene.materials.size() );

        const Int32 paintedIndex = MaterialOfNode( scene, scene.FindNode( "A" ) );
        const Int32 outsideIndex = MaterialOfNode( scene, scene.FindNode( "B" ) );
        const Int32 missingIndex = MaterialOfNode( scene, scene.FindNode( "C" ) );
        const Int32 plainIndex = MaterialOfNode( scene, scene.FindNode( "D" ) );
        REQUIRE( paintedIndex >= 0 && outsideIndex >= 0 && missingIndex >= 0 && plainIndex >= 0 );

        const CAssetMaterial& paintedMaterial = scene.materials[ (size_t) paintedIndex ];
        ASSERT_TRUE( "Painted" == paintedMaterial.name );
        // the colour of the socket is replaced by the image, so the factor that multiplies the image is the tint, which is white
        ASSERT_TRUE( Near( paintedMaterial.baseColorFactor[ 0 ], 1.0f ) && Near( paintedMaterial.baseColorFactor[ 1 ], 1.0f ) && Near( paintedMaterial.baseColorFactor[ 2 ], 1.0f ) );
        ASSERT_TRUE( Near( paintedMaterial.metallicFactor, 0.25f ) && Near( paintedMaterial.roughnessFactor, 0.75f ) );
        REQUIRE( paintedMaterial.baseColorTexture.IsUsed() );
        const CORE::CString packedPath = scene.textures[ paintedMaterial.baseColorTexture.textureIndex ].sources[ 0 ];
        // the pixels are written next to the intermediate files, with the type found from their content
        ASSERT_TRUE( packedPath.HasSubstr( "/embedded/" ) >= 0 && packedPath.HasSubstr( ".png" ) >= 0 );
        CORE::CDynamicBuffer extracted;
        REQUIRE( ReadVfsBytes( packedPath, extracted ) );
        ASSERT_TRUE( extracted.GetDataSize() == png.GetDataSize() && 0 == memcmp( extracted.GetConstBufferPtr(), png.GetConstBufferPtr(), png.GetDataSize() ) );

        const CAssetMaterial& outsideMaterial = scene.materials[ (size_t) outsideIndex ];
        REQUIRE( outsideMaterial.baseColorTexture.IsUsed() );
        ASSERT_TRUE( "work/materials/tex/ext.png" == scene.textures[ outsideMaterial.baseColorTexture.textureIndex ].sources[ 0 ] );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == scene.textures[ outsideMaterial.baseColorTexture.textureIndex ].usage );

        ASSERT_FALSE( scene.materials[ (size_t) missingIndex ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( Near( scene.materials[ (size_t) missingIndex ].baseColorFactor[ 0 ], 0.9f ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_WARNING ) >= 1 );

        const CAssetMaterial& plainMaterial = scene.materials[ (size_t) plainIndex ];
        ASSERT_TRUE( Near( plainMaterial.baseColorFactor[ 0 ], 0.1f ) && Near( plainMaterial.baseColorFactor[ 1 ], 0.2f ) && Near( plainMaterial.baseColorFactor[ 2 ], 0.3f ) && !plainMaterial.baseColorTexture.IsUsed() );

        bool resolved = false, unresolved = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
        {
            if ( scene.references[ r ].IsResolved() )
                resolved = resolved || "work/materials/tex/ext.png" == scene.references[ r ].target;
            else
                unresolved = unresolved || ( CAssetReference::KindUsesTexture == scene.references[ r ].kind && scene.references[ r ].via.HasSubstr( "gone.png" ) >= 0 );
        }
        ASSERT_TRUE( resolved && unresolved );
        bool isDependency = false;
        for ( size_t d=0; d<scene.dependencies.size(); ++d )
            isDependency = isDependency || "work/materials/tex/ext.png" == scene.dependencies[ d ];
        ASSERT_TRUE( isDependency );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendMaterialSlots( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Slots: a slot that the object owns takes the object's material over the mesh's, so one mesh with two such objects is two meshes" )
    try
    {
        CTestBlendOptions options;
        CTestBlendBuilder builder( options );
        const UInt64 red = builder.AddMaterial( "Red", 1, 0, 0 );
        const UInt64 blue = builder.AddMaterial( "Blue", 0, 0, 1 );
        TAddressVector meshMaterial, objectMaterial;
        meshMaterial.push_back( red );
        objectMaterial.push_back( blue );
        const UInt64 mesh = builder.AddMesh( "Shared", CTestMeshData::Cube(), meshMaterial );
        const UInt64 first = builder.AddObject( "First", 1, mesh, 0 );
        const UInt64 second = builder.AddObject( "Second", 1, mesh, 0 );
        const UInt64 third = builder.AddObject( "Third", 1, mesh, 0 );
        builder.SetObjectSlots( second, objectMaterial );
        TAddressVector objects;
        objects.push_back( first );
        objects.push_back( second );
        objects.push_back( third );
        CORE::CDynamicBuffer bytes;
        FinishScene( builder, objects, bytes );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBlendBytes( "slots", "scene.blend", bytes, scene, report ) );
        ASSERT_TRUE( 2 == scene.meshes.size() && 2 == scene.materials.size() );
        const Int32 firstMaterial = MaterialOfNode( scene, scene.FindNode( "First" ) );
        const Int32 secondMaterial = MaterialOfNode( scene, scene.FindNode( "Second" ) );
        const Int32 thirdMaterial = MaterialOfNode( scene, scene.FindNode( "Third" ) );
        REQUIRE( firstMaterial >= 0 && secondMaterial >= 0 );
        ASSERT_TRUE( "Red" == scene.materials[ (size_t) firstMaterial ].name && "Blue" == scene.materials[ (size_t) secondMaterial ].name && firstMaterial == thirdMaterial );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "First" ) ].mesh == scene.nodes[ (size_t) scene.FindNode( "Third" ) ].mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendVisibility( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Visibility: excluded and render-hidden collections and objects, and objects that only are the shape of a bone, are not exported; what is not read is reported" )
    try
    {
        CTestBlendOptions options;
        CTestBlendBuilder builder( options );
        const UInt64 mesh = builder.AddMesh( "M", CTestMeshData::Cube() );
        const UInt64 shown = builder.AddObject( "Shown", 1, mesh, 0 );
        const UInt64 modified = builder.AddObject( "Modified", 1, mesh, 0 );
        const UInt64 hiddenObject = builder.AddObject( "HiddenObject", 1, mesh, 0 );
        const UInt64 boneShape = builder.AddObject( "BoneShape", 1, mesh, 0 );
        const UInt64 rig = builder.AddObject( "Rig", 25, 0, 0 );
        const UInt64 camera = builder.AddObject( "Cam", 11, 0, 0 );
        const UInt64 excluded = builder.AddObject( "Excluded", 1, mesh, 0 );
        const UInt64 hiddenByCollection = builder.AddObject( "HiddenByCollection", 1, mesh, 0 );
        builder.SetObjectRestriction( hiddenObject, 1 << 2 );
        builder.SetObjectModifiers( modified, 2 );
        builder.SetBoneShape( rig, boneShape );

        TAddressVector none, visibleObjects, excludedObjects, hiddenObjects, collections, layers;
        visibleObjects.push_back( shown ); visibleObjects.push_back( modified ); visibleObjects.push_back( hiddenObject );
        visibleObjects.push_back( boneShape ); visibleObjects.push_back( rig ); visibleObjects.push_back( camera );
        excludedObjects.push_back( excluded );
        hiddenObjects.push_back( hiddenByCollection );
        const UInt64 visibleCollection = builder.AddCollection( "Visible", visibleObjects, none );
        const UInt64 excludedCollection = builder.AddCollection( "Excluded", excludedObjects, none );
        const UInt64 hiddenCollection = builder.AddCollection( "Hidden", hiddenObjects, none, 1 << 2 );
        collections.push_back( visibleCollection ); collections.push_back( excludedCollection ); collections.push_back( hiddenCollection );
        const UInt64 master = builder.AddCollection( "Master", none, collections );
        layers.push_back( builder.AddLayerCollection( visibleCollection, 0, none ) );
        layers.push_back( builder.AddLayerCollection( excludedCollection, 1 << 4, none ) );
        layers.push_back( builder.AddLayerCollection( hiddenCollection, 0, none ) );
        builder.AddScene( "Scene", master, layers, 1.0f );
        CORE::CDynamicBuffer bytes;
        builder.Write( bytes );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBlendBytes( "visibility", "scene.blend", bytes, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 4 == scene.nodes.size() );
        ASSERT_TRUE( scene.FindNode( "Shown" ) >= 0 && scene.FindNode( "Modified" ) >= 0 && scene.FindNode( "Rig" ) >= 0 && scene.FindNode( "Cam" ) >= 0 );
        ASSERT_TRUE( scene.FindNode( "HiddenObject" ) < 0 && scene.FindNode( "BoneShape" ) < 0 && scene.FindNode( "Excluded" ) < 0 && scene.FindNode( "HiddenByCollection" ) < 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Shown" ) ].mesh >= 0 && scene.nodes[ (size_t) scene.FindNode( "Modified" ) ].mesh >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Rig" ) ].mesh < 0 && scene.nodes[ (size_t) scene.FindNode( "Cam" ) ].mesh < 0 );
        // the camera and the modifiers are reported
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_SKIPPED ) >= 2 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendLegacyScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Legacy scene: a file from before 2.80 keeps its objects in the Base links of the scene; layers the scene does not show and render-hidden objects are left out, the background set adds its objects, a set that loops back is read once" )
    try
    {
        CTestBlendOptions options;
        options.version = 270;
        options.layout = MESHLAYOUT_POLYGON;
        options.hasLegacyScene = true;

        CTestBlendBuilder builder( options );
        const UInt64 material = builder.AddInternalMaterial( "Red", 1.0f, 0.0f, 0.0f, 0.5f, 2 );
        TAddressVector materials;
        materials.push_back( material );
        const UInt64 mesh = builder.AddMesh( "M", CTestMeshData::Cube(), materials );
        const UInt64 shown = builder.AddObject( "Shown", 1, mesh, 0 );
        const UInt64 offLayer = builder.AddObject( "OffLayer", 1, mesh, 0 );
        const UInt64 hiddenObject = builder.AddObject( "HiddenObject", 1, mesh, 0 );
        const UInt64 onTwoLayers = builder.AddObject( "OnTwoLayers", 1, mesh, 0 );
        const UInt64 fromSet = builder.AddObject( "FromSet", 1, mesh, 0 );
        const UInt64 setOffLayer = builder.AddObject( "SetOffLayer", 1, mesh, 0 );
        builder.SetObjectRestriction( hiddenObject, 1 << 2 );
        Place( builder, shown, 1, 2, 3, 0, 0, 0, 0, 0, 1, 1, 1 );

        // the set is a scene of its own that the scene points at; both are written, the scene first
        const UInt64 sceneAddress = builder.File().NewAddress();
        const UInt64 setAddress = builder.File().NewAddress();
        TAddressVector sceneObjects, setObjects;
        GUCEF::vector< UInt32 > sceneLayers, setLayers;
        sceneObjects.push_back( shown );       sceneLayers.push_back( 1 );
        sceneObjects.push_back( offLayer );    sceneLayers.push_back( 1 << 1 );
        sceneObjects.push_back( hiddenObject ); sceneLayers.push_back( 1 );
        sceneObjects.push_back( onTwoLayers ); sceneLayers.push_back( ( 1 << 1 ) | 1 );
        setObjects.push_back( fromSet );       setLayers.push_back( 1 << 4 );
        setObjects.push_back( setOffLayer );   setLayers.push_back( 1 << 5 );
        builder.AddLegacyScene( "Scene", sceneObjects, sceneLayers, 1, setAddress, sceneAddress );
        builder.AddLegacyScene( "Set", setObjects, setLayers, 1 << 4, sceneAddress, setAddress );     // the set points back at the scene
        CORE::CDynamicBuffer bytes;
        builder.Write( bytes );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBlendBytes( "legacyscene", "scene.blend", bytes, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 3 == scene.nodes.size() );
        ASSERT_TRUE( scene.FindNode( "Shown" ) >= 0 && scene.FindNode( "OnTwoLayers" ) >= 0 && scene.FindNode( "FromSet" ) >= 0 );
        ASSERT_TRUE( scene.FindNode( "OffLayer" ) < 0 && scene.FindNode( "HiddenObject" ) < 0 && scene.FindNode( "SetOffLayer" ) < 0 );
        const Int32 shownNode = scene.FindNode( "Shown" );
        REQUIRE( shownNode >= 0 && scene.nodes[ (size_t) shownNode ].mesh >= 0 );
        ASSERT_TRUE( IsAt( WorldPoint( scene, shownNode, 0, 0, 0 ), 1, 2, 3 ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.materials.size() && 0 == MaterialOfNode( scene, shownNode ) );
        ASSERT_TRUE( "Red" == scene.materials[ 0 ].name && Near( scene.materials[ 0 ].baseColorFactor[ 0 ], 1.0f ) && Near( scene.materials[ 0 ].baseColorFactor[ 1 ], 0.0f ) );
        // what a Blender Internal material holds besides its diffuse colour is named
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "2 texture slot(s)" ) && ReportHasItem( report, REPORTITEM_SKIPPED, "alpha of the Blender Internal material" ) );
        REQUIRE( 1 == scene.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 12 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendLinkedLibrary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Library: a linked object is read from the library file next to the file, and a library that is not in the pack is a warning and an unresolved reference" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            const CORE::CString folder = "library" + CORE::UInt32ToString( variant );
            MakeWorkFolder( folder );
            if ( 0 == variant )
            {
                CORE::CDynamicBuffer library;
                MakeBoxBlend( CTestBlendOptions(), CTestMeshData::Cube(), library, "Hero" );
                ASSERT_TRUE( WriteWorkFile( folder + "/lib.blend", library.GetConstBufferPtr(), library.GetDataSize() ) );
            }

            CTestBlendOptions options;
            CTestBlendBuilder builder( options );
            const UInt64 libraryAddress = builder.AddLibrary( "//lib.blend" );
            const UInt64 hero = builder.AddLinkedPlaceholder( "OB", "Hero", libraryAddress );
            const UInt64 local = builder.AddObject( "Local", 0, 0, 0 );
            TAddressVector objects;
            objects.push_back( hero );
            objects.push_back( local );
            CORE::CDynamicBuffer bytes;
            FinishScene( builder, objects, bytes );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( WriteAndImport( folder, bytes, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( scene.FindNode( "Local" ) >= 0 );
            if ( 0 == variant )
            {
                REQUIRE( scene.FindNode( "Hero" ) >= 0 );
                ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Hero" ) ].mesh >= 0 && 1 == scene.meshes.size() && 24 == scene.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );
                bool isReferenced = false;
                for ( size_t r=0; r<scene.references.size(); ++r )
                    isReferenced = isReferenced || ( scene.references[ r ].IsResolved() && ( "work/" + folder + "/lib.blend" ) == scene.references[ r ].target );
                ASSERT_TRUE( isReferenced );
            }
            else
            {
                ASSERT_TRUE( scene.FindNode( "Hero" ) < 0 && 1 == scene.nodes.size() && report.GetItemCount( REPORTITEM_WARNING ) >= 1 );
                bool isUnresolved = false;
                for ( size_t r=0; r<scene.references.size(); ++r )
                    isUnresolved = isUnresolved || !scene.references[ r ].IsResolved();
                ASSERT_TRUE( isUnresolved );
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

void
PerformBlendSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Scene" );

    TestBlendImporterRegistration();
    TestBlendTransforms();
    TestBlendParents();
    TestBlendUnitsAndNormalisation();
    TestBlendMaterialsAndImages();
    TestBlendMaterialSlots();
    TestBlendVisibility();
    TestBlendLegacyScene();
    TestBlendLinkedLibrary();
}

/*-------------------------------------------------------------------------*/
