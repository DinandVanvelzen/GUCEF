/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_GRANTFILES_H
#define GUCEF_LABLINK_GRANTFILES_H

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "gucefLabLink_GrantHub.h"

namespace GUCEFLabLink {

/**
 *  The files a machine keeps of what the cluster handed it besides the CI configuration, owner only, written only when
 *  the content changed, atomically:
 *    <mcp dir>/runner/solutions (the names, one per line) and, per CI solution (forgejo, jenkins, ...),
 *    <mcp dir>/runner/<name>/url, registration-token, labels (one per line), ca.crt (only for an https instance)
 *    <mcp dir>/lab/endpoints, llm-api-key (only when the lab has one)
 *  The files of the LLM servers have a directory of their own: the endpoints file of the MCP directory itself belongs to
 *  the services of a k3s node.
 */
class CGrantFiles
{
    public:

    /** @param owner the user the files are given to (Linux, when the lab link runs as root); empty: the user of the process */
    CGrantFiles( const GUCEF::CORE::CString& mcpDir, const GUCEF::CORE::CString& owner );

    /** Writes the solutions; those of an earlier write that are not among them are removed */
    bool WriteRunners( const GUCEF::vector< SRunnerEntry >& runners    ,
                       bool& changed                                   ,
                       GUCEF::CORE::CString& problem                   );

    /** Removes every solution that was written */
    bool RemoveRunners( bool& removed, GUCEF::CORE::CString& problem );

    bool WriteLlm( const GUCEF::CORE::CString& endpoints    ,
                   const GUCEF::CORE::CString& apiKey       ,
                   bool& changed                            ,
                   GUCEF::CORE::CString& problem            );

    bool RemoveLlm( bool& removed, GUCEF::CORE::CString& problem );

    const GUCEF::CORE::CString& GetRunnerDirectory( void ) const;
    const GUCEF::CORE::CString& GetLlmDirectory( void ) const;

    private:

    bool WriteFile( const GUCEF::CORE::CString& directory, const char* name, const GUCEF::CORE::CString& content, bool& changed, GUCEF::CORE::CString& problem );
    bool RemoveFile( const GUCEF::CORE::CString& directory, const char* name, bool& removed, GUCEF::CORE::CString& problem );
    bool WriteRunner( const SRunnerEntry& runner, bool& changed, GUCEF::CORE::CString& problem );
    bool RemoveRunner( const GUCEF::CORE::CString& name, bool& removed, GUCEF::CORE::CString& problem );
    GUCEF::CORE::CString::StringVector KnownRunners( void );
    bool MakeDirectory( const GUCEF::CORE::CString& directory, GUCEF::CORE::CString& problem );

    GUCEF::CORE::CString m_runnerDirectory;
    GUCEF::CORE::CString m_llmDirectory;
    GUCEF::CORE::CString m_owner;
};

}; /* namespace GUCEFLabLink */

#endif /* GUCEF_LABLINK_GRANTFILES_H ? */
