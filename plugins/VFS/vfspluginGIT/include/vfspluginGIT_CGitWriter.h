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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITWRITER_H
#define GUCEF_VFSPLUGIN_GIT_CGITWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEARCHIVECORE_H
#include "gucefVFS_CVfsRemoteArchiveCore.h"
#define GUCEF_VFS_CVFSREMOTEARCHIVECORE_H
#endif /* GUCEF_VFS_CVFSREMOTEARCHIVECORE_H ? */

#include "vfspluginGIT_CGitBackend.h"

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

/** Why the last write failed */
enum EGitWriteFailure
{
    GITWRITE_NONE = 0       ,
    GITWRITE_NOT_WRITEABLE  ,   /**< the archive is read only, or the path is in the read only part (".versions") */
    GITWRITE_INVALID        ,   /**< the path or the operation is not possible in a git tree (a directory in the way, a file as parent, no such file) */
    GITWRITE_CONFLICT       ,   /**< the branch moved and another writer changed a file that this write changes: nothing was committed */
    GITWRITE_BRANCH_BUSY    ,   /**< the branch kept moving: the commit gave up after 'maxCommitRetries' tries, the write can be repeated */
    GITWRITE_PUSH_REJECTED  ,   /**< the remote has commits that the branch lacks and the changes could not be put on top of them */
    GITWRITE_PUSH_FAILED    ,   /**< the remote cannot be reached or does not accept the push */
    GITWRITE_FAILED
};

/**
 *  Turns the writes of a git archive into commits. A write stores its content as a blob right away (git hash-object) and becomes
 *  an uncommitted change in the working view of the backend, which Stat(), List() and reads of the archive already show. A
 *  commit takes the uncommitted changes, makes a commit on top of the branch with git plumbing and moves the branch with the
 *  expected old value, so that two writers on one branch cannot overwrite each other: the one that is second finds the branch
 *  moved, and when the files that it changes did not change meanwhile it puts its commit on top of the new tip and tries again.
 *  A file that did change gives GITWRITE_CONFLICT and nothing is committed. A push never forces: a commit that the remote does
 *  not accept is taken back, and the changes stay uncommitted (or, for a write of a single operation, are dropped).
 *
 *  'commitMode' says when a commit is made: "perWrite" (after every write, delete or move, or when 'commitBatchWindowMs' passed
 *  since the first uncommitted change), "onFlush" (when a written file is flushed or CommitPending() is called) or "onUnmount"
 *  (CommitPending() and unmount). What is uncommitted at unmount is committed then, in every mode.
 *
 *  Safe for several threads: one operation at a time. A write checks its target and changes the working view under one lock
 *  acquisition, so two writes without 'overwrite' to one new path cannot both succeed. RefreshView() moves the archive to
 *  another commit under that lock too, so no write or commit can come between the commit of what is pending and the move.
 *  Shutdown() stops the timer first (outside the lock), then commits under the lock and closes: a write that holds the lock
 *  at that moment is in the commit, a write after it fails.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitWriter
{
    public:

    CGitWriter( const CGitSettings& settings, const CGitRepositoryPtr& repository, const CGitBackendPtr& backend, const TGitShutdownFlagPtr& shutdown );
    ~CGitWriter();

    /** The core whose cached metadata is dropped after a change; reset by Shutdown() */
    void AttachCore( const VFS::CVfsRemoteArchiveCorePtr& core );

    /** Stores the buffer as the file. Without 'overwrite' a file that is there is left alone and false is given; 'offset' has to be 0 */
    bool StoreBuffer( const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt64 offset, bool overwrite );

    /**
     *  Makes the content of the file on disk the content of the file of the archive (what a written file handle does when flushed and closed).
     *  Without 'overwrite' a file that is there is left alone and false is given
     */
    bool PublishFile( const CORE::CString& path, const CORE::CString& tempFile, bool fromFlush, bool overwrite = true );

    bool DeleteFile( const CORE::CString& path );
    bool MoveFile( const CORE::CString& oldPath, const CORE::CString& newPath, bool overwrite );

    /** Commits the uncommitted changes now; true also when there are none */
    bool CommitPending( void );

    /**
     *  What a refresh of a writeable archive does, under the lock of the writes: commits what is uncommitted, fetches, and serves the
     *  commit that the branch is at now (the ref of the mount while the branch does not exist yet). 'previous' and 'current' are the
     *  commits before and after, 'followed' is what was resolved (the branch, else the ref). False with 'failure' when a step failed
     */
    bool RefreshView( const CORE::CString& ref, CORE::CString& previous, CORE::CString& current, CORE::CString& followed, CORE::CString& failure );

    /** A new file in the folder for files that are being written: its path */
    CORE::CString MakeStagingFile( void ) const;

    /** Commits what is uncommitted (in every mode), stops the timer and lets go of the core. Later writes fail */
    void Shutdown( void );

    bool HasPending( void ) const;
    bool IsCommitOnFlush( void ) const { return m_settings.commitMode == CGitSettings::CommitModeOnFlush; }
    UInt64 GetCommitCount( void ) const;
    EGitWriteFailure GetLastFailureKind( void ) const;
    CORE::CString GetLastFailure( void ) const;
    const CORE::CString& GetBranch( void ) const;

    /** The commit message for the changes with the template of the settings */
    static CORE::CString BuildMessage( const CORE::CString& messageTemplate, const CORE::CString& action, const TGitPendingMap& changes );

    /** Called by the timer of the batching window */
    void OnTimerTick( void );

    private:

    CGitWriter( const CGitWriter& src );                /**< not implemented */
    CGitWriter& operator=( const CGitWriter& src );     /**< not implemented */

    class CTimer;

    bool Fail( EGitWriteFailure kind, const CORE::CString& reason );
    bool CheckTarget( const CORE::CString& path, bool overwrite, bool& exists );
    bool ApplyChange( const CORE::CString& path, const SGitPendingChange& change, const char* action, bool& hadPrevious, SGitPendingChange& previous );
    bool AfterChange( void );
    bool CommitLocked( void );
    void DropCache( void );
    bool IsShutdown( void ) const;

    CGitSettings m_settings;
    CGitRepositoryPtr m_repository;
    CGitBackendPtr m_backend;
    TGitShutdownFlagPtr m_shutdown;
    VFS::CVfsRemoteArchiveCorePtr m_core;
    mutable MT::CMutex m_lock;
    CORE::CString m_action;
    UInt64 m_firstPendingTick;
    UInt64 m_commitCount;
    EGitWriteFailure m_lastKind;
    CORE::CString m_lastFailure;
    bool m_closed;
    CTimer* m_timer;
};

typedef CORE::CTSharedPtr< CGitWriter, MT::CMutex > CGitWriterPtr;

/**
 *  The file handle of a file that is opened for writing: the bytes go to a file in the staging folder and become the content of the
 *  file of the archive when the handle is flushed and when it ends.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitWriteAccess : public CORE::CFileAccess
{
    public:

    /** Without 'overwrite' the first publish fails when the file exists by then; the publishes after a successful one replace the content it gave */
    CGitWriteAccess( const CGitWriterPtr& writer, const CORE::CString& archivePath, const CORE::CString& stagingFile, bool overwrite = true );
    virtual ~CGitWriteAccess() GUCEF_VIRTUAL_OVERRIDE;

    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGitWriteAccess( const CGitWriteAccess& src );              /**< not implemented */
    CGitWriteAccess& operator=( const CGitWriteAccess& src );   /**< not implemented */

    CGitWriterPtr m_writer;
    CORE::CString m_archivePath;
    CORE::CString m_stagingFile;
    bool m_published;
    bool m_overwrite;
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

#endif /* GUCEF_VFSPLUGIN_GIT_CGITWRITER_H ? */
