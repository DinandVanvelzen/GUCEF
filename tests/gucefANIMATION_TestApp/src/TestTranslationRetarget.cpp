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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestTranslationRetarget.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 kPi = 3.14159265358979f;

// bone indices of the test skeletons
enum
{
    ROOT = 0, KEEP, SKEL, SCALED, REL, ORIENT, UNTRACKED, BONE_COUNT
};

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{
    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuaternion& a, const TQuaternion& b )
{
    return fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) >= 1.0f - 1.0e-6f;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
RotX( Float32 degrees )
{
    return CProceduralSetup::AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), degrees * kPi / 180.0f );
}

/*-------------------------------------------------------------------------*/

static void
AddBone( CSkeletonDefinitionBuilder& builder, const char* name, Int32 parent, const TVector& position, const TQuaternion& rotation = TQuaternion() )
{
    MATH::TFloat32Transform3D transform;
    transform.position = position;
    transform.rotation = rotation;
    builder.AddBone( name, parent, transform );
}

/*-------------------------------------------------------------------------*/

/**
 *  The skeleton of a figure: a root and six bones below it, in a fixed order. The bones differ per skeleton in
 *  translation; 'target' selects the second skeleton (the one a clip is played on).
 */
static TSkeletonDefinitionPtr
MakeSkeleton( bool target, const char* id )
{
    CSkeletonDefinitionBuilder builder;
    AddBone( builder, "root", -1, TVector( 0.0f, 1.0f, 0.0f ) );
    AddBone( builder, "keep", ROOT, target ? TVector( 0.1f, 0.6f, 0.0f ) : TVector( 0.1f, 0.5f, 0.0f ) );
    AddBone( builder, "skel", ROOT, target ? TVector( 0.25f, 0.55f, 0.0f ) : TVector( 0.2f, 0.5f, 0.0f ) );
    AddBone( builder, "scaled", ROOT, target ? TVector( 0.6f, 0.8f, 0.0f ) : TVector( 0.3f, 0.4f, 0.0f ) );
    AddBone( builder, "rel", ROOT, target ? TVector( 0.15f, 0.5f, 0.0f ) : TVector( 0.1f, 0.2f, 0.0f ), target ? RotX( 30.0f ) : TQuaternion() );
    AddBone( builder, "orient", ROOT, target ? TVector( 0.4f, 0.0f, 0.0f ) : TVector( 0.0f, 0.2f, 0.0f ) );
    AddBone( builder, "untracked", ROOT, target ? TVector( 1.0f, 0.0f, 0.0f ) : TVector( 0.5f, 0.0f, 0.0f ) );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    builder.SetId( id );
    if ( !builder.Build( *skeleton ) )
    {
        GUCEF_DELETE skeleton;
        return TSkeletonDefinitionPtr();
    }
    return Share( skeleton );
}

/*-------------------------------------------------------------------------*/

/** The skeleton the clip was made for, with one mode per bone */
static TSkeletonDefinitionPtr
MakeSource( void )
{
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition( *MakeSkeleton( false, "test/source" ).GetPointerAlways() );
    skeleton->SetTranslationRetargetMode( KEEP, TRANSLATIONRETARGET_ANIMATION );
    skeleton->SetTranslationRetargetMode( SKEL, TRANSLATIONRETARGET_SKELETON );
    skeleton->SetTranslationRetargetMode( SCALED, TRANSLATIONRETARGET_ANIMATIONSCALED );
    skeleton->SetTranslationRetargetMode( REL, TRANSLATIONRETARGET_ANIMATIONRELATIVE );
    skeleton->SetTranslationRetargetMode( ORIENT, TRANSLATIONRETARGET_ORIENTANDSCALE );
    skeleton->SetTranslationRetargetMode( UNTRACKED, TRANSLATIONRETARGET_SKELETON );
    return Share( skeleton );
}

/*-------------------------------------------------------------------------*/

/** A skeleton space clip with a constant translation track per bone but the root, a rotation track on 'rel' */
static TAnimationClipPtr
MakeClip( void )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    TAnimationClipPtr clipPtr = Share( clip );
    clip->GetInfo().name = "pose";
    clip->GetInfo().duration = 1.0f;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    const char* const names[] = { "keep", "skel", "scaled", "rel", "orient" };
    const TVector values[] = { TVector( 0.7f, 0.7f, 0.7f ), TVector( 9.0f, 9.0f, 9.0f ), TVector( 0.1f, 0.2f, 0.3f ),
                               TVector( 0.5f, 0.5f, 0.5f ), TVector( 0.0f, 0.1f, 0.0f ) };
    for ( int b=0; b<5; ++b )
    {
        CVectorTrack track;
        if ( !track.SetConstant( values[ b ] ) || !clip->AddTranslationTrack( names[ b ], track ) )
            return TAnimationClipPtr();
    }
    CRotationTrack rotation;
    if ( !rotation.SetConstant( RotX( 10.0f ) ) || !clip->AddRotationTrack( "rel", rotation ) )
        return TAnimationClipPtr();
    return clipPtr;
}

/*-------------------------------------------------------------------------*/

static bool
SampleBound( const CClipBinding& binding, const CSkeletonDefinition& skeleton, CPose& pose )
{
    CClipBinding::SState state;
    binding.PrepareState( state );
    skeleton.GetBindPose( pose );
    return binding.Sample( 0.0f, state, pose );
}

/*-------------------------------------------------------------------------*/

static bool
StoreText( const CORE::CString& path, const char* text )
{
    CORE::CString content( text );
    CORE::CDynamicBuffer data;
    data.CopyFrom( content.ByteSize() - 1, content.C_String() );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, data, 0, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTranslationRetargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TranslationRetarget: Each mode of the source skeleton gives the translation it defines" )
    try
    {
        TSkeletonDefinitionPtr source = MakeSource();
        TSkeletonDefinitionPtr target = MakeSkeleton( true, "test/target" );
        TAnimationClipPtr clip = MakeClip();
        ASSERT_TRUE( !source.IsNULL() && !target.IsNULL() && !clip.IsNULL() );
        ASSERT_TRUE( source->GetContentHash() != target->GetContentHash() );

        CClipBinding binding;
        ASSERT_TRUE( binding.Bind( clip, target, TRetargetBindingPtr(), source ) );
        ASSERT_TRUE( binding.GetSourceSkeleton().GetPointerAlways() == source.GetPointerAlways() );
        ASSERT_TRUE( !binding.GetTranslationRetarget().IsEmpty() );
        CPose pose;
        ASSERT_TRUE( SampleBound( binding, *target, pose ) );

        // animation: as it is
        ASSERT_TRUE( Distance( pose.GetTranslation( KEEP ), TVector( 0.7f, 0.7f, 0.7f ) ) < 1.0e-6f );
        // skeleton: the translation of the target reference pose
        ASSERT_TRUE( Distance( pose.GetTranslation( SKEL ), TVector( 0.25f, 0.55f, 0.0f ) ) < 1.0e-6f );
        // animationScaled: times the ratio of the lengths, 1.0 / 0.5
        ASSERT_TRUE( Distance( pose.GetTranslation( SCALED ), TVector( 0.2f, 0.4f, 0.6f ) ) < 1.0e-5f );
        // animationRelative: plus the difference of the reference translations, and the rotation r * inverse( s ) * t
        ASSERT_TRUE( Distance( pose.GetTranslation( REL ), TVector( 0.55f, 0.8f, 0.5f ) ) < 1.0e-5f );
        ASSERT_TRUE( SameRotation( pose.GetRotation( REL ), RotX( 40.0f ) ) );
        // orientAndScale: turned from +y onto +x and scaled by 0.4 / 0.2
        ASSERT_TRUE( Distance( pose.GetTranslation( ORIENT ), TVector( 0.2f, 0.0f, 0.0f ) ) < 1.0e-5f );
        // no track in the clip: the bone keeps what the pose had; the root is not touched either
        ASSERT_TRUE( Distance( pose.GetTranslation( UNTRACKED ), TVector( 1.0f, 0.0f, 0.0f ) ) < 1.0e-6f );
        ASSERT_TRUE( Distance( pose.GetTranslation( ROOT ), TVector( 0.0f, 1.0f, 0.0f ) ) < 1.0e-6f );

        const CTranslationRetarget::TBoneFixVector& fixes = binding.GetTranslationRetarget().GetBoneFixes();
        ASSERT_TRUE( 4 == fixes.size() );     // the animation mode and the bone without tracks need no fix
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TranslationRetarget: Nothing is applied for the same skeleton, for equal reference poses or without a source skeleton" )
    try
    {
        TSkeletonDefinitionPtr source = MakeSource();
        TAnimationClipPtr clip = MakeClip();
        ASSERT_TRUE( !source.IsNULL() && !clip.IsNULL() );

        // the same skeleton, and a copy of it
        CClipBinding same;
        ASSERT_TRUE( same.Bind( clip, source, TRetargetBindingPtr(), source ) );
        ASSERT_TRUE( same.GetTranslationRetarget().IsEmpty() );
        TSkeletonDefinitionPtr copy = Share( GUCEF_NEW CSkeletonDefinition( *source.GetPointerAlways() ) );
        CClipBinding copied;
        ASSERT_TRUE( copied.Bind( clip, copy, TRetargetBindingPtr(), source ) );
        ASSERT_TRUE( copied.GetTranslationRetarget().IsEmpty() );
        CPose pose;
        ASSERT_TRUE( SampleBound( copied, *copy, pose ) );
        ASSERT_TRUE( Distance( pose.GetTranslation( SKEL ), TVector( 9.0f, 9.0f, 9.0f ) ) < 1.0e-6f );

        // no source skeleton: the plain binding
        TSkeletonDefinitionPtr target = MakeSkeleton( true, "test/target" );
        CClipBinding plain;
        ASSERT_TRUE( plain.Bind( clip, target ) );
        ASSERT_TRUE( plain.GetSourceSkeleton().IsNULL() && plain.GetTranslationRetarget().IsEmpty() );
        ASSERT_TRUE( SampleBound( plain, *target, pose ) );
        ASSERT_TRUE( Distance( pose.GetTranslation( SCALED ), TVector( 0.1f, 0.2f, 0.3f ) ) < 1.0e-6f );
        CClipBinding withNull;
        ASSERT_TRUE( withNull.Bind( clip, target, TRetargetBindingPtr(), TSkeletonDefinitionPtr() ) );
        ASSERT_TRUE( withNull.GetTranslationRetarget().IsEmpty() );

        // Clear() forgets the retarget
        CClipBinding binding;
        ASSERT_TRUE( binding.Bind( clip, target, TRetargetBindingPtr(), source ) && !binding.GetTranslationRetarget().IsEmpty() );
        binding.Clear();
        ASSERT_TRUE( binding.GetTranslationRetarget().IsEmpty() && binding.GetSourceSkeleton().IsNULL() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TranslationRetarget: The retarget source named by the clip replaces the bind pose as the source reference pose" )
    try
    {
        // a retarget source of the source skeleton in which the scaled bone has the translation of the target: ratio 1
        CSkeletonDefinition* made = GUCEF_NEW CSkeletonDefinition( *MakeSource().GetPointerAlways() );
        TSkeletonDefinitionPtr source = Share( made );
        CPose named;
        made->GetBindPose( named );
        named.SetTranslation( SCALED, TVector( 0.6f, 0.8f, 0.0f ) );
        ASSERT_TRUE( made->SetRetargetSource( "tpose", named ) );
        TSkeletonDefinitionPtr target = MakeSkeleton( true, "test/target" );

        CAnimationClip* clipMade = GUCEF_NEW CAnimationClip( *MakeClip().GetPointerAlways() );
        TAnimationClipPtr clip = Share( clipMade );
        clipMade->GetExtras().SetAttribute( CTranslationRetarget::RetargetSourceMember, "tpose" );

        CClipBinding binding;
        ASSERT_TRUE( binding.Bind( clip, target, TRetargetBindingPtr(), source ) );
        CPose pose;
        ASSERT_TRUE( SampleBound( binding, *target, pose ) );
        ASSERT_TRUE( Distance( pose.GetTranslation( SCALED ), TVector( 0.1f, 0.2f, 0.3f ) ) < 1.0e-5f );

        // a name the skeleton does not have: the bind pose is used
        CAnimationClip* otherMade = GUCEF_NEW CAnimationClip( *clip.GetPointerAlways() );
        TAnimationClipPtr other = Share( otherMade );
        otherMade->GetExtras().SetAttribute( CTranslationRetarget::RetargetSourceMember, "nowhere" );
        CClipBinding fallback;
        ASSERT_TRUE( fallback.Bind( other, target, TRetargetBindingPtr(), source ) );
        ASSERT_TRUE( SampleBound( fallback, *target, pose ) );
        ASSERT_TRUE( Distance( pose.GetTranslation( SCALED ), TVector( 0.2f, 0.4f, 0.6f ) ) < 1.0e-5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TranslationRetarget: Role space clips are bound without translation retargeting" )
    try
    {
        TSkeletonDefinitionPtr source = MakeSource();
        TSkeletonDefinitionPtr target = MakeSkeleton( true, "test/target" );
        CTranslationRetarget retarget;
        CAnimationClip role;
        role.GetInfo().space = ANIMATIONCLIPSPACE_ROLE;
        role.GetInfo().duration = 1.0f;
        ASSERT_FALSE( retarget.Build( role, *source, *target ) );
        ASSERT_TRUE( retarget.IsEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TranslationRetarget: The binding cache reads the source skeleton of a clip from its extras" )
    try
    {
        static const char* const Mount = "translationretargettest";
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_TranslationRetarget" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, Mount, true, false, Mount ) );

        TSkeletonDefinitionPtr source = MakeSource();
        TSkeletonDefinitionPtr target = MakeSkeleton( true, "test/target" );
        CAnimationCodecRegistry::TCodecPtr codec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( "gucskel-json" );
        ASSERT_TRUE( !codec.IsNULL() );
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( codec->WriteSkeleton( *source, access ) );
        }
        const CORE::CString path = CORE::CString( Mount ) + "/source.gucskel.json";
        ASSERT_TRUE( vfs.StoreAsFile( path, data, 0, true ) );

        CAnimationClip* made = GUCEF_NEW CAnimationClip( *MakeClip().GetPointerAlways() );
        TAnimationClipPtr clip = Share( made );
        made->GetExtras().SetAttribute( CTranslationRetarget::SourceSkeletonMember, path );

        CAnimationBindingCache cache( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        TClipBindingPtr binding;
        ASSERT_TRUE( cache.ObtainClipBinding( clip, target, TRigMappingPtr(), binding ) );
        ASSERT_TRUE( !binding.IsNULL() && !binding->GetSourceSkeleton().IsNULL() && !binding->GetTranslationRetarget().IsEmpty() );
        CPose pose;
        ASSERT_TRUE( SampleBound( *binding, *target, pose ) );
        ASSERT_TRUE( Distance( pose.GetTranslation( SCALED ), TVector( 0.2f, 0.4f, 0.6f ) ) < 1.0e-5f );
        // the same clip again is the same binding
        TClipBindingPtr again;
        ASSERT_TRUE( cache.ObtainClipBinding( clip, target, TRigMappingPtr(), again ) );
        ASSERT_TRUE( again.GetPointerAlways() == binding.GetPointerAlways() );

        // a source skeleton that cannot be loaded leaves the clip as it is
        CAnimationClip* brokenMade = GUCEF_NEW CAnimationClip( *clip.GetPointerAlways() );
        TAnimationClipPtr broken = Share( brokenMade );
        brokenMade->GetExtras().SetAttribute( CTranslationRetarget::SourceSkeletonMember, CORE::CString( Mount ) + "/missing.gucskel" );
        TClipBindingPtr plain;
        ASSERT_TRUE( cache.ObtainClipBinding( broken, target, TRigMappingPtr(), plain ) );
        ASSERT_TRUE( plain->GetSourceSkeleton().IsNULL() && plain->GetTranslationRetarget().IsEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( Mount ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
