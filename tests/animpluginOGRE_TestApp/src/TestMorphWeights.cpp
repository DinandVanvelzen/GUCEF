/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#include "animpluginOGRE_COgreMorphWeightApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H
#include "animpluginOGRE_CRigLogicMorphSink.h"
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H ? */

#include "TestOgreAnimSupport.h"
#include "TestMorphWeights.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const MorphMeshName = "gucefTestMorphQuad";
const char* const MorphMeshNoPosesName = "gucefTestMorphQuadNoPoses";

/** A quad of one submesh with its own vertex data; with poses "Smile" (vertex 3 up) and "Blink" (vertex 0 along +x) and a pose animation "Blink" */
Ogre::MeshPtr
BuildQuad( const char* name, bool withPoses )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    Ogre::SubMesh* sub = mesh->createSubMesh();
    sub->useSharedVertices = false;
    sub->vertexData = OGRE_NEW Ogre::VertexData();
    sub->vertexData->vertexCount = 4;
    sub->vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    const float positions[ 12 ] = { 0,0,0,  1,0,0,  1,1,0,  0,1,0 };
    Ogre::HardwareVertexBufferSharedPtr vb = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 12, 4, Ogre::HBU_GPU_ONLY );
    vb->writeData( 0, sizeof( positions ), positions, true );
    sub->vertexData->vertexBufferBinding->setBinding( 0, vb );
    const Ogre::uint16 indices[ 6 ] = { 0,1,2,  0,2,3 };
    sub->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 6, Ogre::HBU_GPU_ONLY );
    sub->indexData->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
    sub->indexData->indexCount = 6;
    mesh->_setBounds( Ogre::AxisAlignedBox( 0,0,-1, 2,2,1 ) );
    mesh->_setBoundingSphereRadius( 3.0f );

    if ( withPoses )
    {
        Ogre::Pose* smile = mesh->createPose( 1, "Smile" );
        smile->addVertex( 3, Ogre::Vector3( 0.0f, 0.3f, 0.0f ) );
        Ogre::Pose* blink = mesh->createPose( 1, "Blink" );
        blink->addVertex( 0, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
        Ogre::Animation* animation = mesh->createAnimation( "Blink", 1.0f );
        Ogre::VertexAnimationTrack* track = animation->createVertexTrack( 1, Ogre::VAT_POSE );
        track->createVertexPoseKeyFrame( 0.0f )->addPoseReference( 1, 0.0f );
        track->createVertexPoseKeyFrame( 1.0f )->addPoseReference( 1, 1.0f );
    }
    return mesh;
}

/** The influence of a pose in the manual animation, -1 when not referenced */
float
ManualInfluence( const Ogre::MeshPtr& mesh, Ogre::ushort poseIndex )
{
    Ogre::Animation* animation = mesh->getAnimation( COgreMorphWeightApplier::ManualAnimationName );
    Ogre::VertexPoseKeyFrame* keyFrame = animation->getVertexTrack( 1 )->getVertexPoseKeyFrame( 0 );
    const Ogre::VertexPoseKeyFrame::PoseRefList& refs = keyFrame->getPoseReferences();
    for ( size_t r=0; r<refs.size(); ++r )
        if ( refs[ r ].poseIndex == poseIndex )
            return refs[ r ].influence;
    return -1.0f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMorphWeightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MorphWeights: weights of poses by name end up in the manual animation, the mesh animation is sampled, appliers share the animation per mesh" )
    try
    {
        Ogre::MeshPtr mesh = BuildQuad( MorphMeshName, true );
        Ogre::MeshPtr bare = BuildQuad( MorphMeshNoPosesName, false );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "morphA", mesh );
        Ogre::Entity* entityB = sceneManager->createEntity( "morphB", mesh );
        Ogre::Entity* entityBare = sceneManager->createEntity( "morphBare", bare );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entityB );

        {
            COgreMorphWeightApplier none;
            ASSERT_FALSE( none.Attach( entityBare ) );
            ASSERT_FALSE( none.IsAttached() );
            ASSERT_FALSE( bare->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );
        }

        COgreMorphWeightApplier first;
        ASSERT_TRUE( first.Attach( entity ) );
        ASSERT_TRUE( mesh->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );
        ASSERT_TRUE( 2 == first.GetWeightCount() );
        ASSERT_TRUE( CORE::CString( "Smile" ) == first.GetWeightName( 0 ) && CORE::CString( "Blink" ) == first.GetWeightName( 1 ) );
        ASSERT_TRUE( 0 == first.FindWeight( "Smile" ) && 1 == first.FindWeight( "Blink" ) );
        ASSERT_TRUE( 1 == first.FindWeight( "face/Blink" ) && 0 == first.FindWeight( "face.Smile" ) );
        ASSERT_TRUE( -1 == first.FindWeight( "Frown" ) );
        ASSERT_FALSE( first.SetWeight( 2, 1.0f ) );

        // the entity animates its vertices from the manual animation
        ASSERT_TRUE( GUCEF_NULL != entity->getAllAnimationStates() && entity->getAnimationState( COgreMorphWeightApplier::ManualAnimationName )->getEnabled() );
        ASSERT_TRUE( first.SetWeight( 0, 0.5f ) );
        ASSERT_TRUE( 0.5f == first.GetWeight( 0 ) );
        first.Apply();
        entity->_updateAnimation();
        ASSERT_TRUE( fabsf( ManualInfluence( mesh, 0 ) - 0.5f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( ManualInfluence( mesh, 1 ) - 0.0f ) < 1.0e-5f );

        // the pose animation of the mesh at a time gives the weights
        ASSERT_TRUE( first.SampleMeshAnimation( "Blink", 0.25f ) );
        ASSERT_TRUE( fabsf( first.GetWeight( 1 ) - 0.25f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( first.GetWeight( 0 ) ) < 1.0e-5f );
        first.Apply();
        ASSERT_TRUE( fabsf( ManualInfluence( mesh, 1 ) - 0.25f ) < 1.0e-5f );
        ASSERT_FALSE( first.SampleMeshAnimation( "Missing", 0.0f ) );

        // a second applier on the same mesh: the animation stays until both are gone
        {
            COgreMorphWeightApplier second;
            ASSERT_TRUE( second.Attach( entityB ) );
            ASSERT_TRUE( 2 == second.GetWeightCount() );
            second.SetWeight( 1, 1.0f );
            second.Apply();
            ASSERT_TRUE( fabsf( ManualInfluence( mesh, 1 ) - 1.0f ) < 1.0e-5f );
            first.Detach();
            ASSERT_FALSE( first.IsAttached() );
            ASSERT_TRUE( mesh->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );
            entityB->_updateAnimation();
        }
        ASSERT_FALSE( mesh->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );
        ASSERT_TRUE( mesh->hasAnimation( "Blink" ) );

        // attach again after the animation was removed
        ASSERT_TRUE( first.Attach( entity ) );
        ASSERT_TRUE( mesh->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );
        first.Detach();
        ASSERT_FALSE( mesh->hasAnimation( COgreMorphWeightApplier::ManualAnimationName ) );

        sceneManager->destroyAllEntities();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
        Ogre::MeshManager::getSingleton().remove( bare );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MorphWeights test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MorphWeights: the weights of a rig logic reach the poses named like its blend shapes, the blend shape without a pose is left out" )
    try
    {
        Ogre::MeshPtr mesh = BuildQuad( "gucefTestRigLogicQuad", true );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "rigLogicMorph", mesh );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        COgreMorphWeightApplier applier;
        ASSERT_TRUE( applier.Attach( entity ) );

        ANIMATION::CRigLogicDefinition definition;
        ANIMATION::CRigLogicDefinition::SContent content;
        content.blendShapes.push_back( "Blink" ); content.blendShapes.push_back( "head/Smile" ); content.blendShapes.push_back( "NoPose" );
        definition.SetContent( content );
        CRigLogicMorphSink sink;
        ASSERT_TRUE( 2 == sink.Bind( definition, applier ) );
        const Float32 weights[ 3 ] = { 0.75f, 0.25f, 0.5f };
        sink.OnRigLogicWeights( definition, weights, 3, GUCEF_NULL, 0 );
        ASSERT_TRUE( 0.25f == applier.GetWeight( (UInt32) applier.FindWeight( "Smile" ) ) && 0.75f == applier.GetWeight( (UInt32) applier.FindWeight( "Blink" ) ) );
        applier.Apply();
        entity->_updateAnimation();
        // fewer weights than blend shapes are given, and none once unbound
        const Float32 one[ 1 ] = { 1.0f };
        sink.OnRigLogicWeights( definition, one, 1, GUCEF_NULL, 0 );
        ASSERT_TRUE( 1.0f == applier.GetWeight( (UInt32) applier.FindWeight( "Blink" ) ) && 0.25f == applier.GetWeight( (UInt32) applier.FindWeight( "Smile" ) ) );
        sink.Unbind();
        sink.OnRigLogicWeights( definition, weights, 3, GUCEF_NULL, 0 );
        ASSERT_TRUE( 1.0f == applier.GetWeight( (UInt32) applier.FindWeight( "Blink" ) ) );
        applier.Detach();
        sceneManager->destroyAllEntities();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
