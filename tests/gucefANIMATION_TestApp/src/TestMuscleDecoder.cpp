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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefANIMATION_CMuscleTable.h"
#include "gucefANIMATION_CMuscleSpaceDecoder.h"

#include "TestAnimationSupport.h"
#include "TestMuscleDecoder.h"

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

typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Vector3D TVector;

static const Float32 DegreesToRadians = 3.14159265f / 180.0f;

/** Whether two rotations are the same (either sign) within 'tolerance' on the components */
static bool
SameRotation( const TQuaternion& a, const TQuaternion& b, Float32 tolerance = 1.0e-4f )
{
    const Float32 plus = fabsf( a.x - b.x ) + fabsf( a.y - b.y ) + fabsf( a.z - b.z ) + fabsf( a.w - b.w );
    const Float32 minus = fabsf( a.x + b.x ) + fabsf( a.y + b.y ) + fabsf( a.z + b.z ) + fabsf( a.w + b.w );
    return ( plus < minus ? plus : minus ) <= 4.0f * tolerance;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 degrees )
{
    const Float32 half = 0.5f * degrees * DegreesToRadians;
    const TVector a = axis.Normalized() * sinf( half );
    return TQuaternion::FromXYZW( a.x, a.y, a.z, cosf( half ) );
}

/*-------------------------------------------------------------------------*/

static bool
BindHumanoid( CMuscleSpaceDecoder& decoder, const CRigProfileRegistry& registry )
{
    CMuscleTable table;
    TRigProfilePtr profile;
    return CMuscleTable::CreateBuiltIn( CMuscleTable::HumanoidId, table ) && registry.TryGetProfile( "humanoid", profile ) && decoder.Bind( table, *profile );
}

/*-------------------------------------------------------------------------*/

static bool
SameTables( const CMuscleTable& a, const CMuscleTable& b )
{
    if ( a.GetId() != b.GetId() || a.GetProfileId() != b.GetProfileId() || a.GetMuscleCount() != b.GetMuscleCount() || a.GetMirrorX() != b.GetMirrorX() ||
         a.GetRootPositionCurve() != b.GetRootPositionCurve() || a.GetRootRotationCurve() != b.GetRootRotationCurve() ||
         ( a.GetReferenceRootPosition() - b.GetReferenceRootPosition() ).GetLength() > 1.0e-6f )
        return false;
    for ( UInt32 m=0; m<a.GetMuscleCount(); ++m )
    {
        const CMuscleTable::SMuscle& x = a.GetMuscle( m );
        const CMuscleTable::SMuscle& y = b.GetMuscle( m );
        const CORE::CString curveX = x.curveName.IsNULLOrEmpty() ? x.name : x.curveName;
        const CORE::CString curveY = y.curveName.IsNULLOrEmpty() ? y.name : y.curveName;
        if ( x.name != y.name || curveX != curveY || x.role != y.role || x.axis != y.axis || x.minDegrees != y.minDegrees || x.maxDegrees != y.maxDegrees ||
             x.centerDegrees != y.centerDegrees || x.sign != y.sign || x.dof != y.dof || fabsf( x.referenceDegrees - y.referenceDegrees ) > 1.0e-4f || x.fixedAxes != y.fixedAxes )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: the muscle \"" << x.name << "\" differs" );
            return false;
        }
    }
    if ( a.GetBodyParts().size() != b.GetBodyParts().size() )
        return false;
    for ( size_t p=0; p<a.GetBodyParts().size(); ++p )
    {
        const CMuscleBodyPart& x = a.GetBodyParts()[ p ];
        const CMuscleBodyPart& y = b.GetBodyParts()[ p ];
        if ( x.GetRole() != y.GetRole() || x.GetAimRole() != y.GetAimRole() || x.GetMassRole() != y.GetMassRole() || fabsf( x.GetMass() - y.GetMass() ) > 1.0e-5f || ( x.GetPosition() - y.GetPosition() ).GetLength() > 1.0e-5f )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: the body part \"" << x.GetRole() << "\" differs" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The values at which every muscle has the angle of the reference pose */
static void
ReferenceValues( const CMuscleTable& table, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.assign( table.GetMuscleCount(), 0.0f );
    for ( UInt32 m=0; m<table.GetMuscleCount(); ++m )
    {
        const CMuscleTable::SMuscle& muscle = table.GetMuscle( m );
        values[ m ] = muscle.referenceDegrees < 0.0f ? -muscle.referenceDegrees / muscle.minDegrees : muscle.referenceDegrees / muscle.maxDegrees;
    }
}

/*-------------------------------------------------------------------------*/

static const CMuscleBodyPart*
FindPart( const CMuscleTable& table, const CORE::CString& role )
{GUCEF_TRACE;

    for ( size_t p=0; p<table.GetBodyParts().size(); ++p )
        if ( table.GetBodyParts()[ p ].GetRole() == role )
            return &table.GetBodyParts()[ p ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The centre of mass of the body parts of the table in the reference pose */
static TVector
CenterOfBody( const CMuscleTable& table )
{GUCEF_TRACE;

    TVector sum( 0.0f, 0.0f, 0.0f );
    Float32 mass = 0.0f;
    for ( size_t p=0; p<table.GetBodyParts().size(); ++p )
    {
        const CMuscleBodyPart& part = table.GetBodyParts()[ p ];
        const CMuscleBodyPart* end = part.GetMassRole().IsNULLOrEmpty() ? GUCEF_NULL : FindPart( table, part.GetMassRole() );
        sum = sum + ( GUCEF_NULL != end ? ( part.GetPosition() + end->GetPosition() ) * 0.5f : part.GetPosition() ) * part.GetMass();
        mass += part.GetMass();
    }
    return sum * ( 1.0f / mass );
}

/*-------------------------------------------------------------------------*/

/**
 *  The joint of a role in a decoded pose, from the hips and the role rotations, for the roles whose bones have the direction of the
 *  profile in the body of the table (all but the feet and the toes)
 */
static TVector
JointOf( const CMuscleSpaceDecoder& decoder, const CRigProfile& profile, const CORE::CString& role, const GUCEF::vector< TQuaternion >& rotations, const TVector& hips, const TQuaternion& hipsRotation )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > chain;
    for ( Int32 r = profile.FindRole( role ); r >= 0 && r != decoder.GetRootRole(); r = profile.FindRole( profile.GetRole( (UInt32) r ).parent ) )
        chain.push_back( (UInt32) r );
    TVector at = hips;
    TQuaternion turn = hipsRotation;
    TVector reference = FindPart( decoder.GetTable(), "Hips" )->GetPosition();
    for ( size_t c=chain.size(); c>0; --c )
    {
        const TVector next = FindPart( decoder.GetTable(), profile.GetRole( chain[ c-1 ] ).id )->GetPosition();
        at = at + turn.Rotate( next - reference );
        turn = turn * rotations[ chain[ c-1 ] ];
        reference = next;
    }
    return at;
}

/*-------------------------------------------------------------------------*/

static CMuscleSpaceDecoder::SCurve
LinearCurve( const char* name, Float32 from, Float32 to, Float32 duration )
{
    CMuscleSpaceDecoder::SCurve curve;
    curve.name = name;
    curve.times.push_back( 0.0f );
    curve.times.push_back( duration );
    curve.values.push_back( from );
    curve.values.push_back( to );
    const Float32 slope = ( to - from ) / duration;
    curve.inSlopes.push_back( slope );
    curve.inSlopes.push_back( slope );
    curve.outSlopes.push_back( slope );
    curve.outSlopes.push_back( slope );
    return curve;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMuscleDecoderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: The compiled-in humanoid table binds to the humanoid profile; the data file holds the same table" )
    try
    {
        CMuscleTable table;
        ASSERT_TRUE( CMuscleTable::CreateBuiltIn( CMuscleTable::HumanoidId, table ) );
        ASSERT_TRUE( 95 == table.GetMuscleCount() && "humanoid" == table.GetProfileId() && table.GetMirrorX() );
        ASSERT_TRUE( table.FindMuscle( "Left Arm Down-Up" ) >= 0 && table.FindMuscle( "LeftHand.Index.1 Stretched" ) == table.FindMuscle( "Left Index 1 Stretched" ) );
        ASSERT_TRUE( table.FindMuscle( "RootT.x" ) < 0 );
        ASSERT_FALSE( CMuscleTable::CreateBuiltIn( "quadruped.muscles", table ) );
        ASSERT_TRUE( 0 == table.GetMuscleCount() );

        const CRigProfileRegistry registry;
        TRigProfilePtr profile;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", profile ) && CMuscleTable::HumanoidId == profile->muscleTableId );
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) && decoder.IsBound() );
        ASSERT_TRUE( decoder.GetRoleCount() == profile->GetRoleCount() && decoder.GetRootRole() == profile->FindRole( "Hips" ) );
        // every muscle turns a role about a unit axis; the three axes of a role are orthonormal
        for ( UInt32 m=0; m<decoder.GetTable().GetMuscleCount(); ++m )
        {
            ASSERT_TRUE( decoder.GetRoleOfMuscle( m ) >= 0 && fabsf( decoder.GetAxisOfMuscle( m ).GetLength() - 1.0f ) < 1.0e-4f );
            ASSERT_TRUE( profile->GetRole( (UInt32) decoder.GetRoleOfMuscle( m ) ).id == decoder.GetTable().GetMuscle( m ).role );
        }
        const Int32 frontBack = decoder.GetTable().FindMuscle( "Left Arm Front-Back" );
        const Int32 downUp = decoder.GetTable().FindMuscle( "Left Arm Down-Up" );
        const Int32 twist = decoder.GetTable().FindMuscle( "Left Arm Twist In-Out" );
        ASSERT_TRUE( frontBack >= 0 && downUp >= 0 && twist >= 0 );
        ASSERT_TRUE( fabsf( decoder.GetAxisOfMuscle( frontBack ).Dot( decoder.GetAxisOfMuscle( downUp ) ) ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( decoder.GetAxisOfMuscle( frontBack ).Dot( decoder.GetAxisOfMuscle( twist ) ) ) < 1.0e-5f );
        ASSERT_TRUE( ( decoder.GetAxisOfMuscle( twist ) - TVector( 1.0f, 0.0f, 0.0f ) ).GetLength() < 1.0e-5f );

        // a table whose role is not in the profile, or two muscles on one axis, do not bind
        CMuscleTable broken;
        broken.SetId( "broken" );
        broken.SetProfileId( "humanoid" );
        CMuscleTable::SMuscle muscle;
        muscle.name = "Tail Wag";
        muscle.role = "Tail";
        muscle.axis = CMuscleTable::AXIS_SIDE;
        ASSERT_TRUE( broken.AddMuscle( muscle ) );
        ASSERT_FALSE( broken.AddMuscle( muscle ) );
        CMuscleSpaceDecoder refused;
        ASSERT_FALSE( refused.Bind( broken, *profile ) || refused.IsBound() );
        broken.Clear();
        broken.SetId( "broken" );
        broken.SetProfileId( "humanoid" );
        muscle.role = "Spine";
        ASSERT_TRUE( broken.AddMuscle( muscle ) );
        muscle.name = "Spine Again";
        ASSERT_TRUE( broken.AddMuscle( muscle ) );
        ASSERT_FALSE( refused.Bind( broken, *profile ) );
        muscle.name = "Odd";
        muscle.sign = 0.5f;
        ASSERT_FALSE( broken.AddMuscle( muscle ) );

        // the reference angles and the body: what is no part of the body or occurs twice is refused
        ASSERT_TRUE( CMuscleTable::CreateBuiltIn( CMuscleTable::HumanoidId, table ) );
        ASSERT_TRUE( 40.0f == table.GetMuscle( (UInt32) table.FindMuscle( "Right Arm Down-Up" ) ).referenceDegrees && 22 == table.GetBodyParts().size() );
        CMuscleTable bodies;
        CMuscleBodyPart part;
        ASSERT_FALSE( bodies.AddBodyPart( part ) );
        part.SetRole( "Hips" );
        part.SetMass( -1.0f );
        ASSERT_FALSE( bodies.AddBodyPart( part ) );
        part.SetMass( 1.0f );
        part.SetPosition( TVector( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( bodies.AddBodyPart( part ) );
        ASSERT_FALSE( bodies.AddBodyPart( part ) );
        CMuscleBodyModel body;
        ASSERT_TRUE( body.Bind( bodies, *profile ) && body.HasParts() );
        part.SetRole( "LeftHand" );             // hangs on no part
        ASSERT_TRUE( bodies.AddBodyPart( part ) );
        ASSERT_FALSE( body.Bind( bodies, *profile ) || body.HasParts() );

        // JSON round trip and the data file of the module
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CORE::CDataNode tree;
        ASSERT_TRUE( table.CreateBuiltIn( CMuscleTable::HumanoidId, table ) && table.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        CORE::CString text;
        ASSERT_TRUE( WriteJsonText( tree, text ) );
        CORE::CDataNode parsedTree;
        CMuscleTable back;
        ASSERT_TRUE( ParseJsonText( text, parsedTree ) && back.Deserialize( parsedTree, CORE::CDataNodeSerializableSettings() ) && SameTables( table, back ) );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        vfs.MountModuleData( "gucefANIMATION" );
        CORE::CDynamicBuffer data;
        ASSERT_TRUE( vfs.LoadFile( data, "gucefANIMATION/rigprofiles/humanoid.muscles.json" ) && data.GetDataSize() > 0 );
        const CORE::CString fileText( static_cast< const char* >( data.GetConstBufferPtr() ), data.GetDataSize() );
        CORE::CDataNode fileTree;
        CMuscleTable file;
        ASSERT_TRUE( ParseJsonText( fileText, fileTree ) && file.Deserialize( fileTree, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( SameTables( table, file ) );
        CORE::CDataNode wrongFormat( fileTree );
        wrongFormat.SetAttribute( "format", CORE::CString( "rigprofile" ) );
        ASSERT_FALSE( back.Deserialize( wrongFormat, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( SameTables( table, back ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: The reference angles give the reference pose; +1 and -1 turn from there to the table limits about the table axes" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        // the muscles alone: without a body the bones have the directions of the profile
        CMuscleTable builtIn;
        CMuscleTable bodiless;
        TRigProfilePtr profile;
        ASSERT_TRUE( CMuscleTable::CreateBuiltIn( CMuscleTable::HumanoidId, builtIn ) && registry.TryGetProfile( "humanoid", profile ) );
        for ( UInt32 m=0; m<builtIn.GetMuscleCount(); ++m )
            ASSERT_TRUE( bodiless.AddMuscle( builtIn.GetMuscle( m ) ) );
        ASSERT_TRUE( decoder.Bind( bodiless, *profile ) && !decoder.GetBody().HasParts() );
        const CMuscleTable& table = decoder.GetTable();
        const UInt32 muscles = table.GetMuscleCount();
        const UInt32 roles = decoder.GetRoleCount();
        GUCEF::vector< Float32 > reference;
        ReferenceValues( table, reference );
        GUCEF::vector< Float32 > values( reference );
        GUCEF::vector< TQuaternion > rotations( roles, TQuaternion::FromXYZW( 1.0f, 0.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        for ( UInt32 r=0; r<roles; ++r )
            ASSERT_TRUE( SameRotation( rotations[ r ], TQuaternion::Identity(), 1.0e-5f ) );
        // a role none of whose muscles has a value stays in the reference pose, whatever the values are
        values.assign( muscles, 1.0f );
        GUCEF::vector< UInt8 > none( muscles, 0 );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles, &none[ 0 ] ) );
        for ( UInt32 r=0; r<roles; ++r )
            ASSERT_TRUE( SameRotation( rotations[ r ], TQuaternion::Identity(), 1.0e-6f ) );
        ASSERT_FALSE( decoder.Decode( &values[ 0 ], muscles - 1, &rotations[ 0 ], roles ) );
        ASSERT_FALSE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles - 1 ) );

        UInt32 failures = 0;
        for ( UInt32 m=0; m<muscles; ++m )
        {
            const CMuscleTable::SMuscle& muscle = table.GetMuscle( m );
            const UInt32 role = (UInt32) decoder.GetRoleOfMuscle( m );
            for ( UInt32 s=0; s<2; ++s )
            {
                const Float32 value = 0 == s ? 1.0f : -1.0f;
                values = reference;
                values[ m ] = value;
                ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
                const Float32 degrees = muscle.sign * ( value > 0.0f ? muscle.maxDegrees : muscle.minDegrees );
                // from the reference angles of the role to those with this muscle at its limit
                Float32 from[ 3 ] = { 0.0f, 0.0f, 0.0f };
                for ( UInt32 other=0; other<muscles; ++other )
                    if ( (UInt32) decoder.GetRoleOfMuscle( other ) == role )
                        from[ table.GetMuscle( other ).axis ] = table.GetMuscle( other ).sign * table.GetMuscle( other ).referenceDegrees;
                Float32 to[ 3 ] = { from[ 0 ], from[ 1 ], from[ 2 ] };
                to[ muscle.axis ] = degrees;
                const TQuaternion start = decoder.ComposeRole( role, from[ CMuscleTable::AXIS_TWIST ], from[ CMuscleTable::AXIS_FRONTBACK ], from[ CMuscleTable::AXIS_SIDE ] );
                const TQuaternion end = decoder.ComposeRole( role, to[ CMuscleTable::AXIS_TWIST ], to[ CMuscleTable::AXIS_FRONTBACK ], to[ CMuscleTable::AXIS_SIDE ] );
                TQuaternion expected = start.Inverse() * end;
                if ( 0.0f == from[ 0 ] && 0.0f == from[ 1 ] && 0.0f == from[ 2 ] )
                    expected = AxisAngle( decoder.GetAxisOfMuscle( m ), degrees );
                if ( !SameRotation( rotations[ role ], expected ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: \"" << muscle.name << "\" at " << value << " is not " << degrees << " degrees about its axis" );
                    ++failures;
                }
                for ( UInt32 r=0; r<roles; ++r )
                    if ( r != role && !SameRotation( rotations[ r ], TQuaternion::Identity(), 1.0e-5f ) )
                        ++failures;
            }
        }
        ASSERT_TRUE( 0 == failures );

        // the signs follow the names of the muscles: "<negative>-<positive>"
        struct SDirection { const char* muscle; Float32 value; const char* role; Float32 bone[ 3 ]; UInt32 component; Float32 sign; };
        const SDirection directions[] =
        {
            { "Left Arm Down-Up", 1.0f, "LeftUpperArm", { 1.0f, 0.0f, 0.0f }, 1, 1.0f },        // up
            { "Right Arm Down-Up", 1.0f, "RightUpperArm", { -1.0f, 0.0f, 0.0f }, 1, 1.0f },     // up
            { "Left Arm Front-Back", -1.0f, "LeftUpperArm", { 1.0f, 0.0f, 0.0f }, 2, 1.0f },    // front
            { "Spine Front-Back", 1.0f, "Spine", { 0.0f, 1.0f, 0.0f }, 2, -1.0f },              // back
            { "Spine Left-Right", 1.0f, "Spine", { 0.0f, 1.0f, 0.0f }, 0, -1.0f },              // right is -X
            { "Left Upper Leg Front-Back", -1.0f, "LeftUpperLeg", { 0.0f, -1.0f, 0.0f }, 2, 1.0f }, // front
            { "Left Upper Leg In-Out", 1.0f, "LeftUpperLeg", { 0.0f, -1.0f, 0.0f }, 0, 1.0f },  // out is +X on the left
            { "Right Upper Leg In-Out", 1.0f, "RightUpperLeg", { 0.0f, -1.0f, 0.0f }, 0, -1.0f },
            { "Left Lower Leg Stretch", -1.0f, "LeftLowerLeg", { 0.0f, -1.0f, 0.0f }, 2, -1.0f }, // the knee bends back
            { "Left Forearm Stretch", -1.0f, "LeftLowerArm", { 1.0f, 0.0f, 0.0f }, 2, 1.0f },   // the elbow bends forward
            { "Head Nod Down-Up", -1.0f, "Head", { 0.0f, 0.0f, 1.0f }, 1, -1.0f }                // the face looks down
        };
        for ( size_t i=0; i<sizeof( directions ) / sizeof( directions[ 0 ] ); ++i )
        {
            const Int32 m = table.FindMuscle( directions[ i ].muscle );
            ASSERT_TRUE( m >= 0 );
            values = reference;
            values[ m ] = directions[ i ].value;
            ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
            const UInt32 role = (UInt32) decoder.GetRoleOfMuscle( (UInt32) m );
            ASSERT_TRUE( decoder.GetRoleCount() > role );
            const TVector moved = rotations[ role ].Rotate( TVector( directions[ i ].bone[ 0 ], directions[ i ].bone[ 1 ], directions[ i ].bone[ 2 ] ) );
            const Float32 component = 0 == directions[ i ].component ? moved.x : ( 1 == directions[ i ].component ? moved.y : moved.z );
            if ( component * directions[ i ].sign <= 0.1f )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: \"" << directions[ i ].muscle << "\" at " << directions[ i ].value << " moves the wrong way" );
            ASSERT_TRUE( component * directions[ i ].sign > 0.1f );
        }

        // half a value is half the range on its side; a centre from an avatar shifts the zero
        const Int32 elbow = table.FindMuscle( "Left Forearm Stretch" );
        ASSERT_TRUE( elbow >= 0 );
        const CMuscleTable::SMuscle& stretch = table.GetMuscle( (UInt32) elbow );
        ASSERT_TRUE( fabsf( stretch.GetAngle( 0.5f ) - 0.5f * stretch.maxDegrees ) < 1.0e-5f && fabsf( stretch.GetAngle( -0.25f ) - 0.25f * stretch.minDegrees ) < 1.0e-5f );
        ASSERT_TRUE( decoder.SetLimits( (UInt32) elbow, -100.0f, 20.0f, -60.0f ) );
        ASSERT_TRUE( 80.0f == stretch.referenceDegrees );
        values = reference;
        values[ elbow ] = 0.0f;
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        const UInt32 lowerArm = (UInt32) decoder.GetRoleOfMuscle( (UInt32) elbow );
        ASSERT_TRUE( SameRotation( rotations[ lowerArm ], AxisAngle( decoder.GetAxisOfMuscle( (UInt32) elbow ), stretch.sign * ( -60.0f - 80.0f ) ) ) );
        values[ elbow ] = 1.0f;
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        ASSERT_TRUE( SameRotation( rotations[ lowerArm ], AxisAngle( decoder.GetAxisOfMuscle( (UInt32) elbow ), stretch.sign * ( -40.0f - 80.0f ) ) ) );
        ASSERT_FALSE( decoder.SetLimits( muscles, 0.0f, 0.0f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: The twist is applied first, then the swing of the front-back and side angles" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        const CMuscleTable& table = decoder.GetTable();
        const UInt32 muscles = table.GetMuscleCount();
        const UInt32 roles = decoder.GetRoleCount();
        const Int32 twist = table.FindMuscle( "Left Arm Twist In-Out" );
        const Int32 frontBack = table.FindMuscle( "Left Arm Front-Back" );
        const Int32 downUp = table.FindMuscle( "Left Arm Down-Up" );
        ASSERT_TRUE( twist >= 0 && frontBack >= 0 && downUp >= 0 );
        const UInt32 role = (UInt32) decoder.GetRoleOfMuscle( (UInt32) twist );
        GUCEF::vector< Float32 > values( muscles, 0.0f );
        values[ twist ] = 0.5f;
        values[ frontBack ] = -0.3f;
        values[ downUp ] = 0.4f;
        GUCEF::vector< TQuaternion > rotations( roles );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        const Float32 t = table.GetMuscle( twist ).sign * table.GetMuscle( twist ).GetAngle( 0.5f );
        const Float32 f = table.GetMuscle( frontBack ).sign * table.GetMuscle( frontBack ).GetAngle( -0.3f );
        const Float32 s = table.GetMuscle( downUp ).sign * table.GetMuscle( downUp ).GetAngle( 0.4f );
        // the angles from the middle of the muscles: the rotation starts at those of the reference pose
        const TQuaternion start = decoder.ComposeRole( role, 0.0f, table.GetMuscle( frontBack ).sign * 30.0f, table.GetMuscle( downUp ).sign * 40.0f );
        const TQuaternion pose = start * rotations[ role ];
        ASSERT_TRUE( SameRotation( pose, decoder.ComposeRole( role, t, f, s ) ) );

        // swing * twist with the swing made from the tangents of the half angles
        const TVector d = decoder.GetAxisOfMuscle( (UInt32) twist );
        const TVector swingPart = decoder.GetAxisOfMuscle( (UInt32) frontBack ) * tanf( 0.5f * f * DegreesToRadians ) +
                                  decoder.GetAxisOfMuscle( (UInt32) downUp ) * tanf( 0.5f * s * DegreesToRadians );
        const TQuaternion swing = TQuaternion::FromXYZW( swingPart.x, swingPart.y, swingPart.z, 1.0f ).Normalized();
        const TQuaternion twistRotation = AxisAngle( d, t );
        ASSERT_TRUE( SameRotation( pose, swing * twistRotation ) );
        ASSERT_FALSE( SameRotation( pose, twistRotation * swing, 1.0e-3f ) );

        // the swing-twist block takes it apart again about the role direction
        TQuaternion swingBack;
        TQuaternion twistBack;
        ASSERT_TRUE( CSwingTwist::Decompose( pose, d, swingBack, twistBack ) );
        ASSERT_TRUE( fabsf( CSwingTwist::GetTwistAngle( twistBack, d ) - t * DegreesToRadians ) < 1.0e-4f );
        ASSERT_TRUE( SameRotation( swingBack, swing ) );
        // one swing axis alone is an exact rotation about it
        ASSERT_TRUE( SameRotation( decoder.ComposeRole( role, 0.0f, f, 0.0f ), AxisAngle( decoder.GetAxisOfMuscle( (UInt32) frontBack ), f ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: RootT and RootQ become the hips offset in heights and the hips rotation in the profile frame" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        TVector offset;
        TQuaternion rotation;
        TRigProfilePtr profile;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", profile ) );
        const UInt32 roles = decoder.GetRoleCount();
        const TVector hips = FindPart( decoder.GetTable(), "Hips" )->GetPosition();
        const TVector center = CenterOfBody( decoder.GetTable() );
        GUCEF::vector< Float32 > values;
        ReferenceValues( decoder.GetTable(), values );
        GUCEF::vector< TQuaternion > pose( roles );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], (UInt32) values.size(), &pose[ 0 ], roles ) );

        // the centre of mass at its height in the reference pose: the hips are at theirs (the toes bring the centre a millimetre forward)
        decoder.DecodeRoot( TVector( 0.0f, 1.0f, 0.0f ), TQuaternion::Identity(), &pose[ 0 ], roles, offset, rotation );
        ASSERT_TRUE( offset.GetLength() < 2.0e-3f && SameRotation( rotation, TQuaternion::Identity() ) );
        // the source space is left-handed with +X to the right: X is mirrored, the rotation follows. The position is in
        // units of the height of the centre of mass, the offset in units of the height of the hips
        decoder.DecodeRoot( TVector( 0.2f, 1.1f, 0.5f ), AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 30.0f ), &pose[ 0 ], roles, offset, rotation );
        ASSERT_TRUE( ( offset - TVector( -0.2f, 0.1f, 0.5f ) * ( center.y / hips.y ) ).GetLength() < 3.0e-3f );
        // turned 30 degrees to the right of the source: forward ends up towards -X (right) in the profile frame
        const TVector forward = rotation.Rotate( TVector( 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( ( forward - TVector( -0.5f, 0.0f, 0.8660254f ) ).GetLength() < 1.0e-4f );

        // both arms go up while the centre of mass stays: the hips go down by the share of the arms
        GUCEF::vector< Float32 > raised( values );
        raised[ decoder.GetTable().FindMuscle( "Left Arm Down-Up" ) ] = 1.0f;
        raised[ decoder.GetTable().FindMuscle( "Right Arm Down-Up" ) ] = 1.0f;
        ASSERT_TRUE( decoder.Decode( &raised[ 0 ], (UInt32) raised.size(), &pose[ 0 ], roles ) );
        decoder.DecodeRoot( TVector( 0.0f, 1.0f, 0.0f ), TQuaternion::Identity(), &pose[ 0 ], roles, offset, rotation );
        const TVector hand = JointOf( decoder, *profile, "LeftHand", pose, hips, TQuaternion::Identity() );
        ASSERT_TRUE( hand.y > hips.y + 0.8f && hand.x < 0.6f );
        ASSERT_TRUE( SameRotation( rotation, TQuaternion::Identity() ) );
        // the masses 2, 1.5 and 0.5 of the upper arm, the forearm and the hand of both arms, of 82.5 in all, rise from the height of the shoulder
        const TVector shoulder = JointOf( decoder, *profile, "LeftUpperArm", pose, hips, TQuaternion::Identity() );
        const TVector elbow = JointOf( decoder, *profile, "LeftLowerArm", pose, hips, TQuaternion::Identity() );
        const Float32 rise = 2.0f * ( 2.0f * 0.5f * ( elbow.y - shoulder.y ) + 1.5f * ( 0.5f * ( elbow.y + hand.y ) - shoulder.y ) + 0.5f * ( hand.y - shoulder.y ) );
        ASSERT_TRUE( rise > 1.5f && fabsf( offset.y + rise / 82.5f / hips.y ) < 1.0e-3f );

        // the chest bends back while the body stays upright: the hips tilt until the shoulders are above them
        GUCEF::vector< Float32 > bent( values );
        bent[ decoder.GetTable().FindMuscle( "Chest Front-Back" ) ] = 1.0f;
        bent[ decoder.GetTable().FindMuscle( "Chest Twist Left-Right" ) ] = 0.5f;
        ASSERT_TRUE( decoder.Decode( &bent[ 0 ], (UInt32) bent.size(), &pose[ 0 ], roles ) );
        decoder.DecodeRoot( TVector( 0.0f, 1.0f, 0.0f ), TQuaternion::Identity(), &pose[ 0 ], roles, offset, rotation );
        ASSERT_FALSE( SameRotation( rotation, TQuaternion::Identity(), 1.0e-2f ) );
        const TVector place = hips + offset * hips.y;
        const TVector leftHip = JointOf( decoder, *profile, "LeftUpperLeg", pose, place, rotation );
        const TVector rightHip = JointOf( decoder, *profile, "RightUpperLeg", pose, place, rotation );
        const TVector leftShoulder = JointOf( decoder, *profile, "LeftUpperArm", pose, place, rotation );
        const TVector rightShoulder = JointOf( decoder, *profile, "RightUpperArm", pose, place, rotation );
        const TVector up = ( ( leftShoulder + rightShoulder ) - ( leftHip + rightHip ) ).Normalized();
        ASSERT_TRUE( ( up - TVector( 0.0f, 1.0f, 0.0f ) ).GetLength() < 1.0e-3f );
        const TVector left = ( leftHip - rightHip ) + ( leftShoulder - rightShoulder );
        ASSERT_TRUE( left.x > 0.0f && fabsf( left.z ) < 1.0e-3f * left.x );

        // without a body and mirroring the values pass through
        CMuscleTable table;
        table.SetReferenceRootPosition( TVector( 0.0f, 0.0f, 0.0f ) );
        CMuscleSpaceDecoder plain;
        ASSERT_TRUE( plain.Bind( table, *profile ) );
        const TQuaternion turn = AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 30.0f );
        plain.DecodeRoot( TVector( 0.2f, 1.1f, 0.5f ), turn, &pose[ 0 ], roles, offset, rotation );
        ASSERT_TRUE( ( offset - TVector( 0.2f, 1.1f, 0.5f ) ).GetLength() < 1.0e-5f && SameRotation( rotation, turn ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: A clip of muscle curves becomes a role space clip with root tracks and the other curves as scalar tracks" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        CMuscleSpaceDecoder::TCurveVector curves;
        curves.push_back( LinearCurve( "Left Hand Down-Up", 0.0f, 1.0f, 1.0f ) );
        curves.push_back( LinearCurve( "LeftHand.Index.1 Stretched", -1.0f, 0.0f, 1.0f ) );
        curves.push_back( LinearCurve( "RootT.y", 1.0f, 1.2f, 1.0f ) );
        curves.push_back( LinearCurve( "RootT.z", 0.0f, 2.0f, 1.0f ) );
        curves.push_back( LinearCurve( "RootQ.w", 1.0f, 1.0f, 1.0f ) );
        curves.push_back( LinearCurve( "LeftFootT.x", 0.1f, 0.3f, 1.0f ) );
        CMuscleSpaceDecoder::SCurve stepped = LinearCurve( "MotionCurve", 0.0f, 1.0f, 1.0f );
        stepped.stepped.push_back( 1 );
        stepped.stepped.push_back( 1 );
        curves.push_back( stepped );

        CAnimationClip clip;
        CORE::CString::StringVector scalars;
        ASSERT_TRUE( decoder.DecodeClip( curves, "Walk", 30.0f, clip, &scalars ) );
        ASSERT_TRUE( "Walk" == clip.GetInfo().name && ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space && "humanoid" == clip.GetInfo().profileId );
        ASSERT_TRUE( fabsf( clip.GetInfo().duration - 1.0f ) < 1.0e-6f );
        ASSERT_TRUE( 2 == scalars.size() && "LeftFootT.x" == scalars[ 0 ] && "MotionCurve" == scalars[ 1 ] );

        const Int32 hand = clip.FindTrack( "LeftHand", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 index = clip.FindTrack( "LeftIndexProximal", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hipsRotation = clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hipsPosition = clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( hand >= 0 && index >= 0 && hipsRotation >= 0 && hipsPosition >= 0 );
        ASSERT_TRUE( clip.FindTrack( "Chest", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );
        ASSERT_TRUE( clip.FindTrack( "LeftFootT.x", ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );

        const CMuscleTable& table = decoder.GetTable();
        const UInt32 handMuscle = (UInt32) table.FindMuscle( "Left Hand Down-Up" );
        const TQuaternion end = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) hand ), 1.0f );
        ASSERT_TRUE( SameRotation( end, AxisAngle( decoder.GetAxisOfMuscle( handMuscle ), table.GetMuscle( handMuscle ).sign * table.GetMuscle( handMuscle ).maxDegrees ) ) );
        const TQuaternion middle = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) hand ), 0.5f );
        ASSERT_TRUE( SameRotation( middle, AxisAngle( decoder.GetAxisOfMuscle( handMuscle ), table.GetMuscle( handMuscle ).sign * 0.5f * table.GetMuscle( handMuscle ).maxDegrees ), 1.0e-3f ) );
        const TVector rootEnd = CTrackSampler::SampleVector( *clip.GetVectorTrack( (UInt32) hipsPosition ), 1.0f );
        ASSERT_TRUE( ( rootEnd - TVector( 0.0f, 0.2f, 2.0f ) * ( CenterOfBody( table ).y / FindPart( table, "Hips" )->GetPosition().y ) ).GetLength() < 3.0e-3f );
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) hipsRotation ), 0.5f ), TQuaternion::Identity() ) );
        ASSERT_TRUE( fabsf( CTrackSampler::SampleScalar( *clip.GetScalarTrack( (UInt32) clip.FindTrack( "LeftFootT.x", ANIMATIONTRACKCHANNEL_SCALAR ) ), 0.5f ) - 0.2f ) < 1.0e-4f );
        ASSERT_TRUE( clip.Validate() );

        // an unbound decoder and curves without keys decode nothing
        ASSERT_FALSE( CMuscleSpaceDecoder().DecodeClip( curves, "Walk", 30.0f, clip ) );
        ASSERT_FALSE( decoder.DecodeClip( CMuscleSpaceDecoder::TCurveVector(), "Empty", 30.0f, clip ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: The arms hang at the muscle values of a standing figure, not at zero" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        const UInt32 roles = decoder.GetRoleCount();
        CMuscleSpaceDecoder::TCurveVector curves;
        const char* const sides[ 2 ] = { "Left", "Right" };
        for ( UInt32 i=0; i<2; ++i )
        {
            const CORE::CString side = sides[ i ];
            // 100 degrees below the straight side: 60 below the middle of the muscle is its limit, here 50 below
            curves.push_back( LinearCurve( ( side + " Arm Down-Up" ).C_String(), -50.0f / 60.0f, -50.0f / 60.0f, 1.0f ) );
            curves.push_back( LinearCurve( ( side + " Arm Front-Back" ).C_String(), 0.3f, 0.3f, 1.0f ) );
            curves.push_back( LinearCurve( ( side + " Forearm Stretch" ).C_String(), 1.0f, 1.0f, 1.0f ) );
            curves.push_back( LinearCurve( ( side + " Upper Leg Front-Back" ).C_String(), 0.6f, 0.6f, 1.0f ) );
            curves.push_back( LinearCurve( ( side + " Lower Leg Stretch" ).C_String(), 1.0f, 1.0f, 1.0f ) );
        }
        CAnimationClip clip;
        ASSERT_TRUE( decoder.DecodeClip( curves, "Stand", 30.0f, clip ) );
        for ( UInt32 i=0; i<2; ++i )
        {
            const CORE::CString side = sides[ i ];
            const Float32 out = 0 == i ? 1.0f : -1.0f;
            const Int32 arm = clip.FindTrack( side + "UpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
            const Int32 forearm = clip.FindTrack( side + "LowerArm", ANIMATIONTRACKCHANNEL_ROTATION );
            const Int32 thigh = clip.FindTrack( side + "UpperLeg", ANIMATIONTRACKCHANNEL_ROTATION );
            const Int32 shin = clip.FindTrack( side + "LowerLeg", ANIMATIONTRACKCHANNEL_ROTATION );
            ASSERT_TRUE( arm >= 0 && forearm >= 0 && thigh >= 0 && shin >= 0 );
            const TQuaternion turn = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) arm ), 0.5f );
            const TVector upper = turn.Rotate( TVector( out, 0.0f, 0.0f ) );
            const TVector lower = ( turn * CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) forearm ), 0.5f ) ).Rotate( TVector( out, 0.0f, 0.0f ) );
            ASSERT_TRUE( upper.y < -0.95f && lower.y < -0.95f );
            const TQuaternion hip = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) thigh ), 0.5f );
            ASSERT_TRUE( SameRotation( hip, TQuaternion::Identity() ) );
            ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) shin ), 0.5f ), TQuaternion::Identity() ) );
        }
        ASSERT_TRUE( roles > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: A foot goal is the sole relative to the body: the clip gets the place of the foot joint" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        const CMuscleTable& table = decoder.GetTable();
        const TVector hips = FindPart( table, "Hips" )->GetPosition();
        const TVector foot = FindPart( table, "LeftFoot" )->GetPosition();
        const Float32 height = CenterOfBody( table ).y;
        // the reference pose with the left foot on the ground below its joint, walking two units forward; the right foot has no z curve
        CMuscleSpaceDecoder::TCurveVector curves;
        curves.push_back( LinearCurve( "RootT.y", 1.0f, 1.0f, 1.0f ) );
        curves.push_back( LinearCurve( "RootT.z", 0.0f, 2.0f, 1.0f ) );
        curves.push_back( LinearCurve( "RootQ.w", 1.0f, 1.0f, 1.0f ) );
        // feet at the middle of their muscles stand as in the reference pose, a foot without curves points along the profile
        curves.push_back( LinearCurve( "Left Foot Up-Down", 0.0f, 0.0f, 1.0f ) );
        curves.push_back( LinearCurve( "Right Foot Up-Down", 0.0f, 0.0f, 1.0f ) );
        curves.push_back( LinearCurve( "LeftFootT.x", -foot.x / height, -foot.x / height, 1.0f ) );
        curves.push_back( LinearCurve( "LeftFootT.y", -1.0f, -1.0f, 1.0f ) );
        curves.push_back( LinearCurve( "LeftFootT.z", 0.0f, 0.0f, 1.0f ) );
        curves.push_back( LinearCurve( "RightFootT.x", 0.1f, 0.1f, 1.0f ) );
        curves.push_back( LinearCurve( "RightFootT.y", -1.0f, -1.0f, 1.0f ) );
        CAnimationClip clip;
        CORE::CString::StringVector scalars;
        ASSERT_TRUE( decoder.DecodeClip( curves, "Goal", 30.0f, clip, &scalars ) );
        ASSERT_TRUE( 5 == scalars.size() );
        ASSERT_TRUE( clip.FindTrack( CHumanoidFootIk::GetGoalTrackName( false, 0 ), ANIMATIONTRACKCHANNEL_SCALAR ) < 0 );
        const Float32 expected[ 3 ] = { foot.x / hips.y, ( foot.y - hips.y ) / hips.y, 2.0f * height / hips.y };
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 entry = clip.FindTrack( CHumanoidFootIk::GetGoalTrackName( true, c ), ANIMATIONTRACKCHANNEL_SCALAR );
            ASSERT_TRUE( entry >= 0 );
            ASSERT_TRUE( fabsf( CTrackSampler::SampleScalar( *clip.GetScalarTrack( (UInt32) entry ), 1.0f ) - expected[ c ] ) < 1.0e-3f );
        }

        // the track of a goal can be replaced, other channels and empty tracks are refused
        const UInt32 goal = (UInt32) clip.FindTrack( CHumanoidFootIk::GetGoalTrackName( true, 0 ), ANIMATIONTRACKCHANNEL_SCALAR );
        CScalarTrack constant;
        ASSERT_TRUE( constant.SetConstant( 5.0f ) && clip.SetScalarTrack( goal, constant ) );
        ASSERT_TRUE( 5.0f == CTrackSampler::SampleScalar( *clip.GetScalarTrack( goal ), 0.5f ) );
        ASSERT_FALSE( clip.SetScalarTrack( goal, CScalarTrack() ) );
        ASSERT_FALSE( clip.SetScalarTrack( (UInt32) clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION ), constant ) );
        ASSERT_FALSE( clip.SetScalarTrack( clip.GetTrackCount(), constant ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: The muscles turn about the bones of the avatar, whose reference pose need not be that of the profile" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        TRigProfilePtr profile;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", profile ) );
        const UInt32 roles = decoder.GetRoleCount();
        const UInt32 arm = (UInt32) profile->FindRole( "LeftUpperArm" );

        // an avatar whose left arm hangs 20 degrees below the side in its reference pose
        const TQuaternion alignment = AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), 20.0f );
        const TVector bone = alignment.Inverse().Rotate( TVector( 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( bone.y < -0.3f );
        CMuscleBodyModel::TReferenceVector reference = decoder.GetBody().GetReferencePose();
        ASSERT_TRUE( roles == reference.size() );
        for ( UInt32 r=0; r<roles; ++r )
            for ( Int32 above = (Int32) r; above >= 0; above = profile->FindRole( profile->GetRole( (UInt32) above ).parent ) )
                if ( (UInt32) above == arm )
                    reference[ r ].SetAlignment( alignment );
        ASSERT_TRUE( decoder.SetReferencePose( reference ) );
        ASSERT_FALSE( decoder.SetReferencePose( CMuscleBodyModel::TReferenceVector() ) );
        ASSERT_FALSE( CMuscleSpaceDecoder().SetReferencePose( reference ) );

        // the reference values keep that direction, and a twist turns about it
        GUCEF::vector< Float32 > values;
        ReferenceValues( decoder.GetTable(), values );
        GUCEF::vector< TQuaternion > pose( roles );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], (UInt32) values.size(), &pose[ 0 ], roles ) );
        ASSERT_TRUE( ( pose[ arm ].Rotate( TVector( 1.0f, 0.0f, 0.0f ) ) - bone ).GetLength() < 1.0e-4f );
        ASSERT_TRUE( SameRotation( pose[ profile->FindRole( "LeftLowerArm" ) ], TQuaternion::Identity() ) );
        const TQuaternion before = pose[ arm ];
        values[ decoder.GetTable().FindMuscle( "Left Arm Twist In-Out" ) ] = 0.5f;
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], (UInt32) values.size(), &pose[ 0 ], roles ) );
        ASSERT_TRUE( ( pose[ arm ].Rotate( TVector( 1.0f, 0.0f, 0.0f ) ) - bone ).GetLength() < 1.0e-4f );
        ASSERT_FALSE( SameRotation( pose[ arm ], before, 1.0e-2f ) );
        // the elbow bends as far as on a straight arm
        values[ decoder.GetTable().FindMuscle( "Left Arm Twist In-Out" ) ] = 0.0f;
        values[ decoder.GetTable().FindMuscle( "Left Forearm Stretch" ) ] = 0.0f;
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], (UInt32) values.size(), &pose[ 0 ], roles ) );
        const TVector lower = ( pose[ arm ] * pose[ profile->FindRole( "LeftLowerArm" ) ] ).Rotate( TVector( 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( fabsf( lower.Dot( bone ) - cosf( 80.0f * DegreesToRadians ) ) < 1.0e-3f && lower.z > 0.9f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
