/*
 *  assetpluginUNREAL: Puts an AnimSequence into the scene as an animation clip on its skeleton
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H
#include "assetpluginUNREAL_CUnrealAnimSequenceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H
#include "assetpluginUNREAL_CUnrealAnimSequenceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#include "assetpluginUNREAL_CUnrealSkeletonRigFacts.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATION_H
#include "AssetConverterLib_CAssetAnimation.h"
#define ASSETCONVERTERLIB_CASSETANIMATION_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The bone of a track: the bone tree index of the track, else the bone with its name (without regard to case) */
static Int32
FindTrackBone( const CUnrealReferenceSkeleton& skeleton, const CUnrealAnimSequence::STrack& track )
{GUCEF_TRACE;

    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    if ( track.boneTreeIndex >= 0 && (size_t) track.boneTreeIndex < bones.size() )
        return track.boneTreeIndex;
    for ( size_t b=0; b<bones.size(); ++b )
        if ( bones[ b ].name.Equals( track.boneName, false ) )
            return (Int32) b;
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The time in seconds of key k of a channel of n keys: one key is at time 0, keys of a full track follow the frame rate */
static Float32
KeyTime( const CUnrealAnimSequence& sequence, UInt32 k, UInt32 n )
{GUCEF_TRACE;

    if ( n <= 1 )
        return 0.0f;
    if ( n == sequence.keyCount && sequence.frameRateNumerator > 0 )
        return (Float32) ( (Float64) k * (Float64) sequence.frameRateDenominator / (Float64) sequence.frameRateNumerator );
    if ( sequence.duration > 0.0 )
        return (Float32) ( (Float64) k * sequence.duration / (Float64) ( n - 1 ) );
    return (Float32) k / 30.0f;
}

/*-------------------------------------------------------------------------*/

static void
AddChannel( const CUnrealAnimSequence& sequence, UInt32 node, ASSETCONVERTER::TAnimationPath path, const GUCEF::vector< Float32 >& values, UInt32 components, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    const UInt32 keys = (UInt32) ( values.size() / components );
    if ( 0 == keys )
        return;
    ASSETCONVERTER::CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = path;
    channel.interpolation = sequence.stepInterpolation ? ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP : ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    for ( UInt32 k=0; k<keys; ++k )
        channel.times.push_back( KeyTime( sequence, k, keys ) );
    channel.values.assign( values.begin(), values.begin() + (size_t) keys * components );
    animation.channels.push_back( channel );
}

/*-------------------------------------------------------------------------*/

/** Finds the top level Skeleton export of a package and reads its bones */
static bool
ReadSkeletonAsset( CUnrealPackage& package, CUnrealSkeletonReader& skeletonReader, CUnrealReferenceSkeleton& skeleton, CORE::CString& skeletonName, CORE::CString& error )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || "Skeleton" != package.GetClassName( exports[ e ] ) )
            continue;
        if ( !skeletonReader.Read( package, (UInt32) e, skeleton ) )
        {
            error = skeletonReader.GetError();
            return false;
        }
        skeletonName = exports[ e ].objectName;
        return true;
    }
    error = "The package holds no Skeleton";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealAnimSequenceConverter::AddToScene( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CORE::CString subject = exportIndex < exports.size() ? exports[ exportIndex ].objectName : CORE::CString( "AnimSequence" );

    CUnrealAnimSequenceReader reader;
    CUnrealAnimSequence sequence;
    if ( !reader.Read( package, exportIndex, sequence ) )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the animation cannot be read: " + reader.GetError() );
        return false;
    }
    if ( sequence.skeletonPath.IsNULLOrEmpty() )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the sequence names no Skeleton" );
        return false;
    }
    CORE::CString skeletonVfsPath;
    if ( !resolver.ResolveReference( sequence.skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath ) )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the skeleton " + sequence.skeletonPath + " is not in the pack" );
        return false;
    }
    CUnrealPackage skeletonPackage;
    if ( !skeletonPackage.Open( skeletonVfsPath ) )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the skeleton package " + skeletonVfsPath + " cannot be read: " + skeletonPackage.GetError() );
        return false;
    }
    CUnrealSkeletonReader skeletonReader;
    CUnrealReferenceSkeleton skeleton;
    CORE::CString skeletonName;
    CORE::CString skeletonError;
    if ( !ReadSkeletonAsset( skeletonPackage, skeletonReader, skeleton, skeletonName, skeletonError ) )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the skeleton " + sequence.skeletonPath + " cannot be read: " + skeletonError );
        return false;
    }

    UInt32 skinIndex = 0;
    GUCEF::vector< UInt32 > boneNodes;
    if ( !CUnrealSkeletalMeshConverter::AddSkeleton( skeleton, skeletonName, -1, scene, skinIndex, boneNodes ) )
    {
        report.AddSkipped( "unreal", subject, "Class AnimSequence: the skeleton " + sequence.skeletonPath + " has no bones" );
        return false;
    }

    // the translation retargeting of the skeleton, and the pose the animation was made on
    CUnrealSkeletonRigFacts::AddToScene( skeletonReader, skeleton, subject, scene, report );
    CORE::CString retargetSource = sequence.retargetSource;
    if ( retargetSource.IsNULLOrEmpty() && !sequence.retargetSourceAsset.IsNULLOrEmpty() )
        retargetSource = CUnrealObjectPathResolver::ObjectNameOf( sequence.retargetSourceAsset );
    if ( !retargetSource.IsNULLOrEmpty() )
    {
        if ( !CUnrealSkeletonRigFacts::HasRetargetSource( scene, retargetSource ) )
        {
            if ( !CUnrealSkeletonRigFacts::AddRetargetSource( retargetSource, sequence.retargetSourcePose, skeleton, scene ) )
                report.AddInfo( "unreal", subject, "The animation names the retarget source " + retargetSource + ", which the skeleton " + skeletonName + " does not have and the sequence holds no pose for: the animation plays on the reference pose of the skeleton" );
        }
        if ( CUnrealSkeletonRigFacts::HasRetargetSource( scene, retargetSource ) )
            scene.m_rig.FindOrAddChild( "clipRetargetSources", GUCEF_DATATYPE_OBJECT )->SetAttribute( sequence.name, retargetSource );
    }

    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = sequence.name;
    animation.sampled = true;
    animation.firstFrame = 0.0f;
    animation.lastFrame = sequence.keyCount > 0 ? (Float32) ( sequence.keyCount - 1 ) : 0.0f;
    animation.loop = sequence.loop;
    if ( sequence.frameRateNumerator > 0 )
        animation.frameRate = (Float32) ( (Float64) sequence.frameRateNumerator / (Float64) sequence.frameRateDenominator );
    else
    if ( sequence.duration > 0.0 && sequence.keyCount > 1 )
        animation.frameRate = (Float32) ( (Float64) ( sequence.keyCount - 1 ) / sequence.duration );
    else
        animation.frameRate = 30.0f;

    UInt32 unmapped = 0;
    UInt32 mapped = 0;
    for ( size_t t=0; t<sequence.tracks.size(); ++t )
    {
        const CUnrealAnimSequence::STrack& track = sequence.tracks[ t ];
        const Int32 bone = FindTrackBone( skeleton, track );
        if ( bone < 0 )
        {
            ++unmapped;
            continue;
        }
        const CORE::CString& boneName = skeleton.GetBones()[ (size_t) bone ].name;
        if ( !track.boneName.IsNULLOrEmpty() && !boneName.Equals( track.boneName, false ) )
            report.AddWarning( "unreal", subject, "Track " + CORE::UInt64ToString( (UInt64) t ) + " is named " + track.boneName + " but its bone index " + CORE::Int32ToString( bone ) + " is the bone " + boneName );
        ++mapped;
        const UInt32 node = boneNodes[ (size_t) bone ];
        AddChannel( sequence, node, ASSETCONVERTER::ANIMATIONPATH_TRANSLATION, track.positions, 3, animation );
        AddChannel( sequence, node, ASSETCONVERTER::ANIMATIONPATH_ROTATION, track.rotations, 4, animation );
        AddChannel( sequence, node, ASSETCONVERTER::ANIMATIONPATH_SCALE, track.scales, 3, animation );
    }
    if ( unmapped > 0 )
        report.AddWarning( "unreal", subject, CORE::UInt32ToString( unmapped ) + " animation track(s) name no bone of the skeleton " + skeletonName + " and are dropped" );
    animation.events = sequence.notifies;
    animation.syncMarkers = sequence.syncMarkers;
    if ( sequence.rateScale > 0.0 && sequence.rateScale != 1.0 )
        animation.extras.SetAttribute( "rateScale", (Float32) sequence.rateScale );
    if ( sequence.forceRootLock )
        animation.extras.SetAttribute( "forceRootLock", true );
    scene.m_animations.push_back( animation );

    report.AddInfo( "unreal", subject, "Animation of " + CORE::UInt32ToString( mapped ) + " bone track(s), " + CORE::UInt32ToString( sequence.keyCount ) + " keys over " + CORE::DoubleToString( sequence.duration ) + " seconds on the skeleton " + skeletonName );
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", subject, reader.GetNotes()[ n ] );
    for ( size_t n=0; n<sequence.notes.size(); ++n )
        report.AddInfo( "unreal", subject, sequence.notes[ n ] );
    if ( !sequence.curves.empty() )
    {
        CORE::CString names;
        for ( size_t c=0; c<sequence.curves.size() && c<8; ++c )
            names += ( c > 0 ? ", " : "" ) + sequence.curves[ c ].name;
        report.AddApproximation( "unreal", subject, CORE::UInt64ToString( sequence.curves.size() ) + " float curve(s) (morph targets and material parameters) are not converted: " + names + ( sequence.curves.size() > 8 ? ", ..." : "" ) );
    }
    if ( !sequence.notifies.empty() || !sequence.syncMarkers.empty() )
        report.AddInfo( "unreal", subject, CORE::UInt64ToString( sequence.notifies.size() ) + " event(s) and " + CORE::UInt64ToString( sequence.syncMarkers.size() ) + " sync marker(s)" );
    if ( sequence.notifyCount > sequence.notifies.size() )
        report.AddWarning( "unreal", subject, CORE::UInt64ToString( sequence.notifyCount - sequence.notifies.size() ) + " of " + CORE::UInt32ToString( sequence.notifyCount ) + " notify(ies) have no name and no notify class and are left out" );
    if ( 0 != sequence.additiveType )
        report.AddApproximation( "unreal", subject, "Additive animation (" + CORE::Int32ToString( sequence.additiveType ) + ", base pose " + sequence.refPoseType + ( sequence.additiveBasePath.IsNULLOrEmpty() ? CORE::CString() : " " + sequence.additiveBasePath ) + "): the keys are the local pose of the raw data, the additive part is not separated" );
    return mapped > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
