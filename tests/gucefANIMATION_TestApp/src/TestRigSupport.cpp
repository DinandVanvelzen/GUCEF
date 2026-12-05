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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#include "TestRigSupport.h"

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

struct STestRole
{
    const char* role;
    const char* parent;
    const char* names[ TESTNAMING_COUNT ];  /* {Side} Left/Right, {S} L/R, {s} l/r, {one} nothing/" 1"; NULL: no bone */
};

#define NONE GUCEF_NULL

/* centre roles and the left side, parents before children; columns follow ETestNaming */
static const STestRole g_testRoles[] =
{
    { "Hips", "", { "Hips", "pelvis", "pelvis", "mixamorig:Hips", "hips", "DEF-spine", "Hips", "Hips", "Bip01 Pelvis" } },
    { "Spine", "Hips", { "Spine", "spine_01", "spine_01", "mixamorig:Spine", "spine", "DEF-spine.001", "Spine_01", "Spine", "Bip01 Spine" } },
    { "Chest", "Spine", { "Chest", "spine_02", "spine_02", "mixamorig:Spine1", "chest", "DEF-spine.002", "Spine_02", "Chest", "Bip01 Spine1" } },
    { "UpperChest", "Chest", { "UpperChest", "spine_03", "spine_04", "mixamorig:Spine2", "upper_chest", "DEF-spine.003", "Spine_03", "UpperChest", "Bip01 Spine2" } },
    { "Neck", "UpperChest", { "Neck", "neck_01", "neck_01", "mixamorig:Neck", "neck", "DEF-spine.004", "Neck", "Neck", "Bip01 Neck" } },
    { "Head", "Neck", { "Head", "head", "head", "mixamorig:Head", "head", "DEF-spine.006", "Head", "Head", "Bip01 Head" } },
    { "LeftEye", "Head", { "{Side}Eye", "eye_{s}", "eye_{s}", "mixamorig:{Side}Eye", "eye.{S}", "DEF-eye.{S}", "Eye_{S}", "{Side}Eye", NONE } },
    { "LeftShoulder", "UpperChest", { "{Side}Shoulder", "clavicle_{s}", "clavicle_{s}", "mixamorig:{Side}Shoulder", "shoulder.{S}", "DEF-shoulder.{S}", "Clavicle_{S}", "{Side}Shoulder", "Bip01 {S} Clavicle" } },
    { "LeftUpperArm", "LeftShoulder", { "{Side}UpperArm", "upperarm_{s}", "upperarm_{s}", "mixamorig:{Side}Arm", "upper_arm.{S}", "DEF-upper_arm.{S}", "Shoulder_{S}", "{Side}UpperArm", "Bip01 {S} UpperArm" } },
    { "LeftLowerArm", "LeftUpperArm", { "{Side}LowerArm", "lowerarm_{s}", "lowerarm_{s}", "mixamorig:{Side}ForeArm", "forearm.{S}", "DEF-forearm.{S}", "Elbow_{S}", "{Side}LowerArm", "Bip01 {S} Forearm" } },
    { "LeftHand", "LeftLowerArm", { "{Side}Hand", "hand_{s}", "hand_{s}", "mixamorig:{Side}Hand", "hand.{S}", "DEF-hand.{S}", "Hand_{S}", "{Side}Hand", "Bip01 {S} Hand" } },
    { "LeftUpperLeg", "Hips", { "{Side}UpperLeg", "thigh_{s}", "thigh_{s}", "mixamorig:{Side}UpLeg", "thigh.{S}", "DEF-thigh.{S}", "UpperLeg_{S}", "{Side}UpperLeg", "Bip01 {S} Thigh" } },
    { "LeftLowerLeg", "LeftUpperLeg", { "{Side}LowerLeg", "calf_{s}", "calf_{s}", "mixamorig:{Side}Leg", "shin.{S}", "DEF-shin.{S}", "LowerLeg_{S}", "{Side}LowerLeg", "Bip01 {S} Calf" } },
    { "LeftFoot", "LeftLowerLeg", { "{Side}Foot", "foot_{s}", "foot_{s}", "mixamorig:{Side}Foot", "foot.{S}", "DEF-foot.{S}", "Ankle_{S}", "{Side}Foot", "Bip01 {S} Foot" } },
    { "LeftToes", "LeftFoot", { "{Side}Toes", "ball_{s}", "ball_{s}", "mixamorig:{Side}ToeBase", "toe.{S}", "DEF-toe.{S}", "Ball_{S}", "{Side}Toes", "Bip01 {S} Toe0" } },
    { "LeftThumbProximal", "LeftHand", { "{Side} Thumb Proximal", "thumb_01_{s}", "thumb_01_{s}", "mixamorig:{Side}HandThumb1", "thumb.01.{S}", "DEF-thumb.01.{S}", "Thumb_01{one}", "{Side}ThumbMetacarpal", NONE } },
    { "LeftThumbIntermediate", "LeftThumbProximal", { "{Side} Thumb Intermediate", "thumb_02_{s}", "thumb_02_{s}", "mixamorig:{Side}HandThumb2", "thumb.02.{S}", "DEF-thumb.02.{S}", "Thumb_02{one}", "{Side}ThumbProximal", NONE } },
    { "LeftThumbDistal", "LeftThumbIntermediate", { "{Side} Thumb Distal", "thumb_03_{s}", "thumb_03_{s}", "mixamorig:{Side}HandThumb3", "thumb.03.{S}", "DEF-thumb.03.{S}", "Thumb_03{one}", "{Side}ThumbDistal", NONE } },
    { "LeftIndexProximal", "LeftHand", { "{Side} Index Proximal", "index_01_{s}", "index_01_{s}", "mixamorig:{Side}HandIndex1", "f_index.01.{S}", "DEF-f_index.01.{S}", "IndexFinger_01{one}", "{Side}IndexProximal", NONE } },
    { "LeftIndexIntermediate", "LeftIndexProximal", { "{Side} Index Intermediate", "index_02_{s}", "index_02_{s}", "mixamorig:{Side}HandIndex2", "f_index.02.{S}", "DEF-f_index.02.{S}", "IndexFinger_02{one}", "{Side}IndexIntermediate", NONE } },
    { "LeftIndexDistal", "LeftIndexIntermediate", { "{Side} Index Distal", "index_03_{s}", "index_03_{s}", "mixamorig:{Side}HandIndex3", "f_index.03.{S}", "DEF-f_index.03.{S}", "IndexFinger_03{one}", "{Side}IndexDistal", NONE } },
    { "LeftMiddleProximal", "LeftHand", { "{Side} Middle Proximal", "middle_01_{s}", "middle_01_{s}", "mixamorig:{Side}HandMiddle1", "f_middle.01.{S}", "DEF-f_middle.01.{S}", "Finger_01{one}", "{Side}MiddleProximal", NONE } },
    { "LeftRingProximal", "LeftHand", { "{Side} Ring Proximal", "ring_01_{s}", "ring_01_{s}", "mixamorig:{Side}HandRing1", "f_ring.01.{S}", "DEF-f_ring.01.{S}", NONE, "{Side}RingProximal", NONE } },
    { "LeftLittleProximal", "LeftHand", { "{Side} Little Proximal", "pinky_01_{s}", "pinky_01_{s}", "mixamorig:{Side}HandPinky1", "f_pinky.01.{S}", "DEF-f_pinky.01.{S}", NONE, "{Side}LittleProximal", NONE } },
    { "LeftLittleIntermediate", "LeftLittleProximal", { "{Side} Little Intermediate", "pinky_02_{s}", "pinky_02_{s}", "mixamorig:{Side}HandPinky2", "f_pinky.02.{S}", "DEF-f_pinky.02.{S}", NONE, "{Side}LittleIntermediate", NONE } }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Expand( const char* pattern, bool right )
{
    CORE::CString name( pattern );
    name = name.ReplaceSubstr( "{Side}", right ? "Right" : "Left" );
    name = name.ReplaceSubstr( "{S}", right ? "R" : "L" );
    name = name.ReplaceSubstr( "{s}", right ? "r" : "l" );
    return name.ReplaceSubstr( "{one}", right ? " 1" : "" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
RightOf( const char* role )
{
    const CORE::CString name( role );
    return name.StartsWith( "Left" ) ? CORE::CString( "Right" ) + ( role + 4 ) : name;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestRig::CTestRig( void )
    : m_builder()
    , m_index()
    , m_model()
{
}

/*-------------------------------------------------------------------------*/

void
CTestRig::AddLocal( const CORE::CString& name, const CORE::CString& parent, const MATH::TFloat32Transform3D& local, const char* roleHint )
{
    Int32 parentIndex = -1;
    MATH::TFloat32Transform3D parentModel;
    TIndexMap::const_iterator found = m_index.find( parent );
    if ( found != m_index.end() )
    {
        parentIndex = (*found).second;
        parentModel = m_model[ parent ];
    }
    const UInt32 index = m_builder.AddBone( name, parentIndex, local );
    if ( '\0' != *roleHint )
        m_builder.SetRoleHint( index, roleHint );
    m_index[ name ] = static_cast< Int32 >( index );
    m_model[ name ] = parentIndex >= 0 ? MATH::TFloat32Transform3D::Combine( parentModel, local ) : local;
}

/*-------------------------------------------------------------------------*/

void
CTestRig::Add( const CORE::CString& name, const CORE::CString& parent, const char* roleHint )
{
    MATH::TFloat32Transform3D bind;
    bind.position = MATH::TFloat32Vector3D( 0.0f, 0.1f, 0.0f );
    AddLocal( name, parent, bind, roleHint );
}

/*-------------------------------------------------------------------------*/

void
CTestRig::AddAt( const CORE::CString& name                  ,
                 const CORE::CString& parent                ,
                 const MATH::TFloat32Vector3D& position     ,
                 const MATH::TFloat32Quaternion& rotation   ,
                 const char* roleHint                       )
{
    MATH::TFloat32Transform3D model;
    model.position = position;
    model.rotation = rotation;
    TTransformMap::const_iterator found = m_model.find( parent );
    const MATH::TFloat32Transform3D local = found != m_model.end() ? MATH::TFloat32Transform3D::Combine( (*found).second.Inverse(), model ) : model;
    AddLocal( name, parent, local, roleHint );
}

/*-------------------------------------------------------------------------*/

bool
CTestRig::Build( CSkeletonDefinition& skeleton, const char* id )
{
    m_builder.SetId( id );
    return m_builder.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

const char*
TestNamingFamily( ETestNaming naming )
{
    static const char* const families[ TESTNAMING_COUNT ] = { "humanoid.unity", "humanoid.unreal", "humanoid.unreal", "humanoid.mixamo",
                                                             "humanoid.blender", "humanoid.rigify", "humanoid.synty", "humanoid.godot", "" };
    return families[ naming ];
}

/*-------------------------------------------------------------------------*/

void
AddTestHumanoid( CTestRig& rig, ETestNaming naming, TTestRoleMap& expected, bool withLegs )
{
    expected.clear();
    TTestRoleMap boneOfRole;        // for the parents: a role without bone passes on its parent's bone
    CORE::CString top;
    if ( TESTNAMING_UNREAL4 == naming || TESTNAMING_UNREAL5 == naming || TESTNAMING_SYNTY == naming || TESTNAMING_GODOT == naming )
    {
        top = TESTNAMING_SYNTY == naming || TESTNAMING_GODOT == naming ? "Root" : "root";
        rig.Add( top );
    }
    if ( TESTNAMING_MIXAMO == naming || TESTNAMING_RIGIFY == naming )
    {
        top = TESTNAMING_MIXAMO == naming ? "Armature" : "metarig";
        rig.Add( top );
    }

    const size_t count = sizeof( g_testRoles ) / sizeof( g_testRoles[ 0 ] );
    for ( UInt32 side=0; side<2; ++side )
    {
        const bool right = 1 == side;
        for ( size_t i=0; i<count; ++i )
        {
            const STestRole& row = g_testRoles[ i ];
            const bool sided = CORE::CString( row.role ).StartsWith( "Left" );
            if ( right && !sided )
                continue;
            if ( !withLegs && ( CORE::CString( row.role ).HasSubstr( "Leg", true ) >= 0 || CORE::CString( row.role ).HasSubstr( "Foot", true ) >= 0 ||
                                CORE::CString( row.role ).HasSubstr( "Toes", true ) >= 0 ) )
                continue;
            const CORE::CString role = right ? RightOf( row.role ) : CORE::CString( row.role );
            const CORE::CString parentRole = right ? RightOf( row.parent ) : CORE::CString( row.parent );
            const CORE::CString parent = parentRole.IsNULLOrEmpty() ? top : boneOfRole[ parentRole ];
            if ( GUCEF_NULL == row.names[ naming ] )
            {
                boneOfRole[ role ] = parent;
                continue;
            }
            const CORE::CString bone = Expand( row.names[ naming ], right );
            rig.Add( bone, parent );
            boneOfRole[ role ] = bone;
            expected[ role ] = bone;
        }

        // the extra bones of the conventions
        const CORE::CString head = boneOfRole[ "Head" ];
        const CORE::CString hand = boneOfRole[ right ? "RightHand" : "LeftHand" ];
        const CORE::CString upperArm = boneOfRole[ right ? "RightUpperArm" : "LeftUpperArm" ];
        switch ( naming )
        {
            case TESTNAMING_MIXAMO:
            {
                if ( !right )
                    rig.Add( "mixamorig:HeadTop_End", head );
                rig.Add( Expand( "mixamorig:{Side}HandThumb4", right ), boneOfRole[ right ? "RightThumbDistal" : "LeftThumbDistal" ] );
                rig.Add( Expand( "mixamorig:{Side}HandIndex4", right ), boneOfRole[ right ? "RightIndexDistal" : "LeftIndexDistal" ] );
                if ( withLegs )
                    rig.Add( Expand( "mixamorig:{Side}Toe_End", right ), boneOfRole[ right ? "RightToes" : "LeftToes" ] );
                break;
            }
            case TESTNAMING_UNREAL4:
            case TESTNAMING_UNREAL5:
            {
                if ( !right )
                {
                    rig.Add( "ik_hand_root", top );
                    rig.Add( "ik_foot_root", top );
                }
                rig.Add( Expand( "ik_hand_{s}", right ), "ik_hand_root" );
                rig.Add( Expand( "ik_foot_{s}", right ), "ik_foot_root" );
                const CORE::CString twist = Expand( "upperarm_twist_01_{s}", right );
                rig.Add( twist, upperArm );
                expected[ right ? "RightUpperArmTwist" : "LeftUpperArmTwist" ] = twist;
                if ( TESTNAMING_UNREAL5 == naming )
                {
                    rig.Add( Expand( "upperarm_twist_02_{s}", right ), upperArm );
                    rig.Add( Expand( "index_metacarpal_{s}", right ), hand );
                    if ( !right )
                    {
                        rig.Add( "spine_03", boneOfRole[ "Chest" ] );
                        rig.Add( "spine_05", boneOfRole[ "UpperChest" ] );
                        rig.Add( "neck_02", boneOfRole[ "Neck" ] );
                    }
                }
                break;
            }
            case TESTNAMING_RIGIFY:
            {
                if ( !right )
                    rig.Add( "DEF-spine.005", boneOfRole[ "Neck" ] );
                const CORE::CString twist = Expand( "DEF-upper_arm.{S}.001", right );
                rig.Add( twist, upperArm );
                expected[ right ? "RightUpperArmTwist" : "LeftUpperArmTwist" ] = twist;
                rig.Add( Expand( "DEF-palm.01.{S}", right ), hand );
                break;
            }
            case TESTNAMING_SYNTY:
            {
                if ( !right )
                    rig.Add( "Eyebrows", head );
                if ( withLegs )
                    rig.Add( Expand( "Toes_{S}", right ), boneOfRole[ right ? "RightToes" : "LeftToes" ] );
                break;
            }
            default:
                break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
AddTestChain( CTestRig& rig, const char* prefix, UInt32 count, const CORE::CString& parent, CORE::CString::StringVector& names )
{
    names.clear();
    CORE::CString above = parent;
    for ( UInt32 i=1; i<=count; ++i )
    {
        const CORE::CString name = CORE::CString( prefix ) + ( i < 10 ? "0" : "" ) + CORE::UInt32ToString( i );
        rig.Add( name, above );
        names.push_back( name );
        above = name;
    }
}

/*-------------------------------------------------------------------------*/

STestBodyOptions::STestBodyOptions( void )
    : generic( true )
    , legs( true )
    , fingers( true )
    , tail( 0 )
    , armDrop( 0.0f )
    , handRoll( 0.0f )
    , noise( 0.0f )
    , seed( 1 )
    , turnedFrames( false )
    , mislabelArms( false )
    , facingBack( false )
    , hints( GUCEF_NULL )
{
}

/*-------------------------------------------------------------------------*/

namespace {

enum ETestBodyPart
{
    PART_CENTER = 0 ,
    PART_SIDE       ,   /* left side, mirrored for the right */
    PART_ARM        ,   /* turned by the arm drop, below the shoulder */
    PART_FINGER     ,   /* turned by the hand roll and the arm drop */
    PART_LEG
};

struct STestBodyJoint
{
    const char* name;       /* role id, or a name for a bone without role (starts with '-') */
    const char* parent;
    Float32 x, y, z;
    ETestBodyPart part;
};

static const STestBodyJoint g_testBody[] =
{
    { "Hips", "", 0.0f, 1.0f, 0.0f, PART_CENTER },
    { "Spine", "Hips", 0.0f, 1.1f, 0.0f, PART_CENTER },
    { "Chest", "Spine", 0.0f, 1.25f, 0.0f, PART_CENTER },
    { "UpperChest", "Chest", 0.0f, 1.38f, 0.0f, PART_CENTER },
    { "Neck", "UpperChest", 0.0f, 1.52f, 0.0f, PART_CENTER },
    { "Head", "Neck", 0.0f, 1.62f, 0.0f, PART_CENTER },
    { "-HeadTop", "Head", 0.0f, 1.80f, 0.0f, PART_CENTER },
    { "Jaw", "Head", 0.0f, 1.58f, 0.07f, PART_CENTER },
    { "LeftEye", "Head", 0.045f, 1.68f, 0.08f, PART_SIDE },
    { "LeftShoulder", "UpperChest", 0.07f, 1.45f, 0.0f, PART_SIDE },
    { "LeftUpperArm", "LeftShoulder", 0.18f, 1.45f, 0.0f, PART_ARM },
    { "LeftLowerArm", "LeftUpperArm", 0.46f, 1.45f, 0.0f, PART_ARM },
    { "LeftHand", "LeftLowerArm", 0.72f, 1.45f, 0.0f, PART_ARM },
    { "LeftThumbProximal", "LeftHand", 0.75f, 1.44f, 0.04f, PART_FINGER },
    { "LeftThumbIntermediate", "LeftThumbProximal", 0.785f, 1.44f, 0.065f, PART_FINGER },
    { "LeftThumbDistal", "LeftThumbIntermediate", 0.815f, 1.44f, 0.08f, PART_FINGER },
    { "-LeftThumbTip", "LeftThumbDistal", 0.84f, 1.44f, 0.09f, PART_FINGER },
    { "LeftIndexProximal", "LeftHand", 0.81f, 1.45f, 0.03f, PART_FINGER },
    { "LeftIndexIntermediate", "LeftIndexProximal", 0.855f, 1.45f, 0.03f, PART_FINGER },
    { "LeftIndexDistal", "LeftIndexIntermediate", 0.885f, 1.45f, 0.03f, PART_FINGER },
    { "-LeftIndexTip", "LeftIndexDistal", 0.91f, 1.45f, 0.03f, PART_FINGER },
    { "LeftMiddleProximal", "LeftHand", 0.815f, 1.45f, 0.01f, PART_FINGER },
    { "LeftMiddleIntermediate", "LeftMiddleProximal", 0.865f, 1.45f, 0.01f, PART_FINGER },
    { "LeftMiddleDistal", "LeftMiddleIntermediate", 0.895f, 1.45f, 0.01f, PART_FINGER },
    { "-LeftMiddleTip", "LeftMiddleDistal", 0.92f, 1.45f, 0.01f, PART_FINGER },
    { "LeftRingProximal", "LeftHand", 0.81f, 1.45f, -0.01f, PART_FINGER },
    { "LeftRingIntermediate", "LeftRingProximal", 0.855f, 1.45f, -0.01f, PART_FINGER },
    { "LeftRingDistal", "LeftRingIntermediate", 0.885f, 1.45f, -0.01f, PART_FINGER },
    { "-LeftRingTip", "LeftRingDistal", 0.91f, 1.45f, -0.01f, PART_FINGER },
    { "LeftLittleProximal", "LeftHand", 0.80f, 1.45f, -0.03f, PART_FINGER },
    { "LeftLittleIntermediate", "LeftLittleProximal", 0.835f, 1.45f, -0.03f, PART_FINGER },
    { "LeftLittleDistal", "LeftLittleIntermediate", 0.86f, 1.45f, -0.03f, PART_FINGER },
    { "-LeftLittleTip", "LeftLittleDistal", 0.88f, 1.45f, -0.03f, PART_FINGER },
    { "LeftUpperLeg", "Hips", 0.1f, 0.95f, 0.0f, PART_LEG },
    { "LeftLowerLeg", "LeftUpperLeg", 0.1f, 0.52f, 0.0f, PART_LEG },
    { "LeftFoot", "LeftLowerLeg", 0.1f, 0.09f, -0.02f, PART_LEG },
    { "LeftToes", "LeftFoot", 0.1f, 0.02f, 0.12f, PART_LEG },
    { "-LeftToeTip", "LeftToes", 0.1f, 0.02f, 0.2f, PART_LEG }
};

/* a small deterministic generator, in [0, 1) */
class CTestRandom
{
    public:

    explicit CTestRandom( UInt32 seed ) : m_state( seed * 2654435761u + 12345u ) {}

    Float32 Next( void )
    {
        m_state = m_state * 1664525u + 1013904223u;
        return static_cast< Float32 >( ( m_state >> 8 ) & 0xFFFFFF ) / 16777216.0f;
    }

    private:

    UInt32 m_state;
};

static CORE::CString
GenericName( UInt32 n )
{
    return CORE::CString( "Bone_" ) + ( n < 10 ? "00" : ( n < 100 ? "0" : "" ) ) + CORE::UInt32ToString( n );
}

static MATH::TFloat32Quaternion
TurnedFrame( CTestRandom& random )
{
    MATH::TFloat32Vector3D axis( random.Next() - 0.5f, random.Next() - 0.5f, random.Next() - 0.5f );
    if ( axis.GetLength() < 1.0e-3f )
        axis = MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
    return MATH::TFloat32Quaternion::FromAxisAngle( MATH::TFloat32DirectionVector3D( axis ), MATH::TFloat32Radian( 6.0f * random.Next() ) );
}

/** Adds bones by table rows in model positions; generic names when asked */
class CTestBodyWriter
{
    public:

    CTestBodyWriter( CTestRig& rig, bool generic, UInt32 seed, bool turnedFrames, Float32 noise, Float32 height )
        : m_rig( rig ), m_generic( generic ), m_turned( turnedFrames ), m_noise( noise * height ), m_random( seed ), m_count( 0 ), m_names()
    {}

    /** 'key' is how the caller refers to the bone; returns the bone name */
    CORE::CString Add( const CORE::CString& key, const CORE::CString& name, const CORE::CString& parentKey, const MATH::TFloat32Vector3D& position, const char* hint = "" )
    {
        const CORE::CString bone = m_generic ? GenericName( m_count ) : name;
        ++m_count;
        MATH::TFloat32Vector3D p = position;
        if ( m_noise > 0.0f )
        {
            MATH::TFloat32Vector3D direction( m_random.Next() - 0.5f, m_random.Next() - 0.5f, m_random.Next() - 0.5f );
            if ( direction.GetLength() > 1.0e-3f )
                p += direction.Normalized() * ( m_noise * m_random.Next() );
        }
        const MATH::TFloat32Quaternion rotation = m_turned ? TurnedFrame( m_random ) : MATH::TFloat32Quaternion();
        m_rig.AddAt( bone, parentKey.IsNULLOrEmpty() ? CORE::CString::Empty : m_names[ parentKey ], p, rotation, hint );
        m_names[ key ] = bone;
        return bone;
    }

    private:

    CTestRig& m_rig;
    bool m_generic;
    bool m_turned;
    Float32 m_noise;
    CTestRandom m_random;
    UInt32 m_count;
    TTestRoleMap m_names;
};

static MATH::TFloat32Vector3D
RotateAbout( const MATH::TFloat32Vector3D& p, const MATH::TFloat32Vector3D& pivot, const MATH::TFloat32Vector3D& axis, Float32 degrees )
{
    const MATH::TFloat32Quaternion q = MATH::TFloat32Quaternion::FromAxisAngle( MATH::TFloat32DirectionVector3D( axis ), MATH::TFloat32Radian( degrees * 3.14159265f / 180.0f ) );
    return pivot + q.Rotate( p - pivot );
}

}   /* namespace */

/*-------------------------------------------------------------------------*/

void
AddTestBody( CTestRig& rig, const STestBodyOptions& options, TTestRoleMap& expected, CORE::CString::StringVector* tailBones )
{
    expected.clear();
    if ( GUCEF_NULL != tailBones )
        tailBones->clear();
    CTestBodyWriter writer( rig, options.generic, options.seed, options.turnedFrames, options.noise, 1.78f );
    const size_t count = sizeof( g_testBody ) / sizeof( g_testBody[ 0 ] );
    for ( UInt32 side=0; side<3; ++side )
    {
        // the centre first, then left, then right
        const bool right = 2 == side;
        const Float32 mirror = right ? -1.0f : 1.0f;
        const MATH::TFloat32Vector3D upperArm( mirror * 0.18f, 1.45f, 0.0f );
        const MATH::TFloat32Vector3D hand( mirror * 0.72f, 1.45f, 0.0f );
        for ( size_t i=0; i<count; ++i )
        {
            const STestBodyJoint& row = g_testBody[ i ];
            if ( ( 0 == side ) != ( PART_CENTER == row.part ) )
                continue;
            if ( ( !options.legs && PART_LEG == row.part ) || ( !options.fingers && PART_FINGER == row.part ) )
                continue;
            const bool extra = '-' == *row.name;
            CORE::CString key( extra ? row.name + 1 : row.name );
            CORE::CString parent( row.parent );
            if ( right )
            {
                key = key.ReplaceSubstr( "Left", "Right" );
                parent = parent.ReplaceSubstr( "Left", "Right" );
            }
            CORE::CString name = key;
            if ( options.mislabelArms && ( PART_ARM == row.part || PART_FINGER == row.part || key.HasSubstr( "Shoulder", true ) >= 0 ) )
                name = right ? key.ReplaceSubstr( "Right", "Left" ) : key.ReplaceSubstr( "Left", "Right" );

            MATH::TFloat32Vector3D p( mirror * row.x, row.y, row.z );
            if ( PART_FINGER == row.part && 0.0f != options.handRoll )
                p = RotateAbout( p, hand, MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ), options.handRoll );
            if ( ( PART_ARM == row.part || PART_FINGER == row.part ) && 0.0f != options.armDrop )
                p = RotateAbout( p, upperArm, MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f ), -mirror * options.armDrop );
            if ( options.facingBack )
                p = MATH::TFloat32Vector3D( -p.x, p.y, -p.z );

            const char* hint = "";
            TTestRoleMap::const_iterator h = GUCEF_NULL != options.hints ? options.hints->find( key ) : TTestRoleMap::const_iterator();
            if ( GUCEF_NULL != options.hints && h != options.hints->end() )
                hint = (*h).second.C_String();
            const CORE::CString bone = writer.Add( key, name, parent, p, hint );
            if ( !extra )
                expected[ key ] = bone;
        }
        if ( 0 != side )
            continue;

        // the tail bends down and back from behind the hips
        CORE::CString above( "Hips" );
        for ( UInt32 t=0; t<options.tail; ++t )
        {
            Float32 y = 0.95f - 0.12f * static_cast< Float32 >( t );
            if ( y < 0.05f )
                y = 0.05f;
            const CORE::CString key = CORE::CString( "Tail" ) + CORE::UInt32ToString( t );
            const CORE::CString bone = writer.Add( key, key, above, MATH::TFloat32Vector3D( 0.0f, y, -0.1f - 0.08f * static_cast< Float32 >( t ) ) );
            if ( GUCEF_NULL != tailBones )
                tailBones->push_back( bone );
            above = key;
        }
    }
}

/*-------------------------------------------------------------------------*/

namespace {

struct STestAnimalJoint
{
    const char* key;
    const char* parent;
    Float32 x, y, z;
    const char* role;       /* "" for none, "<chain>#<n>" for a chain bone */
    bool sided;             /* left side, mirrored for the right */
};

static void
AddAnimal( CTestRig& rig, const STestAnimalJoint* rows, size_t count, TTestRoleMap& expected )
{
    expected.clear();
    CTestBodyWriter writer( rig, true, 1, false, 0.0f, 1.0f );
    for ( UInt32 side=0; side<3; ++side )
    {
        const bool right = 2 == side;
        for ( size_t i=0; i<count; ++i )
        {
            const STestAnimalJoint& row = rows[ i ];
            if ( ( 0 == side ) == row.sided )
                continue;
            CORE::CString key( row.key );
            CORE::CString parent( row.parent );
            CORE::CString role( row.role );
            if ( right )
            {
                key = key.ReplaceSubstr( "Left", "Right" );
                parent = parent.ReplaceSubstr( "Left", "Right" );
                role = role.ReplaceSubstr( "Left", "Right" );
            }
            const CORE::CString bone = writer.Add( key, key, parent, MATH::TFloat32Vector3D( right ? -row.x : row.x, row.y, row.z ) );
            if ( !role.IsNULLOrEmpty() )
                expected[ role ] = bone;
        }
    }
}

static const STestAnimalJoint g_testQuadruped[] =
{
    { "root", "", 0.0f, 0.0f, 0.0f, "Root", false },
    { "pelvis", "root", 0.0f, 0.6f, -0.4f, "Hips", false },
    { "spine1", "pelvis", 0.0f, 0.62f, -0.2f, "Spine#0", false },
    { "spine2", "spine1", 0.0f, 0.63f, 0.0f, "Spine#1", false },
    { "chest", "spine2", 0.0f, 0.62f, 0.2f, "Chest", false },
    { "neck1", "chest", 0.0f, 0.7f, 0.3f, "Neck#0", false },
    { "neck2", "neck1", 0.0f, 0.8f, 0.38f, "Neck#1", false },
    { "head", "neck2", 0.0f, 0.85f, 0.45f, "Head", false },
    { "jaw", "head", 0.0f, 0.8f, 0.55f, "Jaw", false },
    { "tail1", "pelvis", 0.0f, 0.62f, -0.55f, "Tail#0", false },
    { "tail2", "tail1", 0.0f, 0.6f, -0.7f, "Tail#1", false },
    { "tail3", "tail2", 0.0f, 0.56f, -0.82f, "Tail#2", false },
    { "tail4", "tail3", 0.0f, 0.5f, -0.92f, "Tail#3", false },
    { "LeftEar", "head", 0.05f, 0.95f, 0.42f, "LeftEar", true },
    { "LeftFrontShoulder", "chest", 0.06f, 0.6f, 0.22f, "LeftFrontShoulder", true },
    { "LeftFrontUpperLeg", "LeftFrontShoulder", 0.12f, 0.45f, 0.25f, "LeftFrontUpperLeg", true },
    { "LeftFrontLowerLeg", "LeftFrontUpperLeg", 0.12f, 0.27f, 0.25f, "LeftFrontLowerLeg", true },
    { "LeftFrontFoot", "LeftFrontLowerLeg", 0.12f, 0.08f, 0.26f, "LeftFrontFoot", true },
    { "LeftFrontToe", "LeftFrontFoot", 0.12f, 0.02f, 0.3f, "LeftFrontToe", true },
    { "LeftHindUpperLeg", "pelvis", 0.12f, 0.55f, -0.42f, "LeftHindUpperLeg", true },
    { "LeftHindLowerLeg", "LeftHindUpperLeg", 0.12f, 0.33f, -0.38f, "LeftHindLowerLeg", true },
    { "LeftHindFoot", "LeftHindLowerLeg", 0.12f, 0.15f, -0.46f, "LeftHindFoot", true },
    { "LeftHindToe", "LeftHindFoot", 0.12f, 0.02f, -0.42f, "LeftHindToe", true }
};

static const STestAnimalJoint g_testBird[] =
{
    { "hips", "", 0.0f, 0.5f, 0.0f, "Hips", false },
    { "spine1", "hips", 0.0f, 0.58f, 0.08f, "Spine#0", false },
    { "spine2", "spine1", 0.0f, 0.65f, 0.16f, "Spine#1", false },
    { "neck1", "spine2", 0.0f, 0.75f, 0.22f, "Neck#0", false },
    { "neck2", "neck1", 0.0f, 0.85f, 0.26f, "Neck#1", false },
    { "head", "neck2", 0.0f, 0.92f, 0.3f, "Head", false },
    { "beak", "head", 0.0f, 0.9f, 0.38f, "Beak", false },
    { "tail1", "hips", 0.0f, 0.5f, -0.12f, "Tail#0", false },
    { "tail2", "tail1", 0.0f, 0.49f, -0.25f, "Tail#1", false },
    { "LeftEye", "head", 0.03f, 0.94f, 0.33f, "", true },
    { "LeftWingUpper", "spine2", 0.08f, 0.65f, 0.14f, "LeftWingUpper", true },
    { "LeftWingLower", "LeftWingUpper", 0.3f, 0.66f, 0.12f, "LeftWingLower", true },
    { "LeftWingHand", "LeftWingLower", 0.5f, 0.66f, 0.1f, "LeftWingHand", true },
    { "LeftWingTip", "LeftWingHand", 0.7f, 0.66f, 0.08f, "", true },
    { "LeftUpperLeg", "hips", 0.06f, 0.48f, 0.0f, "LeftUpperLeg", true },
    { "LeftLowerLeg", "LeftUpperLeg", 0.07f, 0.3f, 0.05f, "LeftLowerLeg", true },
    { "LeftFoot", "LeftLowerLeg", 0.07f, 0.08f, -0.02f, "LeftFoot", true },
    { "LeftToes", "LeftFoot", 0.07f, 0.01f, 0.06f, "LeftToes", true }
};

}   /* namespace */

/*-------------------------------------------------------------------------*/

void
AddTestQuadrupedBody( CTestRig& rig, TTestRoleMap& expected )
{
    AddAnimal( rig, g_testQuadruped, sizeof( g_testQuadruped ) / sizeof( g_testQuadruped[ 0 ] ), expected );
}

/*-------------------------------------------------------------------------*/

void
AddTestBirdBody( CTestRig& rig, TTestRoleMap& expected )
{
    AddAnimal( rig, g_testBird, sizeof( g_testBird ) / sizeof( g_testBird[ 0 ] ), expected );
}

/*-------------------------------------------------------------------------*/
