/*
 *  pluginglueOGRENEXT_TestApp: tests of the light between the surfaces of a scene without baked light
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
#include <Animation/OgreBone.h>
#include <Animation/OgreSkeletonInstance.h>
#include <OgreCamera.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreLight.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreOldBone.h>
#include <OgreOldSkeletonManager.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreSkeleton.h>
#include <OgreSubMesh.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextImpostorMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#include "pluginglueOGRENEXT_COgreNextInstanceField.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextIndirectLight.h"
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
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Indirect light tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook        TLook;
typedef PLUGINGLUE::OGRENEXT::COgreNextIndirectLight    TIndirect;
typedef MATERIAL::CSceneLookDefinition                  TDefinition;
typedef Ogre::Vector3                                   TVector;

const Float32 WallAlbedo = 0.8f;
const Float32 FloorAlbedo = 0.5f;
/** the part of the light from all sides that the diffuse BRDF of the PBS returns at a roughness of 1 */
const Float32 DiffuseOfRough = 0.686f;

/*-------------------------------------------------------------------------*/

Float32
Linear( const CLookTestScene& test, Ogre::Real x, Ogre::Real y )
{GUCEF_TRACE;

    return MATH::SrgbToLinear< Float32 >( (Float32) test.Byte( x, y, 0 ) / 255.0f );
}

/*-------------------------------------------------------------------------*/

/** A square of 4 x 4 at z = 0 that faces the camera and a wall of the same size on its left edge, at x = -2 with z from 0 to 4 */
void
AddRoom( CLookTestScene& test )
{GUCEF_TRACE;

    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectFloor", TVector( FloorAlbedo ) )->setSpecular( TVector::ZERO );
    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectWall", TVector( WallAlbedo ) )->setSpecular( TVector::ZERO );
    test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectFloor", TVector::ZERO, 4.0f );
    test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectWall", TVector( -2.0f, 0.0f, 2.0f ), 4.0f )->getParentNode()->yaw( Ogre::Degree( 90.0f ) );
}

/*-------------------------------------------------------------------------*/

/** What the square shows at ( x, 0 ) of the light that the wall throws back, once: of a directional light along -x with the power pi, or of a point light at
 *  ( 0, 0, 2 ) with the power pi and the quadratic attenuation 'quadratic' when that is above 0 */
Float32
GetBounce( Float32 x, Float32 quadratic )
{GUCEF_TRACE;

    const UInt32 count = 64;
    const Float32 step = 4.0f / count, distance = x + 2.0f;
    Float32 sum = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
    {
        for ( UInt32 j=0; j<count; ++j )
        {
            const Float32 y = ( i + 0.5f ) * step - 2.0f, z = ( j + 0.5f ) * step;
            Float32 light = 1.0f;
            if ( quadratic > 0.0f )
            {
                const Float32 squared = 4.0f + y * y + ( z - 2.0f ) * ( z - 2.0f );
                light = 2.0f / sqrtf( squared ) / ( 0.5f + quadratic * squared );
            }
            const Float32 squared = distance * distance + y * y + z * z;
            sum += light * WallAlbedo * distance * z / ( squared * squared * Ogre::Math::PI ) * step * step;
        }
    }
    return sum * FloorAlbedo * DiffuseOfRough;
}

/*-------------------------------------------------------------------------*/

bool
IsNear( const char* what, Float32 value, Float32 expected, Float32 tolerance )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests: " << what << " is " << value << ", expected " << expected << " within " << tolerance );
    return fabsf( value - expected ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

void
Prepare( CLookTestScene& test )
{GUCEF_TRACE;

    test.look.Enable( TLook::FEATURE_TONEMAP, false );
    test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, true );
    test.look.GetIndirectLight().SetResolution( 64, 8 );
}

/*-------------------------------------------------------------------------*/

/** Draws until the tables of the BRDF that stream in are there */
void
DrawFirst( CLookTestScene& test )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        test.Draw();
}

/*-------------------------------------------------------------------------*/

void
TestBounce( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: a lit wall lights the surface beside it as calculated, with probes and with cones, and not without the setting" )
        try
        {
            CMaterialTestPbs::Register( true );
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                CLookTestScene test;
                AddRoom( test );
                test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                TDefinition definition;
                definition.indirectLighting = 0 == pass ? TDefinition::INDIRECTLIGHTING_AUTOMATIC : TDefinition::INDIRECTLIGHTING_VOXEL;
                ASSERT_TRUE( test.Create( definition ) );
                DrawFirst( test );
                TIndirect& indirect = test.look.GetIndirectLight();
                ASSERT_TRUE( ( 0 == pass ? TIndirect::KIND_FIELD : TIndirect::KIND_VOXEL ) == indirect.GetKind() );
                ASSERT_TRUE( indirect.IsReady() && 2 == indirect.GetItemCount() && indirect.GetSize() >= 4.0f && indirect.GetSize() < 4.6f );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << " with " << ( 0 == pass ? "probes" : "cones" ) );
                bool isNear = true;
                Float32 previous = 1.0f;
                for ( Float32 x=-1.2f; x<1.5f; x+=0.8f )
                {
                    const Float32 value = Linear( test, x, 0.0f ), expected = GetBounce( x, 0.0f );
                    isNear = IsNear( "the light of the wall", value, expected, 0.35f * expected + 0.01f ) && value < previous && isNear;
                    previous = value;
                }
                ASSERT_TRUE( isNear );
                for ( UInt32 i=0; i<3; ++i )
                    test.Draw( 2.0f );
                ASSERT_TRUE( 1 == indirect.GetVoxelizeCount() && 1 == indirect.GetLightCount() );

                // the scene has baked light, then the switch is off
                if ( 0 == pass )
                {
                    test.look.SetBakedLight( true );
                    test.Draw();
                    ASSERT_TRUE( TIndirect::KIND_NONE == indirect.GetKind() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                    test.look.SetBakedLight( false );
                    test.Draw();
                    ASSERT_TRUE( TIndirect::KIND_FIELD == indirect.GetKind() && 0 < test.Byte( 0.0f, 0.0f, 0 ) );
                }
                test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, false );
                test.Draw();
                ASSERT_TRUE( TIndirect::KIND_NONE == indirect.GetKind() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestFollows( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: it follows the lights and the objects, and a scene beyond the range has its light round the camera" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CLookTestScene test;
                AddRoom( test );
                Ogre::Light* light = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                DrawFirst( test );
                TIndirect& indirect = test.look.GetIndirectLight();
                const Float32 bright = Linear( test, 0.0f, 0.0f );
                // half the light, then none
                light->setPowerScale( 0.5f * Ogre::Math::PI );
                test.Draw();
                test.Draw();
                ASSERT_TRUE( 2 == indirect.GetLightCount() && 1 == indirect.GetVoxelizeCount() && bright > 0.01f );
                ASSERT_TRUE( IsNear( "half the light", Linear( test, 0.0f, 0.0f ), 0.5f * bright, 0.1f * bright ) );
                light->setVisible( false );
                test.Draw();
                test.Draw();
                ASSERT_TRUE( 3 == indirect.GetLightCount() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                // a lamp in the room is an Item more, whose light is that of its material
                test.AddLamp( TVector( 4.0f ), 0.0f, 0.0f, 0.3f )->getParentNode()->setPosition( 1.5f, 1.8f, 1.0f );
                test.Draw( 2.0f );
                ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() && 3 == indirect.GetItemCount() );
                test.look.InvalidateIndirectLight();
                test.Draw();
                ASSERT_TRUE( 3 == indirect.GetVoxelizeCount() );
            }
            {
                CLookTestScene test;
                AddRoom( test );
                test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                test.look.GetIndirectLight().SetRange( 1.0f );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                test.Draw();
                // the camera is at z = 6: nothing is within 1 of it
                ASSERT_TRUE( !test.look.GetIndirectLight().IsReady() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                test.scene.GetCamera()->setPosition( 0.0f, 0.0f, 0.9f );
                test.Draw( 2.0f );
                ASSERT_TRUE( 2 == test.look.GetIndirectLight().GetVoxelizeCount() + 1 && fabsf( test.look.GetIndirectLight().GetSize() - 2.0f ) < 0.001f );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestFollowsItems( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: an object that moves is taken out of the voxels and gives its light again where it rests, unless that is off" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            AddRoom( test );
            Ogre::SceneManager* sceneManager = test.scene.GetSceneManager();
            Ogre::Node* wall = GUCEF_NULL;
            Ogre::SceneManager::MovableObjectIterator i = sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
            while ( i.hasMoreElements() )
            {
                Ogre::Node* node = i.getNext()->getParentNode();
                wall = GUCEF_NULL != node && node->getPosition().x < -1.0f ? node : wall;
            }
            ASSERT_TRUE( GUCEF_NULL != wall );
            test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
            Prepare( test );
            ASSERT_TRUE( test.Create( TDefinition() ) );
            DrawFirst( test );
            TIndirect& indirect = test.look.GetIndirectLight();
            const Float32 bright = Linear( test, -1.0f, 0.0f );
            ASSERT_TRUE( bright > 0.01f && 1 == indirect.GetVoxelizeCount() && 2 == indirect.GetItemCount() );

            // less than half a voxel is no move
            wall->setPosition( -2.01f, 0.0f, 2.0f );
            test.Draw( 2.0f );
            test.Draw( 2.0f );
            ASSERT_TRUE( 1 == indirect.GetVoxelizeCount() );

            // put elsewhere at once: the second look finds it at rest
            wall->setPosition( -3.0f, 0.0f, 2.0f );
            test.Draw( 2.0f );
            ASSERT_TRUE( 1 == indirect.GetVoxelizeCount() );
            test.Draw( 2.0f );
            ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() && 2 == indirect.GetItemCount() );
            test.Draw( 2.0f );
            const Float32 farther = Linear( test, -1.0f, 0.0f );
            ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() && farther < 0.8f * bright && farther > 0.0f );

            // while it moves there is no wall in the voxels, and they are not made for each step
            for ( UInt32 s=1; s<5; ++s )
            {
                wall->setPosition( -3.0f + s * 0.2f, 0.0f, 2.0f );
                test.Draw( 2.0f );
            }
            ASSERT_TRUE( 3 == indirect.GetVoxelizeCount() && 1 == indirect.GetItemCount() );
            ASSERT_TRUE( Linear( test, -1.0f, 0.0f ) < 0.1f * bright );
            wall->setPosition( -2.0f, 0.0f, 2.0f );
            for ( UInt32 s=0; s<3; ++s )
                test.Draw( 2.0f );
            ASSERT_TRUE( 4 == indirect.GetVoxelizeCount() && 2 == indirect.GetItemCount() );
            ASSERT_TRUE( IsNear( "the light of the wall that is back", Linear( test, -1.0f, 0.0f ), bright, 0.05f * bright ) );

            indirect.SetFollowItems( false );
            test.Draw();
            const UInt32 count = indirect.GetVoxelizeCount();
            wall->setPosition( -3.0f, 0.0f, 2.0f );
            for ( UInt32 s=0; s<3; ++s )
                test.Draw( 2.0f );
            ASSERT_TRUE( count == indirect.GetVoxelizeCount() );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestAttenuation( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: the light of a point light in the voxels fades with the distance as on the surfaces" )
        try
        {
            CMaterialTestPbs::Register( true );
            const Float32 quadratics[ 2 ] = { 0.25f, 1.0f };
            for ( UInt32 i=0; i<2; ++i )
            {
                CLookTestScene test;
                AddRoom( test );
                Ogre::Light* light = test.scene.AddLight( Ogre::Light::LT_POINT, TVector( 0.0f, 0.0f, 2.0f ), TVector( 0.0f, 0.0f, -1.0f ), 2.0f * Ogre::Math::PI );
                light->setAttenuation( 100.0f, 1.0f, 0.0f, quadratics[ i ] );
                Prepare( test );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                DrawFirst( test );
                const Float32 with = Linear( test, -1.0f, 0.0f );
                test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, false );
                test.Draw();
                const Float32 bounce = 2.0f * GetBounce( -1.0f, quadratics[ i ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << " with the attenuation " << quadratics[ i ] );
                ASSERT_TRUE( IsNear( "the light of the wall", with - Linear( test, -1.0f, 0.0f ), bounce, 0.4f * bounce + 0.01f ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestReflection( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: a mirror shows the lit wall in the voxels with the light that the wall throws back" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            AddRoom( test );
            test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
            Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectMirror", TVector::ZERO );
            mirror->setSpecular( TVector( 1.0f, 1.0f, 1.0f ) );
            mirror->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), false );
            mirror->setRoughness( 0.05f );
            // the ray of the camera goes on along -x, to the middle of the wall
            test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectMirror", TVector( 1.0f, 0.0f, 1.0f ), 1.0f )->getParentNode()->yaw( Ogre::Degree( -45.0f ) );
            Prepare( test );
            TDefinition definition;
            definition.indirectLighting = TDefinition::INDIRECTLIGHTING_VOXEL;
            ASSERT_TRUE( test.Create( definition ) );
            DrawFirst( test );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << ": the mirror" );
            // x = 1 at z = 1 is at 6 / 5 of it at z = 0
            ASSERT_TRUE( IsNear( "the light of the wall in the mirror", Linear( test, 1.2f, 0.0f ), WallAlbedo, 0.15f * WallAlbedo ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The same square of 1 x 1 as the Items of the scene, whose vertices hang on the second of two bones */
Ogre::MeshPtr
MakeSkinnedPlane( void )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    const Ogre::String name( "pluginglueOGRENEXT_TestApp/IndirectSkinned" );
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( name, group );
    if ( mesh )
        return mesh;
    Ogre::v1::MeshPtr old = Ogre::v1::MeshManager::getSingleton().createPlane( name + "_v1", group, Ogre::Plane( TVector::UNIT_Z, 0.0f ), 1.0f, 1.0f );
    Ogre::v1::SkeletonPtr skeleton = Ogre::v1::OldSkeletonManager::getSingleton().create( name + ".skeleton", group, true );
    skeleton->createBone( "root", 0 )->addChild( skeleton->createBone( "arm", 1 ) );
    skeleton->setBindingPose();
    old->_notifySkeleton( skeleton );
    for ( UInt32 v=0; v<4; ++v )
    {
        Ogre::v1::VertexBoneAssignment assignment;
        assignment.vertexIndex = v;
        assignment.boneIndex = 1;
        assignment.weight = 1.0f;
        if ( old->getSubMesh( 0 )->useSharedVertices )
            old->addBoneAssignment( assignment );
        else
            old->getSubMesh( 0 )->addBoneAssignment( assignment );
    }
    old->_updateCompiledBoneAssignments();
    mesh = Ogre::MeshManager::getSingleton().createByImportingV1( name, group, old.get(), true, true, true );
    mesh->load();
    // where the bone moves it
    mesh->_setBounds( Ogre::Aabb( TVector( 1.0f, 0.0f, 0.0f ), TVector( 0.5f, 0.5f, 0.01f ) ), false );
    return mesh;
}

/*-------------------------------------------------------------------------*/

enum ESurfaceKind
{
    SURFACEKIND_ITEM = 0,
    SURFACEKIND_SKINNED,
    SURFACEKIND_FIELD,
    SURFACEKIND_IMPOSTOR
};

/** A square of 4 x 4 that faces along +z, or +x for the wall */
Ogre::Item*
AddSurface( CLookTestScene& test, PLUGINGLUE::OGRENEXT::COgreNextInstanceField& field, ESurfaceKind kind, const char* datablock, const TVector& position, const Ogre::Quaternion& turn )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = test.scene.GetSceneManager();
    if ( SURFACEKIND_FIELD == kind )
    {
        Ogre::Item* pattern = test.scene.AddItem( datablock, position, 4.0f );
        PLUGINGLUE::OGRENEXT::COgreNextInstanceField::TMatrixVector transforms( 1 );
        transforms[ 0 ].makeTransform( position, TVector( 4.0f ), turn );
        PLUGINGLUE::OGRENEXT::COgreNextInstanceField::TDatablockVector datablocks( 1, pattern->getSubItem( 0 )->getDatablock() );
        // one that is far smaller than a voxel
        transforms.push_back( transforms[ 0 ] );
        transforms[ 1 ].makeTransform( TVector( 1.0f, 1.0f, 1.0f ), TVector( 0.01f ), turn );
        CORE::CString problem;
        ASSERT_TRUE( field.Add( *sceneManager, pattern->getMesh(), datablocks, transforms, false, 0.0f, 0, problem ) );
        sceneManager->destroyItem( pattern );
        return GUCEF_NULL;
    }
    if ( SURFACEKIND_SKINNED == kind )
    {
        // the bone moves the square by its edge to the place
        Ogre::Item* item = sceneManager->createItem( MakeSkinnedPlane() );
        item->setDatablock( datablock );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->setOrientation( turn );
        node->setPosition( position - turn * TVector( 4.0f, 0.0f, 0.0f ) );
        node->setScale( 4.0f, 4.0f, 4.0f );
        node->attachObject( item );
        Ogre::Bone* arm = item->getSkeletonInstance()->getBone( "arm" );
        arm->setPosition( TVector( 1.0f, 0.0f, 0.0f ) );
        item->getSkeletonInstance()->setManualBone( arm, true );
        return item;
    }
    Ogre::Item* item = test.scene.AddItem( datablock, position, 4.0f );
    item->getParentNode()->setOrientation( turn );
    return item;
}

/*-------------------------------------------------------------------------*/

void
TestSurfaceKinds( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: skinned objects, instances and impostors have it as Items do and throw it back too, an impostor without a body does not, and a skinned object that leaves takes its light along" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            const char* const floor = "pluginglueOGRENEXT_TestApp/IndirectFloor";
            const char* const wall = "pluginglueOGRENEXT_TestApp/IndirectWall";
            const char* const picture = "pluginglueOGRENEXT_TestApp/IndirectImpostor";
            const char* const names[] = { "items", "a skinned wall", "a wall of instances", "a skinned floor", "a floor of instances", "the picture of a floor", "the picture of a wall" };
            const ESurfaceKind walls[] = { SURFACEKIND_ITEM, SURFACEKIND_SKINNED, SURFACEKIND_FIELD, SURFACEKIND_ITEM, SURFACEKIND_ITEM, SURFACEKIND_ITEM, SURFACEKIND_IMPOSTOR };
            const ESurfaceKind floors[] = { SURFACEKIND_ITEM, SURFACEKIND_ITEM, SURFACEKIND_ITEM, SURFACEKIND_SKINNED, SURFACEKIND_FIELD, SURFACEKIND_IMPOSTOR, SURFACEKIND_ITEM };
            CContentGroup group;
            // a flat surface with the albedo of the floor that faces along +z, from everywhere
            const Float32 grey = MATH::LinearToSrgb< Float32 >( FloorAlbedo );
            group.AddPage( "flat_colour.oitd", 64, Ogre::ColourValue( grey, grey, grey, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            // a picture turns to the camera and would cover the floor that is measured: that of the wall has no texel that shows
            group.AddPage( "clear_colour.oitd", 64, Ogre::ColourValue( grey, grey, grey, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            group.AddPage( "flat_normal.oitd", 64, Ogre::ColourValue( 0.5f, 0.5f, 1.0f, 0.5f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                Float32 ofItems[ 2 ] = { 0.0f, 0.0f };
                for ( UInt32 variant=0; variant<7; ++variant )
                {
                    CLookTestScene test;
                    PLUGINGLUE::OGRENEXT::COgreNextInstanceField field;
                    AddRoom( test );
                    test.scene.GetSceneManager()->destroyAllItems();
                    test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                    // black, at the corner on the other side: the cube is the same without a floor
                    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectBlack", TVector::ZERO )->setSpecular( TVector::ZERO );
                    test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectBlack", TVector( 1.9f, -1.9f, 0.05f ), 0.2f );
                    Ogre::Item* wallItem = SURFACEKIND_IMPOSTOR == walls[ variant ] ? GUCEF_NULL : AddSurface( test, field, walls[ variant ], wall, TVector( -2.0f, 0.0f, 2.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Y ) );
                    const bool isWallPicture = SURFACEKIND_IMPOSTOR == walls[ variant ];
                    if ( isWallPicture || SURFACEKIND_IMPOSTOR == floors[ variant ] )
                    {
                        Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( picture, TVector::UNIT_SCALE );
                        datablock->setSpecular( TVector::ZERO );
                        SFX::CImpostorDefinition definition;
                        definition.SetName( "flat" );
                        definition.SetMapping( SFX::CImpostorMath::MAPPING_OCTAHEDRAL );
                        definition.SetFramesPerSide( 4 );
                        definition.SetAtlasSize( 64 );
                        definition.SetCentre( SFX::CImpostorMath::TVector3( 0.0f, 0.0f, 0.0f ) );
                        definition.SetRadius( 0.5f );
                        definition.SetAlphaCutoff( 0.5f );
                        definition.SetAlbedoAlphaTexture( isWallPicture ? "clear_colour.oitd" : "flat_colour.oitd" );
                        definition.SetNormalDepthTexture( "flat_normal.oitd" );
                        // the two sides of a flat body are in voxels of their own
                        if ( isWallPicture )
                            definition.SetBody( SFX::CImpostorMath::TVector3( 0.0f, 0.0f, 0.0f ), SFX::CImpostorMath::TVector3( 0.5f, 0.5f, 0.0f ), SFX::CImpostorMath::TVector3( WallAlbedo, WallAlbedo, WallAlbedo ) );
                        CORE::CString problem;
                        ASSERT_TRUE( PLUGINGLUE::OGRENEXT::COgreNextImpostorMaterial::Apply( *hlms, *datablock, definition, CContentGroup::GetName(), problem ) );
                        Ogre::Item* item = test.scene.AddItem( picture, isWallPicture ? TVector( -2.0f, 0.0f, 2.0f ) : TVector::ZERO, 4.0f );
                        if ( isWallPicture )
                            item->getParentNode()->yaw( Ogre::Degree( 90.0f ) );
                        else
                            item->setLocalAabb( Ogre::Aabb( TVector::ZERO, TVector( 0.5f ) ) );
                    }
                    if ( SURFACEKIND_IMPOSTOR != floors[ variant ] )
                        AddSurface( test, field, floors[ variant ], floor, TVector::ZERO, Ogre::Quaternion::IDENTITY );
                    Prepare( test );
                    TDefinition definition;
                    definition.indirectLighting = 0 == pass ? TDefinition::INDIRECTLIGHTING_FIELD : TDefinition::INDIRECTLIGHTING_VOXEL;
                    ASSERT_TRUE( test.Create( definition ) );
                    DrawFirst( test );
                    TIndirect& indirect = test.look.GetIndirectLight();
                    ASSERT_TRUE( indirect.IsReady() && ( 5 == variant ? 2u : 3u ) == indirect.GetItemCount() );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << " with " << ( 0 == pass ? "probes" : "cones" ) << ": " << names[ variant ] );
                    for ( UInt32 p=0; p<2; ++p )
                    {
                        const Float32 x = 0 == p ? -1.2f : -0.4f, value = Linear( test, x, 0.0f );
                        if ( 0 == variant )
                            ofItems[ p ] = value;
                        // the voxels do not have the picture of the floor: the probes miss what it throws back to the wall, and no voxels
                        // of the floor are in the way of the cones, which come closer to the calculated light then
                        if ( 5 == variant && 1 == pass )
                        {
                            ASSERT_TRUE( IsNear( "the light of the wall", value, GetBounce( x, 0.0f ), 0.1f * GetBounce( x, 0.0f ) + 0.002f ) );
                            continue;
                        }
                        // the body of the picture is a box with a dark side at the back, which wide cones have a part of
                        const Float32 margin = variant < 5 ? 0.0f : ( 6 == variant && 1 == pass ? 0.25f : 0.08f );
                        ASSERT_TRUE( IsNear( "the light of the wall", value, 0 == variant ? GetBounce( x, 0.0f ) : ofItems[ p ], 0 == variant ? 0.35f * GetBounce( x, 0.0f ) + 0.01f : margin * ofItems[ p ] + 0.002f ) );
                    }
                    if ( 1 == variant )
                    {
                        // it stays with small moves, and is taken out when it goes, until all is made again
                        wallItem->getParentNode()->translate( 0.0f, 0.0f, 0.1f );
                        test.Draw( 2.0f );
                        ASSERT_TRUE( 1 == indirect.GetVoxelizeCount() );
                        wallItem->getParentNode()->translate( 0.0f, 20.0f, 0.0f );
                        test.Draw( 2.0f );
                        ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() && 2 == indirect.GetItemCount() && 0 == test.Byte( -1.2f, 0.0f, 0 ) );
                        wallItem->getParentNode()->translate( 0.0f, -20.0f, -0.1f );
                        test.Draw( 2.0f );
                        ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() );
                        test.look.InvalidateIndirectLight();
                        test.Draw();
                        ASSERT_TRUE( 3 == indirect.GetVoxelizeCount() && 3 == indirect.GetItemCount() && IsNear( "the wall that is back", Linear( test, -1.2f, 0.0f ), ofItems[ 0 ], 0.002f ) );
                        indirect.SetSkinnedItems( false );
                        test.Draw();
                        ASSERT_TRUE( 2 == indirect.GetItemCount() && 0 == test.Byte( -1.2f, 0.0f, 0 ) );
                    }
                    if ( 2 == variant )
                    {
                        indirect.SetInstanceLimit( 0 );
                        test.Draw();
                        ASSERT_TRUE( 2 == indirect.GetItemCount() && 0 == test.Byte( -1.2f, 0.0f, 0 ) );
                    }
                }
            }
            {
                // many instances: the voxels are made in parts, the limit keeps the largest
                CLookTestScene test;
                PLUGINGLUE::OGRENEXT::COgreNextInstanceField field;
                AddRoom( test );
                test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Ogre::Item* pattern = test.scene.AddItem( wall, TVector::ZERO, 1.0f );
                PLUGINGLUE::OGRENEXT::COgreNextInstanceField::TMatrixVector transforms( 100 );
                for ( UInt32 i=0; i<100; ++i )
                    transforms[ i ].makeTransform( TVector( 0.0f, -1.8f + 0.4f * (Ogre::Real) ( i / 10 ), 0.2f + 0.4f * (Ogre::Real) ( i % 10 ) ) + TVector( -1.99f, 0.0f, 0.0f ), TVector( 55 == i ? 0.39f : 0.4f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Y ) );
                PLUGINGLUE::OGRENEXT::COgreNextInstanceField::TDatablockVector datablocks( 1, pattern->getSubItem( 0 )->getDatablock() );
                CORE::CString problem;
                ASSERT_TRUE( field.Add( *test.scene.GetSceneManager(), pattern->getMesh(), datablocks, transforms, false, 0.0f, 0, problem ) );
                test.scene.GetSceneManager()->destroyItem( pattern );
                Ogre::SceneManager::MovableObjectIterator i = test.scene.GetSceneManager()->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
                while ( i.hasMoreElements() )
                {
                    Ogre::Item* item = static_cast< Ogre::Item* >( i.getNext() );
                    item->setVisible( item->getParentNode()->getPosition().x > -1.0f );
                }
                Prepare( test );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                DrawFirst( test );
                TIndirect& indirect = test.look.GetIndirectLight();
                ASSERT_TRUE( 101 == indirect.GetItemCount() );
                ASSERT_TRUE( IsNear( "the light of a wall of 100 instances", Linear( test, -0.4f, 0.0f ), GetBounce( -0.4f, 0.0f ), 0.35f * GetBounce( -0.4f, 0.0f ) + 0.01f ) );
                indirect.SetInstanceLimit( 99 );
                test.Draw();
                ASSERT_TRUE( 100 == indirect.GetItemCount() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSetting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: the setting of the definition is written and read, and an unknown kind is refused" )
        try
        {
            for ( UInt32 i=0; i<=(UInt32) TDefinition::INDIRECTLIGHTING_NONE; ++i )
            {
                TDefinition definition, read;
                definition.indirectLighting = (TDefinition::EIndirectLighting) i;
                ASSERT_TRUE( ( 0 == i ) == definition.IsEmpty() );
                CORE::CDataNode document;
                ASSERT_TRUE( definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
                ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) && definition.indirectLighting == read.indirectLighting );
                const TDefinition copy( read );
                TDefinition assigned;
                assigned = copy;
                ASSERT_TRUE( assigned.indirectLighting == definition.indirectLighting );
            }
            TDefinition definition;
            CORE::CString problem;
            definition.indirectLighting = (TDefinition::EIndirectLighting) 77;
            ASSERT_TRUE( !definition.Validate( problem ) && !problem.IsNULLOrEmpty() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestIndirectLightOnRenderer( const char* renderer )
{GUCEF_TRACE;

    if ( TIndirect::LacksReadWriteTextures() )
    {
        GUCEF_TESTFW_TESTCASE( "Indirect light: the voxels and the probes of the light need read and write access to textures of all formats" )
            GUCEF_TESTFW_SKIP( "the render system has read and write access to textures of one channel of 32 bits only" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    TestBounce( renderer );
    TestFollows( renderer );
    TestFollowsItems( renderer );
    TestAttenuation( renderer );
    TestReflection( renderer );
    TestSurfaceKinds( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextIndirectLightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.IndirectLight" );
    TestSetting();
    RunOnMaterialTestRenderers( "Indirect light tests", TestIndirectLightOnRenderer );
}

/*-------------------------------------------------------------------------*/
