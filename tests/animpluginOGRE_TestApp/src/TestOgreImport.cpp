/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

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

#ifndef GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H
#include "animpluginOGRE_CPluginGlobal.h"
#define GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "TestOgreAnimSupport.h"
#include "TestOgreImport.h"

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
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Tolerance = 1.0e-4f;

/** The bone count, names, parents and bind locals of the definition are those of the source rig */
bool
MatchesSourceRig( const CSkeletonDefinition& definition )
{
    if ( TestBoneCount != definition.GetBoneCount() )
        return false;
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        const Int32 index = definition.FindBone( TestBoneNames[ b ] );
        if ( index < 0 )
            return false;
        const CSkeletonDefinition::SBone& bone = definition.GetBone( (UInt32) index );
        const CORE::CString parentName = bone.parent < 0 ? CORE::CString() : definition.GetBone( (UInt32) bone.parent ).name;
        const CORE::CString expectedParent = TestBoneParents[ b ] < 0 ? CORE::CString() : CORE::CString( TestBoneNames[ TestBoneParents[ b ] ] );
        if ( parentName != expectedParent )
            return false;
        MATH::TFloat32Transform3D expected;
        expected.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] );
        if ( !NearTransform( bone.bindLocal, expected, Tolerance ) )
            return false;

        // the inverse bind of a rig without rotations is the translation to minus the rest position
        Float32 rest[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( Int32 c=(Int32) b; c>=0; c=TestBoneParents[ c ] )
            for ( UInt32 k=0; k<3; ++k )
                rest[ k ] += TestBoneLocals[ c ][ k ];
        MATH::TFloat32Matrix4D inverseBind;
        inverseBind.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -rest[ 0 ], -rest[ 1 ], -rest[ 2 ] ) );
        if ( !bone.inverseBind.Equals( inverseBind, Tolerance, Tolerance ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A clip sampled with its binding at a clip time */
bool
SampleClip( const TClipBindingPtr& binding, Float32 time, TRotationBlendMode mode, CPose& pose )
{
    CClipBinding::SState state;
    binding->PrepareState( state );
    pose.Reserve( binding->GetSkeleton()->GetBoneCount() );
    return binding->Sample( time, state, pose, GUCEF_NULL, mode );
}

/*-------------------------------------------------------------------------*/

TClipBindingPtr
BindClip( const CAnimationClip& clip, const TSkeletonDefinitionPtr& skeleton )
{
    CClipBinding* binding = GUCEF_NEW CClipBinding();
    const TClipBindingPtr bindingPtr( ShareConst( binding ) );
    if ( !binding->Bind( ShareConst( GUCEF_NEW CAnimationClip( clip ) ), skeleton ) )
        return TClipBindingPtr();
    return bindingPtr;
}

/*-------------------------------------------------------------------------*/

/** The local of a bone as Ogre animates the skeleton at a time with the animation */
MATH::TFloat32Transform3D
OgreLocalAt( Ogre::Skeleton& skeleton, Ogre::Animation& animation, const Ogre::String& boneName, Float32 time )
{
    skeleton.reset( true );
    animation.apply( &skeleton, time );
    const Ogre::Bone* bone = skeleton.getBone( boneName );
    return ToMathTransform( bone->getPosition(), bone->getOrientation(), bone->getScale() );
}

/*-------------------------------------------------------------------------*/

/** Whether the clip samples as Ogre at the times */
bool
SamplesAsOgre( Ogre::Skeleton& skeleton, Ogre::Animation& animation, const TClipBindingPtr& binding, TRotationBlendMode mode,
               const Ogre::String& boneName, const Float32* times, UInt32 timeCount, Float32 tolerance )
{
    const Int32 bone = binding->GetSkeleton()->FindBone( boneName );
    if ( bone < 0 )
        return false;
    CPose pose;
    bool same = true;
    for ( UInt32 i=0; i<timeCount; ++i )
    {
        if ( !SampleClip( binding, times[ i ], mode, pose ) )
            return false;
        const MATH::TFloat32Transform3D ogre = OgreLocalAt( skeleton, animation, boneName, times[ i ] );
        if ( !NearTransform( pose.GetTransform( (UInt32) bone ), ogre, tolerance ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreImport test: bone " << boneName << " of " << animation.getName() << " at " << times[ i ]
                << " is " << pose.GetTransform( (UInt32) bone ).ToString() << ", Ogre has " << ogre.ToString() );
            same = false;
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

void
PerformOgreImportTests( void )
{GUCEF_TRACE;

    UseOgreGroup( CreatureGroup, GetCreatureFolder(), false );
    Ogre::SkeletonPtr ogreSkeleton;
    try
    {
        ogreSkeleton = Ogre::static_pointer_cast< Ogre::Skeleton >( Ogre::SkeletonManager::getSingleton().load( CreatureSkeletonName, CreatureGroup ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreImport test: the cooked skeleton does not load: " << e.getDescription() );
    }

    CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr importedPtr( ShareConst( imported ) );

    GUCEF_TESTFW_TESTCASE( "SkeletonImporter: the cooked skeleton gives the bones, parents and bind locals of the source rig and its inverse binds" )
    try
    {
        ASSERT_TRUE( (bool) ogreSkeleton );
        if ( ogreSkeleton )
        {
            COgreSkeletonImporter::TUInt32Vector handleToBone;
            CORE::CString error;
            ASSERT_TRUE( COgreSkeletonImporter::Import( *ogreSkeleton, *imported, &handleToBone, &error ) );
            ASSERT_TRUE( MatchesSourceRig( *imported ) );
            ASSERT_TRUE( CORE::CString( CreatureSkeletonName ) == imported->GetId() );
            ASSERT_TRUE( TestBoneCount == handleToBone.size() );
            for ( UInt32 h=0; h<(UInt32) handleToBone.size() && h<TestBoneCount; ++h )
                ASSERT_TRUE( imported->GetBone( handleToBone[ h ] ).name == CORE::CString( ogreSkeleton->getBone( (unsigned short) h )->getName() ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonCodec: \"ogre-skeleton\" is registered for .skeleton files, knows the header and reads the cooked file from the VFS as the importer does" )
    try
    {
        ASSERT_TRUE( CPluginGlobal::Instance()->Load() );
        CAnimationCodecRegistry& registry = CAnimationGlobal::Instance()->GetCodecRegistry();
        ASSERT_TRUE( registry.IsRegistered( COgreSkeletonCodec::TypeName ) );
        CORE::CString typeName;
        ASSERT_TRUE( registry.TryGetTypeByPath( "a/b/Rig.skeleton", ANIMATIONDEFINITIONKIND_SKELETON, typeName ) && CORE::CString( COgreSkeletonCodec::TypeName ) == typeName );

        CORE::CDynamicBuffer file;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, GetCreatureFolder() + "/" + CreatureSkeletonName, "rb" ) );
        typeName = CORE::CString::Empty;
        ASSERT_TRUE( registry.TryGetTypeByHeader( file.GetConstBufferPtr(), file.GetDataSize() < 64 ? file.GetDataSize() : 64, ANIMATIONDEFINITIONKIND_SKELETON, typeName ) );
        ASSERT_TRUE( CORE::CString( COgreSkeletonCodec::TypeName ) == typeName );
        CAnimationCodecRegistry::TCodecPtr codec = registry.CreateCodec( COgreSkeletonCodec::TypeName );
        ASSERT_TRUE( !codec.IsNULL() );
        if ( !codec.IsNULL() )
        {
            ASSERT_TRUE( codec->CanHandle( ANIMATIONDEFINITIONKIND_SKELETON ) && !codec->CanHandle( ANIMATIONDEFINITIONKIND_CLIP ) );
            CORE::CDynamicBufferAccess access( file );
            CSkeletonDefinition definition;
            ASSERT_TRUE( codec->ReadSkeleton( access, definition ) );
            ASSERT_TRUE( MatchesSourceRig( definition ) );
            ASSERT_TRUE( definition.GetContentHash() == imported->GetContentHash() );

            // not a skeleton: a header of another kind of Ogre file, and garbage
            const char mesh[] = "\x00\x10[MeshSerializer_v1.100]\n";
            ASSERT_FALSE( codec->CanRead( mesh, sizeof( mesh ) - 1 ) );
            CORE::CDynamicBuffer garbage;
            garbage.Append( "not a skeleton at all", 21 );
            CORE::CDynamicBufferAccess garbageAccess( garbage );
            CSkeletonDefinition untouched;
            ASSERT_FALSE( codec->ReadSkeleton( garbageAccess, untouched ) );
            ASSERT_TRUE( 0 == untouched.GetBoneCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipImporter: the cooked clip converts key for key and samples as the source at several times" )
    try
    {
        ASSERT_TRUE( ogreSkeleton && ogreSkeleton->hasAnimation( CreatureClipName ) );
        if ( ogreSkeleton && ogreSkeleton->hasAnimation( CreatureClipName ) )
        {
            CAnimationClip clip;
            COgreClipImporter::SImportInfo info;
            CORE::CString error;
            ASSERT_TRUE( COgreClipImporter::Import( *ogreSkeleton->getAnimation( CreatureClipName ), *ogreSkeleton, clip, imported, &info, 0.0f, &error ) );
            // the cooker makes linear keys with spherical rotations, but a .skeleton file keeps no interpolation modes: Ogre
            // plays the loaded animation with its defaults, linear keys and nlerp, and so does the clip
            ASSERT_TRUE( Ogre::Animation::RIM_LINEAR == ogreSkeleton->getAnimation( CreatureClipName )->getRotationInterpolationMode() );
            ASSERT_TRUE( ROTATIONBLENDMODE_NLERP == info.rotationBlendMode );
            ASSERT_TRUE( 0 == info.bakedTracks && info.convertedTracks >= 3 );
            ASSERT_TRUE( CORE::CString( CreatureClipName ) == clip.GetInfo().name && fabsf( clip.GetInfo().duration - 2.0f ) < Tolerance );
            ASSERT_TRUE( ANIMATIONCLIPSPACE_SKELETON == clip.GetInfo().space && imported->GetContentHash() == clip.GetInfo().skeletonHash );
            ASSERT_TRUE( clip.Validate() );
            ASSERT_TRUE( clip.FindTrack( "Hip", ANIMATIONTRACKCHANNEL_TRANSLATION ) >= 0 );
            ASSERT_TRUE( clip.FindTrack( "Tail1", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );
            ASSERT_TRUE( clip.FindTrack( "Head", ANIMATIONTRACKCHANNEL_SCALE ) >= 0 );
            // channels at the bind at every key are left out
            ASSERT_TRUE( clip.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );

            const TClipBindingPtr binding = BindClip( clip, importedPtr );
            ASSERT_TRUE( !binding.IsNULL() );
            if ( !binding.IsNULL() )
            {
                const Float32 times[ 7 ] = { 0.0f, 0.25f, 0.5f, 1.0f, 1.3f, 1.75f, 2.0f };
                CPose pose;
                for ( UInt32 i=0; i<7; ++i )
                {
                    ASSERT_TRUE( SampleClip( binding, times[ i ], info.rotationBlendMode, pose ) );
                    for ( UInt32 b=0; b<TestBoneCount; ++b )
                    {
                        const Int32 index = imported->FindBone( TestBoneNames[ b ] );
                        // nlerp of the 40 degree arc against the slerp of the source: within 3e-3 per component
                        ASSERT_TRUE( index >= 0 && NearTransform( pose.GetTransform( (UInt32) index ), SampleSourceClip( b, times[ i ] ), 3.0e-3f ) );
                    }
                }
                // and as Ogre plays it
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *ogreSkeleton->getAnimation( CreatureClipName ), binding, info.rotationBlendMode, "Tail1", times, 7, 1.0e-4f ) );
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *ogreSkeleton->getAnimation( CreatureClipName ), binding, info.rotationBlendMode, "Hip", times, 7, 1.0e-4f ) );
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *ogreSkeleton->getAnimation( CreatureClipName ), binding, info.rotationBlendMode, "Head", times, 7, 1.0e-4f ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipImporter: spline animations and keys that do not span the animation are baked from Ogre's own interpolation" )
    try
    {
        ASSERT_TRUE( (bool) ogreSkeleton );
        if ( ogreSkeleton )
        {
            const unsigned short tail2 = ogreSkeleton->getBone( "Tail2" )->getHandle();
            const Ogre::Quaternion turns[ 3 ] = { Ogre::Quaternion::IDENTITY, Ogre::Quaternion( Ogre::Degree( 50 ), Ogre::Vector3::UNIT_Y ), Ogre::Quaternion( Ogre::Degree( -20 ), Ogre::Vector3::UNIT_X ) };
            const Ogre::Vector3 moves[ 3 ] = { Ogre::Vector3::ZERO, Ogre::Vector3( 0.1f, 0.3f, 0.0f ), Ogre::Vector3( -0.2f, 0.0f, 0.1f ) };

            // Catmull-Rom positions and squad rotations: no key form, so baked at the rate
            Ogre::Animation* spline = ogreSkeleton->createAnimation( "SplineProbe", 1.0f );
            spline->setInterpolationMode( Ogre::Animation::IM_SPLINE );
            Ogre::NodeAnimationTrack* track = spline->createNodeTrack( tail2 );
            const Float32 splineTimes[ 3 ] = { 0.0f, 0.4f, 1.0f };
            for ( UInt32 k=0; k<3; ++k )
            {
                Ogre::TransformKeyFrame* key = track->createNodeKeyFrame( splineTimes[ k ] );
                key->setTranslate( moves[ k ] );
                key->setRotation( turns[ k ] );
            }
            CAnimationClip clip;
            COgreClipImporter::SImportInfo info;
            ASSERT_TRUE( COgreClipImporter::Import( *spline, *ogreSkeleton, clip, imported, &info, 50.0f ) );
            ASSERT_TRUE( 1 == info.bakedTracks && 0 == info.convertedTracks && ROTATIONBLENDMODE_NLERP == info.rotationBlendMode );
            ASSERT_TRUE( fabsf( clip.GetInfo().frameRate - 50.0f ) < Tolerance );
            TClipBindingPtr binding = BindClip( clip, importedPtr );
            ASSERT_TRUE( !binding.IsNULL() );
            if ( !binding.IsNULL() )
            {
                // exact at the samples, close in between
                const Float32 samples[ 5 ] = { 0.0f, 0.2f, 0.4f, 0.62f, 1.0f };
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *spline, binding, info.rotationBlendMode, "Tail2", samples, 5, 1.0e-4f ) );
                const Float32 between[ 2 ] = { 0.13f, 0.71f };
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *spline, binding, info.rotationBlendMode, "Tail2", between, 2, 5.0e-3f ) );
            }

            // linear keys from 0.2 to 0.6 of a 1 s animation do not span it: baked, so the clip has what Ogre plays outside them
            Ogre::Animation* partial = ogreSkeleton->createAnimation( "PartialProbe", 1.0f );
            partial->setInterpolationMode( Ogre::Animation::IM_LINEAR );
            track = partial->createNodeTrack( tail2 );
            for ( UInt32 k=1; k<3; ++k )
            {
                Ogre::TransformKeyFrame* key = track->createNodeKeyFrame( 0.2f * (Float32) ( 2 * k - 1 ) );
                key->setTranslate( moves[ k ] );
                key->setRotation( turns[ k ] );
            }
            ASSERT_TRUE( COgreClipImporter::Import( *partial, *ogreSkeleton, clip, imported, &info, 50.0f ) );
            ASSERT_TRUE( 1 == info.bakedTracks && 0 == info.convertedTracks );
            binding = BindClip( clip, importedPtr );
            ASSERT_TRUE( !binding.IsNULL() );
            if ( !binding.IsNULL() )
            {
                const Float32 samples[ 5 ] = { 0.0f, 0.1f, 0.4f, 0.8f, 1.0f };
                ASSERT_TRUE( SamplesAsOgre( *ogreSkeleton, *partial, binding, info.rotationBlendMode, "Tail2", samples, 5, 1.0e-4f ) );
                // which is the first key before it and the last key after it
                ASSERT_TRUE( NearTransform( OgreLocalAt( *ogreSkeleton, *partial, "Tail2", 0.0f ), OgreLocalAt( *ogreSkeleton, *partial, "Tail2", 0.2f ), 1.0e-5f ) );
                ASSERT_TRUE( NearTransform( OgreLocalAt( *ogreSkeleton, *partial, "Tail2", 1.0f ), OgreLocalAt( *ogreSkeleton, *partial, "Tail2", 0.6f ), 1.0e-5f ) );
                ogreSkeleton->reset( true );
            }
            ogreSkeleton->removeAnimation( "SplineProbe" );
            ogreSkeleton->removeAnimation( "PartialProbe" );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipImporter: an animation without a track of a bone is refused" )
    try
    {
        ASSERT_TRUE( (bool) ogreSkeleton );
        if ( ogreSkeleton )
        {
            Ogre::Animation* empty = ogreSkeleton->createAnimation( "EmptyProbe", 1.0f );
            CAnimationClip clip;
            CORE::CString error;
            ASSERT_FALSE( COgreClipImporter::Import( *empty, *ogreSkeleton, clip, GUCEF_NULL, GUCEF_NULL, 0.0f, &error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == clip.GetTrackCount() );
            ogreSkeleton->removeAnimation( "EmptyProbe" );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    ogreSkeleton.reset();
    DropOgreGroup( CreatureGroup );
}

/*-------------------------------------------------------------------------*/
