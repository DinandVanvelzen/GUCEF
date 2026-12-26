/*
 *  AssetWorkbenchLib: the MCP tools of the workbench for its working copies: changes_list, changes_discard, changes_rebase,
 *  revision_publish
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CMCPJOBINFO_H
#include "gucefCOM_CMcpJobInfo.h"
#define GUCEF_COM_CMCPJOBINFO_H
#endif /* GUCEF_COM_CMCPJOBINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#include "gucefASSETSTORE_CAssetPipelineChangeTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolsAccessPolicy.h"

#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskData.h"
#include "AssetWorkbenchLib_CWorkbenchPublishTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The publication as a task of the pool of the change set; the thread of the tool waits for it, the interface does not */
bool
PublishOnPool( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service,
               const CWorkbenchChangeSet::SPublishRequest& request, CWorkbenchChangeSet::SPublishResult& result )
{
    const CORE::CFutureResult future = CWorkbenchChangeSet::PublishAsync( changes, service, request );
    try
    {
        future.Await();
    }
    catch ( ... )
    {
    }
    const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( future );
    if ( GUCEF_NULL == data || !data->done )
    {
        result = CWorkbenchChangeSet::SPublishResult();
        result.code = CWorkbenchChangeSet::ResultFailed;
        result.message = "the publication task did not run to its end";
        return false;
    }
    result = data->result;
    return data->succeeded;
}

/** The entry keys as a member of the document, and as part of the text of a plan */
CORE::CString
AddKeys( CORE::CDataNode& document, const CORE::CString& name, const CORE::CString::StringVector& keys )
{
    CORE::CString::StringVector values( keys );
    CORE::CDataNode* list = document.AddChild( name, GUCEF_DATATYPE_ARRAY );
    CORE::CString text = name + "=";
    for ( size_t i=0; i<values.size(); ++i )
    {
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values[ i ] ) );
        text += values[ i ] + ";";
    }
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchPublishTool::CWorkbenchPublishTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name )
    : CWorkbenchTool( runtime, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPublishTool::~CWorkbenchPublishTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPublishTool::DigestOfChange( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    CORE::CDataNode copy( arguments );
    copy.DelAttribute( "apply" );
    copy.DelAttribute( "changeToken" );
    copy.DelAttribute( "requestKey" );
    return ASSETSTORE::CAssetToolContext::DigestArguments( copy );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPublishTool::DescribeCopies( const TAssetWorkingCopyVector& copies, UInt32 maxItems, CORE::CDataNode& items )
{GUCEF_TRACE;

    items.SetNodeType( GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<copies.size() && i<maxItems; ++i )
    {
        const CAssetWorkingCopy& copy = copies[ i ];
        CORE::CDataNode* item = items.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        SetTextOrNull( *item, "storeAssetId", copy.assetId );
        SetTextOrNull( *item, "storePackId", copy.packId );
        item->SetAttribute( "assetPath", copy.assetPath );
        if ( copy.baseRevision < 0 )
            SetNull( *item, "baseRevision" );
        else
            item->SetAttribute( "baseRevision", copy.baseRevision );
        item->SetAttribute( "state", copy.state );
        SetTextOrNull( *item, "setId", CAssetWorkingCopy::StatePublishing == copy.state ? copy.setId : CORE::CString::Empty );
        SetTextOrNull( *item, "problem", copy.problem );
        if ( copy.publishedRevision > 0 )
            item->SetAttribute( "publishedRevision", copy.publishedRevision );
        CAssetWorkingCopy::TChangeVector changes;
        copy.GetChanges( changes );
        UInt64 bytes = 0;
        CORE::CDataNode* list = item->AddChild( "changes", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<changes.size(); ++c )
        {
            const CAssetWorkingCopy::SChange& change = changes[ c ];
            CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "entry", change.entryKey );
            node->SetAttribute( "kind", change.kind );
            node->SetAttribute( "tier", change.tier );
            SetTextOrNull( *node, "targetId", change.targetId );
            node->SetAttribute( "change", change.change );
            node->SetAttribute( "sizeBytes", change.sizeBytes );
            node->SetAttribute( "baseSizeBytes", change.baseSizeBytes );
            bytes += change.sizeBytes;
        }
        item->SetAttribute( "changedBytes", bytes );
        item->SetAttribute( "totalBytes", copy.GetTotalBytes() );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPublishTool::DescribePublication( const CWorkbenchChangeSet::SPublishResult& publication, CORE::CDataNode& document )
{GUCEF_TRACE;

    SetTextOrNull( document, "groupId", publication.groupId );
    document.SetAttribute( "uploadBytes", publication.uploadBytes );
    document.SetAttribute( "totalBytes", publication.totalBytes );
    CORE::CDataNode* packs = document.AddChild( "packs", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<publication.packs.size(); ++p )
    {
        const CWorkbenchChangeSet::SPackPublication& pack = publication.packs[ p ];
        CORE::CDataNode* node = packs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "storePackId", pack.packId );
        node->SetAttribute( "result", pack.code );
        SetTextOrNull( *node, "message", pack.message );
        if ( !pack.applyRefused.IsNULLOrEmpty() )
            node->SetAttribute( "applyRefused", pack.applyRefused );
        SetTextOrNull( *node, "setId", pack.setId );
        SetTextOrNull( *node, "serviceJobId", pack.jobId );
        node->SetAttribute( "uploadBytes", pack.uploadBytes );
        node->SetAttribute( "totalBytes", pack.totalBytes );
        CORE::CString::StringVector ids( pack.assetIds );
        node->SetValuesOfChildByName( "storeAssetIds", ids );
        const CORE::CDataNode* assets = pack.preview.FindChild( "assets" );
        if ( GUCEF_NULL != assets )
            node->AddChild( *assets );
        const CORE::CDataNode* plan = pack.preview.FindChild( "plan" );
        if ( GUCEF_NULL != plan )
            node->AddChild( *plan );
        if ( pack.conflicts.GetNrOfDirectChildNodes() > 0 )
            node->AddChild( pack.conflicts );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPublishTool::GetApplyRefusal( const CWorkbenchChangeSet::SPublishResult& preview, const CORE::CString& subject ) const
{GUCEF_TRACE;

    for ( size_t p=0; p<preview.packs.size(); ++p )
        if ( !preview.packs[ p ].applyRefused.IsNULLOrEmpty() )
            return preview.packs[ p ].applyRefused;
    CORE::CString nextAllowed;
    if ( !m_context.HasPublishQuota( subject, nextAllowed ) )
        return "The publications of this day are used up; the next one is allowed at " + nextAllowed;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPublishTool::SelectCopies( const CORE::CDataNode& arguments, CORE::CString::StringVector& servicePaths, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    servicePaths.clear();
    CORE::CString::StringVector assetIds;
    GetStringListArgument( arguments, "assets", assetIds );
    const CORE::CString single = GetStringArgument( arguments, "storeAssetId" );
    if ( !single.IsNULLOrEmpty() )
        assetIds.push_back( single );
    if ( assetIds.empty() )
        return true;
    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    for ( size_t i=0; i<assetIds.size(); ++i )
    {
        CAssetWorkingCopy copy;
        if ( changeSet.IsNULL() || !changeSet->FindCopyOfAsset( assetIds[ i ], copy ) )
        {
            SetToolError( result, "not-found", "The workbench has no working copy of the asset " + assetIds[ i ] + ": changes_list names those it has", false );
            return false;
        }
        servicePaths.push_back( copy.servicePath );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPublishTool::Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem )
{GUCEF_TRACE;

    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    if ( changeSet.IsNULL() || !changeSet->IsOpen() )
    {
        code = "no-working-copy";
        problem = "This workbench keeps no working copies";
        return false;
    }
    // a change set with the service ended or not: asked here, on the pool, not on the main thread
    const ASSETSTORE::TAssetStoreServicePtr& service = m_context.GetServicePtr();
    if ( "changes_list" == m_name && !service.IsNULL() && changeSet->IsPublishing() )
        changeSet->Refresh( m_context.GetService() );
    return true;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CWorkbenchPublishTool::Compute( COM::CMcpRequestContext& context      ,
                                const CORE::CDataNode& arguments      ,
                                COM::CMcpToolResult& result           ,
                                COM::CMcpInputRequired& inputRequired ,
                                SCallState& state                     )
{GUCEF_TRACE;

    if ( m_runtime->IsClosed() )
    {
        SetToolError( result, "backend-unavailable", "The session tools are being stopped; try again later", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( "revision_publish" == m_name )
        return RunPublish( context, arguments, result, inputRequired );
    if ( "changes_rebase" == m_name )
        return RunRebase( context, arguments, result, inputRequired );
    if ( "changes_discard" == m_name )
    {
        // always confirmed, whatever confirmWrites says: the changes are gone afterwards
        CORE::CString::StringVector entries;
        GetStringListArgument( arguments, "entries", entries );
        const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
        CAssetWorkingCopy named;
        TWorkbenchChangeSetPtr held = m_runtime->GetChangeSet();
        const bool known = !held.IsNULL() && held->FindCopyOfAsset( assetId, named );
        CORE::CString what = "Discard " + ( entries.empty() ? CORE::CString( "every change" ) : CORE::UInt32ToString( (UInt32) entries.size() ) + " changed files" ) +
                             " of the working copy of " + ( known ? CORE::ExtractFilename( named.assetPath ) + " (" + assetId + ")" : "asset " + assetId ) +
                             "? The edits are lost.";
        bool confirmed = false;
        CORE::CString outcome;
        const COM::EMcpExecuteResult confirmation = ASSETSTORE::CAssetPipelineChangeTool::ConfirmAlways( m_context, context, m_name, what, false, result,
                                                                                                          inputRequired, confirmed, outcome );
        m_context.AddAuditNote( context, "elicitationOutcome", outcome );
        if ( !confirmed )
            return confirmation;
    }
    return CWorkbenchTool::Compute( context, arguments, result, inputRequired, state );
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CWorkbenchPublishTool::RunPublish( COM::CMcpRequestContext& context      ,
                                   const CORE::CDataNode& arguments      ,
                                   COM::CMcpToolResult& result           ,
                                   COM::CMcpInputRequired& inputRequired )
{GUCEF_TRACE;

    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    if ( changeSet.IsNULL() || !changeSet->IsOpen() )
    {
        SetToolError( result, "no-working-copy", "This workbench keeps no working copies", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const ASSETSTORE::TAssetStoreServicePtr& service = m_context.GetServicePtr();
    if ( service.IsNULL() )
    {
        SetToolError( result, "backend-unavailable", "No asset store service is connected", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const CORE::CString clientName = GetClientName( context );
    CWorkbenchChangeSet::SPublishRequest request;
    request.notes = GetStringArgument( arguments, "notes" );
    request.caller = "mcp:" + principal.subject;
    request.machine = true;
    request.authorClient = clientName;
    // the arguments first, then the service
    const CORE::CString& notes = request.notes;
    bool hasNotes = false;
    for ( UInt32 i=0; i+1<notes.ByteSize() && !hasNotes; ++i )
    {
        const char c = notes.C_String()[ i ];
        hasNotes = ' ' != c && '\t' != c && '\r' != c && '\n' != c;
    }
    if ( !hasNotes )
    {
        SetToolError( result, CWorkbenchChangeSet::ResultNotesRequired, "notes are required: say what changed and why", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( !SelectCopies( arguments, request.servicePaths, result ) )
        return COM::MCP_EXECUTE_COMPLETE;
    ASSETSTORE::CIAssetStoreService& store = m_context.GetService();
    CORE::CString code;
    CORE::CString message;
    if ( !CWorkbenchChangeSet::CheckService( store, code, message ) )
    {
        SetToolError( result, CWorkbenchChangeSet::ResultTooOld == code ? CORE::CString( "unsupported" ) : code, "unsupported: " + message,
                      CWorkbenchChangeSet::ResultUnavailable == code );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    if ( !GetBoolArgument( arguments, "apply", false ) )
    {
        CWorkbenchChangeSet::SPublishResult preview;
        if ( !PublishOnPool( changeSet, service, request, preview ) )
        {
            SetToolError( result, preview.code, preview.message, false );
            CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
            if ( GUCEF_NULL != error )
                DescribePublication( preview, *error );
            NameWayOutOfConflict( preview.code, result );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        // what would refuse the apply is told now, without a token: nobody is asked to allow what then fails
        const CORE::CString refusal = GetApplyRefusal( preview, principal.subject );
        if ( !refusal.IsNULLOrEmpty() )
        {
            CORE::CDataNode refused( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            DescribePublication( preview, refused );
            refused.SetAttribute( "applyRefused", refusal );
            SetNull( refused, "changeToken" );
            refused.SetAttribute( "written", false );
            SetNull( refused, "target" );
            refused.SetAttribute( "hint", "Nothing is published, and an apply would be refused now (applyRefused). Do not ask the owner; make a new preview later." );
            SetStructured( result, refused );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CDataNode payload( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* digests = payload.AddChild( "previewDigests", GUCEF_DATATYPE_OBJECT );
        for ( size_t p=0; p<preview.packs.size(); ++p )
            digests->SetAttribute( preview.packs[ p ].packId, preview.packs[ p ].previewDigest );
        payload.SetAttribute( "uploadBytes", preview.uploadBytes );
        Int64 expires = 0;
        const CORE::CString token = m_context.AddPendingChange( principal.subject, m_name, DigestOfChange( arguments ), payload, expires );
        if ( token.IsNULLOrEmpty() )
        {
            SetToolError( result, "failed", "No change token could be made", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        DescribePublication( preview, document );
        document.SetAttribute( "changeToken", token );
        document.SetAttribute( "expiresUtc", COM::CMcpJobInfo::UnixEpochUtcMsToText( expires ) );
        document.SetAttribute( "written", false );
        SetNull( document, "target" );
        document.SetAttribute( "confirmation", m_context.GetExposure().m_unattendedPublish ? "change-token" : "form" );
        document.SetAttribute( "hint", "Nothing is published yet. Show the plan and the notes to the owner; apply with apply true and this changeToken, "
                                       "with the same arguments; the owner confirms the publication." );
        SetStructured( result, document );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = ASSETSTORE::CAssetToolContext::DigestArguments( arguments );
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
            SetToolError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    const CORE::CString token = GetStringArgument( arguments, "changeToken" );
    if ( token.IsNULLOrEmpty() )
    {
        SetToolError( result, "change-token-invalid", "An apply needs the changeToken of a preview: call without apply first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    // before anybody is asked: what the service or the daily quota would refuse
    {
        CWorkbenchChangeSet::SPublishResult check;
        if ( !PublishOnPool( changeSet, service, request, check ) )
        {
            SetToolError( result, check.code, check.message, CWorkbenchChangeSet::ResultBusy == check.code );
            CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
            if ( GUCEF_NULL != error )
                DescribePublication( check, *error );
            NameWayOutOfConflict( check.code, result );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        const CORE::CString refusal = GetApplyRefusal( check, principal.subject );
        if ( !refusal.IsNULLOrEmpty() )
        {
            SetToolError( result, CWorkbenchChangeSet::ResultBusy, refusal, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }

    // the person who confirms is told what goes: the assets and how many files of each
    TAssetWorkingCopyVector copies;
    changeSet->List( copies, true );
    CORE::CString assets;
    UInt32 named = 0;
    UInt32 more = 0;
    for ( size_t c=0; c<copies.size(); ++c )
    {
        bool chosen = request.servicePaths.empty();
        for ( size_t p=0; p<request.servicePaths.size() && !chosen; ++p )
            chosen = request.servicePaths[ p ] == copies[ c ].servicePath;
        if ( !chosen )
            continue;
        if ( named >= 5 )
        {
            ++more;
            continue;
        }
        CAssetWorkingCopy::TChangeVector changes;
        copies[ c ].GetChanges( changes );
        assets += ( 0 == named ? CORE::CString::Empty : CORE::CString( ", " ) ) + CORE::ExtractFilename( copies[ c ].assetPath ) +
                  " (" + CORE::UInt32ToString( (UInt32) changes.size() ) + ( 1 == changes.size() ? " file)" : " files)" );
        ++named;
    }
    if ( more > 0 )
        assets += " and " + CORE::UInt32ToString( more ) + " more";
    CORE::CString what = "Publish new revisions of " + ( assets.IsNULLOrEmpty() ? CORE::CString( "the working copies with changes" ) : assets ) +
                         "? Notes: " + request.notes.SubstrToIndex( 300, true );
    bool confirmed = false;
    CORE::CString outcome;
    const COM::EMcpExecuteResult confirmation = ASSETSTORE::CAssetPipelineChangeTool::ConfirmAlways( m_context, context, m_name, what, m_context.GetExposure().m_unattendedPublish,
                                                                                                      result, inputRequired, confirmed, outcome );
    m_context.AddAuditNote( context, "elicitationOutcome", outcome );
    if ( !confirmed )
        return confirmation;
    CORE::CDataNode payload;
    CORE::CString problem;
    if ( !m_context.TakePendingChange( token, principal.subject, m_name, DigestOfChange( arguments ), payload, problem ) )
    {
        SetToolError( result, "change-token-invalid", problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString nextAllowed;
    if ( !m_context.TakePublishQuota( principal.subject, nextAllowed ) )
    {
        SetToolError( result, "busy", "The publications of this day are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const CORE::CDataNode* digests = payload.FindChild( "previewDigests" );
    if ( GUCEF_NULL != digests )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = digests->AttributeBegin();
        while ( a != digests->AttributeEnd() )
        {
            request.previewDigests[ (*a).first ] = (*a).second.AsString( CORE::CString::Empty, true );
            ++a;
        }
    }
    request.apply = true;
    request.commandId = ASSETSTORE::CAssetToolContext::MakeCommandId( principal.subject, m_name, requestKey );
    CWorkbenchChangeSet::SPublishResult published;
    const bool ok = PublishOnPool( changeSet, service, request, published );
    m_context.AddAuditNote( context, "changeTokenDigest", ASSETSTORE::CAssetToolContext::Sha256Hex( token ).SubstrToIndex( 16, true ) );
    m_context.AddAuditNote( context, "authorKind", ASSETSTORE::CAssetRevisionSet::AuthorAgent );
    m_context.AddAuditNote( context, "authorClient", clientName );
    CORE::CString packIds;
    CORE::CString setIds;
    for ( size_t p=0; p<published.packs.size(); ++p )
    {
        packIds += ( 0 == p ? CORE::CString::Empty : CORE::CString( "," ) ) + published.packs[ p ].packId;
        if ( !published.packs[ p ].setId.IsNULLOrEmpty() )
            setIds += ( setIds.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "," ) ) + published.packs[ p ].setId;
    }
    m_context.AddAuditNote( context, "packIds", packIds );
    m_context.AddAuditNote( context, "setId", setIds );
    if ( !ok )
    {
        SetToolError( result, published.code, published.message, false );
        CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
        if ( GUCEF_NULL != error )
            DescribePublication( published, *error );
        NameWayOutOfConflict( published.code, result );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "written", true );
    SetNull( document, "changeToken" );
    SetTextOrNull( document, "target", packIds );
    DescribePublication( published, document );
    document.SetAttribute( "authorKind", ASSETSTORE::CAssetRevisionSet::AuthorAgent );
    SetTextOrNull( document, "authorClient", clientName );
    document.SetAttribute( "hint", "The change sets are queued on their packs; changes_list shows the working copies as publishing until their jobs ended, "
                                   "asset_history the new revisions." );
    SetStructured( result, document );
    if ( !requestKey.IsNULLOrEmpty() )
        m_context.StoreWrite( principal.subject, m_name, requestKey, digest, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPublishTool::NameWayOutOfConflict( const CORE::CString& code, COM::CMcpToolResult& result ) const
{GUCEF_TRACE;

    if ( CWorkbenchChangeSet::ResultConflict != code ||
         !CWorkbenchToolsAccessPolicy::IsWorkbenchToolVisible( m_context.GetExposure(), *m_runtime, "changes_rebase" ) )
        return;
    CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
    if ( GUCEF_NULL == error )
        return;
    const CORE::CString hint = " Call changes_rebase with the storeAssetId of each asset in conflict, then make a new preview of revision_publish.";
    CORE::CString message = error->GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
    if ( !message.IsNULLOrEmpty() && !message.EndsWith( "." ) )
        message += ".";
    error->SetAttribute( "message", message + hint );
    error->SetAttribute( "resolveWith", "changes_rebase" );
    // the text form of the result says the same
    for ( size_t c=0; c<result.content.size(); ++c )
    {
        if ( COM::CMcpContent::MCP_CONTENT_TEXT == result.content[ c ].type )
        {
            result.content[ c ].text += ( result.content[ c ].text.EndsWith( "." ) ? "" : "." ) + hint;
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CWorkbenchPublishTool::RunRebase( COM::CMcpRequestContext& context      ,
                                  const CORE::CDataNode& arguments      ,
                                  COM::CMcpToolResult& result           ,
                                  COM::CMcpInputRequired& inputRequired )
{GUCEF_TRACE;

    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    if ( changeSet.IsNULL() || !changeSet->IsOpen() )
    {
        SetToolError( result, "no-working-copy", "This workbench keeps no working copies", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const ASSETSTORE::TAssetStoreServicePtr& service = m_context.GetServicePtr();
    if ( service.IsNULL() )
    {
        SetToolError( result, "backend-unavailable", "No asset store service is connected", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    CAssetWorkingCopy copy;
    if ( assetId.IsNULLOrEmpty() || !changeSet->FindCopyOfAsset( assetId, copy ) )
    {
        SetToolError( result, "not-found", "The workbench has no working copy of the asset " + assetId + ": changes_list names those it has", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const bool apply = GetBoolArgument( arguments, "apply", false );
    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = ASSETSTORE::CAssetToolContext::DigestArguments( arguments );
    if ( apply && !requestKey.IsNULLOrEmpty() )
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
            SetToolError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    if ( changeSet->HasUnsavedEdits( copy.servicePath ) )
    {
        SetToolError( result, "not-possible", "The open rig edit of the asset has steps that are not saved, which a rebase would lose: "
                                              "rig_save (or rig_undo) first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    ASSETSTORE::CIAssetStoreService& store = m_context.GetService();
    CORE::CString code;
    CORE::CString message;
    if ( !CWorkbenchChangeSet::CheckService( store, code, message ) )
    {
        SetToolError( result, CWorkbenchChangeSet::ResultTooOld == code ? CORE::CString( "unsupported" ) : code, "unsupported: " + message,
                      CWorkbenchChangeSet::ResultUnavailable == code );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CWorkbenchChangeSet::SRebasePlan plan;
    CORE::CString problem;
    if ( !changeSet->PlanRebase( store, copy.serviceKey, copy.servicePath, plan, problem ) )
    {
        SetToolError( result, "failed", "The rebase cannot be planned: " + problem, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "storeAssetId", assetId );
    document.SetAttribute( "assetPath", copy.assetPath );
    document.SetAttribute( "fromRevision", plan.fromRevision );
    document.SetAttribute( "toRevision", plan.toRevision );
    CORE::CString planText = CORE::ToString( plan.fromRevision ) + ">" + CORE::ToString( plan.toRevision ) + "|";
    planText += AddKeys( document, "kept", plan.kept );
    planText += AddKeys( document, "replaces", plan.replaces );
    planText += AddKeys( document, "updated", plan.updated );
    planText += AddKeys( document, "removed", plan.removed );
    const CORE::CString planDigest = ASSETSTORE::CAssetToolContext::Sha256Hex( planText );
    if ( plan.fromRevision == plan.toRevision )
    {
        document.SetAttribute( "written", false );
        SetNull( document, "changeToken" );
        SetNull( document, "target" );
        document.SetAttribute( "upToDate", true );
        document.SetAttribute( "hint", "The working copy is based on the current revision: there is nothing to rebase." );
        SetStructured( result, document );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    if ( !apply )
    {
        CORE::CDataNode payload( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        payload.SetAttribute( "planDigest", planDigest );
        Int64 expires = 0;
        const CORE::CString token = m_context.AddPendingChange( principal.subject, m_name, DigestOfChange( arguments ), payload, expires );
        if ( token.IsNULLOrEmpty() )
        {
            SetToolError( result, "failed", "No change token could be made", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        document.SetAttribute( "written", false );
        document.SetAttribute( "changeToken", token );
        document.SetAttribute( "expiresUtc", COM::CMcpJobInfo::UnixEpochUtcMsToText( expires ) );
        SetNull( document, "target" );
        document.SetAttribute( "confirmation", m_context.GetExposure().m_unattendedPublish ? "change-token" : "form" );
        document.SetAttribute( "hint", "Nothing is changed yet. The files of 'kept' stay as they are here; those of 'replaces' were also changed in the revisions "
                                       "since the base, and the next publication replaces what is there. Show this to the owner; apply with apply true and "
                                       "this changeToken." );
        SetStructured( result, document );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    const CORE::CString token = GetStringArgument( arguments, "changeToken" );
    if ( token.IsNULLOrEmpty() )
    {
        SetToolError( result, "change-token-invalid", "An apply needs the changeToken of a preview: call without apply first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString what = "Rebase the working copy of " + CORE::ExtractFilename( copy.assetPath ) + " from revision " + CORE::ToString( plan.fromRevision ) +
                         " onto revision " + CORE::ToString( plan.toRevision ) + "? " + CORE::UInt32ToString( (UInt32) plan.kept.size() ) +
                         ( 1 == plan.kept.size() ? " changed file stays." : " changed files stay." );
    if ( !plan.replaces.empty() )
    {
        what += " The next publication then replaces what was published since in:";
        for ( size_t i=0; i<plan.replaces.size() && i<5; ++i )
            what += ( 0 == i ? CORE::CString( " " ) : CORE::CString( ", " ) ) + CORE::ExtractFilename( plan.replaces[ i ] );
        if ( plan.replaces.size() > 5 )
            what += " and " + CORE::UInt32ToString( (UInt32) plan.replaces.size() - 5 ) + " more";
    }
    bool confirmed = false;
    CORE::CString outcome;
    const COM::EMcpExecuteResult confirmation = ASSETSTORE::CAssetPipelineChangeTool::ConfirmAlways( m_context, context, m_name, what, m_context.GetExposure().m_unattendedPublish,
                                                                                                      result, inputRequired, confirmed, outcome );
    m_context.AddAuditNote( context, "elicitationOutcome", outcome );
    if ( !confirmed )
        return confirmation;
    CORE::CDataNode payload;
    if ( !m_context.TakePendingChange( token, principal.subject, m_name, DigestOfChange( arguments ), payload, problem ) )
    {
        SetToolError( result, "change-token-invalid", problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( planDigest != payload.GetAttributeValueOrChildValueByName( "planDigest" ).AsString( CORE::CString::Empty, true ) )
    {
        SetToolError( result, CWorkbenchChangeSet::ResultPreviewStale, "The rebase is not the one of the preview any more: make a new preview", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString nextAllowed;
    if ( !m_context.TakeSessionEditQuota( principal.subject, nextAllowed ) )
    {
        SetToolError( result, "busy", "The session edits of this hour are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( !changeSet->Rebase( store, copy.serviceKey, copy.servicePath, problem, plan.toRevision ) )
    {
        SetToolError( result, "failed", "The rebase did not work: " + problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    m_context.AddAuditNote( context, "changeTokenDigest", ASSETSTORE::CAssetToolContext::Sha256Hex( token ).SubstrToIndex( 16, true ) );
    document.SetAttribute( "written", true );
    SetNull( document, "changeToken" );
    document.SetAttribute( "target", assetId );
    document.SetAttribute( "remainingChanges", changeSet->CountChanges( copy.serviceKey, copy.servicePath ) );
    document.SetAttribute( "hint", "The working copy is based on the current revision now. Make a new preview of revision_publish." );
    SetStructured( result, document );
    if ( !requestKey.IsNULLOrEmpty() )
        m_context.StoreWrite( principal.subject, m_name, requestKey, digest, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchPublishTool::Run( CWorkbenchAutomation& automation                          ,
                            const CORE::CDataNode& arguments                          ,
                            SCall& call                                               ,
                            bool lastTurn                                             ,
                            COM::CMcpToolResult& result                               ,
                            ASSETSTORE::CAssetToolContext::TContentTagVector& tags    )
{GUCEF_TRACE;

    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    if ( changeSet.IsNULL() )
    {
        SetToolError( result, "no-working-copy", "This workbench keeps no working copies", false );
        return STEP_DONE;
    }
    if ( "changes_list" == m_name )
    {
        TAssetWorkingCopyVector copies;
        changeSet->List( copies, true );
        const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
        if ( !assetId.IsNULLOrEmpty() )
        {
            TAssetWorkingCopyVector selected;
            for ( size_t i=0; i<copies.size(); ++i )
                if ( copies[ i ].assetId == assetId )
                    selected.push_back( copies[ i ] );
            copies = selected;
        }
        CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        const UInt32 limit = m_context.GetPageLimit( GetUInt32Argument( arguments, "limit", 0 ) );
        CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
        DescribeCopies( copies, limit, *items );
        document.SetAttribute( "total", (UInt32) copies.size() );
        document.SetAttribute( "truncated", copies.size() > limit );
        SetNull( document, "nextCursor" );
        // edits of the open rig that are not saved are not in a working copy yet
        document.SetAttribute( "unsavedRigEdits", automation.GetShell().GetRigEditSession().IsModified() );
        AddSnapshot( automation, document );
        SetStructured( result, document );
        return STEP_DONE;
    }
    if ( "changes_discard" == m_name )
    {
        CAssetWorkingCopy copy;
        const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
        if ( !changeSet->FindCopyOfAsset( assetId, copy ) )
        {
            SetToolError( result, "not-found", "The workbench has no working copy of the asset " + assetId, false );
            return STEP_DONE;
        }
        CORE::CString::StringVector entries;
        GetStringListArgument( arguments, "entries", entries );
        CORE::CString::StringVector discarded;
        CORE::CString problem;
        if ( !changeSet->Discard( copy.serviceKey, copy.servicePath, entries, discarded, problem ) )
        {
            SetToolError( result, entries.empty() ? CORE::CString( "failed" ) : CORE::CString( "invalid-arguments" ), problem, false );
            return STEP_DONE;
        }
        CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        document.SetAttribute( "written", true );
        SetNull( document, "changeToken" );
        document.SetAttribute( "target", assetId );
        document.SetValuesOfChildByName( "discarded", discarded );
        document.SetAttribute( "remainingChanges", changeSet->CountChanges( copy.serviceKey, copy.servicePath ) );
        AddSnapshot( automation, document );
        SetStructured( result, document );
        return STEP_DONE;
    }
    SetToolError( result, "failed", "The tool " + m_name + " is not a tool of the working copies", false );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
