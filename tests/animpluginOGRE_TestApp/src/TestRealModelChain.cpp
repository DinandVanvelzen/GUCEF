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

#include <stdlib.h>
#include <math.h>

#include "Ogre.h"
#include "OgreRenderTexture.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRTShaderSystem.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestOgreAnimSupport.h"
#include "TestRealModelChain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const RealModelArchive = "animpluginOGRE_TestApp/realmodel";
const char* const RealModelMount = "realmodel";
const char* const RealModelGroup = "animpluginOGRE_TestApp_RealModel";
const UInt32 PictureSize = 512;

CORE::CString
GetEnv( const char* name )
{
    const char* value = ::getenv( name );
    return GUCEF_NULL != value ? CORE::CString( value ) : CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** A side view of the entity into a texture: from +X towards its centre, its whole height in view */
class CSideView
{
    public:

    Ogre::SceneManager* sceneManager;
    GUCEF::vector< UInt8 > pixels;

    CSideView( void )
        : sceneManager( GUCEF_NULL ), pixels( (size_t) PictureSize * PictureSize * 4 ), m_camera( GUCEF_NULL ), m_texture(), m_target( GUCEF_NULL )
    {
        sceneManager = Ogre::Root::getSingleton().createSceneManager();
        sceneManager->setAmbientLight( Ogre::ColourValue( 0.45f, 0.45f, 0.45f ) );
        Ogre::Light* light = sceneManager->createLight( "sun", Ogre::Light::LT_DIRECTIONAL );
        Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        lightNode->attachObject( light );
        lightNode->setDirection( Ogre::Vector3( -1.0f, -1.0f, -0.5f ).normalisedCopy(), Ogre::Node::TS_WORLD );

        m_camera = sceneManager->createCamera( "camera" );
        m_camera->setNearClipDistance( 0.01f );
        m_camera->setFarClipDistance( 100.0f );
        m_camera->setFOVy( Ogre::Degree( 40 ) );
        m_camera->setAspectRatio( 1.0f );
        m_cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        m_cameraNode->attachObject( m_camera );

        m_texture = Ogre::TextureManager::getSingleton().createManual( "animpluginOGRE_TestApp_RealModel", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                       PictureSize, PictureSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( m_camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0.12f, 0.12f, 0.16f, 1.0f ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CSideView()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    /** From 'direction' (default +X) towards the centre of the box, its whole extent in view */
    void Frame( const Ogre::AxisAlignedBox& box, const Ogre::Vector3& direction = Ogre::Vector3::UNIT_X )
    {
        const Ogre::Vector3 centre = box.getCenter();
        const Ogre::Real extent = box.getSize().length();
        m_cameraNode->setPosition( centre + direction.normalisedCopy() * ( 1.25f * extent ) );
        // looking straight down needs another up direction
        if ( fabsf( direction.normalisedCopy().y ) > 0.99f )
            m_cameraNode->setFixedYawAxis( true, Ogre::Vector3::UNIT_Z );
        else
            m_cameraNode->setFixedYawAxis( true, Ogre::Vector3::UNIT_Y );
        m_cameraNode->lookAt( centre, Ogre::Node::TS_WORLD );
    }

    void Draw( void )
    {
        // as Root::renderOneFrame() does: the tracker of the shader generator learns of new scene managers then
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, PictureSize, PictureSize ), Ogre::PixelBox( PictureSize, PictureSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
        Ogre::Root::getSingleton()._fireFrameEnded();
    }

    private:

    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

/*-------------------------------------------------------------------------*/

UInt32
CountChangedPixels( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b )
{
    UInt32 changed = 0;
    for ( size_t i=0; i+3<a.size() && i+3<b.size(); i+=4 )
    {
        const Int32 difference = abs( (Int32) a[ i ] - (Int32) b[ i ] ) + abs( (Int32) a[ i+1 ] - (Int32) b[ i+1 ] ) + abs( (Int32) a[ i+2 ] - (Int32) b[ i+2 ] );
        if ( difference > 24 )
            ++changed;
    }
    return changed;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRealModelChainTests( void )
{GUCEF_TRACE;

    const CORE::CString folder = GetEnv( "ANIMPLUGINOGRE_REALMODEL_DIR" );
    const CORE::CString meshName = GetEnv( "ANIMPLUGINOGRE_REALMODEL_MESH" );
    const CORE::CString boneList = GetEnv( "ANIMPLUGINOGRE_REALMODEL_BONES" );
    if ( folder.IsNULLOrEmpty() || meshName.IsNULLOrEmpty() || boneList.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChain test: skipped, ANIMPLUGINOGRE_REALMODEL_DIR, _MESH and _BONES are not set" );
        return;
    }
    const CORE::CString degreesText = GetEnv( "ANIMPLUGINOGRE_REALMODEL_DEGREES" );
    const Float32 degrees = degreesText.IsNULLOrEmpty() ? 30.0f : CORE::StringToFloat( degreesText );

    GUCEF_TESTFW_TESTCASE( "RealModelChain: a chain of bones of a real cooked model turns with a gucefANIMATION clip through the glue, seen in a picture before and after" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( RealModelArchive, folder, VFS::CVFS::FileSystemArchiveTypeName, RealModelMount, false, false, folder ) );
        ASSERT_TRUE( UseOgreGroup( RealModelGroup, RealModelMount, true ) );
        {
            CSideView view;
            Ogre::Entity* entity = view.sceneManager->createEntity( "model", meshName.STL_String(), RealModelGroup );
            Ogre::SceneNode* node = view.sceneManager->getRootSceneNode()->createChildSceneNode();
            node->attachObject( entity );
            ASSERT_TRUE( entity->hasSkeleton() );

            CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr definition( ShareConst( imported ) );
            ASSERT_TRUE( COgreSkeletonImporter::Import( *entity->getMesh()->getSkeleton(), *imported ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChain test: the skeleton \"" << imported->GetId() << "\" has " << imported->GetBoneCount() << " bones" );

            // the clip: every bone of the chain from its bind rotation to that turned about its own +X
            CAnimationClip* clip = GUCEF_NEW CAnimationClip();
            const TAnimationClipPtr clipPtr( ShareConst( clip ) );
            clip->GetInfo().name = "chain-curl";
            clip->GetInfo().duration = 1.0f;
            clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
            const CORE::CString::StringVector bones = boneList.ParseElements( ',', false );
            const Float32 times[ 2 ] = { 0.0f, 1.0f };
            const Float32 half = 0.5f * degrees * 3.14159265f / 180.0f;
            const MATH::TFloat32Quaternion turn = MATH::TFloat32Quaternion::FromXYZW( sinf( half ), 0.0f, 0.0f, cosf( half ) );
            UInt32 chainBones = 0;
            for ( CORE::CString::StringVector::const_iterator i = bones.begin(); i != bones.end(); ++i )
            {
                const Int32 bone = imported->FindBone( (*i).Trim( true ).Trim( false ) );
                if ( bone < 0 )
                    continue;
                const MATH::TFloat32Quaternion bind = imported->GetBone( (UInt32) bone ).bindLocal.rotation;
                const MATH::TFloat32Quaternion values[ 2 ] = { bind, bind * turn };
                CRotationTrack track;
                if ( track.SetKeyedLinear( times, values, 2 ) && clip->AddRotationTrack( imported->GetBone( (UInt32) bone ).name, track ) )
                    ++chainBones;
            }
            ASSERT_TRUE( chainBones > 0 && chainBones == (UInt32) bones.size() );

            CClipBinding* binding = GUCEF_NEW CClipBinding();
            const TClipBindingPtr bindingPtr( ShareConst( binding ) );
            ASSERT_TRUE( binding->Bind( clipPtr, definition ) );
            CAnimationPlayer player;
            ASSERT_TRUE( player.Bind( bindingPtr ) );
            player.SetLoopMode( ANIMATIONLOOPMODE_CLAMPFOREVER );
            player.SetRotationBlendMode( ROTATIONBLENDMODE_SLERP );

            COgreAnimatedEntity animated;
            ASSERT_TRUE( animated.Bind( entity, definition ) );
            animated.SetPlayer( &player );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChain test: " << animated.GetApplier().GetBoundBoneCount() << " bones bound, " << chainBones << " in the chain" );

            // the last bone of the chain: where Ogre has it before and after
            const Int32 tip = imported->FindBone( bones.back().Trim( true ).Trim( false ) );
            Ogre::Bone* tipBone = tip >= 0 ? animated.GetApplier().GetOgreBone( (UInt32) tip ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != tipBone );

            ASSERT_TRUE( animated.Update( 0.0f ) );
            entity->_updateAnimation();
            view.Frame( entity->getWorldBoundingBox( true ) );
            const Ogre::Vector3 tipBefore = GUCEF_NULL != tipBone ? tipBone->_getDerivedPosition() : Ogre::Vector3::ZERO;
            view.Draw();
            GUCEF::vector< UInt8 > before = view.pixels;
            CORE::CString beforePath;
            ASSERT_TRUE( SaveRgbaPng( "animpluginOGRE_TestApp_RealModel_before.png", PictureSize, PictureSize, &before[ 0 ], beforePath ) );

            ASSERT_TRUE( animated.Update( 1.0f ) );
            const Ogre::Vector3 tipAfter = GUCEF_NULL != tipBone ? tipBone->_getDerivedPosition() : Ogre::Vector3::ZERO;
            view.Draw();
            CORE::CString afterPath;
            ASSERT_TRUE( SaveRgbaPng( "animpluginOGRE_TestApp_RealModel_after.png", PictureSize, PictureSize, &view.pixels[ 0 ], afterPath ) );

            const UInt32 changed = CountChangedPixels( before, view.pixels );
            const Ogre::Real moved = tipBefore.distance( tipAfter );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChain test: the chain tip moved " << moved << " model units, " << changed << " of "
                << PictureSize * PictureSize << " pixels changed; pictures " << beforePath << " and " << afterPath );
            ASSERT_TRUE( moved > 0.01f );
            ASSERT_TRUE( changed > PictureSize * PictureSize / 400 );

            animated.Unbind();
            view.sceneManager->destroyEntity( entity );
        }
        DropOgreGroup( RealModelGroup );
        vfs.UnmountArchiveByName( RealModelArchive );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChain test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // the same chain driven by a procedural graph: a slither wave with a spring follow-through, no authored keys
    const CORE::CString framesText = GetEnv( "ANIMPLUGINOGRE_REALMODEL_FRAMES" );
    const UInt32 frameCount = framesText.IsNULLOrEmpty() ? 6 : CORE::StringToUInt32( framesText );
    const CORE::CString amplitudeText = GetEnv( "ANIMPLUGINOGRE_REALMODEL_AMPLITUDE" );
    const Float32 amplitude = amplitudeText.IsNULLOrEmpty() ? 140.0f : CORE::StringToFloat( amplitudeText );

    GUCEF_TESTFW_TESTCASE( "RealModelChainWave: a chain of bones of a real cooked model slithers through a procedural animation graph, seen in pictures over one wave" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( RealModelArchive, folder, VFS::CVFS::FileSystemArchiveTypeName, RealModelMount, false, false, folder ) );
        ASSERT_TRUE( UseOgreGroup( RealModelGroup, RealModelMount, true ) );
        {
            CSideView view;
            Ogre::Entity* entity = view.sceneManager->createEntity( "model", meshName.STL_String(), RealModelGroup );
            Ogre::SceneNode* node = view.sceneManager->getRootSceneNode()->createChildSceneNode();
            node->attachObject( entity );
            ASSERT_TRUE( entity->hasSkeleton() );

            CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr definition( ShareConst( imported ) );
            ASSERT_TRUE( COgreSkeletonImporter::Import( *entity->getMesh()->getSkeleton(), *imported ) );

            // the graph: a slither over the chain, its speed a parameter, a spring chain after it
            const CORE::CString::StringVector bones = boneList.ParseElements( ',', false );
            CORE::CString::StringVector chain;
            for ( CORE::CString::StringVector::const_iterator i = bones.begin(); i != bones.end(); ++i )
                chain.push_back( (*i).Trim( true ).Trim( false ) );
            CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
            const TAnimationGraphDefinitionPtr graphPtr( ShareConst( graph ) );
            CAnimationParameterBlock::SParameterInfo speed;
            speed.name = "speed";
            speed.type = ANIMATIONPARAMETERTYPE_FLOAT;
            speed.defaultValue[ 0 ] = 1.0f;
            ASSERT_TRUE( CAnimationParameterBlock::InvalidIndex != graph->GetParameters().AddParameter( speed ) );

            CORE::CDataNode waveNode;
            waveNode.SetAttribute( "generator", "serpentSlither" );
            waveNode.SetAttribute( "speedParam", "speed" );
            CORE::CDataNode* waveSettings = waveNode.FindOrAddChild( "settings", GUCEF_DATATYPE_OBJECT );
            waveSettings->SetValuesOfChildByName( "bones", chain );
            waveSettings->SetAttribute( "frequency", 0.9f );
            waveSettings->SetAttribute( "wavelength", 0.8f );
            waveSettings->SetAttribute( "amplitude", amplitude );
            waveSettings->SetAttribute( "verticalLift", 0.1f );
            graph->AddNode( CAnimationGraphNodeDefinition( "wave", "procedural", waveNode ) );

            CORE::CDataNode followNode;
            followNode.SetAttribute( "type", "springChain" );
            followNode.SetAttribute( "input", "wave" );
            CORE::CDataNode* followSettings = followNode.FindOrAddChild( "settings", GUCEF_DATATYPE_OBJECT );
            followSettings->SetValuesOfChildByName( "bones", chain );
            CORE::CString::StringVector stiffness;
            stiffness.push_back( "220" );
            stiffness.push_back( "90" );
            followSettings->SetValuesOfChildByName( "stiffness", stiffness );
            followSettings->SetAttribute( "dampingRatio", 0.6f );
            followSettings->SetAttribute( "maxAngle", 35.0f );
            graph->AddNode( CAnimationGraphNodeDefinition( "follow", "modifier", followNode ) );
            graph->SetRootId( "follow" );
            CORE::CString problem;
            const bool finalized = graph->Finalize( &problem );
            if ( !finalized )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChainWave test: " << problem );
            ASSERT_TRUE( finalized );

            CAnimationGraphInstance instance;
            const bool instantiated = instance.Instantiate( graphPtr, definition, TRigMappingPtr(), GUCEF_NULL, &problem );
            if ( !instantiated )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChainWave test: " << problem );
            ASSERT_TRUE( instantiated );
            instance.SetRootMotionMode( ROOTMOTIONMODE_IN_PLACE );

            COgreAnimatedEntity animated;
            ASSERT_TRUE( animated.Bind( entity, definition ) );
            CPose pose( imported->GetBoneCount() );
            imported->GetBindPose( pose );
            ASSERT_TRUE( animated.ApplyPose( pose ) );
            entity->_updateAnimation();
            const Ogre::AxisAlignedBox box = entity->getWorldBoundingBox( true );
            const Int32 tip = imported->FindBone( chain.back() );
            Ogre::Bone* tipBone = tip >= 0 ? animated.GetApplier().GetOgreBone( (UInt32) tip ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != tipBone );

            // warm up, then one wave in frames, seen from above and from the side and behind
            for ( UInt32 i=0; i<120; ++i )
                instance.Update( 1.0f / 60.0f );
            const Float32 period = 1.0f / 0.9f;
            const Ogre::Vector3 views[ 2 ] = { Ogre::Vector3( 0.05f, 1.0f, 0.0f ), Ogre::Vector3( 0.8f, 0.6f, -1.0f ) };
            const char* const viewNames[ 2 ] = { "top", "rear" };
            Ogre::Vector3 tipLow( 1.0e9f, 1.0e9f, 1.0e9f ), tipHigh( -1.0e9f, -1.0e9f, -1.0e9f );
            GUCEF::vector< UInt8 > first;
            UInt32 changed = 0;
            for ( UInt32 f=0; f<frameCount; ++f )
            {
                const UInt32 updates = f > 0 ? (UInt32) ( period * 60.0f / (Float32) ( frameCount > 0 ? frameCount : 1 ) + 0.5f ) : 0;
                for ( UInt32 u=0; u<updates; ++u )
                    instance.Update( 1.0f / 60.0f );
                ASSERT_TRUE( instance.Evaluate( pose ) );
                ASSERT_TRUE( animated.ApplyPose( pose ) );
                entity->_updateAnimation();
                const Ogre::Vector3 tipAt = tipBone->_getDerivedPosition();
                tipLow.makeFloor( tipAt );
                tipHigh.makeCeil( tipAt );
                for ( UInt32 v=0; v<2; ++v )
                {
                    view.Frame( box, views[ v ] );
                    view.Draw();
                    CORE::CString path;
                    const CORE::CString name = CORE::CString( "animpluginOGRE_TestApp_RealModel_wave_" ) + viewNames[ v ] + "_" + CORE::ToString( f ) + ".png";
                    ASSERT_TRUE( SaveRgbaPng( name, PictureSize, PictureSize, &view.pixels[ 0 ], path ) );
                    if ( 0 == v && 0 == f )
                        first = view.pixels;
                    else
                    if ( 0 == v )
                    {
                        const UInt32 c = CountChangedPixels( first, view.pixels );
                        changed = c > changed ? c : changed;
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChainWave test: picture " << path );
                }
            }
            const Ogre::Vector3 sweep = tipHigh - tipLow;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChainWave test: the chain tip swept " << sweep.x << ", " << sweep.y << ", " << sweep.z
                << " model units over " << frameCount << " frames; up to " << changed << " pixels changed from the first frame" );
            ASSERT_TRUE( frameCount < 2 || sweep.length() > 0.01f );
            ASSERT_TRUE( frameCount < 2 || changed > PictureSize * PictureSize / 400 );

            animated.Unbind();
            view.sceneManager->destroyEntity( entity );
        }
        DropOgreGroup( RealModelGroup );
        vfs.UnmountArchiveByName( RealModelArchive );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RealModelChainWave test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
