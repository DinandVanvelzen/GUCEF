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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITBACKEND_H
#define GUCEF_VFSPLUGIN_GIT_CGITBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CIVFSREMOTEBACKEND_H
#include "gucefVFS_CIVfsRemoteBackend.h"
#define GUCEF_VFS_CIVFSREMOTEBACKEND_H
#endif /* GUCEF_VFS_CIVFSREMOTEBACKEND_H ? */

#include "vfspluginGIT_CGitRepository.h"
#include "vfspluginGIT_CGitBlockSource.h"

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

/** A change that is made through the archive and not committed yet: a file with new content, or a deleted file. Paths are those of the git tree (with the subdirectory) */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitPendingChange
{
    bool deleted;
    CORE::CString blobId;
    UInt64 size;
    bool executable;
    UInt64 timeUtcMs;
    SGitPendingChange( void ) : deleted( false ), size( 0 ), executable( false ), timeUtcMs( 0 ) {}
};
typedef std::map< std::string, SGitPendingChange > TGitPendingMap;

/**
 *  The tree of one commit of a repository as the remote place of the generic remote archive layer of gucefVFS.
 *
 *  Stat() and List() read the tree objects of the commit (git ls-tree), OpenBlockSource() gives the bytes of a blob
 *  (CGitBlockSource). The revision of a file is the object id of its blob, of a directory the object id of its tree: a file that
 *  did not change between two commits has the same revision in both, so the block cache keeps what it holds of it when the
 *  archive moves to another commit. The tree of a commit never changes: what the layer keeps of it stays right until the
 *  archive moves to another commit (SetCommit()).
 *
 *  Every branch and tag is a version of the tree. They are reachable below the reserved directory ".versions" as
 *  ".versions/<name>/...", where the name of a ref is written with '~' for each '/' ('~' cannot be part of a ref name):
 *  ".versions/feature~x/src/a.cpp". A commit id, full or abbreviated, is a name too. The directory ".versions" lists the
 *  branches and the tags; it is part of the listing of the root only when 'listVersionsDirectory' is set.
 *
 *  Git has no modification time of a file: the time of the commit is given for every file. Submodules are not part of the tree.
 *
 *  Threads: every call can be made from several threads at once. A call on the working view takes the commit that is served
 *  and the uncommitted changes that concern its path in one step under the lock (SMapped), and answers from that pair only:
 *  a commit that completes (CompleteCommit()) while the call runs moves the commit and drops the changes it holds at once,
 *  and the call still answers as the archive was before that step, never with the old commit without the changes.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitBackend : public VFS::CIVfsRemoteBackend
{
    public:

    static const CORE::CString VersionsDirectoryName;       /**< ".versions" */

    CGitBackend( const CGitRepositoryPtr& repository, const TGitShutdownFlagPtr& shutdown );
    virtual ~CGitBackend() GUCEF_VIRTUAL_OVERRIDE;

    /** The commit that the archive serves now, and the time of that commit */
    void SetCommit( const CORE::CString& commitId );
    CORE::CString GetCommit( void ) const;

    /** Whether the file is executable in the commit served now; false for what is not a file of it */
    bool IsExecutable( const CORE::CString& path ) const;

    /** The commit that a name below ".versions" stands for */
    bool ResolveVersionName( const CORE::CString& name, CORE::CString& commitId ) const;

    const CGitRepositoryPtr& GetRepository( void ) const;

    // ---- the working view: the changes that are not committed yet are part of what Stat(), List() and OpenBlockSource() give ----

    /** The path in the git tree of a path of the archive */
    CORE::CString ToGitPath( const CORE::CString& path ) const;

    /** Sets the change of a path of the archive; 'previous' tells what was there before so that it can be put back with RestorePending() */
    void SetPending( const CORE::CString& path, const SGitPendingChange& change, bool& hadPrevious, SGitPendingChange& previous );
    void RestorePending( const CORE::CString& path, bool hadPrevious, const SGitPendingChange& previous );

    /** A copy of the changes, keyed by git path */
    void SnapshotPending( TGitPendingMap& pending ) const;
    bool HasPending( void ) const;

    /** The archive serves the commit from now on; the changes of the snapshot are in it and are dropped unless changed again since */
    void CompleteCommit( const CORE::CString& commitId, const TGitPendingMap& snapshot );

    // CIVfsRemoteBackend
    virtual bool IsLinkUp( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetPlaceDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CVfsCallResult Stat( const CORE::CString& path, VFS::CVfsRemoteEntry& entry ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CVfsCallResult List( const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CIVfsBlockSourcePtr OpenBlockSource( const CORE::CString& path, const CORE::CString& revision, VFS::CVfsCallResult& result ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void InvalidateMetadata( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void InvalidateMetadata( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    UInt64 GetStatCallCount( void ) const;
    UInt64 GetListCallCount( void ) const;
    UInt64 GetSourceOpenCount( void ) const;

    private:

    CGitBackend( const CGitBackend& src );                  /**< not implemented */
    CGitBackend& operator=( const CGitBackend& src );       /**< not implemented */

    enum EKind
    {
        KIND_TREE = 0       ,   /**< a path in the tree of a commit */
        KIND_VERSIONS_ROOT  ,   /**< ".versions" */
        KIND_VERSION_ROOT   ,   /**< ".versions/<name>": the root of the tree of the commit of the name */
    };

    struct SMapped
    {
        EKind kind;
        CORE::CString commitId;
        CORE::CString gitPath;      /**< in the tree of the commit, with the subdirectory */
        bool workingView;           /**< the tree that is served: the uncommitted changes are part of it */
        TGitPendingMap pending;     /**< of the working view: the changes at and below 'gitPath', taken with 'commitId' in one step */
        UInt64 generation;          /**< of the working view: the generation of the changes at that step */
        SMapped( void ) : kind( KIND_TREE ), workingView( false ), pending(), generation( 0 ) {}
    };

    bool IsShutdown( void ) const;
    VFS::CVfsCallResult MapPath( const CORE::CString& path, SMapped& mapped, bool& found ) const;
    CORE::CString MakeGitPath( const CORE::CString& subPath ) const;
    void FillEntry( const SGitTreeEntry& source, const CORE::CString& commitId, VFS::CVfsRemoteEntry& entry ) const;
    UInt64 GetTimeOfCommit( const CORE::CString& commitId ) const;
    void NoteExecutable( const CORE::CString& commitId, const CORE::CString& gitPath, bool executable ) const;
    /** What the uncommitted changes say about the path: 'handled' when they are the answer; 'dirSuffix' makes the revision of a directory differ when changes lie below it */
    VFS::CVfsCallResult OverlayStat( const SMapped& mapped, VFS::CVfsRemoteEntry& entry, bool& handled, CORE::CString& dirSuffix ) const;
    void OverlayList( const SMapped& mapped, const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists ) const;
    static bool FindPending( const TGitPendingMap& pending, const CORE::CString& gitPath, SGitPendingChange& change );
    bool DirHasLiveFiles( const SMapped& mapped, const CORE::CString& gitPath, UInt32 depth ) const;
    static CORE::CString NameToRef( const CORE::CString& name );
    static CORE::CString RefToName( const CORE::CString& ref );

    CGitRepositoryPtr m_repository;
    TGitShutdownFlagPtr m_shutdown;
    mutable MT::CMutex m_lock;
    CORE::CString m_commitId;
    TGitPendingMap m_pending;
    UInt64 m_pendingGeneration;
    mutable std::map< std::string, UInt64 > m_commitTimes;
    mutable std::map< std::string, std::string > m_versionNames;        /**< name -> commit */
    mutable std::map< std::string, bool > m_executables;                /**< commit + path -> executable bit */
    MT::CTAtomic< UInt64 > m_statCalls;
    MT::CTAtomic< UInt64 > m_listCalls;
    MT::CTAtomic< UInt64 > m_openCalls;
};

typedef CORE::CTSharedPtr< CGitBackend, MT::CMutex > CGitBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITBACKEND_H ? */
