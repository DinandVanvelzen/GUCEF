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

#include <algorithm>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEFILE_H
#include "gucefPATCHER_CHealthProbeFile.h"
#define GUCEF_PATCHER_CHEALTHPROBEFILE_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEFILE_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#include "gucefPATCHER_CHealthProbeProcess.h"
#define GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEPROCESS_H ? */

#include "gucefPRODMAN_CUpdateTarget.h"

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

const CORE::CEvent CUpdateTarget::StateChangedEvent = "GUCEF::PRODMAN::CUpdateTarget::StateChangedEvent";
const CORE::CEvent CUpdateTarget::JobEndedEvent = "GUCEF::PRODMAN::CUpdateTarget::JobEndedEvent";

static const UInt64 DefaultProcessHealthMinimumRunningMs = 1000;

typedef PATCHER::CProductUpdaterEvents TE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetParam( const CORE::CString::StringMap& params, const char* name )
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = params.find( name );
    return i == params.end() ? CORE::CString::Empty : (*i).second;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateTarget::SPackDeltaSummary::SPackDeltaSummary( void )
    : enabled( false )
    , packsApplied( 0 )
    , packsFellBack( 0 )
    , bytesSaved( 0 )
    , packsMaintained( 0 )
    , lastFallbackDetail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateTarget::SStatus::SStatus( void )
    : id()
    , product()
    , channel()
    , state( TARGETSTATE_NOT_INSTALLED )
    , busy( false )
    , job( TARGETJOB_NONE )
    , jobTag()
    , phase( TE::PHASE_IDLE )
    , installedSequence( 0 )
    , installedVersion()
    , installedManifestSha256()
    , external( false )
    , handedOver( false )
    , preparedSequence( 0 )
    , availableSequence( 0 )
    , availableVersion()
    , lastError()
    , bytesDone( 0 )
    , bytesTotal( 0 )
    , jobsEnded( 0 )
    , forcePush( FLEETFORCEPUSH_REFUSE )
    , packDeltas()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateTarget::SJobEnd::SJobEnd( void )
    : serial( 0 )
    , targetId()
    , job( TARGETJOB_NONE )
    , tag()
    , success( false )
    , cancelled( false )
    , outcome( TE::OUTCOME_NONE )
    , phase( TE::PHASE_IDLE )
    , error()
    , targetSequence( 0 )
    , targetVersion()
    , manifestSha256()
    , installedSequence( 0 )
    , state( TARGETSTATE_NOT_INSTALLED )
    , damagedFileCount( 0 )
    , damagedFiles()
    , packDeltas()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::RegisterEvents( void )
{GUCEF_TRACE;

    StateChangedEvent.Initialize();
    JobEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CUpdateTarget::CUpdateTarget( const CUpdateTargetSettings& settings      ,
                              CORE::CIServiceControl* serviceControl     ,
                              IUpdateHealthProbeFactory* probeFactory    ,
                              CORE::PulseGeneratorPtr pulseGenerator     )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
    , PATCHER::IUpdateTargetControl()
    , m_settings( settings )
    , m_control( settings, serviceControl )
    , m_probeFactory( probeFactory )
    , m_probe( GUCEF_NULL )
    , m_probeFromFactory( false )
    , m_dependents()
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_hasJob( false )
    , m_job( TARGETJOB_NONE )
    , m_jobTag()
    , m_applyPending( false )
    , m_applyPendingTag()
    , m_autoApply( true )
    , m_status()
    , m_hasJobEnd( false )
    , m_lastJobEnd()
    , m_installLock()
    , m_lockBusyLogged( false )
    , m_lockBusy( false )
    , m_selfUpdateLauncher( GUCEF_NULL )
    , m_handedOver( false )
    , m_handedOverMs( 0 )
    , m_handOverTimeoutMs( DefaultSelfUpdateHandOverTimeoutMs )
    , m_updater( pulseGenerator )
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
    m_updater.SetSettings( settings.GetUpdaterSettings() );
    m_updater.SetTargetControl( this );
    m_status.id = settings.id;
    m_status.product = settings.product;
    m_status.channel = settings.channel;
    m_status.forcePush = settings.forcePush;
    m_status.packDeltas.enabled = settings.engine.packDelta.enabled;
    RefreshBaseState( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CUpdateTarget::~CUpdateTarget()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
    RequestCancellation();
    AwaitJob( -1 );
    m_updater.SetHealthProbe( GUCEF_NULL );
    ReleaseHealthProbe();
}

/*-------------------------------------------------------------------------*/

const CUpdateTargetSettings&
CUpdateTarget::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateTarget::GetId( void ) const
{GUCEF_TRACE;

    return m_settings.id;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::CheckAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return StartJob( TARGETJOB_CHECK, tag, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::PrepareAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return StartJob( TARGETJOB_PREPARE, tag, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::ApplyAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return StartJob( TARGETJOB_APPLY, tag, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::VerifyAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return StartJob( TARGETJOB_VERIFY, tag, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::RepairAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return StartJob( TARGETJOB_REPAIR, tag, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::UpdateAsync( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    if ( !StartJob( TARGETJOB_PREPARE, tag, reason ) )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_applyPending = true;
    m_applyPendingTag = tag;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::IsApplyPending( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_applyPending && !m_hasJob && 0 != m_status.preparedSequence;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::StartPendingApply( CORE::CString* reason )
{GUCEF_TRACE;

    CORE::CString tag;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_applyPending || m_hasJob || 0 == m_status.preparedSequence )
        {
            if ( GUCEF_NULL != reason )
                *reason = "no prepared release waits for its apply";
            return false;
        }
        tag = m_applyPendingTag;
    }
    if ( !StartJob( TARGETJOB_APPLY, tag, reason ) )
        return false;
    ClearPendingApply();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::ClearPendingApply( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_applyPending = false;
    m_applyPendingTag.Clear();
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::SetAutoApply( bool autoApply )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_autoApply = autoApply;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::StartJob( TJob job, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( m_hasJob || m_updater.IsBusy() )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the target \"" + m_settings.id + "\" runs a job (" + JobToString( m_job ) + ")";
            return false;
        }
        if ( m_handedOver )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the apply of the target \"" + m_settings.id + "\" is with the helper of the self update";
            return false;
        }
    }

    if ( TARGETJOB_APPLY == job && m_settings.selfUpdate )
        return StartSelfUpdate( tag, reason );

    // the files of the running service are not replaced under it: a repair of the service itself is the verb, run beside it
    if ( TARGETJOB_REPAIR == job && m_settings.selfUpdate )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the target \"" + m_settings.id + "\" is the update service itself: it is not repaired while it runs";
        return false;
    }

    if ( TARGETJOB_APPLY == job || TARGETJOB_RECOVER == job )
    {
        CORE::CString error;
        if ( !BuildHealthProbe( NowUtcMs(), error ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the target \"" + m_settings.id + "\" has no health probe: " + error;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateTarget(" << m_settings.id << "): no health probe, the job is not started: " << error );
            return false;
        }
        // whoever else changes the active release of the install (a package upgrade) holds this while it does
        if ( !TakeInstallLock( reason ) )
        {
            m_updater.SetHealthProbe( GUCEF_NULL );
            ReleaseHealthProbe();
            return false;
        }
    }

    // a repair changes the install as an apply does, without a health gate
    if ( TARGETJOB_REPAIR == job && !TakeInstallLock( reason ) )
        return false;

    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    switch ( job )
    {
        case TARGETJOB_VERIFY: future = m_updater.VerifyAsync(); break;
        case TARGETJOB_REPAIR: future = m_updater.RepairAsync(); break;
        case TARGETJOB_CHECK: future = m_updater.CheckAsync(); break;
        case TARGETJOB_PREPARE: future = m_updater.PrepareAsync(); break;
        case TARGETJOB_APPLY: future = m_updater.ApplyAsync(); break;
        case TARGETJOB_RECOVER: future = m_updater.RecoverAsync(); break;
        default:
        {
            if ( GUCEF_NULL != reason )
                *reason = "no such job";
            return false;
        }
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_future = future;
        m_hasJob = true;
        m_job = job;
        m_jobTag = tag;
        m_status.busy = true;
        m_status.job = job;
        m_status.jobTag = tag;
        m_status.phase = TE::PHASE_IDLE;
        if ( TARGETJOB_PREPARE == job )
        {
            m_status.state = TARGETSTATE_PREPARING;
            m_status.bytesDone = 0;
            m_status.bytesTotal = 0;
        }
        else
        if ( TARGETJOB_APPLY == job || TARGETJOB_RECOVER == job || TARGETJOB_REPAIR == job )
        {
            m_status.state = TARGETSTATE_APPLYING;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): " << JobToString( job ) << " started" <<
        ( tag.IsNULLOrEmpty() ? CORE::CString::Empty : " for " + tag ) );
    RaiseStateChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::SetSelfUpdateLauncher( ISelfUpdateLauncher* launcher )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_selfUpdateLauncher = launcher;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::SetSelfUpdateHandOverTimeoutMs( UInt64 timeoutMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_handOverTimeoutMs = timeoutMs;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::TakeInstallLock( CORE::CString* reason )
{GUCEF_TRACE;

    if ( m_settings.installLockPath.IsNULLOrEmpty() || !CInstallUpdateLock::IsSupported() )
        return true;

    const CInstallUpdateLock::TOutcome outcome = m_installLock.TryAcquire( m_settings.installLockPath, 0 );
    {
        MT::CScopeMutex lock( m_lock );
        m_lockBusy = CInstallUpdateLock::OUTCOME_BUSY == outcome;
    }
    if ( CInstallUpdateLock::OUTCOME_TAKEN == outcome )
    {
        m_lockBusyLogged = false;
        return true;
    }
    const CORE::CString why = CInstallUpdateLock::OUTCOME_BUSY == outcome ?
        "an install script or another updater holds the update lock \"" + m_settings.installLockPath + "\" of the target \"" + m_settings.id + "\": the apply waits for it" :
        "the update lock \"" + m_settings.installLockPath + "\" of the target \"" + m_settings.id + "\" cannot be opened";
    if ( GUCEF_NULL != reason )
        *reason = why;
    // once per wait: the pending apply is tried again on every tick of the owner
    if ( !m_lockBusyLogged )
    {
        m_lockBusyLogged = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): " << why );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::ReleaseInstallLock( void )
{GUCEF_TRACE;

    m_installLock.Release();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::StartSelfUpdate( const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    ISelfUpdateLauncher* launcher = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        launcher = m_selfUpdateLauncher;
    }
    if ( GUCEF_NULL == launcher )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the target \"" + m_settings.id + "\" is a self update and this process has no helper to apply it";
        return false;
    }

    // not while an install script has the install: the helper would find it busy and the service would be out of the way for nothing
    if ( !m_settings.installLockPath.IsNULLOrEmpty() && CInstallUpdateLock::IsSupported() )
    {
        CInstallUpdateLock probe;
        const CInstallUpdateLock::TOutcome outcome = probe.TryAcquire( m_settings.installLockPath, 0 );
        {
            MT::CScopeMutex lock( m_lock );
            m_lockBusy = CInstallUpdateLock::OUTCOME_BUSY == outcome;
        }
        if ( CInstallUpdateLock::OUTCOME_TAKEN != outcome )
        {
            if ( GUCEF_NULL != reason )
                *reason = "an install script or another updater holds the update lock \"" + m_settings.installLockPath + "\" of the target \"" + m_settings.id + "\": the apply waits for it";
            return false;
        }
    }

    CORE::CString error;
    if ( !launcher->LaunchSelfUpdate( m_settings, error ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the helper of the self update of \"" + m_settings.id + "\" cannot be started: " + error;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateTarget(" << m_settings.id << "): the helper of the self update cannot be started: " << error );
        return false;
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_handedOver = true;
        m_handedOverMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        m_applyPending = false;
        m_applyPendingTag.Clear();
        m_status.busy = true;
        m_status.job = TARGETJOB_APPLY;
        m_status.jobTag = tag;
        m_status.handedOver = true;
        m_status.state = TARGETSTATE_APPLYING;
        m_status.lastError.Clear();
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): the apply is with the helper of the self update" <<
        ( tag.IsNULLOrEmpty() ? CORE::CString::Empty : " for " + tag ) );
    RaiseStateChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::BuildHealthProbe( UInt64 nowUtcMs, CORE::CString& error )
{GUCEF_TRACE;

    m_updater.SetHealthProbe( GUCEF_NULL );
    ReleaseHealthProbe();
    error.Clear();

    switch ( m_settings.healthType )
    {
        case CUpdateTargetSettings::HEALTHTYPE_NONE:
        {
            return true;
        }
        case CUpdateTargetSettings::HEALTHTYPE_FILE:
        {
            CORE::CString path = GetParam( m_settings.healthParams, "path" );
            if ( path.IsNULLOrEmpty() )
            {
                const CORE::CString relative = GetParam( m_settings.healthParams, "relativePath" );
                if ( relative.IsNULLOrEmpty() )
                {
                    error = "a file health check needs the parameter \"path\" or \"relativePath\"";
                    return false;
                }
                const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( m_settings.installRoot );
                path = PATCHER::CReleaseRepository::JoinVfsPath( PATCHER::CApplyTransaction::GetContentRoot( root, m_settings.applyMode ), relative );
            }
            m_probe = GUCEF_NEW PATCHER::CHealthProbeFile( path, nowUtcMs );
            m_probeFromFactory = false;
            break;
        }
        case CUpdateTargetSettings::HEALTHTYPE_PROCESS:
        {
            CORE::CString directory = GetParam( m_settings.healthParams, "directory" );
            if ( directory.IsNULLOrEmpty() )
                directory = m_settings.processImageDirectory;
            if ( directory.IsNULLOrEmpty() )
            {
                const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( m_settings.installRoot );
                if ( !VFS::CVfsGlobal::Instance()->GetVfs().GetActualFilePath( root, directory ) || directory.IsNULLOrEmpty() )
                {
                    error = "the install \"" + root + "\" has no path on the file system for a process health check; give the parameter \"directory\"";
                    return false;
                }
            }
            UInt64 minimumRunningMs = DefaultProcessHealthMinimumRunningMs;
            const CORE::CString minimum = GetParam( m_settings.healthParams, "minimumRunningMs" );
            if ( !minimum.IsNULLOrEmpty() )
                minimumRunningMs = CORE::StringToUInt64( minimum, DefaultProcessHealthMinimumRunningMs );
            m_probe = GUCEF_NEW PATCHER::CHealthProbeProcess( directory, minimumRunningMs );
            m_probeFromFactory = false;
            break;
        }
        case CUpdateTargetSettings::HEALTHTYPE_EXTERNAL:
        {
            if ( GUCEF_NULL == m_probeFactory )
            {
                error = "the health check is external but no probe factory is given";
                return false;
            }
            m_probe = m_probeFactory->CreateHealthProbe( m_settings, nowUtcMs, error );
            if ( GUCEF_NULL == m_probe )
            {
                if ( error.IsNULLOrEmpty() )
                    error = "the probe factory made no probe";
                return false;
            }
            m_probeFromFactory = true;
            break;
        }
        default:
        {
            error = "the health type is not known";
            return false;
        }
    }
    m_updater.SetHealthProbe( m_probe );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::ReleaseHealthProbe( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_probe )
        return;
    if ( m_probeFromFactory )
    {
        if ( GUCEF_NULL != m_probeFactory )
            m_probeFactory->DestroyHealthProbe( m_probe );
    }
    else
    {
        GUCEF_DELETE m_probe;
    }
    m_probe = GUCEF_NULL;
    m_probeFromFactory = false;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::Recover( CORE::CString* reason )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( m_hasJob || m_updater.IsBusy() )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the target \"" + m_settings.id + "\" runs a job";
            return false;
        }
    }
    CORE::CString error;
    if ( !BuildHealthProbe( NowUtcMs(), error ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the target \"" + m_settings.id + "\" has no health probe: " + error;
        return false;
    }
    // only an apply that was interrupted changes the install again: without its journal there is nothing to decide and no lock to take
    const bool journalLeft = VFS::CVfsGlobal::Instance()->GetVfs().FileExists(
        PATCHER::CApplyTransaction::GetJournalPath( PATCHER::CReleaseRepository::NormaliseVfsPath( m_settings.installRoot ) ) );
    if ( journalLeft && !TakeInstallLock( reason ) )
    {
        m_updater.SetHealthProbe( GUCEF_NULL );
        ReleaseHealthProbe();
        return false;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_job = TARGETJOB_RECOVER;
        m_jobTag.Clear();
        m_status.busy = true;
        m_status.job = TARGETJOB_RECOVER;
        m_status.jobTag.Clear();
    }

    PATCHER::CProductUpdater::SJobResult result;
    m_updater.Recover( result );

    // the apply that was interrupted had stopped the target and its dependents: what the recovery left runs again
    if ( result.success && ( TE::OUTCOME_RECOVERED_ROLLED_BACK == result.outcome || TE::OUTCOME_RECOVERED_COMMITTED == result.outcome ||
                             TE::OUTCOME_RECOVERED_DISCARDED_STAGE == result.outcome ) )
    {
        CORE::CString why;
        if ( !StartTarget( why ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateTarget(" << m_settings.id << "): after the recovery the target does not start: " << why );
    }
    FinishJob( result );
    if ( !result.success && GUCEF_NULL != reason )
        *reason = result.error;
    return result.success;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::SetContentUpdateRegistry( const PATCHER::CContentUpdateRegistry* registry )
{GUCEF_TRACE;

    m_updater.SetContentUpdateRegistry( registry );
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::RequestCancellation( void )
{GUCEF_TRACE;

    m_updater.RequestCancellation();
    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_hasJob )
            return;
        future = m_future;
    }
    future.RequestCancellation();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::AwaitJob( Int32 timeoutMs )
{GUCEF_TRACE;

    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_hasJob )
            return true;
        future = m_future;
    }

    // polled: a future that is not ready when its wait times out throws
    const UInt64 start = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
    while ( !future.IsReady() )
    {
        if ( timeoutMs >= 0 && CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - start >= (UInt64) timeoutMs )
            return false;
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::Update( UInt64 nowUtcMs )
{GUCEF_TRACE;

    bool hasJob = false;
    TJob job = TARGETJOB_NONE;
    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    {
        MT::CScopeMutex lock( m_lock );
        hasJob = m_hasJob;
        job = m_job;
        if ( hasJob )
            future = m_future;
    }

    if ( hasJob )
    {
        if ( future.IsReady() && !m_updater.IsBusy() )
        {
            FinishJob( m_updater.GetLastResult() );
        }
        else
        {
            const PATCHER::CProductUpdater::SProgress progress = m_updater.GetProgress();
            bool changed = false;
            {
                MT::CScopeMutex lock( m_lock );
                if ( m_status.phase != progress.phase )
                {
                    m_status.phase = progress.phase;
                    changed = true;
                }
                if ( TARGETJOB_PREPARE == job && TE::PHASE_TRANSFER == progress.phase &&
                     ( m_status.bytesDone != progress.bytesDone || m_status.bytesTotal != progress.bytesTotal ) )
                {
                    m_status.bytesDone = progress.bytesDone;
                    m_status.bytesTotal = progress.bytesTotal;
                    changed = true;
                }
                if ( TARGETJOB_APPLY == job || TARGETJOB_RECOVER == job || TARGETJOB_REPAIR == job )
                {
                    const TState state = TE::PHASE_HEALTH == progress.phase ? TARGETSTATE_VERIFYING : TARGETSTATE_APPLYING;
                    if ( state != m_status.state )
                    {
                        m_status.state = state;
                        changed = true;
                    }
                }
            }
            if ( changed )
                RaiseStateChanged();
        }
    }

    bool handOverExpired = false;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_handedOver && CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - m_handedOverMs >= m_handOverTimeoutMs )
        {
            m_handedOver = false;
            m_status.handedOver = false;
            m_status.busy = false;
            m_status.job = TARGETJOB_NONE;
            m_status.jobTag.Clear();
            m_status.lastError = "the helper of the self update did not stop this process in time";
            handOverExpired = true;
        }
    }
    if ( handOverExpired )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): the helper of the self update did not stop this process in time: the target is read again" );
        RefreshBaseState( GUCEF_NULL );
        RaiseStateChanged();
    }

    bool autoApply = false;
    {
        MT::CScopeMutex lock( m_lock );
        autoApply = m_autoApply && m_applyPending && !m_hasJob && 0 != m_status.preparedSequence;
    }
    if ( autoApply && IsApplyAllowedNow( nowUtcMs ) )
        StartPendingApply( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::FinishJob( const PATCHER::CProductUpdater::SJobResult& result )
{GUCEF_TRACE;

    TJob job = TARGETJOB_NONE;
    CORE::CString tag;
    {
        MT::CScopeMutex lock( m_lock );
        job = m_job;
        tag = m_jobTag;
    }

    // the probe served the job and goes with it, and the install is free for others again
    if ( TARGETJOB_APPLY == job || TARGETJOB_RECOVER == job )
    {
        m_updater.SetHealthProbe( GUCEF_NULL );
        ReleaseHealthProbe();
        ReleaseInstallLock();
    }
    else
    if ( TARGETJOB_REPAIR == job )
    {
        ReleaseInstallLock();
    }

    // what a prepare verified: the bytes of the manifest it staged for, as the engine keeps them
    CORE::CString manifestSha256;
    if ( TARGETJOB_PREPARE == job && result.success && TE::OUTCOME_PREPARED == result.outcome )
    {
        const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( m_settings.installRoot );
        const CORE::CString path = PATCHER::CApplyTransaction::GetPatchDir( root ) + '/' + PATCHER::CProductUpdater::TargetManifestFileName;
        CORE::CDynamicBuffer bytes;
        if ( PATCHER::CVfsDocumentFile::LOAD_OK == PATCHER::CVfsDocumentFile::LoadBytes( VFS::CVfsGlobal::Instance()->GetVfs(), path, bytes ) )
            manifestSha256 = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): the staged manifest \"" << path << "\" cannot be read" );
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_hasJob = false;
        m_job = TARGETJOB_NONE;
        m_jobTag.Clear();
        m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
        m_status.busy = false;
        m_status.job = TARGETJOB_NONE;
        m_status.jobTag.Clear();
        m_status.phase = TE::PHASE_IDLE;
        ++m_status.jobsEnded;
        m_status.lastError = result.success ? CORE::CString::Empty : result.error;
        if ( result.hasManifest )
        {
            m_status.availableSequence = result.targetSequence;
            m_status.availableVersion = result.targetVersion;
        }
        if ( TARGETJOB_PREPARE == job )
        {
            m_status.bytesDone = result.transfer.bytesDone;
            m_status.bytesTotal = result.transfer.bytesTotal;
            // a prepare that staged nothing has nothing to apply
            if ( !( result.success && TE::OUTCOME_PREPARED == result.outcome ) )
            {
                m_applyPending = false;
                m_applyPendingTag.Clear();
            }
        }
    }

    // what a verify or repair found says nothing of the release the sources hold: the state is read from the install
    RefreshBaseState( TARGETJOB_VERIFY == job || TARGETJOB_REPAIR == job ? GUCEF_NULL : &result );

    // the packs of the release: made from deltas, or fetched whole and why
    SPackDeltaSummary packSummary;
    packSummary.enabled = m_settings.engine.packDelta.enabled;
    for ( size_t p=0; p<result.packs.size(); ++p )
    {
        if ( result.packs[ p ].applied )
        {
            ++packSummary.packsApplied;
            packSummary.bytesSaved += result.packs[ p ].GetSavedBytes();
        }
        else
        {
            ++packSummary.packsFellBack;
            packSummary.lastFallbackDetail = result.packs[ p ].detail;
        }
    }
    packSummary.packsMaintained = result.packsMaintained;
    {
        MT::CScopeMutex lock( m_lock );
        m_status.packDeltas.packsApplied += packSummary.packsApplied;
        m_status.packDeltas.packsFellBack += packSummary.packsFellBack;
        m_status.packDeltas.bytesSaved += packSummary.bytesSaved;
        m_status.packDeltas.packsMaintained += packSummary.packsMaintained;
        if ( !packSummary.lastFallbackDetail.IsNULLOrEmpty() )
            m_status.packDeltas.lastFallbackDetail = packSummary.lastFallbackDetail;
    }

    SJobEnd end;
    end.packDeltas = packSummary;
    end.targetId = m_settings.id;
    end.damagedFileCount = (UInt32) result.damagedFiles.size();
    for ( size_t d=0; d<result.damagedFiles.size() && d<MaxReportedDamagedFiles; ++d )
        end.damagedFiles.push_back( result.damagedFiles[ d ] );
    end.job = job;
    end.tag = tag;
    end.success = result.success;
    end.cancelled = result.cancelled;
    end.outcome = result.outcome;
    end.phase = result.phase;
    end.error = result.error;
    end.targetSequence = result.targetSequence;
    end.targetVersion = result.targetVersion;
    end.manifestSha256 = manifestSha256;
    {
        MT::CScopeMutex lock( m_lock );
        end.installedSequence = m_status.installedSequence;
        end.state = m_status.state;
        m_lastJobEnd = end;
        m_hasJobEnd = true;
    }

    if ( result.success )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): " << JobToString( job ) << " ended: " <<
            TE::OutcomeToString( result.outcome ) << ", the target is " << StateToString( end.state ) );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTarget(" << m_settings.id << "): " << JobToString( job ) << " ended: " <<
            TE::OutcomeToString( result.outcome ) << " (" << result.error << "), the target is " << StateToString( end.state ) );
    }

    TJobEndData endData( end );
    NotifyObserversFromThread( JobEndedEvent, &endData );
    RaiseStateChanged();
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::RefreshBaseState( const PATCHER::CProductUpdater::SJobResult* result )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( m_settings.installRoot );
    CORE::CString codec = m_settings.engine.documentCodec;
    if ( codec.IsNULLOrEmpty() )
        codec = PATCHER::CProductUpdaterSettings::DefaultDocumentCodec;

    PATCHER::CInstallStateStore store( root, codec );
    PATCHER::CInstallState installState;
    PATCHER::CInstallStateStore::TLoadSource loadSource = PATCHER::CInstallStateStore::LOADED_NONE;
    const bool loaded = store.Load( installState, loadSource );
    const bool journalLeft = vfs.FileExists( PATCHER::CApplyTransaction::GetJournalPath( root ) );
    UInt64 prepared = 0;
    const bool hasPrepared = m_updater.HasPreparedRelease( &prepared );

    // what the next job will make of the active release: an install of others (a package) is the baseline
    if ( loaded && !journalLeft && PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE == m_settings.applyMode )
    {
        const PATCHER::CExternalInstall::SInspection inspection = PATCHER::CExternalInstall::Inspect( PATCHER::CApplyTransaction::GetCurrentDir( root ) );
        PATCHER::CExternalInstall::TVerdict verdict = PATCHER::CExternalInstall::VERDICT_NO_CHANGE;
        PATCHER::CExternalInstall::Reconcile( inspection, installState, verdict );
    }
    const bool external = installState.IsExternal();
    // a release the engine accepted before stands over an install of others: it is not offered again
    UInt64 baselineSequence = installState.sequence;
    if ( external )
        baselineSequence = std::max( baselineSequence, installState.GetHighestAcceptedSequence( m_settings.product, m_settings.channel ) );

    MT::CScopeMutex lock( m_lock );
    if ( loaded )
    {
        m_status.installedSequence = installState.sequence;
        m_status.installedVersion = external ? CORE::CString( "external" ) : installState.version;
        m_status.installedManifestSha256 = external ? CORE::CString::Empty : installState.manifestSha256;
        m_status.external = external;
    }
    m_status.preparedSequence = hasPrepared ? prepared : 0;

    TState state = TARGETSTATE_NOT_INSTALLED;
    if ( !loaded )
    {
        state = TARGETSTATE_FAILED;
        if ( m_status.lastError.IsNULLOrEmpty() )
            m_status.lastError = "the install state of \"" + root + "\" cannot be read: the install needs a repair";
    }
    else
    if ( journalLeft )
    {
        state = TARGETSTATE_FAILED;
        if ( m_status.lastError.IsNULLOrEmpty() )
            m_status.lastError = "an apply of \"" + root + "\" was interrupted: it needs a recovery";
    }
    else
    if ( hasPrepared )
    {
        state = TARGETSTATE_PREPARED;
    }
    else
    if ( GUCEF_NULL != result && !result->success && !result->cancelled && !result->hasManifest &&
         ( TE::PHASE_CHECK == result->phase || TE::PHASE_IDLE == result->phase ) )
    {
        // no source holds a sound release
        state = TARGETSTATE_UNAVAILABLE;
    }
    else
    if ( 0 != m_status.availableSequence && m_status.availableSequence > baselineSequence &&
         !( ( installState.HasInstalledRelease() || external ) && installState.IsSequenceBad( m_settings.product, m_settings.channel, m_status.availableSequence ) ) )
    {
        state = TARGETSTATE_UPDATE_AVAILABLE;
    }
    else
    if ( installState.HasInstalledRelease() || external )
    {
        state = TARGETSTATE_READY;
    }
    m_status.state = state;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::Refresh( void )
{GUCEF_TRACE;

    if ( IsBusy() )
        return;
    RefreshBaseState( GUCEF_NULL );
    RaiseStateChanged();
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::RaiseStateChanged( void )
{GUCEF_TRACE;

    TStatusData data( GetStatus() );
    NotifyObserversFromThread( StateChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::IsApplyAllowedNow( UInt64 nowUtcMs ) const
{GUCEF_TRACE;

    return CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC == m_settings.policy && m_settings.IsInMaintenanceWindow( nowUtcMs );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::IsApplyHeldBackByLock( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lockBusy;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::IsBusy( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hasJob || m_status.busy || m_handedOver;
}

/*-------------------------------------------------------------------------*/

CUpdateTarget::SStatus
CUpdateTarget::GetStatus( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_status;
}

/*-------------------------------------------------------------------------*/

CUpdateTarget::TState
CUpdateTarget::GetState( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_status.state;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::GetLastJobEnd( SJobEnd& jobEnd ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_hasJobEnd )
        return false;
    jobEnd = m_lastJobEnd;
    return true;
}

/*-------------------------------------------------------------------------*/

CFleetNodeTarget
CUpdateTarget::GetFleetTarget( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CFleetNodeTarget target;
    target.product = m_settings.product;
    target.channel = m_settings.channel;
    target.installedSequence = m_status.installedSequence;
    target.installedVersion = m_status.installedVersion;
    target.forcePush = m_settings.forcePush;
    return target;
}

/*-------------------------------------------------------------------------*/

void
CUpdateTarget::SetDependents( const TUpdateTargetPtrVector& dependentsInStopOrder )
{GUCEF_TRACE;

    m_dependents = dependentsInStopOrder;
}

/*-------------------------------------------------------------------------*/

const CUpdateTarget::TUpdateTargetPtrVector&
CUpdateTarget::GetDependents( void ) const
{GUCEF_TRACE;

    return m_dependents;
}

/*-------------------------------------------------------------------------*/

PATCHER::CProductUpdater&
CUpdateTarget::GetUpdater( void )
{GUCEF_TRACE;

    return m_updater;
}

/*-------------------------------------------------------------------------*/

CServiceTargetControl&
CUpdateTarget::GetControl( void )
{GUCEF_TRACE;

    return m_control;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::StopTarget( CORE::CString& reason )
{GUCEF_TRACE;

    // the targets that need this one stop first, in their order; a failure starts again what was stopped
    reason.Clear();
    size_t stopped = 0;
    for ( ; stopped<m_dependents.size(); ++stopped )
    {
        CUpdateTarget* dependent = m_dependents[ stopped ];
        CORE::CString why;
        if ( !dependent->GetControl().StopTarget( why ) )
        {
            reason = "the target \"" + dependent->GetId() + "\", which depends on \"" + m_settings.id + "\", does not stop: " + why;
            break;
        }
    }
    if ( reason.IsNULLOrEmpty() )
    {
        CORE::CString why;
        if ( m_control.StopTarget( why ) )
            return true;
        reason = why;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateTarget(" << m_settings.id << "): the stop for the apply failed, the dependents stopped so far are started again: " << reason );
    while ( stopped > 0 )
    {
        --stopped;
        CORE::CString why;
        if ( !m_dependents[ stopped ]->GetControl().StartTarget( why ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateTarget(" << m_settings.id << "): the dependent \"" << m_dependents[ stopped ]->GetId() << "\" does not start again: " << why );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTarget::StartTarget( CORE::CString& reason )
{GUCEF_TRACE;

    // this target first, then the ones that need it, in the reverse of their stop order
    reason.Clear();
    if ( !m_control.StartTarget( reason ) )
        return false;
    bool allStarted = true;
    for ( size_t i=m_dependents.size(); i>0; --i )
    {
        CUpdateTarget* dependent = m_dependents[ i - 1 ];
        CORE::CString why;
        if ( !dependent->GetControl().StartTarget( why ) )
        {
            allStarted = false;
            reason += ( reason.IsNULLOrEmpty() ? "" : "; " ) + ( "the target \"" + dependent->GetId() + "\", which depends on \"" + m_settings.id + "\", does not start: " + why );
        }
    }
    return allStarted;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateTarget::StateToString( TState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case TARGETSTATE_NOT_INSTALLED: return "notInstalled";
        case TARGETSTATE_UPDATE_AVAILABLE: return "updateAvailable";
        case TARGETSTATE_PREPARING: return "preparing";
        case TARGETSTATE_PREPARED: return "prepared";
        case TARGETSTATE_APPLYING: return "applying";
        case TARGETSTATE_VERIFYING: return "verifying";
        case TARGETSTATE_READY: return "ready";
        case TARGETSTATE_FAILED: return "failed";
        case TARGETSTATE_UNAVAILABLE: return "unavailable";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateTarget::JobToString( TJob job )
{GUCEF_TRACE;

    switch ( job )
    {
        case TARGETJOB_CHECK: return "check";
        case TARGETJOB_PREPARE: return "prepare";
        case TARGETJOB_APPLY: return "apply";
        case TARGETJOB_RECOVER: return "recover";
        case TARGETJOB_VERIFY: return "verify";
        case TARGETJOB_REPAIR: return "repair";
        case TARGETJOB_NONE:
        default: return "none";
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateTarget::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateTarget";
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
