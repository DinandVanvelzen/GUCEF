/*
 *  assetpluginASSIMP_TestApp: tests of the importer "assimp": synthetic model files of several formats through the importer into the model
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

#include "assimp/Importer.hpp"

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"
#include "assetpluginASSIMP_CAssimpFormats.h"
#include "TestAssimpSupport.h"
#include "TestAssimpWriters.h"
#include "TestAssimpImport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

/*-------------------------------------------------------------------------*/

typedef MATH::TFloat32Transform3D::TPoint TPoint;
typedef MATH::TFloat32Transform3D::TVector TVector;

/*-------------------------------------------------------------------------*/

/** The point of the mesh space of a node as the root of the scene sees it */
static TPoint
WorldPoint( const CAssetScene& scene, UInt32 node, Float32 x, Float32 y, Float32 z )
{
    TPoint point( x, y, z );
    Int32 current = (Int32) node;
    while ( current >= 0 )
    {
        point = scene.nodes[ current ].transform.TransformPoint( point );
        current = scene.nodes[ current ].parent;
    }
    return point;
}

/*-------------------------------------------------------------------------*/

/** The direction of the mesh space of a node as the root of the scene sees it (valid for the rotations and mirrors of the nodes) */
static TVector
WorldVector( const CAssetScene& scene, UInt32 node, Float32 x, Float32 y, Float32 z )
{
    TVector vector( x, y, z );
    Int32 current = (Int32) node;
    while ( current >= 0 )
    {
        vector = scene.nodes[ current ].transform.TransformVector( vector );
        current = scene.nodes[ current ].parent;
    }
    return vector;
}

/*-------------------------------------------------------------------------*/

static Int32
FindMeshNode( const CAssetScene& scene )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].mesh >= 0 )
            return (Int32) n;
    return -1;
}

/*-------------------------------------------------------------------------*/

static Int32
FindVertex( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z )
{
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        if ( Near( subMesh.positions[ v*3 ], x ) && Near( subMesh.positions[ v*3+1 ], y ) && Near( subMesh.positions[ v*3+2 ], z ) )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The triangles whose winding disagrees with the normals of their vertices, as the root of the scene sees both */
static UInt32
CountFlippedTriangles( const CAssetScene& scene, UInt32 node, const CAssetSubMesh& subMesh )
{
    UInt32 flipped = 0;
    for ( size_t t=0; t+2<subMesh.indices.size(); t += 3 )
    {
        TPoint corner[ 3 ];
        TVector normal( 0.0f, 0.0f, 0.0f );
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 v = subMesh.indices[ t + c ];
            corner[ c ] = WorldPoint( scene, node, subMesh.positions[ v*3 ], subMesh.positions[ v*3+1 ], subMesh.positions[ v*3+2 ] );
            const TVector n = WorldVector( scene, node, subMesh.normals[ v*3 ], subMesh.normals[ v*3+1 ], subMesh.normals[ v*3+2 ] );
            normal.x += n.x;
            normal.y += n.y;
            normal.z += n.z;
        }
        const Float32 ax = corner[ 1 ].x - corner[ 0 ].x, ay = corner[ 1 ].y - corner[ 0 ].y, az = corner[ 1 ].z - corner[ 0 ].z;
        const Float32 bx = corner[ 2 ].x - corner[ 0 ].x, by = corner[ 2 ].y - corner[ 0 ].y, bz = corner[ 2 ].z - corner[ 0 ].z;
        const Float32 gx = ay * bz - az * by;
        const Float32 gy = az * bx - ax * bz;
        const Float32 gz = ax * by - ay * bx;
        if ( gx * normal.x + gy * normal.y + gz * normal.z <= 0.0f )
            ++flipped;
    }
    return flipped;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountTriangles( const CAssetScene& scene )
{
    UInt32 triangles = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            triangles += scene.meshes[ m ].subMeshes[ s ].GetTriangleCount();
    return triangles;
}

/*-------------------------------------------------------------------------*/

static bool
HasDependency( const CAssetScene& scene, const CORE::CString& path )
{
    for ( size_t d=0; d<scene.dependencies.size(); ++d )
        if ( scene.dependencies[ d ] == path )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& animation, UInt32 node, TAnimationPath path )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Writes the Collada file with its texture and imports it */
static bool
ImportCollada( const CORE::CString& folder, const char* upAxis, Float32 unitMetres, CAssetScene& scene, CConversionReport& report )
{
    MakeWorkFolder( folder );
    if ( !WriteWorkText( folder + "/model.dae", MakeColladaSkinned( upAxis, unitMetres ) ) )
        return false;
    if ( !WriteWorkText( folder + "/textures/Albedo.png", "not a picture" ) )
        return false;
    return ImportWithAssimp( "work/" + folder + "/model.dae", folder, scene, report );
}

/*-------------------------------------------------------------------------*/

static void
TestPluginEntry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer \"assimp\" is registered, takes the claimed formats only, declares the model kind and recognises a folder of such files as a model pack" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "assimp", importer ) );
        ASSERT_TRUE( "assimp" == importer->GetName() && 1 == importer->GetVersion() );

        CAssetPackContext any;
        for ( const char* const* extension = ASSETPLUGIN::ASSIMP::CAssimpFormats::GetExtensions(); GUCEF_NULL != *extension; ++extension )
        {
            const CORE::CString lower = CORE::CString( "pack/model." ) + *extension;
            const CORE::CString upper = ( CORE::CString( "pack/MODEL." ) + *extension ).Uppercase();
            ASSERT_TRUE( importer->CanImport( lower, any ) && importer->CanImport( upper, any ) );
        }

        // the formats that have an importer of their own, and what is no model
        const char* const others[] = { "fbx", "obj", "gltf", "glb", "blend", "bvh", "png", "txt", "dae2", "stlx", "usd", "abc" };
        for ( UInt32 o=0; o<sizeof( others ) / sizeof( others[ 0 ] ); ++o )
            ASSERT_FALSE( importer->CanImport( CORE::CString( "pack/model." ) + others[ o ], any ) );
        ASSERT_FALSE( importer->CanImport( "pack/stl", any ) );
        ASSERT_FALSE( importer->CanImport( "", any ) );

        TAssetFileKindVector declared;
        importer->GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:test" );
        ASSERT_TRUE( ASSETKIND_MODEL == kinds.GetKindOfPath( "a.stl" ) && ASSETKIND_MODEL == kinds.GetKindOfPath( "a.dae" ) && ASSETKIND_MODEL == kinds.GetKindOfPath( "a.x" ) );

        CAssetPackListing listing;
        listing.AddFile( "models/scene.stl" );
        listing.AddFile( "models/scene.png" );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer->RecognisePack( listing, profile ) && "model-pack" == profile.packType );
        CAssetPackListing other;
        other.AddFile( "models/scene.png" );
        other.AddFile( "models/readme.txt" );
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
TestFormatList( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Formats: every format that the plugin claims is compiled into assimp, and every other format of assimp is one that has an importer of its own or is no model format" )
    try
    {
        Assimp::Importer importer;
        for ( const char* const* extension = ASSETPLUGIN::ASSIMP::CAssimpFormats::GetExtensions(); GUCEF_NULL != *extension; ++extension )
        {
            const bool supported = importer.IsExtensionSupported( ( CORE::CString( "." ) + *extension ).C_String() );
            if ( !supported )
            {
                const CORE::CString message = CORE::CString( "assetpluginASSIMP_TestApp: the claimed extension " ) + *extension + " is not supported by assimp";
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, message );
            }
            ASSERT_TRUE( supported );
            ASSERT_TRUE( ASSETPLUGIN::ASSIMP::CAssimpFormats::IsClaimed( *extension ) );
        }

        aiString list;
        importer.GetExtensionList( list );
        const CORE::CString::StringVector all = CORE::CString( list.C_Str() ).ParseElements( ';', false );
        ASSERT_TRUE( all.size() > 20 );

        // the extensions of assimp that the plugin does not claim, and why
        const char* const unclaimed[] =
        {
            // the formats that the pipeline reads with an importer of its own
            "fbx", "obj", "gltf", "glb", "vrm", "blend", "bvh",
            // animation or camera files that need the model of a companion file
            "md5anim", "md5camera", "mot", "vta",
            // maps, archives and classes of game engines
            "bsp", "pk3", "3d", "uc",
            // extensions that other files use too, or that belong to formats that the pipeline does not read through assimp
            "raw", "xml", "prj", "scn", "x3d", "x3db", "assbin"
        };
        CORE::CString unknown;
        for ( size_t e=0; e<all.size(); ++e )
        {
            CORE::CString extension = all[ e ];
            if ( extension.Length() > 2 && '*' == extension.C_String()[ 0 ] && '.' == extension.C_String()[ 1 ] )
                extension = extension.CutChars( 2, true );
            extension = extension.Lowercase();
            if ( extension.IsNULLOrEmpty() || ASSETPLUGIN::ASSIMP::CAssimpFormats::IsClaimed( extension ) )
                continue;
            bool known = false;
            for ( UInt32 u=0; u<sizeof( unclaimed ) / sizeof( unclaimed[ 0 ] ) && !known; ++u )
                known = extension == unclaimed[ u ];
            if ( !known )
                unknown += " " + extension;
        }
        if ( !unknown.IsNULLOrEmpty() )
        {
            const CORE::CString message = "assetpluginASSIMP_TestApp: assimp reads formats that the plugin neither claims nor lists as unclaimed:" + unknown;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, message );
        }
        ASSERT_TRUE( unknown.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStl( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "STL: an ASCII tetrahedron comes in with its four facets, its corners, normals that agree with the winding and the facts of the import" )
    try
    {
        MakeWorkFolder( "stl" );
        REQUIRE( WriteWorkText( "stl/Tetra.stl", MakeStlAscii() ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/stl/Tetra.stl", "stl", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( "assimp" == scene.provenance.importerName && 1 == scene.provenance.importerVersion );
        ASSERT_TRUE( "stl" == scene.provenance.sourceFormat );
        ASSERT_TRUE( 4 == CountTriangles( scene ) );

        const Int32 node = FindMeshNode( scene );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( subMesh.GetVertexCount() >= 4 && subMesh.normals.size() == subMesh.positions.size() );
        ASSERT_TRUE( FindVertex( subMesh, 0, 0, 0 ) >= 0 && FindVertex( subMesh, 1, 0, 0 ) >= 0 && FindVertex( subMesh, 0, 1, 0 ) >= 0 && FindVertex( subMesh, 0, 0, 1 ) >= 0 );
        ASSERT_TRUE( 0 == CountFlippedTriangles( scene, node, subMesh ) );

        // every vertex is a corner of the tetrahedron
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            const Float32 x = subMesh.positions[ v*3 ], y = subMesh.positions[ v*3+1 ], z = subMesh.positions[ v*3+2 ];
            ASSERT_TRUE( ( Near( x, 0 ) || Near( x, 1 ) ) && ( Near( y, 0 ) || Near( y, 1 ) ) && ( Near( z, 0 ) || Near( z, 1 ) ) );
        }

        // the facts of the import and the coordinate system of the scene: Y up, right handed, metres
        const CORE::CDataNode* facts = scene.extras.FindChild( "assimp" );
        REQUIRE( GUCEF_NULL != facts );
        ASSERT_FALSE( facts->GetAttributeValue( "version" ).AsString().IsNULLOrEmpty() );
        ASSERT_FALSE( facts->GetAttributeValue( "importer" ).AsString().IsNULLOrEmpty() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_INFO, "Y up" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPly( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PLY: a quad with RGBA vertex colours becomes two triangles with the colours at their vertices and generated normals that face +Z" )
    try
    {
        MakeWorkFolder( "ply" );
        REQUIRE( WriteWorkText( "ply/quad.ply", MakePlyAscii() ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/ply/quad.ply", "ply", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( 2 == CountTriangles( scene ) );

        const Int32 node = FindMeshNode( scene );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == subMesh.GetVertexCount() );
        REQUIRE( subMesh.colours.size() == 16 );
        const Int32 red = FindVertex( subMesh, 0, 0, 0 );
        const Int32 green = FindVertex( subMesh, 1, 0, 0 );
        const Int32 blue = FindVertex( subMesh, 1, 1, 0 );
        const Int32 white = FindVertex( subMesh, 0, 1, 0 );
        REQUIRE( red >= 0 && green >= 0 && blue >= 0 && white >= 0 );
        const Float32 half = 128.0f / 255.0f;
        ASSERT_TRUE( Near( subMesh.colours[ red*4 ], 1 ) && Near( subMesh.colours[ red*4+1 ], 0 ) && Near( subMesh.colours[ red*4+2 ], 0 ) && Near( subMesh.colours[ red*4+3 ], 1 ) );
        ASSERT_TRUE( Near( subMesh.colours[ green*4 ], 0 ) && Near( subMesh.colours[ green*4+1 ], 1 ) && Near( subMesh.colours[ green*4+2 ], 0 ) );
        ASSERT_TRUE( Near( subMesh.colours[ blue*4 ], 0 ) && Near( subMesh.colours[ blue*4+1 ], 0 ) && Near( subMesh.colours[ blue*4+2 ], 1 ) );
        ASSERT_TRUE( Near( subMesh.colours[ white*4 ], 1 ) && Near( subMesh.colours[ white*4+1 ], 1 ) && Near( subMesh.colours[ white*4+2 ], 1 ) && Near( subMesh.colours[ white*4+3 ], half, 1e-3f ) );

        REQUIRE( subMesh.normals.size() == 12 );
        for ( UInt32 v=0; v<4; ++v )
            ASSERT_TRUE( Near( subMesh.normals[ v*3 ], 0 ) && Near( subMesh.normals[ v*3+1 ], 0 ) && Near( subMesh.normals[ v*3+2 ], 1 ) );
        ASSERT_TRUE( 0 == CountFlippedTriangles( scene, node, subMesh ) );
        ASSERT_TRUE( subMesh.uvSets[ 0 ].empty() && subMesh.joints.empty() && subMesh.morphTargets.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOff( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OFF: a quad and a triangle become three triangles over five shared vertices, and the formats without a material get one" )
    try
    {
        MakeWorkFolder( "off" );
        REQUIRE( WriteWorkText( "off/mixed.off", MakeOffText() ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/off/mixed.off", "off", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( 3 == CountTriangles( scene ) );
        const Int32 node = FindMeshNode( scene );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 5 == subMesh.GetVertexCount() );
        ASSERT_TRUE( FindVertex( subMesh, 2, 0, 0 ) >= 0 && FindVertex( subMesh, 1, 1, 0 ) >= 0 );
        ASSERT_TRUE( 0 == CountFlippedTriangles( scene, node, subMesh ) );
        ASSERT_TRUE( subMesh.materialIndex < (Int32) scene.materials.size() );
        ASSERT_TRUE( subMesh.materialIndex < 0 || !scene.materials[ subMesh.materialIndex ].name.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestColladaScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Collada: nodes, a skinned mesh with its joints and weights, a camera, a light with a range and the V flip of the texture coordinates" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportCollada( "collada_y", "Y_UP", 1.0f, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( "dae" == scene.provenance.sourceFormat );

        const Int32 quad = FindNodeByName( scene, "QuadNode" );
        const Int32 bone1 = FindNodeByName( scene, "Bone1" );
        const Int32 bone2 = FindNodeByName( scene, "Bone2" );
        const Int32 armature = FindNodeByName( scene, "Armature" );
        REQUIRE( quad >= 0 && bone1 >= 0 && bone2 >= 0 && armature >= 0 );
        ASSERT_TRUE( scene.nodes[ bone2 ].parent == bone1 && scene.nodes[ bone1 ].parent == armature );
        ASSERT_TRUE( Near( scene.nodes[ armature ].transform.position.z, 1.0f ) );
        ASSERT_TRUE( Near( scene.nodes[ bone2 ].transform.position.x, 1.0f ) );

        // the mesh: two triangles over four vertices
        REQUIRE( scene.nodes[ quad ].mesh >= 0 && scene.nodes[ quad ].skin >= 0 );
        REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ quad ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == subMesh.GetVertexCount() && 2 == subMesh.GetTriangleCount() );
        ASSERT_TRUE( 0 == CountFlippedTriangles( scene, quad, subMesh ) );

        // the V flip: the file has v = 0 at the bottom of the quad, the model has the origin of the texture at the top
        const Int32 origin = FindVertex( subMesh, 0, 0, 0 );
        const Int32 corner = FindVertex( subMesh, 1, 2, 0 );
        REQUIRE( origin >= 0 && corner >= 0 && subMesh.uvSets[ 0 ].size() == 8 );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ origin*2 ], 0 ) && Near( subMesh.uvSets[ 0 ][ origin*2+1 ], 1 ) );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ corner*2 ], 1 ) && Near( subMesh.uvSets[ 0 ][ corner*2+1 ], 0 ) );

        // the skin: two joints, the skeleton starts at Bone1, the offset matrix of Bone2 moves by -1 along X
        const CAssetSkin& skin = scene.skins[ scene.nodes[ quad ].skin ];
        REQUIRE( 2 == skin.joints.size() && 2 == skin.inverseBindMatrices.size() );
        ASSERT_TRUE( skin.skeletonRoot == bone1 );
        UInt32 joint1 = 0, joint2 = 0;
        for ( UInt32 j=0; j<2; ++j )
        {
            if ( (Int32) skin.joints[ j ] == bone1 )
                joint1 = j;
            if ( (Int32) skin.joints[ j ] == bone2 )
                joint2 = j;
        }
        ASSERT_TRUE( skin.joints[ joint1 ] != skin.joints[ joint2 ] );
        ASSERT_TRUE( Near( skin.inverseBindMatrices[ joint2 ]( 0, 3 ), -1.0f ) && Near( skin.inverseBindMatrices[ joint1 ]( 0, 3 ), 0.0f ) );
        ASSERT_TRUE( Near( skin.inverseBindMatrices[ joint2 ]( 0, 0 ), 1.0f ) && Near( skin.inverseBindMatrices[ joint2 ]( 1, 1 ), 1.0f ) );

        // the weights, strongest first and summing to one
        REQUIRE( 2 == subMesh.influencesPerVertex && subMesh.joints.size() == 8 && subMesh.weights.size() == 8 );
        for ( UInt32 v=0; v<4; ++v )
            ASSERT_TRUE( Near( subMesh.weights[ v*2 ] + subMesh.weights[ v*2+1 ], 1.0f, 1e-4f ) && subMesh.weights[ v*2 ] >= subMesh.weights[ v*2+1 ] );
        const Int32 v0 = FindVertex( subMesh, 0, 0, 0 );
        const Int32 v1 = FindVertex( subMesh, 1, 0, 0 );
        const Int32 v2 = FindVertex( subMesh, 1, 2, 0 );
        const Int32 v3 = FindVertex( subMesh, 0, 2, 0 );
        REQUIRE( v0 >= 0 && v1 >= 0 && v2 >= 0 && v3 >= 0 );
        ASSERT_TRUE( skin.joints[ subMesh.joints[ v0*2 ] ] == (UInt32) bone1 && Near( subMesh.weights[ v0*2 ], 1.0f, 1e-4f ) );
        ASSERT_TRUE( skin.joints[ subMesh.joints[ v1*2 ] ] == (UInt32) bone1 && Near( subMesh.weights[ v1*2 ], 0.75f, 1e-4f ) );
        ASSERT_TRUE( skin.joints[ subMesh.joints[ v1*2+1 ] ] == (UInt32) bone2 && Near( subMesh.weights[ v1*2+1 ], 0.25f, 1e-4f ) );
        ASSERT_TRUE( skin.joints[ subMesh.joints[ v2*2 ] ] == (UInt32) bone2 && Near( subMesh.weights[ v2*2 ], 1.0f, 1e-4f ) );
        ASSERT_TRUE( Near( subMesh.weights[ v3*2 ], 0.5f, 1e-4f ) && Near( subMesh.weights[ v3*2+1 ], 0.5f, 1e-4f ) );
        ASSERT_TRUE( subMesh.joints[ v3*2 ] != subMesh.joints[ v3*2+1 ] );

        // the camera: a full horizontal angle of 60 degrees, the clip planes and the aspect ratio of the file
        REQUIRE( 1 == scene.cameras.size() );
        const CAssetCamera& camera = scene.cameras[ 0 ];
        ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection );
        ASSERT_TRUE( Near( camera.horizontalFov, 60.0f * 3.14159265f / 180.0f, 1e-4f ) );
        ASSERT_TRUE( Near( camera.nearClip, 0.1f ) && Near( camera.farClip, 100.0f ) && Near( camera.aspectRatio, 1.5f ) );
        Int32 cameraNode = -1;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( 0 == scene.nodes[ n ].camera )
                cameraNode = (Int32) n;
        REQUIRE( cameraNode >= 0 );
        const TPoint cameraAt = WorldPoint( scene, cameraNode, 0, 0, 0 );
        ASSERT_TRUE( Near( cameraAt.x, 0.0f ) && Near( cameraAt.y, -5.0f ) && Near( cameraAt.z, 2.0f ) );

        // the light: a point light of colour (1, 0.5, 0.25), the range is where 1 / ( 1 + 0.01 d^2 ) falls to 1/256
        REQUIRE( 1 == scene.lights.size() );
        const CAssetLight& light = scene.lights[ 0 ];
        ASSERT_TRUE( LIGHTTYPE_POINT == light.type );
        ASSERT_TRUE( Near( light.intensity, 1.0f, 1e-4f ) && Near( light.colour[ 0 ], 1.0f, 1e-4f ) && Near( light.colour[ 1 ], 0.5f, 1e-4f ) && Near( light.colour[ 2 ], 0.25f, 1e-4f ) );
        ASSERT_TRUE( Near( light.range, (Float32) sqrt( 25500.0 ), 0.5f ) );
        Int32 lightNode = -1;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( 0 == scene.nodes[ n ].light )
                lightNode = (Int32) n;
        REQUIRE( lightNode >= 0 );
        const TPoint lightAt = WorldPoint( scene, lightNode, 0, 0, 0 );
        ASSERT_TRUE( Near( lightAt.x, 3.0f ) && Near( lightAt.y, 3.0f ) && Near( lightAt.z, 5.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "range of the light" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestColladaAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Collada: the matrix animation of a joint becomes translation and rotation channels in seconds" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportCollada( "collada_anim", "Y_UP", 1.0f, scene, report ) );
        REQUIRE( 1 == scene.animations.size() );
        const CAssetAnimation& animation = scene.animations[ 0 ];
        ASSERT_FALSE( animation.name.IsNULLOrEmpty() );
        ASSERT_FALSE( animation.loop );
        ASSERT_FALSE( animation.sampled );

        const Int32 bone2 = FindNodeByName( scene, "Bone2" );
        REQUIRE( bone2 >= 0 );
        const CAssetAnimationChannel* move = FindChannel( animation, (UInt32) bone2, ANIMATIONPATH_TRANSLATION );
        const CAssetAnimationChannel* turn = FindChannel( animation, (UInt32) bone2, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != move && GUCEF_NULL != turn );
        REQUIRE( 3 == move->times.size() && 9 == move->values.size() );
        ASSERT_TRUE( Near( move->times[ 0 ], 0.0f ) && Near( move->times[ 1 ], 0.5f ) && Near( move->times[ 2 ], 1.0f ) );
        ASSERT_TRUE( Near( move->values[ 0 ], 1.0f ) && Near( move->values[ 3 ], 1.5f ) && Near( move->values[ 6 ], 1.0f ) );
        ASSERT_TRUE( Near( move->values[ 1 ], 0.0f ) && Near( move->values[ 4 ], 0.0f ) && Near( move->values[ 5 ], 0.0f ) );
        REQUIRE( 3 == turn->times.size() && 12 == turn->values.size() );

        // the quarter turn about Z at the middle key: ( x, y, z, w ) = ( 0, 0, sin 45, cos 45 ) up to the sign
        ASSERT_TRUE( Near( (Float32) fabs( turn->values[ 4 ] ), 0.0f, 1e-4f ) && Near( (Float32) fabs( turn->values[ 5 ] ), 0.0f, 1e-4f ) );
        ASSERT_TRUE( Near( (Float32) fabs( turn->values[ 6 ] ), 0.70710678f, 1e-4f ) && Near( (Float32) fabs( turn->values[ 7 ] ), 0.70710678f, 1e-4f ) );
        // the first and last key are the identity
        ASSERT_TRUE( Near( (Float32) fabs( turn->values[ 3 ] ), 1.0f, 1e-4f ) && Near( (Float32) fabs( turn->values[ 11 ] ), 1.0f, 1e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestColladaMaterial( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Collada: a Phong material becomes a PBR material with a roughness from the shininess, its texture in the pack as a dependency, and the source properties" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportCollada( "collada_mat", "Y_UP", 1.0f, scene, report ) );
        REQUIRE( scene.materials.size() >= 1 );
        const CAssetMaterial* found = GUCEF_NULL;
        for ( size_t m=0; m<scene.materials.size(); ++m )
            if ( scene.materials[ m ].baseColorTexture.IsUsed() )
                found = &scene.materials[ m ];
        REQUIRE( GUCEF_NULL != found );
        const CAssetMaterial& material = *found;

        ASSERT_TRUE( Near( material.metallicFactor, 0.0f ) );
        ASSERT_TRUE( Near( material.roughnessFactor, (Float32) sqrt( 2.0 / 32.0 ), 1e-4f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "roughness from the shininess" ) >= 1 );
        REQUIRE( material.baseColorTexture.textureIndex >= 0 && material.baseColorTexture.textureIndex < (Int32) scene.textures.size() );
        const CAssetTexture& texture = scene.textures[ material.baseColorTexture.textureIndex ];
        REQUIRE( 1 == texture.sources.size() );
        ASSERT_TRUE( "work/collada_mat/textures/Albedo.png" == texture.sources[ 0 ] );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == texture.usage );
        ASSERT_TRUE( HasDependency( scene, "work/collada_mat/textures/Albedo.png" ) );
        ASSERT_TRUE( 0 == material.baseColorTexture.texCoord );
        ASSERT_TRUE( 0 == material.source.shaderName.HasSubstr( "assimp/" ) );
        ASSERT_TRUE( material.source.properties.GetAttCount() > 0 );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "is not in the pack" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestColladaAxes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Collada: the up axis and the unit of the file are the root node of the model: Z up in centimetres is Y up in metres" )
    try
    {
        CAssetScene upright;
        CConversionReport reportUpright;
        REQUIRE( ImportCollada( "collada_axes_y", "Y_UP", 1.0f, upright, reportUpright ) );
        REQUIRE( upright.rootNodes.size() >= 1 );
        const MATH::TFloat32Transform3D& rootY = upright.nodes[ upright.rootNodes[ 0 ] ].transform;
        const TVector zY = rootY.TransformVector( TVector( 0, 0, 1 ) );
        ASSERT_TRUE( Near( zY.x, 0.0f ) && Near( zY.y, 0.0f ) && Near( zY.z, 1.0f ) );

        CAssetScene tilted;
        CConversionReport reportTilted;
        REQUIRE( ImportCollada( "collada_axes_z", "Z_UP", 0.01f, tilted, reportTilted ) );
        REQUIRE( tilted.rootNodes.size() >= 1 );
        const MATH::TFloat32Transform3D& rootZ = tilted.nodes[ tilted.rootNodes[ 0 ] ].transform;
        const TVector z = rootZ.TransformVector( TVector( 0, 0, 1 ) );
        const TVector y = rootZ.TransformVector( TVector( 0, 1, 0 ) );
        const TVector x = rootZ.TransformVector( TVector( 1, 0, 0 ) );
        ASSERT_TRUE( Near( x.x, 0.01f, 1e-5f ) && Near( x.y, 0.0f, 1e-5f ) && Near( x.z, 0.0f, 1e-5f ) );
        ASSERT_TRUE( Near( z.x, 0.0f, 1e-5f ) && Near( z.y, 0.01f, 1e-5f ) && Near( z.z, 0.0f, 1e-5f ) );
        ASSERT_TRUE( Near( y.x, 0.0f, 1e-5f ) && Near( y.y, 0.0f, 1e-5f ) && Near( y.z, -0.01f, 1e-5f ) );

        // the mesh node as the scene sees it: the point (0, 0, 1) of the file is 1 cm up
        const Int32 quad = FindNodeByName( tilted, "QuadNode" );
        REQUIRE( quad >= 0 );
        const TPoint up = WorldPoint( tilted, quad, 0, 0, 1 );
        ASSERT_TRUE( Near( up.x, 0.0f, 1e-5f ) && Near( up.y, 0.01f, 1e-5f ) && Near( up.z, 0.0f, 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
Test3ds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "3DS: a binary file with a textured, transparent material: the colour, the opacity, the texture found in another case, the V of the texture coordinates" )
    try
    {
        MakeWorkFolder( "m3ds" );
        GUCEF::vector< UInt8 > bytes;
        Make3dsFile( bytes );
        REQUIRE( WriteWorkFile( "m3ds/quad.3ds", &bytes[ 0 ], (UInt32) bytes.size() ) );
        REQUIRE( WriteWorkText( "m3ds/tex.png", "not a picture" ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/m3ds/quad.3ds", "m3ds", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( "3ds" == scene.provenance.sourceFormat );
        ASSERT_TRUE( 2 == CountTriangles( scene ) );

        const Int32 node = FindMeshNode( scene );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == subMesh.GetVertexCount() );
        const Int32 origin = FindVertex( subMesh, 0, 0, 0 );
        const Int32 corner = FindVertex( subMesh, 1, 2, 0 );
        REQUIRE( origin >= 0 && corner >= 0 && subMesh.uvSets[ 0 ].size() == 8 );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ origin*2 ], 0 ) && Near( subMesh.uvSets[ 0 ][ origin*2+1 ], 1 ) );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ corner*2 ], 1 ) && Near( subMesh.uvSets[ 0 ][ corner*2+1 ], 0 ) );

        REQUIRE( subMesh.materialIndex >= 0 );
        const CAssetMaterial& material = scene.materials[ subMesh.materialIndex ];
        ASSERT_TRUE( "Mat" == material.name );
        ASSERT_TRUE( Near( material.baseColorFactor[ 0 ], 200.0f / 255.0f, 0.01f ) && Near( material.baseColorFactor[ 1 ], 100.0f / 255.0f, 0.01f ) && Near( material.baseColorFactor[ 2 ], 50.0f / 255.0f, 0.01f ) );
        ASSERT_TRUE( ALPHAMODE_BLEND == material.alphaMode && Near( material.baseColorFactor[ 3 ], 0.75f, 0.01f ) );
        REQUIRE( material.baseColorTexture.textureIndex >= 0 );
        ASSERT_TRUE( "work/m3ds/tex.png" == scene.textures[ material.baseColorTexture.textureIndex ].sources[ 0 ] );
        ASSERT_TRUE( HasDependency( scene, "work/m3ds/tex.png" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "is not in the pack" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestXFile( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DirectX X: the left handed file is a right handed model: frames, material, V of the texture coordinates, a position animation in seconds, and winding that agrees with the normals" )
    try
    {
        MakeWorkFolder( "xfile" );
        REQUIRE( WriteWorkText( "xfile/Walk.x", MakeXFileText() ) );
        REQUIRE( WriteWorkText( "xfile/Tex.png", "not a picture" ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/xfile/Walk.x", "xfile", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( "x" == scene.provenance.sourceFormat );
        ASSERT_TRUE( 2 == CountTriangles( scene ) );

        const Int32 child = FindNodeByName( scene, "Child" );
        REQUIRE( child >= 0 );

        // the conversion to a right handed system mirrors the scene along Z: the frame that is at z 4 in the file is at z -4
        ASSERT_TRUE( Near( scene.nodes[ child ].transform.position.x, 2.0f ) && Near( scene.nodes[ child ].transform.position.y, 3.0f ) && Near( scene.nodes[ child ].transform.position.z, -4.0f ) );
        const Int32 node = FindMeshNode( scene );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        const TPoint at = WorldPoint( scene, node, 1, 1, 0 );
        ASSERT_TRUE( Near( at.x, 3.0f ) && Near( at.y, 4.0f ) && Near( at.z, -4.0f ) );
        ASSERT_TRUE( 0 == CountFlippedTriangles( scene, node, subMesh ) );

        // the V of DirectX points down: the quad has v = 1 at its first corner in the file
        const Int32 origin = FindVertex( subMesh, 0, 0, 0 );
        const Int32 opposite = FindVertex( subMesh, 1, 1, 0 );
        REQUIRE( origin >= 0 && opposite >= 0 && subMesh.uvSets[ 0 ].size() == 8 );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ origin*2 ], 0 ) && Near( subMesh.uvSets[ 0 ][ origin*2+1 ], 1 ) );
        ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ opposite*2 ], 1 ) && Near( subMesh.uvSets[ 0 ][ opposite*2+1 ], 0 ) );

        REQUIRE( subMesh.materialIndex >= 0 );
        const CAssetMaterial& material = scene.materials[ subMesh.materialIndex ];
        ASSERT_TRUE( Near( material.baseColorFactor[ 0 ], 1.0f ) && Near( material.baseColorFactor[ 1 ], 0.5f ) && Near( material.baseColorFactor[ 2 ], 0.25f ) );
        REQUIRE( material.baseColorTexture.textureIndex >= 0 );
        ASSERT_TRUE( "work/xfile/Tex.png" == scene.textures[ material.baseColorTexture.textureIndex ].sources[ 0 ] );

        // 30 ticks per second: keys at tick 0, 30 and 60 are 0, 1 and 2 seconds, the positions are mirrored along Z like the frames
        REQUIRE( 1 == scene.animations.size() );
        const CAssetAnimationChannel* move = FindChannel( scene.animations[ 0 ], (UInt32) child, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != move && 3 == move->times.size() && 9 == move->values.size() );
        ASSERT_TRUE( Near( move->times[ 0 ], 0.0f ) && Near( move->times[ 1 ], 1.0f ) && Near( move->times[ 2 ], 2.0f ) );
        ASSERT_TRUE( Near( move->values[ 0 ], 2.0f ) && Near( move->values[ 3 ], 4.0f ) && Near( move->values[ 6 ], 2.0f ) );
        ASSERT_TRUE( Near( move->values[ 1 ], 3.0f ) && Near( move->values[ 2 ], -4.0f ) );
        ASSERT_TRUE( Near( scene.animations[ 0 ].frameRate, 30.0f ) );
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

    GUCEF_TESTFW_TESTCASE( "Damaged: files that are missing, empty, truncated or no model are errors in the report and no import, never a crash" )
    try
    {
        MakeWorkFolder( "damaged" );
        const char bytes[ 12 ] = { 'a', 0, 'b', 1, 'c', 2, 'd', 3, 'e', 4, 'f', 5 };
        REQUIRE( WriteWorkFile( "damaged/noise.stl", bytes, sizeof( bytes ) ) );
        REQUIRE( WriteWorkFile( "damaged/empty.ply", bytes, 0 ) );
        REQUIRE( WriteWorkFile( "damaged/noise.3ds", bytes, sizeof( bytes ) ) );
        REQUIRE( WriteWorkText( "damaged/open.dae", "<?xml version=\"1.0\"?><COLLADA version=\"1.4.1\"><asset><up_axis>Y_UP" ) );
        REQUIRE( WriteWorkText( "damaged/open.x", "xof 0303txt 0032\nFrame Root {\n FrameTransformMatrix {" ) );
        REQUIRE( WriteWorkText( "damaged/words.off", "OFF\nthree vertices please\n" ) );

        const char* const files[] = { "noise.stl", "empty.ply", "noise.3ds", "open.dae", "open.x", "words.off", "missing.stl" };
        for ( UInt32 f=0; f<sizeof( files ) / sizeof( files[ 0 ] ); ++f )
        {
            CAssetScene scene;
            CConversionReport report;
            const bool imported = ImportWithAssimp( CORE::CString( "work/damaged/" ) + files[ f ], "damaged", scene, report );
            if ( imported )
            {
                const CORE::CString message = CORE::CString( "assetpluginASSIMP_TestApp: the damaged file " ) + files[ f ] + " was imported";
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, message );
            }
            ASSERT_FALSE( imported );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
            ASSERT_TRUE( scene.meshes.empty() );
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
TestMissingTexture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture: a texture file that the pack does not have is a warning and an unresolved reference, and the material keeps its other values" )
    try
    {
        MakeWorkFolder( "no_texture" );
        REQUIRE( WriteWorkText( "no_texture/model.dae", MakeColladaSkinned( "Y_UP", 1.0f ) ) );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportWithAssimp( "work/no_texture/model.dae", "no_texture", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "Albedo.png" ) >= 1 );
        ASSERT_TRUE( scene.textures.empty() );
        ASSERT_FALSE( scene.references.empty() );
        bool unresolved = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
            unresolved = unresolved || ( scene.references[ r ].via.Lowercase().HasSubstr( "albedo.png" ) >= 0 );
        ASSERT_TRUE( unresolved );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** An .md5mesh file of one joint and one mesh, the mesh body is given */
static CORE::CString
MakeMd5Mesh( const char* meshBody )
{GUCEF_TRACE;

    return CORE::CString(
    "MD5Version 10\n"
    "commandline \"\"\n"
    "\n"
    "numJoints 1\n"
    "numMeshes 1\n"
    "\n"
    "joints {\n"
    "\t\"origin\"\t-1 ( 0 0 0 ) ( 0 0 0 )\n"
    "}\n"
    "\n"
    "mesh {\n"
    "\tshader \"tex\"\n" ) + meshBody + "}\n";
}

/*-------------------------------------------------------------------------*/

static void
TestMd5Mesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MD5: a mesh imports, and the damaged counts and indices of .md5mesh files are refusals in the report instead of writes outside the buffers" )
    try
    {
        MakeWorkFolder( "md5" );

        // a triangle
        const char* const triangle =
            "\tnumverts 3\n"
            "\tvert 0 ( 0 0 ) 0 1\n"
            "\tvert 1 ( 1 0 ) 1 1\n"
            "\tvert 2 ( 0 1 ) 2 1\n"
            "\tnumtris 1\n"
            "\ttri 0 0 1 2\n"
            "\tnumweights 3\n"
            "\tweight 0 0 1.0 ( 0 0 0 )\n"
            "\tweight 1 0 1.0 ( 1 0 0 )\n"
            "\tweight 2 0 1.0 ( 0 1 0 )\n";
        REQUIRE( WriteWorkText( "md5/Triangle.md5mesh", MakeMd5Mesh( triangle ) ) );
        {
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportWithAssimp( "work/md5/Triangle.md5mesh", "md5", scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 1 == CountTriangles( scene ) );
        }

        // five vertices of which one is not used, and two triangles that share two vertices: the two generated duplicates
        // need vertices 5 and 6, past the three vertices per triangle that were allocated
        const char* const unusedVertex =
            "\tnumverts 5\n"
            "\tvert 0 ( 0 0 ) 0 1\n"
            "\tvert 1 ( 1 0 ) 1 1\n"
            "\tvert 2 ( 0 1 ) 2 1\n"
            "\tvert 3 ( 1 1 ) 3 1\n"
            "\tvert 4 ( 1 1 ) 3 1\n"
            "\tnumtris 2\n"
            "\ttri 0 0 1 2\n"
            "\ttri 1 0 1 3\n"
            "\tnumweights 4\n"
            "\tweight 0 0 1.0 ( 0 0 0 )\n"
            "\tweight 1 0 1.0 ( 1 0 0 )\n"
            "\tweight 2 0 1.0 ( 0 1 0 )\n"
            "\tweight 3 0 1.0 ( 1 1 0 )\n";
        REQUIRE( WriteWorkText( "md5/UnusedVertex.md5mesh", MakeMd5Mesh( unusedVertex ) ) );
        {
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportWithAssimp( "work/md5/UnusedVertex.md5mesh", "md5", scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 2 == CountTriangles( scene ) );
        }

        // two weights that sum to zero: the skin of the vertex cannot be normalised, the file is still a model
        const char* const zeroSum =
            "\tnumverts 3\n"
            "\tvert 0 ( 0 0 ) 0 2\n"
            "\tvert 1 ( 1 0 ) 2 1\n"
            "\tvert 2 ( 0 1 ) 3 1\n"
            "\tnumtris 1\n"
            "\ttri 0 0 1 2\n"
            "\tnumweights 4\n"
            "\tweight 0 0 1.0 ( 0 0 0 )\n"
            "\tweight 1 0 -1.0 ( 0 0 0 )\n"
            "\tweight 2 0 1.0 ( 1 0 0 )\n"
            "\tweight 3 0 1.0 ( 0 1 0 )\n";
        REQUIRE( WriteWorkText( "md5/ZeroSum.md5mesh", MakeMd5Mesh( zeroSum ) ) );
        {
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportWithAssimp( "work/md5/ZeroSum.md5mesh", "md5", scene, report ) );
            ASSERT_TRUE( 1 == CountTriangles( scene ) );
        }

        // refusals: a triangle with a vertex that does not exist (the second and third index were not checked), a vertex
        // that points at weights that do not exist, a weight of a joint that does not exist, and a triangle that was
        // announced and never defined
        struct SRefusal { const char* file; const char* body; };
        const SRefusal refusals[] =
        {
            { "BadSecondIndex.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 2 1\n"
              "\tnumtris 1\n\ttri 0 0 2000000 1\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 0 1.0 ( 0 1 0 )\n" },
            { "BadThirdIndex.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 2 1\n"
              "\tnumtris 1\n\ttri 0 0 1 3\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 0 1.0 ( 0 1 0 )\n" },
            { "BadWeightRange.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 2 4000000000\n"
              "\tnumtris 1\n\ttri 0 0 1 2\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 0 1.0 ( 0 1 0 )\n" },
            { "BadFirstWeight.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 9 1\n"
              "\tnumtris 1\n\ttri 0 0 1 2\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 0 1.0 ( 0 1 0 )\n" },
            { "BadJoint.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 2 1\n"
              "\tnumtris 1\n\ttri 0 0 1 2\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 7 1.0 ( 0 1 0 )\n" },
            { "MissingTriangle.md5mesh",
              "\tnumverts 3\n\tvert 0 ( 0 0 ) 0 1\n\tvert 1 ( 1 0 ) 1 1\n\tvert 2 ( 0 1 ) 2 1\n"
              "\tnumtris 2\n\ttri 0 0 1 2\n"
              "\tnumweights 3\n\tweight 0 0 1.0 ( 0 0 0 )\n\tweight 1 0 1.0 ( 1 0 0 )\n\tweight 2 0 1.0 ( 0 1 0 )\n" }
        };
        for ( UInt32 r=0; r<sizeof( refusals ) / sizeof( refusals[ 0 ] ); ++r )
        {
            try
            {
                REQUIRE( WriteWorkText( CORE::CString( "md5/" ) + refusals[ r ].file, MakeMd5Mesh( refusals[ r ].body ) ) );
                CAssetScene scene;
                CConversionReport report;
                const bool imported = ImportWithAssimp( CORE::CString( "work/md5/" ) + refusals[ r ].file, "md5", scene, report );
                if ( imported )
                {
                    const CORE::CString message = CORE::CString( "assetpluginASSIMP_TestApp: the damaged file " ) + refusals[ r ].file + " was imported";
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, message );
                }
                ASSERT_FALSE( imported );
                ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
                ASSERT_TRUE( scene.meshes.empty() );
            }
            catch ( ... )
            {
                ERRORHERE;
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

static UInt32
Crc32( const UInt8* data, size_t size )
{GUCEF_TRACE;

    UInt32 crc = 0xFFFFFFFFu;
    for ( size_t i=0; i<size; ++i )
    {
        crc ^= data[ i ];
        for ( UInt32 bit=0; bit<8; ++bit )
            crc = ( crc >> 1 ) ^ ( 0xEDB88320u & ( 0u - ( crc & 1u ) ) );
    }
    return ~crc;
}

/*-------------------------------------------------------------------------*/

static void
PutLe( vector< UInt8 >& bytes, UInt32 value, UInt32 byteCount )
{GUCEF_TRACE;

    for ( UInt32 b=0; b<byteCount; ++b )
        bytes.push_back( (UInt8) ( ( value >> ( 8 * b ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

/** A zip archive of the given members (less than 64 KiB each). Method 0 stores them, method 8 gives them as a raw deflate
 *  stream of one stored block, which the decompressor of the archive reader has to run. */
static void
MakeZip( const vector< CORE::CString >& names, const vector< CORE::CString >& contents, UInt32 method, vector< UInt8 >& zip )
{GUCEF_TRACE;

    zip.clear();
    vector< UInt32 > offsets;
    vector< UInt32 > crcs;
    vector< UInt32 > sizes;
    vector< UInt32 > storedSizes;
    for ( size_t m=0; m<names.size(); ++m )
    {
        const CORE::CString& name = names[ m ];
        const UInt32 size = contents[ m ].ByteSize() - 1;
        const UInt8* data = (const UInt8*) contents[ m ].C_String();
        const UInt32 crc = Crc32( data, size );
        const UInt32 storedSize = 8 == method ? size + 5 : size;
        offsets.push_back( (UInt32) zip.size() );
        crcs.push_back( crc );
        sizes.push_back( size );
        storedSizes.push_back( storedSize );
        PutLe( zip, 0x04034b50, 4 );
        PutLe( zip, 20, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, method, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, 0x21, 2 );
        PutLe( zip, crc, 4 ); PutLe( zip, storedSize, 4 ); PutLe( zip, size, 4 );
        PutLe( zip, name.ByteSize() - 1, 2 ); PutLe( zip, 0, 2 );
        zip.insert( zip.end(), (const UInt8*) name.C_String(), (const UInt8*) name.C_String() + name.ByteSize() - 1 );
        if ( 8 == method )
        {
            zip.push_back( 0x01 );
            PutLe( zip, size, 2 );
            PutLe( zip, ~size & 0xFFFF, 2 );
        }
        zip.insert( zip.end(), data, data + size );
    }
    const UInt32 directoryOffset = (UInt32) zip.size();
    for ( size_t m=0; m<names.size(); ++m )
    {
        const CORE::CString& name = names[ m ];
        PutLe( zip, 0x02014b50, 4 );
        PutLe( zip, 20, 2 ); PutLe( zip, 20, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, method, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, 0x21, 2 );
        PutLe( zip, crcs[ m ], 4 ); PutLe( zip, storedSizes[ m ], 4 ); PutLe( zip, sizes[ m ], 4 );
        PutLe( zip, name.ByteSize() - 1, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, 0, 2 );
        PutLe( zip, 0, 4 ); PutLe( zip, offsets[ m ], 4 );
        zip.insert( zip.end(), (const UInt8*) name.C_String(), (const UInt8*) name.C_String() + name.ByteSize() - 1 );
    }
    const UInt32 directorySize = (UInt32) zip.size() - directoryOffset;
    PutLe( zip, 0x06054b50, 4 );
    PutLe( zip, 0, 2 ); PutLe( zip, 0, 2 ); PutLe( zip, (UInt32) names.size(), 2 ); PutLe( zip, (UInt32) names.size(), 2 );
    PutLe( zip, directorySize, 4 ); PutLe( zip, directoryOffset, 4 ); PutLe( zip, 0, 2 );
}

/*-------------------------------------------------------------------------*/

/** An AMF file of a tetrahedron */
static CORE::CString
MakeAmfText( void )
{GUCEF_TRACE;

    return CORE::CString(
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<amf unit=\"millimeter\" version=\"1.1\">\n"
    " <object id=\"0\">\n"
    "  <mesh>\n"
    "   <vertices>\n"
    "    <vertex><coordinates><x>0</x><y>0</y><z>0</z></coordinates></vertex>\n"
    "    <vertex><coordinates><x>1</x><y>0</y><z>0</z></coordinates></vertex>\n"
    "    <vertex><coordinates><x>0</x><y>1</y><z>0</z></coordinates></vertex>\n"
    "    <vertex><coordinates><x>0</x><y>0</y><z>1</z></coordinates></vertex>\n"
    "   </vertices>\n"
    "   <volume>\n"
    "    <triangle><v1>0</v1><v2>2</v2><v3>1</v3></triangle>\n"
    "    <triangle><v1>0</v1><v2>1</v2><v3>3</v3></triangle>\n"
    "    <triangle><v1>0</v1><v2>3</v2><v3>2</v3></triangle>\n"
    "    <triangle><v1>1</v1><v2>2</v2><v3>3</v3></triangle>\n"
    "   </volume>\n"
    "  </mesh>\n"
    " </object>\n"
    "</amf>\n" );
}

/*-------------------------------------------------------------------------*/

static bool
WriteWorkBytes( const CORE::CString& relativePath, const vector< UInt8 >& bytes )
{GUCEF_TRACE;

    return WriteWorkFile( relativePath, bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

static void
TestAmf( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AMF: the plain file and the zip compressed file (one .amf member, stored and deflated) give the tetrahedron, a zip without or with several .amf members is a refusal" )
    try
    {
        MakeWorkFolder( "amf" );
        REQUIRE( WriteWorkText( "amf/Plain.amf", MakeAmfText() ) );

        // the compressed flavour: the same model in a zip archive, the member stored and as a deflate stream
        for ( UInt32 method=0; method<=8; method += 8 )
        {
            vector< CORE::CString > names;
            vector< CORE::CString > contents;
            names.push_back( "model.amf" );
            contents.push_back( MakeAmfText() );
            vector< UInt8 > zip;
            MakeZip( names, contents, method, zip );
            const CORE::CString file = method ? "amf/Deflated.amf" : "amf/Stored.amf";
            REQUIRE( WriteWorkBytes( file, zip ) );
        }

        const char* const models[] = { "Plain.amf", "Stored.amf", "Deflated.amf" };
        for ( UInt32 f=0; f<sizeof( models ) / sizeof( models[ 0 ] ); ++f )
        {
            try
            {
                CAssetScene scene;
                CConversionReport report;
                const bool imported = ImportWithAssimp( CORE::CString( "work/amf/" ) + models[ f ], "amf", scene, report );
                if ( !imported )
                {
                    const CORE::CString message = CORE::CString( "assetpluginASSIMP_TestApp: the AMF file " ) + models[ f ] + " was not imported";
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, message );
                }
                REQUIRE( imported );
                ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
                ASSERT_TRUE( "amf" == scene.provenance.sourceFormat );
                ASSERT_TRUE( 4 == CountTriangles( scene ) );
                const Int32 node = FindMeshNode( scene );
                REQUIRE( node >= 0 );
                const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
                ASSERT_TRUE( FindVertex( subMesh, 0, 0, 0 ) >= 0 && FindVertex( subMesh, 1, 0, 0 ) >= 0 && FindVertex( subMesh, 0, 1, 0 ) >= 0 && FindVertex( subMesh, 0, 0, 1 ) >= 0 );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        }

        // refusals: a zip archive without an .amf member, and one with two
        {
            vector< CORE::CString > names;
            vector< CORE::CString > contents;
            names.push_back( "readme.txt" );
            contents.push_back( "no model here" );
            vector< UInt8 > zip;
            MakeZip( names, contents, 0, zip );
            REQUIRE( WriteWorkBytes( "amf/NoMember.amf", zip ) );

            names.clear();
            contents.clear();
            names.push_back( "a.amf" );
            names.push_back( "b.amf" );
            contents.push_back( MakeAmfText() );
            contents.push_back( MakeAmfText() );
            MakeZip( names, contents, 0, zip );
            REQUIRE( WriteWorkBytes( "amf/TwoMembers.amf", zip ) );
        }
        const char* const refused[] = { "NoMember.amf", "TwoMembers.amf" };
        for ( UInt32 f=0; f<sizeof( refused ) / sizeof( refused[ 0 ] ); ++f )
        {
            try
            {
                CAssetScene scene;
                CConversionReport report;
                const bool imported = ImportWithAssimp( CORE::CString( "work/amf/" ) + refused[ f ], "amf", scene, report );
                ASSERT_FALSE( imported );
                ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
                ASSERT_TRUE( scene.meshes.empty() );
            }
            catch ( ... )
            {
                ERRORHERE;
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
PerformAssimpImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginASSIMP.Import" );
    TestPluginEntry();
    TestFormatList();
    TestStl();
    TestPly();
    TestOff();
    TestColladaScene();
    TestColladaAnimation();
    TestColladaMaterial();
    TestColladaAxes();
    Test3ds();
    TestXFile();
    TestDamagedFiles();
    TestMd5Mesh();
    TestAmf();
    TestMissingTexture();
}

/*-------------------------------------------------------------------------*/
