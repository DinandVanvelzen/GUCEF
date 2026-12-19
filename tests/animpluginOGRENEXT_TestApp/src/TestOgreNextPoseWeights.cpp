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

#include "OgreItem.h"
#include "OgreSubItem.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H
#include "animpluginOGRENEXT_COgreNextPoseWeightPlayer.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextAnimSceneEnvironment.h"
#include "TestOgreNextAnimRigFixture.h"
#include "TestOgreNextPoseWeights.h"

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

/** Whether the poses of the sub item have the weights */
bool
HasPoseWeights( const Ogre::Item* item, Float32 smile, Float32 blink )
{GUCEF_TRACE;

    const Ogre::SubItem* subItem = item->getSubItem( 0 );
    const Float32 smileNow = subItem->getPoseWeight( "Smile" );
    const Float32 blinkNow = subItem->getPoseWeight( "Blink" );
    const bool same = fabsf( smileNow - smile ) < 1.0e-5f && fabsf( blinkNow - blink ) < 1.0e-5f;
    if ( !same )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pose weight tests: the weights are " << smileNow << " and " << blinkNow << ", expected " << smile << " and " << blink );
    return same;
}

/*-------------------------------------------------------------------------*/

void
AddKey( CORE::CDataNode* keys, Float32 time, Float32 smile, Float32 blink )
{GUCEF_TRACE;

    CORE::CDataNode* key = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    key->SetAttribute( "time", time );
    CORE::CDataNode* weights = key->AddChild( "weights", GUCEF_DATATYPE_ARRAY );
    weights->AddValueAsChild( CORE::CVariant( smile ) );
    weights->AddValueAsChild( CORE::CVariant( blink ) );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
AddClip( CORE::CDataNode* animations, const char* name, bool loop )
{GUCEF_TRACE;

    CORE::CDataNode* animation = animations->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    animation->SetAttribute( "name", name );
    animation->SetAttribute( "length", 2.0f );
    animation->SetAttribute( "loop", loop );
    return animation->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
}

/*-------------------------------------------------------------------------*/

/**
 *  The 'morph' object of a node "Face". At rest ( 0.25, 0 ). The clip Sway: ( 0, 0 ) at 0 s, ( 1, 0.5 ) at 1 s and ( 0, 1 ) at 2 s.
 *  The clip Blink repeats: Blink goes from 0 to 1 in its 2 seconds.
 */
CORE::CDataNode*
MakeMorph( CORE::CDataNode& root )
{GUCEF_TRACE;

    CORE::CDataNode* morph = root.AddChild( "Face", GUCEF_DATATYPE_OBJECT )->AddChild( "morph", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* targets = morph->AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    targets->AddValueAsChild( "Smile" );
    targets->AddValueAsChild( "Blink" );
    CORE::CDataNode* rest = morph->AddChild( "weights", GUCEF_DATATYPE_ARRAY );
    rest->AddValueAsChild( CORE::CVariant( 0.25f ) );
    rest->AddValueAsChild( CORE::CVariant( 0.0f ) );
    CORE::CDataNode* animations = morph->AddChild( "animations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* keys = AddClip( animations, "Sway/Face", false );
    AddKey( keys, 0.0f, 0.0f, 0.0f );
    AddKey( keys, 1.0f, 1.0f, 0.5f );
    AddKey( keys, 2.0f, 0.0f, 1.0f );
    keys = AddClip( animations, "Blink/Face", true );
    AddKey( keys, 0.0f, 0.0f, 0.0f );
    AddKey( keys, 2.0f, 0.0f, 1.0f );
    return morph;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestSampledWeights( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PoseWeightPlayer: the weights of a curve are on the sub item at given times, with loops, limits and blends" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "poseweights", true, true ) );
            Ogre::Item* item = rig.GetItem();
            ASSERT_TRUE( 2 == item->getSubItem( 0 )->getNumPoses() );
            CORE::CDataNode root;
            const CORE::CDataNode* morph = MakeMorph( root );

            COgreNextPoseWeightPlayer weights;
            CORE::CString problem;
            ASSERT_FALSE( weights.IsAttached() );
            ASSERT_FALSE( weights.SampleClip( "Sway", 0.5f ) );
            ASSERT_TRUE( weights.Attach( *item, *morph, problem ) );
            ASSERT_TRUE( weights.IsAttached() && 2 == weights.GetWeightCount() );
            ASSERT_TRUE( weights.GetWeightName( 0 ) == "Smile" && weights.GetWeightName( 1 ) == "Blink" && weights.GetWeightName( 2 ).IsNULLOrEmpty() );
            ASSERT_TRUE( 1 == weights.FindWeight( "Blink" ) && 1 == weights.FindWeight( "Face/Blink" ) && 0 == weights.FindWeight( "Face.Smile" ) );
            ASSERT_TRUE( COgreNextPoseWeightPlayer::InvalidWeight == weights.FindWeight( "Frown" ) );
            CORE::CString::StringVector clips;
            weights.GetClipNames( clips );
            ASSERT_TRUE( 2 == clips.size() && weights.HasClip( "Sway" ) && weights.HasClip( "Blink" ) && !weights.HasClip( "Sway/Face" ) );
            ASSERT_TRUE( HasPoseWeights( item, 0.25f, 0.0f ) );

            // between keys, on a key, backward, and held outside of a clip that does not repeat
            ASSERT_TRUE( weights.SampleClip( "Sway", 0.5f ) && HasPoseWeights( item, 0.5f, 0.25f ) );
            ASSERT_TRUE( weights.SampleClip( "Sway", 1.0f ) && HasPoseWeights( item, 1.0f, 0.5f ) );
            ASSERT_TRUE( weights.SampleClip( "Sway", 1.75f ) && HasPoseWeights( item, 0.25f, 0.875f ) );
            ASSERT_TRUE( weights.SampleClip( "Sway", 0.25f ) && HasPoseWeights( item, 0.25f, 0.125f ) );
            ASSERT_TRUE( weights.SampleClip( "Sway", -1.0f ) && HasPoseWeights( item, 0.0f, 0.0f ) );
            ASSERT_TRUE( weights.SampleClip( "Sway", 5.0f ) && HasPoseWeights( item, 0.0f, 1.0f ) );
            // a clip that repeats
            ASSERT_TRUE( weights.SampleClip( "Blink", 0.5f ) && HasPoseWeights( item, 0.0f, 0.25f ) );
            ASSERT_TRUE( weights.SampleClip( "Blink", 4.5f ) && HasPoseWeights( item, 0.0f, 0.25f ) );
            ASSERT_TRUE( weights.SampleClip( "Blink", -0.5f ) && HasPoseWeights( item, 0.0f, 0.75f ) );
            // a cross fade: a quarter of the way from Blink to Sway
            ASSERT_TRUE( weights.SampleClip( "Blink", 1.0f ) && weights.SampleClip( "Sway", 1.0f, 0.25f ) );
            ASSERT_TRUE( HasPoseWeights( item, 0.25f, 0.5f ) );
            ASSERT_FALSE( weights.SampleClip( "Walk", 1.0f ) );
            ASSERT_TRUE( HasPoseWeights( item, 0.25f, 0.5f ) );

            // a weight the application sets
            ASSERT_TRUE( weights.SetWeight( 1, 0.9f ) && HasPoseWeights( item, 0.25f, 0.9f ) );
            ASSERT_TRUE( fabsf( weights.GetWeight( 1 ) - 0.9f ) < 1.0e-5f && 0.0f == weights.GetWeight( 7 ) );
            ASSERT_FALSE( weights.SetWeight( 2, 1.0f ) );

            // nothing is allocated per frame
            const CORE::CString clipName( "Sway" );
            StartCountingAllocations();
            for ( UInt32 i=0; i<30; ++i )
            {
                weights.SampleClip( clipName, 0.05f * (Float32) i, 0.5f );
                weights.SetWeight( 0, 0.5f );
            }
            ASSERT_TRUE( 0 == StopCountingAllocations() );

            // let go: the weights at rest
            weights.Detach();
            ASSERT_FALSE( weights.IsAttached() );
            ASSERT_TRUE( 0 == weights.GetWeightCount() && HasPoseWeights( item, 0.25f, 0.0f ) );

            // an item without poses
            CRigFixture bare;
            ASSERT_TRUE( bare.Create( environment.GetSceneManager(), "noposes", true ) );
            ASSERT_FALSE( weights.Attach( *bare.GetItem(), *morph, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( weights.IsAttached() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pose weight tests: " << e.getFullDescription() );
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
TestFollowedPlayer( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PoseWeightPlayer: the weights follow the time of the animation player of the skeleton" )
        try
        {
            CRigFixture rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager(), "followed", true, true ) );
            CORE::CDataNode root;
            COgreNextPoseWeightPlayer weights;
            CORE::CString problem;
            ASSERT_TRUE( weights.Attach( *rig.GetItem(), *MakeMorph( root ), problem ) );

            CAnimationPlayer player;
            ASSERT_FALSE( weights.Follow( player ) );
            TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
            const TClipBindingPtr binding = BindSwayClip( rig, mode );
            ASSERT_FALSE( binding.IsNULL() );
            ASSERT_TRUE( player.Bind( binding ) );
            player.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
            player.Advance( 0.5f, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( weights.Follow( player ) && HasPoseWeights( rig.GetItem(), 0.5f, 0.25f ) );
            // the speed and the loop are those of the player: 0.5 s + 2 x 1 s is 0.5 s of the next cycle
            player.SetSpeed( 2.0f );
            player.Advance( 1.0f, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( weights.Follow( player ) && HasPoseWeights( rig.GetItem(), 0.5f, 0.25f ) );
            player.SetTime( 1.0f );
            ASSERT_TRUE( weights.Follow( player ) && HasPoseWeights( rig.GetItem(), 1.0f, 0.5f ) );
            StartCountingAllocations();
            for ( UInt32 i=0; i<30; ++i )
            {
                player.Advance( 0.02f, GUCEF_NULL, GUCEF_NULL );
                weights.Follow( player );
            }
            ASSERT_TRUE( 0 == StopCountingAllocations() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pose weight tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextPoseWeightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.PoseWeights" );

    CSceneEnvironment environment;
    bool environmentMade = false;
    GUCEF_TESTFW_TESTCASE( "Setup: a Root with the NULL render system for the pose weights" )
        try
        {
            environmentMade = environment.Create();
            ASSERT_TRUE( environmentMade );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pose weight tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( environmentMade )
    {
        TestSampledWeights( environment );
        TestFollowedPlayer( environment );
    }
    environment.Destroy();
}

/*-------------------------------------------------------------------------*/
