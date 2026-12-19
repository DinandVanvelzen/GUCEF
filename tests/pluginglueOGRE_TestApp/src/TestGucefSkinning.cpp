/*
 *  pluginglueOGRE_TestApp: tests of the pluginglueOGRE plugin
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

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <algorithm>

#include "OgreRoot.h"
#include "OgreRenderTexture.h"
#include "OgreRenderWindow.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreLight.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreHardwareBufferManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreException.h"
#include "OgreScriptCompiler.h"
#include "OgreTechnique.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#include "gucef_test_framework.h"
#include "gucefCORE.h"
#include "gucefVFS.h"

#include "pluginglueOGRE_pluginAPI.h"
#include "pluginglueOGRE_COgreRootSetup.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_CSkinningLayout.h"
#include "pluginglueOGRE_CSkinningPaletteTexture.h"
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#include "pluginglueOGRE_CInstanceCellPartition.h"
#include "gucefSFX_CInstanceBatchFile.h"
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#include "pluginglueOGRE_CInstancedCellRenderable.h"

#include "TestSupport.h"
#include "TestGucefSkinning.h"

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

namespace {

typedef PLUGINGLUE::OGRE::CSkinningLayout               TLayout;
typedef PLUGINGLUE::OGRE::CSkinningPaletteTexture       TPalette;
typedef PLUGINGLUE::OGRE::CGucefSkinningSubRenderState  TState;

const char* const OgrePluginGroup = "ogreskinningtests";
const char* const TestGroup = "pluginglueOGRE_TestApp.SkinningTests";
const UInt32 ViewSize = 256;
const char* const ShadowGroundName = "SkinShadowGround";
const UInt32 BoneCount = 24;
const UInt32 GridSide = 16;

/** One vertex of the synthetic mesh with its influences */
struct SVertex
{
    Float32 position[ 3 ];
    Float32 normal[ 3 ];
    UInt32 count;
    UInt16 handles[ 16 ];
    Float32 weights[ 16 ];
};
typedef GUCEF::vector< SVertex > TVertexVector;

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/** The matrix of bone b: turned about z and x, scaled uniformly, moved; the rows of the 3x4 matrix */
void
MakeMatrix( UInt32 b, Float32 rows[ 12 ] )
{GUCEF_TRACE;

    const Float32 a = 0.55f * (Float32) sin( 0.9 * b + 0.3 );
    const Float32 c = 0.45f * (Float32) cos( 0.6 * b + 0.1 );
    const Float32 s = 1.0f + 0.05f * (Float32) ( b % 3 );
    const Float32 ca = cosf( a ), sa = sinf( a ), cc = cosf( c ), sc = sinf( c );
    // R = Rz( a ) * Rx( c )
    const Float32 r[ 3 ][ 3 ] = { { ca, -sa * cc, sa * sc }, { sa, ca * cc, -ca * sc }, { 0.0f, sc, cc } };
    const Float32 t[ 3 ] = { 0.35f * (Float32) sin( 1.3 * b ), 0.35f * (Float32) cos( 0.7 * b ), 0.25f * (Float32) sin( 0.4 * b + 1.0 ) };
    for ( UInt32 i=0; i<3; ++i )
    {
        for ( UInt32 j=0; j<3; ++j )
            rows[ 4 * i + j ] = s * r[ i ][ j ];
        rows[ 4 * i + 3 ] = t[ i ];
    }
}

/** A grid of vertices in the xy plane with a leaning normal, each with 'influences' weighted bones */
void
MakeVertices( UInt32 influences, TVertexVector& vertices )
{GUCEF_TRACE;

    vertices.clear();
    for ( UInt32 y=0; y<GridSide; ++y )
    {
        for ( UInt32 x=0; x<GridSide; ++x )
        {
            const UInt32 v = y * GridSide + x;
            SVertex vertex;
            memset( &vertex, 0, sizeof( vertex ) );
            vertex.position[ 0 ] = 3.0f * x / ( GridSide - 1 ) - 1.5f;
            vertex.position[ 1 ] = 3.0f * y / ( GridSide - 1 ) - 1.5f;
            vertex.position[ 2 ] = 0.0f;
            Float32 n[ 3 ] = { 0.3f * sinf( 0.8f * x ), 0.3f * cosf( 0.6f * y ), 1.0f };
            const Float32 len = sqrtf( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
            for ( UInt32 i=0; i<3; ++i )
                vertex.normal[ i ] = n[ i ] / len;
            vertex.count = influences;
            Float32 total = 0.0f;
            for ( UInt32 k=0; k<influences; ++k )
            {
                vertex.handles[ k ] = (UInt16) ( ( v + 5 * k ) % BoneCount );
                vertex.weights[ k ] = 1.0f + (Float32) ( ( v * 13 + k * 7 ) % 9 );
                total += vertex.weights[ k ];
            }
            for ( UInt32 k=0; k<influences; ++k )
                vertex.weights[ k ] /= total;
            vertices.push_back( vertex );
        }
    }
}

/** The four strongest influences, renormalised: the vertices of the control */
void
Truncate( const TVertexVector& source, TVertexVector& truncated )
{GUCEF_TRACE;

    truncated = source;
    for ( size_t v=0; v<truncated.size(); ++v )
    {
        SVertex& vertex = truncated[ v ];
        for ( UInt32 a=0; a<vertex.count; ++a )
            for ( UInt32 b=a+1; b<vertex.count; ++b )
                if ( vertex.weights[ b ] > vertex.weights[ a ] )
                {
                    std::swap( vertex.weights[ a ], vertex.weights[ b ] );
                    std::swap( vertex.handles[ a ], vertex.handles[ b ] );
                }
        vertex.count = std::min< UInt32 >( vertex.count, 4 );
        Float32 total = 0.0f;
        for ( UInt32 k=0; k<vertex.count; ++k )
            total += vertex.weights[ k ];
        for ( UInt32 k=0; k<vertex.count; ++k )
            vertex.weights[ k ] /= total;
    }
}

/** The CPU reference: the weighted sum of the matrices of the palette moves the position, its 3x3 part the normal (normalised) */
void
SkinOnCpu( const TPalette& palette, UInt32 base, const SVertex& vertex, Float32 position[ 3 ], Float32 normal[ 3 ] )
{GUCEF_TRACE;

    Float32 sum[ 12 ];
    memset( sum, 0, sizeof( sum ) );
    for ( UInt32 k=0; k<vertex.count; ++k )
    {
        Float32 rows[ 12 ];
        palette.GetMatrix( base + vertex.handles[ k ], rows );
        for ( UInt32 i=0; i<12; ++i )
            sum[ i ] += vertex.weights[ k ] * rows[ i ];
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        position[ i ] = sum[ 4 * i ] * vertex.position[ 0 ] + sum[ 4 * i + 1 ] * vertex.position[ 1 ] + sum[ 4 * i + 2 ] * vertex.position[ 2 ] + sum[ 4 * i + 3 ];
        normal[ i ] = sum[ 4 * i ] * vertex.normal[ 0 ] + sum[ 4 * i + 1 ] * vertex.normal[ 1 ] + sum[ 4 * i + 2 ] * vertex.normal[ 2 ];
    }
    const Float32 len = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
    for ( UInt32 i=0; i<3; ++i )
        normal[ i ] /= len;
}

/**
 *  A mesh of the grid. 'skinned': the vertex layout of CSkinningLayout with 'slots' influences (the groups after the first in
 *  the texture coordinate sets 'sets'); else position and normal of 'positions' and 'normals' (the reference)
 */
void
MakeMesh( const char* name, const TVertexVector& vertices, bool skinned, UInt32 slots, const TLayout::TSetVector& sets, const GUCEF::vector< Float32 >* positions, const GUCEF::vector< Float32 >* normals )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, TestGroup );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    subMesh->vertexData = data;
    data->vertexCount = vertices.size();
    Ogre::VertexDeclaration* declaration = data->vertexDeclaration;
    size_t offset = 0;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += 12;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    offset += 12;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
    offset += 8;
    const UInt32 groups = TLayout::GetGroupCount( slots );
    if ( skinned )
    {
        declaration->addElement( 0, offset, Ogre::VET_USHORT4, Ogre::VES_BLEND_INDICES );
        offset += 8;
        declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS );
        offset += 16;
        for ( UInt32 g=1; g<groups; ++g )
        {
            declaration->addElement( 0, offset, Ogre::VET_USHORT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) sets[ 2 * ( g - 1 ) ] );
            offset += 8;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) sets[ 2 * ( g - 1 ) + 1 ] );
            offset += 16;
        }
    }
    GUCEF::vector< UInt8 > bytes( offset * vertices.size(), 0 );
    for ( size_t v=0; v<vertices.size(); ++v )
    {
        UInt8* at = &bytes[ v * offset ];
        const Float32* p = GUCEF_NULL != positions ? &(*positions)[ v * 3 ] : vertices[ v ].position;
        const Float32* n = GUCEF_NULL != normals ? &(*normals)[ v * 3 ] : vertices[ v ].normal;
        memcpy( at, p, 12 ); at += 12;
        memcpy( at, n, 12 ); at += 12;
        at += 8;
        if ( !skinned )
            continue;
        for ( UInt32 g=0; g<groups; ++g )
        {
            UInt16 handles[ 4 ] = { 0, 0, 0, 0 };
            Float32 weights[ 4 ] = { 0, 0, 0, 0 };
            for ( UInt32 k=0; k<4; ++k )
            {
                if ( 4 * g + k < vertices[ v ].count )
                {
                    handles[ k ] = vertices[ v ].handles[ 4 * g + k ];
                    weights[ k ] = vertices[ v ].weights[ 4 * g + k ];
                }
            }
            memcpy( at, handles, 8 ); at += 8;
            memcpy( at, weights, 16 ); at += 16;
        }
    }
    Ogre::HardwareVertexBufferSharedPtr buffer = buffers.createVertexBuffer( offset, vertices.size(), Ogre::HBU_GPU_ONLY, true );
    buffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, buffer );

    GUCEF::vector< UInt16 > indices;
    for ( UInt32 y=0; y+1<GridSide; ++y )
        for ( UInt32 x=0; x+1<GridSide; ++x )
        {
            const UInt16 i = (UInt16) ( y * GridSide + x );
            const UInt16 quad[ 6 ] = { i, (UInt16) ( i + 1 ), (UInt16) ( i + GridSide ), (UInt16) ( i + 1 ), (UInt16) ( i + GridSide + 1 ), (UInt16) ( i + GridSide ) };
            indices.insert( indices.end(), quad, quad + 6 );
        }
    subMesh->indexData->indexStart = 0;
    subMesh->indexData->indexCount = indices.size();
    subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
    subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -4, -4, -4 ), Ogre::Vector3( 4, 4, 4 ) ), false );
    mesh->_setBoundingSphereRadius( 7.0f );
}

void
ParseMaterialScript( const Ogre::String& script )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
}

Ogre::String
MaterialScript( const char* name, const Ogre::String& skinning )
{GUCEF_TRACE;

    return Ogre::String( "material " ) + name + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   cull_hardware none\n   cull_software none\n"
           "   ambient 0.2 0.2 0.2 1\n   diffuse 0.8 0.6 0.4 1\n   specular 0 0 0 1 0\n   rtshader_system\n   {\n    lighting_stage per_pixel\n" + skinning + "   }\n  }\n }\n}\n";
}

/** One entity seen from the front by a perspective camera into a texture; the pixels come back */
bool
Draw( const char* mesh, const char* material, const char* textureName, UInt32* paletteBase, GUCEF::vector< UInt8 >& pixels )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, 7 ) );
    cameraNode->attachObject( camera );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.4f, -0.5f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );
    Ogre::Entity* entity = sceneManager->createEntity( "grid", mesh, TestGroup );
    entity->setMaterialName( material, TestGroup );
    if ( GUCEF_NULL != paletteBase )
        TState::SetPaletteBase( *entity->getSubEntity( 0 ), *paletteBase );
    sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        target->update();
    }
    pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    return true;
}

/** A lit material that receives the texture shadows of the scene, made with the sub render states of the shader generator */
bool
MakeShadowReceiverMaterial( const char* name, Ogre::SceneManager* sceneManager )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, TestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setDiffuse( 0.8f, 0.8f, 0.8f, 1.0f );
    pass->setAmbient( 0.2f, 0.2f, 0.2f );
    pass->setSpecular( Ogre::ColourValue::Black );
    ShaderGenerator& generator = ShaderGenerator::getSingleton();
    generator._setActiveSceneManager( sceneManager );
    TargetRenderStatePtr state( new TargetRenderState() );
    state->setLightCount( 1 );
    state->link( { SRS_TRANSFORM, SRS_VERTEX_COLOUR, SRS_PER_PIXEL_LIGHTING }, pass, pass );
    RenderState shadow;
    shadow.addTemplateSubRenderState( generator.createSubRenderState( SRS_SHADOW_MAPPING ) );
    state->link( shadow, pass, pass );
    state->acquirePrograms( pass );
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    material->load();
    return material->getNumSupportedTechniques() > 0;
}

/** The ground material goes before the shader generator: the target render state lives in the user bindings of the pass */
void
DropShadowReceiverMaterial( const char* name )
{GUCEF_TRACE;

    Ogre::MaterialPtr ground = Ogre::MaterialManager::getSingleton().getByName( name, TestGroup );
    if ( !ground )
        return;
    for ( unsigned short t=0; t<ground->getNumTechniques(); ++t )
        for ( unsigned short p=0; p<ground->getTechnique( t )->getNumPasses(); ++p )
            ground->getTechnique( t )->getPass( p )->getUserObjectBindings().eraseUserAny( Ogre::RTShader::TargetRenderState::UserKey );
    Ogre::MaterialManager::getSingleton().remove( ground );
}

/**
 *  The scene of the shadow tests: a directional light that shines along (0.9, -1, 0), the shadow camera close to the scene
 *  (the default distance of 10000 leaves the 16 bits depth texture steps of more than a unit, as thick as the scene, so the
 *  shadow of a thin object depends on the rounding of its depth), and a ground below the origin that receives the shadow,
 *  seen from above and in front. The light shines in the plane of the unposed grid: the shadow of the grid as it is in the
 *  file has no area. 'ok' is false when the receiver cannot be made.
 */
Ogre::SceneManager*
MakeShadowScene( Ogre::Camera*& camera, bool& ok )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
    sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
    sceneManager->setShadowTextureSettings( 1024, 1, Ogre::PF_DEPTH16 );
    sceneManager->setShadowFarDistance( 60.0f );
    sceneManager->setShadowDirectionalLightExtrusionDistance( 40.0f );
    camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.9f ) );
    Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 3, 9 ) );
    cameraNode->attachObject( camera );
    cameraNode->lookAt( Ogre::Vector3( 0, -1, -1 ), Ogre::Node::TS_WORLD );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    light->setShadowNearClipDistance( 1.0f );
    light->setShadowFarClipDistance( 100.0f );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( 0.9f, -1.0f, 0.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    ok = MakeShadowReceiverMaterial( ShadowGroundName, sceneManager );
    Ogre::MeshManager::getSingleton().createPlane( "SkinShadowGroundMesh", TestGroup, Ogre::Plane( Ogre::Vector3::UNIT_Y, 0 ), 30.0f, 30.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Z );
    Ogre::Entity* ground = sceneManager->createEntity( "ground", "SkinShadowGroundMesh", TestGroup );
    ground->setMaterialName( ShadowGroundName, TestGroup );
    ground->setCastShadows( false );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, -3, 0 ) )->attachObject( ground );
    return sceneManager;
}

/** Draws the scene of MakeShadowScene() into a texture, hands the pixels back and destroys the scene; 'builder' (when set) made objects in the scene and is cleared before */
void
RenderShadowScene( Ogre::SceneManager* sceneManager, Ogre::Camera* camera, const char* textureName, GUCEF::vector< UInt8 >& pixels, PLUGINGLUE::OGRE::CInstanceBatchBuilder* builder )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        target->update();
    }
    pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    DropShadowReceiverMaterial( ShadowGroundName );
    Ogre::MeshManager::getSingleton().remove( "SkinShadowGroundMesh", TestGroup );
    if ( GUCEF_NULL != builder )
        builder->Clear();
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/**
 *  The grid entity (casting a texture shadow, when 'castShadows') over a ground below it that receives the shadow, seen from
 *  above and in front. 'makeCaster': the skinned shadow caster of the material is made first (EnsureShadowCaster()).
 */
bool
DrawShadowScene( const char* mesh, const char* material, const char* textureName, UInt32* paletteBase, bool makeCaster, bool castShadows, GUCEF::vector< UInt8 >& pixels )
{GUCEF_TRACE;

    Ogre::Camera* camera = GUCEF_NULL;
    bool ok = true;
    Ogre::SceneManager* sceneManager = MakeShadowScene( camera, ok );
    Ogre::Entity* entity = sceneManager->createEntity( "grid", mesh, TestGroup );
    entity->setMaterialName( material, TestGroup );
    entity->setCastShadows( castShadows );
    if ( GUCEF_NULL != paletteBase )
        TState::SetPaletteBase( *entity->getSubEntity( 0 ), *paletteBase );
    sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
    if ( makeCaster )
    {
        CORE::CString problem;
        const bool made = TState::EnsureShadowCaster( *entity->getSubEntity( 0 )->getMaterial(), problem ).get() != GUCEF_NULL;
        if ( !made )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning shadow test: " << problem );
        ok = ok && made;
    }
    RenderShadowScene( sceneManager, camera, textureName, pixels, GUCEF_NULL );
    return ok;
}

/**
 *  Two grids side by side over the ground, the left one at x = -2.2 with the palette block 'baseLeft' and the right one at
 *  x = 2.2 with 'baseRight', both casting a texture shadow when 'castShadows'. Instanced: the skinned mesh 'meshLeft' (the name
 *  of a mesh of the group, ends with ".mesh") is built by CInstanceBatchBuilder as a batch of two instances of 'material', which
 *  clones the material with the instanced transform and gives it a shadow caster of its own, and the palette bases are set per
 *  instance. Else the two meshes as they are (the CPU skinned reference) as two entities.
 */
bool
DrawTwoGridsShadow( bool instanced, bool castShadows, const char* meshLeft, const char* meshRight, const char* material, UInt32 baseLeft, UInt32 baseRight, const char* textureName,
                    GUCEF::vector< UInt8 >& pixels, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::Camera* camera = GUCEF_NULL;
    bool ok = true;
    Ogre::SceneManager* sceneManager = MakeShadowScene( camera, ok );
    PLUGINGLUE::OGRE::CInstanceBatchBuilder builder;
    if ( instanced )
    {
        SFX::CInstanceBatchFile::SBatch batch;
        batch.name = "skinshadow";
        batch.mesh = meshLeft;
        batch.materials.push_back( material );
        batch.castShadows = castShadows;
        const Float32 rotation[ 4 ] = { 0, 0, 0, 1 }, scale[ 3 ] = { 1, 1, 1 };
        const Float32 left[ 3 ] = { -2.2f, 0, 0 }, right[ 3 ] = { 2.2f, 0, 0 };
        batch.AddInstance( left, rotation, scale );
        batch.AddInstance( right, rotation, scale );
        SFX::CInstanceBatchFile::ComputeOriginAndBounds( batch );
        bool made = builder.Build( *sceneManager, *sceneManager->getRootSceneNode(), batch, TestGroup, problem );
        // the cells of the batch: the palette bases go in the order of the instances of each cell
        const UInt32 objects = made ? builder.GetBuiltObjectCount( 0 ) : 0;
        made = made && objects > 0;
        for ( UInt32 o=0; o<objects && made; ++o )
        {
            const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
            PLUGINGLUE::OGRE::CInstancedCellRenderable* cell = builder.GetBuiltObject( 0, o, instances );
            if ( GUCEF_NULL == cell || GUCEF_NULL == instances || !cell->IsSkinned() )
            {
                problem = "the object " + CORE::UInt32ToString( o ) + " of the batch is not skinned";
                made = false;
                break;
            }
            PLUGINGLUE::OGRE::CInstancedCellRenderable::TUInt32Vector bases;
            for ( size_t n=0; n<instances->size(); ++n )
                bases.push_back( 0 == (*instances)[ n ] ? baseLeft : baseRight );
            made = cell->SetPaletteBases( bases, problem );
        }
        ok = ok && made;
    }
    else
    {
        const char* meshes[ 2 ] = { meshLeft, meshRight };
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Entity* entity = sceneManager->createEntity( i == 0 ? "left" : "right", meshes[ i ], TestGroup );
            entity->setMaterialName( material, TestGroup );
            entity->setCastShadows( castShadows );
            sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( i == 0 ? -2.2f : 2.2f, 0, 0 ) )->attachObject( entity );
        }
    }
    if ( ok )
    {
        RenderShadowScene( sceneManager, camera, textureName, pixels, &builder );
    }
    else
    {
        builder.Clear();
        DropShadowReceiverMaterial( ShadowGroundName );
        Ogre::MeshManager::getSingleton().remove( "SkinShadowGroundMesh", TestGroup );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/**
 *  Two grids side by side, the left one at x = -2.2 with the palette block 'baseLeft' and the right one at x = 2.2 with
 *  'baseRight'. Instanced: one drawing of the skinned mesh 'meshLeft' by two instances of CInstancedCellRenderable with the
 *  palette bases per instance. Else the two meshes as they are (the CPU skinned reference) as two entities.
 */
bool
DrawTwoGrids( bool instanced, const char* meshLeft, const char* meshRight, const char* material, UInt32 baseLeft, UInt32 baseRight, const char* textureName,
              GUCEF::vector< UInt8 >& pixels, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, 11 ) )->attachObject( camera );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.4f, -0.5f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    bool ok = true;
    PLUGINGLUE::OGRE::CInstancedCellRenderable* cell = GUCEF_NULL;
    if ( instanced )
    {
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( meshLeft, TestGroup );
        PLUGINGLUE::OGRE::CInstancedCellRenderable::TMaterialVector materials;
        materials.push_back( Ogre::MaterialManager::getSingleton().getByName( material, TestGroup ) );
        const Float32 meshRows[ 12 ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
        const Float32 instanceRows[ 24 ] = { 1, 0, 0, -2.2f, 0, 1, 0, 0, 0, 0, 1, 0,   1, 0, 0, 2.2f, 0, 1, 0, 0, 0, 0, 1, 0 };
        const Float32 boundsMin[ 3 ] = { -5, -3, -3 }, boundsMax[ 3 ] = { 5, 3, 3 };
        cell = GUCEF_NEW PLUGINGLUE::OGRE::CInstancedCellRenderable( "SkinInstancedCell" );
        ok = cell->Initialize( mesh, materials, meshRows, instanceRows, 2, boundsMin, boundsMax, 0.0f, 0.0f, problem );
        PLUGINGLUE::OGRE::CInstancedCellRenderable::TUInt32Vector bases;
        bases.push_back( baseLeft );
        bases.push_back( baseRight );
        ok = ok && cell->IsSkinned() && cell->SetPaletteBases( bases, problem );
        if ( ok )
        {
            cell->_notifyManager( sceneManager );
            sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( cell );
        }
    }
    else
    {
        const char* meshes[ 2 ] = { meshLeft, meshRight };
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Entity* entity = sceneManager->createEntity( i == 0 ? "left" : "right", meshes[ i ], TestGroup );
            entity->setMaterialName( material, TestGroup );
            sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( i == 0 ? -2.2f : 2.2f, 0, 0 ) )->attachObject( entity );
        }
    }

    if ( ok )
    {
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
        target->setAutoUpdated( false );
        Ogre::Viewport* viewport = target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            target->update();
        }
        pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
        target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
        target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( texture );
    }
    if ( GUCEF_NULL != cell )
    {
        if ( GUCEF_NULL != cell->getParentSceneNode() )
            cell->getParentSceneNode()->detachObject( cell );
        GUCEF_DELETE cell;
    }
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    return ok;
}

/*-------------------------------------------------------------------------*/

/** The pixels where two pictures differ by more than 'tolerance' in a channel (the shadow: the picture with it against the picture without) */
void
MakeMask( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, UInt32 tolerance, GUCEF::vector< UInt8 >& mask, UInt32& count )
{GUCEF_TRACE;

    mask.assign( (size_t) ViewSize * ViewSize, 0 );
    count = 0;
    if ( a.size() != (size_t) ViewSize * ViewSize * 4 || b.size() != a.size() )
        return;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 va = a[ p * 4 + c ], vb = b[ p * 4 + c ];
            if ( (UInt32) ( va > vb ? va - vb : vb - va ) > tolerance )
                mask[ p ] = 1;
        }
    for ( size_t p=0; p<mask.size(); ++p )
        count += mask[ p ];
}

/** The number of pixels in one of two masks and not in the other */
UInt32
CountExclusive( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t p=0; p<a.size(); ++p )
        count += a[ p ] != b[ p ] ? 1 : 0;
    return count;
}

/** The pixels that differ by more than 'tolerance' in a channel, and the pixels that are not background in either image */
void
Compare( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, UInt32 tolerance, UInt32& different, UInt32& covered )
{GUCEF_TRACE;

    different = 0;
    covered = 0;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
    {
        bool isCovered = false;
        bool isDifferent = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 va = a[ p * 4 + c ], vb = b[ p * 4 + c ];
            if ( va > 8 || vb > 8 )
                isCovered = true;
            if ( (UInt32) ( va > vb ? va - vb : vb - va ) > tolerance )
                isDifferent = true;
        }
        covered += isCovered ? 1 : 0;
        different += isDifferent ? 1 : 0;
    }
}

/*-------------------------------------------------------------------------*/

void
TestRules( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skinning: the groups and texture coordinate sets of 0 to 17 influences; the free sets skip the tangent set and the sets of the material" )
        try
        {
            const UInt32 groups[ 18 ] = { 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 0 };
            for ( UInt32 n=0; n<=17; ++n )
            {
                ASSERT_TRUE( groups[ n ] == TLayout::GetGroupCount( n ) );
                ASSERT_TRUE( ( groups[ n ] > 1 ? 2 * ( groups[ n ] - 1 ) : 0 ) == TLayout::GetExtraSetCount( n ) );
            }
            TLayout::TSetVector sets;
            CORE::CString problem;
            ASSERT_TRUE( TLayout::ChooseExtraSets( 3, 4, sets, problem ) && sets.empty() );
            ASSERT_TRUE( TLayout::ChooseExtraSets( 1, 16, sets, problem ) );
            ASSERT_TRUE( 6 == sets.size() && 1 == sets[ 0 ] && 2 == sets[ 1 ] && 3 == sets[ 2 ] && 4 == sets[ 3 ] && 5 == sets[ 4 ] && 7 == sets[ 5 ] );
            ASSERT_TRUE( TLayout::ChooseExtraSets( 5, 8, sets, problem ) && 2 == sets.size() && 5 == sets[ 0 ] && 7 == sets[ 1 ] );
            // 16 influences with two sets of the material, 12 with four and 8 with six do not fit; 17 is refused by name
            ASSERT_FALSE( TLayout::ChooseExtraSets( 2, 16, sets, problem ) );
            ASSERT_TRUE( sets.empty() && 0 != problem.Length() );
            ASSERT_FALSE( TLayout::ChooseExtraSets( 4, 12, sets, problem ) );
            ASSERT_FALSE( TLayout::ChooseExtraSets( 6, 8, sets, problem ) );
            ASSERT_FALSE( TLayout::ChooseExtraSets( 0, 17, sets, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "at most 16" ) >= 0 );
            // the script form
            TLayout::TSetVector parsed;
            ASSERT_TRUE( TLayout::ChooseExtraSets( 1, 16, sets, problem ) && TLayout::Parse( TLayout::ToString( sets ), parsed ) && parsed == sets );
            ASSERT_TRUE( "1 2 3 4 5 7" == TLayout::ToString( sets ) );
            ASSERT_FALSE( TLayout::Parse( "1 x", parsed ) );
            // the validation of sets against influences
            ASSERT_TRUE( TLayout::IsValidSets( 8, parsed = TLayout::TSetVector( 2, 3 ), false, problem ) == false );   // twice the same set
            TLayout::TSetVector two; two.push_back( 2 ); two.push_back( 3 );
            ASSERT_TRUE( TLayout::IsValidSets( 8, two, true, problem ) );
            ASSERT_FALSE( TLayout::IsValidSets( 12, two, true, problem ) );
            two[ 1 ] = 6;
            ASSERT_FALSE( TLayout::IsValidSets( 8, two, true, problem ) );
            ASSERT_TRUE( TLayout::IsValidSets( 8, two, false, problem ) );
            two[ 1 ] = 8;
            ASSERT_FALSE( TLayout::IsValidSets( 8, two, false, problem ) );
            ASSERT_FALSE( TLayout::IsValidSets( 0, TLayout::TSetVector(), false, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Skinning: the palette blocks (first fit, release, refusals), the texel layout and the dirty rows" )
        try
        {
            TPalette palette( 1000 );
            UInt32 a = 99, b = 99, c = 99, d = 99;
            ASSERT_TRUE( palette.Allocate( 400, a ) && 0 == a );
            ASSERT_TRUE( palette.Allocate( 300, b ) && 400 == b );
            ASSERT_FALSE( palette.Allocate( 301, c ) );                 // no room
            ASSERT_FALSE( palette.Allocate( 0, c ) );
            ASSERT_FALSE( palette.Allocate( 1025, c ) );                // above the bones of a skeleton
            ASSERT_TRUE( 700 == palette.GetAllocated() && 300 == palette.GetLargestFreeRun() );
            ASSERT_TRUE( palette.Release( a ) && !palette.Release( a ) );
            ASSERT_TRUE( palette.Allocate( 350, c ) && 0 == c );        // the first fit is the freed run
            ASSERT_TRUE( palette.Allocate( 50, d ) && 350 == d );
            ASSERT_TRUE( 300 == palette.GetBlockSize( b ) && 350 == palette.GetBlockSize( c ) );
            // the texels: 3 per matrix in rows of 1024; a matrix may continue in the next row
            UInt32 x = 0, y = 0;
            TPalette::TexelOf( 0, 0, x, y );
            ASSERT_TRUE( 0 == x && 0 == y );
            TPalette::TexelOf( 341, 2, x, y );                          // texel 1025
            ASSERT_TRUE( 1 == x && 1 == y );
            TPalette::TexelOf( 341, 0, x, y );                          // texel 1023
            ASSERT_TRUE( 1023 == x && 0 == y );
            ASSERT_TRUE( 3 == TPalette::GetTextureHeight( 1000 ) && 1 == TPalette::GetTextureHeight( 1 ) );
            // the matrices: set, read back, a block's bounds, and the rows that change
            Float32 rows[ 12 ], back[ 12 ];
            for ( UInt32 i=0; i<12; ++i )
                rows[ i ] = 0.5f * (Float32) i - 2.0f;
            ASSERT_TRUE( palette.SetMatrix( b, 299, rows ) && !palette.SetMatrix( b, 300, rows ) && !palette.SetMatrix( 7, 0, rows ) );
            ASSERT_TRUE( palette.GetMatrix( b + 299, back ) && 0 == memcmp( rows, back, sizeof( rows ) ) );
            ASSERT_TRUE( palette.GetMatrix( 5, back ) && 1.0f == back[ 0 ] && 0.0f == back[ 1 ] && 1.0f == back[ 5 ] && 1.0f == back[ 10 ] );   // identity until set
            ASSERT_FALSE( palette.GetMatrix( 1000, back ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Skinning: the parameters of GUCEF_Skinning; sets that do not fit the influences, an unknown name and 17 influences are refused" )
        try
        {
            TState state;
            CORE::CString problem;
            ASSERT_TRUE( state.setParameter( "influences", "12" ) && state.setParameter( "sets", "1 2 3 4" ) && state.setParameter( "tangents", "true" ) );
            ASSERT_TRUE( state.IsValid( problem ) && 12 == state.GetInfluences() && 4 == state.GetSets().size() && state.GetSkinTangents() && state.GetSkinNormals() );
            ASSERT_TRUE( state.setParameter( "palette", "OtherPalette" ) && "OtherPalette" == state.GetPaletteName() );
            ASSERT_FALSE( state.setParameter( "influences", "17" ) );
            ASSERT_FALSE( state.setParameter( "influences", "0" ) );
            ASSERT_FALSE( state.setParameter( "sets", "1 two" ) );
            ASSERT_FALSE( state.setParameter( "bones", "4" ) );
            ASSERT_TRUE( state.setParameter( "sets", "1 2" ) && !state.IsValid( problem ) );       // 12 influences take 4 sets
            ASSERT_TRUE( state.setParameter( "sets", "1 2 3 6" ) && !state.IsValid( problem ) );   // set 6 is the tangent
            ASSERT_TRUE( state.setParameter( "tangents", "false" ) && state.IsValid( problem ) );
            ASSERT_TRUE( "GucefSkinningPaletteBase" == TState::GetPaletteBaseKey() );
            ASSERT_TRUE( "GUCEF_Skinning" == TState::GetTypeName() );
            ASSERT_TRUE( "GucefSkinningPalette" == TPalette::GetDefaultName() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_Skinning", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;
    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    return true;
}

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Draws the skinned grid with 'influences' per vertex on the GPU and the CPU skinned grid; the control is the grid cut to 4 influences on the GPU */
void
TestAgainstCpu( TPalette& palette, UInt32 base, UInt32 influences, UInt32 textureSets )
{GUCEF_TRACE;

    const CORE::CString title = "Skinning: a lit mesh with " + CORE::UInt32ToString( influences ) + " influences per vertex skinned on the GPU equals the CPU skinned mesh pixel for pixel, the 4 strongest do not";
    GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            TVertexVector vertices, cut;
            MakeVertices( influences, vertices );
            Truncate( vertices, cut );
            TLayout::TSetVector sets, noSets;
            CORE::CString problem;
            ASSERT_TRUE( TLayout::ChooseExtraSets( textureSets, influences, sets, problem ) );
            GUCEF::vector< Float32 > positions( vertices.size() * 3 ), normals( vertices.size() * 3 );
            for ( size_t v=0; v<vertices.size(); ++v )
                SkinOnCpu( palette, base, vertices[ v ], &positions[ v * 3 ], &normals[ v * 3 ] );
            const CORE::CString tag = CORE::UInt32ToString( influences );
            MakeMesh( ( "SkinGpu" + tag ).C_String(), vertices, true, influences, sets, GUCEF_NULL, GUCEF_NULL );
            MakeMesh( ( "SkinCut" + tag ).C_String(), cut, true, 4, noSets, GUCEF_NULL, GUCEF_NULL );
            MakeMesh( ( "SkinRef" + tag ).C_String(), vertices, false, 0, noSets, &positions, &normals );
            ParseMaterialScript( MaterialScript( ( "SkinMatGpu" + tag ).C_String(), "    gucef_skinning influences " + tag.STL_String() + " sets \"" + TLayout::ToString( sets ).STL_String() + "\" normals true\n" ) );
            ParseMaterialScript( MaterialScript( ( "SkinMatCut" + tag ).C_String(), "    gucef_skinning influences 4 normals true\n" ) );
            ParseMaterialScript( MaterialScript( ( "SkinMatRef" + tag ).C_String(), "" ) );

            GUCEF::vector< UInt8 > gpu, control, reference;
            UInt32 b = base;
            ASSERT_TRUE( Draw( ( "SkinGpu" + tag ).C_String(), ( "SkinMatGpu" + tag ).C_String(), "SkinImageGpu", &b, gpu ) );
            ASSERT_TRUE( Draw( ( "SkinCut" + tag ).C_String(), ( "SkinMatCut" + tag ).C_String(), "SkinImageCut", &b, control ) );
            ASSERT_TRUE( Draw( ( "SkinRef" + tag ).C_String(), ( "SkinMatRef" + tag ).C_String(), "SkinImageRef", GUCEF_NULL, reference ) );

            UInt32 different = 0, covered = 0, controlDifferent = 0, controlCovered = 0;
            Compare( gpu, reference, 6, different, covered );
            Compare( control, reference, 6, controlDifferent, controlCovered );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning " << influences << " influences: covered " << covered << " pixels, " << different << " differ from the CPU skinned mesh; the 4 strongest differ in " << controlDifferent );
            ASSERT_TRUE( covered > 4000 );                      // the mesh is in view
            ASSERT_TRUE( different * 200 <= covered );          // at most 0.5 percent of the pixels (the edges of the triangles)
            ASSERT_TRUE( controlDifferent * 50 >= covered );    // the control sees the difference: at least 2 percent
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Skinning tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/** The number of pixels that are background (black) in one of the pictures and not in the other, and the number that are not background in the first */
UInt32
CoverageDiff( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, UInt32& coveredA )
{GUCEF_TRACE;

    UInt32 different = 0;
    coveredA = 0;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
    {
        bool isA = false, isB = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            isA = isA || a[ p * 4 + c ] > 8;
            isB = isB || b[ p * 4 + c ] > 8;
        }
        coveredA += isA ? 1 : 0;
        different += isA != isB ? 1 : 0;
    }
    return different;
}

/** The shadow of a skinned posed mesh is that of the CPU skinned mesh; the default caster of Ogre shadows the mesh as it is in the file */
void
TestShadowCaster( TPalette& palette, UInt32 base )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skinning: the shadow of a skinned posed mesh equals the shadow of the CPU skinned mesh, the default caster shadows the mesh unposed" )
        try
        {
            const UInt32 influences = 8;
            TVertexVector vertices;
            MakeVertices( influences, vertices );
            TLayout::TSetVector sets, noSets;
            CORE::CString problem;
            ASSERT_TRUE( TLayout::ChooseExtraSets( 1, influences, sets, problem ) );
            GUCEF::vector< Float32 > positions( vertices.size() * 3 ), normals( vertices.size() * 3 );
            for ( size_t v=0; v<vertices.size(); ++v )
                SkinOnCpu( palette, base, vertices[ v ], &positions[ v * 3 ], &normals[ v * 3 ] );
            MakeMesh( "ShadowGpu", vertices, true, influences, sets, GUCEF_NULL, GUCEF_NULL );
            MakeMesh( "ShadowRef", vertices, false, 0, noSets, &positions, &normals );
            ParseMaterialScript( MaterialScript( "ShadowMatGpu", "    gucef_skinning influences 8 sets \"" + TLayout::ToString( sets ).STL_String() + "\" normals true\n" ) );
            ParseMaterialScript( MaterialScript( "ShadowMatRef", "" ) );

            GUCEF::vector< UInt8 > skinned, reference, defaultCaster, noShadow;
            UInt32 b = base;
            ASSERT_TRUE( DrawShadowScene( "ShadowGpu", "ShadowMatGpu", "ShadowImageGpu", &b, true, true, skinned ) );
            ASSERT_TRUE( DrawShadowScene( "ShadowRef", "ShadowMatRef", "ShadowImageRef", GUCEF_NULL, false, true, reference ) );
            // the skinned material has a caster of its own on the generated technique and the shader generator keeps it
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( "ShadowMatGpu", TestGroup );
            ASSERT_TRUE( material && Ogre::MaterialManager::getSingleton().resourceExists( "ShadowMatGpu" + TState::GetShadowCasterSuffix(), TestGroup ) );
            bool hasCaster = false;
            for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
                if ( material->getTechnique( t )->getSchemeName() == Ogre::MSN_SHADERGEN )
                    hasCaster = hasCaster || material->getTechnique( t )->getShadowCasterMaterial();
            ASSERT_TRUE( hasCaster );

            // the caster material drawn as an ordinary material covers the pixels of the CPU skinned mesh
            {
                GUCEF::vector< UInt8 > casterPicture, plainReference;
                UInt32 casterBase = base;
                ASSERT_TRUE( Draw( "ShadowGpu", ( "ShadowMatGpu" + TState::GetShadowCasterSuffix() ).c_str(), "ShadowImageCasterMaterial", &casterBase, casterPicture ) );
                ASSERT_TRUE( Draw( "ShadowRef", "ShadowMatRef", "ShadowImageCasterReference", GUCEF_NULL, plainReference ) );
                UInt32 casterCovered = 0, referenceCovered = 0;
                const UInt32 coverageOff = CoverageDiff( casterPicture, plainReference, casterCovered );
                CoverageDiff( plainReference, casterPicture, referenceCovered );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning shadow caster as a material: covers " << casterCovered << " pixels, the CPU skinned mesh " << referenceCovered << ", " << coverageOff << " pixels off" );
                ASSERT_TRUE( referenceCovered > 4000 );
                ASSERT_TRUE( coverageOff * 200 <= referenceCovered );
                // a caster draws the ambient colour of the scene, which is the colour of the shadow: not the white of a program without lighting
                UInt8 brightest = 0;
                for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
                    for ( UInt32 c=0; c<3; ++c )
                        brightest = brightest < casterPicture[ p * 4 + c ] ? casterPicture[ p * 4 + c ] : brightest;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning shadow caster as a material: the brightest value is " << (UInt32) brightest );
                ASSERT_TRUE( brightest > 8 && brightest < 100 );
            }
            ASSERT_TRUE( DrawShadowScene( "ShadowRef", "ShadowMatRef", "ShadowImageNone", GUCEF_NULL, false, false, noShadow ) );
            ParseMaterialScript( MaterialScript( "ShadowMatPlain", "    gucef_skinning influences 8 sets \"" + TLayout::ToString( sets ).STL_String() + "\" normals true\n" ) );
            ASSERT_TRUE( DrawShadowScene( "ShadowGpu", "ShadowMatPlain", "ShadowImageDefault", &b, false, true, defaultCaster ) );

            // the shadow of a picture: the pixels that are darker than in the picture of the same scene without the shadow
            GUCEF::vector< UInt8 > referenceMask, skinnedMask, defaultMask;
            UInt32 referenceShadow = 0, skinnedShadow = 0, defaultShadow = 0;
            MakeMask( reference, noShadow, 10, referenceMask, referenceShadow );
            MakeMask( skinned, noShadow, 10, skinnedMask, skinnedShadow );
            MakeMask( defaultCaster, noShadow, 10, defaultMask, defaultShadow );
            const UInt32 skinnedOff = CountExclusive( referenceMask, skinnedMask );
            const UInt32 defaultOff = CountExclusive( referenceMask, defaultMask );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning shadow: the CPU skinned shadow covers " << referenceShadow << " pixels, the skinned caster's " << skinnedShadow << " (" << skinnedOff
                       << " pixels off), the default caster's " << defaultShadow << " (" << defaultOff << " pixels off)" );
            ASSERT_TRUE( referenceShadow > 300 );                   // there is a shadow to compare
            ASSERT_TRUE( skinnedOff * 10 <= referenceShadow );      // at most 10 percent of it (the edges of the shadow)
            ASSERT_TRUE( defaultOff * 4 >= referenceShadow );       // the control sees the difference: at least 25 percent
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Skinning tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/** Two instances of one skinned mesh with different palette blocks, drawn by one instanced renderable, equal two CPU skinned meshes */
void
TestInstancedSkinning( TPalette& palette, UInt32 baseLeft )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skinning: two instances of a skinned mesh at different palette bases in one instanced drawing equal the two CPU skinned meshes, the same base for both does not" )
        UInt32 baseRight = 0;
        bool hasBlock = false;
        try
        {
            ASSERT_TRUE( palette.Allocate( BoneCount, baseRight ) );
            hasBlock = true;
            for ( UInt32 b=0; b<BoneCount; ++b )
            {
                Float32 rows[ 12 ];
                MakeMatrix( b + 11, rows );
                ASSERT_TRUE( palette.SetMatrix( baseRight, b, rows ) );
            }
            ASSERT_TRUE( palette.Upload() );

            TVertexVector vertices;
            MakeVertices( 4, vertices );
            TLayout::TSetVector noSets;
            GUCEF::vector< Float32 > leftPositions( vertices.size() * 3 ), leftNormals( vertices.size() * 3 ), rightPositions( vertices.size() * 3 ), rightNormals( vertices.size() * 3 );
            for ( size_t v=0; v<vertices.size(); ++v )
            {
                SkinOnCpu( palette, baseLeft, vertices[ v ], &leftPositions[ v * 3 ], &leftNormals[ v * 3 ] );
                SkinOnCpu( palette, baseRight, vertices[ v ], &rightPositions[ v * 3 ], &rightNormals[ v * 3 ] );
            }
            MakeMesh( "InstGpu", vertices, true, 4, noSets, GUCEF_NULL, GUCEF_NULL );
            MakeMesh( "InstRefLeft", vertices, false, 0, noSets, &leftPositions, &leftNormals );
            MakeMesh( "InstRefRight", vertices, false, 0, noSets, &rightPositions, &rightNormals );
            // GUCEF_Transform instanced on the first free texture coordinate of the mesh (set 0 is the only one it has), the palette base follows the matrix there
            UInt32 texCoord = 0;
            ASSERT_TRUE( PLUGINGLUE::OGRE::CInstancedCellRenderable::GetInstanceTexCoord( *Ogre::MeshManager::getSingleton().getByName( "InstGpu", TestGroup ), texCoord ) );
            ParseMaterialScript( MaterialScript( "InstMatGpu", "    gucef_transform instanced " + Ogre::StringConverter::toString( texCoord ) + "\n    gucef_skinning influences 4 normals true\n" ) );
            ParseMaterialScript( MaterialScript( "InstMatRef", "" ) );

            GUCEF::vector< UInt8 > gpu, reference, sameBase;
            CORE::CString problem;
            const bool drawn = DrawTwoGrids( true, "InstGpu", "", "InstMatGpu", baseLeft, baseRight, "InstImageGpu", gpu, problem );
            if ( !drawn )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning instancing test: " << problem );
            ASSERT_TRUE( drawn );
            ASSERT_TRUE( DrawTwoGrids( false, "InstRefLeft", "InstRefRight", "InstMatRef", 0, 0, "InstImageRef", reference, problem ) );
            ASSERT_TRUE( DrawTwoGrids( true, "InstGpu", "", "InstMatGpu", baseLeft, baseLeft, "InstImageSame", sameBase, problem ) );

            UInt32 different = 0, covered = 0, sameDifferent = 0, sameCovered = 0;
            Compare( gpu, reference, 6, different, covered );
            Compare( sameBase, reference, 6, sameDifferent, sameCovered );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning instancing: covered " << covered << " pixels, " << different << " differ from the CPU skinned meshes; both on one base differ in " << sameDifferent );
            ASSERT_TRUE( covered > 4000 );
            ASSERT_TRUE( different * 200 <= covered );
            ASSERT_TRUE( sameDifferent * 50 >= covered );

            // the shadows of the instances come from the shadow caster of the instanced material: the shadows of the two CPU skinned meshes
            MakeMesh( "InstShadowGpu.mesh", vertices, true, 4, noSets, GUCEF_NULL, GUCEF_NULL );
            ParseMaterialScript( MaterialScript( "InstMatShadow", "    gucef_skinning influences 4 normals true\n" ) );
            GUCEF::vector< UInt8 > shadowGpu, shadowRef, shadowSame, shadowNone;
            const bool shadowDrawn = DrawTwoGridsShadow( true, true, "InstShadowGpu.mesh", "", "InstMatShadow", baseLeft, baseRight, "InstShadowGpu", shadowGpu, problem );
            if ( !shadowDrawn )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning instancing shadow test: " << problem );
            ASSERT_TRUE( shadowDrawn );
            ASSERT_TRUE( DrawTwoGridsShadow( false, true, "InstRefLeft", "InstRefRight", "InstMatRef", 0, 0, "InstShadowRef", shadowRef, problem ) );
            ASSERT_TRUE( DrawTwoGridsShadow( true, true, "InstShadowGpu.mesh", "", "InstMatShadow", baseLeft, baseLeft, "InstShadowSame", shadowSame, problem ) );
            ASSERT_TRUE( DrawTwoGridsShadow( false, false, "InstRefLeft", "InstRefRight", "InstMatRef", 0, 0, "InstShadowNone", shadowNone, problem ) );
            GUCEF::vector< UInt8 > referenceMask, gpuMask, sameMask;
            UInt32 referenceShadow = 0, gpuShadow = 0, sameShadow = 0;
            MakeMask( shadowRef, shadowNone, 10, referenceMask, referenceShadow );
            MakeMask( shadowGpu, shadowNone, 10, gpuMask, gpuShadow );
            MakeMask( shadowSame, shadowNone, 10, sameMask, sameShadow );
            const UInt32 gpuOff = CountExclusive( referenceMask, gpuMask );
            const UInt32 sameOff = CountExclusive( referenceMask, sameMask );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skinning instancing shadow: the two CPU skinned meshes cast " << referenceShadow << " pixels of shadow, the instances " << gpuShadow
                       << " (" << gpuOff << " pixels off); both instances on one base " << sameShadow << " (" << sameOff << " pixels off)" );
            ASSERT_TRUE( referenceShadow > 600 );                   // there is a shadow to compare
            ASSERT_TRUE( gpuOff * 10 <= referenceShadow );          // at most 10 percent of it (the edges of the shadow)
            ASSERT_TRUE( sameOff * 4 >= referenceShadow );          // the control sees the difference: at least 25 percent
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Skinning tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( hasBlock )
            palette.Release( baseRight );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}

void
PerformGucefSkinningTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.GucefSkinning" );

    TestRules();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    TPalette palette( 2048 );
    UInt32 base = 0;
    GUCEF_TESTFW_TESTCASE( "Skinning: the Ogre systems with the OpenGL 3+ render system, a headless window, the shader generator and the palette texture with 24 bone matrices" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
            ASSERT_TRUE( palette.CreateTexture( TestGroup ) );
            ASSERT_TRUE( palette.Allocate( BoneCount, base ) );
            for ( UInt32 b=0; b<BoneCount; ++b )
            {
                Float32 rows[ 12 ];
                MakeMatrix( b, rows );
                ASSERT_TRUE( palette.SetMatrix( base, b, rows ) );
            }
            ASSERT_TRUE( palette.GetDirtyRowCount() > 0 );
            ASSERT_TRUE( palette.Upload() && 0 == palette.GetDirtyRowCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Skinning tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestAgainstCpu( palette, base, 8, 1 );
        TestAgainstCpu( palette, base, 12, 1 );
        TestAgainstCpu( palette, base, 16, 1 );
        TestShadowCaster( palette, base );
        TestInstancedSkinning( palette, base );
    }
    palette.DestroyTexture();
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
