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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The thread of the batching window: asks the writer now and then whether the window has passed */
class CGitWriter::CTimer : public MT::CActiveObject
{
    public:

    explicit CTimer( CGitWriter& writer ) : MT::CActiveObject(), m_writer( writer ) {}
    virtual ~CTimer() GUCEF_VIRTUAL_OVERRIDE { Deactivate( false, true ); }
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return this; }

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        MT::ThreadDelay( 10 );
        m_writer.OnTimerTick();
        return false;
    }

    private:

    CGitWriter& m_writer;
};

namespace {

const char* VersionsDirectory = ".versions";

CORE::CString
ParentOf( const CORE::CString& path )
{GUCEF_TRACE;

    const std::string text = path.C_String();
    const size_t slash = text.rfind( '/' );
    return std::string::npos == slash ? CORE::CString() : CORE::CString( text.substr( 0, slash ).c_str() );
}

bool
IsInVersions( const CORE::CString& path )
{GUCEF_TRACE;

    const std::string text = path.C_String();
    const std::string reserved = VersionsDirectory;
    return text == reserved || 0 == text.compare( 0, reserved.size() + 1, reserved + "/" );
}

UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitWriter::CGitWriter( const CGitSettings& settings, const CGitRepositoryPtr& repository, const CGitBackendPtr& backend, const TGitShutdownFlagPtr& shutdown )
    : m_settings( settings )
    , m_repository( repository )
    , m_backend( backend )
    , m_shutdown( shutdown )
    , m_core()
    , m_lock()
    , m_action()
    , m_firstPendingTick( 0 )
    , m_commitCount( 0 )
    , m_lastKind( GITWRITE_NONE )
    , m_lastFailure()
    , m_closed( false )
    , m_timer( GUCEF_NULL )
{GUCEF_TRACE;

    if ( m_settings.commitMode == CGitSettings::CommitModePerWrite && m_settings.commitBatchWindowMs > 0 )
    {
        m_timer = GUCEF_NEW CTimer( *this );
        m_timer->Activate();
    }
}

/*-------------------------------------------------------------------------*/

CGitWriter::~CGitWriter()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CGitWriter::AttachCore( const VFS::CVfsRemoteArchiveCorePtr& core )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    m_core = core;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::IsShutdown( void ) const
{GUCEF_TRACE;

    return m_closed || ( !m_shutdown.IsNULL() && 0 != m_shutdown->Load() );
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::Fail( EGitWriteFailure kind, const CORE::CString& reason )
{GUCEF_TRACE;

    // also called on paths that do not hold the lock yet (StoreBuffer() before its check); the lock is recursive
    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    m_lastKind = kind;
    m_lastFailure = reason;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitWriter: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGitWriter::DropCache( void )
{GUCEF_TRACE;

    if ( !m_core.IsNULL() )
        m_core->InvalidateMetadata();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGitWriter::GetBranch( void ) const
{GUCEF_TRACE;

    return m_settings.branch;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::HasPending( void ) const
{GUCEF_TRACE;

    return m_backend->HasPending();
}

/*-------------------------------------------------------------------------*/

UInt64
CGitWriter::GetCommitCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    return m_commitCount;
}

/*-------------------------------------------------------------------------*/

EGitWriteFailure
CGitWriter::GetLastFailureKind( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    return m_lastKind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitWriter::GetLastFailure( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    return m_lastFailure;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitWriter::MakeStagingFile( void ) const
{GUCEF_TRACE;

    static MT::CTAtomic< UInt32 > counter( 0 );
    const CORE::CString folder = CORE::CombinePath( m_repository->GetGitDir(), "gucef-vfs-staging" );
    CORE::CreateDirs( folder );
    const UInt32 n = ++counter;
    return CORE::CombinePath( folder, ( CORE::ToString( (UInt64) MT::PrecisionTickCount() ).STL_String() + "-" + CORE::ToString( n ).STL_String() + ".tmp" ).c_str() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitWriter::BuildMessage( const CORE::CString& messageTemplate, const CORE::CString& action, const TGitPendingMap& changes )
{GUCEF_TRACE;

    std::string paths;
    std::string first;
    UInt32 shown = 0;
    for ( TGitPendingMap::const_iterator i = changes.begin(); i != changes.end(); ++i )
    {
        if ( first.empty() )
            first = i->first;
        if ( shown < 8 )
        {
            if ( !paths.empty() )
                paths += ", ";
            paths += i->first;
            ++shown;
        }
    }
    if ( changes.size() > shown )
        paths += " (+" + CORE::ToString( (UInt32) ( changes.size() - shown ) ).STL_String() + " more)";

    std::string text = messageTemplate.IsNULLOrEmpty() ? CGitSettings::DefaultCommitMessageTemplate : messageTemplate.C_String();
    const std::string count = CORE::ToString( (UInt32) changes.size() ).STL_String();
    struct SReplacement { const char* key; std::string value; };
    const SReplacement replacements[] = { { "{action}", action.C_String() }, { "{paths}", paths }, { "{count}", count }, { "{path}", first } };
    for ( size_t r = 0; r < sizeof( replacements ) / sizeof( replacements[ 0 ] ); ++r )
    {
        const std::string key = replacements[ r ].key;
        size_t at = 0;
        while ( std::string::npos != ( at = text.find( key, at ) ) )
        {
            text.replace( at, key.size(), replacements[ r ].value );
            at += replacements[ r ].value.size();
        }
    }
    return text.c_str();
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::CheckTarget( const CORE::CString& path, bool overwrite, bool& exists )
{GUCEF_TRACE;

    exists = false;
    if ( IsShutdown() )
        return Fail( GITWRITE_NOT_WRITEABLE, "the git archive is unloaded" );
    if ( path.IsNULLOrEmpty() || IsInVersions( path ) )
        return Fail( GITWRITE_NOT_WRITEABLE, "\"" + path + "\" is not a place that can be written: the versions are read only" );
    if ( !CGitRepository::IsSafePathText( m_backend->ToGitPath( path ) ) || std::string::npos != std::string( path.C_String() ).find( "//" ) )
        return Fail( GITWRITE_INVALID, "\"" + path + "\" cannot be a path in a git tree" );

    VFS::CVfsRemoteEntry entry;
    VFS::CVfsCallResult result = m_backend->Stat( path, entry );
    if ( !result.IsSuccess() )
        return Fail( GITWRITE_FAILED, "\"" + path + "\" cannot be looked up: " + result.message );
    if ( entry.exists && entry.isDirectory )
        return Fail( GITWRITE_INVALID, "\"" + path + "\" is a directory" );
    exists = entry.exists;
    if ( exists && !overwrite )
        return Fail( GITWRITE_INVALID, "\"" + path + "\" exists and is not to be overwritten" );

    // a file in the way of the directories that the path needs
    CORE::CString parent = ParentOf( path );
    while ( !parent.IsNULLOrEmpty() )
    {
        VFS::CVfsRemoteEntry parentEntry;
        if ( m_backend->Stat( parent, parentEntry ).IsSuccess() && parentEntry.exists && !parentEntry.isDirectory )
            return Fail( GITWRITE_INVALID, "\"" + parent + "\" is a file and cannot hold \"" + path + "\"" );
        parent = ParentOf( parent );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::ApplyChange( const CORE::CString& path, const SGitPendingChange& change, const char* action, bool& hadPrevious, SGitPendingChange& previous )
{GUCEF_TRACE;

    m_backend->SetPending( path, change, hadPrevious, previous );
    if ( m_action.IsNULLOrEmpty() )
        m_action = action;
    else
    if ( m_action != action )
        m_action = "mixed";
    if ( 0 == m_firstPendingTick )
        m_firstPendingTick = MT::PrecisionTickCount();
    DropCache();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::AfterChange( void )
{GUCEF_TRACE;

    if ( m_settings.commitMode != CGitSettings::CommitModePerWrite )
        return true;
    if ( m_settings.commitBatchWindowMs > 0 )
        return true;    // the timer commits when the window has passed
    return CommitLocked();
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::PublishFile( const CORE::CString& path, const CORE::CString& tempFile, bool fromFlush, bool overwrite )
{GUCEF_TRACE;

    // the check and the change under one lock: another write cannot make the file in between
    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    bool exists = false;
    if ( !CheckTarget( path, overwrite, exists ) )
        return false;

    CORE::CString blobId;
    CORE::CString failure;
    if ( !m_repository->WriteBlob( tempFile, blobId, failure ) )
        return Fail( GITWRITE_FAILED, "\"" + path + "\" cannot be stored: " + failure );
    const UInt64 size = CORE::FileSize( tempFile );

    VFS::CVfsRemoteEntry current;
    if ( exists && m_backend->Stat( path, current ).IsSuccess() && current.exists && !current.isDirectory && current.revision == blobId )
        return true;        // the content is the content that is there

    SGitPendingChange change;
    change.blobId = blobId;
    change.size = size;
    change.executable = exists && m_backend->IsExecutable( path );
    change.timeUtcMs = NowUtcMs();
    bool hadPrevious = false;
    SGitPendingChange previous;
    ApplyChange( path, change, "store", hadPrevious, previous );
    if ( !AfterChange() )
    {
        m_backend->RestorePending( path, hadPrevious, previous );
        DropCache();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::StoreBuffer( const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt64 offset, bool overwrite )
{GUCEF_TRACE;

    if ( 0 != offset )
        return Fail( GITWRITE_INVALID, "a git archive cannot write at an offset into a file" );

    {
        MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        bool exists = false;
        if ( !CheckTarget( path, overwrite, exists ) )
            return false;
    }

    const CORE::CString staging = MakeStagingFile();
    {
        CORE::CFileAccess file( staging, "wb" );
        if ( !file.Opened() )
            return Fail( GITWRITE_FAILED, "the staging file of \"" + path + "\" cannot be made" );
        if ( data.GetDataSize() > 0 && file.Write( data.GetConstBufferPtr(), 1, data.GetDataSize() ) != data.GetDataSize() )
        {
            file.Close();
            CORE::DeleteFile( staging );
            return Fail( GITWRITE_FAILED, "the staging file of \"" + path + "\" cannot be written" );
        }
        file.Close();
    }
    // checked again with the same 'overwrite' where the change is made: a file made by another write since the check above is left alone
    const bool stored = PublishFile( path, staging, false, overwrite );
    CORE::DeleteFile( staging );
    return stored;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::DeleteFile( const CORE::CString& path )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( IsShutdown() )
        return Fail( GITWRITE_NOT_WRITEABLE, "the git archive is unloaded" );
    if ( path.IsNULLOrEmpty() || IsInVersions( path ) )
        return Fail( GITWRITE_NOT_WRITEABLE, "\"" + path + "\" is not a place that can be written: the versions are read only" );

    VFS::CVfsRemoteEntry entry;
    VFS::CVfsCallResult result = m_backend->Stat( path, entry );
    if ( !result.IsSuccess() )
        return Fail( GITWRITE_FAILED, "\"" + path + "\" cannot be looked up: " + result.message );
    if ( !entry.exists )
        return true;
    if ( entry.isDirectory )
        return Fail( GITWRITE_INVALID, "\"" + path + "\" is a directory: only files can be deleted" );

    SGitPendingChange change;
    change.deleted = true;
    change.timeUtcMs = NowUtcMs();
    bool hadPrevious = false;
    SGitPendingChange previous;
    ApplyChange( path, change, "delete", hadPrevious, previous );
    if ( !AfterChange() )
    {
        m_backend->RestorePending( path, hadPrevious, previous );
        DropCache();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::MoveFile( const CORE::CString& oldPath, const CORE::CString& newPath, bool overwrite )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    bool targetExists = false;
    if ( !CheckTarget( newPath, overwrite, targetExists ) )
        return false;
    if ( oldPath.IsNULLOrEmpty() || IsInVersions( oldPath ) )
        return Fail( GITWRITE_NOT_WRITEABLE, "\"" + oldPath + "\" is not a place that can be written: the versions are read only" );
    if ( oldPath == newPath )
        return true;

    VFS::CVfsRemoteEntry source;
    VFS::CVfsCallResult result = m_backend->Stat( oldPath, source );
    if ( !result.IsSuccess() )
        return Fail( GITWRITE_FAILED, "\"" + oldPath + "\" cannot be looked up: " + result.message );
    if ( !source.exists || source.isDirectory )
        return Fail( GITWRITE_INVALID, "\"" + oldPath + "\" is not a file that can be moved" );

    const bool executable = m_backend->IsExecutable( oldPath );
    const UInt64 now = NowUtcMs();
    SGitPendingChange target;
    target.blobId = source.revision;
    target.size = source.size;
    target.executable = executable;
    target.timeUtcMs = now;
    SGitPendingChange removed;
    removed.deleted = true;
    removed.timeUtcMs = now;

    bool hadOld = false, hadNew = false;
    SGitPendingChange previousOld, previousNew;
    ApplyChange( newPath, target, "move", hadNew, previousNew );
    ApplyChange( oldPath, removed, "move", hadOld, previousOld );
    if ( !AfterChange() )
    {
        m_backend->RestorePending( oldPath, hadOld, previousOld );
        m_backend->RestorePending( newPath, hadNew, previousNew );
        DropCache();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::CommitPending( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    return CommitLocked();
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::RefreshView( const CORE::CString& ref, CORE::CString& previous, CORE::CString& current, CORE::CString& followed, CORE::CString& failure )
{GUCEF_TRACE;

    previous.Clear();
    current.Clear();
    followed.Clear();
    failure.Clear();

    // no write and no commit between the commit of what is pending and the move to the new commit: a write made against the old
    // commit would otherwise be committed on top of a commit that it was never compared with
    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( !CommitLocked() )
    {
        failure = m_lastFailure;
        return false;
    }
    if ( !m_repository->Fetch( failure ) )
        return false;

    CORE::CString tip;
    bool tipExists = false;
    if ( !m_repository->GetBranchTip( m_settings.branch, tip, tipExists, failure ) )
        return false;
    if ( tipExists )
    {
        current = tip;
        followed = m_settings.branch;
    }
    else
    {
        if ( !m_repository->ResolveCommit( ref, current, failure ) )
            return false;
        followed = ref;
    }
    previous = m_backend->GetCommit();
    if ( current != previous )
    {
        m_backend->SetCommit( current );
        DropCache();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGitWriter::OnTimerTick( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( 0 == m_firstPendingTick || m_closed )
        return;
    if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_firstPendingTick ) >= (Float64) m_settings.commitBatchWindowMs )
    {
        if ( !CommitLocked() )
        {
            // the changes stay uncommitted; the next window tries again
            m_firstPendingTick = MT::PrecisionTickCount();
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGitWriter::Shutdown( void )
{GUCEF_TRACE;

    // the timer thread takes the lock: it is stopped before this thread holds it
    CTimer* timer = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        timer = m_timer;
        m_timer = GUCEF_NULL;
    }
    if ( GUCEF_NULL != timer )
    {
        timer->Deactivate( false, true );
        GUCEF_DELETE timer;
    }

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( m_closed )
        return;
    if ( m_backend->HasPending() )
    {
        if ( !CommitLocked() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitWriter: The uncommitted changes of the unloaded archive are lost: " << m_lastFailure );
    }
    m_closed = true;
    m_core.Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CGitWriter::CommitLocked( void )
{GUCEF_TRACE;

    if ( m_closed )
        return Fail( GITWRITE_NOT_WRITEABLE, "the git archive is unloaded" );
    TGitPendingMap snapshot;
    m_backend->SnapshotPending( snapshot );
    if ( snapshot.empty() )
    {
        m_firstPendingTick = 0;
        m_action.Clear();
        return true;
    }

    TGitChangeVector changes;
    for ( TGitPendingMap::const_iterator i = snapshot.begin(); i != snapshot.end(); ++i )
    {
        SGitChange change;
        change.path = i->first.c_str();
        change.deleted = i->second.deleted;
        change.blobId = i->second.blobId;
        change.executable = i->second.executable;
        changes.push_back( change );
    }
    SGitSignature author;
    author.name = m_settings.GetAuthorName();
    author.email = m_settings.GetAuthorEmail();
    const CORE::CString message = BuildMessage( m_settings.commitMessageTemplate, m_action.IsNULLOrEmpty() ? CORE::CString( "store" ) : m_action, snapshot );
    const CORE::CString& branch = m_settings.branch;

    CORE::CString failure;
    for ( UInt32 attempt = 1; attempt <= m_settings.maxCommitRetries; ++attempt )
    {
        if ( IsShutdown() && !m_closed )
            return Fail( GITWRITE_NOT_WRITEABLE, "the git archive is unloaded" );

        if ( m_settings.pushOnCommit && m_repository->IsRemote() )
        {
            // the branch that is pushed to starts from what the remote has now
            if ( !m_repository->Fetch( failure ) )
                return Fail( GITWRITE_PUSH_FAILED, "the remote cannot be fetched before the commit: " + failure );
        }

        CORE::CString tip;
        bool tipExists = false;
        if ( !m_repository->GetBranchTip( branch, tip, tipExists, failure ) )
            return Fail( GITWRITE_FAILED, "the branch cannot be looked up: " + failure );
        CORE::CString parent = m_backend->GetCommit();
        if ( tipExists && tip != parent )
        {
            // the branch moved since the changes were made: they go on top of the new tip unless that tip changed one of the files too
            for ( size_t i = 0; i < changes.size(); ++i )
            {
                SGitTreeEntry before, after;
                bool existedBefore = false, existsAfter = false;
                if ( !m_repository->StatPath( parent, changes[ i ].path, before, existedBefore, failure ) || !m_repository->StatPath( tip, changes[ i ].path, after, existsAfter, failure ) )
                    return Fail( GITWRITE_FAILED, "the branch cannot be compared: " + failure );
                const bool unchanged = existedBefore == existsAfter && ( !existedBefore || ( before.sha == after.sha && before.isDirectory == after.isDirectory ) );
                const bool sameResult = changes[ i ].deleted ? !existsAfter : ( existsAfter && !after.isDirectory && after.sha == changes[ i ].blobId );
                if ( !unchanged && !sameResult )
                    return Fail( GITWRITE_CONFLICT, "\"" + changes[ i ].path + "\" was changed on the branch \"" + branch + "\" by another writer (now at commit " + tip + "): the write is not committed" );
            }
            parent = tip;
        }

        CORE::CString newCommit;
        if ( !m_repository->CreateCommit( parent, changes, author, message, newCommit, failure ) )
            return Fail( GITWRITE_FAILED, "the commit cannot be made: " + failure );

        const CORE::CString expectedOld = tipExists ? tip : CORE::CString();
        const EGitRefResult moved = m_repository->UpdateBranch( branch, newCommit, expectedOld, failure );
        if ( GITREF_MOVED == moved )
        {
            // another writer was first: look again, after a short and varying wait
            MT::ThreadDelay( 2 + ( ( attempt * 7 + (UInt32) ( MT::PrecisionTickCount() % 13 ) ) % 25 ) );
            continue;
        }
        if ( GITREF_OK != moved )
            return Fail( GITWRITE_FAILED, "the branch cannot be moved to the commit: " + failure );

        if ( m_settings.pushOnCommit )
        {
            CORE::CString pushFailure;
            const EGitPushResult pushed = m_repository->PushBranch( branch, newCommit, pushFailure );
            if ( GITPUSH_OK != pushed )
            {
                // the commit is taken back: a branch is only ahead of its remote when that is how it was before
                CORE::CString undoFailure;
                m_repository->UpdateBranch( branch, tipExists ? tip : CORE::CString(), newCommit, undoFailure );
                if ( GITPUSH_REJECTED == pushed && m_repository->IsRemote() && attempt < m_settings.maxCommitRetries )
                    continue;
                return Fail( GITPUSH_REJECTED == pushed ? GITWRITE_PUSH_REJECTED : GITWRITE_PUSH_FAILED, "the commit is not pushed: " + pushFailure );
            }
        }

        m_backend->CompleteCommit( newCommit, snapshot );
        DropCache();
        ++m_commitCount;
        m_action.Clear();
        m_firstPendingTick = m_backend->HasPending() ? MT::PrecisionTickCount() : 0;
        m_lastKind = GITWRITE_NONE;
        m_lastFailure.Clear();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitWriter: Committed " << snapshot.size() << " change(s) as " << newCommit << " on branch \"" << branch << "\"" << ( m_settings.pushOnCommit ? ", pushed" : "" ) );
        return true;
    }
    return Fail( GITWRITE_BRANCH_BUSY, "the branch \"" + branch + "\" kept moving: the commit gave up after " + CORE::ToString( m_settings.maxCommitRetries ) + " tries, the write can be repeated" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WRITE ACCESS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitWriteAccess::CGitWriteAccess( const CGitWriterPtr& writer, const CORE::CString& archivePath, const CORE::CString& stagingFile, bool overwrite )
    : CORE::CFileAccess( stagingFile, "wb" )
    , m_writer( writer )
    , m_archivePath( archivePath )
    , m_stagingFile( stagingFile )
    , m_published( false )
    , m_overwrite( overwrite )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitWriteAccess::~CGitWriteAccess()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CGitWriteAccess::Flush( void )
{GUCEF_TRACE;

    CORE::CFileAccess::Flush();
    if ( Opened() && !m_writer.IsNULL() )
    {
        // after the first publish the file is the one this handle made
        if ( m_writer->PublishFile( m_archivePath, m_stagingFile, true, m_overwrite ) )
            m_overwrite = true;
        if ( m_writer->IsCommitOnFlush() )
            m_writer->CommitPending();
    }
}

/*-------------------------------------------------------------------------*/

void
CGitWriteAccess::Close( void )
{GUCEF_TRACE;

    const bool wasOpen = Opened();
    CORE::CFileAccess::Close();
    if ( wasOpen && !m_published && !m_writer.IsNULL() )
    {
        m_published = true;
        m_writer->PublishFile( m_archivePath, m_stagingFile, false, m_overwrite );
        CORE::DeleteFile( m_stagingFile );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
