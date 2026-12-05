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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#include "gucefANIMATION_CRetargeter.h"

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

const Float32 CRetargeter::DefaultSampleRate = 30.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef GUCEF::vector< TQuaternion > TQuaternionVector;
typedef GUCEF::vector< TVector > TVectorVector;
typedef GUCEF::vector< Float32 > TFloat32Vector;

/*-------------------------------------------------------------------------*/

/** The sample times of a clip: 'intervals' + 1 samples over the duration, 1 sample for a clip without duration */
struct SSampling
{
    UInt32 intervals;
    Float32 duration;
    Float32 rate;                   /**< of the uniform tracks, 0 for a single sample */

    SSampling( Float32 clipDuration, Float32 clipRate, Float32 sampleRate )
        : intervals( 0 ), duration( 0.0f ), rate( 0.0f )
    {
        Float32 wanted = sampleRate > 0.0f ? sampleRate : ( clipRate > 0.0f ? clipRate : CRetargeter::DefaultSampleRate );
        if ( clipDuration > 0.0f && clipDuration <= 1.0e6f )
        {
            duration = clipDuration;
            const Float32 n = floorf( clipDuration * wanted + 0.5f );
            intervals = n < 1.0f ? 1 : static_cast< UInt32 >( n );
            rate = static_cast< Float32 >( intervals ) / clipDuration;
        }
    }

    UInt32 GetCount( void ) const { return intervals + 1; }

    Float32 GetTime( UInt32 i ) const
    {
        return 0 == intervals ? 0.0f : ( i >= intervals ? duration : duration * static_cast< Float32 >( i ) / static_cast< Float32 >( intervals ) );
    }
};

/*-------------------------------------------------------------------------*/

static bool
SetRotations( CRotationTrack& track, const SSampling& sampling, const TQuaternionVector& values )
{GUCEF_TRACE;

    if ( 1 == values.size() || sampling.rate <= 0.0f )
        return track.SetConstant( values[ 0 ] );
    return track.SetUniform( sampling.rate, &values[ 0 ], static_cast< UInt32 >( values.size() ) );
}

/*-------------------------------------------------------------------------*/

static bool
SetVectors( CVectorTrack& track, const SSampling& sampling, const TVectorVector& values )
{GUCEF_TRACE;

    if ( 1 == values.size() || sampling.rate <= 0.0f )
        return track.SetConstant( values[ 0 ] );
    return track.SetUniform( sampling.rate, &values[ 0 ], static_cast< UInt32 >( values.size() ) );
}

/*-------------------------------------------------------------------------*/

static TVector
ToVector( const MATH::TFloat32Vector4D& v )
{
    return TVector( v.x, v.y, v.z );
}

/*-------------------------------------------------------------------------*/

/** Copies events, sync markers and scalar curves */
static bool
CopyExtras( const CAnimationClip& source, CAnimationClip& out )
{GUCEF_TRACE;

    out.GetEvents() = source.GetEvents();
    out.GetSyncMarkers() = source.GetSyncMarkers();
    for ( UInt32 i=0; i<source.GetTrackCount(); ++i )
    {
        const CAnimationClip::STrackEntry& entry = source.GetTrackEntry( i );
        if ( ANIMATIONTRACKCHANNEL_SCALAR != entry.channel )
            continue;
        const CScalarTrack* track = source.GetScalarTrack( i );
        if ( GUCEF_NULL == track || !out.AddScalarTrack( entry.target, *track ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Root motion with its translation scaled */
static bool
CopyRootMotion( const CRootMotionTrack& source, Float32 horizontal, Float32 vertical, CRootMotionTrack& out )
{GUCEF_TRACE;

    if ( source.IsEmpty() )
    {
        out.Clear();
        return true;
    }
    TFloat32Vector xz = source.GetXZ();
    TFloat32Vector y = source.GetY();
    for ( size_t i=0; i<xz.size(); ++i )
        xz[ i ] *= horizontal;
    for ( size_t i=0; i<y.size(); ++i )
        y[ i ] *= vertical;
    return out.Set( source.GetRate(), source.GetSampleCount(), xz.empty() ? GUCEF_NULL : &xz[ 0 ], y.empty() ? GUCEF_NULL : &y[ 0 ],
                    source.GetYaw().empty() ? GUCEF_NULL : &source.GetYaw()[ 0 ], source.GetFlags() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRetargeter::CRetargeter( const CRigProfileRegistry& profiles )
    : m_profiles( profiles )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeter::SAxes
CRetargeter::FindAxes( const CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    SAxes axes;
    CSkeletonTopologyAnalyzer::SAnalysis analysis;
    if ( CSkeletonTopologyAnalyzer().Analyze( skeleton, analysis ) && analysis.hasGeometry )
    {
        axes.up = analysis.up;
        axes.forward = analysis.forward;
    }
    return axes;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeter::Bind( const CORE::CString& profileId         ,
                   const CSkeletonDefinition& skeleton    ,
                   const CRigMapping& mapping             ,
                   CRetargetBinding& binding              ,
                   const SAxes* axes                      ) const
{GUCEF_TRACE;

    CORE::CString id = profileId;
    if ( id.IsNULLOrEmpty() && !mapping.bindings.empty() )
        id = mapping.bindings[ 0 ].profileId;
    TRigProfilePtr profile;
    if ( !m_profiles.TryGetProfile( id, profile ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Retargeter: Profile \"" << id << "\" is not registered" );
        binding.Clear();
        return false;
    }
    return binding.Build( *profile, skeleton, mapping, GUCEF_NULL != axes ? *axes : FindAxes( skeleton ) );
}

/*-------------------------------------------------------------------------*/

TRetargetBindingPtr
CRetargeter::Bind( const CORE::CString& profileId         ,
                   const CSkeletonDefinition& skeleton    ,
                   const CRigMapping& mapping             ,
                   const SAxes* axes                      ) const
{GUCEF_TRACE;

    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CRetargetBinding, MT::CMutex > binding( GUCEF_NEW CRetargetBinding() );
    if ( !Bind( profileId, skeleton, mapping, *binding.GetPointerAlways(), axes ) )
        return TRetargetBindingPtr();
    return TRetargetBindingPtr( binding );
}

/*-------------------------------------------------------------------------*/

bool
CRetargeter::ToRoleSpace( const CAnimationClip& source          ,
                          const CSkeletonDefinition& skeleton   ,
                          const CRigMapping& mapping            ,
                          const CORE::CString& profileId        ,
                          CAnimationClip& roleClip              ,
                          Float32 sampleRate                    ,
                          const SAxes* axes                     ) const
{GUCEF_TRACE;

    const CAnimationClipInfo& sourceInfo = source.GetInfo();
    if ( ANIMATIONCLIPSPACE_SKELETON != sourceInfo.space )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Retargeter: Clip \"" << sourceInfo.name << "\" is in role space already" );
        return false;
    }
    if ( 0 != sourceInfo.skeletonHash && sourceInfo.skeletonHash != skeleton.GetContentHash() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Retargeter: Clip \"" << sourceInfo.name << "\" was made for another skeleton than \"" << skeleton.GetId() << "\"; its tracks bind by bone name" );

    // the source side has the same slots and constants as a binding on it
    CRetargetBinding binding;
    if ( !Bind( profileId, skeleton, mapping, binding, axes ) )
        return false;

    const UInt32 boneCount = skeleton.GetBoneCount();
    const UInt32 slotCount = binding.GetSlotCount();
    const SSampling sampling( sourceInfo.duration, sourceInfo.frameRate, sampleRate );
    const UInt32 sampleCount = sampling.GetCount();

    CClipBinding::TInt32Vector targets;
    CClipBinding::ResolveTargets( source, skeleton, GUCEF_NULL, targets );
    GUCEF::vector< UInt32 > cursors( targets.size(), 0 );

    GUCEF::vector< TQuaternionVector > rotations( slotCount );
    GUCEF::vector< TVectorVector > offsets( slotCount );
    TQuaternionVector Q( slotCount );
    CPose pose( boneCount );
    CModelSpacePose model( boneCount );
    const TQuaternion& axesRotation = binding.m_axes;
    const Float32 inverseHeight = 1.0f / binding.m_height;
    for ( UInt32 i=0; i<sampleCount; ++i )
    {
        skeleton.GetBindPose( pose );
        CTrackSampler::SampleClip( source, sampling.GetTime( i ), targets.empty() ? GUCEF_NULL : &targets[ 0 ], cursors.empty() ? GUCEF_NULL : &cursors[ 0 ], pose );
        CTransformHierarchySolver::LocalToModel( skeleton, pose, model );
        for ( UInt32 s=0; s<slotCount; ++s )
        {
            const CRetargetBinding::SSlot& slot = binding.m_slots[ s ];
            const TQuaternion parent = slot.parent < 0 ? TQuaternion() : Q[ slot.parent ];
            if ( slot.bone < 0 || slot.derived )
            {
                Q[ s ] = parent;
                continue;
            }
            const CRetargetBinding::SBone& bone = binding.m_bones[ slot.bone ];
            Q[ s ] = ( ( axesRotation * model.GetRotation( slot.bone ) ) * bone.reference.Conjugate() ).Normalized();
            TQuaternion q = ( parent.Conjugate() * Q[ s ] ).Normalized();
            rotations[ s ].push_back( q );
            if ( ROLETRANSLATION_NONE != slot.translation )
            {
                TVector offset = axesRotation.Rotate( model.GetTranslation( slot.bone ) - bone.referencePosition );
                if ( ROLETRANSLATION_SCALED == slot.translation )
                    offset = offset * inverseHeight;
                offsets[ s ].push_back( offset );
            }
        }
    }

    CAnimationClip out;
    CAnimationClipInfo& info = out.GetInfo();
    info = sourceInfo;
    info.space = ANIMATIONCLIPSPACE_ROLE;
    info.profileId = binding.GetProfileId();
    info.skeletonId = CORE::CString::Empty;
    info.skeletonHash = 0;
    if ( !( info.frameRate > 0.0f ) )
        info.frameRate = sampling.rate;

    // chains: the arc fractions of the joints in the reference pose
    for ( UInt32 s=0; s<slotCount; ++s )
    {
        const CRetargetBinding::SSlot& slot = binding.m_slots[ s ];
        if ( 0 != slot.chainIndex || slot.bone < 0 )
            continue;
        const UInt32 count = binding.GetSlotCountOfRole( slot.role );
        TFloat32Vector arc( count, 0.0f );
        for ( UInt32 j=0; j<count; ++j )
            arc[ j ] = binding.m_slots[ s + j ].arcFraction;
        if ( !out.AddChain( slot.role, &arc[ 0 ], count ) )
            return false;
    }

    for ( UInt32 s=0; s<slotCount; ++s )
    {
        const CRetargetBinding::SSlot& slot = binding.m_slots[ s ];
        if ( rotations[ s ].empty() )
            continue;
        CRotationTrack track;
        if ( !SetRotations( track, sampling, rotations[ s ] ) || !out.AddRotationTrack( slot.role, track, slot.chainIndex ) )
            return false;
        if ( !offsets[ s ].empty() )
        {
            CVectorTrack vectors;
            if ( !SetVectors( vectors, sampling, offsets[ s ] ) || !out.AddTranslationTrack( slot.role, vectors, slot.chainIndex ) )
                return false;
        }
    }

    if ( !CopyExtras( source, out ) || !CopyRootMotion( source.GetRootMotion(), inverseHeight, inverseHeight, out.GetRootMotion() ) )
        return false;
    roleClip = out;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeter::Bake( const CAnimationClip& roleClip          ,
                   const CSkeletonDefinition& skeleton     ,
                   const CRigMapping& mapping              ,
                   CAnimationClip& baked                   ,
                   Float32 sampleRate                      ,
                   const SAxes* axes                       ) const
{GUCEF_TRACE;

    const CAnimationClipInfo& roleInfo = roleClip.GetInfo();
    if ( ANIMATIONCLIPSPACE_ROLE != roleInfo.space || roleInfo.profileId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Retargeter: Clip \"" << roleInfo.name << "\" is not a role space clip" );
        return false;
    }
    CRetargetBinding binding;
    if ( !Bind( roleInfo.profileId, skeleton, mapping, binding, axes ) )
        return false;

    const UInt32 boneCount = binding.GetBoneCount();
    const UInt32 slotCount = binding.GetSlotCount();
    const SSampling sampling( roleInfo.duration, roleInfo.frameRate, sampleRate );
    const UInt32 sampleCount = sampling.GetCount();

    // the same calls as CClipBinding::Sample()
    CClipBinding::TInt32Vector targets;
    CClipBinding::TChainResampleVector chains;
    UInt32 sampledSlots = slotCount;
    CClipBinding::ResolveTargets( roleClip, skeleton, &binding, targets, &chains, &sampledSlots );
    GUCEF::vector< UInt32 > cursors( targets.size(), 0 );
    GUCEF::vector< UInt8 > translatedSlot( slotCount, 0 );
    for ( UInt32 i=0; i<targets.size(); ++i )
    {
        if ( targets[ i ] >= 0 && static_cast< UInt32 >( targets[ i ] ) < slotCount && ANIMATIONTRACKCHANNEL_TRANSLATION == roleClip.GetTrackEntry( i ).channel )
            translatedSlot[ targets[ i ] ] = 1;
    }

    CPose roleLocals( sampledSlots );
    CPose roleModel;
    CPose boneModel;
    binding.PrepareWorkPoses( roleModel, boneModel );
    CPose pose( boneCount );
    GUCEF::vector< TQuaternionVector > rotations( boneCount );
    GUCEF::vector< TVectorVector > positions( boneCount );
    for ( UInt32 i=0; i<sampleCount; ++i )
    {
        roleLocals.SetIdentity();
        CTrackSampler::SampleClip( roleClip, sampling.GetTime( i ), targets.empty() ? GUCEF_NULL : &targets[ 0 ], cursors.empty() ? GUCEF_NULL : &cursors[ 0 ], roleLocals );
        CClipBinding::ResampleChains( chains, roleLocals );
        if ( !binding.Apply( roleLocals, roleModel, boneModel, pose ) )
            return false;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const CRetargetBinding::SBone& bone = binding.m_bones[ b ];
            if ( bone.slot >= 0 )
                rotations[ b ].push_back( pose.GetRotation( b ) );
            if ( bone.translationSlot >= 0 && 0 != translatedSlot[ bone.translationSlot ] )
                positions[ b ].push_back( pose.GetTranslation( b ) );
        }
    }

    CAnimationClip out;
    CAnimationClipInfo& info = out.GetInfo();
    info = roleInfo;
    info.space = ANIMATIONCLIPSPACE_SKELETON;
    info.profileId = CORE::CString::Empty;
    info.skeletonId = skeleton.GetId();
    info.skeletonHash = skeleton.GetContentHash();
    if ( !( info.frameRate > 0.0f ) )
        info.frameRate = sampling.rate;

    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const CRetargetBinding::SBone& bone = binding.m_bones[ b ];
        const CORE::CString& name = skeleton.GetBone( b ).name;
        if ( rotations[ b ].empty() )
        {
            // an undriven bone whose rest local is not its bind local
            const TQuaternion& bind = skeleton.GetBone( b ).bindLocal.rotation;
            const TQuaternion& rest = bone.local.rotation;
            const Float32 sign = bind.x * rest.x + bind.y * rest.y + bind.z * rest.z + bind.w * rest.w < 0.0f ? -1.0f : 1.0f;
            const Float32 apart = fabsf( bind.x - sign * rest.x ) + fabsf( bind.y - sign * rest.y ) + fabsf( bind.z - sign * rest.z ) + fabsf( bind.w - sign * rest.w );
            if ( apart > 1.0e-6f )
                rotations[ b ].push_back( bone.local.rotation );
        }
        if ( !rotations[ b ].empty() )
        {
            CRotationTrack track;
            if ( !SetRotations( track, sampling, rotations[ b ] ) || !out.AddRotationTrack( name, track ) )
                return false;
        }
        if ( !positions[ b ].empty() )
        {
            CVectorTrack track;
            if ( !SetVectors( track, sampling, positions[ b ] ) || !out.AddTranslationTrack( name, track ) )
                return false;
        }
    }

    if ( !CopyExtras( roleClip, out ) || !CopyRootMotion( roleClip.GetRootMotion(), binding.m_horizontalScale, binding.m_verticalScale, out.GetRootMotion() ) )
        return false;
    baked = out;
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
