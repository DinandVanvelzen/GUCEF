/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H
#include "vfspluginPATCHER_CPatcherViewReleaseLoader.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H ? */

#include "vfspluginPATCHER_CPatcherViewArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPatcherViewArchive::ArchiveTypeName = "patcher";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewArchive::CPatcherViewArchive( void )
    : VFS::CVfsRemoteArchive()
    , m_settings()
    , m_backend()
    , m_scheduler( GUCEF_NULL )
    , m_lock()
    , m_refreshLock()
    , m_lastLoadResult()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewArchive::~CPatcherViewArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPatcherViewArchive::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CPatcherViewArchive::GetType( void ) const
{GUCEF_TRACE;

    return ArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewArchive::SetLastLoadResult( const CPatcherViewLoadResult& result )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_lastLoadResult = result;
}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult
CPatcherViewArchive::GetLastLoadResult( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastLoadResult;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    CPatcherViewSettings viewSettings;
    viewSettings.LoadFromArchiveSettings( settings );
    return LoadArchive( viewSettings, settings.GetArchiveName() );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::LoadArchive( const VFS::CString& archiveName       ,
                                  VFS::TBasicVfsResourcePtr vfsResource ,
                                  const bool writeableRequest           )
{GUCEF_TRACE;

    SetLastLoadResult( CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NOT_SUPPORTED, "a release view is made from the URIs of its settings, not from a resource" ) );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewArchive: An archive of the type patcher is made from the URIs of its settings: it cannot be loaded from a resource" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::LoadArchive( const CPatcherViewSettings& settings, const CORE::CString& archiveName )
{GUCEF_TRACE;

    UnloadArchive();

    CPatcherViewSettings viewSettings( settings );
    viewSettings.Normalize();

    CPatcherViewReleasePtr release;
    CORE::CDynamicBuffer manifestBytes;
    const CPatcherViewLoadResult result = CPatcherViewReleaseLoader::Load( viewSettings, GUCEF_NULL, release, manifestBytes );
    SetLastLoadResult( result );
    if ( !result.IsOk() || release.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewArchive: Cannot mount \"" << archiveName << "\": " << result.ToString() );
        return false;
    }

    m_settings = viewSettings;
    CPatcherViewBackendPtr backend = CPatcherViewBackend::Create( m_settings );
    backend->SetRelease( release );
    backend->GetBlobStore().Put( release->manifestSha256, manifestBytes );
    manifestBytes.Clear( true );

    // the block cache: the folder of the settings (one cache for every archive that names the folder), else the default one of the VFS
    VFS::CVfsBlockCachePtr cache;
    if ( !m_settings.blockCacheFolder.IsNULLOrEmpty() )
    {
        cache = VFS::CVfsGlobal::Instance()->AcquireBlockCache( m_settings.blockCacheFolder, m_settings.blockCacheMaxBytes,
                    0 == m_settings.blockCacheBlockBytes ? VFS::CVfsBlockCache::DefaultBlockBytes : m_settings.blockCacheBlockBytes );
        if ( cache.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewArchive: The block cache folder \"" << m_settings.blockCacheFolder << "\" cannot be opened: \"" << archiveName << "\" is mounted without a block cache" );
    }
    else
    {
        cache = VFS::CVfsGlobal::Instance()->GetDefaultBlockCache();
    }

    // the name of the release in the cache: what was mounted, kept short (the layer takes at most 256 bytes)
    CORE::CString identity = m_settings.cacheIdentity;
    if ( identity.IsNULLOrEmpty() )
    {
        const CORE::CString& mounted = release->HasPointer() ? release->pointerUri : release->manifestUri;
        identity = "patcher:" + mounted;
        if ( VFS::CVfsRemotePath::GetByteCount( identity ) > 256 )
        {
            CORE::CDynamicBuffer text;
            text.Append( mounted.C_String(), VFS::CVfsRemotePath::GetByteCount( mounted ) );
            identity = "patcher:" + CPatcherViewReleaseLoader::Sha256Hex( text );
        }
    }

    VFS::CVfsRemoteSettings coreSettings;
    coreSettings.cacheIdentity = identity;
    coreSettings.metadataTtlMs = m_settings.metadataTtlMs;
    coreSettings.maxMetadataEntries = m_settings.maxCachedEntries;
    coreSettings.readAheadAfterBlocks = m_settings.readAheadAfterBlocks;
    coreSettings.readAheadBlocks = m_settings.readAheadBlocks;
    coreSettings.maxBlocksPerFetch = m_settings.maxBlocksPerFetch;
    coreSettings.verifyCompleteFiles = m_settings.verifyBlobs;
    coreSettings.refetchPinned = m_settings.refetchPinned;
    coreSettings.offlineListings = m_settings.offlineListings;

    VFS::CVfsFetchScheduler* scheduler = GUCEF_NEW VFS::CVfsFetchScheduler( m_settings.fetchThreadPool );
    scheduler->SetMaxRunning( m_settings.maxBackgroundFetches );
    scheduler->SetMaxQueued( m_settings.maxQueuedFetches );

    VFS::CVfsRemoteArchiveCorePtr core = VFS::CVfsRemoteArchiveCore::Create( backend, cache, coreSettings, scheduler, GUCEF_NULL );

    // AttachCore() unloads what was there: the new backend and scheduler are kept after it
    const CORE::CString name = archiveName.IsNULLOrEmpty() ? "patcher:" + release->product + "/" + release->channel : archiveName;
    AttachCore( core, name );
    m_backend = backend;
    m_scheduler = scheduler;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewArchive: Mounted release " << release->sequence << " (" << release->version << ") of " << release->product << "/" << release->channel <<
        " as archive \"" << name << "\": " << release->fileCount << " files" << ( cache.IsNULL() ? "" : ", with a block cache" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::UnloadArchive( void )
{GUCEF_TRACE;

    // the jobs of the generic layer are dropped and waited for first: nothing of them runs, and no event is raised, after this
    VFS::CVfsRemoteArchive::UnloadArchive();
    if ( !m_backend.IsNULL() )
        m_backend->Shutdown();
    m_backend.Unlink();

    // a file that is open holds the layer, which no longer asks the scheduler: it is not needed any more
    GUCEF_DELETE m_scheduler;
    m_scheduler = GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                      CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    if ( !VFS::CVfsRemoteArchive::GetFileMetaData( filePath, metaData ) )
        return false;

    // the layer knows no executable bit: the manifest has it for every file
    CPatcherViewBackendPtr backend = m_backend;
    if ( metaData.resourceExists && metaData.hasResourceSizeInBytes && !backend.IsNULL() )
    {
        metaData.isExecutable = backend->IsExecutable( VFS::CVfsRemotePath::Normalize( filePath ) );
        metaData.hasIsExecutable = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    GUCEF_DELETE objectToBeDestroyed;
}

/*-------------------------------------------------------------------------*/

CPatcherViewArchive::TRefreshOutcome
CPatcherViewArchive::Refresh( CPatcherViewLoadResult* resultOut )
{GUCEF_TRACE;

    CPatcherViewLoadResult result;
    TRefreshOutcome outcome = REFRESH_FAILED;

    VFS::CVfsRemoteArchiveCorePtr core = GetCore();
    CPatcherViewBackendPtr backend = m_backend;
    if ( core.IsNULL() || backend.IsNULL() )
    {
        result = CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_NOT_SUPPORTED, "the release view is not loaded" );
    }
    else
    if ( core->GetCurrentThreadPolicy().NeverWaits() )
    {
        result = CPatcherViewLoadResult( CPatcherViewLoadResult::LOADRESULT_WOULD_BLOCK, "a refresh fetches documents and this thread must not wait: refresh on a thread that may" );
    }
    else
    {
        // one refresh at a time: two would verify the same documents, the second against a release the first replaced
        MT::CScopeMutex lock( m_refreshLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );

        CPatcherViewReleasePtr current = backend->GetRelease();
        CPatcherViewReleasePtr release;
        CORE::CDynamicBuffer manifestBytes;
        result = CPatcherViewReleaseLoader::Load( m_settings, current.GetPointerAlways(), release, manifestBytes );
        switch ( result.code )
        {
            case CPatcherViewLoadResult::LOADRESULT_OK:
            {
                backend->GetBlobStore().Put( release->manifestSha256, manifestBytes );
                backend->SetRelease( release );

                // what the layer knows of the old release goes: the next call asks the index of the new one
                core->InvalidateMetadata();
                outcome = REFRESH_SWITCHED;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewArchive: \"" << GetArchiveName() << "\" switched from release " << current->sequence << " to release " <<
                    release->sequence << " (" << release->version << ") of " << release->product << "/" << release->channel );
                break;
            }
            case CPatcherViewLoadResult::LOADRESULT_UNCHANGED:
            {
                outcome = REFRESH_UNCHANGED;
                break;
            }
            case CPatcherViewLoadResult::LOADRESULT_ROLLBACK:
            {
                outcome = REFRESH_REFUSED;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewArchive: \"" << GetArchiveName() << "\" keeps release " << current->sequence << ": " << result.ToString() );
                break;
            }
            default:
            {
                outcome = REFRESH_FAILED;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewArchive: \"" << GetArchiveName() << "\" keeps release " << current->sequence << ", the refresh failed: " << result.ToString() );
                break;
            }
        }
    }

    SetLastLoadResult( result );
    if ( GUCEF_NULL != resultOut )
        *resultOut = result;
    return outcome;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewArchive::Refresh( CORE::CString& failureReason )
{GUCEF_TRACE;

    return VFS::REFRESH_FAILED != RefreshWithResult( failureReason );
}

/*-------------------------------------------------------------------------*/

VFS::TRefreshResult
CPatcherViewArchive::RefreshWithResult( CORE::CString& failureReason )
{GUCEF_TRACE;

    failureReason.Clear();
    if ( GetCore().IsNULL() || m_backend.IsNULL() )
        return VFS::REFRESH_UNSUPPORTED;

    CPatcherViewLoadResult result;
    const TRefreshOutcome outcome = Refresh( &result );
    if ( REFRESH_SWITCHED == outcome )
        return VFS::REFRESH_CHANGED;
    if ( REFRESH_UNCHANGED == outcome )
        return VFS::REFRESH_UNCHANGED;
    failureReason = result.ToString();
    return VFS::REFRESH_FAILED;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    const CPatcherViewLoadResult result = GetLastLoadResult();
    if ( result.IsOk() )
        return CORE::CString::Empty;
    return result.ToString();
}

/*-------------------------------------------------------------------------*/

CPatcherViewReleasePtr
CPatcherViewArchive::GetRelease( void ) const
{GUCEF_TRACE;

    CPatcherViewBackendPtr backend = m_backend;
    return backend.IsNULL() ? CPatcherViewReleasePtr() : backend->GetRelease();
}

/*-------------------------------------------------------------------------*/

const CPatcherViewSettings&
CPatcherViewArchive::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CPatcherViewBackendPtr&
CPatcherViewArchive::GetBackend( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsFetchScheduler*
CPatcherViewArchive::GetFetchScheduler( void ) const
{GUCEF_TRACE;

    return m_scheduler;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsBlockCachePtr
CPatcherViewArchive::GetBlockCache( void ) const
{GUCEF_TRACE;

    VFS::CVfsRemoteArchiveCorePtr core = GetCore();
    return core.IsNULL() ? VFS::CVfsBlockCachePtr() : core->GetBlockCache();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
