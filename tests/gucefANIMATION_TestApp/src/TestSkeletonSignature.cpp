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

#include "gucefANIMATION_CSkeletonSignature.h"

#include "TestHarvestSupport.h"
#include "TestSkeletonSignature.h"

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
PerformSkeletonSignatureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonSignature: The canonical order and the topology do not depend on the order in which the bones were authored" )
    try
    {
        CSkeletonDefinition body;
        TTestRoleMap bones;
        ASSERT_TRUE( BuildTestBodySkeleton( body, bones ) );
        STestCopyOptions options;
        options.reverseOrder = true;
        CSkeletonDefinition reversed;
        ASSERT_TRUE( CopyTestSkeleton( body, options, reversed, "test/reversed" ) );
        // the copy is really authored in another order
        ASSERT_TRUE( reversed.GetBoneCount() == body.GetBoneCount() );
        bool otherOrder = false;
        for ( UInt32 b=0; b<body.GetBoneCount(); ++b )
            otherOrder = otherOrder || body.GetBone( b ).name != reversed.GetBone( b ).name;
        ASSERT_TRUE( otherOrder );

        CSkeletonSignature a;
        CSkeletonSignature b;
        ASSERT_TRUE( a.Compute( body ) && b.Compute( reversed ) );
        ASSERT_TRUE( a.GetBoneCount() == body.GetBoneCount() && a.GetChainCount() > 0 && a.GetChainCount() == b.GetChainCount() );
        ASSERT_TRUE( !a.GetTopology().IsNULLOrEmpty() && a.GetTopology() == b.GetTopology() );
        ASSERT_TRUE( a.HasSameNames( b ) );
        for ( UInt32 c=0; c<a.GetBoneCount(); ++c )
        {
            ASSERT_TRUE( a.GetBone( c ).name == b.GetBone( c ).name && a.GetBone( c ).parent == b.GetBone( c ).parent );
            ASSERT_TRUE( a.GetCanonicalIndex( a.GetBone( c ).bone ) == (Int32) c );
            ASSERT_TRUE( a.GetBone( c ).parent < (Int32) c );
        }
        // the largest subtree comes first among siblings, left before right among equal shapes
        const CSkeletonSignature::TUInt32Vector& roots = a.GetRoots();
        ASSERT_TRUE( 1 == roots.size() && 0 == roots[ 0 ] );
        const Int32 left = a.GetCanonicalIndex( (UInt32) body.FindBone( (*bones.find( "LeftUpperArm" )).second ) );
        const Int32 right = a.GetCanonicalIndex( (UInt32) body.FindBone( (*bones.find( "RightUpperArm" )).second ) );
        ASSERT_TRUE( left >= 0 && right >= 0 && left < right );
        ASSERT_TRUE( a.GetBone( (UInt32) left ).side == ROLESIDE_LEFT && a.GetBone( (UInt32) right ).side == ROLESIDE_RIGHT );

        // a renamed copy has the same topology string
        options.reverseOrder = false;
        options.genericNames = true;
        CSkeletonDefinition generic;
        ASSERT_TRUE( CopyTestSkeleton( body, options, generic, "test/generic" ) );
        CSkeletonSignature g;
        ASSERT_TRUE( g.Compute( generic ) && g.GetTopology() == a.GetTopology() && !g.HasSameNames( a ) );
        for ( UInt32 c=0; c<g.GetBoneCount(); ++c )
            ASSERT_TRUE( g.GetBone( c ).term.IsNULLOrEmpty() );

        // an empty skeleton has no signature
        CSkeletonSignature empty;
        ASSERT_FALSE( empty.Compute( CSkeletonDefinition() ) );
        ASSERT_TRUE( empty.IsEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonSignature: The length ratios and offsets do not depend on the scale of the skeleton" )
    try
    {
        CSkeletonDefinition body;
        TTestRoleMap bones;
        ASSERT_TRUE( BuildTestBodySkeleton( body, bones ) );
        STestCopyOptions options;
        options.scale = 37.5f;
        CSkeletonDefinition large;
        ASSERT_TRUE( CopyTestSkeleton( body, options, large, "test/large" ) );
        CSkeletonSignature a;
        CSkeletonSignature b;
        ASSERT_TRUE( a.Compute( body ) && b.Compute( large ) );
        ASSERT_TRUE( a.GetLongestChainLength() > 0.0f && fabsf( b.GetLongestChainLength() - 37.5f * a.GetLongestChainLength() ) < 1.0e-3f * b.GetLongestChainLength() );
        ASSERT_TRUE( a.GetTopology() == b.GetTopology() && a.HasSameNames( b ) );
        Float32 largest = 0.0f;
        Float32 sum = 0.0f;
        for ( UInt32 c=0; c<a.GetBoneCount(); ++c )
        {
            const Float32 difference = fabsf( a.GetBone( c ).lengthRatio - b.GetBone( c ).lengthRatio ) + ( a.GetBone( c ).offset - b.GetBone( c ).offset ).GetLength();
            largest = difference > largest ? difference : largest;
            ASSERT_TRUE( a.GetBone( c ).lengthRatio >= 0.0f && a.GetBone( c ).lengthRatio <= 1.0f );
            sum += a.GetBone( c ).lengthRatio;
        }
        ASSERT_TRUE( largest < 1.0e-4f );
        ASSERT_TRUE( sum > 1.0f );
        ASSERT_TRUE( a.GetChainDirections().size() == a.GetChainCount() );
        for ( size_t d=0; d<a.GetChainDirections().size(); ++d )
            ASSERT_TRUE( ( a.GetChainDirections()[ d ] - b.GetChainDirections()[ d ] ).GetLength() < 1.0e-4f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
