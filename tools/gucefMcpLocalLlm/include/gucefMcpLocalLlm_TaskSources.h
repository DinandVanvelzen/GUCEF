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

#ifndef GUCEF_MCPLOCALLLM_TASKSOURCES_H
#define GUCEF_MCPLOCALLLM_TASKSOURCES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <string>
#include <vector>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_MCPLOCALLLM_CHANGEREPORT_H
#include "gucefMcpLocalLlm_ChangeReport.h"
#define GUCEF_MCPLOCALLLM_CHANGEREPORT_H
#endif /* GUCEF_MCPLOCALLLM_CHANGEREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpLocalLlm {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A source of agent tasks: files of a git repository of this machine at a committed revision, which a profile names
 *  and a task gets a copy of. Only committed content is copied (git archive), so uncommitted work and the files git
 *  ignores, local credentials among them, never reach a task.
 */
struct STaskSource
{
    GUCEF::CORE::CString name;                      /**< what profiles call it; also the directory of the copy */
    GUCEF::CORE::CString repo;                      /**< absolute path of the repository (its work tree) */
    GUCEF::CORE::CString revision;                  /**< default HEAD */
    GUCEF::CORE::CString::StringVector paths;       /**< directories or files of the repository to copy; empty: all */
    GUCEF::UInt64 maxBytes;                         /**< the copy is refused when its files are larger together */

    STaskSource( void );
};

typedef std::map< GUCEF::CORE::CString, STaskSource > TTaskSourceMap;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The copy of a source in the scratch directory of a task, and what the task changed in it.
 *
 *  The copy has no .git: it is the tree of the revision as git archive writes it. Its state before and after the task
 *  is written as tree objects into a repository of the task directory that the agent never sees, with a configuration
 *  of its own (no system or user configuration), so nothing the agent wrote (.gitattributes, a .git of its own, hooks)
 *  can make git run a program or leave a file out of the change.
 */
class CTaskSourceCopy
{
    public:

    CTaskSourceCopy( void );

    /**
     *  Copies the source to <workDir>/<name> and remembers its state.
     *  @param taskDir  the directory of the task, outside workDir: the repository of the states goes there
     *  @param reason   why it failed
     */
    bool Make( const STaskSource& source, const GUCEF::CORE::CString& workDir, const GUCEF::CORE::CString& taskDir, GUCEF::CORE::CString& reason );

    /** The commit that was copied */
    const GUCEF::CORE::CString& GetCommit( void ) const;

    const GUCEF::CORE::CString& GetName( void ) const;

    /**
     *  What the task changed in the copy.
     *  @param files    the changed files, paths relative to the root of the source
     *  @param patch    the change as a patch (git diff --binary) that git apply takes in the repository of the source;
     *                  empty when nothing changed
     */
    bool Compare( TFileChangeVector& files, std::string& patch, GUCEF::CORE::CString& reason );

    private:

    bool Git( const GUCEF::CORE::CProcess::TStringVector& args, GUCEF::CORE::CString& output ) const;
    bool WriteTree( GUCEF::CORE::CString& tree, GUCEF::CORE::CString& reason ) const;

    GUCEF::CORE::CString m_name;
    GUCEF::CORE::CString m_commit;
    GUCEF::CORE::CString m_copyDir;
    GUCEF::CORE::CString m_taskDir;
    GUCEF::CORE::CString m_tree;
    GUCEF::CORE::CProcess::TStringMap m_env;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A source name: [a-z0-9][a-z0-9._-]*, at most 64 characters, as the gate of the sandbox checks them */
bool IsValidTaskSourceName( const GUCEF::CORE::CString& name );

/**
 *  Reads the sources file (--sources-file), a JSON file of the operator:
 *    { "format": "GUCEF.AgentTaskSources", "version": 1,
 *      "sources": [ { "name": "gucef", "repo": "/absolute/path", "revision": "HEAD", "paths": [ "platform/gucefCORE" ],
 *                     "maxMiB": 1024 } ] }
 *  "revision" (default HEAD), "paths" (default: all) and "maxMiB" (default 1024, at most 65536) may be left out.
 *  Strict: an unknown key, a relative or unusual path or revision makes the whole file invalid.
 *  @return false with the reason
 */
bool ReadTaskSources( const GUCEF::CORE::CString& file, TTaskSourceMap& sources, GUCEF::CORE::CString& reason );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPLOCALLLM_TASKSOURCES_H ? */
