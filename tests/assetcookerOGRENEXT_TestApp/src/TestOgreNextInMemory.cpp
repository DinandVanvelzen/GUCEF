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
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreMeshManager2.h"
#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreMesh2.h"
#include "OgreSubMesh2.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpuManager.h"
#include "OgreResourceGroupManager.h"
#include "Animation/OgreSkeletonInstance.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextInMemory.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const InMemoryEngineGroup = "assetcookerOGRENEXT_TestApp_InMemoryEngine";

/*-------------------------------------------------------------------------*/

/** The entry of the record of a build with the name and the value of the member; null when there is none */
const CORE::CDataNode*
FindEntry( const CORE::CDataNode& built, const CORE::CString& name, const CORE::CString& member, const CORE::CString& value )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* child = built.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( name == child->GetName() && value == child->GetAttributeValueOrChildValueByName( member ).AsString() )
            return child;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The number of meshes, skeletons and datablocks of the engine whose names start with the prefix */
UInt32
CountObjects( const Ogre::String& prefix )
{GUCEF_TRACE;

    UInt32 count = 0;
    Ogre::ResourceManager::ResourceMapIterator meshes = Ogre::MeshManager::getSingleton().getResourceIterator();
    while ( meshes.hasMoreElements() )
        if ( 0 == meshes.getNext()->getName().compare( 0, prefix.size(), prefix ) )
            ++count;
    Ogre::ResourceManager::ResourceMapIterator skeletons = PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonManager::getSingleton().getResourceIterator();
    while ( skeletons.hasMoreElements() )
        if ( 0 == skeletons.getNext()->getName().compare( 0, prefix.size(), prefix ) )
            ++count;
    static const Ogre::HlmsTypes types[ 2 ] = { Ogre::HLMS_PBS, Ogre::HLMS_UNLIT };
    for ( UInt32 t=0; t<2; ++t )
    {
        const Ogre::Hlms::HlmsDatablockMap& datablocks = Ogre::Root::getSingleton().getHlmsManager()->getHlms( types[ t ] )->getDatablockMap();
        for ( Ogre::Hlms::HlmsDatablockMap::const_iterator d = datablocks.begin(); d != datablocks.end(); ++d )
            if ( 0 == (*d).second.name.compare( 0, prefix.size(), prefix ) )
                ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** Builds the character, shows it with items and releases it */
void
BuildAndShow( COgreNextCooker& cooker, bool nameMaterials )
{GUCEF_TRACE;

    CAssetScene scene;
    BuildCharacterScene( scene, "work/mesh" );
    CORE::CDataNode options( "options" );
    options.SetAttribute( "name", CORE::CString( "edit1" ) );
    if ( nameMaterials )
    {
        CORE::CString::StringVector materials;
        materials.push_back( "TestOwnDatablock" );
        materials.push_back( CORE::CString::Empty );
        options.SetValuesOfChildByName( "materials", materials );
    }
    CORE::CDataNode built;
    CConversionReport report;
    ASSERT_TRUE( cooker.BuildInMemory( scene, options, built, report ) );
    ASSERT_TRUE( 0 == CountReportedErrors( report ) );

    const CORE::CDataNode* body = FindEntry( built, "mesh", "mesh", "0" );
    const CORE::CDataNode* prop = FindEntry( built, "mesh", "mesh", "1" );
    const CORE::CDataNode* skeleton = FindEntry( built, "skeleton", "skin", "0" );
    ASSERT_TRUE( GUCEF_NULL != body && GUCEF_NULL != prop && GUCEF_NULL != skeleton );
    if ( GUCEF_NULL != body && GUCEF_NULL != prop && GUCEF_NULL != skeleton )
    {
        ASSERT_TRUE( "v2" == body->GetAttributeValue( "meshApi" ).AsString() && "v2" == prop->GetAttributeValue( "meshApi" ).AsString() );
        ASSERT_TRUE( skeleton->GetAttributeValue( "name" ).AsString() == body->GetAttributeValue( "skeleton" ).AsString() );
        ASSERT_TRUE( prop->GetAttributeValue( "skeleton" ).AsString().IsNULLOrEmpty() && "-1" == prop->GetAttributeValue( "skin" ).AsString() );
        const Ogre::String group = built.GetAttributeValue( "resourceGroup" ).AsString().STL_String();

        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
        Ogre::Item* bodyItem = sceneManager->createItem( body->GetAttributeValue( "name" ).AsString().STL_String(), group );
        Ogre::Item* propItem = sceneManager->createItem( prop->GetAttributeValue( "name" ).AsString().STL_String(), group );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( bodyItem );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( propItem );
        ASSERT_TRUE( 2 == bodyItem->getNumSubItems() && bodyItem->hasSkeleton() && bodyItem->getSkeletonInstance()->hasBone( "Head" ) );
        ASSERT_TRUE( 1 == propItem->getNumSubItems() && 2 == propItem->getSubItem( 0 )->getNumPoses() );
        propItem->getSubItem( 0 )->setPoseWeight( "Smile", 0.5f );
        ASSERT_TRUE( IsNearValue( propItem->getSubItem( 0 )->getPoseWeight( "Smile" ), 0.5f ) );
        const Ogre::String skin = *bodyItem->getSubItem( 0 )->getDatablock()->getNameStr();
        const Ogre::String armour = *bodyItem->getSubItem( 1 )->getDatablock()->getNameStr();
        ASSERT_TRUE( skin == ( nameMaterials ? "TestOwnDatablock" : "edit1/material0" ) && "edit1/material1" == armour );
        sceneManager->clearScene( true );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    // two meshes, a skeleton and the datablocks of the materials that the options do not name
    ASSERT_TRUE( ( nameMaterials ? 4u : 5u ) == CountObjects( "edit1/" ) );
    cooker.ReleaseInMemory( built );
    ASSERT_TRUE( 0 == CountObjects( "edit1/" ) );
}

/*-------------------------------------------------------------------------*/

/** Builds a model with levels of detail and a texture, without and with the options that ask for them */
void
BuildLevelsAndTextures( COgreNextCooker& cooker )
{GUCEF_TRACE;

    CAssetScene scene;
    BuildLodScene( scene );
    ASSERT_TRUE( WriteTestPicture( "work/built/source.png", 20, 200, 40, 255 ) );
    CAssetTexture picture;
    picture.name = "source.png";
    picture.sources.push_back( "work/built/source.png" );
    picture.usage = TEXTUREUSAGE_COLOUR;
    scene.textures.push_back( picture );
    scene.materials[ 0 ].baseColorTexture = CAssetTextureReference( 0 );
    const Ogre::String group = "InMemoryTextures";
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.createResourceGroup( group );
    groups.addResourceLocation( "work/built/textures", "GucefVFS", group, true );
    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    const size_t before = textures->getEntries().size();

    for ( UInt32 run=0; run<2; ++run )
    {
        CORE::CDataNode options( "options" );
        options.SetAttribute( "name", CORE::CString( "edit3" ) );
        if ( 1 == run )
        {
            options.SetAttribute( "levels", true );
            options.SetAttribute( "textureRoot", CORE::CString( "work/built/textures" ) );
            options.SetAttribute( "textureGroup", CORE::CString( group ) );
        }
        CORE::CDataNode built;
        CConversionReport report;
        ASSERT_TRUE( cooker.BuildInMemory( scene, options, built, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const CORE::CDataNode* crate = FindEntry( built, "mesh", "mesh", "0" );
        const CORE::CDataNode* grid = FindEntry( built, "mesh", "mesh", "3" );
        ASSERT_TRUE( GUCEF_NULL != crate && GUCEF_NULL != grid );
        // the levels are in the mesh of the first one, or meshes of their own that nobody asked to join
        ASSERT_TRUE( ( 1 == run ) == ( GUCEF_NULL == FindEntry( built, "mesh", "mesh", "1" ) ) );
        const CORE::CDataNode* texture = built.FindChild( "texture" );
        ASSERT_TRUE( ( 1 == run ) == ( GUCEF_NULL != texture ) );
        if ( GUCEF_NULL != crate && GUCEF_NULL != grid )
        {
            ASSERT_TRUE( ( 1 == run ? "3" : "1" ) == crate->GetAttributeValue( "levels" ).AsString() && "1" == grid->GetAttributeValue( "levels" ).AsString() );
            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( crate->GetAttributeValue( "name" ).AsString().STL_String() );
            ASSERT_TRUE( mesh && ( 1 == run ? 3u : 1u ) == mesh->getNumLodLevels() );
            ASSERT_TRUE( mesh && ( 1 == run ? 3u : 1u ) == mesh->getSubMesh( 0 )->mVao[ Ogre::VpNormal ].size() );
        }
        if ( GUCEF_NULL != texture )
        {
            const CORE::CString name = texture->GetValue().AsString();
            ASSERT_TRUE( name.EndsWith( ".png" ) && groups.resourceExists( group, name.STL_String() ) );
            Ogre::HlmsDatablock* datablock = Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( "edit3/material0" );
            ASSERT_TRUE( GUCEF_NULL != datablock );
            if ( GUCEF_NULL != datablock )
            {
                Ogre::TextureGpu* diffuse = static_cast< Ogre::HlmsPbsDatablock* >( datablock )->getDiffuseTexture();
                ASSERT_TRUE( GUCEF_NULL != diffuse && name == CORE::CString( diffuse->getNameStr() ) );
            }
        }
        cooker.ReleaseInMemory( built );
        ASSERT_TRUE( 0 == CountObjects( "edit3/" ) && before == textures->getEntries().size() );
    }
    groups.destroyResourceGroup( group );
}

/*-------------------------------------------------------------------------*/

void
TestInRunningEngine( void )
{GUCEF_TRACE;

    Ogre::Hlms* pbs = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS );
    pbs->createDatablock( "TestOwnDatablock", "TestOwnDatablock", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() );
    {
        COgreNextCooker cooker;
        BuildAndShow( cooker, false );
        BuildAndShow( cooker, true );
        BuildAndShow( cooker, true );
        BuildLevelsAndTextures( cooker );

        // what cannot be built
        CAssetScene empty;
        CORE::CDataNode options( "options" );
        CORE::CDataNode built;
        CConversionReport report;
        ASSERT_FALSE( cooker.BuildInMemory( empty, options, built, report ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_ERROR, "needs a name" ) );
        options.SetAttribute( "name", CORE::CString( "edit2" ) );
        ASSERT_FALSE( cooker.BuildInMemory( empty, options, built, report ) );
        ASSERT_TRUE( GUCEF_NULL == built.FindChild( "mesh" ) );
        cooker.ReleaseInMemory( built );
    }
    // the root is that of the application
    ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
    pbs->destroyDatablock( "TestOwnDatablock" );
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestBuildAndRelease( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "In memory: a scene is built twice in an engine that runs, items show it with its skeleton, morph targets and datablocks, the levels of detail and the textures are there when the options ask for them, and nothing is left after the release" )
    try
    {
        const bool ready = StartTestOgreNext( InMemoryEngineGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                TestInRunningEngine();
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not take the built objects: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( InMemoryEngineGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextInMemoryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.InMemory" );
    TestBuildAndRelease();
}

/*-------------------------------------------------------------------------*/
