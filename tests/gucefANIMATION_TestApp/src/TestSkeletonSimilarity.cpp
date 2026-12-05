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

#include <math.h>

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

#include "gucefANIMATION_CSkeletonSimilarity.h"

#include "TestHarvestSupport.h"
#include "TestSkeletonSimilarity.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The signature of a skeleton with the roles the auto mapper proposes as its terms */
static bool
SignatureWithRoles( const CSkeletonDefinition& skeleton, CSkeletonSignature& signature )
{
    const CRigAutoMapper mapper;
    CRigMappingProposal proposal;
    if ( !mapper.Propose( skeleton, proposal ) )
        return false;
    return signature.Compute( skeleton, &proposal );
}

/*-------------------------------------------------------------------------*/

static void
LogResult( const char* what, const CSkeletonSimilarity::SResult& result )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestSkeletonSimilarity: " << what << ": " << CSkeletonSimilarity::RelationToString( result.relation ) << ", score " << result.score <<
               " (tree " << result.treeSimilarity << ", names " << result.nameSimilarity << ", lengths " << result.lengthSimilarity << ")" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkeletonSimilarityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonSimilarity: A copy authored in another order is identical, a renamed copy structurally equal with a bone for bone correspondence" )
    try
    {
        CSkeletonDefinition body;
        TTestRoleMap bones;
        ASSERT_TRUE( BuildTestBodySkeleton( body, bones ) );
        STestCopyOptions options;
        options.reverseOrder = true;
        CSkeletonDefinition reversed;
        ASSERT_TRUE( CopyTestSkeleton( body, options, reversed, "test/reversed" ) );
        options.reverseOrder = false;
        options.genericNames = true;
        CSkeletonDefinition renamed;
        ASSERT_TRUE( CopyTestSkeleton( body, options, renamed, "test/renamed" ) );

        CSkeletonSignature a;
        CSkeletonSignature b;
        CSkeletonSignature c;
        ASSERT_TRUE( a.Compute( body ) && b.Compute( reversed ) && c.Compute( renamed ) );
        const CSkeletonSimilarity similarity;
        CSkeletonSimilarity::SResult result;

        similarity.Compare( a, b, result );
        LogResult( "reversed", result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_IDENTICAL == result.relation && result.score > 0.999f && result.matchedBones == body.GetBoneCount() );
        for ( UInt32 i=0; i<body.GetBoneCount(); ++i )
            ASSERT_TRUE( result.correspondence[ i ] >= 0 && reversed.GetBone( (UInt32) result.correspondence[ i ] ).name == body.GetBone( i ).name );

        similarity.Compare( a, c, result );
        LogResult( "renamed", result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_STRUCTURALLY_EQUAL == result.relation && result.matchedBones == body.GetBoneCount() );
        ASSERT_TRUE( result.treeSimilarity > 0.999f && result.lengthSimilarity > 0.999f );
        // generic names say nothing: the score rests on the tree and the lengths
        ASSERT_TRUE( result.nameSimilarity < 0.0f && result.score > 0.999f );
        // the copy keeps the order of the source, so bone i is bone i: also for the fingers and the sides
        UInt32 wrong = 0;
        for ( UInt32 i=0; i<body.GetBoneCount(); ++i )
        {
            const CORE::CString number = CORE::UInt32ToString( i );
            const Int32 other = result.correspondence[ i ];
            if ( other < 0 || ( renamed.GetBone( (UInt32) other ).name != "Bone_" + number && renamed.GetBone( (UInt32) other ).name != "Bone_0" + number &&
                                renamed.GetBone( (UInt32) other ).name != "Bone_00" + number ) )
                ++wrong;
        }
        if ( 0 != wrong )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestSkeletonSimilarity: " << wrong << " bone(s) correspond to the wrong copy" );
        ASSERT_TRUE( 0 == wrong );

        // empty signatures are different from everything
        similarity.Compare( a, CSkeletonSignature(), result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_DIFFERENT == result.relation && 0.0f == result.score );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonSimilarity: A Mixamo-style and a Unity-style humanoid are similar, a quadruped and a humanoid are not" )
    try
    {
        CSkeletonDefinition unityStyle;
        TTestRoleMap bones;
        ASSERT_TRUE( BuildTestBodySkeleton( unityStyle, bones ) );
        TTestRoleMap renames;
        GetMixamoStyleRenames( unityStyle, bones, renames );
        // a Mixamo-style rig has no jaw and no eye bones
        CORE::CString::StringSet drop;
        const char* const face[] = { "Jaw", "LeftEye", "RightEye" };
        for ( UInt32 f=0; f<3; ++f )
            if ( bones.find( face[ f ] ) != bones.end() )
                drop.insert( (*bones.find( face[ f ] )).second );
        ASSERT_FALSE( drop.empty() );
        STestCopyOptions options;
        options.renames = &renames;
        options.drop = &drop;
        options.scale = 0.9f;
        CSkeletonDefinition mixamoStyle;
        ASSERT_TRUE( CopyTestSkeleton( unityStyle, options, mixamoStyle, "test/mixamo-style" ) );
        ASSERT_TRUE( mixamoStyle.FindBone( "mixamorig:LeftForeArm" ) >= 0 && mixamoStyle.GetBoneCount() < unityStyle.GetBoneCount() );

        CTestRig quadrupedRig;
        TTestRoleMap quadrupedBones;
        AddTestQuadrupedBody( quadrupedRig, quadrupedBones );
        CSkeletonDefinition quadruped;
        ASSERT_TRUE( quadrupedRig.Build( quadruped, "test/quadruped" ) );

        CSkeletonSignature unity;
        CSkeletonSignature mixamo;
        CSkeletonSignature fourLegs;
        ASSERT_TRUE( SignatureWithRoles( unityStyle, unity ) && SignatureWithRoles( mixamoStyle, mixamo ) && SignatureWithRoles( quadruped, fourLegs ) );
        ASSERT_TRUE( unity.GetTopology() != mixamo.GetTopology() );

        const CSkeletonSimilarity similarity;
        CSkeletonSimilarity::SResult result;
        similarity.Compare( unity, mixamo, result );
        LogResult( "Unity-style to Mixamo-style", result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_SIMILAR == result.relation && result.score >= similarity.GetSettings().threshold );
        ASSERT_TRUE( result.nameSimilarity > 0.8f );
        // the arms of the one are the arms of the other
        const Int32 leftArm = unityStyle.FindBone( (*bones.find( "LeftLowerArm" )).second );
        ASSERT_TRUE( leftArm >= 0 && result.correspondence[ leftArm ] == mixamoStyle.FindBone( "mixamorig:LeftForeArm" ) );
        const Int32 rightLeg = unityStyle.FindBone( (*bones.find( "RightUpperLeg" )).second );
        ASSERT_TRUE( rightLeg >= 0 && result.correspondence[ rightLeg ] == mixamoStyle.FindBone( "mixamorig:RightUpLeg" ) );

        similarity.Compare( unity, fourLegs, result );
        LogResult( "humanoid to quadruped", result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_DIFFERENT == result.relation && result.score < similarity.GetSettings().threshold );
        similarity.Compare( fourLegs, mixamo, result );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_DIFFERENT == result.relation );

        // the weights and the threshold are settings
        CSkeletonSimilarity::SSettings strict;
        strict.threshold = 0.999f;
        CSkeletonSimilarity::SResult strictResult;
        CSkeletonSimilarity( strict ).Compare( unity, mixamo, strictResult );
        ASSERT_TRUE( CSkeletonSimilarity::RELATION_DIFFERENT == strictResult.relation );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
