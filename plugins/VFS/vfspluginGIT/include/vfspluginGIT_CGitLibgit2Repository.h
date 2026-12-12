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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITLIBGIT2REPOSITORY_H
#define GUCEF_VFSPLUGIN_GIT_CGITLIBGIT2REPOSITORY_H

#include "vfspluginGIT_CGitRepository.h"

#ifdef GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

struct git_repository;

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
 *  The libgit2 library as a repository, in a build that found it (the CMake option VFSPLUGIN_GIT_USE_LIBGIT2, which looks for
 *  libgit2 with pkg-config or find_path/find_library). The behaviour is that of CGitCliRepository, with these differences: a
 *  remote is always fetched with its file contents (libgit2 has no partial clone, 'lazyBlobs' has no effect), a blob that is
 *  held in a pack is read into memory as a whole when it is read (libgit2 streams loose objects only), and the credentials of
 *  a remote are given to libgit2 in the callback that asks for them and only for the host that the repository URL names.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitLibgit2Repository : public CGitRepository
{
    public:

    explicit CGitLibgit2Repository( const CGitSettings& settings );
    virtual ~CGitLibgit2Repository() GUCEF_VIRTUAL_OVERRIDE;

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

    /** Used by the callback of libgit2 that asks for credentials: whether the URL is the one they are scoped to, and what they are */
    bool GetCredentialsFor( const char* url, CORE::CString& user, CORE::CString& secret ) const;
    const CORE::CString& GetSshKeyFile( void ) const;

    private:

    CGitLibgit2Repository( const CGitLibgit2Repository& src );                /**< not implemented */
    CGitLibgit2Repository& operator=( const CGitLibgit2Repository& src );     /**< not implemented */

    CORE::CString LastError( const char* what ) const;
    bool SyncFromRemoteRefs( CORE::CString& failure ) const;

    git_repository* m_repo;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

#endif /* GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2 ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITLIBGIT2REPOSITORY_H ? */
