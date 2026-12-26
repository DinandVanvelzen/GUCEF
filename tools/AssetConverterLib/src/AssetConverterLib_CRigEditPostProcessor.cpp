/*
 *  AssetConverterLib: the built-in post-processor that applies the rig edit document of an asset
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITAPPLIER_H
#include "AssetConverterLib_CRigEditApplier.h"
#define ASSETCONVERTERLIB_CRIGEDITAPPLIER_H
#endif /* ASSETCONVERTERLIB_CRIGEDITAPPLIER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#include "AssetConverterLib_CAuthoredInputFiles.h"
#define ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H ? */

#include "AssetConverterLib_CRigEditPostProcessor.h"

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

const CORE::CString CRigEditPostProcessor::TypeName = "RigEdit";
const CORE::CString CRigEditPostProcessor::IndexTag = "rig/edited";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigEditPostProcessor::CRigEditPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditPostProcessor::~CRigEditPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditPostProcessor::GetDocumentPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath )
{GUCEF_TRACE;

    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return CRigEditDocument::GetDocumentPath( CVfsPaths::Join( intermediateDir, assetPath ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditPostProcessor::GetDocumentPath( const CORE::CDataNode& settings )
{GUCEF_TRACE;

    return GetDocumentPath( settings.GetAttributeValueOrChildValueByName( SettingIntermediateDir ).AsString( CORE::CString::Empty, true ),
                            settings.GetAttributeValueOrChildValueByName( SettingAssetPath ).AsString( CORE::CString::Empty, true ) );
}

/*-------------------------------------------------------------------------*/

void
CRigEditPostProcessor::ListDocuments( const CORE::CString& intermediateDir, CORE::CString::StringVector& relativePaths )
{GUCEF_TRACE;

    relativePaths.clear();
    if ( intermediateDir.IsNULLOrEmpty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( intermediateDir ) )
        return;
    VFS::CVFS::TStringVector found;
    vfs.GetFileList( found, intermediateDir, true, true, "*" + CRigEditDocument::FileSuffix, GUCEF_UINT32MAX );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<found.size(); ++i )
    {
        // the filter of the VFS is not anchored at the end: a temporary file of an atomic write is no document
        if ( !found[ i ].EndsWith( CRigEditDocument::FileSuffix ) )
            continue;
        CORE::CString relative;
        if ( CVfsPaths::MakeRelative( intermediateDir, found[ i ], relative ) && !relative.IsNULLOrEmpty() )
            unique.insert( relative );
    }
    relativePaths.assign( unique.begin(), unique.end() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditPostProcessor::HashDocuments( const CORE::CString& intermediateDir )
{GUCEF_TRACE;

    CORE::CString::StringVector documents;
    ListDocuments( intermediateDir, documents );
    // the rig mapping files are the other authored inputs of the intermediate
    CORE::CString::StringVector mappings;
    CRigMappingLookup::ListAllDocuments( intermediateDir, mappings );
    documents.insert( documents.end(), mappings.begin(), mappings.end() );
    if ( documents.empty() )
        return CORE::CString::Empty;
    CORE::CString text;
    for ( size_t i=0; i<documents.size(); ++i )
        text += documents[ i ] + "=" + CContentHash::HashFile( CVfsPaths::Join( intermediateDir, documents[ i ] ) ) + "\n";
    return CContentHash::HashText( text );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditPostProcessor::HashDocuments( const CORE::CString& intermediateDir, const CORE::CString::StringVector& placements )
{GUCEF_TRACE;

    CORE::CString::StringVector documents;
    ListDocuments( intermediateDir, documents );
    CORE::CString::StringVector mappings;
    CRigMappingLookup::ListAllDocuments( intermediateDir, mappings );
    documents.insert( documents.end(), mappings.begin(), mappings.end() );
    CORE::CString::StringSet listed( documents.begin(), documents.end() );
    CORE::CString::StringVector others;
    CAuthoredInputFiles::ListAll( intermediateDir, placements, others );
    for ( size_t i=0; i<others.size(); ++i )
        if ( listed.end() == listed.find( others[ i ] ) )
            documents.push_back( others[ i ] );
    if ( documents.empty() )
        return CORE::CString::Empty;
    CORE::CString text;
    for ( size_t i=0; i<documents.size(); ++i )
        text += documents[ i ] + "=" + CContentHash::HashFile( CVfsPaths::Join( intermediateDir, documents[ i ] ) ) + "\n";
    return CContentHash::HashText( text );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditPostProcessor::IsActiveFor( const CAssetScene& /* scene */, const CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    const CORE::CString path = GetDocumentPath( settings );
    return !path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString path = GetDocumentPath( settings );
    if ( path.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        return true;

    // the document is read by the import: its hash goes into the cache key of the asset
    scene.AddDependency( path );

    CORE::CString documentName;
    const CORE::CString intermediateDir = settings.GetAttributeValueOrChildValueByName( SettingIntermediateDir ).AsString( CORE::CString::Empty, true );
    if ( !CVfsPaths::MakeRelative( intermediateDir, path, documentName ) )
        documentName = CVfsPaths::NameOf( path );
    CORE::CDataNode* edits = scene.m_rig.FindOrAddChild( "edits", GUCEF_DATATYPE_OBJECT );
    edits->SetAttribute( "document", documentName );
    edits->SetAttribute( "sha256", CContentHash::HashFile( path ) );

    CRigEditDocument document;
    CORE::CString problem;
    if ( !document.Load( path, problem ) )
    {
        edits->SetAttribute( "problem", problem );
        report.AddSkipped( TypeName, documentName, "the rig edits are not applied, the asset is converted without them: " + problem );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RigEditPostProcessor: " << scene.m_provenance.assetPath << ": the document " << path << " is not applied: " << problem );
        return true;
    }

    const CORE::CString sourceHash = settings.GetAttributeValueOrChildValueByName( SettingSourceHash ).AsString( CORE::CString::Empty, true );
    CRigEditApplier applier;
    const bool applied = applier.Apply( document, scene, report, sourceHash );
    if ( !applied )
        report.AddSkipped( TypeName, documentName, "the rig edits cannot be applied to this asset; it is converted without them" );

    edits->SetAttribute( "version", document.GetVersion() );
    edits->SetAttribute( "applied", applier.GetAppliedCount() );
    edits->SetAttribute( "skipped", applier.GetSkippedCount() );
    edits->SetAttribute( "degraded", applier.GetDegradedCount() );
    CORE::CDataNode* operations = edits->AddChild( applier.GetOutcomes() );
    operations->SetName( "operations" );
    operations->SetNodeType( GUCEF_DATATYPE_ARRAY );
    if ( 0 != applier.GetRoles().GetAttCount() )
    {
        CORE::CDataNode* roles = scene.m_rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT );
        const CORE::CDataNode& found = applier.GetRoles();
        for ( CORE::CDataNode::TAttributeMap::const_iterator r=found.AttributeBegin(); r!=found.AttributeEnd(); ++r )
            roles->SetAttribute( (*r).first, (*r).second );
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RigEditPostProcessor: " << scene.m_provenance.assetPath << ": " << applier.GetAppliedCount() << " operation(s) applied, " <<
        applier.GetSkippedCount() << " skipped, " << applier.GetDegradedCount() << " degraded from " << documentName );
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
