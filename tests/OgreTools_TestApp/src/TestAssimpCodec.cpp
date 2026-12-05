/*
 *  OgreTools_TestApp: Test application for the Ogre asset tools and plugins (OgreAssimpConverter, OgreXMLConverter,
 *  OgreMeshUpgrader, OgreCodec_Assimp, OgrePlugin_DotScene)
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

#include <string.h>

#include "Ogre.h"
#include "OgreCodec.h"
#include "OgreRTShaderSystem.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include "TestOgreToolsSupport.h"
#include "TestGltfAsset.h"
#include "TestOgreEnv.h"
#include "TestToolConversion.h"

#include "TestAssimpCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Ogre::String VfsGroup = "OgreToolsVfs";
static const CORE::CString VfsMountPath = "/ogretools_gltf";

/*-------------------------------------------------------------------------*/

static void
TestCodecRegistered( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreCodec_Assimp: the plugin registers the codecs of the formats of Assimp, and not the importers that are left out of the build" )
        try
        {
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "gltf" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "glb" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "fbx" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "obj" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "dae" ) );
            // the importers that are left out of the build
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ifc" ) );
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "usd" ) );
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "m3d" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLoadThroughVfs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreCodec_Assimp: MeshManager loads the .gltf from a GucefVFS archive, with the facts of the asset and the same facts as the converter made" )
        try
        {
            const CORE::CString gltfDir = GetGltfDir();
            ASSERT_FALSE( gltfDir.IsNULLOrEmpty() );

            ASSERT_TRUE( AddVfsResourceLocation( VfsGroup, gltfDir, VfsMountPath ) );

            SMeshFacts facts;
            ASSERT_TRUE( LoadMeshFacts( "ogretest.gltf", VfsGroup, facts ) );
            CheckTestAssetFacts( facts );

            // the converter got the same from the same file
            SMeshFacts converted;
            ASSERT_TRUE( LoadMeshFacts( "ogretest.mesh", "OgreToolsConverted", converted ) );
            ASSERT_TRUE( facts.subMeshCount == converted.subMeshCount );
            ASSERT_TRUE( facts.totalVertexCount == converted.totalVertexCount );
            ASSERT_TRUE( facts.boneCount == converted.boneCount );
            ASSERT_TRUE( facts.firstAnimationName == converted.firstAnimationName );

            // the material of the cube is there and its base colour texture is the one of the glTF
            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( "ogretest.gltf", VfsGroup );
            ASSERT_TRUE( (bool) mesh );
            if ( mesh )
            {
                const Ogre::String materialName = mesh->getSubMesh( 0 )->getMaterialName();
                ASSERT_FALSE( materialName.empty() );
                ASSERT_TRUE( materialName.find( "CubeMaterial" ) != Ogre::String::npos );
                Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( materialName, mesh->getGroup() );
                ASSERT_TRUE( (bool) material );
                bool hasTexture = false;
                if ( material && material->getNumTechniques() > 0 && material->getTechnique( 0 )->getNumPasses() > 0 )
                {
                    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
                    for ( unsigned short i=0; i<pass->getNumTextureUnitStates(); ++i )
                        hasTexture = hasTexture || pass->getTextureUnitState( i )->getTextureName().find( "checker.png" ) != Ogre::String::npos;
                }
                ASSERT_TRUE( hasTexture );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The names of the resource group and the mount of the quads with a normal map */
static const Ogre::String NormalMapGroup = "OgreToolsNormalMap";
static const CORE::CString NormalMapMountPath = "/ogretools_normalmap";

/** What a quad with a normal map is made of */
struct SQuadAsset
{
    bool withUVs;
    bool mirroredU;                 /**< u runs to -X instead of +X */
    bool withNormalMap;
    const float* tangent;           /**< x, y, z, w of the TANGENT of every vertex, no TANGENT when NULL */
    const char* nodeMatrix;         /**< the matrix of the node, column major; none when NULL */
};

/*-------------------------------------------------------------------------*/

/** A glTF of a quad in the XY plane that faces +Z, with the top of its texture (v = 0) at +Y, and no tangents of its own unless asked for */
static CORE::CString
BuildQuadGltf( const SQuadAsset& asset )
{GUCEF_TRACE;

    // 4 vertices: positions, normals, UVs and tangents as floats, then 6 16 bit indices
    float data[ 12+12+8+16 + 3 ];
    static const float corners[ 4 ][ 2 ] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 0, 0 } };
    for ( int i=0; i<4; ++i )
    {
        data[ i*3+0 ] = corners[ i ][ 0 ] - 0.5f;
        data[ i*3+1 ] = 0.5f - corners[ i ][ 1 ];
        data[ i*3+2 ] = 0.0f;
        data[ 12+i*3+0 ] = 0.0f;
        data[ 12+i*3+1 ] = 0.0f;
        data[ 12+i*3+2 ] = 1.0f;
        data[ 24+i*2+0 ] = asset.mirroredU ? 1.0f - corners[ i ][ 0 ] : corners[ i ][ 0 ];
        data[ 24+i*2+1 ] = corners[ i ][ 1 ];
        for ( int c=0; c<4; ++c )
            data[ 32+i*4+c ] = GUCEF_NULL == asset.tangent ? 0.0f : asset.tangent[ c ];
    }
    static const UInt16 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    memcpy( data + 48, indices, sizeof( indices ) );

    CORE::CString attributes = "\"POSITION\":0,\"NORMAL\":1";
    if ( asset.withUVs )
        attributes += ",\"TEXCOORD_0\":2";
    if ( GUCEF_NULL != asset.tangent )
        attributes += ",\"TANGENT\":3";

    CORE::CString json = "{\"asset\":{\"version\":\"2.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],\"nodes\":[{\"mesh\":0";
    if ( GUCEF_NULL != asset.nodeMatrix )
        json += CORE::CString( ",\"matrix\":[" ) + asset.nodeMatrix + "]";
    json += "}],\"meshes\":[{\"primitives\":[{\"attributes\":{" + attributes + "},\"indices\":4,\"material\":0}]}],";
    json += "\"materials\":[{\"name\":\"Quad\"";
    if ( asset.withNormalMap )
        json += ",\"normalTexture\":{\"index\":0}";
    json += "}],\"textures\":[{\"source\":0}],\"images\":[{\"uri\":\"flatnormal.png\"}],";
    json += "\"accessors\":["
            "{\"bufferView\":0,\"componentType\":5126,\"count\":4,\"type\":\"VEC3\",\"min\":[-0.5,-0.5,0],\"max\":[0.5,0.5,0]},"
            "{\"bufferView\":1,\"componentType\":5126,\"count\":4,\"type\":\"VEC3\"},"
            "{\"bufferView\":2,\"componentType\":5126,\"count\":4,\"type\":\"VEC2\"},"
            "{\"bufferView\":3,\"componentType\":5126,\"count\":4,\"type\":\"VEC4\"},"
            "{\"bufferView\":4,\"componentType\":5123,\"count\":6,\"type\":\"SCALAR\"}],";
    json += "\"bufferViews\":["
            "{\"buffer\":0,\"byteOffset\":0,\"byteLength\":48},"
            "{\"buffer\":0,\"byteOffset\":48,\"byteLength\":48},"
            "{\"buffer\":0,\"byteOffset\":96,\"byteLength\":32},"
            "{\"buffer\":0,\"byteOffset\":128,\"byteLength\":64},"
            "{\"buffer\":0,\"byteOffset\":192,\"byteLength\":12}],";
    json += "\"buffers\":[{\"byteLength\":204,\"uri\":\"data:application/octet-stream;base64," + CORE::Base64Encode( data, 204 ) + "\"}]}";
    return json;
}

/*-------------------------------------------------------------------------*/

/** Reads the floats of an element of one vertex of a sub mesh */
static bool
ReadVertexFloats( Ogre::SubMesh* subMesh, Ogre::VertexElementSemantic semantic, size_t vertex, float* values, size_t count )
{GUCEF_TRACE;

    const Ogre::VertexElement* element = subMesh->vertexData->vertexDeclaration->findElementBySemantic( semantic );
    if ( GUCEF_NULL == element || Ogre::VertexElement::getTypeCount( element->getType() ) < count )
        return false;
    Ogre::HardwareVertexBufferSharedPtr buffer = subMesh->vertexData->vertexBufferBinding->getBuffer( element->getSource() );
    unsigned char* base = static_cast<unsigned char*>( buffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
    float* source = GUCEF_NULL;
    element->baseVertexPointerToElement( base + vertex * buffer->getVertexSize(), &source );
    memcpy( values, source, count * sizeof( float ) );
    buffer->unlock();
    return true;
}

/*-------------------------------------------------------------------------*/

/** Asserts that every vertex has the tangent, and a w with which cross( normal, tangent ) * w, as the shaders make it, is the bitangent */
static void
CheckTangents( const Ogre::MeshPtr& mesh, const Ogre::Vector3& tangent, const Ogre::Vector3& bitangent )
{GUCEF_TRACE;

    Ogre::SubMesh* subMesh = mesh->getSubMesh( 0 );
    const Ogre::VertexElement* element = subMesh->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TANGENT );
    ASSERT_TRUE( GUCEF_NULL != element );
    if ( GUCEF_NULL == element )
        return;
    ASSERT_TRUE( Ogre::VET_FLOAT4 == element->getType() );
    for ( size_t v=0; v<4; ++v )
    {
        float n[ 3 ] = { 0, 0, 0 };
        float t[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadVertexFloats( subMesh, Ogre::VES_NORMAL, v, n, 3 ) );
        ASSERT_TRUE( ReadVertexFloats( subMesh, Ogre::VES_TANGENT, v, t, 4 ) );
        const Ogre::Vector3 normal( n[ 0 ], n[ 1 ], n[ 2 ] );
        const Ogre::Vector3 found( t[ 0 ], t[ 1 ], t[ 2 ] );
        ASSERT_TRUE( found.positionEquals( tangent, 0.001f ) );
        ASSERT_TRUE( 1.0f == t[ 3 ] || -1.0f == t[ 3 ] );
        ASSERT_TRUE( ( normal.crossProduct( found ) * t[ 3 ] ).positionEquals( bitangent, 0.001f ) );
    }
}

/*-------------------------------------------------------------------------*/

/** True when the material of the first sub mesh has the NormalMap stage of the shader generator */
static bool
HasNormalMapStage( const Ogre::MeshPtr& mesh )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( mesh->getSubMesh( 0 )->getMaterialName(), mesh->getGroup() );
    Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
    if ( !material || !generator.hasShaderBasedTechnique( *material, Ogre::MSN_DEFAULT, Ogre::MSN_SHADERGEN ) )
        return false;
    return GUCEF_NULL != generator.getRenderState( Ogre::MSN_SHADERGEN, *material, 0 )->getSubRenderState( "NormalMap" );
}

/*-------------------------------------------------------------------------*/

/** Loads a quad of the directory of the test; 'prepare' reads the file ahead through the prepare mode of the codec */
static Ogre::MeshPtr
LoadQuad( const CORE::CString& dir, const CORE::CString& name, const SQuadAsset& asset, bool prepare = false )
{GUCEF_TRACE;

    CORE::CString path = dir;
    CORE::AppendToPath( path, name );
    if ( !WriteTestFile( path, BuildQuadGltf( asset ) ) || !RefreshVfsResourceLocation( NormalMapGroup, NormalMapMountPath ) )
        return Ogre::MeshPtr();

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().create( name.STL_String(), NormalMapGroup );
    if ( prepare )
    {
        Ogre::Any holder( NormalMapGroup );
        Ogre::Codec::getCodec( "gltf" )->decode( Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), NormalMapGroup ), Ogre::Any( &holder ) );
        mesh->getUserObjectBindings().setUserAny( "_AssimpPrepared", holder );
    }
    mesh->load();
    return mesh;
}

/*-------------------------------------------------------------------------*/

static void
TestNormalMappedWithoutTangents( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreCodec_Assimp: a normal mapped mesh gets tangents with the handedness in w, and no NormalMap stage when none can be made" )
        const bool ownGenerator = GUCEF_NULL == Ogre::RTShader::ShaderGenerator::getSingletonPtr();
        try
        {
            ASSERT_TRUE( Ogre::RTShader::ShaderGenerator::initialize() );
            const CORE::CString dir = MakeCleanTestDir( "normalmap" );
            ASSERT_TRUE( AddVfsResourceLocation( NormalMapGroup, dir, NormalMapMountPath ) );

            // no tangents in the file: the top of the texture is at +Y, the u axis at +X or, mirrored, at -X
            SQuadAsset asset = { true, false, true, GUCEF_NULL, GUCEF_NULL };
            Ogre::MeshPtr mesh = LoadQuad( dir, "plain.gltf", asset );
            ASSERT_TRUE( (bool) mesh );
            CheckTangents( mesh, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            ASSERT_TRUE( HasNormalMapStage( mesh ) );

            mesh = LoadQuad( dir, "prepared.gltf", asset, true );
            CheckTangents( mesh, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            ASSERT_TRUE( HasNormalMapStage( mesh ) );

            asset.mirroredU = true;
            mesh = LoadQuad( dir, "mirrored.gltf", asset );
            CheckTangents( mesh, Ogre::Vector3::NEGATIVE_UNIT_X, Ogre::Vector3::UNIT_Y );
            asset.mirroredU = false;

            // the tangents go through the node transform: a quarter turn about Z, and a mirror in X
            asset.nodeMatrix = "0,1,0,0, -1,0,0,0, 0,0,1,0, 0,0,0,1";
            mesh = LoadQuad( dir, "turned.gltf", asset );
            CheckTangents( mesh, Ogre::Vector3::UNIT_Y, Ogre::Vector3::NEGATIVE_UNIT_X );
            asset.nodeMatrix = "-1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1";
            mesh = LoadQuad( dir, "flipped.gltf", asset );
            CheckTangents( mesh, Ogre::Vector3::NEGATIVE_UNIT_X, Ogre::Vector3::UNIT_Y );
            asset.nodeMatrix = GUCEF_NULL;

            // the tangents of the file are kept, with their w: bitangent = cross( +Z, +Y ) * -1 = +X
            static const float fileTangent[ 4 ] = { 0, 1, 0, -1 };
            asset.tangent = fileTangent;
            mesh = LoadQuad( dir, "filetangents.gltf", asset );
            CheckTangents( mesh, Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_X );
            ASSERT_TRUE( HasNormalMapStage( mesh ) );
            asset.tangent = GUCEF_NULL;

            // without UVs there are no tangents: no NormalMap stage and no texture unit of the normal map
            asset.withUVs = false;
            mesh = LoadQuad( dir, "nouvs.gltf", asset );
            ASSERT_TRUE( GUCEF_NULL == mesh->getSubMesh( 0 )->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TANGENT ) );
            ASSERT_FALSE( HasNormalMapStage( mesh ) );
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( mesh->getSubMesh( 0 )->getMaterialName(), mesh->getGroup() );
            ASSERT_TRUE( (bool) material && 0 == material->getTechnique( 0 )->getPass( 0 )->getNumTextureUnitStates() );
            asset.withUVs = true;

            // without a normal map no tangents are made
            asset.withNormalMap = false;
            mesh = LoadQuad( dir, "nonormalmap.gltf", asset );
            ASSERT_TRUE( GUCEF_NULL == mesh->getSubMesh( 0 )->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TANGENT ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( ownGenerator )
            Ogre::RTShader::ShaderGenerator::destroy();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssimpCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreTools.AssimpCodec" );

    TestCodecRegistered();
    TestLoadThroughVfs();
    TestNormalMappedWithoutTangents();
}

/*-------------------------------------------------------------------------*/
