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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITSETTINGS_H
#define GUCEF_VFSPLUGIN_GIT_CGITSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_VFS_CVFSFETCHSCHEDULER_H
#include "gucefVFS_CVfsFetchScheduler.h"
#define GUCEF_VFS_CVFSFETCHSCHEDULER_H
#endif /* GUCEF_VFS_CVFSFETCHSCHEDULER_H ? */

#ifndef GUCEF_VFSPLUGIN_GIT_MACROS_H
#include "vfspluginGIT_macros.h"
#define GUCEF_VFSPLUGIN_GIT_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GIT_MACROS_H ? */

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
 *  What a git archive mounts and how it reads. The values are the archive specific settings of the mount
 *  ("ArchiveSpecificSetting.<key>" in a configuration).
 *
 *  Credentials are taken from the settings, and when those are empty from the environment variables that 'usernameEnv' and
 *  'tokenEnv' name. They are handed to git through the environment of the git processes only: never on a command line, never
 *  in a file of the repository or its cache, and never in a log. A user name and password that are part of a repository URL
 *  are taken out of the URL and treated the same way. 'SaveToValueList()' leaves the credentials out.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitSettings
{
    public:

    static const char* KeyRepository;
    static const char* KeyRef;
    static const char* KeySubdirectory;
    static const char* KeyUsername;
    static const char* KeyToken;
    static const char* KeyUsernameEnv;
    static const char* KeyTokenEnv;
    static const char* KeySshKeyFile;
    static const char* KeyGitExecutable;
    static const char* KeyCacheFolder;
    static const char* KeyLazyBlobs;
    static const char* KeyFetchOnMount;
    static const char* KeyCommandTimeoutMs;
    static const char* KeyListVersionsDirectory;
    static const char* KeyMaxVersions;
    static const char* KeyMetadataTtlMs;
    static const char* KeyMaxCachedEntries;
    static const char* KeyBlockCacheFolder;
    static const char* KeyBlockCacheMaxBytes;
    static const char* KeyBlockCacheBlockBytes;
    static const char* KeyCacheIdentity;
    static const char* KeyReadAheadAfterBlocks;
    static const char* KeyReadAheadBlocks;
    static const char* KeyMaxBlocksPerFetch;
    static const char* KeyMaxBackgroundFetches;
    static const char* KeyMaxQueuedFetches;
    static const char* KeyFetchThreadPool;
    static const char* KeyRefetchPinned;
    static const char* KeyOfflineListings;
    static const char* KeyWriteable;
    static const char* KeyBranch;
    static const char* KeyCommitMessageTemplate;
    static const char* KeyAuthorName;
    static const char* KeyAuthorEmail;
    static const char* KeyAuthorNameEnv;
    static const char* KeyAuthorEmailEnv;
    static const char* KeyPushOnCommit;
    static const char* KeyPushRemote;
    static const char* KeyCommitMode;
    static const char* KeyCommitBatchWindowMs;
    static const char* KeyMaxCommitRetries;
    static const char* KeyBackend;

    static const char* DefaultUsernameEnv;      /**< "GUCEF_GIT_USERNAME" */
    static const char* DefaultTokenEnv;         /**< "GUCEF_GIT_TOKEN" */
    static const char* DefaultAuthorNameEnv;    /**< "GUCEF_GIT_AUTHOR_NAME" */
    static const char* DefaultAuthorEmailEnv;   /**< "GUCEF_GIT_AUTHOR_EMAIL" */
    static const char* DefaultAuthorName;       /**< "GUCEF VFS" */
    static const char* DefaultAuthorEmail;      /**< "gucef-vfs@localhost" */
    static const char* DefaultCommitMessageTemplate;    /**< "VFS: {action} {paths}" */

    static const char* CommitModePerWrite;      /**< "perWrite": every write, delete or move becomes a commit (several within 'commitBatchWindowMs' share one) */
    static const char* CommitModeOnFlush;       /**< "onFlush": the changes are committed when a written file is flushed, on CGitArchive::CommitPending() and on unmount */
    static const char* CommitModeOnUnmount;     /**< "onUnmount": the changes are committed on CGitArchive::CommitPending() and on unmount */
    static const char* BackendGit;              /**< "git": the git program */
    static const char* BackendLibgit2;          /**< "libgit2": the libgit2 library, only in a build that found it */

    CORE::CString repository;           /**< a path of a local repository (bare, or a work tree with a .git), or a URL: https://, http://, ssh://, git://, file:// or the scp form user@host:path */
    CORE::CString ref;                  /**< branch, tag or commit id (full or abbreviated); empty is HEAD */
    CORE::CString subdirectory;         /**< the directory of the tree that is the root of the archive; empty is the root of the tree */
    CORE::CString username;             /**< credential of a remote: user name */
    CORE::CString token;                /**< credential of a remote: password or access token */
    CORE::CString usernameEnv;          /**< the environment variable that has the user name when 'username' is empty (default GUCEF_GIT_USERNAME) */
    CORE::CString tokenEnv;             /**< the environment variable that has the password or token when 'token' is empty (default GUCEF_GIT_TOKEN) */
    CORE::CString sshKeyFile;           /**< private key file for ssh transports; empty leaves ssh to its agent and configuration */
    CORE::CString gitExecutable;        /**< the git program (default "git", found with the search path) */
    CORE::CString cacheFolder;          /**< where the clone of a remote repository is kept (a folder per repository below it); empty: below the temporary directory */
    bool lazyBlobs;                     /**< a remote repository is fetched without file contents, which are fetched when read, when the server allows it (default true) */
    bool fetchOnMount;                  /**< a remote repository is fetched when mounted, and a mount without a reachable remote works from an existing clone (default true) */
    UInt32 commandTimeoutMs;            /**< how long a git command for metadata may take (default 120000); reading file contents has no limit but the end of the file */
    bool listVersionsDirectory;         /**< the reserved directory ".versions" is part of the listing of the root (default false) */
    UInt32 maxVersions;                 /**< the most commits that ListVersions() gives of a ref (default 100) */

    UInt32 metadataTtlMs;
    UInt32 maxCachedEntries;
    CORE::CString blockCacheFolder;
    UInt64 blockCacheMaxBytes;
    UInt32 blockCacheBlockBytes;
    CORE::CString cacheIdentity;
    UInt32 readAheadAfterBlocks;
    UInt32 readAheadBlocks;
    UInt32 maxBlocksPerFetch;
    UInt32 maxBackgroundFetches;
    UInt32 maxQueuedFetches;
    CORE::CString fetchThreadPool;
    bool refetchPinned;
    bool offlineListings;

    bool writeable;                     /**< the archive accepts writes, which become commits on 'branch' (default false) */
    CORE::CString branch;               /**< the branch that commits are made on; empty is 'ref'. A branch that does not exist yet is created from the commit of HEAD (or of 'ref') with the first commit */
    CORE::CString commitMessageTemplate;/**< the message of a commit: {action} (store, delete, move, mixed), {paths} (the changed paths, at most 8), {count} (the number of changed paths), {path} (the first changed path) */
    CORE::CString authorName;           /**< author and committer name of the commits; empty: the environment variable named by 'authorNameEnv', then the default */
    CORE::CString authorEmail;          /**< author and committer email of the commits; empty: the environment variable named by 'authorEmailEnv', then the default */
    CORE::CString authorNameEnv;        /**< default GUCEF_GIT_AUTHOR_NAME */
    CORE::CString authorEmailEnv;       /**< default GUCEF_GIT_AUTHOR_EMAIL */
    bool pushOnCommit;                  /**< every commit is pushed to 'pushRemote' (the remote of a remote repository is always "origin") with the credentials of the environment; never forced (default false) */
    CORE::CString pushRemote;           /**< the remote that a local repository pushes to (default "origin") */
    CORE::CString commitMode;           /**< "perWrite" (default), "onFlush" or "onUnmount" */
    UInt32 commitBatchWindowMs;         /**< 'perWrite' only: changes that come within this time of the first uncommitted one share one commit (default 0: a commit per write) */
    UInt32 maxCommitRetries;            /**< how often a commit is retried on top of a branch that moved meanwhile (default 16) */
    CORE::CString backend;              /**< "git" (default): the git program. "libgit2": the libgit2 library, in a build that has it */

    CGitSettings( void );

    bool LoadFromValueList( const CORE::CValueList& values );
    bool LoadFromArchiveSettings( const VFS::CArchiveSettings& settings );
    /** Without the credentials */
    void SaveToValueList( CORE::CValueList& values ) const;
    void SaveToArchiveSettings( VFS::CArchiveSettings& settings ) const;

    /** Trims, takes the credentials out of a URL, strips separators of the subdirectory and puts the limits right */
    void Normalize( void );

    /** The author name and email of commits: the settings, else the environment, else the defaults */
    CORE::CString GetAuthorName( void ) const;
    CORE::CString GetAuthorEmail( void ) const;

    /** Whether 'repository' is a URL of a remote and not a path */
    bool IsRemote( void ) const;

    /** The repository without credentials, for messages and the name of the clone */
    CORE::CString GetSafeRepository( void ) const;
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

#endif /* GUCEF_VFSPLUGIN_GIT_CGITSETTINGS_H ? */
