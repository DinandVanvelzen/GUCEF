/*
 *  AssetWorkbenchLib: the MCP tools of the session of the workbench, registered into a server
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskConsumerFactory.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskDataFactory.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE { class CAssetToolSet; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchAutomationInbox;

/**
 *  The tools of the session of the workbench (CWorkbenchToolCatalogue: the families CWorkbenchSessionTool and CWorkbenchRigTool)
 *  for a COM::CMcpServer. Their calls go through the inbox of the main thread (CWorkbenchAutomationInbox); the asset store
 *  service (may be null) is what asset_open and the content gate ask, the tool set settings give the exposure file and the
 *  bounds of results.
 *
 *      CWorkbenchToolSet tools( inbox, service, toolSettings, sessionSettings );
 *      tools.RegisterInto( server, error );        // with the prompts (CWorkbenchPrompt), the access policy
 *                                                  // CWorkbenchToolsAccessPolicy and the instructions
 *      ...
 *      tools.Unregister( 5000 );                   // calls that wait in the inbox answer backend-unavailable
 *
 *  A host that also registers ASSETSTORE::CAssetToolSet into the server gives it GetSessionToolNames() with SetHostTools() first, sets
 *  the access policy again after it
 *  (CWorkbenchMcpHost does), and gives the long tools its job scheduler and job bridge:
 *
 *      tools.AttachJobs( assetTools, error );     // asset_open and rig_edit with automatic weights run as session jobs
 *      ...
 *      tools.Unregister( 5000 );                   // before assetTools.Unregister(): no call starts a job any more
 *      assetTools.Unregister( 5000 );              // stops the scheduler, the session jobs that run are cancelled
 *      tools.DetachJobs();
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolSet
{
    public:

    /** The instructions for the model (server/discover) */
    static const CORE::CString Instructions;

    CWorkbenchToolSet( CWorkbenchAutomationInbox& inbox                              ,
                       const ASSETSTORE::TAssetStoreServicePtr& service              ,
                       const ASSETSTORE::CAssetToolSetSettings& toolSettings         ,
                       const CWorkbenchToolRuntime::SSettings& settings              );

    ~CWorkbenchToolSet();

    bool RegisterInto( COM::CMcpServer& server, CORE::CString& error );

    void Unregister( UInt32 timeoutMs = 5000 );

    bool IsRegistered( void ) const;

    /** Registers the prompts of the set again, which announces the change of the prompt list: after what is offered changed */
    void AnnouncePrompts( void );

    const CWorkbenchToolRuntimePtr& GetRuntime( void ) const;

    /**
     *  Registers the task type of the session jobs (CWorkbenchSessionJobTaskData::TaskTypePrefix + the name of the tool set
     *  settings) with the task manager and as submittable on the job scheduler of 'assetTools', adds the lane of the session
     *  jobs, and gives the runtime the job bridge of 'assetTools'. False with the reason when 'assetTools' has no jobs
     */
    bool AttachJobs( ASSETSTORE::CAssetToolSet& assetTools, CORE::CString& error );

    /** The long tools wait in the inbox again; the task type is taken out of the task manager. After the scheduler stopped */
    void DetachJobs( void );

    bool HasJobs( void ) const;

    /** The task type name of the session jobs of this set */
    const CORE::CString& GetJobTaskTypeName( void ) const;

    /** The names of the tools of the set, in the order of tools/list */
    static void GetToolNames( CORE::CString::StringVector& names );

    /**
     *  The names of the tools of the set as a set: an ASSETSTORE::CAssetToolSet in the same server is given them with SetHostTools()
     *  before it registers, so it leaves out its tools of the same names (changes_list, changes_discard, revision_publish)
     */
    static void GetSessionToolNames( CORE::CString::StringSet& names );

    private:

    CWorkbenchToolSet( const CWorkbenchToolSet& src );
    CWorkbenchToolSet& operator=( const CWorkbenchToolSet& src );

    CWorkbenchToolRuntimePtr m_runtime;
    COM::CMcpServer* m_server;
    CORE::CString::StringVector m_registered;
    GUCEF::vector< COM::CIMcpPromptPtr > m_prompts;
    CORE::CString m_jobTaskTypeName;
    CWorkbenchSessionJobTaskConsumerFactory m_jobConsumerFactory;
    CWorkbenchSessionJobTaskDataFactory m_jobDataFactory;
    bool m_jobFactoriesRegistered;
    CORE::JobSchedulerPtr m_jobScheduler;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H ? */
