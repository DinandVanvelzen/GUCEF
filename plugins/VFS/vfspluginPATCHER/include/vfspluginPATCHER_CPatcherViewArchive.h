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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H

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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#include "vfspluginPATCHER_CPatcherViewSettings.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H
#include "vfspluginPATCHER_CPatcherViewLoadResult.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H
#include "vfspluginPATCHER_CPatcherViewBackend.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A release of a patcher repository as a read only VFS archive: archive type "patcher". The one place
 *  where a repository becomes a file tree.
 *
 *  Loading (mounting) fetches the channel pointer (or the fixed manifest) and the manifest through the URI layer, verifies
 *  their signatures and the sequence rules, validates the manifest and builds the index of its files
 *  (CPatcherViewReleaseLoader). Anything that fails fails the load, with the reason in GetLastLoadResult(): nothing is
 *  mounted then. The settings are in CPatcherViewSettings and the README of the plugin.
 *
 *  Serving: the archive is a VFS::CVfsRemoteArchive over CPatcherViewBackend, so the generic remote archive layer of gucefVFS
 *  gives the answers of the archive interface, the thread rule (a thread that must not wait is never held up by a fetch),
 *  background fetches, the persistent block cache, pins and digest verification of complete files. Stat and list are
 *  answered from the index without network; the bytes of a file come from its blob below blobBase.
 *
 *  The reserved paths ".release/manifest.json" and ".release/pointer.json" give the documents exactly as they were verified;
 *  ".release/release.json" is a summary (product, channel, sequence, version, createdUtc, expiresUtc, fileCount, totalSize,
 *  manifestSha256). GetFileMetaData() sets the executable bit of the manifest (CORE::CResourceMetaData::isExecutable).
 *
 *  Refresh() checks the channel pointer again and switches to a newer release as a whole; never to a lower sequence.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewArchive : public VFS::CVfsRemoteArchive
{
    public:

    enum TRefreshOutcome
    {
        REFRESH_UNCHANGED = 0   ,   /**< the pointer points at the release served */
        REFRESH_SWITCHED        ,   /**< a newer release was verified and is served now; files of the old one that changed fail as changed */
        REFRESH_REFUSED         ,   /**< the pointer is of a lower sequence, or reuses the sequence served: the release served stays */
        REFRESH_FAILED              /**< the new documents could not be read or did not pass verification, or the call was not possible: the release served stays */
    };

    CPatcherViewArchive( void );
    virtual ~CPatcherViewArchive() GUCEF_VIRTUAL_OVERRIDE;

    /** Mounts from the archive specific settings (CPatcherViewSettings) */
    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    /** Not supported: a release view is made from URIs, not from a resource. Always false */
    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE;

    /** The typed form of mounting */
    bool LoadArchive( const CPatcherViewSettings& settings, const CORE::CString& archiveName );

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The metadata of the layer with the executable bit of the manifest for a file */
    virtual bool GetFileMetaData( const VFS::CString& filePath      ,
                                  CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Fetches the channel pointer again; when it points at a newer release, that release is verified as a mount verifies
     *  and the view switches to it at once: the calls that follow see the new release, files opened before that keep
     *  reading where the file did not change and fail as changed (FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED) where it did.
     *  Blocks the calling thread; refused (REFRESH_FAILED, LOADRESULT_WOULD_BLOCK) on a thread that must not wait.
     *
     *  @param result   when given: why the outcome is what it is
     */
    TRefreshOutcome Refresh( CPatcherViewLoadResult* result = GUCEF_NULL );

    /**
     *  The generic form of the above, as VFS::CArchive::Refresh() and CVFS::RefreshArchive() call it: true when the view
     *  serves the release the pointer names after the call (it was current, or it switched), false when the refresh
     *  failed or was refused; the reason is the text of the load result.
     */
    virtual bool Refresh( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The generic form that tells what happened (VFS::CArchive::RefreshWithResult()): REFRESH_CHANGED when the view switched
     *  to a newer release, REFRESH_UNCHANGED when it serves the release the pointer names, REFRESH_FAILED, with the text of
     *  the load result, when the refresh failed or was refused. An archive that is not loaded follows nothing:
     *  REFRESH_UNSUPPORTED.
     */
    virtual VFS::TRefreshResult RefreshWithResult( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE;

    /** The text of the load result of the latest load that failed; empty after a load that worked */
    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Why the latest load or refresh went as it did */
    CPatcherViewLoadResult GetLastLoadResult( void ) const;

    /** The release served now, empty when not loaded */
    CPatcherViewReleasePtr GetRelease( void ) const;

    const CPatcherViewSettings& GetSettings( void ) const;
    const CPatcherViewBackendPtr& GetBackend( void ) const;

    /** The scheduler of the background fetches of this archive, empty when it is not loaded. The core holds it too: it outlives the unload while a file is open */
    VFS::CVfsFetchSchedulerPtr GetFetchScheduler( void ) const;

    /** The block cache that this archive reads through, empty when it has none */
    VFS::CVfsBlockCachePtr GetBlockCache( void ) const;

    static const CORE::CString ArchiveTypeName;     /**< "patcher" */

    private:

    CPatcherViewArchive( const CPatcherViewArchive& src );              /**< not implemented */
    CPatcherViewArchive& operator=( const CPatcherViewArchive& src );   /**< not implemented */

    void SetLastLoadResult( const CPatcherViewLoadResult& result );

    CPatcherViewSettings m_settings;
    CPatcherViewBackendPtr m_backend;
    VFS::CVfsFetchSchedulerPtr m_scheduler;              /**< copied while another thread assigns it: the shared pointer guards that */
    mutable MT::CMutex m_lock;
    MT::CMutex m_refreshLock;
    CPatcherViewLoadResult m_lastLoadResult;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H ? */
