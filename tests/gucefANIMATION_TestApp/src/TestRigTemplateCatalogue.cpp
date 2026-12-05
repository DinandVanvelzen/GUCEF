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

#include "gucefANIMATION_CRigTemplateCatalogue.h"

#include "TestHarvestSupport.h"
#include "TestRigTemplateCatalogue.h"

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

/** A skeleton space clip that turns one bone about +Y by 'degrees' and back, made anew every call */
static void
MakeSwingClip( const char* name, const CORE::CString& bone, Float32 degrees, bool backToStart, CAnimationClip& clip )
{
    clip.Clear();
    clip.GetInfo().name = name;
    clip.GetInfo().duration = 1.0f;
    clip.GetInfo().frameRate = 30.0f;
    MATH::TFloat32Quaternion keys[ 3 ];
    const Float32 half = 0.5f * degrees * 3.14159265f / 180.0f;
    keys[ 0 ] = MATH::TFloat32Quaternion::Identity();
    keys[ 1 ] = MATH::TFloat32Quaternion::FromXYZW( 0.0f, sinf( half ), 0.0f, cosf( half ) );
    keys[ 2 ] = backToStart ? keys[ 0 ] : keys[ 1 ];
    CRotationTrack track;
    track.SetUniform( 2.0f, keys, 3 );
    clip.AddRotationTrack( bone, track );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigTemplateCatalogueTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigTemplateCatalogue: The content hash of a clip is the same for the same curves and differs for others; loops are detected" )
    try
    {
        CAnimationClip a;
        CAnimationClip b;
        CAnimationClip c;
        MakeSwingClip( "Wave", "LeftHand", 40.0f, true, a );
        MakeSwingClip( "Wave copy", "LeftHand", 40.0f, true, b );
        MakeSwingClip( "Wave", "LeftHand", 41.0f, true, c );
        const UInt64 hashA = CRigTemplateCatalogue::ComputeClipHash( a );
        ASSERT_TRUE( 0 != hashA && hashA == CRigTemplateCatalogue::ComputeClipHash( b ) );
        ASSERT_TRUE( hashA != CRigTemplateCatalogue::ComputeClipHash( c ) );
        ASSERT_TRUE( 0 == CRigTemplateCatalogue::ComputeClipHash( CAnimationClip() ) );

        CRigTemplateCatalogue::SClip described;
        CRigTemplateCatalogue::DescribeClip( a, described );
        ASSERT_TRUE( "Wave" == described.name && described.loop && hashA == described.contentHash && 1.0f == described.duration && "none" == described.rootMotion );
        MakeSwingClip( "Turn", "LeftHand", 40.0f, false, c );
        CRigTemplateCatalogue::SClip turn;
        CRigTemplateCatalogue::DescribeClip( c, turn );
        ASSERT_FALSE( turn.loop );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigTemplateCatalogue: Clustering into templates, representatives, profiles, neighbours and one candidate per duplicate clip" )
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
        options.genericNames = false;
        TTestRoleMap renames;
        GetMixamoStyleRenames( body, bones, renames );
        CORE::CString::StringSet drop;
        drop.insert( (*bones.find( "Jaw" )).second );
        options.renames = &renames;
        options.drop = &drop;
        CSkeletonDefinition mixamoStyle;
        ASSERT_TRUE( CopyTestSkeleton( body, options, mixamoStyle, "test/mixamo-style" ) );
        CTestRig quadrupedRig;
        TTestRoleMap quadrupedBones;
        AddTestQuadrupedBody( quadrupedRig, quadrupedBones );
        CSkeletonDefinition quadruped;
        ASSERT_TRUE( quadrupedRig.Build( quadruped, "test/quadruped" ) );

        const CRigAutoMapper mapper;
        CRigTemplateCatalogue catalogue;
        // the roles of the auto mapper are the comparison terms
        CRigMappingProposal roles[ 5 ];
        ASSERT_TRUE( mapper.Propose( body, roles[ 0 ] ) && mapper.Propose( reversed, roles[ 1 ] ) && mapper.Propose( renamed, roles[ 2 ] ) );
        ASSERT_TRUE( mapper.Propose( mixamoStyle, roles[ 3 ] ) && mapper.Propose( quadruped, roles[ 4 ] ) );
        const UInt32 knight = catalogue.AddMember( "packs/heroes", "knight", body, &roles[ 0 ] );
        const UInt32 archer = catalogue.AddMember( "packs/heroes", "archer", reversed, &roles[ 1 ] );
        const UInt32 golem = catalogue.AddMember( "packs/monsters", "golem", renamed, &roles[ 2 ] );
        const UInt32 dancer = catalogue.AddMember( "packs/dance", "dancer", mixamoStyle, &roles[ 3 ] );
        const UInt32 wolf = catalogue.AddMember( "packs/animals", "wolf", quadruped, &roles[ 4 ] );
        ASSERT_TRUE( 5 == catalogue.GetMemberCount() );

        // the same wave ships in two packs; the archer has the most clips
        CAnimationClip clip;
        CRigTemplateCatalogue::SClip entry;
        MakeSwingClip( "Wave", (*bones.find( "LeftHand" )).second, 40.0f, true, clip );
        CRigTemplateCatalogue::DescribeClip( clip, entry );
        entry.licence = "store-standard";
        ASSERT_TRUE( catalogue.AddClip( knight, entry ) );
        entry.licence = "pack-own";
        ASSERT_TRUE( catalogue.AddClip( archer, entry ) );
        CRigTemplateCatalogue::SClip run;
        MakeSwingClip( "Run_Forward", (*bones.find( "LeftHand" )).second, 25.0f, true, clip );
        CRigTemplateCatalogue::DescribeClip( clip, run );
        ASSERT_TRUE( catalogue.AddClip( archer, run ) );
        CRigTemplateCatalogue::SClip unknown;
        unknown.name = "Idle";
        ASSERT_TRUE( catalogue.AddClip( golem, unknown ) );
        ASSERT_TRUE( catalogue.AddClip( golem, unknown ) );
        ASSERT_FALSE( catalogue.AddClip( 99, unknown ) );

        catalogue.Build( &mapper );
        ASSERT_TRUE( 3 == catalogue.GetTemplateCount() );
        const Int32 humans = catalogue.GetMember( knight ).templateIndex;
        ASSERT_TRUE( humans >= 0 && humans == catalogue.GetMember( archer ).templateIndex && humans == catalogue.GetMember( golem ).templateIndex );
        ASSERT_TRUE( catalogue.GetMember( dancer ).templateIndex != humans && catalogue.GetMember( wolf ).templateIndex != humans );
        ASSERT_TRUE( catalogue.GetMember( dancer ).templateIndex != catalogue.GetMember( wolf ).templateIndex );

        const CRigTemplateCatalogue::STemplate& human = catalogue.GetTemplate( (UInt32) humans );
        ASSERT_TRUE( 3 == human.members.size() );
        // the golem has as many clips as the archer but they are later in the order; the archer has as many bones as the knight
        ASSERT_TRUE( archer == human.representative );
        ASSERT_TRUE( "humanoid" == human.profileId && human.profileFit > 0.5f && !human.customProfileSeed );

        // candidates: the wave once with both sources, the run with its tag, the two idles without hash apart
        ASSERT_TRUE( 4 == human.candidates.size() );
        UInt32 checked = 0;
        for ( size_t i=0; i<human.candidates.size(); ++i )
        {
            const CRigTemplateCatalogue::SCandidate& candidate = human.candidates[ i ];
            if ( "Wave" == candidate.name )
            {
                ASSERT_TRUE( 2 == candidate.sources.size() && 2 == candidate.licences.size() && candidate.loop );
                ASSERT_TRUE( "packs/heroes/knight" == candidate.sources[ 0 ] && "packs/heroes/archer" == candidate.sources[ 1 ] );
                ASSERT_TRUE( "store-standard" == candidate.licences[ 0 ] && "pack-own" == candidate.licences[ 1 ] );
                ASSERT_TRUE( "humanoid/emote/wave" == candidate.proposedTag );
                ++checked;
            }
            else
            if ( "Run_Forward" == candidate.name )
            {
                ASSERT_TRUE( 1 == candidate.sources.size() && "humanoid/locomotion/run" == candidate.proposedTag );
                ++checked;
            }
            else
            if ( "Idle" == candidate.name )
            {
                ASSERT_TRUE( 1 == candidate.sources.size() && 0 == candidate.contentHash );
                ++checked;
            }
        }
        ASSERT_TRUE( 4 == checked );

        // the Mixamo-style template is a neighbour of the humanoid one, the quadruped is not
        const UInt32 dancers = (UInt32) catalogue.GetMember( dancer ).templateIndex;
        const UInt32 wolves = (UInt32) catalogue.GetMember( wolf ).templateIndex;
        ASSERT_TRUE( 1 == human.neighbours.size() && dancers == human.neighbours[ 0 ].templateIndex && human.neighbours[ 0 ].score >= 0.8f );
        ASSERT_TRUE( 1 == catalogue.GetTemplate( dancers ).neighbours.size() && (UInt32) humans == catalogue.GetTemplate( dancers ).neighbours[ 0 ].templateIndex );
        ASSERT_TRUE( catalogue.GetTemplate( wolves ).neighbours.empty() );
        ASSERT_TRUE( "quadruped" == catalogue.GetTemplate( wolves ).profileId );

        // building again gives the same result
        catalogue.Build( &mapper );
        ASSERT_TRUE( 3 == catalogue.GetTemplateCount() && 4 == catalogue.GetTemplate( (UInt32) catalogue.GetMember( knight ).templateIndex ).candidates.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
