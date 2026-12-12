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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H
#define GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEARCHIVE_H
#include "gucefVFS_CVfsRemoteArchive.h"
#define GUCEF_VFS_CVFSREMOTEARCHIVE_H
#endif /* GUCEF_VFS_CVFSREMOTEARCHIVE_H ? */

#ifndef GUCEF_VFS_CVFSFETCHSCHEDULER_H
#include "gucefVFS_CVfsFetchScheduler.h"
#define GUCEF_VFS_CVFSFETCHSCHEDULER_H
#endif /* GUCEF_VFS_CVFSFETCHSCHEDULER_H ? */

#include "vfspluginGIT_CGitSettings.h"
#include "vfspluginGIT_CGitBackend.h"
#include "vfspluginGIT_CGitWriter.h"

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

/** A version of the tree: a branch, a tag or a commit of the history */
struct GUCEF_VFSPLUGIN_GIT_EXPORT_CPP SGitVersion
{
    enum EKind
    {
        KIND_BRANCH = 0 ,
        KIND_TAG        ,
        KIND_COMMIT         /**< a commit of the history of the commit that is served */
    };

    CORE::CString name;         /**< the name for a path below ".versions": the ref with '~' for '/', the full commit id for a commit */
    CORE::CString commit;
    CORE::CString subject;      /**< the first line of the message, for a commit */
    UInt64 timeUtcMs;           /**< of the commit */
    EKind kind;
    SGitVersion( void ) : timeUtcMs( 0 ), kind( KIND_COMMIT ) {}
};
typedef std::vector< SGitVersion > TGitVersionVector;

/**
 *  A Git repository, local or remote, as a read only VFS archive: archive type "git". The tree of the commit that a branch, a tag or
 *  a commit id names is the file tree; the content of a file is read from the repository when it is read.
 *
 *  The archive is a VFS::CVfsRemoteArchive over CGitBackend, so the generic remote archive layer of gucefVFS gives the answers of the
 *  archive interface, the rule of a thread that must not wait, background fetches and their events, the persistent block cache,
 *  pins and the statistics. Settings: CGitSettings and the README of the plugin.
 *
 *  Versions: every branch and tag is a version, reachable at ".versions/<name>/..." next to the tree that is served, and
 *  ListVersions() lists them with the history of the commit that is served. SwitchVersion() moves the archive itself to another
 *  ref. Refresh() fetches a remote and moves to the new commit of the ref that is served when that ref is a branch or a tag
 *  that moved.
 *
 *  Writing is opt in ('writeable' of the settings): a write becomes a commit on the branch 'branch' (CGitWriter, see the README). Without it,
 *  or when the ref is a tag or a commit id, IsWriteable() is false and every write call fails.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitArchive : public VFS::CVfsRemoteArchive
{
    public:

    CGitArchive( void );
    virtual ~CGitArchive() GUCEF_VIRTUAL_OVERRIDE;

    /** Mounts from the archive specific settings (CGitSettings) */
    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    /** Not supported: a git archive is made from the repository of its settings, not from a resource. Always false */
    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE;

    /** The typed form of mounting; the reason of a failure is in GetLastLoadFailureReason() */
    bool LoadArchive( const CGitSettings& settings, const CORE::CString& archiveName );

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A file that is opened for writing gets its content from the bytes written, when it is flushed and closed; only "wb" (or "w") with 'overwrite' for a file that is there */
    virtual VFS::TBasicVfsResourcePtr GetFile( const VFS::CString& file     ,
                                               const char* mode = "rb"      ,
                                               const UInt32 memLoadSize = 0 ,
                                               const bool overwrite = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StoreAsFile( const CORE::CString& filepath    ,
                              const CORE::CDynamicBuffer& data ,
                              const CORE::UInt64 offset        ,
                              const bool overwrite             ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DeleteFile( const VFS::CString& filePath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MoveFile( const VFS::CString& oldFilePath ,
                           const VFS::CString& newFilePath ,
                           const bool overwrite            ) GUCEF_VIRTUAL_OVERRIDE;

    /** Commits the changes that are not committed yet (modes "onFlush" and "onUnmount", or a batching window); true also when there are none. The reason of a failure is in GetLastWriteFailure() */
    bool CommitPending( void );

    /** Why the last write, delete, move or commit failed; the kind is GITWRITE_NONE after a success */
    CORE::CString GetLastWriteFailure( void ) const;
    EGitWriteFailure GetLastWriteFailureKind( void ) const;
    CGitWriterPtr GetWriter( void ) const;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The metadata of the layer with the executable bit of the file */
    virtual bool GetFileMetaData( const VFS::CString& filePath      ,
                                  CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Refresh( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::TRefreshResult RefreshWithResult( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The branches and tags, and the newest 'maxVersions' commits of the history of the commit that is served */
    bool ListVersions( TGitVersionVector& versions, CORE::CString& failure ) const;

    /**
     *  Moves the archive to the commit that the ref (branch, tag or commit id) names: what the layer knows of the old tree is dropped, files that are
     *  open and read on keep reading their own blob, a file that is not in the new tree fails as changed. Blocks like Refresh().
     */
    bool SwitchVersion( const CORE::CString& ref, CORE::CString& failure );

    /** The commit that is served, empty when not loaded */
    CORE::CString GetCommit( void ) const;
    /** The ref that is followed by Refresh() */
    CORE::CString GetRef( void ) const;

    const CGitSettings& GetSettings( void ) const;
    CGitBackendPtr GetBackend( void ) const;
    CGitRepositoryPtr GetRepository( void ) const;
    /** The scheduler of the background fetches, empty when not loaded. The core of the archive holds it too: it outlives the unload while a file is open */
    VFS::CVfsFetchSchedulerPtr GetFetchScheduler( void ) const;
    VFS::CVfsBlockCachePtr GetBlockCache( void ) const;

    static const CORE::CString ArchiveTypeName;     /**< "git" */

    private:

    CGitArchive( const CGitArchive& src );              /**< not implemented */
    CGitArchive& operator=( const CGitArchive& src );   /**< not implemented */

    static bool PrepareWrite( CGitRepository& repository, CGitSettings& settings, CORE::CString& failure );
    static bool CheckWriteTarget( CGitRepository& repository, CGitSettings& settings, CORE::CString& failure );
    void SetLastFailure( const CORE::CString& reason );

    CGitSettings m_settings;
    CGitRepositoryPtr m_repository;
    CGitBackendPtr m_backend;
    CGitWriterPtr m_writer;
    TGitShutdownFlagPtr m_shutdown;
    VFS::CVfsFetchSchedulerPtr m_scheduler;
    mutable MT::CMutex m_lock;
    MT::CMutex m_refreshLock;
    CORE::CString m_followedRef;
    CORE::CString m_lastFailure;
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

#endif /* GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H ? */
