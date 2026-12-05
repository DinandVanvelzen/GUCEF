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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CHumanoidPlaceholderClips.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CHumanoidPlaceholderClips::PlaceholderTag = "humanoid/placeholder";
const char* const CHumanoidPlaceholderClips::LicenceId = "Apache-2.0";
const Float32 CHumanoidPlaceholderClips::FrameRate = 30.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Vector3D TVector;

const Float32 Pi = 3.14159265358979f;
const Float32 DegToRad = Pi / 180.0f;

/** The roles the clips drive, the order of the tracks */
enum ERole
{
    ROLE_HIPS = 0,
    ROLE_SPINE,
    ROLE_CHEST,
    ROLE_NECK,
    ROLE_HEAD,
    ROLE_LEFTUPPERARM,
    ROLE_LEFTLOWERARM,
    ROLE_RIGHTUPPERARM,
    ROLE_RIGHTLOWERARM,
    ROLE_LEFTUPPERLEG,
    ROLE_LEFTLOWERLEG,
    ROLE_LEFTFOOT,
    ROLE_RIGHTUPPERLEG,
    ROLE_RIGHTLOWERLEG,
    ROLE_RIGHTFOOT,
    ROLE_COUNT
};

const char* const RoleNames[ ROLE_COUNT ] =
{
    "Hips", "Spine", "Chest", "Neck", "Head",
    "LeftUpperArm", "LeftLowerArm", "RightUpperArm", "RightLowerArm",
    "LeftUpperLeg", "LeftLowerLeg", "LeftFoot", "RightUpperLeg", "RightLowerLeg", "RightFoot"
};

/** The first role of the legs: upper body motions drive the roles from the spine to it */
const UInt32 FirstLegRole = ROLE_LEFTUPPERLEG;

/** One sample of a motion: a local rotation per role, the offset of the hips in heights and the root motion so far */
struct SFrame
{
    TQuaternion rotation[ ROLE_COUNT ];
    TVector hips;
    Float32 rootX;
    Float32 rootZ;
};

enum EMotion
{
    MOTION_IDLE = 0,
    MOTION_IDLE_UPPER,
    MOTION_WALK,
    MOTION_RUN,
    MOTION_WAVE,
    MOTION_DODGE,
    MOTION_DODGE_ROLL,
    MOTION_SHOOT,
    MOTION_JUMP,
    MOTION_COUNT
};

struct SMotionInfo
{
    const char* name;
    const char* folder;         /**< below clips/humanoid of the example graphs, may be empty */
    const char* tag;            /**< below the profile */
    const char* description;
    Float32 duration;           /**< a whole number of frames */
    bool loop;
    bool upperBody;
    bool rootMotion;
};

const SMotionInfo Motions[ MOTION_COUNT ] =
{
    { "idle", "locomotion", "idle", "standing, breathing, arms down, a slow look around", 4.0f, true, false, false },
    { "idle-upper", "", "idle", "the idle of the spine, head and arms only, for a layer over another lower body", 4.0f, true, true, false },
    { "walk", "locomotion", "locomotion/walk", "a walk cycle of one second, 1.5 heights per second", 1.0f, true, false, true },
    { "run", "locomotion", "locomotion/run", "a run cycle of 0.7 seconds, 3.6 heights per second", 0.7f, true, false, true },
    { "wave", "gestures", "emote/wave", "the right hand raised and waved, upper body", 2.4f, false, true, false },
    { "dodge", "combat", "combat/dodge", "a crouched side step to the left", 0.8f, false, false, true },
    { "dodge-roll", "combat", "combat/dodge-roll", "a forward roll over the shoulder line", 1.3f, false, false, true },
    { "shoot", "combat", "combat/shoot", "aim forward with both hands, one shot with recoil (event fire), upper body", 0.9f, false, true, false },
    { "jump", "locomotion", "locomotion/jump", "crouch, jump up, land (events jump and land)", 1.3f, false, false, false }
};

TQuaternion
Rot( Float32 x, Float32 y, Float32 z, Float32 degrees )
{
    return CProceduralSetup::AxisAngle( TVector( x, y, z ), degrees * DegToRad );
}

TQuaternion Rx( Float32 degrees ) { return Rot( 1.0f, 0.0f, 0.0f, degrees ); }
TQuaternion Ry( Float32 degrees ) { return Rot( 0.0f, 1.0f, 0.0f, degrees ); }
TQuaternion Rz( Float32 degrees ) { return Rot( 0.0f, 0.0f, 1.0f, degrees ); }

Float32
SmoothStep( Float32 from, Float32 to, Float32 x )
{
    if ( to <= from )
        return x < from ? 0.0f : 1.0f;
    Float32 s = ( x - from ) / ( to - from );
    if ( s < 0.0f )
        s = 0.0f;
    if ( s > 1.0f )
        s = 1.0f;
    return s * s * ( 3.0f - 2.0f * s );
}

/** Rises from 0 to 1 over [in0, in1] and falls back over [out0, out1] */
Float32
Envelope( Float32 t, Float32 in0, Float32 in1, Float32 out0, Float32 out1 )
{
    return SmoothStep( in0, in1, t ) * ( 1.0f - SmoothStep( out0, out1, t ) );
}

Float32 Max0( Float32 v ) { return v > 0.0f ? v : 0.0f; }

/** The arms hang down by this many degrees from the T pose */
const Float32 ArmDown = 72.0f;

TQuaternion LeftArm( Float32 swing, Float32 down ) { return Rx( swing ) * Rz( -down ); }
TQuaternion RightArm( Float32 swing, Float32 down ) { return Rx( swing ) * Rz( down ); }

/** Elbows bend forward: about -Y on the left, +Y on the right */
TQuaternion LeftElbow( Float32 bend ) { return Ry( -bend ); }
TQuaternion RightElbow( Float32 bend ) { return Ry( bend ); }

/** The thigh swings forward for a positive angle, the knee bends back for a positive one, the foot stays near level */
void
Leg( SFrame& f, UInt32 upper, Float32 forward, Float32 knee )
{
    f.rotation[ upper ] = Rx( -forward );
    f.rotation[ upper+1 ] = Rx( knee );
    f.rotation[ upper+2 ] = Rx( 0.7f * ( forward - knee ) );
}

void
Evaluate( UInt32 motion, Float32 t, SFrame& f )
{
    for ( UInt32 r=0; r<ROLE_COUNT; ++r )
        f.rotation[ r ] = TQuaternion::Identity();
    f.hips = TVector( 0.0f, 0.0f, 0.0f );
    f.rootX = 0.0f;
    f.rootZ = 0.0f;

    switch ( motion )
    {
        case MOTION_IDLE:
        case MOTION_IDLE_UPPER:
        {
            const Float32 p = 2.0f * Pi * t / 4.0f;
            const Float32 b = sinf( p );
            f.rotation[ ROLE_SPINE ] = Rx( 1.0f * b );
            f.rotation[ ROLE_CHEST ] = Rx( 1.5f * b );
            f.rotation[ ROLE_HEAD ] = Ry( 8.0f * sinf( p + 0.6f ) ) * Rx( 2.0f * b );
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( 2.0f * b, ArmDown - 2.0f * b );
            f.rotation[ ROLE_RIGHTUPPERARM ] = RightArm( -2.0f * b, ArmDown - 2.0f * b );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f + 3.0f * b );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( 12.0f + 3.0f * b );
            f.hips.y = 0.004f * b;
            Leg( f, ROLE_LEFTUPPERLEG, 0.0f, 2.0f );
            Leg( f, ROLE_RIGHTUPPERLEG, 0.0f, 2.0f );
            break;
        }
        case MOTION_WALK:
        case MOTION_RUN:
        {
            const bool run = MOTION_RUN == motion;
            const Float32 cycle = run ? 0.7f : 1.0f;
            const Float32 p = 2.0f * Pi * t / cycle;
            const Float32 s = sinf( p );
            const Float32 c = cosf( p );
            const Float32 thigh = run ? 45.0f : 25.0f;
            const Float32 kneeSwing = run ? 85.0f : 38.0f;
            const Float32 kneeBase = run ? 20.0f : 6.0f;
            // the left leg is ahead for positive sin, it swings forward while cos is positive
            Leg( f, ROLE_LEFTUPPERLEG, thigh * s, kneeBase + kneeSwing * Max0( c ) );
            Leg( f, ROLE_RIGHTUPPERLEG, -thigh * s, kneeBase + kneeSwing * Max0( -c ) );
            // the arms swing against the legs
            const Float32 arm = run ? 35.0f : 15.0f;
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( arm * s, run ? 68.0f : ArmDown );
            f.rotation[ ROLE_RIGHTUPPERARM ] = RightArm( -arm * s, run ? 68.0f : ArmDown );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( run ? 85.0f : 15.0f );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( run ? 85.0f : 15.0f );
            f.rotation[ ROLE_HIPS ] = Ry( ( run ? 8.0f : 5.0f ) * s );
            f.rotation[ ROLE_SPINE ] = Rx( run ? 10.0f : 2.0f ) * Ry( ( run ? -10.0f : -6.0f ) * s );
            f.rotation[ ROLE_CHEST ] = Ry( ( run ? -4.0f : -2.0f ) * s );
            f.rotation[ ROLE_HEAD ] = Rx( run ? -6.0f : 0.0f ) * Ry( 3.0f * s );
            f.hips.y = ( run ? 0.035f : 0.018f ) * cosf( 2.0f * p ) - ( run ? 0.04f : 0.01f );
            f.rootZ = ( run ? 3.6f : 1.5f ) * t;
            break;
        }
        case MOTION_WAVE:
        {
            const Float32 e = Envelope( t, 0.0f, 0.45f, 1.95f, 2.4f );
            const Float32 w = 25.0f * sinf( 2.0f * Pi * 2.5f * ( t - 0.45f ) ) * Envelope( t, 0.4f, 0.6f, 1.75f, 1.95f );
            f.rotation[ ROLE_RIGHTUPPERARM ] = Ry( 15.0f * e ) * Rz( ArmDown - 107.0f * e );
            f.rotation[ ROLE_RIGHTLOWERARM ] = Rz( -( 85.0f * e + w ) ) * RightElbow( 12.0f * ( 1.0f - e ) );
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( 0.0f, ArmDown );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f );
            f.rotation[ ROLE_SPINE ] = Rz( 2.0f * e );
            f.rotation[ ROLE_CHEST ] = Rz( -4.0f * e );
            f.rotation[ ROLE_HEAD ] = Ry( -12.0f * e ) * Rz( -5.0f * e );
            break;
        }
        case MOTION_DODGE:
        {
            const Float32 s = sinf( Pi * t / 0.8f );
            const Float32 move = SmoothStep( 0.0f, 0.6f, t );
            f.rootX = 0.6f * move;
            f.hips.y = -0.14f * s;
            f.rotation[ ROLE_HIPS ] = Rz( -8.0f * s );
            f.rotation[ ROLE_SPINE ] = Rx( 12.0f * s ) * Rz( -10.0f * s );
            f.rotation[ ROLE_HEAD ] = Rz( 10.0f * s );
            Leg( f, ROLE_LEFTUPPERLEG, 30.0f * s, 50.0f * s );
            Leg( f, ROLE_RIGHTUPPERLEG, 30.0f * s, 50.0f * s );
            f.rotation[ ROLE_LEFTUPPERLEG ] = Rz( 14.0f * s ) * f.rotation[ ROLE_LEFTUPPERLEG ];
            f.rotation[ ROLE_RIGHTUPPERLEG ] = Rz( -10.0f * s ) * f.rotation[ ROLE_RIGHTUPPERLEG ];
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( -40.0f * s, ArmDown - 25.0f * s );
            f.rotation[ ROLE_RIGHTUPPERARM ] = RightArm( -40.0f * s, ArmDown - 25.0f * s );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f + 70.0f * s );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( 12.0f + 70.0f * s );
            break;
        }
        case MOTION_DODGE_ROLL:
        {
            const Float32 tuck = Envelope( t, 0.05f, 0.3f, 0.95f, 1.25f );
            const Float32 roll = 360.0f * SmoothStep( 0.2f, 1.0f, t );
            f.rootZ = 1.8f * SmoothStep( 0.1f, 1.1f, t );
            f.hips.y = -0.55f * tuck;
            f.rotation[ ROLE_HIPS ] = Rx( roll );
            f.rotation[ ROLE_SPINE ] = Rx( 25.0f * tuck );
            f.rotation[ ROLE_CHEST ] = Rx( 20.0f * tuck );
            f.rotation[ ROLE_HEAD ] = Rx( 35.0f * tuck );
            Leg( f, ROLE_LEFTUPPERLEG, 110.0f * tuck, 130.0f * tuck );
            Leg( f, ROLE_RIGHTUPPERLEG, 110.0f * tuck, 130.0f * tuck );
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( -60.0f * tuck, ArmDown );
            f.rotation[ ROLE_RIGHTUPPERARM ] = RightArm( -60.0f * tuck, ArmDown );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f + 90.0f * tuck );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( 12.0f + 90.0f * tuck );
            break;
        }
        case MOTION_SHOOT:
        {
            const Float32 e = Envelope( t, 0.0f, 0.2f, 0.7f, 0.9f );
            const Float32 recoil = Max0( 1.0f - fabsf( t - 0.34f ) / 0.1f ) * ( t > 0.3f ? 1.0f : 0.0f );
            const TQuaternion rightRest = RightArm( 0.0f, ArmDown );
            const TQuaternion rightAim = Rx( -14.0f * recoil ) * Ry( 88.0f );
            const TQuaternion leftRest = LeftArm( 0.0f, ArmDown );
            const TQuaternion leftAim = Ry( -62.0f ) * Rz( -8.0f );
            f.rotation[ ROLE_RIGHTUPPERARM ] = CProceduralSetup::Nlerp( rightRest, rightAim, e );
            f.rotation[ ROLE_LEFTUPPERARM ] = CProceduralSetup::Nlerp( leftRest, leftAim, e );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( 12.0f - 4.0f * e );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f + 50.0f * e );
            f.rotation[ ROLE_SPINE ] = Rx( -4.0f * recoil ) * Ry( -6.0f * e );
            f.rotation[ ROLE_CHEST ] = Ry( -8.0f * e );
            f.rotation[ ROLE_HEAD ] = Ry( 10.0f * e ) * Rx( 4.0f * e );
            break;
        }
        case MOTION_JUMP:
        {
            const Float32 crouch = Envelope( t, 0.0f, 0.25f, 0.3f, 0.42f ) + Envelope( t, 0.93f, 1.03f, 1.08f, 1.3f );
            Float32 air = 0.0f;
            if ( t > 0.42f && t < 0.95f )
            {
                const Float32 u = ( t - 0.42f ) / 0.53f;
                air = 4.0f * u * ( 1.0f - u );
            }
            const Float32 tuck = Envelope( t, 0.42f, 0.6f, 0.8f, 0.95f );
            f.hips.y = -0.16f * crouch + 0.45f * air;
            f.rotation[ ROLE_SPINE ] = Rx( 18.0f * crouch - 4.0f * tuck );
            f.rotation[ ROLE_HEAD ] = Rx( -10.0f * crouch );
            Leg( f, ROLE_LEFTUPPERLEG, 40.0f * crouch + 25.0f * tuck, 70.0f * crouch + 45.0f * tuck );
            Leg( f, ROLE_RIGHTUPPERLEG, 40.0f * crouch + 15.0f * tuck, 70.0f * crouch + 35.0f * tuck );
            f.rotation[ ROLE_LEFTUPPERARM ] = LeftArm( 30.0f * crouch - 120.0f * tuck, ArmDown );
            f.rotation[ ROLE_RIGHTUPPERARM ] = RightArm( 30.0f * crouch - 120.0f * tuck, ArmDown );
            f.rotation[ ROLE_LEFTLOWERARM ] = LeftElbow( 12.0f + 20.0f * tuck );
            f.rotation[ ROLE_RIGHTLOWERARM ] = RightElbow( 12.0f + 20.0f * tuck );
            break;
        }
        default:
            break;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CHumanoidPlaceholderClips::GetMotionCount( void )
{GUCEF_TRACE;

    return MOTION_COUNT;
}

/*-------------------------------------------------------------------------*/

const char*
CHumanoidPlaceholderClips::GetMotionName( UInt32 index )
{GUCEF_TRACE;

    return index < MOTION_COUNT ? Motions[ index ].name : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const char*
CHumanoidPlaceholderClips::GetMotionDescription( UInt32 index )
{GUCEF_TRACE;

    return index < MOTION_COUNT ? Motions[ index ].description : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CHumanoidPlaceholderClips::IsUpperBodyMotion( UInt32 index )
{GUCEF_TRACE;

    return index < MOTION_COUNT && Motions[ index ].upperBody;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHumanoidPlaceholderClips::GetLibraryPath( UInt32 index )
{GUCEF_TRACE;

    if ( index >= MOTION_COUNT )
        return CORE::CString::Empty;
    CORE::CString path = "clips/humanoid/";
    if ( '\0' != *Motions[ index ].folder )
        path += CORE::CString( Motions[ index ].folder ) + "/";
    return path + Motions[ index ].name + ".gucanim";
}

/*-------------------------------------------------------------------------*/

Int32
CHumanoidPlaceholderClips::FindMotion( const CORE::CString& nameOrPath )
{GUCEF_TRACE;

    CORE::CString name = nameOrPath.ReplaceChar( '\\', '/' );
    const Int32 slash = name.HasChar( '/', false );
    if ( slash >= 0 )
        name = name.SubstrFromRange( (UInt32) slash + 1, name.Length() );
    const Int32 dot = name.HasChar( '.', true );
    if ( dot > 0 )
        name = name.SubstrFromRange( 0, (UInt32) dot );
    for ( UInt32 i=0; i<MOTION_COUNT; ++i )
        if ( name.Equals( Motions[ i ].name, false ) )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CHumanoidPlaceholderClips::Build( UInt32 index, CAnimationClip& out )
{GUCEF_TRACE;

    out.Clear();
    if ( index >= MOTION_COUNT )
        return false;
    const SMotionInfo& motion = Motions[ index ];

    const UInt32 count = (UInt32) ( motion.duration * FrameRate + 0.5f ) + 1;
    GUCEF::vector< SFrame > frames( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        // the last frame of a loop is its first, exactly
        const Float32 t = ( i + 1 == count && motion.loop ) ? 0.0f : (Float32) i / FrameRate;
        Evaluate( index, t, frames[ i ] );
        if ( i + 1 == count && motion.loop )
        {
            Evaluate( index, motion.duration, frames[ i ] );
            for ( UInt32 r=0; r<ROLE_COUNT; ++r )
                frames[ i ].rotation[ r ] = frames[ 0 ].rotation[ r ];
            frames[ i ].hips = frames[ 0 ].hips;
        }
    }

    CAnimationClipInfo& info = out.GetInfo();
    info.name = CORE::CString( motion.name ) + " (placeholder)";
    info.duration = (Float32) ( count - 1 ) / FrameRate;
    info.frameRate = FrameRate;
    info.loop = motion.loop;
    info.space = ANIMATIONCLIPSPACE_ROLE;
    info.profileId = "humanoid";
    info.tags.push_back( CORE::CString( "humanoid/" ) + motion.tag );
    info.tags.push_back( PlaceholderTag );
    info.licence = LicenceId;
    info.source = "gucefANIMATION CHumanoidPlaceholderClips: synthetic placeholder motion made in code";

    GUCEF::vector< TQuaternion > rotations( count );
    const UInt32 first = motion.upperBody ? (UInt32) ROLE_SPINE : (UInt32) ROLE_HIPS;
    const UInt32 end = motion.upperBody ? FirstLegRole : (UInt32) ROLE_COUNT;
    for ( UInt32 r=first; r<end; ++r )
    {
        for ( UInt32 i=0; i<count; ++i )
            rotations[ i ] = frames[ i ].rotation[ r ];
        CRotationTrack track;
        if ( !track.SetUniform( FrameRate, &rotations[ 0 ], count ) || !out.AddRotationTrack( RoleNames[ r ], track ) )
            return false;
    }
    if ( !motion.upperBody )
    {
        GUCEF::vector< TVector > offsets( count );
        for ( UInt32 i=0; i<count; ++i )
            offsets[ i ] = frames[ i ].hips;
        CVectorTrack track;
        if ( !track.SetUniform( FrameRate, &offsets[ 0 ], count ) || !out.AddTranslationTrack( RoleNames[ ROLE_HIPS ], track ) )
            return false;
    }
    if ( motion.rootMotion )
    {
        GUCEF::vector< Float32 > xz( 2 * count );
        for ( UInt32 i=0; i<count; ++i )
        {
            // the root motion of a loop goes on past its end: the last sample is at the duration, not at 0
            SFrame end;
            Evaluate( index, (Float32) i / FrameRate, end );
            xz[ 2*i ] = end.rootX;
            xz[ 2*i+1 ] = end.rootZ;
        }
        if ( !out.GetRootMotion().Set( FrameRate, count, &xz[ 0 ], GUCEF_NULL, GUCEF_NULL, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) )
            return false;
    }
    switch ( index )
    {
        case MOTION_SHOOT: out.GetEvents().AddEvent( 0.33f, "fire" ); break;
        case MOTION_JUMP: out.GetEvents().AddEvent( 0.42f, "jump" ); out.GetEvents().AddEvent( 0.95f, "land" ); break;
        case MOTION_DODGE: out.GetEvents().AddEvent( 0.0f, "dodge" ); break;
        case MOTION_DODGE_ROLL: out.GetEvents().AddEvent( 0.0f, "dodge" ); break;
        case MOTION_WAVE: out.GetEvents().AddEvent( 0.6f, "wave" ); break;
        default: break;
    }

    CORE::CString reason;
    if ( !out.Validate( &reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHumanoidPlaceholderClips: The clip " << motion.name << " does not validate: " << reason );
        out.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

TAnimationClipPtr
CHumanoidPlaceholderClips::Create( UInt32 index )
{GUCEF_TRACE;

    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CAnimationClip, MT::CMutex > clip( GUCEF_NEW CAnimationClip() );
    if ( !Build( index, *clip.GetPointerAlways() ) )
        return TAnimationClipPtr();
    return TAnimationClipPtr( clip );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
