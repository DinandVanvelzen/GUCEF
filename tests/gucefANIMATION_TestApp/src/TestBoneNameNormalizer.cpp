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

#include "TestBoneNameNormalizer.h"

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SNameCase
{
    const char* name;
    const char* words;      /* separated by blanks */
    const char* numbers;    /* separated by blanks */
    TRoleSide side;
    TBoneSideSource source;
};

#define CENTER      ROLESIDE_CENTER, BONESIDESOURCE_NONE
#define WORD_L      ROLESIDE_LEFT, BONESIDESOURCE_WORD
#define WORD_R      ROLESIDE_RIGHT, BONESIDESOURCE_WORD
#define SUFFIX_L    ROLESIDE_LEFT, BONESIDESOURCE_SUFFIX
#define SUFFIX_R    ROLESIDE_RIGHT, BONESIDESOURCE_SUFFIX
#define PREFIX_L    ROLESIDE_LEFT, BONESIDESOURCE_PREFIX
#define PREFIX_R    ROLESIDE_RIGHT, BONESIDESOURCE_PREFIX

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Describe( const CBoneNameNormalizer::SBoneName& name )
{
    CORE::CString text = CRigSynonymTable::JoinWords( name.words ) + "|";
    for ( size_t i=0; i<name.numbers.size(); ++i )
    {
        if ( i > 0 )
            text += ' ';
        text += CORE::UInt32ToString( name.numbers[ i ] );
    }
    return text + "|" + ToString( name.side ) + "|" + ToString( name.sideSource );
}

/*-------------------------------------------------------------------------*/

static bool
CheckNames( const SNameCase* cases, size_t count )
{
    CBoneNameNormalizer normalizer;
    bool good = true;
    for ( size_t i=0; i<count; ++i )
    {
        CBoneNameNormalizer::SBoneName name;
        normalizer.Normalize( cases[ i ].name, name );
        const CORE::CString expected = CORE::CString( cases[ i ].words ) + "|" + cases[ i ].numbers + "|" +
                                       ToString( cases[ i ].side ) + "|" + ToString( cases[ i ].source );
        const CORE::CString actual = Describe( name );
        if ( !( actual == expected ) || name.isGeneric )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestBoneNameNormalizer: \"" << cases[ i ].name << "\" gave \"" << actual << "\", expected \"" << expected << "\"" );
            good = false;
        }
    }
    return good;
}

#define CHECK_NAMES( cases ) ASSERT_TRUE( CheckNames( cases, sizeof( cases ) / sizeof( cases[ 0 ] ) ) )

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoneNameNormalizerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "BoneNameNormalizer: Mixamo, Unreal and Unity names" )
    try
    {
        const SNameCase cases[] =
        {
            { "mixamorig:Hips", "hips", "", CENTER },
            { "mixamorig:LeftForeArm", "fore arm", "", WORD_L },
            { "mixamorig1:RightHandIndex1", "hand index", "1", WORD_R },
            { "mixamorig_LeftToe_End", "toe end", "", WORD_L },
            { "pelvis", "pelvis", "", CENTER },
            { "spine_01", "spine", "1", CENTER },
            { "upperarm_twist_01_l", "upperarm twist", "1", SUFFIX_L },
            { "thumb_03_r", "thumb", "3", SUFFIX_R },
            { "ik_foot_root", "ik foot root", "", CENTER },
            { "Left Thumb Proximal", "thumb proximal", "", WORD_L },
            { "RightUpperArm", "upper arm", "", WORD_R },
            { "UpperChest", "upper chest", "", CENTER }
        };
        CHECK_NAMES( cases );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneNameNormalizer: Blender, Synty, Godot, biped and VRoid names" )
    try
    {
        const SNameCase cases[] =
        {
            { "upper_arm.L", "upper arm", "", SUFFIX_L },
            { "DEF-upper_arm.R.001", "upper arm", "1", SUFFIX_R },
            { "ORG-spine.003", "spine", "3", CENTER },
            { "MCH-thigh.L", "thigh", "", SUFFIX_L },
            { "f_index.01.L", "f index", "1", SUFFIX_L },
            { "UpperLeg_R", "upper leg", "", SUFFIX_R },
            { "IndexFinger_01 1", "index finger", "1 1", CENTER },
            { "LeftThumbMetacarpal", "thumb metacarpal", "", WORD_L },
            { "Bip01 L UpperArm", "upper arm", "", PREFIX_L },
            { "Bip001_R_Toe0", "toe", "0", PREFIX_R },
            { "J_Bip_L_UpperArm", "upper arm", "", PREFIX_L },
            { "J_Bip_C_Hips", "hips", "", ROLESIDE_CENTER, BONESIDESOURCE_WORD }
        };
        CHECK_NAMES( cases );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneNameNormalizer: Case changes, namespaces, side tokens at either end and code points outside ASCII" )
    try
    {
        const SNameCase cases[] =
        {
            { "LHand", "hand", "", PREFIX_L },
            { "r_thigh", "thigh", "", PREFIX_R },
            { "handL", "hand", "", SUFFIX_L },
            { "Foot-R", "foot", "", SUFFIX_R },
            { "HAND_LEFT", "hand", "", WORD_L },
            { "Armature|Spine2", "spine", "2", CENTER },
            { "Model::rig:Head", "head", "", CENTER },
            { "IKHandle", "ik handle", "", CENTER },
            { "L_arm_R", "arm", "", ROLESIDE_CENTER, BONESIDESOURCE_CONFLICT },
            { "b\xC3\xA9n_L", "b\xC3\xA9n", "", SUFFIX_L },
            { "L", "l", "", CENTER }
        };
        CHECK_NAMES( cases );

        CBoneNameNormalizer normalizer;
        CBoneNameNormalizer::SBoneName name;
        normalizer.Normalize( "Armature|DEF-spine.001", name );
        ASSERT_TRUE( name.removedPrefix == "Armature|DEF-" && name.strippedName == "spine.001" && name.key == "spine" && 1 == name.GetIndex() );
        normalizer.Normalize( "UpperArm", name );
        CBoneNameNormalizer::SBoneName other;
        normalizer.Normalize( "upperarm", other );
        ASSERT_TRUE( name.key == other.key && -1 == name.GetIndex() );

        normalizer.Normalize( "spine.001", name );
        ASSERT_TRUE( 1 == name.numbers.size() && 3 == name.paddedWidths[ 0 ] );
        normalizer.Normalize( "spine_01", name );
        ASSERT_TRUE( 2 == name.paddedWidths[ 0 ] );
        normalizer.Normalize( "Spine1", name );
        ASSERT_TRUE( 0 == name.paddedWidths[ 0 ] );

        normalizer.Normalize( "SK_Hero_Head", name );
        ASSERT_TRUE( name.key == "skherohead" );
        normalizer.AddPrefix( "sk_hero_" );
        normalizer.Normalize( "SK_Hero_Head", name );
        ASSERT_TRUE( name.key == "head" );
        // a prefix is never the whole name
        normalizer.Normalize( "sk_hero_", name );
        ASSERT_TRUE( name.key == "skhero" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneNameNormalizer: Generic names say nothing about the body" )
    try
    {
        CBoneNameNormalizer normalizer;
        const char* const generic[] = { "Bone_000", "Bone_065", "bone", "joint12", "Bone.L.001", "42", "Armature|Bone_7", "", "node_3" };
        for ( UInt32 i=0; i<9; ++i )
        {
            CBoneNameNormalizer::SBoneName name;
            normalizer.Normalize( generic[ i ], name );
            ASSERT_TRUE( name.isGeneric );
        }
        CBoneNameNormalizer::SBoneName name;
        normalizer.Normalize( "Bone_065", name );
        ASSERT_TRUE( 65 == name.GetIndex() );
        normalizer.Normalize( "tail_bone", name );
        ASSERT_FALSE( name.isGeneric );
        normalizer.Normalize( "Bone99999999999999999999", name );
        ASSERT_TRUE( 1 == name.numbers.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneNameNormalizer: The synonym table gives different words one meaning" )
    try
    {
        const TRigSynonymTablePtr synonyms = CRigBuiltInData::CreateSynonymTable();
        const char* const pairs[][ 2 ] = { { "Thigh", "UpLeg" }, { "calf", "LowerLeg" }, { "shin", "lower_leg" }, { "clavicle", "collar" },
                                           { "forearm", "LowerArm" }, { "pelvis", "Hips" }, { "pinky", "Little" }, { "HandIndex", "f_index" },
                                           { "ThighJnt", "upper leg" }, { "hind_thigh", "HindUpperLeg" } };
        CBoneNameNormalizer normalizer;
        for ( UInt32 i=0; i<10; ++i )
        {
            CBoneNameNormalizer::SBoneName a;
            CBoneNameNormalizer::SBoneName b;
            normalizer.Normalize( pairs[ i ][ 0 ], a );
            normalizer.Normalize( pairs[ i ][ 1 ], b );
            ASSERT_TRUE( synonyms->GetKey( a.words ) == synonyms->GetKey( b.words ) );
        }
        CBoneNameNormalizer::SBoneName a;
        CBoneNameNormalizer::SBoneName b;
        normalizer.Normalize( "UpperArm", a );
        normalizer.Normalize( "LowerArm", b );
        ASSERT_FALSE( synonyms->GetKey( a.words ) == synonyms->GetKey( b.words ) );
        CRigSynonymTable::TStringVector series;
        ASSERT_TRUE( synonyms->FindSeries( "spine", series ) && 3 == series.size() && series[ 2 ] == "upperchest" );
        ASSERT_TRUE( synonyms->FindSeries( "index", series ) && 3 == series.size() && series[ 1 ] == "index intermediate" );
        ASSERT_FALSE( synonyms->FindSeries( "head", series ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
