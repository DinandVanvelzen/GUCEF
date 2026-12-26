/*
 *  pluginglueOGRENEXT_TestApp: Tests of the level sequence player in the scenes of OgreNext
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

#include "OgreAnimation.h"
#include "OgreAnimationState.h"
#include "OgreAnimationTrack.h"
#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "pluginglueOGRE_CLevelSequenceCameraCutEventData.h"
#include "gucefSFX_CLevelSequenceDefinition.h"
#include "pluginglueOGRE_CLevelSequenceEventData.h"
#include "pluginglueOGRE_CLevelSequenceFadeEventData.h"
#include "pluginglueOGRE_CLevelSequencePlayer.h"

#include "TestOgreNextEffects.h"
#include "TestOgreNextLevelSequence.h"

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

typedef SFX::CLevelSequenceDefinition  TDefinition;
typedef PLUGINGLUE::OGRENEXT::CLevelSequencePlayer      TPlayer;

const char* const MoverAnimation = "level/Flight/Mover";

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1.0e-4f )
{GUCEF_TRACE;

    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** Adds a key; interpolation 0 holds the value, 1 is linear */
void
AddKey( TDefinition::SPropertyTrack& track, Float32 time, Float32 value, UInt8 interpolation )
{GUCEF_TRACE;

    TDefinition::SKey key;
    key.time = time;
    key.value = value;
    key.interpolation = interpolation;
    key.inTangent = 0.0f;
    key.outTangent = 0.0f;
    track.keys.push_back( key );
}

/*-------------------------------------------------------------------------*/

/** Adds a linear property track from 0 to 2 seconds */
void
AddTrack( TDefinition& definition, const char* node, const char* property, Float32 from, Float32 to )
{GUCEF_TRACE;

    TDefinition::SPropertyTrack track;
    track.node = node;
    track.property = property;
    AddKey( track, 0.0f, from, 1 );
    AddKey( track, 2.0f, to, 1 );
    definition.m_properties.push_back( track );
}

/*-------------------------------------------------------------------------*/

void
AddCut( TDefinition& definition, Float32 time, const char* camera )
{GUCEF_TRACE;

    TDefinition::SCameraCut cut;
    cut.time = time;
    cut.camera = camera;
    definition.m_cameraCuts.push_back( cut );
}

/*-------------------------------------------------------------------------*/

void
AddEvent( TDefinition& definition, Float32 time, const char* name )
{GUCEF_TRACE;

    TDefinition::SEvent event;
    event.time = time;
    event.endTime = time;
    event.name = name;
    definition.m_events.push_back( event );
}

/*-------------------------------------------------------------------------*/

/** 2 seconds: the animation of the mover, a cut from CamA to CamB at 1 s, an event at 0.25 s, field of view, visibility, light and fade */
TDefinition
MakeFlight( void )
{GUCEF_TRACE;

    TDefinition d;
    d.m_name = "Flight";
    d.m_end = 2.0f;
    d.m_animations.push_back( MoverAnimation );
    AddCut( d, 0.0f, "CamA" );
    AddCut( d, 1.0f, "CamB" );
    AddEvent( d, 0.25f, "first" );
    AddTrack( d, "CamA", "horizontalFov", 1.0f, 2.0f );
    AddTrack( d, "Mover", "lightIntensity", 0.0f, 10.0f );
    AddTrack( d, "", "fade", 0.0f, 1.0f );
    TDefinition::SPropertyTrack visible;
    visible.node = "Mover";
    visible.property = "visible";
    AddKey( visible, 0.0f, 1.0f, 0 );
    AddKey( visible, 0.5f, 0.0f, 0 );
    AddKey( visible, 1.0f, 1.0f, 0 );
    d.m_properties.push_back( visible );
    return d;
}

/*-------------------------------------------------------------------------*/

/** Counts what the player notifies */
class CSequenceListener : public CORE::CObserver
{
    public:

    CORE::CString::StringVector events;
    GUCEF::vector< Ogre::Camera* > cameras;
    Float32 lastFade;

    CSequenceListener( void )
        : CORE::CObserver(), events(), cameras(), lastFade( -1.0f )
    {GUCEF_TRACE;
    }

    virtual ~CSequenceListener()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( TPlayer::CameraCutEvent == eventId )
            cameras.push_back( static_cast< const PLUGINGLUE::OGRENEXT::CLevelSequenceCameraCutEventData* >( eventData )->camera );
        else if ( TPlayer::SequenceEventEvent == eventId )
            events.push_back( static_cast< const PLUGINGLUE::OGRENEXT::CLevelSequenceEventData* >( eventData )->name );
        else if ( TPlayer::FadeEvent == eventId )
            lastFade = static_cast< const PLUGINGLUE::OGRENEXT::CLevelSequenceFadeEventData* >( eventData )->amount;
    }
};

/*-------------------------------------------------------------------------*/

/** Two cameras, a node "Mover" with a light and a child, its animation (10 m along x in 2 s) and a static node "Rock" */
class CSequenceScene
{
    public:

    CEffectTestRig rig;
    Ogre::SceneNode* mover;
    Ogre::SceneNode* rock;
    Ogre::Camera* cameraA;
    Ogre::Camera* cameraB;
    Ogre::Light* light;
    Ogre::Light* childLight;

    CSequenceScene( void )
        : rig(), mover( GUCEF_NULL ), rock( GUCEF_NULL ), cameraA( GUCEF_NULL ), cameraB( GUCEF_NULL ), light( GUCEF_NULL ), childLight( GUCEF_NULL )
    {GUCEF_TRACE;

        Ogre::SceneNode* root = rig.sm->getRootSceneNode();
        // one camera below a node with the name, one with the name itself
        cameraA = rig.sm->createCamera( "CamA.camera" );
        cameraA->detachFromParent();
        cameraA->setFOVy( Ogre::Radian( 0.5f ) );
        Ogre::SceneNode* node = root->createChildSceneNode();
        node->setName( "CamA" );
        node->attachObject( cameraA );
        cameraB = rig.sm->createCamera( "CamB" );

        mover = root->createChildSceneNode( Ogre::SCENE_DYNAMIC, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
        mover->setName( "Mover" );
        light = rig.sm->createLight();
        light->setPowerScale( 3.0f );
        mover->attachObject( light );
        childLight = rig.sm->createLight();
        mover->createChildSceneNode()->attachObject( childLight );
        rock = root->createChildSceneNode( Ogre::SCENE_STATIC, Ogre::Vector3( 5.0f, 0.0f, 0.0f ) );
        rock->setName( "Rock" );

        Ogre::v1::Animation* animation = rig.sm->createAnimation( MoverAnimation, 2.0f );
        animation->setInterpolationMode( Ogre::v1::Animation::IM_LINEAR );
        Ogre::v1::NodeAnimationTrack* track = animation->createNodeTrack( mover );
        track->setInitialState( mover->getPosition(), mover->getOrientation(), mover->getScale() );
        track->createNodeKeyFrame( 0.0f )->setTranslate( Ogre::Vector3::ZERO );
        track->createNodeKeyFrame( 2.0f )->setTranslate( Ogre::Vector3( 10.0f, 0.0f, 0.0f ) );
        rig.sm->createAnimationState( MoverAnimation );
    }

    private:

    CSequenceScene( const CSequenceScene& src );              /**< not implemented */
    CSequenceScene& operator=( const CSequenceScene& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

#define END_OF_SEQUENCE_TESTCASE                                                                             \
        catch ( const Ogre::Exception& e )                                                                   \
        {                                                                                                    \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Level sequence tests: " << e.getFullDescription() );    \
            ERRORHERE;                                                                                       \
        }                                                                                                    \
        catch ( ... )                                                                                        \
        {                                                                                                    \
            ERRORHERE;                                                                                       \
        }                                                                                                    \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

void
TestSequence( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level sequence: the player finds nodes, cameras and animations by name and lists what is not there" )
        try
        {
            CSequenceScene scene;
            TDefinition flight = MakeFlight();
            AddTrack( flight, "NoSuchNode", "visible", 1.0f, 1.0f );
            TPlayer player;
            ASSERT_FALSE( player.Play() );
            ASSERT_TRUE( player.Bind( *scene.rig.sm, flight, "other:" ) );
            // the animation, the two cameras, the three node tracks (fade has no node)
            ASSERT_TRUE( 6 == player.GetResolvedCount() );
            ASSERT_TRUE( 1 == player.GetUnresolvedNames().size() && player.GetUnresolvedNames()[ 0 ].HasSubstr( "NoSuchNode" ) >= 0 );

            TDefinition stranger;
            stranger.m_end = 1.0f;
            stranger.m_animations.push_back( "nothing/here" );
            AddCut( stranger, 0.0f, "Nowhere" );
            ASSERT_FALSE( player.Bind( *scene.rig.sm, stranger, "" ) );
            ASSERT_FALSE( player.IsBound() );
        }
        END_OF_SEQUENCE_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Level sequence: it moves the animation of the scene, cuts, fires events and sets the camera, the light, the visibility and the fade" )
        try
        {
            CSequenceScene scene;
            TPlayer player;
            CSequenceListener listener;
            listener.SubscribeTo( &player );
            ASSERT_TRUE( player.Bind( *scene.rig.sm, MakeFlight(), "" ) && player.Play() );
            ASSERT_TRUE( 1 == listener.cameras.size() && scene.cameraA == listener.cameras[ 0 ] );
            player.SetViewportAspect( 1.0f );

            ASSERT_TRUE( player.Update( 0.5f ) );
            scene.rig.sm->_applySceneAnimations();
            ASSERT_TRUE( Near( scene.mover->getPosition().x, 3.5f ) );
            ASSERT_TRUE( 1 == listener.events.size() && "first" == listener.events[ 0 ] && Near( listener.lastFade, 0.25f ) );
            ASSERT_TRUE( Near( scene.cameraA->getFOVy().valueRadians(), 1.25f ) && Near( scene.light->getPowerScale(), 2.5f ) );
            ASSERT_FALSE( scene.light->getVisible() || scene.childLight->getVisible() );

            ASSERT_TRUE( player.Update( 0.75f ) );
            scene.rig.sm->_applySceneAnimations();
            ASSERT_TRUE( Near( scene.mover->getPosition().x, 7.25f ) );
            ASSERT_TRUE( 2 == listener.cameras.size() && scene.cameraB == listener.cameras[ 1 ] );
            ASSERT_TRUE( scene.light->getVisible() && scene.childLight->getVisible() );
            ASSERT_TRUE( player.Update( 1.0f ) );
            ASSERT_TRUE( TPlayer::STATE_STOPPED == player.GetState() && 1 == listener.events.size() );
        }
        END_OF_SEQUENCE_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Level sequence: with restoreState everything is back after Stop, and a static node is not touched" )
        try
        {
            CSequenceScene scene;
            TDefinition flight = MakeFlight();
            flight.m_restoreState = true;
            AddTrack( flight, "Rock", "visible", 1.0f, 1.0f );
            TPlayer player;
            ASSERT_TRUE( player.Bind( *scene.rig.sm, flight, "" ) && player.Play() );
            ASSERT_TRUE( player.Update( 0.5f ) );
            scene.rig.sm->_applySceneAnimations();
            ASSERT_TRUE( Near( scene.mover->getPosition().x, 3.5f ) && !scene.childLight->getVisible() );
            ASSERT_TRUE( player.Stop() );
            scene.rig.sm->_applySceneAnimations();
            ASSERT_TRUE( Near( scene.mover->getPosition().x, 1.0f ) && Near( scene.rock->getPosition().x, 5.0f ) && scene.rock->isStatic() );
            ASSERT_TRUE( scene.light->getVisible() && scene.childLight->getVisible() && Near( scene.light->getPowerScale(), 3.0f ) );
            ASSERT_TRUE( Near( scene.cameraA->getFOVy().valueRadians(), 0.5f ) );
        }
        END_OF_SEQUENCE_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Level sequence: a sub sequence at 1 s with offset 1 and time scale 2 fires its event of 2 s at 1.5 s" )
        try
        {
            CSequenceScene scene;
            TDefinition shot;
            shot.m_end = 10.0f;
            AddEvent( shot, 2.0f, "inShot" );
            AddCut( shot, 3.0f, "CamB" );
            TDefinition parent;
            parent.m_end = 4.0f;
            TDefinition::SSubSequence section;
            section.start = 1.0f;
            section.end = 3.0f;
            section.offset = 1.0f;
            section.timeScale = 2.0f;
            section.file = "level.shot.gupseq.json";
            parent.m_subSequences.push_back( section );

            TPlayer player;
            CSequenceListener listener;
            listener.SubscribeTo( &player );
            player.SetSubSequenceDefinition( section.file, shot );
            ASSERT_TRUE( player.Bind( *scene.rig.sm, parent, "" ) && 1 == player.GetSubSequencePlayerCount() && player.Play() );
            ASSERT_TRUE( player.Update( 1.25f ) && listener.events.empty() );
            ASSERT_TRUE( player.Update( 0.25f ) && 1 == listener.events.size() && listener.cameras.empty() );
            ASSERT_TRUE( player.Update( 0.5f ) && 1 == listener.cameras.size() && scene.cameraB == listener.cameras[ 0 ] );
        }
        END_OF_SEQUENCE_TESTCASE
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextLevelSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.LevelSequence" );

    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Level sequence: the OgreNext systems with the NULL render system" )
        try
        {
            ready = SetUpEffectSystems();
            ASSERT_TRUE( ready );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( ready )
        TestSequence();
    TearDownEffectSystems();
}

/*-------------------------------------------------------------------------*/
