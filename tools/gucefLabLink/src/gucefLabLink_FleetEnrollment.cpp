/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
 *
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_COMCORE_CRPCPRINCIPAL_H
#include "gucefCOMCORE_CRpcPrincipal.h"
#define GUCEF_COMCORE_CRPCPRINCIPAL_H
#endif /* GUCEF_COMCORE_CRPCPRINCIPAL_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H
#include "gucefDRNUTILS_CDevicePairingHost.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGHOST_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#include "gucefPRODMAN_CFleetHubServiceHost.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H ? */

#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_EnrollGrant.h"
#include "gucefLabLink_FleetEnrollment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetEnrollment::RecordsFile = "fleet/enrollments";
const char* CFleetEnrollment::StateActive = "active";
const char* CFleetEnrollment::StatePending = "pending";
const char* CFleetEnrollment::StateMachineRevoked = "machine-revoked";

const char* CEnrollGrant::StateEnrolled = "enrolled";
const char* CEnrollGrant::StateCode = "code";
const char* CEnrollGrant::StateBusy = "busy";
const char* CEnrollGrant::StateUnavailable = "unavailable";

/** Who acted in the registry of the devices and the log */
static const char* EnrollmentActor = "lab enrollment";

/** Requests answered per look of the main loop, and the longest a record line is */
static const UInt32 MaxAnsweredPerLook = 4;
static const UInt32 MaxRecords = 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

/** A value of a line of the records file: no tab and no line end */
static CORE::CString
Plain( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceChar( '\t', ' ' ).ReplaceChar( '\r', ' ' ).ReplaceChar( '\n', ' ' );
}

/*-------------------------------------------------------------------------*/

/** A fingerprint in any grouping and case: letters and digits only, lower case */
static CORE::CString
NormalFingerprint( const CORE::CString& fingerprint )
{GUCEF_TRACE;

    CORE::CString result;
    const char* chars = fingerprint.C_String();
    const UInt32 bytes = fingerprint.ByteSize() > 0 ? fingerprint.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const char c = chars[ i ];
        if ( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'z' ) )
            result += c;
        else
        if ( c >= 'A' && c <= 'Z' )
            result += (char) ( c - 'A' + 'a' );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
FindApproval( const GUCEF::vector< SApproval >& approvals, const CORE::CString& machineId, SApproval& approval )
{GUCEF_TRACE;

    for ( size_t i=0; i<approvals.size(); ++i )
    {
        if ( approvals[ i ].machineId == machineId )
        {
            approval = approvals[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
IsFleetDevice( const DRNUTILS::CDeviceRecord& device )
{GUCEF_TRACE;

    return device.kind == PRODMAN::CFleetHubServiceHost::NodeDeviceKind;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetEnrollment::CFleetEnrollment( const SSettings& settings, CStore& store )
    : m_settings( settings )
    , m_store( store )
    , m_lock()
    , m_queue()
    , m_records()
    , m_grant()
    , m_loaded( false )
    , m_nextReconcileInMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetEnrollment::~CFleetEnrollment()
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_queue.size(); ++i )
        if ( !m_queue[ i ].call.IsNULL() )
            m_queue[ i ].call->Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the hub stops" ) );
    m_queue.clear();
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetEnrollment::Request( COMCORE::CRpcServerCall& call, const CORE::CString& peerAddress )
{GUCEF_TRACE;

    const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
    const CORE::CString address = peerAddress.IsNULLOrEmpty() ? CORE::CString( "an unknown address" ) : peerAddress;

    // approvals only: a token of the lab secret names a machine id its maker chose, and its maker is then anybody with the secret
    const bool approvedToken = principal.roles.find( RoleApproved ) != principal.roles.end() && principal.roles.find( RoleLab ) == principal.roles.end();
    const CORE::CString machineId = principal.subject.StartsWith( "drn:" ) ? principal.subject.CutChars( 4, true ) : CORE::CString::Empty;
    if ( !approvedToken || machineId.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: PatchEnrollment refused to " << principal.subject << " at " << address <<
                           ": only an approved machine gets a pairing code, not a token of the lab secret" );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "the pairing code is for approved machines only" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    CPending pending;
    pending.call = call.GetSharedPtr();
    pending.machineId = machineId;
    pending.address = address;
    pending.paired = call.GetRequest().GetBool( 1 );
    pending.fingerprint = call.GetRequest().GetString( 2 );
    MT::CScopeMutex lock( m_lock );
    if ( m_queue.size() >= m_settings.enroll.maxQueued )
    {
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_RESOURCE_EXHAUSTED, "the hub has too many enrollments waiting" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }
    m_queue.push_back( pending );
    return COMCORE::RPC_HANDLER_DEFERRED;
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::Load( void )
{GUCEF_TRACE;

    m_loaded = true;
    m_records.clear();
    CORE::CString content;
    CORE::CString problem;
    bool missing = false;
    if ( !m_store.ReadStateFile( RecordsFile, content, missing, problem ) )
    {
        // no file yet is the start of a hub; one that cannot be read means the machines are enrolled again
        if ( !missing )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The enrollments cannot be read: " << problem << "; the machines are enrolled again" );
        return;
    }
    if ( missing )
        return;
    CORE::CString::StringVector lines = content.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size() && m_records.size() < MaxRecords; ++i )
    {
        CORE::CString::StringVector parts = StripText( lines[ i ] ).ParseElements( '\t', true );
        if ( parts.size() < 5 || parts[ 0 ].IsNULLOrEmpty() )
            continue;
        CRecord record;
        record.machineId = parts[ 0 ];
        record.name = parts[ 1 ];
        record.deviceId = parts[ 2 ];
        record.state = parts[ 3 ];
        record.changedUtcMs = CORE::StringToUInt64( parts[ 4 ], 0 );
        m_records.push_back( record );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::Save( void )
{GUCEF_TRACE;

    CORE::CString content;
    for ( size_t i=0; i<m_records.size(); ++i )
        content += Plain( m_records[ i ].machineId ) + "\t" + Plain( m_records[ i ].name ) + "\t" + Plain( m_records[ i ].deviceId ) + "\t" +
                   Plain( m_records[ i ].state ) + "\t" + CORE::ToString( m_records[ i ].changedUtcMs ) + "\n";
    CORE::CString problem;
    if ( !m_store.WriteStateFile( RecordsFile, content, problem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The enrollments cannot be written: " << problem );
}

/*-------------------------------------------------------------------------*/

CFleetEnrollment::CRecord*
CFleetEnrollment::FindRecord( const CORE::CString& machineId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_records.size(); ++i )
        if ( m_records[ i ].machineId == machineId )
            return &m_records[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::RemoveRecord( const CORE::CString& machineId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_records.size(); ++i )
    {
        if ( m_records[ i ].machineId == machineId )
        {
            m_records.erase( m_records.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::RevokeDevice( DRNUTILS::CRemoteServiceHost& host, const CORE::CString& deviceId, const CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CString error;
    if ( host.RevokeDevice( deviceId, reason, EnrollmentActor, error ) )
    {
        host.SaveRegistry();
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The fleet device " << deviceId << " is revoked: " << reason );
    }
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The fleet device " << deviceId << " cannot be revoked (" << reason << "): " << error );
}

/*-------------------------------------------------------------------------*/

bool
CFleetEnrollment::IsOurWindowOpen( const DRNUTILS::CRemoteServiceHost& host, const CGrant& grant )
{GUCEF_TRACE;

    const DRNUTILS::CDevicePairingHost* pairing = host.GetPairingHost();
    return grant.active && GUCEF_NULL != pairing && pairing->IsOpen() && pairing->GetWindowId() == grant.windowId;
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::Answer( CPending& pending, DRNUTILS::CRemoteServiceHost* host, PRODMAN::CFleetHubServiceHost* fleet, UInt64 nowInMs )
{GUCEF_TRACE;

    COMCORE::CRpcServerCall& call = *pending.call;
    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( !m_store.LoadApprovals( approvals, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster cannot read its approvals" ) );
        return;
    }
    // approved now, not when the call came in: an approval that was taken back in between gets no code
    SApproval approval;
    if ( !FindApproval( approvals, pending.machineId, approval ) || approval.state != AccessApproved || approval.name.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: PatchEnrollment refused to " << pending.machineId << " at " << pending.address << ": the machine is not approved" );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "the pairing code is for approved machines only" ) );
        return;
    }

    CEnrollGrant grant;
    grant.deviceName = approval.name;
    if ( GUCEF_NULL == host || GUCEF_NULL == fleet || !host->IsRunning() )
    {
        grant.state = CEnrollGrant::StateUnavailable;
        grant.seconds = 30;
    }
    else
    {
        grant.hubKey = host->GetStaticPublicKeyHex();
        grant.pairingPort = host->GetPairingPort();
        grant.sessionPort = host->GetSessionPort();
        const CORE::CString hubFingerprint = DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( grant.hubKey );

        // a window of an earlier call of this machine that has run its course is settled before the answer
        CompleteGrant( *host, nowInMs );

        DRNUTILS::CDeviceRegistry::TDeviceRecordVector devices;
        host->GetDeviceRegistry().GetAll( devices );
        CRecord* record = FindRecord( pending.machineId );
        bool enrolled = false;
        if ( GUCEF_NULL != record && StateActive == CORE::CString( record->state ) && !record->deviceId.IsNULLOrEmpty() )
        {
            for ( size_t i=0; i<devices.size(); ++i )
                if ( devices[ i ].deviceId == record->deviceId && devices[ i ].IsActive() )
                    enrolled = true;
        }
        const bool paired = pending.paired && !pending.fingerprint.IsNULLOrEmpty() && NormalFingerprint( pending.fingerprint ) == NormalFingerprint( hubFingerprint );
        if ( enrolled && paired )
        {
            grant.state = CEnrollGrant::StateEnrolled;
        }
        else
        if ( host->IsPairingWindowOpen() && !( m_grant.active && m_grant.machineId == pending.machineId ) )
        {
            // one window at a time: the one of another machine, or one an operator opened, is not closed for this one
            grant.state = CEnrollGrant::StateBusy;
            grant.seconds = m_settings.enroll.busyRetrySeconds;
        }
        else
        {
            if ( IsOurWindowOpen( *host, m_grant ) )
                host->ClosePairingWindow( "a new code was asked for by the same machine" );
            m_grant = CGrant();

            // the device of this machine that was there is replaced: a node that asks for a code lost its credentials
            m_grant.devicesBefore.clear();
            for ( size_t i=0; i<devices.size(); ++i )
            {
                if ( !IsFleetDevice( devices[ i ] ) || !devices[ i ].IsActive() )
                    continue;
                if ( devices[ i ].name.Equals( approval.name, false ) || ( GUCEF_NULL != record && devices[ i ].deviceId == record->deviceId ) )
                    RevokeDevice( *host, devices[ i ].deviceId, "replaced by a new enrollment of the machine " + approval.name );
                else
                    m_grant.devicesBefore.insert( devices[ i ].deviceId );
            }

            CORE::CString windowId;
            CORE::CString code;
            UInt64 expiresUtcMs = 0;
            CORE::CString error;
            const UInt32 seconds = m_settings.enroll.windowSeconds;
            if ( !host->OpenPairingWindow( fleet->MakePairingWindowRequest( seconds ), EnrollmentActor, windowId, code, expiresUtcMs, error ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No pairing window for the machine " << approval.name << ": " << error );
                grant.state = CEnrollGrant::StateUnavailable;
                grant.seconds = 30;
            }
            else
            {
                m_grant.active = true;
                m_grant.machineId = pending.machineId;
                m_grant.name = approval.name;
                m_grant.windowId = windowId;
                m_grant.expiresMs = nowInMs + 1000 * (UInt64) ( seconds + 5 );
                if ( GUCEF_NULL == record )
                {
                    m_records.push_back( CRecord() );
                    record = &m_records.back();
                }
                record->machineId = pending.machineId;
                record->name = approval.name;
                record->deviceId.Clear();
                record->state = StatePending;
                record->changedUtcMs = NowUtcMs();
                Save();
                grant.state = CEnrollGrant::StateCode;
                grant.code = code;
                grant.seconds = seconds;
                // the code is the secret of the window: in the answer to this machine only, never in the log
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: A pairing code for the update service of the approved machine " << approval.name << " (" <<
                                  pending.machineId << ") at " << pending.address << " is open for " << seconds << " seconds" );
            }
        }
    }

    COMCORE::CRpcMessage response = call.NewResponse();
    response.SetString( 1, grant.state );
    response.SetString( 2, grant.code );
    response.SetString( 3, grant.hubKey );
    response.SetUInt32( 4, grant.pairingPort );
    response.SetUInt32( 5, grant.sessionPort );
    response.SetUInt32( 6, grant.seconds );
    response.SetString( 7, grant.deviceName );
    call.Reply( response );
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::CompleteGrant( DRNUTILS::CRemoteServiceHost& host, UInt64 nowInMs )
{GUCEF_TRACE;

    if ( !m_grant.active )
        return;
    const bool open = IsOurWindowOpen( host, m_grant );
    if ( open && nowInMs < m_grant.expiresMs )
        return;
    if ( open )
        host.ClosePairingWindow( "the enrollment of the machine " + m_grant.name + " ran out of time" );

    // the window is closed: it was used once, or it ran out. The device that came through it belongs to the machine, when it has its name
    DRNUTILS::CDeviceRegistry::TDeviceRecordVector devices;
    host.GetDeviceRegistry().GetAll( devices );
    CORE::CString boundDevice;
    for ( size_t i=0; i<devices.size(); ++i )
    {
        if ( !IsFleetDevice( devices[ i ] ) || !devices[ i ].IsActive() || m_grant.devicesBefore.find( devices[ i ].deviceId ) != m_grant.devicesBefore.end() )
            continue;
        if ( devices[ i ].name.Equals( m_grant.name, false ) && boundDevice.IsNULLOrEmpty() )
            boundDevice = devices[ i ].deviceId;
        else
            RevokeDevice( host, devices[ i ].deviceId, "it paired through the window of the machine " + m_grant.name + " under the name \"" + devices[ i ].name + "\"" );
    }
    CRecord* record = FindRecord( m_grant.machineId );
    if ( !boundDevice.IsNULLOrEmpty() && GUCEF_NULL != record )
    {
        record->deviceId = boundDevice;
        record->state = StateActive;
        record->changedUtcMs = NowUtcMs();
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The update service of the machine " << m_grant.name << " is enrolled as the fleet device " << boundDevice );
    }
    else
    if ( GUCEF_NULL != record )
    {
        // nobody paired: the machine asks again at its next look
        RemoveRecord( m_grant.machineId );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The pairing window of the machine " << m_grant.name << " closed without a pairing" );
    }
    Save();
    m_grant = CGrant();
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::Reconcile( DRNUTILS::CRemoteServiceHost& host )
{GUCEF_TRACE;

    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( !m_store.LoadApprovals( approvals, problem ) )
        return;
    DRNUTILS::CDeviceRegistry::TDeviceRecordVector devices;
    host.GetDeviceRegistry().GetAll( devices );
    bool changed = false;
    for ( size_t i=0; i<m_records.size(); )
    {
        CRecord& record = m_records[ i ];
        SApproval approval;
        const bool approved = FindApproval( approvals, record.machineId, approval ) && approval.state == AccessApproved;
        bool remove = false;
        if ( !approved && StateMachineRevoked != CORE::CString( record.state ) )
        {
            // taken back on the hub: the machine loses the fleet with the rest of the lab
            if ( m_grant.active && m_grant.machineId == record.machineId )
            {
                if ( IsOurWindowOpen( host, m_grant ) )
                    host.ClosePairingWindow( "the machine " + record.name + " is not approved any more" );
                CompleteGrant( host, m_grant.expiresMs + 1 );
            }
            if ( !record.deviceId.IsNULLOrEmpty() )
                RevokeDevice( host, record.deviceId, "the machine " + record.name + " is not approved any more" );
            record.state = StateMachineRevoked;
            record.changedUtcMs = NowUtcMs();
            changed = true;
        }
        else
        if ( approved && StateMachineRevoked == CORE::CString( record.state ) )
        {
            // approved again: a clean start, the machine is given a code when it asks
            remove = true;
        }
        else
        if ( approved && StateActive == CORE::CString( record.state ) )
        {
            bool active = false;
            for ( size_t d=0; d<devices.size(); ++d )
                if ( devices[ d ].deviceId == record.deviceId && devices[ d ].IsActive() )
                    active = true;
            // a device revoked on the hub by hand, or lost with the registry: the machine is given a code when it asks
            remove = !active;
        }
        if ( remove )
        {
            m_records.erase( m_records.begin() + i );
            changed = true;
        }
        else
            ++i;
    }
    if ( changed )
        Save();
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::Update( UInt64 nowInMs, DRNUTILS::CRemoteServiceHost* host, PRODMAN::CFleetHubServiceHost* fleet )
{GUCEF_TRACE;

    if ( !m_loaded )
        Load();

    TPendingVector answers;
    {
        MT::CScopeMutex lock( m_lock );
        const UInt32 count = (UInt32) m_queue.size() < MaxAnsweredPerLook ? (UInt32) m_queue.size() : MaxAnsweredPerLook;
        for ( UInt32 i=0; i<count; ++i )
            answers.push_back( m_queue[ i ] );
        m_queue.erase( m_queue.begin(), m_queue.begin() + count );
    }
    for ( size_t i=0; i<answers.size(); ++i )
        if ( !answers[ i ].call.IsNULL() )
            Answer( answers[ i ], host, fleet, nowInMs );

    if ( GUCEF_NULL == host || !host->IsRunning() )
        return;
    CompleteGrant( *host, nowInMs );
    if ( nowInMs >= m_nextReconcileInMs )
    {
        m_nextReconcileInMs = nowInMs + m_settings.enroll.reconcileIntervalMs;
        Reconcile( *host );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetEnrollment::GetRecordLines( CORE::CString::StringVector& lines ) const
{GUCEF_TRACE;

    lines.clear();
    for ( size_t i=0; i<m_records.size(); ++i )
        lines.push_back( m_records[ i ].machineId + " " + m_records[ i ].name + " " + m_records[ i ].deviceId + " " + m_records[ i ].state );
}

/*-------------------------------------------------------------------------*/

bool
CFleetEnrollment::HasOpenGrant( void ) const
{GUCEF_TRACE;

    return m_grant.active;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetEnrollment::GetQueuedCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_queue.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
