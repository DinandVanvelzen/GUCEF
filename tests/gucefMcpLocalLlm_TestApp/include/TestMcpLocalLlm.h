/*
 *  gucefMcpLocalLlm_TestApp: tests of the gucefMcpLocalLlm MCP server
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

#ifndef GUCEF_MCPLOCALLLM_TESTAPP_TESTMCPLOCALLLM_H
#define GUCEF_MCPLOCALLLM_TESTAPP_TESTMCPLOCALLLM_H

/**
 *  Tests of the gucefMcpLocalLlm server, run as a child process over stdio.
 *
 *  Without an LLM server: the tool list, run_and_digest with fixture logs, refused commands and invalid arguments, the
 *  model tools with a fake model catalogue, a fake switch script and a fake LLM server, and the choice of the coding
 *  agent with fake agent scripts. The client scripts of the sandboxed agents (LOCAL_OPENHARNESS_SCRIPT,
 *  LOCAL_TRUEFORGE_SCRIPT) run with a fake docker, and in real containers against the fake LLM server with
 *  OPENHARNESS_TEST_IMAGE and TRUEFORGE_TEST_IMAGE.
 *  With an LLM server (LOCAL_LLM_URL, default http://localhost:8080) and the coding agent script (LOCAL_AGENT_SCRIPT,
 *  default local-agent.sh next to the test application): local_llm_status, ask_local_llm, delegate_to_local_llm,
 *  delegate_batch and the explanation of failures in an unknown format. These are skipped when either is missing.
 */
void PerformMcpLocalLlmTests( void );

/**
 *  Tests of run_agent_task with a stand-in trueforge-agent.sh that prints what the script prints with --profile, and a
 *  stand-in LLM server: the outcomes, the report from report.md or the final answer, its size and UTF-8 check, the
 *  scratch directory and the kept task directories, the arguments, the MCP tasks flow, the access of the caller token
 *  of a profile over HTTP and, with LOCAL_TRUEFORGE_SCRIPT, the strict check of a profile by the gate next to it.
 */
void PerformMcpLocalLlmAgentTaskTests( void );

#endif /* GUCEF_MCPLOCALLLM_TESTAPP_TESTMCPLOCALLLM_H ? */
