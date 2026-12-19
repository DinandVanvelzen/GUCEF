/*
 *  assetpluginUNITY_TestApp: Tests of the conversion of the Unity Cloth component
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnityClothReader.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityCloth.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TText;

const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
const char* const GuidClothPrefab = "f2000000000000000000000000000001";
const char* const PackagePath = "cloth/cloth.unitypackage";

/** The node of the cape: 0 root, 1 the cape with the mesh, 2 a bone with a capsule collider, 3 and 4 bones with spheres */
void
BuildScene( CAssetScene& scene )
{
    scene.AddNode( "Root" );
    scene.AddNode( "Cape", 0 );
    scene.AddNode( "Spine", 0 );
    scene.AddNode( "ArmL", 0 );
    scene.AddNode( "ArmR", 0 );
    scene.skins.push_back( CAssetSkin() );

    // two submeshes; the second repeats two corners of the first (a seam): 8 vertices, 6 positions
    CAssetMesh mesh;
    mesh.name = "CapeMesh";
    const Float32 first[ 12 ] = { 0, 0, 0,  1, 0, 0,  1, 1, 0,  0, 1, 0 };
    const Float32 second[ 12 ] = { 1, 1, 0,  0, 1, 0,  1, 2, 0,  0, 2, 0 };
    for ( UInt32 s=0; s<2; ++s )
    {
        CAssetSubMesh sub;
        sub.positions.assign( 0 == s ? first : second, ( 0 == s ? first : second ) + 12 );
        for ( UInt32 v=0; v<4; ++v )
        {
            sub.normals.push_back( 0.0f ); sub.normals.push_back( 0.0f ); sub.normals.push_back( 1.0f );
        }
        sub.influencesPerVertex = 2;
        for ( UInt32 v=0; v<4; ++v )
        {
            sub.joints.push_back( 0 ); sub.joints.push_back( 1 );
            sub.weights.push_back( 0.75f ); sub.weights.push_back( 0.25f );
        }
        const UInt32 triangles[ 6 ] = { 0, 1, 2,  0, 2, 3 };
        sub.indices.assign( triangles, triangles + 6 );
        mesh.subMeshes.push_back( sub );
    }
    scene.meshes.push_back( mesh );
    scene.nodes[ 1 ].mesh = 0;
    scene.nodes[ 1 ].skin = 0;
    for ( UInt32 n=2; n<=4; ++n )
    {
        CAssetCollider collider;
        collider.shape = 2 == n ? COLLIDERSHAPE_CAPSULE : COLLIDERSHAPE_SPHERE;
        collider.radius = 0.1f;
        scene.nodes[ n ].colliders.push_back( collider );
    }
}

CUnityClothReader::TObjectNodeMap
MakeObjectNodes( void )
{
    CUnityClothReader::TObjectNodeMap nodes;
    nodes[ 900 ] = 2;
    nodes[ 901 ] = 3;
    nodes[ 902 ] = 4;
    nodes[ 903 ] = 0;       // a component of a node that has no collider
    return nodes;
}

/** The Cloth document: 6 coefficients of the welded vertices, a capsule, a sphere pair, one collider that is not in the file */
TText
ClothText( const TText& coefficients )
{
    TText text = YamlHeader;
    text += "--- !u!183 &5000\nCloth:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n"
            "  m_StretchingStiffness: 0.9\n  m_BendingStiffness: 0.25\n  m_UseTethers: 1\n  m_UseGravity: 1\n  m_Damping: 0.4\n"
            "  m_ExternalAcceleration: {x: 0, y: 0, z: 9}\n  m_RandomAcceleration: {x: 0, y: 0, z: 0}\n  m_WorldVelocityScale: 0.5\n  m_WorldAccelerationScale: 0.75\n"
            "  m_Friction: 0.5\n  m_CollisionMassScale: 0\n  m_UseContinuousCollision: 1\n  m_UseVirtualParticles: 1\n  m_SolverFrequency: 120\n  m_SleepThreshold: 0.1\n";
    text += "  m_Coefficients:\n" + coefficients;
    text += "  m_CapsuleColliders:\n  - {fileID: 900}\n  - {fileID: 777}\n  m_SphereColliders:\n  - first: {fileID: 901}\n    second: {fileID: 902}\n"
            "  m_SelfCollisionDistance: 0.02\n  m_SelfCollisionStiffness: 0.2\n  m_SelfAndInterCollisionIndices: 00000000\n"
            "  m_VirtualParticleWeights:\n  - {x: 0.5, y: 0.25, z: 0.25}\n  - {x: 0.25, y: 0.5, z: 0.25}\n  m_VirtualParticleIndices: 0100000002000000\n";
    return text;
}

/** The coefficients of the six welded vertices of the cape: two fixed, three limited, one without limit */
TText
SixCoefficients( void )
{
    TText text;
    const char* const distances[ 6 ] = { "0", "0", "0.1", "0.1", "0.2", "3.4028235e+38" };
    const char* const spheres[ 6 ] = { "0", "0", "0", "0", "0.05", "0" };
    for ( UInt32 c=0; c<6; ++c )
        text += TText( "  - maxDistance: " ) + distances[ c ] + "\n    collisionSphereDistance: " + spheres[ c ] + "\n";
    return text;
}

bool
ParseCloth( const TText& text, CUnityYamlFile& file )
{
    CORE::CString problem;
    return CUnityYamlReader::Parse( text, file, problem ) && GUCEF_NULL != file.FindFirstOfClass( CUnityClothReader::ClothClassId );
}

bool
HasNote( const CORE::CString::StringVector& notes, const char* text )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

const CAssetClothParameter*
FindParameter( const CAssetCloth& cloth, const char* name )
{
    const Int32 index = cloth.FindParameter( name );
    return index < 0 ? GUCEF_NULL : &cloth.parameters[ index ];
}

bool
WriteClothPackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "f2000000000000000000000000000100" );
    // a prefab whose Cloth sits on an object without a mesh
    TText prefab = YamlHeader;
    prefab += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 5000}\n  m_Layer: 0\n  m_Name: Cape\n  m_IsActive: 1\n";
    prefab += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
              "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    const TText clothText = ClothText( SixCoefficients() );
    prefab += clothText.SubstrFromRange( TText( YamlHeader ).Length(), clothText.Length() );
    project.AddText( "Assets/Prefabs/Cape.prefab", GuidClothPrefab, prefab, MakeMeta( GuidClothPrefab, "PrefabImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityClothTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Cloth" );

    GUCEF_TESTFW_TESTCASE( "Cloth: the mesh is welded by position, the render mapping is direct, the triangles and the skinning follow" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        const Int32 index = CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem );
        ASSERT_TRUE( 0 == index && 1 == scene.cloths.size() );
        if ( index < 0 )
            return;
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        CORE::CString validity;
        ASSERT_TRUE( cloth.IsValid( validity ) );
        ASSERT_TRUE( CLOTHSOURCE_UNITY == cloth.source && 0 == cloth.mesh && 0 == cloth.skin && CLOTHMAPPING_DIRECT == cloth.mapping && CORE::CString( "Cape" ) == cloth.name );
        ASSERT_TRUE( 6 == cloth.GetSimVertexCount() && 2 == cloth.subMeshes.size() );

        // the vertices in the order in which the positions first occur; the seam vertices of the second submesh are the same
        const UInt32 expectedMap[ 8 ] = { 0, 1, 2, 3, 2, 3, 4, 5 };
        ASSERT_TRUE( 8 == cloth.renderToSim.size() );
        for ( size_t v=0; v<cloth.renderToSim.size() && v<8; ++v )
            ASSERT_TRUE( expectedMap[ v ] == cloth.renderToSim[ v ] );
        // the first submesh makes (A B C) (A C D), the second (C D E)... the corners (0 2 3) become (2 4 3), (0 ...) stay
        ASSERT_TRUE( 12 == cloth.simTriangles.size() );
        ASSERT_TRUE( 2 == cloth.simTriangles[ 6 ] && 3 == cloth.simTriangles[ 7 ] && 4 == cloth.simTriangles[ 8 ] );
        ASSERT_TRUE( 2 == cloth.simTriangles[ 9 ] && 4 == cloth.simTriangles[ 10 ] && 5 == cloth.simTriangles[ 11 ] );
        ASSERT_TRUE( 18 == cloth.simPositions.size() && 18 == cloth.simNormals.size() );
        ASSERT_TRUE( 1.0f == cloth.simPositions[ 12 ] && 2.0f == cloth.simPositions[ 13 ] && 1.0f == cloth.simNormals[ 17 ] );
        ASSERT_TRUE( 2 == cloth.simInfluencesPerVertex && 12 == cloth.simJoints.size() && 1 == cloth.simJoints[ 1 ] && 0.75f == cloth.simWeights[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the coefficients become the weight maps and the maxDistance parameter, vertices without limit get a large value" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        ASSERT_TRUE( 2 == cloth.weightMaps.size() );
        const Int32 distanceMap = cloth.FindWeightMap( "maxDistance" );
        const Int32 sphereMap = cloth.FindWeightMap( "collisionSphereDistance" );
        ASSERT_TRUE( distanceMap >= 0 && sphereMap >= 0 );
        if ( distanceMap < 0 || sphereMap < 0 )
            return;
        const CAssetClothWeightMap::TFloatVector& values = cloth.weightMaps[ distanceMap ].values;
        ASSERT_TRUE( 6 == values.size() && 0.0f == values[ 0 ] && 0.0f == values[ 1 ] && Near( 0.5f, values[ 2 ] ) && Near( 0.5f, values[ 3 ] ) && Near( 1.0f, values[ 4 ] ) );
        ASSERT_TRUE( Near( CUnityClothReader::UnlimitedDistanceFactor, values[ 5 ], 1.0f ) );
        const CAssetClothParameter* distance = FindParameter( cloth, "maxDistance" );
        ASSERT_TRUE( GUCEF_NULL != distance && distance->isDistance && Near( 0.0f, distance->low ) && Near( 0.2f, distance->high ) && CORE::CString( "maxDistance" ) == distance->weightMap );
        ASSERT_TRUE( HasNote( notes, "have no distance limit" ) );

        // the collision sphere distance is the backstop
        ASSERT_TRUE( 6 == cloth.weightMaps[ sphereMap ].values.size() && Near( 1.0f, cloth.weightMaps[ sphereMap ].values[ 4 ] ) && 0.0f == cloth.weightMaps[ sphereMap ].values[ 3 ] );
        const CAssetClothParameter* radius = FindParameter( cloth, "backstopRadius" );
        const CAssetClothParameter* backstop = FindParameter( cloth, "backstopDistance" );
        ASSERT_TRUE( GUCEF_NULL != radius && GUCEF_NULL != backstop && Near( 0.05f, radius->high ) && Near( 0.05f, backstop->high ) && radius->isDistance );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the tethers run from every moving vertex to the nearest fixed vertex along the edges" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        // C and D are one edge from B and A; E is two edges from B, F two edges and a diagonal from B
        const UInt32 starts[ 7 ] = { 0, 0, 0, 1, 2, 3, 4 };
        ASSERT_TRUE( 7 == cloth.tetherStarts.size() && 4 == cloth.tetherAnchors.size() && 4 == cloth.tetherLengths.size() );
        if ( 7 == cloth.tetherStarts.size() && 4 == cloth.tetherAnchors.size() && 4 == cloth.tetherLengths.size() )
        {
            for ( UInt32 s=0; s<7; ++s )
                ASSERT_TRUE( starts[ s ] == cloth.tetherStarts[ s ] );
            ASSERT_TRUE( 1 == cloth.tetherAnchors[ 0 ] && 0 == cloth.tetherAnchors[ 1 ] && 1 == cloth.tetherAnchors[ 2 ] && 1 == cloth.tetherAnchors[ 3 ] );
            ASSERT_TRUE( Near( 1.0f, cloth.tetherLengths[ 0 ] ) && Near( 1.0f, cloth.tetherLengths[ 1 ] ) && Near( 2.0f, cloth.tetherLengths[ 2 ] ) && Near( 1.4142135f + 1.0f, cloth.tetherLengths[ 3 ] ) );
        }
        const CAssetClothParameter* tether = FindParameter( cloth, "tetherStiffness" );
        ASSERT_TRUE( GUCEF_NULL != tether && Near( 1.0f, tether->low ) );

        // without tethers in the component none are made
        CAssetScene other;
        BuildScene( other );
        TText noTethers = ClothText( SixCoefficients() );
        noTethers = noTethers.ReplaceSubstr( "m_UseTethers: 1", "m_UseTethers: 0" );
        CUnityYamlFile otherFile;
        ASSERT_TRUE( ParseCloth( noTethers, otherFile ) );
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( otherFile.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), other, notes, problem ) );
        ASSERT_TRUE( other.cloths[ 0 ].tetherStarts.empty() && other.cloths[ 0 ].tetherAnchors.empty() && GUCEF_NULL == FindParameter( other.cloths[ 0 ], "tetherStiffness" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the settings become the parameters of the solver" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        const char* const names[] = { "edgeStiffness", "bendingStiffness", "gravityScale", "damping", "friction", "linearVelocityScale", "angularVelocityScale",
                                      "solverFrequency", "sleepThreshold", "selfCollisionThickness", "selfCollisionStiffness" };
        const Float32 values[] = { 0.9f, 0.25f, 1.0f, 0.4f, 0.5f, 0.5f, 0.75f, 120.0f, 0.1f, 0.02f, 0.2f };
        const bool isDistances[] = { false, false, false, false, false, false, false, false, true, true, false };
        for ( UInt32 e=0; e<sizeof( names ) / sizeof( names[ 0 ] ); ++e )
        {
            const CAssetClothParameter* parameter = FindParameter( cloth, names[ e ] );
            ASSERT_TRUE( GUCEF_NULL != parameter );
            if ( GUCEF_NULL != parameter )
                ASSERT_TRUE( Near( values[ e ], parameter->low ) && parameter->isDistance == isDistances[ e ] && parameter->weightMap.IsNULLOrEmpty() );
        }

        // gravity off and no self collision distance
        CAssetScene other;
        BuildScene( other );
        TText text = ClothText( SixCoefficients() );
        text = text.ReplaceSubstr( "m_UseGravity: 1", "m_UseGravity: 0" ).ReplaceSubstr( "m_SelfCollisionDistance: 0.02", "m_SelfCollisionDistance: 0" );
        CUnityYamlFile otherFile;
        ASSERT_TRUE( ParseCloth( text, otherFile ) );
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( otherFile.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), other, notes, problem ) );
        const CAssetClothParameter* gravity = FindParameter( other.cloths[ 0 ], "gravityScale" );
        ASSERT_TRUE( GUCEF_NULL != gravity && Near( 0.0f, gravity->low ) && GUCEF_NULL == FindParameter( other.cloths[ 0 ], "selfCollisionThickness" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the capsule and sphere colliders become collider nodes, a sphere pair is two spheres, unknown colliders are reported" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        ASSERT_TRUE( 3 == cloth.colliderNodes.size() && 2 == cloth.colliderNodes[ 0 ] && 3 == cloth.colliderNodes[ 1 ] && 4 == cloth.colliderNodes[ 2 ] );
        ASSERT_TRUE( scene.IsClothColliderNode( 2 ) && scene.IsClothColliderNode( 4 ) && !scene.IsClothColliderNode( 0 ) );
        ASSERT_TRUE( HasNote( notes, "&777 is not a component of the file" ) && HasNote( notes, "tapered capsules" ) );
        const CORE::CDataNode* facts = cloth.extras.FindChild( "unity" );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "spherePair" ) && CORE::CString( "ArmL" ) == facts->FindChild( "spherePair" )->GetAttributeValueOrChildValueByName( "first" ).AsString() );

        // a collider component on a node without a collider is no collider
        CAssetScene other;
        BuildScene( other );
        other.nodes[ 2 ].colliders.clear();
        CORE::CString::StringVector otherNotes;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), other, otherNotes, problem ) );
        ASSERT_TRUE( 2 == other.cloths[ 0 ].colliderNodes.size() && HasNote( otherNotes, "is not read as a collider" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: what the solver has no counterpart for is kept in the extras and reported" )
    try
    {
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const CAssetCloth& cloth = scene.cloths[ 0 ];
        const CORE::CDataNode* facts = cloth.extras.FindChild( "unity" );
        ASSERT_TRUE( GUCEF_NULL != facts );
        if ( GUCEF_NULL == facts )
            return;
        ASSERT_TRUE( GUCEF_NULL != facts->FindChild( "externalAcceleration" ) && Near( 9.0f, facts->FindChild( "externalAcceleration" )->GetAttributeValueOrChildValueByName( "z" ).AsFloat32( 0.0f ) ) );
        ASSERT_TRUE( GUCEF_NULL == facts->FindChild( "randomAcceleration" ) && 1 == facts->GetAttributeValueOrChildValueByName( "useContinuousCollision" ).AsInt32( 0 ) );
        ASSERT_TRUE( 1 == facts->GetAttributeValueOrChildValueByName( "selfAndInterCollisionIndexCount" ).AsUInt32( 0 ) && 8 == facts->GetAttributeValueOrChildValueByName( "vertexCount" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 6 == facts->GetAttributeValueOrChildValueByName( "weldedVertexCount" ).AsUInt32( 0 ) && 6 == facts->GetAttributeValueOrChildValueByName( "coefficientCount" ).AsUInt32( 0 ) );
        UInt32 weights = 0;
        for ( UInt32 c=0; c<facts->GetNrOfDirectChildNodes(); ++c )
            if ( CORE::CString( "virtualParticleWeight" ) == facts->GetChildAtIndex( c )->GetName() )
                ++weights;
        ASSERT_TRUE( 2 == weights && CORE::CString( "1,2" ) == facts->GetAttributeValueOrChildValueByName( "virtualParticleIndices" ).AsString() );
        ASSERT_TRUE( HasNote( notes, "external acceleration" ) && HasNote( notes, "continuous collision" ) && HasNote( notes, "virtual particles" ) && HasNote( notes, "self and inter collision" ) );
        ASSERT_FALSE( HasNote( notes, "random acceleration" ) || HasNote( notes, "collision mass scale" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: a coefficient per mesh vertex is read through the first vertex of each welded one, any other count leaves the maps out" )
    try
    {
        // 8 coefficients, one per vertex of the mesh: the seam vertices (4 and 5) are ignored, the first vertices count
        TText eight;
        const char* const distances[ 8 ] = { "0", "0", "0.1", "0.1", "9", "9", "0.2", "0.2" };
        for ( UInt32 c=0; c<8; ++c )
            eight += TText( "  - maxDistance: " ) + distances[ c ] + "\n    collisionSphereDistance: 0\n";
        CAssetScene scene;
        BuildScene( scene );
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( eight ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), scene, notes, problem ) );
        const Int32 map = scene.cloths[ 0 ].FindWeightMap( "maxDistance" );
        ASSERT_TRUE( map >= 0 && 6 == scene.cloths[ 0 ].weightMaps[ map ].values.size() );
        if ( map >= 0 && 6 == scene.cloths[ 0 ].weightMaps[ map ].values.size() )
            ASSERT_TRUE( Near( 0.5f, scene.cloths[ 0 ].weightMaps[ map ].values[ 2 ] ) && Near( 1.0f, scene.cloths[ 0 ].weightMaps[ map ].values[ 4 ] ) && Near( 1.0f, scene.cloths[ 0 ].weightMaps[ map ].values[ 5 ] ) );

        // 5 coefficients: no map, the rest converts
        TText five;
        for ( UInt32 c=0; c<5; ++c )
            five += "  - maxDistance: 0.1\n    collisionSphereDistance: 0\n";
        CAssetScene other;
        BuildScene( other );
        CUnityYamlFile otherFile;
        ASSERT_TRUE( ParseCloth( ClothText( five ), otherFile ) );
        CORE::CString::StringVector otherNotes;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( otherFile.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), other, otherNotes, problem ) );
        ASSERT_TRUE( other.cloths[ 0 ].weightMaps.empty() && GUCEF_NULL == FindParameter( other.cloths[ 0 ], "maxDistance" ) && other.cloths[ 0 ].tetherStarts.empty() );
        ASSERT_TRUE( HasNote( otherNotes, "the weight maps are not converted" ) );
        CORE::CString validity;
        ASSERT_TRUE( other.cloths[ 0 ].IsValid( validity ) );

        // no coefficients at all (the maps are the editor's to paint): the component converts without maps and without a note
        CAssetScene none;
        BuildScene( none );
        CUnityYamlFile noneFile;
        ASSERT_TRUE( ParseCloth( ClothText( "" ), noneFile ) );
        CORE::CString::StringVector noneNotes;
        ASSERT_TRUE( 0 == CUnityClothReader::AddCloth( noneFile.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), none, noneNotes, problem ) );
        ASSERT_TRUE( none.cloths[ 0 ].weightMaps.empty() && !HasNote( noneNotes, "weight maps" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: a node without a mesh or without skinning gets no cloth and a problem" )
    try
    {
        CUnityYamlFile file;
        ASSERT_TRUE( ParseCloth( ClothText( SixCoefficients() ), file ) );
        CORE::CString::StringVector notes;
        CORE::CString problem;

        CAssetScene scene;
        BuildScene( scene );
        ASSERT_TRUE( CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 0, MakeObjectNodes(), scene, notes, problem ) < 0 );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && scene.cloths.empty() );

        CAssetScene unskinned;
        BuildScene( unskinned );
        unskinned.nodes[ 1 ].skin = -1;
        ASSERT_TRUE( CUnityClothReader::AddCloth( file.FindFirstOfClass( 183 )->body, 1, MakeObjectNodes(), unskinned, notes, problem ) < 0 );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && unskinned.cloths.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const bool written = WriteClothPackage();

    GUCEF_TESTFW_TESTCASE( "Cloth: the prefab reader dispatches the component: on an object without a mesh it is reported, not left to the extras of the node" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "clothprefab";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/cloth/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        scene.name = "Cape";
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        importer.GetDefaultSettings( settings );
        scene.settings = settings;
        CConversionReport report;
        report.SelectAsset( "Assets/Prefabs/Cape.prefab" );
        ASSERT_TRUE( importer.Import( context.ToVfsPath( "Assets/Prefabs/Cape.prefab" ), context, scene, report ) );
        ASSERT_TRUE( scene.cloths.empty() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "the Cloth is not converted: the node has no mesh" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "Cloth components have no element" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
