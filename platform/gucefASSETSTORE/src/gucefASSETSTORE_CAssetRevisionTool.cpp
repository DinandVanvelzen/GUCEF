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

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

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

#ifndef GUCEF_COM_CMCPJOBINFO_H
#include "gucefCOM_CMcpJobInfo.h"
#define GUCEF_COM_CMCPJOBINFO_H
#endif /* GUCEF_COM_CMCPJOBINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#include "gucefASSETSTORE_CAssetRevisionPlan.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#include "gucefASSETSTORE_CAssetPipelineChangeTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H ? */

#include "gucefASSETSTORE_CAssetRevisionTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const StagingFolderName = ".revision-staging";

/** The SHA-256 of the content in lower case hexadecimal, as the entries of a revision name it */
CORE::CString
Sha256OfBuffer( const CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    CAssetDigest digest( CAssetDigest::Sha256 );
    digest.Update( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
    return digest.FinalHex();
}

Int64
GetInt64Argument( const CORE::CDataNode& arguments, const CORE::CString& name, Int64 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = arguments.GetAttributeValueOrChildValueByName( name );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsInt64( defaultValue, true );
}

/** The code of the tool for a problem code of the revision operations */
CORE::CString
CodeOfProblem( const CORE::CString& problemCode )
{GUCEF_TRACE;

    if ( CAssetRevisionPlan::ProblemRevisionConflict == problemCode )
        return "conflict";
    if ( CAssetRevisionPlan::ProblemPreviewStale == problemCode )
        return "preview-stale";
    if ( CAssetRevisionPlan::ProblemInvalidNotes == problemCode )
        return "notes-required";
    if ( CAssetRevisionPlan::ProblemLicenceRestricted == problemCode )
        return "licence-refused";
    if ( CAssetRevisionPlan::ProblemNoChange == problemCode )
        return "no-change";
    if ( CAssetRevisionPlan::ProblemNotInPack == problemCode || CAssetRevisionPlan::ProblemUnknownRevision == problemCode )
        return "invalid-arguments";
    return CORE::CString::Empty;
}

/** Whether the notes hold more than white space */
bool
HasNotes( const CORE::CString& notes )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<notes.ByteSize(); ++i )
    {
        const char c = notes.C_String()[ i ];
        if ( '\0' != c && ' ' != c && '\t' != c && '\n' != c && '\r' != c )
            return true;
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetRevisionTool::CAssetRevisionTool( CAssetToolContext& context, const CORE::CString& name )
    : CAssetToolBase( context, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevisionTool::~CAssetRevisionTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionTool::DigestOfChange( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    CORE::CDataNode copy( arguments );
    copy.DelAttribute( "apply" );
    copy.DelAttribute( "changeToken" );
    copy.DelAttribute( "requestKey" );
    return CAssetToolContext::DigestArguments( copy );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionTool::CheckOperation( const CORE::CString& operation, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetServiceInfo info;
    const TAssetStoreStatus status = m_context.GetService().GetServiceInfo( info );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "The service cannot say what it offers", GUCEF_NULL );
        return false;
    }
    CORE::CString refusal;
    if ( !info.CanUseRevisionOperation( operation, refusal ) )
    {
        m_context.SetError( result, "unsupported", "unsupported: " + refusal, false );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionTool::SetRevisionError( COM::CMcpToolResult& result, TAssetStoreStatus status, const CAssetServiceDocument& answer )
{GUCEF_TRACE;

    CORE::CString problemCode = answer.document.GetAttributeValueOrChildValueByName( "problemCode" ).AsString( CORE::CString::Empty, true );
    if ( problemCode.IsNULLOrEmpty() )
    {
        const Int32 colon = answer.message.HasChar( ':' );
        if ( colon > 0 )
            problemCode = answer.message.SubstrToIndex( (UInt32) colon, true );
    }
    const CORE::CString code = CodeOfProblem( problemCode );
    if ( code.IsNULLOrEmpty() )
    {
        m_context.SetServiceError( result, status, answer.message, &answer.document );
        return;
    }
    m_context.SetError( result, code, answer.message.IsNULLOrEmpty() ? problemCode : answer.message, false );
    CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
    if ( GUCEF_NULL != error )
    {
        error->SetAttribute( "problemCode", problemCode );
        const CORE::CDataNode* conflicts = answer.document.FindChild( "conflicts" );
        if ( GUCEF_NULL != conflicts && conflicts->GetNrOfDirectChildNodes() > 0 )
            error->AddChild( *conflicts );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionTool::BuildPublishRequest( const CORE::CDataNode& arguments    ,
                                         const CORE::CString& stageFolder    ,
                                         CAssetRevisionRequest& request      ,
                                         CORE::CString& stageRoot            ,
                                         COM::CMcpToolResult& result         )
{GUCEF_TRACE;

    request.Clear();
    request.m_packId = GetStringArgument( arguments, "storePackId" );
    request.m_notes = GetStringArgument( arguments, "notes" );

    CAssetRootedPath rooted;
    const CAssetToolRoot* root = GUCEF_NULL;
    CORE::CString folder;
    CORE::CString problem;
    if ( !CAssetRootedPath::ParseAndResolve( GetStringArgument( arguments, "sourceRooted" ), m_context.GetSettings().roots, CORE::CString::Empty,
                                             rooted, root, folder, problem ) )
    {
        m_context.SetError( result, "path-refused", "The path is refused: " + problem, false );
        return false;
    }
    if ( GUCEF_NULL == root || !root->AllowsWrites() )
    {
        m_context.SetError( result, "path-refused", "The files of a publication are read from a folder below a writable root", false );
        return false;
    }
    stageRoot = root->vfsPath;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CDataNode* assets = arguments.FindChild( "assets" );
    if ( GUCEF_NULL == assets )
    {
        m_context.SetError( result, "invalid-arguments", "assets names the assets of the publication", false );
        return false;
    }
    CORE::CDataNode::const_iterator a = assets->ConstBegin();
    while ( a != assets->ConstEnd() )
    {
        CAssetRevision item;
        item.assetId = GetStringArgument( *(*a), "storeAssetId" );
        item.parentRevision = GetInt64Argument( *(*a), "baseRevision", 0 );
        const CORE::CDataNode* files = (*a)->FindChild( "files" );
        if ( GUCEF_NULL != files )
        {
            CORE::CDataNode::const_iterator f = files->ConstBegin();
            while ( f != files->ConstEnd() )
            {
                CAssetRevisionEntry entry;
                entry.kind = GetStringArgument( *(*f), "kind" );
                entry.relativePath = GetStringArgument( *(*f), "relativePath" );
                entry.targetId = GetStringArgument( *(*f), "targetId" );
                entry.tier = entry.targetId.IsNULLOrEmpty() ? CAssetRevisionEntry::TierIntermediate : CAssetRevisionEntry::TierTarget;
                entry.removes = GetBoolArgument( *(*f), "removes", false );
                entry.cookerId = GetStringArgument( *(*f), "cookerId" );
                entry.cookerVersion = GetInt64Argument( *(*f), "cookerVersion", 0 );
                entry.baseDigest = GetStringArgument( *(*f), "baseDigest" );
                if ( !CAssetRootedPath::IsSafeRelativePath( entry.relativePath, false, false, problem ) ||
                     ( !entry.targetId.IsNULLOrEmpty() && ( entry.targetId.HasChar( '/' ) >= 0 || !CAssetRootedPath::IsSafeRelativePath( entry.targetId, false, true, problem ) ) ) )
                {
                    m_context.SetError( result, "path-refused", "The file " + entry.relativePath + " is refused: " + problem, false );
                    return false;
                }
                if ( !entry.removes )
                {
                    const CORE::CString relative = CAssetRootedPath::JoinVfsPath( rooted.relativePath, entry.GetEntryKey() );
                    const CORE::CString source = CAssetRootedPath::JoinVfsPath( folder, entry.GetEntryKey() );
                    if ( !CAssetRootedPath::IsInsideRootOnDisk( *root, relative, problem ) )
                    {
                        m_context.SetError( result, "path-refused", "The file " + entry.GetEntryKey() + " is refused: " + problem, false );
                        return false;
                    }
                    if ( !vfs.FileExists( source ) )
                    {
                        m_context.SetError( result, "not-found", "The folder has no file " + entry.GetEntryKey(), false );
                        return false;
                    }
                    if ( vfs.GetFileSize( source ) > MaxFileBytes )
                    {
                        m_context.SetError( result, "too-large", "The file " + entry.GetEntryKey() + " is larger than " + CORE::ToString( MaxFileBytes ) + " bytes", false );
                        return false;
                    }
                    CORE::CDynamicBuffer content;
                    if ( !vfs.LoadFile( content, source, "rb" ) )
                    {
                        m_context.SetError( result, "failed", "The file " + entry.GetEntryKey() + " cannot be read", true );
                        return false;
                    }
                    entry.sha256 = Sha256OfBuffer( content );
                    entry.sizeBytes = content.GetDataSize();
                    if ( !stageFolder.IsNULLOrEmpty() && !vfs.StoreAsFile( stageFolder + "/" + entry.sha256, content, 0, true ) )
                    {
                        m_context.SetError( result, "failed", "The content of " + entry.GetEntryKey() + " cannot be staged", true );
                        return false;
                    }
                }
                item.entries.push_back( entry );
                ++f;
            }
        }
        request.m_assets.push_back( item );
        ++a;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionTool::BuildMakeCurrentRequest( const CORE::CDataNode& arguments, CAssetRevisionRequest& request, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    request.Clear();
    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    CAssetRecord asset;
    const TAssetStoreStatus status = m_context.GetService().GetAsset( assetId, asset );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no asset " + assetId, GUCEF_NULL );
        return false;
    }
    Int64 base = GetInt64Argument( arguments, "baseRevision", -1 );
    if ( base < 0 )
    {
        CAssetServiceDocument revisions;
        const TAssetStoreStatus listed = m_context.GetService().GetAssetRevisions( assetId, 0, 1, revisions );
        if ( ASSETSTORE_STATUS_OK != listed )
        {
            m_context.SetServiceError( result, listed, revisions.message, &revisions.document );
            return false;
        }
        base = revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
    }
    request.m_packId = asset.m_packId;
    request.m_notes = GetStringArgument( arguments, "notes" );
    CAssetRevision item;
    item.assetId = assetId;
    item.parentRevision = base;
    item.revertsTo = GetInt64Argument( arguments, "revision", 0 );
    request.m_assets.push_back( item );
    return true;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetRevisionTool::RunWrite( COM::CMcpRequestContext& context      ,
                              const CORE::CDataNode& arguments      ,
                              COM::CMcpToolResult& result           ,
                              COM::CMcpInputRequired& inputRequired )
{GUCEF_TRACE;

    const bool publish = "revision_publish" == m_name;
    if ( !CheckOperation( publish ? CAssetServiceOperations::PublishRevision : CAssetServiceOperations::SetCurrentRevision, result ) )
        return COM::MCP_EXECUTE_COMPLETE;
    if ( !HasNotes( GetStringArgument( arguments, "notes" ) ) )
    {
        m_context.SetError( result, "notes-required", "notes are required: say what changed and why", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const CORE::CString clientName = context.GetMeta().HasClientInfo() ? context.GetMeta().GetClientInfo().name : CORE::CString::Empty;
    const bool apply = GetBoolArgument( arguments, "apply", false );

    CAssetRevisionRequest request;
    CORE::CString stageRoot;
    if ( publish ? !BuildPublishRequest( arguments, CORE::CString::Empty, request, stageRoot, result ) : !BuildMakeCurrentRequest( arguments, request, result ) )
        return COM::MCP_EXECUTE_COMPLETE;
    // who asks is the host's to say: the agent of this session
    request.m_caller = "mcp:" + principal.subject;
    request.m_machine = true;
    request.m_authorClient = clientName;

    CORE::CString assetIds;
    UInt64 contentBytes = 0;
    for ( size_t i=0; i<request.m_assets.size(); ++i )
    {
        if ( i > 0 )
            assetIds += ",";
        assetIds += request.m_assets[ i ].assetId;
        contentBytes += request.m_assets[ i ].GetTotalBytes();
    }

    if ( !apply )
    {
        request.m_mode = CAssetRevisionRequest::ModePreview;
        CAssetServiceDocument answer;
        const TAssetStoreStatus status = publish ? m_context.GetService().PublishRevision( CORE::CString::Empty, request, answer ) :
                                                   m_context.GetService().SetCurrentRevision( CORE::CString::Empty, request, answer );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            SetRevisionError( result, status, answer );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        // what would refuse the apply is told now, without a token: nobody is asked to allow what then fails
        CORE::CString refusal = answer.document.GetAttributeValueOrChildValueByName( "applyRefused" ).AsString( CORE::CString::Empty, true );
        CORE::CString nextPublication;
        if ( refusal.IsNULLOrEmpty() && !m_context.HasPublishQuota( principal.subject, nextPublication ) )
            refusal = "The publications of this day are used up; the next one is allowed at " + nextPublication;
        if ( !refusal.IsNULLOrEmpty() )
        {
            CORE::CDataNode refused( answer.document );
            refused.SetNodeType( GUCEF_DATATYPE_OBJECT );
            refused.DelAttribute( "previewDigest" );
            refused.SetAttribute( "applyRefused", refusal );
            SetNull( refused, "changeToken" );
            refused.SetAttribute( "written", false );
            SetNull( refused, "target" );
            refused.SetAttribute( "hint", "Nothing is published, and an apply would be refused now (applyRefused). Do not ask the owner; make a new preview later." );
            SetStructured( result, refused );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CDataNode payload( GUCEF_DATATYPE_OBJECT );
        payload.SetAttribute( "previewDigest", answer.document.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( CORE::CString::Empty, true ) );
        Int64 expires = 0;
        const CORE::CString token = m_context.AddPendingChange( principal.subject, m_name, DigestOfChange( arguments ), payload, expires );
        if ( token.IsNULLOrEmpty() )
        {
            m_context.SetError( result, "failed", "No change token could be made", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CDataNode document( answer.document );
        document.SetNodeType( GUCEF_DATATYPE_OBJECT );
        document.DelAttribute( "previewDigest" );
        document.SetAttribute( "changeToken", token );
        document.SetAttribute( "expiresUtc", COM::CMcpJobInfo::UnixEpochUtcMsToText( expires ) );
        document.SetAttribute( "written", false );
        SetNull( document, "target" );
        const bool unattended = m_context.GetExposure().m_unattendedPublish;
        document.SetAttribute( "confirmation", unattended ? "change-token" : "form" );
        document.SetAttribute( "hint", "Nothing is published yet. Show the plan and the notes to the owner; apply with apply true and this changeToken, "
                                       "with the same arguments; the owner confirms the publication." );
        SetStructured( result, document );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = CAssetToolContext::DigestArguments( arguments );
    if ( !requestKey.IsNULLOrEmpty() )
    {
        CORE::CDataNode outcome;
        const CORE::TCommandIdempotencyLookup found = m_context.FindWrite( principal.subject, m_name, requestKey, digest, outcome );
        if ( CORE::COMMANDIDEMPOTENCY_HIT == found )
        {
            SetStructured( result, outcome );
            result.structuredContent.SetAttribute( "replayed", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( CORE::COMMANDIDEMPOTENCY_CONFLICT == found )
        {
            m_context.SetError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    const CORE::CString token = GetStringArgument( arguments, "changeToken" );
    if ( token.IsNULLOrEmpty() )
    {
        m_context.SetError( result, "change-token-invalid", "An apply needs the changeToken of a preview: call without apply first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    // before anybody is asked: what the service or the daily quota would refuse
    {
        CORE::CString nextPublication;
        if ( !m_context.HasPublishQuota( principal.subject, nextPublication ) )
        {
            m_context.SetError( result, "busy", "The publications of this day are used up; the next one is allowed at " + nextPublication, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CAssetRevisionRequest check( request );
        check.m_mode = CAssetRevisionRequest::ModePreview;
        CAssetServiceDocument checked;
        const TAssetStoreStatus checkStatus = publish ? m_context.GetService().PublishRevision( CORE::CString::Empty, check, checked ) :
                                                        m_context.GetService().SetCurrentRevision( CORE::CString::Empty, check, checked );
        if ( ASSETSTORE_STATUS_OK != checkStatus )
        {
            SetRevisionError( result, checkStatus, checked );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        const CORE::CString refusal = checked.document.GetAttributeValueOrChildValueByName( "applyRefused" ).AsString( CORE::CString::Empty, true );
        if ( !refusal.IsNULLOrEmpty() )
        {
            m_context.SetError( result, "busy", refusal, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }

    // always confirmed: by the owner through a form, or by the change token alone when the exposure allows unattended publications
    CORE::CString what;
    if ( publish )
    {
        CORE::CString named;
        for ( size_t i=0; i<request.m_assets.size() && i<5; ++i )
            named += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + m_context.DescribeAssetForPerson( request.m_assets[ i ].assetId );
        if ( request.m_assets.size() > 5 )
            named += " and " + CORE::ToString( (UInt32) request.m_assets.size() - 5 ) + " more";
        what = "Publish new revisions of the assets " + named + " (" + CORE::ToString( contentBytes ) + " bytes of files)?";
    }
    else
        what = "Make revision " + CORE::ToString( request.m_assets[ 0 ].revertsTo ) + " of asset " + m_context.DescribeAssetForPerson( request.m_assets[ 0 ].assetId ) +
               " current again (as a new revision)?";
    what += " Notes: " + request.m_notes.SubstrToIndex( 300, true );
    bool confirmed = false;
    CORE::CString outcome;
    const COM::EMcpExecuteResult confirmation = CAssetPipelineChangeTool::ConfirmAlways( m_context, context, m_name, what, m_context.GetExposure().m_unattendedPublish,
                                                                                         result, inputRequired, confirmed, outcome );
    m_context.AddAuditNote( context, "elicitationOutcome", outcome );
    if ( !confirmed )
        return confirmation;
    CORE::CDataNode payload;
    CORE::CString problem;
    if ( !m_context.TakePendingChange( token, principal.subject, m_name, DigestOfChange( arguments ), payload, problem ) )
    {
        m_context.SetError( result, "change-token-invalid", problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString nextAllowed;
    if ( !m_context.TakePublishQuota( principal.subject, nextAllowed ) )
    {
        m_context.SetError( result, "busy", "The publications of this day are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    // the content goes to the service from a staging folder that holds it under its SHA-256
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString stageFolder;
    if ( publish )
    {
        stageFolder = CAssetRootedPath::JoinVfsPath( CAssetRootedPath::JoinVfsPath( stageRoot, StagingFolderName ), CAssetToolContext::MakeHandle() );
        vfs.CreateDir( stageFolder );
        if ( !BuildPublishRequest( arguments, stageFolder, request, stageRoot, result ) )
        {
            vfs.DeleteDir( stageFolder, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        request.m_sourceVfsFolder = stageFolder;
        request.m_caller = "mcp:" + principal.subject;
        request.m_machine = true;
        request.m_authorClient = clientName;
    }
    request.m_mode = CAssetRevisionRequest::ModeApply;
    request.m_previewDigest = payload.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( CORE::CString::Empty, true );
    const CORE::CString commandId = CAssetToolContext::MakeCommandId( principal.subject, m_name, requestKey );
    CAssetServiceDocument answer;
    const TAssetStoreStatus status = publish ? m_context.GetService().PublishRevision( commandId, request, answer ) :
                                               m_context.GetService().SetCurrentRevision( commandId, request, answer );
    if ( !stageFolder.IsNULLOrEmpty() )
        vfs.DeleteDir( stageFolder, true );

    m_context.AddAuditNote( context, "packIds", request.m_packId );
    m_context.AddAuditNote( context, "storeAssetIds", assetIds );
    m_context.AddAuditNote( context, "changeTokenDigest", CAssetToolContext::Sha256Hex( token ).SubstrToIndex( 16, true ) );
    m_context.AddAuditNote( context, "authorKind", CAssetRevisionSet::AuthorAgent );
    m_context.AddAuditNote( context, "authorClient", clientName );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        SetRevisionError( result, status, answer );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const CORE::CString setId = answer.document.GetAttributeValueOrChildValueByName( "setId" ).AsString( CORE::CString::Empty, true );
    m_context.AddAuditNote( context, "setId", setId );
    m_context.AddAuditNote( context, "jobId", answer.jobId );

    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "written", true );
    SetNull( document, "changeToken" );
    SetTextOrNull( document, "target", request.m_packId );
    document.SetAttribute( "setId", setId );
    SetTextOrNull( document, "serviceJobId", answer.jobId );
    document.SetAttribute( "storePackId", request.m_packId );
    document.SetAttribute( "authorKind", CAssetRevisionSet::AuthorAgent );
    SetTextOrNull( document, "authorClient", clientName );
    document.SetAttribute( "hint", "The change set is queued on the pack; asset_history shows the new revision and its state once the job of the set ended." );
    SetStructured( result, document );
    if ( !requestKey.IsNULLOrEmpty() )
        m_context.StoreWrite( principal.subject, m_name, requestKey, digest, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetRevisionTool::RunHistory( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    const UInt32 limit = m_context.GetPageLimit( GetUInt32Argument( arguments, "limit", 0 ) );
    const CORE::CString cursor = GetStringArgument( arguments, "cursor" );
    const UInt32 page = cursor.IsNULLOrEmpty() ? 0 : CORE::StringToUInt32( cursor, 0 );
    CAssetServiceDocument answer;
    const TAssetStoreStatus status = m_context.GetService().GetAssetRevisions( assetId, page, limit, answer );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, answer.message, &answer.document );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const CORE::CDataNode& source = answer.document;
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "storeAssetId", assetId );
    document.SetAttribute( "currentRevision", source.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true ) );
    document.SetAttribute( "latestRevision", source.GetAttributeValueOrChildValueByName( "latestRevision" ).AsInt64( 0, true ) );
    document.SetAttribute( "needsReview", source.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( false, true ) );
    document.SetAttribute( "adjusted", source.GetAttributeValueOrChildValueByName( "adjusted" ).AsBool( false, true ) );
    const UInt32 total = source.GetAttributeValueOrChildValueByName( "total" ).AsUInt32( 0, true );
    document.SetAttribute( "total", total );
    CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* revisions = source.FindChild( "revisions" );
    if ( GUCEF_NULL != revisions )
    {
        static const char* const copied[] = { "revision", "state", "setId", "kind", "parentRevision", "revertsTo", "entryCount", "totalBytes",
                                               "authorKind", "authorClient", "setState", "overlayApplied", "overlayNeedsReview" };
        CORE::CDataNode::const_iterator r = revisions->ConstBegin();
        while ( r != revisions->ConstEnd() )
        {
            CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            for ( UInt32 c=0; c<sizeof( copied ) / sizeof( copied[ 0 ] ); ++c )
            {
                const CORE::CVariant& value = (*r)->GetAttributeValueOrChildValueByName( copied[ c ] );
                if ( !value.IsNULLOrEmpty() )
                    item->SetAttribute( copied[ c ], value );
            }
            const Int64 created = (*r)->GetAttributeValueOrChildValueByName( "createdMs" ).AsInt64( 0, true );
            if ( created > 0 )
                item->SetAttribute( "createdUtc", COM::CMcpJobInfo::UnixEpochUtcMsToText( created ) );
            const CORE::CString notes = (*r)->GetAttributeValueOrChildValueByName( "notes" ).AsString( CORE::CString::Empty, true );
            if ( notes.IsNULLOrEmpty() )
                SetNull( *item, "notes" );
            else
                item->AddChild( MakeUntrusted( "revision notes", notes ) )->SetName( "notes" );
            CORE::CString::StringVector entries;
            (*r)->GetValuesOfChildByName( "entries", entries );
            item->SetValuesOfChildByName( "entries", entries );
            ++r;
        }
    }
    if ( ( (UInt64) page + 1 ) * limit < total )
        document.SetAttribute( "nextCursor", CORE::ToString( page + 1 ) );
    else
        SetNull( document, "nextCursor" );
    document.SetAttribute( "truncated", false );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetRevisionTool::RunGet( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    const Int64 revision = GetInt64Argument( arguments, "revision", 0 );
    const CORE::CString entry = GetStringArgument( arguments, "entry" );
    if ( !entry.IsNULLOrEmpty() && !CheckOperation( CAssetServiceOperations::GetRevisionFile, result ) )
        return COM::MCP_EXECUTE_COMPLETE;

    // the revision from the pages of the history, newest first
    CORE::CDataNode found;
    bool hasFound = false;
    Int64 current = 0;
    for ( UInt32 page=0; page<1000 && !hasFound; ++page )
    {
        CAssetServiceDocument answer;
        const TAssetStoreStatus status = m_context.GetService().GetAssetRevisions( assetId, page, 200, answer );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, answer.message, &answer.document );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        current = answer.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
        const CORE::CDataNode* revisions = answer.document.FindChild( "revisions" );
        if ( GUCEF_NULL == revisions || 0 == revisions->GetNrOfDirectChildNodes() )
            break;
        CORE::CDataNode::const_iterator r = revisions->ConstBegin();
        while ( r != revisions->ConstEnd() && !hasFound )
        {
            if ( (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true ) == revision )
            {
                found = *(*r);
                hasFound = true;
            }
            ++r;
        }
    }
    if ( !hasFound && 0 != revision )
    {
        m_context.SetError( result, "not-found", "The asset " + assetId + " has no revision " + CORE::ToString( revision ), false );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "storeAssetId", assetId );
    document.SetAttribute( "revision", revision );
    document.SetAttribute( "current", revision == current );
    if ( hasFound )
    {
        static const char* const copied[] = { "state", "setId", "kind", "parentRevision", "revertsTo", "entryCount", "totalBytes", "authorKind", "authorClient", "setState" };
        for ( UInt32 c=0; c<sizeof( copied ) / sizeof( copied[ 0 ] ); ++c )
        {
            const CORE::CVariant& value = found.GetAttributeValueOrChildValueByName( copied[ c ] );
            if ( !value.IsNULLOrEmpty() )
                document.SetAttribute( copied[ c ], value );
        }
        const CORE::CString notes = found.GetAttributeValueOrChildValueByName( "notes" ).AsString( CORE::CString::Empty, true );
        if ( notes.IsNULLOrEmpty() )
            SetNull( document, "notes" );
        else
            document.AddChild( MakeUntrusted( "revision notes", notes ) )->SetName( "notes" );
        CORE::CString::StringVector entries;
        found.GetValuesOfChildByName( "entries", entries );
        document.SetValuesOfChildByName( "entries", entries );
    }
    else
    {
        // revision 0 is the plain conversion of the original: it has no files of its own
        document.SetAttribute( "state", current == 0 ? CAssetRevision::StateCurrent : CAssetRevision::StateSuperseded );
        document.SetValuesOfChildByName( "entries", CORE::CString::StringVector() );
    }

    if ( !entry.IsNULLOrEmpty() )
    {
        CORE::CString reason;
        if ( !m_context.GetGate().IsStoreAssetAllowed( assetId, reason ) )
        {
            CORE::CDataNode* content = document.AddChild( "content", GUCEF_DATATYPE_OBJECT );
            content->SetAttribute( "entry", entry );
            content->SetAttribute( "withheld", true );
            content->SetAttribute( "reason", reason );
        }
        else
        {
            // a part that fits the result: base 64 takes 4 bytes for 3
            const UInt32 maxBytes = m_context.GetMaxResultBytes();
            UInt32 fits = maxBytes > 2048 ? ( ( maxBytes - 2048 ) / 4 ) * 3 : 1024;
            UInt32 length = GetUInt32Argument( arguments, "length", fits );
            if ( length > fits )
                length = fits;
            const UInt64 offset = (UInt64) GetInt64Argument( arguments, "offset", 0 );
            CAssetServiceDocument answer;
            const TAssetStoreStatus status = m_context.GetService().GetRevisionFile( assetId, revision, entry, offset, length, answer );
            if ( ASSETSTORE_STATUS_OK != status )
            {
                m_context.SetServiceError( result, status, answer.message, &answer.document );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            CORE::CDataNode* content = document.AddChild( "content", GUCEF_DATATYPE_OBJECT );
            content->SetAttribute( "entry", entry );
            content->SetAttribute( "withheld", false );
            content->SetAttribute( "offset", offset );
            const UInt64 got = answer.document.GetAttributeValueOrChildValueByName( "length" ).AsUInt64( 0, true );
            const UInt64 size = answer.document.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsUInt64( 0, true );
            content->SetAttribute( "length", got );
            content->SetAttribute( "sizeBytes", size );
            content->SetAttribute( "sha256", answer.document.GetAttributeValueOrChildValueByName( "sha256" ).AsString( CORE::CString::Empty, true ) );
            content->SetAttribute( "data", answer.document.GetAttributeValueOrChildValueByName( "data" ).AsString( CORE::CString::Empty, true ) );
            if ( offset + got < size )
                content->SetAttribute( "nextOffset", offset + got );
            else
                SetNull( *content, "nextOffset" );
        }
    }
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetRevisionTool::Compute( COM::CMcpRequestContext& context      ,
                             const CORE::CDataNode& arguments      ,
                             COM::CMcpToolResult& result           ,
                             COM::CMcpInputRequired& inputRequired ,
                             SCallState& state                     )
{GUCEF_TRACE;

    if ( "changes_list" == m_name || "changes_discard" == m_name )
    {
        m_context.SetError( result, "no-working-copy", "This host has no working copies of a workbench session: nothing is pending here. "
                                                       "Publish adjustment files from a folder with revision_publish", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( "asset_history" == m_name || "revision_get" == m_name )
    {
        if ( !CheckOperation( CAssetServiceOperations::GetAssetRevisions, result ) )
            return COM::MCP_EXECUTE_COMPLETE;
        return "asset_history" == m_name ? RunHistory( arguments, result ) : RunGet( arguments, result );
    }
    return RunWrite( context, arguments, result, inputRequired );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
