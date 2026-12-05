/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAnimationModule.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAnimationModuleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationModule: The global singleton exists and is stable" )
    try
    {
        CAnimationGlobal* global = CAnimationGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        ASSERT_TRUE( global == CAnimationGlobal::Instance() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimationModule: Enum names convert both ways" )
    try
    {
        for ( Int32 i=0; i<ANIMATIONLOOPMODE_COUNT; ++i )
        {
            TAnimationLoopMode mode = ANIMATIONLOOPMODE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationLoopMode >( i ) ) ), mode ) );
            ASSERT_TRUE( i == mode );
        }
        for ( Int32 i=0; i<ROOTMOTIONMODE_COUNT; ++i )
        {
            TRootMotionMode mode = ROOTMOTIONMODE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TRootMotionMode >( i ) ) ), mode ) );
            ASSERT_TRUE( i == mode );
        }
        for ( Int32 i=0; i<ANIMATIONTRACKCHANNEL_COUNT; ++i )
        {
            TAnimationTrackChannel value = ANIMATIONTRACKCHANNEL_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationTrackChannel >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ANIMATIONTRACKENCODING_COUNT; ++i )
        {
            TAnimationTrackEncoding value = ANIMATIONTRACKENCODING_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationTrackEncoding >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ANIMATIONCLIPSPACE_COUNT; ++i )
        {
            TAnimationClipSpace value = ANIMATIONCLIPSPACE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationClipSpace >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ANIMATIONADDITIVEKIND_COUNT; ++i )
        {
            TAnimationAdditiveKind value = ANIMATIONADDITIVEKIND_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationAdditiveKind >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ANIMATIONDEFINITIONKIND_COUNT; ++i )
        {
            TAnimationDefinitionKind value = ANIMATIONDEFINITIONKIND_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TAnimationDefinitionKind >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ROLEKIND_COUNT; ++i )
        {
            TRoleKind value = ROLEKIND_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TRoleKind >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ROLESIDE_COUNT; ++i )
        {
            TRoleSide value = ROLESIDE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TRoleSide >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<ROLETRANSLATION_COUNT; ++i )
        {
            TRoleTranslationPolicy value = ROLETRANSLATION_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TRoleTranslationPolicy >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<UNMAPPEDBONEMODE_COUNT; ++i )
        {
            TUnmappedBoneMode value = UNMAPPEDBONEMODE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TUnmappedBoneMode >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<BONESIDESOURCE_COUNT; ++i )
        {
            TBoneSideSource value = BONESIDESOURCE_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TBoneSideSource >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        for ( Int32 i=0; i<MAPPINGREASON_COUNT; ++i )
        {
            TMappingConfidenceReason value = MAPPINGREASON_COUNT;
            ASSERT_TRUE( FromString( CORE::CString( ToString( static_cast< TMappingConfidenceReason >( i ) ) ), value ) );
            ASSERT_TRUE( i == value );
        }
        TAnimationLoopMode loopMode = ANIMATIONLOOPMODE_LOOP;
        ASSERT_TRUE( FromString( CORE::CString( "PING-PONG" ), loopMode ) );
        ASSERT_TRUE( ANIMATIONLOOPMODE_PINGPONG == loopMode );
        ASSERT_FALSE( FromString( CORE::CString( "sideways" ), loopMode ) );
        ASSERT_TRUE( ANIMATIONLOOPMODE_PINGPONG == loopMode );
        ASSERT_TRUE( CORE::CString( "unknown" ) == CORE::CString( ToString( ROOTMOTIONMODE_COUNT ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
