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

#include <math.h>

#include "OgreRoot.h"
#include "OgreAbiUtils.h"
#include "OgreNULLRenderSystem.h"
#include "OgreArchiveManager.h"
#include "OgreFileSystem.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsUnlit.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreSubMesh.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreVertexIndexData.h"
#include "OgreResourceGroupManager.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreBone.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#include "animpluginOGRENEXT_COgreNextPoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#include "animpluginOGRENEXT_COgreNextSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTDEBUGSKELETONDATA_H
#include "animpluginOGRENEXT_COgreNextDebugSkeletonData.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTDEBUGSKELETONDATA_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTDEBUGSKELETONDATA_H ? */

#include "TestOgreNextAnimSupport.h"
#include "TestOgreNextAnimPose.h"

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

typedef OgreV1Names::TOgreV1SkeletonPtr             TSkeletonPtr;
typedef OgreV1Names::TOgreV1Skeleton                TSkeleton;
typedef OgreV1Names::TOgreV1Animation               TAnimation;
typedef OgreV1Names::TOgreV1SkeletonManager         TSkeletonManager;
typedef PLUGINGLUE::OGRENEXT::COgreNextRootSetup    TRootSetup;

const Float32 Tolerance = 1.0e-3f;
const char* const NamePrefix = "animpluginOGRENEXT_TestApp/pose/";
const char* const SwayName = "Sway";

/*-------------------------------------------------------------------------*/

/** Shares an object made here as immutable */
template < typename T >
CORE::CTSharedPtr< const T, MT::CMutex >
ShareConst( T* object )
{GUCEF_TRACE;

    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

/** The folder of the data of a module in the build tree: the folder 'data' beside the folder of the programs */
CORE::CString
GetModuleDataFolder( const CORE::CString& moduleName )
{GUCEF_TRACE;

    CORE::CString path = CORE::CombinePath( CORE::RelativePath( "$MODULEDIR$" ), ".." );
    path = CORE::CombinePath( path, "data" );
    return CORE::CombinePath( path, moduleName );
}

/*-------------------------------------------------------------------------*/

/** The folder that holds the Ogre-Next files of a folder name that the Hlms gives, as 'Hlms/Common/GLSL' */
CORE::CString
GetHlmsFolder( const Ogre::String& relativePath )
{GUCEF_TRACE;

    const size_t first = relativePath.find( '/' );
    if ( Ogre::String::npos == first )
        return CORE::CString::Empty;
    const size_t second = relativePath.find( '/', first + 1 );
    const Ogre::String element = relativePath.substr( first + 1, Ogre::String::npos == second ? Ogre::String::npos : second - first - 1 );

    CORE::CString moduleName;
    if ( "Common" == element )
        moduleName = "OgreNextMain";
    else if ( "Unlit" == element )
        moduleName = "OgreNextHlmsUnlit";
    else
        return CORE::CString::Empty;
    return CORE::CombinePath( GetModuleDataFolder( moduleName ), relativePath );
}

/*-------------------------------------------------------------------------*/

/**
 *  A Root with the NULL render system and the Unlit Hlms as the default one, so that items can be made. Owns what it
 *  makes and takes it down again in the opposite order
 */
class CSceneEnvironment
{
    public:

    CSceneEnvironment( void )
        : m_setup()
        , m_renderSystem( GUCEF_NULL )
        , m_fileSystemFactory( GUCEF_NULL )
        , m_sceneManager( GUCEF_NULL )
    {GUCEF_TRACE;
    }

    ~CSceneEnvironment()
    {GUCEF_TRACE;

        Destroy();
    }

    bool Create( void )
    {GUCEF_TRACE;

        if ( !m_setup.CreateRoot() )
            return false;
        Ogre::Root* root = m_setup.GetRoot();
        m_renderSystem = OGRE_NEW Ogre::NULLRenderSystem();
        root->addRenderSystem( m_renderSystem );
        root->setRenderSystem( m_renderSystem );
        root->initialise( true );

        m_fileSystemFactory = OGRE_NEW Ogre::FileSystemArchiveFactory();
        Ogre::ArchiveManager::getSingleton().addArchiveFactory( m_fileSystemFactory );

        Ogre::String dataFolder;
        Ogre::StringVector libraries;
        Ogre::HlmsUnlit::getDefaultPaths( dataFolder, libraries );
        Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
        Ogre::Archive* dataArchive = archives.load( GetHlmsFolder( dataFolder ).STL_String(), m_fileSystemFactory->getType(), true );
        Ogre::ArchiveVec libraryArchives;
        for ( size_t i=0; i<libraries.size(); ++i )
            libraryArchives.push_back( archives.load( GetHlmsFolder( libraries[ i ] ).STL_String(), m_fileSystemFactory->getType(), true ) );
        if ( GUCEF_NULL == dataArchive )
            return false;
        root->getHlmsManager()->registerHlms( OGRE_NEW Ogre::HlmsUnlit( dataArchive, &libraryArchives ) );
        root->getHlmsManager()->useDefaultDatablockFrom( Ogre::HLMS_UNLIT );

        m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 0, "animpluginOGRENEXT_TestApp" );
        return GUCEF_NULL != m_sceneManager;
    }

    void Destroy( void )
    {GUCEF_TRACE;

        Ogre::Root* root = m_setup.GetRoot();
        if ( GUCEF_NULL != root && GUCEF_NULL != m_sceneManager )
            root->destroySceneManager( m_sceneManager );
        m_sceneManager = GUCEF_NULL;
        m_setup.DestroyRoot();
        if ( GUCEF_NULL != m_renderSystem )
            OGRE_DELETE m_renderSystem;
        m_renderSystem = GUCEF_NULL;
        if ( GUCEF_NULL != m_fileSystemFactory )
            OGRE_DELETE m_fileSystemFactory;
        m_fileSystemFactory = GUCEF_NULL;
    }

    Ogre::SceneManager* GetSceneManager( void ) const
    {GUCEF_TRACE;

        return m_sceneManager;
    }

    private:

    CSceneEnvironment( const CSceneEnvironment& src );
    CSceneEnvironment& operator=( const CSceneEnvironment& src );

    private:

    TRootSetup m_setup;
    Ogre::RenderSystem* m_renderSystem;
    Ogre::FileSystemArchiveFactory* m_fileSystemFactory;
    Ogre::SceneManager* m_sceneManager;
};

/*-------------------------------------------------------------------------*/

/**
 *  The test rig as an Ogre 1.x skeleton with the animation "Sway" (Hip moves, Spine turns about X, Head scales), a mesh
 *  of one triangle that uses the skeleton, and an Item of the mesh on a scene node
 */
class CRigFixture
{
    public:

    CRigFixture( void )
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

    ~CRigFixture()
    {GUCEF_TRACE;

        Destroy();
    }

    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& name, bool withSkeleton )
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

        MakeV1Mesh( group );
        m_mesh = Ogre::MeshManager::getSingleton().createByImportingV1( ( CORE::CString( NamePrefix ) + name + "/mesh" ).STL_String(), group, m_v1Mesh.get(), false, false, false );
        m_mesh->load();
        if ( withSkeleton )
            m_mesh->_notifySkeleton( m_skeleton );

        m_item = sceneManager->createItem( m_mesh );
        m_node = sceneManager->getRootSceneNode()->createChildSceneNode();
        m_node->attachObject( m_item );
        return true;
    }

    void Destroy( void )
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

    Ogre::Item* GetItem( void ) const {GUCEF_TRACE; return m_item;}
    Ogre::SceneNode* GetNode( void ) const {GUCEF_TRACE; return m_node;}
    const TSkeletonDefinitionPtr& GetDefinition( void ) const {GUCEF_TRACE; return m_definition;}
    TSkeleton* GetV1Skeleton( void ) const {GUCEF_TRACE; return m_skeleton.get();}
    TAnimation* GetAnimation( void ) const {GUCEF_TRACE; return m_animation;}

    /** The local transform of a bone as Ogre-Next 1.x animates the skeleton at a time with a weight */
    MATH::TFloat32Transform3D
    ReferenceLocalAt( const char* boneName, Float32 time, Float32 weight ) const
    {GUCEF_TRACE;

        m_skeleton->reset( true );
        m_animation->apply( m_skeleton.get(), time, weight );
        const OgreV1Names::TOgreV1Bone* bone = m_skeleton->getBone( boneName );
        return ToMathTransform( bone->getPosition(), bone->getOrientation(), bone->getScale() );
    }

    private:

    CRigFixture( const CRigFixture& src );
    CRigFixture& operator=( const CRigFixture& src );

    void MakeSkeleton( void )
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

    void MakeV1Mesh( const Ogre::String& group )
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

        m_v1Mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 1.0f, 1.0f, 0.0f ) ), false );
        m_v1Mesh->_setBoundingSphereRadius( 2.0f );
        m_v1Mesh->prepareForShadowMapping( false );
        m_v1Mesh->setToLoaded();
    }

    private:

    Ogre::SceneManager* m_sceneManager;
    TSkeletonPtr m_skeleton;
    TAnimation* m_animation;
    TSkeletonDefinitionPtr m_definition;
    Ogre::v1::MeshPtr m_v1Mesh;
    Ogre::MeshPtr m_mesh;
    Ogre::Item* m_item;
    Ogre::SceneNode* m_node;
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

/** The clip of the animation of the rig bound to the definition of the rig */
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

/** A definition of the rig with Tail1 under Spine instead of under Hip */
bool
BuildReparentedDefinition( CSkeletonDefinition& out )
{GUCEF_TRACE;

    CSkeletonDefinitionBuilder builder;
    builder.SetId( "reparented" );
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        MATH::TFloat32Transform3D local;
        local.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] );
        const Int32 parent = 3 == b ? 1 : TestBoneParents[ b ];
        builder.AddBone( TestBoneNames[ b ], parent, local );
    }
    return builder.Build( out );
}

/*-------------------------------------------------------------------------*/

bool
BoneHasLocal( const COgreNextPoseApplier& applier, UInt32 bone, const MATH::TFloat32Transform3D& expected, Float32 tolerance )
{GUCEF_TRACE;

    const Ogre::Bone* ogreBone = applier.GetOgreBone( bone );
    if ( GUCEF_NULL == ogreBone )
        return false;
    return NearTransform( ToMathTransform( ogreBone->getPosition(), ogreBone->getOrientation(), ogreBone->getScale() ), expected, tolerance );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestPoseApplier( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PoseApplier: bones are matched by name, made manual bones and handed back; a pose moves a bone and a wrong bone count writes nothing" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "applier", true ) );
            ASSERT_TRUE( rig.GetItem()->hasSkeleton() );
            Ogre::SkeletonInstance* instance = rig.GetItem()->getSkeletonInstance();
            const TSkeletonDefinitionPtr& definition = rig.GetDefinition();

            COgreNextPoseApplier applier;
            ASSERT_FALSE( applier.IsBound() );
            CPose empty( 2 );
            ASSERT_FALSE( applier.Apply( empty ) );
            ASSERT_TRUE( applier.Bind( definition, instance ) );
            ASSERT_TRUE( applier.IsBound() );
            ASSERT_TRUE( TestBoneCount == applier.GetBoundBoneCount() );
            ASSERT_TRUE( instance == applier.GetSkeletonInstance() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
            {
                const Ogre::Bone* bone = applier.GetOgreBone( b );
                ASSERT_TRUE( GUCEF_NULL != bone );
                if ( GUCEF_NULL != bone )
                {
                    ASSERT_TRUE( definition->GetBone( b ).name == bone->getName().c_str() );
                    ASSERT_TRUE( instance->isManualBone( instance->getBone( bone->getName() ) ) );
                }
            }
            ASSERT_TRUE( GUCEF_NULL == applier.GetOgreBone( TestBoneCount ) );

            CPose pose;
            pose.Reserve( TestBoneCount );
            definition->GetBindPose( pose );
            MATH::TFloat32Transform3D spine = pose.GetTransform( 1 );
            spine.position = MATH::TFloat32Transform3D::TPositionVector( 0.1f, 0.6f, 0.2f );
            spine.rotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_X ) );
            spine.scale = MATH::TFloat32Vector3D( 2.0f, 3.0f, 4.0f );
            pose.SetTransform( 1, spine );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( BoneHasLocal( applier, 1, spine, 1.0e-4f ) );
            const Int32 head = definition->FindBone( "Head" );
            ASSERT_TRUE( head >= 0 && BoneHasLocal( applier, (UInt32) head, pose.GetTransform( (UInt32) head ), 1.0e-4f ) );

            // another bone count: nothing is written
            MATH::TFloat32Transform3D moved = spine;
            moved.position = MATH::TFloat32Transform3D::TPositionVector( 9.0f, 9.0f, 9.0f );
            CPose other( 2 );
            other.SetTransform( 1, moved );
            ASSERT_FALSE( applier.Apply( other ) );
            ASSERT_TRUE( BoneHasLocal( applier, 1, spine, 1.0e-4f ) );

            // handed back: no manual bones, the binding pose again
            applier.Unbind();
            ASSERT_FALSE( applier.IsBound() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
                ASSERT_FALSE( instance->isManualBone( instance->getBone( definition->GetBone( b ).name.STL_String() ) ) );
            const Ogre::Bone* spineBone = instance->getBone( "Spine" );
            ASSERT_TRUE( ToOgreVector( definition->GetBone( 1 ).bindLocal.position ).positionEquals( spineBone->getPosition(), 1.0e-4f ) );
            ASSERT_TRUE( spineBone->getScale().positionEquals( Ogre::Vector3::UNIT_SCALE, 1.0e-4f ) );
            ASSERT_FALSE( applier.Apply( pose ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PoseApplier test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseApplier: a bone under another parent in the definition, a bone of another name and an empty binding drive nothing" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "variants", true ) );
            Ogre::SkeletonInstance* instance = rig.GetItem()->getSkeletonInstance();

            // Tail1 under Spine: it and its child Tail2 drive nothing, the rest binds
            CSkeletonDefinition* reparented = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr reparentedPtr( ShareConst( reparented ) );
            ASSERT_TRUE( BuildReparentedDefinition( *reparented ) );
            COgreNextPoseApplier applier;
            ASSERT_TRUE( applier.Bind( reparentedPtr, instance ) );
            ASSERT_TRUE( 3 == applier.GetBoundBoneCount() );
            ASSERT_TRUE( GUCEF_NULL == applier.GetOgreBone( (UInt32) reparented->FindBone( "Tail1" ) ) );
            ASSERT_TRUE( GUCEF_NULL == applier.GetOgreBone( (UInt32) reparented->FindBone( "Tail2" ) ) );
            ASSERT_FALSE( instance->isManualBone( instance->getBone( "Tail1" ) ) );
            ASSERT_TRUE( instance->isManualBone( instance->getBone( "Spine" ) ) );
            applier.Unbind();

            // bones of other names bind nothing
            CSkeletonDefinitionBuilder builder;
            builder.SetId( "renamed" );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
            {
                MATH::TFloat32Transform3D local;
                builder.AddBone( "Other" + CORE::UInt32ToString( b ), TestBoneParents[ b ], local );
            }
            CSkeletonDefinition* renamed = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr renamedPtr( ShareConst( renamed ) );
            ASSERT_TRUE( builder.Build( *renamed ) );
            ASSERT_FALSE( applier.Bind( renamedPtr, instance ) );
            ASSERT_FALSE( applier.IsBound() );

            // nothing to bind to
            ASSERT_FALSE( applier.Bind( TSkeletonDefinitionPtr(), instance ) );
            ASSERT_FALSE( applier.Bind( reparentedPtr, GUCEF_NULL ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PoseApplier test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseApplier: held bones go back to the binding pose and are not written, released bones are written again" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "held", true ) );
            Ogre::SkeletonInstance* instance = rig.GetItem()->getSkeletonInstance();
            const TSkeletonDefinitionPtr& definition = rig.GetDefinition();
            COgreNextPoseApplier applier;
            ASSERT_TRUE( applier.Bind( definition, instance ) );
            ASSERT_TRUE( 0 == applier.GetHeldBoneCount() );

            CPose pose;
            pose.Reserve( TestBoneCount );
            definition->GetBindPose( pose );
            MATH::TFloat32Transform3D tail1 = pose.GetTransform( 3 );
            tail1.rotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 40.0f ), Ogre::Vector3::UNIT_X ) );
            pose.SetTransform( 3, tail1 );
            MATH::TFloat32Transform3D hip = pose.GetTransform( 0 );
            hip.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.5f, 0.0f );
            pose.SetTransform( 0, hip );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( BoneHasLocal( applier, 3, tail1, 1.0e-4f ) );

            // Tail1 and Tail2 are held: Tail1 goes back to the binding pose at once and the next pose leaves them alone
            CSkeletonDefinition::TUInt32Vector held;
            held.push_back( 3 );
            held.push_back( 4 );
            held.push_back( 99 );
            ASSERT_TRUE( 2 == applier.SetHeldBones( held ) && 2 == applier.GetHeldBoneCount() );
            ASSERT_TRUE( BoneHasLocal( applier, 3, definition->GetBone( 3 ).bindLocal, 1.0e-4f ) );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( BoneHasLocal( applier, 3, definition->GetBone( 3 ).bindLocal, 1.0e-4f ) );
            ASSERT_TRUE( BoneHasLocal( applier, 0, hip, 1.0e-4f ) );

            // released, the bones follow the pose again
            ASSERT_TRUE( 0 == applier.SetHeldBones( CSkeletonDefinition::TUInt32Vector() ) );
            ASSERT_TRUE( 0 == applier.GetHeldBoneCount() );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( BoneHasLocal( applier, 3, tail1, 1.0e-4f ) );
            applier.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PoseApplier test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimatedItem( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimatedItem: binding switches the native animations off and a player drives the bones as the Ogre 1.x animation does" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "player", true ) );
            Ogre::Item* item = rig.GetItem();
            Ogre::SkeletonInstance* instance = item->getSkeletonInstance();

            COgreNextAnimatedItem animated;
            ASSERT_FALSE( animated.IsBound() );
            ASSERT_FALSE( animated.Update( 0.1f ) );

            // the native playback of the clip is on before binding
            ASSERT_TRUE( instance->hasAnimation( SwayName ) );
            instance->getAnimation( SwayName )->setEnabled( true );
            ASSERT_TRUE( animated.Bind( item, rig.GetDefinition() ) );
            ASSERT_TRUE( animated.IsBound() && item == animated.GetItem() );
            ASSERT_FALSE( instance->getAnimation( SwayName )->getEnabled() );
            ASSERT_TRUE( instance->getActiveAnimations().empty() );

            TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
            const TClipBindingPtr binding = BindSwayClip( rig, mode );
            ASSERT_FALSE( binding.IsNULL() );
            CAnimationPlayer player;
            ASSERT_TRUE( player.Bind( binding ) );
            player.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
            player.SetRotationBlendMode( mode );
            animated.SetPlayer( &player );
            ASSERT_TRUE( &player == animated.GetPlayer() );

            // at 1 s Hip is moved by ( 0, 0.2, 0.3 ), Spine is turned 40 degrees about +X and Head is scaled by 1.5
            ASSERT_TRUE( animated.Update( 1.0f ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 0, rig.ReferenceLocalAt( "Hip", 1.0f, 1.0f ), Tolerance ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 1, rig.ReferenceLocalAt( "Spine", 1.0f, 1.0f ), Tolerance ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 2, rig.ReferenceLocalAt( "Head", 1.0f, 1.0f ), Tolerance ) );
            ASSERT_TRUE( instance->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.2f, 0.3f ), Tolerance ) );
            ASSERT_TRUE( animated.Update( 0.5f ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 0, rig.ReferenceLocalAt( "Hip", 1.5f, 1.0f ), Tolerance ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 1, rig.ReferenceLocalAt( "Spine", 1.5f, 1.0f ), Tolerance ) );

            // a pose evaluated elsewhere is applied as it is
            CPose pose;
            pose.Reserve( TestBoneCount );
            rig.GetDefinition()->GetBindPose( pose );
            MATH::TFloat32Transform3D head = pose.GetTransform( 2 );
            head.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.8f, 0.0f );
            pose.SetTransform( 2, head );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 2, head, 1.0e-4f ) );
            ASSERT_TRUE( 0 == animated.GetPose().GetBoneCount() || animated.GetPose().GetBoneCount() == TestBoneCount );

            animated.Unbind();
            ASSERT_FALSE( animated.IsBound() );
            ASSERT_FALSE( instance->isManualBone( instance->getBone( "Hip" ) ) );
            ASSERT_FALSE( animated.Update( 0.1f ) );
            ASSERT_FALSE( animated.ApplyPose( pose ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedItem test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimatedItem: an item without a skeleton is refused and root motion of the player moves and turns the scene node" )
        try
        {
            CRigFixture bare;
            ASSERT_TRUE( bare.Create( environment.GetSceneManager(), "bare", false ) );
            ASSERT_FALSE( bare.GetItem()->hasSkeleton() );
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "rootmotion", true ) );
            COgreNextAnimatedItem animated;
            ASSERT_FALSE( animated.Bind( bare.GetItem(), rig.GetDefinition() ) );
            ASSERT_FALSE( animated.Bind( GUCEF_NULL, rig.GetDefinition() ) );
            ASSERT_FALSE( animated.Bind( rig.GetItem(), TSkeletonDefinitionPtr() ) );
            ASSERT_TRUE( animated.Bind( rig.GetItem(), rig.GetDefinition() ) );

            // root motion: 2 m along +X per second, extracted by the player and applied to the node of the item
            CAnimationClip* walk = GUCEF_NEW CAnimationClip();
            const TAnimationClipPtr walkPtr( ShareConst( walk ) );
            walk->GetInfo().name = "walk";
            walk->GetInfo().duration = 1.0f;
            walk->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
            CRotationTrack still;
            ASSERT_TRUE( still.SetConstant( MATH::TFloat32Quaternion() ) && walk->AddRotationTrack( "Tail1", still ) );
            Float32 xz[ 22 ];
            Float32 y[ 11 ];
            Float32 yaw[ 11 ];
            for ( UInt32 f=0; f<11; ++f )
            {
                xz[ 2 * f ] = 0.2f * (Float32) f;
                xz[ 2 * f + 1 ] = 0.0f;
                y[ f ] = 0.0f;
                yaw[ f ] = 0.0f;
            }
            ASSERT_TRUE( walk->GetRootMotion().Set( 10.0f, 11, xz, y, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
            CClipBinding* walkBinding = GUCEF_NEW CClipBinding();
            const TClipBindingPtr walkBindingPtr( ShareConst( walkBinding ) );
            ASSERT_TRUE( walkBinding->Bind( walkPtr, rig.GetDefinition() ) );
            CAnimationPlayer walker;
            ASSERT_TRUE( walker.Bind( walkBindingPtr ) );
            walker.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
            walker.SetRootMotionMode( ROOTMOTIONMODE_EXTRACT );
            animated.SetPlayer( &walker );

            ASSERT_FALSE( animated.GetApplyRootMotion() );
            ASSERT_TRUE( animated.Update( 0.5f ) );
            ASSERT_TRUE( rig.GetNode()->getPosition().positionEquals( Ogre::Vector3::ZERO, 1.0e-4f ) );
            animated.SetApplyRootMotion( true );
            ASSERT_TRUE( animated.GetApplyRootMotion() );
            ASSERT_TRUE( animated.Update( 0.25f ) );
            ASSERT_TRUE( rig.GetNode()->getPosition().positionEquals( Ogre::Vector3( 0.5f, 0.0f, 0.0f ), Tolerance ) );
            // in the frame of the node: turned a quarter about +Y, +X of the clip is -Z of the world
            rig.GetNode()->yaw( Ogre::Degree( 90 ) );
            ASSERT_TRUE( animated.Update( 0.25f ) );
            ASSERT_TRUE( rig.GetNode()->getPosition().positionEquals( Ogre::Vector3( 0.5f, 0.0f, -0.5f ), Tolerance ) );
            animated.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedItem test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimatedItem: the bones that the definition removes at the LOD of the item are held, the LOD offset shifts the LOD" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "lod", true ) );

            // the definition removes Tail1 and Tail2 at the LOD 1 of the source
            CSkeletonDefinition* lodDefinition = GUCEF_NEW CSkeletonDefinition( *rig.GetDefinition() );
            const TSkeletonDefinitionPtr lodDefinitionPtr( ShareConst( lodDefinition ) );
            CSkeletonDefinition::TUInt32Vector removed;
            removed.push_back( 3 );
            removed.push_back( 4 );
            ASSERT_TRUE( lodDefinition->SetLodRemovedBones( 1, removed ) );

            COgreNextAnimatedItem animated;
            ASSERT_TRUE( animated.Bind( rig.GetItem(), lodDefinitionPtr ) );
            CPose pose;
            pose.Reserve( TestBoneCount );
            lodDefinitionPtr->GetBindPose( pose );
            MATH::TFloat32Transform3D tail1 = pose.GetTransform( 3 );
            tail1.rotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 40.0f ), Ogre::Vector3::UNIT_X ) );
            pose.SetTransform( 3, tail1 );

            // the item shows the first level of its mesh: nothing is held
            ASSERT_TRUE( 0 == animated.GetLodOffset() );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            ASSERT_TRUE( 0 == animated.GetApplier().GetHeldBoneCount() );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 3, tail1, 1.0e-4f ) );

            // the mesh starts at the LOD 1 of the source: the two tail bones are held
            animated.SetLodOffset( 1 );
            ASSERT_TRUE( 1 == animated.GetLodOffset() );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            ASSERT_TRUE( 2 == animated.GetApplier().GetHeldBoneCount() );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 3, lodDefinitionPtr->GetBone( 3 ).bindLocal, 1.0e-4f ) );

            animated.SetLodOffset( 0 );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            ASSERT_TRUE( 0 == animated.GetApplier().GetHeldBoneCount() );
            ASSERT_TRUE( BoneHasLocal( animated.GetApplier(), 3, tail1, 1.0e-4f ) );
            animated.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedItem test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimatedItem: native animations play with their times, weights and looping" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "native", true ) );
            Ogre::Item* item = rig.GetItem();
            Ogre::SkeletonInstance* instance = item->getSkeletonInstance();

            COgreNextAnimatedItem animated;
            ASSERT_FALSE( animated.HasNativeAnimation( SwayName ) );
            ASSERT_FALSE( animated.SetNativeAnimation( SwayName, true, 0.0f, 1.0f, false ) );
            ASSERT_FALSE( animated.AddNativeAnimationsFromSkeleton( "NoSuchSkeleton", "General" ) );
            ASSERT_TRUE( animated.Bind( item, rig.GetDefinition() ) );
            ASSERT_TRUE( animated.HasNativeAnimation( SwayName ) );
            ASSERT_FALSE( animated.HasNativeAnimation( "NoSuchAnimation" ) );
            ASSERT_FALSE( animated.SetNativeAnimation( "NoSuchAnimation", true, 0.0f, 1.0f, false ) );
            ASSERT_FALSE( animated.AddNativeAnimationTime( "NoSuchAnimation", 0.1f ) );
            ASSERT_FALSE( animated.IsNativeAnimationEnabled( SwayName ) );
            ASSERT_FALSE( animated.AddNativeAnimationsFromSkeleton( "NoSuchSkeleton", "General" ) );

            // the bones are handed back, then a native animation sets the time and the weight
            animated.Unbind();
            ASSERT_FALSE( animated.IsBound() );
            ASSERT_TRUE( animated.Bind( item, rig.GetDefinition() ) );
            animated.GetApplier().Unbind();

            ASSERT_TRUE( animated.SetNativeAnimation( SwayName, true, 1.0f, 1.0f, false ) );
            ASSERT_TRUE( animated.IsNativeAnimationEnabled( SwayName ) );
            ASSERT_TRUE( fabsf( animated.GetNativeAnimationTime( SwayName ) - 1.0f ) < Tolerance );
            ASSERT_TRUE( fabsf( animated.GetNativeAnimationWeight( SwayName ) - 1.0f ) < Tolerance );
            instance->update();
            ASSERT_TRUE( instance->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.2f, 0.3f ), Tolerance ) );
            const MATH::TFloat32Transform3D fullHip = rig.ReferenceLocalAt( "Hip", 1.0f, 1.0f );
            ASSERT_TRUE( NearVector( ToMathVector( instance->getBone( "Hip" )->getPosition() ),
                                     MATH::TFloat32Vector3D( (Float32) fullHip.position.x, (Float32) fullHip.position.y, (Float32) fullHip.position.z ), Tolerance ) );

            // half the weight gives half the move
            ASSERT_TRUE( animated.SetNativeAnimation( SwayName, true, 1.0f, 0.5f, false ) );
            ASSERT_TRUE( fabsf( animated.GetNativeAnimationWeight( SwayName ) - 0.5f ) < Tolerance );
            instance->update();
            const MATH::TFloat32Transform3D halfHip = rig.ReferenceLocalAt( "Hip", 1.0f, 0.5f );
            ASSERT_TRUE( NearVector( ToMathVector( instance->getBone( "Hip" )->getPosition() ),
                                     MATH::TFloat32Vector3D( (Float32) halfHip.position.x, (Float32) halfHip.position.y, (Float32) halfHip.position.z ), Tolerance ) );
            ASSERT_TRUE( instance->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.1f, 0.15f ), Tolerance ) );

            // time is added; a looping animation wraps and a non-looping one stops at its end
            ASSERT_TRUE( animated.SetNativeAnimation( SwayName, true, 1.5f, 1.0f, true ) );
            ASSERT_TRUE( animated.AddNativeAnimationTime( SwayName, 1.0f ) );
            ASSERT_TRUE( fabsf( animated.GetNativeAnimationTime( SwayName ) - 0.5f ) < Tolerance );
            ASSERT_TRUE( animated.SetNativeAnimation( SwayName, true, 1.5f, 1.0f, false ) );
            ASSERT_TRUE( animated.AddNativeAnimationTime( SwayName, 1.0f ) );
            ASSERT_TRUE( fabsf( animated.GetNativeAnimationTime( SwayName ) - 2.0f ) < Tolerance );

            animated.DisableNativeAnimations();
            ASSERT_FALSE( animated.IsNativeAnimationEnabled( SwayName ) );
            ASSERT_TRUE( instance->getActiveAnimations().empty() );
            animated.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedItem test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSocketAttacher( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: the socket transforms of an item follow its pose and its scene node" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "sockets", true ) );
            COgreNextAnimatedItem animated;
            ASSERT_TRUE( animated.Bind( rig.GetItem(), rig.GetDefinition() ) );

            CSocketSet sockets;
            sockets.id = "rig";
            CSocketSet::SSocket hand;
            hand.name = "hand_r";
            hand.bone = "Head";
            hand.offset.position.y = 0.1f;
            sockets.SetSocket( hand );
            CSocketSet::SSocket tail;
            tail.name = "tail_tip";
            tail.bone = "Tail2";
            sockets.SetSocket( tail );
            CSocketSet::SSocket missing;
            missing.name = "wing";
            missing.bone = "NoSuchBone";
            sockets.SetSocket( missing );

            COgreNextSocketAttacher attacher;
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( COgreNextSocketAttacher::InvalidSocket == attacher.FindSocket( "hand_r" ) );
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_FALSE( attacher.GetSocketWorldTransform( 0, position, orientation ) );

            ASSERT_TRUE( attacher.Bind( animated, sockets, GUCEF_NULL ) );
            ASSERT_TRUE( attacher.IsBound() );
            ASSERT_TRUE( 2 == attacher.GetSocketCount() );
            ASSERT_TRUE( 2 == attacher.GetResolvedSockets().size() );
            ASSERT_TRUE( COgreNextSocketAttacher::InvalidSocket == attacher.FindSocket( "wing" ) );
            const UInt32 handIndex = attacher.FindSocket( "hand_r" );
            const UInt32 tailIndex = attacher.FindSocket( "tail_tip" );
            ASSERT_TRUE( handIndex < 2 && tailIndex < 2 );
            ASSERT_TRUE( attacher.GetBoundingRadius() > 0.0f );
            ASSERT_FALSE( attacher.GetSocketWorldTransform( 2, position, orientation ) );

            // before any pose: the bind pose, Head at ( 0, 2, 0 ) and Tail2 at ( 0, 1, -0.7 ) in the model; the node is at the origin
            ASSERT_TRUE( attacher.GetSocketWorldTransform( handIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 0.0f, 2.1f, 0.0f ), Tolerance ) );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( tailIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 0.0f, 1.0f, -0.7f ), Tolerance ) );

            // the node moves and turns a quarter about +Y: ( x, y, z ) of the model is ( z, y, -x ) of the world
            rig.GetNode()->setPosition( Ogre::Vector3( 10.0f, 0.0f, 0.0f ) );
            rig.GetNode()->yaw( Ogre::Degree( 90 ) );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( tailIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 9.3f, 1.0f, 0.0f ), Tolerance ) );
            ASSERT_TRUE( orientation.equals( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Y ), Ogre::Radian( 1.0e-3f ) ) );

            // a pose that lifts Hip by half a unit and turns Spine a quarter about +Z moves the sockets of the bones under them
            CPose pose;
            pose.Reserve( TestBoneCount );
            rig.GetDefinition()->GetBindPose( pose );
            MATH::TFloat32Transform3D hip = pose.GetTransform( 0 );
            hip.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.5f, 0.0f );
            pose.SetTransform( 0, hip );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            attacher.UpdatePose( pose );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( tailIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 9.3f, 1.5f, 0.0f ), Tolerance ) );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( handIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 10.0f, 2.6f, 0.0f ), Tolerance ) );

            MATH::TFloat32Transform3D spine = pose.GetTransform( 1 );
            spine.rotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Z ) );
            pose.SetTransform( 1, spine );
            attacher.UpdatePose( pose );
            // Head is 0.5 above Spine at ( 0, 2, 0 ); turned about +Z, that is 0.5 along -X of the model, and the offset of the socket of 0.1 follows the turn
            ASSERT_TRUE( attacher.GetSocketWorldTransform( handIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 10.0f, 2.0f, 0.6f ), Tolerance ) );

            // a pose of another bone count is left out
            CPose other( 2 );
            attacher.UpdatePose( other );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( tailIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 9.3f, 1.5f, 0.0f ), Tolerance ) );

            attacher.Unbind();
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( 0 == attacher.GetSocketCount() );
            ASSERT_FALSE( attacher.GetSocketWorldTransform( tailIndex, position, orientation ) );
            animated.Unbind();

            // an unbound animated item cannot be bound
            ASSERT_FALSE( attacher.Bind( animated, sockets, GUCEF_NULL ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SocketAttacher test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: an item without a skeleton has the sockets on the model origin only" )
        try
        {
            CRigFixture bare;
            ASSERT_TRUE( bare.Create( environment.GetSceneManager(), "tower", false ) );
            CSocketSet sockets;
            CSocketSet::CreateHumanoidDefaults( sockets );
            CSocketSet::SSocket top;
            top.name = "top";
            top.offset.position.y = 3.0f;
            top.scaleByBounds = false;
            sockets.SetSocket( top );

            COgreNextSocketAttacher attacher;
            ASSERT_TRUE( attacher.BindStatic( *bare.GetItem(), sockets ) );
            ASSERT_TRUE( COgreNextSocketAttacher::InvalidSocket == attacher.FindSocket( CSocketSet::Head ) );
            const UInt32 feet = attacher.FindSocket( CSocketSet::Feet );
            const UInt32 topIndex = attacher.FindSocket( "top" );
            ASSERT_TRUE( COgreNextSocketAttacher::InvalidSocket != feet && COgreNextSocketAttacher::InvalidSocket != topIndex );
            bare.GetNode()->setPosition( Ogre::Vector3( 4.0f, 0.0f, 1.0f ) );
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_TRUE( attacher.GetSocketWorldTransform( feet, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 4.0f, 0.0f, 1.0f ), Tolerance ) );
            ASSERT_TRUE( attacher.GetSocketWorldTransform( topIndex, position, orientation ) );
            ASSERT_TRUE( position.positionEquals( Ogre::Vector3( 4.0f, 3.0f, 1.0f ), Tolerance ) );
            attacher.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SocketAttacher test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDebugSkeletonData( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugSkeletonData: the joints and segments of the Ogre-Next bones match those of the definition and its pose" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "debug", true ) );
            const TSkeletonDefinitionPtr& definition = rig.GetDefinition();
            COgreNextPoseApplier applier;
            COgreNextDebugSkeletonData fromApplier;
            ASSERT_FALSE( fromApplier.Update( applier ) );
            ASSERT_TRUE( applier.Bind( definition, rig.GetItem()->getSkeletonInstance() ) );

            CPose pose;
            pose.Reserve( TestBoneCount );
            definition->GetBindPose( pose );
            MATH::TFloat32Transform3D hip = pose.GetTransform( 0 );
            hip.position = MATH::TFloat32Transform3D::TPositionVector( 1.0f, 1.0f, 0.0f );
            pose.SetTransform( 0, hip );
            MATH::TFloat32Transform3D spine = pose.GetTransform( 1 );
            spine.rotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Z ) );
            pose.SetTransform( 1, spine );
            ASSERT_TRUE( applier.Apply( pose ) );

            COgreNextDebugSkeletonData fromPose;
            ASSERT_TRUE( fromPose.Update( *definition, pose ) );
            ASSERT_TRUE( fromApplier.Update( applier ) );
            ASSERT_TRUE( TestBoneCount == fromPose.GetJointCount() && TestBoneCount == fromApplier.GetJointCount() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
            {
                ASSERT_TRUE( fromPose.IsJointValid( b ) && fromApplier.IsJointValid( b ) );
                ASSERT_TRUE( NearVector( fromPose.GetJointPositions()[ b ], fromApplier.GetJointPositions()[ b ], 1.0e-4f ) );
            }
            // Hip at ( 1, 1, 0 ), Spine 0.5 above it, Head 0.5 from Spine along the turned up axis: -X of the model
            const Int32 headBone = definition->FindBone( "Head" );
            ASSERT_TRUE( headBone >= 0 );
            ASSERT_TRUE( NearVector( fromApplier.GetJointPositions()[ headBone ], MATH::TFloat32Vector3D( 0.5f, 1.5f, 0.0f ), 1.0e-4f ) );

            // one segment for every bone with a parent, from the parent joint to the joint of the bone
            ASSERT_TRUE( TestBoneCount - 1 == fromApplier.GetSegments().size() );
            ASSERT_TRUE( fromPose.GetSegments().size() == fromApplier.GetSegments().size() );
            const COgreNextDebugSkeletonData::TSegmentVector& segments = fromApplier.GetSegments();
            for ( size_t s=0; s<segments.size(); ++s )
            {
                ASSERT_TRUE( definition->GetBone( segments[ s ].GetChildJoint() ).parent == (Int32) segments[ s ].GetParentJoint() );
                ASSERT_TRUE( segments[ s ].GetParentJoint() == fromPose.GetSegments()[ s ].GetParentJoint() );
            }
            applier.Unbind();

            // a pose of another bone count is refused
            CPose other( 2 );
            ASSERT_FALSE( fromPose.Update( *definition, other ) );

            // joints of bones that drive nothing are invalid and have no segments
            CSkeletonDefinition* reparented = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr reparentedPtr( ShareConst( reparented ) );
            ASSERT_TRUE( BuildReparentedDefinition( *reparented ) );
            ASSERT_TRUE( applier.Bind( reparentedPtr, rig.GetItem()->getSkeletonInstance() ) );
            ASSERT_TRUE( fromApplier.Update( applier ) );
            ASSERT_FALSE( fromApplier.IsJointValid( 3 ) );
            ASSERT_FALSE( fromApplier.IsJointValid( 4 ) );
            ASSERT_FALSE( fromApplier.IsJointValid( TestBoneCount ) );
            ASSERT_TRUE( 2 == fromApplier.GetSegments().size() );
            applier.Unbind();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DebugSkeletonData test: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextAnimPoseTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.Pose" );

    CSceneEnvironment environment;
    bool environmentMade = false;
    GUCEF_TESTFW_TESTCASE( "Setup: a Root with the NULL render system, the Unlit Hlms and a scene manager that makes items" )
        try
        {
            environmentMade = environment.Create();
            ASSERT_TRUE( environmentMade );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pose setup: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( environmentMade )
    {
        TestPoseApplier( environment );
        TestAnimatedItem( environment );
        TestSocketAttacher( environment );
        TestDebugSkeletonData( environment );
    }
    environment.Destroy();
}

/*-------------------------------------------------------------------------*/
