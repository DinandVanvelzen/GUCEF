/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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
#include <algorithm>

#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreBone.h"
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreGpuProgram.h"
#include "OgreGpuProgramManager.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"
#include "OgrePass.h"
#include "OgrePose.h"
#include "OgreRenderTexture.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderExHardwareSkinning.h"
#include "OgreShaderGenerator.h"
#include "OgreSkeleton.h"
#include "OgreSkeletonManager.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreViewport.h"

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#include "pluginglueOGRE_CHardwareSkinningSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#include "TestRenderScene.h"
#include "TestHardwareSkinning.h"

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

const UInt32 ViewSize = 256;
const UInt32 GridSide = 33;

typedef GUCEF::vector< UInt8 > TPixelVector;

/** What a test mesh is made of: a grid in the plane z = 0, 3 units wide, over a skeleton with one bone per patch of it */
class CMeshRecipe
{
    public:

    UInt32 boneCount;        /**< bones of the skeleton, all of them used by every sub mesh */
    UInt32 influences;       /**< influences per vertex */
    UInt32 subMeshCount;     /**< the grid side by side, once per sub mesh */
    bool withPose;           /**< every sub mesh has a pose, driven by the animation "face" */

    CMeshRecipe( UInt32 bones, UInt32 influencesPerVertex )
        : boneCount( bones ), influences( influencesPerVertex ), subMeshCount( 1 ), withPose( false )
    {GUCEF_TRACE;
    }
};

/** What a drawing showed besides its pixels */
class CDrawResult
{
    public:

    bool isHardwareSkinned;
    TPixelVector pixels;
    TPixelVector shadow;

    CDrawResult( void ) : isHardwareSkinned( false ), pixels(), shadow() {GUCEF_TRACE; }
};

/** How the entity of a drawing is posed and lit */
class CDrawSetup
{
    public:

    CORE::CString materials[ 2 ];
    Float32 animationTime;       /**< of "wave" and "face" */
    bool castShadow;             /**< a shadow texture is drawn, its texels come back in CDrawResult::shadow */
    Float32 nodeTurn;            /**< degrees about z */

    CDrawSetup( const CORE::CString& first, const CORE::CString& second = CORE::CString() )
        : animationTime( 0.7f ), castShadow( false ), nodeTurn( 0.0f )
    {GUCEF_TRACE;

        materials[ 0 ] = first;
        materials[ 1 ] = second.IsNULLOrEmpty() ? first : second;
    }
};

/*-------------------------------------------------------------------------*/

/** A skeleton with the root and a bone per patch of the grid; "wave" turns and moves every bone in its own way */
Ogre::SkeletonPtr
MakeSkeleton( const CORE::CString& name, UInt32 boneCount, UInt32 columns )
{GUCEF_TRACE;

    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( name.C_String(), RenderTestGroup, true );
    Ogre::Bone* root = skeleton->createBone( "bone0", 0 );
    for ( UInt32 b=1; b<boneCount; ++b )
        root->createChild( (unsigned short) b, Ogre::Vector3( 3.0f * ( b % columns ) / columns - 1.5f, 3.0f * ( b / columns ) / columns - 1.5f, 0.0f ) );
    skeleton->setBindingPose();
    Ogre::Animation* wave = skeleton->createAnimation( "wave", 1.0f );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        Ogre::NodeAnimationTrack* track = wave->createNodeTrack( (unsigned short) b, skeleton->getBone( (unsigned short) b ) );
        track->createNodeKeyFrame( 0.0f );
        Ogre::TransformKeyFrame* key = track->createNodeKeyFrame( 1.0f );
        const Float32 turn = 1 == boneCount ? 1.5707963f : 0.5f * sinf( 0.9f * b + 0.3f );
        key->setRotation( Ogre::Quaternion( Ogre::Radian( turn ), 1 == boneCount ? Ogre::Vector3::UNIT_Z : Ogre::Vector3( 0.3f, 0.4f, 1.0f ).normalisedCopy() ) );
        if ( 1 < boneCount )
            key->setTranslate( Ogre::Vector3( 0.12f * sinf( 1.3f * b ), 0.12f * cosf( 0.7f * b ), 0.1f * sinf( 0.4f * b ) ) );
    }
    return skeleton;
}

/*-------------------------------------------------------------------------*/

/** The mesh of a recipe with bone assignments, compiled by Ogre; false when a sub mesh does not address every bone */
bool
MakeMesh( const CORE::CString& name, const CMeshRecipe& recipe )
{GUCEF_TRACE;

    UInt32 columns = 1;
    while ( columns * columns < recipe.boneCount )
        ++columns;
    const UInt32 rows = ( recipe.boneCount + columns - 1 ) / columns;
    Ogre::SkeletonPtr skeleton = MakeSkeleton( name + ".skeleton", recipe.boneCount, columns );

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name.C_String(), RenderTestGroup );
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    const UInt32 vertexCount = GridSide * GridSide;
    const Float32 width = 3.0f / recipe.subMeshCount;
    for ( UInt32 s=0; s<recipe.subMeshCount; ++s )
    {
        Ogre::SubMesh* subMesh = mesh->createSubMesh();
        subMesh->useSharedVertices = false;
        Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
        subMesh->vertexData = data;
        data->vertexCount = vertexCount;
        size_t offset = 0;
        offset += data->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION ).getSize();
        offset += data->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL ).getSize();
        offset = 0;
        offset += data->vertexDeclaration->addElement( 1, offset, Ogre::VET_FLOAT4, Ogre::VES_TANGENT ).getSize();
        offset += data->vertexDeclaration->addElement( 1, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 ).getSize();
        GUCEF::vector< Float32 > moved( vertexCount * 6, 0.0f ), fixed( vertexCount * 6, 0.0f );
        for ( UInt32 y=0; y<GridSide; ++y )
        {
            for ( UInt32 x=0; x<GridSide; ++x )
            {
                const UInt32 v = y * GridSide + x;
                const Float32 u = (Float32) x / ( GridSide - 1 ), w = (Float32) y / ( GridSide - 1 );
                Float32* p = &moved[ v * 6 ];
                p[ 0 ] = -1.5f + width * ( s + u );
                p[ 1 ] = 3.0f * w - 1.5f;
                p[ 5 ] = 1.0f;
                Float32* t = &fixed[ v * 6 ];
                t[ 0 ] = 1.0f;
                t[ 3 ] = 1.0f;
                t[ 4 ] = u;
                t[ 5 ] = 1.0f - w;
                const UInt32 patch = std::min( ( y * rows / GridSide ) * columns + x * columns / GridSide, recipe.boneCount - 1 );
                for ( UInt32 k=0; k<recipe.influences; ++k )
                {
                    Ogre::VertexBoneAssignment assignment;
                    assignment.vertexIndex = v;
                    assignment.boneIndex = (unsigned short) ( ( patch + k ) % recipe.boneCount );
                    assignment.weight = 1.0f / ( 1.0f + k + 0.3f * ( v % 3 ) );
                    subMesh->addBoneAssignment( assignment );
                }
            }
        }
        Ogre::HardwareVertexBufferSharedPtr buffer = buffers.createVertexBuffer( 24, vertexCount, Ogre::HBU_GPU_ONLY, true );
        buffer->writeData( 0, moved.size() * sizeof( Float32 ), &moved[ 0 ], true );
        data->vertexBufferBinding->setBinding( 0, buffer );
        buffer = buffers.createVertexBuffer( 24, vertexCount, Ogre::HBU_GPU_ONLY, true );
        buffer->writeData( 0, fixed.size() * sizeof( Float32 ), &fixed[ 0 ], true );
        data->vertexBufferBinding->setBinding( 1, buffer );

        GUCEF::vector< UInt16 > indices;
        for ( UInt32 y=0; y+1<GridSide; ++y )
        {
            for ( UInt32 x=0; x+1<GridSide; ++x )
            {
                const UInt16 i = (UInt16) ( y * GridSide + x );
                const UInt16 quad[ 6 ] = { i, (UInt16) ( i + 1 ), (UInt16) ( i + GridSide ), (UInt16) ( i + 1 ), (UInt16) ( i + GridSide + 1 ), (UInt16) ( i + GridSide ) };
                indices.insert( indices.end(), quad, quad + 6 );
            }
        }
        subMesh->indexData->indexStart = 0;
        subMesh->indexData->indexCount = indices.size();
        subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
        subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );

        if ( recipe.withPose )
        {
            // a bump in the middle of the sub mesh, with normals that lean away from it
            Ogre::Pose* pose = mesh->createPose( (unsigned short) ( s + 1 ), "bump" + Ogre::StringConverter::toString( s ) );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                const Float32 u = 2.0f * ( v % GridSide ) / ( GridSide - 1 ) - 1.0f, w = 2.0f * ( v / GridSide ) / ( GridSide - 1 ) - 1.0f;
                const Float32 inside = 1.0f - ( u * u + w * w );
                if ( 0.0f < inside )
                    pose->addVertex( v, Ogre::Vector3( 0, 0, 0.8f * inside ), Ogre::Vector3( u, w, 1.0f ).normalisedCopy() );
            }
        }
    }
    if ( recipe.withPose )
    {
        Ogre::Animation* face = mesh->createAnimation( "face", 1.0f );
        for ( UInt32 s=0; s<recipe.subMeshCount; ++s )
        {
            Ogre::VertexAnimationTrack* track = face->createVertexTrack( (unsigned short) ( s + 1 ), Ogre::VAT_POSE );
            track->createVertexPoseKeyFrame( 0.0f )->addPoseReference( (unsigned short) s, 0.0f );
            track->createVertexPoseKeyFrame( 1.0f )->addPoseReference( (unsigned short) s, 1.0f );
        }
    }
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -4, -4, -4 ), Ogre::Vector3( 4, 4, 4 ) ), false );
    mesh->_setBoundingSphereRadius( 7.0f );
    mesh->_notifySkeleton( skeleton );
    mesh->_updateCompiledBoneAssignments();
    for ( UInt32 s=0; s<recipe.subMeshCount; ++s )
        if ( mesh->getSubMesh( s )->blendIndexToBoneIndexMap.size() != recipe.boneCount )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A lit material; 'skinning' and 'extra' are lines of its rtshader_system section */
void
MakeMaterial( const CORE::CString& name, const CORE::CString& skinning, const CORE::CString& extra = "lighting_stage per_pixel" )
{GUCEF_TRACE;

    const Ogre::String script = Ogre::String( "material " ) + name.C_String() + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n"
           "   ambient 0.2 0.2 0.2 1\n   diffuse 0.8 0.6 0.4 1\n   specular 0 0 0 1 0\n   rtshader_system\n   {\n    " + extra.C_String() + "\n    " + skinning.C_String() + "\n   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
}

/*-------------------------------------------------------------------------*/

CORE::CString
SkinningLine( UInt32 bones, UInt32 weights )
{GUCEF_TRACE;

    return "hardware_skinning " + CORE::UInt32ToString( bones ) + " " + CORE::UInt32ToString( weights ) + " linear";
}

/*-------------------------------------------------------------------------*/

/** Whether the entity is skinned by its programs with the materials of the shader generator */
bool
IsHardwareSkinned( Ogre::Entity& entity )
{GUCEF_TRACE;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::String scheme = materials.getActiveScheme();
    materials.setActiveScheme( Ogre::MSN_SHADERGEN );
    const bool result = entity.isHardwareAnimationEnabled();
    materials.setActiveScheme( scheme );
    return result;
}

/*-------------------------------------------------------------------------*/

/** One entity seen from the front, posed at the time of the setup; the pixels come back */
void
Draw( const CORE::CString& meshName, const CDrawSetup& setup, CDrawResult& result )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
    if ( setup.castShadow )
    {
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_MODULATIVE );
        sceneManager->setShadowTextureSettings( ViewSize, 1, Ogre::PF_BYTE_RGBA );
        sceneManager->setShadowFarDistance( 3.0f );
        // the grid has no back faces for the shadow texture
        sceneManager->setShadowCasterRenderBackFaces( false );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 20.0f );
    }
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, 6 ) )->attachObject( camera );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.8f, -0.3f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    // the entity is away from the origin and turned, so a missing world matrix shows
    Ogre::Entity* entity = sceneManager->createEntity( "entity", meshName.C_String(), RenderTestGroup );
    for ( size_t s=0; s<entity->getNumSubEntities(); ++s )
        entity->getSubEntity( s )->setMaterialName( setup.materials[ s % 2 ].C_String(), RenderTestGroup );
    entity->setCastShadows( setup.castShadow );
    Ogre::AnimationStateSet* states = entity->getAllAnimationStates();
    const char* const names[ 2 ] = { "wave", "face" };
    for ( UInt32 i=0; i<2 && GUCEF_NULL != states; ++i )
    {
        if ( states->hasAnimationState( names[ i ] ) )
        {
            states->getAnimationState( names[ i ] )->setLoop( false );
            states->getAnimationState( names[ i ] )->setEnabled( true );
            states->getAnimationState( names[ i ] )->setTimePosition( setup.animationTime );
        }
    }
    Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0.2f, -0.15f, 0.1f ),
                                Ogre::Quaternion( Ogre::Degree( setup.nodeTurn ), Ogre::Vector3::UNIT_Z ) );
    node->attachObject( entity );

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "HardwareSkinningView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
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
    result.pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &result.pixels[ 0 ] ) );
    if ( setup.castShadow )
    {
        result.shadow.assign( (size_t) ViewSize * ViewSize * 4, 0 );
        sceneManager->getShadowTexture( 0 )->getBuffer()->blitToMemory( Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &result.shadow[ 0 ] ) );
    }
    result.isHardwareSkinned = IsHardwareSkinned( *entity );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

/** Counts the pixels of which a channel differs by more than the tolerance, and those that differ from the corner of 'b' */
void
Compare( const char* what, const TPixelVector& a, const TPixelVector& b, UInt32& different, UInt32& covered )
{GUCEF_TRACE;

    different = 0;
    covered = 0;
    for ( size_t i=0; i+3<a.size() && a.size() == b.size(); i+=4 )
    {
        bool isDifferent = false, isCovered = false;
        for ( size_t c=0; c<3; ++c )
        {
            isDifferent = isDifferent || abs( (int) a[ i + c ] - (int) b[ i + c ] ) > 6;
            isCovered = isCovered || abs( (int) b[ i + c ] - (int) b[ c ] ) > 6;
        }
        different += isDifferent ? 1 : 0;
        covered += isCovered ? 1 : 0;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Hardware skinning, " << what << ": " << covered << " pixels covered, " << different << " differ" );
}

/*-------------------------------------------------------------------------*/

/** Whether two pictures show the same thing: something is in view and at most 0.5 percent of it differs (edges of triangles) */
bool
IsSamePicture( const char* what, const TPixelVector& a, const TPixelVector& b )
{GUCEF_TRACE;

    UInt32 different = 0, covered = 0;
    Compare( what, a, b, different, covered );
    return 4000 < covered && different * 200 <= covered;
}

/*-------------------------------------------------------------------------*/

/** A texture for a normal map whose normal leans to the side of the tangent everywhere */
void
MakeLeaningNormalMap( const char* name )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
    TPixelVector texels( 4 * 4 * 4, 255 );
    for ( size_t i=0; i<texels.size(); i+=4 )
    {
        texels[ i ] = 217;
        texels[ i + 1 ] = 128;
        texels[ i + 2 ] = 217;
    }
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( 4, 4, 1, Ogre::PF_BYTE_RGBA, &texels[ 0 ] ) );
}

/*-------------------------------------------------------------------------*/

/** The picture of a mesh with the programs skinning it against the same mesh skinned by the CPU */
void
TestAgainstSoftware( UInt32 bones, UInt32 influences )
{GUCEF_TRACE;

    const CORE::CString tag = CORE::UInt32ToString( bones ) + "x" + CORE::UInt32ToString( influences );
    ASSERT_TRUE( MakeMesh( "Skinned" + tag, CMeshRecipe( bones, influences ) ) );
    MakeMaterial( "Software" + tag, "" );
    MakeMaterial( "Hardware" + tag, SkinningLine( bones, influences ) );
    CDrawResult software, hardware, unposed;
    Draw( "Skinned" + tag, CDrawSetup( "Software" + tag ), software );
    Draw( "Skinned" + tag, CDrawSetup( "Hardware" + tag ), hardware );
    CDrawSetup still( "Software" + tag );
    still.animationTime = 0.0f;
    Draw( "Skinned" + tag, still, unposed );
    ASSERT_FALSE( software.isHardwareSkinned );
    ASSERT_TRUE( hardware.isHardwareSkinned );
    ASSERT_TRUE( IsSamePicture( ( "GPU against CPU, " + tag ).C_String(), hardware.pixels, software.pixels ) );
    ASSERT_FALSE( IsSamePicture( ( "the pose against the binding pose, " + tag ).C_String(), software.pixels, unposed.pixels ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHardwareSkinningTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "HardwareSkinning" );

    const CORE::CString noRender = GetNoRenderReason();
    if ( !noRender.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: the drawing tests need a render system" )
            GUCEF_TESTFW_SKIP( noRender.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    bool isReady = false;
    GUCEF_TESTFW_TESTCASE( "HardwareSkinning: Ogre starts with the OpenGL 3+ render system" )
        try
        {
            isReady = SetUpRenderOgre();
            ASSERT_TRUE( isReady );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( isReady )
    {
        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: a material without the hardware_skinning line leaves the skinning to the CPU, the line moves it to the GPU with the same picture (1 to 4 influences)" )
            try
            {
                for ( UInt32 influences=1; influences<=4; ++influences )
                    TestAgainstSoftware( 24, influences );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: the shader generator takes 70, 71 and all 256 bones of a sub mesh" )
            try
            {
                TestAgainstSoftware( 70, 4 );
                TestAgainstSoftware( 71, 4 );
                TestAgainstSoftware( 256, 4 );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: an entity of which one material skins and another does not is drawn as the CPU skins it" )
            try
            {
                CMeshRecipe recipe( 24, 4 );
                recipe.subMeshCount = 2;
                ASSERT_TRUE( MakeMesh( "SkinnedMix", recipe ) );
                MakeMaterial( "MixSoftware", "" );
                MakeMaterial( "MixHardware", SkinningLine( 24, 4 ) );
                CDrawResult software, mixed;
                Draw( "SkinnedMix", CDrawSetup( "MixSoftware" ), software );
                Draw( "SkinnedMix", CDrawSetup( "MixHardware", "MixSoftware" ), mixed );
                ASSERT_FALSE( mixed.isHardwareSkinned );
                ASSERT_TRUE( IsSamePicture( "a mix of materials against the CPU", mixed.pixels, software.pixels ) );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: a mesh with poses blends them on the CPU and is skinned by the GPU, with the picture of the CPU" )
            try
            {
                CMeshRecipe recipe( 24, 4 );
                recipe.withPose = true;
                ASSERT_TRUE( MakeMesh( "SkinnedPose", recipe ) );
                ASSERT_TRUE( MakeMesh( "SkinnedNoPose", CMeshRecipe( 24, 4 ) ) );
                MakeMaterial( "PoseSoftware", "" );
                MakeMaterial( "PoseHardware", SkinningLine( 24, 4 ) );
                CDrawResult software, hardware, noPose;
                Draw( "SkinnedPose", CDrawSetup( "PoseSoftware" ), software );
                Draw( "SkinnedPose", CDrawSetup( "PoseHardware" ), hardware );
                Draw( "SkinnedNoPose", CDrawSetup( "PoseSoftware" ), noPose );
                ASSERT_TRUE( IsSamePicture( "poses, GPU against CPU", hardware.pixels, software.pixels ) );
                ASSERT_FALSE( IsSamePicture( "with against without the pose", software.pixels, noPose.pixels ) );
                ASSERT_FALSE( software.isHardwareSkinned );
                ASSERT_TRUE( hardware.isHardwareSkinned );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: the tangents of a normal mapped mesh follow the bones" )
            try
            {
                // one bone that turns the grid by 90 degrees about z against a node that does
                ASSERT_TRUE( MakeMesh( "SkinnedTurn", CMeshRecipe( 1, 1 ) ) );
                MakeLeaningNormalMap( "LeaningNormalMap" );
                MakeMaterial( "TurnPlain", "", "lighting_stage normal_map LeaningNormalMap" );
                MakeMaterial( "TurnSkinned", SkinningLine( 1, 1 ), "lighting_stage normal_map LeaningNormalMap" );
                CDrawResult byNode, byBone, unturned;
                CDrawSetup node( "TurnPlain" );
                node.animationTime = 0.0f;
                Draw( "SkinnedTurn", node, unturned );
                node.nodeTurn = 90.0f;
                Draw( "SkinnedTurn", node, byNode );
                CDrawSetup bone( "TurnSkinned" );
                bone.animationTime = 1.0f;
                Draw( "SkinnedTurn", bone, byBone );
                ASSERT_TRUE( byBone.isHardwareSkinned );
                ASSERT_FALSE( IsSamePicture( "turned against unturned normal map", byNode.pixels, unturned.pixels ) );
                ASSERT_TRUE( IsSamePicture( "normal map turned by the bone against turned by the node", byBone.pixels, byNode.pixels ) );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: the shadow of a mesh the GPU skins has its pose (1 to 4 influences)" )
            try
            {
                for ( UInt32 influences=1; influences<=4; ++influences )
                {
                    const CORE::CString tag = CORE::UInt32ToString( influences );
                    ASSERT_TRUE( MakeMesh( "SkinnedShadow" + tag, CMeshRecipe( 24, influences ) ) );
                    MakeMaterial( "ShadowSoftware" + tag, "" );
                    MakeMaterial( "ShadowHardware" + tag, SkinningLine( 24, influences ) );
                    CDrawResult software, hardware, unposed;
                    CDrawSetup setup( "ShadowSoftware" + tag );
                    setup.castShadow = true;
                    Draw( "SkinnedShadow" + tag, setup, software );
                    setup.animationTime = 0.0f;
                    Draw( "SkinnedShadow" + tag, setup, unposed );
                    CDrawSetup skinned( "ShadowHardware" + tag );
                    skinned.castShadow = true;
                    Draw( "SkinnedShadow" + tag, skinned, hardware );
                    ASSERT_TRUE( hardware.isHardwareSkinned );
                    ASSERT_FALSE( IsSamePicture( "the shadow of the pose against that of the binding pose", software.shadow, unposed.shadow ) );
                    ASSERT_TRUE( IsSamePicture( "the shadow, GPU against CPU", hardware.shadow, software.shadow ) );
                }
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: blend weights of 4 bytes per vertex give the picture of float weights, on the CPU and on the GPU" )
            try
            {
                Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
                const Ogre::VertexElementType configured = meshes.getBlendWeightsBaseElementType();
                MakeMaterial( "WeightSoftware", "" );
                MakeMaterial( "WeightHardware", SkinningLine( 24, 4 ) );
                meshes.setBlendWeightsBaseElementType( Ogre::VET_FLOAT1 );
                const bool madeFloats = MakeMesh( "SkinnedWeightFloat", CMeshRecipe( 24, 4 ) );
                meshes.setBlendWeightsBaseElementType( Ogre::VET_UBYTE4_NORM );
                const bool madeBytes = MakeMesh( "SkinnedWeightByte", CMeshRecipe( 24, 4 ) );
                meshes.setBlendWeightsBaseElementType( configured );
                ASSERT_TRUE( madeFloats );
                ASSERT_TRUE( madeBytes );
                const Ogre::VertexElement* element = meshes.getByName( "SkinnedWeightByte", RenderTestGroup )->getSubMesh( 0 )->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_WEIGHTS );
                ASSERT_TRUE( GUCEF_NULL != element );
                ASSERT_TRUE( Ogre::VET_UBYTE4_NORM == element->getType() );
                CDrawResult floats, bytes, bytesOnGpu;
                Draw( "SkinnedWeightFloat", CDrawSetup( "WeightSoftware" ), floats );
                Draw( "SkinnedWeightByte", CDrawSetup( "WeightSoftware" ), bytes );
                Draw( "SkinnedWeightByte", CDrawSetup( "WeightHardware" ), bytesOnGpu );
                UInt32 different = 0, covered = 0;
                Compare( "byte against float weights, CPU", bytes.pixels, floats.pixels, different, covered );
                ASSERT_TRUE( 4000 < covered );
                ASSERT_TRUE( different * 50 <= covered );
                Compare( "byte weights, GPU against CPU", bytesOnGpu.pixels, bytes.pixels, different, covered );
                ASSERT_TRUE( different * 200 <= covered );
                ASSERT_TRUE( bytesOnGpu.isHardwareSkinned );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: the Root setup makes blend weights bytes, takes the bone limit of the render system and gives every count of weights a shadow caster" )
            try
            {
                PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
                ASSERT_TRUE( Ogre::VET_UBYTE4_NORM == Ogre::MeshManager::getSingleton().getBlendWeightsBaseElementType() );
                const PLUGINGLUE::OGRE::CHardwareSkinningSetup* skinning = setup.GetHardwareSkinningSetup();
                ASSERT_TRUE( GUCEF_NULL != skinning );
                ASSERT_TRUE( PLUGINGLUE::OGRE::CHardwareSkinningSetup::GetBoneLimitOf( *Ogre::Root::getSingleton().getRenderSystem() ) == skinning->GetBoneLimit() );
                ASSERT_TRUE( skinning->GetBoneLimit() >= PLUGINGLUE::OGRE::CHardwareSkinningSetup::DefaultBoneLimit );
                ASSERT_TRUE( Ogre::RTShader::HardwareSkinningFactory::getMaxCalculableBoneCount() == skinning->GetBoneLimit() );
                for ( UInt32 influences=1; influences<=4; ++influences )
                    ASSERT_TRUE( GUCEF_NULL != skinning->GetShadowCaster( influences ).get() );
                ASSERT_TRUE( GUCEF_NULL == skinning->GetShadowCaster( 0 ).get() && GUCEF_NULL == skinning->GetShadowCaster( 5 ).get() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "HardwareSkinning: a mesh with a skeleton and without bone assignments gets the transform of its node" )
            try
            {
                ASSERT_TRUE( MakeMesh( "SkinnedLoose", CMeshRecipe( 24, 1 ) ) );
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( "SkinnedLoose", RenderTestGroup );
                mesh->getSubMesh( 0 )->clearBoneAssignments();
                mesh->_updateCompiledBoneAssignments();
                mesh->getSubMesh( 0 )->blendIndexToBoneIndexMap.clear();
                MakeMaterial( "LooseHardware", SkinningLine( 24, 1 ) );
                Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
                Ogre::Entity* entity = sceneManager->createEntity( "loose", "SkinnedLoose", RenderTestGroup );
                entity->setMaterialName( "LooseHardware", RenderTestGroup );
                sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 2.0f, 3.0f, 4.0f ) )->attachObject( entity );
                sceneManager->getRootSceneNode()->_update( true, false );
                Ogre::RTShader::ShaderGenerator::getSingleton()._setActiveSceneManager( sceneManager );
                Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MSN_SHADERGEN );
                const bool isHardwareSkinned = entity->isHardwareAnimationEnabled();
                const unsigned short count = entity->getSubEntity( 0 )->getNumWorldTransforms();
                Ogre::Matrix4 transforms[ 2 ];
                transforms[ 0 ] = Ogre::Matrix4::IDENTITY;
                if ( 1 == count )
                    entity->getSubEntity( 0 )->getWorldTransforms( transforms );
                Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MaterialManager::DEFAULT_SCHEME_NAME );
                Ogre::Root::getSingleton().destroySceneManager( sceneManager );
                ASSERT_TRUE( isHardwareSkinned );
                ASSERT_TRUE( 1 == count );
                ASSERT_TRUE( Ogre::Vector3( 2.0f, 3.0f, 4.0f ) == transforms[ 0 ].getTrans() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "HardwareSkinning: Ogre goes down in order" )
        try
        {
            TearDownRenderOgre();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
