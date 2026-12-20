/*
 *  pluginglueOGRE_TestApp: Tests of the HDR colour of particles (GucefHdrColour) and the instance record of mesh particles (GucefParticleInstance)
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

#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreGpuProgramManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreLodStrategy.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"
#include "OgreScriptCompiler.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh.h"
#include "OgreTextureManager.h"
#include "OgreViewport.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H
#include "pluginglueOGRE_CSceneWarmUp.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H ? */

#include "TestRenderScene.h"
#include "TestSceneWarmUp.h"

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

/** The bytes of the programs that are linked, which happens when an object is drawn for the first time. The cache of the manager has to be on */
UInt32
GetLinkedSize( void )
{GUCEF_TRACE;

    const size_t capacity = 64 * 1024 * 1024;
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( capacity ) );
    Ogre::GpuProgramManager::getSingleton().saveMicrocodeCache( stream );
    return (UInt32) stream->tell();
}

/*-------------------------------------------------------------------------*/

/** A material with 'count' textures, alpha tested or not, and so with programs that no other combination has. The shader generator makes them
 *  when an object with the material is drawn, as for every material without a section of the generator in its script */
CORE::CString
MakeMaterial( const char* prefix, UInt32 count, bool isAlphaTested )
{GUCEF_TRACE;

    const CORE::CString name = "pluginglueOGRE_TestApp/" + CORE::CString( prefix ) + CORE::UInt32ToString( count );
    CORE::CString script = "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting off\n   diffuse 1 1 1 1\n   cull_hardware none\n";
    if ( isAlphaTested )
        script += "   alpha_rejection greater 128\n";
    for ( UInt32 t=0; t<count; ++t )
        script += "   texture_unit\n   {\n    texture pluginglueOGRE_TestApp/WarmUpWhite 2d 0 PF_BYTE_RGBA\n   }\n";
    script += "  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
    return name;
}

/*-------------------------------------------------------------------------*/

/** A square in view, one behind the camera, a hidden one, one beyond its rendering distance and a mesh with a level of another mesh, each with a material of its own */
class CWarmUpScene
{
    public:

    CWarmUpScene( const char* prefix, bool isAlphaTested )
        : scene( ( "pluginglueOGRE_TestApp/" + CORE::CString( prefix ) + "Target" ).C_String() )
        , hidden( GUCEF_NULL )
        , distant( GUCEF_NULL )
        , entity( GUCEF_NULL )
        , mesh()
    {GUCEF_TRACE;

        static const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
        const Ogre::Vector3 x = Ogre::Vector3::UNIT_X, y = Ogre::Vector3::UNIT_Y;
        scene.AddOrientedSquare( MakeMaterial( prefix, 1, isAlphaTested ), RenderTestGroup, 0.5f, Ogre::Vector3( -0.5f, 0.0f, 0.0f ), x, y, white );
        scene.AddOrientedSquare( MakeMaterial( prefix, 2, isAlphaTested ), RenderTestGroup, 2.0f, scene.cameraNode->_getDerivedPosition() + Ogre::Vector3( 0.0f, 0.0f, 3.0f ), x, y, white );
        hidden = scene.AddOrientedSquare( MakeMaterial( prefix, 3, isAlphaTested ), RenderTestGroup, 0.5f, Ogre::Vector3( 0.5f, 0.0f, 0.0f ), x, y, white )->getAttachedObject( 0 );
        hidden->setVisible( false );
        distant = scene.AddOrientedSquare( MakeMaterial( prefix, 4, isAlphaTested ), RenderTestGroup, 0.5f, Ogre::Vector3( 0.0f, 0.5f, 0.0f ), x, y, white )->getAttachedObject( 0 );
        distant->setRenderingDistance( 0.01f );

        const CORE::CString names[ 2 ] = { "pluginglueOGRE_TestApp/" + CORE::CString( prefix ) + "Near", "pluginglueOGRE_TestApp/" + CORE::CString( prefix ) + "Far" };
        for ( UInt32 m=0; m<2; ++m )
        {
            const Ogre::MeshPtr plane = Ogre::MeshManager::getSingleton().createPlane( names[ m ].STL_String(), RenderTestGroup, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ), 0.5f, 0.5f );
            plane->getSubMesh( 0 )->setMaterialName( MakeMaterial( prefix, 5 + m, isAlphaTested ).STL_String(), RenderTestGroup );
            if ( 0 == m )
                mesh = plane;
        }
        Ogre::MeshLodUsage usage;
        usage.userValue = 1000.0f;
        usage.value = mesh->getLodStrategy()->transformUserValue( usage.userValue );
        usage.manualName = names[ 1 ].STL_String();
        usage.edgeData = GUCEF_NULL;
        mesh->_setLodInfo( 2 );
        mesh->_setLodUsage( 1, usage );
        entity = scene.sceneManager->createEntity( mesh );
        scene.sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0.0f, -0.5f, 0.0f ) )->attachObject( entity );
    }

    ~CWarmUpScene()
    {GUCEF_TRACE;

    }

    /** How many of the materials are loaded, with their textures */
    static UInt32 CountLoadedMaterials( const char* prefix )
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( UInt32 m=1; m<=6; ++m )
            if ( Ogre::MaterialManager::getSingleton().getByName( ( "pluginglueOGRE_TestApp/" + CORE::CString( prefix ) + CORE::UInt32ToString( m ) ).STL_String(), RenderTestGroup )->isLoaded() )
                ++count;
        return count;
    }

    /** The bytes of the programs that are linked when the objects come into view */
    UInt32 GetNewSize( void )
    {GUCEF_TRACE;

        scene.Draw( GUCEF_NULL );
        const UInt32 before = GetLinkedSize();
        hidden->setVisible( true );
        distant->setRenderingDistance( 0.0f );
        scene.Draw( GUCEF_NULL );
        const Ogre::Quaternion orientation = scene.cameraNode->getOrientation();
        scene.cameraNode->setOrientation( Ogre::Quaternion( Ogre::Degree( 180.0f ), Ogre::Vector3::UNIT_Y ) * orientation );
        scene.Draw( GUCEF_NULL );
        scene.cameraNode->setOrientation( orientation );
        // the far level
        entity->setMeshLodBias( 1.0f, 1, 1 );
        scene.Draw( GUCEF_NULL );
        return GetLinkedSize() - before;
    }

    CLookTestScene scene;
    Ogre::MovableObject* hidden;
    Ogre::MovableObject* distant;
    Ogre::Entity* entity;
    Ogre::MeshPtr mesh;

    private:

    CWarmUpScene( const CWarmUpScene& src );              /**< not implemented */
    CWarmUpScene& operator=( const CWarmUpScene& src );   /**< not implemented */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSceneWarmUpRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SceneWarmUp" );

    Ogre::GpuProgramManager& programs = Ogre::GpuProgramManager::getSingleton();
    const bool wasCached = programs.getSaveMicrocodesToCache();
    programs.setSaveMicrocodesToCache( true );
    GUCEF_TESTFW_TESTCASE( "Scene warm up: the programs of what is behind the camera, hidden, too far away or another level of detail are made at once, and the scene is as it was" )
        try
        {
            const Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "pluginglueOGRE_TestApp/WarmUpWhite", RenderTestGroup, Ogre::TEX_TYPE_2D, 1, 1, 0, Ogre::PF_BYTE_RGBA );
            const UInt8 white[ 4 ] = { 255, 255, 255, 255 };
            texture->getBuffer()->blitFromMemory( Ogre::PixelBox( 1, 1, 1, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( white ) ) );
            {
                // without it an object makes its programs when it is seen for the first time
                CWarmUpScene cold( "WarmUpCold", false );
                cold.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( 6 > CWarmUpScene::CountLoadedMaterials( "WarmUpCold" ) );
                const UInt32 made = cold.GetNewSize();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene warm up tests: " << made << " bytes of programs were linked late" );
                ASSERT_TRUE( made > 1000 );
            }
            CWarmUpScene warm( "WarmUpWarm", true );
            UInt32 objects = 0;
            CORE::CString problem;
            const bool drawn = PLUGINGLUE::OGRE::CSceneWarmUp::Draw( *warm.scene.viewport, objects, problem );
            if ( !drawn )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene warm up tests: " << problem );
            ASSERT_TRUE( drawn && 5 == objects && 6 == CWarmUpScene::CountLoadedMaterials( "WarmUpWarm" ) );
            ASSERT_TRUE( !warm.hidden->getVisible() && Ogre::Math::Abs( warm.distant->getRenderingDistance() - 0.01f ) < 0.0001f && GUCEF_NULL == warm.scene.camera->getCullingFrustum() );
            warm.scene.Draw( GUCEF_NULL );
            // the hidden square is right of the middle, the far one above it
            ASSERT_TRUE( 0 == warm.scene.Byte( 32 + 8, 32, 2 ) );
            const UInt32 made = warm.GetNewSize();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene warm up tests: " << made << " bytes of programs were linked after the warm up" );
            ASSERT_TRUE( 0 == made );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene warm up tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    programs.setSaveMicrocodesToCache( wasCached );
}

/*-------------------------------------------------------------------------*/
