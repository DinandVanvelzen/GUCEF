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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CIMCPJOBRESULTBUILDER_H
#include "gucefCOM_CIMcpJobResultBuilder.h"
#define GUCEF_COM_CIMCPJOBRESULTBUILDER_H
#endif /* GUCEF_COM_CIMCPJOBRESULTBUILDER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The result of a call of a tool that started a session job, for COM::CMcpJobBridge::Wait(): a job that completed within the
 *  wait answers with the result of the tool, as a call without a job would; a job that goes on, failed without a result or was
 *  cancelled answers with the job object (as job_status shows it) and a hint.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobResultBuilder : public COM::CIMcpJobResultBuilder
{
    public:

    explicit CWorkbenchSessionJobResultBuilder( const CWorkbenchToolRuntimePtr& runtime );

    virtual ~CWorkbenchSessionJobResultBuilder() GUCEF_VIRTUAL_OVERRIDE;

    virtual void BuildJobResult( const COM::CMcpJobInfo& job, COM::CMcpToolResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchSessionJobResultBuilder( const CWorkbenchSessionJobResultBuilder& src );
    CWorkbenchSessionJobResultBuilder& operator=( const CWorkbenchSessionJobResultBuilder& src );

    CWorkbenchToolRuntimePtr m_runtime;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H ? */
