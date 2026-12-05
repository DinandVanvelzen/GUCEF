/*
 *  gucefMcpLocalLlm: MCP server that delegates coding tasks to local LLMs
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

#ifndef GUCEF_MCPLOCALLLM_TOOLS_H
#define GUCEF_MCPLOCALLLM_TOOLS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#include "gucefMcpLocalLlm_LlmClient.h"

namespace GUCEF {
namespace COM {
    class CMcpToolJobs;
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpLocalLlm {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/


/** The settings of the tools */
struct SToolSettings
{
    GUCEF::CORE::CString agentScript;   /**< the coding agent client: local-agent.sh, or local-agent.ps1 on Windows */
    GUCEF::CORE::CString openHarnessScript;     /**< openharness-agent.sh, the agent "openharness"; empty: not installed */
    bool openHarnessShell;                      /**< that agent may run shell commands in its sandbox, as its settings say */
    GUCEF::CORE::CString trueForgeScript;       /**< trueforge-agent.sh, the agent "trueforge"; empty: not installed */
    bool trueForgeShell;                        /**< that agent may run shell commands in its sandbox, as its settings say */
    GUCEF::CORE::CString defaultAgent;          /**< the agent of calls that name none; empty or not installed: the first
                                                     installed one of trueforge, claude-code and openharness */
    bool agenticDefault;                /**< ask_local_llm: a call that does not say is answered by an agent when one is ready */
    GUCEF::CORE::CString model;         /**< the model preferred when a call names none; empty: any */
    GUCEF::UInt32 agentTimeoutInSecs;   /**< a delegated task running longer is stopped */
    GUCEF::UInt32 maxDiffLines;         /**< a diff up to this size is part of a delegation result, 0: never */

    GUCEF::CORE::CString::StringVector allowedCommands;     /**< run_and_digest: patterns, * and ? as wildcards */
    GUCEF::UInt32 commandTimeoutInSecs; /**< run_and_digest: a command running longer is stopped */
    GUCEF::CORE::CString logDir;        /**< run_and_digest: where the full output of commands is kept */
    GUCEF::CORE::CString conventionsFile;   /**< delegated tasks: the text put before every task; empty: none */

    GUCEF::CORE::CString catalogueFile; /**< the model catalogue written by llm/mcp/cluster.sh; empty: no model tools */
    GUCEF::CORE::CString switchCommand; /**< llm/model.sh, run by switch_local_model; empty: this server does not switch */
    GUCEF::UInt32 switchTimeoutInSecs;  /**< switch_local_model: the script running longer is stopped */

    GUCEF::CORE::CString profilesDir;   /**< run_agent_task: the directory of the MCP profiles, <name>/profile.json; empty: not offered */
    GUCEF::CORE::CString sourcesFile;   /**< run_agent_task: the sources profiles may name (ReadTaskSources()); empty: none */

    SToolSettings( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Registers the tools of the server:
 *
 *    delegate_to_local_llm   runs a coding agent on a directory with the model of an endpoint of the pool;
 *                            only with an agent script and endpoints. "agent" chooses between claude-code
 *                            (settings.agentScript), openharness (settings.openHarnessScript) and trueforge
 *                            (settings.trueForgeScript); without it the default agent runs (SelectDefaultAgent)
 *    delegate_batch          runs several such tasks, at the same time on as many endpoints as are free; only with
 *                            an agent script and endpoints
 *    run_and_digest          runs an allowed command and returns its errors, failed targets and failed tests;
 *                            only when commands are allowed
 *    ask_local_llm           answers a question about files with the model of an endpoint, through a sandboxed
 *                            agent that searches a directory read-only ("agentic") or directly from the files named;
 *                            only with endpoints
 *    local_llm_status        reports the endpoints of the pool, the models they run, their measured token rates and
 *                            the agents tasks can be delegated to
 *    list_local_models       reports per LLM server instance of the model catalogue what it serves, which model
 *                            profiles fit it and the measured token rates; only with a catalogue file
 *    switch_local_model      changes the model profile an instance serves by running the switch command; only with
 *                            a catalogue file. Without a switch command it explains where switching can be done
 *    run_agent_task          runs one task of TrueForge in an empty scratch directory below settings.logDir with the
 *                            MCP tools of a profile of settings.profilesDir and returns its report; only with the
 *                            TrueForge script, endpoints and a profiles directory. A caller whose principal is
 *                            "bearer:profile/<name>" may name the profile <name> only and runs one task at a time
 *
 *  The tools that use a model take an optional "model": only endpoints running it are used. Without it the
 *  configured model (settings.model) is preferred, and any endpoint used when none runs it.
 *
 *  The pool must outlive the server.
 *
 *  @param jobs  runs calls of delegate_to_local_llm, delegate_batch, run_agent_task and ask_local_llm with an agent as tasks for
 *               clients that take them; none: every call blocks. Stop it before the tools are destroyed
 */
bool RegisterTools( GUCEF::COM::CMcpServer& server, CLlmEndpointPool& pool, const SToolSettings& settings, GUCEF::COM::CMcpToolJobs* jobs = GUCEF_NULL );

/** Whether any coding agent is installed */
bool HasAgent( const SToolSettings& settings );

/** The agent of a delegated task that names none; empty without any agent */
GUCEF::CORE::CString SelectDefaultAgent( const SToolSettings& settings );

/** Whether run_agent_task can be offered: a profiles directory and the TrueForge script (bash) */
bool HasAgentTasks( const SToolSettings& settings );

/** Matches text against a pattern with * (any characters) and ? (one character) */
bool WildcardMatch( const char* pattern, const char* text );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPLOCALLLM_TOOLS_H ? */
