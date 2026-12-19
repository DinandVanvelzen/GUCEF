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
#include <algorithm>

#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreBone.h"
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreHardwareBufferManager.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"
#include "OgrePose.h"
#include "OgreRenderTexture.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderGenerator.h"
#include "OgreSkeleton.h"
#include "OgreSkeletonInstance.h"
#include "OgreSkeletonManager.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTextureManager.h"
#include "OgreViewport.h"

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestRenderScene.h"
#include "TestSkinningBenchmark.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

// a character of a high detail pipeline: a body of 32 thousand vertices, a face of 24 thousand with its own dense rig and
// 600 morph targets of which 80 are at work at a time
const UInt32 BoneCount = 850;
const UInt32 BonesPerSubMesh = 210;
const UInt32 SubMeshCount = 5;
const UInt32 FaceSubMesh = 3;            /**< the first sub mesh with morph targets */
const UInt32 GridWidth = 112;
const UInt32 GridHeight = 100;
const UInt32 PosesPerSubMesh = 300;
const UInt32 VerticesPerPose = 600;
const UInt32 ActivePosesPerSubMesh = 40;
const UInt32 Influences = 4;
const UInt32 WarmUpFrames = 20;
const UInt32 MeasuredFrames = 100;

const char* const MeshName = "BenchmarkCharacter";
const char* const PlainMeshName = "BenchmarkCharacterNoPoses";

/*-------------------------------------------------------------------------*/

/** A chain of limbs of 10 bones each on the root; "move" turns every bone */
Ogre::SkeletonPtr
MakeSkeleton( void )
{GUCEF_TRACE;

    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( "BenchmarkCharacter.skeleton", RenderTestGroup, true );
    Ogre::Bone* root = skeleton->createBone( "b0", 0 );
    for ( UInt32 b=1; b<BoneCount; ++b )
    {
        Ogre::Bone* parent = 1 == b % 10 ? root : skeleton->getBone( (unsigned short) ( b - 1 ) );
        parent->createChild( (unsigned short) b, 1 == b % 10 ? Ogre::Vector3( 0.02f * ( b / 10 ) - 0.85f, 0, 0 ) : Ogre::Vector3( 0, 0.15f, 0 ) );
    }
    skeleton->setBindingPose();
    Ogre::Animation* move = skeleton->createAnimation( "move", 1.0f );
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        Ogre::NodeAnimationTrack* track = move->createNodeTrack( (unsigned short) b, skeleton->getBone( (unsigned short) b ) );
        for ( UInt32 k=0; k<=4; ++k )
            track->createNodeKeyFrame( 0.25f * k )->setRotation( Ogre::Quaternion( Ogre::Radian( 0.03f * sinf( 1.5707963f * k + b ) ), Ogre::Vector3::UNIT_Z ) );
    }
    return skeleton;
}

/*-------------------------------------------------------------------------*/

/** The character: its bones spread over the sub meshes, every sub mesh with a buffer for what moves and one for what does not */
void
MakeCharacter( const char* name, const Ogre::SkeletonPtr& skeleton, bool withPoses )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, RenderTestGroup );
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    const UInt32 vertexCount = GridWidth * GridHeight;
    for ( UInt32 s=0; s<SubMeshCount; ++s )
    {
        Ogre::SubMesh* subMesh = mesh->createSubMesh();
        subMesh->useSharedVertices = false;
        Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
        subMesh->vertexData = data;
        data->vertexCount = vertexCount;
        data->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
        data->vertexDeclaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        data->vertexDeclaration->addElement( 1, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
        GUCEF::vector< Float32 > moved( vertexCount * 6, 0.0f ), fixed( vertexCount * 2, 0.0f );
        const UInt32 firstBone = s * ( BoneCount - BonesPerSubMesh ) / ( SubMeshCount - 1 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const UInt32 x = v % GridWidth, y = v / GridWidth;
            moved[ v * 6 ] = 1.7f * x / GridWidth - 0.85f;
            moved[ v * 6 + 1 ] = 1.4f * y / GridHeight;
            moved[ v * 6 + 2 ] = 0.05f * s;
            moved[ v * 6 + 5 ] = 1.0f;
            fixed[ v * 2 ] = (Float32) x / GridWidth;
            fixed[ v * 2 + 1 ] = (Float32) y / GridHeight;
            for ( UInt32 k=0; k<Influences; ++k )
            {
                Ogre::VertexBoneAssignment assignment;
                assignment.vertexIndex = v;
                assignment.boneIndex = (unsigned short) ( firstBone + ( x * BonesPerSubMesh / GridWidth + k * 7 + y / 10 ) % BonesPerSubMesh );
                assignment.weight = 1.0f / ( 1.0f + k );
                subMesh->addBoneAssignment( assignment );
            }
        }
        Ogre::HardwareVertexBufferSharedPtr buffer = buffers.createVertexBuffer( 24, vertexCount, Ogre::HBU_GPU_ONLY, true );
        buffer->writeData( 0, moved.size() * sizeof( Float32 ), &moved[ 0 ], true );
        data->vertexBufferBinding->setBinding( 0, buffer );
        buffer = buffers.createVertexBuffer( 8, vertexCount, Ogre::HBU_GPU_ONLY, true );
        buffer->writeData( 0, fixed.size() * sizeof( Float32 ), &fixed[ 0 ], true );
        data->vertexBufferBinding->setBinding( 1, buffer );

        GUCEF::vector< UInt16 > indices;
        for ( UInt32 y=0; y+1<GridHeight; ++y )
        {
            for ( UInt32 x=0; x+1<GridWidth; ++x )
            {
                const UInt16 i = (UInt16) ( y * GridWidth + x );
                const UInt16 quad[ 6 ] = { i, (UInt16) ( i + 1 ), (UInt16) ( i + GridWidth ), (UInt16) ( i + 1 ), (UInt16) ( i + GridWidth + 1 ), (UInt16) ( i + GridWidth ) };
                indices.insert( indices.end(), quad, quad + 6 );
            }
        }
        subMesh->indexData->indexStart = 0;
        subMesh->indexData->indexCount = indices.size();
        subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
        subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );
    }
    if ( withPoses )
    {
        Ogre::Animation* face = mesh->createAnimation( "face", 1.0f );
        for ( UInt32 s=FaceSubMesh; s<SubMeshCount; ++s )
        {
            const unsigned short firstPose = (unsigned short) mesh->getPoseCount();
            for ( UInt32 p=0; p<PosesPerSubMesh; ++p )
            {
                Ogre::Pose* pose = mesh->createPose( (unsigned short) ( s + 1 ), "pose" + Ogre::StringConverter::toString( firstPose + p ) );
                for ( UInt32 v=0; v<VerticesPerPose; ++v )
                    pose->addVertex( ( p * 37 + v ) % vertexCount, Ogre::Vector3( 0, 0, 0.01f ), Ogre::Vector3( 0.1f, 0, 0.995f ) );
            }
            Ogre::VertexAnimationTrack* track = face->createVertexTrack( (unsigned short) ( s + 1 ), Ogre::VAT_POSE );
            Ogre::VertexPoseKeyFrame* first = track->createVertexPoseKeyFrame( 0.0f );
            Ogre::VertexPoseKeyFrame* last = track->createVertexPoseKeyFrame( 1.0f );
            for ( UInt32 p=0; p<ActivePosesPerSubMesh; ++p )
            {
                first->addPoseReference( (unsigned short) ( firstPose + p * ( PosesPerSubMesh / ActivePosesPerSubMesh ) ), 0.2f );
                last->addPoseReference( (unsigned short) ( firstPose + p * ( PosesPerSubMesh / ActivePosesPerSubMesh ) ), 0.8f );
            }
        }
    }
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -3, -3, -3 ), Ogre::Vector3( 3, 3, 3 ) ), false );
    mesh->_setBoundingSphereRadius( 5.0f );
    mesh->_notifySkeleton( skeleton );
    mesh->_updateCompiledBoneAssignments();
}

/*-------------------------------------------------------------------------*/

void
MakeMaterial( const char* name, const CORE::CString& skinning )
{GUCEF_TRACE;

    const Ogre::String script = Ogre::String( "material " ) + name + "\n{\n technique\n {\n  pass\n  {\n   rtshader_system\n   {\n    lighting_stage per_pixel\n    " + skinning.C_String() + "\n   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
}

/*-------------------------------------------------------------------------*/

/** The mean CPU time of a frame of the given characters in ms; the graphics driver runs with the drawing of a small view */
Float64
MeasureFrame( const char* meshName, const char* materialName, UInt32 characters, bool& isHardwareSkinned, bool& areBonesMoving )
{GUCEF_TRACE;

    const UInt32 side = 64;
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setAspectRatio( 1.0f );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0.7f, 8 ) )->attachObject( camera );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL ) );
    lightNode->setDirection( Ogre::Vector3( -0.3f, -0.3f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    GUCEF::vector< Ogre::Entity* > entities;
    for ( UInt32 c=0; c<characters; ++c )
    {
        Ogre::Entity* entity = sceneManager->createEntity( "character" + Ogre::StringConverter::toString( c ), meshName, RenderTestGroup );
        entity->setMaterialName( materialName, RenderTestGroup );
        const char* const names[ 2 ] = { "move", "face" };
        for ( UInt32 i=0; i<2; ++i )
            if ( entity->getAllAnimationStates()->hasAnimationState( names[ i ] ) )
                entity->getAnimationState( names[ i ] )->setEnabled( true );
        sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0.3f * c, 0, 0 ) )->attachObject( entity );
        entities.push_back( entity );
    }
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "SkinningBenchmarkView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, side, side, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );

    GUCEF::vector< UInt8 > pixels( side * side * 4 );
    Ogre::Quaternion firstPose;
    UInt64 start = 0;
    for ( UInt32 f=0; f<WarmUpFrames+MeasuredFrames; ++f )
    {
        if ( WarmUpFrames == f )
        {
            // the GPU has caught up before the measured frames start
            target->copyContentsToMemory( Ogre::Box( 0, 0, side, side ), Ogre::PixelBox( side, side, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
            firstPose = entities[ 0 ]->getSkeleton()->getBone( (unsigned short) ( BoneCount - 1 ) )->_getDerivedOrientation();
            start = MT::PrecisionTickCount();
        }
        Ogre::Root::getSingleton()._fireFrameStarted();
        for ( size_t e=0; e<entities.size(); ++e )
        {
            Ogre::AnimationStateSet* states = entities[ e ]->getAllAnimationStates();
            for ( Ogre::EnabledAnimationStateList::const_iterator i = states->getEnabledAnimationStates().begin(); i != states->getEnabledAnimationStates().end(); ++i )
                (*i)->addTime( 0.0166f );
        }
        target->update();
        // counts the frame: the bones are evaluated once per frame
        Ogre::Root::getSingleton()._fireFrameRenderingQueued();
    }
    const Float64 ms = 1000.0 * (Float64) ( MT::PrecisionTickCount() - start ) / (Float64) MT::PrecisionTimerResolution() / MeasuredFrames;
    areBonesMoving = !firstPose.equals( entities[ 0 ]->getSkeleton()->getBone( (unsigned short) ( BoneCount - 1 ) )->_getDerivedOrientation(), Ogre::Radian( 0.0001f ) );
    Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MSN_SHADERGEN );
    isHardwareSkinned = entities[ 0 ]->isHardwareAnimationEnabled();
    Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MaterialManager::DEFAULT_SCHEME_NAME );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    return ms;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkinningBenchmarkTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SkinningBenchmark" );

    GUCEF_TESTFW_LONG_PERF_TESTCASE( "SkinningBenchmark: the CPU time of a frame with characters of 850 bones and 600 morph targets, skinned by the CPU and by the GPU (report only, opt in)" )
    try
    {
        const CORE::CString noRender = GetNoRenderReason();
        if ( !noRender.IsNULLOrEmpty() )
        {
            GUCEF_TESTFW_SKIP( noRender.C_String() );
        }
        else
        {
            const bool isReady = SetUpRenderOgre();
            ASSERT_TRUE( isReady );
            if ( isReady )
            {
                Ogre::SkeletonPtr skeleton = MakeSkeleton();
                MakeCharacter( MeshName, skeleton, true );
                MakeCharacter( PlainMeshName, skeleton, false );
                MakeMaterial( "BenchmarkSoftware", "" );
                MakeMaterial( "BenchmarkHardware", "hardware_skinning " + CORE::UInt32ToString( BonesPerSubMesh ) + " " + CORE::UInt32ToString( Influences ) + " linear" );
                const char* const meshes[ 2 ] = { MeshName, PlainMeshName };
                const char* const titles[ 2 ] = { "with 80 of 600 morph targets at work", "without morph targets" };
                const UInt32 counts[ 2 ] = { 1, 4 };
                for ( UInt32 m=0; m<2; ++m )
                {
                    for ( UInt32 c=0; c<2; ++c )
                    {
                        bool isCpuOnGpu = false, isGpuOnGpu = false, areCpuBonesMoving = false, areGpuBonesMoving = false;
                        const Float64 cpu = MeasureFrame( meshes[ m ], "BenchmarkSoftware", counts[ c ], isCpuOnGpu, areCpuBonesMoving );
                        const Float64 gpu = MeasureFrame( meshes[ m ], "BenchmarkHardware", counts[ c ], isGpuOnGpu, areGpuBonesMoving );
                        ASSERT_TRUE( !isCpuOnGpu );
                        ASSERT_TRUE( isGpuOnGpu );
                        ASSERT_TRUE( areCpuBonesMoving && areGpuBonesMoving );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SkinningBenchmark: " << counts[ c ] << " character(s) of " << BoneCount << " bones and "
                            << SubMeshCount * GridWidth * GridHeight << " vertices " << titles[ m ] << ": " << cpu << " ms per frame skinned by the CPU, " << gpu << " ms skinned by the GPU" );
                    }
                }
            }
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        // nothing was started: the frame of the test case reports the skip
        throw;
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
    // also after an error: the next suite starts Ogre again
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
