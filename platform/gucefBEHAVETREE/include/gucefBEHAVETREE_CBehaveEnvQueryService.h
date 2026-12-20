/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENVQUERYSERVICE_H
#define GUCEF_BEHAVETREE_CBEHAVEENVQUERYSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H
#include "gucefBEHAVETREE_CIExternalServiceHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H
#include "gucefBEHAVETREE_CBehaveEnvQueryTask.h"
#define GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The external service that runs an environment query when its node starts and every interval while it runs, with the
 *  queries, parameters and class name of a CBehaveEnvQueryTask, which has to stay alive as long as the service.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveEnvQueryService : public CIExternalServiceHandler
{
    public:

    explicit CBehaveEnvQueryService( CBehaveEnvQueryTask& queries );

    virtual ~CBehaveEnvQueryService();

    virtual void Activate( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Deactivate( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBehaveEnvQueryService( const CBehaveEnvQueryService& src );              /**< not implemented, no need */
    CBehaveEnvQueryService& operator=( const CBehaveEnvQueryService& src );   /**< not implemented, no need */

    CBehaveEnvQueryTask* m_queries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEENVQUERYSERVICE_H ? */
