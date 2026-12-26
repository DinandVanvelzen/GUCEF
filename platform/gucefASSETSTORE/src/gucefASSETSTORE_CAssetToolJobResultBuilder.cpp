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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#include "gucefASSETSTORE_CAssetToolJobTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#include "gucefASSETSTORE_CAssetToolUris.h"
#define GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLURIS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefASSETSTORE_CAssetToolJobResultBuilder.h"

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

/** The most steps of a build of a pack project in a summary; the full result has them all */
static const size_t MaxSummarySteps = 20;

/*-------------------------------------------------------------------------*/

CAssetToolJobResultBuilder::CAssetToolJobResultBuilder( CAssetToolContext& context, const CORE::CString& packId )
    : COM::CIMcpJobResultBuilder()
    , m_context( context )
    , m_packId( packId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetToolJobResultBuilder::~CAssetToolJobResultBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobResultBuilder::IsCompletedThoughCancelled( const COM::CMcpJobInfo& job )
{GUCEF_TRACE;

    return COM::CMcpJobInfo::StateCancelled == job.state && job.hasRun && CAssetToolJobTaskConsumer::CompletedReference == job.run.resultDocument;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolJobResultBuilder::GetServiceJobId( const COM::CMcpJobInfo& job, CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    if ( !job.hasRun )
        return CORE::CString::Empty;
    const CORE::CString& reference = job.run.resultDocument;
    if ( 0 == reference.HasSubstr( CAssetToolJobTaskConsumer::ResultReferencePrefix, true ) )
    {
        const CORE::CString id = reference.CutChars( CAssetToolJobTaskConsumer::ResultReferencePrefix.Length(), true );
        const Int32 separator = id.HasChar( CAssetToolJobTaskConsumer::PackSeparator );
        return separator >= 0 ? id.SubstrToIndex( (UInt32) separator, true ) : id;
    }
    if ( 0 == reference.HasSubstr( CAssetToolJobTaskConsumer::FailureReferencePrefix, true ) )
        failure = reference.CutChars( CAssetToolJobTaskConsumer::FailureReferencePrefix.Length(), true );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolJobResultBuilder::GetReportedPackId( const COM::CMcpJobInfo& job )
{GUCEF_TRACE;

    if ( !job.hasRun || 0 != job.run.resultDocument.HasSubstr( CAssetToolJobTaskConsumer::ResultReferencePrefix, true ) )
        return CORE::CString::Empty;
    const Int32 separator = job.run.resultDocument.HasChar( CAssetToolJobTaskConsumer::PackSeparator );
    return separator >= 0 ? job.run.resultDocument.CutChars( (UInt32) separator + 1, true ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobResultBuilder::MakePackSummary( CAssetToolContext& context, const CORE::CString& packId, CORE::CDataNode& summary )
{GUCEF_TRACE;

    CAssetPackRecord pack;
    if ( packId.IsNULLOrEmpty() || ASSETSTORE_STATUS_OK != context.GetService().GetPack( packId, pack ) )
        return false;
    summary.Clear();
    summary.SetName( "summary" );
    summary.SetNodeType( GUCEF_DATATYPE_OBJECT );
    summary.SetAttribute( "storePackId", pack.m_packId );
    summary.SetAttribute( "state", CORE::CString( AssetPackStateToString( pack.m_state ) ) );
    summary.SetAttribute( "assetCount", pack.m_assetCount );
    summary.SetAttribute( "fileCount", pack.m_fileCount );
    summary.SetAttribute( "sizeBytes", pack.m_sizeBytes );
    summary.SetAttribute( "licenceClass", pack.m_licence.m_licenceClass );
    if ( pack.m_conversion.IsSet() )
    {
        summary.SetAttribute( "conversion", pack.m_conversion.outcome );
        summary.SetAttribute( "converted", pack.m_conversion.convertedCount );
        summary.SetAttribute( "approximated", pack.m_conversion.approximatedCount );
        summary.SetAttribute( "failed", pack.m_conversion.failedCount );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobResultBuilder::GetResultDocument( const COM::CMcpJobInfo& job, CORE::CDataNode& document )
{GUCEF_TRACE;

    document.Clear();
    if ( !job.hasRun )
        return false;
    const CORE::CString& reference = job.run.resultDocument;
    if ( 0 != reference.HasSubstr( CAssetToolJobTaskConsumer::DocumentReferencePrefix, true ) )
        return false;
    return COM::CJsonRpcEndpoint::ParseJsonText( reference.CutChars( CAssetToolJobTaskConsumer::DocumentReferencePrefix.Length(), true ), document );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobResultBuilder::MakeSummary( const CORE::CDataNode& document, CORE::CDataNode& summary )
{GUCEF_TRACE;

    summary.Clear();
    summary.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode::TAttributeMap::const_iterator a = document.AttributeBegin();
    while ( a != document.AttributeEnd() )
    {
        summary.SetAttribute( (*a).first, (*a).second );
        ++a;
    }
    CORE::CDataNode::const_iterator c = document.ConstBegin();
    while ( c != document.ConstEnd() )
    {
        const CORE::CString& name = (*c)->GetName();
        if ( "steps" == name && (*c)->GetNrOfChildNodes() > MaxSummarySteps )
            summary.SetAttribute( "stepCount", (UInt32) (*c)->GetNrOfChildNodes() );
        else
        if ( "failures" != name && "approximations" != name && "assets" != name && "links" != name )
            summary.AddChild( *(*c) );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobResultBuilder::BuildJobObject( CAssetToolContext& context, const COM::CMcpJobInfo& job, bool withSummary, CORE::CDataNode& object )
{GUCEF_TRACE;

    job.ToDataNode( object );
    CORE::CString failure;
    const CORE::CString serviceJobId = GetServiceJobId( job, failure );
    CORE::CString packId = context.GetJobPack( job.jobId );
    if ( packId.IsNULLOrEmpty() )
        packId = GetReportedPackId( job );

    // the state of the job of the service decides once the run ended SUCCEEDED
    CORE::CString serviceMessage;
    if ( IsCompletedThoughCancelled( job ) )
    {
        object.SetAttribute( "state", COM::CMcpJobInfo::StateCompleted );
        serviceMessage = "The cancellation came after the work had ended: it was carried out";
    }
    else
    if ( COM::CMcpJobInfo::StateCompleted == job.state )
    {
        if ( !failure.IsNULLOrEmpty() )
        {
            object.SetAttribute( "state", COM::CMcpJobInfo::StateFailed );
            serviceMessage = failure;
        }
        else
        if ( !serviceJobId.IsNULLOrEmpty() )
        {
            CAssetJobEntry entry;
            if ( ASSETSTORE_STATUS_OK == context.GetService().GetJob( serviceJobId, entry ) )
            {
                if ( ASSETJOB_STATE_FAILED == entry.state )
                    object.SetAttribute( "state", COM::CMcpJobInfo::StateFailed );
                else
                if ( ASSETJOB_STATE_CANCELLED == entry.state )
                    object.SetAttribute( "state", COM::CMcpJobInfo::StateCancelled );
                serviceMessage = entry.message;
                if ( packId.IsNULLOrEmpty() )
                    packId = entry.packId;
            }
        }
    }
    if ( !serviceMessage.IsNULLOrEmpty() )
        object.SetAttribute( "message", serviceMessage );
    if ( packId.IsNULLOrEmpty() )
        object.SetAttribute( "packId", CORE::CVariant() );
    else
        object.SetAttribute( "packId", packId );
    object.SetAttribute( "resultUri", CAssetToolUris::ForJobResult( job.jobId ) );

    if ( withSummary && job.IsFinal() )
    {
        CORE::CDataNode own;
        if ( GetResultDocument( job, own ) )
        {
            own.SetName( "summary" );
            object.AddChild( own );
            return;
        }
        if ( !serviceJobId.IsNULLOrEmpty() )
        {
            CAssetServiceDocument document;
            if ( ASSETSTORE_STATUS_OK == context.GetService().GetJobResult( serviceJobId, "summary", CORE::CString::Empty, 0, document ) )
            {
                CORE::CDataNode summary;
                MakeSummary( document.document, summary );
                summary.SetName( "summary" );
                object.AddChild( summary );
                return;
            }
            // the service may list the ingest a moment after it ended: the pack it made gives the summary
            CORE::CDataNode packSummary;
            if ( MakePackSummary( context, GetReportedPackId( job ), packSummary ) )
            {
                object.AddChild( packSummary );
                return;
            }
        }
        if ( !failure.IsNULLOrEmpty() )
        {
            CORE::CDataNode* summary = object.AddChild( "summary", GUCEF_DATATYPE_OBJECT );
            const Int32 colon = failure.HasChar( ':' );
            summary->SetAttribute( "errorCode", colon > 0 ? failure.SubstrToIndex( (UInt32) colon, true ) : CORE::CString( "failed" ) );
            summary->SetAttribute( "message", colon > 0 ? failure.CutChars( (UInt32) colon + 1, true ) : failure );
            return;
        }
        object.SetAttribute( "summary", CORE::CVariant() );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobResultBuilder::BuildJobResult( const COM::CMcpJobInfo& job, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    m_context.RememberJobPack( job.jobId, m_packId );
    CORE::CDataNode object;
    BuildJobObject( m_context, job, true, object );
    if ( !job.IsFinal() )
        object.SetAttribute( "hint", "The job goes on: poll job_status with the jobId, read job_result when it ended. Only job_cancel stops it." );
    result.Clear();
    result.SetStructuredContent( object, false );
    CAssetToolContext::TContentTagVector none;
    m_context.FinishResult( result, none );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
