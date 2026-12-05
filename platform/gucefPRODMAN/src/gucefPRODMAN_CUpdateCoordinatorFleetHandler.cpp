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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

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

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"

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

const CORE::CString CUpdateCoordinatorFleetHandler::OrdersFileName = "fleet-orders.json";
const UInt32 CUpdateCoordinatorFleetHandler::CurrentVersion;
const UInt32 CUpdateCoordinatorFleetHandler::MaxRecordsPerTarget;
const UInt32 CUpdateCoordinatorFleetHandler::DefaultProgressIntervalMs;
const UInt32 CUpdateCoordinatorFleetHandler::MaxFilesInDetail;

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
CodecOf( const CUpdateTargetSettings& target )
{GUCEF_TRACE;

    return target.engine.documentCodec.IsNULLOrEmpty() ? PATCHER::CProductUpdaterSettings::DefaultDocumentCodec : target.engine.documentCodec;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ShortDigest( const CORE::CString& sha256 )
{GUCEF_TRACE;

    // a digest is 64 ASCII hex digits: the bytes are the code points
    if ( sha256.IsNULLOrEmpty() )
        return "none";
    const UInt32 bytes = sha256.ByteSize() > 0 ? sha256.ByteSize() - 1 : 0;
    return bytes > 12 ? CORE::CString( sha256.C_String(), 12 ) + "..." : sha256;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateCoordinatorFleetHandler::SOrder::SOrder( void )
    : record()
    , number( 0 )
    , reverifying( false )
    , lastProgressMs( 0 )
    , lastProgressBytes( 0 )
    , waitingForSource( false )
    , sourceLossesAtPrepare( 0 )
    , sourceRetries( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateCoordinatorFleetHandler::CUpdateCoordinatorFleetHandler( CUpdateCoordinator& coordinator, CFleetNodeLink* link )
    : CIFleetNodeHandler()
    , m_coordinator( coordinator )
    , m_link( link )
    , m_orders()
    , m_nextNumber( 1 )
    , m_dirtyTargets()
    , m_outbox()
    , m_lastJobEndSerial( 0 )
    , m_progressIntervalMs( DefaultProgressIntervalMs )
    , m_sources( GUCEF_NULL )
    , m_lock()
    , m_flushLock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateCoordinatorFleetHandler::~CUpdateCoordinatorFleetHandler()
{GUCEF_TRACE;

    StoreDirty();
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::SetLink( CFleetNodeLink* link )
{GUCEF_TRACE;

    MT::CScopeMutex flush( m_flushLock );
    MT::CScopeMutex lock( m_lock );
    m_link = link;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::SetProgressIntervalMs( UInt32 intervalMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_progressIntervalMs = intervalMs;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateCoordinatorFleetHandler::GetOrdersPath( const CUpdateTargetSettings& target )
{GUCEF_TRACE;

    const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( target.installRoot );
    return PATCHER::CApplyTransaction::GetPatchDir( root ) + '/' + OrdersFileName;
}

/*-------------------------------------------------------------------------*/

CUpdateCoordinatorFleetHandler::SOrder*
CUpdateCoordinatorFleetHandler::FindOpenOrderOfTarget( const CORE::CString& targetId, const CORE::CString& exceptOrderId )
{GUCEF_TRACE;

    for ( TOrderMap::iterator i = m_orders.begin(); i != m_orders.end(); ++i )
    {
        SOrder& order = (*i).second;
        if ( order.record.targetId == targetId && order.record.orderId != exceptOrderId && !order.record.IsTerminal() )
            return &order;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::SetSourceAvailability( const CIUpdateSourceAvailability* sources )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_sources = sources;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinatorFleetHandler::StartPrepare( SOrder& order, CORE::CString* why )
{GUCEF_TRACE;

    // a target without a source now waits for one: the hub of its share away is no reason to fail the order
    CORE::CString reason;
    if ( GUCEF_NULL != m_sources && !m_sources->IsTargetSourceAvailable( order.record.targetId, reason ) )
    {
        order.waitingForSource = true;
        SetOrderState( order, FLEETNODESTATE_PREPARING, "waiting for a source: " + reason );
        return true;
    }
    if ( !m_coordinator.RequestPrepare( order.record.targetId, order.record.orderId, why ) )
        return false;
    order.waitingForSource = false;
    order.sourceLossesAtPrepare = GUCEF_NULL != m_sources ? m_sources->GetTargetSourceLossCount( order.record.targetId ) : 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::StartWaitingPrepares( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sources )
        return;
    for ( TOrderMap::iterator i = m_orders.begin(); i != m_orders.end(); ++i )
    {
        SOrder& order = (*i).second;
        if ( !order.waitingForSource || order.record.IsTerminal() )
        {
            order.waitingForSource = false;
            continue;
        }
        CORE::CString reason;
        if ( !m_sources->IsTargetSourceAvailable( order.record.targetId, reason ) )
            continue;
        CUpdateTarget* target = m_coordinator.FindTarget( order.record.targetId );
        if ( GUCEF_NULL == target || target->IsBusy() || m_coordinator.HasPendingRequest( order.record.targetId ) )
            continue;
        if ( StartPrepare( order, GUCEF_NULL ) && !order.waitingForSource )
            SetOrderState( order, FLEETNODESTATE_PREPARING, "a source is there: queued" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::SetOrderState( SOrder& order, TFleetNodeState state, const CORE::CString& detail, UInt64 bytesDone, UInt64 bytesTotal )
{GUCEF_TRACE;

    const bool changed = order.record.state != state || order.record.detail != detail;
    order.record.state = state;
    order.record.detail = detail;
    if ( changed )
    {
        order.record.updatedUtcMs = NowUtcMs();
        m_dirtyTargets.insert( order.record.targetId );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << order.record.orderId << " of \"" << order.record.targetId << "\" is " <<
            FleetNodeStateToString( state ) << ( detail.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + detail ) );
    }
    if ( IsFleetNodeStateReportable( state ) )
        QueueReport( CFleetNodeOrderStatus( order.record.orderId, state, detail, bytesDone, bytesTotal ) );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::QueueReport( const CFleetNodeOrderStatus& status )
{GUCEF_TRACE;

    m_outbox.push_back( status );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::FlushReports( void )
{GUCEF_TRACE;

    // one flush at a time keeps the reports in the order they were made; the link is called without the lock
    MT::CScopeMutex flush( m_flushLock );
    TFleetNodeOrderStatusVector reports;
    CFleetNodeLink* link = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        reports.swap( m_outbox );
        link = m_link;
    }
    if ( GUCEF_NULL == link )
        return;
    for ( size_t i=0; i<reports.size(); ++i )
    {
        if ( !link->ReportStatus( reports[ i ] ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The report of the order " << reports[ i ].orderId << " was dropped: the queue of the link is full" );
    }
}

/*-------------------------------------------------------------------------*/

TFleetNodeDecision
CUpdateCoordinatorFleetHandler::OnPrepare( const CFleetCommand& command, CORE::CString& reason )
{GUCEF_TRACE;

    TFleetNodeDecision decision = FLEETDECISION_REFUSED;
    {
        MT::CScopeMutex lock( m_lock );
        reason.Clear();

        // a kind of a later minor of the contract: refused, not taken for an update
        if ( (UInt32) command.kind >= (UInt32) FLEETORDERKIND_COUNT )
        {
            reason = "this node does not know the kind of the order " + command.orderId + ": it carries out update, verify and repair";
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << command.orderId << " is refused: " << reason );
            return FLEETDECISION_REFUSED;
        }

        CUpdateTarget* target = m_coordinator.FindTargetFor( command.product, command.channel );
        if ( GUCEF_NULL == target )
        {
            reason = "this node has no target for " + command.product + "/" + command.channel;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << command.orderId << " is refused: " << reason );
            return FLEETDECISION_REFUSED;
        }
        const CUpdateTargetSettings& settings = target->GetSettings();
        if ( FLEETFORCEPUSH_ACCEPT != settings.forcePush )
        {
            reason = "the target \"" + settings.id + "\" does not accept force push";
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << command.orderId << " is refused: " << reason );
            return FLEETDECISION_REFUSED;
        }

        TOrderMap::iterator known = m_orders.find( command.orderId );
        if ( known != m_orders.end() )
        {
            // asked again: the answer of the first time, and the state once more for a hub that missed it
            SOrder& order = (*known).second;
            switch ( order.record.state )
            {
                case FLEETNODESTATE_DONE:
                case FLEETNODESTATE_SKIPPED:
                {
                    reason = "the order is " + FleetNodeStateToString( order.record.state ) + " here";
                    return FLEETDECISION_ALREADY_DONE;
                }
                case FLEETNODESTATE_REFUSED:
                case FLEETNODESTATE_ABORTED:
                {
                    reason = order.record.detail.IsNULLOrEmpty() ? "the order was " + FleetNodeStateToString( order.record.state ) + " here" : order.record.detail;
                    return FLEETDECISION_REFUSED;
                }
                default:
                {
                    if ( IsFleetNodeStateReportable( order.record.state ) )
                        QueueReport( CFleetNodeOrderStatus( order.record.orderId, order.record.state, order.record.detail ) );
                    reason = "the order is " + FleetNodeStateToString( order.record.state ) + " here";
                    decision = FLEETDECISION_ACCEPTED;
                    break;
                }
            }
        }
        else
        if ( FLEETORDERKIND_UPDATE != command.kind )
        {
            decision = PrepareScan( command, *target, reason );
            if ( FLEETDECISION_ACCEPTED != decision )
                return decision;
        }
        else
        {
            const CUpdateTarget::SStatus status = target->GetStatus();
            if ( status.installedSequence >= command.sequence )
            {
                SOrder& order = m_orders[ command.orderId ];
                order.number = m_nextNumber++;
                order.record.orderId = command.orderId;
                order.record.targetId = settings.id;
                order.record.product = command.product;
                order.record.channel = command.channel;
                order.record.sequence = command.sequence;
                order.record.manifestSha256 = command.manifestSha256;
                reason = "the installed sequence " + CORE::ToString( status.installedSequence ) + " is at or above the sequence of the order";
                order.record.state = FLEETNODESTATE_SKIPPED;
                order.record.detail = reason;
                order.record.updatedUtcMs = NowUtcMs();
                m_dirtyTargets.insert( settings.id );
                Prune( settings.id );
                return FLEETDECISION_ALREADY_DONE;
            }

            SOrder* other = FindOpenOrderOfTarget( settings.id, command.orderId );
            if ( GUCEF_NULL != other )
            {
                if ( FLEETNODESTATE_PREPARED == other->record.state )
                {
                    // an older order that only waits for its apply gives way to the new one
                    SetOrderState( *other, FLEETNODESTATE_ABORTED, "superseded by the order " + command.orderId );
                }
                else
                {
                    reason = "the target \"" + settings.id + "\" works on the order " + other->record.orderId;
                    return FLEETDECISION_BUSY;
                }
            }
            if ( status.busy || m_coordinator.HasPendingRequest( settings.id ) )
            {
                reason = "the target \"" + settings.id + "\" runs a job (" + CUpdateTarget::JobToString( status.job ) + ")";
                return FLEETDECISION_BUSY;
            }

            SOrder candidate;
            candidate.record.orderId = command.orderId;
            candidate.record.targetId = settings.id;
            candidate.record.product = command.product;
            candidate.record.channel = command.channel;
            candidate.record.sequence = command.sequence;
            candidate.record.manifestSha256 = command.manifestSha256;
            candidate.record.state = FLEETNODESTATE_PENDING;
            CORE::CString why;
            if ( !StartPrepare( candidate, &why ) )
            {
                reason = "the prepare cannot be queued: " + why;
                return FLEETDECISION_BUSY;
            }
            SOrder& order = m_orders[ command.orderId ];
            order = candidate;
            order.number = m_nextNumber++;
            if ( !order.waitingForSource )
                SetOrderState( order, FLEETNODESTATE_PREPARING, "queued" );
            Prune( settings.id );
            decision = FLEETDECISION_ACCEPTED;
        }
    }
    FlushReports();
    return decision;
}

/*-------------------------------------------------------------------------*/

TFleetNodeDecision
CUpdateCoordinatorFleetHandler::OnApply( const CFleetCommand& command, CORE::CString& reason )
{GUCEF_TRACE;

    TFleetNodeDecision decision = FLEETDECISION_REFUSED;
    {
        MT::CScopeMutex lock( m_lock );
        reason.Clear();
        if ( (UInt32) command.kind >= (UInt32) FLEETORDERKIND_COUNT )
        {
            reason = "this node does not know the kind of the order " + command.orderId + ": it carries out update, verify and repair";
            return FLEETDECISION_REFUSED;
        }
        TOrderMap::iterator known = m_orders.find( command.orderId );
        if ( known == m_orders.end() )
        {
            CUpdateTarget* target = m_coordinator.FindTargetFor( command.product, command.channel );
            if ( FLEETORDERKIND_UPDATE == command.kind && GUCEF_NULL != target && target->GetStatus().installedSequence >= command.sequence )
            {
                reason = "the installed sequence is at or above the sequence of the order";
                return FLEETDECISION_ALREADY_DONE;
            }
            reason = "this node did not prepare the order " + command.orderId;
            return FLEETDECISION_REFUSED;
        }

        SOrder& order = (*known).second;
        if ( order.record.kind != command.kind )
        {
            reason = "the order " + command.orderId + " is a " + FleetOrderKindToString( order.record.kind ) + " here, not a " + FleetOrderKindToString( command.kind );
            return FLEETDECISION_REFUSED;
        }
        switch ( order.record.state )
        {
            case FLEETNODESTATE_APPLYING:
            case FLEETNODESTATE_VERIFYING:
            {
                reason = "the order is " + FleetNodeStateToString( order.record.state ) + " here";
                return FLEETDECISION_ACCEPTED;
            }
            case FLEETNODESTATE_DONE:
            {
                reason = "the order is done here";
                return FLEETDECISION_ALREADY_DONE;
            }
            case FLEETNODESTATE_PENDING:
            case FLEETNODESTATE_PREPARING:
            {
                reason = "the order is still being prepared";
                return FLEETDECISION_BUSY;
            }
            case FLEETNODESTATE_PREPARED:
            {
                if ( FLEETORDERKIND_UPDATE != order.record.kind )
                {
                    decision = ApplyScan( order, reason );
                    if ( FLEETDECISION_ACCEPTED != decision )
                        return decision;
                    break;
                }
                CUpdateTarget* target = m_coordinator.FindTarget( order.record.targetId );
                if ( GUCEF_NULL == target )
                {
                    reason = "the target \"" + order.record.targetId + "\" of the order is gone";
                    return FLEETDECISION_REFUSED;
                }
                if ( order.reverifying )
                {
                    reason = "the release of the order is being verified again";
                    return FLEETDECISION_BUSY;
                }
                UInt64 prepared = 0;
                const bool hasPrepared = target->GetUpdater().HasPreparedRelease( &prepared );
                if ( !hasPrepared || prepared != order.record.verifiedSequence || 0 == prepared )
                {
                    // only what this node verified for the order is applied: prepare and verify it again first
                    if ( !target->IsBusy() && !m_coordinator.HasPendingRequest( order.record.targetId ) &&
                         m_coordinator.RequestPrepare( order.record.targetId, order.record.orderId ) )
                        order.reverifying = true;
                    reason = "the release of the order is staged again and verified before it is applied";
                    return FLEETDECISION_BUSY;
                }
                if ( target->IsBusy() || m_coordinator.HasPendingRequest( order.record.targetId ) )
                {
                    reason = "the target \"" + order.record.targetId + "\" runs a job";
                    return FLEETDECISION_BUSY;
                }
                CORE::CString why;
                if ( !m_coordinator.RequestApply( order.record.targetId, order.record.orderId, true, &why ) )
                {
                    reason = "the apply cannot be queued: " + why;
                    return FLEETDECISION_BUSY;
                }
                SetOrderState( order, FLEETNODESTATE_APPLYING, "switching to sequence " + CORE::ToString( order.record.verifiedSequence ) );
                decision = FLEETDECISION_ACCEPTED;
                break;
            }
            default:
            {
                reason = order.record.detail.IsNULLOrEmpty() ? "the order is " + FleetNodeStateToString( order.record.state ) + " here" : order.record.detail;
                return FLEETDECISION_REFUSED;
            }
        }
    }
    FlushReports();
    return decision;
}

/*-------------------------------------------------------------------------*/

TFleetNodeDecision
CUpdateCoordinatorFleetHandler::PrepareScan( const CFleetCommand& command, CUpdateTarget& target, CORE::CString& reason )
{GUCEF_TRACE;

    const CUpdateTargetSettings& settings = target.GetSettings();
    const CORE::CString kindName = FleetOrderKindToString( command.kind );
    const CUpdateTarget::SStatus status = target.GetStatus();

    // what the order names has to be what is installed: a verify or repair is of one release
    if ( 0 == status.installedSequence )
        reason = "nothing is installed in the target \"" + settings.id + "\" to " + kindName;
    else
    if ( 0 != command.sequence && status.installedSequence != command.sequence )
        reason = "the installed sequence " + CORE::ToString( status.installedSequence ) + " is not the sequence " + CORE::ToString( command.sequence ) + " the order names";
    else
    if ( !command.manifestSha256.IsNULLOrEmpty() && status.installedManifestSha256 != command.manifestSha256 )
        reason = "the installed manifest (" + ShortDigest( status.installedManifestSha256 ) + ") is not the one the order names (" + ShortDigest( command.manifestSha256 ) + ")";
    if ( !reason.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << command.orderId << " is refused: " << reason );
        return FLEETDECISION_REFUSED;
    }

    SOrder* other = FindOpenOrderOfTarget( settings.id, command.orderId );
    if ( GUCEF_NULL != other )
    {
        if ( FLEETNODESTATE_PREPARED == other->record.state )
        {
            // an older order that only waits for its apply gives way to the new one
            SetOrderState( *other, FLEETNODESTATE_ABORTED, "superseded by the order " + command.orderId );
        }
        else
        {
            reason = "the target \"" + settings.id + "\" works on the order " + other->record.orderId;
            return FLEETDECISION_BUSY;
        }
    }

    SOrder& order = m_orders[ command.orderId ];
    order = SOrder();
    order.number = m_nextNumber++;
    order.record.orderId = command.orderId;
    order.record.targetId = settings.id;
    order.record.product = command.product;
    order.record.channel = command.channel;
    order.record.kind = command.kind;
    order.record.sequence = command.sequence;
    order.record.manifestSha256 = command.manifestSha256;
    order.record.verifiedSequence = status.installedSequence;
    SetOrderState( order, FLEETNODESTATE_PREPARED, "nothing to stage: the " + kindName + " runs on the install of sequence " + CORE::ToString( status.installedSequence ) );
    Prune( settings.id );
    reason.Clear();
    return FLEETDECISION_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

TFleetNodeDecision
CUpdateCoordinatorFleetHandler::ApplyScan( SOrder& order, CORE::CString& reason )
{GUCEF_TRACE;

    CUpdateTarget* target = m_coordinator.FindTarget( order.record.targetId );
    if ( GUCEF_NULL == target )
    {
        reason = "the target \"" + order.record.targetId + "\" of the order is gone";
        return FLEETDECISION_REFUSED;
    }
    const bool repair = FLEETORDERKIND_REPAIR == order.record.kind;
    if ( target->IsBusy() || m_coordinator.HasPendingRequest( order.record.targetId ) )
    {
        reason = "the target \"" + order.record.targetId + "\" runs a job";
        return FLEETDECISION_BUSY;
    }
    // the sources are what a repair restores from: it waits for one rather than failing
    CORE::CString unavailable;
    if ( repair && GUCEF_NULL != m_sources && !m_sources->IsTargetSourceAvailable( order.record.targetId, unavailable ) )
    {
        reason = "waiting for a source: " + unavailable;
        return FLEETDECISION_BUSY;
    }
    CORE::CString why;
    const bool queued = repair ? m_coordinator.RequestRepair( order.record.targetId, order.record.orderId, &why ) :
                                 m_coordinator.RequestVerify( order.record.targetId, order.record.orderId, &why );
    if ( !queued )
    {
        reason = "the " + FleetOrderKindToString( order.record.kind ) + " cannot be queued: " + why;
        return FLEETDECISION_BUSY;
    }
    SetOrderState( order, FLEETNODESTATE_APPLYING, repair ? "repairing the install of sequence " + CORE::ToString( order.record.verifiedSequence ) :
                                                          "verifying the install of sequence " + CORE::ToString( order.record.verifiedSequence ) );
    return FLEETDECISION_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

TFleetNodeDecision
CUpdateCoordinatorFleetHandler::OnAbort( const CORE::CString& orderId, CORE::CString& reason )
{GUCEF_TRACE;

    TFleetNodeDecision decision = FLEETDECISION_ALREADY_DONE;
    {
        MT::CScopeMutex lock( m_lock );
        reason.Clear();
        TOrderMap::iterator known = m_orders.find( orderId );
        if ( known == m_orders.end() || (*known).second.record.IsTerminal() )
        {
            reason = "there is nothing to stop";
            return FLEETDECISION_ALREADY_DONE;
        }
        SOrder& order = (*known).second;
        switch ( order.record.state )
        {
            case FLEETNODESTATE_APPLYING:
            case FLEETNODESTATE_VERIFYING:
            {
                reason = "the apply is under way and is not stopped: its outcome is reported";
                return FLEETDECISION_REFUSED;
            }
            case FLEETNODESTATE_PREPARED:
            {
                SetOrderState( order, FLEETNODESTATE_ABORTED, "aborted by the hub; the stage is kept" );
                decision = FLEETDECISION_ACCEPTED;
                break;
            }
            default:
            {
                m_coordinator.CancelRequest( order.record.targetId, orderId );
                SetOrderState( order, FLEETNODESTATE_ABORTED, "aborted by the hub while preparing" );
                decision = FLEETDECISION_ACCEPTED;
                break;
            }
        }
    }
    FlushReports();
    return decision;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::GetStatus( TFleetNodeOrderStatusVector& orders, TFleetNodeTargetVector& targets )
{GUCEF_TRACE;

    orders.clear();
    {
        MT::CScopeMutex lock( m_lock );
        GUCEF::map< UInt64, const SOrder* > byNumber;
        for ( TOrderMap::const_iterator i = m_orders.begin(); i != m_orders.end(); ++i )
            byNumber[ (*i).second.number ] = &(*i).second;
        for ( GUCEF::map< UInt64, const SOrder* >::const_iterator i = byNumber.begin(); i != byNumber.end(); ++i )
        {
            const CUpdateOrderRecord& record = (*i).second->record;
            if ( IsFleetNodeStateReportable( record.state ) )
                orders.push_back( CFleetNodeOrderStatus( record.orderId, record.state, record.detail ) );
        }
    }
    m_coordinator.GetFleetTargets( targets );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinatorFleetHandler::GetOrder( const CORE::CString& orderId, CUpdateOrderRecord& record ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TOrderMap::const_iterator i = m_orders.find( orderId );
    if ( i == m_orders.end() )
        return false;
    record = (*i).second.record;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::GetOrders( TUpdateOrderRecordVector& records ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    records.clear();
    for ( TOrderMap::const_iterator i = m_orders.begin(); i != m_orders.end(); ++i )
        records.push_back( (*i).second.record );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::HandleJobEnd( const CUpdateTarget::SJobEnd& end )
{GUCEF_TRACE;

    if ( end.tag.IsNULLOrEmpty() )
        return;
    TOrderMap::iterator i = m_orders.find( end.tag );
    if ( i == m_orders.end() )
        return;
    SOrder& order = (*i).second;
    if ( order.record.targetId != end.targetId || order.record.IsTerminal() )
        return;

    if ( CUpdateTarget::TARGETJOB_PREPARE == end.job )
    {
        if ( FLEETNODESTATE_PREPARING != order.record.state && FLEETNODESTATE_PREPARED != order.record.state )
            return;
        const bool again = order.reverifying;
        order.reverifying = false;
        if ( end.cancelled )
        {
            // not aborted (that is terminal already): a shutdown; the order is prepared again at the next start
            return;
        }
        if ( end.success && TE::OUTCOME_PREPARED == end.outcome )
        {
            if ( end.targetSequence < order.record.sequence )
            {
                SetOrderState( order, FLEETNODESTATE_FAILED, "the sources hold sequence " + CORE::ToString( end.targetSequence ) +
                               ", the order names sequence " + CORE::ToString( order.record.sequence ) );
                return;
            }
            if ( !order.record.manifestSha256.IsNULLOrEmpty() && order.record.manifestSha256 != end.manifestSha256 )
            {
                SetOrderState( order, FLEETNODESTATE_FAILED, "the manifest the sources verified (" + ShortDigest( end.manifestSha256 ) +
                               ") is not the one the order names (" + ShortDigest( order.record.manifestSha256 ) + "): nothing is applied" );
                return;
            }
            order.record.verifiedSequence = end.targetSequence;
            SetOrderState( order, FLEETNODESTATE_PREPARED, ( again ? "verified again: sequence " : "staged and verified: sequence " ) + CORE::ToString( end.targetSequence ),
                           0, 0 );
            m_dirtyTargets.insert( order.record.targetId );
            return;
        }
        if ( end.success && ( TE::OUTCOME_UP_TO_DATE == end.outcome || TE::OUTCOME_SOURCE_BEHIND == end.outcome ) )
        {
            if ( end.installedSequence >= order.record.sequence )
                SetOrderState( order, FLEETNODESTATE_SKIPPED, "the installed sequence " + CORE::ToString( end.installedSequence ) + " is at or above the sequence of the order" );
            else
                SetOrderState( order, FLEETNODESTATE_FAILED, "the sources hold sequence " + CORE::ToString( end.targetSequence ) +
                               ", not the sequence " + CORE::ToString( order.record.sequence ) + " of the order" );
            return;
        }
        if ( end.success && TE::OUTCOME_SEQUENCE_KNOWN_BAD == end.outcome )
        {
            SetOrderState( order, FLEETNODESTATE_FAILED, "the sequence " + CORE::ToString( end.targetSequence ) + " was rolled back here before and is recorded bad" );
            return;
        }
        // a source that went away during the prepare (or is away) is transient: prepared again once one is there
        if ( GUCEF_NULL != m_sources && order.sourceRetries < MaxSourceRetries )
        {
            CORE::CString reason;
            const bool lost = m_sources->GetTargetSourceLossCount( order.record.targetId ) != order.sourceLossesAtPrepare ||
                              !m_sources->IsTargetSourceAvailable( order.record.targetId, reason );
            if ( lost )
            {
                ++order.sourceRetries;
                order.waitingForSource = true;
                order.reverifying = again;
                SetOrderState( order, FLEETNODESTATE_PREPARING, "a source went away during the prepare, it is made again once one is there" +
                               ( end.error.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + end.error + ")" ) );
                return;
            }
        }
        SetOrderState( order, FLEETNODESTATE_FAILED, end.error.IsNULLOrEmpty() ? CORE::CString( "the prepare failed" ) : "the prepare failed: " + end.error );
        return;
    }

    if ( CUpdateTarget::TARGETJOB_VERIFY == end.job || CUpdateTarget::TARGETJOB_REPAIR == end.job )
    {
        if ( FLEETNODESTATE_APPLYING != order.record.state || FLEETORDERKIND_UPDATE == order.record.kind )
            return;
        const CORE::CString kindName = FleetOrderKindToString( order.record.kind );
        CORE::CString files;
        for ( size_t f=0; f<end.damagedFiles.size() && f<MaxFilesInDetail; ++f )
            files += ( 0 == f ? "" : ", " ) + end.damagedFiles[ f ];
        if ( end.damagedFileCount > MaxFilesInDetail )
            files += ", ...";
        if ( !end.success )
        {
            SetOrderState( order, FLEETNODESTATE_FAILED, end.cancelled ? "the " + kindName + " was cancelled" :
                           ( end.error.IsNULLOrEmpty() ? "the " + kindName + " failed" : "the " + kindName + " failed: " + end.error ) );
            return;
        }
        if ( TE::OUTCOME_VERIFIED_DAMAGED == end.outcome )
        {
            SetOrderState( order, FLEETNODESTATE_FAILED, "damaged: " + CORE::ToString( end.damagedFileCount ) + " files differ from the release: " + files );
            return;
        }
        if ( TE::OUTCOME_REPAIRED == end.outcome )
        {
            SetOrderState( order, FLEETNODESTATE_DONE, "repaired " + CORE::ToString( end.damagedFileCount ) + " files: " + files );
            return;
        }
        SetOrderState( order, FLEETNODESTATE_DONE, "intact: sequence " + CORE::ToString( end.installedSequence ) + " matches its release" );
        return;
    }

    if ( CUpdateTarget::TARGETJOB_APPLY == end.job )
    {
        if ( FLEETNODESTATE_APPLYING != order.record.state && FLEETNODESTATE_VERIFYING != order.record.state )
            return;
        if ( end.success && end.installedSequence >= order.record.sequence )
        {
            SetOrderState( order, FLEETNODESTATE_DONE, "sequence " + CORE::ToString( end.installedSequence ) + " is installed and healthy" );
            return;
        }
        if ( TE::OUTCOME_ROLLED_BACK == end.outcome )
        {
            SetOrderState( order, FLEETNODESTATE_ROLLED_BACK, end.error.IsNULLOrEmpty() ? CORE::CString( "the apply was rolled back" ) : end.error );
            return;
        }
        SetOrderState( order, FLEETNODESTATE_FAILED, end.cancelled ? CORE::CString( "the apply was cancelled" ) :
                       ( end.error.IsNULLOrEmpty() ? CORE::CString( "the apply failed" ) : "the apply failed: " + end.error ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::ReportProgress( UInt64 nowUtcMs )
{GUCEF_TRACE;

    for ( TOrderMap::iterator i = m_orders.begin(); i != m_orders.end(); ++i )
    {
        SOrder& order = (*i).second;
        if ( order.record.IsTerminal() )
            continue;
        CUpdateTarget* target = m_coordinator.FindTarget( order.record.targetId );
        if ( GUCEF_NULL == target )
            continue;
        const CUpdateTarget::SStatus status = target->GetStatus();
        if ( !status.busy || status.jobTag != order.record.orderId )
            continue;

        if ( FLEETNODESTATE_PREPARING == order.record.state && CUpdateTarget::TARGETJOB_PREPARE == status.job )
        {
            if ( status.bytesDone != order.lastProgressBytes && nowUtcMs >= order.lastProgressMs + m_progressIntervalMs )
            {
                order.lastProgressMs = nowUtcMs;
                order.lastProgressBytes = status.bytesDone;
                QueueReport( CFleetNodeOrderStatus( order.record.orderId, FLEETNODESTATE_PREPARING, "downloading", status.bytesDone, status.bytesTotal ) );
            }
        }
        else
        if ( FLEETNODESTATE_APPLYING == order.record.state && CUpdateTarget::TARGETSTATE_VERIFYING == status.state )
        {
            SetOrderState( order, FLEETNODESTATE_VERIFYING, "health check of sequence " + CORE::ToString( order.record.verifiedSequence ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::Prune( const CORE::CString& targetId )
{GUCEF_TRACE;

    // the oldest ended orders of the target go once there are too many
    for ( ;; )
    {
        UInt32 count = 0;
        TOrderMap::iterator oldest = m_orders.end();
        for ( TOrderMap::iterator i = m_orders.begin(); i != m_orders.end(); ++i )
        {
            if ( (*i).second.record.targetId != targetId )
                continue;
            ++count;
            if ( (*i).second.record.IsTerminal() && ( oldest == m_orders.end() || (*i).second.number < (*oldest).second.number ) )
                oldest = i;
        }
        if ( count <= MaxRecordsPerTarget || oldest == m_orders.end() )
            return;
        m_orders.erase( oldest );
        m_dirtyTargets.insert( targetId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinatorFleetHandler::StoreTarget( const CUpdateTarget& target )
{GUCEF_TRACE;

    const CUpdateTargetSettings& settings = target.GetSettings();
    GUCEF::map< UInt64, const SOrder* > byNumber;
    for ( TOrderMap::const_iterator i = m_orders.begin(); i != m_orders.end(); ++i )
        if ( (*i).second.record.targetId == settings.id )
            byNumber[ (*i).second.number ] = &(*i).second;

    CORE::CDataNode root( "fleetOrders", GUCEF_DATATYPE_OBJECT );
    root.SetAttribute( "version", CurrentVersion );
    root.SetAttribute( "targetId", settings.id );
    CORE::CDataNode* list = root.AddChild( "orders", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    CORE::CDataNodeSerializableSettings serializeSettings;
    for ( GUCEF::map< UInt64, const SOrder* >::const_iterator i = byNumber.begin(); i != byNumber.end(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !(*i).second->record.Serialize( *node, serializeSettings ) )
            return false;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = GetOrdersPath( settings );
    const CORE::CString dir = PATCHER::CApplyTransaction::GetPatchDir( PATCHER::CReleaseRepository::NormaliseVfsPath( settings.installRoot ) );
    if ( !vfs.DirExists( dir ) && !vfs.CreateDir( dir ) )
        return false;
    return PATCHER::CVfsDocumentFile::StoreNodeAtomically( vfs, path, root, CodecOf( settings ) );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::StoreDirty( void )
{GUCEF_TRACE;

    CORE::CString::StringSet dirty;
    {
        MT::CScopeMutex lock( m_lock );
        dirty.swap( m_dirtyTargets );
        for ( CORE::CString::StringSet::const_iterator i = dirty.begin(); i != dirty.end(); ++i )
        {
            const CUpdateTarget* target = m_coordinator.FindTarget( (*i) );
            if ( GUCEF_NULL == target )
                continue;
            if ( !StoreTarget( *target ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetNodeHandler: The orders of \"" << (*i) << "\" cannot be stored in \"" <<
                    GetOrdersPath( target->GetSettings() ) << "\"; tried again later" );
                m_dirtyTargets.insert( (*i) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinatorFleetHandler::LoadOrders( CORE::CString::StringVector* errors )
{GUCEF_TRACE;

    bool allRead = true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    {
        MT::CScopeMutex lock( m_lock );
        for ( UInt32 t=0; t<m_coordinator.GetTargetCount(); ++t )
        {
            CUpdateTarget* target = m_coordinator.GetTarget( t );
            const CUpdateTargetSettings& settings = target->GetSettings();
            const CORE::CString path = GetOrdersPath( settings );
            CORE::CDataNode root;
            const PATCHER::CVfsDocumentFile::TLoadResult loaded = PATCHER::CVfsDocumentFile::LoadNode( vfs, path, CodecOf( settings ), root );
            if ( PATCHER::CVfsDocumentFile::LOAD_MISSING == loaded )
                continue;
            if ( PATCHER::CVfsDocumentFile::LOAD_OK != loaded )
            {
                allRead = false;
                if ( GUCEF_NULL != errors )
                    errors->push_back( "the orders of \"" + settings.id + "\" in \"" + path + "\" cannot be read" );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetNodeHandler: The orders in \"" << path << "\" cannot be read; the hub hands out what is pending again" );
                continue;
            }
            const CORE::CDataNode* document = root.FindChild( "orders" ) != GUCEF_NULL ? &root : root.FindChild( "fleetOrders" );
            const CORE::CDataNode* list = GUCEF_NULL != document ? document->FindChild( "orders" ) : GUCEF_NULL;
            if ( GUCEF_NULL == list )
                continue;

            CORE::CDataNodeSerializableSettings serializeSettings;
            CORE::CDataNode::const_iterator i = list->ConstBegin();
            while ( i != list->ConstEnd() )
            {
                CUpdateOrderRecord record;
                if ( GUCEF_NULL != (*i) && record.Deserialize( *(*i), serializeSettings ) )
                {
                    record.targetId = settings.id;
                    SOrder& order = m_orders[ record.orderId ];
                    order.record = record;
                    order.number = m_nextNumber++;
                }
                else
                {
                    allRead = false;
                }
                ++i;
            }
        }

        // resume what was under way
        for ( TOrderMap::iterator o = m_orders.begin(); o != m_orders.end(); ++o )
        {
            SOrder& order = (*o).second;
            CUpdateTarget* target = m_coordinator.FindTarget( order.record.targetId );
            if ( GUCEF_NULL == target )
                continue;
            // a verify or repair stages nothing: what was prepared stays prepared, what was under way is over with the process
            if ( FLEETORDERKIND_UPDATE != order.record.kind )
            {
                switch ( order.record.state )
                {
                    case FLEETNODESTATE_PENDING:
                    case FLEETNODESTATE_PREPARING:
                    case FLEETNODESTATE_PREPARED:
                    {
                        order.record.state = FLEETNODESTATE_PREPARED;
                        QueueReport( CFleetNodeOrderStatus( order.record.orderId, order.record.state, "resumed after a restart" ) );
                        break;
                    }
                    case FLEETNODESTATE_APPLYING:
                    case FLEETNODESTATE_VERIFYING:
                    {
                        SetOrderState( order, FLEETNODESTATE_FAILED, "the node restarted during the " + FleetOrderKindToString( order.record.kind ) + "; the hub orders it again" );
                        break;
                    }
                    default:
                    {
                        if ( IsFleetNodeStateReportable( order.record.state ) )
                            QueueReport( CFleetNodeOrderStatus( order.record.orderId, order.record.state, order.record.detail ) );
                        break;
                    }
                }
                continue;
            }
            switch ( order.record.state )
            {
                case FLEETNODESTATE_PENDING:
                case FLEETNODESTATE_PREPARING:
                case FLEETNODESTATE_PREPARED:
                {
                    // the stage is still there: the prepare finds it, verifies it and fetches only what is missing
                    order.reverifying = FLEETNODESTATE_PREPARED == order.record.state;
                    if ( FLEETNODESTATE_PENDING == order.record.state )
                        order.record.state = FLEETNODESTATE_PREPARING;
                    if ( !StartPrepare( order, GUCEF_NULL ) )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetNodeHandler: The order " << order.record.orderId << " cannot be prepared again" );
                    QueueReport( CFleetNodeOrderStatus( order.record.orderId, order.record.state, "resumed after a restart" ) );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandler: The order " << order.record.orderId << " of \"" << order.record.targetId <<
                        "\" resumes: it is prepared " << ( order.reverifying ? "and verified again" : "on" ) );
                    break;
                }
                case FLEETNODESTATE_APPLYING:
                case FLEETNODESTATE_VERIFYING:
                {
                    // the recovery of the coordinator finished or undid the apply
                    const UInt64 installed = target->GetStatus().installedSequence;
                    if ( installed >= order.record.sequence )
                        SetOrderState( order, FLEETNODESTATE_DONE, "sequence " + CORE::ToString( installed ) + " is installed (the node restarted during the apply)" );
                    else
                        SetOrderState( order, FLEETNODESTATE_FAILED, "the node restarted during the apply, which was undone: sequence " +
                                       CORE::ToString( installed ) + " is installed" );
                    break;
                }
                default:
                {
                    if ( IsFleetNodeStateReportable( order.record.state ) )
                        QueueReport( CFleetNodeOrderStatus( order.record.orderId, order.record.state, order.record.detail ) );
                    break;
                }
            }
        }
        m_lastJobEndSerial = m_coordinator.GetLastJobEndSerial();
    }
    StoreDirty();
    FlushReports();
    return allRead;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinatorFleetHandler::Update( UInt64 nowUtcMs )
{GUCEF_TRACE;

    CUpdateCoordinator::TJobEndVector ends;
    CFleetNodeLink* link = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        m_coordinator.GetJobEndsSince( m_lastJobEndSerial, ends );
        for ( size_t i=0; i<ends.size(); ++i )
        {
            m_lastJobEndSerial = ends[ i ].serial;
            HandleJobEnd( ends[ i ] );
        }
        StartWaitingPrepares();
        ReportProgress( nowUtcMs );
        link = m_link;
    }
    StoreDirty();
    FlushReports();

    // what the node announces follows what is installed
    if ( GUCEF_NULL != link )
    {
        TFleetNodeTargetVector targets;
        m_coordinator.GetFleetTargets( targets );
        link->SetTargets( targets );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
