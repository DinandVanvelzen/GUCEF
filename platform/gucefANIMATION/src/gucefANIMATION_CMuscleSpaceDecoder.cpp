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

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#include "gucefANIMATION_CHumanoidFootIk.h"
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */

#include "gucefANIMATION_CMuscleSpaceDecoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

const Float32 DegreesToRadians = 0.017453292519943295f;

/** The profile frame of role space: +Y up, +Z forward, +X left */
const TVector ProfileUp( 0.0f, 1.0f, 0.0f );
const TVector ProfileForward( 0.0f, 0.0f, 1.0f );

inline bool
IsFiniteValue( Float32 value )
{
    return value == value && value < 1e30f && value > -1e30f;
}

/** tan( angle / 2 ) of an angle in degrees, kept below a half turn */
inline Float32
HalfTangent( Float32 degrees )
{
    const Float32 limit = 179.0f;
    const Float32 clamped = degrees > limit ? limit : ( degrees < -limit ? -limit : degrees );
    return tanf( 0.5f * clamped * DegreesToRadians );
}

const char* const VectorComponents[ 3 ] = { ".x", ".y", ".z" };
const char* const QuaternionComponents[ 4 ] = { ".x", ".y", ".z", ".w" };

/** The left and the right foot */
const char* const FootRoles[ 2 ] = { "LeftFoot", "RightFoot" };
const char* const FootGoalCurves[ 2 ] = { "LeftFootT", "RightFootT" };

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMuscleSpaceDecoder::SCurve::SCurve( void )
    : name()
    , times()
    , values()
    , inSlopes()
    , outSlopes()
    , stepped()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CMuscleSpaceDecoder::SCurve::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( times.size() < values.size() ? times.size() : values.size() );
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::SCurve::IsStepped( UInt32 key ) const
{GUCEF_TRACE;

    return key < stepped.size() && 0 != stepped[ key ];
}

/*-------------------------------------------------------------------------*/

Float32
CMuscleSpaceDecoder::SCurve::Evaluate( Float32 time ) const
{
    const UInt32 count = GetKeyCount();
    if ( 0 == count )
        return 0.0f;
    if ( time <= times[ 0 ] )
        return values[ 0 ];
    if ( time >= times[ count - 1 ] )
        return values[ count - 1 ];
    UInt32 low = 0;
    UInt32 high = count - 1;
    while ( high - low > 1 )
    {
        const UInt32 middle = ( low + high ) / 2;
        if ( times[ middle ] <= time )
            low = middle;
        else
            high = middle;
    }
    const Float32 span = times[ high ] - times[ low ];
    const Float32 outSlope = low < outSlopes.size() ? outSlopes[ low ] : 0.0f;
    const Float32 inSlope = high < inSlopes.size() ? inSlopes[ high ] : 0.0f;
    if ( span <= 0.0f || IsStepped( low ) || !IsFiniteValue( outSlope ) || !IsFiniteValue( inSlope ) )
        return values[ low ];
    const Float32 s = ( time - times[ low ] ) / span;
    const Float32 s2 = s * s;
    const Float32 s3 = s2 * s;
    return ( 2.0f * s3 - 3.0f * s2 + 1.0f ) * values[ low ] + ( s3 - 2.0f * s2 + s ) * span * outSlope +
           ( -2.0f * s3 + 3.0f * s2 ) * values[ high ] + ( s3 - s2 ) * span * inSlope;
}

/*-------------------------------------------------------------------------*/

CMuscleSpaceDecoder::SRoleSlot::SRoleSlot( void )
    : fixedAxes( false )
    , before( TQuaternion::Identity() )
    , after( TQuaternion::Identity() )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<CMuscleTable::AXIS_COUNT; ++a )
        muscles[ a ] = -1;
}

/*-------------------------------------------------------------------------*/

CMuscleSpaceDecoder::CMuscleSpaceDecoder( void )
    : m_table()
    , m_body()
    , m_profileId()
    , m_roleIds()
    , m_slots()
    , m_parents()
    , m_roleOfMuscle()
    , m_rootRole( -1 )
    , m_bound( false )
{GUCEF_TRACE;

    m_footRoles[ 0 ] = -1;
    m_footRoles[ 1 ] = -1;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::Bind( const CMuscleTable& table, const CRigProfile& profile )
{GUCEF_TRACE;

    m_bound = false;
    m_table = table;
    m_profileId = profile.id;
    m_roleIds.clear();
    m_slots.assign( profile.GetRoleCount(), SRoleSlot() );
    m_roleOfMuscle.assign( table.GetMuscleCount(), -1 );
    m_rootRole = profile.rootRole.IsNULLOrEmpty() ? -1 : profile.FindRole( profile.rootRole );
    for ( UInt32 r=0; r<profile.GetRoleCount(); ++r )
        m_roleIds.push_back( profile.GetRole( r ).id );
    m_parents.clear();
    for ( UInt32 r=0; r<profile.GetRoleCount(); ++r )
        m_parents.push_back( profile.GetRole( r ).parent.IsNULLOrEmpty() ? -1 : profile.FindRole( profile.GetRole( r ).parent ) );
    for ( UInt32 f=0; f<2; ++f )
        m_footRoles[ f ] = profile.FindRole( FootRoles[ f ] );

    for ( UInt32 m=0; m<table.GetMuscleCount(); ++m )
    {
        const CMuscleTable::SMuscle& muscle = table.GetMuscle( m );
        const Int32 role = profile.FindRole( muscle.role );
        if ( role < 0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleSpaceDecoder: The role \"" << muscle.role << "\" of muscle \"" << muscle.name << "\" is not in profile \"" << profile.id << "\"" );
            return false;
        }
        const TVector direction = profile.GetRole( (UInt32) role ).direction;
        if ( direction.GetLength() < 0.5f )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleSpaceDecoder: The role \"" << muscle.role << "\" of muscle \"" << muscle.name << "\" has no direction" );
            return false;
        }
        SRoleSlot& slot = m_slots[ role ];
        if ( slot.muscles[ muscle.axis ] >= 0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleSpaceDecoder: The muscles \"" << table.GetMuscle( (UInt32) slot.muscles[ muscle.axis ] ).name << "\" and \"" <<
                             muscle.name << "\" turn role \"" << muscle.role << "\" about the same axis" );
            return false;
        }
        slot.muscles[ muscle.axis ] = (Int32) m;
        slot.fixedAxes = slot.fixedAxes || muscle.fixedAxes;
        m_roleOfMuscle[ m ] = role;

        // the frame of the role: twist along the direction, front-back tilts it forward, side is the third axis
        const TVector d = direction.Normalized();
        TVector front = d.Cross( ProfileForward );
        if ( front.GetLength() < 0.2f )
            front = d.Cross( ProfileUp );
        front = front.Normalized();
        slot.axes[ CMuscleTable::AXIS_TWIST ] = d;
        slot.axes[ CMuscleTable::AXIS_FRONTBACK ] = front;
        slot.axes[ CMuscleTable::AXIS_SIDE ] = d.Cross( front ).Normalized();
    }
    if ( !m_body.Bind( table, profile ) )
        return false;
    ApplyReferencePose();
    m_bound = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMuscleSpaceDecoder::ApplyReferencePose( void )
{GUCEF_TRACE;

    const CMuscleBodyModel::TReferenceVector& reference = m_body.GetReferencePose();
    for ( size_t r=0; r<m_slots.size() && r<reference.size(); ++r )
    {
        const TQuaternion own = reference[ r ].GetAlignment();
        const TQuaternion above = m_parents[ r ] >= 0 ? reference[ m_parents[ r ] ].GetAlignment() : TQuaternion::Identity();
        SRoleSlot& slot = m_slots[ r ];
        // the axes are those of a bone along the direction of the role: 'axes' turns them back to the bone of the avatar
        const TQuaternion axes = reference[ r ].IsAimed() && !slot.fixedAxes ? own : TQuaternion::Identity();
        slot.before = ( above * axes.Inverse() ).Normalized();
        slot.after = ( axes * own.Inverse() ).Normalized();
    }
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::SetReferencePose( const CMuscleBodyModel::TReferenceVector& reference )
{GUCEF_TRACE;

    if ( !m_bound || !m_body.SetReferencePose( reference ) )
        return false;
    ApplyReferencePose();
    return true;
}

/*-------------------------------------------------------------------------*/

const CMuscleBodyModel&
CMuscleSpaceDecoder::GetBody( void ) const
{GUCEF_TRACE;

    return m_body;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::IsBound( void ) const
{GUCEF_TRACE;

    return m_bound;
}

/*-------------------------------------------------------------------------*/

const CMuscleTable&
CMuscleSpaceDecoder::GetTable( void ) const
{GUCEF_TRACE;

    return m_table;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::SetLimits( UInt32 muscle, Float32 minDegrees, Float32 maxDegrees, Float32 centerDegrees )
{GUCEF_TRACE;

    return m_table.SetLimits( muscle, minDegrees, maxDegrees, centerDegrees );
}

/*-------------------------------------------------------------------------*/

UInt32
CMuscleSpaceDecoder::GetRoleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_slots.size();
}

/*-------------------------------------------------------------------------*/

Int32
CMuscleSpaceDecoder::GetRoleOfMuscle( UInt32 muscle ) const
{GUCEF_TRACE;

    return muscle < m_roleOfMuscle.size() ? m_roleOfMuscle[ muscle ] : -1;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CMuscleSpaceDecoder::GetAxisOfMuscle( UInt32 muscle ) const
{GUCEF_TRACE;

    const Int32 role = GetRoleOfMuscle( muscle );
    if ( role < 0 )
        return TVector();
    return m_slots[ role ].axes[ m_table.GetMuscle( muscle ).axis ];
}

/*-------------------------------------------------------------------------*/

Int32
CMuscleSpaceDecoder::GetRootRole( void ) const
{GUCEF_TRACE;

    return m_rootRole;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CMuscleSpaceDecoder::ComposeRole( UInt32 role, Float32 twistDegrees, Float32 frontBackDegrees, Float32 sideDegrees ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( role >= m_slots.size() )
        return TQuaternion::Identity();
    const SRoleSlot& slot = m_slots[ role ];
    const TVector twistPart = slot.axes[ CMuscleTable::AXIS_TWIST ] * HalfTangent( twistDegrees );
    const TVector swingPart = slot.axes[ CMuscleTable::AXIS_FRONTBACK ] * HalfTangent( frontBackDegrees ) +
                              slot.axes[ CMuscleTable::AXIS_SIDE ] * HalfTangent( sideDegrees );
    const TQuaternion twist = TQuaternion::FromXYZW( twistPart.x, twistPart.y, twistPart.z, 1.0f ).Normalized();
    const TQuaternion swing = TQuaternion::FromXYZW( swingPart.x, swingPart.y, swingPart.z, 1.0f ).Normalized();
    return ( swing * twist ).Normalized();
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::Decode( const Float32* values, UInt32 valueCount, MATH::TFloat32Quaternion* roleRotations, UInt32 roleCount, const UInt8* driven ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_bound || valueCount != m_table.GetMuscleCount() || roleCount != m_slots.size() || ( valueCount > 0 && GUCEF_NULL == values ) || GUCEF_NULL == roleRotations )
        return false;
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const SRoleSlot& slot = m_slots[ r ];
        Float32 angles[ CMuscleTable::AXIS_COUNT ] = { 0.0f, 0.0f, 0.0f };
        Float32 references[ CMuscleTable::AXIS_COUNT ] = { 0.0f, 0.0f, 0.0f };
        bool any = false;
        for ( UInt32 a=0; a<CMuscleTable::AXIS_COUNT; ++a )
        {
            const Int32 m = slot.muscles[ a ];
            if ( m < 0 )
                continue;
            const CMuscleTable::SMuscle& muscle = m_table.GetMuscle( (UInt32) m );
            angles[ a ] = muscle.sign * muscle.GetAngle( values[ m ] );
            references[ a ] = muscle.sign * muscle.referenceDegrees;
            any = any || GUCEF_NULL == driven || 0 != driven[ m ];
        }
        if ( !any )
        {
            roleRotations[ r ] = TQuaternion::Identity();
            continue;
        }
        const TQuaternion pose = ComposeRole( r, angles[ CMuscleTable::AXIS_TWIST ], angles[ CMuscleTable::AXIS_FRONTBACK ], angles[ CMuscleTable::AXIS_SIDE ] );
        const TQuaternion reference = ComposeRole( r, references[ CMuscleTable::AXIS_TWIST ], references[ CMuscleTable::AXIS_FRONTBACK ], references[ CMuscleTable::AXIS_SIDE ] );
        roleRotations[ r ] = ( slot.before * reference.Inverse() * pose * slot.after ).Normalized();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMuscleSpaceDecoder::ReadBody( const MATH::TFloat32Vector3D& bodyPosition   ,
                               const MATH::TFloat32Quaternion& bodyRotation ,
                               MATH::TFloat32Vector3D& position             ,
                               MATH::TFloat32Quaternion& rotation           ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    position = bodyPosition;
    rotation = bodyRotation;
    if ( m_table.GetMirrorX() )
    {
        // a mirror of X turns a left-handed rotation into a right-handed one with y and z negated
        position.x = -position.x;
        rotation = TQuaternion::FromXYZW( rotation.x, -rotation.y, -rotation.z, rotation.w );
    }
    const Float32 length = rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w;
    rotation = length > 0.0f ? rotation.Normalized() : TQuaternion::Identity();
}

/*-------------------------------------------------------------------------*/

void
CMuscleSpaceDecoder::DecodeRoot( const MATH::TFloat32Vector3D& bodyPosition    ,
                                 const MATH::TFloat32Quaternion& bodyRotation  ,
                                 const MATH::TFloat32Quaternion* roleRotations ,
                                 UInt32 roleCount                              ,
                                 MATH::TFloat32Vector3D& rootOffset            ,
                                 MATH::TFloat32Quaternion& rootRotation        ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVector position;
    TQuaternion rotation;
    ReadBody( bodyPosition, bodyRotation, position, rotation );
    if ( m_body.FindHips( position, rotation, roleRotations, roleCount, rootOffset, rootRotation ) )
        return;
    TVector reference = m_table.GetReferenceRootPosition();
    if ( m_table.GetMirrorX() )
        reference.x = -reference.x;
    rootOffset = position - reference;
    rootRotation = rotation;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleSpaceDecoder::DecodeClip( const TCurveVector& curves                ,
                                 const CORE::CString& name                 ,
                                 Float32 sampleRate                        ,
                                 CAnimationClip& roleClip                  ,
                                 CORE::CString::StringVector* scalarCurves ) const
{GUCEF_TRACE;

    if ( !m_bound )
        return false;

    // what every curve drives
    const UInt32 muscleCount = m_table.GetMuscleCount();
    TInt32Vector curveOfMuscle( muscleCount, -1 );
    Int32 position[ 3 ] = { -1, -1, -1 };
    Int32 rotation[ 4 ] = { -1, -1, -1, -1 };
    Int32 goals[ 2 ][ 3 ] = { { -1, -1, -1 }, { -1, -1, -1 } };
    TInt32Vector others;
    Float32 duration = 0.0f;
    bool anyKeys = false;
    for ( size_t c=0; c<curves.size(); ++c )
    {
        const SCurve& curve = curves[ c ];
        const UInt32 keys = curve.GetKeyCount();
        if ( 0 == keys )
            continue;
        anyKeys = true;
        if ( curve.times[ keys - 1 ] > duration )
            duration = curve.times[ keys - 1 ];
        const Int32 muscle = m_table.FindMuscle( curve.name );
        if ( muscle >= 0 )
        {
            curveOfMuscle[ muscle ] = (Int32) c;
            continue;
        }
        bool root = false;
        for ( UInt32 i=0; i<3 && !root; ++i )
            if ( curve.name == m_table.GetRootPositionCurve() + VectorComponents[ i ] )
            {
                position[ i ] = (Int32) c;
                root = true;
            }
        for ( UInt32 i=0; i<4 && !root; ++i )
            if ( curve.name == m_table.GetRootRotationCurve() + QuaternionComponents[ i ] )
            {
                rotation[ i ] = (Int32) c;
                root = true;
            }
        for ( UInt32 g=0; g<6 && !root; ++g )
            if ( curve.name == CORE::CString( FootGoalCurves[ g / 3 ] ) + VectorComponents[ g % 3 ] )
                goals[ g / 3 ][ g % 3 ] = (Int32) c;
        if ( !root )
            others.push_back( (Int32) c );
    }
    if ( !anyKeys )
        return false;

    // uniform samples over the duration
    const Float32 rate = sampleRate > 0.0f ? sampleRate : 30.0f;
    UInt32 intervals = (UInt32) floorf( duration * rate + 0.5f );
    if ( duration > 0.0f && 0 == intervals )
        intervals = 1;
    const UInt32 samples = intervals + 1;
    const Float32 trackRate = intervals > 0 ? (Float32) intervals / duration : rate;

    const UInt32 roleCount = (UInt32) m_slots.size();
    GUCEF::vector< TQuaternion > rotations( (size_t) samples * roleCount );
    GUCEF::vector< TVector > rootOffsets( samples );
    GUCEF::vector< TQuaternion > rootRotations( samples );
    TFloat32Vector values( muscleCount, 0.0f );
    TUInt8Vector driven( muscleCount, 0 );
    for ( UInt32 m=0; m<muscleCount; ++m )
        driven[ m ] = curveOfMuscle[ m ] >= 0 ? 1 : 0;
    TFloat32Vector goalOffsets[ 2 ][ 3 ];
    bool hasGoal[ 2 ];
    for ( UInt32 f=0; f<2; ++f )
    {
        hasGoal[ f ] = m_body.HasParts() && m_footRoles[ f ] >= 0 && goals[ f ][ 0 ] >= 0 && goals[ f ][ 1 ] >= 0 && goals[ f ][ 2 ] >= 0;
        for ( UInt32 i=0; i<3 && hasGoal[ f ]; ++i )
            goalOffsets[ f ][ i ].resize( samples );
    }
    const bool hasPosition = position[ 0 ] >= 0 || position[ 1 ] >= 0 || position[ 2 ] >= 0;
    const bool hasRotation = rotation[ 0 ] >= 0 || rotation[ 1 ] >= 0 || rotation[ 2 ] >= 0 || rotation[ 3 ] >= 0;
    for ( UInt32 s=0; s<samples; ++s )
    {
        const Float32 time = intervals > 0 ? duration * (Float32) s / (Float32) intervals : 0.0f;
        for ( UInt32 m=0; m<muscleCount; ++m )
            values[ m ] = curveOfMuscle[ m ] >= 0 ? curves[ curveOfMuscle[ m ] ].Evaluate( time ) : 0.0f;
        const TQuaternion* pose = &rotations[ (size_t) s * roleCount ];
        Decode( values.empty() ? GUCEF_NULL : &values[ 0 ], muscleCount, &rotations[ (size_t) s * roleCount ], roleCount, driven.empty() ? GUCEF_NULL : &driven[ 0 ] );

        const TVector& reference = m_table.GetReferenceRootPosition();
        const Float32 p[ 3 ] = { position[ 0 ] >= 0 ? curves[ position[ 0 ] ].Evaluate( time ) : reference.x,
                                 position[ 1 ] >= 0 ? curves[ position[ 1 ] ].Evaluate( time ) : reference.y,
                                 position[ 2 ] >= 0 ? curves[ position[ 2 ] ].Evaluate( time ) : reference.z };
        Float32 q[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        for ( UInt32 i=0; i<4; ++i )
            if ( rotation[ i ] >= 0 )
                q[ i ] = curves[ rotation[ i ] ].Evaluate( time );
        const TVector bodyPosition( p[ 0 ], p[ 1 ], p[ 2 ] );
        const TQuaternion bodyRotation = TQuaternion::FromXYZW( q[ 0 ], q[ 1 ], q[ 2 ], q[ 3 ] );
        DecodeRoot( bodyPosition, bodyRotation, pose, roleCount, rootOffsets[ s ], rootRotations[ s ] );
        for ( UInt32 f=0; f<2; ++f )
        {
            if ( !hasGoal[ f ] )
                continue;
            TVector goal( curves[ goals[ f ][ 0 ] ].Evaluate( time ), curves[ goals[ f ][ 1 ] ].Evaluate( time ), curves[ goals[ f ][ 2 ] ].Evaluate( time ) );
            if ( m_table.GetMirrorX() )
                goal.x = -goal.x;
            TVector profilePosition;
            TQuaternion profileRotation;
            ReadBody( bodyPosition, bodyRotation, profilePosition, profileRotation );
            TVector offset;
            if ( !m_body.FindFootOffset( (UInt32) m_footRoles[ f ], goal, profilePosition, profileRotation, pose, roleCount, offset ) )
            {
                hasGoal[ f ] = false;
                continue;
            }
            goalOffsets[ f ][ 0 ][ s ] = offset.x;
            goalOffsets[ f ][ 1 ][ s ] = offset.y;
            goalOffsets[ f ][ 2 ][ s ] = offset.z;
        }
        // keep the root rotation on one hemisphere for the interpolation
        if ( s > 0 )
        {
            const TQuaternion& previous = rootRotations[ s - 1 ];
            TQuaternion& current = rootRotations[ s ];
            if ( previous.x * current.x + previous.y * current.y + previous.z * current.z + previous.w * current.w < 0.0f )
                current = TQuaternion::FromXYZW( -current.x, -current.y, -current.z, -current.w );
        }
    }

    roleClip.Clear();
    CAnimationClipInfo& info = roleClip.GetInfo();
    info.name = name;
    info.duration = duration;
    info.frameRate = rate;
    info.space = ANIMATIONCLIPSPACE_ROLE;
    info.profileId = m_profileId;

    // the roles the curves drive
    GUCEF::vector< TQuaternion > track( samples );
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        bool driven = false;
        for ( UInt32 a=0; a<CMuscleTable::AXIS_COUNT && !driven; ++a )
            driven = m_slots[ r ].muscles[ a ] >= 0 && curveOfMuscle[ m_slots[ r ].muscles[ a ] ] >= 0;
        if ( !driven || (Int32) r == m_rootRole )
            continue;
        for ( UInt32 s=0; s<samples; ++s )
            track[ s ] = rotations[ (size_t) s * roleCount + r ];
        CRotationTrack rotationTrack;
        const bool set = samples > 1 ? rotationTrack.SetUniform( trackRate, &track[ 0 ], samples ) : rotationTrack.SetConstant( track[ 0 ] );
        if ( !set || !roleClip.AddRotationTrack( m_roleIds[ r ], rotationTrack ) )
            return false;
    }

    // the root
    if ( m_rootRole >= 0 && hasRotation )
    {
        CRotationTrack rootTrack;
        const bool set = samples > 1 ? rootTrack.SetUniform( trackRate, &rootRotations[ 0 ], samples ) : rootTrack.SetConstant( rootRotations[ 0 ] );
        if ( !set || !roleClip.AddRotationTrack( m_roleIds[ m_rootRole ], rootTrack ) )
            return false;
    }
    if ( m_rootRole >= 0 && hasPosition )
    {
        CVectorTrack rootTrack;
        const bool set = samples > 1 ? rootTrack.SetUniform( trackRate, &rootOffsets[ 0 ], samples ) : rootTrack.SetConstant( rootOffsets[ 0 ] );
        if ( !set || !roleClip.AddTranslationTrack( m_roleIds[ m_rootRole ], rootTrack ) )
            return false;
    }

    // the foot goals
    for ( UInt32 g=0; g<6; ++g )
    {
        const UInt32 foot = g / 3;
        if ( !hasGoal[ foot ] )
            continue;
        const TFloat32Vector& offsets = goalOffsets[ foot ][ g % 3 ];
        CScalarTrack goalTrack;
        const bool set = samples > 1 ? goalTrack.SetUniform( trackRate, &offsets[ 0 ], samples ) : goalTrack.SetConstant( offsets[ 0 ] );
        if ( !set || !roleClip.AddScalarTrack( CHumanoidFootIk::GetGoalTrackName( 0 == foot, g % 3 ), goalTrack ) )
            return false;
    }

    // everything else as scalar curves
    for ( size_t o=0; o<others.size(); ++o )
    {
        const SCurve& curve = curves[ others[ o ] ];
        const UInt32 keys = curve.GetKeyCount();
        bool exact = keys > 1 && curve.inSlopes.size() >= keys && curve.outSlopes.size() >= keys;
        for ( UInt32 k=0; k<keys && exact; ++k )
            exact = !curve.IsStepped( k ) && IsFiniteValue( curve.inSlopes[ k ] ) && IsFiniteValue( curve.outSlopes[ k ] );
        CScalarTrack scalar;
        bool set = false;
        if ( 1 == keys )
            set = scalar.SetConstant( curve.values[ 0 ] );
        else
        if ( exact )
            set = scalar.SetKeyedCubic( &curve.times[ 0 ], &curve.inSlopes[ 0 ], &curve.values[ 0 ], &curve.outSlopes[ 0 ], keys );
        if ( !set && keys > 1 )
        {
            TFloat32Vector sampled( samples );
            for ( UInt32 s=0; s<samples; ++s )
                sampled[ s ] = curve.Evaluate( intervals > 0 ? duration * (Float32) s / (Float32) intervals : 0.0f );
            set = samples > 1 ? scalar.SetUniform( trackRate, &sampled[ 0 ], samples ) : scalar.SetConstant( sampled[ 0 ] );
        }
        if ( set && roleClip.AddScalarTrack( curve.name, scalar ) && GUCEF_NULL != scalarCurves )
            scalarCurves->push_back( curve.name );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
