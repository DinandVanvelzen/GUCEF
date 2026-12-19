/*
 *  assetpluginASSIMP_TestApp: tests of the conversion of meshes, skins, morph targets and animations of assimp: scenes built by hand, read by the mesh and animation readers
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

#include "assimp/scene.h"
#include "assimp/mesh.h"
#include "assimp/anim.h"

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetpluginASSIMP_CAssimpNodeMap.h"
#include "assetpluginASSIMP_CAssimpMeshReader.h"
#include "assetpluginASSIMP_CAssimpAnimationReader.h"
#include "TestAssimpSupport.h"
#include "TestAssimpScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::ASSIMP;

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

/** A scene with a root node and one material; it owns everything that is added to it */
static aiScene*
MakeScene( void )
{
    aiScene* scene = new aiScene();
    scene->mRootNode = new aiNode( "root" );
    scene->mNumMaterials = 1;
    scene->mMaterials = new aiMaterial*[ 1 ];
    scene->mMaterials[ 0 ] = new aiMaterial();
    return scene;
}

/*-------------------------------------------------------------------------*/

static aiNode*
AddNode( aiNode* parent, const char* name )
{
    aiNode* node = new aiNode( name );
    node->mParent = parent;
    aiNode** children = new aiNode*[ parent->mNumChildren + 1 ];
    for ( unsigned int c=0; c<parent->mNumChildren; ++c )
        children[ c ] = parent->mChildren[ c ];
    children[ parent->mNumChildren ] = node;
    delete [] parent->mChildren;
    parent->mChildren = children;
    ++parent->mNumChildren;
    return node;
}

/*-------------------------------------------------------------------------*/

/** The index of the mesh in the scene */
static UInt32
AddMesh( aiScene& scene, aiMesh* mesh )
{
    aiMesh** meshes = new aiMesh*[ scene.mNumMeshes + 1 ];
    for ( unsigned int m=0; m<scene.mNumMeshes; ++m )
        meshes[ m ] = scene.mMeshes[ m ];
    meshes[ scene.mNumMeshes ] = mesh;
    delete [] scene.mMeshes;
    scene.mMeshes = meshes;
    return scene.mNumMeshes++;
}

/*-------------------------------------------------------------------------*/

static void
ShowMesh( aiNode& node, UInt32 mesh )
{
    unsigned int* meshes = new unsigned int[ node.mNumMeshes + 1 ];
    for ( unsigned int m=0; m<node.mNumMeshes; ++m )
        meshes[ m ] = node.mMeshes[ m ];
    meshes[ node.mNumMeshes ] = mesh;
    delete [] node.mMeshes;
    node.mMeshes = meshes;
    ++node.mNumMeshes;
}

/*-------------------------------------------------------------------------*/

/** A mesh of one triangle in the XY plane, normals toward +Z, the first material */
static aiMesh*
MakeTriangle( const char* name )
{
    aiMesh* mesh = new aiMesh();
    mesh->mName = name;
    mesh->mPrimitiveTypes = aiPrimitiveType_TRIANGLE;
    mesh->mNumVertices = 3;
    mesh->mVertices = new aiVector3D[ 3 ];
    mesh->mNormals = new aiVector3D[ 3 ];
    mesh->mVertices[ 0 ] = aiVector3D( 0, 0, 0 );
    mesh->mVertices[ 1 ] = aiVector3D( 1, 0, 0 );
    mesh->mVertices[ 2 ] = aiVector3D( 0, 1, 0 );
    for ( UInt32 v=0; v<3; ++v )
        mesh->mNormals[ v ] = aiVector3D( 0, 0, 1 );
    mesh->mNumFaces = 1;
    mesh->mFaces = new aiFace[ 1 ];
    mesh->mFaces[ 0 ].mNumIndices = 3;
    mesh->mFaces[ 0 ].mIndices = new unsigned int[ 3 ];
    mesh->mFaces[ 0 ].mIndices[ 0 ] = 0;
    mesh->mFaces[ 0 ].mIndices[ 1 ] = 1;
    mesh->mFaces[ 0 ].mIndices[ 2 ] = 2;
    mesh->mMaterialIndex = 0;
    return mesh;
}

/*-------------------------------------------------------------------------*/

static void
AddBone( aiMesh& mesh, const char* name, const aiVertexWeight* weights, UInt32 count, Float32 offsetX = 0.0f )
{
    aiBone* bone = new aiBone();
    bone->mName = name;
    bone->mNumWeights = count;
    bone->mWeights = new aiVertexWeight[ count > 0 ? count : 1 ];
    for ( UInt32 w=0; w<count; ++w )
        bone->mWeights[ w ] = weights[ w ];
    bone->mOffsetMatrix.a4 = offsetX;
    aiBone** bones = new aiBone*[ mesh.mNumBones + 1 ];
    for ( unsigned int b=0; b<mesh.mNumBones; ++b )
        bones[ b ] = mesh.mBones[ b ];
    bones[ mesh.mNumBones ] = bone;
    delete [] mesh.mBones;
    mesh.mBones = bones;
    ++mesh.mNumBones;
}

/*-------------------------------------------------------------------------*/

static void
AddAnimMesh( aiMesh& mesh, const char* name, Float32 moveY, Float32 weight )
{
    aiAnimMesh* target = new aiAnimMesh();
    target->mName = name;
    target->mNumVertices = mesh.mNumVertices;
    target->mVertices = new aiVector3D[ mesh.mNumVertices ];
    for ( UInt32 v=0; v<mesh.mNumVertices; ++v )
        target->mVertices[ v ] = mesh.mVertices[ v ];
    target->mVertices[ 0 ].y += moveY;
    target->mWeight = weight;
    aiAnimMesh** targets = new aiAnimMesh*[ mesh.mNumAnimMeshes + 1 ];
    for ( unsigned int a=0; a<mesh.mNumAnimMeshes; ++a )
        targets[ a ] = mesh.mAnimMeshes[ a ];
    targets[ mesh.mNumAnimMeshes ] = target;
    delete [] mesh.mAnimMeshes;
    mesh.mAnimMeshes = targets;
    ++mesh.mNumAnimMeshes;
}

/*-------------------------------------------------------------------------*/

/** The nodes of the assimp scene in the model, as the scene reader does */
static void
MapNodes( const aiNode& node, Int32 parent, CAssimpNodeMap& map, CAssetScene& scene )
{
    const UInt32 index = scene.AddNode( CORE::CString( node.mName.C_Str() ), parent );
    map.Add( &node, index );
    for ( unsigned int c=0; c<node.mNumChildren; ++c )
        MapNodes( *node.mChildren[ c ], (Int32) index, map, scene );
}

/*-------------------------------------------------------------------------*/

static void
ReadMeshesOfNodes( const aiNode& node, const CAssimpNodeMap& map, CAssimpMeshReader& meshes, CAssetScene& scene )
{
    const Int32 index = map.FindByNode( &node );
    if ( index >= 0 && node.mNumMeshes > 0 )
    {
        Int32 mesh = -1;
        Int32 skin = -1;
        if ( meshes.ReadNodeMeshes( node, mesh, skin ) )
        {
            scene.nodes[ index ].mesh = mesh;
            scene.nodes[ index ].skin = skin;
        }
    }
    for ( unsigned int c=0; c<node.mNumChildren; ++c )
        ReadMeshesOfNodes( *node.mChildren[ c ], map, meshes, scene );
}

/*-------------------------------------------------------------------------*/

/** Reads the nodes, then the meshes, then the animations of the scene */
static void
ReadAll( const aiScene& source, CAssetScene& scene, CConversionReport& report )
{
    CAssimpNodeMap map;
    MapNodes( *source.mRootNode, -1, map, scene );
    CAssimpMeshReader meshes( source, map, scene, report );
    ReadMeshesOfNodes( *source.mRootNode, map, meshes, scene );
    CAssimpAnimationReader animations( source, map, scene, report );
    animations.ReadAnimations();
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

static void
TestInfluences( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skin: all influences of a vertex are kept, strongest first and normalised; a vertex without weights is bound to the first joint; the offset matrices are the inverse bind matrices" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* parent = source->mRootNode;
        const char* const names[ 6 ] = { "b0", "b1", "b2", "b3", "b4", "b5" };
        for ( UInt32 b=0; b<6; ++b )
            parent = AddNode( parent, names[ b ] );
        aiNode* holder = AddNode( source->mRootNode, "holder" );
        aiMesh* mesh = MakeTriangle( "skinned" );
        for ( UInt32 b=0; b<6; ++b )
        {
            aiVertexWeight weights[ 2 ];
            UInt32 count = 0;
            weights[ count++ ] = aiVertexWeight( 0, 0.1f * ( b + 1 ) );
            if ( 2 == b )
                weights[ count++ ] = aiVertexWeight( 1, 0.5f );
            AddBone( *mesh, names[ b ], weights, count, (Float32) b );
        }
        ShowMesh( *holder, AddMesh( *source, mesh ) );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 node = FindNodeByName( scene, "holder" );
        REQUIRE( node >= 0 && scene.nodes[ node ].mesh >= 0 && scene.nodes[ node ].skin >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        const CAssetSkin& skin = scene.skins[ scene.nodes[ node ].skin ];

        REQUIRE( 6 == skin.joints.size() && 6 == skin.inverseBindMatrices.size() );
        for ( UInt32 j=0; j<6; ++j )
        {
            ASSERT_TRUE( (Int32) skin.joints[ j ] == FindNodeByName( scene, names[ j ] ) );
            ASSERT_TRUE( Near( skin.inverseBindMatrices[ j ]( 0, 3 ), (Float32) j ) );
        }
        ASSERT_TRUE( skin.skeletonRoot == FindNodeByName( scene, "b0" ) );

        REQUIRE( 6 == subMesh.influencesPerVertex && subMesh.joints.size() == 18 && subMesh.weights.size() == 18 );
        // vertex 0: weights 0.1 .. 0.6 of the joints 0 .. 5, the sum is 2.1
        for ( UInt32 i=0; i<6; ++i )
        {
            ASSERT_TRUE( 5 - i == subMesh.joints[ i ] );
            ASSERT_TRUE( Near( subMesh.weights[ i ], 0.1f * ( 6 - i ) / 2.1f, 1e-5f ) );
        }
        // vertex 1: joint 2 only
        ASSERT_TRUE( 2 == subMesh.joints[ 6 ] && Near( subMesh.weights[ 6 ], 1.0f ) );
        for ( UInt32 i=1; i<6; ++i )
            ASSERT_TRUE( Near( subMesh.weights[ 6 + i ], 0.0f ) );
        // vertex 2: no weights at all: the first joint
        ASSERT_TRUE( 0 == subMesh.joints[ 12 ] && Near( subMesh.weights[ 12 ], 1.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "without a skin weight" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkeletonRoots( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skin: the skeleton root is the one joint without a joint parent; with two such joints there is none; a bone without a node is dropped with a warning; meshes of a node that bind a joint differently are an approximation" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* first = AddNode( source->mRootNode, "r1" );
        aiNode* second = AddNode( source->mRootNode, "r2" );
        AddNode( first, "r1child" );
        aiNode* holder = AddNode( source->mRootNode, "holder" );
        aiMesh* mesh = MakeTriangle( "a" );
        const aiVertexWeight w0( 0, 1.0f );
        AddBone( *mesh, "r1", &w0, 1 );
        AddBone( *mesh, "r2", &w0, 1 );
        AddBone( *mesh, "nowhere", &w0, 1 );
        ShowMesh( *holder, AddMesh( *source, mesh ) );
        // the second mesh of the node binds r1 with another offset
        aiMesh* other = MakeTriangle( "b" );
        AddBone( *other, "r1", &w0, 1, 5.0f );
        ShowMesh( *holder, AddMesh( *source, other ) );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 node = FindNodeByName( scene, "holder" );
        REQUIRE( node >= 0 && scene.nodes[ node ].skin >= 0 );
        const CAssetSkin& skin = scene.skins[ scene.nodes[ node ].skin ];
        ASSERT_TRUE( 2 == skin.joints.size() );
        ASSERT_TRUE( -1 == skin.skeletonRoot );
        ASSERT_TRUE( 2 == scene.meshes[ scene.nodes[ node ].mesh ].subMeshes.size() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "bone nowhere has no node" ) == 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "different offset matrices" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestVertexData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: tangents carry the handedness, V is flipped in every UV set, UV sets and colour sets beyond what the model holds are reported" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* holder = AddNode( source->mRootNode, "holder" );
        aiMesh* mesh = MakeTriangle( "data" );
        mesh->mTangents = new aiVector3D[ 3 ];
        mesh->mBitangents = new aiVector3D[ 3 ];
        for ( UInt32 v=0; v<3; ++v )
        {
            mesh->mTangents[ v ] = aiVector3D( 1, 0, 0 );
            mesh->mBitangents[ v ] = aiVector3D( 0, v == 1 ? -1.0f : 1.0f, 0 );
        }
        // five UV sets, the third with 3 components
        for ( UInt32 set=0; set<5; ++set )
        {
            mesh->mTextureCoords[ set ] = new aiVector3D[ 3 ];
            mesh->mNumUVComponents[ set ] = 2 == set ? 3 : 2;
            for ( UInt32 v=0; v<3; ++v )
                mesh->mTextureCoords[ set ][ v ] = aiVector3D( 0.1f * ( v + 1 ), 0.2f * ( set + 1 ), 0.5f );
        }
        for ( UInt32 set=0; set<2; ++set )
        {
            mesh->mColors[ set ] = new aiColor4D[ 3 ];
            for ( UInt32 v=0; v<3; ++v )
                mesh->mColors[ set ][ v ] = aiColor4D( 0.25f * v, 0.5f, 0.75f, set == 0 ? 1.0f : 0.5f );
        }
        ShowMesh( *holder, AddMesh( *source, mesh ) );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 node = FindNodeByName( scene, "holder" );
        REQUIRE( node >= 0 && scene.nodes[ node ].mesh >= 0 );
        ASSERT_TRUE( "data" == scene.meshes[ scene.nodes[ node ].mesh ].name );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];

        REQUIRE( 12 == subMesh.tangents.size() );
        ASSERT_TRUE( Near( subMesh.tangents[ 0 ], 1.0f ) && Near( subMesh.tangents[ 3 ], 1.0f ) );
        ASSERT_TRUE( Near( subMesh.tangents[ 7 ], -1.0f ) && Near( subMesh.tangents[ 3 ], 1.0f ) && Near( subMesh.tangents[ 11 ], 1.0f ) );

        for ( UInt32 set=0; set<CAssetSubMesh::MaxUvSets; ++set )
        {
            REQUIRE( 6 == subMesh.uvSets[ set ].size() );
            for ( UInt32 v=0; v<3; ++v )
            {
                ASSERT_TRUE( Near( subMesh.uvSets[ set ][ v*2 ], 0.1f * ( v + 1 ) ) );
                ASSERT_TRUE( Near( subMesh.uvSets[ set ][ v*2+1 ], 1.0f - 0.2f * ( set + 1 ) ) );
            }
        }
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "UV set 2 has 3 components" ) == 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "1 UV sets beyond the 4" ) == 1 );

        REQUIRE( 12 == subMesh.colours.size() );
        ASSERT_TRUE( Near( subMesh.colours[ 4 ], 0.25f ) && Near( subMesh.colours[ 7 ], 1.0f ) && Near( subMesh.colours[ 8 ], 0.5f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "1 colour sets beyond the first" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMeshSelection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: meshes of points and lines are skipped with a report, a mesh shown by two nodes is one mesh of the model, a node that shows nothing the model can hold has no mesh" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* shown1 = AddNode( source->mRootNode, "shown1" );
        aiNode* shown2 = AddNode( source->mRootNode, "shown2" );
        aiNode* points = AddNode( source->mRootNode, "points" );
        aiNode* none = AddNode( source->mRootNode, "none" );

        const UInt32 triangle = AddMesh( *source, MakeTriangle( "tri" ) );
        ShowMesh( *shown1, triangle );
        ShowMesh( *shown2, triangle );

        aiMesh* cloud = MakeTriangle( "cloud" );
        cloud->mPrimitiveTypes = aiPrimitiveType_POINT;
        cloud->mFaces[ 0 ].mNumIndices = 1;
        ShowMesh( *points, AddMesh( *source, cloud ) );

        // an index outside the meshes of the scene
        ShowMesh( *none, 99 );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        ASSERT_TRUE( 1 == scene.meshes.size() );
        const Int32 a = FindNodeByName( scene, "shown1" );
        const Int32 b = FindNodeByName( scene, "shown2" );
        REQUIRE( a >= 0 && b >= 0 );
        ASSERT_TRUE( scene.nodes[ a ].mesh >= 0 && scene.nodes[ a ].mesh == scene.nodes[ b ].mesh );
        ASSERT_TRUE( scene.nodes[ FindNodeByName( scene, "points" ) ].mesh < 0 );
        ASSERT_TRUE( scene.nodes[ FindNodeByName( scene, "none" ) ].mesh < 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "points or lines" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMorphTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph targets: animation meshes become deltas with their own name or morph<ordinal>, and the submeshes of a node get the same targets in the same order" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* holder = AddNode( source->mRootNode, "face" );
        aiMesh* first = MakeTriangle( "first" );
        AddAnimMesh( *first, "smile", 0.5f, 0.25f );
        AddAnimMesh( *first, "", -0.25f, 0.0f );
        aiMesh* second = MakeTriangle( "second" );
        AddAnimMesh( *second, "frown", 1.0f, 0.0f );
        ShowMesh( *holder, AddMesh( *source, first ) );
        ShowMesh( *holder, AddMesh( *source, second ) );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 node = FindNodeByName( scene, "face" );
        REQUIRE( node >= 0 && scene.nodes[ node ].mesh >= 0 );
        const CAssetMesh& mesh = scene.meshes[ scene.nodes[ node ].mesh ];
        REQUIRE( 2 == mesh.subMeshes.size() );

        const CAssetSubMesh& a = mesh.subMeshes[ 0 ];
        const CAssetSubMesh& b = mesh.subMeshes[ 1 ];
        REQUIRE( 3 == a.morphTargets.size() && 3 == b.morphTargets.size() );
        const char* const names[ 3 ] = { "smile", "morph1", "frown" };
        for ( UInt32 t=0; t<3; ++t )
        {
            ASSERT_TRUE( names[ t ] == a.morphTargets[ t ].name && names[ t ] == b.morphTargets[ t ].name );
            ASSERT_TRUE( 9 == a.morphTargets[ t ].positionDeltas.size() && 9 == b.morphTargets[ t ].positionDeltas.size() );
        }
        ASSERT_TRUE( Near( a.morphTargets[ 0 ].positionDeltas[ 1 ], 0.5f ) && Near( a.morphTargets[ 0 ].positionDeltas[ 4 ], 0.0f ) );
        ASSERT_TRUE( Near( a.morphTargets[ 0 ].defaultWeight, 0.25f ) );
        ASSERT_TRUE( Near( a.morphTargets[ 1 ].positionDeltas[ 1 ], -0.25f ) );
        // the first submesh has no 'frown', the second has no 'smile': they change nothing there
        for ( UInt32 i=0; i<9; ++i )
            ASSERT_TRUE( Near( a.morphTargets[ 2 ].positionDeltas[ i ], 0.0f ) && Near( b.morphTargets[ 0 ].positionDeltas[ i ], 0.0f ) && Near( b.morphTargets[ 1 ].positionDeltas[ i ], 0.0f ) );
        ASSERT_TRUE( Near( b.morphTargets[ 2 ].positionDeltas[ 1 ], 1.0f ) );
        ASSERT_TRUE( "morph1" == CAssimpMeshReader::GetMorphTargetName( first->mAnimMeshes[ 1 ], 1 ) && "smile" == CAssimpMeshReader::GetMorphTargetName( first->mAnimMeshes[ 0 ], 0 ) );
        ASSERT_TRUE( "morph7" == CAssimpMeshReader::GetMorphTargetName( GUCEF_NULL, 7 ) );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static aiNodeAnim*
MakeNodeAnim( const char* node, UInt32 positions, UInt32 rotations, UInt32 scalings )
{
    aiNodeAnim* channel = new aiNodeAnim();
    channel->mNodeName = node;
    channel->mNumPositionKeys = positions;
    channel->mPositionKeys = new aiVectorKey[ positions > 0 ? positions : 1 ];
    channel->mNumRotationKeys = rotations;
    channel->mRotationKeys = new aiQuatKey[ rotations > 0 ? rotations : 1 ];
    channel->mNumScalingKeys = scalings;
    channel->mScalingKeys = new aiVectorKey[ scalings > 0 ? scalings : 1 ];
    return channel;
}

/*-------------------------------------------------------------------------*/

static aiAnimation*
AddAnimation( aiScene& scene, const char* name, Float64 ticksPerSecond, Float64 duration )
{
    aiAnimation* animation = new aiAnimation();
    animation->mName = name;
    animation->mTicksPerSecond = ticksPerSecond;
    animation->mDuration = duration;
    aiAnimation** animations = new aiAnimation*[ scene.mNumAnimations + 1 ];
    for ( unsigned int a=0; a<scene.mNumAnimations; ++a )
        animations[ a ] = scene.mAnimations[ a ];
    animations[ scene.mNumAnimations ] = animation;
    delete [] scene.mAnimations;
    scene.mAnimations = animations;
    ++scene.mNumAnimations;
    return animation;
}

/*-------------------------------------------------------------------------*/

static void
TestNodeAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: node channels are in seconds, keys that do not advance in time are dropped, a repeating post state is a loop, missing ticks per second are 25 with a report, channels of unknown nodes are dropped, an animation of nothing is no clip" )
    try
    {
        aiScene* source = MakeScene();
        AddNode( source->mRootNode, "mover" );

        aiAnimation* walk = AddAnimation( *source, "walk", 24.0, 24.0 );
        walk->mNumChannels = 1;
        walk->mChannels = new aiNodeAnim*[ 1 ];
        walk->mChannels[ 0 ] = MakeNodeAnim( "mover", 4, 2, 0 );
        aiNodeAnim& channel = *walk->mChannels[ 0 ];
        channel.mPostState = aiAnimBehaviour_REPEAT;
        channel.mPositionKeys[ 0 ] = aiVectorKey( 0.0, aiVector3D( 0, 0, 0 ) );
        channel.mPositionKeys[ 1 ] = aiVectorKey( 12.0, aiVector3D( 1, 2, 3 ) );
        channel.mPositionKeys[ 2 ] = aiVectorKey( 24.0, aiVector3D( 4, 5, 6 ) );
        channel.mPositionKeys[ 3 ] = aiVectorKey( 24.0, aiVector3D( 7, 8, 9 ) );
        channel.mRotationKeys[ 0 ] = aiQuatKey( 0.0, aiQuaternion( 1, 0, 0, 0 ) );
        channel.mRotationKeys[ 1 ] = aiQuatKey( 24.0, aiQuaternion( 0.6f, 0.8f, 0.0f, 0.0f ) );

        // no ticks per second, a channel of a node that does not exist
        aiAnimation* lost = AddAnimation( *source, "lost", 0.0, 10.0 );
        lost->mNumChannels = 1;
        lost->mChannels = new aiNodeAnim*[ 1 ];
        lost->mChannels[ 0 ] = MakeNodeAnim( "ghost", 1, 0, 0 );
        lost->mChannels[ 0 ]->mPositionKeys[ 0 ] = aiVectorKey( 0.0, aiVector3D( 1, 1, 1 ) );

        // no name, no ticks per second, scaling only
        aiAnimation* plain = AddAnimation( *source, "", 0.0, 50.0 );
        plain->mNumChannels = 1;
        plain->mChannels = new aiNodeAnim*[ 1 ];
        plain->mChannels[ 0 ] = MakeNodeAnim( "mover", 0, 0, 2 );
        plain->mChannels[ 0 ]->mScalingKeys[ 0 ] = aiVectorKey( 0.0, aiVector3D( 1, 1, 1 ) );
        plain->mChannels[ 0 ]->mScalingKeys[ 1 ] = aiVectorKey( 50.0, aiVector3D( 2, 2, 2 ) );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 mover = FindNodeByName( scene, "mover" );
        REQUIRE( mover >= 0 );
        REQUIRE( 2 == scene.animations.size() );

        const CAssetAnimation& first = scene.animations[ 0 ];
        ASSERT_TRUE( "walk" == first.name && "walk" == first.sourceTake );
        ASSERT_TRUE( first.loop && !first.sampled );
        ASSERT_TRUE( Near( first.frameRate, 24.0f ) && Near( first.firstFrame, 0.0f ) && Near( first.lastFrame, 24.0f ) );
        const CAssetAnimationChannel* move = FindChannel( first, (UInt32) mover, ANIMATIONPATH_TRANSLATION );
        const CAssetAnimationChannel* turn = FindChannel( first, (UInt32) mover, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != move && GUCEF_NULL != turn );
        REQUIRE( 3 == move->times.size() && 9 == move->values.size() );
        ASSERT_TRUE( Near( move->times[ 0 ], 0.0f ) && Near( move->times[ 1 ], 0.5f ) && Near( move->times[ 2 ], 1.0f ) );
        ASSERT_TRUE( Near( move->values[ 3 ], 1.0f ) && Near( move->values[ 5 ], 3.0f ) && Near( move->values[ 6 ], 4.0f ) );
        REQUIRE( 2 == turn->times.size() && 8 == turn->values.size() );
        // the order of the components of the quaternion in the model is x, y, z, w; assimp gives w first
        ASSERT_TRUE( Near( turn->values[ 3 ], 1.0f ) && Near( turn->values[ 0 ], 0.0f ) );
        ASSERT_TRUE( Near( turn->values[ 4 ], 0.8f ) && Near( turn->values[ 5 ], 0.0f ) && Near( turn->values[ 6 ], 0.0f ) && Near( turn->values[ 7 ], 0.6f ) );
        ASSERT_TRUE( GUCEF_NULL == FindChannel( first, (UInt32) mover, ANIMATIONPATH_SCALE ) );

        // the animation of the ghost is no clip; the unnamed one is the third animation of the file
        const CAssetAnimation& second = scene.animations[ 1 ];
        ASSERT_TRUE( "animation2" == second.name && !second.loop );
        ASSERT_TRUE( Near( second.frameRate, 25.0f ) );
        const CAssetAnimationChannel* scale = FindChannel( second, (UInt32) mover, ANIMATIONPATH_SCALE );
        REQUIRE( GUCEF_NULL != scale && 2 == scale->times.size() );
        ASSERT_TRUE( Near( scale->times[ 1 ], 2.0f ) && Near( scale->values[ 3 ], 2.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "25 is assumed" ) == 2 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "names the node ghost" ) == 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_INFO, "animates nothing" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMeshAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: morph channels become weight channels with the names of the targets, mesh channels become stepped one-hot weights, channels of meshes that no node shows are dropped" )
    try
    {
        aiScene* source = MakeScene();
        aiNode* holder = AddNode( source->mRootNode, "face" );
        aiMesh* mesh = MakeTriangle( "faceMesh" );
        AddAnimMesh( *mesh, "smile", 0.5f, 0.0f );
        AddAnimMesh( *mesh, "", 0.25f, 0.0f );
        ShowMesh( *holder, AddMesh( *source, mesh ) );

        aiAnimation* clip = AddAnimation( *source, "talk", 24.0, 24.0 );
        clip->mNumMorphMeshChannels = 2;
        clip->mMorphMeshChannels = new aiMeshMorphAnim*[ 2 ];
        for ( UInt32 c=0; c<2; ++c )
        {
            clip->mMorphMeshChannels[ c ] = new aiMeshMorphAnim();
            clip->mMorphMeshChannels[ c ]->mName = c == 0 ? "faceMesh" : "elsewhere";
            clip->mMorphMeshChannels[ c ]->mNumKeys = 2;
            clip->mMorphMeshChannels[ c ]->mKeys = new aiMeshMorphKey[ 2 ];
            for ( UInt32 k=0; k<2; ++k )
            {
                aiMeshMorphKey& key = clip->mMorphMeshChannels[ c ]->mKeys[ k ];
                key.mTime = 24.0 * k;
                key.mNumValuesAndWeights = 2 - k;
                key.mValues = new unsigned int[ 2 - k ];
                key.mWeights = new double[ 2 - k ];
                key.mValues[ 0 ] = 0;
                key.mWeights[ 0 ] = 1.0;
                if ( 0 == k )
                {
                    key.mValues[ 1 ] = 1;
                    key.mWeights[ 1 ] = 0.5;
                }
            }
        }
        // the key at 1 second names the target 0 only
        clip->mNumMeshChannels = 1;
        clip->mMeshChannels = new aiMeshAnim*[ 1 ];
        clip->mMeshChannels[ 0 ] = new aiMeshAnim();
        clip->mMeshChannels[ 0 ]->mName = "faceMesh";
        clip->mMeshChannels[ 0 ]->mNumKeys = 2;
        clip->mMeshChannels[ 0 ]->mKeys = new aiMeshKey[ 2 ];
        clip->mMeshChannels[ 0 ]->mKeys[ 0 ] = aiMeshKey( 0.0, 0 );
        clip->mMeshChannels[ 0 ]->mKeys[ 1 ] = aiMeshKey( 12.0, 1 );

        CAssetScene scene;
        CConversionReport report;
        ReadAll( *source, scene, report );
        const Int32 face = FindNodeByName( scene, "face" );
        REQUIRE( face >= 0 && 1 == scene.animations.size() );
        const CAssetAnimation& animation = scene.animations[ 0 ];

        // the weights channels of the node: the morph channel then the mesh channel
        REQUIRE( 2 == animation.channels.size() );
        const CAssetAnimationChannel& morph = animation.channels[ 0 ];
        ASSERT_TRUE( ANIMATIONPATH_WEIGHTS == morph.path && (Int32) morph.targetNode == face );
        REQUIRE( 2 == morph.targetNames.size() );
        ASSERT_TRUE( "smile" == morph.targetNames[ 0 ] && "morph1" == morph.targetNames[ 1 ] );
        REQUIRE( 2 == morph.times.size() && 4 == morph.values.size() );
        ASSERT_TRUE( Near( morph.times[ 1 ], 1.0f ) );
        ASSERT_TRUE( Near( morph.values[ 0 ], 1.0f ) && Near( morph.values[ 1 ], 0.5f ) && Near( morph.values[ 2 ], 1.0f ) && Near( morph.values[ 3 ], 0.0f ) );

        const CAssetAnimationChannel& stepped = animation.channels[ 1 ];
        ASSERT_TRUE( ANIMATIONPATH_WEIGHTS == stepped.path && ANIMATIONINTERPOLATION_STEP == stepped.interpolation );
        REQUIRE( 2 == stepped.times.size() && 4 == stepped.values.size() );
        ASSERT_TRUE( Near( stepped.times[ 1 ], 0.5f ) );
        ASSERT_TRUE( Near( stepped.values[ 0 ], 1.0f ) && Near( stepped.values[ 1 ], 0.0f ) && Near( stepped.values[ 2 ], 0.0f ) && Near( stepped.values[ 3 ], 1.0f ) );

        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "names the mesh elsewhere" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssimpSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginASSIMP.Scene" );
    TestInfluences();
    TestSkeletonRoots();
    TestVertexData();
    TestMeshSelection();
    TestMorphTargets();
    TestNodeAnimation();
    TestMeshAnimation();
}

/*-------------------------------------------------------------------------*/
