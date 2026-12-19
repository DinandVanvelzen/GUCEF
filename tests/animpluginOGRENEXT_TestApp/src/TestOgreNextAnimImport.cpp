/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#include "animpluginOGRE_COgreSkeletonCodec.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "TestOgreNextAnimSupport.h"
#include "TestOgreNextAnimImport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef OgreV1Names::TOgreV1SkeletonPtr             TSkeletonPtr;
typedef OgreV1Names::TOgreV1Skeleton                TSkeleton;
typedef OgreV1Names::TOgreV1Animation               TAnimation;
typedef OgreV1Names::TOgreV1Bone                    TBone;
typedef OgreV1Names::TOgreV1SkeletonManager         TSkeletonManager;
typedef PLUGINGLUE::OGRENEXT::COgreNextRootSetup    TRootSetup;

/** Skeleton resources made by the tests have this prefix in their names */
const char* const SkeletonNamePrefix = "animpluginOGRENEXT_TestApp/";

/*-------------------------------------------------------------------------*/

/** The test rig as an Ogre 1.x skeleton of Ogre-Next, with its binding pose set; a rotation and a scale can be added to a bone */
TSkeletonPtr
MakeRigSkeleton( const Ogre::String& name, bool withRotationAndScale )
{GUCEF_TRACE;

    TSkeletonManager* manager = TSkeletonManager::getSingletonPtr();
    TSkeletonPtr skeleton = manager->create( SkeletonNamePrefix + name, PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName(), true );
    TBone* bones[ TestBoneCount ];
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        bones[ b ] = skeleton->createBone( TestBoneNames[ b ], (unsigned short) b );
        bones[ b ]->setPosition( Ogre::Vector3( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] ) );
    }
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        if ( TestBoneParents[ b ] >= 0 )
            bones[ TestBoneParents[ b ] ]->addChild( bones[ b ] );
    }
    if ( withRotationAndScale )
    {
        bones[ 1 ]->setOrientation( Ogre::Quaternion( Ogre::Degree( 30.0f ), Ogre::Vector3::UNIT_Z ) );
        bones[ 2 ]->setScale( Ogre::Vector3( 2.0f, 1.0f, 0.5f ) );
    }
    skeleton->setBindingPose();
    return skeleton;
}

/*-------------------------------------------------------------------------*/

void
DropSkeleton( TSkeletonPtr& skeleton )
{GUCEF_TRACE;

    if ( skeleton )
    {
        TSkeletonManager::getSingletonPtr()->remove( skeleton );
        skeleton.reset();
    }
}

/*-------------------------------------------------------------------------*/

/** Keys of the animation "name" of the skeleton: Hip moves, Spine turns about X, Head scales; the rotation mode and the interpolation are the arguments */
TAnimation*
MakeSwayAnimation( TSkeleton& skeleton, const Ogre::String& name, TAnimation::InterpolationMode mode, TAnimation::RotationInterpolationMode rotationMode )
{GUCEF_TRACE;

    TAnimation* animation = skeleton.createAnimation( name, 2.0f );
    animation->setInterpolationMode( mode );
    animation->setRotationInterpolationMode( rotationMode );

    OgreV1Names::TOgreV1NodeAnimationTrack* hip = animation->createOldNodeTrack( 0 );
    const Ogre::Real hipTimes[ 3 ] = { 0.0f, 1.0f, 2.0f };
    const Ogre::Vector3 hipMoves[ 3 ] = { Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, 0.2f, 0.3f ), Ogre::Vector3( 0.0f, 0.0f, 0.6f ) };
    for ( UInt32 k=0; k<3; ++k )
        hip->createNodeKeyFrame( hipTimes[ k ] )->setTranslate( hipMoves[ k ] );

    OgreV1Names::TOgreV1NodeAnimationTrack* spine = animation->createOldNodeTrack( 1 );
    const Ogre::Real spineAngles[ 3 ] = { 0.0f, 40.0f, 0.0f };
    for ( UInt32 k=0; k<3; ++k )
        spine->createNodeKeyFrame( hipTimes[ k ] )->setRotation( Ogre::Quaternion( Ogre::Degree( spineAngles[ k ] ), Ogre::Vector3::UNIT_X ) );

    OgreV1Names::TOgreV1NodeAnimationTrack* head = animation->createOldNodeTrack( 2 );
    head->createNodeKeyFrame( 0.0f )->setScale( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
    head->createNodeKeyFrame( 2.0f )->setScale( Ogre::Vector3( 2.0f, 2.0f, 2.0f ) );
    return animation;
}

/*-------------------------------------------------------------------------*/

/** The local of a bone as Ogre-Next animates the skeleton at a time with the animation */
MATH::TFloat32Transform3D
OgreLocalAt( TSkeleton& skeleton, TAnimation& animation, const Ogre::String& boneName, Float32 time )
{GUCEF_TRACE;

    skeleton.reset( true );
    animation.apply( &skeleton, time );
    const TBone* bone = skeleton.getBone( boneName );
    return ToMathTransform( bone->getPosition(), bone->getOrientation(), bone->getScale() );
}

/*-------------------------------------------------------------------------*/

/** Shares an object made here as immutable */
template < typename T >
CORE::CTSharedPtr< const T, MT::CMutex >
ShareConst( T* object )
{GUCEF_TRACE;

    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

TClipBindingPtr
BindClip( const CAnimationClip& clip, const TSkeletonDefinitionPtr& skeleton )
{GUCEF_TRACE;

    CClipBinding* binding = GUCEF_NEW CClipBinding();
    const TClipBindingPtr bindingPtr( ShareConst( binding ) );
    if ( !binding->Bind( ShareConst( GUCEF_NEW CAnimationClip( clip ) ), skeleton ) )
        return TClipBindingPtr();
    return bindingPtr;
}

/*-------------------------------------------------------------------------*/

/** Whether the clip, bound to the definition, samples as Ogre-Next does for the bones and the times */
bool
SamplesAsOgre( TSkeleton& skeleton, TAnimation& animation, const CAnimationClip& clip, const CSkeletonDefinition& definition,
               TRotationBlendMode mode, const Float32* times, UInt32 timeCount, Float32 tolerance )
{GUCEF_TRACE;

    const TClipBindingPtr binding = BindClip( clip, ShareConst( GUCEF_NEW CSkeletonDefinition( definition ) ) );
    if ( !binding )
        return false;
    bool same = true;
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        const Int32 bone = definition.FindBone( TestBoneNames[ b ] );
        if ( bone < 0 )
            return false;
        for ( UInt32 i=0; i<timeCount; ++i )
        {
            CClipBinding::SState state;
            binding->PrepareState( state );
            CPose pose;
            pose.Reserve( definition.GetBoneCount() );
            if ( !binding->Sample( times[ i ], state, pose, GUCEF_NULL, mode ) )
                return false;
            const MATH::TFloat32Transform3D expected = OgreLocalAt( skeleton, animation, TestBoneNames[ b ], times[ i ] );
            if ( !NearTransform( pose.GetTransform( (UInt32) bone ), expected, tolerance ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextAnimImport test: bone " << TestBoneNames[ b ] << " at " << times[ i ]
                    << " is " << pose.GetTransform( (UInt32) bone ).ToString() << ", Ogre-Next has " << expected.ToString() );
                same = false;
            }
        }
    }
    skeleton.reset( true );
    return same;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestSkeletonImporter( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonImporter: the bones, parents, bind locals and inverse binds of an Ogre 1.x skeleton of Ogre-Next become a skeleton definition" )
        try
        {
            TSkeletonPtr skeleton = MakeRigSkeleton( "Importer", false );
            ASSERT_TRUE( (bool) skeleton );
            CSkeletonDefinition definition;
            COgreSkeletonImporter::TUInt32Vector handleToBone;
            CORE::CString error;
            ASSERT_TRUE( COgreSkeletonImporter::Import( *skeleton, definition, &handleToBone, &error ) );
            ASSERT_TRUE( MatchesTestRig( definition ) );
            ASSERT_TRUE( CORE::CString( SkeletonNamePrefix ) + "Importer" == definition.GetId() );
            ASSERT_TRUE( TestBoneCount == handleToBone.size() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
                ASSERT_TRUE( (Int32) handleToBone[ b ] == definition.FindBone( TestBoneNames[ b ] ) );
            DropSkeleton( skeleton );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonImporter: rotations and scales of the bind pose are kept, and the inverse bind undoes the model space bind of every bone" )
        try
        {
            TSkeletonPtr skeleton = MakeRigSkeleton( "ImporterRotated", true );
            ASSERT_TRUE( (bool) skeleton );
            CSkeletonDefinition definition;
            ASSERT_TRUE( COgreSkeletonImporter::Import( *skeleton, definition ) );
            ASSERT_TRUE( TestBoneCount == definition.GetBoneCount() );

            const Int32 spine = definition.FindBone( "Spine" );
            const Int32 head = definition.FindBone( "Head" );
            ASSERT_TRUE( spine >= 0 && head >= 0 );
            const MATH::TFloat32Quaternion expectedRotation = ToMathQuaternion( Ogre::Quaternion( Ogre::Degree( 30.0f ), Ogre::Vector3::UNIT_Z ) );
            ASSERT_TRUE( NearRotation( definition.GetBone( (UInt32) spine ).bindLocal.rotation, expectedRotation, 1.0e-4f ) );
            ASSERT_TRUE( NearVector( definition.GetBone( (UInt32) head ).bindLocal.scale, MATH::TFloat32Vector3D( 2.0f, 1.0f, 0.5f ), 1.0e-4f ) );

            // the inverse bind of every bone moves the point where Ogre-Next puts the bone in model space to the origin
            for ( UInt32 b=0; b<TestBoneCount; ++b )
            {
                const Int32 bone = definition.FindBone( TestBoneNames[ b ] );
                ASSERT_TRUE( bone >= 0 );
                const TBone* ogreBone = skeleton->getBone( TestBoneNames[ b ] );
                const Ogre::Vector3 position = ogreBone->_getDerivedPosition();
                MATH::TFloat32Matrix4D inverseBind = definition.GetBone( (UInt32) bone ).inverseBind;
                MATH::TFloat32Vector4D moved = inverseBind * MATH::TFloat32Vector4D( (Float32) position.x, (Float32) position.y, (Float32) position.z, 1.0f );
                ASSERT_TRUE( fabsf( moved.x ) < 1.0e-3f && fabsf( moved.y ) < 1.0e-3f && fabsf( moved.z ) < 1.0e-3f );
            }
            DropSkeleton( skeleton );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonImporter: a skeleton without bones is refused with a reason" )
        try
        {
            TSkeletonManager* manager = TSkeletonManager::getSingletonPtr();
            TSkeletonPtr empty = manager->create( CORE::CString( SkeletonNamePrefix ) + "Empty", PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName(), true );
            CSkeletonDefinition definition;
            CORE::CString error;
            ASSERT_FALSE( COgreSkeletonImporter::Import( *empty, definition, GUCEF_NULL, &error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );
            DropSkeleton( empty );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestClipImporter( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClipImporter: linear animations convert key for key and sample as Ogre-Next does" )
        try
        {
            TSkeletonPtr skeleton = MakeRigSkeleton( "ClipLinear", false );
            ASSERT_TRUE( (bool) skeleton );
            TAnimation* animation = MakeSwayAnimation( *skeleton, "Sway", TAnimation::IM_LINEAR, TAnimation::RIM_LINEAR );
            CSkeletonDefinition definition;
            ASSERT_TRUE( COgreSkeletonImporter::Import( *skeleton, definition ) );

            CAnimationClip clip;
            COgreClipImporter::SImportInfo info;
            CORE::CString error;
            ASSERT_TRUE( COgreClipImporter::Import( *animation, *skeleton, clip, &definition, &info, 0.0f, &error ) );
            ASSERT_TRUE( 3 == info.convertedTracks );
            ASSERT_TRUE( 0 == info.bakedTracks );
            ASSERT_TRUE( 0 == info.skippedTracks );
            ASSERT_TRUE( ROTATIONBLENDMODE_NLERP == info.rotationBlendMode );
            ASSERT_TRUE( CORE::CString( "Sway" ) == clip.GetInfo().name );
            ASSERT_TRUE( fabsf( clip.GetInfo().duration - 2.0f ) < 1.0e-5f );
            ASSERT_TRUE( definition.GetId() == clip.GetInfo().skeletonId );

            const Float32 times[ 7 ] = { 0.0f, 0.25f, 0.5f, 1.0f, 1.4f, 1.75f, 2.0f };
            ASSERT_TRUE( SamplesAsOgre( *skeleton, *animation, clip, definition, info.rotationBlendMode, times, 7, 1.0e-4f ) );
            skeleton->removeAnimation( "Sway" );
            DropSkeleton( skeleton );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipImporter: spline animations are baked, the rotation mode is spherical, and the clip samples as Ogre-Next does at the baked times" )
        try
        {
            TSkeletonPtr skeleton = MakeRigSkeleton( "ClipSpline", false );
            ASSERT_TRUE( (bool) skeleton );
            TAnimation* animation = MakeSwayAnimation( *skeleton, "SplineSway", TAnimation::IM_SPLINE, TAnimation::RIM_SPHERICAL );
            CSkeletonDefinition definition;
            ASSERT_TRUE( COgreSkeletonImporter::Import( *skeleton, definition ) );

            CAnimationClip clip;
            COgreClipImporter::SImportInfo info;
            ASSERT_TRUE( COgreClipImporter::Import( *animation, *skeleton, clip, &definition, &info ) );
            ASSERT_TRUE( 0 == info.convertedTracks );
            ASSERT_TRUE( 3 == info.bakedTracks );
            ASSERT_TRUE( ROTATIONBLENDMODE_SLERP == info.rotationBlendMode );
            ASSERT_TRUE( clip.GetInfo().frameRate > 0.0f );

            // 60 frames per second over 2 seconds: these times are frames
            const Float32 times[ 5 ] = { 0.0f, 0.5f, 1.0f, 1.5f, 2.0f };
            ASSERT_TRUE( SamplesAsOgre( *skeleton, *animation, clip, definition, info.rotationBlendMode, times, 5, 1.0e-3f ) );
            skeleton->removeAnimation( "SplineSway" );
            DropSkeleton( skeleton );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipImporter: an animation without a track of a bone is refused with a reason" )
        try
        {
            TSkeletonPtr skeleton = MakeRigSkeleton( "ClipEmpty", false );
            ASSERT_TRUE( (bool) skeleton );
            TAnimation* empty = skeleton->createAnimation( "EmptyProbe", 1.0f );
            CAnimationClip clip;
            CORE::CString error;
            ASSERT_FALSE( COgreClipImporter::Import( *empty, *skeleton, clip, GUCEF_NULL, GUCEF_NULL, 0.0f, &error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == clip.GetTrackCount() );
            skeleton->removeAnimation( "EmptyProbe" );
            DropSkeleton( skeleton );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkeletonCodec( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonCodec: a skeleton file written by the serializer of Ogre-Next is recognised by its header and read into the same definition" )
        try
        {
            const CORE::CString workDir = GetTestWorkDir();
            CORE::CreatePathDirectories( workDir + "/" );
            const CORE::CString filePath = CORE::CombinePath( workDir, "Rig.skeleton" );

            TSkeletonPtr skeleton = MakeRigSkeleton( "Codec", false );
            ASSERT_TRUE( (bool) skeleton );
            {
                OgreV1Names::TOgreV1SkeletonSerializer serializer;
                serializer.exportSkeleton( skeleton.get(), filePath.STL_String() );
            }
            DropSkeleton( skeleton );
            ASSERT_TRUE( CORE::FileExists( filePath ) );

            COgreSkeletonCodec codec;
            ASSERT_TRUE( CORE::CString( "ogrenext-skeleton" ) == codec.GetType() );
            ASSERT_TRUE( codec.CanHandle( ANIMATIONDEFINITIONKIND_SKELETON ) );
            ASSERT_FALSE( codec.CanHandle( ANIMATIONDEFINITIONKIND_CLIP ) );

            {
                CORE::CFileAccess file( filePath, "rb" );
                ASSERT_TRUE( file.IsValid() );
                UInt8 header[ 32 ];
                const UInt32 got = file.Read( header, 1, sizeof( header ) );
                ASSERT_TRUE( got == sizeof( header ) );
                ASSERT_TRUE( codec.CanRead( header, got ) );
                ASSERT_FALSE( codec.CanRead( header + 1, got - 1 ) );
                ASSERT_FALSE( codec.CanRead( header, 4 ) );
            }

            CORE::CFileAccess file( filePath, "rb" );
            ASSERT_TRUE( file.IsValid() );
            CSkeletonDefinition definition;
            ASSERT_TRUE( codec.ReadSkeleton( file, definition ) );
            ASSERT_TRUE( MatchesTestRig( definition ) );

            // the skeleton that the codec made for the read is gone again
            TSkeletonManager* manager = TSkeletonManager::getSingletonPtr();
            ASSERT_FALSE( manager->resourceExists( definition.GetId() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonCodec: data that is no skeleton is refused and leaves the definition as it was" )
        try
        {
            const CORE::CString workDir = GetTestWorkDir();
            CORE::CreatePathDirectories( workDir + "/" );
            const CORE::CString filePath = CORE::CombinePath( workDir, "NoSkeleton.skeleton" );
            {
                CORE::CFileAccess out( filePath, "wb" );
                ASSERT_TRUE( out.IsValid() );
                const char text[] = "this is not an Ogre skeleton file, it is some text";
                ASSERT_TRUE( 1 == out.Write( text, sizeof( text ), 1 ) );
            }
            COgreSkeletonCodec codec;
            CORE::CFileAccess in( filePath, "rb" );
            CSkeletonDefinition definition;
            ASSERT_FALSE( codec.ReadSkeleton( in, definition ) );
            ASSERT_TRUE( 0 == definition.GetBoneCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextAnimImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.Import" );

    // without a Root there is no skeleton manager: the codec refuses to read
    GUCEF_TESTFW_TESTCASE( "SkeletonCodec: without an Ogre-Next Root nothing can be read" )
        try
        {
            COgreSkeletonCodec codec;
            const CORE::CString filePath = CORE::CombinePath( GetTestWorkDir(), "NoRoot.skeleton" );
            CORE::CreatePathDirectories( GetTestWorkDir() + "/" );
            {
                CORE::CFileAccess out( filePath, "wb" );
                ASSERT_TRUE( out.IsValid() );
                ASSERT_TRUE( 1 == out.Write( "x", 1, 1 ) );
            }
            CORE::CFileAccess in( filePath, "rb" );
            CSkeletonDefinition definition;
            ASSERT_FALSE( codec.ReadSkeleton( in, definition ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    TRootSetup setup;
    bool rootMade = false;
    GUCEF_TESTFW_TESTCASE( "Setup: the Ogre-Next Root is made without render system, plugin and configuration files" )
        try
        {
            rootMade = setup.CreateRoot();
            ASSERT_TRUE( rootMade );
            ASSERT_TRUE( GUCEF_NULL != TSkeletonManager::getSingletonPtr() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( rootMade )
    {
        TestSkeletonImporter();
        TestClipImporter();
        TestSkeletonCodec();
    }
    setup.DestroyRoot();
}

/*-------------------------------------------------------------------------*/
