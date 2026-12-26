/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CRATELIMITER_H
#include "gucefCORE_CRateLimiter.h"
#define GUCEF_CORE_CRATELIMITER_H
#endif /* GUCEF_CORE_CRATELIMITER_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CTransferStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CTransferStage::DefaultThreadPoolName = "patcher.io";
const UInt32 CTransferStage::DefaultMaxParallelFiles = 4;
const UInt32 CTransferStage::DefaultChunkSize = 1024 * 1024;
const UInt64 CTransferStage::DefaultFreeSpaceMarginBytes = 64 * 1024 * 1024;
const UInt64 CTransferStage::DefaultSourceDemotionMs = 5 * 60 * 1000;
const CORE::CString CTransferStage::PartSuffix = ".part";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 AwaitSliceInMs = 50;
const UInt64 TickIntervalInMs = 100;
const UInt32 MinChunkSize = 4096;
const UInt32 WaitSliceInMs = 10;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

UInt32
ReadFully( CORE::CIOAccess& access, UInt8* buffer, UInt32 size )
{GUCEF_TRACE;

    UInt32 total = 0;
    while ( total < size )
    {
        UInt32 read = access.Read( buffer + total, 1, size - total );
        if ( 0 == read )
            break;
        total += read;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

bool
WriteFully( CORE::CIOAccess& access, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    UInt32 total = 0;
    while ( total < size )
    {
        UInt32 written = access.Write( data + total, 1, size - total );
        if ( 0 == written )
            return false;
        total += written;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GetFileSize( VFS::CVFS& vfs, const CORE::CString& vfsPath, UInt64& size )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !vfs.FileExists( vfsPath ) || !vfs.GetFileMetaData( vfsPath, metaData ) || !metaData.hasResourceSizeInBytes )
        return false;
    size = metaData.resourceSizeInBytes;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTransferStage::SSettings::SSettings( void )
    : threadPoolName( DefaultThreadPoolName )
    , threads( 0 )
    , maxParallelFiles( DefaultMaxParallelFiles )
    , chunkSize( DefaultChunkSize )
    , bandwidthLimitBytesPerSecond( 0 )
    , retryPolicy()
    , sourceDemotionMs( DefaultSourceDemotionMs )
    , freeSpaceMarginBytes( DefaultFreeSpaceMarginBytes )
    , checkFreeSpace( true )
{GUCEF_TRACE;

    retryPolicy.SetMaxAttempts( 3 );
    retryPolicy.SetBackoffInitialMs( 250 );
    retryPolicy.SetBackoffMaxMs( 10000 );
    retryPolicy.SetJitterPercent( 20 );
}

/*-------------------------------------------------------------------------*/

CTransferStage::SSourceHealth::SSourceHealth( void )
    : prefix()
    , consecutiveFailures( 0 )
    , transientFailures( 0 )
    , verificationFailures( 0 )
    , missingFiles( 0 )
    , filesServed( 0 )
    , bytesServed( 0 )
    , demotedUntilMs( 0 )
    , lastFailureMs( 0 )
    , lastVerificationFailureMs( 0 )
    , lastError()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::SSourceHealth::SSourceHealth( const CORE::CString& sourcePrefix )
    : prefix( sourcePrefix )
    , consecutiveFailures( 0 )
    , transientFailures( 0 )
    , verificationFailures( 0 )
    , missingFiles( 0 )
    , filesServed( 0 )
    , bytesServed( 0 )
    , demotedUntilMs( 0 )
    , lastFailureMs( 0 )
    , lastVerificationFailureMs( 0 )
    , lastError()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::SSourceHealth::IsDemoted( UInt64 nowMs ) const
{GUCEF_TRACE;

    return demotedUntilMs > nowMs;
}

/*-------------------------------------------------------------------------*/

CTransferStage::SProgress::SProgress( void )
    : filesTotal( 0 )
    , filesDone( 0 )
    , filesFetched( 0 )
    , filesCopiedLocally( 0 )
    , filesAlreadyStaged( 0 )
    , filesFailed( 0 )
    , filesInFlight( 0 )
    , bytesTotal( 0 )
    , bytesDone( 0 )
    , bytesFromSources( 0 )
    , bytesCopiedLocally( 0 )
    , retries( 0 )
    , transientFailures( 0 )
    , verificationFailures( 0 )
    , peakChunkBufferBytes( 0 )
    , bytesPerSecond( 0.0 )
    , elapsedMs( 0 )
    , freeSpaceKnown( false )
    , freeSpaceBytes( 0 )
    , requiredBytes( 0 )
    , running( false )
    , paused( false )
    , cancelled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::SFileFailure::SFileFailure( void )
    : path()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::SFileFailure::SFileFailure( const CORE::CString& failedPath, const CORE::CString& failureDetail )
    : path( failedPath )
    , detail( failureDetail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::SItem::SItem( void )
    : path()
    , size( 0 )
    , sha256()
    , localVfsPath()
    , afterFetches( false )
    , stagedVfsPath()
    , partVfsPath()
    , bytesDone( 0 )
    , outcome( ITEM_PENDING )
    , servedBy()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::CTransferStage( void )
    : m_settings()
    , m_sources()
    , m_listener( GUCEF_NULL )
    , m_readHook( GUCEF_NULL )
    , m_cancellationSource()
    , m_hasCancellationSource( false )
    , m_cancel( false )
    , m_paused( false )
    , m_rateLimiter( GUCEF_NULL )
    , m_partSuffix( PartSuffix )
    , m_progress()
    , m_startMs( 0 )
    , m_lastTickMs( 0 )
    , m_failure( FAILURE_NONE )
    , m_lastError()
    , m_failedFiles()
    , m_pendingEvents()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferStage::~CTransferStage()
{GUCEF_TRACE;

    GUCEF_DELETE m_rateLimiter;
    m_rateLimiter = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    if ( m_settings.threadPoolName.IsNULLOrEmpty() )
        m_settings.threadPoolName = DefaultThreadPoolName;
    if ( 0 == m_settings.maxParallelFiles )
        m_settings.maxParallelFiles = 1;
    if ( m_settings.chunkSize < MinChunkSize )
        m_settings.chunkSize = MinChunkSize;
    if ( 0 == m_settings.retryPolicy.GetMaxAttempts() )
        m_settings.retryPolicy.SetMaxAttempts( 1 );
}

/*-------------------------------------------------------------------------*/

const CTransferStage::SSettings&
CTransferStage::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetSources( const CORE::CString::StringVector& sourcePrefixes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TSourceHealthVector sources;
    for ( size_t i=0; i<sourcePrefixes.size(); ++i )
    {
        const CORE::CString prefix = CReleaseRepository::NormaliseVfsPath( sourcePrefixes[ i ] );
        SSourceHealth health( prefix );
        for ( size_t k=0; k<m_sources.size(); ++k )
        {
            if ( m_sources[ k ].prefix == prefix )
            {
                health = m_sources[ k ];
                break;
            }
        }
        sources.push_back( health );
    }
    m_sources = sources;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetSourceHealth( const TSourceHealthVector& sources )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_sources = sources;
    for ( size_t i=0; i<m_sources.size(); ++i )
        m_sources[ i ].prefix = CReleaseRepository::NormaliseVfsPath( m_sources[ i ].prefix );
}

/*-------------------------------------------------------------------------*/

CTransferStage::TSourceHealthVector
CTransferStage::GetSourceHealth( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_sources;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetListener( IUpdateStageListener* listener )
{GUCEF_TRACE;

    m_listener = listener;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetReadHook( ITransferReadHook* readHook )
{GUCEF_TRACE;

    m_readHook = readHook;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SetCancellationSource( const CORE::CFutureResultSource& source )
{GUCEF_TRACE;

    m_cancellationSource = source;
    m_hasCancellationSource = true;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::ClearCancellationSource( void )
{GUCEF_TRACE;

    m_cancellationSource = CORE::CFutureResultSource();
    m_hasCancellationSource = false;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::Pause( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_paused = true;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::Resume( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_paused = false;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::IsPaused( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_paused;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancel = true;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancel;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::PollCancellation( void )
{GUCEF_TRACE;

    if ( m_hasCancellationSource && m_cancellationSource.IsCancellationRequested() )
        RequestCancellation();
    return IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

CTransferStage::SProgress
CTransferStage::GetProgress( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    SProgress progress = m_progress;
    progress.paused = m_paused;
    if ( progress.running )
    {
        progress.elapsedMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - m_startMs;
        if ( progress.elapsedMs > 0 )
            progress.bytesPerSecond = (Float64) ( progress.bytesFromSources + progress.bytesCopiedLocally ) * 1000.0 / (Float64) progress.elapsedMs;
    }
    return progress;
}

/*-------------------------------------------------------------------------*/

CTransferStage::TFailure
CTransferStage::GetFailure( void ) const
{GUCEF_TRACE;

    return m_failure;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTransferStage::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

const CTransferStage::TFileFailureVector&
CTransferStage::GetFailedFiles( void ) const
{GUCEF_TRACE;

    return m_failedFiles;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::NeedsStagedFile( TApplyMode mode, CReleasePlanner::TOperationType type )
{GUCEF_TRACE;

    if ( CApplyJournal::MODE_SIDE_BY_SIDE == mode )
        return CReleasePlanner::OPERATION_DELETE != type;
    return CReleasePlanner::OPERATION_FETCH == type || CReleasePlanner::OPERATION_LOCAL_COPY == type;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::Fail( TFailure failure, const CORE::CString& error )
{GUCEF_TRACE;

    if ( FAILURE_NONE == m_failure )
    {
        m_failure = failure;
        m_lastError = error;
    }
    if ( FAILURE_CANCELLED == failure )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: " << error );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TransferStage: " << error );
    }
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::NoteChunkBuffer( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( bytes > m_progress.peakChunkBufferBytes )
        m_progress.peakChunkBufferBytes = bytes;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::AddItemBytes( SItem& item, UInt64 bytes, bool fromSource )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    item.bytesDone += bytes;
    m_progress.bytesDone += bytes;
    if ( fromSource )
        m_progress.bytesFromSources += bytes;
    else
        m_progress.bytesCopiedLocally += bytes;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::ResetItemBytes( SItem& item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_progress.bytesDone -= item.bytesDone < m_progress.bytesDone ? item.bytesDone : m_progress.bytesDone;
    item.bytesDone = 0;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::QueueEvent( const IUpdateStageListener::SFileEvent& fileEvent )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_listener )
        return;
    MT::CScopeMutex lock( m_lock );
    m_pendingEvents.push_back( fileEvent );
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::DeliverEvents( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_listener )
        return;
    GUCEF::vector< IUpdateStageListener::SFileEvent > events;
    {
        MT::CScopeMutex lock( m_lock );
        events.swap( m_pendingEvents );
    }
    for ( size_t i=0; i<events.size(); ++i )
        m_listener->OnStageFileEvent( events[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::Notify( IUpdateStageListener::TFileEventKind kind   ,
                        const SItem& item                           ,
                        const CORE::CString& source                 ,
                        const CORE::CString& detail                 )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_listener )
        return;
    IUpdateStageListener::SFileEvent fileEvent;
    fileEvent.kind = kind;
    fileEvent.path = item.path;
    fileEvent.source = source;
    fileEvent.bytesTotal = item.size;
    {
        MT::CScopeMutex lock( m_lock );
        fileEvent.bytesDone = item.bytesDone;
    }
    fileEvent.digest = item.sha256;
    fileEvent.detail = detail;
    m_listener->OnStageFileEvent( fileEvent );
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::Tick( bool force, const TItemVector& running )
{GUCEF_TRACE;

    DeliverEvents();
    if ( GUCEF_NULL == m_listener )
        return;
    const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
    if ( !force && now - m_lastTickMs < TickIntervalInMs )
        return;
    m_lastTickMs = now;
    for ( size_t i=0; i<running.size(); ++i )
        Notify( IUpdateStageListener::FILE_TRANSFER_PROGRESS, *running[ i ], CORE::CString::Empty, CORE::CString::Empty );
    m_listener->OnStageProgress();
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::SourceOrder( const GUCEF::set< UInt32 >& mismatchedHere, GUCEF::vector< UInt32 >& order ) const
{GUCEF_TRACE;

    // healthy sources in order of preference, then demoted ones, then those that served this file bad bytes
    order.clear();
    MT::CScopeMutex lock( m_lock );
    const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
    for ( UInt32 pass=0; pass<3; ++pass )
    {
        for ( UInt32 i=0; i<(UInt32) m_sources.size(); ++i )
        {
            const bool mismatched = mismatchedHere.find( i ) != mismatchedHere.end();
            const bool demoted = m_sources[ i ].IsDemoted( now );
            const UInt32 rank = mismatched ? 2 : ( demoted ? 1 : 0 );
            if ( rank == pass )
                order.push_back( i );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::NoteSourceOutcome( UInt32 sourceIndex, TAttempt attempt, UInt64 bytes, const CORE::CString& path, const CORE::CString& error )
{GUCEF_TRACE;

    bool demoted = false;
    CORE::CString prefix;
    {
        MT::CScopeMutex lock( m_lock );
        if ( sourceIndex >= m_sources.size() )
            return;
        SSourceHealth& health = m_sources[ sourceIndex ];
        prefix = health.prefix;
        const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        switch ( attempt )
        {
            case ATTEMPT_OK:
            {
                health.consecutiveFailures = 0;
                ++health.filesServed;
                health.bytesServed += bytes;
                break;
            }
            case ATTEMPT_MISMATCH:
            {
                ++health.consecutiveFailures;
                ++health.verificationFailures;
                health.lastFailureMs = now;
                health.lastVerificationFailureMs = now;
                health.lastError = error;
                health.demotedUntilMs = now + ( m_settings.sourceDemotionMs > 0 ? m_settings.sourceDemotionMs : 1 );
                ++m_progress.verificationFailures;
                demoted = true;
                break;
            }
            case ATTEMPT_TRANSIENT:
            {
                ++health.consecutiveFailures;
                ++health.transientFailures;
                health.lastFailureMs = now;
                health.lastError = error;
                ++m_progress.transientFailures;
                break;
            }
            case ATTEMPT_NOT_FOUND:
            {
                ++health.consecutiveFailures;
                ++health.missingFiles;
                health.lastFailureMs = now;
                health.lastError = error;
                break;
            }
            default:
            {
                break;
            }
        }
    }

    if ( demoted )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: The source \"" << prefix << "\" served bytes for \"" << path <<
            "\" that do not match the manifest: it is demoted (" << error << ")" );
        IUpdateStageListener::SFileEvent fileEvent;
        fileEvent.kind = IUpdateStageListener::SOURCE_DEMOTED;
        fileEvent.path = path;
        fileEvent.source = prefix;
        fileEvent.detail = error;
        QueueEvent( fileEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::AcquireBandwidth( UInt32 bytes )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_rateLimiter || 0 == bytes )
        return true;
    while ( !m_rateLimiter->TryAcquire( bytes ) )
    {
        if ( IsCancellationRequested() )
            return false;
        UInt32 delay = m_rateLimiter->GetDelayUntilAvailableInMs( bytes );
        if ( delay > WaitSliceInMs )
            delay = WaitSliceInMs;
        MT::ThreadDelay( delay > 0 ? delay : 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::WaitBackoff( UInt32 round )
{GUCEF_TRACE;

    // the doubling backoff with jitter of the retry policy, the one formula of the job scheduler
    const UInt64 backoffMs = m_settings.retryPolicy.GetBackoffMs( round );

    const UInt64 until = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + backoffMs;
    for ( ;; )
    {
        if ( IsCancellationRequested() )
            return false;
        const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        if ( now >= until )
            return true;
        const UInt64 left = until - now;
        MT::ThreadDelay( (UInt32) ( left < WaitSliceInMs ? left : WaitSliceInMs ) );
    }
}

/*-------------------------------------------------------------------------*/

CTransferStage::TAttempt
CTransferStage::CopyAndVerify( SItem& item, const CORE::CString& fromVfsPath, Int32 sourceIndex, CORE::CString& error )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool fromSource = sourceIndex >= 0;
    CORE::CString sourcePrefix;
    if ( fromSource )
    {
        MT::CScopeMutex lock( m_lock );
        sourcePrefix = m_sources[ sourceIndex ].prefix;
    }
    ResetItemBytes( item );

    VFS::TBasicVfsResourcePtr inFile = vfs.GetFile( fromVfsPath, "rb", false );
    CORE::IOAccessPtr in;
    if ( !inFile.IsNULL() )
        in = inFile->GetAccess();
    if ( inFile.IsNULL() || in.IsNULL() || !in->IsValid() )
    {
        if ( !vfs.FileExists( fromVfsPath ) )
        {
            error = "\"" + fromVfsPath + "\" is not there";
            return ATTEMPT_NOT_FOUND;
        }
        error = "\"" + fromVfsPath + "\" cannot be opened for reading";
        return ATTEMPT_TRANSIENT;
    }

    VFS::TBasicVfsResourcePtr outFile = vfs.GetFile( item.partVfsPath, "wb", true );
    CORE::IOAccessPtr out;
    if ( !outFile.IsNULL() )
        out = outFile->GetAccess();
    if ( outFile.IsNULL() || out.IsNULL() || !out->IsValid() )
    {
        error = "the stage file \"" + item.partVfsPath + "\" cannot be opened for writing";
        return ATTEMPT_WRITE_FAILED;
    }

    UInt32 bufferSize = m_settings.chunkSize;
    if ( item.size < (UInt64) bufferSize )
        bufferSize = (UInt32) item.size + 1;
    CORE::CDynamicBuffer buffer( bufferSize, true );
    NoteChunkBuffer( buffer.GetBufferSize() );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    TAttempt attempt = ATTEMPT_OK;
    CORE::CSha256 sha256;
    UInt64 total = 0;
    bool atEnd = false;
    for ( ;; )
    {
        if ( IsCancellationRequested() )
        {
            error = "cancelled";
            attempt = ATTEMPT_CANCELLED;
            break;
        }
        if ( fromSource )
        {
            if ( GUCEF_NULL != m_readHook && !m_readHook->OnSourceRead( sourcePrefix, item.path, total, bufferSize ) )
            {
                error = "the read of \"" + item.path + "\" at " + CORE::ToString( total ) + " from \"" + sourcePrefix + "\" failed";
                attempt = ATTEMPT_TRANSIENT;
                break;
            }
            if ( !AcquireBandwidth( bufferSize ) )
            {
                error = "cancelled";
                attempt = ATTEMPT_CANCELLED;
                break;
            }
        }
        const UInt32 read = ReadFully( *in, chunk, bufferSize );
        if ( read < bufferSize )
            atEnd = in->Eof() || 0 == read;
        if ( 0 == read )
            break;
        total += read;
        if ( total > item.size )
        {
            error = "\"" + fromVfsPath + "\" has more than the " + CORE::ToString( item.size ) + " bytes of the manifest";
            attempt = ATTEMPT_MISMATCH;
            break;
        }
        sha256.Update( chunk, read );
        if ( !WriteFully( *out, chunk, read ) )
        {
            error = "the stage file \"" + item.partVfsPath + "\" cannot be written";
            attempt = ATTEMPT_WRITE_FAILED;
            break;
        }
        AddItemBytes( item, read, fromSource );
        if ( read < bufferSize )
            break;
    }
    in->Close();
    in.Unlink();
    inFile.Unlink();
    out->Flush();
    const bool written = out->IsValid();
    out->Close();
    out.Unlink();
    outFile.Unlink();

    if ( ATTEMPT_OK == attempt && !written )
    {
        error = "the stage file \"" + item.partVfsPath + "\" cannot be written";
        attempt = ATTEMPT_WRITE_FAILED;
    }
    if ( ATTEMPT_OK == attempt && total != item.size )
    {
        // the content ends early: bad data when the source says the file ends there, a cut read otherwise
        error = "\"" + fromVfsPath + "\" gave " + CORE::ToString( total ) + " of the " + CORE::ToString( item.size ) + " bytes of the manifest";
        attempt = atEnd ? ATTEMPT_MISMATCH : ATTEMPT_TRANSIENT;
    }
    if ( ATTEMPT_OK == attempt )
    {
        UInt8 digest[ CORE::CSha256::DigestSize ];
        sha256.Final( digest );
        const CORE::CString hex = CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
        if ( hex != item.sha256 )
        {
            error = "the SHA-256 of \"" + fromVfsPath + "\" is " + hex + " instead of " + item.sha256;
            attempt = ATTEMPT_MISMATCH;
        }
    }
    if ( ATTEMPT_OK != attempt )
    {
        // nothing that did not verify stays in the stage
        vfs.DeleteFile( item.partVfsPath, true );
        ResetItemBytes( item );
    }
    return attempt;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::IsStagedAndVerified( SItem& item )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    UInt64 size = 0;
    if ( !GetFileSize( vfs, item.stagedVfsPath, size ) )
        return false;
    if ( size == item.size )
    {
        VFS::TBasicVfsResourcePtr file = vfs.GetFile( item.stagedVfsPath, "rb", false );
        CORE::IOAccessPtr in;
        if ( !file.IsNULL() )
            in = file->GetAccess();
        if ( !file.IsNULL() && !in.IsNULL() && in->IsValid() )
        {
            UInt32 bufferSize = m_settings.chunkSize;
            if ( item.size < (UInt64) bufferSize )
                bufferSize = (UInt32) item.size + 1;
            CORE::CDynamicBuffer buffer( bufferSize, true );
            NoteChunkBuffer( buffer.GetBufferSize() );
            UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );
            CORE::CSha256 sha256;
            UInt64 total = 0;
            bool cancelled = false;
            for ( ;; )
            {
                if ( IsCancellationRequested() )
                {
                    cancelled = true;
                    break;
                }
                const UInt32 read = ReadFully( *in, chunk, bufferSize );
                if ( 0 == read )
                    break;
                total += read;
                sha256.Update( chunk, read );
                if ( total > item.size || read < bufferSize )
                    break;
            }
            in->Close();
            in.Unlink();
            file.Unlink();
            if ( cancelled )
                return false;
            if ( total == item.size )
            {
                UInt8 digest[ CORE::CSha256::DigestSize ];
                sha256.Final( digest );
                if ( CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize ) == item.sha256 )
                    return true;
            }
        }
    }

    // something else is at the final name: it goes, the file is staged anew
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: The staged \"" << item.path << "\" does not match the manifest, it is staged anew" );
    vfs.DeleteFile( item.stagedVfsPath, true );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::PlaceStagedFile( SItem& item, CORE::CString& error )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.MoveFileAtomically( item.partVfsPath, item.stagedVfsPath, true ) )
        return true;
    error = "the verified \"" + item.partVfsPath + "\" cannot be renamed to its final name in the stage";
    vfs.DeleteFile( item.partVfsPath, true );
    ResetItemBytes( item );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::RunItem( SItem* item )
{GUCEF_TRACE;

    // a pool task: it touches its item, the sources and counters under the lock, and its own files in the stage
    if ( IsStagedAndVerified( *item ) )
    {
        // nothing was read from a source or copied: only the progress of the run counts the bytes
        MT::CScopeMutex lock( m_lock );
        item->bytesDone = item->size;
        m_progress.bytesDone += item->size;
        item->outcome = ITEM_ALREADY_STAGED;
        return true;
    }
    if ( IsCancellationRequested() )
    {
        item->outcome = ITEM_CANCELLED;
        return true;
    }

    // a local copy first: the install, a known copy or the staged fetch of the same content
    CORE::CString error;
    if ( !item->localVfsPath.IsNULLOrEmpty() )
    {
        TAttempt attempt = CopyAndVerify( *item, item->localVfsPath, -1, error );
        if ( ATTEMPT_OK == attempt && PlaceStagedFile( *item, error ) )
        {
            item->outcome = ITEM_COPIED_LOCALLY;
            item->servedBy = item->localVfsPath;
            return true;
        }
        if ( ATTEMPT_CANCELLED == attempt )
        {
            item->outcome = ITEM_CANCELLED;
            return true;
        }
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: The local copy of \"" << item->path << "\" failed, it is fetched instead: " << error );
    }

    UInt32 sourceCount = 0;
    {
        MT::CScopeMutex lock( m_lock );
        sourceCount = (UInt32) m_sources.size();
    }
    if ( 0 == sourceCount )
    {
        item->detail = error.IsNULLOrEmpty() ? CORE::CString( "there is no source to fetch from" ) : "there is no source to fetch from after: " + error;
        item->outcome = ITEM_FAILED;
        return true;
    }

    // rounds over the sources: each source once per round, the next one before the first is tried again
    GUCEF::set< UInt32 > mismatchedHere;
    const UInt32 rounds = m_settings.retryPolicy.GetMaxAttempts() > 0 ? m_settings.retryPolicy.GetMaxAttempts() : 1;
    CORE::CString lastError;
    for ( UInt32 round=0; round<rounds; ++round )
    {
        if ( round > 0 )
        {
            {
                MT::CScopeMutex lock( m_lock );
                ++m_progress.retries;
            }
            IUpdateStageListener::SFileEvent retryEvent;
            retryEvent.kind = IUpdateStageListener::FILE_TRANSFER_RETRY;
            retryEvent.path = item->path;
            retryEvent.bytesTotal = item->size;
            retryEvent.detail = lastError;
            QueueEvent( retryEvent );
            if ( !WaitBackoff( round ) )
            {
                item->outcome = ITEM_CANCELLED;
                return true;
            }
        }

        GUCEF::vector< UInt32 > order;
        SourceOrder( mismatchedHere, order );
        for ( size_t o=0; o<order.size(); ++o )
        {
            const UInt32 s = order[ o ];
            CORE::CString prefix;
            {
                MT::CScopeMutex lock( m_lock );
                prefix = m_sources[ s ].prefix;
            }
            TAttempt attempt = CopyAndVerify( *item, CReleaseRepository::JoinVfsPath( prefix, item->path ), (Int32) s, error );
            if ( ATTEMPT_OK == attempt )
            {
                if ( !PlaceStagedFile( *item, error ) )
                {
                    lastError = error;
                    break;      // the stage refuses: the next round tries again
                }
                NoteSourceOutcome( s, ATTEMPT_OK, item->size, item->path, CORE::CString::Empty );
                item->outcome = ITEM_FETCHED;
                item->servedBy = prefix;
                return true;
            }
            if ( ATTEMPT_CANCELLED == attempt )
            {
                item->outcome = ITEM_CANCELLED;
                return true;
            }
            lastError = error;
            if ( ATTEMPT_MISMATCH == attempt )
                mismatchedHere.insert( s );
            NoteSourceOutcome( s, attempt, 0, item->path, error );
            if ( ATTEMPT_WRITE_FAILED == attempt )
                break;          // not the source's fault: the next round tries again
        }
    }

    item->detail = "no source gave \"" + item->path + "\" with the size and SHA-256 of the manifest in " + CORE::ToString( rounds ) +
                   " rounds; the last error: " + lastError;
    item->outcome = ITEM_FAILED;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTransferStage::FinishItem( SItem& item )
{GUCEF_TRACE;

    switch ( item.outcome )
    {
        case ITEM_ALREADY_STAGED:
        {
            {
                MT::CScopeMutex lock( m_lock );
                ++m_progress.filesDone;
                ++m_progress.filesAlreadyStaged;
            }
            Notify( IUpdateStageListener::FILE_TRANSFER_ALREADY_STAGED, item, CORE::CString::Empty, CORE::CString::Empty );
            break;
        }
        case ITEM_COPIED_LOCALLY:
        case ITEM_FETCHED:
        {
            {
                MT::CScopeMutex lock( m_lock );
                ++m_progress.filesDone;
                if ( ITEM_FETCHED == item.outcome )
                    ++m_progress.filesFetched;
                else
                    ++m_progress.filesCopiedLocally;
            }
            Notify( IUpdateStageListener::FILE_TRANSFER_VERIFIED, item, item.servedBy, CORE::CString::Empty );
            break;
        }
        case ITEM_FAILED:
        {
            {
                MT::CScopeMutex lock( m_lock );
                ++m_progress.filesFailed;
            }
            m_failedFiles.push_back( SFileFailure( item.path, item.detail ) );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TransferStage: " << item.detail );
            Notify( IUpdateStageListener::FILE_TRANSFER_FAILED, item, CORE::CString::Empty, item.detail );
            break;
        }
        default:
        {
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::RunWave( TItemVector& wave, CORE::ThreadPoolPtr& pool )
{GUCEF_TRACE;

    CORE::CFutureResultGroup inFlight;
    typedef GUCEF::vector< std::pair< SItem*, CORE::CFutureResult > > TRunningVector;
    TRunningVector running;
    TItemVector runningItems;
    size_t next = 0;
    bool failed = false;
    for ( ;; )
    {
        const bool cancelled = PollCancellation();
        const bool paused = IsPaused();
        while ( !cancelled && !paused && !failed && running.size() < m_settings.maxParallelFiles && next < wave.size() )
        {
            SItem* item = wave[ next++ ];
            Notify( IUpdateStageListener::FILE_TRANSFER_STARTED, *item, CORE::CString::Empty, CORE::CString::Empty );
            CORE::CFutureResult future( CORE::TASKSTATUS_QUEUEING_FAILED );
            if ( !pool.IsNULL() )
            {
                CORE::CASync async( pool );
                future = async.QueueMemberCallback( this, &CTransferStage::RunItem, item );
            }
            if ( future.HasNoFuture() )
            {
                // the pool refused it: the work is done here, the future that says so is ready already
                RunItem( item );
            }
            running.push_back( std::pair< SItem*, CORE::CFutureResult >( item, future ) );
            runningItems.push_back( item );
            inFlight.Add( future );
            MT::CScopeMutex lock( m_lock );
            m_progress.filesInFlight = (UInt32) running.size();
        }
        if ( running.empty() )
        {
            if ( cancelled || failed || next >= wave.size() )
                break;
            // paused with nothing in flight: wait for a resume or a cancellation
            Tick( false, runningItems );
            MT::ThreadDelay( WaitSliceInMs );
            continue;
        }

        inFlight.AwaitAny( AwaitSliceInMs );
        inFlight.RemoveReady();

        size_t i = 0;
        while ( i < running.size() )
        {
            if ( !running[ i ].second.IsReady() )
            {
                ++i;
                continue;
            }
            SItem* item = running[ i ].first;
            DeliverEvents();
            FinishItem( *item );
            if ( ITEM_FAILED == item->outcome )
                failed = true;
            running.erase( running.begin() + i );
            runningItems.erase( std::find( runningItems.begin(), runningItems.end(), item ) );
            MT::CScopeMutex lock( m_lock );
            m_progress.filesInFlight = (UInt32) running.size();
        }
        Tick( false, runningItems );
    }
    DeliverEvents();
    return !failed && !IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::CheckFreeSpace( const CORE::CString& installRoot, UInt64 requiredBytes )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_progress.requiredBytes = requiredBytes;
    }
    if ( !m_settings.checkFreeSpace )
        return true;

    // the free space of the volume the stage is on, asked of the VFS for a path that need not exist yet
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString stageDir = CApplyTransaction::GetPatchDir( installRoot ) + '/' + CApplyTransaction::StageDirName;
    UInt64 freeBytes = 0;
    const bool known = vfs.GetFreeStorageSpace( stageDir, freeBytes, true );

    {
        MT::CScopeMutex lock( m_lock );
        m_progress.freeSpaceKnown = known;
        m_progress.freeSpaceBytes = freeBytes;
    }
    if ( !known )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: The free space of the volume of \"" << installRoot << "\" is unknown, the transfer goes on" );
        return true;
    }
    const UInt64 needed = requiredBytes + m_settings.freeSpaceMarginBytes;
    if ( needed < requiredBytes || needed > freeBytes )
    {
        Fail( FAILURE_NO_SPACE, "the volume of \"" + installRoot + "\" has " + CORE::ToString( freeBytes ) + " bytes free, the transfer needs " +
              CORE::ToString( requiredBytes ) + " plus a margin of " + CORE::ToString( m_settings.freeSpaceMarginBytes ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::PrepareStageDirectory( const CORE::CString& stageDir, const TItemVector& items )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( stageDir ) && !vfs.CreateDir( stageDir ) )
    {
        Fail( FAILURE_BAD_INPUT, "the stage \"" + stageDir + "\" cannot be made" );
        return false;
    }

    // what an earlier run left that this one does not want: partial files, files of another plan
    CReleaseDocumentRules::TPathSet wanted;
    for ( size_t i=0; i<items.size(); ++i )
        wanted.insert( items[ i ]->path );
    CORE::CString::StringVector listed;
    CORE::CString::StringVector relative;
    vfs.GetFileList( listed, stageDir, true, true, CORE::CString::EmptyStringSet );
    CReleaseRepository::MakeRelativeList( listed, stageDir, relative );
    UInt32 removed = 0;
    for ( size_t i=0; i<relative.size(); ++i )
    {
        if ( wanted.find( relative[ i ] ) != wanted.end() )
            continue;
        if ( vfs.DeleteFile( CReleaseRepository::JoinVfsPath( stageDir, relative[ i ] ), true ) )
            ++removed;
    }
    if ( removed > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: Removed " << removed << " files an earlier run left in the stage \"" << stageDir << "\"" );

    // the directories, made here once so no two tasks race to make one
    CReleaseDocumentRules::TPathSet directories;
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CString parent = CReleaseDocumentRules::GetParentPath( items[ i ]->path );
        if ( !parent.IsNULLOrEmpty() )
            directories.insert( parent );
    }
    for ( CReleaseDocumentRules::TPathSet::const_iterator d = directories.begin(); d != directories.end(); ++d )
    {
        const CORE::CString dir = CReleaseRepository::JoinVfsPath( stageDir, (*d) );
        if ( !vfs.DirExists( dir ) && !vfs.CreateDir( dir ) )
        {
            Fail( FAILURE_BAD_INPUT, "the directory \"" + dir + "\" cannot be made in the stage" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransferStage::Run( const CReleasePlanner::SPlan& plan    ,
                     const CORE::CString& installRoot      ,
                     UInt64 sequence                       ,
                     TApplyMode mode                       )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_failure = FAILURE_NONE;
    m_lastError.Clear();
    m_failedFiles.clear();
    {
        MT::CScopeMutex lock( m_lock );
        m_progress = SProgress();
        m_progress.running = true;
        m_pendingEvents.clear();
        m_startMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        m_lastTickMs = m_startMs;
    }
    GUCEF_DELETE m_rateLimiter;
    m_rateLimiter = GUCEF_NULL;

    const CORE::CString root = CReleaseRepository::NormaliseVfsPath( installRoot );
    bool ok = !root.IsNULLOrEmpty() && 0 != sequence;
    if ( !ok )
        Fail( FAILURE_BAD_INPUT, "the transfer needs an install root and a sequence" );
    const CORE::CString stageDir = CApplyTransaction::GetDefaultStagingDir( root, sequence );
    const CORE::CString contentRoot = CApplyTransaction::GetContentRoot( root, mode );

    // the files of the plan that need a staged copy, and where a local copy comes from
    TItemVector items;
    UInt64 bytesTotal = 0;
    for ( size_t i=0; ok && i<plan.operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& operation = plan.operations[ i ];
        if ( !NeedsStagedFile( mode, operation.type ) )
            continue;
        if ( CReleaseValidationReport::ISSUE_NONE != CReleaseDocumentRules::CheckRelativePath( operation.path ) )
        {
            Fail( FAILURE_BAD_INPUT, "the plan has the path \"" + operation.path + "\" that is not a safe relative path" );
            ok = false;
            break;
        }
        SItem* item = GUCEF_NEW SItem();
        item->path = operation.path;
        item->size = operation.entry.size;
        item->sha256 = operation.entry.sha256;
        switch ( operation.type )
        {
            case CReleasePlanner::OPERATION_LOCAL_COPY:
            {
                if ( CReleasePlanner::SOURCE_INSTALL == operation.sourceKind )
                    item->localVfsPath = CReleaseRepository::JoinVfsPath( contentRoot, operation.sourcePath );
                else
                if ( CReleasePlanner::SOURCE_KNOWN_LOCAL == operation.sourceKind )
                    item->localVfsPath = operation.sourcePath;
                else
                if ( CReleasePlanner::SOURCE_STAGED_FETCH == operation.sourceKind )
                {
                    item->localVfsPath = CReleaseRepository::JoinVfsPath( stageDir, operation.sourcePath );
                    item->afterFetches = true;
                }
                break;
            }
            case CReleasePlanner::OPERATION_MOVE:
            {
                item->localVfsPath = CReleaseRepository::JoinVfsPath( contentRoot, operation.sourcePath );
                break;
            }
            case CReleasePlanner::OPERATION_KEEP:
            case CReleasePlanner::OPERATION_SET_ATTRIBUTES:
            {
                item->localVfsPath = CReleaseRepository::JoinVfsPath( contentRoot, operation.path );
                break;
            }
            default:
            {
                break;
            }
        }
        item->stagedVfsPath = CReleaseRepository::JoinVfsPath( stageDir, item->path );
        items.push_back( item );
        bytesTotal += item->size;
    }

    // the partial files are named so that none is another file of the plan
    if ( ok )
    {
        CReleaseDocumentRules::TPathSet paths;
        for ( size_t i=0; i<items.size(); ++i )
            paths.insert( items[ i ]->path );
        m_partSuffix = PartSuffix;
        for ( UInt32 attempt=1; ; ++attempt )
        {
            bool collides = false;
            for ( size_t i=0; i<items.size() && !collides; ++i )
                collides = paths.find( items[ i ]->path + m_partSuffix ) != paths.end();
            if ( !collides )
                break;
            m_partSuffix = PartSuffix + CORE::ToString( attempt );
        }
        for ( size_t i=0; i<items.size(); ++i )
            items[ i ]->partVfsPath = items[ i ]->stagedVfsPath + m_partSuffix;
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_progress.filesTotal = (UInt32) items.size();
        m_progress.bytesTotal = bytesTotal;
    }

    if ( ok && !vfs.IsWriteable( root ) )
    {
        Fail( FAILURE_BAD_INPUT, "the install root \"" + root + "\" is not in a writeable mount" );
        ok = false;
    }
    if ( ok )
        ok = PrepareStageDirectory( stageDir, items );

    // the free space: what is not staged yet, plus the margin
    if ( ok )
    {
        UInt64 required = 0;
        for ( size_t i=0; i<items.size(); ++i )
        {
            UInt64 size = 0;
            if ( !GetFileSize( vfs, items[ i ]->stagedVfsPath, size ) || size != items[ i ]->size )
                required += items[ i ]->size;
        }
        ok = CheckFreeSpace( root, required );
    }

    if ( ok && m_settings.bandwidthLimitBytesPerSecond > 0 )
    {
        UInt64 burst = m_settings.chunkSize;
        m_rateLimiter = GUCEF_NEW CORE::CRateLimiter( (Float64) m_settings.bandwidthLimitBytesPerSecond, (UInt32) burst );
    }

    CORE::ThreadPoolPtr pool;
    if ( ok )
    {
        pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_settings.threadPoolName, true );
        if ( !pool.IsNULL() )
        {
            if ( m_settings.threads > 0 )
            {
                pool->SetDesiredMaxTotalNrOfThreads( (Int32) m_settings.threads );
                pool->SetDesiredMinNrOfWorkerThreads( m_settings.threads );
            }
            else
            if ( 0 == pool->GetDesiredMinNrOfWorkerThreads() )
            {
                pool->SetDesiredMinNrOfWorkerThreads( m_settings.maxParallelFiles );
            }
        }
    }

    // the fetches and local copies first, then the copies of staged fetches
    if ( ok )
    {
        TItemVector first;
        TItemVector second;
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( items[ i ]->afterFetches )
                second.push_back( items[ i ] );
            else
                first.push_back( items[ i ] );
        }
        ok = RunWave( first, pool );
        if ( ok )
            ok = RunWave( second, pool );
    }

    // belt and braces: no partial file outlives the run
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( !items[ i ]->partVfsPath.IsNULLOrEmpty() && vfs.FileExists( items[ i ]->partVfsPath ) )
            vfs.DeleteFile( items[ i ]->partVfsPath, true );
    }

    const bool cancelled = IsCancellationRequested();
    if ( !ok && FAILURE_NONE == m_failure )
    {
        if ( cancelled )
            Fail( FAILURE_CANCELLED, "the transfer was cancelled" );
        else
        {
            CORE::CString first = m_failedFiles.empty() ? CORE::CString( "a file failed" ) : m_failedFiles.front().detail;
            Fail( FAILURE_FILES_FAILED, CORE::ToString( (UInt32) m_failedFiles.size() ) + " files could not be staged; " + first );
        }
    }

    for ( size_t i=0; i<items.size(); ++i )
        GUCEF_DELETE items[ i ];
    items.clear();
    GUCEF_DELETE m_rateLimiter;
    m_rateLimiter = GUCEF_NULL;

    {
        MT::CScopeMutex lock( m_lock );
        m_progress.running = false;
        m_progress.cancelled = cancelled;
        m_progress.filesInFlight = 0;
        m_progress.elapsedMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - m_startMs;
        if ( m_progress.elapsedMs > 0 )
            m_progress.bytesPerSecond = (Float64) ( m_progress.bytesFromSources + m_progress.bytesCopiedLocally ) * 1000.0 / (Float64) m_progress.elapsedMs;
    }
    if ( GUCEF_NULL != m_listener )
    {
        DeliverEvents();
        m_listener->OnStageProgress();
    }

    if ( ok )
    {
        const SProgress progress = GetProgress();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStage: Staged " << progress.filesTotal << " files of sequence " << sequence << " in \"" << stageDir <<
            "\": " << progress.filesFetched << " fetched (" << progress.bytesFromSources << " bytes), " << progress.filesCopiedLocally <<
            " copied locally, " << progress.filesAlreadyStaged << " staged already, " << progress.retries << " retries, in " << progress.elapsedMs << " ms" );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

const char*
CTransferStage::FailureToString( TFailure failure )
{GUCEF_TRACE;

    switch ( failure )
    {
        case FAILURE_NONE:          return "none";
        case FAILURE_CANCELLED:     return "cancelled";
        case FAILURE_BAD_INPUT:     return "badInput";
        case FAILURE_NO_SPACE:      return "noSpace";
        case FAILURE_FILES_FAILED:  return "filesFailed";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
