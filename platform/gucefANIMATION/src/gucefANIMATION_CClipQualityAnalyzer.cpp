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
#include <algorithm>

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#include "gucefANIMATION_CRetargeter.h"
#define GUCEF_ANIMATION_CRETARGETER_H
#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CSWINGTWIST_H
#include "gucefANIMATION_CSwingTwist.h"
#define GUCEF_ANIMATION_CSWINGTWIST_H
#endif /* GUCEF_ANIMATION_CSWINGTWIST_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#include "gucefANIMATION_CClipQualityAnalyzer.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 RadiansToDegrees = 180.0f / 3.14159265358979f;

static const char* const CheckCodes[ 4 ] = { "loop-pop", "joint-limit", "foot-sliding", "root-drift" };

/** The angle in degrees between two rotations */
static Float32
AngleBetween( const TQuaternion& a, const TQuaternion& b )
{
    Float32 dot = fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w );
    const Float32 la = sqrtf( a.x * a.x + a.y * a.y + a.z * a.z + a.w * a.w );
    const Float32 lb = sqrtf( b.x * b.x + b.y * b.y + b.z * b.z + b.w * b.w );
    if ( la > 0.0f && lb > 0.0f )
        dot /= la * lb;
    return 2.0f * acosf( dot < 1.0f ? dot : 1.0f ) * RadiansToDegrees;
}

/** The part of a vector along the ground: without its part along 'up' */
static TVector
AlongGround( const TVector& v, const TVector& up )
{
    return v - up * v.Dot( up );
}

/** Keeps the times in order, without repeating one, at most 'maxTimes' */
static void
AddTime( CClipQualityAnalyzer::TFloat32Vector& times, Float32 time, UInt32 maxTimes )
{
    if ( times.size() >= maxTimes )
        return;
    for ( size_t i=0; i<times.size(); ++i )
        if ( fabsf( times[ i ] - time ) < 1.0e-4f )
            return;
    times.push_back( time );
}

/** A joint and how bad it is, to put the worst first */
struct SRanked
{
    CORE::CString name;
    Float32 value;
};

static bool
WorseFirst( const SRanked& a, const SRanked& b )
{
    return a.value > b.value;
}

static void
RankedNames( GUCEF::vector< SRanked >& ranked, CORE::CString::StringVector& names )
{
    std::sort( ranked.begin(), ranked.end(), &WorseFirst );
    names.clear();
    for ( size_t i=0; i<ranked.size(); ++i )
        names.push_back( ranked[ i ].name );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipQualityAnalyzer::SSettings::SSettings( void )
    : checks( CHECK_ALL )
    , sampleRate( 30.0f )
    , loopPopDegrees( 5.0f )
    , loopPopRelative( 0.02f )
    , jointLimitToleranceDegrees( 2.0f )
    , footContactRelative( 0.03f )
    , footSlideRelative( 0.03f )
    , rootDriftRelative( 0.05f )
    , rootHeadingDegrees( 5.0f )
    , maxTimes( 8 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipQualityAnalyzer::SFinding::SFinding( void )
    : code()
    , severity()
    , joints()
    , times()
    , value( 0.0f )
    , limit( 0.0f )
    , unit()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipQualityAnalyzer::SResult::SResult( void )
    : findings()
    , skipped()
    , samples( 0 )
    , height( 0.0f )
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CClipQualityAnalyzer::SResult::Clear( void )
{GUCEF_TRACE;

    findings.clear();
    skipped.clear();
    samples = 0;
    height = 0.0f;
    problem.Clear();
}

/*-------------------------------------------------------------------------*/

CClipQualityAnalyzer::CClipQualityAnalyzer( const CRigProfileRegistry& profiles )
    : m_profiles( profiles )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CClipQualityAnalyzer::GetCheckCode( ECheck check )
{GUCEF_TRACE;

    switch ( check )
    {
        case CHECK_LOOP_POP: return CheckCodes[ 0 ];
        case CHECK_JOINT_LIMIT: return CheckCodes[ 1 ];
        case CHECK_FOOT_SLIDING: return CheckCodes[ 2 ];
        case CHECK_ROOT_DRIFT: return CheckCodes[ 3 ];
        default: return "";
    }
}

/*-------------------------------------------------------------------------*/

bool
CClipQualityAnalyzer::ParseCheckCode( const CORE::CString& code, ECheck& check )
{GUCEF_TRACE;

    const ECheck checks[ 4 ] = { CHECK_LOOP_POP, CHECK_JOINT_LIMIT, CHECK_FOOT_SLIDING, CHECK_ROOT_DRIFT };
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( code == CheckCodes[ i ] )
        {
            check = checks[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CClipQualityAnalyzer::Analyze( const TAnimationClipPtr& clip            ,
                               const TSkeletonDefinitionPtr& skeleton   ,
                               const TRigMappingPtr& mapping            ,
                               const SSettings& settings                ,
                               SResult& result                          ) const
{GUCEF_TRACE;

    result.Clear();
    if ( clip.IsNULL() || skeleton.IsNULL() || 0 == skeleton->GetBoneCount() )
    {
        result.problem = "a clip and a skeleton with bones are needed";
        return false;
    }
    const CAnimationClipInfo& info = clip->GetInfo();
    if ( !( info.duration > 0.0f ) || !( settings.sampleRate > 0.0f ) )
    {
        result.problem = "the clip has no length";
        return false;
    }

    // the clip on the skeleton, as it plays
    TRetargetBindingPtr retarget;
    if ( ANIMATIONCLIPSPACE_ROLE == info.space )
    {
        if ( mapping.IsNULL() )
        {
            result.problem = "the clip is in the role space of " + info.profileId + " and the skeleton has no rig mapping";
            return false;
        }
        retarget = CRetargeter( m_profiles ).Bind( info.profileId, *skeleton, *mapping );
        if ( retarget.IsNULL() )
        {
            result.problem = "the rig mapping does not bind the profile " + info.profileId + " of the clip";
            return false;
        }
    }
    CClipBinding binding;
    if ( !binding.Bind( clip, skeleton, retarget ) )
    {
        result.problem = "the clip cannot be bound to the skeleton";
        return false;
    }
    CClipBinding::SState state;
    binding.PrepareState( state );
    const UInt32 boneCount = skeleton->GetBoneCount();
    const UInt32 frames = static_cast< UInt32 >( ceil( static_cast< Float64 >( info.duration ) * settings.sampleRate ) ) + 1;
    TPoseVector locals( frames, CPose( boneCount ) );
    TModelPoseVector models( frames, CModelSpacePose( boneCount ) );
    TFloat32Vector times( frames, 0.0f );
    for ( UInt32 f=0; f<frames; ++f )
    {
        times[ f ] = info.duration * static_cast< Float32 >( f ) / static_cast< Float32 >( frames - 1 );
        if ( !binding.Sample( times[ f ], state, locals[ f ] ) || !CTransformHierarchySolver::LocalToModel( *skeleton, locals[ f ], models[ f ] ) )
        {
            result.problem = "the clip cannot be sampled on the skeleton";
            return false;
        }
    }
    result.samples = frames;

    // the height of the skeleton in its bind pose along the up axis
    const TVector up = CRetargeter::FindAxes( *skeleton ).up.Normalized();
    CPose bindLocal;
    skeleton->GetBindPose( bindLocal );
    CModelSpacePose bindModel( boneCount );
    Float32 lowest = 0.0f, highest = 0.0f;
    if ( CTransformHierarchySolver::LocalToModel( *skeleton, bindLocal, bindModel ) )
    {
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const Float32 h = bindModel.GetTranslation( b ).Dot( up );
            lowest = 0 == b || h < lowest ? h : lowest;
            highest = 0 == b || h > highest ? h : highest;
        }
    }
    result.height = highest - lowest > 1.0e-6f ? highest - lowest : 1.0f;

    if ( 0 != ( settings.checks & CHECK_LOOP_POP ) )
    {
        if ( info.loop )
            CheckLoopPop( *skeleton, locals, info.duration, result.height, settings, result );
        else
            result.skipped.push_back( CORE::CString( GetCheckCode( CHECK_LOOP_POP ) ) + ": the clip does not loop" );
    }
    if ( 0 != ( settings.checks & CHECK_JOINT_LIMIT ) )
    {
        if ( mapping.IsNULL() )
            result.skipped.push_back( CORE::CString( GetCheckCode( CHECK_JOINT_LIMIT ) ) + ": the skeleton has no rig mapping" );
        else
            CheckJointLimits( *clip, *skeleton, *mapping, settings, result );
    }
    if ( 0 != ( settings.checks & CHECK_FOOT_SLIDING ) )
    {
        if ( mapping.IsNULL() )
            result.skipped.push_back( CORE::CString( GetCheckCode( CHECK_FOOT_SLIDING ) ) + ": the skeleton has no rig mapping" );
        else
            CheckFootSliding( *clip, *skeleton, *mapping, models, times, up, result.height, settings, result );
    }
    if ( 0 != ( settings.checks & CHECK_ROOT_DRIFT ) )
        CheckRootDrift( *clip, *skeleton, mapping.GetPointerAlways(), models, times, up, result.height, settings, result );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipQualityAnalyzer::CheckLoopPop( const CSkeletonDefinition& skeleton, const TPoseVector& locals, Float32 duration, Float32 height,
                                    const SSettings& settings, SResult& result ) const
{GUCEF_TRACE;

    // the joints that pop themselves: their local rotation or place; the joints below them only follow
    const CPose& first = locals.front();
    const CPose& last = locals.back();
    GUCEF::vector< SRanked > ranked;
    Float32 worstAngle = 0.0f, worstDistance = 0.0f;
    const Float32 distanceLimit = settings.loopPopRelative * height;
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const Float32 angle = AngleBetween( first.GetRotation( b ), last.GetRotation( b ) );
        const Float32 distance = ( first.GetTranslation( b ) - last.GetTranslation( b ) ).GetLength();
        if ( angle <= settings.loopPopDegrees && distance <= distanceLimit )
            continue;
        const Float32 angleShare = settings.loopPopDegrees > 0.0f ? angle / settings.loopPopDegrees : angle;
        const Float32 distanceShare = distanceLimit > 0.0f ? distance / distanceLimit : distance;
        SRanked joint;
        joint.name = skeleton.GetBone( b ).name;
        joint.value = angleShare > distanceShare ? angleShare : distanceShare;
        ranked.push_back( joint );
        worstAngle = angle > worstAngle ? angle : worstAngle;
        worstDistance = distance > worstDistance ? distance : worstDistance;
    }
    if ( ranked.empty() )
        return;
    SFinding finding;
    finding.code = GetCheckCode( CHECK_LOOP_POP );
    finding.severity = "error";
    RankedNames( ranked, finding.joints );
    finding.times.push_back( 0.0f );
    finding.times.push_back( duration );
    if ( worstAngle > settings.loopPopDegrees || !( worstDistance > distanceLimit ) )
    {
        finding.value = worstAngle;
        finding.limit = settings.loopPopDegrees;
        finding.unit = "degrees";
    }
    else
    {
        finding.value = worstDistance;
        finding.limit = distanceLimit;
        finding.unit = "units";
    }
    result.findings.push_back( finding );
}

/*-------------------------------------------------------------------------*/

void
CClipQualityAnalyzer::CheckJointLimits( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping& mapping,
                                        const SSettings& settings, SResult& result ) const
{GUCEF_TRACE;

    const CRetargeter retargeter( m_profiles );
    // the bones the clip turns: a role whose bones it leaves in their bind pose is not the clip's to judge
    const bool roleSpace = ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space;
    CORE::CString::StringSet turned;
    for ( UInt32 e=0; e<clip.GetTrackCount() && !roleSpace; ++e )
        if ( ANIMATIONTRACKCHANNEL_ROTATION == clip.GetTrackEntry( e ).channel )
            turned.insert( clip.GetTrackEntry( e ).target );
    GUCEF::vector< SRanked > ranked;
    SFinding finding;
    finding.code = GetCheckCode( CHECK_JOINT_LIMIT );
    finding.severity = "warning";
    finding.limit = settings.jointLimitToleranceDegrees;
    finding.unit = "degrees";
    UInt32 limitedRoles = 0;
    for ( size_t b=0; b<mapping.bindings.size(); ++b )
    {
        const CRigMapping::SBinding& binding = mapping.bindings[ b ];
        TRigProfilePtr profile;
        if ( !m_profiles.TryGetProfile( binding.profileId, profile ) )
            continue;
        // the rotations of the roles, as the retargeting limits them
        CAnimationClip roleClip;
        if ( ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space )
        {
            if ( clip.GetInfo().profileId != binding.profileId )
                continue;
            roleClip = clip;
        }
        else
        if ( !retargeter.ToRoleSpace( clip, skeleton, mapping, binding.profileId, roleClip, settings.sampleRate ) )
        {
            result.skipped.push_back( finding.code + ": the clip cannot be taken to the role space of " + binding.profileId );
            continue;
        }
        const Float32 duration = roleClip.GetInfo().duration;
        const UInt32 frames = static_cast< UInt32 >( ceil( static_cast< Float64 >( duration ) * settings.sampleRate ) ) + 1;
        for ( UInt32 e=0; e<roleClip.GetTrackCount(); ++e )
        {
            const CAnimationClip::STrackEntry& entry = roleClip.GetTrackEntry( e );
            const CRotationTrack* track = roleClip.GetRotationTrack( e );
            const Int32 roleIndex = profile->FindRole( entry.target );
            if ( ANIMATIONTRACKCHANNEL_ROTATION != entry.channel || GUCEF_NULL == track || roleIndex < 0 )
                continue;
            const CRigRole& role = profile->GetRole( static_cast< UInt32 >( roleIndex ) );
            if ( !role.limit.enabled || ROLEKIND_DERIVED == role.kind )
                continue;
            TVector direction = role.direction;
            if ( ROLEKIND_CHAIN == role.kind && entry.chainSample >= 0 )
            {
                Float32 fraction = 0.0f;
                for ( UInt32 c=0; c<roleClip.GetChainCount(); ++c )
                {
                    const CAnimationClip::SChain& chain = roleClip.GetChain( c );
                    if ( chain.role == role.id && static_cast< size_t >( entry.chainSample ) < chain.arcFractions.size() )
                        fraction = chain.arcFractions[ entry.chainSample ];
                }
                direction = role.GetChainDirection( fraction );
            }
            if ( direction.GetSquaredLength() < 1.0e-12f )
                continue;
            CORE::CString bone;
            CRigMapping::TStringVector bones;
            if ( mapping.GetBonesOfRole( binding.profileId, role.id, bones ) && !bones.empty() )
                bone = entry.chainSample >= 0 && static_cast< size_t >( entry.chainSample ) < bones.size() ? bones[ entry.chainSample ] : bones[ 0 ];
            if ( !roleSpace && turned.end() == turned.find( bone ) )
                continue;
            ++limitedRoles;
            Float32 worst = 0.0f;
            TFloat32Vector roleTimes;
            for ( UInt32 f=0; f<frames; ++f )
            {
                const Float32 time = duration * static_cast< Float32 >( f ) / static_cast< Float32 >( frames > 1 ? frames - 1 : 1 );
                const TQuaternion rotation = CTrackSampler::SampleRotation( *track, time );
                const Float32 outside = AngleBetween( rotation, CSwingTwist::Clamp( rotation, direction, role.limit ) );
                if ( outside <= settings.jointLimitToleranceDegrees )
                    continue;
                worst = outside > worst ? outside : worst;
                AddTime( roleTimes, time, settings.maxTimes );
            }
            if ( !( worst > 0.0f ) )
                continue;
            SRanked joint;
            joint.name = ( bone.IsNULLOrEmpty() ? role.id : bone ) + " (" + binding.profileId + "." + role.id + ")";
            joint.value = worst;
            ranked.push_back( joint );
            finding.value = worst > finding.value ? worst : finding.value;
            for ( size_t t=0; t<roleTimes.size(); ++t )
                AddTime( finding.times, roleTimes[ t ], settings.maxTimes );
        }
    }
    if ( 0 == limitedRoles )
        result.skipped.push_back( finding.code + ": no mapped role that the clip turns has a joint limit" );
    if ( ranked.empty() )
        return;
    RankedNames( ranked, finding.joints );
    std::sort( finding.times.begin(), finding.times.end() );
    result.findings.push_back( finding );
}

/*-------------------------------------------------------------------------*/

void
CClipQualityAnalyzer::CheckFootSliding( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping& mapping,
                                        const TModelPoseVector& models, const TFloat32Vector& times, const TVector& up,
                                        Float32 height, const SSettings& settings, SResult& result ) const
{GUCEF_TRACE;

    // the feet: bones of mapped bone roles named after a foot
    GUCEF::vector< UInt32 > feet;
    for ( size_t b=0; b<mapping.bindings.size(); ++b )
    {
        CRigMapping::TRoleToBoneMap::const_iterator r = mapping.bindings[ b ].roles.begin();
        for ( ; r != mapping.bindings[ b ].roles.end(); ++r )
        {
            const CORE::CString role = (*r).first.Lowercase();
            const Int32 bone = skeleton.FindBone( (*r).second );
            if ( bone >= 0 && role.HasSubstr( "foot", true ) >= 0 && role.HasSubstr( "toe", true ) < 0 )
                feet.push_back( static_cast< UInt32 >( bone ) );
        }
    }
    const CORE::CString code = GetCheckCode( CHECK_FOOT_SLIDING );
    if ( feet.empty() )
    {
        result.skipped.push_back( code + ": the rig mapping has no foot" );
        return;
    }

    // where the feet are with the root motion of the clip applied
    const CRootMotionTrack& rootMotion = clip.GetRootMotion();
    const UInt32 frames = static_cast< UInt32 >( models.size() );
    GUCEF::vector< TVector > positions( frames );
    const Float32 contactAbove = settings.footContactRelative * height;
    const Float32 slideLimit = settings.footSlideRelative * height;
    GUCEF::vector< SRanked > ranked;
    SFinding finding;
    finding.code = code;
    finding.severity = "warning";
    finding.limit = slideLimit;
    finding.unit = "units";
    for ( size_t foot=0; foot<feet.size(); ++foot )
    {
        Float32 lowest = 0.0f;
        for ( UInt32 f=0; f<frames; ++f )
        {
            TVector p = models[ f ].GetTranslation( feet[ foot ] );
            if ( !rootMotion.IsEmpty() )
            {
                const SRootMotionSample motion = rootMotion.Sample( times[ f ] );
                const Float32 c = cosf( motion.yaw ), s = sinf( motion.yaw );
                p = TVector( c * p.x + s * p.z + motion.x, p.y + motion.y, -s * p.x + c * p.z + motion.z );
            }
            positions[ f ] = p;
            const Float32 h = p.Dot( up );
            lowest = 0 == f || h < lowest ? h : lowest;
        }
        Float32 worst = 0.0f;
        TFloat32Vector footTimes;
        UInt32 start = 0;
        bool inContact = false;
        for ( UInt32 f=0; f<=frames; ++f )
        {
            const bool contact = f < frames && positions[ f ].Dot( up ) <= lowest + contactAbove;
            if ( contact && !inContact )
                start = f;
            if ( !contact && inContact )
            {
                // how far the foot went along the ground during the contact
                Float32 travel = 0.0f;
                for ( UInt32 g=start+1; g<f; ++g )
                {
                    const Float32 d = AlongGround( positions[ g ] - positions[ start ], up ).GetLength();
                    travel = d > travel ? d : travel;
                }
                if ( travel > slideLimit )
                {
                    worst = travel > worst ? travel : worst;
                    AddTime( footTimes, times[ start ], settings.maxTimes );
                }
            }
            inContact = contact;
        }
        if ( !( worst > 0.0f ) )
            continue;
        SRanked joint;
        joint.name = skeleton.GetBone( feet[ foot ] ).name;
        joint.value = worst;
        ranked.push_back( joint );
        finding.value = worst > finding.value ? worst : finding.value;
        for ( size_t t=0; t<footTimes.size(); ++t )
            AddTime( finding.times, footTimes[ t ], settings.maxTimes );
    }
    if ( ranked.empty() )
        return;
    RankedNames( ranked, finding.joints );
    std::sort( finding.times.begin(), finding.times.end() );
    result.findings.push_back( finding );
}

/*-------------------------------------------------------------------------*/

void
CClipQualityAnalyzer::CheckRootDrift( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping* mapping,
                                      const TModelPoseVector& models, const TFloat32Vector& times, const TVector& up,
                                      Float32 height, const SSettings& settings, SResult& result ) const
{GUCEF_TRACE;

    Int32 root = GUCEF_NULL == mapping || mapping->rootMotionBone.IsNULLOrEmpty() ? -1 : skeleton.FindBone( mapping->rootMotionBone );
    for ( UInt32 b=0; b<skeleton.GetBoneCount() && root < 0; ++b )
        if ( skeleton.GetBone( b ).parent < 0 )
            root = static_cast< Int32 >( b );
    if ( root < 0 )
        return;
    const CAnimationClipInfo& info = clip.GetInfo();
    const Float32 driftLimit = settings.rootDriftRelative * height;
    const Float32 drift = AlongGround( models.back().GetTranslation( static_cast< UInt32 >( root ) ) - models.front().GetTranslation( static_cast< UInt32 >( root ) ), up ).GetLength();
    const CORE::CString code = GetCheckCode( CHECK_ROOT_DRIFT );
    if ( drift > driftLimit )
    {
        SFinding finding;
        finding.code = code;
        finding.severity = "warning";
        finding.joints.push_back( skeleton.GetBone( static_cast< UInt32 >( root ) ).name );
        finding.times.push_back( 0.0f );
        finding.times.push_back( info.duration );
        finding.value = drift;
        finding.limit = driftLimit;
        finding.unit = "units";
        result.findings.push_back( finding );
    }
    const CRootMotionTrack& rootMotion = clip.GetRootMotion();
    if ( info.loop && !rootMotion.IsEmpty() && !times.empty() )
    {
        const Float32 heading = fabsf( ( rootMotion.Sample( times.back() ).yaw - rootMotion.Sample( 0.0f ).yaw ) * RadiansToDegrees );
        if ( heading > settings.rootHeadingDegrees )
        {
            SFinding finding;
            finding.code = code;
            finding.severity = "warning";
            finding.joints.push_back( skeleton.GetBone( static_cast< UInt32 >( root ) ).name );
            finding.times.push_back( 0.0f );
            finding.times.push_back( info.duration );
            finding.value = heading;
            finding.limit = settings.rootHeadingDegrees;
            finding.unit = "degrees";
            result.findings.push_back( finding );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
