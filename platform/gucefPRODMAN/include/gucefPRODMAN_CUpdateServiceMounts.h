/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CBACKOFFPOLICY_H
#include "gucefCORE_CBackoffPolicy.h"
#define GUCEF_CORE_CBACKOFFPOLICY_H
#endif /* GUCEF_CORE_CBACKOFFPOLICY_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H
#include "gucefPRODMAN_CIUpdateSourceAvailability.h"
#define GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H
#endif /* GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H ? */

#ifndef GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H
#include "gucefPRODMAN_CIRepositoryShareSource.h"
#define GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H
#endif /* GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The VFS mounts an update service needs for its coordinator (CUpdateServiceSettings):
 *  - one writeable file system mount per target: its installPath (made when it is not there) at its install root;
 *  - one read only mount per repository, of the repository's archive type (a release view of vfspluginPATCHER for
 *    the type "patcher") at its mount path.
 *
 *  Self-healing: a repository that cannot be mounted now (offline, unreachable, refused) is not fatal. It is
 *  UNAVAILABLE with the reason, the targets that read only from unavailable repositories are unavailable, and the
 *  mount is tried again from Update() after the repository's retryInitialMs, doubling up to retryMaxMs, until it
 *  works. A repository that is mounted is checked for a newer release every refreshIntervalMs with
 *  RefreshRepositoryArchive(), so that a release published after the mount is noticed without unmounting it.
 *
 *  A repository of the source "hubShare" reads a share of the fleet hub that another object mounts in the VFS (the
 *  share source, SetShareSource(), for a fleet node CFleetHubShareMounts). It is mounted only while the share source
 *  says the share is online: before that an attempt fails with the reason of the share source (no share source, not
 *  paired, the link is down), and the attempt is made at once when the share comes online, whatever the retry delay
 *  says. When the share goes offline the mount of the repository is taken away and the repository is unavailable,
 *  so a target that has another repository reads from that one meanwhile (the engine takes the sources in order):
 *  the hub as a source that is simply away, without a stall of the reads of a link that is down.
 *
 *  Events, raised on the thread that calls MountRepositories() or Update(), with the repository id
 *  (CORE::TCloneableString): RepositoryMountedEvent when a mount works, RepositoryUnavailableEvent when an attempt
 *  failed, RepositoryRefreshedEvent when a refresh switched the view to a newer release. An observer that starts
 *  work for the targets of the repository finds them with CUpdateServiceSettings::GetTargetsOfRepository().
 *
 *  What the mount and the refresh do depends on the archive type, so they are virtual:
 *  - MountRepositoryArchive() mounts with CVFS::MountArchive() and the settings of
 *    CUpdateRepositorySettings::GetArchiveSettings(); the reason of a refusal is CVFS::GetLastMountFailureReason(),
 *    which carries what the archive of the type says about its failed load (a release that does not verify).
 *  - RefreshRepositoryArchive() asks the archive of the mount with CVFS::RefreshArchiveWithResult(): a changed state is
 *    REFRESH_SWITCHED (the event RepositoryRefreshedEvent), a current one REFRESH_UNCHANGED, an archive that follows no
 *    source REFRESH_NOT_SUPPORTED (the repository is not asked again), a failure REFRESH_FAILED, a mount that is gone
 *    REFRESH_LOST. Neither needs the plugin of the type linked: it is loaded by name like any VFS plugin.
 *
 *  Times are monotonic milliseconds given by the caller, so the retries and refreshes are testable.
 *  Threading: the operations are for the owner's thread (mounting blocks it for the time the archive takes to load);
 *  the queries are safe from any thread.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateServiceMounts : public CORE::CNotifier            ,
                                                      public CIUpdateSourceAvailability
{
    public:

    static const CORE::CEvent RepositoryMountedEvent;           /**< CORE::TCloneableString: the repository id */
    static const CORE::CEvent RepositoryUnavailableEvent;       /**< CORE::TCloneableString: the repository id */
    static const CORE::CEvent RepositoryRefreshedEvent;         /**< CORE::TCloneableString: the repository id */

    static void RegisterEvents( void );

    enum ERefreshOutcome
    {
        REFRESH_UNCHANGED = 0   ,   /**< the view serves the newest release already */
        REFRESH_SWITCHED        ,   /**< the view serves a newer release now */
        REFRESH_FAILED          ,   /**< the check did not work; the release served stays */
        REFRESH_LOST            ,   /**< the mount is gone: it is mounted again with the retries */
        REFRESH_NOT_SUPPORTED       /**< the archive type cannot be refreshed */
    };
    typedef enum ERefreshOutcome TRefreshOutcome;

    /** Where a repository stands */
    struct GUCEF_PRODMAN_PUBLIC_CPP SRepositoryState
    {
        CORE::CString id;
        CORE::CString mountPath;
        bool mounted;
        CORE::CString lastError;            /**< of the latest attempt that failed; empty while mounted */
        UInt32 failedAttempts;              /**< since the latest mount that worked */
        UInt64 nextAttemptMs;               /**< while not mounted: when the mount is tried again */
        UInt64 nextRefreshMs;               /**< while mounted: when it is refreshed next, 0 for never */
        UInt64 mounts;                      /**< mounts that worked */
        UInt64 refreshes;                   /**< refreshes made */
        UInt64 switches;                    /**< refreshes that switched to a newer release */
        UInt64 losses;                      /**< times the mount went away: the share of the hub went offline, the mount was lost */

        SRepositoryState( void );
    };
    typedef GUCEF::vector< SRepositoryState > TRepositoryStateVector;

    explicit CUpdateServiceMounts( VFS::CVFS& vfs );

    /** Unmounts what this object mounted */
    virtual ~CUpdateServiceMounts();

    /** The mounts to make; only while nothing is mounted. False with the reason for invalid settings */
    bool SetSettings( const CUpdateServiceSettings& settings, CORE::CString& error );

    const CUpdateServiceSettings& GetSettings( void ) const;

    /**
     *  Mounts the install directory of every target, made when it is not there. A failure is fatal for the service:
     *  what it mounted is unmounted again and the reason given
     */
    bool MountInstallRoots( CORE::CString& error );

    /** Tries to mount every repository that is not mounted, now; the ones that fail are tried again by Update() */
    void MountRepositories( UInt64 nowMs );

    /**
     *  Tries again the mounts that are due and refreshes the mounted repositories that are due; follows the shares of
     *  the repositories of the source hubShare (mounted when their share comes online, taken away when it goes)
     */
    void Update( UInt64 nowMs );

    /** Where the shares of the repositories of the source hubShare stand; not owned, NULL for none. For the owner's thread */
    void SetShareSource( CIRepositoryShareSource* shareSource );

    CIRepositoryShareSource* GetShareSource( void ) const;

    /** Unmounts the repositories and the installs */
    void UnmountAll( void );

    bool AreInstallRootsMounted( void ) const;

    bool IsRepositoryMounted( const CORE::CString& repositoryId ) const;

    bool GetRepositoryState( const CORE::CString& repositoryId, SRepositoryState& state ) const;

    void GetRepositoryStates( TRepositoryStateVector& states ) const;

    /** Whether at least one repository of the target is mounted; false for an unknown target */
    bool IsTargetAvailable( const CORE::CString& targetId ) const;

    /** The targets of which no repository is mounted, in the order of the settings */
    void GetUnavailableTargets( CORE::CString::StringVector& targetIds ) const;

    /** Why the target is unavailable: the reasons of its repositories; empty when it is available */
    CORE::CString DescribeUnavailability( const CORE::CString& targetId ) const;

    /** CIUpdateSourceAvailability: IsTargetAvailable() with DescribeUnavailability(); true for a target that is not known */
    virtual bool IsTargetSourceAvailable( const CORE::CString& targetId, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    /** CIUpdateSourceAvailability: the losses of the repositories of the target together */
    virtual UInt64 GetTargetSourceLossCount( const CORE::CString& targetId ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* RefreshOutcomeToString( TRefreshOutcome outcome );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** Mounts the repository; false with the reason when it cannot be mounted now */
    virtual bool MountRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& error );

    /** Checks the mounted repository for a newer release; see the class description */
    virtual TRefreshOutcome RefreshRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& detail );

    VFS::CVFS& GetVfs( void );

    private:

    struct SRepositoryEntry
    {
        SRepositoryState state;
        CORE::CBackoffPolicy backoff;
        bool refreshSupported;
        bool shareOnline;                           /**< the source hubShare: whether the share was online at the latest look */

        SRepositoryEntry( void );
    };
    typedef GUCEF::vector< SRepositoryEntry > TRepositoryEntryVector;

    void TryMount( size_t index, UInt64 nowMs );
    void TryRefresh( size_t index, UInt64 nowMs );
    void FollowShare( size_t index, UInt64 nowMs );
    bool IsShareOnline( const CUpdateRepositorySettings& repository, CORE::CString& reason ) const;
    void Raise( const CORE::CEvent& eventId, const CORE::CString& repositoryId );
    void UnmountRepositories( void );
    void UnmountInstalls( void );

    CUpdateServiceMounts( const CUpdateServiceMounts& src );              /**< not implemented */
    CUpdateServiceMounts& operator=( const CUpdateServiceMounts& src );   /**< not implemented */

    VFS::CVFS& m_vfs;
    CUpdateServiceSettings m_settings;
    TRepositoryEntryVector m_repositories;          /**< in the order of the settings */
    CORE::CString::StringVector m_mountedInstalls;  /**< archive names */
    CIRepositoryShareSource* m_shareSource;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */
