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

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTSELECTOR_H
#include "gucefPRODMAN_CContentSelector.h"
#define GUCEF_PRODMAN_CCONTENTSELECTOR_H
#endif /* GUCEF_PRODMAN_CCONTENTSELECTOR_H ? */

#include "gucefPRODMAN_CPackContentFeed.h"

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

const CORE::CString CPackContentFeed::DefaultThreadPoolName = "gucefPRODMAN.Content";
const UInt64 CPackContentFeed::DefaultRefreshIntervalMs;
const UInt64 CPackContentFeed::DefaultRetryMinimumMs;
const UInt64 CPackContentFeed::DefaultRetryMaximumMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt64 NeverMs = 0xFFFFFFFFFFFFFFFFULL;

static UInt64
MonotonicNowMs( void )
{GUCEF_TRACE;

    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackContentFeed::CPackContentFeed( VFS::CVFS& vfs, CORE::PulseGeneratorPtr pulseGenerator )
    : CIContentFeed( pulseGenerator )
    , m_vfs( &vfs )
    , m_packPath()
    , m_bundledPath()
    , m_keys()
    , m_codecName( CProductDocumentLoader::DefaultCodec )
    , m_threadPoolName( DefaultThreadPoolName )
    , m_targeting( GUCEF_NULL )
    , m_refreshIntervalMs( DefaultRefreshIntervalMs )
    , m_retryMinimumMs( DefaultRetryMinimumMs )
    , m_retryMaximumMs( DefaultRetryMaximumMs )
    , m_pack( GUCEF_NEW CContentPack() )
    , m_source( CONTENTSOURCE_PLAIN )
    , m_revision( 1 )
    , m_lastStatus( CProductDocumentLoader::LOAD_NOT_FOUND )
    , m_lastDetail( "no refresh was made yet" )
    , m_failures( 0 )
    , m_nextRefreshMs( 0 )
    , m_refreshRequested( false )
    , m_running( false )
    , m_jobNowUtcMs( 0 )
    , m_jobMonotonicMs( 0 )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackContentFeed::CPackContentFeed( VFS::CVFS& vfs )
    : CIContentFeed()
    , m_vfs( &vfs )
    , m_packPath()
    , m_bundledPath()
    , m_keys()
    , m_codecName( CProductDocumentLoader::DefaultCodec )
    , m_threadPoolName( DefaultThreadPoolName )
    , m_targeting( GUCEF_NULL )
    , m_refreshIntervalMs( DefaultRefreshIntervalMs )
    , m_retryMinimumMs( DefaultRetryMinimumMs )
    , m_retryMaximumMs( DefaultRetryMaximumMs )
    , m_pack( GUCEF_NEW CContentPack() )
    , m_source( CONTENTSOURCE_PLAIN )
    , m_revision( 1 )
    , m_lastStatus( CProductDocumentLoader::LOAD_NOT_FOUND )
    , m_lastDetail( "no refresh was made yet" )
    , m_failures( 0 )
    , m_nextRefreshMs( 0 )
    , m_refreshRequested( false )
    , m_running( false )
    , m_jobNowUtcMs( 0 )
    , m_jobMonotonicMs( 0 )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackContentFeed::~CPackContentFeed()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
    AwaitRefresh( -1 );
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetPackPath( const CORE::CString& packVfsPath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_packPath = packVfsPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackContentFeed::GetPackPath( void ) const
{GUCEF_TRACE;

    return m_packPath;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetBundledPackPath( const CORE::CString& bundledVfsPath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_bundledPath = bundledVfsPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackContentFeed::GetBundledPackPath( void ) const
{GUCEF_TRACE;

    return m_bundledPath;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetTrustedKeys( const PATCHER::CTrustedKeySet& keys )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_keys = keys;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetCodec( const CORE::CString& codecName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_codecName = codecName;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetNewsTargeting( CNewsTargetingProviderRegistry* registry )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_targeting = registry;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetRefreshIntervalMs( UInt64 intervalMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_refreshIntervalMs = intervalMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackContentFeed::GetRefreshIntervalMs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_refreshIntervalMs;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_retryMinimumMs = minimumMs > 0 ? minimumMs : 1;
    m_retryMaximumMs = maximumMs >= m_retryMinimumMs ? maximumMs : m_retryMinimumMs;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::SetThreadPoolName( const CORE::CString& threadPoolName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_threadPoolName = threadPoolName;
}

/*-------------------------------------------------------------------------*/

CContentPack::TSharedPtr
CPackContentFeed::GetPackPtr( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_pack;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::Switch( const CContentPack::TSharedPtr& pack, TContentSource source, bool& changed )
{GUCEF_TRACE;

    // called with the lock held
    m_pack = pack;
    m_source = source;
    ++m_revision;
    changed = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackContentFeed: Serving the " << ContentSourceToString( source ) << " content, sequence " << ( CONTENTSOURCE_PLAIN == source ? 0 : pack->GetSequence() ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::RunRefresh( void )
{GUCEF_TRACE;

    CORE::CString packPath;
    CORE::CString bundledPath;
    CORE::CString codecName;
    PATCHER::CTrustedKeySet keys;
    UInt64 nowUtc = 0;
    UInt64 nowMonotonic = 0;
    {
        MT::CScopeMutex lock( m_lock );
        packPath = m_packPath;
        bundledPath = m_bundledPath;
        codecName = m_codecName;
        keys = m_keys;
        nowUtc = m_jobNowUtcMs;
        nowMonotonic = m_jobMonotonicMs;
    }

    // the pack of the art mount, outside the lock: it reads files
    CContentPack candidate;
    CORE::CString detail;
    CProductDocumentLoader::TLoadStatus status = CProductDocumentLoader::LOAD_NOT_FOUND;
    if ( packPath.IsNULLOrEmpty() )
        detail = "no pack path is configured";
    else
        status = candidate.LoadFromVfs( *m_vfs, packPath, keys, nowUtc, detail, codecName );

    // whether the pack in use is good enough to stay, before the fallback is read
    bool needFallback = false;
    bool rollback = false;
    {
        MT::CScopeMutex lock( m_lock );
        if ( CProductDocumentLoader::LOAD_OK == status && CONTENTSOURCE_VERIFIED == m_source && candidate.GetSequence() < m_pack->GetSequence() )
            rollback = true;
        if ( CProductDocumentLoader::LOAD_OK != status || rollback )
            needFallback = CONTENTSOURCE_VERIFIED != m_source || m_pack->IsExpiredAt( nowUtc );
    }
    if ( rollback )
    {
        status = CProductDocumentLoader::LOAD_NOT_VERIFIED;
        detail = "the pack has a lower sequence than the pack in use: refused";
    }

    CContentPack bundled;
    bool bundledOk = false;
    if ( needFallback && !bundledPath.IsNULLOrEmpty() )
    {
        CORE::CString bundledDetail;
        bundledOk = CProductDocumentLoader::LOAD_OK == bundled.LoadFromVfs( *m_vfs, bundledPath, keys, nowUtc, bundledDetail, codecName );
        if ( !bundledOk )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackContentFeed: The bundled pack \"" << bundledPath << "\" is not usable: " << bundledDetail );
    }

    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        m_lastStatus = status;
        m_lastDetail = detail;
        if ( CProductDocumentLoader::LOAD_OK == status )
        {
            m_failures = 0;
            Switch( CContentPack::TSharedPtr( GUCEF_NEW CContentPack( candidate ) ), CONTENTSOURCE_VERIFIED, changed );
            m_nextRefreshMs = 0 == m_refreshIntervalMs ? NeverMs : nowMonotonic + m_refreshIntervalMs;
        }
        else
        {
            ++m_failures;
            UInt64 delay = m_retryMinimumMs;
            for ( UInt32 f=1; f<m_failures && delay < m_retryMaximumMs; ++f )
                delay = delay * 2;
            if ( delay > m_retryMaximumMs )
                delay = m_retryMaximumMs;
            m_nextRefreshMs = nowMonotonic + delay;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackContentFeed: The pack \"" << packPath << "\" is not used (" << CProductDocumentLoader::LoadStatusToString( status ) << "): " << detail );

            if ( needFallback )
            {
                if ( bundledOk )
                {
                    if ( CONTENTSOURCE_BUNDLED != m_source || !( *m_pack == bundled ) )
                        Switch( CContentPack::TSharedPtr( GUCEF_NEW CContentPack( bundled ) ), CONTENTSOURCE_BUNDLED, changed );
                }
                else
                if ( CONTENTSOURCE_PLAIN != m_source && !( CONTENTSOURCE_BUNDLED == m_source && !m_pack->IsExpiredAt( nowUtc ) ) )     // the bundled pack in use is in memory: it stays
                    Switch( CContentPack::TSharedPtr( GUCEF_NEW CContentPack() ), CONTENTSOURCE_PLAIN, changed );
            }
        }
        m_running = false;
    }
    if ( changed )
        NotifyObserversFromThread( ContentChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::Refresh( UInt64 nowUtcMs )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( m_running )
            return false;
        m_running = true;
        m_refreshRequested = false;
        m_jobNowUtcMs = nowUtcMs;
        m_jobMonotonicMs = MonotonicNowMs();
    }
    RunRefresh();
    MT::CScopeMutex lock( m_lock );
    return CProductDocumentLoader::LOAD_OK == m_lastStatus;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CPackContentFeed::RefreshAsync( UInt64 nowUtcMs )
{GUCEF_TRACE;

    return StartRefresh( nowUtcMs, MonotonicNowMs() );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CPackContentFeed::StartRefresh( UInt64 nowUtcMs, UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    CORE::CString poolName;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_running )
            return CORE::CFutureResult( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );
        m_running = true;
        m_refreshRequested = false;
        m_jobNowUtcMs = nowUtcMs;
        m_jobMonotonicMs = nowMonotonicMs;
        poolName = m_threadPoolName;
    }

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName, true );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( this, &CPackContentFeed::RunRefresh );
    }
    MT::CScopeMutex lock( m_lock );
    if ( queued.HasNoFuture() )
    {
        // the pool is not there: the refresh is not made and tried again at the next Update()
        m_running = false;
        ++m_failures;
        m_nextRefreshMs = m_jobMonotonicMs + m_retryMinimumMs;
        m_lastDetail = "the refresh cannot be queued on the thread pool \"" + poolName + "\"";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackContentFeed: " << m_lastDetail );
    }
    else
        m_future = queued;
    return queued;
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::IsRefreshRunning( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_running;
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::AwaitRefresh( Int32 timeoutMs )
{GUCEF_TRACE;

    const UInt64 start = MonotonicNowMs();
    while ( IsRefreshRunning() )
    {
        if ( timeoutMs >= 0 && MonotonicNowMs() - start >= (UInt64) timeoutMs )
            return false;
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackContentFeed::GetNextRefreshMs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_nextRefreshMs;
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::IsRefreshDue( UInt64 nowMonotonicMs ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_running )
        return false;
    if ( m_packPath.IsNULLOrEmpty() && m_bundledPath.IsNULLOrEmpty() )
        return false;
    return m_refreshRequested || 0 == m_nextRefreshMs || ( NeverMs != m_nextRefreshMs && nowMonotonicMs >= m_nextRefreshMs );
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CPackContentFeed::GetLastRefreshStatus( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastStatus;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackContentFeed::GetLastRefreshDetail( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastDetail;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackContentFeed::GetConsecutiveFailures( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_failures;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackContentFeed::GetPackSequence( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return CONTENTSOURCE_PLAIN == m_source ? 0 : m_pack->GetSequence();
}

/*-------------------------------------------------------------------------*/

CContentPack
CPackContentFeed::GetPack( void ) const
{GUCEF_TRACE;

    CContentPack::TSharedPtr pack = GetPackPtr();
    return *pack;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackContentFeed::GetFeedId( void ) const
{GUCEF_TRACE;

    static const CORE::CString feedId = "pack";
    return feedId;
}

/*-------------------------------------------------------------------------*/

CIContentFeed::TContentSource
CPackContentFeed::GetContentSource( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_source;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackContentFeed::GetRevision( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::GetProducts( CContentProductArt::TVector& products ) const
{GUCEF_TRACE;

    products = GetPackPtr()->GetProducts();
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::GetProductArt( const CORE::CString& productId, CContentProductArt& art ) const
{GUCEF_TRACE;

    CContentPack::TSharedPtr pack = GetPackPtr();
    const CContentProductArt* found = pack->FindProductArt( productId );
    if ( GUCEF_NULL == found )
        return false;
    art = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackContentFeed::GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero ) const
{GUCEF_TRACE;

    return CContentSelector::SelectHero( *GetPackPtr(), productId, panelWidth, panelHeight, hero );
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::GetNews( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) const
{GUCEF_TRACE;

    CContentSelector::SelectNews( *GetPackPtr(), request, items );

    CNewsTargetingProviderRegistry* registry = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        registry = m_targeting;
    }
    if ( GUCEF_NULL == registry )
        return;
    CNewsTargetingProviderPtr provider = registry->GetActiveProvider();
    if ( provider.IsNULL() )
        return;

    // the provider may drop and reorder, never add: what it returns is matched back to what was selected
    CResolvedNewsItem::TVector targeted = items;
    provider->Target( request, targeted );
    CResolvedNewsItem::TVector kept;
    CORE::CString::StringSet seen;
    for ( size_t t=0; t<targeted.size(); ++t )
    {
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( items[ i ].GetId() == targeted[ t ].GetId() )
            {
                if ( seen.insert( items[ i ].GetId() ).second )
                    kept.push_back( items[ i ] );
                break;
            }
        }
    }
    items = kept;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::RequestRefresh( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_refreshRequested = true;
}

/*-------------------------------------------------------------------------*/

void
CPackContentFeed::Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    bool start = IsRefreshDue( nowMonotonicMs );
    if ( !start )
    {
        // a pack in use that has expired is replaced by the fallback by a refresh
        MT::CScopeMutex lock( m_lock );
        start = !m_running && CONTENTSOURCE_PLAIN != m_source && m_pack->IsExpiredAt( nowUtcMs );
    }
    if ( start )
        StartRefresh( nowUtcMs, nowMonotonicMs );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackContentFeed::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CPackContentFeed";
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
