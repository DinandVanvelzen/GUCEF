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

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#include "animpluginOGRE_COgreSkeletonCodec.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */

#include "TestOgreAnimSupport.h"
#include "TestSkeletonInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The positions of the vertices of the first submesh of an entity as Ogre skins them in software */
bool
ReadSkinnedPositions( Ogre::Entity& entity, GUCEF::vector< Ogre::Vector3 >& positions )
{
    positions.clear();
    if ( 0 == entity.getNumSubEntities() )
        return false;
    Ogre::SubEntity* subEntity = entity.getSubEntity( 0 );
    const Ogre::VertexData* data = subEntity->getSubMesh()->useSharedVertices ? entity._getSkelAnimVertexData() : subEntity->_getSkelAnimVertexData();
    if ( GUCEF_NULL == data )
        return false;
    const Ogre::VertexElement* element = data->vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
    if ( GUCEF_NULL == element )
        return false;
    Ogre::HardwareVertexBufferSharedPtr buffer = data->vertexBufferBinding->getBuffer( element->getSource() );
    Ogre::HardwareBufferLockGuard lock( buffer, Ogre::HardwareBuffer::HBL_READ_ONLY );
    const unsigned char* base = static_cast< const unsigned char* >( lock.pData ) + data->vertexStart * buffer->getVertexSize();
    for ( size_t v=0; v<data->vertexCount; ++v )
    {
        const float* p = GUCEF_NULL;
        element->baseVertexPointerToElement( const_cast< unsigned char* >( base + v * buffer->getVertexSize() ), &p );
        positions.push_back( Ogre::Vector3( p[ 0 ], p[ 1 ], p[ 2 ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether some position is within the tolerance of the point */
bool
HasPosition( const GUCEF::vector< Ogre::Vector3 >& positions, const Ogre::Vector3& point, Ogre::Real tolerance )
{
    for ( size_t i=0; i<positions.size(); ++i )
        if ( positions[ i ].positionEquals( point, tolerance ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
AnyAnimationStateEnabled( Ogre::Entity& entity )
{
    Ogre::AnimationStateSet* states = entity.getAllAnimationStates();
    return GUCEF_NULL != states && states->hasEnabledAnimationState();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkeletonWithoutRenderSystemTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonInstance: without a render system Ogre loads the cooked skeleton, and so does the codec of the glue through the VFS" )
    try
    {
        // nothing of a render system exists or is initialised here
        ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() );
        ASSERT_FALSE( Ogre::Root::getSingleton().isInitialised() );

        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), false ) );
        Ogre::SkeletonPtr skeleton = Ogre::static_pointer_cast< Ogre::Skeleton >( Ogre::SkeletonManager::getSingleton().load( CreatureSkeletonName, CreatureGroup ) );
        ASSERT_TRUE( (bool) skeleton );
        if ( skeleton )
        {
            ASSERT_TRUE( skeleton->isLoaded() && TestBoneCount == skeleton->getNumBones() );
            ASSERT_TRUE( 1 == skeleton->getNumAnimations() && skeleton->hasAnimation( CreatureClipName ) );

            // a SkeletonInstance, as an entity makes it, works without a render system too
            Ogre::SkeletonInstance* instance = OGRE_NEW Ogre::SkeletonInstance( skeleton );
            instance->load();
            ASSERT_TRUE( TestBoneCount == instance->getNumBones() );
            Ogre::Bone* tail = instance->getBone( "Tail1" );
            tail->setManuallyControlled( true );
            tail->setOrientation( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_X ) );
            ASSERT_TRUE( instance->hasManualBones() && instance->getManualBonesDirty() );
            instance->_updateTransforms();
            ASSERT_TRUE( instance->getBone( "Tail2" )->_getDerivedPosition().positionEquals( Ogre::Vector3( 0.0f, 1.4f, -0.3f ), 1.0e-4f ) );
            OGRE_DELETE instance;
        }

        // the codec reads the file from the VFS, Ogre's serializer behind it
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, GetCreatureFolder() + "/" + CreatureSkeletonName, "rb" ) );
        CORE::CDynamicBufferAccess access( file );
        ANIMPLUGINOGRE::COgreSkeletonCodec codec;
        ASSERT_TRUE( codec.CanRead( file.GetConstBufferPtr(), file.GetDataSize() ) );
        ANIMATION::CSkeletonDefinition definition;
        ASSERT_TRUE( codec.ReadSkeleton( access, definition ) );
        ASSERT_TRUE( TestBoneCount == definition.GetBoneCount() );
        DropOgreGroup( CreatureGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformSkeletonInstanceSkinningTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonInstance: an entity skins from a manually controlled bone while no AnimationState is enabled" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "creature", CreatureMeshName, CreatureGroup );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        ASSERT_TRUE( entity->hasSkeleton() );
        // the skinned positions are read back from the software skinning of Ogre; the GPU path takes the same bone matrices
        entity->addSoftwareAnimationRequest( false );

        ASSERT_FALSE( AnyAnimationStateEnabled( *entity ) );
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        Ogre::Bone* tail = skeleton->getBone( "Tail1" );

        // before: no manual bone and no enabled state, so Ogre sees nothing to animate
        ASSERT_FALSE( entity->_isAnimated() );

        // the bone manually controlled and turned up a quarter about +X: the tail tip ( +-0.1, 1, -0.7 ) is then at ( +-0.1, 1.4, -0.3 )
        tail->setManuallyControlled( true );
        tail->setOrientation( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_X ) );
        ASSERT_FALSE( AnyAnimationStateEnabled( *entity ) );
        ASSERT_TRUE( entity->_isAnimated() && entity->_isSkeletonAnimated() );
        entity->_updateAnimation();
        GUCEF::vector< Ogre::Vector3 > positions;
        ASSERT_TRUE( ReadSkinnedPositions( *entity, positions ) );
        ASSERT_TRUE( 4 == positions.size() );
        ASSERT_TRUE( HasPosition( positions, Ogre::Vector3( 0.1f, 1.4f, -0.3f ), 1.0e-3f ) );
        ASSERT_TRUE( HasPosition( positions, Ogre::Vector3( -0.1f, 1.4f, -0.3f ), 1.0e-3f ) );
        ASSERT_TRUE( HasPosition( positions, Ogre::Vector3( 0.1f, 1.0f, -0.3f ), 1.0e-3f ) );

        // a later change of the manual bone alone is picked up again: half a turn puts the tip at ( +-0.1, 1, 0.1 )
        tail->setOrientation( Ogre::Quaternion( Ogre::Degree( 180 ), Ogre::Vector3::UNIT_X ) );
        ASSERT_TRUE( skeleton->getManualBonesDirty() );
        entity->_updateAnimation();
        ASSERT_TRUE( ReadSkinnedPositions( *entity, positions ) );
        ASSERT_TRUE( HasPosition( positions, Ogre::Vector3( 0.1f, 1.0f, 0.1f ), 1.0e-3f ) );
        ASSERT_FALSE( AnyAnimationStateEnabled( *entity ) );

        tail->setManuallyControlled( false );
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( CreatureGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonInstance test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
