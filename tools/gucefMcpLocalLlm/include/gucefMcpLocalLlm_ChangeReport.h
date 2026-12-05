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

#ifndef GUCEF_MCPLOCALLLM_CHANGEREPORT_H
#define GUCEF_MCPLOCALLLM_CHANGEREPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <set>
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

/** One changed file, its path relative to the directory the change is described for, with / separators */
struct SFileChange
{
    std::string path;
    GUCEF::UInt32 added;        /**< lines */
    GUCEF::UInt32 deleted;      /**< lines */
    bool binary;                /**< no lines are counted */

    SFileChange( void ) : path(), added( 0 ), deleted( 0 ), binary( false ) {}
};

typedef std::vector< SFileChange > TFileChangeVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of a directory in a git repository at one moment, to tell what changed in it afterwards: also on a tree
 *  that holds uncommitted changes and untracked files. The state is a tree object written through an index file of its
 *  own, so no ref, no file of the directory and not the index of the repository is touched. Files git ignores and new
 *  files in sandbox build directories (common/bin/SANDBOX_*) are no part of it.
 */
class CRepoSnapshot
{
    public:

    CRepoSnapshot( void );
    ~CRepoSnapshot();

    /**
     *  @param repoDir  the directory, inside a git repository
     *  @param tempDir  where the index file of the snapshot is kept for its lifetime
     *  @return false when the state cannot be taken, for example when 'repoDir' is in no git repository
     */
    bool Take( const GUCEF::CORE::CString& repoDir, const GUCEF::CORE::CString& tempDir );

    bool IsTaken( void ) const;

    /**
     *  Compares the directory as it is now with the snapshot
     *  @param files    the changed files
     *  @param diff     the changes as a unified diff, empty when nothing changed
     *  @return false when there is no snapshot or the comparison failed
     */
    bool Compare( TFileChangeVector& files, std::string& diff );

    private:

    CRepoSnapshot( const CRepoSnapshot& src );
    CRepoSnapshot& operator=( const CRepoSnapshot& src );

    bool WriteTree( GUCEF::CORE::CString& tree );

    GUCEF::CORE::CString m_repoDir;
    GUCEF::CORE::CString m_indexFile;
    GUCEF::CORE::CString m_tree;
    GUCEF::CORE::CProcess::TStringMap m_env;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Glob match on paths with / separators: * and ? within a directory, ** across directories */
bool GlobMatch( const char* pattern, const char* path );

/**
 *  What a reviewer has to look at in a change, found without a model: files outside the scope, generated build files
 *  edited, assertions or try/catch lines removed from test code, build files or scripts changed, many lines deleted.
 *
 *  @param files        the changed files
 *  @param diff         the unified diff of the change
 *  @param scope        globs of the files the change may touch; empty: any file
 *  @param moduleDirs   the directories, of those that hold a changed file, that hold a ModuleInfo.xml; "" is the root
 *  @param flags        one line of text per kind of finding is added
 */
void CollectChangeFlags( const TFileChangeVector& files          ,
                         const std::string& diff                 ,
                         const std::vector< std::string >& scope ,
                         const std::set< std::string >& moduleDirs ,
                         std::vector< std::string >& flags       );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpLocalLlm */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPLOCALLLM_CHANGEREPORT_H ? */
