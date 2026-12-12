/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITCLIREPOSITORY_H
#define GUCEF_VFSPLUGIN_GIT_CGITCLIREPOSITORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "vfspluginGIT_CGitRepository.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The git program as a repository, used through short lived git processes (CORE::CProcess): the tree and object queries of
 *  the archive and the plumbing commands of writing (hash-object, read-tree with a private index file, update-index,
 *  write-tree, commit-tree, update-ref with the expected old value, push). A local repository is read where it is. A remote
 *  repository is kept as a bare repository below the cache folder, which Fetch() brings up to date, without file contents when
 *  the server allows it (a partial clone: git fetches the content of a file from the remote when it is read).
 *
 *  Every git process gets the same environment: no terminal prompts, only the transports file, git, http, https and ssh, no
 *  optional locks (a read never writes into the repository) and the credentials when there are any. A credential only
 *  exists in that environment: not in an argument, a configuration file or a log message; messages that carry text of git
 *  are scrubbed of it.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitCliRepository : public CGitRepository
{
    public:

    explicit CGitCliRepository( const CGitSettings& settings );
    virtual ~CGitCliRepository() GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Open( CORE::CString& failure ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Fetch( CORE::CString& failure ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ResolveCommit( const CORE::CString& ref, CORE::CString& commitId, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool StatPath( const CORE::CString& commitId, const CORE::CString& path, SGitTreeEntry& entry, bool& exists, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListDirectory( const CORE::CString& commitId, const CORE::CString& path, bool withSizes, TGitTreeEntryVector& entries, bool& dirExists, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListRefs( TGitRefVector& refs, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListCommits( const CORE::CString& commitId, UInt32 maxCount, TGitCommitVector& commits, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetCommitTimeUtcMs( const CORE::CString& commitId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CGitBlobReader* OpenBlobReader( const CORE::CString& blobId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool WriteBlob( const CORE::CString& filePath, CORE::CString& blobId, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool CreateCommit( const CORE::CString& parentCommit, const TGitChangeVector& changes, const SGitSignature& author, const CORE::CString& message, CORE::CString& commitId, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetBranchTip( const CORE::CString& branch, CORE::CString& commitId, bool& exists, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual EGitRefResult UpdateBranch( const CORE::CString& branch, const CORE::CString& newCommit, const CORE::CString& expectedOld, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual EGitPushResult PushBranch( const CORE::CString& branch, const CORE::CString& commitId, CORE::CString& failure ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsBranchCheckedOut( const CORE::CString& branch, CORE::CString& where ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The environment of git processes (see the class description) */
    CORE::CProcess::TStringMap BuildEnvironment( void ) const;

    /** Starts 'git cat-file blob' of the object with its output and error streams as pipes of the process */
    bool LaunchBlobReader( const CORE::CString& blobId, CORE::CProcess& process ) const;

    private:

    CGitCliRepository( const CGitCliRepository& src );                /**< not implemented */
    CGitCliRepository& operator=( const CGitCliRepository& src );     /**< not implemented */

    struct SRunResult
    {
        bool started;
        bool timedOut;
        Int32 exitCode;
        std::string output;
        std::string errorText;
        SRunResult( void ) : started( false ), timedOut( false ), exitCode( -1 ) {}
        bool IsOk( void ) const { return started && !timedOut && 0 == exitCode; }
    };

    SRunResult Run( const CORE::CProcess::TStringVector& args, bool withGitDir, UInt32 timeoutMs, const CORE::CProcess::TStringMap* extraEnv = GUCEF_NULL, const std::string* input = GUCEF_NULL ) const;
    CORE::CString Describe( const char* what, const SRunResult& result ) const;
    bool FetchRemote( bool withFilter, CORE::CString& failure ) const;
    void SyncWriteBranch( void ) const;
    bool HasRefs( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITCLIREPOSITORY_H ? */
