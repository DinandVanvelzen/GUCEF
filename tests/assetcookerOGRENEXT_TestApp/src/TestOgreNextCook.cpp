/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreSkeletonAnimation.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreStringConverter.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreLight.h"
#include "OgreResourceGroupManager.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleSystem.h"
#include "OgreSceneFormatImporter.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#include "AssetConverterLib_CAssetSocketExporter.h"
#define ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

namespace {

const char* const CookerGroupName = "assetcookerOGRENEXT_TestApp_CookCookers";
const char* const EngineGroupName = "assetcookerOGRENEXT_TestApp_CookEngine";
const char* const ImportGroupName = "SceneFormatImporter";

/*-------------------------------------------------------------------------*/

/** A mono WAV file of 16 bit samples, 8000 per second, an eighth of a second of a saw tooth */
bool
WriteTestSound( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    static const UInt32 dataSize = 2000;
    static const UInt8 header[ 44 ] = { 'R', 'I', 'F', 'F', 0xF4, 0x07, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 1, 0,
                                        0x40, 0x1F, 0, 0, 0x80, 0x3E, 0, 0, 2, 0, 16, 0, 'd', 'a', 't', 'a', 0xD0, 0x07, 0, 0 };
    CORE::CDynamicBuffer wav;
    wav.Append( header, sizeof( header ) );
    for ( UInt32 i=0; i<dataSize; ++i )
    {
        const UInt8 value = (UInt8) ( 0 == i % 2 ? 0 : ( i / 2 ) % 16 );
        wav.Append( &value, 1 );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    return vfs.StoreAsFile( vfsPath, wav, 0, true );
}

/*-------------------------------------------------------------------------*/

/** The house of the shared scenes with a particle system and a sound on its chimney */
void
BuildCookScene( CAssetScene& scene )
{GUCEF_TRACE;

    WriteTestPicture( "work/cook/src/wood.png", 200, 150, 100, 255 );
    WriteTestPicture( "work/cook/inter/paint.png", 10, 20, 200, 255 );
    BuildHouseScene( scene, "work/cook/src/wood.png", "work/cook/inter/paint.png" );
    CAssetParticleSystem smoke;
    // a colour and a size over the lifetime, which the affectors of the GUCEF particle plugin carry
    smoke.name = "Smoke";
    smoke.colourOverLifetimeEnabled = true;
    const Float32 opaque[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    const Float32 clear[ 4 ] = { 1.0f, 1.0f, 1.0f, 0.0f };
    CAssetParticleGradient::SGradient fade;
    fade.AddKey( 0.0f, opaque );
    fade.AddKey( 1.0f, clear );
    smoke.colourOverLifetime = CAssetParticleGradient::Gradient( fade );
    smoke.sizeOverLifetimeEnabled = true;
    scene.particleSystems.push_back( smoke );
    const UInt32 chimney = scene.AddNode( "Chimney", 0 );
    scene.nodes[ chimney ].particleSystem = 0;

    WriteTestSound( "work/cook/inter/models/crackle.wav" );
    CAssetAudioEffect crackle;
    crackle.name = "Crackle";
    crackle.definition.id = "Crackle";
    AUDIO::SAudioFxVariation variation;
    variation.clip = "work/cook/inter/models/crackle.wav";
    crackle.definition.variations.push_back( variation );
    crackle.definition.loopCount = 1;
    scene.audioEffects.push_back( crackle );
    CAssetSoundEmitter emitter;
    emitter.name = "Fire";
    emitter.audioEffect = 0;
    scene.soundEmitters.push_back( emitter );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
FindSceneNode( Ogre::SceneNode* parent, const Ogre::String& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<parent->numChildren(); ++i )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( parent->getChild( i ) );
        if ( child->getName() == name )
            return child;
        Ogre::SceneNode* found = FindSceneNode( child, name );
        if ( GUCEF_NULL != found )
            return found;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The scene of the asset, imported by OgreNext */
void
ImportScene( const CConversionReport& report, const CORE::CString& suffix, Ogre::SceneManager* sceneManager, const CORE::CString& outFolder = "work/cook/out" )
{GUCEF_TRACE;

    const CORE::CString sceneName = FindCookedFile( report, outFolder, suffix );
    Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), sceneManager, Ogre::BLANKSTRING );
    const CORE::CString text = ReadTestText( outFolder + "/" + sceneName );
    importer.importScene( sceneName.STL_String(), text.C_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
FindItem( Ogre::SceneManager* sceneManager, const Ogre::String& nodeName )
{GUCEF_TRACE;

    Ogre::SceneNode* node = FindSceneNode( sceneManager->getRootSceneNode(), nodeName );
    return GUCEF_NULL != node && 1 == node->numAttachedObjects() ? dynamic_cast< Ogre::Item* >( node->getAttachedObject( 0 ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Imports the meshes that the extras of a scene list, those with morph targets, as an application does before it loads the scene */
void
ImportListedMeshes( const CConversionReport& report, const CORE::CString& suffix )
{GUCEF_TRACE;

    CORE::CDataNode extras;
    ASSERT_TRUE( CCanonicalJson::Load( "work/cook/out/" + FindCookedFile( report, "work/cook/out", suffix ), extras ) );
    CORE::CString::StringVector v1Meshes;
    extras.GetValuesOfChildByName( "v1Meshes", v1Meshes );
    ASSERT_TRUE( 1 == v1Meshes.size() );
    for ( size_t m=0; m<v1Meshes.size(); ++m )
    {
        const Ogre::String name = v1Meshes[ m ].STL_String();
        Ogre::v1::MeshPtr source = Ogre::v1::MeshManager::getSingleton().load( name, ImportGroupName, Ogre::v1::HardwareBuffer::HBU_STATIC, Ogre::v1::HardwareBuffer::HBU_STATIC );
        Ogre::MeshManager::getSingleton().createByImportingV1( name, ImportGroupName, source.get(), false, false, false )->load();
        Ogre::v1::MeshManager::getSingleton().remove( source->getHandle() );
    }
}

/*-------------------------------------------------------------------------*/

/** The character: its skeleton plays a clip and its morph targets take weights */
void
CheckCharacter( const CConversionReport& report )
{GUCEF_TRACE;

    ImportListedMeshes( report, "rig.scene.gucef.json" );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    ImportScene( report, "rig.scene.json", sceneManager );
    Ogre::Item* prop = FindItem( sceneManager, "Prop" );
    ASSERT_TRUE( GUCEF_NULL != prop && 1 == prop->getNumSubItems() && 2 == prop->getSubItem( 0 )->getNumPoses() );
    if ( GUCEF_NULL != prop )
    {
        prop->getSubItem( 0 )->setPoseWeight( "Blink", 0.75f );
        ASSERT_TRUE( IsNearValue( prop->getSubItem( 0 )->getPoseWeight( "Blink" ), 0.75f ) && IsNearValue( prop->getSubItem( 0 )->getPoseWeight( "Smile" ), 0.0f ) );
    }
    // a skinned mesh hangs below a node of its own, in the space of the scene
    Ogre::Item* body = FindItem( sceneManager, "Body.skin" );
    ASSERT_TRUE( GUCEF_NULL != body && body->hasSkeleton() );
    if ( GUCEF_NULL != body && body->hasSkeleton() )
    {
        Ogre::SkeletonInstance* skeleton = body->getSkeletonInstance();
        ASSERT_TRUE( skeleton->hasBone( "Hip" ) && skeleton->hasBone( "Tail" ) && skeleton->hasAnimation( "Walk" ) && skeleton->hasAnimation( "Wave" ) );
        if ( skeleton->hasAnimation( "Walk" ) )
        {
            Ogre::SkeletonAnimation* walk = skeleton->getAnimation( "Walk" );
            ASSERT_TRUE( IsNearValue( walk->getDuration(), 2.0f, 0.05f ) );
            walk->setEnabled( true );
            walk->setTime( 0.5f );
            skeleton->update();
            // the clip has the hip at (0, 1.2, 0.3) at that time
            ASSERT_TRUE( skeleton->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.2f, 0.3f ), 0.02f ) );
        }
    }
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether OgreNext takes level 'levels[ h ]' of the item at each of the heights of its bounds on the screen, which are the
 *  radius / distance for the camera of the check
 */
bool
HasLevelsAt( Ogre::SceneManager* sceneManager, Ogre::Item* item, const Float32* heights, const UInt32* levels, UInt32 count )
{GUCEF_TRACE;

    Ogre::Camera* camera = sceneManager->createCamera( item->getName() + "LevelCamera" );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Degree( 90.0f ) );
    const Ogre::Vector3 centre = item->getParentNode()->_getDerivedPositionUpdated() + item->getLocalAabb().mCenter;
    for ( UInt32 h=0; h<count; ++h )
    {
        camera->setPosition( centre + Ogre::Vector3( 0.0f, 0.0f, item->getLocalRadius() / heights[ h ] ) );
        sceneManager->updateSceneGraph();
        camera->getDerivedPosition();
        sceneManager->updateAllLods( camera, 1.0f, 0, 255 );
        if ( levels[ h ] != item->getCurrentMeshLod() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The crate with authored levels, and the grid with generated levels and a morph target */
void
CheckLevels( const CConversionReport& report )
{GUCEF_TRACE;

    ImportListedMeshes( report, "crate.scene.gucef.json" );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    ImportScene( report, "crate.scene.json", sceneManager );
    Ogre::Item* crate = FindItem( sceneManager, "Crate_LOD0" );
    ASSERT_TRUE( GUCEF_NULL != crate && 3 == crate->getMesh()->getNumLodLevels() );
    // the levels of the crate start at 0.3 and 0.1
    static const Float32 crateHeights[ 5 ] = { 0.9f, 0.32f, 0.28f, 0.12f, 0.08f };
    static const UInt32 crateLevels[ 5 ] = { 0, 0, 1, 1, 2 };
    ASSERT_TRUE( GUCEF_NULL != crate && HasLevelsAt( sceneManager, crate, crateHeights, crateLevels, 5 ) );
    Ogre::Item* grid = FindItem( sceneManager, "Grid" );
    ASSERT_TRUE( GUCEF_NULL != grid && 3 == grid->getMesh()->getNumLodLevels() && 1 == grid->getSubItem( 0 )->getNumPoses() );
    // those of the grid at 0.5 and 0.2
    static const Float32 gridHeights[ 4 ] = { 0.52f, 0.48f, 0.21f, 0.19f };
    static const UInt32 gridLevels[ 4 ] = { 0, 1, 1, 2 };
    ASSERT_TRUE( GUCEF_NULL != grid && HasLevelsAt( sceneManager, grid, gridHeights, gridLevels, 4 ) );
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

/** Reads the cooked scenes, materials and particle script with OgreNext */
void
CheckWithOgreNext( const CConversionReport& report )
{GUCEF_TRACE;

    ASSERT_TRUE( !FindCookedFile( report, "work/cook/out", "house.scene.json" ).IsNULLOrEmpty() );
    // Verify canonical .gupscene.json is emitted alongside OgreNext SceneFormat .scene.json
    const CORE::CString gupSceneFile = FindCookedFile( report, "work/cook/out", "house.gupscene.json" );
    ASSERT_TRUE( !gupSceneFile.IsNULLOrEmpty() );
    const CORE::CString gupSceneText = ReadTestText( "work/cook/out/" + gupSceneFile );
    ASSERT_TRUE( gupSceneText.HasSubstr( "\"gupscene\"" ) >= 0 );
    ASSERT_TRUE( gupSceneText.HasSubstr( "\"House\"" ) >= 0 );
    ASSERT_TRUE( gupSceneText.HasSubstr( "\"Lamp\"" ) >= 0 );

    // the files name each other relative to the folder above the folder of the pack
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/cook/out", "GucefVFS", ImportGroupName, true );
    groups.initialiseResourceGroup( ImportGroupName, false );

    // OgreNext has read the material document and the particle script as scripts of the resource group

    Ogre::ParticleSystemManager::ParticleSystemTemplateIterator templates = Ogre::ParticleSystemManager::getSingleton().getTemplateIterator();
    ASSERT_TRUE( templates.hasMoreElements() );
    if ( templates.hasMoreElements() )
    {
        Ogre::ParticleSystem* system = templates.peekNextValue();
        ASSERT_TRUE( system->getNumEmitters() >= 1 && system->getNumAffectors() >= 2 );
        ASSERT_TRUE( GUCEF_NULL != system->getRenderer() );
        ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( system->getMaterialName() ) );
    }

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    {
        ImportScene( report, "house.scene.json", sceneManager );
        Ogre::SceneNode* root = sceneManager->getRootSceneNode();
        Ogre::SceneNode* house = FindSceneNode( root, "House" );
        Ogre::SceneNode* door = FindSceneNode( root, "Door" );
        Ogre::SceneNode* lamp = FindSceneNode( root, "Lamp" );
        ASSERT_TRUE( GUCEF_NULL != house && GUCEF_NULL != door && GUCEF_NULL != lamp );
        if ( GUCEF_NULL != house && GUCEF_NULL != door && GUCEF_NULL != lamp )
        {
            ASSERT_TRUE( door->getParent() == house && lamp->getParent() == house );
            ASSERT_TRUE( IsNearValue( house->getPosition().x, 1.0f ) && IsNearValue( house->getPosition().z, 2.0f ) );
            ASSERT_TRUE( 1 == house->numAttachedObjects() && 1 == lamp->numAttachedObjects() );
            if ( 1 == house->numAttachedObjects() )
            {
                Ogre::Item* item = dynamic_cast< Ogre::Item* >( house->getAttachedObject( 0 ) );
                ASSERT_TRUE( GUCEF_NULL != item && 1 == item->getNumSubItems() );
                if ( GUCEF_NULL != item && 1 == item->getNumSubItems() )
                    ASSERT_TRUE( item->getSubItem( 0 )->getDatablock()->getNameStr() != GUCEF_NULL );
            }
            if ( 1 == lamp->numAttachedObjects() )
            {
                Ogre::Light* light = dynamic_cast< Ogre::Light* >( lamp->getAttachedObject( 0 ) );
                ASSERT_TRUE( GUCEF_NULL != light && Ogre::Light::LT_POINT == light->getType() );
                if ( GUCEF_NULL != light )
                {
                    // an intensity of 5 with a range of 10: inverse square falloff
                    ASSERT_TRUE( IsNearValue( light->getPowerScale(), 25000.0f, 1.0f ) && IsNearValue( light->getAttenuationRange(), 10.0f ) );
                    ASSERT_TRUE( IsNearValue( light->getAttenuationQuadric(), 5000.0f, 0.1f ) );
                }
            }
        }
    }
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    CheckCharacter( report );
    CheckLevels( report );
    groups.destroyResourceGroup( ImportGroupName );
}

/** The house with data objects, a light profile on the lamp, a wind source and instance batches */
void
BuildPlacementScene( CAssetScene& scene )
{GUCEF_TRACE;

    BuildCookScene( scene );

    CAssetDataObject state( "E_MoveState", CAssetDataObject::KindEnum );
    state.className = "UserDefinedEnum";
    CORE::CDataNode* entry = state.payload.AddChild( "entries", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "name", CORE::CString( "Idle" ) );
    entry->SetAttribute( "value", (Int64) 0 );
    scene.dataObjects.push_back( state );

    CORE::CDataNode* wind = scene.extras.AddChild( "wind", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    wind->SetAttribute( "node", (Int32) 0 );
    wind->SetAttribute( "strength", 2.0f );

    CAssetInstanceBatch batch;
    batch.name = "Planks";
    batch.node = 0;
    batch.mesh = 0;
    batch.cullEnd = 120.0f;
    batch.castShadows = false;
    batch.overrideMaterials.push_back( "Paint" );
    const Float32 rotation[ 4 ] = { 0.0f, 0.70710678f, 0.0f, 0.70710678f };
    const Float32 scale[ 3 ] = { 1.0f, 2.0f, 1.0f };
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float32 position[ 3 ] = { 3.0f * (Float32) i, 0.0f, 1.0f };
        batch.AddInstance( position, rotation, scale );
    }
    scene.instanceBatches.push_back( batch );
}

/*-------------------------------------------------------------------------*/

/** The instances are items of the scene, below the node of their batch, with the transforms and the material of the batch */
void
CheckInstances( const CConversionReport& report )
{GUCEF_TRACE;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/cook/out", "GucefVFS", ImportGroupName, true );
    groups.initialiseResourceGroup( ImportGroupName, false );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    ImportScene( report, "house.scene.json", sceneManager );
    Ogre::SceneNode* house = FindSceneNode( sceneManager->getRootSceneNode(), "House" );
    ASSERT_TRUE( GUCEF_NULL != house );
    for ( UInt32 i=0; i<3; ++i )
    {
        const Ogre::String name = "house/0/" + Ogre::StringConverter::toString( i );
        Ogre::SceneNode* node = FindSceneNode( sceneManager->getRootSceneNode(), name );
        Ogre::Item* item = FindItem( sceneManager, name );
        ASSERT_TRUE( GUCEF_NULL != node && GUCEF_NULL != item && node->getParent() == house );
        if ( GUCEF_NULL != node && GUCEF_NULL != item )
        {
            ASSERT_TRUE( node->getPosition().positionEquals( Ogre::Vector3( 3.0f * (Float32) i, 0.0f, 1.0f ), 0.001f ) );
            ASSERT_TRUE( node->getScale().positionEquals( Ogre::Vector3( 1.0f, 2.0f, 1.0f ), 0.001f ) );
            ASSERT_TRUE( IsNearValue( node->getOrientation().y, 0.70710678f, 0.001f ) && IsNearValue( node->getOrientation().w, 0.70710678f, 0.001f ) );
            ASSERT_TRUE( IsNearValue( item->getRenderingDistance(), 120.0f, 0.01f ) );
            ASSERT_TRUE( item->getSubItem( 0 )->getDatablock()->getNameStr() != GUCEF_NULL );
            ASSERT_TRUE( !item->getCastShadows() );
        }
    }
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    groups.destroyResourceGroup( ImportGroupName );
}

UInt32
AddContentTexture( CAssetScene& scene, const CORE::CString& path )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.name = CVfsPaths::NameOf( path );
    texture.sources.push_back( path );
    texture.usage = TEXTUREUSAGE_COLOUR;
    scene.textures.push_back( texture );
    return (UInt32) scene.textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

/** The house with a sun, a spot light, two cameras, a socket, a decal, particles with a texture and a sky */
void
BuildContentScene( CAssetScene& scene )
{GUCEF_TRACE;

    WriteTestPicture( "work/content/src/wood.png", 200, 150, 100, 255 );
    WriteTestPicture( "work/content/inter/paint.png", 10, 20, 200, 255 );
    WriteTestPicture( "work/content/src/puff.png", 255, 255, 255, 128 );
    WriteTestPicture( "work/content/src/mark.png", 90, 30, 30, 200 );
    WriteTestPicture( "work/content/src/sky.png", 80, 120, 220, 255 );
    BuildHouseScene( scene, "work/content/src/wood.png", "work/content/inter/paint.png" );

    CAssetLight sun;
    sun.name = "SunLight";
    sun.type = LIGHTTYPE_DIRECTIONAL;
    sun.intensity = 2.0f;
    scene.lights.push_back( sun );
    scene.nodes[ scene.AddNode( "Sun", 0 ) ].light = (Int32) scene.lights.size() - 1;
    CAssetLight spot;
    spot.name = "SpotLight";
    spot.type = LIGHTTYPE_SPOT;
    spot.intensity = 3.0f;
    spot.range = 6.0f;
    spot.innerConeAngle = 0.3f;
    spot.outerConeAngle = 0.6f;
    scene.lights.push_back( spot );
    scene.nodes[ scene.AddNode( "Torch", 0 ) ].light = (Int32) scene.lights.size() - 1;

    CAssetCamera view;
    view.name = "View";
    view.horizontalFov = 1.2f;
    view.nearClip = 0.25f;
    view.farClip = 200.0f;
    scene.cameras.push_back( view );
    scene.nodes[ scene.AddNode( "Viewer", 0 ) ].camera = 0;
    CAssetCamera top;
    top.name = "Top";
    top.projection = CAssetCamera::PROJECTION_ORTHOGRAPHIC;
    top.orthoWidth = 8.0f;
    scene.cameras.push_back( top );
    scene.nodes[ scene.AddNode( "Above", 0 ) ].camera = 1;

    CAssetSocket handle;
    handle.name = "Handle";
    handle.node = scene.AddNode( "Latch", 0 );
    handle.translation[ 0 ] = 0.5f;
    handle.translation[ 1 ] = 1.0f;
    scene.sockets.push_back( handle );

    CAssetMaterial mark;
    mark.name = "Mark";
    mark.domain = CAssetMaterial::DOMAIN_DECAL;
    mark.alphaMode = ALPHAMODE_BLEND;
    mark.baseColorTexture = CAssetTextureReference( (Int32) AddContentTexture( scene, "work/content/src/mark.png" ) );
    scene.materials.push_back( mark );
    CAssetDecal decal;
    decal.name = "Mark";
    decal.material = (Int32) scene.materials.size() - 1;
    decal.size[ 0 ] = 2.0f;
    decal.opacity = 0.75f;
    scene.decals.push_back( decal );
    scene.nodes[ scene.AddNode( "Stain", 0 ) ].decal = 0;

    CAssetMaterial puff;
    puff.name = "Puff";
    puff.unlit = true;
    puff.alphaMode = ALPHAMODE_BLEND;
    puff.baseColorTexture = CAssetTextureReference( (Int32) AddContentTexture( scene, "work/content/src/puff.png" ) );
    scene.materials.push_back( puff );
    CAssetParticleSystem dust;
    dust.name = "Dust";
    dust.renderer.material = (Int32) scene.materials.size() - 1;
    scene.particleSystems.push_back( dust );
    scene.nodes[ scene.AddNode( "Vent", 0 ) ].particleSystem = 0;

    scene.environment.skyTexture = (Int32) AddContentTexture( scene, "work/content/src/sky.png" );
}

/*-------------------------------------------------------------------------*/

/** The entry of a node of the extras of the scene */
const CORE::CDataNode*
FindExtrasEntry( const CORE::CDataNode& extras, const CORE::CString& node, const CORE::CString& entry )
{GUCEF_TRACE;

    const CORE::CDataNode* nodes = extras.FindChild( "nodes" );
    const CORE::CDataNode* found = GUCEF_NULL != nodes ? nodes->FindChild( node ) : GUCEF_NULL;
    return GUCEF_NULL != found ? found->FindChild( entry ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** What OgreNext reads of the cooked scene, and what the document beside it holds for the application */
void
CheckContent( const CConversionReport& report )
{GUCEF_TRACE;

    CORE::CDataNode extras;
    ASSERT_TRUE( CCanonicalJson::Load( "work/content/out/" + FindCookedFile( report, "work/content/out", "house.scene.gucef.json" ), extras ) );

    const CORE::CDataNode* data = FindExtrasEntry( extras, "Viewer", "camera" );
    CAssetCamera camera;
    ASSERT_TRUE( GUCEF_NULL != data && camera.Deserialize( *data ) );
    ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection && IsNearValue( camera.horizontalFov, 1.2f, 0.001f ) );
    ASSERT_TRUE( IsNearValue( camera.nearClip, 0.25f, 0.001f ) && IsNearValue( camera.farClip, 200.0f, 0.001f ) );
    data = FindExtrasEntry( extras, "Above", "camera" );
    ASSERT_TRUE( GUCEF_NULL != data && camera.Deserialize( *data ) );
    ASSERT_TRUE( CAssetCamera::PROJECTION_ORTHOGRAPHIC == camera.projection && IsNearValue( camera.orthoWidth, 8.0f, 0.001f ) );

    // the sockets of an asset are a socket set of the conversion, which the cook copies as it is
    const CORE::CString socketSet = FindCookedFile( report, "work/content/out", ".sockets.json" );
    ASSERT_TRUE( !socketSet.IsNULLOrEmpty() && ReadTestText( "work/content/out/" + socketSet ).HasSubstr( "\"Handle\"" ) >= 0 );

    CORE::CString decalDatablock;
    data = FindExtrasEntry( extras, "Stain", "decal" );
    CAssetDecal decal;
    ASSERT_TRUE( GUCEF_NULL != data && decal.Deserialize( *data ) );
    ASSERT_TRUE( IsNearValue( decal.size[ 0 ], 2.0f, 0.001f ) && IsNearValue( decal.opacity, 0.75f, 0.001f ) );
    if ( GUCEF_NULL != data )
        decalDatablock = data->GetAttributeValueOrChildValueByName( "datablock" ).AsString();
    ASSERT_TRUE( !decalDatablock.IsNULLOrEmpty() );

    const CORE::CDataNode* environment = extras.FindChild( "environment" );
    const CORE::CDataNode* skyFiles = GUCEF_NULL != environment ? environment->FindChild( "skyTextureFiles" ) : GUCEF_NULL;
    const CORE::CDataNode* skyFile = GUCEF_NULL != skyFiles ? skyFiles->GetFirstChild() : GUCEF_NULL;
    ASSERT_TRUE( GUCEF_NULL != skyFile );

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/content/out", "GucefVFS", ImportGroupName, true );
    groups.initialiseResourceGroup( ImportGroupName, false );
    if ( GUCEF_NULL != skyFile )
        ASSERT_TRUE( groups.resourceExists( ImportGroupName, skyFile->GetValue().AsString().STL_String() ) );

    Ogre::HlmsManager* hlms = Ogre::Root::getSingleton().getHlmsManager();
    ASSERT_TRUE( GUCEF_NULL != hlms->getDatablockNoDefault( decalDatablock.STL_String() ) );

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    ImportScene( report, "house.scene.json", sceneManager, "work/content/out" );
    static const char* const lightNodes[] = { "Sun", "Torch" };
    static const Ogre::Light::LightTypes lightTypes[] = { Ogre::Light::LT_DIRECTIONAL, Ogre::Light::LT_SPOTLIGHT };
    for ( size_t i=0; i<2; ++i )
    {
        Ogre::SceneNode* node = FindSceneNode( sceneManager->getRootSceneNode(), lightNodes[ i ] );
        Ogre::Light* light = GUCEF_NULL != node && node->numAttachedObjects() > 0 ? dynamic_cast< Ogre::Light* >( node->getAttachedObject( 0 ) ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != light && lightTypes[ i ] == light->getType() );
        if ( GUCEF_NULL != light && 1 == i )
        {
            ASSERT_TRUE( IsNearValue( light->getSpotlightInnerAngle().valueRadians(), 0.6f, 0.001f ) && IsNearValue( light->getSpotlightOuterAngle().valueRadians(), 1.2f, 0.001f ) );
            ASSERT_TRUE( IsNearValue( light->getAttenuationRange(), 6.0f, 0.001f ) );
        }
    }

    // the particle system of the vent has a template whose material is a datablock with the texture
    const CORE::CDataNode* particles = FindExtrasEntry( extras, "Vent", "particleSystem" );
    ASSERT_TRUE( GUCEF_NULL != particles );
    bool textured = false;
    Ogre::ParticleSystemManager::ParticleSystemTemplateIterator templates = Ogre::ParticleSystemManager::getSingleton().getTemplateIterator();
    while ( templates.hasMoreElements() )
    {
        Ogre::ParticleSystem* system = templates.getNext();
        Ogre::HlmsUnlitDatablock* datablock = dynamic_cast< Ogre::HlmsUnlitDatablock* >( hlms->getDatablockNoDefault( system->getMaterialName() ) );
        textured = textured || ( GUCEF_NULL != datablock && GUCEF_NULL != datablock->getTexture( (Ogre::uint8) 0 ) );
    }
    ASSERT_TRUE( textured );

    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    groups.destroyResourceGroup( ImportGroupName );
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Cook" );

    GUCEF_TESTFW_TESTCASE( "Cook: every file of an asset, the same bytes on every cook, and the collider meshes of the Ogre 1.x cooker" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRE", CookerGroupName ) && LoadCookTestPlugin( "assetcookerOGRENEXT", CookerGroupName ) );
        CAssetScene scene;
        BuildCookScene( scene );
        WriteTestPicture( "work/cook/src/skin.png", 200, 150, 100, 255 );
        WriteTestPicture( "work/cook/src/normal.png", 128, 128, 255, 255 );
        CAssetScene character;
        BuildCharacterScene( character, "work/cook/src" );
        CAssetScene crate;
        BuildLodScene( crate );
        CAssetMorphTarget bulge;
        bulge.name = "Bulge";
        for ( size_t v=0; v<crate.meshes[ 3 ].subMeshes[ 0 ].positions.size(); ++v )
            bulge.positionDeltas.push_back( 1 == v % 3 ? 0.1f : 0.0f );
        crate.meshes[ 3 ].subMeshes[ 0 ].morphTargets.push_back( bulge );
        CCookSettings settings;
        settings.lodPolicy = "generate";
        CORE::CDataNode* levels = settings.lodSettings.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 l=0; l<2; ++l )
        {
            CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            level->SetAttribute( "screenRelativeHeight", 0 == l ? 0.5f : 0.2f );
            level->SetAttribute( "reduction", 0 == l ? 0.5f : 0.75f );
        }
        ASSERT_TRUE( WriteCookTestAsset( scene, "cook", "models/house.fbx", settings ) );
        ASSERT_TRUE( WriteCookTestAsset( character, "cook", "models/rig.fbx", settings ) && WriteCookTestAsset( crate, "cook", "models/crate.fbx", settings ) );

        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "cook", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CConversionReport second;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "cook", "again", settings, second ) );
        CConversionReport ogre;
        ASSERT_TRUE( CookTestAssets( "ogre", "cook", "ogre", settings, ogre ) );

        static const char* const suffixes[] = { ".mesh", ".material.json", ".particle", ".gupvfx", ".scene.json", ".scene.gucef.json", ".collision.json", ".collision.bin",
                                                ".skeleton", "/PropMesh.mesh", "/BodyMesh.mesh", "/CrateHigh.mesh", "rig.scene.gucef.json", ".gupafx", ".gupsfx", "/crackle.wav" };
        for ( size_t s=0; s<16; ++s )
        {
            const CORE::CString name = FindCookedFile( report, "work/cook/out", suffixes[ s ] );
            ASSERT_TRUE( !name.IsNULLOrEmpty() );
            ASSERT_TRUE( IsSameTestFile( "work/cook/out/" + name, "work/cook/again/" + name ) );
        }
        const CORE::CString meshData = FindCookedFile( report, "work/cook/out", ".collision.bin" );
        ASSERT_TRUE( IsSameTestFile( "work/cook/out/" + meshData, "work/cook/ogre/" + meshData ) );

        // an asset with an output path of its own: nothing that is made of it has the name of the source
        CCookSettings placed( settings );
        placed.assets.resize( 1 );
        placed.assets[ 0 ].outputPath = "parts/gate";
        CConversionReport placedNext;
        CConversionReport placedOgre;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "cook", "placednext", placed, placedNext ) && CookTestAssets( "ogre", "cook", "placedogre", placed, placedOgre ) );
        ASSERT_TRUE( !FindCookedFile( placedNext, "work/cook/placednext", "/parts/gate/gate.material.json" ).IsNULLOrEmpty() );
        ASSERT_TRUE( !FindCookedFile( placedOgre, "work/cook/placedogre", "/parts/gate/gate.material" ).IsNULLOrEmpty() );
        ASSERT_TRUE( FindCookedFile( placedNext, "work/cook/placednext", "house.material.json" ).IsNULLOrEmpty() && FindCookedFile( placedOgre, "work/cook/placedogre", "house.material" ).IsNULLOrEmpty() );
        const CORE::CString placedMaterial = ReadTestText( "work/cook/placednext/" + FindCookedFile( placedNext, "work/cook/placednext", "gate.material.json" ) );
        ASSERT_TRUE( placedMaterial.HasSubstr( "parts_gate_" ) >= 0 && placedMaterial.HasSubstr( "house" ) < 0 );

        // the sounds do not depend on the engine
        static const char* const soundSuffixes[] = { ".gupafx", ".gupsfx", "/crackle.wav" };
        for ( size_t s=0; s<3; ++s )
        {
            const CORE::CString name = FindCookedFile( report, "work/cook/out", soundSuffixes[ s ] );
            ASSERT_TRUE( IsSameTestFile( "work/cook/out/" + name, "work/cook/ogre/" + name ) );
        }

        const CORE::CString extras = ReadTestText( "work/cook/out/" + FindCookedFile( report, "work/cook/out", "house.scene.gucef.json" ) );
        ASSERT_TRUE( extras.HasSubstr( "\"particleSystem\"" ) >= 0 );
        ASSERT_TRUE( extras.HasSubstr( "\"Spin/Fan\"" ) >= 0 && extras.HasSubstr( "\"tag\"" ) >= 0 );
        // the prefab has a scene of its own, with the material override of its instance
        const CORE::CString prefab = ReadTestText( "work/cook/out/" + FindCookedFile( report, "work/cook/out", "Doorway.scene.json" ) );
        ASSERT_TRUE( prefab.HasSubstr( "\"sub_items\"" ) >= 0 );
        ASSERT_TRUE( ReadTestText( "work/cook/out/" + FindCookedFile( report, "work/cook/out", "Doorway.scene.gucef.json" ) ).HasSubstr( "\"prefabInstance\"" ) >= 0 );

        const bool ready = StartTestOgreNext( EngineGroupName );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckWithOgreNext( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( EngineGroupName );
        UnloadCookTestPlugins( CookerGroupName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook: data files as the Ogre 1.x cooker writes them, instances placed as items" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRE", CookerGroupName ) && LoadCookTestPlugin( "assetcookerOGRENEXT", CookerGroupName ) );
        CAssetScene scene;
        BuildPlacementScene( scene );
        CCookSettings settings;
        settings.settings.SetAttribute( "instanceBatchOutput", CORE::CString( "expanded" ) );
        ASSERT_TRUE( WriteCookTestAsset( scene, "cook", "models/house.fbx", settings ) );
        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "cook", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CConversionReport ogre;
        ASSERT_TRUE( CookTestAssets( "ogre", "cook", "ogre", settings, ogre ) );

        const CORE::CString dataObject = FindCookedFile( report, "work/cook/out", "E_MoveState.gupassetdata.json" );
        ASSERT_TRUE( !dataObject.IsNULLOrEmpty() );
        ASSERT_TRUE( IsSameTestFile( "work/cook/out/" + dataObject, "work/cook/ogre/" + dataObject ) );
        ASSERT_TRUE( ReadTestText( "work/cook/out/" + FindCookedFile( report, "work/cook/out", "house.scene.gucef.json" ) ).HasSubstr( "\"wind\"" ) >= 0 );
        // the names of the instance nodes are those of the Ogre 1.x cooker
        const CORE::CString dotScene = ReadTestText( "work/cook/ogre/" + FindCookedFile( ogre, "work/cook/ogre", "house.scene" ) );
        ASSERT_TRUE( dotScene.HasSubstr( "\"house/0/0\"" ) >= 0 && dotScene.HasSubstr( "\"house/0/2\"" ) >= 0 );

        const bool ready = StartTestOgreNext( EngineGroupName );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckInstances( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( EngineGroupName );
        UnloadCookTestPlugins( CookerGroupName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook: lights, cameras, sockets, decals, particles with a texture and a sky texture, from the cook to what OgreNext reads" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", CookerGroupName ) );
        CAssetScene scene;
        BuildContentScene( scene );
        CCookSettings settings;
        ASSERT_TRUE( WriteCookTestAsset( scene, "content", "models/house.fbx", settings ) );
        CConversionReport conversion;
        conversion.SelectAsset( "models/house.fbx" );
        ASSERT_TRUE( 1 == CAssetSocketExporter::Export( scene, "work/content/inter", "models/house.fbx", conversion ) );
        CCookSettings::SAsset socketAsset;
        socketAsset.assetPath = "models/house.sockets.json";
        socketAsset.files.push_back( CAssetSocketExporter::GetSocketsPath( "work/content/inter", "models/house.fbx" ) );
        settings.assets.push_back( socketAsset );
        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "content", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const bool ready = StartTestOgreNext( EngineGroupName );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckContent( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( EngineGroupName );
        UnloadCookTestPlugins( CookerGroupName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
