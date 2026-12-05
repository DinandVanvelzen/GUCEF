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
             x.centerDegrees != y.centerDegrees || x.sign != y.sign || x.dof != y.dof )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: the muscle \"" << x.name << "\" differs" );
            return false;
        }
    }
    return true;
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

    GUCEF_TESTFW_TESTCASE( "MuscleDecoder: All muscles at zero give the reference pose; +1 and -1 give the table limits about the table axes" )
    try
    {
        const CRigProfileRegistry registry;
        CMuscleSpaceDecoder decoder;
        ASSERT_TRUE( BindHumanoid( decoder, registry ) );
        const CMuscleTable& table = decoder.GetTable();
        const UInt32 muscles = table.GetMuscleCount();
        const UInt32 roles = decoder.GetRoleCount();
        GUCEF::vector< Float32 > values( muscles, 0.0f );
        GUCEF::vector< TQuaternion > rotations( roles, TQuaternion::FromXYZW( 1.0f, 0.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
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
                values.assign( muscles, 0.0f );
                values[ m ] = value;
                ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
                const Float32 degrees = muscle.sign * ( value > 0.0f ? muscle.maxDegrees : muscle.minDegrees );
                const TQuaternion expected = AxisAngle( decoder.GetAxisOfMuscle( m ), degrees );
                if ( !SameRotation( rotations[ role ], expected ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestMuscleDecoder: \"" << muscle.name << "\" at " << value << " is not " << degrees << " degrees about its axis" );
                    ++failures;
                }
                for ( UInt32 r=0; r<roles; ++r )
                    if ( r != role && !SameRotation( rotations[ r ], TQuaternion::Identity(), 1.0e-6f ) )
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
            values.assign( muscles, 0.0f );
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
        values.assign( muscles, 0.0f );
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        const UInt32 lowerArm = (UInt32) decoder.GetRoleOfMuscle( (UInt32) elbow );
        ASSERT_TRUE( SameRotation( rotations[ lowerArm ], AxisAngle( decoder.GetAxisOfMuscle( (UInt32) elbow ), stretch.sign * -60.0f ) ) );
        values[ elbow ] = 1.0f;
        ASSERT_TRUE( decoder.Decode( &values[ 0 ], muscles, &rotations[ 0 ], roles ) );
        ASSERT_TRUE( SameRotation( rotations[ lowerArm ], AxisAngle( decoder.GetAxisOfMuscle( (UInt32) elbow ), stretch.sign * -40.0f ) ) );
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
        ASSERT_TRUE( SameRotation( rotations[ role ], decoder.ComposeRole( role, t, f, s ) ) );

        // swing * twist with the swing made from the tangents of the half angles
        const TVector d = decoder.GetAxisOfMuscle( (UInt32) twist );
        const TVector swingPart = decoder.GetAxisOfMuscle( (UInt32) frontBack ) * tanf( 0.5f * f * DegreesToRadians ) +
                                  decoder.GetAxisOfMuscle( (UInt32) downUp ) * tanf( 0.5f * s * DegreesToRadians );
        const TQuaternion swing = TQuaternion::FromXYZW( swingPart.x, swingPart.y, swingPart.z, 1.0f ).Normalized();
        const TQuaternion twistRotation = AxisAngle( d, t );
        ASSERT_TRUE( SameRotation( rotations[ role ], swing * twistRotation ) );
        ASSERT_FALSE( SameRotation( rotations[ role ], twistRotation * swing, 1.0e-3f ) );

        // the swing-twist block takes it apart again about the role direction
        TQuaternion swingBack;
        TQuaternion twistBack;
        ASSERT_TRUE( CSwingTwist::Decompose( rotations[ role ], d, swingBack, twistBack ) );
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
        // standing at the reference: no offset
        decoder.DecodeRoot( TVector( 0.0f, 1.0f, 0.0f ), TQuaternion::Identity(), offset, rotation );
        ASSERT_TRUE( offset.GetLength() < 1.0e-6f && SameRotation( rotation, TQuaternion::Identity() ) );
        // the source space is left-handed with +X to the right: X is mirrored, the rotation follows
        decoder.DecodeRoot( TVector( 0.2f, 1.1f, 0.5f ), AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 30.0f ), offset, rotation );
        ASSERT_TRUE( ( offset - TVector( -0.2f, 0.1f, 0.5f ) ).GetLength() < 1.0e-5f );
        // turned 30 degrees to the right of the source: forward ends up towards -X (right) in the profile frame
        const TVector forward = rotation.Rotate( TVector( 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( ( forward - TVector( -0.5f, 0.0f, 0.8660254f ) ).GetLength() < 1.0e-4f );
        // the offset is in heights of the source: a target with hips at 0.8 m moves 0.4 m forward for 0.5
        ASSERT_TRUE( fabsf( offset.z * 0.8f - 0.4f ) < 1.0e-5f );

        // without mirroring the values pass through
        CMuscleTable table = decoder.GetTable();
        table.SetMirrorX( false );
        table.SetReferenceRootPosition( TVector( 0.0f, 0.0f, 0.0f ) );
        TRigProfilePtr profile;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", profile ) );
        CMuscleSpaceDecoder plain;
        ASSERT_TRUE( plain.Bind( table, *profile ) );
        const TQuaternion turn = AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 30.0f );
        plain.DecodeRoot( TVector( 0.2f, 1.1f, 0.5f ), turn, offset, rotation );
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
        curves.push_back( LinearCurve( "Spine Front-Back", 0.0f, 1.0f, 1.0f ) );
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

        const Int32 spine = clip.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 index = clip.FindTrack( "LeftIndexProximal", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hipsRotation = clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hipsPosition = clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( spine >= 0 && index >= 0 && hipsRotation >= 0 && hipsPosition >= 0 );
        ASSERT_TRUE( clip.FindTrack( "Chest", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );
        ASSERT_TRUE( clip.FindTrack( "LeftFootT.x", ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );

        const CMuscleTable& table = decoder.GetTable();
        const UInt32 spineMuscle = (UInt32) table.FindMuscle( "Spine Front-Back" );
        const TQuaternion end = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) spine ), 1.0f );
        ASSERT_TRUE( SameRotation( end, AxisAngle( decoder.GetAxisOfMuscle( spineMuscle ), table.GetMuscle( spineMuscle ).sign * table.GetMuscle( spineMuscle ).maxDegrees ) ) );
        const TQuaternion middle = CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) spine ), 0.5f );
        ASSERT_TRUE( SameRotation( middle, AxisAngle( decoder.GetAxisOfMuscle( spineMuscle ), table.GetMuscle( spineMuscle ).sign * 0.5f * table.GetMuscle( spineMuscle ).maxDegrees ), 1.0e-3f ) );
        const TVector rootEnd = CTrackSampler::SampleVector( *clip.GetVectorTrack( (UInt32) hipsPosition ), 1.0f );
        ASSERT_TRUE( ( rootEnd - TVector( 0.0f, 0.2f, 2.0f ) ).GetLength() < 1.0e-4f );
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
}

/*-------------------------------------------------------------------------*/
