/*
 *  AssetConverterLib: the clip harvest from the packs of a store: rig templates and clip candidates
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

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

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

#ifndef GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#include "gucefANIMATION_CRigAutoMapper.h"
#define GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#endif /* GUCEF_ANIMATION_CRIGAUTOMAPPER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H
#include "gucefANIMATION_CRigTemplateCatalogue.h"
#define GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H
#endif /* GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H ? */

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

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXREADER_H
#include "AssetConverterLib_CPackIndexReader.h"
#define ASSETCONVERTERLIB_CPACKINDEXREADER_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXREADER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#include "AssetConverterLib_CPackIndexClipRecords.h"
#define ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H
#include "AssetConverterLib_CAssetRootMotionExtractor.h"
#define ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H
#endif /* ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#include "AssetConverterLib_CClipHarvester.h"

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

const CORE::CString CClipHarvester::FormatId = "gucef.rigTemplates";
const CORE::CString CClipHarvester::DecisionsFormatId = "gucef.rigTemplateDecisions";
const CORE::CString CClipHarvester::ActionAccept = "accept";
const CORE::CString CClipHarvester::ActionReject = "reject";
const CORE::CString CClipHarvester::ActionTag = "tag";
const CORE::CString CClipHarvester::ActionReset = "reset";
const CORE::CString CClipHarvester::StatePending = "pending";
const CORE::CString CClipHarvester::StateAccepted = "accepted";
const CORE::CString CClipHarvester::StateRejected = "rejected";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const NoMachineLearningFlag = "noMachineLearning";

CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

CORE::CString
HexOf( UInt64 value )
{
    static const char digits[] = "0123456789abcdef";
    char text[ 17 ];
    for ( Int32 i=15; i>=0; --i )
    {
        text[ i ] = digits[ value & 0xF ];
        value >>= 4;
    }
    text[ 16 ] = '\0';
    return CORE::CString( text );
}

UInt64
ParseHex( const CORE::CString& text )
{
    UInt64 value = 0;
    const char* c = text.C_String();
    for ( UInt32 i=0; GUCEF_NULL != c && '\0' != c[ i ] && i < 16; ++i )
    {
        const char d = c[ i ];
        UInt64 nibble = 0;
        if ( d >= '0' && d <= '9' ) nibble = (UInt64) ( d - '0' );
        else if ( d >= 'a' && d <= 'f' ) nibble = (UInt64) ( d - 'a' + 10 );
        else if ( d >= 'A' && d <= 'F' ) nibble = (UInt64) ( d - 'A' + 10 );
        else return 0;
        value = ( value << 4 ) | nibble;
    }
    return value;
}

/** FNV-1a 64 of the bytes of a text: the same in every build */
UInt64
HashText( const CORE::CString& text )
{
    UInt64 hash = 14695981039346656037ULL;
    const char* c = text.C_String();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        hash ^= (UInt64) (UInt8) c[ i ];
        hash *= 1099511628211ULL;
    }
    return hash;
}

bool
LoadBuffer( const CORE::CString& vfsPath, CORE::CDynamicBuffer& buffer )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return vfs.FileExists( vfsPath ) && vfs.LoadFile( buffer, vfsPath, "rb" ) && buffer.GetDataSize() > 0;
}

bool
LoadSkeleton( const CORE::CString& vfsPath, ANIMATION::CSkeletonDefinition& skeleton )
{
    CORE::CDynamicBuffer buffer;
    if ( !LoadBuffer( vfsPath, buffer ) )
        return false;
    CORE::CDynamicBufferAccess access( buffer );
    const ANIMATION::CAnimationJsonCodec codec;
    return codec.ReadSkeleton( access, skeleton );
}

bool
LoadClip( const CORE::CString& vfsPath, ANIMATION::CAnimationClip& clip, CORE::CString& reason )
{
    CORE::CDynamicBuffer buffer;
    if ( !LoadBuffer( vfsPath, buffer ) )
    {
        reason = "the file cannot be read";
        return false;
    }
    const ANIMATION::CGucAnimBinaryCodec codec;
    return codec.ReadClipFromMemory( buffer.GetConstBufferPtr(), buffer.GetDataSize(), clip, reason );
}

void
SetLicence( CORE::CDataNode& node, const CClipHarvester::SPack& pack )
{
    CORE::CDataNode* licence = node.AddChild( "licence", GUCEF_DATATYPE_OBJECT );
    licence->SetAttribute( "id", pack.licenceId );
    licence->SetAttribute( "name", pack.licenceName );
    licence->SetAttribute( "class", pack.licenceClass );
    licence->SetValuesOfChildByName( "restrictions", pack.restrictions );
}

bool
HasNoMachineLearning( const CORE::CDataNode& licence )
{
    CORE::CString::StringVector restrictions;
    licence.GetValuesOfChildByName( "restrictions", restrictions );
    return restrictions.end() != std::find( restrictions.begin(), restrictions.end(), CORE::CString( NoMachineLearningFlag ) );
}

/** The pack of the previous document with the id, NULL when there is none */
const CORE::CDataNode*
FindPreviousPack( const CORE::CDataNode& previous, const CORE::CString& packId )
{
    const CORE::CDataNode* packs = previous.FindChild( "packs" );
    if ( GUCEF_NULL == packs )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator p = packs->ConstBegin(); p != packs->ConstEnd(); ++p )
        if ( TextOf( *(*p), "packId" ) == packId )
            return *p;
    return GUCEF_NULL;
}

/** Reads the clips of a pack from its pack index into the cache entry of the pack: per skeleton a member with its clips */
bool
ReadPack( const CClipHarvester::SPack& pack, CORE::CDataNode& entry, CIPackIndexObserver* observer, CClipHarvester::SHarvestResult& result )
{
    const CORE::CString folder = CVfsPaths::FolderOf( pack.indexPath );
    CPackIndexReader reader;
    CPackIndexDocument document;
    if ( CPackIndexReader::RESULT_OK != reader.Read( folder, document ) )
    {
        result.problems.push_back( "pack " + pack.packId + ": the pack index cannot be read: " + reader.GetMessage() );
        return false;
    }
    CORE::CDataNode* members = entry.FindOrAddChild( "members", GUCEF_DATATYPE_ARRAY );
    typedef GUCEF::map< CORE::CString, CORE::CDataNode* > TMemberMap;
    TMemberMap bySkeleton;
    for ( size_t r=0; r<document.resources.size(); ++r )
    {
        if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
            return false;
        const CPackIndexResource& resource = document.resources[ r ];
        if ( !CPackIndexClipRecords::IsClip( resource ) )
            continue;
        CPackIndexResource::TValueMap::const_iterator stat = resource.stats.find( "skeleton" );
        const CORE::CString skeleton = stat != resource.stats.end() ? (*stat).second.AsString() : CORE::CString::Empty;
        if ( skeleton.IsNULLOrEmpty() )
            continue;           // a clip decoded from muscle space has no skeleton: it belongs to no rig template
        CORE::CDataNode*& member = bySkeleton[ skeleton ];
        if ( GUCEF_NULL == member )
        {
            member = members->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            const CORE::CString source = CPackIndexClipRecords::GetSourcePath( resource );
            member->SetAttribute( "resource", source );
            member->SetAttribute( "skeleton", skeleton );
            const CPackIndexResource* model = document.FindResourceByPath( source );
            const CORE::CString modelPath = GUCEF_NULL != model ? model->outputs.intermediate.path : CORE::CString::Empty;
            member->SetAttribute( "model", modelPath.IsNULLOrEmpty() ? source : modelPath );
            member->AddChild( "clips", GUCEF_DATATYPE_ARRAY );
        }
        ANIMATION::CAnimationClip clip;
        CORE::CString reason;
        if ( !LoadClip( CVfsPaths::Join( folder, resource.path ), clip, reason ) )
        {
            ++result.clipsFailed;
            result.problems.push_back( "pack " + pack.packId + ": the clip " + resource.path + " cannot be read: " + reason );
            continue;
        }
        ANIMATION::CRigTemplateCatalogue::SClip described;
        described.name = resource.title.IsNULLOrEmpty() ? clip.GetInfo().name : resource.title;
        ANIMATION::CRigTemplateCatalogue::DescribeClip( clip, described );
        CORE::CDataNode* entryClip = member->FindChild( "clips" )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entryClip->SetAttribute( "name", described.name );
        entryClip->SetAttribute( "file", resource.path );
        entryClip->SetAttribute( "space", CORE::CString( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space ? "role" : "skeleton" ) );
        entryClip->SetAttribute( "profile", clip.GetInfo().profileId );
        entryClip->SetAttribute( "duration", described.duration );
        entryClip->SetAttribute( "loop", described.loop );
        entryClip->SetAttribute( "rootMotion", described.rootMotion );
        entryClip->SetAttribute( "hash", HexOf( described.contentHash ) );
        if ( !resource.tags.empty() )
            entryClip->SetValuesOfChildByName( "tags", resource.tags );
    }
    return true;
}

struct SMemberRef
{
    UInt32 pack;
    const CORE::CDataNode* member;
};

struct SClipRef
{
    UInt32 member;
    const CORE::CDataNode* clip;
};

void
AddSource( CORE::CDataNode& sources, const CClipHarvester::SPack& pack, const CORE::CDataNode& packEntry, const CORE::CDataNode& member, const CORE::CDataNode& clip )
{
    const CORE::CString folder = CVfsPaths::FolderOf( pack.indexPath );
    CORE::CDataNode* source = sources.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    source->SetAttribute( "packId", pack.packId );
    source->SetAttribute( "packTitle", pack.title );
    source->SetAttribute( "resource", TextOf( member, "resource" ) );
    source->SetAttribute( "model", CVfsPaths::Join( folder, TextOf( member, "model" ) ) );
    source->SetAttribute( "skeleton", CVfsPaths::Join( folder, TextOf( member, "skeleton" ) ) );
    source->SetAttribute( "intermediateFolder", folder );
    source->SetAttribute( "clip", CVfsPaths::Join( folder, TextOf( clip, "file" ) ) );
    source->SetAttribute( "name", TextOf( clip, "name" ) );
    source->SetAttribute( "space", TextOf( clip, "space" ) );
    source->SetAttribute( "profile", TextOf( clip, "profile" ) );
    const CORE::CDataNode* licence = packEntry.FindChild( "licence" );
    if ( GUCEF_NULL != licence )
    {
        source->AddChild( *licence );
        source->SetAttribute( "noMachineLearning", HasNoMachineLearning( *licence ) );
    }
}

/** The candidate and the template of an id in the document, NULL when there is none */
const CORE::CDataNode*
FindCandidate( const CORE::CDataNode& document, const CORE::CString& candidateId, const CORE::CString& templateId, const CORE::CDataNode** templateNode )
{
    const CORE::CDataNode* templates = document.FindChild( "templates" );
    if ( GUCEF_NULL == templates )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator t = templates->ConstBegin(); t != templates->ConstEnd(); ++t )
    {
        if ( !templateId.IsNULLOrEmpty() && TextOf( *(*t), "id" ) != templateId )
            continue;
        const CORE::CDataNode* candidates = (*t)->FindChild( "candidates" );
        if ( GUCEF_NULL == candidates )
            continue;
        for ( CORE::CDataNode::const_iterator c = candidates->ConstBegin(); c != candidates->ConstEnd(); ++c )
        {
            if ( TextOf( *(*c), "id" ) == candidateId )
            {
                if ( GUCEF_NULL != templateNode )
                    *templateNode = *t;
                return *c;
            }
        }
    }
    return GUCEF_NULL;
}

/** The folder of a clip of the library below the clips folder: "<profile>/<tag path>", each part safe as a file name */
CORE::CString
MakeLibraryFolder( const CORE::CString& clipsFolder, const CORE::CString& profileId, const CORE::CString& tag )
{
    CORE::CString path = CAssetAnimationExporter::MakeFileName( profileId, "custom" );
    CORE::CString rest = tag;
    if ( rest.IsNULLOrEmpty() )
        rest = "untagged";
    else
    if ( rest.StartsWith( profileId + "/" ) )
        rest = rest.CutChars( profileId.Length() + 1, true, 0 );
    const CORE::CString::StringVector parts = rest.ParseElements( '/', false );
    for ( size_t i=0; i<parts.size(); ++i )
        if ( "." != parts[ i ] && ".." != parts[ i ] )
            path = path + "/" + CAssetAnimationExporter::MakeFileName( parts[ i ], "tag" );
    return CVfsPaths::Join( clipsFolder, path );
}

/** The mapping of the skeleton of a source: its mapping file, else the proposal of the auto mapper when it is sure enough */
bool
FindMappingOfSource( const CORE::CDataNode& source, const ANIMATION::CSkeletonDefinition& skeleton, Float32 threshold, ANIMATION::CRigMapping& mapping, CORE::CString& how, CORE::CString& problem )
{
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    CORE::CString::StringVector documents;
    CRigMappingLookup::ListDocuments( TextOf( source, "intermediateFolder" ), TextOf( source, "resource" ), documents );
    CORE::CString path;
    CORE::CString::StringVector problems;
    if ( CRigMappingLookup::FindMapping( documents, skeleton, profiles, mapping, path, problems ) )
    {
        how = "the mapping file " + path;
        return true;
    }
    ANIMATION::CRigMappingProposal proposal;
    if ( !CRigMappingLookup::Propose( skeleton, profiles, proposal ) )
    {
        problem = "no rig profile fits the skeleton of the source: map the rig in Rigging first";
        return false;
    }
    Float32 confidence = 0.0f;
    CORE::CString reason;
    if ( !CRigMappingLookup::Accept( proposal, profiles, threshold, mapping, confidence, reason ) )
    {
        problem = "the rig of the source needs a mapping (" + reason + "): map it in Rigging, or accept with a lower mapping threshold";
        return false;
    }
    how = "the proposal of the auto mapper (confidence " + CORE::ToString( confidence ) + ")";
    return true;
}

/** The role space clip of a source: the clip itself when it is one, else baked from its skeleton with the mapping */
bool
MakeRoleClip( const CORE::CDataNode& source, Float32 threshold, ANIMATION::CAnimationClip& roleClip, CORE::CString& how, CORE::CString& problem )
{
    ANIMATION::CAnimationClip clip;
    CORE::CString reason;
    const CORE::CString clipPath = TextOf( source, "clip" );
    if ( !LoadClip( clipPath, clip, reason ) )
    {
        problem = "the clip " + clipPath + " cannot be read: " + reason;
        return false;
    }
    if ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space )
    {
        roleClip = clip;
        how = "a role space clip of the conversion";
        return true;
    }
    ANIMATION::CSkeletonDefinition skeleton;
    if ( !LoadSkeleton( TextOf( source, "skeleton" ), skeleton ) )
    {
        problem = "the skeleton " + TextOf( source, "skeleton" ) + " of the clip cannot be read";
        return false;
    }
    ANIMATION::CRigMapping mapping;
    if ( !FindMappingOfSource( source, skeleton, threshold, mapping, how, problem ) )
        return false;
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    const ANIMATION::CRetargeter retargeter( profiles );
    const ANIMATION::CRetargeter::SAxes axes = ANIMATION::CRetargeter::FindAxes( skeleton );
    const CORE::CString profileId = mapping.bindings.empty() ? CORE::CString::Empty : mapping.bindings[ 0 ].profileId;
    ANIMATION::TRigProfilePtr profile;
    ANIMATION::CRetargetBinding binding;
    ANIMATION::CAnimationClip sampled = clip;
    if ( sampled.GetInfo().frameRate < 30.0f )
        sampled.GetInfo().frameRate = 30.0f;
    ANIMATION::CAnimationClip converted;
    if ( !profiles.TryGetProfile( profileId, profile ) || !retargeter.Bind( profileId, skeleton, mapping, binding, &axes ) ||
         !retargeter.ToRoleSpace( sampled, skeleton, mapping, profileId, converted, sampled.GetInfo().frameRate, &axes ) )
    {
        problem = "the clip cannot be converted into the role space of the profile \"" + profileId + "\"";
        return false;
    }
    CAssetRootMotionExtractor::Extract( sampled, skeleton, mapping, *profile, binding, CAssetRootMotionExtractor::SSettings(), converted );
    if ( !ANIMATION::CClipBaker().Bake( converted, roleClip, &reason ) )
    {
        problem = "the clip cannot be baked: " + reason;
        return false;
    }
    how = "baked to role space with " + how;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipHarvester::SPack::SPack( void )
    : packId()
    , title()
    , indexPath()
    , generation()
    , licenceId()
    , licenceName()
    , licenceClass()
    , restrictions()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClipHarvester::SHarvestResult::SHarvestResult( void )
    : packs( 0 )
    , packsRead( 0 )
    , packsReused( 0 )
    , packsFailed( 0 )
    , packsWithoutClips( 0 )
    , members( 0 )
    , templates( 0 )
    , candidates( 0 )
    , clips( 0 )
    , clipsFailed( 0 )
    , cancelled( false )
    , problems()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CClipHarvester::SHarvestResult::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "packs", packs );
    node.SetAttribute( "packsRead", packsRead );
    node.SetAttribute( "packsReused", packsReused );
    node.SetAttribute( "packsFailed", packsFailed );
    node.SetAttribute( "packsWithoutClips", packsWithoutClips );
    node.SetAttribute( "members", members );
    node.SetAttribute( "templates", templates );
    node.SetAttribute( "candidates", candidates );
    node.SetAttribute( "clips", clips );
    node.SetAttribute( "clipsFailed", clipsFailed );
    node.SetAttribute( "cancelled", cancelled );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipHarvester::SHarvestResult::ToSummaryText( void ) const
{GUCEF_TRACE;

    return CORE::ToString( templates ) + " rig templates with " + CORE::ToString( candidates ) + " clip candidates from " + CORE::ToString( clips ) +
           " clips of " + CORE::ToString( members ) + " skeletons in " + CORE::ToString( packs ) + " packs (" + CORE::ToString( packsRead ) + " read, " +
           CORE::ToString( packsReused ) + " unchanged, " + CORE::ToString( packsFailed ) + " failed)";
}

/*-------------------------------------------------------------------------*/

CClipHarvester::SDecision::SDecision( void )
    : action()
    , candidateId()
    , templateId()
    , source( -1 )
    , tags()
    , name()
    , mappingThreshold( 0.8f )
    , principal()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClipHarvester::SDecisionResult::SDecisionResult( void )
    : state( StatePending )
    , clipPath()
    , profileId()
    , tags()
    , sourceClip()
    , message()
    , applied( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CClipHarvester::SDecisionResult::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "state", state );
    node.SetAttribute( "clip", clipPath );
    node.SetAttribute( "profile", profileId );
    node.SetValuesOfChildByName( "tags", tags );
    node.SetAttribute( "sourceClip", sourceClip );
    node.SetAttribute( "summary", message );
    node.SetAttribute( "applied", applied );
}

/*-------------------------------------------------------------------------*/

CClipHarvester::CClipHarvester( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClipHarvester::~CClipHarvester()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipHarvester::MakeCandidateId( UInt64 contentHash )
{GUCEF_TRACE;

    return HexOf( contentHash );
}

/*-------------------------------------------------------------------------*/

bool
CClipHarvester::LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document )
{GUCEF_TRACE;

    document.Clear();
    if ( vfsPath.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
        return false;
    return CCanonicalJson::Load( vfsPath, document );
}

/*-------------------------------------------------------------------------*/

bool
CClipHarvester::StoreDocument( const CORE::CString& vfsPath, const CORE::CDataNode& document )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer( 4096, true );
    CCanonicalJson::ToJson( document, buffer );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    return vfs.StoreAsFileAtomically( vfsPath, buffer, true );
}

/*-------------------------------------------------------------------------*/

bool
CClipHarvester::Harvest( const TPackVector& packs                 ,
                         const CORE::CString& templatesPath       ,
                         CIPackIndexObserver* observer            ,
                         SHarvestResult& result                   )
{GUCEF_TRACE;

    result = SHarvestResult();
    result.packs = (UInt32) packs.size();
    CORE::CDataNode previous;
    const bool hasPrevious = LoadDocument( templatesPath, previous ) && FormatId == TextOf( previous, "format" ) &&
                             Version == previous.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );

    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", FormatId );
    document.SetAttribute( "version", Version );
    document.SetAttribute( "producedUtc", CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( true, true ) );
    CORE::CDataNode* packCache = document.AddChild( "packs", GUCEF_DATATYPE_ARRAY );

    // per pack the members and their clips: read for a pack that is new or of another generation, else the previous entry
    for ( size_t p=0; p<packs.size(); ++p )
    {
        if ( GUCEF_NULL != observer )
        {
            if ( observer->IsCancelRequested() )
            {
                result.cancelled = true;
                return false;
            }
            observer->OnProgress( "harvest", (UInt32) p, (UInt32) packs.size() + 1 );
        }
        const SPack& pack = packs[ p ];
        const CORE::CDataNode* old = hasPrevious ? FindPreviousPack( previous, pack.packId ) : GUCEF_NULL;
        CORE::CDataNode* entry = GUCEF_NULL;
        if ( GUCEF_NULL != old && !pack.generation.IsNULLOrEmpty() && TextOf( *old, "generation" ) == pack.generation )
        {
            entry = packCache->AddChild( *old );
            entry->DelChild( "licence" );           // the licence is that of the store now, it may have changed without a new index
            ++result.packsReused;
        }
        else
        {
            entry = packCache->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "packId", pack.packId );
            entry->SetAttribute( "generation", pack.generation );
            if ( !ReadPack( pack, *entry, observer, result ) )
            {
                if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
                {
                    result.cancelled = true;
                    return false;
                }
                ++result.packsFailed;
                entry->SetAttribute( "generation", CORE::CString::Empty );     // read again next time
            }
            else
                ++result.packsRead;
        }
        entry->SetAttribute( "title", pack.title );
        entry->SetAttribute( "indexPath", pack.indexPath );
        SetLicence( *entry, pack );
        const CORE::CDataNode* members = entry->FindChild( "members" );
        if ( GUCEF_NULL == members || 0 == members->GetNrOfDirectChildNodes() )
            ++result.packsWithoutClips;
    }

    // the catalogue of the members with their skeletons and clips
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    ANIMATION::CRigTemplateCatalogue catalogue;
    GUCEF::vector< SMemberRef > memberRefs;
    GUCEF::vector< SClipRef > clipRefs;
    UInt32 p = 0;
    for ( CORE::CDataNode::const_iterator e = packCache->ConstBegin(); e != packCache->ConstEnd(); ++e, ++p )
    {
        const CORE::CDataNode& entry = *(*e);
        const CORE::CDataNode* members = entry.FindChild( "members" );
        if ( GUCEF_NULL == members )
            continue;
        const CORE::CString folder = CVfsPaths::FolderOf( packs[ p ].indexPath );
        for ( CORE::CDataNode::const_iterator m = members->ConstBegin(); m != members->ConstEnd(); ++m )
        {
            const CORE::CDataNode& member = *(*m);
            const CORE::CDataNode* clips = member.FindChild( "clips" );
            if ( GUCEF_NULL == clips || 0 == clips->GetNrOfDirectChildNodes() )
                continue;
            ANIMATION::CSkeletonDefinition skeleton;
            const CORE::CString skeletonPath = CVfsPaths::Join( folder, TextOf( member, "skeleton" ) );
            if ( !LoadSkeleton( skeletonPath, skeleton ) )
            {
                result.problems.push_back( "pack " + packs[ p ].packId + ": the skeleton " + skeletonPath + " cannot be read" );
                continue;
            }
            const UInt32 index = catalogue.AddMember( packs[ p ].packId, TextOf( member, "skeleton" ), skeleton );
            SMemberRef ref;
            ref.pack = p;
            ref.member = &member;
            memberRefs.push_back( ref );
            for ( CORE::CDataNode::const_iterator c = clips->ConstBegin(); c != clips->ConstEnd(); ++c )
            {
                ANIMATION::CRigTemplateCatalogue::SClip clip;
                clip.name = TextOf( *(*c), "name" );
                clip.source = CORE::ToString( (UInt32) clipRefs.size() );
                clip.licence = packs[ p ].licenceId;
                clip.duration = (*c)->GetAttributeValueOrChildValueByName( "duration" ).AsFloat32( 0.0f, true );
                clip.loop = (*c)->GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true );
                clip.rootMotion = TextOf( *(*c), "rootMotion" );
                clip.contentHash = ParseHex( TextOf( *(*c), "hash" ) );
                catalogue.AddClip( index, clip );
                SClipRef clipRef;
                clipRef.member = index;
                clipRef.clip = *c;
                clipRefs.push_back( clipRef );
                ++result.clips;
            }
        }
    }
    const ANIMATION::CRigAutoMapper mapper( profiles );
    catalogue.Build( &mapper );
    result.members = catalogue.GetMemberCount();
    result.templates = catalogue.GetTemplateCount();

    // the templates with their candidates
    CORE::CString::StringVector templateIds;
    for ( UInt32 t=0; t<catalogue.GetTemplateCount(); ++t )
    {
        const ANIMATION::CRigTemplateCatalogue::STemplate& entry = catalogue.GetTemplate( t );
        templateIds.push_back( "t" + HexOf( HashText( catalogue.GetMember( entry.members[ 0 ] ).signature.GetTopology() ) ) );
    }
    CORE::CDataNode* templates = document.AddChild( "templates", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 t=0; t<catalogue.GetTemplateCount(); ++t )
    {
        const ANIMATION::CRigTemplateCatalogue::STemplate& entry = catalogue.GetTemplate( t );
        CORE::CDataNode* node = templates->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", templateIds[ t ] );
        node->SetAttribute( "profile", entry.profileId );
        node->SetAttribute( "profileFit", entry.profileFit );
        node->SetAttribute( "customProfileSeed", entry.customProfileSeed );
        const ANIMATION::CRigTemplateCatalogue::SMember& representative = catalogue.GetMember( entry.representative );
        node->SetAttribute( "bones", representative.skeleton.GetBoneCount() );

        CORE::CDataNode* members = node->AddChild( "members", GUCEF_DATATYPE_ARRAY );
        for ( size_t m=0; m<entry.members.size(); ++m )
        {
            const SMemberRef& ref = memberRefs[ entry.members[ m ] ];
            const SPack& pack = packs[ ref.pack ];
            const CORE::CString folder = CVfsPaths::FolderOf( pack.indexPath );
            CORE::CDataNode* member = members->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            member->SetAttribute( "packId", pack.packId );
            member->SetAttribute( "packTitle", pack.title );
            member->SetAttribute( "resource", TextOf( *ref.member, "resource" ) );
            member->SetAttribute( "model", CVfsPaths::Join( folder, TextOf( *ref.member, "model" ) ) );
            member->SetAttribute( "skeleton", CVfsPaths::Join( folder, TextOf( *ref.member, "skeleton" ) ) );
            member->SetAttribute( "clips", (UInt32) catalogue.GetMember( entry.members[ m ] ).clips.size() );
            if ( entry.members[ m ] == entry.representative )
            {
                CORE::CDataNode* rep = node->AddChild( *member );
                rep->SetName( "representative" );
            }
        }
        CORE::CDataNode* neighbours = node->AddChild( "neighbours", GUCEF_DATATYPE_ARRAY );
        for ( size_t n=0; n<entry.neighbours.size(); ++n )
        {
            CORE::CDataNode* neighbour = neighbours->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            neighbour->SetAttribute( "id", templateIds[ entry.neighbours[ n ].templateIndex ] );
            neighbour->SetAttribute( "score", entry.neighbours[ n ].score );
        }
        CORE::CDataNode* candidates = node->AddChild( "candidates", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<entry.candidates.size(); ++c )
        {
            const ANIMATION::CRigTemplateCatalogue::SCandidate& candidate = entry.candidates[ c ];
            CORE::CDataNode* item = candidates->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            item->SetAttribute( "id", 0 != candidate.contentHash ? MakeCandidateId( candidate.contentHash ) : templateIds[ t ] + "-" + CORE::ToString( (UInt32) c ) );
            item->SetAttribute( "name", candidate.name );
            item->SetAttribute( "duration", candidate.duration );
            item->SetAttribute( "loop", candidate.loop );
            item->SetAttribute( "rootMotion", candidate.rootMotion );
            item->SetAttribute( "proposedTag", candidate.proposedTag );
            CORE::CDataNode* sources = item->AddChild( "sources", GUCEF_DATATYPE_ARRAY );
            bool allRestricted = true;
            for ( size_t s=0; s<candidate.sources.size(); ++s )
            {
                const UInt32 refIndex = CORE::StringToUInt32( candidate.sources[ s ], 0xFFFFFFFF );
                if ( refIndex >= clipRefs.size() )
                    continue;
                const SClipRef& clipRef = clipRefs[ refIndex ];
                const SMemberRef& memberRef = memberRefs[ clipRef.member ];
                CORE::CDataNode::const_iterator e = packCache->ConstBegin();
                for ( UInt32 i=0; i<memberRef.pack; ++i )
                    ++e;
                AddSource( *sources, packs[ memberRef.pack ], *(*e), *memberRef.member, *clipRef.clip );
                allRestricted = allRestricted && packs[ memberRef.pack ].restrictions.end() !=
                                std::find( packs[ memberRef.pack ].restrictions.begin(), packs[ memberRef.pack ].restrictions.end(), CORE::CString( NoMachineLearningFlag ) );
            }
            item->SetAttribute( "noMachineLearning", allRestricted && 0 != sources->GetNrOfDirectChildNodes() );
            ++result.candidates;
        }
    }
    CORE::CDataNode* counts = document.AddChild( "counts", GUCEF_DATATYPE_OBJECT );
    result.Serialize( *counts );
    document.SetValuesOfChildByName( "problems", result.problems );

    if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
    {
        result.cancelled = true;
        return false;
    }
    if ( !StoreDocument( templatesPath, document ) )
    {
        result.problems.push_back( "the document " + templatesPath + " cannot be written" );
        return false;
    }
    if ( GUCEF_NULL != observer )
        observer->OnProgress( "harvest", (UInt32) packs.size() + 1, (UInt32) packs.size() + 1 );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CClipHarvester: " << result.ToSummaryText() << ", written to " << templatesPath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipHarvester::Decide( const SDecision& decision              ,
                        const CORE::CString& templatesPath     ,
                        const CORE::CString& decisionsPath     ,
                        const CORE::CString& clipsFolder       ,
                        bool apply                             ,
                        SDecisionResult& result                ,
                        CORE::CString& problem                 )
{GUCEF_TRACE;

    result = SDecisionResult();
    problem.Clear();
    if ( ActionAccept != decision.action && ActionReject != decision.action && ActionTag != decision.action && ActionReset != decision.action )
    {
        problem = "the action \"" + decision.action + "\" is none of accept, reject, tag, reset";
        return false;
    }
    CORE::CDataNode document;
    if ( !LoadDocument( templatesPath, document ) || FormatId != TextOf( document, "format" ) )
    {
        problem = "there is no harvest yet (" + templatesPath + "): run the job harvest-clips first";
        return false;
    }
    const CORE::CDataNode* templateNode = GUCEF_NULL;
    const CORE::CDataNode* candidate = FindCandidate( document, decision.candidateId, decision.templateId, &templateNode );
    if ( GUCEF_NULL == candidate )
    {
        problem = "the harvest has no candidate " + decision.candidateId + ( decision.templateId.IsNULLOrEmpty() ? CORE::CString::Empty : " in the template " + decision.templateId );
        return false;
    }

    CORE::CDataNode decisions;
    if ( !LoadDocument( decisionsPath, decisions ) || DecisionsFormatId != TextOf( decisions, "format" ) )
    {
        decisions = CORE::CDataNode( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        decisions.SetAttribute( "format", DecisionsFormatId );
        decisions.SetAttribute( "version", Version );
    }
    CORE::CDataNode* all = decisions.FindOrAddChild( "candidates", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* current = all->FindChild( decision.candidateId );
    const CORE::CString currentState = GUCEF_NULL != current ? TextOf( *current, "state" ) : StatePending;
    const CORE::CString currentClip = GUCEF_NULL != current ? TextOf( *current, "clip" ) : CORE::CString::Empty;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    CORE::CString::StringVector tags = decision.tags;
    if ( tags.empty() && GUCEF_NULL != current )
        current->GetValuesOfChildByName( "tags", tags );
    if ( tags.empty() && !TextOf( *candidate, "proposedTag" ).IsNULLOrEmpty() )
        tags.push_back( TextOf( *candidate, "proposedTag" ) );
    result.tags = tags;

    CORE::CDataNode entry( decision.candidateId, GUCEF_DATATYPE_OBJECT );
    entry.SetAttribute( "templateId", TextOf( *templateNode, "id" ) );
    entry.SetAttribute( "name", TextOf( *candidate, "name" ) );
    entry.SetAttribute( "decidedUtc", CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( true, true ) );
    entry.SetAttribute( "principal", decision.principal );
    entry.SetValuesOfChildByName( "tags", tags );

    if ( ActionAccept == decision.action )
    {
        if ( StateAccepted == currentState )
        {
            problem = "the candidate is accepted already (" + currentClip + "): reset it first to accept it again";
            return false;
        }
        const CORE::CDataNode* sources = candidate->FindChild( "sources" );
        if ( GUCEF_NULL == sources || 0 == sources->GetNrOfDirectChildNodes() )
        {
            problem = "the candidate has no source";
            return false;
        }
        // the source: as asked, else a role space clip (nothing to bake), else the first
        const CORE::CDataNode* source = GUCEF_NULL;
        Int32 sourceIndex = 0;
        Int32 i = 0;
        for ( CORE::CDataNode::const_iterator s = sources->ConstBegin(); s != sources->ConstEnd(); ++s, ++i )
        {
            if ( decision.source >= 0 )
            {
                if ( i == decision.source )
                {
                    source = *s;
                    sourceIndex = i;
                }
            }
            else
            if ( GUCEF_NULL == source || ( "role" == TextOf( *(*s), "space" ) && "role" != TextOf( *source, "space" ) ) )
            {
                source = *s;
                sourceIndex = i;
            }
        }
        if ( GUCEF_NULL == source )
        {
            problem = "the candidate has no source " + CORE::ToString( decision.source );
            return false;
        }
        ANIMATION::CAnimationClip roleClip;
        CORE::CString how;
        if ( !MakeRoleClip( *source, decision.mappingThreshold, roleClip, how, problem ) )
            return false;
        ANIMATION::CAnimationClipInfo& info = roleClip.GetInfo();
        const CORE::CString name = decision.name.IsNULLOrEmpty() ? TextOf( *candidate, "name" ) : decision.name;
        info.name = name;
        info.tags = tags;
        const CORE::CDataNode* licence = source->FindChild( "licence" );
        info.licence = GUCEF_NULL != licence ? TextOf( *licence, "id" ) : CORE::CString::Empty;
        info.source = TextOf( *source, "packId" ) + "/" + TextOf( *source, "resource" ) + "#" + TextOf( *source, "name" );
        CORE::CDataNode* provenance = roleClip.GetExtras().FindOrAddChild( "provenance", GUCEF_DATATYPE_OBJECT );
        provenance->SetAttribute( "pack", TextOf( *source, "packId" ) );
        provenance->SetAttribute( "asset", TextOf( *source, "resource" ) );
        provenance->SetAttribute( "take", TextOf( *source, "name" ) );
        provenance->SetAttribute( "harvestCandidate", decision.candidateId );
        provenance->SetAttribute( "converterVersion", CAssetConverterGlobal::GetConverterVersion() );
        if ( GUCEF_NULL != licence )
        {
            CORE::CDataNode* copy = provenance->AddChild( *licence );
            copy->SetName( "licence" );
        }

        const CORE::CString folder = MakeLibraryFolder( clipsFolder, info.profileId, tags.empty() ? CORE::CString::Empty : tags[ 0 ] );
        const CORE::CString fileName = CAssetAnimationExporter::MakeFileName( name, "clip" );
        CORE::CString path = CVfsPaths::Join( folder, fileName + "." + ANIMATION::CGucAnimBinaryCodec::FileExtension );
        for ( UInt32 n=2; vfs.FileExists( path ) && n < 1000; ++n )
            path = CVfsPaths::Join( folder, fileName + "_" + CORE::ToString( n ) + "." + ANIMATION::CGucAnimBinaryCodec::FileExtension );

        result.state = StateAccepted;
        result.clipPath = path;
        result.profileId = info.profileId;
        result.sourceClip = TextOf( *source, "clip" );
        result.message = "accept " + name + " from " + TextOf( *source, "packTitle" ) + " (" + how + ") as " + path;
        if ( !apply )
            return true;

        CORE::CDynamicBuffer buffer( 4096, true );
        CORE::CString reason;
        const ANIMATION::CGucAnimBinaryCodec codec;
        vfs.CreateDir( folder );
        if ( !codec.WriteClipToBuffer( roleClip, buffer, reason ) || !vfs.StoreAsFileAtomically( path, buffer, false ) )
        {
            problem = "the clip " + path + " cannot be written" + ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason );
            return false;
        }
        entry.SetAttribute( "state", StateAccepted );
        entry.SetAttribute( "clip", path );
        entry.SetAttribute( "profile", info.profileId );
        entry.SetAttribute( "source", sourceIndex );
        entry.SetAttribute( "sourceClip", TextOf( *source, "clip" ) );
    }
    else
    if ( ActionReject == decision.action )
    {
        if ( StateAccepted == currentState )
        {
            problem = "the candidate is accepted (" + currentClip + "): reset it first to reject it";
            return false;
        }
        result.state = StateRejected;
        result.message = "reject " + TextOf( *candidate, "name" );
        entry.SetAttribute( "state", StateRejected );
    }
    else
    if ( ActionTag == decision.action )
    {
        if ( StateAccepted == currentState )
        {
            problem = "the candidate is accepted with its tags in the clip (" + currentClip + "): reset it to accept it with other tags";
            return false;
        }
        result.state = currentState;
        result.message = "tag " + TextOf( *candidate, "name" );
        entry.SetAttribute( "state", currentState );
    }
    else
    {
        // reset: back to pending; the library clip that an accept wrote is removed
        result.state = StatePending;
        result.clipPath = currentClip;
        result.message = "reset " + TextOf( *candidate, "name" ) + ( currentClip.IsNULLOrEmpty() ? CORE::CString::Empty : ", removing " + currentClip );
    }
    if ( !apply )
        return true;

    if ( ActionReset == decision.action )
    {
        if ( !currentClip.IsNULLOrEmpty() && !vfs.DeleteFile( currentClip, true ) )
        {
            problem = "the library clip " + currentClip + " cannot be removed";
            return false;
        }
        all->DelChild( decision.candidateId );
    }
    else
    {
        if ( GUCEF_NULL != current )
            all->DelChild( decision.candidateId );
        all->AddChild( entry );
    }
    if ( !StoreDocument( decisionsPath, decisions ) )
    {
        problem = "the decisions " + decisionsPath + " cannot be written";
        return false;
    }
    result.applied = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CClipHarvester: " << result.message << " (" << decision.principal << ")" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
