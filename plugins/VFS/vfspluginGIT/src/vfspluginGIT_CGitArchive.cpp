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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

#ifndef GUCEF_VFS_CVFSREMOTESETTINGS_H
#include "gucefVFS_CVfsRemoteSettings.h"
#define GUCEF_VFS_CVFSREMOTESETTINGS_H
#endif /* GUCEF_VFS_CVFSREMOTESETTINGS_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEARCHIVECORE_H
#include "gucefVFS_CVfsRemoteArchiveCore.h"
#define GUCEF_VFS_CVFSREMOTEARCHIVECORE_H
#endif /* GUCEF_VFS_CVFSREMOTEARCHIVECORE_H ? */

#ifndef GUCEF_VFS_CVFSBLOCKCACHE_H
#include "gucefVFS_CVfsBlockCache.h"
#define GUCEF_VFS_CVFSBLOCKCACHE_H
#endif /* GUCEF_VFS_CVFSBLOCKCACHE_H ? */

#ifndef GUCEF_VFS_CVFSDIGESTHASHER_H
#include "gucefVFS_CVfsDigestHasher.h"
#define GUCEF_VFS_CVFSDIGESTHASHER_H
#endif /* GUCEF_VFS_CVFSDIGESTHASHER_H ? */

#include "vfspluginGIT_CGitArchive.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CGitArchive::ArchiveTypeName = "git";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitArchive::CGitArchive( void )
    : VFS::CVfsRemoteArchive()
    , m_settings()
    , m_repository()
    , m_backend()
    , m_shutdown()
    , m_scheduler()
    , m_lock()
    , m_refreshLock()
    , m_followedRef()
    , m_lastFailure()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitArchive::~CGitArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGitArchive::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::VFSPLUGIN::GIT::CGitArchive";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGitArchive::GetType( void ) const
{GUCEF_TRACE;

    return ArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CGitArchive::SetLastFailure( const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_lastFailure = reason;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastFailure;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    CGitSettings gitSettings;
    gitSettings.LoadFromArchiveSettings( settings );
    return LoadArchive( gitSettings, settings.GetArchiveName() );
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::LoadArchive( const VFS::CString& archiveName       ,
                          VFS::TBasicVfsResourcePtr vfsResource ,
                          const bool writeableRequest           )
{GUCEF_TRACE;

    SetLastFailure( "an archive of the type git is made from the repository of its settings, not from a resource" );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GitArchive: An archive of the type git is made from the repository of its settings: it cannot be loaded from a resource" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::LoadArchive( const CGitSettings& settings, const CORE::CString& archiveName )
{GUCEF_TRACE;

    UnloadArchive();

    CGitSettings gitSettings( settings );
    gitSettings.Normalize();

    // what is written goes on a branch: the one named, else the ref
    const bool writeRequested = gitSettings.writeable;
    if ( writeRequested && gitSettings.branch.IsNULLOrEmpty() )
        gitSettings.branch = gitSettings.ref;

    CORE::CString failure;
    CORE::CString commitId;
    CGitRepositoryPtr repository = CGitRepository::Create( gitSettings, failure );
    if ( repository.IsNULL() )
    {
        SetLastFailure( failure );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: Cannot mount \"" << archiveName << "\": " << failure );
        return false;
    }
    if ( writeRequested && !PrepareWrite( *repository, gitSettings, failure ) )
    {
        SetLastFailure( failure );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: Cannot mount \"" << archiveName << "\" for writing: " << failure );
        return false;
    }
    if ( !repository->Open( failure ) || ( writeRequested && !CheckWriteTarget( *repository, gitSettings, failure ) ) || !repository->ResolveCommit( gitSettings.ref, commitId, failure ) )
    {
        SetLastFailure( failure );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: Cannot mount \"" << archiveName << "\": " << failure );
        return false;
    }

    if ( !gitSettings.subdirectory.IsNULLOrEmpty() )
    {
        SGitTreeEntry root;
        bool exists = false;
        if ( !repository->StatPath( commitId, gitSettings.subdirectory, root, exists, failure ) || !exists || !root.isDirectory )
        {
            if ( failure.IsNULLOrEmpty() )
                failure = "the subdirectory \"" + gitSettings.subdirectory + "\" is not a directory of the tree of " + commitId;
            SetLastFailure( failure );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: Cannot mount \"" << archiveName << "\": " << failure );
            return false;
        }
    }

    TGitShutdownFlagPtr shutdown( GUCEF_NEW MT::CTAtomic< UInt32 >( 0 ) );
    CGitBackendPtr backend( GUCEF_NEW CGitBackend( repository, shutdown ) );
    backend->SetCommit( commitId );

    // the block cache: the folder of the settings (one cache for every archive that names the folder), else the default one of the VFS
    VFS::CVfsBlockCachePtr cache;
    if ( !gitSettings.blockCacheFolder.IsNULLOrEmpty() )
    {
        cache = VFS::CVfsGlobal::Instance()->AcquireBlockCache( gitSettings.blockCacheFolder, gitSettings.blockCacheMaxBytes,
                    0 == gitSettings.blockCacheBlockBytes ? VFS::CVfsBlockCache::DefaultBlockBytes : gitSettings.blockCacheBlockBytes );
        if ( cache.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: The block cache folder \"" << gitSettings.blockCacheFolder << "\" cannot be opened: \"" << archiveName << "\" is mounted without a block cache" );
    }
    else
    {
        cache = VFS::CVfsGlobal::Instance()->GetDefaultBlockCache();
    }

    // the name of the repository in the cache: what was mounted, kept short (the layer takes at most 256 bytes)
    CORE::CString identity = gitSettings.cacheIdentity;
    if ( identity.IsNULLOrEmpty() )
    {
        identity = "git:" + gitSettings.GetSafeRepository() + "|" + gitSettings.subdirectory;
        if ( VFS::CVfsRemotePath::GetByteCount( identity ) > 256 )
        {
            const VFS::CVfsDigest digest = VFS::CVfsDigestHasher::Compute( VFS::CVfsDigest::ALGORITHM_SHA256, identity.C_String(), identity.Length() );
            identity = "git:" + digest.value;
        }
    }

    VFS::CVfsRemoteSettings coreSettings;
    coreSettings.cacheIdentity = identity;
    coreSettings.metadataTtlMs = gitSettings.metadataTtlMs;
    coreSettings.maxMetadataEntries = gitSettings.maxCachedEntries;
    coreSettings.readAheadAfterBlocks = gitSettings.readAheadAfterBlocks;
    coreSettings.readAheadBlocks = gitSettings.readAheadBlocks;
    coreSettings.maxBlocksPerFetch = gitSettings.maxBlocksPerFetch;
    coreSettings.verifyCompleteFiles = false;           // git ids are not digests of the content of the file: the repository verifies its objects
    coreSettings.refetchPinned = gitSettings.refetchPinned;
    coreSettings.offlineListings = gitSettings.offlineListings;

    VFS::CVfsFetchSchedulerPtr scheduler( GUCEF_NEW VFS::CVfsFetchScheduler( gitSettings.fetchThreadPool ) );
    scheduler->SetMaxRunning( gitSettings.maxBackgroundFetches );
    scheduler->SetMaxQueued( gitSettings.maxQueuedFetches );

    VFS::CVfsRemoteArchiveCorePtr core = VFS::CVfsRemoteArchiveCore::Create( backend, cache, coreSettings, scheduler, GUCEF_NULL );

    const CORE::CString name = archiveName.IsNULLOrEmpty() ? "git:" + gitSettings.GetSafeRepository() + "@" + ( gitSettings.ref.IsNULLOrEmpty() ? CORE::CString( "HEAD" ) : gitSettings.ref ) : archiveName;
    // AttachCore() unloads what was there: the new objects are kept after it
    AttachCore( core, name );
    CGitWriterPtr writer;
    if ( writeRequested )
    {
        writer = CGitWriterPtr( GUCEF_NEW CGitWriter( gitSettings, repository, backend, shutdown ) );
        writer->AttachCore( core );
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_settings = gitSettings;
        m_repository = repository;
        m_backend = backend;
        m_writer = writer;
        m_shutdown = shutdown;
        m_followedRef = gitSettings.ref;
        m_lastFailure.Clear();
        m_scheduler = scheduler;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitArchive: Mounted commit " << commitId << " of " << gitSettings.GetSafeRepository() << " (ref \"" << gitSettings.ref << "\") as archive \"" << name << "\"" <<
        ( cache.IsNULL() ? "" : ", with a block cache" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::UnloadArchive( void )
{GUCEF_TRACE;

    // the jobs of the generic layer are dropped and waited for first: nothing of them runs, and no event is raised, after this
    // what is not committed yet is committed first: the commit needs the repository and the backend
    CGitWriterPtr writer;
    {
        MT::CScopeMutex lock( m_lock );
        writer = m_writer;
        m_writer.Unlink();
    }
    if ( !writer.IsNULL() )
        writer->Shutdown();
    writer.Unlink();

    VFS::CVfsRemoteArchive::UnloadArchive();
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_shutdown.IsNULL() )
            m_shutdown->Store( 1 );
        m_backend.Unlink();
        m_repository.Unlink();
        // the core holds the scheduler as long as a file, a job or a call holds the core: only the reference of the archive goes here
        m_scheduler.Unlink();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::GetFileMetaData( const VFS::CString& filePath      ,
                              CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    if ( !VFS::CVfsRemoteArchive::GetFileMetaData( filePath, metaData ) )
        return false;

    // the layer knows no executable bit: the tree of the commit has it for every file
    CGitBackendPtr backend;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
    }
    if ( metaData.resourceExists && metaData.hasResourceSizeInBytes && !backend.IsNULL() )
    {
        metaData.isExecutable = backend->IsExecutable( VFS::CVfsRemotePath::Normalize( filePath ) );
        metaData.hasIsExecutable = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGitArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    GUCEF_DELETE objectToBeDestroyed;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::Refresh( CORE::CString& failureReason )
{GUCEF_TRACE;

    return VFS::REFRESH_FAILED != RefreshWithResult( failureReason );
}

/*-------------------------------------------------------------------------*/

VFS::TRefreshResult
CGitArchive::RefreshWithResult( CORE::CString& failureReason )
{GUCEF_TRACE;

    failureReason.Clear();
    VFS::CVfsRemoteArchiveCorePtr core = GetCore();
    CGitBackendPtr backend;
    CGitRepositoryPtr repository;
    CORE::CString ref;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
        repository = m_repository;
        ref = m_followedRef;
    }
    if ( core.IsNULL() || backend.IsNULL() || repository.IsNULL() )
        return VFS::REFRESH_UNSUPPORTED;

    if ( core->GetCurrentThreadPolicy().NeverWaits() )
    {
        failureReason = "a refresh runs git and this thread must not wait: refresh on a thread that may";
        return VFS::REFRESH_FAILED;
    }

    // one refresh at a time
    MT::CScopeMutex lock( m_refreshLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );

    // a writeable archive: the changes that are not committed yet are committed and the archive moves to what the branch is now, in
    // one step under the lock of the writes, so that no write lands on the old commit in between
    CGitWriterPtr writer = GetWriter();
    if ( !writer.IsNULL() )
    {
        CORE::CString previous, current, followed;
        if ( !writer->RefreshView( ref, previous, current, followed, failureReason ) )
        {
            SetLastFailure( failureReason );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: \"" << GetArchiveName() << "\" keeps commit " << backend->GetCommit() << ": " << failureReason );
            return VFS::REFRESH_FAILED;
        }
        {
            MT::CScopeMutex dataLock( m_lock );
            m_followedRef = followed;
        }
        if ( current == previous )
            return VFS::REFRESH_UNCHANGED;
        core->InvalidateMetadata();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitArchive: \"" << GetArchiveName() << "\" moved from commit " << previous << " to " << current );
        return VFS::REFRESH_CHANGED;
    }

    if ( !repository->Fetch( failureReason ) )
    {
        SetLastFailure( failureReason );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: \"" << GetArchiveName() << "\" keeps commit " << backend->GetCommit() << ", the fetch failed: " << failureReason );
        return VFS::REFRESH_FAILED;
    }
    CORE::CString commitId;
    if ( !repository->ResolveCommit( ref, commitId, failureReason ) )
    {
        SetLastFailure( failureReason );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GitArchive: \"" << GetArchiveName() << "\" keeps commit " << backend->GetCommit() << ": " << failureReason );
        return VFS::REFRESH_FAILED;
    }
    const CORE::CString previous = backend->GetCommit();
    if ( commitId == previous )
        return VFS::REFRESH_UNCHANGED;

    backend->SetCommit( commitId );
    core->InvalidateMetadata();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitArchive: \"" << GetArchiveName() << "\" moved from commit " << previous << " to " << commitId );
    return VFS::REFRESH_CHANGED;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::SwitchVersion( const CORE::CString& ref, CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    VFS::CVfsRemoteArchiveCorePtr core = GetCore();
    CGitBackendPtr backend;
    CGitRepositoryPtr repository;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
        repository = m_repository;
    }
    if ( core.IsNULL() || backend.IsNULL() || repository.IsNULL() )
    {
        failure = "the git archive is not loaded";
        return false;
    }
    if ( core->GetCurrentThreadPolicy().NeverWaits() )
    {
        failure = "switching runs git and this thread must not wait";
        return false;
    }
    if ( !GetWriter().IsNULL() )
    {
        failure = "a writeable git archive serves its branch: another version is read through \".versions\"";
        return false;
    }
    MT::CScopeMutex lock( m_refreshLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );

    CORE::CString commitId;
    if ( !repository->ResolveCommit( ref, commitId, failure ) )
        return false;
    if ( !m_settings.subdirectory.IsNULLOrEmpty() )
    {
        SGitTreeEntry root;
        bool exists = false;
        if ( !repository->StatPath( commitId, m_settings.subdirectory, root, exists, failure ) )
            return false;
        if ( !exists || !root.isDirectory )
        {
            failure = "the subdirectory \"" + m_settings.subdirectory + "\" is not a directory of the tree of " + commitId;
            return false;
        }
    }
    backend->SetCommit( commitId );
    core->InvalidateMetadata();
    {
        MT::CScopeMutex dataLock( m_lock );
        m_followedRef = ref;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GitArchive: \"" << GetArchiveName() << "\" serves commit " << commitId << " (ref \"" << ref << "\")" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::PrepareWrite( CGitRepository& repository, CGitSettings& settings, CORE::CString& failure )
{GUCEF_TRACE;

    if ( settings.branch.IsNULLOrEmpty() )
    {
        failure = "writing needs a branch: give 'branch' or a 'ref' that names a branch";
        return false;
    }
    const std::string branch = settings.branch.C_String();
    if ( !CGitRepository::IsSafeRef( settings.branch ) || 0 == branch.compare( 0, 5, "refs/" ) || '/' == branch[ branch.size() - 1 ] || '.' == branch[ branch.size() - 1 ] ||
         ( branch.size() > 5 && 0 == branch.compare( branch.size() - 5, 5, ".lock" ) ) || "HEAD" == branch || ( CGitRepository::IsHexId( settings.branch ) && 40 == branch.size() ) )
    {
        failure = "\"" + settings.branch + "\" is not usable as the name of a branch to commit on";
        return false;
    }
    if ( !settings.ref.IsNULLOrEmpty() && settings.ref != settings.branch )
    {
        failure = "the ref \"" + settings.ref + "\" and the branch \"" + settings.branch + "\" differ: writes go on the branch that is served";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::CheckWriteTarget( CGitRepository& repository, CGitSettings& settings, CORE::CString& failure )
{GUCEF_TRACE;

    // a tag or a commit id is never written to; a branch that does not exist yet is made with the first commit, from HEAD
    CORE::CString tip;
    bool exists = false;
    if ( !repository.GetBranchTip( settings.branch, tip, exists, failure ) )
        return false;
    if ( !exists )
    {
        const EGitRefKind kind = repository.ClassifyRef( settings.branch );
        if ( GITREFKIND_TAG == kind )
        {
            failure = "\"" + settings.branch + "\" is a tag: a tag is not written to";
            return false;
        }
        if ( GITREFKIND_COMMIT == kind )
        {
            failure = "\"" + settings.branch + "\" is a commit id: a commit is not written to";
            return false;
        }
        settings.ref.Clear();       // served from HEAD until the branch exists
    }
    else
        settings.ref = settings.branch;

    CORE::CString where;
    if ( repository.IsBranchCheckedOut( settings.branch, where ) )
    {
        failure = "the branch \"" + settings.branch + "\" is checked out in the work tree \"" + where + "\": moving it would leave that work tree out of date, write to another branch or to a bare repository";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_writer.IsNULL();
}

/*-------------------------------------------------------------------------*/

CGitWriterPtr
CGitArchive::GetWriter( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_writer;
}

/*-------------------------------------------------------------------------*/

namespace {

class CGitHandleDestroyer : public CORE::CTDynamicDestructorBase< VFS::CVFSHandle >
{
    public:

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        GUCEF_DELETE objectToBeDestroyed;
    }
};

CGitHandleDestroyer&
HandleDestroyer( void )
{GUCEF_TRACE;

    static CGitHandleDestroyer destroyer;
    return destroyer;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CGitArchive::GetFile( const VFS::CString& file     ,
                      const char* mode             ,
                      const UInt32 memLoadSize     ,
                      const bool overwrite         )
{GUCEF_TRACE;

    if ( GUCEF_NULL == mode || 'r' == *mode )
        return VFS::CVfsRemoteArchive::GetFile( file, mode, memLoadSize, overwrite );

    CGitWriterPtr writer = GetWriter();
    if ( writer.IsNULL() || 'w' != *mode || GUCEF_NULL != ::strchr( mode, '+' ) )
        return VFS::TBasicVfsResourcePtr();

    const CORE::CString path = VFS::CVfsRemotePath::Normalize( file );
    VFS::CVfsRemoteEntry entry;
    CGitBackendPtr backend;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
    }
    if ( backend.IsNULL() || !backend->Stat( path, entry ).IsSuccess() || ( entry.exists && ( entry.isDirectory || !overwrite ) ) )
        return VFS::TBasicVfsResourcePtr();

    CORE::IOAccessPtr access( GUCEF_NEW CGitWriteAccess( writer, path, writer->MakeStagingFile(), overwrite ) );
    if ( !access->Opened() )
        return VFS::TBasicVfsResourcePtr();
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, VFS::CVfsRemotePath::LeafOf( path ), path ), &HandleDestroyer() );
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::StoreAsFile( const CORE::CString& filepath    ,
                          const CORE::CDynamicBuffer& data ,
                          const CORE::UInt64 offset        ,
                          const bool overwrite             )
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return !writer.IsNULL() && writer->StoreBuffer( VFS::CVfsRemotePath::Normalize( filepath ), data, offset, overwrite );
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return !writer.IsNULL() && writer->DeleteFile( VFS::CVfsRemotePath::Normalize( filePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::MoveFile( const VFS::CString& oldFilePath ,
                       const VFS::CString& newFilePath ,
                       const bool overwrite            )
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return !writer.IsNULL() && writer->MoveFile( VFS::CVfsRemotePath::Normalize( oldFilePath ), VFS::CVfsRemotePath::Normalize( newFilePath ), overwrite );
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::CommitPending( void )
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return !writer.IsNULL() && writer->CommitPending();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitArchive::GetLastWriteFailure( void ) const
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return writer.IsNULL() ? CORE::CString() : writer->GetLastFailure();
}

/*-------------------------------------------------------------------------*/

EGitWriteFailure
CGitArchive::GetLastWriteFailureKind( void ) const
{GUCEF_TRACE;

    CGitWriterPtr writer = GetWriter();
    return writer.IsNULL() ? GITWRITE_NOT_WRITEABLE : writer->GetLastFailureKind();
}

/*-------------------------------------------------------------------------*/

bool
CGitArchive::ListVersions( TGitVersionVector& versions, CORE::CString& failure ) const
{GUCEF_TRACE;

    versions.clear();
    CGitBackendPtr backend;
    CGitRepositoryPtr repository;
    UInt32 maxVersions = 100;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
        repository = m_repository;
        maxVersions = m_settings.maxVersions;
    }
    if ( backend.IsNULL() || repository.IsNULL() )
    {
        failure = "the git archive is not loaded";
        return false;
    }

    TGitRefVector refs;
    if ( !repository->ListRefs( refs, failure ) )
        return false;
    for ( size_t i = 0; i < refs.size(); ++i )
    {
        SGitVersion version;
        std::string name = refs[ i ].name.C_String();
        for ( size_t c = 0; c < name.size(); ++c )
        {
            if ( '/' == name[ c ] )
                name[ c ] = '~';
        }
        version.name = name.c_str();
        version.commit = refs[ i ].commit;
        version.kind = refs[ i ].isTag ? SGitVersion::KIND_TAG : SGitVersion::KIND_BRANCH;
        version.timeUtcMs = repository->GetCommitTimeUtcMs( refs[ i ].commit );
        versions.push_back( version );
    }

    TGitCommitVector commits;
    if ( !repository->ListCommits( backend->GetCommit(), maxVersions, commits, failure ) )
        return false;
    for ( size_t i = 0; i < commits.size(); ++i )
    {
        SGitVersion version;
        version.name = commits[ i ].id;
        version.commit = commits[ i ].id;
        version.subject = commits[ i ].subject;
        version.timeUtcMs = commits[ i ].timeUtcMs;
        version.kind = SGitVersion::KIND_COMMIT;
        versions.push_back( version );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitArchive::GetCommit( void ) const
{GUCEF_TRACE;

    CGitBackendPtr backend;
    {
        MT::CScopeMutex lock( m_lock );
        backend = m_backend;
    }
    return backend.IsNULL() ? CORE::CString() : backend->GetCommit();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitArchive::GetRef( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_followedRef;
}

/*-------------------------------------------------------------------------*/

const CGitSettings&
CGitArchive::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CGitBackendPtr
CGitArchive::GetBackend( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_backend;
}

/*-------------------------------------------------------------------------*/

CGitRepositoryPtr
CGitArchive::GetRepository( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_repository;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsFetchSchedulerPtr
CGitArchive::GetFetchScheduler( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_scheduler;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsBlockCachePtr
CGitArchive::GetBlockCache( void ) const
{GUCEF_TRACE;

    VFS::CVfsRemoteArchiveCorePtr core = GetCore();
    return core.IsNULL() ? VFS::CVfsBlockCachePtr() : core->GetBlockCache();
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
