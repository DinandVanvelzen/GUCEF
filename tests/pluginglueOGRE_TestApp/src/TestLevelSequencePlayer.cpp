/*
 *  pluginglueOGRE_TestApp: Tests of the level sequence definition and player (placeholders of the sub work package WS22k1)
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

#include "pluginglueOGRE_CLevelSequenceDefinition.h"
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#include "pluginglueOGRE_CLevelSequenceCameraCutEventData.h"
#include "pluginglueOGRE_CLevelSequenceEventData.h"
#include "pluginglueOGRE_CLevelSequenceAudioEventData.h"
#include "pluginglueOGRE_CLevelSequenceClipEventData.h"
#include "pluginglueOGRE_CLevelSequenceFadeEventData.h"
#include "gucefCORE.h"
#include "TestSupport.h"

#include "TestLevelSequencePlayer.h"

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
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLevelSequencePlayerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.LevelSequencePlayer" );

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer (WS22k1): the sequence definition has its defaults and Load() of the scaffolding fails" )
    try
    {
        PLUGINGLUE::OGRE::CLevelSequenceDefinition definition;
        ASSERT_TRUE( definition.IsEmpty() );
        ASSERT_TRUE( 1.0f == definition.playRate && 0 == definition.loopCount );
        ASSERT_FALSE( definition.autoPlay || definition.restoreState || definition.pauseAtEnd );
        CORE::CString problem;
        ASSERT_FALSE( PLUGINGLUE::OGRE::CLevelSequenceDefinition::Load( "res/none.gupseq.json", definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "not implemented yet" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer (WS22k1): the player of the scaffolding is not bound and plays nothing" )
    try
    {
        PLUGINGLUE::OGRE::CLevelSequencePlayer player;
        ASSERT_FALSE( player.IsBound() );
        ASSERT_FALSE( player.IsPlaying() );
        ASSERT_FALSE( player.Play() );
        ASSERT_FALSE( player.Update( 0.5f ) );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CLevelSequencePlayer::STATE_STOPPED == player.GetState() );
        ASSERT_TRUE( 0.0f == player.GetTime() );
        PLUGINGLUE::OGRE::CLevelSequenceCameraCutEventData cut;
        ASSERT_TRUE( GUCEF_NULL == cut.camera );
        CORE::CICloneable* copy = cut.Clone();
        ASSERT_TRUE( GUCEF_NULL != copy );
        delete copy;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
