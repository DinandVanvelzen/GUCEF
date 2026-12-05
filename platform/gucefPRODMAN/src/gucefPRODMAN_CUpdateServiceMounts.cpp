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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMAN_CUpdateServiceMounts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CUpdateServiceMounts::RepositoryMountedEvent = "GUCEF::PRODMAN::CUpdateServiceMounts::RepositoryMountedEvent";
const CORE::CEvent CUpdateServiceMounts::RepositoryUnavailableEvent = "GUCEF::PRODMAN::CUpdateServiceMounts::RepositoryUnavailableEvent";
const CORE::CEvent CUpdateServiceMounts::RepositoryRefreshedEvent = "GUCEF::PRODMAN::CUpdateServiceMounts::RepositoryRefreshedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::RegisterEvents( void )
{GUCEF_TRACE;

    RepositoryMountedEvent.Initialize();
    RepositoryUnavailableEvent.Initialize();
    RepositoryRefreshedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CUpdateServiceMounts::SRepositoryState::SRepositoryState( void )
    : id()
    , mountPath()
    , mounted( false )
    , lastError()
    , failedAttempts( 0 )
    , nextAttemptMs( 0 )
    , nextRefreshMs( 0 )
    , mounts( 0 )
    , refreshes( 0 )
    , switches( 0 )
    , losses( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceMounts::SRepositoryEntry::SRepositoryEntry( void )
    : state()
    , backoff()
    , refreshSupported( true )
    , shareOnline( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceMounts::CUpdateServiceMounts( VFS::CVFS& vfs )
    : CORE::CNotifier()
    , CIUpdateSourceAvailability()
    , m_vfs( vfs )
    , m_settings()
    , m_repositories()
    , m_mountedInstalls()
    , m_shareSource( GUCEF_NULL )
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CUpdateServiceMounts::~CUpdateServiceMounts()
{GUCEF_TRACE;

    UnmountAll();
}

/*-------------------------------------------------------------------------*/

VFS::CVFS&
CUpdateServiceMounts::GetVfs( void )
{GUCEF_TRACE;

    return m_vfs;
}

/*-------------------------------------------------------------------------*/

const CUpdateServiceSettings&
CUpdateServiceMounts::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::SetSettings( const CUpdateServiceSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    error.Clear();
    if ( !m_mountedInstalls.empty() )
    {
        error = "the mounts of the service are made already";
        return false;
    }
    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        if ( m_repositories[ i ].state.mounted )
        {
            error = "the mounts of the service are made already";
            return false;
        }
    }
    if ( !settings.IsValid( error ) )
        return false;

    m_settings = settings;
    m_repositories.clear();
    for ( size_t i=0; i<settings.repositories.size(); ++i )
    {
        const CUpdateRepositorySettings& repository = settings.repositories[ i ];
        SRepositoryEntry entry;
        entry.state.id = repository.id;
        entry.state.mountPath = repository.GetEffectiveMountPath();
        entry.backoff = CORE::CBackoffPolicy( repository.retryInitialMs, 2.0, repository.retryMaxMs, 0.0 );
        m_repositories.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::MountInstallRoots( CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    if ( !m_mountedInstalls.empty() )
        return true;

    for ( size_t i=0; i<m_settings.targets.size(); ++i )
    {
        const CUpdateServiceTargetSettings& target = m_settings.targets[ i ];
        const CORE::CString directory = CORE::RelativePath( target.installPath );
        const CORE::CString mountPath = target.GetEffectiveInstallRoot();
        const CORE::CString archiveName = target.GetInstallArchiveName();
        if ( !CORE::DirExists( directory ) && !CORE::CreateDirs( directory ) )
        {
            error = "the install directory \"" + directory + "\" of the target \"" + target.target.id + "\" cannot be made";
            break;
        }
        if ( !m_vfs.AddRoot( directory, archiveName, true, false, mountPath ) )
        {
            error = "the install directory \"" + directory + "\" of the target \"" + target.target.id + "\" cannot be mounted at \"" + mountPath + "\"";
            break;
        }
        MT::CScopeMutex lock( m_lock );
        m_mountedInstalls.push_back( archiveName );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The install of \"" << target.target.id << "\" in \"" << directory << "\" is mounted at \"" << mountPath << "\"" );
    }
    if ( error.IsNULLOrEmpty() )
        return true;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceMounts: " << error );
    UnmountInstalls();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::MountRepositories( UInt64 nowMs )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        bool mounted = false;
        {
            MT::CScopeMutex lock( m_lock );
            mounted = m_repositories[ i ].state.mounted;
        }
        if ( !mounted )
            TryMount( i, nowMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::SetShareSource( CIRepositoryShareSource* shareSource )
{GUCEF_TRACE;

    m_shareSource = shareSource;
}

/*-------------------------------------------------------------------------*/

CIRepositoryShareSource*
CUpdateServiceMounts::GetShareSource( void ) const
{GUCEF_TRACE;

    return m_shareSource;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::IsShareOnline( const CUpdateRepositorySettings& repository, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( GUCEF_NULL == m_shareSource )
    {
        reason = "nothing mounts the shares of the fleet hub here (the link to the hub runs only in the resident service with the section Hub enabled)";
        return false;
    }
    if ( m_shareSource->IsShareOnline( repository.GetHubShare(), reason ) )
        return true;
    if ( reason.IsNULLOrEmpty() )
        reason = "it is not online";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::FollowShare( size_t index, UInt64 nowMs )
{GUCEF_TRACE;

    const CUpdateRepositorySettings& repository = m_settings.repositories[ index ];
    CORE::CString reason;
    const bool online = IsShareOnline( repository, reason );

    bool wasOnline = false;
    bool mounted = false;
    {
        MT::CScopeMutex lock( m_lock );
        SRepositoryEntry& entry = m_repositories[ index ];
        wasOnline = entry.shareOnline;
        mounted = entry.state.mounted;
        entry.shareOnline = online;
        if ( mounted && !online )
        {
            // the hub is away: the source is unavailable, the targets read from their other repositories meanwhile
            entry.state.mounted = false;
            ++entry.state.losses;
            entry.state.lastError = "the share \"" + repository.GetHubShare() + "\" of the fleet hub is offline: " + reason;
            entry.state.nextRefreshMs = 0;
            entry.backoff.Reset();
            entry.state.failedAttempts = 0;
            entry.state.nextAttemptMs = nowMs + entry.backoff.NextDelayInMs();
        }
    }

    if ( mounted && !online )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceMounts: The share \"" << repository.GetHubShare() << "\" of the fleet hub is offline (" << reason <<
            "): the repository \"" << repository.id << "\" is unavailable until it is back" );
        m_vfs.UnmountArchiveByName( repository.GetArchiveName() );
        Raise( RepositoryUnavailableEvent, repository.id );
        return;
    }
    if ( !mounted && online && !wasOnline )
    {
        // the share came online: the repository is mounted now, not when the retry delay is over
        {
            MT::CScopeMutex lock( m_lock );
            m_repositories[ index ].backoff.Reset();
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The share \"" << repository.GetHubShare() << "\" of the fleet hub is online: the repository \"" <<
            repository.id << "\" is mounted" );
        TryMount( index, nowMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::Update( UInt64 nowMs )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        if ( m_settings.repositories[ i ].IsHubShareSource() )
            FollowShare( i, nowMs );

        bool mounted = false;
        UInt64 nextAttemptMs = 0;
        UInt64 nextRefreshMs = 0;
        {
            MT::CScopeMutex lock( m_lock );
            const SRepositoryState& state = m_repositories[ i ].state;
            mounted = state.mounted;
            nextAttemptMs = state.nextAttemptMs;
            nextRefreshMs = m_repositories[ i ].refreshSupported ? state.nextRefreshMs : 0;
        }
        if ( !mounted )
        {
            if ( nowMs >= nextAttemptMs )
                TryMount( i, nowMs );
        }
        else
        if ( 0 != nextRefreshMs && nowMs >= nextRefreshMs )
        {
            TryRefresh( i, nowMs );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::TryMount( size_t index, UInt64 nowMs )
{GUCEF_TRACE;

    const CUpdateRepositorySettings& repository = m_settings.repositories[ index ];
    CORE::CString error;
    bool mounted = false;
    if ( repository.IsHubShareSource() )
    {
        // a share of the hub is mounted only while it is online
        CORE::CString reason;
        const bool online = IsShareOnline( repository, reason );
        {
            MT::CScopeMutex lock( m_lock );
            m_repositories[ index ].shareOnline = online;
        }
        if ( online )
            mounted = MountRepositoryArchive( repository, error );
        else
            error = "the repository \"" + repository.id + "\" reads the share \"" + repository.GetHubShare() + "\" of the fleet hub, which is not online: " + reason;
    }
    else
    {
        mounted = MountRepositoryArchive( repository, error );
    }

    UInt32 delayMs = 0;
    UInt32 failures = 0;
    {
        MT::CScopeMutex lock( m_lock );
        SRepositoryEntry& entry = m_repositories[ index ];
        if ( mounted )
        {
            entry.state.mounted = true;
            entry.state.lastError.Clear();
            entry.state.failedAttempts = 0;
            entry.state.nextAttemptMs = 0;
            entry.state.nextRefreshMs = 0 != repository.refreshIntervalMs ? nowMs + repository.refreshIntervalMs : 0;
            ++entry.state.mounts;
            entry.backoff.Reset();
        }
        else
        {
            if ( error.IsNULLOrEmpty() )
                error = "the repository \"" + repository.id + "\" cannot be mounted";
            entry.state.mounted = false;
            entry.state.lastError = error;
            ++entry.state.failedAttempts;
            delayMs = entry.backoff.NextDelayInMs();
            entry.state.nextAttemptMs = nowMs + delayMs;
            failures = entry.state.failedAttempts;
        }
    }

    if ( mounted )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The repository \"" << repository.id << "\" (" << repository.GetSourceUri() <<
            ") is mounted at \"" << repository.GetEffectiveMountPath() << "\"" );
        Raise( RepositoryMountedEvent, repository.id );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceMounts: The repository \"" << repository.id << "\" is unavailable (attempt " << failures <<
            "), tried again in " << delayMs << " ms: " << error );
        Raise( RepositoryUnavailableEvent, repository.id );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::TryRefresh( size_t index, UInt64 nowMs )
{GUCEF_TRACE;

    const CUpdateRepositorySettings& repository = m_settings.repositories[ index ];
    CORE::CString detail;
    const TRefreshOutcome outcome = RefreshRepositoryArchive( repository, detail );

    {
        MT::CScopeMutex lock( m_lock );
        SRepositoryEntry& entry = m_repositories[ index ];
        ++entry.state.refreshes;
        entry.state.nextRefreshMs = 0 != repository.refreshIntervalMs ? nowMs + repository.refreshIntervalMs : 0;
        switch ( outcome )
        {
            case REFRESH_SWITCHED: ++entry.state.switches; break;
            case REFRESH_NOT_SUPPORTED: entry.refreshSupported = false; break;
            case REFRESH_LOST:
            {
                // mounted again with the retries, from now
                entry.state.mounted = false;
                ++entry.state.losses;
                entry.state.lastError = detail.IsNULLOrEmpty() ? "the mount of the repository \"" + repository.id + "\" is gone" : detail;
                entry.state.nextAttemptMs = nowMs;
                entry.state.nextRefreshMs = 0;
                break;
            }
            default: break;
        }
    }

    switch ( outcome )
    {
        case REFRESH_SWITCHED:
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The repository \"" << repository.id << "\" serves a newer release" <<
                ( detail.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + detail ) );
            Raise( RepositoryRefreshedEvent, repository.id );
            break;
        }
        case REFRESH_FAILED:
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The repository \"" << repository.id << "\" could not be checked for a newer release, the release it serves stays: " << detail );
            break;
        }
        case REFRESH_LOST:
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceMounts: The mount of the repository \"" << repository.id << "\" is gone, it is mounted again: " << detail );
            m_vfs.UnmountArchiveByName( repository.GetArchiveName() );
            Raise( RepositoryUnavailableEvent, repository.id );
            TryMount( index, nowMs );
            break;
        }
        case REFRESH_NOT_SUPPORTED:
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateServiceMounts: The repository \"" << repository.id << "\" of the type \"" << repository.type <<
                "\" cannot be refreshed: a newer release is noticed after a restart of the service" );
            break;
        }
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::Raise( const CORE::CEvent& eventId, const CORE::CString& repositoryId )
{GUCEF_TRACE;

    CORE::TCloneableString data( repositoryId );
    NotifyObservers( eventId, &data );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::MountRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    if ( m_vfs.MountArchive( repository.GetArchiveSettings() ) )
        return true;
    const CORE::CString reason = m_vfs.GetLastMountFailureReason();
    error = "the repository \"" + repository.id + "\" (" + repository.GetSourceUri() + ") cannot be mounted as an archive of the type \"" +
            repository.type + "\"" + ( reason.IsNULLOrEmpty() ? CORE::CString( "; the log of the VFS has the reason" ) : ": " + reason );
    return false;
}

/*-------------------------------------------------------------------------*/

CUpdateServiceMounts::TRefreshOutcome
CUpdateServiceMounts::RefreshRepositoryArchive( const CUpdateRepositorySettings& repository, CORE::CString& detail )
{GUCEF_TRACE;

    // the archive of the mount says what its source did: only a change of the release is an event, and a type that has
    // no source to follow is not asked again
    if ( m_vfs.GetMountedArchive( repository.GetArchiveName() ).IsNULL() )
    {
        detail = "the mount \"" + repository.GetArchiveName() + "\" is not in the VFS";
        return REFRESH_LOST;
    }
    CORE::CString reason;
    const VFS::TRefreshResult result = m_vfs.RefreshArchiveWithResult( repository.GetArchiveName(), reason );
    switch ( result )
    {
        case VFS::REFRESH_CHANGED:
        {
            detail = reason;
            return REFRESH_SWITCHED;
        }
        case VFS::REFRESH_UNCHANGED:
        {
            detail = reason;
            return REFRESH_UNCHANGED;
        }
        case VFS::REFRESH_UNSUPPORTED:
        {
            detail = "the archive of the type \"" + repository.type + "\" follows no source: it has no refresh";
            return REFRESH_NOT_SUPPORTED;
        }
        default:
        {
            detail = reason;
            return REFRESH_FAILED;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::UnmountRepositories( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        bool mounted = false;
        {
            MT::CScopeMutex lock( m_lock );
            mounted = m_repositories[ i ].state.mounted;
            m_repositories[ i ].state.mounted = false;
        }
        if ( mounted )
            m_vfs.UnmountArchiveByName( m_settings.repositories[ i ].GetArchiveName() );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::UnmountInstalls( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    {
        MT::CScopeMutex lock( m_lock );
        names = m_mountedInstalls;
        m_mountedInstalls.clear();
    }
    for ( size_t i=0; i<names.size(); ++i )
        m_vfs.UnmountArchiveByName( names[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::UnmountAll( void )
{GUCEF_TRACE;

    UnmountRepositories();
    UnmountInstalls();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::AreInstallRootsMounted( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_mountedInstalls.size() == m_settings.targets.size() && !m_mountedInstalls.empty();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::IsRepositoryMounted( const CORE::CString& repositoryId ) const
{GUCEF_TRACE;

    SRepositoryState state;
    return GetRepositoryState( repositoryId, state ) && state.mounted;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::GetRepositoryState( const CORE::CString& repositoryId, SRepositoryState& state ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        if ( m_repositories[ i ].state.id == repositoryId )
        {
            state = m_repositories[ i ].state;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::GetRepositoryStates( TRepositoryStateVector& states ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    states.clear();
    for ( size_t i=0; i<m_repositories.size(); ++i )
        states.push_back( m_repositories[ i ].state );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::IsTargetAvailable( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    const CUpdateServiceTargetSettings* target = m_settings.FindTarget( targetId );
    if ( GUCEF_NULL == target )
        return false;
    // a target with sources of its own and no repository is the application's business
    if ( target->repositories.empty() )
        return true;
    for ( size_t i=0; i<target->repositories.size(); ++i )
        if ( IsRepositoryMounted( target->repositories[ i ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceMounts::GetUnavailableTargets( CORE::CString::StringVector& targetIds ) const
{GUCEF_TRACE;

    targetIds.clear();
    for ( size_t i=0; i<m_settings.targets.size(); ++i )
        if ( !IsTargetAvailable( m_settings.targets[ i ].target.id ) )
            targetIds.push_back( m_settings.targets[ i ].target.id );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateServiceMounts::DescribeUnavailability( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    if ( IsTargetAvailable( targetId ) )
        return CORE::CString::Empty;
    const CUpdateServiceTargetSettings* target = m_settings.FindTarget( targetId );
    if ( GUCEF_NULL == target )
        return "the target \"" + targetId + "\" is not known";
    CORE::CString text;
    for ( size_t i=0; i<target->repositories.size(); ++i )
    {
        SRepositoryState state;
        if ( !GetRepositoryState( target->repositories[ i ], state ) )
            continue;
        if ( !text.IsNULLOrEmpty() )
            text += "; ";
        text += state.lastError.IsNULLOrEmpty() ? "the repository \"" + state.id + "\" is not mounted yet" : state.lastError;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceMounts::IsTargetSourceAvailable( const CORE::CString& targetId, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( GUCEF_NULL == m_settings.FindTarget( targetId ) || IsTargetAvailable( targetId ) )
        return true;
    reason = DescribeUnavailability( targetId );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateServiceMounts::GetTargetSourceLossCount( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    const CUpdateServiceTargetSettings* target = m_settings.FindTarget( targetId );
    if ( GUCEF_NULL == target )
        return 0;
    UInt64 losses = 0;
    for ( size_t i=0; i<target->repositories.size(); ++i )
    {
        SRepositoryState state;
        if ( GetRepositoryState( target->repositories[ i ], state ) )
            losses += state.losses;
    }
    return losses;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateServiceMounts::RefreshOutcomeToString( TRefreshOutcome outcome )
{GUCEF_TRACE;

    switch ( outcome )
    {
        case REFRESH_UNCHANGED: return "unchanged";
        case REFRESH_SWITCHED: return "switched";
        case REFRESH_FAILED: return "failed";
        case REFRESH_LOST: return "lost";
        case REFRESH_NOT_SUPPORTED: return "notSupported";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateServiceMounts::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateServiceMounts";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
