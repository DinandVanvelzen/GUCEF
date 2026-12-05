/*
 *  AssetConverterLib: the rig mapping of a skeleton of an asset: the mapping files and the proposals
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#include "gucefANIMATION_CRigAutoMapper.h"
#define GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#endif /* GUCEF_ANIMATION_CRIGAUTOMAPPER_H ? */

#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#include "gucefANIMATION_CReferencePoseSolver.h"
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */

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

#include "AssetConverterLib_CRigMappingLookup.h"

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

const CORE::CString CRigMappingLookup::FileSuffix = ".rigmap.json";
const CORE::CString CRigMappingLookup::ProposalSuffix = ".rigmap.proposed.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
MakePath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& skeletonKey, const CORE::CString& suffix )
{
    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    CORE::CString path = CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) );
    if ( !skeletonKey.IsNULLOrEmpty() )
        path += "." + skeletonKey;
    return path + suffix;
}

/** In the order of TMappingConfidenceReason */
const char* const ReasonNames[] = { "alias", "synonym", "topology", "symmetry", "geometry", "importerHint", "sideConflict", "ambiguous" };

void
AddTexts( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CRigMappingLookup::GetMappingPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& skeletonKey )
{GUCEF_TRACE;

    return MakePath( intermediateDir, assetPath, skeletonKey, FileSuffix );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigMappingLookup::GetProposalPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& skeletonKey )
{GUCEF_TRACE;

    return MakePath( intermediateDir, assetPath, skeletonKey, ProposalSuffix );
}

/*-------------------------------------------------------------------------*/

void
CRigMappingLookup::ListDocuments( const CORE::CString& intermediateDir, const CORE::CString& assetPath, CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    paths.clear();
    const CORE::CString own = GetMappingPath( intermediateDir, assetPath );
    if ( own.IsNULLOrEmpty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( own ) )
        paths.push_back( own );
    const CORE::CString folder = CVfsPaths::FolderOf( CVfsPaths::Join( intermediateDir, assetPath ) );
    if ( !vfs.DirExists( folder ) )
        return;
    const CORE::CString prefix = CVfsPaths::StemOf( assetPath ) + ".";
    VFS::CVFS::TStringVector found;
    vfs.GetFileList( found, folder, false, true, "*" + FileSuffix, GUCEF_UINT32MAX );
    CORE::CString::StringSet others;
    for ( size_t i=0; i<found.size(); ++i )
    {
        const CORE::CString name = CVfsPaths::NameOf( found[ i ] );
        if ( !name.EndsWith( FileSuffix ) || name.Length() <= prefix.Length() + FileSuffix.Length() || 0 != name.HasSubstr( prefix, true ) )
            continue;
        const CORE::CString path = CVfsPaths::Join( folder, name );
        if ( path != own )
            others.insert( path );
    }
    paths.insert( paths.end(), others.begin(), others.end() );
}

/*-------------------------------------------------------------------------*/

void
CRigMappingLookup::ListAllDocuments( const CORE::CString& intermediateDir, CORE::CString::StringVector& relativePaths )
{GUCEF_TRACE;

    relativePaths.clear();
    if ( intermediateDir.IsNULLOrEmpty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( intermediateDir ) )
        return;
    VFS::CVFS::TStringVector found;
    vfs.GetFileList( found, intermediateDir, true, true, "*" + FileSuffix, GUCEF_UINT32MAX );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<found.size(); ++i )
    {
        // the filter of the VFS is not anchored at the end: a temporary file of an atomic write is no mapping
        if ( !found[ i ].EndsWith( FileSuffix ) )
            continue;
        CORE::CString relative;
        if ( CVfsPaths::MakeRelative( intermediateDir, found[ i ], relative ) && !relative.IsNULLOrEmpty() )
            unique.insert( relative );
    }
    relativePaths.assign( unique.begin(), unique.end() );
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingLookup::FindMapping( const CORE::CString::StringVector& paths                 ,
                                const ANIMATION::CSkeletonDefinition& skeleton           ,
                                const ANIMATION::CRigProfileRegistry& profiles           ,
                                ANIMATION::CRigMapping& mapping                          ,
                                CORE::CString& path                                      ,
                                CORE::CString::StringVector& problems                    )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const ANIMATION::CAnimationJsonCodec codec;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        VFS::TBasicVfsResourcePtr resource = vfs.GetFile( paths[ i ], "rb", false );
        CORE::IOAccessPtr access = resource.IsNULL() ? CORE::IOAccessPtr() : resource->GetAccess();
        ANIMATION::CRigMapping read;
        if ( access.IsNULL() || !codec.ReadRigMapping( *access.GetPointerAlways(), read ) )
        {
            problems.push_back( "the mapping file " + CVfsPaths::NameOf( paths[ i ] ) + " cannot be read as a rig mapping" );
            continue;
        }
        if ( !read.IsForSkeleton( skeleton ) )
            continue;
        CORE::CString::StringVector invalid;
        if ( !read.ValidateAgainst( profiles, skeleton, &invalid ) )
        {
            for ( size_t p=0; p<invalid.size(); ++p )
                problems.push_back( "the mapping file " + CVfsPaths::NameOf( paths[ i ] ) + " is not valid: " + invalid[ p ] );
            continue;
        }
        if ( read.bindings.empty() )
        {
            problems.push_back( "the mapping file " + CVfsPaths::NameOf( paths[ i ] ) + " has no bindings" );
            continue;
        }
        mapping = read;
        path = paths[ i ];
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingLookup::Propose( const ANIMATION::CSkeletonDefinition& skeleton     ,
                            const ANIMATION::CRigProfileRegistry& profiles     ,
                            ANIMATION::CRigMappingProposal& proposal           )
{GUCEF_TRACE;

    const ANIMATION::CRigAutoMapper mapper( profiles );
    if ( !mapper.Propose( skeleton, proposal ) || proposal.mapping.bindings.empty() )
        return false;
    if ( !ANIMATION::CReferencePoseSolver().Solve( skeleton, profiles, proposal.mapping ) )
        proposal.warnings.push_back( "the reference corrections of the mapping cannot be solved" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingLookup::Accept( const ANIMATION::CRigMappingProposal& proposal     ,
                           const ANIMATION::CRigProfileRegistry& profiles     ,
                           Float32 threshold                                  ,
                           ANIMATION::CRigMapping& mapping                    ,
                           Float32& confidence                                ,
                           CORE::CString& reason                              )
{GUCEF_TRACE;

    confidence = 0.0f;
    reason.Clear();
    ANIMATION::CRigMapping accepted = proposal.mapping;
    accepted.bindings.clear();
    for ( size_t b=0; b<proposal.mapping.bindings.size(); ++b )
    {
        const ANIMATION::CRigMapping::SBinding& binding = proposal.mapping.bindings[ b ];
        ANIMATION::TRigProfilePtr profile;
        if ( !profiles.TryGetProfile( binding.profileId, profile ) )
            continue;
        Float32 lowest = 1.0f;
        UInt32 required = 0;
        CORE::CString weak;
        for ( UInt32 r=0; r<profile->GetRoleCount() && 0 == b; ++r )
        {
            if ( !profile->GetRole( r ).required )
                continue;
            ++required;
            const ANIMATION::CRigMappingProposal::SRole* role = proposal.FindRole( binding.profileId, profile->GetRole( r ).id );
            const Float32 found = GUCEF_NULL == role || role->bones.empty() ? 0.0f : role->confidence;
            if ( found < lowest )
                lowest = found;
            if ( found < threshold )
                weak += ( weak.IsNULLOrEmpty() ? "" : ", " ) + profile->GetRole( r ).id;
        }
        if ( 0 == required )
        {
            // a further profile of a composite (a tail on a humanoid) is no whole body, and a profile may require
            // nothing: every role the binding proposes has to be sure
            for ( size_t i=0; i<proposal.roles.size(); ++i )
            {
                if ( proposal.roles[ i ].profileId != binding.profileId )
                    continue;
                ++required;
                if ( proposal.roles[ i ].confidence < lowest )
                    lowest = proposal.roles[ i ].confidence;
                if ( proposal.roles[ i ].confidence < threshold )
                    weak += ( weak.IsNULLOrEmpty() ? "" : ", " ) + proposal.roles[ i ].role;
            }
            if ( 0 == required )
                lowest = 0.0f;
        }
        if ( 0 == b )
            confidence = lowest;
        if ( 0 != required && weak.IsNULLOrEmpty() )
        {
            accepted.bindings.push_back( binding );
            continue;
        }
        if ( 0 == b )
        {
            reason = "the roles the profile \"" + binding.profileId + "\" requires are not all found with the confidence " +
                     CCanonicalJson::FormatFloat32( threshold ) + ( weak.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + weak );
            return false;
        }
        // a further profile that is not sure enough is left out, and with it the corrections of its bones
        for ( ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator i = binding.roles.begin(); i != binding.roles.end(); ++i )
            accepted.referenceCorrections.erase( (*i).second );
        for ( ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.begin(); c != binding.chains.end(); ++c )
            for ( size_t i=0; i<(*c).second.size(); ++i )
                accepted.referenceCorrections.erase( (*c).second[ i ] );
    }
    if ( accepted.bindings.empty() )
    {
        reason = "no profile fits the skeleton";
        return false;
    }
    mapping = accepted;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingLookup::WriteProposal( const CORE::CString& path                          ,
                                  const ANIMATION::CRigMappingProposal& proposal     ,
                                  bool accepted                                      ,
                                  Float32 threshold                                  )
{GUCEF_TRACE;

    CORE::CDataNode document( "rigmap", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    if ( !proposal.mapping.Serialize( document, settings ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RigMappingLookup: The proposed mapping cannot be serialised for " << path );
        return false;
    }
    CORE::CDataNode* facts = document.AddChild( "proposal", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "accepted", accepted );
    facts->SetAttribute( "threshold", threshold );
    facts->SetAttribute( "fit", proposal.fit );
    CORE::CDataNode* roles = facts->AddChild( "roles", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<proposal.roles.size(); ++i )
    {
        const ANIMATION::CRigMappingProposal::SRole& role = proposal.roles[ i ];
        CORE::CDataNode* entry = roles->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "profile", role.profileId );
        entry->SetAttribute( "role", role.role );
        entry->SetAttribute( "confidence", role.confidence );
        AddTexts( *entry, "bones", role.bones );
        CORE::CString::StringVector reasons;
        for ( UInt32 r=0; r<(UInt32) ANIMATION::MAPPINGREASON_COUNT && r<sizeof( ReasonNames ) / sizeof( ReasonNames[ 0 ] ); ++r )
            if ( role.HasReason( static_cast< ANIMATION::TMappingConfidenceReason >( r ) ) )
                reasons.push_back( ReasonNames[ r ] );
        AddTexts( *entry, "reasons", reasons );
    }
    AddTexts( *facts, "aliasTables", proposal.aliasTableIds );
    AddTexts( *facts, "unassignedBones", proposal.unassignedBones );
    AddTexts( *facts, "ignoredBones", proposal.ignoredBones );
    AddTexts( *facts, "warnings", proposal.warnings );
    return CCanonicalJson::Store( path, document );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
