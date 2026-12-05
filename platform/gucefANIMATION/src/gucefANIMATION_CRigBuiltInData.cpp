/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CRigBuiltInData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A role in the compiled-in tables. Limits are in degrees, a negative swing means no limit */
struct SBuiltInRole
{
    const char* id;
    const char* parent;
    bool required;
    Float32 direction[ 3 ];
    Float32 swingFirst;
    Float32 swingSecond;
    Float32 twistMinimum;
    Float32 twistMaximum;
};

/** The names a family gives a role; for a sided table the left role, its right counterpart is derived */
struct SBuiltInAlias
{
    const char* role;
    const char* names;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#define NO_LIMIT    -1.0f, -1.0f, 0.0f, 0.0f
#define DIAGONAL    0.70710678f

/* centre roles and the left side of the humanoid; the right side mirrors the left */
static const SBuiltInRole g_humanoidRoles[] =
{
    { "Hips",                    "",                         true,  { 0, 0, 0 },    NO_LIMIT },
    { "Spine",                   "Hips",                     true,  { 0, 1, 0 },    30, 30, -30, 30 },
    { "Chest",                   "Spine",                    false, { 0, 1, 0 },    20, 20, -20, 20 },
    { "UpperChest",              "Chest",                    false, { 0, 1, 0 },    15, 15, -15, 15 },
    { "Neck",                    "UpperChest",               false, { 0, 1, 0 },    40, 40, -45, 45 },
    { "Head",                    "Neck",                     true,  { 0, 1, 0 },    40, 40, -50, 50 },
    { "Jaw",                     "Head",                     false, { 0, 0, 1 },    30, 10, -5, 5 },
    { "LeftEye",                 "Head",                     false, { 0, 0, 1 },    35, 35, 0, 0 },
    { "LeftShoulder",            "UpperChest",               false, { 1, 0, 0 },    30, 30, -10, 10 },
    { "LeftUpperArm",            "LeftShoulder",             true,  { 1, 0, 0 },    100, 90, -90, 90 },
    { "LeftLowerArm",            "LeftUpperArm",             true,  { 1, 0, 0 },    150, 150, -90, 90 },
    { "LeftHand",                "LeftLowerArm",             true,  { 1, 0, 0 },    80, 45, -20, 20 },
    { "LeftUpperLeg",            "Hips",                     true,  { 0, -1, 0 },   120, 60, -60, 60 },
    { "LeftLowerLeg",            "LeftUpperLeg",             true,  { 0, -1, 0 },   150, 150, -20, 20 },
    { "LeftFoot",                "LeftLowerLeg",             true,  { 0, 0, 1 },    50, 30, -20, 20 },
    { "LeftToes",                "LeftFoot",                 false, { 0, 0, 1 },    60, 10, -10, 10 },
    { "LeftThumbProximal",       "LeftHand",                 false, { DIAGONAL, 0, DIAGONAL }, 60, 40, -20, 20 },
    { "LeftThumbIntermediate",   "LeftThumbProximal",        false, { DIAGONAL, 0, DIAGONAL }, 80, 20, -10, 10 },
    { "LeftThumbDistal",         "LeftThumbIntermediate",    false, { DIAGONAL, 0, DIAGONAL }, 90, 10, -5, 5 },
    { "LeftIndexProximal",       "LeftHand",                 false, { 1, 0, 0 },    90, 25, -10, 10 },
    { "LeftIndexIntermediate",   "LeftIndexProximal",        false, { 1, 0, 0 },    110, 10, -5, 5 },
    { "LeftIndexDistal",         "LeftIndexIntermediate",    false, { 1, 0, 0 },    90, 10, -5, 5 },
    { "LeftMiddleProximal",      "LeftHand",                 false, { 1, 0, 0 },    90, 25, -10, 10 },
    { "LeftMiddleIntermediate",  "LeftMiddleProximal",       false, { 1, 0, 0 },    110, 10, -5, 5 },
    { "LeftMiddleDistal",        "LeftMiddleIntermediate",   false, { 1, 0, 0 },    90, 10, -5, 5 },
    { "LeftRingProximal",        "LeftHand",                 false, { 1, 0, 0 },    90, 25, -10, 10 },
    { "LeftRingIntermediate",    "LeftRingProximal",         false, { 1, 0, 0 },    110, 10, -5, 5 },
    { "LeftRingDistal",          "LeftRingIntermediate",     false, { 1, 0, 0 },    90, 10, -5, 5 },
    { "LeftLittleProximal",      "LeftHand",                 false, { 1, 0, 0 },    90, 25, -10, 10 },
    { "LeftLittleIntermediate",  "LeftLittleProximal",       false, { 1, 0, 0 },    110, 10, -5, 5 },
    { "LeftLittleDistal",        "LeftLittleIntermediate",   false, { 1, 0, 0 },    90, 10, -5, 5 }
};

/* twist helper roles: id, parent, the role whose twist is shared */
static const char* const g_humanoidTwistRoles[ 4 ][ 3 ] =
{
    { "LeftUpperArmTwist", "LeftUpperArm", "LeftLowerArm" },
    { "LeftLowerArmTwist", "LeftLowerArm", "LeftHand" },
    { "LeftUpperLegTwist", "LeftUpperLeg", "LeftLowerLeg" },
    { "LeftLowerLegTwist", "LeftLowerLeg", "LeftFoot" }
};

static const SBuiltInRole g_quadrupedRoles[] =
{
    { "Root",                    "",                         false, { 0, 0, 0 },    NO_LIMIT },
    { "Hips",                    "Root",                     true,  { 0, 0, 0 },    NO_LIMIT },
    { "Chest",                   "Spine",                    true,  { 0, 0, 1 },    NO_LIMIT },
    { "Head",                    "Neck",                     true,  { 0, 0, 1 },    50, 50, -45, 45 },
    { "Jaw",                     "Head",                     false, { 0, 0, 1 },    40, 10, -5, 5 },
    { "LeftEar",                 "Head",                     false, { 0, 1, 0 },    NO_LIMIT },
    { "LeftFrontShoulder",       "Chest",                    false, { 0, -1, 0 },   NO_LIMIT },
    { "LeftFrontUpperLeg",       "LeftFrontShoulder",        true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftFrontLowerLeg",       "LeftFrontUpperLeg",        true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftFrontFoot",           "LeftFrontLowerLeg",        true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftFrontToe",            "LeftFrontFoot",            false, { 0, 0, 1 },    NO_LIMIT },
    { "LeftHindUpperLeg",        "Hips",                     true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftHindLowerLeg",        "LeftHindUpperLeg",         true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftHindFoot",            "LeftHindLowerLeg",         true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftHindToe",             "LeftHindFoot",             false, { 0, 0, 1 },    NO_LIMIT }
};

static const SBuiltInRole g_birdRoles[] =
{
    { "Root",                    "",                         false, { 0, 0, 0 },    NO_LIMIT },
    { "Hips",                    "Root",                     true,  { 0, 0, 0 },    NO_LIMIT },
    { "Head",                    "Neck",                     true,  { 0, 0, 1 },    60, 60, -90, 90 },
    { "Beak",                    "Head",                     false, { 0, 0, 1 },    NO_LIMIT },
    { "LeftWingUpper",           "Spine",                    true,  { 1, 0, 0 },    NO_LIMIT },
    { "LeftWingLower",           "LeftWingUpper",            true,  { 1, 0, 0 },    NO_LIMIT },
    { "LeftWingHand",            "LeftWingLower",            false, { 1, 0, 0 },    NO_LIMIT },
    { "LeftUpperLeg",            "Hips",                     true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftLowerLeg",            "LeftUpperLeg",             true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftFoot",                "LeftLowerLeg",             true,  { 0, -1, 0 },   NO_LIMIT },
    { "LeftToes",                "LeftFoot",                 false, { 0, 0, 1 },    NO_LIMIT }
};

static const SBuiltInRole g_serpentRoles[] =
{
    { "Root",                    "",                         false, { 0, 0, 0 },    NO_LIMIT },
    { "Head",                    "Neck",                     false, { 0, 0, 1 },    50, 50, -45, 45 },
    { "Jaw",                     "Head",                     false, { 0, 0, 1 },    60, 10, -5, 5 },
    { "TailTip",                 "Body",                     false, { 0, 0, -1 },   NO_LIMIT }
};

static const SBuiltInAlias g_unrealAliases[] =
{
    { "Hips", "pelvis" }, { "Spine", "spine_01" }, { "Chest", "spine_02|spine_03" }, { "UpperChest", "spine_04|spine_05|spine_03" },
    { "Neck", "neck_01" }, { "Head", "head" }, { "Jaw", "jaw" },
    { "LeftEye", "eye_l" }, { "LeftShoulder", "clavicle_l" }, { "LeftUpperArm", "upperarm_l" }, { "LeftLowerArm", "lowerarm_l" }, { "LeftHand", "hand_l" },
    { "LeftUpperLeg", "thigh_l" }, { "LeftLowerLeg", "calf_l" }, { "LeftFoot", "foot_l" }, { "LeftToes", "ball_l" },
    { "LeftThumbProximal", "thumb_01_l" }, { "LeftThumbIntermediate", "thumb_02_l" }, { "LeftThumbDistal", "thumb_03_l" },
    { "LeftIndexProximal", "index_01_l" }, { "LeftIndexIntermediate", "index_02_l" }, { "LeftIndexDistal", "index_03_l" },
    { "LeftMiddleProximal", "middle_01_l" }, { "LeftMiddleIntermediate", "middle_02_l" }, { "LeftMiddleDistal", "middle_03_l" },
    { "LeftRingProximal", "ring_01_l" }, { "LeftRingIntermediate", "ring_02_l" }, { "LeftRingDistal", "ring_03_l" },
    { "LeftLittleProximal", "pinky_01_l" }, { "LeftLittleIntermediate", "pinky_02_l" }, { "LeftLittleDistal", "pinky_03_l" }
};

static const SBuiltInAlias g_unrealTwistAliases[] =
{
    { "LeftUpperArmTwist", "upperarm_twist_01_l" }, { "LeftLowerArmTwist", "lowerarm_twist_01_l" },
    { "LeftUpperLegTwist", "thigh_twist_01_l" }, { "LeftLowerLegTwist", "calf_twist_01_l" }
};

static const SBuiltInAlias g_mixamoAliases[] =
{
    { "Hips", "Hips" }, { "Spine", "Spine" }, { "Chest", "Spine1" }, { "UpperChest", "Spine2" }, { "Neck", "Neck" }, { "Head", "Head" }, { "Jaw", "Jaw" },
    { "LeftEye", "LeftEye" }, { "LeftShoulder", "LeftShoulder" }, { "LeftUpperArm", "LeftArm" }, { "LeftLowerArm", "LeftForeArm" }, { "LeftHand", "LeftHand" },
    { "LeftUpperLeg", "LeftUpLeg" }, { "LeftLowerLeg", "LeftLeg" }, { "LeftFoot", "LeftFoot" }, { "LeftToes", "LeftToeBase" },
    { "LeftThumbProximal", "LeftHandThumb1" }, { "LeftThumbIntermediate", "LeftHandThumb2" }, { "LeftThumbDistal", "LeftHandThumb3" },
    { "LeftIndexProximal", "LeftHandIndex1" }, { "LeftIndexIntermediate", "LeftHandIndex2" }, { "LeftIndexDistal", "LeftHandIndex3" },
    { "LeftMiddleProximal", "LeftHandMiddle1" }, { "LeftMiddleIntermediate", "LeftHandMiddle2" }, { "LeftMiddleDistal", "LeftHandMiddle3" },
    { "LeftRingProximal", "LeftHandRing1" }, { "LeftRingIntermediate", "LeftHandRing2" }, { "LeftRingDistal", "LeftHandRing3" },
    { "LeftLittleProximal", "LeftHandPinky1" }, { "LeftLittleIntermediate", "LeftHandPinky2" }, { "LeftLittleDistal", "LeftHandPinky3" }
};

/* Blender naming with .L and .R; the centre part differs between hand-made rigs and Rigify */
static const SBuiltInAlias g_blenderCentreAliases[] =
{
    { "Hips", "hips|pelvis" }, { "Spine", "spine" }, { "Chest", "chest" }, { "UpperChest", "upper_chest|chest.001" },
    { "Neck", "neck" }, { "Head", "head" }, { "Jaw", "jaw" }
};

static const SBuiltInAlias g_rigifyCentreAliases[] =
{
    { "Hips", "spine" }, { "Spine", "spine.001" }, { "Chest", "spine.002" }, { "UpperChest", "spine.003" },
    { "Neck", "spine.004" }, { "Head", "spine.006" }, { "Jaw", "jaw" }
};

static const SBuiltInAlias g_blenderLimbAliases[] =
{
    { "LeftEye", "eye.L" }, { "LeftShoulder", "shoulder.L" }, { "LeftUpperArm", "upper_arm.L" }, { "LeftLowerArm", "forearm.L" }, { "LeftHand", "hand.L" },
    { "LeftUpperLeg", "thigh.L" }, { "LeftLowerLeg", "shin.L" }, { "LeftFoot", "foot.L" }, { "LeftToes", "toe.L" },
    { "LeftThumbProximal", "thumb.01.L" }, { "LeftThumbIntermediate", "thumb.02.L" }, { "LeftThumbDistal", "thumb.03.L" },
    { "LeftIndexProximal", "f_index.01.L" }, { "LeftIndexIntermediate", "f_index.02.L" }, { "LeftIndexDistal", "f_index.03.L" },
    { "LeftMiddleProximal", "f_middle.01.L" }, { "LeftMiddleIntermediate", "f_middle.02.L" }, { "LeftMiddleDistal", "f_middle.03.L" },
    { "LeftRingProximal", "f_ring.01.L" }, { "LeftRingIntermediate", "f_ring.02.L" }, { "LeftRingDistal", "f_ring.03.L" },
    { "LeftLittleProximal", "f_pinky.01.L" }, { "LeftLittleIntermediate", "f_pinky.02.L" }, { "LeftLittleDistal", "f_pinky.03.L" }
};

static const SBuiltInAlias g_rigifyTwistAliases[] =
{
    { "LeftUpperArmTwist", "upper_arm.L.001" }, { "LeftLowerArmTwist", "forearm.L.001" },
    { "LeftUpperLegTwist", "thigh.L.001" }, { "LeftLowerLegTwist", "shin.L.001" }
};

/* Synty names the upper arm "Shoulder" and writes the fingers without a side, with " 1" on the right */
static const SBuiltInAlias g_syntyAliases[] =
{
    { "Hips", "Hips" }, { "Spine", "Spine_01" }, { "Chest", "Spine_02" }, { "UpperChest", "Spine_03" }, { "Neck", "Neck" }, { "Head", "Head" }, { "Jaw", "Jaw" },
    { "LeftEye", "Eye_L|Eyes_L" }, { "LeftShoulder", "Clavicle_L" }, { "LeftUpperArm", "Shoulder_L" }, { "LeftLowerArm", "Elbow_L" }, { "LeftHand", "Hand_L" },
    { "LeftUpperLeg", "UpperLeg_L" }, { "LeftLowerLeg", "LowerLeg_L" }, { "LeftFoot", "Ankle_L" }, { "LeftToes", "Ball_L" },
    { "LeftThumbProximal", "Thumb_01_L|Thumb_01" }, { "LeftThumbIntermediate", "Thumb_02_L|Thumb_02" }, { "LeftThumbDistal", "Thumb_03_L|Thumb_03" },
    { "LeftIndexProximal", "IndexFinger_01_L|IndexFinger_01" }, { "LeftIndexIntermediate", "IndexFinger_02_L|IndexFinger_02" }, { "LeftIndexDistal", "IndexFinger_03_L|IndexFinger_03" },
    { "LeftMiddleProximal", "Finger_01_L|Finger_01" }, { "LeftMiddleIntermediate", "Finger_02_L|Finger_02" }, { "LeftMiddleDistal", "Finger_03_L|Finger_03" }
};

static const SBuiltInAlias g_syntyRightFingerAliases[] =
{
    { "RightThumbProximal", "Thumb_01 1" }, { "RightThumbIntermediate", "Thumb_02 1" }, { "RightThumbDistal", "Thumb_03 1" },
    { "RightIndexProximal", "IndexFinger_01 1" }, { "RightIndexIntermediate", "IndexFinger_02 1" }, { "RightIndexDistal", "IndexFinger_03 1" },
    { "RightMiddleProximal", "Finger_01 1" }, { "RightMiddleIntermediate", "Finger_02 1" }, { "RightMiddleDistal", "Finger_03 1" }
};

/* Godot's humanoid profile starts the thumb at the metacarpal */
static const SBuiltInAlias g_godotThumbAliases[] =
{
    { "LeftThumbProximal", "LeftThumbMetacarpal" }, { "LeftThumbIntermediate", "LeftThumbProximal" }, { "LeftThumbDistal", "LeftThumbDistal" }
};

static const SBuiltInAlias g_quadrupedAliases[] =
{
    { "Root", "root" }, { "Hips", "hips|pelvis" }, { "Spine", "spine" }, { "Chest", "chest|ribcage" }, { "Neck", "neck" },
    { "Head", "head" }, { "Jaw", "jaw" }, { "Tail", "tail" }, { "LeftEar", "ear_l" },
    { "LeftFrontShoulder", "front_shoulder_l|scapula_l" },
    { "LeftFrontUpperLeg", "front_upper_leg_l|front_thigh_l|front_leg_upper_l" },
    { "LeftFrontLowerLeg", "front_lower_leg_l|front_shin_l|front_leg_lower_l" },
    { "LeftFrontFoot", "front_foot_l|front_paw_l|front_hoof_l" },
    { "LeftFrontToe", "front_toe_l|front_toes_l" },
    { "LeftHindUpperLeg", "hind_upper_leg_l|back_upper_leg_l|hind_thigh_l|back_thigh_l|hind_leg_upper_l" },
    { "LeftHindLowerLeg", "hind_lower_leg_l|back_lower_leg_l|hind_shin_l|back_shin_l|hind_leg_lower_l" },
    { "LeftHindFoot", "hind_foot_l|back_foot_l|hind_paw_l|back_paw_l|hind_hoof_l" },
    { "LeftHindToe", "hind_toe_l|back_toe_l|hind_toes_l" }
};

static const SBuiltInAlias g_birdAliases[] =
{
    { "Root", "root" }, { "Hips", "hips|pelvis" }, { "Spine", "spine" }, { "Neck", "neck" }, { "Head", "head" }, { "Beak", "beak|bill" }, { "Tail", "tail" },
    { "LeftWingUpper", "wing_upper_l|upper_wing_l|wing_01_l" },
    { "LeftWingLower", "wing_lower_l|lower_wing_l|wing_02_l" },
    { "LeftWingHand", "wing_hand_l|wing_03_l" },
    { "LeftWingFeathers", "feather_l|wing_feather_l" },
    { "LeftUpperLeg", "thigh_l|upper_leg_l" }, { "LeftLowerLeg", "shin_l|lower_leg_l" }, { "LeftFoot", "foot_l" }, { "LeftToes", "toes_l|toe_l" }
};

static const SBuiltInAlias g_serpentAliases[] =
{
    { "Root", "root" }, { "Head", "head" }, { "Jaw", "jaw" }, { "Neck", "neck" }, { "Body", "body|tail|spine|segment" },
    { "TailTip", "tail_tip|tail_end" }, { "Tongue", "tongue" }
};

#define COUNT_OF( array )   ( sizeof( array ) / sizeof( array[ 0 ] ) )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name of the right side counterpart of a name that starts with "Left"; empty for another name */
static CORE::CString
RightName( const CORE::CString& name )
{GUCEF_TRACE;

    if ( !name.StartsWith( "Left" ) )
        return CORE::CString::Empty;
    return CORE::CString( "Right" ) + ( name.C_String() + 4 );
}

/*-------------------------------------------------------------------------*/

static CRigRole
MakeRole( const SBuiltInRole& row )
{GUCEF_TRACE;

    CRigRole role;
    role.id = row.id;
    role.parent = row.parent;
    role.required = row.required;
    role.side = CORE::CString( row.id ).StartsWith( "Left" ) ? ROLESIDE_LEFT : ROLESIDE_CENTER;
    const Float32 length = static_cast< Float32 >( sqrt( row.direction[ 0 ] * row.direction[ 0 ] + row.direction[ 1 ] * row.direction[ 1 ] + row.direction[ 2 ] * row.direction[ 2 ] ) );
    if ( length > 0.0f )
        role.direction = MATH::TFloat32Vector3D( row.direction[ 0 ] / length, row.direction[ 1 ] / length, row.direction[ 2 ] / length );
    if ( row.swingFirst >= 0.0f )
        role.limit = CJointLimit::FromDegrees( row.swingFirst, row.swingSecond, row.twistMinimum, row.twistMaximum );
    return role;
}

/*-------------------------------------------------------------------------*/

/** Adds a role, and for a left role its right counterpart */
static void
AddWithMirror( CRigProfile& profile, const CRigRole& role )
{GUCEF_TRACE;

    if ( ROLESIDE_LEFT != role.side )
    {
        profile.AddRole( role );
        return;
    }
    CRigRole left = role;
    CRigRole right = role;
    left.mirror = RightName( role.id );
    right.id = left.mirror;
    right.mirror = role.id;
    right.side = ROLESIDE_RIGHT;
    const CORE::CString rightParent = RightName( role.parent );
    if ( !rightParent.IsNULLOrEmpty() )
        right.parent = rightParent;
    const CORE::CString rightDerive = RightName( role.deriveFrom );
    if ( !rightDerive.IsNULLOrEmpty() )
        right.deriveFrom = rightDerive;
    if ( role.HasDirection() )
        right.direction = MATH::TFloat32Vector3D( 0.0f - role.direction.x, role.direction.y, role.direction.z );
    if ( role.limit.enabled )
    {
        right.limit.twistMinimum = 0.0f - role.limit.twistMaximum;
        right.limit.twistMaximum = 0.0f - role.limit.twistMinimum;
    }
    profile.AddRole( left );
    profile.AddRole( right );
}

/*-------------------------------------------------------------------------*/

static void
AddChain( CRigProfile& profile, const char* id, const char* parent, bool required, UInt32 minimum, UInt32 maximum, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    const SBuiltInRole row = { id, parent, required, { x, y, z }, NO_LIMIT };
    CRigRole role = MakeRole( row );
    role.kind = ROLEKIND_CHAIN;
    role.chainMinimum = minimum;
    role.chainMaximum = maximum;
    AddWithMirror( profile, role );
}

/*-------------------------------------------------------------------------*/

/** A mask of whole subtrees of roles, the roles separated by '|' */
static void
AddSubtreeMask( CRigProfile& profile, const char* name, const char* roles )
{GUCEF_TRACE;

    CBoneMaskDefinition mask;
    const CORE::CString::StringVector parts = CORE::CString( roles ).ParseElements( '|', false );
    for ( size_t i=0; i<parts.size(); ++i )
        mask.AddRole( parts[ i ], 1.0f, true );
    profile.AddMask( name, mask );
}

/*-------------------------------------------------------------------------*/

static void
Publish( CRigBuiltInData::TProfileVector& profiles, const CORE::CTSharedPtr< CRigProfile, MT::CMutex >& profile )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > made( profile );
    if ( made->Finalize() )
        profiles.push_back( TRigProfilePtr( made ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CTSharedPtr< CRigProfile, MT::CMutex >
NewProfile( const char* id, const char* displayName, const char* referencePose, const char* heightRole, const char* rootRole )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile( GUCEF_NEW CRigProfile() );
    profile->id = id;
    profile->displayName = displayName;
    profile->referencePose = referencePose;
    profile->heightRole = heightRole;
    profile->rootRole = rootRole;
    return profile;
}

/*-------------------------------------------------------------------------*/

/** Marks the roles that carry translation, which retargeting scales with the height */
static void
AddRolesWithScaledRoots( CRigProfile& profile, const SBuiltInRole* rows, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
    {
        CRigRole role = MakeRole( rows[ i ] );
        if ( role.id == "Root" || role.id == "Hips" )
            role.translation = ROLETRANSLATION_SCALED;
        AddWithMirror( profile, role );
    }
}

/*-------------------------------------------------------------------------*/

static TRigProfilePtr
MakeHumanoid( void )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile = NewProfile( "humanoid", "Humanoid", "T", "Hips", "Hips" );
    AddRolesWithScaledRoots( *profile.GetPointerAlways(), g_humanoidRoles, COUNT_OF( g_humanoidRoles ) );
    for ( UInt32 i=0; i<4; ++i )
    {
        CRigRole role;
        role.id = g_humanoidTwistRoles[ i ][ 0 ];
        role.parent = g_humanoidTwistRoles[ i ][ 1 ];
        role.deriveFrom = g_humanoidTwistRoles[ i ][ 2 ];
        role.twistFraction = 0.5f;
        role.kind = ROLEKIND_DERIVED;
        role.side = ROLESIDE_LEFT;
        AddWithMirror( *profile.GetPointerAlways(), role );
    }
    AddSubtreeMask( *profile.GetPointerAlways(), "upper-body", "Spine" );
    CBoneMaskDefinition lower;
    lower.AddRole( "Hips" );
    lower.AddRole( "LeftUpperLeg", 1.0f, true );
    lower.AddRole( "RightUpperLeg", 1.0f, true );
    profile->AddMask( "lower-body", lower );
    AddSubtreeMask( *profile.GetPointerAlways(), "arms", "LeftShoulder|RightShoulder" );
    AddSubtreeMask( *profile.GetPointerAlways(), "left-arm", "LeftShoulder" );
    AddSubtreeMask( *profile.GetPointerAlways(), "right-arm", "RightShoulder" );
    AddSubtreeMask( *profile.GetPointerAlways(), "head", "Neck" );
    AddSubtreeMask( *profile.GetPointerAlways(), "fingers",
                    "LeftThumbProximal|LeftIndexProximal|LeftMiddleProximal|LeftRingProximal|LeftLittleProximal|"
                    "RightThumbProximal|RightIndexProximal|RightMiddleProximal|RightRingProximal|RightLittleProximal" );
    const char* const families[] = { "humanoid.unity", "humanoid.unreal", "humanoid.mixamo", "humanoid.blender", "humanoid.synty", "humanoid.godot", "humanoid.rigify" };
    for ( size_t i=0; i<COUNT_OF( families ); ++i )
        profile->aliasTableIds.push_back( families[ i ] );
    profile->muscleTableId = "humanoid.muscles";

    profile->Finalize();
    return TRigProfilePtr( profile );
}

/*-------------------------------------------------------------------------*/

static TRigProfilePtr
MakeQuadruped( void )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile = NewProfile( "quadruped", "Quadruped", "standing", "Hips", "Hips" );
    CRigProfile& p = *profile.GetPointerAlways();
    AddRolesWithScaledRoots( p, g_quadrupedRoles, COUNT_OF( g_quadrupedRoles ) );
    AddChain( p, "Spine", "Hips", false, 1, 32, 0, 0, 1 );
    AddChain( p, "Neck", "Chest", false, 1, 64, 0, DIAGONAL, DIAGONAL );
    AddChain( p, "Tail", "Hips", false, 1, 64, 0, 0, -1 );
    AddSubtreeMask( p, "head", "Neck" );
    AddSubtreeMask( p, "tail", "Tail" );
    AddSubtreeMask( p, "front-legs", "LeftFrontShoulder|RightFrontShoulder" );
    AddSubtreeMask( p, "hind-legs", "LeftHindUpperLeg|RightHindUpperLeg" );
    p.aliasTableIds.push_back( "quadruped.generic" );
    p.Finalize();
    return TRigProfilePtr( profile );
}

/*-------------------------------------------------------------------------*/

static TRigProfilePtr
MakeBird( void )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile = NewProfile( "bird", "Bird", "wings spread", "Hips", "Hips" );
    CRigProfile& p = *profile.GetPointerAlways();
    AddRolesWithScaledRoots( p, g_birdRoles, COUNT_OF( g_birdRoles ) );
    AddChain( p, "Spine", "Hips", false, 1, 32, 0, DIAGONAL, DIAGONAL );
    AddChain( p, "Neck", "Spine", false, 1, 64, 0, DIAGONAL, DIAGONAL );
    AddChain( p, "Tail", "Hips", false, 1, 32, 0, 0, -1 );
    AddChain( p, "LeftWingFeathers", "LeftWingHand", false, 1, 32, 0, 0, -1 );
    AddSubtreeMask( p, "head", "Neck" );
    AddSubtreeMask( p, "tail", "Tail" );
    AddSubtreeMask( p, "wings", "LeftWingUpper|RightWingUpper" );
    AddSubtreeMask( p, "legs", "LeftUpperLeg|RightUpperLeg" );
    p.aliasTableIds.push_back( "bird.generic" );
    p.Finalize();
    return TRigProfilePtr( profile );
}

/*-------------------------------------------------------------------------*/

static TRigProfilePtr
MakeSerpent( void )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile = NewProfile( "serpent", "Serpent", "straight", "Root", "Root" );
    CRigProfile& p = *profile.GetPointerAlways();
    AddRolesWithScaledRoots( p, g_serpentRoles, COUNT_OF( g_serpentRoles ) );
    AddChain( p, "Neck", "Root", false, 1, 64, 0, 0, 1 );
    AddChain( p, "Body", "Root", true, 2, 256, 0, 0, -1 );
    AddChain( p, "Tongue", "Head", false, 1, 16, 0, 0, 1 );
    AddSubtreeMask( p, "head", "Neck" );
    AddSubtreeMask( p, "body", "Body" );
    p.aliasTableIds.push_back( "serpent.generic" );
    p.Finalize();
    return TRigProfilePtr( profile );
}

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CRigAliasTable, MT::CMutex > TMutableAliasTablePtr;

static TMutableAliasTablePtr
NewTable( const char* id, const char* profile )
{GUCEF_TRACE;

    TMutableAliasTablePtr table( GUCEF_NEW CRigAliasTable() );
    table->id = id;
    table->profileId = profile;
    return table;
}

/*-------------------------------------------------------------------------*/

/** The right counterparts of names: a final "_l", "_L" or ".L", an inner ".L." and "Left" become their right forms, names without a side stay */
static CORE::CString
RightAliases( const CORE::CString& names )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = names.ParseElements( '|', false );
    CORE::CString result;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        CORE::CString name = parts[ i ].ReplaceSubstr( "Left", "Right" ).ReplaceSubstr( ".L.", ".R." );
        if ( name.EndsWith( "_l" ) )
            name = name.CutChars( 2, false ) + "_r";
        else
        if ( name.EndsWith( "_L" ) )
            name = name.CutChars( 2, false ) + "_R";
        else
        if ( name.EndsWith( ".L" ) )
            name = name.CutChars( 2, false ) + ".R";
        if ( i > 0 )
            result += '|';
        result += name;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** Adds rows; a row of a left role also gives its right counterpart */
static void
AddRows( CRigAliasTable& table, const SBuiltInAlias* rows, size_t count, bool derived = false )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
    {
        const CORE::CString role( rows[ i ].role );
        const CORE::CString names( rows[ i ].names );
        const CORE::CString right = RightName( role );
        if ( derived )
        {
            table.AddDerivedAliases( role, names );
            if ( !right.IsNULLOrEmpty() )
                table.AddDerivedAliases( right, RightAliases( names ) );
        }
        else
        {
            table.AddAliases( role, names );
            if ( !right.IsNULLOrEmpty() )
                table.AddAliases( right, RightAliases( names ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
AddIgnore( CRigAliasTable& table, const char* patterns )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = CORE::CString( patterns ).ParseElements( '|', false );
    table.ignore.insert( table.ignore.end(), parts.begin(), parts.end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigBuiltInData::CreateProfiles( TProfileVector& profiles )
{GUCEF_TRACE;

    profiles.push_back( MakeHumanoid() );
    profiles.push_back( MakeQuadruped() );
    profiles.push_back( MakeBird() );
    profiles.push_back( MakeSerpent() );
    Publish( profiles, NewProfile( "custom", "Custom template", "", "", "" ) );
}

/*-------------------------------------------------------------------------*/

void
CRigBuiltInData::CreateAliasTables( TAliasTableVector& tables )
{GUCEF_TRACE;

    const TRigProfilePtr humanoid = MakeHumanoid();

    // Unity: the role ids are the names of HumanBodyBones
    TMutableAliasTablePtr unity = NewTable( "humanoid.unity", "humanoid" );
    TMutableAliasTablePtr godot = NewTable( "humanoid.godot", "humanoid" );
    for ( UInt32 i=0; i<humanoid->GetRoleCount(); ++i )
    {
        const CRigRole& role = humanoid->GetRole( i );
        if ( ROLEKIND_DERIVED == role.kind )
            continue;
        unity->AddAliases( role.id, role.id );
        if ( role.id.HasSubstr( "Thumb", true ) < 0 )
            godot->AddAliases( role.id, role.id );
    }
    AddRows( *godot.GetPointerAlways(), g_godotThumbAliases, COUNT_OF( g_godotThumbAliases ) );
    AddIgnore( *godot.GetPointerAlways(), "root" );

    TMutableAliasTablePtr unreal = NewTable( "humanoid.unreal", "humanoid" );
    AddRows( *unreal.GetPointerAlways(), g_unrealAliases, COUNT_OF( g_unrealAliases ) );
    AddRows( *unreal.GetPointerAlways(), g_unrealTwistAliases, COUNT_OF( g_unrealTwistAliases ), true );
    AddIgnore( *unreal.GetPointerAlways(), "root|ik_*|*_twist_*|*_metacarpal_*|*correctiveroot*|interaction|center_of_mass|weapon_*" );

    TMutableAliasTablePtr mixamo = NewTable( "humanoid.mixamo", "humanoid" );
    mixamo->prefixes.push_back( "mixamorig:" );
    AddRows( *mixamo.GetPointerAlways(), g_mixamoAliases, COUNT_OF( g_mixamoAliases ) );
    AddIgnore( *mixamo.GetPointerAlways(), "headtop_end|*thumb4|*index4|*middle4|*ring4|*pinky4|*toe_end" );

    TMutableAliasTablePtr blender = NewTable( "humanoid.blender", "humanoid" );
    AddRows( *blender.GetPointerAlways(), g_blenderCentreAliases, COUNT_OF( g_blenderCentreAliases ) );
    AddRows( *blender.GetPointerAlways(), g_blenderLimbAliases, COUNT_OF( g_blenderLimbAliases ) );
    AddIgnore( *blender.GetPointerAlways(), "root|heel*|palm*|breast*|pelvis.l|pelvis.r|*_end" );

    TMutableAliasTablePtr rigify = NewTable( "humanoid.rigify", "humanoid" );
    AddRows( *rigify.GetPointerAlways(), g_rigifyCentreAliases, COUNT_OF( g_rigifyCentreAliases ) );
    AddRows( *rigify.GetPointerAlways(), g_blenderLimbAliases, COUNT_OF( g_blenderLimbAliases ) );
    AddRows( *rigify.GetPointerAlways(), g_rigifyTwistAliases, COUNT_OF( g_rigifyTwistAliases ), true );
    AddIgnore( *rigify.GetPointerAlways(), "root|spine.005|heel*|palm*|breast*|pelvis.l|pelvis.r|*_end" );

    TMutableAliasTablePtr synty = NewTable( "humanoid.synty", "humanoid" );
    AddRows( *synty.GetPointerAlways(), g_syntyAliases, COUNT_OF( g_syntyAliases ) );
    AddRows( *synty.GetPointerAlways(), g_syntyRightFingerAliases, COUNT_OF( g_syntyRightFingerAliases ) );
    AddIgnore( *synty.GetPointerAlways(), "root|thumb_04*|indexfinger_04*|finger_04*|toes_*|eyebrows|*_end" );

    TMutableAliasTablePtr quadruped = NewTable( "quadruped.generic", "quadruped" );
    AddRows( *quadruped.GetPointerAlways(), g_quadrupedAliases, COUNT_OF( g_quadrupedAliases ) );
    TMutableAliasTablePtr bird = NewTable( "bird.generic", "bird" );
    AddRows( *bird.GetPointerAlways(), g_birdAliases, COUNT_OF( g_birdAliases ) );
    TMutableAliasTablePtr serpent = NewTable( "serpent.generic", "serpent" );
    AddRows( *serpent.GetPointerAlways(), g_serpentAliases, COUNT_OF( g_serpentAliases ) );

    const TMutableAliasTablePtr* const all[] = { &unity, &unreal, &mixamo, &blender, &synty, &godot, &rigify, &quadruped, &bird, &serpent };
    for ( size_t i=0; i<COUNT_OF( all ); ++i )
    {
        TMutableAliasTablePtr table( *all[ i ] );
        tables.push_back( TRigAliasTablePtr( table ) );
    }
}

/*-------------------------------------------------------------------------*/

TRigSynonymTablePtr
CRigBuiltInData::CreateSynonymTable( void )
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigSynonymTable, MT::CMutex > table( GUCEF_NEW CRigSynonymTable() );
    table->id = "generic";

    static const char* const words[][ 2 ] =
    {
        { "hips", "hip|pelvis" },
        { "upperleg", "upleg|thigh" },
        { "lowerleg", "calf|shin|leg|knee" },
        { "upperarm", "uparm|arm|bicep|humerus" },
        { "lowerarm", "forearm|elbow" },
        { "shoulder", "clavicle|collar|collarbone" },
        { "hand", "wrist" },
        { "foot", "ankle" },
        { "toes", "toe|toebase|ball" },
        { "thumb", "handthumb|thumbfinger|fthumb" },
        { "index", "indexfinger|handindex|findex|pointer" },
        { "middle", "middlefinger|handmiddle|fmiddle|midfinger" },
        { "ring", "ringfinger|handring|fring" },
        { "little", "pinky|pinkie|littlefinger|pinkyfinger|handpinky|handlittle|fpinky" },
        { "chest", "thorax|ribcage" },
        { "upperchest", "chestupper" },
        { "spine", "abdomen" },
        { "head", "skull" },
        { "eye", "eyeball" },
        { "jaw", "mandible" },
        { "hind", "rear" },
        { "front", "fore" },
        { "beak", "bill" },
        { "body", "segment" }
    };
    for ( size_t i=0; i<COUNT_OF( words ); ++i )
        table->AddSynonyms( words[ i ][ 0 ], words[ i ][ 1 ] );

    table->AddNoiseWords( "jnt|jt|joint|bn|bone|def|sk|bind|skin" );
    table->AddExclusionWords( "end|tip|nub|twist|ik|fk|pole|target|roll|helper|ctrl|control|offset|socket|attach|null|dummy|aux|weapon|prop|cloth|hair" );

    table->AddSeries( "spine", "spine|chest|upper chest" );
    table->AddSeries( "neck", "neck" );
    table->AddSeries( "toes", "toes" );
    static const char* const fingers[] = { "thumb", "index", "middle", "ring", "little" };
    for ( size_t i=0; i<COUNT_OF( fingers ); ++i )
    {
        const CORE::CString finger( fingers[ i ] );
        table->AddSeries( finger, finger + " proximal|" + finger + " intermediate|" + finger + " distal" );
    }
    return TRigSynonymTablePtr( table );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
