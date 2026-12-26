/*
 *  AssetConverterLib: the authored animation clips of an asset in the intermediate of a pack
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#include "gucefANIMATION_CAnimationBindingCache.h"
#define GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#endif /* GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H
#include "gucefANIMATION_CRigMappingJsonCodec.h"
#define GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#include "AssetConverterLib_CAssetClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETCLIPBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAuthoredClips.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAuthoredClips::FolderSuffix = ".authored-clips";
const CORE::CString CAuthoredClips::ClipSuffix = ".gucanim";
const CORE::CString CAuthoredClips::MetaSuffix = ".clip.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ClipSource = "AuthoredClips";

typedef CORE::CTSharedPtr< ANIMATION::CAnimationClip, MT::CMutex > TMutableClipPtr;
typedef CORE::CTSharedPtr< ANIMATION::CSkeletonDefinition, MT::CMutex > TMutableSkeletonPtr;

/** One skeleton of the scene */
struct SSkeleton
{
    TMutableSkeletonPtr definition;
    CAssetSkeletonBuilder::TJointVector joints;
};
typedef GUCEF::vector< SSkeleton > TSkeletonVector;

void
BuildSkeletons( const CAssetScene& scene, TSkeletonVector& skeletons )
{
    CAssetSkeletonBuilder::TSkinGroupVector groups;
    CAssetSkeletonBuilder::GroupSkins( scene, groups );
    for ( size_t g=0; g<groups.size(); ++g )
    {
        SSkeleton skeleton;
        skeleton.definition = TMutableSkeletonPtr( GUCEF_NEW ANIMATION::CSkeletonDefinition() );
        if ( CAssetSkeletonBuilder::Build( scene, groups[ g ], "authored" + CORE::UInt32ToString( (UInt32) g ), *skeleton.definition.GetPointerAlways(), skeleton.joints, GUCEF_NULL ) )
            skeletons.push_back( skeleton );
    }
}

/** The bone of a name: of the definition, else of the further names a runtime gives its bones. -1 for none */
Int32
FindBone( const SSkeleton& skeleton, const CAuthoredClips::TBoneNameMap* boneNames, const CORE::CString& name )
{
    if ( GUCEF_NULL != boneNames )
    {
        CAuthoredClips::TBoneNameMap::const_iterator alias = boneNames->find( name );
        if ( alias != boneNames->end() )
        {
            for ( size_t b=0; b<skeleton.joints.size(); ++b )
                if ( skeleton.joints[ b ].node == (*alias).second )
                    return (Int32) b;
        }
    }
    return skeleton.definition->FindBone( name );
}

/**
 *  A skeleton space clip with its tracks named as the bones of the skeleton are, and which bones it drives.
 *  Returns the number of tracks that found a bone
 */
UInt32
NameTracks( const ANIMATION::CAnimationClip& source, const SSkeleton& skeleton, const CAuthoredClips::TBoneNameMap* boneNames,
            ANIMATION::CAnimationClip& clip, GUCEF::vector< bool >& driven )
{
    clip.Clear();
    clip.GetInfo() = source.GetInfo();
    clip.GetRootMotion() = source.GetRootMotion();
    driven.assign( skeleton.joints.size(), false );
    UInt32 found = 0;
    for ( UInt32 t=0; t<source.GetTrackCount(); ++t )
    {
        const ANIMATION::CAnimationClip::STrackEntry& entry = source.GetTrackEntry( t );
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION != entry.channel && ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION != entry.channel &&
             ANIMATION::ANIMATIONTRACKCHANNEL_SCALE != entry.channel )
            continue;
        const Int32 bone = FindBone( skeleton, boneNames, entry.target );
        if ( bone < 0 )
            continue;
        const CORE::CString& name = skeleton.definition->GetBone( (UInt32) bone ).name;
        bool added = false;
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
        {
            const ANIMATION::CRotationTrack* track = source.GetRotationTrack( t );
            added = GUCEF_NULL != track && clip.AddRotationTrack( name, *track );
        }
        else
        {
            const ANIMATION::CVectorTrack* track = source.GetVectorTrack( t );
            added = GUCEF_NULL != track && ( ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION == entry.channel ? clip.AddTranslationTrack( name, *track )
                                                                                                          : clip.AddScaleTrack( name, *track ) );
        }
        if ( added )
        {
            driven[ bone ] = true;
            ++found;
        }
    }
    return found;
}

/**
 *  The rig mapping a role space clip is played with: a mapping file of the asset that is of the skeleton, else one whose
 *  bones the skeleton has, else what the auto mapper proposes
 */
bool
FindMapping( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const ANIMATION::CSkeletonDefinition& skeleton,
             const CORE::CString& profileId, ANIMATION::CRigMapping& mapping )
{
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    CORE::CString::StringVector documents;
    CRigMappingLookup::ListDocuments( intermediateDir, assetPath, documents );
    CORE::CString path;
    CORE::CString::StringVector problems;
    if ( CRigMappingLookup::FindMapping( documents, skeleton, profiles, mapping, path, problems ) && GUCEF_NULL != mapping.FindBinding( profileId ) )
        return true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const ANIMATION::CRigMappingJsonCodec codec;
    for ( size_t d=0; d<documents.size(); ++d )
    {
        CORE::CDynamicBuffer buffer;
        if ( !vfs.LoadFile( buffer, documents[ d ], "rb" ) )
            continue;
        CORE::CDynamicBufferAccess access( buffer );
        ANIMATION::CRigMapping candidate;
        if ( codec.ReadRigMapping( access, candidate ) && GUCEF_NULL != candidate.FindBinding( profileId ) && candidate.ValidateAgainst( profiles, skeleton ) )
        {
            mapping = candidate;
            return true;
        }
    }
    ANIMATION::CRigMappingProposal proposal;
    if ( !CRigMappingLookup::Propose( skeleton, profiles, proposal ) || GUCEF_NULL == proposal.mapping.FindBinding( profileId ) )
        return false;
    mapping = proposal.mapping;
    mapping.SetSkeleton( skeleton );
    return true;
}

/** The channels of one joint while the samples of a clip are taken */
struct SJointKeys
{
    UInt32 bone;
    MATH::TFloat32Matrix4D toNode;      /**< from the frame of the parent bone to that of the parent node */
    CAssetAnimationChannel translation;
    CAssetAnimationChannel rotation;
    CAssetAnimationChannel scale;
};

/**
 *  Whether the root motion of a clip goes into the root bones. A runtime file holds no motion apart from the bones: a
 *  clip that plays once carries it there, a looping clip stays in place, as it would jump back at every repeat
 */
bool
MovesTheRoot( const ANIMATION::CAnimationClip& clip )
{
    return !clip.GetInfo().loop && !clip.GetRootMotion().IsEmpty();
}

/** Samples a bound clip into the channels of the nodes of the joints that are wanted */
bool
Sample( const ANIMATION::TClipBindingPtr& binding, const SSkeleton& skeleton, const GUCEF::vector< bool >& wanted, CAssetAnimation& animation )
{
    ANIMATION::CAnimationPlayer player;
    if ( binding.IsNULL() || !player.Bind( binding ) )
        return false;
    player.SetLoopMode( ANIMATION::ANIMATIONLOOPMODE_CLAMPFOREVER );
    player.SetRootMotionMode( MovesTheRoot( *binding->GetClip().GetPointerAlways() ) ? ANIMATION::ROOTMOTIONMODE_APPLY_TO_ROOT
                                                                                    : ANIMATION::ROOTMOTIONMODE_IN_PLACE );

    const ANIMATION::CAnimationClipInfo& info = binding->GetClip()->GetInfo();
    Float32 rate = info.frameRate;
    if ( !( rate >= (Float32) CAuthoredClips::MinimumSampleRate ) )
        rate = (Float32) CAuthoredClips::MinimumSampleRate;
    if ( rate > (Float32) CAuthoredClips::MaximumSampleRate )
        rate = (Float32) CAuthoredClips::MaximumSampleRate;
    const Float32 duration = info.duration > 0.0f ? info.duration : 0.0f;
    UInt32 intervals = (UInt32) floor( (double) duration * rate + 0.5 );
    if ( 0 == intervals && duration > 0.0f )
        intervals = 1;
    if ( intervals >= CAuthoredClips::MaximumSamples )
        intervals = CAuthoredClips::MaximumSamples - 1;

    const UInt32 boneCount = skeleton.definition->GetBoneCount();
    GUCEF::vector< SJointKeys > keys;
    for ( UInt32 b=0; b<boneCount && b<(UInt32) skeleton.joints.size(); ++b )
    {
        if ( !wanted[ b ] )
            continue;
        SJointKeys joint;
        joint.bone = b;
        if ( !skeleton.joints[ b ].parentOffset.TryInverse( joint.toNode, 0.0f ) )
            joint.toNode = MATH::TFloat32Matrix4D::Identity();
        joint.translation.targetNode = skeleton.joints[ b ].node;
        joint.translation.path = ANIMATIONPATH_TRANSLATION;
        joint.rotation.targetNode = skeleton.joints[ b ].node;
        joint.rotation.path = ANIMATIONPATH_ROTATION;
        joint.scale.targetNode = skeleton.joints[ b ].node;
        joint.scale.path = ANIMATIONPATH_SCALE;
        joint.translation.interpolation = joint.rotation.interpolation = joint.scale.interpolation = ANIMATIONINTERPOLATION_LINEAR;
        keys.push_back( joint );
    }
    if ( keys.empty() )
        return false;

    ANIMATION::CPose pose( boneCount );
    for ( UInt32 s=0; s<=intervals; ++s )
    {
        const Float32 time = 0 == intervals ? 0.0f : ( s == intervals ? duration : duration * ( (Float32) s / (Float32) intervals ) );
        if ( !player.EvaluateAt( time, pose ) )
            return false;
        for ( size_t k=0; k<keys.size(); ++k )
        {
            SJointKeys& joint = keys[ k ];
            MATH::TFloat32Transform3D local;
            CAssetSkeletonBuilder::ToTransform( joint.toNode * pose.GetTransform( joint.bone ).ToMatrix(), local );
            const MATH::TFloat32Vector3D t = local.position;
            MATH::TFloat32Quaternion r = local.rotation;
            const MATH::TFloat32Vector3D z = local.scale;

            // the keys of a rotation stay in one half of the quaternion sphere, so playback takes the short way
            const size_t previous = joint.rotation.values.size();
            if ( previous >= 4 && joint.rotation.values[ previous-4 ] * r.x + joint.rotation.values[ previous-3 ] * r.y +
                                  joint.rotation.values[ previous-2 ] * r.z + joint.rotation.values[ previous-1 ] * r.w < 0.0f )
            {
                r.x = -r.x;
                r.y = -r.y;
                r.z = -r.z;
                r.w = -r.w;
            }
            joint.translation.times.push_back( time );
            joint.translation.values.push_back( t.x );
            joint.translation.values.push_back( t.y );
            joint.translation.values.push_back( t.z );
            joint.rotation.times.push_back( time );
            joint.rotation.values.push_back( r.x );
            joint.rotation.values.push_back( r.y );
            joint.rotation.values.push_back( r.z );
            joint.rotation.values.push_back( r.w );
            joint.scale.times.push_back( time );
            joint.scale.values.push_back( z.x );
            joint.scale.values.push_back( z.y );
            joint.scale.values.push_back( z.z );
        }
    }
    for ( size_t k=0; k<keys.size(); ++k )
    {
        animation.channels.push_back( keys[ k ].translation );
        animation.channels.push_back( keys[ k ].rotation );
        animation.channels.push_back( keys[ k ].scale );
    }
    animation.frameRate = rate;
    animation.firstFrame = 0.0f;
    animation.lastFrame = (Float32) intervals;
    return true;
}

/** Whether the rest pose of the node of a bone is not its binding pose */
bool
RestsAwayFromBind( const CAssetScene& scene, const SSkeleton& skeleton, UInt32 bone )
{
    const CAssetSkeletonBuilder::SJoint& joint = skeleton.joints[ bone ];
    if ( joint.node >= scene.m_nodes.size() )
        return false;
    const MATH::TFloat32Matrix4D rest = joint.parentOffset * scene.m_nodes[ joint.node ].transform.ToMatrix();
    return !rest.Equals( skeleton.definition->GetBone( bone ).bindLocal.ToMatrix(), 1.0e-4f, 1.0e-4f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CAuthoredClips::GetFolder( const CORE::CString& intermediateDir, const CORE::CString& assetPath )
{GUCEF_TRACE;

    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + FolderSuffix;
}

/*-------------------------------------------------------------------------*/

void
CAuthoredClips::ApplyMeta( const CORE::CDataNode& meta, ANIMATION::CAnimationClip& clip )
{GUCEF_TRACE;

    ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    const CORE::CString name = meta.GetAttributeValueOrChildValueByName( "name" ).AsString();
    if ( !name.IsNULLOrEmpty() )
        info.name = name;
    info.loop = meta.GetAttributeValueOrChildValueByName( "loop" ).AsBool( info.loop, true );
    CORE::CString::StringVector tags;
    if ( GUCEF_NULL != meta.FindChild( "tags" ) )
    {
        meta.GetStringListByName( "tags", tags );
        info.tags = tags;
    }
    const CORE::CDataNode* events = meta.FindChild( "events" );
    if ( GUCEF_NULL != events )
    {
        clip.GetEvents().Clear();
        CORE::CDataNode::const_iterator e = events->ConstBegin();
        while ( e != events->ConstEnd() )
        {
            const CORE::CDataNode& event = *(*e);
            ++e;
            const Float32 time = event.GetAttributeValueOrChildValueByName( "time" ).AsFloat32( -1.0f, true );
            if ( time > info.duration )
                continue;
            clip.GetEvents().AddEvent( time,
                                       event.GetAttributeValueOrChildValueByName( "name" ).AsString(),
                                       event.GetAttributeValueOrChildValueByName( "int" ).AsInt32( 0, true ),
                                       event.GetAttributeValueOrChildValueByName( "float" ).AsFloat32( 0.0f, true ),
                                       event.GetAttributeValueOrChildValueByName( "string" ).AsString() );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CAuthoredClips::LoadClip( const CORE::CString& vfsPath, ANIMATION::TAnimationClipPtr& clip, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    clip = ANIMATION::TAnimationClipPtr();
    ANIMATION::TAnimationClipPtr loaded;
    CORE::CString reason;
    if ( !ANIMATION::CAnimationResourceLoader().LoadClip( vfsPath, loaded, &reason ) || loaded.IsNULL() )
    {
        problem = reason.IsNULLOrEmpty() ? CORE::CString( "the file is not a clip" ) : reason;
        return false;
    }
    const CORE::CString metaPath = CVfsPaths::WithoutExtension( vfsPath ) + MetaSuffix;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( metaPath ) )
    {
        clip = loaded;
        return true;
    }
    CORE::CDataNode meta;
    if ( !CCanonicalJson::Load( metaPath, meta ) )
    {
        problem = "the file " + metaPath + " is not a JSON document";
        return false;
    }
    TMutableClipPtr copy( GUCEF_NEW ANIMATION::CAnimationClip( *loaded.GetPointerAlways() ) );
    ApplyMeta( meta, *copy.GetPointerAlways() );
    clip = ANIMATION::TAnimationClipPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAuthoredClips::LoadFolder( const CORE::CString& vfsFolder, TClipVector& clips, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    clips.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfsFolder.IsNULLOrEmpty() || !vfs.DirExists( vfsFolder ) )
        return;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, vfsFolder, false, true, "*" + ClipSuffix, GUCEF_UINT32MAX );
    CORE::CString::StringSet names;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString name = CVfsPaths::NameOf( files[ f ] );
        if ( name.EndsWith( ClipSuffix ) )
            names.insert( name );
    }
    for ( CORE::CString::StringSet::const_iterator n=names.begin(); n!=names.end(); ++n )
    {
        if ( clips.size() >= MaxClips )
        {
            problems.push_back( vfsFolder + " holds more than " + CORE::UInt32ToString( MaxClips ) + " clips: the others are left out" );
            break;
        }
        SClip entry;
        entry.path = CVfsPaths::Join( vfsFolder, (*n) );
        CORE::CString problem;
        if ( LoadClip( entry.path, entry.clip, problem ) )
            clips.push_back( entry );
        else
            problems.push_back( entry.path + ": " + problem );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CAuthoredClips::AddToScene( CAssetScene& scene                    ,
                            const CORE::CString& intermediateDir  ,
                            const CORE::CString& assetPath        ,
                            const TBoneNameMap* boneNames         ,
                            CConversionReport& report             )
{GUCEF_TRACE;

    TClipVector clips;
    CORE::CString::StringVector problems;
    LoadFolder( GetFolder( intermediateDir, assetPath ), clips, problems );
    for ( size_t p=0; p<problems.size(); ++p )
        report.AddWarning( ClipSource, assetPath, "an authored clip is not used: " + problems[ p ] );
    if ( clips.empty() )
        return 0;

    TSkeletonVector skeletons;
    BuildSkeletons( scene, skeletons );
    if ( skeletons.empty() )
    {
        report.AddWarning( ClipSource, assetPath, "the asset has " + CORE::UInt32ToString( (UInt32) clips.size() ) + " authored clip(s) and no skeleton: they are not used" );
        return 0;
    }

    ANIMATION::CAnimationBindingCache bindings( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
    UInt32 added = 0;
    CORE::CString::StringSet taken;
    for ( size_t c=0; c<clips.size(); ++c )
    {
        const ANIMATION::CAnimationClip& source = *clips[ c ].clip.GetPointerAlways();
        const ANIMATION::CAnimationClipInfo& info = source.GetInfo();
        const CORE::CString fileName = CVfsPaths::NameOf( clips[ c ].path );
        CORE::CString name = info.name.IsNULLOrEmpty() ? CVfsPaths::StemOf( fileName ) : info.name;
        for ( UInt32 n=2; taken.end() != taken.find( name ); ++n )
            name = ( info.name.IsNULLOrEmpty() ? CVfsPaths::StemOf( fileName ) : info.name ) + "_" + CORE::UInt32ToString( n );
        if ( ANIMATION::ANIMATIONADDITIVEKIND_NONE != info.additiveKind )
        {
            report.AddWarning( ClipSource, name, "an additive clip has no form in the runtime files: " + fileName + " is not used" );
            continue;
        }
        const bool roleSpace = ANIMATION::ANIMATIONCLIPSPACE_ROLE == info.space;

        CAssetAnimation animation;
        animation.name = name;
        animation.loop = info.loop;
        animation.sampled = true;
        CAssetClipBuilder::ReadEvents( source, animation );
        GUCEF::set< UInt32 > joints;       // of the skeletons the clip moves
        for ( size_t s=0; s<skeletons.size(); ++s )
        {
            const SSkeleton& skeleton = skeletons[ s ];
            const ANIMATION::TSkeletonDefinitionPtr definition( skeleton.definition );
            ANIMATION::TClipBindingPtr binding;
            GUCEF::vector< bool > driven;
            if ( roleSpace )
            {
                ANIMATION::CRigMapping found;
                if ( !FindMapping( intermediateDir, assetPath, *skeleton.definition.GetPointerAlways(), info.profileId, found ) )
                    continue;
                const ANIMATION::TRigMappingPtr mapping( CORE::CTSharedPtr< ANIMATION::CRigMapping, MT::CMutex >( GUCEF_NEW ANIMATION::CRigMapping( found ) ) );
                if ( !bindings.ObtainClipBinding( clips[ c ].clip, definition, mapping, binding ) )
                    continue;
                // the bones of the roles of the profile are those the clip drives
                driven.assign( skeleton.joints.size(), false );
                const ANIMATION::CRigMapping::SBinding* roles = found.FindBinding( info.profileId );
                for ( ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator r=roles->roles.begin(); r!=roles->roles.end(); ++r )
                {
                    const Int32 bone = skeleton.definition->FindBone( (*r).second );
                    if ( bone >= 0 )
                        driven[ bone ] = true;
                }
                for ( ANIMATION::CRigMapping::TChainMap::const_iterator h=roles->chains.begin(); h!=roles->chains.end(); ++h )
                {
                    for ( size_t i=0; i<(*h).second.size(); ++i )
                    {
                        const Int32 bone = skeleton.definition->FindBone( (*h).second[ i ] );
                        if ( bone >= 0 )
                            driven[ bone ] = true;
                    }
                }
            }
            else
            {
                TMutableClipPtr named( GUCEF_NEW ANIMATION::CAnimationClip() );
                if ( 0 == NameTracks( source, skeleton, boneNames, *named.GetPointerAlways(), driven ) )
                    continue;
                if ( !bindings.ObtainClipBinding( ANIMATION::TAnimationClipPtr( named ), definition, ANIMATION::TRigMappingPtr(), binding ) )
                    continue;
            }

            // root motion that goes into the files moves the root bones; a bone that rests away from its binding pose is held where the clip has it
            GUCEF::vector< bool > wanted( driven );
            for ( UInt32 b=0; b<(UInt32) wanted.size(); ++b )
            {
                if ( MovesTheRoot( source ) && skeleton.definition->GetBone( b ).parent < 0 )
                    wanted[ b ] = true;
                if ( RestsAwayFromBind( scene, skeleton, b ) )
                    wanted[ b ] = true;
            }
            if ( Sample( binding, skeleton, wanted, animation ) )
                for ( size_t j=0; j<skeleton.joints.size(); ++j )
                    joints.insert( skeleton.joints[ j ].node );
        }
        if ( animation.channels.empty() )
        {
            report.AddWarning( ClipSource, name, "the clip of " + fileName + " moves no bone of the skeleton" +
                               ( roleSpace ? " (no rig mapping binds the profile " + info.profileId + ")" : CORE::CString::Empty ) + ": it is not used" );
            continue;
        }

        // the authored clip takes the place of an animation of the same name: that one's keys of the joints of the skeletons
        // are gone, its keys of other nodes and of morph targets go on playing under the name
        size_t place = scene.m_animations.size();
        for ( size_t a=0; a<scene.m_animations.size(); )
        {
            if ( scene.m_animations[ a ].name != name )
            {
                ++a;
                continue;
            }
            for ( size_t h=0; h<scene.m_animations[ a ].channels.size(); ++h )
            {
                const CAssetAnimationChannel& channel = scene.m_animations[ a ].channels[ h ];
                if ( ANIMATIONPATH_WEIGHTS == channel.path || joints.end() == joints.find( channel.targetNode ) )
                    animation.channels.push_back( channel );
            }
            report.AddInfo( ClipSource, name, "the authored clip takes the place of the animation of the same name of the source" );
            if ( place > a )
                place = a;
            scene.m_animations.erase( scene.m_animations.begin() + a );
        }
        if ( place > scene.m_animations.size() )
            place = scene.m_animations.size();
        scene.m_animations.insert( scene.m_animations.begin() + place, animation );
        taken.insert( name );
        ++added;
        report.AddInfo( ClipSource, name, "authored clip " + fileName + " added as an animation" );
    }
    return added;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
