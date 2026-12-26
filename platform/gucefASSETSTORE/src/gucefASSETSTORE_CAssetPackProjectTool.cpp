/*
 *  gucefASSETSTORE: the operations on pack projects as tools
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#ifndef GUCEF_COM_CMCPREQUESTCONTEXT_H
#include "gucefCOM_CMcpRequestContext.h"
#define GUCEF_COM_CMCPREQUESTCONTEXT_H
#endif /* GUCEF_COM_CMCPREQUESTCONTEXT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOLSCHEMAS_H
#include "gucefASSETSTORE_CAssetPackProjectToolSchemas.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOLSCHEMAS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOLSCHEMAS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#include "gucefASSETSTORE_CAssetPipelineChangeTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H
#include "gucefASSETSTORE_CAssetPipelineQueryTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEQUERYTOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#include "gucefASSETSTORE_CAssetToolUris.h"
#define GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLURIS_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#include "gucefASSETSTORE_CAssetPackProjectTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 MaxPictureBytes = 1048576;     /**< of an image in an answer */
static const UInt32 MaxNamedProblems = 5;
static const UInt8 PngSignature[ 8 ] = { 0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A };

/*-------------------------------------------------------------------------*/

CAssetPackProjectTool::CAssetPackProjectTool( CAssetToolContext& context, const CORE::CString& name )
    : CAssetToolBase( context, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPackProjectTool::~CAssetPackProjectTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectTool::BuildToolInputSchema( const CORE::CString& operation, CORE::CDataNode& schema )
{GUCEF_TRACE;

    if ( !CAssetPackProjectToolSchemas::BuildInputSchema( operation, schema ) )
        return false;
    CORE::CDataNode* properties = schema.FindChild( "properties" );
    if ( GUCEF_NULL == properties )
        return true;
    CORE::CDataNode* project = properties->FindChild( "project" );
    if ( GUCEF_NULL != project )
        project->SetAttribute( "description", CORE::CString( "its path or name" ) );    // nearly every tool has it: short, for the budget of a tool list
    if ( CAssetPackProjectOperations::CsvExport == operation )
        properties->DelChild( "file" );
    if ( CAssetPackProjectOperations::Flow == operation )
        properties->DelChild( "picture" );
    if ( CAssetPackProjectOperations::IsJob( operation ) )
        COM::CMcpSchemaBuilder::AddProperty( schema, "waitMs", COM::CMcpSchemaBuilder::Integer( 0, 60000, "Wait this long for the job to end, else answer with the job" ) );
    if ( CAssetPackProjectOperations::IsJob( operation ) || CAssetPackProjectOperations::IsWrite( operation ) )
        COM::CMcpSchemaBuilder::AddProperty( schema, "requestKey", COM::CMcpSchemaBuilder::String( 1, 64, "A repeat with this key and the same arguments answers the first outcome" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectTool::BuildToolOutputSchema( const CORE::CString& operation, CORE::CDataNode& schema )
{GUCEF_TRACE;

    CORE::CDataNode full;
    if ( !CAssetPackProjectToolSchemas::BuildOutputSchema( operation, full ) )
        return false;
    schema = COM::CMcpSchemaBuilder::Object( CORE::CString::Empty, true );
    const CORE::CDataNode* properties = full.FindChild( "properties" );
    if ( GUCEF_NULL == properties )
        return true;
    for ( CORE::CDataNode::const_iterator p = properties->ConstBegin(); p != properties->ConstEnd(); ++p )
    {
        if ( "pictureData" == (*p)->GetName() )
            continue;
        CORE::CDataNode member( GUCEF_DATATYPE_OBJECT );
        member.SetAttribute( "type", GetStringArgument( *(*p), "type" ) );
        COM::CMcpSchemaBuilder::AddProperty( schema, (*p)->GetName(), member );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackProjectTool::SetProjectError( CAssetToolContext& context, TAssetStoreStatus status, const CAssetServiceDocument& answer, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString text = answer.message;
    const CORE::CDataNode* problems = answer.document.FindChild( "problems" );
    UInt32 named = 0;
    for ( CORE::CDataNode::const_iterator p = GUCEF_NULL != problems ? problems->ConstBegin() : answer.document.ConstEnd(); GUCEF_NULL != problems && p != problems->ConstEnd() && named < MaxNamedProblems; ++p )
    {
        const CORE::CString problem = GetStringArgument( *(*p), "text" );
        if ( "error" != GetStringArgument( *(*p), "severity" ) || problem.IsNULLOrEmpty() || text.HasSubstr( problem ) >= 0 )
            continue;
        const CORE::CString itemId = GetStringArgument( *(*p), "itemId" );
        const CORE::CString place = GetStringArgument( *(*p), "place" );
        text += "; " + GetStringArgument( *(*p), "code" ) + ( itemId.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + itemId + ")" ) +
                ( place.IsNULLOrEmpty() ? CORE::CString::Empty : " at " + place ) + ": " + problem;
        ++named;
    }
    context.SetServiceError( result, status, text, &answer.document );
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetPackProjectTool::Compute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired, SCallState& state )
{GUCEF_TRACE;

    CAssetPipelineRequest request;
    CAssetPipelineQueryTool::BuildRequest( m_context, m_name, arguments, context.GetPrincipal(), request );
    const CORE::CString project = GetStringArgument( arguments, "project" );
    const bool isWrite = CAssetPackProjectOperations::IsWrite( m_name );
    const CORE::CString action = GetStringArgument( arguments, "action" );
    const bool isListing = CAssetPackProjectOperations::Saved == m_name && ( action.IsNULLOrEmpty() || "list" == action );
    if ( isListing )
        request.apply = false;
    if ( !isWrite || !request.apply )
    {
        request.apply = false;
        CAssetServiceDocument answer;
        const TAssetStoreStatus status = m_context.GetService().RunPipelineQuery( request, answer );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            SetProjectError( m_context, status, answer, result );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        const CORE::CString picture = GetStringArgument( answer.document, "pictureData" );
        answer.document.DelAttribute( "pictureData" );
        CAssetPipelineQueryTool::SetDocumentResult( answer, result );
        if ( answer.nextPageToken.IsNULLOrEmpty() && !answer.document.IsAttribute( "nextCursor" ) )
            result.structuredContent.DelAttribute( "nextCursor" );      // the schemas of the operations leave it out on the last page
        if ( isWrite && !isListing )
        {
            result.structuredContent.SetAttribute( "written", false );
            result.structuredContent.SetAttribute( "hint", CAssetPackProjectOperations::Create == m_name ?
                CORE::CString( "Nothing is written yet: apply with apply true and the same arguments." ) :
                CORE::CString( "Nothing is written yet. Show the changes to the person; apply with apply true, this revision and the same arguments." ) );
        }
        if ( !picture.IsNULLOrEmpty() )
        {
            CORE::CDynamicBuffer png( MaxPictureBytes, true );
            UInt32 pngBytes = 0;
            if ( picture.ByteSize() > MaxPictureBytes / 3 * 4 || !CORE::Base64Decode( picture, png.GetBufferPtr(), png.GetBufferSize(), pngBytes ) ||
                 pngBytes < sizeof( PngSignature ) || 0 != memcmp( png.GetConstBufferPtr(), PngSignature, sizeof( PngSignature ) ) )
            {
                m_context.SetError( result, "too-large", "The picture of the workflow cannot be given in an answer: ask for fewer variants, or without withPicture", false );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            png.SetDataSize( pngBytes );
            CAssetToolContext::SContentTag tag;
            tag.contentIndex = (UInt32) result.content.size();
            tag.isDiagram = true;
            state.tags.push_back( tag );
            result.AddContent( COM::CMcpContent::Image( png, "image/png" ).SetAudience( true, true ) );
        }
        return COM::MCP_EXECUTE_COMPLETE;
    }

    if ( CAssetPackProjectOperations::Create != m_name && GetStringArgument( arguments, "revision" ).IsNULLOrEmpty() )
    {
        m_context.SetError( result, "invalid-arguments", "An apply needs the revision of its preview: call without apply first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    bool written = false;
    const COM::EMcpExecuteResult outcome = CAssetPipelineChangeTool::ApplyConfirmed( m_context, context, m_name, "Write the change of " + m_name + " to the pack project " + project + "?",
                                                                                     arguments, request, result, inputRequired, written );
    if ( written )
        m_context.NotifyResourceUpdated( CAssetToolUris::ForPackProject( project ) );
    return outcome;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
