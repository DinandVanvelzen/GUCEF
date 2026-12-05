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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestRigSupport.h"

#include "TestAutoMapper.h"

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

/** Every expected role is on its bone with at least the confidence, and the binding holds no other role */
static bool
MapsExactly( const CRigMappingProposal& proposal, const CORE::CString& profile, const TTestRoleMap& expected, Float32 confidence )
{
    bool good = true;
    TTestRoleMap::const_iterator i = expected.begin();
    while ( i != expected.end() )
    {
        const CRigMappingProposal::SRole* role = proposal.FindRole( profile, (*i).first );
        if ( GUCEF_NULL == role || 1 != role->bones.size() || !( role->bones[ 0 ] == (*i).second ) || role->confidence < confidence - 1.0e-4f )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: role \"" << (*i).first << "\" expected on \"" << (*i).second << "\", got \"" <<
                             ( GUCEF_NULL == role ? CORE::CString( "nothing" ) : role->bones[ 0 ] ) << "\" confidence " << ( GUCEF_NULL == role ? 0.0f : role->confidence ) );
            good = false;
        }
        ++i;
    }
    for ( size_t n=0; n<proposal.roles.size(); ++n )
    {
        const CRigMappingProposal::SRole& role = proposal.roles[ n ];
        if ( role.profileId == profile && expected.find( role.role ) == expected.end() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: unexpected role \"" << role.role << "\" on \"" << role.bones[ 0 ] << "\"" );
            good = false;
        }
    }
    return good;
}

/*-------------------------------------------------------------------------*/

static bool
HasBone( const CRigMappingProposal::TStringVector& list, const char* name )
{
    for ( size_t i=0; i<list.size(); ++i )
    {
        if ( list[ i ] == name )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
IsOnBone( const CRigMappingProposal& proposal, const char* role, const char* bone )
{
    const CRigMappingProposal::SRole* found = proposal.FindRole( CORE::CString::Empty, role );
    if ( GUCEF_NULL != found && 1 == found->bones.size() && found->bones[ 0 ] == bone )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: role \"" << role << "\" expected on \"" << bone << "\", got \"" <<
                     ( GUCEF_NULL == found ? CORE::CString( "nothing" ) : found->bones[ 0 ] ) << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
HasChain( const CRigMappingProposal& proposal, const char* profile, const char* role, const CORE::CString::StringVector& bones )
{
    const CRigMappingProposal::SRole* found = proposal.FindRole( profile, role );
    if ( GUCEF_NULL != found && found->bones == bones )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: chain \"" << role << "\" of \"" << profile << "\" is not the expected one, bones " <<
                     static_cast< UInt32 >( GUCEF_NULL == found ? 0 : found->bones.size() ) );
    return false;
}

/*-------------------------------------------------------------------------*/

/** The required roles of the profile in 'expected' are on their bones with at least the confidence and a structural reason */
static bool
HasRequiredRoles( const CRigMappingProposal& proposal, const CRigProfileRegistry& registry, const TTestRoleMap& expected, Float32 confidence )
{
    TRigProfilePtr humanoid;
    if ( !registry.TryGetProfile( "humanoid", humanoid ) )
        return false;
    bool good = true;
    UInt32 count = 0;
    for ( UInt32 r=0; r<humanoid->GetRoleCount(); ++r )
    {
        const CRigRole& role = humanoid->GetRole( r );
        TTestRoleMap::const_iterator bone = expected.find( role.id );
        if ( !role.required || bone == expected.end() )
            continue;
        ++count;
        const CRigMappingProposal::SRole* found = proposal.FindRole( "humanoid", role.id );
        if ( GUCEF_NULL == found || !( found->bones[ 0 ] == (*bone).second ) || found->confidence < confidence ||
             !( found->HasReason( MAPPINGREASON_TOPOLOGY ) || found->HasReason( MAPPINGREASON_ALIAS ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: required role \"" << role.id << "\" expected on \"" << (*bone).second << "\", got \"" <<
                             ( GUCEF_NULL == found ? CORE::CString( "nothing" ) : found->bones[ 0 ] ) << "\" confidence " << ( GUCEF_NULL == found ? 0.0f : found->confidence ) );
            good = false;
        }
    }
    return good && 15 == count;
}

/*-------------------------------------------------------------------------*/

/** Every expected role is on its bone; chain roles are given as "<role>#<n>" */
static bool
MapsWithChains( const CRigMappingProposal& proposal, const char* profile, const TTestRoleMap& expected )
{
    bool good = true;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TChains;
    TChains chains;
    TTestRoleMap::const_iterator i = expected.begin();
    while ( i != expected.end() )
    {
        const CORE::CString& key = (*i).first;
        const Int32 hash = key.HasChar( '#' );
        if ( hash >= 0 )
        {
            CORE::CString::StringVector& chain = chains[ key.SubstrToChar( '#', true ) ];
            const UInt32 n = CORE::StringToUInt32( key.SubstrToChar( '#', false ) );
            if ( chain.size() <= n )
                chain.resize( n + 1 );
            chain[ n ] = (*i).second;
        }
        else
        if ( !IsOnBone( proposal, key.C_String(), (*i).second.C_String() ) )
        {
            good = false;
        }
        ++i;
    }
    TChains::const_iterator c = chains.begin();
    while ( c != chains.end() )
    {
        if ( !HasChain( proposal, profile, (*c).first.C_String(), (*c).second ) )
            good = false;
        ++c;
    }
    return good;
}

/*-------------------------------------------------------------------------*/

/** A quadruped with names that say front and hind */
static void
AddQuadruped( CTestRig& rig, TTestRoleMap& expected )
{
    static const char* const bones[][ 3 ] =
    {
        { "root", "", "Root" }, { "pelvis", "root", "Hips" }, { "spine_01", "pelvis", "" }, { "spine_02", "spine_01", "" }, { "chest", "spine_02", "Chest" },
        { "neck_01", "chest", "" }, { "neck_02", "neck_01", "" }, { "head", "neck_02", "Head" }, { "jaw", "head", "Jaw" },
        { "ear_l", "head", "LeftEar" }, { "ear_r", "head", "RightEar" },
        { "front_shoulder_l", "chest", "LeftFrontShoulder" }, { "front_upper_leg_l", "front_shoulder_l", "LeftFrontUpperLeg" },
        { "front_lower_leg_l", "front_upper_leg_l", "LeftFrontLowerLeg" }, { "front_paw_l", "front_lower_leg_l", "LeftFrontFoot" },
        { "front_shoulder_r", "chest", "RightFrontShoulder" }, { "front_upper_leg_r", "front_shoulder_r", "RightFrontUpperLeg" },
        { "front_lower_leg_r", "front_upper_leg_r", "RightFrontLowerLeg" }, { "front_paw_r", "front_lower_leg_r", "RightFrontFoot" },
        { "hind_upper_leg_l", "pelvis", "LeftHindUpperLeg" }, { "hind_lower_leg_l", "hind_upper_leg_l", "LeftHindLowerLeg" },
        { "hind_paw_l", "hind_lower_leg_l", "LeftHindFoot" }, { "hind_toe_l", "hind_paw_l", "LeftHindToe" },
        { "hind_upper_leg_r", "pelvis", "RightHindUpperLeg" }, { "hind_lower_leg_r", "hind_upper_leg_r", "RightHindLowerLeg" },
        { "hind_paw_r", "hind_lower_leg_r", "RightHindFoot" }, { "hind_toe_r", "hind_paw_r", "RightHindToe" }
    };
    expected.clear();
    for ( size_t i=0; i<sizeof( bones ) / sizeof( bones[ 0 ] ); ++i )
    {
        rig.Add( bones[ i ][ 0 ], bones[ i ][ 1 ] );
        if ( '\0' != *bones[ i ][ 2 ] )
            expected[ bones[ i ][ 2 ] ] = bones[ i ][ 0 ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAutoMapperTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A humanoid of every naming family maps to the expected roles with confidence of at least 0.9" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        for ( Int32 n=0; n<TESTNAMING_BIPED; ++n )
        {
            const ETestNaming naming = static_cast< ETestNaming >( n );
            CTestRig rig;
            TTestRoleMap expected;
            AddTestHumanoid( rig, naming, expected );
            CSkeletonDefinition skeleton;
            ASSERT_TRUE( rig.Build( skeleton ) );
            CRigMappingProposal proposal;
            ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
            ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "humanoid" );
            if ( !( proposal.aliasTableIds[ 0 ] == TestNamingFamily( naming ) ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: naming " << n << " was taken for family \"" << proposal.aliasTableIds[ 0 ] << "\"" );
            ASSERT_TRUE( proposal.aliasTableIds[ 0 ] == TestNamingFamily( naming ) );
            ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.9f ) );
            ASSERT_FALSE( proposal.mapping.bindings[ 0 ].partial );
            ASSERT_TRUE( proposal.mapping.IsForSkeleton( skeleton ) );
            ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, skeleton ) );
            ASSERT_TRUE( proposal.fit > 0.85f && proposal.fit <= 1.0f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Ignored bones, the root motion bone and left over bones are reported" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        CTestRig rig;
        TTestRoleMap expected;
        AddTestHumanoid( rig, TESTNAMING_UNREAL5, expected );
        rig.Add( "backpack", "spine_04" );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( HasBone( proposal.ignoredBones, "root" ) && HasBone( proposal.ignoredBones, "ik_hand_l" ) );
        ASSERT_TRUE( HasBone( proposal.ignoredBones, "upperarm_twist_02_r" ) && HasBone( proposal.ignoredBones, "index_metacarpal_l" ) );
        ASSERT_TRUE( HasBone( proposal.unassignedBones, "backpack" ) && HasBone( proposal.unassignedBones, "spine_05" ) );
        ASSERT_FALSE( HasBone( proposal.unassignedBones, "pelvis" ) );
        ASSERT_TRUE( proposal.mapping.rootMotionBone == "root" );
        const CRigMappingProposal::SRole* hips = proposal.FindRole( "humanoid", "Hips" );
        ASSERT_TRUE( GUCEF_NULL != hips && hips->HasReason( MAPPINGREASON_ALIAS ) && !hips->HasReason( MAPPINGREASON_SYNONYM ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Names that no family lists are matched by their meaning and through numbered series" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        CTestRig rig;
        TTestRoleMap expected;
        AddTestHumanoid( rig, TESTNAMING_BIPED, expected );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "humanoid" );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.8f ) );

        // made up names: other words, a numbered spine, numbered fingers, a name with an extra word
        CTestRig other;
        other.Add( "Hip" );
        other.Add( "abdomen1", "Hip" );
        other.Add( "abdomen2", "abdomen1" );
        other.Add( "skull", "abdomen2" );
        other.Add( "collar_L", "abdomen2" );
        other.Add( "bicep_L", "collar_L" );
        other.Add( "elbow_L", "bicep_L" );
        other.Add( "wrist_L", "elbow_L" );
        other.Add( "pointer_a1", "wrist_L" );
        other.Add( "pinky1", "wrist_L" );
        other.Add( "pinky2", "pinky1" );
        other.Add( "pinky3", "pinky2" );
        other.Add( "pinky4", "pinky3" );
        other.Add( "thigh_stretch_L", "Hip" );
        other.Add( "knee_L", "thigh_stretch_L" );
        other.Add( "ankle_L", "knee_L" );
        other.Add( "ankle_ik_L", "knee_L" );
        CSkeletonDefinition made;
        ASSERT_TRUE( other.Build( made ) );
        ASSERT_TRUE( mapper.ProposeForProfile( made, "humanoid", proposal ) );
        ASSERT_TRUE( IsOnBone( proposal, "Hips", "Hip" ) && IsOnBone( proposal, "Spine", "abdomen1" ) && IsOnBone( proposal, "Chest", "abdomen2" ) );
        ASSERT_TRUE( IsOnBone( proposal, "Head", "skull" ) && IsOnBone( proposal, "LeftShoulder", "collar_L" ) );
        ASSERT_TRUE( IsOnBone( proposal, "LeftUpperArm", "bicep_L" ) && IsOnBone( proposal, "LeftLowerArm", "elbow_L" ) && IsOnBone( proposal, "LeftHand", "wrist_L" ) );
        const CRigMappingProposal::SRole* bicep = proposal.FindRole( "humanoid", "LeftUpperArm" );
        ASSERT_TRUE( GUCEF_NULL != bicep && bicep->HasReason( MAPPINGREASON_SYNONYM ) && bicep->confidence == CRigNameMatcher::SynonymConfidence );
        // a bone without side takes the side of the bones above it
        ASSERT_TRUE( IsOnBone( proposal, "LeftLittleProximal", "pinky1" ) && IsOnBone( proposal, "LeftLittleDistal", "pinky3" ) );
        ASSERT_TRUE( HasBone( proposal.unassignedBones, "pinky4" ) && HasBone( proposal.unassignedBones, "ankle_ik_L" ) );
        ASSERT_TRUE( IsOnBone( proposal, "LeftUpperLeg", "thigh_stretch_L" ) && IsOnBone( proposal, "LeftFoot", "ankle_L" ) );
        const CRigMappingProposal::SRole* partial = proposal.FindRole( "humanoid", "LeftUpperLeg" );
        ASSERT_TRUE( GUCEF_NULL != partial && partial->confidence == CRigNameMatcher::PartialConfidence );
        ASSERT_TRUE( proposal.mapping.bindings[ 0 ].partial );
        ASSERT_FALSE( proposal.warnings.empty() );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, made ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Quadrupeds, birds and serpents with names find their profiles and chains" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );

        CTestRig rig;
        TTestRoleMap expected;
        AddQuadruped( rig, expected );
        CORE::CString::StringVector tail;
        AddTestChain( rig, "tail_", 4, "pelvis", tail );
        CSkeletonDefinition dog;
        ASSERT_TRUE( rig.Build( dog ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( dog, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "quadruped" );
        TTestRoleMap::const_iterator i = expected.begin();
        while ( i != expected.end() )
        {
            ASSERT_TRUE( IsOnBone( proposal, (*i).first.C_String(), (*i).second.C_String() ) );
            ++i;
        }
        CORE::CString::StringVector spine;
        spine.push_back( "spine_01" );
        spine.push_back( "spine_02" );
        CORE::CString::StringVector neck;
        neck.push_back( "neck_01" );
        neck.push_back( "neck_02" );
        ASSERT_TRUE( HasChain( proposal, "quadruped", "Tail", tail ) && HasChain( proposal, "quadruped", "Spine", spine ) && HasChain( proposal, "quadruped", "Neck", neck ) );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, dog ) );

        CTestRig birdRig;
        birdRig.Add( "hips" );
        birdRig.Add( "spine", "hips" );
        birdRig.Add( "neck_1", "spine" );
        birdRig.Add( "neck_2", "neck_1" );
        birdRig.Add( "head", "neck_2" );
        birdRig.Add( "beak", "head" );
        const char* const sides[ 2 ] = { "_l", "_r" };
        for ( UInt32 s=0; s<2; ++s )
        {
            const CORE::CString side( sides[ s ] );
            birdRig.Add( "wing_upper" + side, "spine" );
            birdRig.Add( "wing_lower" + side, "wing_upper" + side );
            birdRig.Add( "wing_hand" + side, "wing_lower" + side );
            birdRig.Add( "thigh" + side, "hips" );
            birdRig.Add( "shin" + side, "thigh" + side );
            birdRig.Add( "foot" + side, "shin" + side );
        }
        CSkeletonDefinition bird;
        ASSERT_TRUE( birdRig.Build( bird ) );
        ASSERT_TRUE( mapper.Propose( bird, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "bird" );
        ASSERT_TRUE( IsOnBone( proposal, "RightWingHand", "wing_hand_r" ) && IsOnBone( proposal, "LeftLowerLeg", "shin_l" ) && IsOnBone( proposal, "Beak", "beak" ) );
        ASSERT_FALSE( proposal.mapping.bindings[ 0 ].partial );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, bird ) );

        CTestRig snakeRig;
        snakeRig.Add( "root" );
        snakeRig.Add( "head", "root" );
        snakeRig.Add( "jaw", "head" );
        CORE::CString::StringVector body;
        AddTestChain( snakeRig, "body_", 20, "root", body );
        snakeRig.Add( "tail_tip", body.back() );
        CSkeletonDefinition snake;
        ASSERT_TRUE( snakeRig.Build( snake ) );
        ASSERT_TRUE( mapper.Propose( snake, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "serpent" );
        ASSERT_TRUE( HasChain( proposal, "serpent", "Body", body ) );
        ASSERT_TRUE( IsOnBone( proposal, "TailTip", "tail_tip" ) && IsOnBone( proposal, "Head", "head" ) );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, snake ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A humanoid upper body with a long tail is a partial humanoid with a serpent chain" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        CTestRig rig;
        TTestRoleMap expected;
        AddTestHumanoid( rig, TESTNAMING_MIXAMO, expected, false );
        CORE::CString::StringVector tail;
        AddTestChain( rig, "tail_", 10, "mixamorig:Hips", tail );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() );
        ASSERT_TRUE( proposal.mapping.bindings[ 0 ].profileId == "humanoid" && proposal.mapping.bindings[ 0 ].partial );
        ASSERT_TRUE( proposal.mapping.bindings[ 1 ].profileId == "serpent" && !proposal.mapping.bindings[ 1 ].partial );
        ASSERT_TRUE( proposal.mapping.bindings[ 1 ].attach == "Hips" );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.9f ) );
        ASSERT_TRUE( HasChain( proposal, "serpent", "Body", tail ) );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, skeleton ) );

        // a short tail is the tail of a quadruped
        CTestRig shortRig;
        AddTestHumanoid( shortRig, TESTNAMING_MIXAMO, expected );
        AddTestChain( shortRig, "tail_", 3, "mixamorig:Hips", tail );
        CSkeletonDefinition tailed;
        ASSERT_TRUE( shortRig.Build( tailed ) );
        ASSERT_TRUE( mapper.Propose( tailed, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 1 ].profileId == "quadruped" );
        ASSERT_TRUE( !proposal.mapping.bindings[ 0 ].partial && proposal.mapping.bindings[ 1 ].partial );
        ASSERT_TRUE( HasChain( proposal, "quadruped", "Tail", tail ) );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.9f ) );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, tailed ) );

        // one profile only, composites of it included
        ASSERT_TRUE( mapper.ProposeForProfile( skeleton, "humanoid", proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() );
        ASSERT_TRUE( mapper.ProposeForProfile( skeleton, "serpent", proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "serpent" );
        ASSERT_FALSE( mapper.ProposeForProfile( skeleton, "centaur", proposal ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A side that disagrees with the hierarchy lowers the confidence and is reported" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        CTestRig rig;
        rig.Add( "Hips" );
        rig.Add( "Spine", "Hips" );
        rig.Add( "Head", "Spine" );
        rig.Add( "LeftUpperArm", "Spine" );
        rig.Add( "LeftLowerArm", "LeftUpperArm" );
        rig.Add( "RightHand", "LeftLowerArm" );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.ProposeForProfile( skeleton, "humanoid", proposal ) );
        const CRigMappingProposal::SRole* hand = proposal.FindRole( "humanoid", "RightHand" );
        ASSERT_TRUE( GUCEF_NULL != hand && hand->HasReason( MAPPINGREASON_SIDE_CONFLICT ) && hand->confidence < 0.9f );
        const CRigMappingProposal::SRole* arm = proposal.FindRole( "humanoid", "LeftLowerArm" );
        ASSERT_TRUE( GUCEF_NULL != arm && !arm->HasReason( MAPPINGREASON_SIDE_CONFLICT ) && 1.0f == arm->confidence );
        ASSERT_FALSE( proposal.warnings.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Role hints of the skeleton win over names and serve generic names" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        CTestRig rig;
        rig.Add( "Bone_000", "", "Hips" );
        rig.Add( "Bone_001", "Bone_000", "Spine" );
        rig.Add( "Bone_002", "Bone_001", "Head" );
        rig.Add( "LeftHand", "Bone_001" );
        rig.Add( "Bone_004", "Bone_001", "LeftHand" );
        rig.Add( "Bone_005", "Bone_001", "Left Thumb Proximal" );
        rig.Add( "Bone_006", "Bone_001", "NoSuchRole" );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.ProposeForProfile( skeleton, "humanoid", proposal ) );
        ASSERT_TRUE( IsOnBone( proposal, "Hips", "Bone_000" ) && IsOnBone( proposal, "Spine", "Bone_001" ) && IsOnBone( proposal, "Head", "Bone_002" ) );
        ASSERT_TRUE( IsOnBone( proposal, "LeftHand", "Bone_004" ) && IsOnBone( proposal, "LeftThumbProximal", "Bone_005" ) );
        const CRigMappingProposal::SRole* hand = proposal.FindRole( "humanoid", "LeftHand" );
        ASSERT_TRUE( GUCEF_NULL != hand && hand->HasReason( MAPPINGREASON_IMPORTER_HINT ) && 1.0f == hand->confidence );
        ASSERT_TRUE( HasBone( proposal.unassignedBones, "LeftHand" ) && HasBone( proposal.unassignedBones, "Bone_006" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A generic chain without limbs is a serpent body; a skeleton without structure gives an empty proposal" )
    try
    {
        const CRigAutoMapper mapper;
        CTestRig rig;
        CORE::CString above;
        CORE::CString::StringVector body;
        for ( UInt32 i=0; i<30; ++i )
        {
            const CORE::CString name = CORE::CString( "Bone_" ) + CORE::UInt32ToString( 100 + i );
            rig.Add( name, above );
            if ( i > 0 )
                body.push_back( name );
            above = name;
        }
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "serpent" );
        ASSERT_TRUE( HasChain( proposal, "serpent", "Body", body ) && IsOnBone( proposal, "Root", "Bone_100" ) );
        const CRigMappingProposal::SRole* chain = proposal.FindRole( "serpent", "Body" );
        ASSERT_TRUE( GUCEF_NULL != chain && chain->HasReason( MAPPINGREASON_TOPOLOGY ) && chain->confidence < 0.9f );
        ASSERT_FALSE( proposal.warnings.empty() );

        // a root with three single bones: no limbs, no chain
        CTestRig star;
        star.Add( "Bone_000" );
        star.Add( "Bone_001", "Bone_000" );
        star.Add( "Bone_002", "Bone_000" );
        star.Add( "Bone_003", "Bone_000" );
        CSkeletonDefinition flat;
        ASSERT_TRUE( star.Build( flat ) );
        ASSERT_FALSE( mapper.Propose( flat, proposal ) );
        ASSERT_TRUE( proposal.mapping.bindings.empty() && proposal.roles.empty() );
        ASSERT_FALSE( proposal.warnings.empty() );
        CSkeletonDefinition empty;
        ASSERT_FALSE( mapper.Propose( empty, proposal ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A humanoid with generic names maps all 15 required roles, fingers, eyes and jaw by structure" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            // T-pose; A-pose with other bone frames; without fingers
            STestBodyOptions options;
            options.armDrop = 1 == variant ? 40.0f : 0.0f;
            options.turnedFrames = 1 == variant;
            options.fingers = 2 != variant;
            CTestRig rig;
            TTestRoleMap expected;
            AddTestBody( rig, options, expected );
            CSkeletonDefinition skeleton;
            ASSERT_TRUE( rig.Build( skeleton ) );
            CRigMappingProposal proposal;
            ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
            ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "humanoid" );
            ASSERT_FALSE( proposal.mapping.bindings[ 0 ].partial );
            ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.45f ) );
            ASSERT_TRUE( HasRequiredRoles( proposal, registry, expected, 0.7f ) );
            ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, skeleton ) );
            ASSERT_TRUE( proposal.fit > 0.6f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Noise on the bind positions within 2 % of the height keeps the required roles" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        for ( UInt32 seed=1; seed<=12; ++seed )
        {
            STestBodyOptions options;
            options.noise = 0.02f;
            options.seed = seed;
            options.armDrop = 0 == seed % 2 ? 30.0f : 0.0f;
            CTestRig rig;
            TTestRoleMap expected;
            AddTestBody( rig, options, expected );
            CSkeletonDefinition skeleton;
            ASSERT_TRUE( rig.Build( skeleton ) );
            CRigMappingProposal proposal;
            ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
            if ( !HasRequiredRoles( proposal, registry, expected, 0.7f ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: noise seed " << seed << " lost a required role" );
            ASSERT_TRUE( HasRequiredRoles( proposal, registry, expected, 0.7f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A quadruped and a bird with generic names find their profiles by structure" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CTestRig rig;
            TTestRoleMap expected;
            if ( 0 == kind )
                AddTestQuadrupedBody( rig, expected );
            else
                AddTestBirdBody( rig, expected );
            const char* profile = 0 == kind ? "quadruped" : "bird";
            CSkeletonDefinition skeleton;
            ASSERT_TRUE( rig.Build( skeleton ) );
            CRigMappingProposal proposal;
            ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
            if ( 1 != proposal.mapping.bindings.size() || !( proposal.mapping.bindings[ 0 ].profileId == profile ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAutoMapper: expected profile " << profile << ", got " <<
                                 ( proposal.mapping.bindings.empty() ? CORE::CString( "none" ) : proposal.mapping.bindings[ 0 ].profileId ) );
            ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == profile );
            ASSERT_FALSE( proposal.mapping.bindings[ 0 ].partial );
            ASSERT_TRUE( MapsWithChains( proposal, profile, expected ) );
            ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, skeleton ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: A Gribble-shaped rig with generic names is a partial humanoid with a serpent tail" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        STestBodyOptions options;
        options.legs = false;
        options.tail = 10;
        options.armDrop = 40.0f;
        CTestRig rig;
        TTestRoleMap expected;
        CORE::CString::StringVector tail;
        AddTestBody( rig, options, expected, &tail );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() );
        ASSERT_TRUE( proposal.mapping.bindings[ 0 ].profileId == "humanoid" && proposal.mapping.bindings[ 0 ].partial );
        ASSERT_TRUE( proposal.mapping.bindings[ 1 ].profileId == "serpent" && proposal.mapping.bindings[ 1 ].attach == "Hips" );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.45f ) );
        ASSERT_TRUE( HasChain( proposal, "serpent", "Body", tail ) );
        ASSERT_TRUE( proposal.mapping.ValidateAgainst( registry, skeleton ) );

        // a short tail is the tail of a quadruped
        options.tail = 3;
        CTestRig shortRig;
        AddTestBody( shortRig, options, expected, &tail );
        CSkeletonDefinition tailed;
        ASSERT_TRUE( shortRig.Build( tailed ) );
        ASSERT_TRUE( mapper.Propose( tailed, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 1 ].profileId == "quadruped" );
        ASSERT_TRUE( HasChain( proposal, "quadruped", "Tail", tail ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Bone positions confirm names, find bones on the wrong side and a body that faces backwards" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        STestBodyOptions options;
        options.generic = false;
        options.fingers = false;
        CTestRig rig;
        TTestRoleMap expected;
        AddTestBody( rig, options, expected );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.9f ) );
        const CRigMappingProposal::SRole* leg = proposal.FindRole( "humanoid", "LeftUpperLeg" );
        ASSERT_TRUE( GUCEF_NULL != leg && leg->HasReason( MAPPINGREASON_ALIAS ) && leg->HasReason( MAPPINGREASON_SYMMETRY ) && 1.0f == leg->confidence );

        // the arms carry the names of the other side
        options.mislabelArms = true;
        CTestRig swapped;
        AddTestBody( swapped, options, expected );
        CSkeletonDefinition crossed;
        ASSERT_TRUE( swapped.Build( crossed ) );
        ASSERT_TRUE( mapper.Propose( crossed, proposal ) );
        const CRigMappingProposal::SRole* arm = proposal.FindRole( "humanoid", "LeftUpperArm" );
        ASSERT_TRUE( GUCEF_NULL != arm && arm->HasReason( MAPPINGREASON_SIDE_CONFLICT ) && arm->confidence < 0.9f && arm->bones[ 0 ] == "LeftUpperArm" );
        leg = proposal.FindRole( "humanoid", "RightLowerLeg" );
        ASSERT_TRUE( GUCEF_NULL != leg && !leg->HasReason( MAPPINGREASON_SIDE_CONFLICT ) && 1.0f == leg->confidence );
        ASSERT_FALSE( proposal.warnings.empty() );

        // facing -Z: the names say which way is left
        options.mislabelArms = false;
        options.facingBack = true;
        CTestRig turned;
        AddTestBody( turned, options, expected );
        CSkeletonDefinition back;
        ASSERT_TRUE( turned.Build( back ) );
        ASSERT_TRUE( mapper.Propose( back, proposal ) );
        ASSERT_TRUE( MapsExactly( proposal, "humanoid", expected, 0.9f ) );
        for ( size_t i=0; i<proposal.roles.size(); ++i )
            ASSERT_FALSE( proposal.roles[ i ].HasReason( MAPPINGREASON_SIDE_CONFLICT ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AutoMapper: Importer hints win over structure, and lose confidence on the other side of the body" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        TTestRoleMap hints;
        hints[ "UpperChest" ] = "Chest";
        hints[ "RightHand" ] = "LeftHand";
        STestBodyOptions options;
        options.hints = &hints;
        CTestRig rig;
        TTestRoleMap expected;
        AddTestBody( rig, options, expected );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 1 == proposal.mapping.bindings.size() && proposal.mapping.bindings[ 0 ].profileId == "humanoid" );
        ASSERT_TRUE( IsOnBone( proposal, "Chest", expected[ "UpperChest" ].C_String() ) );
        const CRigMappingProposal::SRole* chest = proposal.FindRole( "humanoid", "Chest" );
        ASSERT_TRUE( GUCEF_NULL != chest && chest->HasReason( MAPPINGREASON_IMPORTER_HINT ) && 1.0f == chest->confidence );
        ASSERT_TRUE( GUCEF_NULL == proposal.FindRole( "humanoid", "UpperChest" ) );
        ASSERT_TRUE( IsOnBone( proposal, "LeftHand", expected[ "RightHand" ].C_String() ) );
        const CRigMappingProposal::SRole* hand = proposal.FindRole( "humanoid", "LeftHand" );
        ASSERT_TRUE( GUCEF_NULL != hand && hand->HasReason( MAPPINGREASON_SIDE_CONFLICT ) && hand->confidence < 0.7f );
        ASSERT_TRUE( IsOnBone( proposal, "LeftUpperArm", expected[ "LeftUpperArm" ].C_String() ) );
        ASSERT_TRUE( IsOnBone( proposal, "LeftUpperLeg", expected[ "LeftUpperLeg" ].C_String() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
