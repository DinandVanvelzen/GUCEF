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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductState.h"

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

const CORE::CString CProductState::RequestTag = "prodman";
const UInt64 CProductState::DefaultRetryMinimumMs;
const UInt64 CProductState::DefaultRetryMaximumMs;
const UInt64 CProductState::DefaultLaunchGraceMs;
const UInt64 CProductState::RateSampleMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
ContainsAny( const CORE::CString& lowerText, const char* const* needles, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
        if ( lowerText.HasSubstr( needles[ i ], true ) >= 0 )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsPermanentError( const CORE::CString& error )
{GUCEF_TRACE;

    static const char* const needles[] =
    {
        "signature", "does not verify", "not verified", "free space", "not enough space", "no space left", "disk is full",
        "conflicts", "protected component", "not available for", "needs a launcher of version", "needs an update service",
        "not supported", "unsupported", "refused"
    };
    return ContainsAny( error.Lowercase(), needles, sizeof( needles ) / sizeof( needles[ 0 ] ) );
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsRolledBackError( const CORE::CString& error )
{GUCEF_TRACE;

    static const char* const needles[] = { "was rolled back", "rolled back" };
    return ContainsAny( error.Lowercase(), needles, sizeof( needles ) / sizeof( needles[ 0 ] ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductState::CProductState( const CORE::CString& productId, CUpdateCoordinator& coordinator, CInstalledProducts& installed )
    : m_productId( productId )
    , m_coordinator( &coordinator )
    , m_installed( &installed )
    , m_definition()
    , m_processRunning( false )
    , m_entitlement( CIEntitlementProvider::ENTITLEMENT_OWNED )
    , m_priceText()
    , m_canBuy( false )
    , m_parentReady( true )
    , m_requirementsError()
    , m_launchable( false )
    , m_launchedAtMs( 0 )
    , m_nowMs( 0 )
    , m_paused( false )
    , m_wantsUpdate( false )
    , m_requestQueued( false )
    , m_prepareOnly( false )
    , m_permanent( false )
    , m_lastError()
    , m_retryCount( 0 )
    , m_nextRetryMs( 0 )
    , m_retryDue( false )
    , m_retryKind( RETRY_NONE )
    , m_retryMinimumMs( DefaultRetryMinimumMs )
    , m_retryMaximumMs( DefaultRetryMaximumMs )
    , m_seenJobEnds( 0 )
    , m_lastCheckMs( 0 )
    , m_lastCheckAttemptMs( 0 )
    , m_lastBytes( 0 )
    , m_lastSampleMs( 0 )
    , m_rate( 0.0 )
    , m_sampling( false )
    , m_applyWaiting( false )
    , m_status()
    , m_hasStatus( false )
{GUCEF_TRACE;

    m_definition.SetId( productId );
    m_status.SetProductId( productId );

    // a target that did jobs before this object was made: those job ends are not ours to judge
    CUpdateTarget* target = m_coordinator->FindTarget( productId );
    if ( GUCEF_NULL != target )
        m_seenJobEnds = target->GetStatus().jobsEnded;
}

/*-------------------------------------------------------------------------*/

CProductState::~CProductState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductState::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetDefinition( const CProductDefinition& product )
{GUCEF_TRACE;

    m_definition = product;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetProcessRunning( bool running )
{GUCEF_TRACE;

    m_processRunning = running;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetEntitlement( CIEntitlementProvider::TEntitlementState entitlement, const CORE::CString& priceText, bool canBuy )
{GUCEF_TRACE;

    m_entitlement = entitlement;
    m_priceText = priceText;
    m_canBuy = canBuy;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetParentReady( bool parentReady )
{GUCEF_TRACE;

    m_parentReady = parentReady;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetRequirementsError( const CORE::CString& error )
{GUCEF_TRACE;

    m_requirementsError = error;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetLaunchable( bool launchable )
{GUCEF_TRACE;

    m_launchable = launchable;
}

/*-------------------------------------------------------------------------*/

void
CProductState::SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs )
{GUCEF_TRACE;

    m_retryMinimumMs = minimumMs > 0 ? minimumMs : 1;
    m_retryMaximumMs = maximumMs >= m_retryMinimumMs ? maximumMs : m_retryMinimumMs;
}

/*-------------------------------------------------------------------------*/

void
CProductState::NoteLaunched( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    m_launchedAtMs = nowMonotonicMs;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::Refuse( CORE::CString* reason, const CORE::CString& text ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != reason )
        *reason = text;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductState::BackoffMs( UInt32 retryCount ) const
{GUCEF_TRACE;

    UInt64 delay = m_retryMinimumMs;
    for ( UInt32 r=1; r<retryCount && delay < m_retryMaximumMs; ++r )
        delay = delay * 2;
    return delay > m_retryMaximumMs ? m_retryMaximumMs : delay;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsPlaying( void ) const
{GUCEF_TRACE;

    return m_processRunning || ( 0 != m_launchedAtMs && m_launchedAtMs + DefaultLaunchGraceMs > m_nowMs );
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsInstalledEffective( const CInstalledProduct* record, const CUpdateTarget::SStatus* ts ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != ts && ts->installedSequence > 0 )
        return true;
    return GUCEF_NULL != record && ( record->IsInstalled() || record->GetStoreManaged() );
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestInstall( UInt64 nowMonotonicMs, CORE::CString* reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_coordinator->FindTarget( m_productId ) )
        return Refuse( reason, "the install of \"" + m_productId + "\" is not set up: no update target" );
    if ( !m_requirementsError.IsNULLOrEmpty() )
        return Refuse( reason, m_requirementsError );
    if ( CIEntitlementProvider::ENTITLEMENT_OWNED != m_entitlement )
        return Refuse( reason, "the player has no right to \"" + m_productId + "\"" );
    if ( !m_parentReady )
        return Refuse( reason, "the parent of \"" + m_productId + "\" is not installed" );
    {
        // a check that runs does not stop an install: the install is queued behind it
        const CUpdateTarget::SStatus ts = m_coordinator->FindTarget( m_productId )->GetStatus();
        if ( m_status.IsBusy() || m_requestQueued || ( ts.busy && CUpdateTarget::TARGETJOB_CHECK != ts.job ) )
            return Refuse( reason, "\"" + m_productId + "\" is busy" );
    }
    if ( m_permanent )
        return Refuse( reason, "\"" + m_productId + "\" failed: retry or repair it" );

    m_paused = false;
    m_installed->SetPaused( m_productId, false );
    m_wantsUpdate = true;
    m_prepareOnly = false;
    m_retryCount = 0;
    m_retryDue = false;
    m_lastError.Clear();
    if ( !m_coordinator->RequestPrepare( m_productId, RequestTag, reason ) )
        return false;
    m_requestQueued = true;
    m_retryKind = RETRY_UPDATE;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestUpdate( UInt64 nowMonotonicMs, CORE::CString* reason )
{GUCEF_TRACE;

    return RequestInstall( nowMonotonicMs, reason );
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestPause( CORE::CString* reason )
{GUCEF_TRACE;

    if ( CProductStatus::PRODUCTSTATE_APPLYING == m_status.GetState() )
        return Refuse( reason, "an apply under way cannot be stopped" );
    m_paused = true;
    m_installed->SetPaused( m_productId, true );
    m_wantsUpdate = false;
    m_retryDue = false;
    m_coordinator->CancelRequest( m_productId, RequestTag );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestResume( UInt64 nowMonotonicMs, CORE::CString* reason )
{GUCEF_TRACE;

    if ( !m_paused )
        return Refuse( reason, "\"" + m_productId + "\" is not paused" );
    return RequestInstall( nowMonotonicMs, reason );
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestRetry( UInt64 nowMonotonicMs, CORE::CString* reason )
{GUCEF_TRACE;

    CUpdateTarget* target = m_coordinator->FindTarget( m_productId );
    if ( GUCEF_NULL == target )
        return Refuse( reason, "the install of \"" + m_productId + "\" is not set up: no update target" );
    if ( m_status.IsBusy() )
        return Refuse( reason, "\"" + m_productId + "\" is busy" );
    if ( !m_requirementsError.IsNULLOrEmpty() )
        return Refuse( reason, m_requirementsError );

    CInstalledProduct record;
    const bool hasRecord = m_installed->Find( m_productId, record );
    const CUpdateTarget::SStatus ts = target->GetStatus();
    const bool installed = IsInstalledEffective( hasRecord ? &record : GUCEF_NULL, &ts );
    const TRetryKind kind = m_retryKind;

    m_permanent = false;
    m_paused = false;
    m_installed->SetPaused( m_productId, false );
    m_retryCount = 0;
    m_retryDue = false;
    m_lastError.Clear();

    bool queued = false;
    if ( RETRY_APPLY == kind )
        queued = m_coordinator->RequestApply( m_productId, RequestTag, true, reason );
    else
    if ( RETRY_VERIFY == kind )
        queued = m_coordinator->RequestVerify( m_productId, RequestTag, reason );
    else
    if ( RETRY_REPAIR == kind || ( CUpdateTarget::TARGETSTATE_FAILED == ts.state && installed ) )
        queued = m_coordinator->RequestRepair( m_productId, RequestTag, reason );
    else
    {
        m_wantsUpdate = !installed || CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == ts.state || RETRY_UPDATE == kind;
        queued = m_wantsUpdate ? m_coordinator->RequestPrepare( m_productId, RequestTag, reason ) : m_coordinator->RequestCheck( m_productId, RequestTag, reason );
    }
    return queued;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestRepair( CORE::CString* reason )
{GUCEF_TRACE;

    CUpdateTarget* target = m_coordinator->FindTarget( m_productId );
    if ( GUCEF_NULL == target )
        return Refuse( reason, "the install of \"" + m_productId + "\" is not set up: no update target" );
    if ( m_status.IsBusy() )
        return Refuse( reason, "\"" + m_productId + "\" is busy" );
    if ( m_processRunning )
        return Refuse( reason, "\"" + m_productId + "\" runs: it cannot be repaired now" );
    CInstalledProduct record;
    const bool hasRecord = m_installed->Find( m_productId, record );
    const CUpdateTarget::SStatus ts = target->GetStatus();
    if ( !IsInstalledEffective( hasRecord ? &record : GUCEF_NULL, &ts ) )
        return Refuse( reason, "\"" + m_productId + "\" is not installed" );
    if ( !m_coordinator->RequestRepair( m_productId, RequestTag, reason ) )
        return false;
    m_permanent = false;
    m_retryCount = 0;
    m_retryDue = false;
    m_retryKind = RETRY_REPAIR;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestCheck( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    CUpdateTarget* target = m_coordinator->FindTarget( m_productId );
    if ( GUCEF_NULL == target || target->IsBusy() || m_coordinator->HasPendingRequest( m_productId ) ||
         m_status.IsBusy() || m_paused || m_permanent || !m_requirementsError.IsNULLOrEmpty() || m_retryDue )
        return false;
    if ( !m_coordinator->RequestCheck( m_productId, RequestTag ) )
        return false;
    m_lastCheckAttemptMs = nowMonotonicMs;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestAutomaticUpdate( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    CUpdateTarget* target = m_coordinator->FindTarget( m_productId );
    if ( GUCEF_NULL == target || m_status.IsBusy() || m_paused || m_permanent || !m_requirementsError.IsNULLOrEmpty() ||
         CIEntitlementProvider::ENTITLEMENT_OWNED != m_entitlement )
        return false;
    m_wantsUpdate = true;
    m_prepareOnly = false;
    // a release that is staged already needs no prepare: the apply follows when the product does not run
    if ( CUpdateTarget::TARGETSTATE_PREPARED == target->GetState() )
        return true;
    if ( !m_coordinator->RequestPrepare( m_productId, RequestTag ) )
        return false;
    m_retryKind = RETRY_UPDATE;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::RequestPrepareOnly( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_coordinator->FindTarget( m_productId ) || m_status.IsBusy() || m_paused || m_permanent || !m_requirementsError.IsNULLOrEmpty() )
        return false;
    m_wantsUpdate = false;
    m_prepareOnly = true;
    if ( !m_coordinator->RequestPrepare( m_productId, RequestTag ) )
        return false;
    m_retryKind = RETRY_UPDATE;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductState::OnJobEnded( const CUpdateTarget::SJobEnd& end, UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    const bool ours = end.tag == RequestTag;
    if ( end.success )
    {
        m_retryCount = 0;
        m_retryDue = false;
        m_permanent = false;
        m_lastError.Clear();
        // a recover that found nothing to recover is no end of what the player asked for
        if ( CUpdateTarget::TARGETJOB_APPLY == end.job ||
             ( CUpdateTarget::TARGETJOB_RECOVER == end.job && ( PATCHER::CProductUpdaterEvents::OUTCOME_RECOVERED_COMMITTED == end.outcome || PATCHER::CProductUpdaterEvents::OUTCOME_RECOVERED_ROLLED_BACK == end.outcome ) ) )
        {
            m_wantsUpdate = false;
            m_prepareOnly = false;
        }
        else
        if ( CUpdateTarget::TARGETJOB_CHECK == end.job )
        {
            m_lastCheckMs = nowMonotonicMs;
            m_installed->RecordCheck( m_productId, nowUtcMs );
        }
        else
        if ( CUpdateTarget::TARGETJOB_PREPARE == end.job && PATCHER::CProductUpdaterEvents::OUTCOME_UP_TO_DATE == end.outcome )
        {
            m_wantsUpdate = false;
            m_prepareOnly = false;
            m_lastCheckMs = nowMonotonicMs;
            m_installed->RecordCheck( m_productId, nowUtcMs );
        }
        return;
    }
    if ( end.cancelled )
        return;

    m_lastError = end.error.IsNULLOrEmpty() ? CORE::CString( "the job failed" ) : end.error;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductState: The " << CUpdateTarget::JobToString( end.job ) << " of \"" << m_productId << "\" failed: " << m_lastError );
    if ( IsRolledBackError( m_lastError ) )
    {
        // the engine keeps the sequence out of later tries: nothing to retry, the old release stays
        m_retryCount = 0;
        m_retryDue = false;
        m_wantsUpdate = false;
        m_prepareOnly = false;
        return;
    }
    if ( IsPermanentError( m_lastError ) )
    {
        m_permanent = true;
        m_retryCount = 0;
        m_retryDue = false;
        m_wantsUpdate = false;
        m_prepareOnly = false;
        return;
    }

    ++m_retryCount;
    m_nextRetryMs = nowMonotonicMs + BackoffMs( m_retryCount );
    m_retryDue = ours && !m_paused;
    switch ( end.job )
    {
        case CUpdateTarget::TARGETJOB_CHECK:    m_retryKind = RETRY_CHECK; break;
        case CUpdateTarget::TARGETJOB_PREPARE:  m_retryKind = RETRY_UPDATE; break;
        case CUpdateTarget::TARGETJOB_APPLY:    m_retryKind = RETRY_APPLY; break;
        case CUpdateTarget::TARGETJOB_VERIFY:   m_retryKind = RETRY_VERIFY; break;
        case CUpdateTarget::TARGETJOB_REPAIR:   m_retryKind = RETRY_REPAIR; break;
        default:                                m_retryDue = false; break;
    }
}

/*-------------------------------------------------------------------------*/

CProductStatus::TProductState
CProductState::ComputeState( const CInstalledProduct* record, bool hasTarget, const CUpdateTarget::SStatus& ts, bool pending, CProductStatus::TProductState& lastKnown ) const
{GUCEF_TRACE;

    const bool installed = IsInstalledEffective( record, hasTarget ? &ts : GUCEF_NULL );
    lastKnown = installed ? CProductStatus::PRODUCTSTATE_READY : CProductStatus::PRODUCTSTATE_NOT_INSTALLED;
    if ( !m_requirementsError.IsNULLOrEmpty() )
        return CProductStatus::PRODUCTSTATE_FAILED;

    CProductStatus::TProductState rest = lastKnown;
    if ( hasTarget )
    {
        switch ( ts.state )
        {
            case CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE:
            case CUpdateTarget::TARGETSTATE_PREPARED:
                rest = installed ? CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE : CProductStatus::PRODUCTSTATE_NOT_INSTALLED;
                break;
            case CUpdateTarget::TARGETSTATE_PREPARING:  rest = CProductStatus::PRODUCTSTATE_DOWNLOADING; break;
            case CUpdateTarget::TARGETSTATE_APPLYING:   rest = CProductStatus::PRODUCTSTATE_APPLYING; break;
            case CUpdateTarget::TARGETSTATE_VERIFYING:  rest = CProductStatus::PRODUCTSTATE_VERIFYING; break;
            case CUpdateTarget::TARGETSTATE_FAILED:     rest = CProductStatus::PRODUCTSTATE_FAILED; break;
            case CUpdateTarget::TARGETSTATE_UNAVAILABLE:rest = CProductStatus::PRODUCTSTATE_UNAVAILABLE; break;
            default: break;
        }
        if ( CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == rest )
            lastKnown = rest;
    }

    if ( hasTarget && ts.busy )
    {
        switch ( ts.job )
        {
            case CUpdateTarget::TARGETJOB_PREPARE:
                return PATCHER::CProductUpdaterEvents::PHASE_TRANSFER == ts.phase ? CProductStatus::PRODUCTSTATE_DOWNLOADING : CProductStatus::PRODUCTSTATE_VERIFYING;
            case CUpdateTarget::TARGETJOB_APPLY:
            case CUpdateTarget::TARGETJOB_RECOVER:
                return CUpdateTarget::TARGETSTATE_VERIFYING == ts.state || PATCHER::CProductUpdaterEvents::PHASE_HEALTH == ts.phase ? CProductStatus::PRODUCTSTATE_VERIFYING : CProductStatus::PRODUCTSTATE_APPLYING;
            case CUpdateTarget::TARGETJOB_VERIFY:
                return CProductStatus::PRODUCTSTATE_VERIFYING;
            case CUpdateTarget::TARGETJOB_REPAIR:
                return CProductStatus::PRODUCTSTATE_REPAIRING;
            default:    // a check changes nothing the player sees: no flicker between the states
            {
                const CProductStatus::TProductState shown = CProductStatus::PRODUCTSTATE_UNAVAILABLE == rest ? lastKnown : rest;
                return ( CProductStatus::PRODUCTSTATE_READY == shown || CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == shown ) && IsPlaying() ? CProductStatus::PRODUCTSTATE_RUNNING : shown;
            }
        }
    }
    if ( hasTarget && pending )
        return CProductStatus::PRODUCTSTATE_QUEUED;

    if ( CProductStatus::PRODUCTSTATE_UNAVAILABLE == rest )
        return rest;        // lastKnown stays what the install is
    if ( CProductStatus::PRODUCTSTATE_FAILED == rest || m_permanent )
        return CProductStatus::PRODUCTSTATE_FAILED;
    if ( m_retryCount > 0 && !m_paused )
        return CProductStatus::PRODUCTSTATE_UNAVAILABLE;
    if ( ( CProductStatus::PRODUCTSTATE_READY == rest || CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == rest ) && IsPlaying() )
        return CProductStatus::PRODUCTSTATE_RUNNING;
    return rest;
}

/*-------------------------------------------------------------------------*/

void
CProductState::ComputeProgress( const CUpdateTarget::SStatus& ts, bool busy, UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    if ( !busy )
    {
        m_sampling = false;
        m_rate = 0.0;
        m_lastBytes = 0;
        return;
    }
    if ( !m_sampling )
    {
        m_sampling = true;
        m_lastBytes = ts.bytesDone;
        m_lastSampleMs = nowMonotonicMs;
        m_rate = 0.0;
        return;
    }
    if ( nowMonotonicMs >= m_lastSampleMs + RateSampleMs )
    {
        const Float64 seconds = (Float64) ( nowMonotonicMs - m_lastSampleMs ) / 1000.0;
        const Float64 delta = ts.bytesDone >= m_lastBytes ? (Float64) ( ts.bytesDone - m_lastBytes ) : 0.0;
        const Float64 instant = delta / seconds;
        m_rate = 0.0 == m_rate ? instant : m_rate * 0.7 + instant * 0.3;
        m_lastBytes = ts.bytesDone;
        m_lastSampleMs = nowMonotonicMs;
    }
}

/*-------------------------------------------------------------------------*/

void
CProductState::ComputeActions( CProductStatus& status, bool installed ) const
{GUCEF_TRACE;

    status.SetActions( 0 );
    const bool owned = CIEntitlementProvider::ENTITLEMENT_OWNED == m_entitlement;
    const bool parentOk = m_parentReady;
    const bool paused = m_paused;
    switch ( status.GetState() )
    {
        case CProductStatus::PRODUCTSTATE_NOT_INSTALLED:
            if ( owned && parentOk )
                status.AddAction( paused ? CProductStatus::PRODUCTACTION_RESUME : CProductStatus::PRODUCTACTION_INSTALL );
            if ( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == m_entitlement && m_canBuy )
                status.AddAction( CProductStatus::PRODUCTACTION_BUY );
            break;
        case CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE:
            if ( owned )
                status.AddAction( paused ? CProductStatus::PRODUCTACTION_RESUME : CProductStatus::PRODUCTACTION_UPDATE );
            if ( m_launchable )
                status.AddAction( CProductStatus::PRODUCTACTION_PLAY );
            if ( installed && !m_processRunning )
                status.AddAction( CProductStatus::PRODUCTACTION_REPAIR );
            break;
        case CProductStatus::PRODUCTSTATE_QUEUED:
        case CProductStatus::PRODUCTSTATE_DOWNLOADING:
        case CProductStatus::PRODUCTSTATE_VERIFYING:
        case CProductStatus::PRODUCTSTATE_REPAIRING:
            status.AddAction( CProductStatus::PRODUCTACTION_PAUSE );
            break;
        case CProductStatus::PRODUCTSTATE_READY:
            if ( m_launchable )
                status.AddAction( CProductStatus::PRODUCTACTION_PLAY );
            if ( paused && owned )
                status.AddAction( CProductStatus::PRODUCTACTION_RESUME );
            if ( installed )
                status.AddAction( CProductStatus::PRODUCTACTION_REPAIR );
            break;
        case CProductStatus::PRODUCTSTATE_FAILED:
            status.AddAction( CProductStatus::PRODUCTACTION_RETRY );
            if ( installed && !m_processRunning )
                status.AddAction( CProductStatus::PRODUCTACTION_REPAIR );
            break;
        case CProductStatus::PRODUCTSTATE_UNAVAILABLE:
            status.AddAction( CProductStatus::PRODUCTACTION_RETRY );
            if ( m_launchable )
                status.AddAction( CProductStatus::PRODUCTACTION_PLAY );
            break;
        case CProductStatus::PRODUCTSTATE_APPLYING:
        case CProductStatus::PRODUCTSTATE_RUNNING:
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CProductState::SyncRegistry( const CInstalledProduct* record, bool hasTarget, const CUpdateTarget::SStatus& ts, CProductStatus::TProductState state, UInt64 nowUtcMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL == record )
        return;
    // what the engine installed is the truth of the sequence and the version
    if ( hasTarget && ts.installedSequence > 0 && ( ts.installedSequence != record->GetInstalledSequence() || ts.installedVersion != record->GetInstalledVersion() ||
         ( !ts.channel.IsNULLOrEmpty() && ts.channel != record->GetChannel() ) ) )
    {
        CInstalledProduct updated( *record );
        updated.SetInstalledSequence( ts.installedSequence );
        updated.SetInstalledVersion( ts.installedVersion );
        if ( !ts.channel.IsNULLOrEmpty() )
            updated.SetChannel( ts.channel );
        m_installed->Set( updated );
    }
    // only a state at rest is kept: the work in progress is not worth a store
    if ( !CProductStatus::IsBusyState( state ) )
    {
        const CProductStatus::TProductState kept = CProductStatus::PRODUCTSTATE_RUNNING == state ? CProductStatus::PRODUCTSTATE_READY : state;
        m_installed->SetState( m_productId, CProductStatus::StateToString( kept ), m_lastError );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductState::Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    m_nowMs = nowMonotonicMs;
    CInstalledProduct record;
    const bool hasRecord = m_installed->Find( m_productId, record );
    CUpdateTarget* target = m_coordinator->FindTarget( m_productId );
    const bool hasTarget = GUCEF_NULL != target;
    CUpdateTarget::SStatus ts = hasTarget ? target->GetStatus() : CUpdateTarget::SStatus();
    if ( hasRecord )
        m_paused = record.GetPaused();

    if ( hasTarget && ts.jobsEnded != m_seenJobEnds )
    {
        m_seenJobEnds = ts.jobsEnded;
        CUpdateTarget::SJobEnd end;
        if ( target->GetLastJobEnd( end ) )
            OnJobEnded( end, nowMonotonicMs, nowUtcMs );
    }

    bool pending = hasTarget && m_coordinator->HasPendingRequest( m_productId );
    const bool busy = hasTarget && ts.busy;
    if ( m_requestQueued && !pending && !busy )
        m_requestQueued = false;
    m_applyWaiting = hasTarget && !busy && CUpdateTarget::TARGETSTATE_PREPARED == ts.state && m_wantsUpdate;

    // the staged release is applied as soon as the product does not run
    if ( m_applyWaiting && !pending && !m_paused && !m_permanent && !m_processRunning && m_requirementsError.IsNULLOrEmpty() )
    {
        if ( m_coordinator->RequestApply( m_productId, RequestTag, true ) )
        {
            m_retryKind = RETRY_APPLY;
            pending = true;
        }
    }
    // what failed for a reason that may pass is tried again
    if ( m_retryDue && !busy && !pending && !m_paused && nowMonotonicMs >= m_nextRetryMs )
    {
        bool queued = false;
        switch ( m_retryKind )
        {
            case RETRY_CHECK:   queued = m_coordinator->RequestCheck( m_productId, RequestTag ); break;
            case RETRY_UPDATE:  queued = m_coordinator->RequestPrepare( m_productId, RequestTag ); break;
            case RETRY_APPLY:   queued = m_processRunning ? false : m_coordinator->RequestApply( m_productId, RequestTag, true ); break;
            case RETRY_VERIFY:  queued = m_coordinator->RequestVerify( m_productId, RequestTag ); break;
            case RETRY_REPAIR:  queued = m_coordinator->RequestRepair( m_productId, RequestTag ); break;
            default:            break;
        }
        if ( queued )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductState: Trying the work of \"" << m_productId << "\" again, attempt " << ( m_retryCount + 1 ) );
            m_retryDue = false;
            pending = true;
        }
        else
        if ( RETRY_NONE == m_retryKind )
            m_retryDue = false;
        else
            m_nextRetryMs = nowMonotonicMs + 1000;
    }

    CProductStatus::TProductState lastKnown = CProductStatus::PRODUCTSTATE_NOT_INSTALLED;
    const CProductStatus::TProductState state = ComputeState( hasRecord ? &record : GUCEF_NULL, hasTarget, ts, pending, lastKnown );
    ComputeProgress( ts, busy && CUpdateTarget::TARGETJOB_PREPARE == ts.job, nowMonotonicMs );
    SyncRegistry( hasRecord ? &record : GUCEF_NULL, hasTarget, ts, state, nowUtcMs );

    CProductStatus status;
    status.SetProductId( m_productId );
    status.SetName( m_definition.GetName().IsNULLOrEmpty() ? m_productId : m_definition.GetName() );
    status.SetDescription( m_definition.GetDescription() );
    status.SetParentId( m_definition.GetParent() );
    status.SetState( state );
    status.SetLastKnownState( CProductStatus::PRODUCTSTATE_UNAVAILABLE == state ? lastKnown : state );
    status.SetAggregateState( state );
    status.SetChannel( hasTarget && !ts.channel.IsNULLOrEmpty() ? ts.channel : ( hasRecord ? record.GetChannel() : CORE::CString::Empty ) );
    status.SetInstalledVersion( hasTarget && !ts.installedVersion.IsNULLOrEmpty() ? ts.installedVersion : ( hasRecord ? record.GetInstalledVersion() : CORE::CString::Empty ) );
    status.SetInstalledSequence( hasTarget && ts.installedSequence > 0 ? ts.installedSequence : ( hasRecord ? record.GetInstalledSequence() : 0 ) );
    status.SetAvailableVersion( hasTarget ? ts.availableVersion : CORE::CString::Empty );
    status.SetAvailableSequence( hasTarget ? ts.availableSequence : 0 );

    CORE::CString phase;
    if ( busy )
    {
        switch ( ts.phase )
        {
            case PATCHER::CProductUpdaterEvents::PHASE_CHECK:       phase = "checking"; break;
            case PATCHER::CProductUpdaterEvents::PHASE_SCAN:
            case PATCHER::CProductUpdaterEvents::PHASE_PLAN:        phase = "verifying"; break;
            case PATCHER::CProductUpdaterEvents::PHASE_TRANSFER:    phase = "downloading"; break;
            case PATCHER::CProductUpdaterEvents::PHASE_APPLY:       phase = "applying"; break;
            case PATCHER::CProductUpdaterEvents::PHASE_HEALTH:
            case PATCHER::CProductUpdaterEvents::PHASE_COMMIT:      phase = "verifying"; break;
            default:                                                phase = "working"; break;
        }
    }
    else
    if ( pending )
        phase = "waiting";
    else
    if ( CProductStatus::PRODUCTSTATE_UNAVAILABLE == state )
        phase = "waiting for a source";
    status.SetPhaseText( phase );

    if ( busy && CUpdateTarget::TARGETJOB_PREPARE == ts.job )
    {
        status.SetBytesDone( ts.bytesDone );
        status.SetBytesTotal( ts.bytesTotal );
        status.SetBytesPerSecond( m_rate );
        status.SetEtaMs( m_rate > 1.0 && ts.bytesTotal > ts.bytesDone ? (Int64) ( (Float64) ( ts.bytesTotal - ts.bytesDone ) / m_rate * 1000.0 ) : -1 );
    }
    else
        status.SetEtaMs( -1 );

    status.SetLastError( m_lastError.IsNULLOrEmpty() ? ( hasTarget && CProductStatus::PRODUCTSTATE_FAILED == state ? ts.lastError : CORE::CString::Empty ) : m_lastError );
    if ( !m_requirementsError.IsNULLOrEmpty() )
        status.SetLastError( m_requirementsError );
    status.SetRetryCount( m_retryCount );
    status.SetRetryInMs( m_retryDue && m_nextRetryMs > nowMonotonicMs ? m_nextRetryMs - nowMonotonicMs : 0 );
    status.SetPaused( m_paused );
    status.SetStoreManaged( hasRecord && record.GetStoreManaged() );
    status.SetStoreId( hasRecord ? record.GetStoreId() : CORE::CString::Empty );
    status.SetEntitlement( m_entitlement );
    status.SetPriceText( m_priceText );
    status.SetLaunchable( m_launchable );
    status.SetUpdatePolicy( hasRecord ? record.GetUpdatePolicy() : CORE::CString( "manual" ) );
    ComputeActions( status, IsInstalledEffective( hasRecord ? &record : GUCEF_NULL, hasTarget ? &ts : GUCEF_NULL ) );

    const bool changed = !m_hasStatus || !( status == m_status );
    m_status = status;
    m_hasStatus = true;
    return changed;
}

/*-------------------------------------------------------------------------*/

const CProductStatus&
CProductState::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsApplyWaiting( void ) const
{GUCEF_TRACE;

    return m_applyWaiting;
}

/*-------------------------------------------------------------------------*/

void
CProductState::ClearLaunched( void )
{GUCEF_TRACE;

    m_launchedAtMs = 0;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::WantsUpdate( void ) const
{GUCEF_TRACE;

    return m_wantsUpdate;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsPrepareOnly( void ) const
{GUCEF_TRACE;

    return m_prepareOnly;
}

/*-------------------------------------------------------------------------*/

bool
CProductState::IsPermanentlyFailed( void ) const
{GUCEF_TRACE;

    return m_permanent;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductState::GetLastCheckMs( void ) const
{GUCEF_TRACE;

    return m_lastCheckMs > m_lastCheckAttemptMs ? m_lastCheckMs : m_lastCheckAttemptMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
