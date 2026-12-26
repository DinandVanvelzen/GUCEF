/*
 *  assetpluginUNREAL: Converts a PoseAsset of Unreal into an animation of one-frame poses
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H
#include "assetpluginUNREAL_CUnrealPoseAssetConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H
#include "assetpluginUNREAL_CUnrealPoseAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The Hamilton product a * b of two quaternions (x, y, z, w) */
static void
MultiplyQuaternions( const Float64* a, const Float64* b, Float64* out )
{GUCEF_TRACE;

    out[ 0 ] = a[ 3 ] * b[ 0 ] + a[ 0 ] * b[ 3 ] + a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    out[ 1 ] = a[ 3 ] * b[ 1 ] - a[ 0 ] * b[ 2 ] + a[ 1 ] * b[ 3 ] + a[ 2 ] * b[ 0 ];
    out[ 2 ] = a[ 3 ] * b[ 2 ] + a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ] + a[ 2 ] * b[ 3 ];
    out[ 3 ] = a[ 3 ] * b[ 3 ] - a[ 0 ] * b[ 0 ] - a[ 1 ] * b[ 1 ] - a[ 2 ] * b[ 2 ];
}

/*-------------------------------------------------------------------------*/

/** The additive delta applied to the base transform: rotation delta * base, translations added, scale base * ( 1 + delta ) */
static void
ApplyAdditive( const CUnrealPoseAsset::SBoneTransform& delta, const CUnrealPoseAsset::SBoneTransform& base, CUnrealPoseAsset::SBoneTransform& out )
{GUCEF_TRACE;

    MultiplyQuaternions( delta.rotation, base.rotation, out.rotation );
    const Float64 length = sqrt( out.rotation[ 0 ] * out.rotation[ 0 ] + out.rotation[ 1 ] * out.rotation[ 1 ] + out.rotation[ 2 ] * out.rotation[ 2 ] + out.rotation[ 3 ] * out.rotation[ 3 ] );
    if ( length > 1.0e-12 )
        for ( UInt32 c=0; c<4; ++c )
            out.rotation[ c ] /= length;
    for ( UInt32 c=0; c<3; ++c )
    {
        out.translation[ c ] = base.translation[ c ] + delta.translation[ c ];
        out.scale[ c ] = base.scale[ c ] * ( 1.0 + delta.scale[ c ] );
    }
    out.present = true;
}

/*-------------------------------------------------------------------------*/

static void
FromBone( const CUnrealReferenceSkeleton::SBone& bone, CUnrealPoseAsset::SBoneTransform& out )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        out.rotation[ c ] = bone.rotation[ c ];
    for ( UInt32 c=0; c<3; ++c )
    {
        out.translation[ c ] = bone.translation[ c ];
        out.scale[ c ] = bone.scale[ c ];
    }
    out.present = true;
}

/*-------------------------------------------------------------------------*/

/** Finds the top level Skeleton export of a package and reads its bones */
static bool
ReadSkeletonAsset( CUnrealPackage& package, CUnrealReferenceSkeleton& skeleton, CORE::CString& skeletonName, CORE::CString& error )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || "Skeleton" != package.GetClassName( exports[ e ] ) )
            continue;
        CUnrealSkeletonReader skeletonReader;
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

/*-------------------------------------------------------------------------*/

/** The full transform of track 't' in pose 'p': the stored one, the additive delta applied to the base pose, or the bind pose of the bone */
static void
FullTransform( const CUnrealPoseAsset& asset, UInt32 p, UInt32 t, const CUnrealReferenceSkeleton::SBone& bind, CUnrealPoseAsset::SBoneTransform& out )
{GUCEF_TRACE;

    const CUnrealPoseAsset::SBoneTransform& stored = asset.poses[ p ].tracks[ t ];
    CUnrealPoseAsset::SBoneTransform base;
    FromBone( bind, base );
    if ( !asset.poseTracksAreDelta )
    {
        if ( stored.present )
            out = stored;
        else
            out = base;
        return;
    }
    if ( asset.basePose >= 0 && (size_t) asset.basePose < asset.poses.size() && asset.poses[ (size_t) asset.basePose ].tracks[ t ].present )
        base = asset.poses[ (size_t) asset.basePose ].tracks[ t ];
    if ( (Int32) p == asset.basePose )
    {
        out = base;
        return;
    }
    if ( !stored.present )
    {
        out = base;
        return;
    }
    ApplyAdditive( stored, base, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealPoseAssetConverter::AddToScene( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CORE::CString subject = exportIndex < exports.size() ? exports[ exportIndex ].objectName : CORE::CString( "PoseAsset" );

    CUnrealPoseAssetReader reader;
    CUnrealPoseAsset asset;
    if ( !reader.Read( package, exportIndex, asset ) )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the pose asset cannot be read: " + reader.GetError() );
        return false;
    }
    if ( asset.poses.empty() || asset.trackNames.empty() )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the pose asset holds no poses or no bone tracks" );
        return false;
    }
    if ( asset.skeletonPath.IsNULLOrEmpty() )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the pose asset names no Skeleton" );
        return false;
    }
    CORE::CString skeletonVfsPath;
    if ( !resolver.ResolveReference( asset.skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath ) )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the skeleton " + asset.skeletonPath + " is not in the pack" );
        return false;
    }
    CUnrealPackage skeletonPackage;
    if ( !skeletonPackage.Open( skeletonVfsPath ) )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the skeleton package " + skeletonVfsPath + " cannot be read: " + skeletonPackage.GetError() );
        return false;
    }
    CUnrealReferenceSkeleton skeleton;
    CORE::CString skeletonName;
    CORE::CString skeletonError;
    if ( !ReadSkeletonAsset( skeletonPackage, skeleton, skeletonName, skeletonError ) )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the skeleton " + asset.skeletonPath + " cannot be read: " + skeletonError );
        return false;
    }
    UInt32 skinIndex = 0;
    GUCEF::vector< UInt32 > boneNodes;
    if ( !CUnrealSkeletalMeshConverter::AddSkeleton( skeleton, skeletonName, -1, scene, skinIndex, boneNodes ) )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: the skeleton " + asset.skeletonPath + " has no bones" );
        return false;
    }

    const UInt32 poseCount = (UInt32) asset.poses.size();
    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = asset.name;
    animation.sampled = true;
    animation.firstFrame = 0.0f;
    animation.lastFrame = (Float32) ( poseCount - 1 );
    animation.frameRate = 1.0f;
    animation.loop = false;

    UInt32 mapped = 0;
    UInt32 unmapped = 0;
    for ( size_t t=0; t<asset.trackNames.size(); ++t )
    {
        const Int32 bone = skeleton.FindBone( asset.trackNames[ t ] );
        if ( bone < 0 )
        {
            ++unmapped;
            continue;
        }
        ++mapped;
        ASSETCONVERTER::CAssetAnimationChannel translation;
        ASSETCONVERTER::CAssetAnimationChannel rotation;
        ASSETCONVERTER::CAssetAnimationChannel scale;
        translation.targetNode = rotation.targetNode = scale.targetNode = boneNodes[ (size_t) bone ];
        translation.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION;
        rotation.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION;
        scale.path = ASSETCONVERTER::ANIMATIONPATH_SCALE;
        translation.interpolation = rotation.interpolation = scale.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
        for ( UInt32 p=0; p<poseCount; ++p )
        {
            CUnrealPoseAsset::SBoneTransform full;
            FullTransform( asset, p, (UInt32) t, skeleton.GetBones()[ (size_t) bone ], full );
            translation.times.push_back( (Float32) p );
            rotation.times.push_back( (Float32) p );
            scale.times.push_back( (Float32) p );
            for ( UInt32 c=0; c<3; ++c )
            {
                translation.values.push_back( (Float32) full.translation[ c ] );
                scale.values.push_back( (Float32) full.scale[ c ] );
            }
            for ( UInt32 c=0; c<4; ++c )
                rotation.values.push_back( (Float32) full.rotation[ c ] );
        }
        animation.channels.push_back( translation );
        animation.channels.push_back( rotation );
        animation.channels.push_back( scale );
    }
    if ( 0 == mapped )
    {
        report.AddSkipped( "unreal", subject, "Class PoseAsset: none of the " + CORE::UInt64ToString( asset.trackNames.size() ) + " bone tracks names a bone of the skeleton " + skeletonName );
        return false;
    }
    if ( unmapped > 0 )
        report.AddWarning( "unreal", subject, CORE::UInt32ToString( unmapped ) + " pose track(s) name no bone of the skeleton " + skeletonName + " and are dropped" );
    scene.m_animations.push_back( animation );

    // the pose names are the facts of the clip: the animation has no extras member, the scene extras carry them
    CORE::CDataNode* poseAssets = scene.m_extras.FindChild( "poseAssets" );
    if ( GUCEF_NULL == poseAssets )
        poseAssets = scene.m_extras.AddChild( "poseAssets", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* names = poseAssets->AddChild( asset.name, GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<asset.poseNames.size() && p<asset.poses.size(); ++p )
        names->AddValueAsChild( asset.poseNames[ p ] );

    report.AddInfo( "unreal", subject, "pose asset " + asset.name + ": " + CORE::UInt32ToString( poseCount ) + " poses of " + CORE::UInt32ToString( mapped ) + " bones; the pose i is the key at time i seconds" );
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", subject, reader.GetNotes()[ n ] );
    if ( asset.additive )
        report.AddApproximation( "unreal", subject, "additive pose asset converted as full poses" );
    if ( !asset.curveNames.empty() )
        report.AddApproximation( "unreal", subject, CORE::UInt64ToString( asset.curveNames.size() ) + " pose curve(s) are not converted" );
    report.AddApproximation( "unreal", subject, "the pose names are carried in the scene extras (poseAssets); the pose driver (RBF) that blends the poses at run time is not converted" );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
