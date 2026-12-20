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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H
#define GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#include "gucefBEHAVETREE_CIExternalTaskHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CIENVQUERYWORLD_H
#include "gucefBEHAVETREE_CIEnvQueryWorld.h"
#define GUCEF_BEHAVETREE_CIENVQUERYWORLD_H
#endif /* GUCEF_BEHAVETREE_CIENVQUERYWORLD_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */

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
 *  The external task that runs an environment query and succeeds when the query found something. An application makes one
 *  with its world, registers its queries and registers the handler for the class name QueryClass; CBehaveEnvQueryService
 *  runs the same queries as a service.
 *
 *  Parameters: query (the name of the query), key (the blackboard key for the best item: a vector key gets the location, an
 *  object key the object), runMode (optional, replaces the run mode of the query), clearOnFailure (false; clears the key
 *  when the query found nothing), queryParameters (an object with the numbers of query parameters) and queryParameterKeys
 *  (an object with the names of the int or float keys that give the values).
 *
 *  The world has to stay alive as long as the handler. The handler is used by one thread at a time.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveEnvQueryTask : public CIExternalTaskHandler
{
    public:

    static const CString QueryClass;    /**< "gucef.runEnvQuery" */

    /** @param randomSeed seeds the random choice of the run modes */
    CBehaveEnvQueryTask( const CIEnvQueryWorld& world, const UInt64 randomSeed );

    virtual ~CBehaveEnvQueryTask();

    /** Registers the query under its name, a query of the same name is replaced */
    bool RegisterQuery( const CEnvQueryDefinition& query );

    bool UnregisterQuery( const CString& name );

    /**
     *  Runs the query that the parameters name for the agent and stores the best item
     *  @return false when the query does not exist, found nothing or the key does not take the item
     */
    bool RunQuery( const CORE::CDataNode& parameters, CBlackboard& blackboard, const CIBehaveAgent& agent );

    virtual TBehaveNodeStatus Start( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TBehaveNodeStatus Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Abort( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBehaveEnvQueryTask( const CBehaveEnvQueryTask& src );              /**< not implemented, no need */
    CBehaveEnvQueryTask& operator=( const CBehaveEnvQueryTask& src );   /**< not implemented, no need */

    typedef GUCEF::map< CString, CEnvQueryDefinition >  TQueryMap;

    const CIEnvQueryWorld* m_world;
    TQueryMap m_queries;
    UInt64 m_nextSeed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H ? */
