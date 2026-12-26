/*
 *  AssetConverterLib: makes the intermediate of an original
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#include "AssetConverterLib_CAssetCacheEntry.h"
#define ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#endif /* ASSETCONVERTERLIB_CASSETCACHEENTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPIPELINE_H
#include "AssetConverterLib_CAssetPipeline.h"
#define ASSETCONVERTERLIB_CASSETPIPELINE_H
#endif /* ASSETCONVERTERLIB_CASSETPIPELINE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPIPELINEOPTIONS_H
#include "AssetConverterLib_CAssetPipelineOptions.h"
#define ASSETCONVERTERLIB_CASSETPIPELINEOPTIONS_H
#endif /* ASSETCONVERTERLIB_CASSETPIPELINEOPTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETEXPORTER_H
#include "AssetConverterLib_CIAssetExporter.h"
#define ASSETCONVERTERLIB_CIASSETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETIMPORTER_H
#include "AssetConverterLib_CIAssetImporter.h"
#define ASSETCONVERTERLIB_CIASSETIMPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETIMPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETPIPELINEOBSERVER_H
#include "AssetConverterLib_CIAssetPipelineObserver.h"
#define ASSETCONVERTERLIB_CIASSETPIPELINEOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIASSETPIPELINEOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildConvertStepExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SidecarEnding = ".conversion.json";
const char* const ConversionPoolName = "PackBuildConversion";
const size_t MaxNamedErrors = 3;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Passes the request to stop on to the pipeline */
class CPipelineCancel : public CIAssetPipelineObserver
{
    public:

    explicit CPipelineCancel( CIPackBuildObserver* observer )
        : CIAssetPipelineObserver()
        , m_observer( observer )
    {GUCEF_TRACE;

    }

    virtual ~CPipelineCancel() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_observer && m_observer->IsCancelRequested();
    }

    virtual void OnAssetFinished( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    private:

    CPipelineCancel( const CPipelineCancel& src );              /**< not implemented */
    CPipelineCancel& operator=( const CPipelineCancel& src );   /**< not implemented */

    CIPackBuildObserver* m_observer;
};

/*-------------------------------------------------------------------------*/

/** The importer that a run asks for the file, NULL when none reads it */
TAssetImporterPtr
FindImporter( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    GUCEF::vector< TAssetImporterPtr > importers;
    CAssetConverterGlobal::Instance()->GetPluginRegistry().GetImporters( importers );
    CAssetPackContext context;
    for ( size_t i=0; i<importers.size(); ++i )
        if ( importers[ i ]->CanImport( vfsPath, context ) )
            return importers[ i ];
    return TAssetImporterPtr();
}

/*-------------------------------------------------------------------------*/

/** The path below the source pack of a file it was made from: dependencies have the path they were read by */
void
AddDependency( CORE::CDataNode& dependencies, const CORE::CString& intermediateFolder, const CORE::CString& sourceFolder, const CORE::CString& recordedPath, const CORE::CString& recordedHash )
{GUCEF_TRACE;

    CORE::CString path = CVfsPaths::Normalize( recordedPath );
    CORE::CString relative;
    if ( path.IsNULLOrEmpty() || CVfsPaths::MakeRelative( intermediateFolder, path, relative ) )
        return;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) && !sourceFolder.IsNULLOrEmpty() )
    {
        const CORE::CString located = CConversionSidecar::LocateFile( sourceFolder, path );
        if ( !located.IsNULLOrEmpty() )
            path = located;
    }
    if ( GUCEF_NULL != dependencies.GetAttribute( path ) )
        return;
    const CORE::CString hash = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) ? CContentHash::HashFile( path ) : recordedHash;
    if ( !hash.IsNULLOrEmpty() )
        dependencies.SetAttribute( path, hash );
}

/*-------------------------------------------------------------------------*/

/** What the items of one kind of a run say in one line, empty for none */
CORE::CString
DescribeItems( const CConversionReport& report, TReportItemKind kind )
{GUCEF_TRACE;

    CORE::CString text;
    size_t count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
        {
            const CConversionReportItem& item = entries[ e ].items[ i ];
            if ( kind != item.kind )
                continue;
            ++count;
            if ( count > MaxNamedErrors )
                continue;
            text += CORE::CString( text.IsNULLOrEmpty() ? "" : "; " ) + ( item.subject.IsNULLOrEmpty() ? CORE::CString::Empty : item.subject + ": " ) + item.message;
        }
    }
    if ( count > MaxNamedErrors )
        text += " and " + CORE::UInt32ToString( (UInt32) ( count - MaxNamedErrors ) ) + " more";
    return text;
}

/*-------------------------------------------------------------------------*/

/** The errors of a run in one line; without errors why assets were left out */
CORE::CString
DescribeErrors( const CConversionReport& report )
{GUCEF_TRACE;

    CORE::CString text = DescribeItems( report, REPORTITEM_ERROR );
    if ( text.IsNULLOrEmpty() )
        text = DescribeItems( report, REPORTITEM_SKIPPED );
    if ( report.HasNothingMatched() && text.IsNULLOrEmpty() )
        text = "no importer reads the file";
    return text.IsNULLOrEmpty() ? CORE::CString( "the converter gave no reason" ) : text;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildConvertStepExecutor::CPackBuildConvertStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildConvertStepExecutor::~CPackBuildConvertStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildConvertStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationConvert;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildConvertStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConvertStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString format = CPackProject::ReadText( GetSettings( context ), "to" );
    TAssetExporterPtr exporter;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( format, exporter ) )
        reason = "No exporter for " + format + " intermediates is loaded, plugin assetplugin" + format.Uppercase();
    else
    if ( FindImporter( GetInputPath( context ) ).IsNULL() )
        reason = "No importer that reads ." + CVfsPaths::ExtensionOf( GetInputPath( context ) ) + " files is loaded";
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildConvertStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    versions.Clear();
    versions.SetNodeType( GUCEF_DATATYPE_OBJECT );
    versions.SetAttribute( "converter", CAssetConverterGlobal::GetConverterVersion() );
    const CORE::CString format = CPackProject::ReadText( GetSettings( context ), "to" );
    TAssetExporterPtr exporter;
    if ( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( format, exporter ) )
        versions.SetAttribute( "exporter:" + exporter->GetName(), exporter->GetVersion() );
    const TAssetImporterPtr importer = FindImporter( GetInputPath( context ) );
    if ( !importer.IsNULL() )
    {
        versions.SetAttribute( "importer:" + importer->GetName(), importer->GetVersion() );
        CORE::CString::StringVector missingTools;
        importer->GetMissingTools( missingTools );
        for ( size_t i=0; i<missingTools.size(); ++i )
            versions.SetAttribute( CIAssetImporter::GetMissingToolKey( importer->GetName(), missingTools[ i ] ), (UInt32) 1 );
    }

    // the post-processors that the rules of the item set to work
    const CORE::CDataNode* rules = GetSettings( context ).FindChild( "rules" );
    if ( GUCEF_NULL == rules )
        return;
    for ( CORE::CDataNode::const_iterator r = rules->ConstBegin(); r != rules->ConstEnd(); ++r )
    {
        TAssetPostProcessorPtr processor;
        if ( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetPostProcessor( (*r)->GetName(), processor ) )
            versions.SetAttribute( "postProcessor:" + processor->GetName(), processor->GetVersion() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConvertStepExecutor::HasImporter( const CORE::CString& path )
{GUCEF_TRACE;

    return !FindImporter( path ).IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildConvertStepExecutor::GetSourceFolder( const CPackBuildSource& source )
{GUCEF_TRACE;

    const CORE::CString original = CVfsPaths::Normalize( source.GetOriginalVfsPath() );
    const CORE::CString ending = "/" + CVfsPaths::Normalize( source.GetLink().GetAssetPath() );
    if ( original.IsNULLOrEmpty() || !original.EndsWith( ending ) )
        return CVfsPaths::FolderOf( original );
    return original.CutChars( ending.Length(), false );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConvertStepExecutor::Describe( const CORE::CString& intermediateVfsFolder, const CORE::CString& sourceVfsFolder, const CORE::CString& assetPath,
                                         CPackBuildStepResult& result, CORE::CString::StringVector& missing, CORE::CString& reason )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    missing.clear();
    reason.Clear();
    const CORE::CString folder = CVfsPaths::Normalize( intermediateVfsFolder );
    result.SetContentClass( "model" );
    result.GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.GetDetails().SetAttribute( "sourceFolder", sourceVfsFolder );
    CORE::CDataNode assets( "assets", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode dependencies( "dependencies", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringSet listed;

    // the asset, then those it uses, then those that they use
    CORE::CString::StringVector queue;
    CORE::CString::StringSet known;
    queue.push_back( CVfsPaths::Normalize( assetPath ) );
    known.insert( queue.front() );
    for ( size_t q=0; q<queue.size() && q<CAssetReference::MaxClosureFiles; ++q )
    {
        CAssetCacheEntry entry;
        const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( folder, queue[ q ] );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( entryPath ) || !entry.Load( entryPath ) )
        {
            if ( 0 == q )
            {
                reason = "There is no record of a conversion of \"" + queue[ q ] + "\"";
                return false;
            }
            missing.push_back( queue[ q ] );
            continue;
        }

        CORE::CDataNode& asset = *assets.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        asset.SetAttribute( "path", queue[ q ] );
        CORE::CDataNode& files = *asset.AddChild( "files", GUCEF_DATATYPE_ARRAY );
        CORE::CString main;
        for ( size_t f=0; f<entry.m_files.size(); ++f )
        {
            if ( entry.m_files[ f ].IsCooked() )
                continue;
            const CORE::CString path = CConversionSidecar::LocateFile( folder, entry.m_files[ f ].path );
            CORE::CString relative;
            if ( path.IsNULLOrEmpty() || !CVfsPaths::MakeRelative( folder, path, relative ) )
            {
                reason = "The file \"" + CVfsPaths::NameOf( entry.m_files[ f ].path ) + "\" of the intermediate of \"" + queue[ q ] + "\" is not there";
                return false;
            }
            files.AddValueAsChild( relative );
            const CORE::CString extension = CVfsPaths::ExtensionOf( relative );
            if ( ( "gltf" == extension || "glb" == extension ) && ( main.IsNULLOrEmpty() || !( "gltf" == CVfsPaths::ExtensionOf( main ) || "glb" == CVfsPaths::ExtensionOf( main ) ) ) )
                main = relative;
            else
            if ( main.IsNULLOrEmpty() && !relative.EndsWith( SidecarEnding ) )
                main = relative;
            if ( listed.insert( relative ).second )
                result.GetFiles().push_back( relative );
        }
        if ( 0 == q )
        {
            if ( main.IsNULLOrEmpty() )
            {
                reason = "The conversion of \"" + queue[ q ] + "\" made no file";
                return false;
            }
            result.SetMainFile( main );
        }

        CAssetCacheEntry::THashMap::const_iterator d = entry.m_dependencies.begin();
        while ( d != entry.m_dependencies.end() )
        {
            AddDependency( dependencies, folder, sourceVfsFolder, (*d).first, (*d).second );
            ++d;
        }
        const CORE::CString sidecarPath = CConversionSidecar::GetPath( folder, queue[ q ] );
        CORE::CDataNode sidecar;
        CAssetReference::TReferenceVector relations;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( sidecarPath ) || !CCanonicalJson::Load( sidecarPath, sidecar ) || !CConversionSidecar::ReadRelations( sidecar, relations ) )
            continue;
        for ( size_t r=0; r<relations.size(); ++r )
        {
            const CORE::CString target = CVfsPaths::Normalize( relations[ r ].target );
            if ( !relations[ r ].IsResolved() || !CAssetReference::IsFollowedKind( relations[ r ].kind ) || known.end() != known.find( target ) )
                continue;
            const CORE::CString path = CVfsPaths::Join( sourceVfsFolder, target );
            if ( sourceVfsFolder.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
                continue;
            const bool isAsset = CAssetReference::KindUsesMesh == relations[ r ].kind || CAssetReference::KindInstancesPrefab == relations[ r ].kind;
            if ( isAsset && !FindImporter( path ).IsNULL() )
            {
                known.insert( target );
                queue.push_back( target );
            }
            AddDependency( dependencies, folder, sourceVfsFolder, path, CORE::CString::Empty );
        }
    }

    // the main file first, the others in the order of their paths
    std::sort( result.GetFiles().begin(), result.GetFiles().end() );
    result.GetFiles().erase( std::remove( result.GetFiles().begin(), result.GetFiles().end(), result.GetMainFile() ), result.GetFiles().end() );
    result.GetFiles().insert( result.GetFiles().begin(), result.GetMainFile() );
    CPackProject::WriteObject( result.GetDetails(), "assets", assets );
    CPackProject::WriteObject( result.GetDetails(), "dependencies", dependencies );
    result.SetIsSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConvertStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, reason, result );
    if ( GUCEF_NULL == context.GetItem() || GUCEF_NULL == context.GetResolver() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The conversion has no source", result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CPackProjectLink& link = context.GetItem()->GetLink();
    CORE::CString::StringVector missing;
    CPackBuildSource source;
    const CORE::CDataNode* rules = GetSettings( context ).FindChild( "rules" );
    if ( GUCEF_NULL == rules && context.GetResolver()->MakeIntermediate( link, context.GetObserver(), source ) && !source.GetIntermediateVfsFolder().IsNULLOrEmpty() )
    {
        // the owner of the source made it, for every build after this one too; also those of the assets it uses
        const CORE::CString folder = source.GetIntermediateVfsFolder();
        const CORE::CString sourceFolder = GetSourceFolder( source );
        bool complete = Describe( folder, sourceFolder, link.GetAssetPath(), result, missing, reason );
        CORE::CString::StringSet asked;
        while ( complete && !missing.empty() )
        {
            const CORE::CString::StringVector wanted( missing );
            for ( size_t i=0; i<wanted.size() && complete; ++i )
            {
                CPackProjectLink used( link );
                used.SetAssetPath( wanted[ i ] );
                used.GetSha256().Clear();
                CPackBuildSource usedSource;
                complete = asked.insert( wanted[ i ] ).second && !IsCancelRequested( context ) &&
                           context.GetResolver()->MakeIntermediate( used, context.GetObserver(), usedSource );
            }
            complete = complete && Describe( folder, sourceFolder, link.GetAssetPath(), result, missing, reason );
        }
        if ( complete )
        {
            result.GetDetails().SetAttribute( "vfsFolder", folder );
            WarnOfMissingTools( context, ", unless the owner of the source converted it with the program", result );
            return true;
        }
    }
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );
    if ( source.GetOriginalVfsPath().IsNULLOrEmpty() )
        context.GetResolver()->Resolve( link, source );
    if ( source.GetOriginalVfsPath().IsNULLOrEmpty() )
        return Fail( context, CPackProjectProblem::CodeItemUnavailable, "The original \"" + link.GetAssetPath() + "\" is not here: " + source.GetReason(), result );
    const CORE::CString sourceFolder = GetSourceFolder( source );

    // what a person authored for the asset in the intermediate of the store belongs to the conversion here too
    for ( size_t i=1; i<context.GetInputPaths().size(); ++i )
    {
        CORE::CString relative;
        if ( !CVfsPaths::MakeRelative( source.GetIntermediateVfsFolder(), context.GetInputPaths()[ i ], relative ) )
            continue;
        const CORE::CString copy = CVfsPaths::Join( context.GetOutputVfsFolder(), relative );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( copy ) );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().CopyFileContent( context.GetInputPaths()[ i ], copy, true ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The authored file \"" + relative + "\" cannot be copied", result );
    }

    CAssetPackManifest manifest;
    manifest.m_id = link.GetSourcePack().IsNULLOrEmpty() ? link.GetMount() : link.GetSourcePack();
    manifest.m_source = "/" + sourceFolder;
    manifest.m_exporter = CPackProject::ReadText( GetSettings( context ), "to" );
    manifest.m_intermediate = "/" + context.GetOutputVfsFolder();
    manifest.m_output = manifest.m_intermediate;
    if ( GUCEF_NULL != rules )
        CPlatformProfileResolver::Merge( manifest.m_rules, *rules );
    CPipelineCancel observer( context.GetObserver() );
    CAssetPipelineOptions options;
    options.threads = 1;
    options.threadPoolName = ConversionPoolName;
    options.noCook = true;
    options.noIndex = true;
    options.bypassLicence = true;
    options.writeActivityLog = false;
    options.observer = &observer;

    CORE::CString::StringSet converted;
    missing.clear();
    missing.push_back( CVfsPaths::Normalize( link.GetAssetPath() ) );
    while ( !missing.empty() )
    {
        bool isNew = false;
        for ( size_t i=0; i<missing.size(); ++i )
            isNew = converted.insert( missing[ i ] ).second || isNew;
        if ( !isNew )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The conversion of \"" + missing.front() + "\" left no record", result );
        options.assetGlobs = missing;
        CAssetPipeline pipeline;
        CConversionReport report;
        const bool success = pipeline.RunPack( manifest, options, report );
        if ( report.IsCancelled() || IsCancelRequested( context ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );
        if ( !success )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The conversion of \"" + missing.front() + "\" failed: " + DescribeErrors( report ), result );
        if ( !Describe( context.GetOutputVfsFolder(), sourceFolder, link.GetAssetPath(), result, missing, reason ) )
        {
            const CORE::CString skipped = DescribeItems( report, REPORTITEM_SKIPPED );
            return Fail( context, CPackProjectProblem::CodeStepFailed, skipped.IsNULLOrEmpty() ? reason : "The conversion of \"" + link.GetAssetPath() + "\" made nothing: " + skipped, result );
        }
    }
    WarnOfMissingTools( context, CORE::CString::Empty, result );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildConvertStepExecutor::WarnOfMissingTools( const CPackBuildStepContext& context, const CORE::CString& exception, CPackBuildStepResult& result )
{GUCEF_TRACE;

    const TAssetImporterPtr importer = FindImporter( GetInputPath( context ) );
    if ( importer.IsNULL() )
        return;
    CORE::CString::StringVector names;
    importer->GetMissingTools( names );
    for ( size_t i=0; i<names.size(); ++i )
        Warn( context, CPackProjectProblem::CodeCodecMissing, "\"" + context.GetItem()->GetLink().GetAssetPath() + "\" is converted without the program \"" + names[ i ] + "\": what needs it is left out" + exception, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
