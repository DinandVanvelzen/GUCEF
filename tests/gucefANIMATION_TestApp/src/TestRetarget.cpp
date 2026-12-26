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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestAllocationCounter.h"
#include "TestRigSupport.h"

#include "TestRetarget.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Transform3D TTransform;

static const Float32 Pi = 3.14159265f;
static const Float32 FrameRate = 30.0f;
static const UInt32 FrameCount = 31;

/*-------------------------------------------------------------------------*/

/** Shares an object made here as immutable */
template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

/*-------------------------------------------------------------------------*/

static Float32
DegreesBetween( const TVector& a, const TVector& b )
{
    const Float32 lengths = a.GetLength() * b.GetLength();
    if ( !( lengths > 0.0f ) )
        return 180.0f;
    Float32 cosine = a.Dot( b ) / lengths;
    cosine = cosine > 1.0f ? 1.0f : ( cosine < -1.0f ? -1.0f : cosine );
    return acosf( cosine ) * 180.0f / Pi;
}

/*-------------------------------------------------------------------------*/

/** The angle in degrees between two rotations, sign-insensitive */
static Float32
RotationDegrees( const TQuaternion& a, const TQuaternion& b )
{
    // atan2 of the difference keeps its precision near the identity, where acos of the dot product does not
    const TQuaternion d = a.Conjugate() * b;
    return 2.0f * atan2f( sqrtf( d.x * d.x + d.y * d.y + d.z * d.z ), fabsf( d.w ) ) * 180.0f / Pi;
}

/*-------------------------------------------------------------------------*/

static bool
IsFinitePose( const CPose& pose )
{
    for ( UInt32 b=0; b<pose.GetBoneCount(); ++b )
    {
        const TQuaternion& q = pose.GetRotation( b );
        const TVector p = pose.GetTranslation( b );
        const Float32 sum = q.x + q.y + q.z + q.w + p.x + p.y + p.z;
        if ( !( sum == sum ) || !( fabsf( sum ) < 1.0e6f ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static const CORE::CString&
BoneOf( const TTestRoleMap& bones, const char* name )
{
    TTestRoleMap::const_iterator i = bones.find( name );
    if ( i != bones.end() )
        return (*i).second;
    static CORE::CString none;
    return none;
}

/*-------------------------------------------------------------------------*/

/** A model space rotation of a bone over time: base + amplitude * sin( 2 pi t + phase ) degrees about an axis */
struct SMotion
{
    const char* bone;           /**< a role of the bone map, else a bone name */
    TVector axis;
    Float32 base;
    Float32 amplitude;
    Float32 phase;
};

/**
 *  A skeleton space clip of one second at 30 frames per second: the bones of the motions turn in model space, the
 *  others keep their bind locals. With 'moveHips' the hips bone moves up and forward; with 'rootMotion' a root motion
 *  track is added.
 */
static bool
BuildSourceClip( const CSkeletonDefinition& skeleton, const TTestRoleMap& bones, const SMotion* motions, UInt32 motionCount,
                 bool moveHips, bool rootMotion, CAnimationClip& clip )
{
    const UInt32 boneCount = skeleton.GetBoneCount();
    CReferencePoseSolver::TTransformVector bind;
    CReferencePoseSolver::GetReferenceModelPose( skeleton, CRigMapping::TCorrectionMap(), bind );

    GUCEF::vector< Int32 > motionOfBone( boneCount, -1 );
    for ( UInt32 m=0; m<motionCount; ++m )
    {
        const CORE::CString& mapped = BoneOf( bones, motions[ m ].bone );
        const Int32 bone = skeleton.FindBone( mapped.IsNULLOrEmpty() ? CORE::CString( motions[ m ].bone ) : mapped );
        if ( bone < 0 )
            return false;
        motionOfBone[ bone ] = static_cast< Int32 >( m );
    }

    GUCEF::vector< GUCEF::vector< TQuaternion > > locals( boneCount );
    GUCEF::vector< TQuaternion > model( boneCount );
    for ( UInt32 f=0; f<FrameCount; ++f )
    {
        const Float32 t = static_cast< Float32 >( f ) / FrameRate;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const CSkeletonDefinition::SBone& bone = skeleton.GetBone( b );
            if ( motionOfBone[ b ] >= 0 )
            {
                const SMotion& motion = motions[ motionOfBone[ b ] ];
                const Float32 degrees = motion.base + motion.amplitude * sinf( 2.0f * Pi * t + motion.phase );
                model[ b ] = ( AxisAngle( motion.axis, degrees * Pi / 180.0f ) * bind[ b ].rotation ).Normalized();
                locals[ b ].push_back( bone.parent < 0 ? model[ b ] : ( model[ bone.parent ].Conjugate() * model[ b ] ).Normalized() );
            }
            else
            {
                model[ b ] = bone.parent < 0 ? bone.bindLocal.rotation : ( model[ bone.parent ] * bone.bindLocal.rotation ).Normalized();
            }
        }
    }

    clip.Clear();
    CAnimationClipInfo& info = clip.GetInfo();
    info.name = "source";
    info.duration = 1.0f;
    info.frameRate = FrameRate;
    info.loop = true;
    info.space = ANIMATIONCLIPSPACE_SKELETON;
    info.skeletonId = skeleton.GetId();
    info.skeletonHash = skeleton.GetContentHash();
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( locals[ b ].empty() )
            continue;
        CRotationTrack track;
        if ( !track.SetUniform( FrameRate, &locals[ b ][ 0 ], FrameCount ) || !clip.AddRotationTrack( skeleton.GetBone( b ).name, track ) )
            return false;
    }
    if ( moveHips )
    {
        const Int32 hips = skeleton.FindBone( BoneOf( bones, "Hips" ) );
        if ( hips < 0 )
            return false;
        GUCEF::vector< TVector > positions;
        const TTransform::TPositionVector& p = skeleton.GetBone( hips ).bindLocal.position;
        for ( UInt32 f=0; f<FrameCount; ++f )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            positions.push_back( TVector( p.x + 0.02f * t, p.y + 0.05f * sinf( 2.0f * Pi * t ), p.z + 0.3f * t ) );
        }
        CVectorTrack track;
        if ( !track.SetUniform( FrameRate, &positions[ 0 ], FrameCount ) || !clip.AddTranslationTrack( skeleton.GetBone( hips ).name, track ) )
            return false;
    }
    if ( rootMotion )
    {
        Float32 xz[ 2 * FrameCount ];
        Float32 y[ FrameCount ];
        Float32 yaw[ FrameCount ];
        for ( UInt32 f=0; f<FrameCount; ++f )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            xz[ 2 * f ] = 0.1f * t;
            xz[ 2 * f + 1 ] = 1.2f * t;
            y[ f ] = 0.04f * sinf( 2.0f * Pi * t );
            yaw[ f ] = 0.5f * t;
        }
        if ( !clip.GetRootMotion().Set( FrameRate, FrameCount, xz, y, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) )
            return false;
    }
    return clip.Validate();
}

/*-------------------------------------------------------------------------*/

/**
 *  A copy of a skeleton with other proportions: the offsets of all bones scaled by 'overall', those of the arms (and
 *  everything below them) by 'overall' * 'arms'
 */
static bool
ScaledCopy( const CSkeletonDefinition& source, const TTestRoleMap& bones, Float32 overall, Float32 arms, CSkeletonDefinition& out )
{
    const UInt32 boneCount = source.GetBoneCount();
    GUCEF::vector< Float32 > factor( boneCount, overall );
    const char* const armRoles[ 2 ] = { "LeftUpperArm", "RightUpperArm" };
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const CSkeletonDefinition::SBone& bone = source.GetBone( b );
        if ( bone.parent >= 0 && factor[ bone.parent ] != overall )
            factor[ b ] = factor[ bone.parent ];
        for ( UInt32 a=0; a<2; ++a )
        {
            if ( bone.name == BoneOf( bones, armRoles[ a ] ) )
                factor[ b ] = overall * arms;
        }
    }
    CSkeletonDefinitionBuilder builder;
    builder.SetId( source.GetId() + "/scaled" );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const CSkeletonDefinition::SBone& bone = source.GetBone( b );
        TTransform local = bone.bindLocal;
        // the upper arm keeps its place at the shoulder; the bones below it grow
        const Float32 f = bone.parent >= 0 && factor[ bone.parent ] != overall ? factor[ b ] : overall;
        local.position = local.position * f;
        builder.AddBone( bone.name, bone.parent, local );
    }
    return builder.Build( out );
}

/*-------------------------------------------------------------------------*/

/** A humanoid mapping of the bones of a body made by AddTestBody(), with the reference corrections solved */
static bool
MapBody( const CRigProfileRegistry& registry, const CSkeletonDefinition& skeleton, const TTestRoleMap& bones, CRigMapping& mapping )
{
    mapping.Clear();
    mapping.SetSkeleton( skeleton );
    CRigMapping::SBinding& binding = mapping.GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        if ( skeleton.FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }
    return CReferencePoseSolver().Solve( skeleton, registry, mapping );
}

/*-------------------------------------------------------------------------*/

/** A body built by AddTestBody() */
static bool
MakeBody( const STestBodyOptions& options, CSkeletonDefinition& skeleton, TTestRoleMap& bones, CORE::CString::StringVector* tail = GUCEF_NULL,
          bool twistBone = false )
{
    CTestRig rig;
    bones.clear();
    AddTestBody( rig, options, bones, tail );
    if ( twistBone )
    {
        // half way along the left upper arm of a T-pose
        rig.AddAt( "LeftArmTwistHelper", bones[ "LeftUpperArm" ], TVector( 0.32f, 1.45f, 0.0f ), TQuaternion() );
        bones[ "LeftUpperArmTwist" ] = "LeftArmTwistHelper";
    }
    return rig.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

/** Samples a clip binding and solves the model pose */
static bool
SampleModel( const CClipBinding& binding, CClipBinding::SState& state, Float32 time, CPose& local, CModelSpacePose& model )
{
    return binding.Sample( time, state, local ) && IsFinitePose( local ) &&
           CTransformHierarchySolver::LocalToModel( *binding.GetSkeleton(), local, model );
}

/*-------------------------------------------------------------------------*/

static TVector
Joint( const CSkeletonDefinition& skeleton, const CModelSpacePose& model, const CORE::CString& bone )
{
    const Int32 index = skeleton.FindBone( bone );
    return index < 0 ? TVector() : model.GetTranslation( static_cast< UInt32 >( index ) );
}

/*-------------------------------------------------------------------------*/

/** The largest angle in degrees between the limb directions of two posed humanoids */
static Float32
LimbDirectionError( const CSkeletonDefinition& a, const CModelSpacePose& modelA, const TTestRoleMap& bonesA,
                    const CSkeletonDefinition& b, const CModelSpacePose& modelB, const TTestRoleMap& bonesB )
{
    static const char* const segments[][ 2 ] = {
        { "LeftUpperArm", "LeftLowerArm" }, { "LeftLowerArm", "LeftHand" }, { "RightUpperArm", "RightLowerArm" }, { "RightLowerArm", "RightHand" },
        { "LeftUpperLeg", "LeftLowerLeg" }, { "LeftLowerLeg", "LeftFoot" }, { "RightUpperLeg", "RightLowerLeg" }, { "RightLowerLeg", "RightFoot" },
        { "Spine", "Chest" }, { "Neck", "Head" }, { "LeftFoot", "LeftToes" }, { "LeftHand", "LeftMiddleProximal" } };
    Float32 worst = 0.0f;
    for ( size_t s=0; s<sizeof( segments ) / sizeof( segments[ 0 ] ); ++s )
    {
        const CORE::CString& a0 = BoneOf( bonesA, segments[ s ][ 0 ] );
        const CORE::CString& a1 = BoneOf( bonesA, segments[ s ][ 1 ] );
        const CORE::CString& b0 = BoneOf( bonesB, segments[ s ][ 0 ] );
        const CORE::CString& b1 = BoneOf( bonesB, segments[ s ][ 1 ] );
        if ( a0.IsNULLOrEmpty() || a1.IsNULLOrEmpty() || b0.IsNULLOrEmpty() || b1.IsNULLOrEmpty() )
            continue;
        const Float32 angle = DegreesBetween( Joint( a, modelA, a1 ) - Joint( a, modelA, a0 ), Joint( b, modelB, b1 ) - Joint( b, modelB, b0 ) );
        if ( angle > worst )
            worst = angle;
    }
    return worst;
}

/*-------------------------------------------------------------------------*/

static Float64
TicksToMicroseconds( UInt64 ticks, UInt32 iterations )
{
    return static_cast< Float64 >( ticks ) * 1.0e6 / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / static_cast< Float64 >( iterations );
}

/*-------------------------------------------------------------------------*/

static const SMotion BodyMotions[] = {
    { "Hips",          TVector( 0.0f, 1.0f, 0.0f ), 0.0f, 20.0f, 0.0f },
    { "Spine",         TVector( 1.0f, 0.0f, 0.0f ), 5.0f, 10.0f, 0.3f },
    { "Chest",         TVector( 0.0f, 0.0f, 1.0f ), 0.0f, 8.0f, 0.9f },
    { "Neck",          TVector( 0.0f, 1.0f, 0.0f ), 0.0f, 15.0f, 1.2f },
    { "Head",          TVector( 1.0f, 0.0f, 0.0f ), -10.0f, 12.0f, 0.5f },
    { "LeftUpperArm",  TVector( 0.0f, 0.0f, 1.0f ), -50.0f, 30.0f, 0.0f },
    { "LeftLowerArm",  TVector( 0.0f, 1.0f, 0.0f ), 60.0f, 30.0f, 0.7f },
    { "LeftHand",      TVector( 1.0f, 0.0f, 0.0f ), 0.0f, 25.0f, 0.2f },
    { "RightUpperArm", TVector( 0.0f, 0.0f, 1.0f ), 55.0f, 25.0f, 1.1f },
    { "RightLowerArm", TVector( 0.0f, 1.0f, 0.0f ), -40.0f, 20.0f, 0.4f },
    { "LeftUpperLeg",  TVector( 1.0f, 0.0f, 0.0f ), -20.0f, 35.0f, 0.0f },
    { "LeftLowerLeg",  TVector( 1.0f, 0.0f, 0.0f ), 30.0f, 30.0f, 0.6f },
    { "RightUpperLeg", TVector( 1.0f, 0.0f, 0.0f ), -20.0f, 35.0f, Pi },
    { "RightFoot",     TVector( 1.0f, 0.0f, 0.0f ), 10.0f, 15.0f, 0.8f } };
static const UInt32 BodyMotionCount = sizeof( BodyMotions ) / sizeof( BodyMotions[ 0 ] );

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRetargetTests( void )
{GUCEF_TRACE;

    const CRigProfileRegistry registry;
    const CRetargeter retargeter( registry );

    // the source: a T-pose humanoid with turned bone frames
    STestBodyOptions sourceOptions;
    sourceOptions.turnedFrames = true;
    sourceOptions.seed = 3;
    CSkeletonDefinition* sourceSkeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr sourcePtr( Share( sourceSkeleton ) );
    TTestRoleMap sourceBones;
    CRigMapping sourceMapping;
    CAnimationClip sourceClip;
    CAnimationClip roleClip;
    bool sourceReady = MakeBody( sourceOptions, *sourceSkeleton, sourceBones ) &&
                       MapBody( registry, *sourceSkeleton, sourceBones, sourceMapping ) &&
                       BuildSourceClip( *sourceSkeleton, sourceBones, BodyMotions, BodyMotionCount, true, true, sourceClip ) &&
                       retargeter.ToRoleSpace( sourceClip, *sourceSkeleton, sourceMapping, "", roleClip );
    const TAnimationClipPtr sourceClipPtr( Share( GUCEF_NEW CAnimationClip( sourceClip ) ) );
    const TAnimationClipPtr roleClipPtr( Share( GUCEF_NEW CAnimationClip( roleClip ) ) );

    GUCEF_TESTFW_TESTCASE( "Retarget: A skeleton space clip becomes a role space clip of the profile" )
    try
    {
        ASSERT_TRUE( sourceReady );
        const CAnimationClipInfo& info = roleClip.GetInfo();
        ASSERT_TRUE( ANIMATIONCLIPSPACE_ROLE == info.space );
        ASSERT_TRUE( info.profileId == "humanoid" );
        ASSERT_TRUE( 0 == info.skeletonHash );
        ASSERT_TRUE( fabsf( info.duration - 1.0f ) < 1.0e-6f );
        ASSERT_TRUE( roleClip.Validate() );
        ASSERT_TRUE( roleClip.FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );
        ASSERT_TRUE( roleClip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION ) >= 0 );
        ASSERT_TRUE( roleClip.FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_TRANSLATION ) < 0 );
        ASSERT_TRUE( roleClip.FindTrack( "LeftUpperArmTwist", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );
        ASSERT_TRUE( !roleClip.GetRootMotion().IsEmpty() );

        // a role space clip is not converted again, a skeleton space clip is not baked
        CAnimationClip unchanged;
        ASSERT_FALSE( retargeter.ToRoleSpace( roleClip, *sourceSkeleton, sourceMapping, "", unchanged ) );
        ASSERT_FALSE( retargeter.Bake( sourceClip, *sourceSkeleton, sourceMapping, unchanged ) );
        ASSERT_FALSE( retargeter.ToRoleSpace( sourceClip, *sourceSkeleton, sourceMapping, "centaur", unchanged ) );
        ASSERT_TRUE( 0 == unchanged.GetTrackCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: The role space round trip on the same skeleton reproduces the source within 1e-4" )
    try
    {
        ASSERT_TRUE( sourceReady );
        const TRetargetBindingPtr retarget = retargeter.Bind( "", *sourceSkeleton, sourceMapping );
        ASSERT_FALSE( retarget.IsNULL() );
        CClipBinding source;
        CClipBinding role;
        ASSERT_TRUE( source.Bind( sourceClipPtr, sourcePtr ) );
        ASSERT_TRUE( role.Bind( roleClipPtr, sourcePtr, retarget ) );
        ASSERT_TRUE( role.IsRetargeted() );
        ASSERT_FALSE( source.IsRetargeted() );
        CClipBinding::SState sourceState;
        CClipBinding::SState roleState;
        source.PrepareState( sourceState );
        role.PrepareState( roleState );
        const UInt32 boneCount = sourceSkeleton->GetBoneCount();
        CPose a( boneCount );
        CPose b( boneCount );
        Float32 worstRotation = 0.0f;
        Float32 worstPosition = 0.0f;
        for ( UInt32 f=0; f<FrameCount; f += 3 )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( source.Sample( t, sourceState, a ) );
            ASSERT_TRUE( role.Sample( t, roleState, b ) );
            ASSERT_TRUE( IsFinitePose( b ) );
            for ( UInt32 n=0; n<boneCount; ++n )
            {
                const Float32 r = RotationDegrees( a.GetRotation( n ), b.GetRotation( n ) );
                const Float32 p = ( a.GetTranslation( n ) - b.GetTranslation( n ) ).GetLength();
                worstRotation = r > worstRotation ? r : worstRotation;
                worstPosition = p > worstPosition ? p : worstPosition;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: round trip: worst rotation " << worstRotation << " degrees, worst position " << worstPosition << " m" );
        // 1e-4 in quaternion terms is about 0.0115 degrees
        ASSERT_TRUE( worstRotation < 0.0115f );
        ASSERT_TRUE( worstPosition < 1.0e-4f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: The clips of a rig whose arms hang at rest play on it through the mapping that the auto mapper proposes" )
    try
    {
        STestBodyOptions options;
        options.turnedFrames = true;
        options.seed = 5;
        options.armDrop = 90.0f;
        CSkeletonDefinition* hanging = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr hangingPtr( Share( hanging ) );
        TTestRoleMap bones;
        ASSERT_TRUE( MakeBody( options, *hanging, bones ) );

        // the arms do hang
        CReferencePoseSolver::TTransformVector bind;
        CReferencePoseSolver::GetReferenceModelPose( *hanging, CRigMapping::TCorrectionMap(), bind );
        const Int32 shoulder = hanging->FindBone( BoneOf( bones, "LeftUpperArm" ) );
        const Int32 hand = hanging->FindBone( BoneOf( bones, "LeftHand" ) );
        ASSERT_TRUE( shoulder >= 0 && hand >= 0 );
        ASSERT_TRUE( DegreesBetween( TVector( bind[ hand ].position.x - bind[ shoulder ].position.x, bind[ hand ].position.y - bind[ shoulder ].position.y,
                                              bind[ hand ].position.z - bind[ shoulder ].position.z ), TVector( 0.0f, -1.0f, 0.0f ) ) < 1.0f );

        // the role space clip as the converter writes it: against the T pose of the profile
        const CRigAutoMapper mapper( registry );
        CRigMappingProposal made;
        ASSERT_TRUE( mapper.Propose( *hanging, made ) );
        CRigMapping converterMapping = made.mapping;
        ASSERT_TRUE( CReferencePoseSolver().Solve( *hanging, registry, converterMapping ) );
        CAnimationClip clip;
        CAnimationClip roles;
        ASSERT_TRUE( BuildSourceClip( *hanging, bones, BodyMotions, BodyMotionCount, true, false, clip ) );
        ASSERT_TRUE( retargeter.ToRoleSpace( clip, *hanging, converterMapping, "humanoid", roles ) );

        // as an application binds it at run time: the proposal for the profile of the clip, as it is
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.ProposeForProfile( *hanging, "humanoid", proposal ) );
        const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *hanging, proposal.mapping );
        ASSERT_FALSE( retarget.IsNULL() );
        CClipBinding source;
        CClipBinding played;
        ASSERT_TRUE( source.Bind( TAnimationClipPtr( Share( GUCEF_NEW CAnimationClip( clip ) ) ), hangingPtr ) );
        ASSERT_TRUE( played.Bind( TAnimationClipPtr( Share( GUCEF_NEW CAnimationClip( roles ) ) ), hangingPtr, retarget ) );
        CClipBinding::SState sourceState;
        CClipBinding::SState playedState;
        source.PrepareState( sourceState );
        played.PrepareState( playedState );
        const UInt32 boneCount = hanging->GetBoneCount();
        CPose localA( boneCount );
        CPose localB( boneCount );
        CModelSpacePose modelA( boneCount );
        CModelSpacePose modelB( boneCount );
        Float32 worstLimb = 0.0f;
        Float32 worstJoint = 0.0f;
        for ( UInt32 f=0; f<FrameCount; f += 3 )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( SampleModel( source, sourceState, t, localA, modelA ) );
            ASSERT_TRUE( SampleModel( played, playedState, t, localB, modelB ) );
            const Float32 error = LimbDirectionError( *hanging, modelA, bones, *hanging, modelB, bones );
            worstLimb = error > worstLimb ? error : worstLimb;
            for ( UInt32 b=0; b<boneCount; ++b )
            {
                const Float32 d = ( modelA.GetTranslation( b ) - modelB.GetTranslation( b ) ).GetLength();
                worstJoint = d > worstJoint ? d : worstJoint;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: hanging arms through the proposal: worst limb direction " << worstLimb << " degrees, worst joint " << worstJoint << " m" );
        ASSERT_TRUE( worstLimb < 0.1f );
        ASSERT_TRUE( worstJoint < 1.0e-3f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // the target: an A-pose humanoid with other bone frames, 1.25 times as large with arms 1.3 times longer still
    STestBodyOptions targetOptions;
    targetOptions.turnedFrames = true;
    targetOptions.seed = 11;
    targetOptions.armDrop = 35.0f;
    targetOptions.handRoll = 30.0f;
    CSkeletonDefinition targetBody;
    CSkeletonDefinition* targetSkeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr targetPtr( Share( targetSkeleton ) );
    TTestRoleMap targetBones;
    CRigMapping targetMapping;
    const bool targetReady = MakeBody( targetOptions, targetBody, targetBones ) &&
                             ScaledCopy( targetBody, targetBones, 1.25f, 1.3f, *targetSkeleton ) &&
                             MapBody( registry, *targetSkeleton, targetBones, targetMapping );

    GUCEF_TESTFW_TESTCASE( "Retarget: On a humanoid of other proportions, bind pose and bone frames the limb directions match within 0.5 degrees" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *targetSkeleton, targetMapping );
        ASSERT_FALSE( retarget.IsNULL() );
        ASSERT_TRUE( fabsf( retarget->GetHeight() / retargeter.Bind( "", *sourceSkeleton, sourceMapping )->GetHeight() - 1.25f ) < 1.0e-3f );
        CClipBinding source;
        CClipBinding target;
        ASSERT_TRUE( source.Bind( sourceClipPtr, sourcePtr ) );
        ASSERT_TRUE( target.Bind( roleClipPtr, targetPtr, retarget ) );
        CClipBinding::SState sourceState;
        CClipBinding::SState targetState;
        source.PrepareState( sourceState );
        target.PrepareState( targetState );
        CPose localA( sourceSkeleton->GetBoneCount() );
        CPose localB( targetSkeleton->GetBoneCount() );
        CModelSpacePose modelA( sourceSkeleton->GetBoneCount() );
        CModelSpacePose modelB( targetSkeleton->GetBoneCount() );
        Float32 worst = 0.0f;
        for ( UInt32 f=0; f<FrameCount; f += 2 )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( SampleModel( source, sourceState, t, localA, modelA ) );
            ASSERT_TRUE( SampleModel( target, targetState, t, localB, modelB ) );
            const Float32 error = LimbDirectionError( *sourceSkeleton, modelA, sourceBones, *targetSkeleton, modelB, targetBones );
            worst = error > worst ? error : worst;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: limb directions on another humanoid: worst " << worst << " degrees" );
        ASSERT_TRUE( worst <= 0.5f );

        // the bones the binding drives are flagged, the others are not
        const Int32 hips = targetSkeleton->FindBone( BoneOf( targetBones, "Hips" ) );
        ASSERT_TRUE( 0 != ( localB.GetFlags( static_cast< UInt32 >( hips ) ) & CPose::POSEFLAG_WRITTEN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Root translation and root motion scale with the hip height, horizontal and vertical scales apart" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CRigMapping mapping = targetMapping;
            const Float32 horizontal = 0 == variant ? 1.0f : 2.0f;
            const Float32 vertical = 0 == variant ? 1.0f : 0.5f;
            mapping.rootScaleHorizontal = horizontal;
            mapping.rootScaleVertical = vertical;
            const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *targetSkeleton, mapping );
            ASSERT_FALSE( retarget.IsNULL() );
            CClipBinding source;
            CClipBinding target;
            ASSERT_TRUE( source.Bind( sourceClipPtr, sourcePtr ) );
            ASSERT_TRUE( target.Bind( roleClipPtr, targetPtr, retarget ) );
            CClipBinding::SState sourceState;
            CClipBinding::SState targetState;
            source.PrepareState( sourceState );
            target.PrepareState( targetState );
            CPose localA( sourceSkeleton->GetBoneCount() );
            CPose localB( targetSkeleton->GetBoneCount() );
            CModelSpacePose modelA( sourceSkeleton->GetBoneCount() );
            CModelSpacePose modelB( targetSkeleton->GetBoneCount() );
            ASSERT_TRUE( SampleModel( source, sourceState, 0.0f, localA, modelA ) );
            ASSERT_TRUE( SampleModel( target, targetState, 0.0f, localB, modelB ) );
            const TVector startA = Joint( *sourceSkeleton, modelA, BoneOf( sourceBones, "Hips" ) );
            const TVector startB = Joint( *targetSkeleton, modelB, BoneOf( targetBones, "Hips" ) );
            const Float32 t = 7.0f / FrameRate;
            ASSERT_TRUE( SampleModel( source, sourceState, t, localA, modelA ) );
            ASSERT_TRUE( SampleModel( target, targetState, t, localB, modelB ) );
            const TVector moveA = Joint( *sourceSkeleton, modelA, BoneOf( sourceBones, "Hips" ) ) - startA;
            const TVector moveB = Joint( *targetSkeleton, modelB, BoneOf( targetBones, "Hips" ) ) - startB;
            const TVector want( moveA.x * 1.25f * horizontal, moveA.y * 1.25f * vertical, moveA.z * 1.25f * horizontal );
            ASSERT_TRUE( moveA.GetLength() > 0.05f );
            ASSERT_TRUE( ( moveB - want ).GetLength() < 1.0e-4f );

            // root motion: through the binding and baked
            const SRootMotionSample sourceMotion = sourceClip.GetRootMotion().Sample( t );
            const SRootMotionSample scaled = retarget->ScaleRootMotion( roleClip.GetRootMotion().Sample( t ) );
            ASSERT_TRUE( fabsf( scaled.x - sourceMotion.x * 1.25f * horizontal ) < 1.0e-5f );
            ASSERT_TRUE( fabsf( scaled.z - sourceMotion.z * 1.25f * horizontal ) < 1.0e-5f );
            ASSERT_TRUE( fabsf( scaled.y - sourceMotion.y * 1.25f * vertical ) < 1.0e-5f );
            ASSERT_TRUE( fabsf( scaled.yaw - sourceMotion.yaw ) < 1.0e-6f );
            CAnimationClip baked;
            ASSERT_TRUE( retargeter.Bake( roleClip, *targetSkeleton, mapping, baked ) );
            const SRootMotionSample bakedMotion = baked.GetRootMotion().Sample( t );
            ASSERT_TRUE( fabsf( bakedMotion.z - sourceMotion.z * 1.25f * horizontal ) < 1.0e-5f );
            ASSERT_TRUE( fabsf( bakedMotion.y - sourceMotion.y * 1.25f * vertical ) < 1.0e-5f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Runtime and baked retargeting give the same poses" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        CAnimationClip baked;
        ASSERT_TRUE( retargeter.Bake( roleClip, *targetSkeleton, targetMapping, baked ) );
        ASSERT_TRUE( ANIMATIONCLIPSPACE_SKELETON == baked.GetInfo().space );
        ASSERT_TRUE( baked.GetInfo().skeletonHash == targetSkeleton->GetContentHash() );
        ASSERT_TRUE( baked.Validate() );
        const TAnimationClipPtr bakedPtr( Share( GUCEF_NEW CAnimationClip( baked ) ) );
        const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *targetSkeleton, targetMapping );
        CClipBinding runtime;
        CClipBinding bakedBinding;
        ASSERT_TRUE( runtime.Bind( roleClipPtr, targetPtr, retarget ) );
        ASSERT_TRUE( bakedBinding.Bind( bakedPtr, targetPtr ) );
        ASSERT_TRUE( bakedBinding.GetBoundTrackCount() == baked.GetTrackCount() );
        CClipBinding::SState runtimeState;
        CClipBinding::SState bakedState;
        runtime.PrepareState( runtimeState );
        bakedBinding.PrepareState( bakedState );
        const UInt32 boneCount = targetSkeleton->GetBoneCount();
        CPose a( boneCount );
        CPose b( boneCount );
        Float32 worstRotation = 0.0f;
        Float32 worstPosition = 0.0f;
        for ( UInt32 f=0; f<FrameCount; ++f )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( runtime.Sample( t, runtimeState, a ) );
            ASSERT_TRUE( bakedBinding.Sample( t, bakedState, b ) );
            for ( UInt32 n=0; n<boneCount; ++n )
            {
                const Float32 r = RotationDegrees( a.GetRotation( n ), b.GetRotation( n ) );
                const Float32 p = ( a.GetTranslation( n ) - b.GetTranslation( n ) ).GetLength();
                worstRotation = r > worstRotation ? r : worstRotation;
                worstPosition = p > worstPosition ? p : worstPosition;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: runtime against baked: worst rotation " << worstRotation << " degrees, worst position " << worstPosition << " m" );
        ASSERT_TRUE( worstRotation < 0.0115f );
        ASSERT_TRUE( worstPosition < 1.0e-5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Unmapped bones keep their reference local, or their bind local when the mapping says so" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        // the toe tip has no role; give it a correction as the mapping form could
        const CORE::CString* unmapped = GUCEF_NULL;
        Int32 unmappedIndex = -1;
        for ( UInt32 b=0; b<targetSkeleton->GetBoneCount() && GUCEF_NULL == unmapped; ++b )
        {
            CORE::CString profile;
            CORE::CString role;
            Int32 chainIndex = -1;
            if ( targetSkeleton->GetBone( b ).parent >= 0 && !targetMapping.FindRoleOfBone( targetSkeleton->GetBone( b ).name, profile, role, chainIndex ) )
            {
                unmapped = &targetSkeleton->GetBone( b ).name;
                unmappedIndex = static_cast< Int32 >( b );
            }
        }
        ASSERT_TRUE( GUCEF_NULL != unmapped );
        const TQuaternion correction = AxisAngle( TVector( 0.3f, 1.0f, 0.2f ), 0.4f );
        const TQuaternion& bind = targetSkeleton->GetBone( unmappedIndex ).bindLocal.rotation;
        for ( UInt32 mode=0; mode<2; ++mode )
        {
            CRigMapping mapping = targetMapping;
            mapping.referenceCorrections[ *unmapped ] = correction;
            mapping.unmappedBones = 0 == mode ? UNMAPPEDBONEMODE_REFERENCE : UNMAPPEDBONEMODE_BIND;
            const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *targetSkeleton, mapping );
            ASSERT_FALSE( retarget.IsNULL() );
            CClipBinding target;
            ASSERT_TRUE( target.Bind( roleClipPtr, targetPtr, retarget ) );
            CClipBinding::SState state;
            target.PrepareState( state );
            CPose pose( targetSkeleton->GetBoneCount() );
            ASSERT_TRUE( target.Sample( 0.4f, state, pose ) );
            const TQuaternion want = 0 == mode ? ( bind * correction ).Normalized() : bind;
            ASSERT_TRUE( RotationDegrees( pose.GetRotation( static_cast< UInt32 >( unmappedIndex ) ), want ) < 0.01f );
            ASSERT_TRUE( 0 == ( pose.GetFlags( static_cast< UInt32 >( unmappedIndex ) ) & CPose::POSEFLAG_WRITTEN ) );
            // baking keeps the reference local as a constant track
            CAnimationClip baked;
            ASSERT_TRUE( retargeter.Bake( roleClip, *targetSkeleton, mapping, baked ) );
            ASSERT_TRUE( ( baked.FindTrack( *unmapped, ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 ) == ( 0 == mode ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: A derived twist role takes half the twist of the lower arm" )
    try
    {
        CSkeletonDefinition* twistSkeleton = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr twistPtr( Share( twistSkeleton ) );
        TTestRoleMap twistBones;
        CRigMapping twistMapping;
        STestBodyOptions options;
        ASSERT_TRUE( MakeBody( options, *twistSkeleton, twistBones, GUCEF_NULL, true ) );
        ASSERT_TRUE( MapBody( registry, *twistSkeleton, twistBones, twistMapping ) );
        ASSERT_TRUE( twistMapping.ValidateAgainst( registry, *twistSkeleton ) );

        // the source twists its left lower arm about the arm by 60 degrees
        static const SMotion twist[] = { { "LeftLowerArm", TVector( 1.0f, 0.0f, 0.0f ), 60.0f, 0.0f, 0.0f } };
        CAnimationClip clip;
        CAnimationClip role;
        ASSERT_TRUE( BuildSourceClip( *sourceSkeleton, sourceBones, twist, 1, false, false, clip ) );
        ASSERT_TRUE( retargeter.ToRoleSpace( clip, *sourceSkeleton, sourceMapping, "humanoid", role ) );
        const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *twistSkeleton, twistMapping );
        ASSERT_FALSE( retarget.IsNULL() );
        CClipBinding binding;
        ASSERT_TRUE( binding.Bind( TAnimationClipPtr( Share( GUCEF_NEW CAnimationClip( role ) ) ), twistPtr, retarget ) );
        CClipBinding::SState state;
        binding.PrepareState( state );
        const UInt32 boneCount = twistSkeleton->GetBoneCount();
        CPose local( boneCount );
        CModelSpacePose model( boneCount );
        ASSERT_TRUE( SampleModel( binding, state, 0.5f, local, model ) );
        CReferencePoseSolver::TTransformVector reference;
        CReferencePoseSolver::GetReferenceModelPose( *twistSkeleton, twistMapping.referenceCorrections, reference );
        const Int32 helper = twistSkeleton->FindBone( "LeftArmTwistHelper" );
        const Int32 lower = twistSkeleton->FindBone( BoneOf( twistBones, "LeftLowerArm" ) );
        ASSERT_TRUE( helper >= 0 && lower >= 0 );
        const TQuaternion helperDelta = ( model.GetRotation( helper ) * reference[ helper ].rotation.Conjugate() ).Normalized();
        const TQuaternion lowerDelta = ( model.GetRotation( lower ) * reference[ lower ].rotation.Conjugate() ).Normalized();
        const Float32 halfTurn = RotationDegrees( helperDelta, AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 30.0f * Pi / 180.0f ) );
        const Float32 fullTurn = RotationDegrees( lowerDelta, AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 60.0f * Pi / 180.0f ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: twist helper off by " << halfTurn << " degrees, lower arm by " << fullTurn );
        ASSERT_TRUE( halfTurn < 0.05f );
        ASSERT_TRUE( fullTurn < 0.05f );
        ASSERT_TRUE( 0 != ( local.GetFlags( static_cast< UInt32 >( helper ) ) & CPose::POSEFLAG_WRITTEN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Role limits clamp only when the mapping enables them" )
    try
    {
        ASSERT_TRUE( sourceReady );
        // the left elbow bends 170 degrees; the humanoid profile allows a swing of 150
        static const SMotion bend[] = { { "LeftLowerArm", TVector( 0.0f, 1.0f, 0.0f ), 170.0f, 0.0f, 0.0f } };
        CAnimationClip clip;
        CAnimationClip role;
        ASSERT_TRUE( BuildSourceClip( *sourceSkeleton, sourceBones, bend, 1, false, false, clip ) );
        ASSERT_TRUE( retargeter.ToRoleSpace( clip, *sourceSkeleton, sourceMapping, "humanoid", role ) );
        const TAnimationClipPtr rolePtr( Share( GUCEF_NEW CAnimationClip( role ) ) );
        for ( UInt32 limited=0; limited<2; ++limited )
        {
            CRigMapping mapping = sourceMapping;
            mapping.limits = 1 == limited;
            const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *sourceSkeleton, mapping );
            CClipBinding binding;
            ASSERT_TRUE( binding.Bind( rolePtr, sourcePtr, retarget ) );
            CClipBinding::SState state;
            binding.PrepareState( state );
            CPose local( sourceSkeleton->GetBoneCount() );
            CModelSpacePose model( sourceSkeleton->GetBoneCount() );
            ASSERT_TRUE( SampleModel( binding, state, 0.0f, local, model ) );
            const TVector upper = Joint( *sourceSkeleton, model, BoneOf( sourceBones, "LeftLowerArm" ) ) - Joint( *sourceSkeleton, model, BoneOf( sourceBones, "LeftUpperArm" ) );
            const TVector lower = Joint( *sourceSkeleton, model, BoneOf( sourceBones, "LeftHand" ) ) - Joint( *sourceSkeleton, model, BoneOf( sourceBones, "LeftLowerArm" ) );
            const Float32 elbow = DegreesBetween( upper, lower );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: elbow bend with limits " << ( limited ? "on: " : "off: " ) << elbow << " degrees" );
            ASSERT_TRUE( fabsf( elbow - ( limited ? 150.0f : 170.0f ) ) < 0.5f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: One mapping with a humanoid upper body and a serpent tail plays clips of both profiles" )
    try
    {
        ASSERT_TRUE( sourceReady );
        STestBodyOptions options;
        options.legs = false;
        options.tail = 10;
        options.armDrop = 40.0f;
        options.turnedFrames = true;
        CSkeletonDefinition* creature = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr creaturePtr( Share( creature ) );
        TTestRoleMap creatureBones;
        CORE::CString::StringVector tail;
        ASSERT_TRUE( MakeBody( options, *creature, creatureBones, &tail ) );
        const CRigAutoMapper mapper( registry );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( *creature, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() );
        CRigMapping* mapping = GUCEF_NEW CRigMapping( proposal.mapping );
        const TRigMappingPtr mappingPtr( Share( mapping ) );
        ASSERT_TRUE( CReferencePoseSolver().Solve( *creature, registry, *mapping ) );

        // the humanoid clip moves the arms as on the source; the tail keeps its reference locals
        CAnimationBindingCache cache( registry );
        TClipBindingPtr humanoid;
        ASSERT_TRUE( cache.ObtainClipBinding( roleClipPtr, creaturePtr, mappingPtr, humanoid ) );
        CClipBinding source;
        ASSERT_TRUE( source.Bind( sourceClipPtr, sourcePtr ) );
        CClipBinding::SState sourceState;
        CClipBinding::SState humanoidState;
        source.PrepareState( sourceState );
        humanoid->PrepareState( humanoidState );
        const UInt32 boneCount = creature->GetBoneCount();
        CPose localA( sourceSkeleton->GetBoneCount() );
        CModelSpacePose modelA( sourceSkeleton->GetBoneCount() );
        CPose localB( boneCount );
        CModelSpacePose modelB( boneCount );
        CPose rest;
        humanoid->GetRetargetBinding()->GetRestPose( rest );
        Float32 worst = 0.0f;
        for ( UInt32 f=0; f<FrameCount; f += 5 )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( SampleModel( source, sourceState, t, localA, modelA ) );
            ASSERT_TRUE( SampleModel( *humanoid, humanoidState, t, localB, modelB ) );
            const Float32 error = LimbDirectionError( *sourceSkeleton, modelA, sourceBones, *creature, modelB, creatureBones );
            worst = error > worst ? error : worst;
            for ( size_t i=1; i<tail.size(); ++i )
            {
                const UInt32 bone = static_cast< UInt32 >( creature->FindBone( tail[ i ] ) );
                ASSERT_TRUE( RotationDegrees( localB.GetRotation( bone ), rest.GetRotation( bone ) ) < 1.0e-3f );
                ASSERT_TRUE( 0 == ( localB.GetFlags( bone ) & CPose::POSEFLAG_WRITTEN ) );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: humanoid clip on the composite rig: worst limb direction " << worst << " degrees" );
        ASSERT_TRUE( worst <= 0.5f );

        // a serpent clip made on the same rig plays its tail back through the serpent binding
        static const SMotion slither[] = {
            { "", TVector( 0.0f, 1.0f, 0.0f ), 0.0f, 25.0f, 0.0f }, { "", TVector( 0.0f, 1.0f, 0.0f ), 0.0f, 25.0f, 0.8f },
            { "", TVector( 0.0f, 1.0f, 0.0f ), 0.0f, 25.0f, 1.6f }, { "", TVector( 1.0f, 0.0f, 0.0f ), 10.0f, 10.0f, 2.4f } };
        SMotion motions[ 4 ];
        CORE::CString::StringVector names;
        for ( UInt32 m=0; m<4; ++m )
            names.push_back( tail[ 2 + 2 * m ] );
        for ( UInt32 m=0; m<4; ++m )
        {
            motions[ m ] = slither[ m ];
            motions[ m ].bone = names[ m ].C_String();
        }
        CAnimationClip clip;
        CAnimationClip serpent;
        ASSERT_TRUE( BuildSourceClip( *creature, creatureBones, motions, 4, false, false, clip ) );
        ASSERT_TRUE( retargeter.ToRoleSpace( clip, *creature, *mapping, "serpent", serpent ) );
        ASSERT_TRUE( serpent.GetInfo().profileId == "serpent" );
        ASSERT_TRUE( 1 == serpent.GetChainCount() );
        ASSERT_TRUE( serpent.GetChain( 0 ).arcFractions.size() == mapping->FindBinding( "serpent" )->chains.find( "Body" )->second.size() );
        ASSERT_TRUE( serpent.FindTrack( "Body", ANIMATIONTRACKCHANNEL_ROTATION, 3 ) >= 0 );
        const TAnimationClipPtr serpentPtr( Share( GUCEF_NEW CAnimationClip( serpent ) ) );
        TClipBindingPtr serpentBinding;
        ASSERT_TRUE( cache.ObtainClipBinding( serpentPtr, creaturePtr, mappingPtr, serpentBinding ) );
        ASSERT_TRUE( 2 == cache.GetRetargetBindingCount() );
        CClipBinding original;
        ASSERT_TRUE( original.Bind( TAnimationClipPtr( Share( GUCEF_NEW CAnimationClip( clip ) ) ), creaturePtr ) );
        CClipBinding::SState serpentState;
        CClipBinding::SState originalState;
        serpentBinding->PrepareState( serpentState );
        original.PrepareState( originalState );
        CPose localC( boneCount );
        Float32 worstJoint = 0.0f;
        for ( UInt32 f=0; f<FrameCount; f += 3 )
        {
            const Float32 t = static_cast< Float32 >( f ) / FrameRate;
            ASSERT_TRUE( SampleModel( original, originalState, t, localC, modelB ) );
            CModelSpacePose want( modelB );
            ASSERT_TRUE( SampleModel( *serpentBinding, serpentState, t, localB, modelB ) );
            for ( size_t i=0; i<tail.size(); ++i )
            {
                const Float32 d = ( Joint( *creature, modelB, tail[ i ] ) - Joint( *creature, want, tail[ i ] ) ).GetLength();
                worstJoint = d > worstJoint ? d : worstJoint;
            }
            // the humanoid bones are not driven by the serpent binding
            ASSERT_TRUE( 0 == ( localB.GetFlags( static_cast< UInt32 >( creature->FindBone( BoneOf( creatureBones, "LeftUpperArm" ) ) ) ) & CPose::POSEFLAG_WRITTEN ) );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: serpent clip on the composite rig: worst tail joint " << worstJoint << " m" );
        ASSERT_TRUE( worstJoint < 1.0e-4f );

        // a tail of another length plays the clip through the chain resampler: the tip turns as on the source
        const UInt32 lengths[] = { 12, 7 };
        for ( UInt32 l=0; l<2; ++l )
        {
            STestBodyOptions other = options;
            other.tail = lengths[ l ];
            CSkeletonDefinition* otherSkeleton = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr otherPtr( Share( otherSkeleton ) );
            TTestRoleMap otherBones;
            CORE::CString::StringVector otherTail;
            ASSERT_TRUE( MakeBody( other, *otherSkeleton, otherBones, &otherTail ) );
            CRigMappingProposal otherProposal;
            ASSERT_TRUE( mapper.Propose( *otherSkeleton, otherProposal ) );
            CRigMapping otherMapping = otherProposal.mapping;
            ASSERT_TRUE( CReferencePoseSolver().Solve( *otherSkeleton, registry, otherMapping ) );
            const TRetargetBindingPtr otherRetarget = retargeter.Bind( "serpent", *otherSkeleton, otherMapping );
            ASSERT_FALSE( otherRetarget.IsNULL() );
            const UInt32 chainBones = otherRetarget->GetSlotCountOfRole( "Body" );
            ASSERT_TRUE( chainBones > 0 && chainBones != serpent.GetChain( 0 ).arcFractions.size() );
            CClipBinding resampled;
            ASSERT_TRUE( resampled.Bind( serpentPtr, otherPtr, otherRetarget ) );
            ASSERT_TRUE( resampled.GetBoundTrackCount() == serpent.GetTrackCount() );
            ASSERT_TRUE( 1 == resampled.GetChainResamples().size() );
            ASSERT_TRUE( resampled.GetSampledSlotCount() == otherRetarget->GetSlotCount() + serpent.GetChain( 0 ).arcFractions.size() );

            // the model rotation of the last chain bone relative to its rest, source against target
            CClipBinding::SState otherState;
            resampled.PrepareState( otherState );
            const UInt32 otherCount = otherSkeleton->GetBoneCount();
            CPose otherLocal( otherCount );
            CModelSpacePose otherModel( otherCount );
            CPose otherRest;
            otherRetarget->GetRestPose( otherRest );
            CModelSpacePose otherRestModel( otherCount );
            ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( *otherSkeleton, otherRest, otherRestModel ) );
            CPose sourceRest;
            serpentBinding->GetRetargetBinding()->GetRestPose( sourceRest );
            CModelSpacePose sourceRestModel( boneCount );
            ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( *creature, sourceRest, sourceRestModel ) );
            const CRigMapping::TStringVector& sourceChain = mapping->FindBinding( "serpent" )->chains.find( "Body" )->second;
            const CRigMapping::TStringVector& targetChain = otherMapping.FindBinding( "serpent" )->chains.find( "Body" )->second;
            const UInt32 sourceTip = static_cast< UInt32 >( creature->FindBone( sourceChain.back() ) );
            const UInt32 targetTip = static_cast< UInt32 >( otherSkeleton->FindBone( targetChain.back() ) );
            Float32 worstTip = 0.0f;
            for ( UInt32 f=0; f<FrameCount; f += 3 )
            {
                const Float32 t = static_cast< Float32 >( f ) / FrameRate;
                ASSERT_TRUE( SampleModel( *serpentBinding, serpentState, t, localB, modelB ) );
                ASSERT_TRUE( SampleModel( resampled, otherState, t, otherLocal, otherModel ) );
                const TQuaternion a = ( modelB.GetRotation( sourceTip ) * sourceRestModel.GetRotation( sourceTip ).Conjugate() ).Normalized();
                const TQuaternion b = ( otherModel.GetRotation( targetTip ) * otherRestModel.GetRotation( targetTip ).Conjugate() ).Normalized();
                const Float32 error = RotationDegrees( a, b );
                worstTip = error > worstTip ? error : worstTip;
                ASSERT_TRUE( 0 != ( otherLocal.GetFlags( targetTip ) & CPose::POSEFLAG_WRITTEN ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: serpent clip of " << serpent.GetChain( 0 ).arcFractions.size() << " samples on a tail of " <<
                       chainBones << " bones: worst tip rotation difference " << worstTip << " degrees" );
            ASSERT_TRUE( worstTip < 3.0f );

            // a player of the resampled clip, with an event, allocates nothing once warm
            CAnimationClip* withEvent = GUCEF_NEW CAnimationClip( serpent );
            const TAnimationClipPtr withEventPtr( Share( withEvent ) );
            ASSERT_TRUE( withEvent->GetEvents().AddEvent( 0.5f, "tail-flick" ) );
            CClipBinding* playable = GUCEF_NEW CClipBinding();
            const TClipBindingPtr playablePtr( Share( playable ) );
            ASSERT_TRUE( playable->Bind( withEventPtr, otherPtr, otherRetarget ) );
            CAnimationPlayer player;
            ASSERT_TRUE( player.Bind( playablePtr ) );
            CAnimationEventBuffer events;
            CRootMotionAccumulator root;
            UInt32 fired = 0;
            UInt32 allocations = 0;
            bool played = true;
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                if ( 1 == pass )
                    StartCountingAllocations();
                for ( UInt32 i=0; i<500; ++i )
                {
                    events.Clear();
                    root.Begin();
                    player.Advance( 0.0217f, &events, &root );
                    root.End();
                    played = played && player.Evaluate( otherLocal ) && player.EvaluateAt( 0.013 * static_cast< Float64 >( i ), otherLocal );
                    fired += events.GetCount();
                }
                if ( 1 == pass )
                    allocations = StopCountingAllocations();
            }
            ASSERT_TRUE( played && fired > 0 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: player of the resampled serpent clip: allocations while playing warm: " << allocations );
            ASSERT_TRUE( 0 == allocations );

            // baking resamples the same way
            CAnimationClip baked;
            ASSERT_TRUE( retargeter.Bake( serpent, *otherSkeleton, otherMapping, baked ) );
            CClipBinding bakedBinding;
            ASSERT_TRUE( bakedBinding.Bind( TAnimationClipPtr( Share( GUCEF_NEW CAnimationClip( baked ) ) ), otherPtr ) );
            CClipBinding::SState bakedState;
            bakedBinding.PrepareState( bakedState );
            CPose bakedLocal( otherCount );
            for ( UInt32 f=0; f<FrameCount; f += 5 )
            {
                const Float32 t = static_cast< Float32 >( f ) / FrameRate;
                ASSERT_TRUE( resampled.Sample( t, otherState, otherLocal ) );
                ASSERT_TRUE( bakedBinding.Sample( t, bakedState, bakedLocal ) );
                for ( size_t i=0; i<targetChain.size(); ++i )
                {
                    const UInt32 bone = static_cast< UInt32 >( otherSkeleton->FindBone( targetChain[ i ] ) );
                    ASSERT_TRUE( RotationDegrees( otherLocal.GetRotation( bone ), bakedLocal.GetRotation( bone ) ) < 1.0e-2f );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Clip bindings refuse retarget bindings that do not fit; the cache shares bindings per clip, skeleton and mapping" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        const TRigMappingPtr targetMappingPtr( Share( GUCEF_NEW CRigMapping( targetMapping ) ) );
        const TRigMappingPtr otherMappingPtr( Share( GUCEF_NEW CRigMapping( targetMapping ) ) );
        const TRetargetBindingPtr onSource = retargeter.Bind( "humanoid", *sourceSkeleton, sourceMapping );
        CClipBinding binding;
        ASSERT_FALSE( binding.Bind( roleClipPtr, targetPtr, onSource ) );           // another skeleton
        ASSERT_FALSE( binding.Bind( roleClipPtr, targetPtr ) );                     // none
        ASSERT_FALSE( binding.IsBound() );
        ASSERT_TRUE( binding.Bind( sourceClipPtr, sourcePtr ) );
        ASSERT_TRUE( binding.GetBoundTrackCount() == sourceClip.GetTrackCount() );

        CAnimationBindingCache cache( registry );
        TClipBindingPtr first;
        TClipBindingPtr second;
        TClipBindingPtr third;
        TClipBindingPtr skeletal;
        ASSERT_TRUE( cache.ObtainClipBinding( roleClipPtr, targetPtr, targetMappingPtr, first ) );
        ASSERT_TRUE( cache.ObtainClipBinding( roleClipPtr, targetPtr, targetMappingPtr, second ) );
        ASSERT_TRUE( first.GetPointerAlways() == second.GetPointerAlways() );
        ASSERT_TRUE( cache.ObtainClipBinding( roleClipPtr, targetPtr, otherMappingPtr, third ) );
        ASSERT_TRUE( first.GetPointerAlways() != third.GetPointerAlways() );
        ASSERT_TRUE( cache.ObtainClipBinding( sourceClipPtr, sourcePtr, TRigMappingPtr(), skeletal ) );
        ASSERT_FALSE( skeletal->IsRetargeted() );
        ASSERT_FALSE( cache.ObtainClipBinding( roleClipPtr, targetPtr, TRigMappingPtr(), third ) );
        ASSERT_TRUE( 3 == cache.GetClipBindingCount() );
        ASSERT_TRUE( 2 == cache.GetRetargetBindingCount() );
        TRetargetBindingPtr shared;
        ASSERT_TRUE( cache.ObtainRetargetBinding( "humanoid", targetPtr, targetMappingPtr, shared ) );
        ASSERT_TRUE( shared.GetPointerAlways() == first->GetRetargetBinding().GetPointerAlways() );
        cache.RemoveClip( roleClipPtr );
        ASSERT_TRUE( 1 == cache.GetClipBindingCount() );
        cache.RemoveSkeleton( targetPtr );
        ASSERT_TRUE( 0 == cache.GetRetargetBindingCount() );
        // the instances keep what they hold
        ASSERT_TRUE( first->IsBound() );
        cache.Clear();
        ASSERT_TRUE( 0 == cache.GetClipBindingCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: The retarget options of a mapping survive a DataNode round trip" )
    try
    {
        CRigMapping mapping = targetMapping;
        mapping.rootScaleHorizontal = 1.5f;
        mapping.rootScaleVertical = 0.75f;
        mapping.limits = true;
        CORE::CDataNode tree;
        ASSERT_TRUE( mapping.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        CRigMapping read;
        ASSERT_TRUE( read.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( fabsf( read.rootScaleHorizontal - 1.5f ) < 1.0e-6f );
        ASSERT_TRUE( fabsf( read.rootScaleVertical - 0.75f ) < 1.0e-6f );
        ASSERT_TRUE( read.limits );
        mapping.rootScaleVertical = 0.0f;
        ASSERT_FALSE( mapping.Validate() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Retarget: Sampling with retargeting, limits and derived roles allocates nothing once warm" )
    try
    {
        ASSERT_TRUE( sourceReady && targetReady );
        CRigMapping mapping = targetMapping;
        mapping.limits = true;
        const TRetargetBindingPtr retarget = retargeter.Bind( "humanoid", *targetSkeleton, mapping );
        CClipBinding role;
        CClipBinding skeletal;
        ASSERT_TRUE( role.Bind( roleClipPtr, targetPtr, retarget ) );
        ASSERT_TRUE( skeletal.Bind( sourceClipPtr, sourcePtr ) );
        CClipBinding::SState roleState;
        CClipBinding::SState skeletalState;
        role.PrepareState( roleState );
        skeletal.PrepareState( skeletalState );
        CPose a( targetSkeleton->GetBoneCount() );
        CPose b( sourceSkeleton->GetBoneCount() );
        CModelSpacePose model( targetSkeleton->GetBoneCount() );
        bool ok = true;
        UInt32 allocations = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<200; ++i )
            {
                const Float32 t = 0.0137f * static_cast< Float32 >( i );
                ok = ok && role.Sample( t, roleState, a );
                ok = ok && skeletal.Sample( t, skeletalState, b );
                ok = ok && CTransformHierarchySolver::LocalToModel( *targetSkeleton, a, model );
            }
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        ASSERT_TRUE( ok );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRetarget: allocations while sampling warm: " << allocations );
        ASSERT_TRUE( 0 == allocations );

        // timings, reported, not asserted
        const UInt32 iterations = 2000;
        UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            role.Sample( 0.0005f * static_cast< Float32 >( i ), roleState, a );
        const Float64 sampleMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            retarget->Apply( roleState.roleLocals, roleState.roleModel, roleState.boneModel, a );
        const Float64 applyMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        // the same without joint limits, the default of a mapping
        CRigMapping unlimitedMapping = targetMapping;
        unlimitedMapping.limits = false;
        const TRetargetBindingPtr unlimited = retargeter.Bind( "humanoid", *targetSkeleton, unlimitedMapping );
        ASSERT_TRUE( !unlimited.IsNULL() && unlimited->IsValid() );
        CPose unlimitedRoleModel;
        CPose unlimitedBoneModel;
        unlimited->PrepareWorkPoses( unlimitedRoleModel, unlimitedBoneModel );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            unlimited->Apply( roleState.roleLocals, unlimitedRoleModel, unlimitedBoneModel, a );
        const Float64 unlimitedMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "TestRetarget: " << targetSkeleton->GetBoneCount() << " bones, " << retarget->GetSlotCount() << " role slots: sample and retarget " <<
                   sampleMicroseconds << " us, retarget alone " << applyMicroseconds << " us, retarget without limits " << unlimitedMicroseconds << " us per call" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
