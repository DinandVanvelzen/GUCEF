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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITREPOSITORY_H
#define GUCEF_VFSPLUGIN_GIT_CGITREPOSITORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#include "vfspluginGIT_CGitSettings.h"

#ifdef STATUS_CANCELLED
#undef STATUS_CANCELLED
#endif
#ifdef STATUS_TIMEOUT
#undef STATUS_TIMEOUT
#endif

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

/** Set when the archive is unloaded: the sources that were handed out stop and fail */
typedef CORE::CTSharedPtr< MT::CTAtomic< UInt32 >, MT::CMutex > TGitShutdownFlagPtr;

/** An entry of a tree of a commit */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitTreeEntry
{
    CORE::CString name;         /**< the last segment of the path */
    CORE::CString sha;          /**< the object id: of the blob for a file, of the tree for a directory */
    UInt64 size;                /**< bytes of a blob, 0 for a directory */
    bool isDirectory;
    bool isSymlink;
    bool isExecutable;
    bool isSubmodule;           /**< a commit of another repository: it has no content here */
    SGitTreeEntry( void ) : size( 0 ), isDirectory( false ), isSymlink( false ), isExecutable( false ), isSubmodule( false ) {}
};
typedef std::vector< SGitTreeEntry > TGitTreeEntryVector;

/** A branch or a tag */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitRef
{
    CORE::CString name;         /**< short name: "main", "v1.0", "feature/x" */
    CORE::CString commit;       /**< the commit it points at, for a tag the commit that the tag object peels to */
    bool isTag;
    SGitRef( void ) : isTag( false ) {}
};
typedef std::vector< SGitRef > TGitRefVector;

/** A commit in the history */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitCommit
{
    CORE::CString id;           /**< the full commit id */
    CORE::CString subject;
    UInt64 timeUtcMs;           /**< committer time, milliseconds since the Unix epoch */
    SGitCommit( void ) : timeUtcMs( 0 ) {}
};
typedef std::vector< SGitCommit > TGitCommitVector;

/** One change of the tree of a commit: a file is set to the blob, or removed */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitChange
{
    CORE::CString path;         /**< '/' separated, relative to the root of the repository */
    CORE::CString blobId;       /**< the new content of the file; unused when 'deleted' */
    bool deleted;
    bool executable;
    SGitChange( void ) : deleted( false ), executable( false ) {}
};
typedef std::vector< SGitChange > TGitChangeVector;

/** Who a commit is made by */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitSignature
{
    CORE::CString name;
    CORE::CString email;
};

/** The outcome of moving a branch to a commit, which only happens when the branch is where the caller expects it */
enum EGitRefResult
{
    GITREF_OK = 0   ,
    GITREF_MOVED    ,   /**< the branch is not at the commit that was expected: another writer was first */
    GITREF_FAILED
};

/** What a name given as ref is */
enum EGitRefKind
{
    GITREFKIND_NONE = 0 ,
    GITREFKIND_BRANCH   ,
    GITREFKIND_TAG      ,
    GITREFKIND_COMMIT       /**< a commit id or another revision expression */
};

/** The outcome of a push */
enum EGitPushResult
{
    GITPUSH_OK = 0  ,
    GITPUSH_REJECTED,   /**< the remote has commits that the local branch does not have: nothing was changed there */
    GITPUSH_FAILED      /**< the remote cannot be reached, or does not accept the credentials or the push */
};

/**
 *  The bytes of one blob as a stream, from the start. Used by one thread at a time.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitBlobReader
{
    public:

    enum EStatus
    {
        STATUS_OK = 0   ,
        STATUS_CANCELLED,   /**< the shutdown flag was set */
        STATUS_TIMEOUT      /**< no data for the command timeout */
    };

    virtual ~CGitBlobReader() {}

    /** Reads up to 'length' bytes; less only at the end of the blob or when 'status' is not STATUS_OK */
    virtual UInt32 Read( void* buffer, UInt32 length, const TGitShutdownFlagPtr& shutdown, EStatus& status ) = 0;

    /** What the backend knows about why the stream ended early, scrubbed of credentials */
    virtual CORE::CString GetErrorText( void ) = 0;
};

/**
 *  A Git repository as the archive uses it: the tree and object queries of the read side, and the plumbing steps of the write
 *  side (store a blob, make a commit from a parent and a set of changes, move a branch only when it is where it is expected,
 *  push). A local repository is read where it is. A remote repository is kept as a bare repository below the cache folder,
 *  which Fetch() brings up to date.
 *
 *  Two implementations exist: CGitCliRepository (the git program, always available, the default) and CGitLibgit2Repository (the
 *  libgit2 library, in a build that found it). Create() makes the one that 'CGitSettings::backend' names.
 *
 *  A credential only exists in the environment of git processes or in the callback of libgit2: not in an argument, a configuration
 *  file or a log message; messages that carry text of the backend are scrubbed of it. The calls can be made from several threads at once.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitRepository
{
    public:

    explicit CGitRepository( const CGitSettings& settings );
    virtual ~CGitRepository();

    /** Makes the repository of the backend that the settings name; empty with 'failure' when it is not available in this build */
    static CORE::CTSharedPtr< CGitRepository, MT::CMutex > Create( const CGitSettings& settings, CORE::CString& failure );

    /** Whether this build has the libgit2 backend */
    static bool IsLibgit2Available( void );

    /** The name of the backend: "git" or "libgit2" */
    virtual const char* GetBackendName( void ) const = 0;

    /**
     *  Finds the repository (local) or prepares the clone and fetches into it (remote, when 'fetchOnMount').
     *  A remote that cannot be reached is not a failure when the clone has refs from an earlier fetch.
     */
    virtual bool Open( CORE::CString& failure ) = 0;

    /** Brings the clone of a remote up to date; a local repository has nothing to fetch and succeeds. A writeable archive keeps the commits of its branch that are not pushed */
    virtual bool Fetch( CORE::CString& failure ) = 0;

    bool IsRemote( void ) const;

    /** The git directory that the repository works on, empty before Open() */
    const CORE::CString& GetGitDir( void ) const;

    /** The commit that a branch, tag or commit id names; empty and HEAD give the default commit of the repository */
    virtual bool ResolveCommit( const CORE::CString& ref, CORE::CString& commitId, CORE::CString& failure ) const = 0;

    /** What the name is: a branch, a tag or something else that names a commit */
    EGitRefKind ClassifyRef( const CORE::CString& ref ) const;

    /** What is at the path of the tree of the commit, with the size of a file; 'exists' false when nothing is. The path is relative to the root of the repository, '/' separated */
    virtual bool StatPath( const CORE::CString& commitId, const CORE::CString& path, SGitTreeEntry& entry, bool& exists, CORE::CString& failure ) const = 0;

    /**
     *  The entries directly in a directory of the tree of the commit; 'dirExists' false when there is no such directory. With
     *  'withSizes' the sizes of the files are given, which needs the blobs: a partial clone fetches every blob that is listed
     *  with a size from its remote. Without, 'size' of a file is 0.
     */
    virtual bool ListDirectory( const CORE::CString& commitId, const CORE::CString& path, bool withSizes, TGitTreeEntryVector& entries, bool& dirExists, CORE::CString& failure ) const = 0;

    /** Whether the repository is a partial clone: blobs that are read or measured come from the remote */
    bool IsLazy( void ) const;

    virtual bool ListRefs( TGitRefVector& refs, CORE::CString& failure ) const = 0;
    virtual bool ListCommits( const CORE::CString& commitId, UInt32 maxCount, TGitCommitVector& commits, CORE::CString& failure ) const = 0;

    /** The time of the commit in milliseconds since the Unix epoch, 0 when it cannot be told */
    virtual UInt64 GetCommitTimeUtcMs( const CORE::CString& commitId ) const = 0;

    /** Starts the stream of the content of a blob; GUCEF_NULL when it cannot be started. The caller owns the reader */
    virtual CGitBlobReader* OpenBlobReader( const CORE::CString& blobId ) const = 0;

    // ---- writing ----

    /** Stores the content of the file as a blob of the repository, without any conversion of line endings or other filters */
    virtual bool WriteBlob( const CORE::CString& filePath, CORE::CString& blobId, CORE::CString& failure ) const = 0;

    /** Makes a commit whose tree is the tree of 'parentCommit' (empty: an empty tree) with the changes applied. No branch moves */
    virtual bool CreateCommit( const CORE::CString& parentCommit, const TGitChangeVector& changes, const SGitSignature& author, const CORE::CString& message, CORE::CString& commitId, CORE::CString& failure ) const = 0;

    /** The commit that the branch is at; 'exists' false when there is no such branch */
    virtual bool GetBranchTip( const CORE::CString& branch, CORE::CString& commitId, bool& exists, CORE::CString& failure ) const = 0;

    /**
     *  Moves the branch to the commit, only when it is at 'expectedOld' (empty: only when it does not exist) in one atomic step
     *  of the reference store. An empty 'newCommit' deletes the branch under the same condition.
     */
    virtual EGitRefResult UpdateBranch( const CORE::CString& branch, const CORE::CString& newCommit, const CORE::CString& expectedOld, CORE::CString& failure ) const = 0;

    /** Pushes the commit to the branch of the remote, without force: a remote that has commits that the commit does not have rejects it */
    virtual EGitPushResult PushBranch( const CORE::CString& branch, const CORE::CString& commitId, CORE::CString& failure ) const = 0;

    /** Whether the branch is checked out in a work tree of a local repository (moving it would leave that work tree out of date); 'where' is the work tree */
    virtual bool IsBranchCheckedOut( const CORE::CString& branch, CORE::CString& where ) const = 0;

    /** Whether the text is usable as a ref or a path argument: no control characters, no leading '-' for a ref */
    static bool IsSafeRef( const CORE::CString& ref );
    static bool IsHexId( const CORE::CString& text );
    /** Whether the path (in a tree) has no control characters, backslash, or segment that climbs out of the tree or is ".git" */
    static bool IsSafePathText( const CORE::CString& path );

    const CGitSettings& GetSettings( void ) const;

    /** The text with the credentials taken out, for the messages that quote the backend */
    CORE::CString Scrub( const std::string& text ) const;

    protected:

    /** The folder of the bare clone of a remote: a folder per remote (its name and a hash of its URL) below the cache folder */
    CORE::CString MakeCloneFolder( void ) const;

    /** The credentials of the remote: the settings, else the environment variables the settings name */
    void ResolveCredentials( CORE::CString& user, CORE::CString& secret ) const;

    CGitRepository( const CGitRepository& src );                /**< not implemented */
    CGitRepository& operator=( const CGitRepository& src );     /**< not implemented */

    CGitSettings m_settings;
    CORE::CString m_gitDir;
    CORE::CString m_authority;          /**< scheme and host of a web remote, which the credential header is scoped to */
};

typedef CORE::CTSharedPtr< CGitRepository, MT::CMutex > CGitRepositoryPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITREPOSITORY_H ? */
