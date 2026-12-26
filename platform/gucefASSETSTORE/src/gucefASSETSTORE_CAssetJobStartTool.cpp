/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CJOBDEFINITION_H
#include "gucefCORE_CJobDefinition.h"
#define GUCEF_CORE_CJOBDEFINITION_H
#endif /* GUCEF_CORE_CJOBDEFINITION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H
#include "gucefASSETSTORE_CAssetPipelineQueryTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H
#include "gucefASSETSTORE_CAssetToolJobTaskData.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H
#include "gucefASSETSTORE_CAssetToolJobResultBuilder.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSPEC_H
#include "gucefASSETSTORE_CAssetLibrarySyncSpec.h"
#define GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSPEC_H
#endif /* GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSPEC_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#include "gucefASSETSTORE_CAssetPipelineChangeTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDOWNLOADREQUEST_H
#include "gucefASSETSTORE_CAssetDownloadRequest.h"
#define GUCEF_ASSETSTORE_CASSETDOWNLOADREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDOWNLOADREQUEST_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#include "gucefASSETSTORE_CAssetToolJobTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H ? */

#include "gucefASSETSTORE_CAssetJobStartTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetJobStartTool::LaneConversion = "assets.conversion";
const CORE::CString CAssetJobStartTool::LaneValidation = "assets.validation";
const CORE::CString CAssetJobStartTool::LaneIngest = "assets.ingest";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetJobStartTool::CAssetJobStartTool( CAssetToolContext& context, const CORE::CString& name, const CORE::CString& taskTypeName )
    : CAssetToolBase( context, name )
    , m_taskTypeName( taskTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetJobStartTool::~CAssetJobStartTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetJobStartTool::GetLaneOfKind( const CORE::CString& kind )
{GUCEF_TRACE;

    if ( CAssetPipelineOperations::ValidatePack == kind || CAssetPackProjectOperations::Verify == kind )
        return LaneValidation;
    if ( "store_ingest" == kind || "store_ingest_resume" == kind || "sync_plan" == kind || CAssetPipelineOperations::PackRedownloadOriginal == kind ||
         "online_import" == kind || "local_upload" == kind )
        return LaneIngest;
    if ( "location_verify" == kind )
        return LaneValidation;
    return LaneConversion;
}

/*-------------------------------------------------------------------------*/

bool
CAssetJobStartTool::BuildOnlineImport( const CORE::CDataNode& arguments, CAssetToolJobTaskData& data, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString storeId = GetStringArgument( arguments, "storeId" );
    const CORE::CString itemId = GetStringArgument( arguments, "itemId" );
    const CORE::CString formatId = GetStringArgument( arguments, "formatId" );

    // the item as the signed in store gives it: a store that is not signed in answers not-signed-in
    CAssetStoreItem item;
    const TAssetStoreStatus status = m_context.GetService().GetStoreItem( storeId, itemId, item );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, ASSETSTORE_STATUS_NOT_SIGNED_IN == status || ASSETSTORE_STATUS_SESSION_EXPIRED == status ?
                                   "The store " + storeId + " is not signed in: ask the owner to sign in through the viewer, then try again" :
                                   "The item " + itemId + " of the store " + storeId + " cannot be read", GUCEF_NULL );
        return false;
    }
    if ( !item.formats.empty() )
    {
        bool known = false;
        CORE::CString formats;
        for ( size_t f=0; f<item.formats.size(); ++f )
        {
            known = known || item.formats[ f ].formatId == formatId;
            if ( f < 8 )
                formats += ( 0 == f ? CORE::CString::Empty : CORE::CString( ", " ) ) + item.formats[ f ].formatId;
        }
        if ( !known )
        {
            m_context.SetError( result, "invalid-arguments", "The item has no format " + formatId + "; its formats: " + formats, false );
            return false;
        }
    }
    CAssetDownloadRequest request;
    request.providerId = storeId;
    request.itemId = itemId;
    request.itemTitle = item.title;
    request.formatId = formatId;
    request.forIngest = true;
    request.machineCaller = true;
    if ( !GetBoolArgument( arguments, "convert", true ) )
        request.keep = "original";
    CORE::CDataNodeSerializableSettings settings;
    data.request.Clear();
    data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.Serialize( data.request, settings );
    what = "Import " + item.title.SubstrToIndex( 80, true ) + " (" + itemId + ", format " + formatId + ") of the store " + storeId + " into the primary store?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetJobStartTool::BuildLocalUpload( const CORE::CDataNode& arguments, CAssetToolJobTaskData& data, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    // only from a root of the kind upload, with the licence class of that root: the arguments name no licence
    CAssetRootedPath rooted;
    const CAssetToolRoot* root = GUCEF_NULL;
    CORE::CString vfsPath;
    CORE::CString problem;
    const CORE::CString path = GetStringArgument( arguments, "path" );
    if ( !CAssetRootedPath::ParseAndResolve( path, m_context.GetSettings().roots, CAssetToolRoot::KindUpload, rooted, root, vfsPath, problem ) || GUCEF_NULL == root )
    {
        m_context.SetError( result, "path-refused", "The path is refused: " + problem + " (uploads are read from the roots of the kind upload only)", false );
        return false;
    }
    if ( !CAssetRootedPath::IsInsideRootOnDisk( *root, rooted.relativePath, problem ) )
    {
        m_context.SetError( result, "path-refused", "The path is refused: " + problem, false );
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool folder = vfs.DirExists( vfsPath );
    if ( !folder && !vfs.FileExists( vfsPath ) )
    {
        m_context.SetError( result, "not-found", "There is no file or folder " + path, false );
        return false;
    }
    if ( folder )
    {
        // a link inside the folder must not bring in files from outside the root, with its licence class
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, vfsPath, true, true, CORE::CString::Empty, CAssetToolJobTaskConsumer::MaxUploadFiles + 1 );
        if ( files.size() > CAssetToolJobTaskConsumer::MaxUploadFiles )
        {
            m_context.SetError( result, "invalid-arguments", "The folder " + path + " has more than " + CORE::ToString( (UInt32) CAssetToolJobTaskConsumer::MaxUploadFiles ) + " files", false );
            return false;
        }
        // a linked folder is checked itself: a listing of files need not go into it, what reads the folder may
        VFS::CVFS::TStringVector folders;
        vfs.GetDirList( folders, vfsPath, true, true, CORE::CString::EmptyStringSet, CAssetToolJobTaskConsumer::MaxUploadFiles + 1 );
        files.insert( files.end(), folders.begin(), folders.end() );
        const CORE::CString base = CAssetRootedPath::NormalizeVfsPath( vfsPath ) + "/";
        for ( size_t f=0; f<files.size(); ++f )
        {
            const CORE::CString full = CAssetRootedPath::NormalizeVfsPath( files[ f ] );
            const CORE::CString below = 0 == full.HasSubstr( base, true ) ? full.CutChars( base.Length(), true ) : files[ f ];
            const CORE::CString relative = rooted.relativePath.IsNULLOrEmpty() ? below : rooted.relativePath + "/" + below;
            if ( !CAssetRootedPath::IsInsideRootOnDisk( *root, relative, problem ) )
            {
                m_context.SetError( result, "path-refused", "The folder " + path + " is refused: " + relative + ": " + problem, false );
                return false;
            }
        }
    }
    data.request.Clear();
    data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
    data.request.SetAttribute( "vfsPath", vfsPath );
    data.request.SetAttribute( "folder", folder );
    data.request.SetAttribute( "name", GetStringArgument( arguments, "name" ) );
    data.request.SetAttribute( "licenceClass", root->licenceClass );
    what = "Upload " + path + " into the primary store as the pack " + GetStringArgument( arguments, "name" ) + " with the licence class " + root->licenceClass + "?";
    return true;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetJobStartTool::Compute( COM::CMcpRequestContext& context      ,
                             const CORE::CDataNode& arguments      ,
                             COM::CMcpToolResult& result           ,
                             COM::CMcpInputRequired& inputRequired ,
                             SCallState& state                     )
{GUCEF_TRACE;

    COM::CMcpJobBridge* bridge = m_context.GetJobBridge();
    if ( GUCEF_NULL == bridge )
    {
        m_context.SetError( result, "backend-unavailable", "The jobs of the asset tools are not available", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( !CAssetPipelineQueryTool::CheckPaths( m_context, arguments, result ) )
        return COM::MCP_EXECUTE_COMPLETE;
    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = CAssetToolContext::DigestArguments( arguments );

    CAssetToolJobTaskData data( m_taskTypeName );
    data.kind = m_name;
    data.commandId = requestKey.IsNULLOrEmpty() ? "mcp-" + CAssetToolContext::MakeHandle() : CAssetToolContext::MakeCommandId( principal.subject, m_name, requestKey );
    CORE::CString packId = GetStringArgument( arguments, "packId" );
    CORE::CDataNodeSerializableSettings serializerSettings;

    if ( "store_ingest" == m_name )
    {
        CAssetRootedPath rooted;
        const CAssetToolRoot* root = GUCEF_NULL;
        CORE::CString vfsPath;
        CORE::CString problem;
        if ( !CAssetRootedPath::ParseAndResolve( GetStringArgument( arguments, "path" ), m_context.GetSettings().roots,
                                                 CAssetToolRoot::KindSource + "|" + CAssetToolRoot::KindStaging, rooted, root, vfsPath, problem ) )
        {
            m_context.SetError( result, "path-refused", "The path is refused: " + problem, false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CAssetIngestRequest request;
        request.sourceId = "disk";
        request.contentPath = vfsPath;
        request.keep = GetStringArgument( arguments, "keep" );
        request.locationId = GetStringArgument( arguments, "locationId" );
        request.duplicatePolicy = GetStringArgument( arguments, "duplicatePolicy" );
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.Serialize( data.request, serializerSettings );
        packId.Clear();
    }
    else
    if ( "store_ingest_resume" == m_name )
    {
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        data.request.SetAttribute( "ingestId", GetStringArgument( arguments, "ingestId" ) );
    }
    else
    if ( "sync_plan" == m_name )
    {
        // a dry run only: the mode is fixed here; a run that downloads is not started through the tools (the host refuses it too)
        CAssetLibrarySyncSpec spec;
        spec.storeId = GetStringArgument( arguments, "storeId" );
        spec.mode = CAssetLibrarySyncSpec::ModePlan;
        spec.useStoreProfile = true;
        CAssetPipelineRequest request;
        spec.ToRequest( request );
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.Serialize( data.request, serializerSettings );
        packId.Clear();
    }
    else
    if ( "harvest_clips" == m_name )
    {
        // the harvest is a job of the service over every pack with a pack index
        CAssetPipelineRequest request;
        request.operation = CAssetPipelineOperations::HarvestClips;
        request.machineCaller = true;
        request.arguments.SetName( "arguments" );
        request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.arguments.SetAttribute( "principal", principal.subject );
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.Serialize( data.request, serializerSettings );
        packId.Clear();
    }
    else
    if ( "location_verify" == m_name )
    {
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        data.request.SetAttribute( "locationId", GetStringArgument( arguments, "locationId" ) );
        packId.Clear();
    }
    else
    if ( "online_import" == m_name || "local_upload" == m_name )
    {
        CORE::CString what;
        const bool built = "online_import" == m_name ? BuildOnlineImport( arguments, data, what, result ) : BuildLocalUpload( arguments, data, what, result );
        if ( !built )
            return COM::MCP_EXECUTE_COMPLETE;
        bool confirmed = false;
        const COM::EMcpExecuteResult confirmation = CAssetPipelineChangeTool::Confirm( m_context, context, m_name, what, result, inputRequired, confirmed );
        if ( !confirmed )
            return confirmation;
        CORE::CString nextImport;
        if ( !m_context.TakeImportQuota( principal.subject, nextImport ) )
        {
            m_context.SetError( result, "busy", "The imports of today are used up; the next one is allowed at " + nextImport, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        packId.Clear();
    }
    else
    if ( CAssetPipelineOperations::IsReprocess( m_name ) )
    {
        // the reprocessing of a pack of the primary store: the service checks the pack, the scope and its limits when the job is asked
        CAssetPipelineRequest request;
        CAssetPipelineQueryTool::BuildRequest( m_context, m_name, arguments, principal, request );
        const CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
        if ( spec.HasStep( CAssetReprocessRequest::StepRedownload ) && !m_context.GetExposure().IsGroupEnabled( CAssetToolsExposure::GroupStore ) )
        {
            m_context.SetError( result, "not-enabled", "A download again of an original needs the tool group store, which is not enabled", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        packId = spec.packId;
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.Serialize( data.request, serializerSettings );
    }
    else
    {
        CAssetPipelineRequest request;
        CAssetPipelineQueryTool::BuildRequest( m_context, m_name, arguments, principal, request );
        if ( CAssetPipelineOperations::ConvertFile == m_name )
            request.arguments.SetAttribute( "jobKey", CAssetToolContext::Sha256Hex( data.commandId ).SubstrToIndex( 16, true ) );

        // the licence decides before anything is queued (the pipeline checks it again when it runs)
        if ( !request.packId.IsNULLOrEmpty() )
        {
            CAssetPipelineRequest check;
            CAssetPipelineQueryTool::BuildRequest( m_context, CAssetPipelineOperations::LicenceCheck, arguments, principal, check );
            check.operation = CAssetPipelineOperations::LicenceCheck;
            CAssetServiceDocument answer;
            const TAssetStoreStatus status = m_context.GetService().RunPipelineQuery( check, answer );
            if ( ASSETSTORE_STATUS_OK != status )
            {
                m_context.SetServiceError( result, status, answer.message, &answer.document );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            if ( !answer.document.GetAttributeValueOrChildValueByName( "conversionAllowed" ).AsBool( false, true ) )
            {
                const CORE::CString reason = answer.document.GetAttributeValueOrChildValueByName( "reason" ).AsString( CORE::CString::Empty, true );
                m_context.SetError( result, "licence-refused", "The licence record refuses the conversion of the pack" + ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason ) +
                    ". Nothing was queued; the licence record is the owner's to change", false );
                return COM::MCP_EXECUTE_COMPLETE;
            }
        }
        data.request.Clear();
        data.request.SetNodeType( GUCEF_DATATYPE_OBJECT );
        request.Serialize( data.request, serializerSettings );
    }

    CORE::CString nextAllowed;
    if ( !m_context.TakeJobQuota( principal.subject, nextAllowed ) )
    {
        m_context.SetError( result, "busy", "The jobs of today are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    CORE::CJobDefinition definition;
    definition.SetTaskTypeName( m_taskTypeName );
    definition.SetLaneName( GetLaneOfKind( m_name ) );
    CORE::CDataNode payload;
    data.ToPayload( payload );
    definition.SetPayload( payload );

    COM::CMcpJobInfo job;
    CORE::CString error;
    switch ( bridge->StartJob( principal, m_name, definition, requestKey, digest, job, error ) )
    {
        case COM::CMcpJobBridge::JOBSTART_STARTED:
        case COM::CMcpJobBridge::JOBSTART_REPEATED:
        {
            break;
        }
        case COM::CMcpJobBridge::JOBSTART_KEY_CONFLICT:
        {
            m_context.SetError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        case COM::CMcpJobBridge::JOBSTART_BUSY:
        {
            m_context.SetError( result, "busy", "Too many jobs of this caller are not done yet: wait for one to end. " + error, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        default:
        {
            m_context.SetError( result, "failed", "The job could not be started: " + error, false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    m_context.RememberJobPack( job.jobId, packId );
    UInt32 waitMs = GetUInt32Argument( arguments, "waitMs", m_context.GetSettings().defaultWaitMs );
    if ( waitMs > m_context.GetSettings().maxWaitMs )
        waitMs = m_context.GetSettings().maxWaitMs;
    COM::CIMcpJobResultBuilderPtr builder( GUCEF_NEW CAssetToolJobResultBuilder( m_context, packId ) );
    state.finished = true;
    return bridge->Wait( context, job.jobId, waitMs, result, builder );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
