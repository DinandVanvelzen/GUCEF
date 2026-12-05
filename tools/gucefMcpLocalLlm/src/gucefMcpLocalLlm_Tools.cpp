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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <ctype.h>
#include <stdio.h>
#include <time.h>
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMcpLocalLlm_ProcessRun.h"
#include "gucefMcpLocalLlm_BuildLogDigest.h"
#include "gucefMcpLocalLlm_ChangeReport.h"
#include "gucefCOM_CMcpToolJobs.h"
#include "gucefMcpLocalLlm_Tools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpLocalLlm {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 ProgressIntervalInMs = 15000;
static const UInt32 PumpIntervalInMs = 200;
static const size_t AgentOutputChars = 3000;
static const UInt32 BatchSaysLines = 3;             /**< per task of a batch */
static const UInt32 AgentSaysLines = 8;             /**< of the final answer of an agent in the result of a task */
static const size_t AgentSaysLineChars = 200;
static const size_t VerifyDigestChars = 1200;       /**< of a failing check in the result */
static const size_t VerifyRetryChars = 4000;        /**< of a failing check in the task of the next attempt */
static const UInt32 MaxVerifyCommands = 8;
static const size_t VerifyCommandChars = 100;      /**< of a command named in the result */
static const UInt32 MaxScopeGlobs = 32;
static const UInt32 DefaultVerifyAttempts = 2;
static const UInt32 MaxVerifyAttempts = 5;
static const size_t MaxListedChanges = 20;
static const size_t MaxFlagChars = 600;
static const size_t MaxConventionsBytes = 8192;
static const Int32 SandboxTurnLimitExit = 2;
static const Int32 TimeLimitExit = 124;
static const UInt32 MaxBatchTasks = 50;
static const UInt32 MaxAskPaths = 50;
static const size_t MaxGlobFiles = 200;
static const UInt32 PromptReserveTokens = 1000;     /**< ask_local_llm: room in the context for the instructions and the question */
static const UInt32 CharsPerToken = 3;              /**< conservative for source code */
static const UInt32 MaxFailovers = 2;               /**< other servers a request moves to when its server is gone */
static const UInt32 InstanceProbeTimeoutInMs = 3000;
static const size_t SwitchOutputLines = 15;         /**< switch_local_model: lines of output shown on success */
static const size_t SwitchFailureLines = 30;        /**< and on failure */
static const char* MainInstanceName = "llama-server";
static const char* ClaudeCodeAgent = "claude-code";
static const char* OpenHarnessAgent = "openharness";
static const char* TrueForgeAgent = "trueforge";
static const Int32 SandboxUncleanExit = 4;          /**< openharness-agent.sh, trueforge-agent.sh: the working directory needs a check */
static const UInt32 AgentCheckTimeoutInMs = 30000;
static const char* QuestionModeNote = "question mode";    /**< in the report of --check of an agent that can answer questions */
static const char* AnswerMarker = "=== ANSWER ===";        /**< the line before the answer of an agent to a question */
static const size_t AgentAnswerBytes = 24000;              /**< a bound on what the agent is trusted to keep short */
static const UInt32 SlotWaitFactor = 3;                    /**< agent work waits for a slot at most this many times the agent timeout */
static const UInt32 SlotRetryInMs = 100;
static const UInt32 SlotProbeIntervalInMs = 5000;

/*-------------------------------------------------------------------------*/

static const char* DelegateDescription =
    "Runs a coding agent on a local LLM to edit files in repo_dir; no Anthropic tokens are spent on its work. Returns "
    "done or failed, the changed files, flags on what to look at and its last words; the diff when small. The change is "
    "measured against the state before the run, so repo_dir may hold uncommitted work.\n"
    "Use for fully specified changes, including small features with their tests, and mechanical changes across many "
    "lines or files. Do design work and debugging yourself.\n"
    "Task: Goal, Files in scope, Read first, Interface (exact), Steps, Do not touch. Give verify (commands that build "
    "and test, run in the sandbox of the agent; it gets the failures and tries again) and scope (globs it may change). "
    "Trust VERIFY and FLAGS for what they check; read the diff of flagged files, interfaces, security and concurrency. "
    "Leave the files in scope alone while it runs. Takes tens of seconds to minutes. For independent tasks use "
    "delegate_batch.";

static const char* BatchDescription =
    "Runs several delegate_to_local_llm tasks in one call, in parallel on all free local LLM servers. Use instead of "
    "repeated delegate_to_local_llm calls: one call, one review. Each task must touch different files than the others. "
    "Returns per task ok/failed with its last words, then the combined change and flags.";

static const char* RunDescription =
    "Runs an allowed build or test command and returns only what matters: distinct errors and warnings with file:line, "
    "failed targets, failed tests, the test summary. The full output is saved to a log file you can grep. Use instead of "
    "running builds or tests through the shell and reading their output. Allowed commands: ";

static const char* AskDescription =
    "Answers a question about code or files using a local LLM, so you don't have to read them. Returns a short answer "
    "citing file:line; check a cited line or two before relying on it.\n"
    "By default an agent searches and reads base_dir itself, read-only: give base_dir and put everything in one question; "
    "paths are optional hints where to start. For a question about a few named files pass paths and agentic: false, "
    "which is faster: the files are given to the model as they are. paths: files, path:START-END for a line range, or "
    "wildcards: * within a directory, ** across directories (src/**/*.cpp). The last line of the result says how the "
    "question was handled.";

static const char* StatusDescription =
    "Reports the local LLM servers and the models they run: reachable, model, context size, free request slots; and "
    "the agent runs: the limit per server, those under way and the queue of those that wait. Use when unsure whether "
    "delegation is available or which models there are, or to see why delegated work takes as long as it does.";

static const char* ListModelsDescription =
    "Reports per local LLM server instance (per node): the model and engine loaded, GPUs and VRAM, the model profiles "
    "that fit it or why they do not, measured token rates with their date, and whether it can be switched from here.";

static const char* SwitchDescription =
    "Changes the model profile a local LLM server instance serves, and waits until it is ready: minutes, hours when the "
    "model has to be downloaded first. The server restarts, so requests to it fail meanwhile, also those of other "
    "users. Use list_local_models first. Switch only when the task needs another model.";

static const char* ModelPropertyDescription =
    "The model to use, as local_llm_status lists them; only servers running it are used. Default: any model";

static const char* AskSystemPrompt =
    "You answer questions about the files below. Each line starts with its line number. Use only these files. Cite "
    "file:line for every claim. If the files do not answer the question, say so plainly. Be brief: at most 15 lines "
    "unless a list is asked for.";

static const char* FailureSystemPrompt =
    "You read the end of the output of a failed build or test command. State the root cause in at most 8 lines: the "
    "first real error, with file:line when present. Skip follow-on errors and noise.";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
WildcardMatch( const char* pattern, const char* text )
{
    const char* star = GUCEF_NULL;
    const char* resume = GUCEF_NULL;
    while ( '\0' != *text )
    {
        if ( '?' == *pattern || *pattern == *text )
        {
            ++pattern;
            ++text;
        }
        else
        if ( '*' == *pattern )
        {
            star = pattern++;
            resume = text;
        }
        else
        if ( GUCEF_NULL != star )
        {
            pattern = star + 1;
            text = ++resume;
        }
        else
            return false;
    }
    while ( '*' == *pattern )
        ++pattern;
    return '\0' == *pattern;
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode
MakeObjectSchema( void )
{
    CORE::CDataNode schema( GUCEF_DATATYPE_OBJECT );
    schema.SetAttribute( "type", "object" );
    schema.SetAttribute( "additionalProperties", false );
    return schema;
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
AddProperty( CORE::CDataNode& schema, const char* name, const char* type, const char* description, bool required )
{
    CORE::CDataNode* properties = schema.FindChild( "properties" );
    if ( GUCEF_NULL == properties )
        properties = schema.AddChild( "properties", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* property = properties->AddChild( name, GUCEF_DATATYPE_OBJECT );
    property->SetAttribute( "type", type );
    property->SetAttribute( "description", description );
    if ( required )
    {
        CORE::CDataNode* requiredList = schema.FindChild( "required" );
        if ( GUCEF_NULL == requiredList )
            requiredList = schema.AddChild( "required", GUCEF_DATATYPE_ARRAY );
        requiredList->AddValueAsChild( CORE::CVariant( name ) );
    }
    return property;
}

/*-------------------------------------------------------------------------*/

static void
AddStringArrayProperty( CORE::CDataNode& schema, const char* name, const char* description, UInt32 maxItems, bool required = true )
{
    CORE::CDataNode* property = AddProperty( schema, name, "array", description, required );
    CORE::CDataNode* items = property->AddChild( "items", GUCEF_DATATYPE_OBJECT );
    items->SetAttribute( "type", "string" );
    property->SetAttribute( "minItems", (Int32) 1 );
    property->SetAttribute( "maxItems", (Int32) maxItems );
}

/*-------------------------------------------------------------------------*/

static std::vector< CORE::CString >
GetStringArray( const CORE::CDataNode& arguments, const char* name )
{
    std::vector< CORE::CString > values;
    const CORE::CDataNode* array = arguments.FindChild( name );
    if ( GUCEF_NULL == array )
        return values;
    CORE::CDataNode::TVariantVector items = array->GetChildrenValues();
    for ( size_t i=0; i<items.size(); ++i )
        values.push_back( items[ i ].AsString() );
    return values;
}

/*-------------------------------------------------------------------------*/

static bool
IsBlank( const CORE::CString& text )
{
    return text.Trim( true ).Trim( false ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

/** The output of the coding agent without the lines about the local setup of Claude Code, the end of it at most */
static CORE::CString
CleanAgentOutput( const std::string& output, size_t maxChars )
{
    static const char* noise[] = { "claude.ai connectors are disabled", "[claude-code:", "doesn't recognize the model",
                                   "no stdin data received", "Update Claude Code, or see" };
    std::string clean;
    size_t start = 0;
    while ( start < output.size() )
    {
        size_t end = output.find( '\n', start );
        if ( std::string::npos == end )
            end = output.size();
        const std::string line = output.substr( start, end - start );
        bool isNoise = false;
        for ( size_t i=0; i<sizeof( noise ) / sizeof( noise[ 0 ] ) && !isNoise; ++i )
            isNoise = std::string::npos != line.find( noise[ i ] );
        if ( !isNoise )
            clean += line + "\n";
        start = end + 1;
    }
    while ( !clean.empty() && ( '\n' == clean[ clean.size()-1 ] || ' ' == clean[ clean.size()-1 ] ) )
        clean.erase( clean.size()-1 );
    while ( !clean.empty() && '\n' == clean[ 0 ] )
        clean.erase( 0, 1 );
    if ( clean.size() > maxChars )
        clean = "[...]\n" + clean.substr( clean.size() - maxChars );
    return clean.empty() ? CORE::CString( "(no output)" ) : CORE::CString( clean );
}

/*-------------------------------------------------------------------------*/

static UInt32
CountLines( const CORE::CString& text )
{
    UInt32 lines = 0;
    const char* c = text.C_String();
    for ( UInt32 i=0; i<text.ByteSize(); ++i )
        if ( '\n' == c[ i ] )
            ++lines;
    return lines;
}

/*-------------------------------------------------------------------------*/

/** A coding agent tasks are delegated to: its name and client script */
struct SAgent
{
    CORE::CString name;
    CORE::CString script;
    CORE::CString settingsPrefix;   /**< of the environment variables of a sandboxed agent; empty for claude-code */
    CORE::CString installSetting;   /**< the setting of llm/mcp/config.env that installs it */
    bool shell;                     /**< it may run commands, in its sandbox */
    bool isDefault;
    bool questionMode;              /**< it can answer questions about a directory it cannot change; set by CheckAgent() */

    bool IsSandboxed( void ) const { return !settingsPrefix.IsNULLOrEmpty(); }
    bool IsInstalled( void ) const { return !script.IsNULLOrEmpty(); }
};

/*-------------------------------------------------------------------------*/

/**
 *  Every agent this server knows, installed or not. The default is settings.defaultAgent when it is installed, else
 *  the first installed one of trueforge, claude-code and openharness
 */
static std::vector< SAgent >
GetAgents( const SToolSettings& settings )
{
    std::vector< SAgent > agents( 3 );
    agents[ 0 ].name = ClaudeCodeAgent;
    agents[ 0 ].script = settings.agentScript;
    agents[ 1 ].name = OpenHarnessAgent;
    agents[ 1 ].script = settings.openHarnessScript;
    agents[ 1 ].settingsPrefix = "OPENHARNESS";
    agents[ 1 ].installSetting = "MCP_OPENHARNESS";
    agents[ 1 ].shell = settings.openHarnessShell;
    agents[ 2 ].name = TrueForgeAgent;
    agents[ 2 ].script = settings.trueForgeScript;
    agents[ 2 ].settingsPrefix = "TRUEFORGE";
    agents[ 2 ].installSetting = "MCP_TRUEFORGE";
    agents[ 2 ].shell = settings.trueForgeShell;
    for ( size_t i=0; i<agents.size(); ++i )
    {
        agents[ i ].isDefault = false;
        agents[ i ].questionMode = false;
    }
    agents[ 0 ].shell = false;

    const size_t preference[] = { 2, 0, 1 };
    size_t chosen = agents.size();
    for ( size_t i=0; i<agents.size(); ++i )
    {
        if ( agents[ i ].IsInstalled() && agents[ i ].name == settings.defaultAgent )
            chosen = i;
    }
    for ( size_t i=0; i<3 && chosen == agents.size(); ++i )
    {
        if ( agents[ preference[ i ] ].IsInstalled() )
            chosen = preference[ i ];
    }
    if ( chosen < agents.size() )
        agents[ chosen ].isDefault = true;
    return agents;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
DefaultAgentName( const SToolSettings& settings )
{
    const std::vector< SAgent > agents = GetAgents( settings );
    for ( size_t i=0; i<agents.size(); ++i )
    {
        if ( agents[ i ].isDefault )
            return agents[ i ].name;
    }
    return ClaudeCodeAgent;
}

/*-------------------------------------------------------------------------*/

/** What the delegate tools say about the agents besides their own description */
static CORE::CString
DescribeAgentChoice( const SToolSettings& settings )
{
    const std::vector< SAgent > agents = GetAgents( settings );
    CORE::CString text;
    bool anySandboxed = false;
    for ( size_t i=0; i<agents.size(); ++i )
    {
        const SAgent& agent = agents[ i ];
        if ( !agent.IsInstalled() )
            continue;
        anySandboxed = anySandboxed || agent.IsSandboxed();
        text += "\nagent=" + agent.name + ( agent.isDefault ? " (default)" : "" ) + ": " +
                ( !agent.IsSandboxed() ? "reads and edits files only: no shell, builds or tests."
                  : agent.shell ? "in a sandbox container without network that sees only repo_dir; it can run shell commands "
                                  "there with the build tools of its image, so ask it to build and test its change."
                                : "in a sandbox container without network that sees only repo_dir; reads and edits files only: "
                                  "no shell, builds or tests." );
    }
    if ( anySandboxed )
        text += "\nReview what a sandboxed agent wrote before running it here.";
    return text;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AgentPropertyDescription( const SToolSettings& settings )
{
    return "The agent program: trueforge, claude-code or openharness, as local_llm_status lists them. Default: " + DefaultAgentName( settings );
}

/*-------------------------------------------------------------------------*/

/**
 *  The agent a call names with "agent", without a name the default one.
 *  @return false with the reason in 'error'
 */
static bool
SelectAgent( const SToolSettings& settings        ,
             const CORE::CDataNode& arguments     ,
             SAgent& agent                        ,
             CORE::CString& error                 )
{
    CORE::CString name = arguments.GetAttributeValue( "agent" ).AsString();
    if ( name.IsNULLOrEmpty() )
        name = DefaultAgentName( settings );
    const std::vector< SAgent > agents = GetAgents( settings );
    for ( size_t i=0; i<agents.size(); ++i )
    {
        if ( agents[ i ].name != name )
            continue;
        agent = agents[ i ];
        if ( agent.IsInstalled() )
            return true;
        error = "The agent " + name + " is not installed on this MCP server" +
                ( agent.installSetting.IsNULLOrEmpty() ? CORE::CString::Empty : " (llm/mcp/config.env: " + agent.installSetting + "=true, then llm/mcp/install.sh)" ) +
                ". Use agent=" + DefaultAgentName( settings ) + ".";
        return false;
    }
    error = "There is no agent '" + name + "'. Agents: " + ClaudeCodeAgent + ", " + OpenHarnessAgent + ", " + TrueForgeAgent + ".";
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Asks a sandboxed agent whether it can run tasks now; sets agent.questionMode
 *  @param report   what it says about itself, or why it is not usable
 */
static bool
CheckAgent( SAgent& agent, CORE::CString& report )
{GUCEF_TRACE;

    CORE::CProcess::TStringVector args;
    args.push_back( agent.script );
    args.push_back( "--check" );
    CProcessRun run;
    if ( !run.Start( "bash", args, CORE::CString::Empty, CORE::CProcess::TStringMap(), AgentCheckTimeoutInMs ) )
    {
        report = "its script cannot be started";
        return false;
    }
    run.RunToEnd();
    report = CORE::CString( run.GetOutput() ).ReplaceSubstr( "\r", "" ).ReplaceSubstr( "\n", " " ).Trim( true ).Trim( false );
    if ( run.TimedOut() )
        report = "its check timed out";
    if ( run.TimedOut() || 0 != run.GetExitCode() )
        return false;
    agent.questionMode = std::string::npos != report.STL_String().find( QuestionModeNote );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The sandboxed agent that answers questions: the first installed one that is ready and has a question mode,
 *  trueforge first.
 *  @return false with the reason in 'reason'
 */
static bool
SelectQuestionAgent( const SToolSettings& settings, SAgent& chosen, CORE::CString& reason )
{GUCEF_TRACE;

    std::vector< SAgent > agents = GetAgents( settings );
    reason = CORE::CString::Empty;
    for ( size_t i=agents.size(); i>0; --i )
    {
        SAgent& agent = agents[ i-1 ];
        if ( !agent.IsInstalled() || !agent.IsSandboxed() )
            continue;
        CORE::CString report;
        const bool ready = CheckAgent( agent, report );
        if ( ready && agent.questionMode )
        {
            chosen = agent;
            return true;
        }
        reason += ( reason.IsNULLOrEmpty() ? "" : "; " ) + agent.name + ( ready ? CORE::CString( " has no question mode" ) : ": " + report );
    }
    if ( reason.IsNULLOrEmpty() )
        reason = "no sandboxed agent is installed: llm/mcp/config.env MCP_TRUEFORGE=true, then llm/mcp/install.sh";
    return false;
}

/*-------------------------------------------------------------------------*/

/** The agents of this server, for local_llm_status; the sandboxed ones are asked whether they can run tasks now */
static CORE::CString
DescribeAgents( const SToolSettings& settings )
{GUCEF_TRACE;

    std::vector< SAgent > agents = GetAgents( settings );
    CORE::CString text = "Agents for delegation: ";
    for ( size_t i=0; i<agents.size(); ++i )
    {
        SAgent& agent = agents[ i ];
        text += ( i > 0 ? ", " : "" ) + agent.name;
        if ( !agent.IsInstalled() )
        {
            text += " (not installed)";
            continue;
        }
        if ( !agent.IsSandboxed() )
        {
            text += CORE::CString( " (" ) + ( agent.isDefault ? "default; " : "" ) + "reads and edits files)";
            continue;
        }
        CORE::CString report;
        if ( CheckAgent( agent, report ) )
            text += " (" + report + ( agent.isDefault ? "; default" : "" ) + ")";
        else
            text += " (not usable: " + report + ")" + ( agent.isDefault ? " [default]" : "" );
    }
    return text + "\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  bash for local-agent.sh and the sandboxed agents, PowerShell for local-agent.ps1.
 *  @param question  'task' is a question for the question mode of a sandboxed agent
 */
static void
BuildAgentCommand( const SAgent& agent                    ,
                   const CORE::CString& repoDir           ,
                   const CORE::CString& task              ,
                   CORE::CString& exe                     ,
                   CORE::CProcess::TStringVector& args    ,
                   bool question = false                  )
{
    args.clear();
    if ( agent.script.Lowercase().EndsWith( ".ps1" ) )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        exe = "powershell.exe";
        #else
        exe = "pwsh";
        #endif
        args.push_back( "-NoProfile" );
        args.push_back( "-ExecutionPolicy" );
        args.push_back( "Bypass" );
        args.push_back( "-File" );
        args.push_back( agent.script );
        args.push_back( "-Dir" );
        args.push_back( repoDir );
        args.push_back( task );
    }
    else
    {
        exe = "bash";
        args.push_back( agent.script );
        args.push_back( "-C" );
        args.push_back( repoDir );
        if ( question )
            args.push_back( "--question" );
        args.push_back( task );
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CProcess::TStringMap
AgentEnvironment( const SAgent& agent, const SEndpointState& endpoint, const CLlmEndpointPool& pool, const SToolSettings& settings )
{
    CORE::CProcess::TStringMap env;
    if ( agent.IsSandboxed() )
        env[ agent.settingsPrefix + "_CALL_TIMEOUT" ] = CORE::UInt32ToString( settings.agentTimeoutInSecs );   // ends the container too
    env[ "LOCAL_LLM_URL" ] = endpoint.url;
    if ( !pool.GetApiKey().IsNULLOrEmpty() )
        env[ "LOCAL_LLM_API_KEY" ] = pool.GetApiKey();
    const CORE::CString& model = endpoint.model.IsNULLOrEmpty() ? settings.model : endpoint.model;
    if ( !model.IsNULLOrEmpty() )
        env[ "LOCAL_LLM_MODEL" ] = model;
    return env;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Seconds( UInt64 ms )
{
    return CORE::UInt64ToString( ms / 1000 ) + "s";
}

/*-------------------------------------------------------------------------*/

/** Reports progress at most every ProgressIntervalInMs */
class CProgressReporter
{
    public:

    explicit CProgressReporter( GUCEF::COM::CIMcpRunHost& host )
        : m_host( host )
        , m_startTicks( MT::PrecisionTickCount() )
        , m_lastMs( 0 )
    {
    }

    void Report( Float64 progress, Float64 total, const CORE::CString& message )
    {
        const UInt64 elapsed = MilliSecsSince( m_startTicks );
        if ( elapsed - m_lastMs < ProgressIntervalInMs )
            return;
        m_lastMs = elapsed;
        m_host.ReportProgress( progress, total, message + ", " + Seconds( elapsed ) );
    }

    UInt64 GetElapsedMs( void ) const
    {
        return MilliSecsSince( m_startTicks );
    }

    private:

    GUCEF::COM::CIMcpRunHost& m_host;
    UInt64 m_startTicks;
    UInt64 m_lastMs;
};

/*-------------------------------------------------------------------------*/

static bool
ReadTextFile( const CORE::CString& path, std::string& content )
{
    std::ifstream file( path.C_String(), std::ios::in | std::ios::binary );
    if ( !file )
        return false;
    content.assign( ( std::istreambuf_iterator< char >( file ) ), std::istreambuf_iterator< char >() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** path, or path:START-END for lines START to END */
static void
ParsePathSpec( const CORE::CString& spec, CORE::CString& path, UInt32& firstLine, UInt32& lastLine )
{
    path = spec;
    firstLine = 1;
    lastLine = GUCEF_UINT32MAX;
    const std::string text = spec.STL_String();
    const size_t colon = text.rfind( ':' );
    if ( std::string::npos == colon || colon < 2 )
        return;
    const std::string range = text.substr( colon + 1 );
    const size_t dash = range.find( '-' );
    if ( std::string::npos == dash || 0 == dash || range.find_first_not_of( "0123456789-" ) != std::string::npos )
        return;
    path = text.substr( 0, colon );
    firstLine = CORE::StringToUInt32( range.substr( 0, dash ), 1 );
    lastLine = CORE::StringToUInt32( range.substr( dash + 1 ), GUCEF_UINT32MAX );
    if ( 0 == firstLine )
        firstLine = 1;
}

/*-------------------------------------------------------------------------*/

/** Lines firstLine to lastLine, each prefixed with its number. @return false for files that are not text */
static bool
NumberLines( const std::string& content, UInt32 firstLine, UInt32 lastLine, std::string& numbered, UInt32& lineCount )
{
    if ( std::string::npos != content.find( '\0' ) )
        return false;
    numbered.clear();
    lineCount = 0;
    UInt32 number = 1;
    size_t start = 0;
    while ( start < content.size() && number <= lastLine )
    {
        size_t end = content.find( '\n', start );
        if ( std::string::npos == end )
            end = content.size();
        if ( number >= firstLine )
        {
            numbered += CORE::UInt32ToString( number ).STL_String() + ": " + content.substr( start, end - start ) + "\n";
            ++lineCount;
        }
        ++number;
        start = end + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The DI_ functions of gucefCORE are not thread-safe; tool calls run in parallel */
static MT::CMutex g_directoryLock;

/** Files below 'dir' as paths relative to it, without hidden files and directories (.git and such) */
static void
ListFiles( const std::string& dir, const std::string& relative, std::vector< std::string >& files, UInt32 depth )
{
    if ( depth > 32 || files.size() >= MaxGlobFiles * 10 )
        return;
    std::vector< std::string > subDirs;
    struct CORE::SDI_Data* entry = CORE::DI_First_Dir_Entry( dir.c_str() );
    if ( GUCEF_NULL == entry )
        return;
    do
    {
        const std::string name = CORE::DI_Name( entry );
        if ( name.empty() || '.' == name[ 0 ] )
            continue;
        const std::string path = relative.empty() ? name : relative + "/" + name;
        if ( 1 == CORE::DI_Is_It_A_File( entry ) )
            files.push_back( path );
        else
            subDirs.push_back( name );
    }
    while ( 0 != CORE::DI_Next_Dir_Entry( entry ) );
    CORE::DI_Cleanup( entry );

    for ( size_t i=0; i<subDirs.size(); ++i )
        ListFiles( dir + "/" + subDirs[ i ], relative.empty() ? subDirs[ i ] : relative + "/" + subDirs[ i ], files, depth + 1 );
}

/*-------------------------------------------------------------------------*/

static bool
HasWildcard( const std::string& text )
{
    return std::string::npos != text.find_first_of( "*?" );
}

/*-------------------------------------------------------------------------*/

/**
 *  The files a pattern matches, sorted. 'shown' receives each path as the pattern spells it (relative stays
 *  relative), 'full' the path to open
 */
static void
ExpandGlob( const CORE::CString& baseDir                ,
            const CORE::CString& pattern                ,
            std::vector< std::string >& shown           ,
            std::vector< std::string >& full            )
{
    std::string normalized = pattern.STL_String();
    std::replace( normalized.begin(), normalized.end(), '\\', '/' );

    // the directories before the first wildcard are where the search starts
    size_t wildcard = normalized.find_first_of( "*?" );
    size_t split = normalized.rfind( '/', wildcard );
    const std::string prefix = std::string::npos == split ? std::string() : normalized.substr( 0, split );
    const std::string rest = std::string::npos == split ? normalized : normalized.substr( split + 1 );

    std::string root = prefix;
    if ( !CORE::IsAbsolutePath( prefix ) && !baseDir.IsNULLOrEmpty() )
        root = prefix.empty() ? baseDir.STL_String() : CORE::CombinePath( baseDir, prefix ).STL_String();
    std::replace( root.begin(), root.end(), '\\', '/' );
    if ( root.empty() )
        root = ".";

    std::vector< std::string > files;
    {
        MT::CScopeMutex lock( g_directoryLock );
        ListFiles( root, std::string(), files, 0 );
    }
    std::sort( files.begin(), files.end() );
    for ( size_t i=0; i<files.size() && shown.size() < MaxGlobFiles; ++i )
    {
        if ( !GlobMatch( rest.c_str(), files[ i ].c_str() ) )
            continue;
        shown.push_back( prefix.empty() ? files[ i ] : prefix + "/" + files[ i ] );
        full.push_back( root + "/" + files[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Timestamp( void )
{
    char buffer[ 32 ];
    time_t now = time( GUCEF_NULL );
    strftime( buffer, sizeof( buffer ), "%Y%m%d-%H%M%S", localtime( &now ) );
    return buffer;
}

/*-------------------------------------------------------------------------*/

/**
 *  Picks an endpoint. A model named in the call ('model') is required. Without one the configured model is preferred
 *  and any other model is used when no server runs it.
 *  @return false with the reason in 'error'
 */
static bool
AcquireForModel( CLlmEndpointPool& pool                       ,
                 const std::vector< SEndpointState >& states  ,
                 const CORE::CString& model                   ,
                 const SToolSettings& settings                ,
                 SEndpointState& chosen                       ,
                 CORE::CString& error                         )
{
    if ( !model.IsNULLOrEmpty() )
    {
        if ( pool.AcquireFrom( states, chosen, model ) )
            return true;
        const CORE::CString models = pool.DescribeModels( states );
        error = "No reachable LLM server runs model '" + model + "'. " +
                ( models.IsNULLOrEmpty() ? CORE::CString( "No model is reachable." ) : "Reachable models: " + models + ". Name one of those, or leave model out." );
        return false;
    }
    if ( !settings.model.IsNULLOrEmpty() && pool.AcquireFrom( states, chosen, settings.model ) )
        return true;
    if ( pool.AcquireFrom( states, chosen ) )
        return true;
    error = "No local LLM server is usable.";
    return false;
}

/*-------------------------------------------------------------------------*/

/** As AcquireForModel(), after probing the endpoints; the reason includes their states */
static bool
AcquireForModel( CLlmEndpointPool& pool        ,
                 const CORE::CString& model    ,
                 const SToolSettings& settings ,
                 SEndpointState& chosen        ,
                 CORE::CString& error          )
{
    std::vector< SEndpointState > states;
    pool.ProbeAll( states );
    if ( AcquireForModel( pool, states, model, settings, chosen, error ) )
        return true;
    error += "\n" + pool.Describe( states );
    return false;
}

/*-------------------------------------------------------------------------*/

/** As AcquireForModel() for an agent run (CLlmEndpointPool::AcquireForAgent), once */
static bool
TryAcquireForAgent( CLlmEndpointPool& pool                       ,
                    const std::vector< SEndpointState >& states  ,
                    const CORE::CString& model                   ,
                    const SToolSettings& settings                ,
                    SEndpointState& chosen                       ,
                    bool& mustWait                               ,
                    UInt64 ticket = 0                            )
{
    if ( !model.IsNULLOrEmpty() )
        return pool.AcquireForAgent( states, chosen, model, mustWait, ticket );
    if ( !settings.model.IsNULLOrEmpty() )
    {
        if ( pool.AcquireForAgent( states, chosen, settings.model, mustWait, ticket ) )
            return true;
        if ( mustWait )
            return false;
    }
    return pool.AcquireForAgent( states, chosen, CORE::CString::Empty, mustWait, ticket );
}

/*-------------------------------------------------------------------------*/

/** A place in the queue of agent runs, given up when it goes out of scope */
class CQueuePlace
{
    public:

    explicit CQueuePlace( CLlmEndpointPool& pool ) : m_pool( pool ), m_ticket( 0 ) {}
    ~CQueuePlace() { Leave(); }

    void Join( const CORE::CString& model, const CORE::CString& what )
    {
        if ( 0 == m_ticket )
            m_ticket = m_pool.JoinAgentQueue( model, what );
    }

    void Leave( void )
    {
        if ( 0 != m_ticket )
            m_pool.LeaveAgentQueue( m_ticket );
        m_ticket = 0;
    }

    UInt64 GetTicket( void ) const { return m_ticket; }

    /** "waiting for the slot: position 2 of 3 in the queue, 2 agent runs under way" */
    CORE::CString Describe( UInt32& position ) const
    {
        UInt32 length = 0;
        UInt32 running = 0;
        m_pool.GetAgentQueue( m_ticket, position, length, running );
        return "waiting for the slot: position " + CORE::UInt32ToString( position ) + " of " + CORE::UInt32ToString( length ) +
               " in the queue, " + CORE::UInt32ToString( running ) + ( 1 == running ? " agent run under way" : " agent runs under way" );
    }

    private:

    CQueuePlace( const CQueuePlace& src );
    CQueuePlace& operator=( const CQueuePlace& src );

    CLlmEndpointPool& m_pool;
    UInt64 m_ticket;
};

/*-------------------------------------------------------------------------*/

/**
 *  Picks an endpoint for an agent run, to be released with ReleaseForAgent(). While each usable endpoint is full of
 *  agent runs of this server it waits in their queue, reporting its position, first come first served.
 *  @param waitedMs  how long it waited
 *  @return false with the reason in 'error': no usable endpoint, the call was cancelled or no slot became free
 */
static bool
AcquireForAgent( CLlmEndpointPool& pool            ,
                 const CORE::CString& model        ,
                 const SToolSettings& settings     ,
                 GUCEF::COM::CIMcpRunHost& host                   ,
                 CProgressReporter& progress       ,
                 const char* what                  ,
                 SEndpointState& chosen            ,
                 UInt64& waitedMs                  ,
                 CORE::CString& error              )
{GUCEF_TRACE;

    waitedMs = 0;
    std::vector< SEndpointState > states;
    pool.ProbeAll( states );
    const UInt64 startTicks = MT::PrecisionTickCount();
    const UInt64 maxStandstillMs = (UInt64) settings.agentTimeoutInSecs * 1000 * SlotWaitFactor;
    UInt64 probedAtMs = 0;
    UInt64 movedAtMs = 0;
    UInt32 lastPosition = 0;
    CQueuePlace place( pool );
    for (;;)
    {
        bool mustWait = false;
        if ( TryAcquireForAgent( pool, states, model, settings, chosen, mustWait, place.GetTicket() ) )
        {
            waitedMs = 0 != place.GetTicket() ? MilliSecsSince( startTicks ) : 0;
            return true;
        }
        if ( !mustWait )
        {
            const CORE::CString models = pool.DescribeModels( states );
            error = ( model.IsNULLOrEmpty() ? CORE::CString( "No local LLM server is usable." )
                      : "No reachable LLM server runs model '" + model + "'. " +
                        ( models.IsNULLOrEmpty() ? CORE::CString( "No model is reachable." ) : "Reachable models: " + models + ". Name one of those, or leave model out." ) ) +
                    "\n" + pool.Describe( states );
            return false;
        }
        const bool joins = 0 == place.GetTicket();
        place.Join( model, what );
        UInt32 position = 0;
        const CORE::CString waiting = place.Describe( position );
        const UInt64 elapsedMs = MilliSecsSince( startTicks );
        if ( joins || position != lastPosition )
        {
            lastPosition = position;
            movedAtMs = elapsedMs;
            host.ReportProgress( 0.0, -1.0, waiting );
        }
        if ( host.IsCancellationRequested() )
        {
            error = "Cancelled while waiting for the slot.\n";
            return false;
        }
        // a long queue only makes the call take longer; one that does not move at all is given up on
        if ( elapsedMs - movedAtMs > maxStandstillMs )
        {
            error = "No slot became free for an agent and the queue did not move for " + Seconds( maxStandstillMs ) + ".\n";
            return false;
        }
        progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, waiting );
        MT::PrecisionDelay( SlotRetryInMs );
        if ( elapsedMs - probedAtMs >= SlotProbeIntervalInMs )
        {
            probedAtMs = elapsedMs;
            pool.ProbeAll( states );
        }
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  A chat completion on 'endpoint', which the caller acquired, naming the model the server runs. When the server does
 *  not respond and is gone, the request goes to the next usable endpoint for 'model' (as AcquireForModel()) with a
 *  context of at least 'minContextSize' tokens (0: any). Releases every endpoint it used; 'endpoint' is the last one
 *  tried.
 */
static bool
ChatWithFailover( CLlmEndpointPool& pool            ,
                  SEndpointState& endpoint          ,
                  SChatRequest request              ,
                  const CORE::CString& model        ,
                  const SToolSettings& settings     ,
                  UInt32 minContextSize             ,
                  CORE::CString& answer             ,
                  CORE::CString& error              )
{
    for ( UInt32 attempt=0; ; ++attempt )
    {
        if ( !endpoint.model.IsNULLOrEmpty() )
            request.model = endpoint.model;
        else
            request.model = settings.model;
        bool connectionFailed = false;
        const bool answered = ChatCompletion( endpoint.url, pool.GetApiKey(), request, answer, error, &connectionFailed );
        pool.Release( endpoint.url );
        if ( answered || !connectionFailed || attempt >= MaxFailovers || pool.Recheck( endpoint.url ) )
            return answered;

        const CORE::CString goneUrl = endpoint.url;
        CORE::CString reason;
        if ( !AcquireForModel( pool, model, settings, endpoint, reason ) )
            return false;
        if ( endpoint.url == goneUrl || ( 0 != minContextSize && 0 != endpoint.contextSize && endpoint.contextSize < minContextSize ) )
        {
            pool.Release( endpoint.url );
            return false;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: " + goneUrl + " is gone (" + error + "), asking " + endpoint.url );
    }
}

/*-------------------------------------------------------------------------*/

/** Why a task on 'url' failed when the server went away during it; empty when it is still there */
static CORE::CString
GoneNote( CLlmEndpointPool& pool, const CORE::CString& url, bool isEphemeral )
{
    if ( pool.Recheck( url ) )
        return CORE::CString::Empty;
    return "The LLM server " + url + " went away during the task" +
           ( isEphemeral ? CORE::CString( " (its machine is not always on)" ) : CORE::CString::Empty ) + ".\n";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE MODEL CATALOGUE                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A token rate measurement of llm/benchmark.sh */
struct SMeasurement
{
    CORE::CString date;
    CORE::CString profile;      /**< empty: no profile, the settings of the instance */
    CORE::CString engine;
    CORE::CString model;
    CORE::CString build;
    Float64 promptPerSecond;
    Float64 generationPerSecond;
    UInt32 promptTokens;
    UInt32 generatedTokens;
};

/** A model profile as it applies to one instance */
struct SProfile
{
    CORE::CString name;
    CORE::CString description;
    CORE::CString alias;
    CORE::CString engine;       /**< the engine that would serve it on the instance */
    CORE::CString reason;       /**< why it does not fit */
    CORE::CString evidence;     /**< why its files count as downloaded */
    bool fits;
    bool downloaded;
    UInt32 downloadGB;
};

/** An LLM server instance: a deployment of namespace llm */
struct SInstance
{
    CORE::CString name;
    CORE::CString node;
    CORE::CString url;
    CORE::CString activeProfile;
    CORE::CString activeEngine;
    CORE::CString activeModel;
    CORE::CString listingError;
    CORE::CString switchBlocker;    /**< why model.sh cannot switch it; empty: it can */
    UInt32 replicas;
    UInt32 readyReplicas;
    UInt32 gpus;
    UInt32 vramMiB;
    UInt32 memoryLimitMiB;
    bool nodeReady;
    std::vector< SProfile > profiles;
    std::vector< SMeasurement > measurements;
};

/** The model catalogue llm/mcp/catalogue.py writes */
struct SCatalogue
{
    CORE::CString generated;                    /**< UTC, ISO 8601 */
    std::vector< CORE::CString > switchNodes;   /**< nodes whose MCP service is allowed to switch models */
    std::vector< SInstance > instances;
};

/** What an instance answers right now */
struct SInstanceNow
{
    bool reachable;
    CORE::CString error;
    CORE::CString model;
    UInt32 slots;           /**< 0: unknown */
    UInt32 busySlots;
};

/** The model switches of this process: one at a time, and which instances were switched when */
struct SSwitchState
{
    MT::CMutex lock;
    CORE::CString running;                                  /**< what is being switched, empty when nothing is */
    std::map< CORE::CString, CORE::CString > switchedAt;    /**< instance -> UTC time of its last switch */
};

static SSwitchState g_switchState;

/*-------------------------------------------------------------------------*/

static CORE::CString
UtcTimestamp( void )
{
    char buffer[ 32 ];
    time_t now = time( GUCEF_NULL );
    strftime( buffer, sizeof( buffer ), "%Y-%m-%dT%H:%M:%SZ", gmtime( &now ) );
    return buffer;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attr( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValue( name ).AsString();
}

/*-------------------------------------------------------------------------*/

static bool
LoadCatalogue( const CORE::CString& path, SCatalogue& catalogue, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDataNode root;
    if ( !LoadJsonFile( path, root, error ) )
    {
        error = "The model catalogue " + path + " is not available: " + error +
                ". llm/mcp/cluster.sh on a server node writes it and delivers it to every node.";
        return false;
    }
    catalogue = SCatalogue();
    catalogue.generated = Attr( root, "generated" );
    catalogue.switchNodes = GetStringArray( root, "switchNodes" );

    const CORE::CDataNode* instances = root.FindChild( "instances" );
    if ( GUCEF_NULL == instances )
    {
        error = "The model catalogue " + path + " lists no instances.";
        return false;
    }
    for ( CORE::CDataNode::const_iterator i = instances->ConstBegin(); i != instances->ConstEnd(); ++i )
    {
        const CORE::CDataNode& node = *(*i);
        SInstance instance;
        instance.name = Attr( node, "instance" );
        instance.node = Attr( node, "node" );
        instance.url = Attr( node, "url" );
        instance.activeProfile = Attr( node, "activeProfile" );
        instance.activeEngine = Attr( node, "activeEngine" );
        instance.activeModel = Attr( node, "activeModel" );
        instance.listingError = Attr( node, "listingError" );
        instance.switchBlocker = Attr( node, "switchBlocker" );
        instance.replicas = node.GetAttributeValue( "replicas" ).AsUInt32( 0 );
        instance.readyReplicas = node.GetAttributeValue( "readyReplicas" ).AsUInt32( 0 );
        instance.gpus = node.GetAttributeValue( "gpus" ).AsUInt32( 0 );
        instance.vramMiB = node.GetAttributeValue( "vramMiB" ).AsUInt32( 0 );
        instance.memoryLimitMiB = node.GetAttributeValue( "memoryLimitMiB" ).AsUInt32( 0 );
        instance.nodeReady = node.GetAttributeValue( "nodeReady" ).AsBool( true );

        const CORE::CDataNode* profiles = node.FindChild( "profiles" );
        if ( GUCEF_NULL != profiles )
        {
            for ( CORE::CDataNode::const_iterator p = profiles->ConstBegin(); p != profiles->ConstEnd(); ++p )
            {
                SProfile profile;
                profile.name = Attr( *(*p), "name" );
                profile.description = Attr( *(*p), "description" );
                profile.alias = Attr( *(*p), "alias" );
                profile.engine = Attr( *(*p), "engine" );
                profile.reason = Attr( *(*p), "reason" );
                profile.evidence = Attr( *(*p), "downloadedEvidence" );
                profile.fits = (*p)->GetAttributeValue( "fits" ).AsBool( false );
                profile.downloaded = (*p)->GetAttributeValue( "downloaded" ).AsBool( false );
                profile.downloadGB = (*p)->GetAttributeValue( "downloadGB" ).AsUInt32( 0 );
                if ( !profile.name.IsNULLOrEmpty() )
                    instance.profiles.push_back( profile );
            }
        }

        const CORE::CDataNode* measurements = node.FindChild( "measurements" );
        if ( GUCEF_NULL != measurements )
        {
            for ( CORE::CDataNode::const_iterator m = measurements->ConstBegin(); m != measurements->ConstEnd(); ++m )
            {
                SMeasurement measurement;
                measurement.date = Attr( *(*m), "date" );
                measurement.profile = Attr( *(*m), "profile" );
                measurement.engine = Attr( *(*m), "engine" );
                measurement.model = Attr( *(*m), "model" );
                measurement.build = Attr( *(*m), "build" );
                measurement.promptPerSecond = (*m)->GetAttributeValue( "promptPerSecond" ).AsFloat64( 0.0 );
                measurement.generationPerSecond = (*m)->GetAttributeValue( "generationPerSecond" ).AsFloat64( 0.0 );
                measurement.promptTokens = (*m)->GetAttributeValue( "promptTokens" ).AsUInt32( 0 );
                measurement.generatedTokens = (*m)->GetAttributeValue( "generatedTokens" ).AsUInt32( 0 );
                instance.measurements.push_back( measurement );
            }
        }
        if ( !instance.name.IsNULLOrEmpty() )
            catalogue.instances.push_back( instance );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Rate( Float64 value )
{
    char buffer[ 32 ];
    snprintf( buffer, sizeof( buffer ), "%.1f", value );
    return buffer;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
DescribeMeasurement( const SMeasurement& measurement )
{
    CORE::CString text = "read " + Rate( measurement.promptPerSecond ) + " tok/s, generate " + Rate( measurement.generationPerSecond ) +
                         " tok/s (" + measurement.engine + ", " + CORE::UInt32ToString( measurement.promptTokens ) + " prompt and " +
                         CORE::UInt32ToString( measurement.generatedTokens ) + " generated tokens, measured " + measurement.date;
    if ( !measurement.build.IsNULLOrEmpty() )
        text += ", build " + measurement.build;
    return text + ")";
}

/*-------------------------------------------------------------------------*/

/**
 *  The measurements of a profile on the instance, one line each, with a line that says so when the engine that would
 *  serve it has none. Measurements of other instances or nodes never stand in
 */
static CORE::CString
DescribeMeasurements( const SInstance& instance, const CORE::CString& profile, const CORE::CString& engine, const CORE::CString& indent )
{
    CORE::CString text;
    bool measured = false;
    for ( size_t i=0; i<instance.measurements.size(); ++i )
    {
        const SMeasurement& measurement = instance.measurements[ i ];
        if ( measurement.profile != profile )
            continue;
        measured = measured || engine.IsNULLOrEmpty() || measurement.engine == engine;
        text += indent + DescribeMeasurement( measurement ) + "\n";
    }
    if ( !measured )
        text += indent + "not measured" + ( engine.IsNULLOrEmpty() ? CORE::CString::Empty : " with " + engine ) + " on this instance\n";
    return text;
}

/*-------------------------------------------------------------------------*/

/** Whether this process switched the instance after the catalogue was written, so its active profile is outdated */
static bool
SwitchedSince( const CORE::CString& instance, const CORE::CString& generated )
{
    MT::CScopeMutex lock( g_switchState.lock );
    std::map< CORE::CString, CORE::CString >::const_iterator found = g_switchState.switchedAt.find( instance );
    return found != g_switchState.switchedAt.end() && !( (*found).second.STL_String() < generated.STL_String() );
}

/*-------------------------------------------------------------------------*/

/** The measured rates of the servers that answer, from the catalogue; empty when it knows none of them */
static CORE::CString
DescribeServerRates( const CORE::CString& catalogueFile, const std::vector< SEndpointState >& states )
{GUCEF_TRACE;

    if ( catalogueFile.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    SCatalogue catalogue;
    CORE::CString error;
    if ( !LoadCatalogue( catalogueFile, catalogue, error ) )
        return CORE::CString::Empty;
    CORE::CString text;
    for ( size_t s=0; s<states.size(); ++s )
    {
        if ( !states[ s ].reachable )
            continue;
        for ( size_t i=0; i<catalogue.instances.size(); ++i )
        {
            const SInstance& instance = catalogue.instances[ i ];
            if ( instance.url != states[ s ].url )
                continue;
            text += "  " + states[ s ].url + " (" + instance.name + " on " + instance.node + "): ";
            const SMeasurement* found = GUCEF_NULL;
            // only a measurement of what the server runs now counts
            if ( instance.activeModel == states[ s ].model && !SwitchedSince( instance.name, catalogue.generated ) )
            {
                for ( size_t m=0; m<instance.measurements.size(); ++m )
                {
                    const SMeasurement& measurement = instance.measurements[ m ];
                    if ( measurement.profile == instance.activeProfile && measurement.engine == instance.activeEngine && measurement.model == states[ s ].model )
                        found = &measurement;
                }
                text += GUCEF_NULL != found ? DescribeMeasurement( *found ) : CORE::CString( "not measured" );
            }
            else
            {
                text += "the model catalogue does not have its present model yet";
            }
            text += "\n";
        }
    }
    return text.IsNULLOrEmpty() ? text : "Measured token rates:\n" + text;
}

/*-------------------------------------------------------------------------*/

static void
ProbeInstance( const CORE::CString& url, const CORE::CString& apiKey, SInstanceNow& now )
{GUCEF_TRACE;

    now.reachable = false;
    now.error.Clear();
    now.model.Clear();
    now.slots = 0;
    now.busySlots = 0;
    if ( url.IsNULLOrEmpty() )
    {
        now.error = "its address is not known";
        return;
    }
    CORE::CDataNode health;
    if ( !HttpGetJson( url + "/health", apiKey, InstanceProbeTimeoutInMs, health, now.error ) )
        return;
    now.reachable = true;
    CORE::CDataNode props;
    if ( HttpGetJson( url + "/props", apiKey, InstanceProbeTimeoutInMs, props, now.error ) )
        now.model = Attr( props, "model_alias" );
    CORE::CDataNode slots;
    if ( HttpGetJson( url + "/slots", apiKey, InstanceProbeTimeoutInMs, slots, now.error ) )
    {
        for ( CORE::CDataNode::const_iterator i = slots.ConstBegin(); i != slots.ConstEnd(); ++i )
        {
            ++now.slots;
            if ( (*i)->GetAttributeValue( "is_processing" ).AsBool( true ) )
                ++now.busySlots;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Names that are safe as arguments: letters, digits, '.', '_' and '-', starting with a letter or digit */
static bool
IsSafeName( const CORE::CString& name )
{
    const std::string text = name.STL_String();
    if ( text.empty() || text.size() > 128 || !isalnum( (unsigned char) text[ 0 ] ) )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
        if ( !isalnum( (unsigned char) text[ i ] ) && '.' != text[ i ] && '_' != text[ i ] && '-' != text[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Which MCP services can switch, for a server that cannot */
static CORE::CString
DescribeSwitchNodes( const SCatalogue& catalogue )
{
    CORE::CString nodes;
    for ( size_t i=0; i<catalogue.switchNodes.size(); ++i )
        nodes += ( i > 0 ? ", " : "" ) + catalogue.switchNodes[ i ];
    if ( nodes.IsNULLOrEmpty() )
        return "No MCP service is allowed to switch models: set MCP_ALLOW_SWITCH=true in llm/mcp/config.env of a server node and "
               "run llm/mcp/install.sh there, or run llm/model.sh use NAME on a server node by hand.";
    return "The MCP service of these nodes can: " + nodes + ". Use switch_local_model of that node's MCP server, or run "
           "llm/model.sh use NAME on a server node.";
}

/*-------------------------------------------------------------------------*/

/** The last 'count' lines of an output */
static CORE::CString
LastLines( const std::string& output, size_t count )
{
    const std::string tail = CBuildLogDigest::Tail( output, (UInt32) count, 4000 );
    return tail.empty() ? CORE::CString( "(no output)\n" ) : CORE::CString( tail );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE TOOLS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

class CStatusTool : public COM::CIMcpTool
{
    public:

    CStatusTool( CLlmEndpointPool& pool, const SToolSettings& settings )
        : m_pool( pool )
        , m_settings( settings )
    {
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "local_llm_status";
        descriptor.title = "Local LLM status";
        descriptor.description = StatusDescription;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.SetNoArguments();
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        std::vector< SEndpointState > states;
        m_pool.ProbeAll( states, true );
        bool anyUsable = false;
        for ( size_t i=0; i<states.size(); ++i )
            anyUsable = anyUsable || m_pool.IsUsable( states[ i ] );

        const CORE::CString models = m_pool.DescribeModels( states );
        result.AddText( "LLM servers, in order of preference:\n" + m_pool.Describe( states ) +
                        ( models.IsNULLOrEmpty() ? CORE::CString::Empty : "Models: " + models + ". Name one as model to use it.\n" ) +
                        DescribeServerRates( m_settings.catalogueFile, states ) +
                        DescribeAgents( m_settings ) +
                        ( HasAgent( m_settings ) ? m_pool.DescribeAgentRuns( states ) : CORE::CString::Empty ) +
                        ( anyUsable ? "Delegation is available." : "Delegation is not available: no LLM server is usable." ) );
        result.isError = !anyUsable;
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
};

/*-------------------------------------------------------------------------*/

/** The state of repoDir before a task, and what a task changed compared to it */
struct SChangeReport
{
    bool known;                         /**< the directory could be compared */
    bool changed;
    TFileChangeVector files;
    std::string diff;
    std::vector< std::string > flags;

    SChangeReport( void ) : known( false ), changed( false ), files(), diff(), flags() {}
};

/*-------------------------------------------------------------------------*/

static SChangeReport
CompareWithSnapshot( CRepoSnapshot& snapshot, const CORE::CString& repoDir, const std::vector< std::string >& scope )
{GUCEF_TRACE;

    SChangeReport report;
    report.known = snapshot.Compare( report.files, report.diff );
    if ( !report.known )
        return report;
    report.changed = !report.files.empty();

    std::set< std::string > moduleDirs;
    for ( size_t i=0; i<report.files.size(); ++i )
    {
        const size_t slash = report.files[ i ].path.rfind( '/' );
        const std::string directory = std::string::npos == slash ? std::string() : report.files[ i ].path.substr( 0, slash );
        const CORE::CString moduleInfo = directory.empty() ? CORE::CString( "ModuleInfo.xml" ) : CORE::CString( directory + "/ModuleInfo.xml" );
        if ( CORE::FileExists( CORE::CombinePath( repoDir, moduleInfo ) ) )
            moduleDirs.insert( directory );
    }
    CollectChangeFlags( report.files, report.diff, scope, moduleDirs, report.flags );
    return report;
}

/*-------------------------------------------------------------------------*/

/** The CHANGES and FLAGS of a result */
static CORE::CString
FormatChanges( const SChangeReport& report )
{GUCEF_TRACE;

    if ( !report.known )
        return "CHANGES: unknown: repo_dir is no git repository that can be compared; review the files of the task\n"
               "FLAGS: unknown\n";
    if ( !report.changed )
        return "CHANGES: none\nFLAGS: none\n";

    UInt64 added = 0;
    UInt64 deleted = 0;
    for ( size_t i=0; i<report.files.size(); ++i )
    {
        added += report.files[ i ].added;
        deleted += report.files[ i ].deleted;
    }
    CORE::CString text = "CHANGES: " + CORE::UInt32ToString( (UInt32) report.files.size() ) + ( 1 == report.files.size() ? " file, +" : " files, +" ) +
                         CORE::UInt64ToString( added ) + " -" + CORE::UInt64ToString( deleted ) + "\n";
    for ( size_t i=0; i<report.files.size() && i<MaxListedChanges; ++i )
    {
        const SFileChange& file = report.files[ i ];
        text += "  " + CORE::CString( file.path ) + ( file.binary ? CORE::CString( " (binary)" ) : " +" + CORE::UInt32ToString( file.added ) + " -" + CORE::UInt32ToString( file.deleted ) ) + "\n";
    }
    if ( report.files.size() > MaxListedChanges )
        text += "  and " + CORE::UInt32ToString( (UInt32) ( report.files.size() - MaxListedChanges ) ) + " more\n";

    if ( report.flags.empty() )
        return text + "FLAGS: none\n";
    text += "FLAGS:\n";
    for ( size_t i=0; i<report.flags.size(); ++i )
        text += "  " + CORE::CString( report.flags[ i ].size() > MaxFlagChars ? report.flags[ i ].substr( 0, MaxFlagChars ) + "..." : report.flags[ i ] ) + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

/** The diff of a change when it is small, saving the reviewer a call to git diff */
static CORE::CString
FormatDiff( const SChangeReport& report, UInt32 maxDiffLines )
{GUCEF_TRACE;

    if ( !report.changed || 0 == maxDiffLines )
        return CORE::CString::Empty;
    const CORE::CString diff( report.diff );
    if ( CountLines( diff ) > maxDiffLines )
        return "The diff is over " + CORE::UInt32ToString( maxDiffLines ) + " lines: review it with git diff (new files: read them).\n";
    return "diff:\n" + diff;
}

/*-------------------------------------------------------------------------*/

/** What the output of an agent says: its last words, its tool calls and what the sandbox reported */
struct SAgentWords
{
    std::vector< std::string > said;        /**< lines after the last tool call */
    std::vector< std::string > security;    /**< SECURITY: lines of the sandbox */
    UInt32 toolCalls;
    UInt32 failedCalls;

    SAgentWords( void ) : said(), security(), toolCalls( 0 ), failedCalls( 0 ) {}
};

/*-------------------------------------------------------------------------*/

static SAgentWords
ReadAgentWords( const std::string& output )
{GUCEF_TRACE;

    SAgentWords words;
    const std::string clean = CleanAgentOutput( output, std::string::npos ).STL_String();
    size_t start = 0;
    while ( start < clean.size() )
    {
        size_t end = clean.find( '\n', start );
        if ( std::string::npos == end )
            end = clean.size();
        std::string line = clean.substr( start, end - start );
        start = end + 1;

        if ( 0 == line.compare( 0, 2, "> " ) )
        {
            ++words.toolCalls;
            if ( std::string::npos != line.find( ": failed" ) )
                ++words.failedCalls;
            words.said.clear();
        }
        else if ( 0 == line.compare( 0, 9, "SECURITY:" ) )
            words.security.push_back( line );
        else if ( std::string::npos != line.find_first_not_of( " \t\r" ) )
            words.said.push_back( line );
    }
    return words;
}

/*-------------------------------------------------------------------------*/

/** At most 'maxLines' of the last words: the first ones of a task that ended well, else the last ones */
static CORE::CString
FormatSaid( const SAgentWords& words, bool endedWell, UInt32 maxLines )
{GUCEF_TRACE;

    const size_t total = words.said.size();
    const size_t shown = total < maxLines ? total : maxLines;
    const size_t first = endedWell ? 0 : total - shown;
    CORE::CString text;
    for ( size_t i=first; i<first + shown; ++i )
    {
        const std::string& line = words.said[ i ];
        size_t length = line.size();
        if ( length > AgentSaysLineChars )
        {
            length = AgentSaysLineChars;
            while ( length > 0 && 0x80 == ( (unsigned char) line[ length ] & 0xC0 ) )
                --length;
        }
        text += "  " + CORE::CString( line.substr( 0, length ) + ( length < line.size() ? "..." : "" ) ) + "\n";
    }
    if ( total > shown )
        text += "  (" + CORE::UInt32ToString( (UInt32) ( total - shown ) ) + " more lines left out)\n";
    return text.IsNULLOrEmpty() ? CORE::CString( "  (nothing)\n" ) : text;
}

/*-------------------------------------------------------------------------*/

/** Which bound, or what else, ended the run of an agent */
static CORE::CString
HowTheAgentEnded( const SAgent& agent, const CProcessRun& run )
{GUCEF_TRACE;

    if ( run.WasCancelled() )
        return "cancelled";
    if ( run.TimedOut() )
        return "time limit";
    const Int32 code = run.GetExitCode();
    if ( 0 == code )
        return "success";
    if ( agent.IsSandboxed() )
    {
        if ( SandboxUncleanExit == code )
            return "security check";
        if ( SandboxTurnLimitExit == code )
            return "turn limit";
        if ( TimeLimitExit == code )
            return "time limit";
        if ( std::string::npos != run.GetOutput().find( "Stopped: the same tool call failed three times in a row" ) )
            return "repeated failure";
    }
    return "error (exit " + CORE::Int32ToString( code ) + ")";
}

/*-------------------------------------------------------------------------*/

/** Text without the durations in it, so two outputs of one failure compare equal */
static std::string
WithoutDurations( const std::string& text )
{GUCEF_TRACE;

    std::string result;
    size_t i = 0;
    while ( i < text.size() )
    {
        if ( text[ i ] < '0' || text[ i ] > '9' )
        {
            result += text[ i++ ];
            continue;
        }
        size_t end = i;
        while ( end < text.size() && ( ( text[ end ] >= '0' && text[ end ] <= '9' ) || '.' == text[ end ] ) )
            ++end;
        size_t unit = end;
        while ( unit < text.size() && ' ' == text[ unit ] )
            ++unit;
        const bool isDuration = 0 == text.compare( unit, 2, "ms" ) || 0 == text.compare( unit, 3, "sec" ) ||
                                ( unit == end && end < text.size() && 's' == text[ end ] );
        result += isDuration ? std::string( "#" ) : text.substr( i, end - i );
        i = end;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** Keeps the full output of a command, so the caller can search it instead of running it again. @return its path */
static CORE::CString
SaveCommandLog( const SToolSettings& settings, const CORE::CString& command, const std::string& output )
{GUCEF_TRACE;

    static MT::CMutex lock;
    static UInt32 counter = 0;
    if ( settings.logDir.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    UInt32 number = 0;
    {
        MT::CScopeMutex scope( lock );
        number = ++counter;
    }
    CORE::CreateDirs( settings.logDir );
    const CORE::CString path = CORE::CombinePath( settings.logDir, "run-" + Timestamp() + "-" + CORE::UInt32ToString( number ) + ".log" );
    std::ofstream file( path.C_String(), std::ios::out | std::ios::binary );
    if ( !file )
        return CORE::CString::Empty;
    file << "$ " << command.C_String() << "\n" << output;
    return path;
}

/*-------------------------------------------------------------------------*/

/** What the checks of a change gave */
struct SVerifyOutcome
{
    bool passed;
    bool stopped;                   /**< cancelled, or the sandbox asks for a check of the directory */
    CORE::CString summary;          /**< the VERIFY text of the result */
    CORE::CString failure;          /**< the failing command and what it said, for the next attempt */
    std::string signature;          /**< equal for two runs that fail the same way */
    std::vector< std::string > security;

    SVerifyOutcome( void ) : passed( false ), stopped( false ), summary(), failure(), signature(), security() {}
};

/*-------------------------------------------------------------------------*/

/** A command as the result of a task names it: its first line, the start and the end of a long one */
static CORE::CString
ShortCommand( const CORE::CString& command )
{GUCEF_TRACE;

    std::string text = command.STL_String();
    const size_t lineEnd = text.find( '\n' );
    if ( std::string::npos != lineEnd )
        text = text.substr( 0, lineEnd ) + " ...";
    if ( text.size() > VerifyCommandChars )
        text = text.substr( 0, VerifyCommandChars * 2 / 3 ) + " ... " + text.substr( text.size() - VerifyCommandChars / 3 );
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------*/

/** Runs the commands one after the other in the sandbox of 'sandbox', up to the first that fails */
static SVerifyOutcome
RunVerify( const SAgent& sandbox                        ,
           const CORE::CString& repoDir                 ,
           const std::vector< CORE::CString >& commands ,
           const SEndpointState& endpoint               ,
           const CLlmEndpointPool& pool                 ,
           const SToolSettings& settings                ,
           GUCEF::COM::CIMcpRunHost& host                              ,
           CProgressReporter& progress                  )
{GUCEF_TRACE;

    SVerifyOutcome outcome;
    CORE::CString passedText;
    for ( size_t i=0; i<commands.size(); ++i )
    {
        CORE::CProcess::TStringVector args;
        args.push_back( sandbox.script );
        args.push_back( "-C" );
        args.push_back( repoDir );
        args.push_back( "--run" );
        args.push_back( commands[ i ] );

        CProcessRun run;
        const bool started = run.Start( "bash", args, repoDir, AgentEnvironment( sandbox, endpoint, pool, settings ), settings.agentTimeoutInSecs * 1000 );
        while ( started && run.Pump( PumpIntervalInMs ) )
        {
            if ( host.IsCancellationRequested() )
                run.Stop( true );
            else
                progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, "verifying in the sandbox" );
        }

        const std::string output = run.GetOutput();
        const SAgentWords words = ReadAgentWords( output );
        outcome.security.insert( outcome.security.end(), words.security.begin(), words.security.end() );
        CBuildLogDigest digest( repoDir );
        digest.Parse( output );
        const bool unclean = started && SandboxUncleanExit == run.GetExitCode() && !words.security.empty();
        const bool ok = started && !run.WasCancelled() && !run.TimedOut() && 0 == run.GetExitCode();
        if ( ok )
        {
            const std::string tests = digest.GetTestSummary();
            passedText += ( passedText.IsNULLOrEmpty() ? "" : " ; " ) + ShortCommand( commands[ i ] ) + " -> ok" +
                          ( tests.empty() ? CORE::CString::Empty : " (" + CORE::CString( tests ).Trim( false ) + ")" );
            continue;
        }

        const CORE::CString logPath = SaveCommandLog( settings, commands[ i ], output );
        const CORE::CString verdict = !started ? CORE::CString( "could not be started" )
                                    : run.WasCancelled() ? CORE::CString( "cancelled" )
                                    : run.TimedOut() ? CORE::CString( "timed out" )
                                    : "failed (exit " + CORE::Int32ToString( run.GetExitCode() ) + ", " + Seconds( run.GetElapsedMs() ) + ")";
        const std::string findings = digest.HasFailures() ? digest.Format( 10, 0 ) : CBuildLogDigest::Tail( output, 25, VerifyRetryChars );
        std::string shown = findings;
        if ( shown.size() > VerifyDigestChars )
            shown = digest.HasFailures() ? shown.substr( 0, VerifyDigestChars ) + "\n[...]\n"
                                         : CBuildLogDigest::Tail( output, 25, VerifyDigestChars );
        outcome.summary = ( passedText.IsNULLOrEmpty() ? CORE::CString::Empty : passedText + " ; " ) + ShortCommand( commands[ i ] ) + " -> " + verdict +
                          ( logPath.IsNULLOrEmpty() ? CORE::CString::Empty : ", full log: " + logPath ) + "\n" + CORE::CString( shown );
        if ( !outcome.summary.EndsWith( "\n" ) )
            outcome.summary += "\n";
        outcome.failure = "$ " + commands[ i ] + "\n" + CORE::CString( findings.size() > VerifyRetryChars ? findings.substr( 0, VerifyRetryChars ) : findings );
        outcome.signature = commands[ i ].STL_String() + "\n" + WithoutDurations( findings );
        outcome.stopped = !started || run.WasCancelled() || unclean;
        return outcome;
    }
    outcome.passed = true;
    outcome.summary = passedText + "\n";
    return outcome;
}

/*-------------------------------------------------------------------------*/

/** The conventions every task starts with; empty when none are configured or the file cannot be read */
static CORE::CString
WithConventions( const SToolSettings& settings, const CORE::CString& task )
{GUCEF_TRACE;

    if ( settings.conventionsFile.IsNULLOrEmpty() )
        return task;
    std::ifstream file( settings.conventionsFile.C_String(), std::ios::in | std::ios::binary );
    std::string text;
    if ( file )
    {
        char buffer[ 1024 ];
        while ( text.size() <= MaxConventionsBytes && ( file.read( buffer, sizeof( buffer ) ) || file.gcount() > 0 ) )
            text.append( buffer, (size_t) file.gcount() );
    }
    if ( text.empty() || text.size() > MaxConventionsBytes )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: The conventions file " + settings.conventionsFile + " is missing, empty or over " +
                          CORE::UInt32ToString( (UInt32) MaxConventionsBytes ) + " bytes: tasks go without it" );
        return task;
    }
    return "Conventions that apply to every task:\n" + CORE::CString( text ) + "\nThe task:\n" + task;
}

/*-------------------------------------------------------------------------*/

class CDelegateTool : public COM::CIMcpTool, public GUCEF::COM::CIMcpJobTool
{
    public:

    CDelegateTool( CLlmEndpointPool& pool, const SToolSettings& settings, GUCEF::COM::CMcpToolJobs* jobs )
        : m_pool( pool )
        , m_settings( settings )
        , m_jobs( jobs )
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->RegisterTool( "delegate_to_local_llm", this );
    }

    virtual ~CDelegateTool() GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->UnregisterTool( "delegate_to_local_llm" );
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "delegate_to_local_llm";
        descriptor.title = "Delegate to a local LLM";
        descriptor.description = CORE::CString( DelegateDescription ) + DescribeAgentChoice( m_settings );
        descriptor.effect = COM::MCP_TOOLEFFECT_DESTRUCTIVE;
        descriptor.idempotent = false;
        // each attempt has the timeouts of its wait for a slot, of the agent and of each check
        descriptor.maxDurationMs = 24 * 3600 * 1000;
        CORE::CDataNode schema = MakeObjectSchema();
        AddProperty( schema, "repo_dir", "string", "Absolute path of the directory to work in, usually the repository root", true );
        AddProperty( schema, "task", "string", "Precise instruction: the files and the exact rule to apply", true );
        AddStringArrayProperty( schema, "verify", "Shell commands that check the change, run in repo_dir in the sandbox after the agent (no network); "
                                                  "build into common/bin/SANDBOX_<target>. A failure goes back to the agent", MaxVerifyCommands, false );
        AddStringArrayProperty( schema, "scope", "Globs, relative to repo_dir, of the files the task may change; others are flagged", MaxScopeGlobs, false );
        CORE::CDataNode* maxAttempts = AddProperty( schema, "max_attempts", "integer", "Runs of the agent while verify fails; default 2", false );
        maxAttempts->SetAttribute( "minimum", (Int32) 1 );
        maxAttempts->SetAttribute( "maximum", (Int32) MaxVerifyAttempts );
        AddProperty( schema, "model", "string", ModelPropertyDescription, false );
        AddProperty( schema, "agent", "string", AgentPropertyDescription( m_settings ).C_String(), false );
        descriptor.inputSchema = schema;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_jobs && m_jobs->Takes( context ) )
            return m_jobs->Defer( context, "delegate_to_local_llm", arguments, result );
        GUCEF::COM::CMcpContextRunHost host( context );
        Run( arguments, host, result );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    virtual void Run( const CORE::CDataNode& arguments, GUCEF::COM::CIMcpRunHost& host, COM::CMcpToolResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString repoDir = arguments.GetAttributeValue( "repo_dir" ).AsString();
        const CORE::CString task = arguments.GetAttributeValue( "task" ).AsString();
        if ( repoDir.IsNULLOrEmpty() || !CORE::DirExists( repoDir ) )
        {
            result.SetError( "repo_dir is not an existing directory: " + repoDir );
            return;
        }
        if ( IsBlank( task ) )
        {
            result.SetError( "task is empty" );
            return;
        }

        SAgent agent;
        CORE::CString reason;
        if ( !SelectAgent( m_settings, arguments, agent, reason ) )
        {
            result.SetError( reason );
            return;
        }

        const std::vector< CORE::CString > verify = GetStringArray( arguments, "verify" );
        const std::vector< CORE::CString > scopeGlobs = GetStringArray( arguments, "scope" );
        std::vector< std::string > scope;
        for ( size_t i=0; i<scopeGlobs.size(); ++i )
            scope.push_back( scopeGlobs[ i ].STL_String() );
        if ( verify.size() > MaxVerifyCommands || scope.size() > MaxScopeGlobs )
        {
            result.SetError( "verify takes at most " + CORE::UInt32ToString( MaxVerifyCommands ) + " commands, scope at most " + CORE::UInt32ToString( MaxScopeGlobs ) + " globs" );
            return;
        }
        for ( size_t i=0; i<verify.size(); ++i )
        {
            if ( IsBlank( verify[ i ] ) )
            {
                result.SetError( "verify holds an empty command" );
                return;
            }
        }
        UInt32 maxAttempts = arguments.GetAttributeValue( "max_attempts" ).AsUInt32( DefaultVerifyAttempts );
        maxAttempts = maxAttempts < 1 ? 1 : maxAttempts > MaxVerifyAttempts ? MaxVerifyAttempts : maxAttempts;

        // the checks run in the sandbox of TrueForge, whichever agent does the task: never on this machine itself
        SAgent sandbox;
        if ( !verify.empty() )
        {
            const std::vector< SAgent > agents = GetAgents( m_settings );
            for ( size_t i=0; i<agents.size(); ++i )
                if ( agents[ i ].name == TrueForgeAgent && agents[ i ].IsInstalled() && agents[ i ].shell &&
                     !agents[ i ].script.Lowercase().EndsWith( ".ps1" ) )
                    sandbox = agents[ i ];
            if ( !sandbox.IsInstalled() )
            {
                result.SetError( "verify needs an agent sandbox with a shell: TrueForge installed with MCP_TRUEFORGE_ALLOW_SHELL=true. "
                                 "Delegate without verify and check the change yourself" );
                return;
            }
        }

        const CORE::CString model = arguments.GetAttributeValue( "model" ).AsString();
        SEndpointState endpoint;
        CProgressReporter progress( host );
        UInt64 waitedMs = 0;
        if ( !AcquireForAgent( m_pool, model, m_settings, host, progress, "delegate_to_local_llm", endpoint, waitedMs, reason ) )
        {
            result.SetError( reason + "Do the task yourself, or pick another model." );
            return;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: Delegating a task in " + repoDir + " to " + agent.name + " on " + endpoint.url + " (" + endpoint.model + ")" );

        CRepoSnapshot snapshot;
        snapshot.Take( repoDir, m_settings.logDir );

        const CORE::CString fullTask = WithConventions( m_settings, task );
        CORE::CString attemptTask = fullTask;
        CORE::CString notes;
        if ( 0 != waitedMs )
            notes += "Waited " + Seconds( waitedMs ) + " for a slot.\n";

        CORE::CString endedBy;
        CORE::CString onServer;
        SVerifyOutcome checked;
        bool verified = false;
        SAgentWords words;
        std::vector< std::string > security;
        std::string previousSignature;
        bool agentOk = false;
        UInt32 attempts = 0;

        while ( true )
        {
            ++attempts;
            CORE::CString exe;
            CORE::CProcess::TStringVector args;
            BuildAgentCommand( agent, repoDir, attemptTask, exe, args );
            CProcessRun* run = GUCEF_NULL;
            for ( UInt32 failover=0; ; ++failover )
            {
                GUCEF_DELETE run;
                run = GUCEF_NEW CProcessRun();
                const bool started = run->Start( exe, args, repoDir, AgentEnvironment( agent, endpoint, m_pool, m_settings ), m_settings.agentTimeoutInSecs * 1000 );
                while ( started && run->Pump( PumpIntervalInMs ) )
                {
                    if ( host.IsCancellationRequested() )
                        run->Stop( true );
                    else
                        progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, "local agent running" );
                }
                m_pool.ReleaseForAgent( endpoint.url );

                if ( !started )
                {
                    GUCEF_DELETE run;
                    result.SetError( "The coding agent could not be started: " + exe + " " + agent.script );
                    return;
                }
                if ( 0 == run->GetExitCode() || run->WasCancelled() || run->TimedOut() ||
                     ( agent.IsSandboxed() && SandboxUncleanExit == run->GetExitCode() ) )
                    break;
                const CORE::CString gone = GoneNote( m_pool, endpoint.url, endpoint.isEphemeral );
                if ( gone.IsNULLOrEmpty() )
                    break;
                notes += gone;

                // the task starts again elsewhere only when it changed nothing yet
                TFileChangeVector files;
                std::string diff;
                if ( failover >= MaxFailovers || attempts > 1 || !snapshot.Compare( files, diff ) || !files.empty() )
                    break;
                const CORE::CString goneUrl = endpoint.url;
                if ( !AcquireForAgent( m_pool, model, m_settings, host, progress, "delegate_to_local_llm (restarted)", endpoint, waitedMs, reason ) )
                    break;
                if ( endpoint.url == goneUrl )
                {
                    m_pool.ReleaseForAgent( endpoint.url );
                    break;
                }
                notes += "It changed nothing; started again on " + endpoint.url + ".\n";
            }

            onServer = endpoint.url + ( endpoint.model.IsNULLOrEmpty() ? CORE::CString::Empty : ", " + endpoint.model );
            endedBy = HowTheAgentEnded( agent, *run );
            agentOk = 0 == run->GetExitCode() && !run->WasCancelled() && !run->TimedOut();
            words = ReadAgentWords( run->GetOutput() );
            security.insert( security.end(), words.security.begin(), words.security.end() );
            const bool unsafe = run->WasCancelled() || ( agent.IsSandboxed() && SandboxUncleanExit == run->GetExitCode() );
            GUCEF_DELETE run;

            if ( verify.empty() || unsafe )
                break;
            checked = RunVerify( sandbox, repoDir, verify, endpoint, m_pool, m_settings, host, progress );
            verified = true;
            security.insert( security.end(), checked.security.begin(), checked.security.end() );
            if ( host.IsCancellationRequested() )
            {
                endedBy = "cancelled";
                break;
            }
            if ( checked.passed || checked.stopped || !agentOk )
            {
                if ( checked.stopped && !checked.security.empty() )
                    endedBy = "security check";
                break;
            }
            if ( checked.signature == previousSignature )
            {
                endedBy = "repeated failure: the check fails the same way twice";
                break;
            }
            if ( attempts >= maxAttempts )
            {
                endedBy = "attempt limit";
                break;
            }
            previousSignature = checked.signature;
            if ( !AcquireForAgent( m_pool, model, m_settings, host, progress, "delegate_to_local_llm (next attempt)", endpoint, waitedMs, reason ) )
            {
                notes += "No further attempt: " + reason + "\n";
                endedBy = "no slot";
                break;
            }
            attemptTask = fullTask + "\n\nAn earlier run of this task changed the files, but this check fails:\n" + checked.failure +
                          "\nFix the cause. Do not weaken or remove the check or any test.";
        }

        const bool done = agentOk && security.empty() && ( verify.empty() || checked.passed ) && !host.IsCancellationRequested();
        const SChangeReport report = CompareWithSnapshot( snapshot, repoDir, scope );

        CORE::CString text = CORE::CString( done ? "done" : "failed" ) + "  agent=" + agent.name + "  attempts=" + CORE::UInt32ToString( attempts ) +
                             "  time=" + Seconds( progress.GetElapsedMs() ) + "  ended by: " + endedBy + "\n";
        text += "server: " + onServer + "\n" + notes;
        for ( size_t i=0; i<security.size(); ++i )
            text += CORE::CString( security[ i ] ) + "\n";
        if ( verify.empty() )
            text += "VERIFY: none asked: nothing of the change is confirmed by this server\n";
        else
        if ( verified )
            text += "VERIFY: " + checked.summary;
        else
            text += "VERIFY: not run\n";
        text += FormatChanges( report );
        text += "AGENT SAYS";
        if ( 0 != words.toolCalls )
            text += " (" + CORE::UInt32ToString( words.toolCalls ) + " tool calls, " + CORE::UInt32ToString( words.failedCalls ) + " failed)";
        text += ":\n" + FormatSaid( words, agentOk, AgentSaysLines );
        text += FormatDiff( report, m_settings.maxDiffLines );

        result.AddText( text );
        result.isError = !done;
    }

    private:

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
    GUCEF::COM::CMcpToolJobs* m_jobs;
};

/*-------------------------------------------------------------------------*/

class CBatchTool : public COM::CIMcpTool, public GUCEF::COM::CIMcpJobTool
{
    public:

    CBatchTool( CLlmEndpointPool& pool, const SToolSettings& settings, GUCEF::COM::CMcpToolJobs* jobs )
        : m_pool( pool )
        , m_settings( settings )
        , m_jobs( jobs )
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->RegisterTool( "delegate_batch", this );
    }

    virtual ~CBatchTool() GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->UnregisterTool( "delegate_batch" );
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "delegate_batch";
        descriptor.title = "Delegate a batch to local LLMs";
        descriptor.description = CORE::CString( BatchDescription ) + DescribeAgentChoice( m_settings );
        descriptor.effect = COM::MCP_TOOLEFFECT_DESTRUCTIVE;
        descriptor.idempotent = false;
        // the tasks may all run one after the other on a single server; each has its own timeout
        descriptor.maxDurationMs = 24 * 3600 * 1000;
        CORE::CDataNode schema = MakeObjectSchema();
        AddProperty( schema, "repo_dir", "string", "Absolute path of the directory to work in, usually the repository root", true );
        AddStringArrayProperty( schema, "tasks", "Precise instructions, one per task; tasks must touch different files", MaxBatchTasks );
        AddStringArrayProperty( schema, "scope", "Globs, relative to repo_dir, of the files the tasks may change; others are flagged", MaxScopeGlobs, false );
        CORE::CDataNode* maxParallel = AddProperty( schema, "max_parallel", "integer", "At most this many tasks at the same time; default: the free LLM slots", false );
        maxParallel->SetAttribute( "minimum", (Int32) 1 );
        AddProperty( schema, "model", "string", ModelPropertyDescription, false );
        AddProperty( schema, "agent", "string", AgentPropertyDescription( m_settings ).C_String(), false );
        descriptor.inputSchema = schema;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_jobs && m_jobs->Takes( context ) )
            return m_jobs->Defer( context, "delegate_batch", arguments, result );
        GUCEF::COM::CMcpContextRunHost host( context );
        Run( arguments, host, result );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    virtual void Run( const CORE::CDataNode& arguments, GUCEF::COM::CIMcpRunHost& host, COM::CMcpToolResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString repoDir = arguments.GetAttributeValue( "repo_dir" ).AsString();
        const std::vector< CORE::CString > tasks = GetStringArray( arguments, "tasks" );
        if ( repoDir.IsNULLOrEmpty() || !CORE::DirExists( repoDir ) )
        {
            result.SetError( "repo_dir is not an existing directory: " + repoDir );
            return;
        }
        if ( tasks.empty() || tasks.size() > MaxBatchTasks )
        {
            result.SetError( "tasks must hold 1 to " + CORE::UInt32ToString( MaxBatchTasks ) + " instructions" );
            return;
        }
        for ( size_t i=0; i<tasks.size(); ++i )
        {
            if ( IsBlank( tasks[ i ] ) )
            {
                result.SetError( "task " + CORE::UInt32ToString( (UInt32) i+1 ) + " is empty" );
                return;
            }
        }

        SAgent agent;
        CORE::CString agentProblem;
        if ( !SelectAgent( m_settings, arguments, agent, agentProblem ) )
        {
            result.SetError( agentProblem );
            return;
        }

        // the model of all tasks: the one named, else the configured one when a server runs it, else any
        std::vector< SEndpointState > states;
        m_pool.ProbeAll( states );
        CORE::CString model = arguments.GetAttributeValue( "model" ).AsString();
        if ( model.IsNULLOrEmpty() && !m_settings.model.IsNULLOrEmpty() )
        {
            SEndpointState probe;
            if ( m_pool.AcquireFrom( states, probe, m_settings.model ) )
            {
                m_pool.Release( probe.url );
                model = m_settings.model;
            }
        }
        SEndpointState check;
        CORE::CString reason;
        if ( !AcquireForModel( m_pool, states, model, m_settings, check, reason ) )
        {
            result.SetError( reason + "\n" + m_pool.Describe( states ) + "Do the tasks yourself, or pick another model." );
            return;
        }
        m_pool.Release( check.url );

        UInt32 parallel = m_pool.CountAgentCapacity( states, model );
        if ( 0 == parallel )
            parallel = 1;
        const UInt32 requested = arguments.GetAttributeValue( "max_parallel" ).AsUInt32( 0 );
        if ( requested > 0 && requested < parallel )
            parallel = requested;
        if ( parallel > tasks.size() )
            parallel = (UInt32) tasks.size();

        const std::vector< CORE::CString > scopeGlobs = GetStringArray( arguments, "scope" );
        std::vector< std::string > scope;
        for ( size_t i=0; i<scopeGlobs.size() && i<MaxScopeGlobs; ++i )
            scope.push_back( scopeGlobs[ i ].STL_String() );
        CRepoSnapshot snapshot;
        snapshot.Take( repoDir, m_settings.logDir );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: Batch of " + CORE::UInt32ToString( (UInt32) tasks.size() ) +
                          " tasks for " + agent.name + " in " + repoDir + ", " + CORE::UInt32ToString( parallel ) + " at a time" );

        std::vector< CProcessRun* > runs( tasks.size(), GUCEF_NULL );
        std::vector< CORE::CString > endpoints( tasks.size() );
        std::vector< bool > active( tasks.size(), false );
        size_t next = 0;
        UInt32 running = 0;
        UInt32 done = 0;
        bool cancelled = false;
        CProgressReporter progress( host );
        UInt64 blockedAtMs = 0;         // since when the next task waits for a slot, 0: it does not
        UInt64 triedAtMs = 0;
        CQueuePlace place( m_pool );    // of the next task while it waits
        UInt32 lastPosition = 0;

        while ( done < tasks.size() )
        {
            // start tasks while there is room
            while ( !cancelled && next < tasks.size() && running < parallel &&
                    ( 0 == blockedAtMs || progress.GetElapsedMs() - triedAtMs >= SlotProbeIntervalInMs / 5 ) )
            {
                std::vector< SEndpointState > current;
                m_pool.ProbeAll( current );
                SEndpointState endpoint;
                bool mustWait = false;
                const bool acquired = m_pool.AcquireForAgent( current, endpoint, model, mustWait, place.GetTicket() );
                triedAtMs = progress.GetElapsedMs();
                if ( !acquired && mustWait )
                {
                    place.Join( model, "delegate_batch" );
                    UInt32 position = 0;
                    const CORE::CString waiting = place.Describe( position );
                    if ( 0 == blockedAtMs || position != lastPosition )
                    {
                        lastPosition = position;
                        blockedAtMs = triedAtMs + 1;
                        if ( 0 == running )
                            host.ReportProgress( 0.0, -1.0, waiting );
                    }
                    break;
                }
                blockedAtMs = 0;
                place.Leave();
                runs[ next ] = GUCEF_NEW CProcessRun();
                if ( !acquired )
                {
                    ++done;         // no server: the task fails without starting
                    ++next;
                    continue;
                }
                endpoints[ next ] = endpoint.url;
                CORE::CString exe;
                CORE::CProcess::TStringVector args;
                BuildAgentCommand( agent, repoDir, WithConventions( m_settings, tasks[ next ] ), exe, args );
                if ( runs[ next ]->Start( exe, args, repoDir, AgentEnvironment( agent, endpoint, m_pool, m_settings ), m_settings.agentTimeoutInSecs * 1000 ) )
                {
                    active[ next ] = true;
                    ++running;
                }
                else
                {
                    m_pool.ReleaseForAgent( endpoint.url );
                    ++done;
                }
                ++next;
            }

            if ( 0 == running )
            {
                cancelled = cancelled || host.IsCancellationRequested();
                if ( cancelled || next >= tasks.size() )
                    break;
                if ( 0 != blockedAtMs )
                {
                    // other calls hold the slots
                    if ( progress.GetElapsedMs() - blockedAtMs > (UInt64) m_settings.agentTimeoutInSecs * 1000 * SlotWaitFactor )
                        break;
                    progress.Report( (Float64) done, (Float64) tasks.size(), "waiting for the slot" );
                    MT::PrecisionDelay( SlotRetryInMs );
                }
                continue;
            }

            // a short wait per running task keeps the loop responsive
            const UInt32 wait = PumpIntervalInMs / running > 10 ? PumpIntervalInMs / running : 10;
            for ( size_t i=0; i<tasks.size(); ++i )
            {
                if ( !active[ i ] )
                    continue;
                if ( !runs[ i ]->Pump( wait ) )
                {
                    active[ i ] = false;
                    m_pool.ReleaseForAgent( endpoints[ i ] );
                    --running;
                    ++done;
                    blockedAtMs = 0;
                }
            }

            if ( !cancelled && host.IsCancellationRequested() )
            {
                cancelled = true;
                for ( size_t i=0; i<tasks.size(); ++i )
                    if ( active[ i ] )
                        runs[ i ]->Stop( true );
            }
            progress.Report( (Float64) done, (Float64) tasks.size(), CORE::UInt32ToString( done ) + " of " + CORE::UInt32ToString( (UInt32) tasks.size() ) + " tasks done" );
        }

        CORE::CString text;
        UInt32 succeeded = 0;
        std::map< CORE::CString, CORE::CString > goneNotes;
        for ( size_t i=0; i<tasks.size(); ++i )
        {
            CProcessRun* run = runs[ i ];
            text += "[" + CORE::UInt32ToString( (UInt32) i+1 ) + "] ";
            if ( GUCEF_NULL == run || !run->WasStarted() )
            {
                text += cancelled ? "not started (cancelled)\n"
                        : GUCEF_NULL == run ? "not started: no slot became free for an agent\n" : "failed: the agent could not be started\n";
                continue;
            }
            const bool ok = !run->WasCancelled() && !run->TimedOut() && 0 == run->GetExitCode();
            if ( ok )
                ++succeeded;
            text += ( ok ? "ok" : run->WasCancelled() ? "cancelled" : run->TimedOut() ? "timed out" : "failed" );
            text += " (" + endpoints[ i ] + ", " + Seconds( run->GetElapsedMs() ) + "): ";
            if ( !ok && !run->WasCancelled() && !run->TimedOut() )
            {
                if ( goneNotes.find( endpoints[ i ] ) == goneNotes.end() )
                    goneNotes[ endpoints[ i ] ] = GoneNote( m_pool, endpoints[ i ], false );
                text += goneNotes[ endpoints[ i ] ];
            }
            const SAgentWords words = ReadAgentWords( run->GetOutput() );
            text += HowTheAgentEnded( agent, *run ) + "\n";
            for ( size_t j=0; j<words.security.size(); ++j )
                text += CORE::CString( words.security[ j ] ) + "\n";
            text += FormatSaid( words, ok, BatchSaysLines );
        }
        for ( size_t i=0; i<runs.size(); ++i )
            GUCEF_DELETE runs[ i ];

        text = CORE::UInt32ToString( succeeded ) + " of " + CORE::UInt32ToString( (UInt32) tasks.size() ) + " tasks succeeded in " +
               Seconds( progress.GetElapsedMs() ) + ", " + CORE::UInt32ToString( parallel ) + " at a time" +
               ( agent.IsSandboxed() ? CORE::CString( ", agent " ) + agent.name : CORE::CString::Empty ) + ".\n" + text + "\n";
        const SChangeReport report = CompareWithSnapshot( snapshot, repoDir, scope );
        text += FormatChanges( report ) + FormatDiff( report, m_settings.maxDiffLines );
        result.AddText( text );
        result.isError = cancelled || 0 == succeeded;
    }

    private:

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
    GUCEF::COM::CMcpToolJobs* m_jobs;
};

/*-------------------------------------------------------------------------*/

class CRunTool : public COM::CIMcpTool
{
    public:

    CRunTool( CLlmEndpointPool& pool, const SToolSettings& settings )
        : m_pool( pool )
        , m_settings( settings )
    {
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "run_and_digest";
        descriptor.title = "Run a build or test and digest the output";
        CORE::CString allowed;
        for ( size_t i=0; i<m_settings.allowedCommands.size(); ++i )
            allowed += ( i > 0 ? ", " : "" ) + m_settings.allowedCommands[ i ];
        descriptor.description = CORE::CString( RunDescription ) + allowed;
        descriptor.effect = COM::MCP_TOOLEFFECT_DESTRUCTIVE;    // builds write files
        descriptor.idempotent = false;
        descriptor.maxDurationMs = ( m_settings.commandTimeoutInSecs + 120 ) * 1000;
        CORE::CDataNode schema = MakeObjectSchema();
        AddProperty( schema, "command", "string", "The command line; it must match an allowed pattern. Not run by a shell: no pipes or redirection", true );
        AddProperty( schema, "working_dir", "string", "Absolute path of the directory to run it in", true );
        CORE::CDataNode* timeout = AddProperty( schema, "timeout_seconds", "integer", "Stop the command after this long; default and maximum: the server setting", false );
        timeout->SetAttribute( "minimum", (Int32) 1 );
        descriptor.inputSchema = schema;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString command = arguments.GetAttributeValue( "command" ).AsString().Trim( true ).Trim( false );
        const CORE::CString workingDir = arguments.GetAttributeValue( "working_dir" ).AsString();
        if ( workingDir.IsNULLOrEmpty() || !CORE::DirExists( workingDir ) )
        {
            result.SetError( "working_dir is not an existing directory: " + workingDir );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        bool allowed = false;
        for ( size_t i=0; i<m_settings.allowedCommands.size() && !allowed; ++i )
            allowed = WildcardMatch( m_settings.allowedCommands[ i ].C_String(), command.C_String() );
        if ( !allowed )
        {
            result.SetError( "The command is not allowed. Allowed patterns: " + JoinAllowed() );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CProcess::TStringVector args = CORE::CProcess::SplitCommandLine( command );
        if ( args.empty() )
        {
            result.SetError( "command is empty" );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        const CORE::CString exe = args[ 0 ];
        args.erase( args.begin() );

        UInt32 timeoutInSecs = arguments.GetAttributeValue( "timeout_seconds" ).AsUInt32( 0 );
        if ( 0 == timeoutInSecs || timeoutInSecs > m_settings.commandTimeoutInSecs )
            timeoutInSecs = m_settings.commandTimeoutInSecs;

        CProcessRun run;
        if ( !run.Start( exe, args, workingDir, CORE::CProcess::TStringMap(), timeoutInSecs * 1000 ) )
        {
            result.SetError( "The command could not be started: " + exe );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        GUCEF::COM::CMcpContextRunHost host( context );
        CProgressReporter progress( host );
        while ( run.Pump( PumpIntervalInMs ) )
        {
            if ( context.IsCancellationRequested() )
                run.Stop( true );
            else
                progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, "running" );
        }

        const std::string& output = run.GetOutput();
        const CORE::CString logPath = SaveCommandLog( m_settings, command, output );
        CBuildLogDigest digest( workingDir );
        digest.Parse( output );

        CORE::CString text;
        const bool succeeded = !run.WasCancelled() && !run.TimedOut() && 0 == run.GetExitCode();
        text += ( succeeded ? "Succeeded" : run.WasCancelled() ? "Cancelled" : run.TimedOut() ? "Stopped at the timeout" : "Failed" );
        text += " (exit " + CORE::Int32ToString( run.GetExitCode() ) + ", " + Seconds( run.GetElapsedMs() ) + ", " +
                CORE::UInt32ToString( CountLines( output ) ) + " lines of output";
        text += logPath.IsNULLOrEmpty() ? CORE::CString( ")\n" ) : ", full log: " + logPath + ")\n";
        text += digest.Format( 25, digest.HasFailures() ? 5 : 10 );

        if ( !succeeded && !run.WasCancelled() && !digest.HasFailures() )
            text += ExplainFailure( output );
        result.AddText( text );
        result.isError = !succeeded;
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    CORE::CString JoinAllowed( void ) const
    {
        CORE::CString allowed;
        for ( size_t i=0; i<m_settings.allowedCommands.size(); ++i )
            allowed += ( i > 0 ? ", " : "" ) + m_settings.allowedCommands[ i ];
        return allowed;
    }

    /** No error was recognised: the local model reads the end of the output, or the end is shown */
    CORE::CString ExplainFailure( const std::string& output )
    {
        const std::string tail = CBuildLogDigest::Tail( output, 150, 12000 );
        SEndpointState endpoint;
        CORE::CString reason;
        if ( !tail.empty() && AcquireForModel( m_pool, CORE::CString::Empty, m_settings, endpoint, reason ) )
        {
            SChatRequest request;
            request.system = FailureSystemPrompt;
            request.user = "Output:\n" + tail;
            request.maxTokens = 600;
            request.timeoutInMs = 120000;
            CORE::CString answer;
            CORE::CString error;
            const bool answered = ChatWithFailover( m_pool, endpoint, request, CORE::CString::Empty, m_settings, 0, answer, error );
            if ( answered )
                return "No known error format found. The local LLM read the end of the output:\n" + answer + "\n";
        }
        return "No known error format found. The end of the output:\n" + CBuildLogDigest::Tail( output, 30, 3000 ) + "\n";
    }

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
};

/*-------------------------------------------------------------------------*/

class CAskTool : public COM::CIMcpTool, public GUCEF::COM::CIMcpJobTool
{
    public:

    CAskTool( CLlmEndpointPool& pool, const SToolSettings& settings, GUCEF::COM::CMcpToolJobs* jobs )
        : m_pool( pool )
        , m_settings( settings )
        , m_jobs( jobs )
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->RegisterTool( "ask_local_llm", this );
    }

    virtual ~CAskTool() GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != m_jobs )
            m_jobs->UnregisterTool( "ask_local_llm" );
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "ask_local_llm";
        descriptor.title = "Ask a local LLM about files";
        descriptor.description = AskDescription;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        const UInt32 agentDurationMs = ( m_settings.agentTimeoutInSecs * ( 1 + SlotWaitFactor ) + 120 ) * 1000;   // waiting for a slot included
        // a call may stand in the queue of agent runs far longer than its own run takes
        descriptor.maxDurationMs = agentDurationMs > 24 * 3600 * 1000 ? agentDurationMs : 24 * 3600 * 1000;
        CORE::CDataNode schema = MakeObjectSchema();
        AddProperty( schema, "question", "string", "The question", true );
        AddStringArrayProperty( schema, "paths", "Files: absolute, or relative to base_dir; path:START-END for a line range; * and ** wildcards. "
                                                 "Needed with agentic: false; a hint where to start for the agent", MaxAskPaths, false );
        AddProperty( schema, "base_dir", "string", "The directory the agent may read, usually the repository root; relative paths are resolved against it", false );
        AddProperty( schema, "agentic", "boolean", m_settings.agenticDefault
                     ? "An agent searches base_dir to answer. false: the model gets the files of paths directly. Default true"
                     : "true: an agent searches base_dir to answer. Default false: the model gets the files of paths directly", false );
        AddProperty( schema, "deep", "boolean", "agentic: false only. Think before answering: slower, for hard questions; default false", false );
        AddProperty( schema, "model", "string", ModelPropertyDescription, false );
        descriptor.inputSchema = schema;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        GUCEF::COM::CMcpContextRunHost host( context );
        return Answer( arguments, host, &context, result );
    }

    virtual void Run( const CORE::CDataNode& arguments, GUCEF::COM::CIMcpRunHost& host, COM::CMcpToolResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Answer( arguments, host, GUCEF_NULL, result );
    }

    private:

    /** @param context  the request that waits for the answer; none in a job */
    COM::EMcpExecuteResult Answer( const CORE::CDataNode& arguments  ,
                                   GUCEF::COM::CIMcpRunHost& host                   ,
                                   COM::CMcpRequestContext* context  ,
                                   COM::CMcpToolResult& result       )
    {GUCEF_TRACE;

        const CORE::CString question = arguments.GetAttributeValue( "question" ).AsString();
        const CORE::CString baseDir = arguments.GetAttributeValue( "base_dir" ).AsString();
        const bool deep = arguments.GetAttributeValue( "deep" ).AsBool( false );
        const std::vector< CORE::CString > specs = GetStringArray( arguments, "paths" );
        if ( IsBlank( question ) )
        {
            result.SetError( "question is empty" );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( specs.size() > MaxAskPaths )
        {
            result.SetError( "paths must hold 1 to " + CORE::UInt32ToString( MaxAskPaths ) + " files" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        const CORE::CVariant agenticValue = arguments.GetAttributeValue( "agentic" );
        const bool agenticGiven = agenticValue.IsInitialized();
        CORE::CString fallback;     // why a call is answered directly although the default is an agent
        if ( agenticGiven ? agenticValue.AsBool( false ) : m_settings.agenticDefault )
        {
            if ( baseDir.IsNULLOrEmpty() )
            {
                if ( agenticGiven )
                {
                    result.SetError( "agentic: true needs base_dir, the directory the agent may read" );
                    return COM::MCP_EXECUTE_COMPLETE;
                }
                fallback = "no base_dir for an agent";
            }
            else
            {
                if ( !CORE::DirExists( baseDir ) )
                {
                    result.SetError( "base_dir is not an existing directory: " + baseDir );
                    return COM::MCP_EXECUTE_COMPLETE;
                }
                SAgent agent;
                CORE::CString notReady;
                if ( SelectQuestionAgent( m_settings, agent, notReady ) )
                {
                    // only an agent takes long enough to be worth a task
                    if ( GUCEF_NULL != context && GUCEF_NULL != m_jobs && m_jobs->Takes( *context ) )
                        return m_jobs->Defer( *context, "ask_local_llm", arguments, result );
                    return AskAgent( host, arguments, agent, baseDir, question, specs, result );
                }
                if ( agenticGiven )
                {
                    result.SetError( "agentic: true, but no agent is ready: " + notReady );
                    return COM::MCP_EXECUTE_COMPLETE;
                }
                fallback = "no agent is ready (" + notReady + ")";
            }
        }
        if ( specs.empty() )
        {
            result.SetError( "paths must hold 1 to " + CORE::UInt32ToString( MaxAskPaths ) + " files for a direct answer" +
                             ( fallback.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + fallback ) );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        const CORE::CString model = arguments.GetAttributeValue( "model" ).AsString();
        SEndpointState endpoint;
        CORE::CString reason;
        if ( !AcquireForModel( m_pool, model, m_settings, endpoint, reason ) )
        {
            result.SetError( reason + "Read the files yourself, or pick another model." );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // what fits in the context of the server, with room for the question and the answer
        const UInt32 answerTokens = deep ? 8192 : 2048;
        const UInt32 reserveTokens = answerTokens + PromptReserveTokens + (UInt32) ( question.Length() / CharsPerToken );
        const UInt32 contextSize = 0 != endpoint.contextSize ? endpoint.contextSize : 32768;
        const size_t budgetChars = contextSize > reserveTokens ? (size_t) ( contextSize - reserveTokens ) * CharsPerToken : 0;

        // wildcards become the files they match; a line range applies to a single file
        std::vector< CORE::CString > names;
        std::vector< CORE::CString > paths;
        std::vector< UInt32 > firstLines;
        std::vector< UInt32 > lastLines;
        CORE::CString notRead;
        for ( size_t i=0; i<specs.size(); ++i )
        {
            if ( HasWildcard( specs[ i ].STL_String() ) )
            {
                std::vector< std::string > shown, full;
                ExpandGlob( baseDir, specs[ i ], shown, full );
                if ( shown.empty() )
                    notRead += "  " + specs[ i ] + ": matches no files\n";
                for ( size_t f=0; f<shown.size(); ++f )
                {
                    names.push_back( shown[ f ] );
                    paths.push_back( full[ f ] );
                    firstLines.push_back( 1 );
                    lastLines.push_back( GUCEF_UINT32MAX );
                }
                continue;
            }
            CORE::CString path;
            UInt32 firstLine = 1;
            UInt32 lastLine = GUCEF_UINT32MAX;
            ParsePathSpec( specs[ i ], path, firstLine, lastLine );
            names.push_back( specs[ i ] );
            paths.push_back( !baseDir.IsNULLOrEmpty() && !CORE::IsAbsolutePath( path ) ? CORE::CombinePath( baseDir, path ) : path );
            firstLines.push_back( firstLine );
            lastLines.push_back( lastLine );
        }

        std::string files;
        UInt32 fileCount = 0;
        UInt32 lineCount = 0;
        UInt32 noFitCount = 0;
        CORE::CString noFitNames;
        for ( size_t i=0; i<names.size(); ++i )
        {
            const CORE::CString& path = paths[ i ];
            const UInt32 firstLine = firstLines[ i ];
            const UInt32 lastLine = lastLines[ i ];

            std::string content;
            std::string numbered;
            UInt32 lines = 0;
            if ( !ReadTextFile( path, content ) )
            {
                notRead += "  " + names[ i ] + ": cannot be read\n";
                continue;
            }
            if ( !NumberLines( content, firstLine, lastLine, numbered, lines ) )
            {
                notRead += "  " + names[ i ] + ": not a text file\n";
                continue;
            }
            const std::string block = "=== " + names[ i ].STL_String() + " ===\n" + numbered + "\n";
            if ( files.size() + block.size() > budgetChars )
            {
                ++noFitCount;
                if ( noFitCount <= 5 )
                    noFitNames += ( noFitNames.IsNULLOrEmpty() ? "" : ", " ) + names[ i ];
                continue;
            }
            files += block;
            ++fileCount;
            lineCount += lines;
        }
        if ( 0 != noFitCount )
            notRead += "  " + CORE::UInt32ToString( noFitCount ) + " file(s) did not fit in the context of the model, first: " + noFitNames + "\n";

        if ( 0 == fileCount )
        {
            m_pool.Release( endpoint.url );
            result.SetError( "None of the files could be used:\n" + notRead );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        SChatRequest request;
        request.system = AskSystemPrompt;
        request.user = ( 0 != noFitCount ? "Only part of the requested files is shown: " + CORE::UInt32ToString( noFitCount ) + " of " +
                                           CORE::UInt32ToString( (UInt32) names.size() ) +
                                           " did not fit. If the answer may depend on files not shown, say so explicitly.\n\n"
                                         : CORE::CString::Empty ) +
                       CORE::CString( files ) + "Question: " + question;
        request.thinking = deep;
        request.maxTokens = answerTokens;
        request.timeoutInMs = 840000;

        CORE::CString answer;
        CORE::CString error;
        const UInt64 startTicks = MT::PrecisionTickCount();
        const bool answered = ChatWithFailover( m_pool, endpoint, request, model, m_settings, endpoint.contextSize, answer, error );
        if ( !answered )
        {
            result.SetError( "The local LLM gave no answer (" + error + "); read the files yourself." );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CString text = answer.Trim( true ).Trim( false ) + "\n\n";
        if ( !notRead.IsNULLOrEmpty() )
            text += "Not read:\n" + notRead;
        text += "(direct, " + CORE::UInt32ToString( fileCount ) + ( 1 == fileCount ? " file, " : " files, " ) +
                CORE::UInt32ToString( lineCount ) + " lines, " + Seconds( MilliSecsSince( startTicks ) ) +
                ( fallback.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + fallback ) + ")";
        result.AddText( text );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    /** The agentic answer: the question mode of a sandboxed agent, which sees baseDir read-only */
    COM::EMcpExecuteResult AskAgent( GUCEF::COM::CIMcpRunHost& host                           ,
                                     const CORE::CDataNode& arguments          ,
                                     const SAgent& agent                       ,
                                     const CORE::CString& baseDir              ,
                                     const CORE::CString& question             ,
                                     const std::vector< CORE::CString >& specs ,
                                     COM::CMcpToolResult& result               )
    {GUCEF_TRACE;

        const CORE::CString model = arguments.GetAttributeValue( "model" ).AsString();
        SEndpointState endpoint;
        CProgressReporter progress( host );
        UInt64 waitedMs = 0;
        CORE::CString reason;
        if ( !AcquireForAgent( m_pool, model, m_settings, host, progress, "ask_local_llm", endpoint, waitedMs, reason ) )
        {
            result.SetError( reason + "Read the files yourself, or pick another model." );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpLocalLlm: A question about " + baseDir + " for " + agent.name + " on " + endpoint.url + " (" + endpoint.model + ")" );

        CORE::CString task = question;
        for ( size_t i=0; i<specs.size(); ++i )
            task += ( 0 == i ? "\n\nStart with these files: " : ", " ) + specs[ i ];

        CORE::CString exe;
        CORE::CProcess::TStringVector args;
        BuildAgentCommand( agent, baseDir, task, exe, args, true );
        CProcessRun run;
        const bool started = run.Start( exe, args, baseDir, AgentEnvironment( agent, endpoint, m_pool, m_settings ), m_settings.agentTimeoutInSecs * 1000 );
        while ( started && run.Pump( PumpIntervalInMs ) )
        {
            if ( host.IsCancellationRequested() )
                run.Stop( true );
            else
                progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, "local agent reading" );
        }
        m_pool.ReleaseForAgent( endpoint.url );
        if ( !started )
        {
            result.SetError( "The agent could not be started: " + exe + " " + agent.script );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // the lines before the marker report the tool calls, what follows it is the answer
        const std::string output = "\n" + run.GetOutput();
        const std::string markerLine = "\n" + std::string( AnswerMarker ) + "\n";
        const size_t marker = output.find( markerLine );
        const std::string log = output.substr( 0, marker );
        UInt32 toolCalls = 0;
        for ( size_t at = log.find( "\n> " ); std::string::npos != at; at = log.find( "\n> ", at + 1 ) )
            ++toolCalls;

        const CORE::CString footer = "(agent " + agent.name + ", read-only, " + CORE::UInt32ToString( toolCalls ) +
                                     ( 1 == toolCalls ? " tool call, " : " tool calls, " ) + Seconds( run.GetElapsedMs() ) +
                                     ( 0 != waitedMs ? ", after waiting " + Seconds( waitedMs ) + " for a slot" : CORE::CString::Empty ) + ")";

        if ( !run.WasCancelled() && !run.TimedOut() && 0 == run.GetExitCode() && std::string::npos != marker )
        {
            std::string answer = output.substr( marker + markerLine.size() );
            if ( answer.size() > AgentAnswerBytes )
                answer = answer.substr( 0, AgentAnswerBytes ) + "\n[...]";
            result.AddText( CORE::CString( answer ).Trim( true ).Trim( false ) + "\n\n" + footer );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CString why;
        if ( run.WasCancelled() )
            why = "cancelled";
        else if ( run.TimedOut() )
            why = "stopped after the timeout of " + CORE::UInt32ToString( m_settings.agentTimeoutInSecs ) + "s";
        else if ( 0 != run.GetExitCode() )
            why = "exit " + CORE::Int32ToString( run.GetExitCode() );
        else
            why = "it marked no answer; is its image built from this checkout (trueforge-install.sh)?";
        CORE::CString text = "The agent gave no answer (" + why + ").\n";
        if ( !run.WasCancelled() && !run.TimedOut() && 0 != run.GetExitCode() )
            text += GoneNote( m_pool, endpoint.url, endpoint.isEphemeral );
        text += "What it did so far:\n" + CleanAgentOutput( run.GetOutput(), AgentOutputChars ) + "\n\n" + footer;
        result.SetError( text );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
    GUCEF::COM::CMcpToolJobs* m_jobs;
};

/*-------------------------------------------------------------------------*/

class CListModelsTool : public COM::CIMcpTool
{
    public:

    CListModelsTool( CLlmEndpointPool& pool, const SToolSettings& settings )
        : m_pool( pool )
        , m_settings( settings )
    {
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "list_local_models";
        descriptor.title = "List local models";
        descriptor.description = ListModelsDescription;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.SetNoArguments();
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        SCatalogue catalogue;
        CORE::CString error;
        if ( !LoadCatalogue( m_settings.catalogueFile, catalogue, error ) )
        {
            result.SetError( error );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CString text = "Model catalogue written " + catalogue.generated + "; \"now\" is what a server answers at this moment.\n";
        text += m_settings.switchCommand.IsNULLOrEmpty()
                    ? "This MCP server cannot switch models. " + DescribeSwitchNodes( catalogue ) + "\n"
                    : CORE::CString( "This MCP server can switch models: switch_local_model(instance, profile).\n" );
        if ( catalogue.instances.empty() )
            text += "No LLM server instance is deployed.\n";

        for ( size_t i=0; i<catalogue.instances.size(); ++i )
        {
            const SInstance& instance = catalogue.instances[ i ];
            const bool outdated = SwitchedSince( instance.name, catalogue.generated );
            text += "\ninstance " + instance.name + " on node " + instance.node + ( instance.nodeReady ? "" : " (node not ready)" ) +
                    ": " + CORE::UInt32ToString( instance.gpus ) + " GPU(s), " + CORE::UInt32ToString( instance.vramMiB ) + " MiB VRAM, " +
                    CORE::UInt32ToString( instance.memoryLimitMiB ) + " MiB memory limit\n";
            text += "  loaded per catalogue: profile " + ( instance.activeProfile.IsNULLOrEmpty() ? CORE::CString( "none (settings of the instance)" ) : instance.activeProfile ) +
                    ", model " + ( instance.activeModel.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : instance.activeModel ) +
                    ", engine " + ( instance.activeEngine.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : instance.activeEngine ) +
                    ", " + CORE::UInt32ToString( instance.readyReplicas ) + " of " + CORE::UInt32ToString( instance.replicas ) + " replicas ready" +
                    ( 0 == instance.replicas ? " (switched off)" : "" ) + "\n";
            if ( outdated )
                text += "  switched by this server after the catalogue was written; it follows within a few minutes\n";

            SInstanceNow now;
            ProbeInstance( instance.url, m_pool.GetApiKey(), now );
            text += "  now" + ( instance.url.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + instance.url + ")" ) + ": ";
            if ( now.reachable )
                text += "model " + ( now.model.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : now.model ) +
                        ( 0 == now.slots ? CORE::CString( ", slots unknown" ) : ", " + CORE::UInt32ToString( now.busySlots ) + " of " + CORE::UInt32ToString( now.slots ) + " slots busy" ) + "\n";
            else
                text += "not reachable (" + now.error + ")\n";

            if ( !instance.switchBlocker.IsNULLOrEmpty() )
                text += "  cannot be switched: " + instance.switchBlocker + "\n";
            if ( !instance.listingError.IsNULLOrEmpty() )
                text += "  profiles may be outdated or missing: " + instance.listingError + "\n";
            if ( instance.activeProfile.IsNULLOrEmpty() )
                text += "  without a profile:\n" + DescribeMeasurements( instance, CORE::CString::Empty, instance.activeEngine, "    " );

            CORE::CString misfits;
            text += "  profiles that fit:\n";
            for ( size_t p=0; p<instance.profiles.size(); ++p )
            {
                const SProfile& profile = instance.profiles[ p ];
                if ( !profile.fits )
                {
                    misfits += "    " + profile.name + ": " + profile.reason + "\n";
                    continue;
                }
                text += "    " + profile.name + ( profile.name == instance.activeProfile ? " [loaded]" : "" ) + ": " + profile.description +
                        "; model " + profile.alias + ", engine " + profile.engine + "; " +
                        ( profile.downloaded ? "downloaded (" + profile.evidence + ")"
                                             : "not known to be downloaded (" + CORE::UInt32ToString( profile.downloadGB ) + " GB, needs allow_download)" ) + "\n";
                text += DescribeMeasurements( instance, profile.name, profile.engine, "      " );
            }
            if ( !misfits.IsNULLOrEmpty() )
                text += "  profiles that do not fit:\n" + misfits;
        }
        result.AddText( text );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
};

/*-------------------------------------------------------------------------*/

/** Marks the switch of this process as running for as long as it exists, when no other one is */
class CSwitchClaim
{
    public:

    CSwitchClaim( void ) : m_claimed( false ) {}

    ~CSwitchClaim()
    {
        if ( !m_claimed )
            return;
        MT::CScopeMutex lock( g_switchState.lock );
        g_switchState.running.Clear();
    }

    /** @return false with the switch that runs in 'running' */
    bool Claim( const CORE::CString& description, CORE::CString& running )
    {
        MT::CScopeMutex lock( g_switchState.lock );
        if ( !g_switchState.running.IsNULLOrEmpty() )
        {
            running = g_switchState.running;
            return false;
        }
        g_switchState.running = description;
        m_claimed = true;
        return true;
    }

    private:

    CSwitchClaim( const CSwitchClaim& src );
    CSwitchClaim& operator=( const CSwitchClaim& src );

    bool m_claimed;
};

/*-------------------------------------------------------------------------*/

class CSwitchModelTool : public COM::CIMcpTool
{
    public:

    CSwitchModelTool( CLlmEndpointPool& pool, const SToolSettings& settings )
        : m_pool( pool )
        , m_settings( settings )
    {
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "switch_local_model";
        descriptor.title = "Switch the model of a local LLM server";
        descriptor.description = m_settings.switchCommand.IsNULLOrEmpty()
                                    ? CORE::CString( "Not available on this MCP server: it only reports which one can switch the model of a local LLM server." )
                                    : CORE::CString( SwitchDescription );
        descriptor.effect = COM::MCP_TOOLEFFECT_DESTRUCTIVE;
        descriptor.idempotent = false;
        descriptor.maxDurationMs = ( m_settings.switchTimeoutInSecs + 120 ) * 1000;
        CORE::CDataNode schema = MakeObjectSchema();
        AddProperty( schema, "instance", "string", "The instance, as list_local_models names it", true );
        AddProperty( schema, "profile", "string", "A model profile that fits the instance, as list_local_models names it", true );
        AddProperty( schema, "force", "boolean", "Switch although the server is busy, cannot be asked whether it is, or is switched off; default false", false );
        AddProperty( schema, "allow_download", "boolean", "Allow a profile whose model files are not known to be there: it is downloaded first, up to hundreds of GB; default false", false );
        descriptor.inputSchema = schema;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString instanceName = arguments.GetAttributeValue( "instance" ).AsString();
        const CORE::CString profileName = arguments.GetAttributeValue( "profile" ).AsString();
        const bool force = arguments.GetAttributeValue( "force" ).AsBool( false );
        const bool allowDownload = arguments.GetAttributeValue( "allow_download" ).AsBool( false );

        SCatalogue catalogue;
        CORE::CString error;
        const bool haveCatalogue = LoadCatalogue( m_settings.catalogueFile, catalogue, error );
        if ( m_settings.switchCommand.IsNULLOrEmpty() )
        {
            result.SetError( "This MCP server cannot switch models. " + ( haveCatalogue ? DescribeSwitchNodes( catalogue ) : error ) );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( !haveCatalogue )
        {
            result.SetError( error );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // only names the catalogue lists become arguments of the script
        const SInstance* instance = GUCEF_NULL;
        CORE::CString instanceNames;
        for ( size_t i=0; i<catalogue.instances.size(); ++i )
        {
            instanceNames += ( i > 0 ? ", " : "" ) + catalogue.instances[ i ].name;
            if ( catalogue.instances[ i ].name == instanceName )
                instance = &catalogue.instances[ i ];
        }
        if ( GUCEF_NULL == instance )
        {
            result.SetError( "There is no instance '" + instanceName + "'. Instances: " + instanceNames );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        const SProfile* profile = GUCEF_NULL;
        CORE::CString fitting;
        for ( size_t p=0; p<instance->profiles.size(); ++p )
        {
            if ( instance->profiles[ p ].fits )
                fitting += ( fitting.IsNULLOrEmpty() ? "" : ", " ) + instance->profiles[ p ].name;
            if ( instance->profiles[ p ].name == profileName )
                profile = &instance->profiles[ p ];
        }
        if ( GUCEF_NULL == profile || !profile->fits )
        {
            result.SetError( ( GUCEF_NULL == profile ? "There is no model profile '" + profileName + "' for " + instanceName
                                                     : "Profile " + profileName + " does not fit " + instanceName + ": " + profile->reason ) +
                             ". Profiles that fit: " + ( fitting.IsNULLOrEmpty() ? CORE::CString( "none" ) : fitting ) );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( !instance->switchBlocker.IsNULLOrEmpty() )
        {
            result.SetError( instanceName + " cannot be switched: " + instance->switchBlocker );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // model.sh names the main instance by naming none, others by instance and node
        CORE::CProcess::TStringVector args;
        args.push_back( m_settings.switchCommand );
        args.push_back( "use" );
        args.push_back( profile->name );
        bool safe = IsSafeName( profile->name );
        if ( instance->name != MainInstanceName )
        {
            const CORE::CString prefix = CORE::CString( MainInstanceName ) + "-";
            const CORE::CString suffix = instance->name.STL_String().size() > prefix.STL_String().size() && 0 == instance->name.STL_String().compare( 0, prefix.STL_String().size(), prefix.STL_String() )
                                            ? CORE::CString( instance->name.STL_String().substr( prefix.STL_String().size() ) )
                                            : CORE::CString::Empty;
            safe = safe && IsSafeName( suffix ) && IsSafeName( instance->node );
            args.push_back( "--instance" );
            args.push_back( suffix );
            args.push_back( "--node" );
            args.push_back( instance->node );
        }
        if ( !safe )
        {
            result.SetError( "The model catalogue holds a name that cannot be passed on; nothing was changed." );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        if ( !profile->downloaded && !allowDownload )
        {
            result.SetError( "Profile " + profile->name + " is not known to be downloaded on " + instanceName + " (never seen served or measured there with " +
                             profile->engine + "): switching may first download " + CORE::UInt32ToString( profile->downloadGB ) +
                             " GB, with the server down meanwhile. Pass allow_download=true to do that." );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CSwitchClaim claim;
        CORE::CString running;
        if ( !claim.Claim( instanceName + " to " + profile->name, running ) )
        {
            result.SetError( "A model switch is running already (" + running + "); only one at a time. Try again when it is done." );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        if ( !force )
        {
            CORE::CString objection;
            SInstanceNow now;
            const UInt32 ownTasks = m_pool.InFlight( instance->url );
            if ( ownTasks > 0 )
            {
                objection = CORE::UInt32ToString( ownTasks ) + " task(s) of this MCP server run on it";
            }
            else
            if ( 0 == instance->replicas )
            {
                objection = "it is switched off (0 replicas), and switching starts it";
            }
            else
            {
                ProbeInstance( instance->url, m_pool.GetApiKey(), now );
                if ( !now.reachable )
                    objection = "whether it is busy cannot be told: it is not reachable (" + now.error + ")";
                else
                if ( 0 == now.slots )
                    objection = "whether it is busy cannot be told: it does not report its request slots";
                else
                if ( now.busySlots > 0 )
                    objection = "it is busy: " + CORE::UInt32ToString( now.busySlots ) + " of " + CORE::UInt32ToString( now.slots ) + " request slots are processing";
            }
            if ( !objection.IsNULLOrEmpty() )
            {
                result.SetError( instanceName + " was not switched: " + objection + ". Switching ends the requests on it; pass force=true to switch anyway." );
                return COM::MCP_EXECUTE_COMPLETE;
            }
        }

        const CORE::CString what = instanceName + " on " + instance->node + " to profile " + profile->name;
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpLocalLlm: Switching " + what + ( force ? " (forced)" : "" ) );
        {
            MT::CScopeMutex lock( g_switchState.lock );
            g_switchState.switchedAt[ instance->name ] = UtcTimestamp();
        }

        CProcessRun run;
        if ( !run.Start( "bash", args, CORE::CString::Empty, CORE::CProcess::TStringMap(), m_settings.switchTimeoutInSecs * 1000 ) )
        {
            result.SetError( "The switch command could not be started: bash " + m_settings.switchCommand );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        GUCEF::COM::CMcpContextRunHost host( context );
        CProgressReporter progress( host );
        while ( run.Pump( PumpIntervalInMs ) )
        {
            if ( context.IsCancellationRequested() )
                run.Stop( true );
            else
                progress.Report( (Float64) ( progress.GetElapsedMs() / 1000 ), -1.0, "switching " + what );
        }

        const bool succeeded = !run.WasCancelled() && !run.TimedOut() && 0 == run.GetExitCode();
        const CORE::CString logPath = SaveSwitchLog( run.GetOutput() );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpLocalLlm: Switching " + what + ( succeeded ? " finished" : " failed" ) +
                          ", exit " + CORE::Int32ToString( run.GetExitCode() ) + ", " + Seconds( run.GetElapsedMs() ) );
        if ( !instance->url.IsNULLOrEmpty() )
            m_pool.Recheck( instance->url );

        CORE::CString text;
        if ( succeeded )
            text += "The switch command finished: " + what;
        else
        if ( run.WasCancelled() )
            text += "Cancelled while switching " + what + "; the script was stopped";
        else
        if ( run.TimedOut() )
            text += "Switching " + what + " was stopped after the timeout of " + CORE::UInt32ToString( m_settings.switchTimeoutInSecs ) + "s";
        else
            text += "Switching " + what + " failed";
        text += " (exit " + CORE::Int32ToString( run.GetExitCode() ) + ", " + Seconds( run.GetElapsedMs() ) +
                ( logPath.IsNULLOrEmpty() ? CORE::CString( ").\n" ) : ", full log: " + logPath + ").\n" );

        SInstanceNow after;
        ProbeInstance( instance->url, m_pool.GetApiKey(), after );
        text += after.reachable ? "The server answers now, model " + ( after.model.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : after.model ) + ".\n"
                                : "The server does not answer at this moment (" + after.error + ").\n";
        if ( !succeeded )
            text += "The cluster may have been changed already, in which case the server keeps starting the new model: check "
                    "list_local_models. To go back, switch to " +
                    ( instance->activeProfile.IsNULLOrEmpty() ? CORE::CString( "the previous settings (llm/model.sh use auto on a server node)" ) : "profile " + instance->activeProfile ) + ".\n";
        text += "End of the output:\n" + LastLines( run.GetOutput(), succeeded ? SwitchOutputLines : SwitchFailureLines );

        result.AddText( text );
        result.isError = !succeeded;
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    CORE::CString SaveSwitchLog( const std::string& output ) const
    {
        if ( m_settings.logDir.IsNULLOrEmpty() )
            return CORE::CString::Empty;
        CORE::CreateDirs( m_settings.logDir );
        const CORE::CString path = CORE::CombinePath( m_settings.logDir, "switch-" + Timestamp() + ".log" );
        std::ofstream file( path.C_String(), std::ios::out | std::ios::binary );
        if ( !file )
            return CORE::CString::Empty;
        file << output;
        return path;
    }

    CLlmEndpointPool& m_pool;
    SToolSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SToolSettings::SToolSettings( void )
    : agentScript()
    , openHarnessScript()
    , openHarnessShell( false )
    , trueForgeScript()
    , trueForgeShell( false )
    , defaultAgent()
    , agenticDefault( true )
    , model()
    , agentTimeoutInSecs( 900 )
    , maxDiffLines( 150 )
    , allowedCommands()
    , commandTimeoutInSecs( 3600 )
    , logDir()
    , catalogueFile()
    , switchCommand()
    , switchTimeoutInSecs( 7800 )
{
}

/*-------------------------------------------------------------------------*/

bool
HasAgent( const SToolSettings& settings )
{
    return !settings.agentScript.IsNULLOrEmpty() || !settings.openHarnessScript.IsNULLOrEmpty() || !settings.trueForgeScript.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
SelectDefaultAgent( const SToolSettings& settings )
{
    return HasAgent( settings ) ? DefaultAgentName( settings ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
RegisterTools( COM::CMcpServer& server, CLlmEndpointPool& pool, const SToolSettings& settings, GUCEF::COM::CMcpToolJobs* jobs )
{GUCEF_TRACE;

    CORE::CString error;
    bool allRegistered = true;
    COM::CMcpToolRegistry& registry = server.GetToolRegistry();
    if ( HasAgent( settings ) && !pool.IsEmpty() )
    {
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CDelegateTool( pool, settings, jobs ) ), error ) && allRegistered;
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CBatchTool( pool, settings, jobs ) ), error ) && allRegistered;
    }
    if ( !pool.IsEmpty() )
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CAskTool( pool, settings, jobs ) ), error ) && allRegistered;
    allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CStatusTool( pool, settings ) ), error ) && allRegistered;
    if ( !settings.catalogueFile.IsNULLOrEmpty() )
    {
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CListModelsTool( pool, settings ) ), error ) && allRegistered;
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CSwitchModelTool( pool, settings ) ), error ) && allRegistered;
    }
    if ( !settings.allowedCommands.empty() )
        allRegistered = registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CRunTool( pool, settings ) ), error ) && allRegistered;
    if ( !allRegistered )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpLocalLlm: A tool could not be registered: " + error );
    return allRegistered;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */

/*-------------------------------------------------------------------------*/
