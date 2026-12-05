/*
 *  AssetWorkbenchLib: the result of a session job of the workbench tools for the job bridge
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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H
#include "gucefASSETSTORE_CAssetToolJobResultBuilder.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBRESULTBUILDER_H ? */

#include "AssetWorkbenchLib_CWorkbenchSessionJobResultBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionJobResultBuilder::CWorkbenchSessionJobResultBuilder( const CWorkbenchToolRuntimePtr& runtime )
    : COM::CIMcpJobResultBuilder()
    , m_runtime( runtime )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobResultBuilder::~CWorkbenchSessionJobResultBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobResultBuilder::BuildJobResult( const COM::CMcpJobInfo& job, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    // the result of the tool went through the output filter when the main thread finished it
    if ( ( COM::CMcpJobInfo::StateCompleted == job.state || ASSETSTORE::CAssetToolJobResultBuilder::IsCompletedThoughCancelled( job ) ) &&
         m_runtime->GetJobs().GetResultOfJob( job.jobId, result ) )
        return;

    ASSETSTORE::CAssetToolContext& context = m_runtime->GetContext();
    CORE::CDataNode object;
    ASSETSTORE::CAssetToolJobResultBuilder::BuildJobObject( context, job, true, object );
    if ( !job.IsFinal() )
        object.SetAttribute( "hint", "The job goes on: poll job_status with the jobId, then call session_info. Only job_cancel stops it." );
    result.Clear();
    result.SetStructuredContent( object, false );
    ASSETSTORE::CAssetToolContext::TContentTagVector none;
    context.FinishResult( result, none );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
