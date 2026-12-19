/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#include "assetcookerOGRECOMMON_CLodReductionPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#include "assetcookerOGRECOMMON_CSkeletonPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */

#include "TestCookerScenes.h"
#include "TestCookPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRECOMMON;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

bool
IsClose( Float32 a, Float32 b, Float32 tolerance = 1.0e-4f )
{GUCEF_TRACE;

    return fabsf( a - b ) <= tolerance;
}

CAssetLodGroup::SGeneratedLevel
MakeGenerated( UInt32 lodIndex, UInt32 baseLevel, Float32 percentTriangles, Float32 height )
{GUCEF_TRACE;

    CAssetLodGroup::SGeneratedLevel level;
    level.lodIndex = lodIndex;
    level.baseLevel = baseLevel;
    level.percentTriangles = percentTriangles;
    level.percentVertices = 1.0f;
    level.screenRelativeHeight = height;
    level.pixelError = 8.0f;
    level.criterion = "triangles";
    return level;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformCookPlanTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Plan" );

    GUCEF_TESTFW_TESTCASE( "CLodTable: values take the nearest level, one each" )
    try
    {
        CLodTable::TFloatVector expected;
        expected.push_back( 0.5f );
        expected.push_back( 0.1f );
        expected.push_back( 0.01f );
        CLodTable::TFloatVector values;
        values.push_back( 0.5f );
        values.push_back( 0.0101f );
        CLodTable::TUInt32Vector matches;
        CLodTable::MatchValues( values, expected, matches );
        ASSERT_TRUE( 2 == matches.size() && 0 == matches[ 0 ] && 2 == matches[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLodReductionPlan: the shares follow the base levels, a level without a base is reported and heights fall" )
    try
    {
        CAssetLodGroup::TGeneratedVector generated;
        generated.push_back( MakeGenerated( 2, 1, 0.5f, 0.6f ) );
        generated.push_back( MakeGenerated( 1, 0, 0.5f, 0.6f ) );
        generated.push_back( MakeGenerated( 5, 4, 0.5f, 0.1f ) );
        CConversionReport report;
        CLodReductionPlan plan;
        ASSERT_TRUE( plan.Build( generated, 0.0f, "somecooker", "mesh", report ) );
        ASSERT_TRUE( 2 == plan.GetLevels().size() );
        if ( 2 == plan.GetLevels().size() )
        {
            ASSERT_TRUE( 1 == plan.GetLevels()[ 0 ].GetLodIndex() && IsClose( plan.GetLevels()[ 0 ].GetTarget(), 0.5f ) );
            ASSERT_TRUE( 2 == plan.GetLevels()[ 1 ].GetLodIndex() && IsClose( plan.GetLevels()[ 1 ].GetTarget(), 0.25f ) );
            ASSERT_TRUE( plan.GetStrategyValue( 1 ) < plan.GetStrategyValue( 0 ) );
            ASSERT_TRUE( IsClose( plan.GetReduction( 1 ), 0.75f ) );

            // the generator left out the first level; the second kept twice as many triangles as wanted
            CLodTable::TFloatVector values( 1, plan.GetStrategyValue( 1 ) );
            plan.MatchLevels( values );
            ASSERT_TRUE( 0 == plan.GetLevels()[ 0 ].GetMeshLevel() && 1 == plan.GetLevels()[ 1 ].GetMeshLevel() );
            ASSERT_TRUE( plan.CorrectReduction( 1, 1000, 1000, 500, 500 ) && IsClose( plan.GetReduction( 1 ), 0.875f ) );
            ASSERT_FALSE( plan.CorrectReduction( 1, 1000, 1000, 250, 250 ) );
            ASSERT_FALSE( plan.NeedsDeviation( 1 ) );
        }
        UInt32 skipped = 0;
        for ( size_t e=0; e<report.GetEntries().size(); ++e )
            for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
                if ( report.GetEntries()[ e ].items[ i ].source == "somecooker" && report.GetEntries()[ e ].items[ i ].subject == "mesh" )
                    ++skipped;
        ASSERT_TRUE( 1 == skipped );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLodReductionPlan: a height that the source does not state follows from the deviation" )
    try
    {
        CAssetLodGroup::TGeneratedVector generated;
        generated.push_back( MakeGenerated( 1, 0, 0.5f, -1.0f ) );
        CConversionReport report;
        CLodReductionPlan plan;
        ASSERT_TRUE( plan.Build( generated, 0.0f, "somecooker", "mesh", report ) );
        CLodTable::TFloatVector values( 1, plan.GetStrategyValue( 0 ) );
        plan.MatchLevels( values );
        ASSERT_TRUE( plan.NeedsDeviation( 0 ) );
        CLodTable::TFloatVector deviations( 1, 4.0f );
        ASSERT_TRUE( plan.UpdateHeights( deviations, 100.0f, "somecooker", "mesh", report ) );
        CLodTable::TLevelVector table;
        plan.GetTable( table );
        ASSERT_TRUE( 1 == table.size() && IsClose( table[ 0 ].GetScreenRelativeHeight(), CLodTable::UnrealAutoScreenSize( 4.0f, 8.0f, 100.0f ) ) && IsClose( table[ 0 ].GetReduction(), 0.5f ) );
        ASSERT_FALSE( plan.UpdateHeights( deviations, 100.0f, "somecooker", "mesh", report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSkeletonPlan: the bones of a skin with their parents, unique names and keys that no two of which turn a bone by more than playback follows" )
    try
    {
        CAssetScene scene;
        BuildCharacterScene( scene, "none" );
        CConversionReport report;
        CSkeletonPlan plan;
        ASSERT_TRUE( plan.Build( scene, 0, "somecooker", report ) );
        CORE::CString::StringVector names;
        CSkeletonPlan::GetBoneNames( scene, 0, names );
        const CSkeletonPlan::TBoneVector& bones = plan.GetBones();
        ASSERT_TRUE( 6 == bones.size() && names.size() == bones.size() );
        for ( size_t b=0; b<bones.size(); ++b )
            ASSERT_TRUE( bones[ b ].GetName() == names[ b ] && bones[ b ].GetParent() < (Int32) bones.size() );
        ASSERT_TRUE( bones[ 0 ].GetName() == "Hip" && -1 == bones[ 0 ].GetParent() && bones[ 1 ].GetName() == "Spine" && 0 == bones[ 1 ].GetParent() );
        bool walk = false;
        for ( size_t c=0; c<plan.GetClips().size(); ++c )
        {
            const CSkeletonPlanClip& clip = plan.GetClips()[ c ];
            walk = walk || clip.GetName() == "Walk";
            for ( size_t t=0; t<clip.GetTracks().size(); ++t )
            {
                const CSkeletonPlanTrack& track = clip.GetTracks()[ t ];
                ASSERT_TRUE( track.GetBone() < bones.size() && track.GetKeyCount() > 0 );
                for ( UInt32 k=1; k<track.GetKeyCount(); ++k )
                    ASSERT_TRUE( track.GetKeyTime( k ) > track.GetKeyTime( k-1 ) && CSceneMath::GetDegreesApart( track.GetKey( k-1 ).rotation, track.GetKey( k ).rotation ) < 43.1f );
            }
        }
        ASSERT_TRUE( walk );
        plan.Clear();
        ASSERT_TRUE( plan.GetBones().empty() && plan.GetClips().empty() );
        ASSERT_FALSE( plan.Build( scene, 7, "somecooker", report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSkeletonPlan: with a tolerance the keys go that playback makes up for; the end of the chain stays within it" )
    try
    {
        // a chain of three bones along +X: one that swings with a key per frame, one that stands still, one that turns evenly
        CAssetScene scene;
        CAssetSkin skin;
        skin.name = "Chain";
        for ( Int32 b=0; b<3; ++b )
        {
            const UInt32 node = scene.AddNode( "Bone" + CORE::Int32ToString( b ), b - 1 );
            scene.nodes[ node ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0 == b ? 0.0f : 1.0f, 0.0f, 0.0f );
            skin.joints.push_back( node );
        }
        scene.skins.push_back( skin );
        CAssetAnimation clip;
        clip.name = "Swing";
        for ( UInt32 b=0; b<3; ++b )
        {
            CAssetAnimationChannel channel;
            channel.targetNode = b;
            channel.path = ANIMATIONPATH_ROTATION;
            for ( UInt32 k=0; k<=60; ++k )
            {
                const Float32 time = k / 30.0f;
                const Float32 angle = 0 == b ? 0.5f * sinf( 1.5f * time ) : ( 1 == b ? 0.2f : 0.15f * time );
                channel.times.push_back( time );
                const Float32 turn[ 4 ] = { 0.0f, 0.0f, sinf( angle * 0.5f ), cosf( angle * 0.5f ) };
                channel.values.insert( channel.values.end(), turn, turn + 4 );
            }
            clip.channels.push_back( channel );
        }
        scene.animations.push_back( clip );

        CConversionReport report;
        CSkeletonPlan whole, reduced;
        ASSERT_TRUE( whole.Build( scene, 0, "somecooker", report ) );
        const Float32 tolerance = 0.01f;
        reduced.SetKeyTolerance( tolerance );
        ASSERT_TRUE( reduced.Build( scene, 0, "somecooker", report ) );
        ASSERT_TRUE( 1 == whole.GetClips().size() && 1 == reduced.GetClips().size() && 3 == whole.GetClips()[ 0 ].GetTracks().size() && 3 == reduced.GetClips()[ 0 ].GetTracks().size() );
        const CSkeletonPlanClip::TTrackVector& tracks = reduced.GetClips()[ 0 ].GetTracks();
        for ( UInt32 b=0; b<3; ++b )
            ASSERT_TRUE( 61 == whole.GetClips()[ 0 ].GetTracks()[ b ].GetKeyCount() );
        ASSERT_TRUE( 4 < tracks[ 0 ].GetKeyCount() && tracks[ 0 ].GetKeyCount() < 30 );
        ASSERT_TRUE( 1 == tracks[ 1 ].GetKeyCount() );
        ASSERT_TRUE( 2 == tracks[ 2 ].GetKeyCount() && 0.0f == tracks[ 2 ].GetKeyTime( 0 ) && IsClose( 2.0f, tracks[ 2 ].GetKeyTime( 1 ) ) );

        // the end of a bone of length 1 behind the last joint, in the plane, at every frame and between two
        Float32 furthest = 0.0f;
        for ( UInt32 s=0; s<=120; ++s )
        {
            const Float32 time = s / 60.0f;
            Float32 ends[ 2 ][ 2 ];
            for ( UInt32 p=0; p<2; ++p )
            {
                const CSkeletonPlanClip::TTrackVector& from = 0 == p ? whole.GetClips()[ 0 ].GetTracks() : tracks;
                Float32 angle = 0.0f, x = 0.0f, y = 0.0f;
                for ( UInt32 b=0; b<3; ++b )
                {
                    UInt32 k = 0;
                    while ( k + 1 < from[ b ].GetKeyCount() && from[ b ].GetKeyTime( k + 1 ) <= time )
                        ++k;
                    const UInt32 next = std::min( k + 1, from[ b ].GetKeyCount() - 1 );
                    const Float32 span = from[ b ].GetKeyTime( next ) - from[ b ].GetKeyTime( k );
                    const Float32 t = span > 0.0f ? ( time - from[ b ].GetKeyTime( k ) ) / span : 0.0f;
                    const MATH::TFloat32Quaternion& q0 = from[ b ].GetKey( k ).rotation;
                    const MATH::TFloat32Quaternion& q1 = from[ b ].GetKey( next ).rotation;
                    angle += 2.0f * atan2f( q0.z + t * ( q1.z - q0.z ), q0.w + t * ( q1.w - q0.w ) );
                    x += cosf( angle );
                    y += sinf( angle );
                }
                ends[ p ][ 0 ] = x;
                ends[ p ][ 1 ] = y;
            }
            furthest = std::max( furthest, sqrtf( ( ends[ 0 ][ 0 ] - ends[ 1 ][ 0 ] ) * ( ends[ 0 ][ 0 ] - ends[ 1 ][ 0 ] ) + ( ends[ 0 ][ 1 ] - ends[ 1 ][ 1 ] ) * ( ends[ 0 ][ 1 ] - ends[ 1 ][ 1 ] ) ) );
        }
        // the skeleton is 2 long; the end of the last bone is beyond the tenth of it that the plan counts for the skin
        ASSERT_TRUE( furthest > 0.0f && furthest < 2.0f * tolerance * 2.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
