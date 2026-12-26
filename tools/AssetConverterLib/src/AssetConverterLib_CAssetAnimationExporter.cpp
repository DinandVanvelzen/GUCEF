/*
 *  AssetConverterLib: writes the skeletons, rig mapping proposals and animation clips of a scene into the intermediate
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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#include "gucefANIMATION_CHumanoidFootIk.h"
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#include "gucefANIMATION_CAnimationTagBuiltInData.h"
#define GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H ? */

#ifndef GUCEF_ANIMATION_CTRANSLATIONRETARGET_H
#include "gucefANIMATION_CTranslationRetarget.h"
#define GUCEF_ANIMATION_CTRANSLATIONRETARGET_H
#endif /* GUCEF_ANIMATION_CTRANSLATIONRETARGET_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#include "gucefANIMATION_CRetargeter.h"
#define GUCEF_ANIMATION_CRETARGETER_H
#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#include "gucefANIMATION_CRetargetBinding.h"
#define GUCEF_ANIMATION_CRETARGETBINDING_H
#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBAKER_H
#include "gucefANIMATION_CClipBaker.h"
#define GUCEF_ANIMATION_CCLIPBAKER_H
#endif /* GUCEF_ANIMATION_CCLIPBAKER_H ? */

#ifndef GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#include "gucefANIMATION_CGucAnimBinaryCodec.h"
#define GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#endif /* GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H ? */

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKET_H
#include "AssetConverterLib_CAssetSocket.h"
#define ASSETCONVERTERLIB_CASSETSOCKET_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#include "AssetConverterLib_CAssetClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETCLIPBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#include "AssetConverterLib_CAssetMuscleClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H
#include "AssetConverterLib_CAssetHumanoidGoals.h"
#define ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H
#endif /* ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAssetAnimationExporter.h"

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

const CORE::CString CAssetAnimationExporter::SettingsName = "animationClips";
const CORE::CString CAssetAnimationExporter::FactsName = "animation";
const CORE::CString CAssetAnimationExporter::SkeletonSuffix = ".gucskel.json";
const CORE::CString CAssetAnimationExporter::ClipFolderSuffix = ".clips";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ExporterSource = "AnimationClips";

typedef GUCEF::vector< UInt8 > TFlagVector;

/** What the clips of one skeleton of an asset are made with */
struct SSkeletonRun
{
    CAssetScene* scene;
    CConversionReport* report;
    const CAssetAnimationExporter::SSettings* settings;
    const ANIMATION::CRigProfileRegistry* profiles;
    ANIMATION::CSkeletonDefinition skeleton;
    CAssetSkeletonBuilder::TJointVector joints;
    CAssetSkeletonBuilder::TUInt32Vector skins;
    ANIMATION::CRigMapping mapping;
    bool mapped;
    CORE::CString key;                      /**< empty for the first skeleton of the asset */
    CORE::CString intermediateDir;
    CORE::CString assetPath;
    CORE::CString licenceRecordId;
    CORE::CString skeletonPath;             /**< VFS path of the skeleton file */
    CORE::CString::StringSet* clipNames;    /**< lower case, the names taken */
    CORE::CDataNode* clipFacts;
    bool writeFailed;
};

CORE::CString
RelativeTo( const CORE::CString& folder, const CORE::CString& path )
{
    CORE::CString relative;
    if ( CVfsPaths::MakeRelative( folder, CVfsPaths::Normalize( path ), relative ) )
        return relative;
    return path;
}

bool
StoreBuffer( const CORE::CString& path, const CORE::CDynamicBuffer& buffer )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( path ) );
    return vfs.StoreAsFile( path, buffer, 0, true );
}

CORE::CString
TakeName( const CORE::CString& wanted, CORE::CString::StringSet& taken )
{
    CORE::CString name = wanted;
    for ( UInt32 n=2; !taken.insert( name.Lowercase() ).second; ++n )
        name = wanted + "_" + CORE::UInt32ToString( n );
    return name;
}

/** Adds the tags that the delivered vocabulary of the profile suggests for the name of a clip; none for a profile without one */
void
SuggestClipTags( const CORE::CString& clipName, const CORE::CString& profileId, ANIMATION::CAnimationClip& clip )
{
    ANIMATION::CAnimationTagVocabulary vocabulary;
    if ( !ANIMATION::CAnimationTagBuiltInData::CreateVocabulary( profileId, vocabulary ) )
        return;
    CORE::CString::StringVector suggested;
    vocabulary.SuggestTags( clipName, suggested );
    CORE::CString::StringVector& tags = clip.GetInfo().tags;
    for ( size_t i=0; i<suggested.size(); ++i )
        if ( tags.end() == std::find( tags.begin(), tags.end(), suggested[ i ] ) )
            tags.push_back( suggested[ i ] );
}

/**
 *  Writes a clip and records its facts, which are returned; NULL when it cannot be written. A run without a skeleton path
 *  and a negative animation index leave the "skeleton" and "animation" facts out.
 */
CORE::CDataNode*
WriteClip( SSkeletonRun& run, ANIMATION::CAnimationClip& clip, const CORE::CString& wantedName, const CAssetAnimation& animation, Int32 animationIndex )
{
    const CORE::CString name = TakeName( CAssetAnimationExporter::MakeFileName( wantedName, "clip" + CORE::UInt32ToString( animationIndex < 0 ? 0 : (UInt32) animationIndex ) ), *run.clipNames );
    const CORE::CString path = CVfsPaths::Join( CVfsPaths::WithoutExtension( CVfsPaths::Join( run.intermediateDir, run.assetPath ) ) + CAssetAnimationExporter::ClipFolderSuffix,
                                                name + "." + ANIMATION::CGucAnimBinaryCodec::FileExtension );
    CORE::CDynamicBuffer buffer( 4096, true );
    CORE::CString reason;
    const ANIMATION::CGucAnimBinaryCodec codec;
    if ( !codec.WriteClipToBuffer( clip, buffer, reason ) || !StoreBuffer( path, buffer ) )
    {
        run.report->AddError( ExporterSource, path, "the clip cannot be written" + ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason ) );
        run.writeFailed = true;
        return GUCEF_NULL;
    }

    const ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    const bool roleSpace = ANIMATION::ANIMATIONCLIPSPACE_ROLE == info.space;
    CORE::CString::StringVector references;
    if ( !roleSpace && !run.skeletonPath.IsNULLOrEmpty() )
        references.push_back( run.skeletonPath );
    run.report->AddOutputFile( path, references );

    CORE::CDataNode* facts = run.clipFacts->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "file", RelativeTo( run.intermediateDir, path ) );
    facts->SetAttribute( "name", info.name );
    if ( animationIndex >= 0 )
        facts->SetAttribute( "animation", (UInt32) animationIndex );
    if ( !animation.sourceTake.IsNULLOrEmpty() )
        facts->SetAttribute( "take", animation.sourceTake );
    facts->SetAttribute( "space", CORE::CString( roleSpace ? "role" : "skeleton" ) );
    if ( roleSpace )
        facts->SetAttribute( "profile", info.profileId );
    if ( !run.skeletonPath.IsNULLOrEmpty() )
        facts->SetAttribute( "skeleton", RelativeTo( run.intermediateDir, run.skeletonPath ) );
    facts->SetAttribute( "lengthS", info.duration );
    facts->SetAttribute( "frameRate", info.frameRate );
    facts->SetAttribute( "loop", info.loop );
    facts->SetAttribute( "additive", CORE::CString( "none" ) );
    facts->SetAttribute( "rootMotion", CAssetRootMotionExtractor::Describe( clip.GetRootMotion() ) );
    facts->SetAttribute( "tracks", clip.GetTrackCount() );
    if ( clip.GetEvents().GetEventCount() > 0 )
        facts->SetAttribute( "events", clip.GetEvents().GetEventCount() );
    if ( clip.GetSyncMarkers().GetMarkerCount() > 0 )
        facts->SetAttribute( "syncMarkers", clip.GetSyncMarkers().GetMarkerCount() );
    if ( !info.tags.empty() )
        facts->SetValuesOfChildByName( "tags", info.tags );
    return facts;
}

void
SetProvenance( const SSkeletonRun& run, const CAssetAnimation& animation, const CORE::CString& takeName, ANIMATION::CAnimationClip& clip )
{
    ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    const CORE::CString take = animation.sourceTake.IsNULLOrEmpty() ? takeName : animation.sourceTake;
    const CORE::CString& packId = run.scene->m_provenance.packId;
    info.licence = run.licenceRecordId;
    info.source = ( packId.IsNULLOrEmpty() ? run.assetPath : packId + "/" + run.assetPath ) + "#" + take;
    CORE::CDataNode* provenance = clip.GetExtras().FindOrAddChild( "provenance", GUCEF_DATATYPE_OBJECT );
    provenance->SetAttribute( "pack", packId );
    provenance->SetAttribute( "asset", run.assetPath );
    provenance->SetAttribute( "take", take );
    provenance->SetAttribute( "converterVersion", CAssetConverterGlobal::GetConverterVersion() );
}

/**
 *  Records in the extras of a skeleton space clip the skeleton it was made for (the member "sourceSkeleton", the path
 *  of the skeleton file) and, when the rig facts "clipRetargetSources" name a retarget source of that skeleton for the
 *  take, the member "retargetSource". A clip played on another skeleton gets the translation retarget modes of that
 *  skeleton applied, see CTranslationRetarget.
 */
void
SetSourceSkeleton( const SSkeletonRun& run, const CAssetAnimation& animation, const CORE::CString& takeName, ANIMATION::CAnimationClip& clip )
{GUCEF_TRACE;

    if ( run.skeletonPath.IsNULLOrEmpty() )
        return;
    clip.GetExtras().SetAttribute( ANIMATION::CTranslationRetarget::SourceSkeletonMember, run.skeletonPath );

    const CORE::CDataNode* sources = run.scene->m_rig.FindChild( "clipRetargetSources" );
    if ( GUCEF_NULL == sources )
        return;
    const CORE::CString take = animation.sourceTake.IsNULLOrEmpty() ? takeName : animation.sourceTake;
    const CORE::CString source = sources->GetAttributeValue( take ).AsString();
    if ( !source.IsNULLOrEmpty() && GUCEF_NULL != run.skeleton.FindRetargetSource( source ) )
        clip.GetExtras().SetAttribute( ANIMATION::CTranslationRetarget::RetargetSourceMember, source );
}

/** Per bone whether the animation has keys for its joint */
void
FindAnimatedBones( const SSkeletonRun& run, const CAssetAnimation& animation, TFlagVector& animated )
{
    GUCEF::set< UInt32 > nodes;
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( ANIMATIONPATH_WEIGHTS != animation.channels[ c ].path && !animation.channels[ c ].times.empty() )
            nodes.insert( animation.channels[ c ].targetNode );
    animated.assign( run.joints.size(), 0 );
    for ( size_t b=0; b<run.joints.size(); ++b )
        animated[ b ] = nodes.end() != nodes.find( run.joints[ b ].node ) ? 1 : 0;
}

void
GetBonesOfBinding( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CRigMapping::SBinding& binding, GUCEF::vector< UInt32 >& bones )
{
    bones.clear();
    for ( ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator r = binding.roles.begin(); r != binding.roles.end(); ++r )
    {
        const Int32 bone = skeleton.FindBone( (*r).second );
        if ( bone >= 0 )
            bones.push_back( (UInt32) bone );
    }
    for ( ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.begin(); c != binding.chains.end(); ++c )
    {
        for ( size_t i=0; i<(*c).second.size(); ++i )
        {
            const Int32 bone = skeleton.FindBone( (*c).second[ i ] );
            if ( bone >= 0 )
                bones.push_back( (UInt32) bone );
        }
    }
}

/** Whether the animation moves one of the bones, directly or through a bone above it */
bool
Moves( const ANIMATION::CSkeletonDefinition& skeleton, const GUCEF::vector< UInt32 >& bones, const TFlagVector& animated )
{
    for ( size_t i=0; i<bones.size(); ++i )
        for ( Int32 b = (Int32) bones[ i ]; b >= 0; b = skeleton.GetBone( (UInt32) b ).parent )
            if ( 0 != animated[ b ] )
                return true;
    return false;
}

/** The role space clips of one animation; the number written */
UInt32
WriteRoleClips( SSkeletonRun& run, const ANIMATION::CAnimationClip& skeletonClip, const CORE::CString& name, const CAssetAnimation& animation, UInt32 animationIndex )
{
    TFlagVector animated;
    FindAnimatedBones( run, animation, animated );
    const ANIMATION::CRetargeter retargeter( *run.profiles );
    const ANIMATION::CRetargeter::SAxes axes = ANIMATION::CRetargeter::FindAxes( run.skeleton );
    TFlagVector covered( run.joints.size(), 0 );
    ANIMATION::CRootMotionTrack primaryMotion;
    UInt32 written = 0;
    for ( size_t b=0; b<run.mapping.bindings.size(); ++b )
    {
        const ANIMATION::CRigMapping::SBinding& binding = run.mapping.bindings[ b ];
        GUCEF::vector< UInt32 > bones;
        GetBonesOfBinding( run.skeleton, binding, bones );
        const bool scalarsOnly = 0 == b && !Moves( run.skeleton, bones, animated );
        if ( scalarsOnly )
            return 0;                       // the animation moves nothing the mapping covers: it stays with the skeleton
        if ( b > 0 && !Moves( run.skeleton, bones, animated ) )
            continue;

        ANIMATION::TRigProfilePtr profile;
        ANIMATION::CRetargetBinding retarget;
        ANIMATION::CAnimationClip roleClip;
        if ( !run.profiles->TryGetProfile( binding.profileId, profile ) ||
             !retargeter.Bind( binding.profileId, run.skeleton, run.mapping, retarget, &axes ) ||
             !retargeter.ToRoleSpace( skeletonClip, run.skeleton, run.mapping, binding.profileId, roleClip, skeletonClip.GetInfo().frameRate, &axes ) )
        {
            run.report->AddWarning( ExporterSource, name, "the clip cannot be converted into the role space of the profile \"" + binding.profileId + "\"" );
            if ( 0 == b )
                return 0;
            continue;
        }
        for ( size_t i=0; i<bones.size(); ++i )
            covered[ bones[ i ] ] = 1;
        if ( 0 == b )
        {
            if ( CAssetRootMotionExtractor::Extract( skeletonClip, run.skeleton, run.mapping, *profile, retarget, run.settings->rootMotion, roleClip ) )
                primaryMotion = roleClip.GetRootMotion();
        }
        else
        if ( !primaryMotion.IsEmpty() && !CAssetRootMotionExtractor::RemoveYaw( primaryMotion, *profile, roleClip ) )
        {
            run.report->AddWarning( ExporterSource, name, "the split off yaw cannot be removed from the clip of the profile \"" + binding.profileId + "\"" );
        }

        ANIMATION::CClipBaker::SSettings bake;
        bake.reduceKeys = run.settings->reduceKeys;
        ANIMATION::CAnimationClip baked;
        CORE::CString reason;
        if ( !ANIMATION::CClipBaker().Bake( roleClip, baked, bake, &reason ) )
        {
            run.report->AddWarning( ExporterSource, name, "the clip cannot be baked: " + reason );
            if ( 0 == b )
                return 0;
            continue;
        }
        const CORE::CString clipName = 0 == b ? name : name + "." + binding.profileId;
        baked.GetInfo().name = clipName;
        CAssetClipBuilder::AddExtras( animation, baked );
        // from the name of the take: the suffixes of skeleton and profile say nothing about the motion
        SuggestClipTags( CAssetClipBuilder::GetClipName( animation, animationIndex ), binding.profileId, baked );
        if ( GUCEF_NULL != WriteClip( run, baked, clipName, animation, (Int32) animationIndex ) )
            ++written;
    }

    UInt32 lost = 0;
    for ( size_t i=0; i<animated.size(); ++i )
        if ( 0 != animated[ i ] && 0 == covered[ i ] )
            ++lost;
    if ( written > 0 && lost > 0 )
        run.report->AddApproximation( ExporterSource, name, CORE::UInt32ToString( lost ) + " animated bone(s) without a role in the mapping are not in the role space clip" );
    return written;
}

/**
 *  Writes the sockets of the scene that hang below a joint of the skeleton of the run as an ANIMATION::CSocketSet next to
 *  the skeleton file. A socket below a node that is no joint is expressed in the nearest ancestor joint; a socket that
 *  has no joint of this skeleton above it is not of this skeleton. Returns the number of sockets written.
 */
UInt32
WriteSockets( SSkeletonRun& run, CORE::CString& socketsPath )
{GUCEF_TRACE;

    const CAssetScene& scene = *run.scene;
    if ( scene.m_sockets.empty() )
        return 0;

    ANIMATION::CSocketSet set;
    set.id = run.skeleton.GetId();
    for ( size_t s=0; s<scene.m_sockets.size(); ++s )
    {
        const CAssetSocket& source = scene.m_sockets[ s ];
        MATH::TFloat32Transform3D offset = source.GetTransform();
        Int32 bone = -1;
        Int32 node = source.node < scene.m_nodes.size() ? (Int32) source.node : -1;
        for ( size_t guard=0; node >= 0 && guard <= scene.m_nodes.size(); ++guard )
        {
            for ( size_t j=0; j<run.joints.size(); ++j )
                if ( run.joints[ j ].node == (UInt32) node )
                    bone = (Int32) j;
            if ( bone >= 0 )
                break;
            offset = MATH::TFloat32Transform3D::Combine( scene.m_nodes[ node ].transform, offset );
            node = scene.m_nodes[ node ].parent;
        }
        if ( bone < 0 || (UInt32) bone >= run.skeleton.GetBoneCount() )
            continue;

        ANIMATION::CSocketSet::SSocket socket;
        socket.name = source.name;
        socket.bone = run.skeleton.GetBone( (UInt32) bone ).name;
        socket.offset = offset;
        set.SetSocket( socket );
    }
    if ( set.sockets.empty() )
        return 0;

    socketsPath = CVfsPaths::WithoutExtension( CVfsPaths::WithoutExtension( run.skeletonPath ) ) + "." + ANIMATION::CAnimationJsonCodec::SocketSetFileExtension;
    const ANIMATION::CAnimationJsonCodec codec;
    CORE::CDynamicBuffer buffer( 1024, true );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec.WriteSocketSet( set, access ) || !StoreBuffer( socketsPath, buffer ) )
    {
        run.report->AddError( ExporterSource, socketsPath, "the socket set cannot be written" );
        run.writeFailed = true;
        socketsPath = CORE::CString::Empty;
        return 0;
    }
    CORE::CString::StringVector references;
    references.push_back( run.skeletonPath );
    run.report->AddOutputFile( socketsPath, references );
    return (UInt32) set.sockets.size();
}

void
WriteClips( SSkeletonRun& run )
{
    for ( size_t a=0; a<run.scene->m_animations.size(); ++a )
    {
        const CAssetAnimation& animation = run.scene->m_animations[ a ];
        if ( !CAssetClipBuilder::AnimatesSkeleton( *run.scene, animation, run.joints, run.skins ) )
            continue;
        ANIMATION::CAnimationClip clip;
        if ( !CAssetClipBuilder::Build( *run.scene, animation, run.skeleton, run.joints, run.skins, clip, run.report ) )
            continue;
        const CORE::CString takeName = CAssetClipBuilder::GetClipName( animation, (UInt32) a );
        const CORE::CString name = run.key.IsNULLOrEmpty() ? takeName : takeName + "." + run.key;
        clip.GetInfo().name = name;
        SetProvenance( run, animation, takeName, clip );
        if ( run.mapped )
        {
            // role space clips are sampled at the rate of the source, at least the minimum
            ANIMATION::CAnimationClip sampled = clip;
            if ( sampled.GetInfo().frameRate < run.settings->minimumSampleRate )
                sampled.GetInfo().frameRate = run.settings->minimumSampleRate;
            if ( WriteRoleClips( run, sampled, name, animation, (UInt32) a ) > 0 )
                continue;
            run.report->AddInfo( ExporterSource, name, "no role space clip: the clip is exported for its skeleton" );
            // the rig is still of the profile its mapping names first
            if ( !run.mapping.bindings.empty() )
                SuggestClipTags( takeName, run.mapping.bindings[ 0 ].profileId, clip );
        }
        SetSourceSkeleton( run, animation, takeName, clip );
        WriteClip( run, clip, name, animation, (Int32) a );
    }
}

/** The role space clips of the muscle space clips of the rig facts; they need no skeleton */
void
WriteMuscleClips( SSkeletonRun& run )
{
    const CORE::CDataNode* clips = CAssetMuscleClipBuilder::FindClips( *run.scene );
    if ( GUCEF_NULL == clips || !clips->HasChildren() )
        return;
    CAssetMuscleClipBuilder builder;
    CORE::CString reason;
    if ( !builder.Bind( *run.scene, *run.profiles, reason ) )
    {
        run.report->AddWarning( ExporterSource, run.assetPath, "the muscle space clips are not converted: " + reason );
        return;
    }

    UInt32 index = 0;
    for ( CORE::CDataNode::const_iterator c = clips->ConstBegin(); c != clips->ConstEnd(); ++c, ++index )
    {
        const CORE::CDataNode& entry = *(*c);
        CORE::CString takeName = entry.GetAttributeValueOrChildValueByName( "name" ).AsString();
        if ( takeName.IsNULLOrEmpty() )
            takeName = "muscleclip" + CORE::UInt32ToString( index );

        ANIMATION::CAnimationClip clip;
        CORE::CString::StringVector scalarCurves;
        if ( !builder.Build( entry, takeName, run.settings->minimumSampleRate, clip, &scalarCurves, reason ) )
        {
            run.report->AddSkipped( ExporterSource, takeName, "no role space clip of the muscle space clip: " + reason );
            continue;
        }

        // the animation of the scene that holds the transform curves of the same clip
        CAssetAnimation source;
        source.name = takeName;
        Int32 animationIndex = -1;
        const CORE::CString animationName = entry.GetAttributeValueOrChildValueByName( "animation" ).AsString();
        for ( size_t a=0; a<run.scene->m_animations.size() && animationIndex < 0 && !animationName.IsNULLOrEmpty(); ++a )
            if ( run.scene->m_animations[ a ].name == animationName )
            {
                source = run.scene->m_animations[ a ];
                animationIndex = (Int32) a;
            }
        SetProvenance( run, source, takeName, clip );
        CAssetClipBuilder::AddEvents( source, clip, run.report );
        CAssetClipBuilder::AddExtras( source, clip );
        CAssetRootMotionExtractor::ExtractFromRoleClip( *builder.GetProfile(), builder.GetRootPlace(), run.settings->rootMotion, clip );
        const UInt32 feet = CAssetHumanoidGoals::RemoveRootMotion( builder.GetRootPlace(), clip );
        if ( feet > 0 )
            run.report->AddInfo( ExporterSource, takeName, "foot IK goals of " + CORE::UInt32ToString( feet ) + " foot/feet are carried as the scalar tracks " + ANIMATION::CHumanoidFootIk::LeftFootGoalName + " and " + ANIMATION::CHumanoidFootIk::RightFootGoalName );

        ANIMATION::CClipBaker::SSettings bake;
        bake.reduceKeys = run.settings->reduceKeys;
        ANIMATION::CAnimationClip baked;
        if ( !ANIMATION::CClipBaker().Bake( clip, baked, bake, &reason ) )
        {
            run.report->AddWarning( ExporterSource, takeName, "the clip cannot be baked: " + reason );
            continue;
        }
        baked.GetInfo().name = takeName;
        SuggestClipTags( takeName, builder.GetProfile()->id, baked );
        CORE::CDataNode* facts = WriteClip( run, baked, takeName, source, animationIndex );
        if ( GUCEF_NULL == facts )
            continue;
        facts->SetAttribute( "source", CORE::CString( "muscle" ) );
        facts->SetAttribute( "decode", CORE::CString( builder.HasAvatar() ? "avatarLimits" : "defaultLimits" ) );
        if ( builder.HasAvatar() )
            run.report->AddApproximation( ExporterSource, takeName, "muscle space clip decoded with the limits of the avatar (" + CORE::UInt32ToString( builder.GetAvatarLimitCount() ) +
                                          " muscle(s) with limits of their own) and " + ( builder.HasAvatarPose() ? "its pose" : "the body of the muscle table" ) +
                                          ": twists are not spread over the next bone, stretched limbs and translated bones are left out" );
        else
            run.report->AddApproximation( ExporterSource, takeName, "muscle space clip decoded without an avatar, with the limits and the body of the muscle table: the avatar the clip was made on may differ from them" );
        if ( !scalarCurves.empty() )
            run.report->AddInfo( ExporterSource, takeName, CORE::UInt32ToString( (UInt32) scalarCurves.size() ) + " curve(s) that turn no muscle (goals and other values) are kept as scalar curves" );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetAnimationExporter::SSettings::SSettings( void )
    : enabled( true )
    , mappingThreshold( 0.8f )
    , minimumSampleRate( 30.0f )
    , reduceKeys( true )
    , rootMotion()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetAnimationExporter::ReadSettings( const CORE::CDataNode& effectiveSettings, SSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* own = effectiveSettings.FindChild( SettingsName );
    if ( GUCEF_NULL == own )
        return;
    settings.enabled = own->GetAttributeValueOrChildValueByName( "export" ).AsBool( settings.enabled, true );
    settings.mappingThreshold = own->GetAttributeValueOrChildValueByName( "mappingThreshold" ).AsFloat32( settings.mappingThreshold, true );
    settings.minimumSampleRate = own->GetAttributeValueOrChildValueByName( "minimumSampleRate" ).AsFloat32( settings.minimumSampleRate, true );
    settings.reduceKeys = own->GetAttributeValueOrChildValueByName( "reduceKeys" ).AsBool( settings.reduceKeys, true );
    const CORE::CDataNode* rootMotion = own->FindChild( "rootMotion" );
    if ( GUCEF_NULL != rootMotion )
        CAssetRootMotionExtractor::ReadSettings( *rootMotion, settings.rootMotion );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    if ( scene.m_skins.empty() && !CAssetMuscleClipBuilder::HasClips( scene ) )
        return false;
    SSettings settings;
    ReadSettings( scene.m_settings, settings );
    return settings.enabled;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationExporter::MakeFileName( const CORE::CString& name, const CORE::CString& fallback )
{GUCEF_TRACE;

    CORE::CString result = name;
    static const char reserved[] = { '/', '\\', ':', '*', '?', '"', '<', '>', '|', '#', '\t', '\r', '\n' };
    for ( size_t i=0; i<sizeof( reserved ); ++i )
        result = result.ReplaceChar( reserved[ i ], '_' );
    result = result.Trim( true ).Trim( false );
    if ( result.Length() > 120 )
        result = result.SubstrFromRange( 0, 120 );
    if ( result.IsNULLOrEmpty() || '.' == result[ 0 ] )
        result = fallback + result;
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationExporter::Export( CAssetScene& scene                         ,
                                 const CORE::CString& intermediateDir       ,
                                 const CORE::CString& assetPath             ,
                                 const CORE::CString& licenceRecordId       ,
                                 CConversionReport& report                  )
{GUCEF_TRACE;

    SSettings settings;
    ReadSettings( scene.m_settings, settings );
    CAssetSkeletonBuilder::TSkinGroupVector groups;
    CAssetSkeletonBuilder::GroupSkins( scene, groups );
    if ( !settings.enabled || ( groups.empty() && !CAssetMuscleClipBuilder::HasClips( scene ) ) )
        return true;

    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    CORE::CString::StringVector documents;
    CRigMappingLookup::ListDocuments( intermediateDir, assetPath, documents );
    for ( size_t d=0; d<documents.size(); ++d )
        scene.AddDependency( documents[ d ] );

    CORE::CDataNode facts( FactsName, GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* skeletonFacts = facts.AddChild( "skeletons", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* clipFacts = facts.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringSet clipNames;
    CORE::CString::StringSet keys;
    bool written = true;
    bool any = false;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        SSkeletonRun run;
        run.scene = &scene;
        run.report = &report;
        run.settings = &settings;
        run.profiles = &profiles;
        run.skins = groups[ g ];
        run.mapped = false;
        run.intermediateDir = intermediateDir;
        run.assetPath = assetPath;
        run.licenceRecordId = licenceRecordId;
        run.clipNames = &clipNames;
        run.clipFacts = clipFacts;
        run.writeFailed = false;
        const CORE::CString& skinName = scene.m_skins[ run.skins[ 0 ] ].name;
        if ( g > 0 )
            run.key = TakeName( MakeFileName( skinName, "skeleton" + CORE::UInt32ToString( (UInt32) g ) ), keys );

        const CORE::CString stem = CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) );
        run.skeletonPath = stem + ( run.key.IsNULLOrEmpty() ? CORE::CString::Empty : "." + run.key ) + SkeletonSuffix;
        const CORE::CString relativeSkeleton = RelativeTo( intermediateDir, run.skeletonPath );
        const CORE::CString skeletonId = scene.m_provenance.packId.IsNULLOrEmpty() ? relativeSkeleton : scene.m_provenance.packId + "/" + relativeSkeleton;
        if ( !CAssetSkeletonBuilder::Build( scene, run.skins, skeletonId, run.skeleton, run.joints, &report ) )
            continue;

        // the skeleton file
        const ANIMATION::CAnimationJsonCodec codec;
        CORE::CDynamicBuffer buffer( 4096, true );
        CORE::CDynamicBufferAccess access( buffer );
        if ( !ANIMATION::CAnimationJsonCodec::IsAvailable() )
        {
            report.AddWarning( ExporterSource, assetPath, "the JSON codec plugin is not loaded: no skeletons and clips of skeletons are written" );
            break;
        }
        if ( !codec.WriteSkeleton( run.skeleton, access ) || !StoreBuffer( run.skeletonPath, buffer ) )
        {
            report.AddError( ExporterSource, run.skeletonPath, "the skeleton cannot be written" );
            written = false;
            continue;
        }
        report.AddOutputFile( run.skeletonPath, CORE::CString::StringVector() );
        any = true;

        CORE::CDataNode* entry = skeletonFacts->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "file", relativeSkeleton );
        entry->SetAttribute( "skin", skinName );
        entry->SetAttribute( "bones", run.skeleton.GetBoneCount() );

        // the mapping: a mapping file of the skeleton, else a proposal that is written for review
        CORE::CString mappingPath;
        CORE::CString::StringVector problems;
        run.mapped = CRigMappingLookup::FindMapping( documents, run.skeleton, profiles, run.mapping, mappingPath, problems );
        for ( size_t p=0; p<problems.size(); ++p )
            report.AddWarning( ExporterSource, skinName, problems[ p ] );
        if ( run.mapped )
        {
            entry->SetAttribute( "mapping", CORE::CString( "file" ) );
            entry->SetAttribute( "mappingFile", RelativeTo( intermediateDir, mappingPath ) );
        }
        else
        {
            if ( !documents.empty() && 1 == groups.size() && problems.empty() )
                report.AddWarning( ExporterSource, skinName, "no mapping file of the asset is of this skeleton (its skeleton hash differs): it is not used" );
            ANIMATION::CRigMappingProposal proposal;
            CORE::CString reason = "no rig profile fits the skeleton";
            Float32 confidence = 0.0f;
            if ( CRigMappingLookup::Propose( run.skeleton, profiles, proposal ) )
            {
                run.mapped = CRigMappingLookup::Accept( proposal, profiles, settings.mappingThreshold, run.mapping, confidence, reason );
                const CORE::CString proposalPath = CRigMappingLookup::GetProposalPath( intermediateDir, assetPath, run.key );
                if ( CRigMappingLookup::WriteProposal( proposalPath, proposal, run.mapped, settings.mappingThreshold ) )
                {
                    report.AddOutputFile( proposalPath, CORE::CString::StringVector() );
                    entry->SetAttribute( "proposalFile", RelativeTo( intermediateDir, proposalPath ) );
                }
                else
                {
                    report.AddError( ExporterSource, proposalPath, "the mapping proposal cannot be written" );
                    written = false;
                }
            }
            entry->SetAttribute( "mapping", CORE::CString( run.mapped ? "proposal" : "needed" ) );
            entry->SetAttribute( "confidence", confidence );
            if ( run.mapped )
                report.AddInfo( ExporterSource, skinName, "no mapping file: the proposal of the auto mapper is used, written for review" );
            else
                report.AddWarning( ExporterSource, skinName, "mapping needed: " + reason );
        }
        if ( run.mapped )
        {
            CORE::CString::StringVector profileIds;
            for ( size_t b=0; b<run.mapping.bindings.size(); ++b )
                profileIds.push_back( run.mapping.bindings[ b ].profileId );
            entry->SetValuesOfChildByName( "profiles", profileIds );
        }

        CORE::CString socketsPath;
        const UInt32 socketCount = WriteSockets( run, socketsPath );
        if ( socketCount > 0 )
        {
            entry->SetAttribute( "sockets", socketCount );
            entry->SetAttribute( "socketsFile", RelativeTo( intermediateDir, socketsPath ) );
        }

        WriteClips( run );
        written = written && !run.writeFailed;
    }
    {
        SSkeletonRun run;
        run.scene = &scene;
        run.report = &report;
        run.settings = &settings;
        run.profiles = &profiles;
        run.mapped = false;
        run.intermediateDir = intermediateDir;
        run.assetPath = assetPath;
        run.licenceRecordId = licenceRecordId;
        run.clipNames = &clipNames;
        run.clipFacts = clipFacts;
        run.writeFailed = false;
        WriteMuscleClips( run );
        written = written && !run.writeFailed;
    }
    if ( any || clipFacts->HasChildren() )
    {
        CORE::CDataNode* own = scene.m_rig.AddChild( facts );
        own->SetName( FactsName );
    }
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "AssetAnimationExporter: " << assetPath << ": " << skeletonFacts->GetNrOfDirectChildNodes() << " skeleton(s), " <<
        clipFacts->GetNrOfDirectChildNodes() << " clip(s)" );
    return written;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
