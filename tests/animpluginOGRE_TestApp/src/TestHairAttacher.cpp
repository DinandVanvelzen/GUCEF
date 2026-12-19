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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

#include "TestOgreAnimSupport.h"
#include "TestAttachmentData.h"
#include "TestHairAttacher.h"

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

typedef CHairStrandsDefinition::SContent TContent;
typedef CHairStrandsDefinition::SGroup TGroup;

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabsf( a - b ) <= tolerance;
}

bool
NearPoint( const COgreHairAttacher::SGroupStrands& group, UInt32 point, Float32 x, Float32 y, Float32 z )
{
    return Near( group.points[ point * 3 ], x ) && Near( group.points[ point * 3 + 1 ], y ) && Near( group.points[ point * 3 + 2 ], z );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHairAttacherTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HairAttacher: the levels keep the strands and points of the uniform rule, the data of the kept strands follows the joints of the skin" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "hairEntity", CreatureMeshName, CreatureGroup );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( entity );
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *entity->getMesh()->getSkeleton() );
        ASSERT_TRUE( !skeleton.IsNULL() );
        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, skeleton ) );

        CHairStrandsDefinition definition;
        // the cooked document has the name of the mesh, without the extension of its file
        const CORE::CString meshFile = entity->getMesh()->getName().c_str();
        ASSERT_TRUE( meshFile.EndsWith( ".mesh" ) );
        definition.SetContent( MakeBoundGroom( meshFile.SubstrFromRange( 0, meshFile.Length() - 5 ) ) );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );

        // the bind pose: Hip moves 0.5 up and 0.25 forward, Head 0.2 further up in the local frame of its parent
        CPose local;
        skeleton->GetBindPose( local );
        local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.5f, 0.25f ) );
        const Int32 head = skeleton->FindBone( "Head" );
        ASSERT_TRUE( head >= 0 );
        const MATH::TFloat32Vector3D headBind = local.GetTranslation( (UInt32) head );
        local.SetTranslation( (UInt32) head, headBind + MATH::TFloat32Vector3D( 0.0f, 0.2f, 0.0f ) );
        ASSERT_TRUE( animated.ApplyPose( local ) );

        COgreHairAttacher hair;
        ASSERT_FALSE( hair.IsBound() );
        ASSERT_TRUE( hair.Bind( *entity, definition, problem ) );
        ASSERT_TRUE( hair.IsBound() && 3 == hair.GetLodCount() && 0 == hair.GetSelectedLod() && 2 == hair.GetGroupCount() );

        // level 0: the 5 drawn strands of the front (the guide is not drawn) of 4 points, the 2 strands of the back of 3 points
        UInt32 revision = hair.GetRevision();
        ASSERT_TRUE( hair.Update() && hair.GetRevision() != revision );
        const COgreHairAttacher::SGroupStrands& front = hair.GetGroup( 0 );
        const COgreHairAttacher::SGroupStrands& back = hair.GetGroup( 1 );
        ASSERT_TRUE( "front" == front.name && "frontMaterial" == front.material && "backMaterial" == back.material );
        ASSERT_TRUE( 5 == front.sourceStrand.size() && 20 == front.points.size() / 3 && 20 == front.widths.size() && front.colours.empty() );
        const UInt32 drawn[ 5 ] = { 0, 1, 3, 4, 5 };
        for ( UInt32 k=0; k<5; ++k )
            ASSERT_TRUE( drawn[ k ] == front.sourceStrand[ k ] && 4 * k == front.strandFirstPoint[ k ] && 4 == front.strandPointCount[ k ] );
        ASSERT_TRUE( 2 == back.sourceStrand.size() && 6 == back.points.size() / 3 && 7 == hair.GetStrandCount() && 26 == hair.GetPointCount() );
        // the first point of the first strand: ( 0, 1, 0 ) of the joint Head, which moved by ( 0, 0.7, 0.25 ); the strand 3 is the third kept: ( 0.3, 1 + 0.1 i, 0 ) the same
        ASSERT_TRUE( NearPoint( front, 0, 0.0f, 1.7f, 0.25f ) && NearPoint( front, 3, 0.0f, 2.0f, 0.25f ) );
        ASSERT_TRUE( NearPoint( front, 8, 0.3f, 1.7f, 0.25f ) && NearPoint( front, 11, 0.3f, 2.0f, 0.25f ) );
        // the back: 0.25 of the move of Head ( 0, 0.7, 0.25 ) and 0.75 of the move of Tail1 ( 0, 0.5, 0.25 ) is ( 0, 0.55, 0.25 )
        ASSERT_TRUE( NearPoint( back, 0, 0.0f, 1.55f, 0.75f ) && NearPoint( back, 2, 0.0f, 1.75f, 0.75f ) && NearPoint( back, 3, 0.1f, 1.55f, 0.75f ) );
        // widths: the group width 0.01 scaled from 1 at the root to 0.5 at the tip along the strand
        ASSERT_TRUE( Near( front.widths[ 0 ], 0.01f ) && Near( front.widths[ 1 ], 0.01f * ( 1.0f - 0.5f / 3.0f ) ) && Near( front.widths[ 3 ], 0.005f ) );
        ASSERT_TRUE( 10 == front.rootUVs.size() && Near( front.rootUVs[ 6 ], 4.0f ) && Near( front.rootUVs[ 7 ], 4.5f ) );

        // level 1: 3 of the 5 drawn strands at positions floor( j * 5 / 3 ) = 0 1 3 of the drawn list, which are the strands 0 1 4; of the 4 points the root and the tip stay
        ASSERT_TRUE( hair.SelectLod( 1 ) && 1 == hair.GetSelectedLod() );
        ASSERT_TRUE( 3 == front.sourceStrand.size() && 0 == front.sourceStrand[ 0 ] && 1 == front.sourceStrand[ 1 ] && 4 == front.sourceStrand[ 2 ] );
        ASSERT_TRUE( 6 == front.points.size() / 3 && 2 == front.strandPointCount[ 0 ] && 2 == front.strandFirstPoint[ 1 ] && 4 == front.strandFirstPoint[ 2 ] );
        // strand 1 keeps its points 0 and 3 ( 0.1, 1.0 ) and ( 0.1, 1.3 ); strand 4 its root ( 0.4, 1.0 ) and tip ( 0.4, 1.3 )
        ASSERT_TRUE( NearPoint( front, 2, 0.1f, 1.7f, 0.25f ) && NearPoint( front, 3, 0.1f, 2.0f, 0.25f ) && NearPoint( front, 4, 0.4f, 1.7f, 0.25f ) && NearPoint( front, 5, 0.4f, 2.0f, 0.25f ) );
        // twice the thickness: root 0.02, tip 0.01; the root coordinates are those of the kept strands
        ASSERT_TRUE( Near( front.widths[ 0 ], 0.02f ) && Near( front.widths[ 1 ], 0.01f ) && Near( front.widths[ 5 ], 0.01f ) );
        ASSERT_TRUE( 6 == front.rootUVs.size() && Near( front.rootUVs[ 4 ], 4.0f ) && Near( front.rootUVs[ 5 ], 4.5f ) );
        // the back: round( 2 * 0.6 ) = 1 strand, round( 3 * 0.5 ) = 2 points: root and tip
        ASSERT_TRUE( 1 == back.sourceStrand.size() && 2 == back.points.size() / 3 && NearPoint( back, 1, 0.0f, 1.75f, 0.75f ) );
        ASSERT_TRUE( 4 == hair.GetStrandCount() && 8 == hair.GetPointCount() );

        // level 2 is hidden: nothing is drawn, the level still exists
        ASSERT_TRUE( hair.SelectLod( 2 ) && 0 == hair.GetStrandCount() && 0 == hair.GetPointCount() && 2 == hair.GetGroupCount() );
        ASSERT_FALSE( hair.SelectLod( 3 ) );
        ASSERT_TRUE( 2 == hair.GetSelectedLod() );

        // the strands follow a change of the pose
        ASSERT_TRUE( hair.SelectLod( 0 ) );
        local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ) );
        local.SetTranslation( (UInt32) head, headBind );
        ASSERT_TRUE( animated.ApplyPose( local ) && hair.Update() );
        ASSERT_TRUE( NearPoint( hair.GetGroup( 0 ), 0, 0.0f, 1.0f, 0.0f ) && NearPoint( hair.GetGroup( 1 ), 0, 0.0f, 1.0f, 0.5f ) );

        hair.Unbind();
        ASSERT_FALSE( hair.IsBound() || hair.Update() );
        animated.Unbind();
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairAttacher: the level follows the projected size by the screen sizes of the levels, a groom that is not bound follows its node or stays" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "hairLodEntity", CreatureMeshName, CreatureGroup );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( entity );
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *entity->getMesh()->getSkeleton() );
        COgreAnimatedEntity animated;
        ASSERT_TRUE( !skeleton.IsNULL() && animated.Bind( entity, skeleton ) );

        CHairStrandsDefinition definition;
        definition.SetContent( MakeBoundGroom( CORE::CString( entity->getMesh()->getName().c_str() ) ) );
        // a level applies from its screen size (1, 0.5, 0.2) down to the next
        ASSERT_TRUE( 0 == COgreHairAttacher::ChooseLod( definition, 5.0f ) && 0 == COgreHairAttacher::ChooseLod( definition, 1.0f ) && 0 == COgreHairAttacher::ChooseLod( definition, 0.7f ) );
        ASSERT_TRUE( 1 == COgreHairAttacher::ChooseLod( definition, 0.5f ) && 1 == COgreHairAttacher::ChooseLod( definition, 0.4f ) );
        ASSERT_TRUE( 2 == COgreHairAttacher::ChooseLod( definition, 0.2f ) && 2 == COgreHairAttacher::ChooseLod( definition, 0.01f ) );
        CHairStrandsDefinition none;
        none.SetContent( MakeLooseGroom( "" ) );
        ASSERT_TRUE( 0 == COgreHairAttacher::ChooseLod( none, 0.01f ) );

        // the camera 90 degrees wide at the distance of r / size sees a sphere of the radius r covering 'size' of the height
        Ogre::Camera* camera = sceneManager->createCamera( "hairCamera" );
        camera->setFOVy( Ogre::Radian( Ogre::Degree( 90.0f ) ) );
        Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->attachObject( camera );
        node->_update( true, true );
        const Float32 radius = (Float32) entity->getWorldBoundingSphere().getRadius();
        ASSERT_TRUE( radius > 0.0f );
        COgreHairAttacher hair;
        CORE::CString problem;
        ASSERT_TRUE( hair.Bind( *entity, definition, problem ) );
        const Float32 sizes[ 4 ] = { 0.7f, 0.4f, 0.1f, 0.4f };
        const UInt32 levels[ 4 ] = { 0, 1, 2, 1 };
        const Ogre::Vector3 center = entity->getWorldBoundingSphere().getCenter();
        for ( UInt32 i=0; i<4; ++i )
        {
            cameraNode->setPosition( center + Ogre::Vector3( 0.0f, 0.0f, radius / sizes[ i ] ) );
            cameraNode->lookAt( center, Ogre::Node::TS_WORLD );
            cameraNode->_update( true, true );
            ASSERT_TRUE( Near( COgreHairAttacher::GetProjectedSize( *entity, *camera ), sizes[ i ], 1.0e-4f ) );
            ASSERT_TRUE( hair.UpdateLod( *camera ) && levels[ i ] == hair.GetSelectedLod() );
        }
        // inside the sphere the entity fills the screen: the first level
        cameraNode->setPosition( center );
        cameraNode->_update( true, true );
        ASSERT_TRUE( hair.UpdateLod( *camera ) && 0 == hair.GetSelectedLod() );

        // not bound: follows the bone of the node name; no node name: stays where it was authored
        CPose local;
        skeleton->GetBindPose( local );
        local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.5f, 0.25f ) );
        ASSERT_TRUE( animated.ApplyPose( local ) );
        COgreHairAttacher onNode, loose;
        CHairStrandsDefinition nodeDefinition, looseDefinition;
        nodeDefinition.SetContent( MakeLooseGroom( "Tail1" ) );
        looseDefinition.SetContent( MakeLooseGroom( "" ) );
        ASSERT_TRUE( onNode.Bind( *entity, nodeDefinition, problem ) && loose.Bind( *entity, looseDefinition, problem ) );
        ASSERT_TRUE( 3 == onNode.GetPointCount() && 1 == onNode.GetStrandCount() );
        ASSERT_TRUE( NearPoint( onNode.GetGroup( 0 ), 0, 0.0f, 1.5f, 0.25f ) && NearPoint( onNode.GetGroup( 0 ), 2, 0.0f, 1.7f, 0.25f ) );
        ASSERT_TRUE( NearPoint( loose.GetGroup( 0 ), 0, 0.0f, 1.0f, 0.0f ) && NearPoint( loose.GetGroup( 0 ), 2, 0.0f, 1.2f, 0.0f ) );

        animated.Unbind();
        sceneManager->destroyEntity( entity );
        cameraNode->detachObject( camera );
        sceneManager->destroyCamera( camera );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairAttacher: a groom that does not fit the entity is refused by name" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "hairRefusedEntity", CreatureMeshName, CreatureGroup );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        COgreHairAttacher hair;
        CORE::CString problem;
        CHairStrandsDefinition definition;

        TContent content = MakeBoundGroom( "otherMesh.mesh" );
        definition.SetContent( content );
        ASSERT_FALSE( hair.Bind( *entity, definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "otherMesh.mesh" ) >= 0 );

        content = MakeBoundGroom( CORE::CString( entity->getMesh()->getName().c_str() ) );
        content.boneNames[ 1 ] = "NoSuchJoint";
        definition.SetContent( content );
        ASSERT_FALSE( hair.Bind( *entity, definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "NoSuchJoint" ) >= 0 );

        content = MakeBoundGroom( CORE::CString( entity->getMesh()->getName().c_str() ) );
        content.groups[ 0 ].bindWeights.pop_back();
        definition.SetContent( content );
        ASSERT_FALSE( hair.Bind( *entity, definition, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( hair.IsBound() );

        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
