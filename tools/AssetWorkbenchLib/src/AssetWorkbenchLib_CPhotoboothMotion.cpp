/*
 *  AssetWorkbenchLib: the motion of the content of an animated photo, as data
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTDIRECTIONVECTOR3D_H
#include "gucefMATH_CTDirectionVector3D.h"
#define GUCEF_MATH_CTDIRECTIONVECTOR3D_H
#endif /* GUCEF_MATH_CTDIRECTIONVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTRADIAN_H
#include "gucefMATH_CTRadian.h"
#define GUCEF_MATH_CTRADIAN_H
#endif /* GUCEF_MATH_CTRADIAN_H ? */

#include "AssetWorkbenchLib_CPhotoboothMotion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoboothMotion::MaxFrames;
const UInt32 CPhotoboothMotion::MaxDirections;
const UInt32 CPhotoboothMotion::MaxPictures;
const UInt32 CPhotoboothMotion::MaxFrameDurationMs;

const CORE::CString CPhotoboothMotion::ConfigSectionName = "motion";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTQuaternion< Float32 > TQuaternion;
typedef MATH::CTVector3D< Float32 > TVector;
typedef MATH::CTDirectionVector3D< Float32 > TDirection;

const Float64 Pi = 3.14159265358979323846;
const Float64 DegreesToRadians = Pi / 180.0;

const char* const KindNames[ CPhotoboothMotion::KIND_COUNT ] = { "none", "clip", "turntable", "sway", "drift", "lightSweep" };
const Float32 KindDegrees[ CPhotoboothMotion::KIND_COUNT ] = { 0.0f, 0.0f, 360.0f, 10.0f, 0.0f, 45.0f };

inline bool
IsFinite( Float32 value )
{
    return value == value && value < 3.0e38f && value > -3.0e38f;
}

TQuaternion
Turn( const TVector& unitAxis, Float64 radians )
{
    return TQuaternion::FromAxisAngle( TDirection::FromNormalized( unitAxis ), MATH::CTRadian< Float32 >( (Float32) radians ) );
}

/** sin( 2 pi t ), exactly 0, 1 and -1 at the quarters: what comes back to where it started does so exactly */
Float64
Swing( Float64 t )
{
    const Float64 quarters = ( t - floor( t ) ) * 4.0;
    if ( quarters == 0.0 || quarters == 2.0 )
        return 0.0;
    if ( quarters == 1.0 )
        return 1.0;
    if ( quarters == 3.0 )
        return -1.0;
    return sin( quarters * 0.5 * Pi );
}

/** The time in ms at which 'count' frames of the rate have passed, rounded */
UInt64
FrameTime( UInt32 count, Float32 framesPerSecond )
{
    return (UInt64) floor( (Float64) count * 1000.0 / (Float64) framesPerSecond + 0.5 );
}

Float32
ReadFloat( const CORE::CDataNode& node, const char* name, Float32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( fallback, true );
}

UInt32
ReadUInt( const CORE::CDataNode& node, const char* name, UInt32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( fallback, true );
}

CORE::CString
ReadText( const CORE::CDataNode& node, const char* name, const CORE::CString& fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( fallback, true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothMotion::CPhotoboothMotion( void )
    : CORE::CIConfigurable()
    , kind( KIND_NONE )
    , name()
    , clip()
    , startMs( 0 )
    , endMs( 0 )
    , degrees( 0.0f )
    , axisTilt( 0.0f )
    , axisTiltTowards( 0.0f )
    , frames( 16 )
    , framesPerSecond( 12.0f )
    , frameDurationMs( 0 )
    , directions( 1 )
    , phase( 0.0f )
    , loop( true )
    , pivot( PIVOT_CENTRE )
    , fill( 0.9f )
{GUCEF_TRACE;

    offset[ 0 ] = 0.0f;
    offset[ 1 ] = 0.1f;
    offset[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CPhotoboothMotion::~CPhotoboothMotion()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotion::SetKind( EKind newKind )
{GUCEF_TRACE;

    kind = (Int32) newKind >= 0 && (Int32) newKind < (Int32) KIND_COUNT ? newKind : KIND_NONE;
    degrees = KindDegrees[ kind ];
    pivot = KIND_CLIP == kind ? PIVOT_ORIGIN : PIVOT_CENTRE;
    if ( KIND_CLIP == kind )
        frames = 0;
    else
    if ( 0 == frames )
        frames = 16;
}

/*-------------------------------------------------------------------------*/

const char*
CPhotoboothMotion::GetKindName( EKind kind )
{GUCEF_TRACE;

    return (Int32) kind >= 0 && (Int32) kind < (Int32) KIND_COUNT ? KindNames[ kind ] : KindNames[ KIND_NONE ];
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::TryGetKind( const CORE::CString& name, EKind& kind )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) KIND_COUNT; ++i )
    {
        if ( name.Equals( KindNames[ i ], false ) )
        {
            kind = static_cast< EKind >( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::IsAnimated( void ) const
{GUCEF_TRACE;

    return KIND_NONE != kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothMotion::GetOutputName( void ) const
{GUCEF_TRACE;

    if ( !name.IsNULLOrEmpty() )
        return name;
    if ( KIND_CLIP == kind && !clip.IsNULLOrEmpty() )
        return clip;
    return GetKindName( kind );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !IsAnimated() )
        return true;
    if ( 0 == frames && KIND_CLIP != kind )
    {
        reason = "a motion needs a number of frames: only that of a clip follows from its length";
        return false;
    }
    if ( frames > MaxFrames || directions < 1 || directions > MaxDirections || (UInt64) frames * directions > MaxPictures )
    {
        reason = "a motion has at most " + CORE::UInt32ToString( MaxFrames ) + " frames, 1 to " + CORE::UInt32ToString( MaxDirections ) + " directions and " +
                 CORE::UInt32ToString( MaxPictures ) + " pictures, not " + CORE::UInt32ToString( frames ) + " frames in " + CORE::UInt32ToString( directions ) + " directions";
        return false;
    }
    if ( frameDurationMs > MaxFrameDurationMs || ( 0 == frameDurationMs && !( framesPerSecond >= 0.1f && framesPerSecond <= 240.0f ) ) )
    {
        reason = "a motion needs 0.1 to 240 frames per second, or a duration of a frame of at most " + CORE::UInt32ToString( MaxFrameDurationMs ) + " ms";
        return false;
    }
    const Float32 values[ 6 ] = { degrees, axisTilt, axisTiltTowards, offset[ 0 ], offset[ 1 ], offset[ 2 ] };
    for ( UInt32 i=0; i<6; ++i )
    {
        if ( !IsFinite( values[ i ] ) )
        {
            reason = "an angle or an offset of the motion is not a number";
            return false;
        }
    }
    if ( !( axisTilt >= -90.0f && axisTilt <= 90.0f ) )
    {
        reason = "the axis of the turntable leans at most 90 degrees";
        return false;
    }
    if ( !( phase >= 0.0f && phase <= 1.0f ) )
    {
        reason = "the phase of the motion has to be 0 to 1";
        return false;
    }
    if ( !loop && phase > 0.0f )
    {
        reason = "only a motion that loops can start at another phase";
        return false;
    }
    if ( !( fill > 0.0f && fill <= 1.0f ) )
    {
        reason = "the part of the picture that the motion fills has to be above 0 and at most 1";
        return false;
    }
    if ( KIND_TURNTABLE == kind && loop )
    {
        const Float64 turns = (Float64) degrees / 360.0;
        if ( turns == 0.0 || turns != floor( turns ) )
        {
            reason = "a turntable that loops makes whole turns: the degrees have to be a multiple of 360";
            return false;
        }
    }
    if ( KIND_CLIP == kind && 0 != endMs && endMs <= startMs )
    {
        reason = "the clip has to end after it starts";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::Resolve( UInt32 clipLengthMs, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( KIND_CLIP != kind )
        return true;
    const UInt32 end = 0 == endMs ? clipLengthMs : endMs;
    if ( end > clipLengthMs || startMs >= end )
    {
        problem = "The clip " + GetOutputName() + " is " + CORE::UInt32ToString( clipLengthMs ) + " ms long: it has no part from " +
                  CORE::UInt32ToString( startMs ) + " to " + CORE::UInt32ToString( end ) + " ms";
        return false;
    }
    UInt32 count = frames;
    if ( 0 == count )
    {
        const Float64 period = 0 != frameDurationMs ? (Float64) frameDurationMs : 1000.0 / (Float64) framesPerSecond;
        const Float64 steps = floor( (Float64) ( end - startMs ) / period + 0.5 );
        const Float64 wanted = ( steps < 1.0 ? 1.0 : steps ) + ( loop ? 0.0 : 1.0 );
        if ( wanted > (Float64) MaxFrames )
        {
            problem = "The clip " + GetOutputName() + " has more than " + CORE::UInt32ToString( MaxFrames ) + " frames at this frame rate";
            return false;
        }
        count = (UInt32) wanted;
    }
    CPhotoboothMotion resolved( *this );
    resolved.endMs = end;
    resolved.frames = count;
    CORE::CString reason;
    if ( !resolved.IsValid( reason ) )
    {
        problem = "The motion is not valid: " + reason;
        return false;
    }
    endMs = end;
    frames = count;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothMotion::GetPictureCount( void ) const
{GUCEF_TRACE;

    return frames * directions;
}

/*-------------------------------------------------------------------------*/

Float64
CPhotoboothMotion::GetTimeOfFrame( UInt32 frame ) const
{GUCEF_TRACE;

    if ( 0 == frames )
        return 0.0;
    if ( !loop )
        return frames < 2 ? 0.0 : (Float64) ( frame < frames ? frame : frames - 1 ) / (Float64) ( frames - 1 );
    const Float64 t = (Float64) ( frame % frames ) / (Float64) frames + (Float64) phase;
    return t - floor( t );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothMotion::GetFrameDurationInMs( UInt32 frame ) const
{GUCEF_TRACE;

    if ( 0 != frameDurationMs )
        return frameDurationMs;
    if ( !( framesPerSecond > 0.0f ) )
        return 0;
    const UInt32 index = 0 == frames ? frame : frame % frames;
    return (UInt32) ( FrameTime( index + 1, framesPerSecond ) - FrameTime( index, framesPerSecond ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothMotion::GetTotalDurationInMs( void ) const
{GUCEF_TRACE;

    if ( 0 != frameDurationMs )
        return frameDurationMs * frames;
    return framesPerSecond > 0.0f ? (UInt32) FrameTime( frames, framesPerSecond ) : 0;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotion::Evaluate( UInt32 frame, UInt32 direction, Float32 viewYaw, SPose& pose ) const
{GUCEF_TRACE;

    pose = SPose();
    const Float64 t = GetTimeOfFrame( frame );

    // the horizontal axes of the viewer: towards the eye, and to the right of the picture
    const TVector up( 0.0f, 1.0f, 0.0f );
    const TVector towards( sinf( viewYaw ), 0.0f, cosf( viewYaw ) );
    const TVector right( cosf( viewYaw ), 0.0f, -sinf( viewYaw ) );

    // the direction comes first, the motion is that of the viewer
    const UInt32 count = directions > 0 ? directions : 1;
    Float64 turn = 2.0 * Pi * (Float64) ( direction % count ) / (Float64) count;

    switch ( kind )
    {
        case KIND_CLIP:
        {
            pose.clipTimeMs = startMs + ( endMs > startMs ? (UInt32) floor( t * (Float64) ( endMs - startMs ) + 0.5 ) : 0 );
            break;
        }
        case KIND_TURNTABLE:
        {
            turn += t * (Float64) degrees * DegreesToRadians;
            break;
        }
        case KIND_SWAY:
        {
            // to the right first: clockwise as the viewer sees it
            pose.rotation = Turn( towards, -Swing( t ) * (Float64) degrees * DegreesToRadians );
            break;
        }
        case KIND_DRIFT:
        {
            const Float32 part = (Float32) Swing( t );
            pose.offset = right * ( offset[ 0 ] * part ) + up * ( offset[ 1 ] * part ) + towards * ( offset[ 2 ] * part );
            break;
        }
        case KIND_LIGHT_SWEEP:
        {
            pose.lightAzimuthDegrees = (Float32) ( Swing( t ) * (Float64) degrees );
            break;
        }
        default:
            break;
    }

    if ( turn != 0.0 )
        pose.rotation = pose.rotation * Turn( up, turn );
    if ( KIND_TURNTABLE == kind && 0.0f != axisTilt )
    {
        // the axis itself leans: the content stands on it and turns about it
        const Float64 angle = (Float64) axisTiltTowards * DegreesToRadians;
        const TVector lean = towards * (Float32) cos( angle ) + right * (Float32) sin( angle );
        pose.rotation = Turn( up.Cross( lean ).Normalized(), (Float64) axisTilt * DegreesToRadians ) * pose.rotation;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::SaveConfig( CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    tree.DelChild( ConfigSectionName );
    CORE::CDataNode* node = tree.AddChild( ConfigSectionName, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "kind", CORE::CString( GetKindName( kind ) ) );
    node->SetAttribute( "name", name );
    node->SetAttribute( "clip", clip );
    node->SetAttribute( "startMs", startMs );
    node->SetAttribute( "endMs", endMs );
    node->SetAttribute( "degrees", degrees );
    node->SetAttribute( "axisTilt", axisTilt );
    node->SetAttribute( "axisTiltTowards", axisTiltTowards );
    CORE::CDataNode* list = node->AddChild( "offset", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        list->AddValueAsChild( CORE::CVariant( offset[ i ] ) );
    node->SetAttribute( "frames", frames );
    node->SetAttribute( "framesPerSecond", framesPerSecond );
    node->SetAttribute( "frameDurationMs", frameDurationMs );
    node->SetAttribute( "directions", directions );
    node->SetAttribute( "phase", phase );
    node->SetAttribute( "loop", loop );
    node->SetAttribute( "pivot", CORE::CString( PIVOT_ORIGIN == pivot ? "origin" : "centre" ) );
    node->SetAttribute( "fill", fill );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::Load( const CORE::CDataNode& tree, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CPhotoboothMotion loaded;
    const CORE::CDataNode* node = tree.FindChild( ConfigSectionName );
    if ( GUCEF_NULL == node )
    {
        *this = loaded;
        return true;
    }
    const CORE::CString kindName = ReadText( *node, "kind", CORE::CString::Empty );
    EKind readKind = KIND_NONE;
    if ( !TryGetKind( kindName, readKind ) )
    {
        reason = "the kind of motion \"" + kindName + "\" is not one of none, clip, turntable, sway, drift and lightSweep";
        return false;
    }
    loaded.SetKind( readKind );
    loaded.name = ReadText( *node, "name", loaded.name );
    loaded.clip = ReadText( *node, "clip", loaded.clip );
    loaded.startMs = ReadUInt( *node, "startMs", loaded.startMs );
    loaded.endMs = ReadUInt( *node, "endMs", loaded.endMs );
    loaded.degrees = ReadFloat( *node, "degrees", loaded.degrees );
    loaded.axisTilt = ReadFloat( *node, "axisTilt", loaded.axisTilt );
    loaded.axisTiltTowards = ReadFloat( *node, "axisTiltTowards", loaded.axisTiltTowards );
    const CORE::CDataNode* list = node->FindChild( "offset" );
    if ( GUCEF_NULL != list && 3 == list->GetNrOfDirectChildNodes() )
    {
        UInt32 i = 0;
        for ( CORE::CDataNode::const_iterator entry = list->ConstBegin(); entry != list->ConstEnd() && i<3; ++entry, ++i )
            loaded.offset[ i ] = (*entry)->GetValue().AsFloat32( loaded.offset[ i ], true );
    }
    loaded.frames = ReadUInt( *node, "frames", loaded.frames );
    loaded.framesPerSecond = ReadFloat( *node, "framesPerSecond", loaded.framesPerSecond );
    loaded.frameDurationMs = ReadUInt( *node, "frameDurationMs", loaded.frameDurationMs );
    loaded.directions = ReadUInt( *node, "directions", loaded.directions );
    loaded.phase = ReadFloat( *node, "phase", loaded.phase );
    loaded.loop = node->GetAttributeValueOrChildValueByName( "loop" ).AsBool( loaded.loop, true );
    const CORE::CString pivotName = ReadText( *node, "pivot", CORE::CString::Empty );
    if ( pivotName == "origin" )
        loaded.pivot = PIVOT_ORIGIN;
    else
    if ( pivotName == "centre" )
        loaded.pivot = PIVOT_CENTRE;
    else
    if ( !pivotName.IsNULLOrEmpty() )
    {
        reason = "the pivot of the motion \"" + pivotName + "\" is not one of centre and origin";
        return false;
    }
    loaded.fill = ReadFloat( *node, "fill", loaded.fill );
    if ( !loaded.IsValid( reason ) )
        return false;
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotion::LoadConfig( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( Load( tree, reason ) )
        return true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothMotion: The motion of the photo is not read: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothMotion::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPhotoboothMotion";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
