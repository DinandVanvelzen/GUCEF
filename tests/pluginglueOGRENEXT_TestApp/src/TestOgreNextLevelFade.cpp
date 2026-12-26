/*
 *  pluginglueOGRENEXT_TestApp: tests of the fades between levels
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
#include <OgreCamera.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreMesh2.h>
#include <OgreMeshManager2.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreSubMesh2.h>
#include <OgreTextureBox.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H
#include "pluginglueOGRENEXT_COgreNextLevelMeshes.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H ? */

#include "TestOgreNextLevelFade.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Level fade tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextLevelMeshes TLevels;

const char* const DatablockNames[ 3 ] = { "LevelFadeTest0", "LevelFadeTest1", "LevelFadeTest2" };
const UInt32 Size = CMaterialTestScene::PictureSize;

/*-------------------------------------------------------------------------*/

/** A square that has one colour in any light */
Ogre::HlmsPbsDatablock*
MakeColour( UInt32 level, const Ogre::Vector3& colour )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( DatablockNames[ level ], Ogre::Vector3::ZERO );
    datablock->setSpecular( Ogre::Vector3::ZERO );
    datablock->setEmissive( colour );
    return datablock;
}

/*-------------------------------------------------------------------------*/

/** The number of pixels with each of the three colours, and of the ones with none of them or a mix */
void
CountPixels( const Ogre::Image2& picture, UInt32 counts[ 3 ], UInt32& empty, UInt32& mixed )
{GUCEF_TRACE;

    counts[ 0 ] = counts[ 1 ] = counts[ 2 ] = empty = mixed = 0;
    const Ogre::TextureBox box = picture.getData( 0 );
    for ( UInt32 y=0; y<Size; ++y )
        for ( UInt32 x=0; x<Size; ++x )
        {
            const UInt8* const pixel = static_cast< const UInt8* >( box.at( x, y, 0 ) );
            UInt32 full = 0, channel = 0, dark = 0;
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( pixel[ c ] > 250 )
                {
                    ++full;
                    channel = c;
                }
                dark += pixel[ c ] < 5 ? 1 : 0;
            }
            if ( 1 == full && 2 == dark )
                ++counts[ channel ];
            else if ( 3 == dark )
                ++empty;
            else
                ++mixed;
        }
}

/*-------------------------------------------------------------------------*/

/** The value of a level whose fade is at 'part' for the camera as it stands */
Float32
GetValue( Ogre::MovableObject& object, const Ogre::Camera& camera, Float32 part )
{GUCEF_TRACE;

    return TLevels::GetScreenShare( object, camera ) * expf( 2.0f * ( 2.0f * part - 1.0f ) * logf( 1.0f + TLevels::DefaultBand ) );
}

/*-------------------------------------------------------------------------*/

void
TestPattern( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level fade: every pixel shows one of two levels, as many the next one as the fade is far, and the shadow stays" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( true );
                MakeColour( 0, Ogre::Vector3::UNIT_X );
                Ogre::HlmsPbsDatablock* const second = MakeColour( 1, Ogre::Vector3::UNIT_Y );
                Ogre::Item* const item = scene.AddItem( DatablockNames[ 0 ], Ogre::Vector3::ZERO, 2.0f );
                MakeMaterialTestDatablock( DatablockNames[ 2 ], Ogre::Vector3( 0.0f, 0.0f, 1.0f ) )->setSpecular( Ogre::Vector3::ZERO );
                scene.AddItem( DatablockNames[ 2 ], Ogre::Vector3( 0.0f, 0.0f, -2.0f ), 9.0f );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.6f, -0.35f, -1.0f ), Ogre::Math::PI * 3.0f );
                scene.Draw();
                UInt32 whole[ 3 ], empty = 0, mixed = 0;
                CountPixels( scene.GetPicture(), whole, empty, mixed );
                ASSERT_TRUE( whole[ 0 ] > 2000 && 0 == whole[ 1 ] && empty > 500 );
                const UInt32 shadow = empty;
                const Float32 parts[ 9 ] = { -0.5f, 0.0f, 0.1f, 0.25f, 0.5f, 0.75f, 0.9f, 1.0f, 1.5f };
                for ( UInt32 shadowLevel=0; shadowLevel<2; ++shadowLevel )
                    for ( UInt32 p=0; p<9; ++p )
                    {
                        TLevels levels;
                        TLevels::TMeshVector meshes( 1, item->getMesh() );
                        TLevels::TFloatVector values( 1, GetValue( *item, *scene.GetCamera(), parts[ p ] ) );
                        TLevels::TItemVector items;
                        CORE::CString problem;
                        ASSERT_TRUE( levels.AddItem( *scene.GetSceneManager(), *item, meshes, values, shadowLevel, items, problem ) && 1 == items.size() );
                        items[ 0 ]->setDatablock( second );
                        levels.Update( *scene.GetCamera(), 0.0f );
                        const Float32 part = std::max( 0.0f, std::min( 1.0f, parts[ p ] ) );
                        ASSERT_TRUE( fabsf( levels.GetLevelPosition( 0 ) - part ) < 0.001f );
                        scene.Draw();
                        UInt32 counts[ 3 ];
                        CountPixels( scene.GetPicture(), counts, empty, mixed );
                        const Float32 shown = (Float32) counts[ 1 ] / (Float32) whole[ 0 ];
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Level fade tests on " << renderer << ": part " << part << " shows " << shown << ", " << counts[ 0 ] + counts[ 1 ] << " of " << whole[ 0 ] << " pixels, shadow " << empty << " of " << shadow );
                        ASSERT_TRUE( counts[ 0 ] + counts[ 1 ] == whole[ 0 ] && fabsf( shown - part ) < 0.02f );
                        ASSERT_TRUE( empty == shadow );
                    }
                // the item is as it was
                scene.Draw();
                UInt32 counts[ 3 ];
                CountPixels( scene.GetPicture(), counts, empty, mixed );
                ASSERT_TRUE( counts[ 0 ] == whole[ 0 ] && 0 == counts[ 1 ] && empty == shadow );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefLevelPattern" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestMotion( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level fade: a camera that moves through two changes, shakes at one, jumps, and moves fast" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* datablocks[ 3 ];
                for ( UInt32 l=0; l<3; ++l )
                    datablocks[ l ] = MakeColour( l, Ogre::Vector3( 0 == l ? 1.0f : 0.0f, 1 == l ? 1.0f : 0.0f, 2 == l ? 1.0f : 0.0f ) );
                Ogre::Item* const item = scene.AddItem( DatablockNames[ 0 ], Ogre::Vector3::ZERO, 2.0f );
                scene.Draw();
                Ogre::Camera& camera = *scene.GetCamera();
                TLevels::TMeshVector meshes( 2, item->getMesh() );
                TLevels::TFloatVector values;
                camera.setPosition( 0.0f, 0.0f, 8.0f );
                values.push_back( TLevels::GetScreenShare( *item, camera ) );
                camera.setPosition( 0.0f, 0.0f, 14.0f );
                values.push_back( TLevels::GetScreenShare( *item, camera ) );
                TLevels levels;
                TLevels::TItemVector items;
                CORE::CString problem;
                ASSERT_TRUE( levels.AddItem( *scene.GetSceneManager(), *item, meshes, values, 1, items, problem ) && 2 == items.size() );
                items[ 0 ]->setDatablock( datablocks[ 1 ] );
                items[ 1 ]->setDatablock( datablocks[ 2 ] );

                // out and back in, 60 pictures a second: a small part of the pixels changes from one to the next, and there is no hole
                Float32 last = 0.0f, largest = 0.0f, shownLargest = 0.0f, lastShown[ 3 ] = { 1.0f, 0.0f, 0.0f };
                for ( UInt32 frame=0; frame<400; ++frame )
                {
                    const Float32 way = frame < 200 ? (Float32) frame : (Float32) ( 400 - frame );
                    camera.setPosition( 0.0f, 0.0f, 6.0f + way * 0.06f );
                    levels.Update( camera, 1.0f / 60.0f );
                    const Float32 position = levels.GetLevelPosition( 0 );
                    if ( frame > 0 )
                        largest = std::max( largest, fabsf( position - last ) );
                    last = position;
                    scene.Draw();
                    UInt32 counts[ 3 ], empty = 0, mixed = 0;
                    CountPixels( scene.GetPicture(), counts, empty, mixed );
                    const UInt32 all = counts[ 0 ] + counts[ 1 ] + counts[ 2 ];
                    // the square has straight sides: a hole would make it smaller than its width asks for
                    const Float32 width = 2.0f / ( 2.0f * 0.41421356f * ( 6.0f + way * 0.06f ) ) * (Float32) Size;
                    ASSERT_TRUE( all > 0 && 0 == mixed && fabsf( sqrtf( (Float32) all ) - width ) <= 1.01f );
                    for ( UInt32 l=0; l<3; ++l )
                    {
                        const Float32 shown = (Float32) counts[ l ] / (Float32) all;
                        if ( frame > 0 )
                            shownLargest = std::max( shownLargest, fabsf( shown - lastShown[ l ] ) );
                        lastShown[ l ] = shown;
                    }
                    if ( 199 == frame )
                        ASSERT_TRUE( 2 == levels.GetShownLevel( 0 ) );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Level fade tests on " << renderer << ": the fade moves by up to " << largest << " in a picture, and " << shownLargest << " of the pixels change their level" );
                ASSERT_TRUE( largest <= 1.0f / 60.0f / TLevels::DefaultShortestSeconds + 0.001f && shownLargest < 0.09f && 0 == levels.GetShownLevel( 0 ) );

                // a camera that shakes at a change moves the fade as little as itself
                camera.setPosition( 0.0f, 0.0f, 8.0f );
                for ( UInt32 frame=0; frame<60; ++frame )
                    levels.Update( camera, 1.0f / 60.0f );
                Float32 lowest = 3.0f, highest = 0.0f;
                for ( UInt32 frame=0; frame<120; ++frame )
                {
                    camera.setPosition( 0.0f, 0.0f, 8.0f + ( frame & 1 ? 0.01f : -0.01f ) );
                    levels.Update( camera, 1.0f / 60.0f );
                    lowest = std::min( lowest, levels.GetLevelPosition( 0 ) );
                    highest = std::max( highest, levels.GetLevelPosition( 0 ) );
                }
                ASSERT_TRUE( highest - lowest < 0.02f && fabsf( lowest - 0.5f ) < 0.02f );

                // another view shows its level at once, a fast zoom takes the shortest time
                camera.setPosition( 0.0f, 0.0f, 40.0f );
                levels.Update( camera, 1.0f / 60.0f );
                ASSERT_TRUE( 2.0f == levels.GetLevelPosition( 0 ) );
                camera.setPosition( 0.0f, 0.0f, 13.0f );
                levels.Update( camera, 1.0f / 60.0f );
                camera.setPosition( 0.0f, 0.0f, 7.5f );
                levels.Update( camera, 0.0f );
                camera.setPosition( 0.0f, 0.0f, 6.0f );
                UInt32 frames = 0;
                Float32 before = levels.GetLevelPosition( 0 );
                const Float32 start = before;
                while ( levels.GetLevelPosition( 0 ) > 0.0f && frames < 200 )
                {
                    levels.Update( camera, 1.0f / 60.0f );
                    ASSERT_TRUE( before - levels.GetLevelPosition( 0 ) <= 1.0f / 60.0f / TLevels::DefaultShortestSeconds + 0.001f );
                    before = levels.GetLevelPosition( 0 );
                    ++frames;
                }
                ASSERT_TRUE( start > 0.9f && fabsf( (Float32) frames / 60.0f - start * TLevels::DefaultShortestSeconds ) < 0.05f );

                // without a fade the levels change at once
                levels.SetFade( 0.0f, 0.0f );
                camera.setPosition( 0.0f, 0.0f, 7.9f );
                levels.Update( camera, 1.0f / 60.0f );
                ASSERT_TRUE( 0.0f == levels.GetLevelPosition( 0 ) );
                camera.setPosition( 0.0f, 0.0f, 8.1f );
                levels.Update( camera, 1.0f / 60.0f );
                ASSERT_TRUE( 1.0f == levels.GetLevelPosition( 0 ) );
                ASSERT_TRUE( levels.RemoveItem( *item ) && !levels.RemoveItem( *item ) && 0 == levels.GetItemCount() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestWind( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level fade: all levels bend alike in the wind, and none without it" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* const same = MakeColour( 0, Ogre::Vector3::UNIT_X );
                Ogre::Item* const item = scene.AddItem( DatablockNames[ 0 ], Ogre::Vector3::ZERO, 2.0f );
                scene.Draw();
                Ogre::Image2 still = scene.GetPicture();
                hlms->GetGraphPassData().SetTime( 3.0f, 3.0f, 0.016f );
                Ogre::Image2 pictures[ 3 ];
                const Float32 parts[ 3 ] = { 0.0f, 0.5f, 1.0f };
                for ( UInt32 wind=0; wind<2; ++wind )
                {
                    hlms->GetGraphPassData().SetWind( Ogre::Vector3::UNIT_X, (Float32) wind, 1.0f );
                    for ( UInt32 p=0; p<3; ++p )
                    {
                        TLevels levels;
                        TLevels::TMeshVector meshes( 1, item->getMesh() );
                        TLevels::TFloatVector values( 1, GetValue( *item, *scene.GetCamera(), parts[ p ] ) );
                        TLevels::TItemVector items;
                        CORE::CString problem;
                        ASSERT_TRUE( levels.AddItem( *scene.GetSceneManager(), *item, meshes, values, 1, items, problem ) );
                        items[ 0 ]->setDatablock( same );
                        levels.SetSway( 0.2f );
                        levels.Update( *scene.GetCamera(), 0.0f );
                        scene.Draw();
                        pictures[ p ] = scene.GetPicture();
                    }
                    Float32 mean = 0.0f;
                    ASSERT_TRUE( 0.0f == CompareMaterialTestPictures( pictures[ 0 ], pictures[ 1 ], 0, mean ) && 0.0f == CompareMaterialTestPictures( pictures[ 0 ], pictures[ 2 ], 0, mean ) );
                    const Float32 moved = CompareMaterialTestPictures( still, pictures[ 0 ], 5, mean );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Level fade tests on " << renderer << ": wind " << wind << " changes " << moved << " of the pixels" );
                    ASSERT_TRUE( 0 == wind ? 0.0f == moved : moved > 0.01f );
                }
                hlms->GetGraphPassData().SetWind( Ogre::Vector3::UNIT_X, 0.0f, 1.0f );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The levels inside of a mesh become meshes that share its buffers and fade like others, also for many objects */
void
TestSplit( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level fade: the levels inside of a mesh become meshes with its buffers, and hundreds of objects have a fade each" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                MakeColour( 0, Ogre::Vector3::UNIT_X );
                Ogre::Item* const item = scene.AddItem( DatablockNames[ 0 ], Ogre::Vector3::ZERO, 2.0f );
                const Ogre::MeshPtr source = item->getMesh();
                Ogre::MeshManager& manager = Ogre::MeshManager::getSingleton();
                TLevels::TMeshVector meshes;
                TLevels::TFloatVector values;
                ASSERT_TRUE( !TLevels::SplitMesh( source, meshes, values ) && meshes.empty() && !TLevels::SplitMesh( Ogre::MeshPtr(), meshes, values ) );

                Ogre::MeshPtr mesh = manager.createManual( "LevelFadeTestSplit", source->getGroup() );
                Ogre::SubMesh& subMesh = *mesh->createSubMesh();
                subMesh.setMaterialName( source->getSubMesh( 0 )->getMaterialName() );
                for ( UInt32 l=0; l<2; ++l )
                {
                    subMesh.mVao[ Ogre::VpNormal ].push_back( source->getSubMesh( 0 )->mVao[ Ogre::VpNormal ][ 0 ] );
                    subMesh.mVao[ Ogre::VpShadow ].push_back( source->getSubMesh( 0 )->mVao[ Ogre::VpNormal ][ 0 ] );
                }
                mesh->_setBounds( source->getAabb(), false );
                mesh->_setBoundingSphereRadius( source->getBoundingSphereRadius() );
                const Float32 value = GetValue( *item, *scene.GetCamera(), 0.5f );
                // only the reader of mesh files and the generator set the values
                Ogre::Mesh::LodValueArray& lodValues = *const_cast< Ogre::Mesh::LodValueArray* >( mesh->_getLodValueArray() );
                lodValues.resize( 2 );
                lodValues[ 1 ] = -value;
                ASSERT_TRUE( TLevels::SplitMesh( mesh, meshes, values ) && 2 == meshes.size() && 2 == values.size() );
                ASSERT_TRUE( value == values[ 1 ] && 1 == meshes[ 1 ]->getNumLodLevels() && meshes[ 0 ] != meshes[ 1 ] );
                ASSERT_TRUE( meshes[ 1 ]->getSubMesh( 0 )->mVao[ Ogre::VpNormal ][ 0 ] == subMesh.mVao[ Ogre::VpNormal ][ 1 ] );
                const TLevels::TMeshVector first( meshes );
                ASSERT_TRUE( TLevels::SplitMesh( mesh, meshes, values ) && first[ 0 ] == meshes[ 0 ] && first[ 1 ] == meshes[ 1 ] );

                const UInt32 count = 300, records = hlms->GetObjectData().GetCount();
                TLevels levels;
                TLevels::TItemVector objects;
                for ( UInt32 i=0; i<count; ++i )
                {
                    Ogre::Item* const object = scene.GetSceneManager()->createItem( meshes[ 0 ] );
                    Ogre::SceneNode* const node = scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode();
                    node->setScale( item->getParentNode()->getScale() );
                    node->attachObject( object );
                    object->setDatablock( item->getSubItem( 0 )->getDatablock() );
                    objects.push_back( object );
                    TLevels::TItemVector items;
                    CORE::CString problem;
                    ASSERT_TRUE( levels.AddItem( *scene.GetSceneManager(), *object, TLevels::TMeshVector( 1, meshes[ 1 ] ), TLevels::TFloatVector( 1, value ), 0, items, problem ) );
                }
                // a frame gives the objects their size in the world
                scene.Draw();
                levels.Update( *scene.GetCamera(), 0.0f );
                ASSERT_TRUE( records + 2 * count == hlms->GetObjectData().GetCount() );
                for ( UInt32 i=0; i<count; ++i )
                    ASSERT_TRUE( fabsf( levels.GetLevelPosition( i ) - 0.5f ) < 0.01f );
                scene.Draw();
                levels.Clear();
                ASSERT_TRUE( records == hlms->GetObjectData().GetCount() );
                for ( UInt32 i=0; i<count; ++i )
                {
                    objects[ i ]->detachFromParent();
                    scene.GetSceneManager()->destroyItem( objects[ i ] );
                }
                meshes.clear();
                TLevels::ReleaseSplitMeshes( mesh );
                ASSERT_TRUE( !manager.getResourceByName( first[ 1 ]->getName(), mesh->getGroup() ) && 2 == subMesh.mVao[ Ogre::VpNormal ].size() );
                // the buffers are those of the square of the scene
                subMesh.mVao[ Ogre::VpNormal ].clear();
                subMesh.mVao[ Ogre::VpShadow ].clear();
                manager.remove( mesh );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestLevelFadeOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestPattern( renderer );
    TestMotion( renderer );
    TestWind( renderer );
    TestSplit( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextLevelFadeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.LevelFade" );
    RunOnMaterialTestRenderers( "Level fade tests", TestLevelFadeOnRenderer );
}

/*-------------------------------------------------------------------------*/
