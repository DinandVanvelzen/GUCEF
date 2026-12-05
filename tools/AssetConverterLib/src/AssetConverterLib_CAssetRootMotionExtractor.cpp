/*
 *  AssetConverterLib: splits the root motion of a converted clip off its root role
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#include "gucefANIMATION_CRetargetBinding.h"
#define GUCEF_ANIMATION_CRETARGETBINDING_H
#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */

#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#include "gucefANIMATION_CReferencePoseSolver.h"
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBAKER_H
#include "gucefANIMATION_CClipBaker.h"
#define GUCEF_ANIMATION_CCLIPBAKER_H
#endif /* GUCEF_ANIMATION_CCLIPBAKER_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#include "AssetConverterLib_CAssetRootMotionExtractor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef GUCEF::vector< TVector > TVectorVector;
typedef GUCEF::vector< TQuaternion > TQuaternionVector;
typedef GUCEF::vector< Float32 > TFloatVector;

const Float32 Pi = 3.14159265358979f;

/** The sample times of a clip at its frame rate, as CRetargeter samples */
struct SSampleTimes
{
    UInt32 intervals;
    Float32 duration;
    Float32 rate;

    explicit SSampleTimes( const ANIMATION::CAnimationClip& clip )
        : intervals( 0 ), duration( clip.GetInfo().duration ), rate( 0.0f )
    {
        if ( duration > 0.0f && clip.GetInfo().frameRate > 0.0f )
        {
            const Float32 n = floorf( duration * clip.GetInfo().frameRate + 0.5f );
            intervals = n < 1.0f ? 1 : static_cast< UInt32 >( n );
            rate = static_cast< Float32 >( intervals ) / duration;
        }
    }

    UInt32 GetCount( void ) const { return intervals + 1; }

    Float32 GetTime( UInt32 i ) const
    {
        return 0 == intervals ? 0.0f : ( i >= intervals ? duration : duration * static_cast< Float32 >( i ) / static_cast< Float32 >( intervals ) );
    }
};

TQuaternion
YawRotation( Float32 yaw )
{
    return TQuaternion::FromXYZW( 0.0f, sinf( 0.5f * yaw ), 0.0f, cosf( 0.5f * yaw ) );
}

/** Turns a vector about +Y; a quarter turn takes +Z to +X */
TVector
Turn( Float32 yaw, const TVector& v )
{
    const Float32 c = cosf( yaw );
    const Float32 s = sinf( yaw );
    return TVector( c * v.x + s * v.z, v.y, c * v.z - s * v.x );
}

/** The twist angles about +Y of rotations, continuous from sample to sample */
void
YawAngles( const TQuaternionVector& rotations, TFloatVector& angles )
{
    angles.resize( rotations.size() );
    Float32 previous = 0.0f;
    for ( size_t i=0; i<rotations.size(); ++i )
    {
        const TQuaternion& q = rotations[ i ];
        Float32 angle = previous;
        if ( fabsf( q.y ) > 1.0e-6f || fabsf( q.w ) > 1.0e-6f )
        {
            angle = 2.0f * atan2f( q.y, q.w );
            while ( angle - previous > Pi )
                angle -= 2.0f * Pi;
            while ( angle - previous < -Pi )
                angle += 2.0f * Pi;
        }
        angles[ i ] = angle;
        previous = angle;
    }
}

bool
IsExtracted( CAssetRootMotionExtractor::EMode mode, Float32 net, Float32 threshold )
{
    return CAssetRootMotionExtractor::MODE_ON == mode || ( CAssetRootMotionExtractor::MODE_AUTO == mode && net > threshold );
}

void
ReadMode( const CORE::CDataNode& node, const char* name, CAssetRootMotionExtractor::EMode& mode )
{
    const CORE::CString value = node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true ).Lowercase();
    if ( "auto" == value )
        mode = CAssetRootMotionExtractor::MODE_AUTO;
    else
    if ( "on" == value || "true" == value )
        mode = CAssetRootMotionExtractor::MODE_ON;
    else
    if ( "off" == value || "false" == value )
        mode = CAssetRootMotionExtractor::MODE_OFF;
}

bool
SetRotations( ANIMATION::CRotationTrack& track, const SSampleTimes& times, const TQuaternionVector& values )
{
    return track.SetUniform( times.rate, &values[ 0 ], (UInt32) values.size() );
}

/** 'source' with the rotation and translation tracks of one role replaced; the translation is added when the role had none and 'translation' is not NULL */
bool
ReplaceRoleTracks( const ANIMATION::CAnimationClip& source       ,
                   const CORE::CString& role                     ,
                   const ANIMATION::CRotationTrack& rotation     ,
                   const ANIMATION::CVectorTrack* translation    ,
                   ANIMATION::CAnimationClip& out                )
{
    ANIMATION::CAnimationClip made;
    if ( !ANIMATION::CClipBaker::CopyAllButTracks( source, made ) )
        return false;
    bool translated = false;
    bool ok = true;
    for ( UInt32 e=0; e<source.GetTrackCount() && ok; ++e )
    {
        const ANIMATION::CAnimationClip::STrackEntry& entry = source.GetTrackEntry( e );
        const bool own = entry.target == role && entry.chainSample < 0;
        switch ( entry.channel )
        {
            case ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION :
                ok = made.AddRotationTrack( entry.target, own ? rotation : *source.GetRotationTrack( e ), entry.chainSample );
                break;
            case ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION :
                translated = translated || own;
                ok = made.AddTranslationTrack( entry.target, own && GUCEF_NULL != translation ? *translation : *source.GetVectorTrack( e ), entry.chainSample );
                break;
            case ANIMATION::ANIMATIONTRACKCHANNEL_SCALE :
                ok = made.AddScaleTrack( entry.target, *source.GetVectorTrack( e ), entry.chainSample );
                break;
            default :
                ok = made.AddScalarTrack( entry.target, *source.GetScalarTrack( e ) );
                break;
        }
    }
    if ( ok && !translated && GUCEF_NULL != translation )
        ok = made.AddTranslationTrack( role, *translation );
    if ( ok )
        out = made;
    return ok;
}

/**
 *  Splits the motion of a source off the root role of a clip.
 *
 *  @param rotations        per sample the rotation of the role
 *  @param positions        per sample the place of the role, in the profile frame and heights
 *  @param place            the place of the role that its translation track counts from
 *  @param reset            where the motion starts from when the first frame is not locked
 *  @param unit             heights per unit of the translation track
 */
bool
SplitMotion( const CORE::CString& role                      ,
             const SSampleTimes& times                      ,
             const TQuaternionVector& rotations             ,
             const TVectorVector& positions                 ,
             const TQuaternionVector& sourceRotations       ,
             const TVectorVector& sourcePositions           ,
             const TVector& place                           ,
             const TVector& reset                           ,
             Float32 unit                                   ,
             bool hasTranslation                            ,
             const CAssetRootMotionExtractor::SSettings& settings,
             ANIMATION::CAnimationClip& roleClip            )
{
    const UInt32 count = times.GetCount();
    TFloatVector angles;
    YawAngles( sourceRotations, angles );
    const TVector net = sourcePositions[ count-1 ] - sourcePositions[ 0 ];
    const bool planar = hasTranslation && IsExtracted( settings.planar, sqrtf( net.x * net.x + net.z * net.z ), settings.planarThreshold );
    const bool vertical = hasTranslation && IsExtracted( settings.vertical, fabsf( net.y ), settings.verticalThreshold );
    const bool yaw = IsExtracted( settings.yaw, fabsf( angles[ count-1 ] - angles[ 0 ] ) * 180.0f / Pi, settings.yawThreshold );
    if ( !planar && !vertical && !yaw )
        return false;

    // with the first frame locked the motion starts at nothing, else it starts where the source is from the reference
    const TVector base = settings.lockFirstFrame ? sourcePositions[ 0 ] : reset;
    const Float32 baseAngle = settings.lockFirstFrame ? angles[ 0 ] : 0.0f;
    TFloatVector xz( planar ? count * 2 : 0 );
    TFloatVector y( vertical ? count : 0 );
    TFloatVector turns( yaw ? count : 0 );
    TQuaternionVector keptRotations( count );
    TVectorVector keptOffsets( count );
    bool offsetNeeded = hasTranslation;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 angle = yaw ? angles[ i ] - baseAngle : 0.0f;
        const TVector turned = Turn( angle, base );
        const TVector motion( planar ? sourcePositions[ i ].x - turned.x : 0.0f,
                              vertical ? sourcePositions[ i ].y - turned.y : 0.0f,
                              planar ? sourcePositions[ i ].z - turned.z : 0.0f );
        if ( planar )
        {
            xz[ i * 2 ] = motion.x;
            xz[ i * 2 + 1 ] = motion.z;
        }
        if ( vertical )
            y[ i ] = motion.y;
        if ( yaw )
            turns[ i ] = angle;
        keptRotations[ i ] = ( YawRotation( -angle ) * rotations[ i ] ).Normalized();
        keptOffsets[ i ] = ( Turn( -angle, positions[ i ] - motion ) - place ) * ( 1.0f / unit );
    }

    ANIMATION::CRotationTrack rotationTrack;
    ANIMATION::CVectorTrack translationTrack;
    if ( !SetRotations( rotationTrack, times, keptRotations ) || ( offsetNeeded && !translationTrack.SetUniform( times.rate, &keptOffsets[ 0 ], count ) ) )
        return false;
    ANIMATION::CAnimationClip made;
    if ( !ReplaceRoleTracks( roleClip, role, rotationTrack, offsetNeeded ? &translationTrack : GUCEF_NULL, made ) )
        return false;
    UInt32 flags = 0;
    if ( planar )
        flags |= ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ;
    if ( vertical )
        flags |= ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y;
    if ( yaw )
        flags |= ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW;
    if ( settings.lockFirstFrame )
        flags |= ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_LOCK_FIRST_FRAME;
    if ( !made.GetRootMotion().Set( times.rate, count, planar ? &xz[ 0 ] : GUCEF_NULL, vertical ? &y[ 0 ] : GUCEF_NULL, yaw ? &turns[ 0 ] : GUCEF_NULL, flags ) )
        return false;
    roleClip = made;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetRootMotionExtractor::SSettings::SSettings( void )
    : planar( MODE_AUTO )
    , vertical( MODE_OFF )
    , yaw( MODE_AUTO )
    , planarThreshold( 0.1f )
    , verticalThreshold( 0.1f )
    , yawThreshold( 10.0f )
    , lockFirstFrame( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRootMotionExtractor::ReadSettings( const CORE::CDataNode& node, SSettings& settings )
{GUCEF_TRACE;

    ReadMode( node, "xz", settings.planar );
    ReadMode( node, "y", settings.vertical );
    ReadMode( node, "yaw", settings.yaw );
    settings.planarThreshold = node.GetAttributeValueOrChildValueByName( "xzThreshold" ).AsFloat32( settings.planarThreshold, true );
    settings.verticalThreshold = node.GetAttributeValueOrChildValueByName( "yThreshold" ).AsFloat32( settings.verticalThreshold, true );
    settings.yawThreshold = node.GetAttributeValueOrChildValueByName( "yawThreshold" ).AsFloat32( settings.yawThreshold, true );
    settings.lockFirstFrame = node.GetAttributeValueOrChildValueByName( "lockFirstFrame" ).AsBool( settings.lockFirstFrame, true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRootMotionExtractor::Extract( const ANIMATION::CAnimationClip& skeletonClip      ,
                                    const ANIMATION::CSkeletonDefinition& skeleton     ,
                                    const ANIMATION::CRigMapping& mapping              ,
                                    const ANIMATION::CRigProfile& profile              ,
                                    const ANIMATION::CRetargetBinding& binding         ,
                                    const SSettings& settings                          ,
                                    ANIMATION::CAnimationClip& roleClip                )
{GUCEF_TRACE;

    const SSampleTimes times( roleClip );
    if ( 0 == times.intervals || !( binding.GetHeight() > 0.0f ) )
        return false;

    // the role that carries the root motion
    CORE::CString role = profile.rootRole;
    Int32 rotationEntry = roleClip.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
    if ( rotationEntry < 0 )
    {
        role = profile.heightRole;
        rotationEntry = roleClip.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
    }
    const Int32 roleIndex = profile.FindRole( role );
    const Int32 slot = binding.FindSlot( role );
    if ( rotationEntry < 0 || roleIndex < 0 || slot < 0 )
        return false;
    const Int32 bone = binding.GetBoneOfSlot( (UInt32) slot );
    if ( bone < 0 )
        return false;
    const ANIMATION::TRoleTranslationPolicy policy = profile.GetRole( (UInt32) roleIndex ).translation;
    const Int32 translationEntry = roleClip.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );

    // the role: its rotation and its place in the profile frame, in heights
    const Float32 inverseHeight = 1.0f / binding.GetHeight();
    const Float32 unit = ANIMATION::ROLETRANSLATION_ABSOLUTE == policy ? inverseHeight : 1.0f;
    const TQuaternion axes = binding.GetAxesRotation();
    ANIMATION::CReferencePoseSolver::TTransformVector reference;
    ANIMATION::CReferencePoseSolver::GetReferenceModelPose( skeleton, mapping.referenceCorrections, reference );
    const TVector place = axes.Rotate( TVector( reference[ bone ].position ) ) * inverseHeight;
    const UInt32 count = times.GetCount();
    TQuaternionVector rotations( count );
    TVectorVector positions( count, place );
    for ( UInt32 i=0; i<count; ++i )
    {
        rotations[ i ] = ANIMATION::CTrackSampler::SampleRotation( *roleClip.GetRotationTrack( (UInt32) rotationEntry ), times.GetTime( i ) );
        if ( translationEntry >= 0 )
            positions[ i ] = place + ANIMATION::CTrackSampler::SampleVector( *roleClip.GetVectorTrack( (UInt32) translationEntry ), times.GetTime( i ) ) * unit;
    }

    // the motion source: the root motion bone of the mapping when it moves, else the role
    TQuaternionVector sourceRotations = rotations;
    TVectorVector sourcePositions = positions;
    TVector reset = place;
    const Int32 rootBone = mapping.rootMotionBone.IsNULLOrEmpty() ? -1 : skeleton.FindBone( mapping.rootMotionBone );
    if ( rootBone >= 0 && rootBone != bone )
    {
        ANIMATION::CClipBinding::TInt32Vector targets;
        ANIMATION::CClipBinding::ResolveTargets( skeletonClip, skeleton, GUCEF_NULL, targets );
        GUCEF::vector< UInt32 > cursors( targets.size(), 0 );
        ANIMATION::CPose pose( skeleton.GetBoneCount() );
        ANIMATION::CModelSpacePose model( skeleton.GetBoneCount() );
        TQuaternionVector boneRotations( count );
        TVectorVector bonePositions( count );
        TQuaternion first;
        bool moves = false;
        for ( UInt32 i=0; i<count; ++i )
        {
            skeleton.GetBindPose( pose );
            ANIMATION::CTrackSampler::SampleClip( skeletonClip, times.GetTime( i ), targets.empty() ? GUCEF_NULL : &targets[ 0 ], cursors.empty() ? GUCEF_NULL : &cursors[ 0 ], pose );
            ANIMATION::CTransformHierarchySolver::LocalToModel( skeleton, pose, model );
            if ( 0 == i )
                first = model.GetRotation( (UInt32) rootBone );
            boneRotations[ i ] = ( axes * model.GetRotation( (UInt32) rootBone ) * first.Conjugate() * axes.Conjugate() ).Normalized();
            bonePositions[ i ] = axes.Rotate( model.GetTranslation( (UInt32) rootBone ) ) * inverseHeight;
            moves = moves || ( bonePositions[ i ] - bonePositions[ 0 ] ).GetLength() > 1.0e-3f || fabsf( boneRotations[ i ].y ) > 1.0e-3f;
        }
        if ( moves )
        {
            sourceRotations = boneRotations;
            sourcePositions = bonePositions;
            reset = TVector( 0.0f, 0.0f, 0.0f );
        }
    }

    return SplitMotion( role, times, rotations, positions, sourceRotations, sourcePositions, place, reset, unit, translationEntry >= 0, settings, roleClip );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRootMotionExtractor::ExtractFromRoleClip( const ANIMATION::CRigProfile& profile      ,
                                                const MATH::TFloat32Vector3D& rootPlace    ,
                                                const SSettings& settings                  ,
                                                ANIMATION::CAnimationClip& roleClip        )
{GUCEF_TRACE;

    const SSampleTimes times( roleClip );
    const CORE::CString role = profile.rootRole;
    if ( 0 == times.intervals || profile.FindRole( role ) < 0 )
        return false;

    // a role that only moves gets the rotation of the reference pose
    ANIMATION::CAnimationClip made = roleClip;
    if ( made.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION ) < 0 )
    {
        ANIMATION::CRotationTrack still;
        if ( made.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION ) < 0 ||
             !still.SetConstant( TQuaternion::Identity() ) || !made.AddRotationTrack( role, still ) )
            return false;
    }

    // the translations of the role are offsets in heights
    const Int32 rotationEntry = made.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
    const Int32 translationEntry = made.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );
    const TVector place( rootPlace );
    const UInt32 count = times.GetCount();
    TQuaternionVector rotations( count );
    TVectorVector positions( count, place );
    for ( UInt32 i=0; i<count; ++i )
    {
        rotations[ i ] = ANIMATION::CTrackSampler::SampleRotation( *made.GetRotationTrack( (UInt32) rotationEntry ), times.GetTime( i ) );
        if ( translationEntry >= 0 )
            positions[ i ] = place + ANIMATION::CTrackSampler::SampleVector( *made.GetVectorTrack( (UInt32) translationEntry ), times.GetTime( i ) );
    }
    if ( !SplitMotion( role, times, rotations, positions, rotations, positions, place, place, 1.0f, translationEntry >= 0, settings, made ) )
        return false;
    roleClip = made;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRootMotionExtractor::RemoveYaw( const ANIMATION::CRootMotionTrack& motion    ,
                                      const ANIMATION::CRigProfile& profile        ,
                                      ANIMATION::CAnimationClip& roleClip          )
{GUCEF_TRACE;

    const SSampleTimes times( roleClip );
    if ( 0 == ( motion.GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) || 0 == times.intervals )
        return true;

    ANIMATION::CAnimationClip made;
    if ( !ANIMATION::CClipBaker::CopyAllButTracks( roleClip, made ) )
        return false;
    bool ok = true;
    for ( UInt32 e=0; e<roleClip.GetTrackCount() && ok; ++e )
    {
        const ANIMATION::CAnimationClip::STrackEntry& entry = roleClip.GetTrackEntry( e );
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION == entry.channel )
        {
            ok = made.AddTranslationTrack( entry.target, *roleClip.GetVectorTrack( e ), entry.chainSample );
            continue;
        }
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_SCALE == entry.channel )
        {
            ok = made.AddScaleTrack( entry.target, *roleClip.GetVectorTrack( e ), entry.chainSample );
            continue;
        }
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
        {
            ok = made.AddScalarTrack( entry.target, *roleClip.GetScalarTrack( e ) );
            continue;
        }

        // top level: no role above it has a track, and it is no later sample of a chain
        bool top = entry.chainSample <= 0;
        Int32 role = profile.FindRole( entry.target );
        Int32 parent = role < 0 ? -1 : profile.GetParentIndex( (UInt32) role );
        while ( parent >= 0 && top )
        {
            const CORE::CString& id = profile.GetRole( (UInt32) parent ).id;
            top = roleClip.FindTrack( id, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION ) < 0 && roleClip.FindTrack( id, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION, 0 ) < 0;
            parent = profile.GetParentIndex( (UInt32) parent );
        }
        if ( !top )
        {
            ok = made.AddRotationTrack( entry.target, *roleClip.GetRotationTrack( e ), entry.chainSample );
            continue;
        }
        TQuaternionVector values( times.GetCount() );
        for ( UInt32 i=0; i<times.GetCount(); ++i )
            values[ i ] = ( YawRotation( -motion.Sample( times.GetTime( i ) ).yaw ) * ANIMATION::CTrackSampler::SampleRotation( *roleClip.GetRotationTrack( e ), times.GetTime( i ) ) ).Normalized();
        ANIMATION::CRotationTrack track;
        ok = SetRotations( track, times, values ) && made.AddRotationTrack( entry.target, track, entry.chainSample );
    }
    if ( ok )
        roleClip = made;
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRootMotionExtractor::Describe( const ANIMATION::CRootMotionTrack& motion )
{GUCEF_TRACE;

    if ( motion.IsEmpty() )
        return "none";
    const bool planar = 0 != ( motion.GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ );
    const bool vertical = 0 != ( motion.GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y );
    const bool yaw = 0 != ( motion.GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW );
    if ( planar && vertical && yaw )
        return "full";
    CORE::CString text = planar ? "xz" : "";
    if ( vertical )
        text += text.IsNULLOrEmpty() ? "y" : "+y";
    if ( yaw )
        text += text.IsNULLOrEmpty() ? "yaw" : "+yaw";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
