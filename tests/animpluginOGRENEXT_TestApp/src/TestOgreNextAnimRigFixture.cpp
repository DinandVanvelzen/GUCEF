/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreMeshManager.h"
#include "OgrePose.h"
#include "OgreMeshManager2.h"
#include "OgreSubMesh.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreVertexIndexData.h"
#include "OgreResourceGroupManager.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "TestOgreNextAnimRigFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const SwayName = "Sway";
static const char* const NamePrefix = "animpluginOGRENEXT_TestApp/pose/";

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef OgreV1Names::TOgreV1SkeletonPtr             TSkeletonPtr;
typedef OgreV1Names::TOgreV1Skeleton                TSkeleton;
typedef OgreV1Names::TOgreV1Animation               TAnimation;
typedef OgreV1Names::TOgreV1SkeletonManager         TSkeletonManager;

/*-------------------------------------------------------------------------*/

CRigFixture::CRigFixture( void )
    : m_sceneManager( GUCEF_NULL )
    , m_skeleton()
    , m_animation( GUCEF_NULL )
    , m_definition()
    , m_v1Mesh()
    , m_mesh()
    , m_item( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_name()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigFixture::~CRigFixture()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CRigFixture::Create( Ogre::SceneManager* sceneManager, const CORE::CString& name, bool withSkeleton, bool withPoses )
{GUCEF_TRACE;

    Destroy();
    m_sceneManager = sceneManager;
    m_name = name;
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;

    if ( withSkeleton )
    {
        MakeSkeleton();
        CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
        m_definition = ShareConst( imported );
        if ( !COgreSkeletonImporter::Import( *m_skeleton, *imported ) )
            return false;
    }

    MakeV1Mesh( group, withPoses );
    m_mesh = Ogre::MeshManager::getSingleton().createByImportingV1( ( CORE::CString( NamePrefix ) + name + "/mesh" ).STL_String(), group, m_v1Mesh.get(), false, false, false );
    m_mesh->load();
    if ( withSkeleton )
        m_mesh->_notifySkeleton( m_skeleton );

    m_item = sceneManager->createItem( m_mesh );
    m_node = sceneManager->getRootSceneNode()->createChildSceneNode();
    m_node->attachObject( m_item );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigFixture::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
    {
        if ( GUCEF_NULL != m_item )
            m_sceneManager->destroyItem( m_item );
        if ( GUCEF_NULL != m_node )
            m_sceneManager->destroySceneNode( m_node );
    }
    m_item = GUCEF_NULL;
    m_node = GUCEF_NULL;
    if ( m_mesh )
    {
        Ogre::MeshManager::getSingleton().remove( m_mesh );
        m_mesh.reset();
    }
    if ( m_v1Mesh )
    {
        Ogre::v1::MeshManager::getSingleton().remove( m_v1Mesh );
        m_v1Mesh.reset();
    }
    m_definition = TSkeletonDefinitionPtr();
    m_animation = GUCEF_NULL;
    if ( m_skeleton )
    {
        TSkeletonManager::getSingletonPtr()->remove( m_skeleton );
        m_skeleton.reset();
    }
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CRigFixture::ReferenceLocalAt( const char* boneName, Float32 time, Float32 weight ) const
{GUCEF_TRACE;

    m_skeleton->reset( true );
    m_animation->apply( m_skeleton.get(), time, weight );
    const OgreV1Names::TOgreV1Bone* bone = m_skeleton->getBone( boneName );
    return ToMathTransform( bone->getPosition(), bone->getOrientation(), bone->getScale() );
}

/*-------------------------------------------------------------------------*/

void
CRigFixture::MakeSkeleton( void )
{GUCEF_TRACE;

    m_skeleton = TSkeletonManager::getSingletonPtr()->create( ( CORE::CString( NamePrefix ) + m_name + "/skeleton" ).STL_String(),
                                                              PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName(), true );
    OgreV1Names::TOgreV1Bone* bones[ TestBoneCount ];
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        bones[ b ] = m_skeleton->createBone( TestBoneNames[ b ], (unsigned short) b );
        bones[ b ]->setPosition( Ogre::Vector3( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] ) );
    }
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        if ( TestBoneParents[ b ] >= 0 )
            bones[ TestBoneParents[ b ] ]->addChild( bones[ b ] );
    }
    m_skeleton->setBindingPose();

    m_animation = m_skeleton->createAnimation( SwayName, 2.0f );
    m_animation->setInterpolationMode( TAnimation::IM_LINEAR );
    m_animation->setRotationInterpolationMode( TAnimation::RIM_LINEAR );

    OgreV1Names::TOgreV1NodeAnimationTrack* hip = m_animation->createOldNodeTrack( 0 );
    const Ogre::Real times[ 3 ] = { 0.0f, 1.0f, 2.0f };
    const Ogre::Vector3 hipMoves[ 3 ] = { Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, 0.2f, 0.3f ), Ogre::Vector3( 0.0f, 0.0f, 0.6f ) };
    for ( UInt32 k=0; k<3; ++k )
        hip->createNodeKeyFrame( times[ k ] )->setTranslate( hipMoves[ k ] );

    OgreV1Names::TOgreV1NodeAnimationTrack* spine = m_animation->createOldNodeTrack( 1 );
    const Ogre::Real spineAngles[ 3 ] = { 0.0f, 40.0f, 0.0f };
    for ( UInt32 k=0; k<3; ++k )
        spine->createNodeKeyFrame( times[ k ] )->setRotation( Ogre::Quaternion( Ogre::Degree( spineAngles[ k ] ), Ogre::Vector3::UNIT_X ) );

    OgreV1Names::TOgreV1NodeAnimationTrack* head = m_animation->createOldNodeTrack( 2 );
    head->createNodeKeyFrame( 0.0f )->setScale( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
    head->createNodeKeyFrame( 2.0f )->setScale( Ogre::Vector3( 2.0f, 2.0f, 2.0f ) );
}

/*-------------------------------------------------------------------------*/

void
CRigFixture::MakeV1Mesh( const Ogre::String& group, bool withPoses )
{GUCEF_TRACE;

    m_v1Mesh = Ogre::v1::MeshManager::getSingleton().createManual( ( CORE::CString( NamePrefix ) + m_name + "/v1mesh" ).STL_String(), group );
    Ogre::v1::SubMesh* subMesh = m_v1Mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    subMesh->operationType = Ogre::OT_TRIANGLE_LIST;

    Ogre::v1::HardwareBufferManagerBase* bufferManager = m_v1Mesh->getHardwareBufferManager();
    Ogre::v1::VertexData* vertexData = OGRE_NEW Ogre::v1::VertexData( bufferManager );
    subMesh->vertexData[ Ogre::VpNormal ] = vertexData;
    vertexData->vertexStart = 0;
    vertexData->vertexCount = 3;
    vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );

    const float vertices[ 9 ] = { 0.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f };
    Ogre::v1::HardwareVertexBufferSharedPtr vertexBuffer = bufferManager->createVertexBuffer( vertexData->vertexDeclaration->getVertexSize( 0 ), 3,
                                                                                               Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    vertexBuffer->writeData( 0, vertexBuffer->getSizeInBytes(), vertices, true );
    vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );

    const Ogre::uint16 indices[ 3 ] = { 0, 1, 2 };
    Ogre::v1::IndexData* indexData = subMesh->indexData[ Ogre::VpNormal ];
    indexData->indexStart = 0;
    indexData->indexCount = 3;
    indexData->indexBuffer = bufferManager->createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_16BIT, 3, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    indexData->indexBuffer->writeData( 0, indexData->indexBuffer->getSizeInBytes(), indices, true );

    if ( withPoses )
    {
        // a target index is the index of a sub mesh plus one
        m_v1Mesh->createPose( 1, "Smile" )->addVertex( 1, Ogre::Vector3( 0.5f, 0.0f, 0.0f ) );
        m_v1Mesh->createPose( 1, "Blink" )->addVertex( 2, Ogre::Vector3( 0.0f, -0.5f, 0.0f ) );
    }

    m_v1Mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 1.0f, 1.0f, 0.0f ) ), false );
    m_v1Mesh->_setBoundingSphereRadius( 2.0f );
    m_v1Mesh->prepareForShadowMapping( false );
    m_v1Mesh->setToLoaded();
}

/*-------------------------------------------------------------------------*/

TClipBindingPtr
BindSwayClip( const CRigFixture& rig, TRotationBlendMode& mode )
{GUCEF_TRACE;

    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( ShareConst( clip ) );
    COgreClipImporter::SImportInfo info;
    if ( !COgreClipImporter::Import( *rig.GetAnimation(), *rig.GetV1Skeleton(), *clip, rig.GetDefinition().GetPointerAlways(), &info ) )
        return TClipBindingPtr();
    mode = info.rotationBlendMode;
    CClipBinding* binding = GUCEF_NEW CClipBinding();
    const TClipBindingPtr bindingPtr( ShareConst( binding ) );
    if ( !binding->Bind( clipPtr, rig.GetDefinition() ) )
        return TClipBindingPtr();
    return bindingPtr;
}

/*-------------------------------------------------------------------------*/
