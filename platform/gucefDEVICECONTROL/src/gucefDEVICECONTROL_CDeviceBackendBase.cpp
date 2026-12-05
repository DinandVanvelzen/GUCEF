/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#include "gucefDEVICECONTROL_CDeviceBackendBase.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CDeviceRegistry&
Registry( void )
{GUCEF_TRACE;
    return CDeviceControlGlobal::Instance()->GetDeviceRegistry();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceBackendBase::CDeviceBackendBase( void )
    : CIDeviceBackend()
    , MT::CActiveObject()
    , m_settings()
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_status( DEVICE_BACKEND_STOPPED )
    , m_statusDetail()
    , m_stalled( false )
    , m_recovered( false )
    , m_heartbeatInMs( 0 )
    , m_lastHousekeepingInMs( 0 )
    , m_commands()
    , m_devices()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendBase::~CDeviceBackendBase()
{GUCEF_TRACE;
    // The derived class stopped already; this catches a stop that was left out, without the derived part
    if ( IsActive() )
        Deactivate( false, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceBackendBase::GetName( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_settings.name;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::Configure( const CDeviceBackendSettings& settings, CORE::CString& error )
{GUCEF_TRACE;
    if ( IsActive() )
    {
        error = "the backend is running: stop it before configuring it";
        return false;
    }
    if ( !settings.IsNameValid() )
    {
        error = "the backend name \"" + settings.name + "\" is not usable: letters, digits, '-' and '_' only";
        return false;
    }
    if ( !OnConfigure( settings, error ) )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_settings = settings;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::Start( CORE::CString& error )
{GUCEF_TRACE;
    if ( IsActive() )
        return true;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_settings.name.IsNULLOrEmpty() )
        {
            error = "the backend is not configured";
            return false;
        }
        m_stalled = false;
        m_recovered = false;
        m_heartbeatInMs = GetDeviceControlTickInMs();
    }
    SetStatus( DEVICE_BACKEND_CONNECTING, CORE::CString::Empty );
    if ( !Activate( GUCEF_NULL, 1, 1 ) )
    {
        error = "the thread of the backend did not start";
        SetStatus( DEVICE_BACKEND_FAILED, error );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::Stop( void )
{GUCEF_TRACE;
    if ( IsActive() )
        Deactivate( false, true );

    TCommandQueue commands;
    {
        MT::CScopeMutex lock( m_lock );
        commands.swap( m_commands );
        m_heartbeatInMs = 0;
    }
    for ( size_t i=0; i<commands.size(); ++i )
        commands[ i ]->Fail( "the backend stopped" );

    UnregisterAllDevices();
    SetStatus( DEVICE_BACKEND_STOPPED, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

EDeviceBackendStatus
CDeviceBackendBase::GetStatus( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_stalled ? DEVICE_BACKEND_STALLED : m_status;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceBackendBase::GetStatusDetail( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_stalled ? CORE::CString( "the thread of the backend is not responding" ) : m_statusDetail;
}

/*-------------------------------------------------------------------------*/

UInt64
CDeviceBackendBase::GetHeartbeatInMs( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_heartbeatInMs;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::OnWatchdogVerdict( bool stalled )
{GUCEF_TRACE;
    CORE::CString name;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_stalled == stalled )
            return;
        m_stalled = stalled;
        name = m_settings.name;
        if ( !stalled )
            m_recovered = true;
    }

    if ( stalled )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DeviceBackend " + name + ": the thread is not responding, its devices are marked unavailable" );
        SetAllAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_UNAVAILABLE, "the backend is not responding" ) );
        FailAllPendingCommands( "the backend is not responding" );
        Registry().NotifyBackendStatusChanged( name, DEVICE_BACKEND_STALLED, GetStatusDetail() );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceBackend " + name + ": the thread responds again" );
        Registry().NotifyBackendStatusChanged( name, GetStatus(), GetStatusDetail() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::SubmitCommand( const CDeviceCommandHandlePtr& command )
{GUCEF_TRACE;
    CDeviceCommandHandlePtr handle( command );
    MT::CScopeMutex lock( m_lock );
    if ( m_stalled )
    {
        handle->Fail( "the backend is not responding" );
        return;
    }
    if ( DEVICE_BACKEND_CONNECTED != m_status )
    {
        CORE::CString error = CORE::CString( "the backend is " ) + DeviceBackendStatusToString( m_status );
        if ( !m_statusDetail.IsNULLOrEmpty() )
            error += ": " + m_statusDetail;
        handle->Fail( error );
        return;
    }
    m_commands.push_back( handle );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::GetDeviceIds( CORE::CString::StringVector& deviceIds ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    deviceIds.clear();
    TDeviceMap::const_iterator i = m_devices.begin();
    while ( i != m_devices.end() )
    {
        deviceIds.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CDeviceBackendBase::AsLockable( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::OnHousekeeping( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::OnRecoveredFromStall( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CDeviceBackendSettings&
CDeviceBackendBase::GetSettings( void ) const
{GUCEF_TRACE;
    // set by Configure() before the thread starts and not changed while it runs
    return m_settings;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDeviceBackendBase::GetPulseGenerator( void ) const
{GUCEF_TRACE;
    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::SetStatus( EDeviceBackendStatus status, const CORE::CString& detail )
{GUCEF_TRACE;
    CORE::CString name;
    {
        MT::CScopeMutex lock( m_lock );
        if ( status == m_status && detail == m_statusDetail )
            return;
        m_status = status;
        m_statusDetail = detail;
        name = m_settings.name;
        if ( m_stalled )
            return;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceBackend " + name + ": " + DeviceBackendStatusToString( status ) +
                                      ( detail.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + detail ) );
    Registry().NotifyBackendStatusChanged( name, status, detail );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceBackendBase::MakeDeviceId( const CORE::CString& backendDeviceId ) const
{GUCEF_TRACE;
    return GetSettings().name + ":" + backendDeviceId;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::RegisterDevice( const CDevicePtr& device )
{GUCEF_TRACE;
    if ( device.IsNULL() )
        return false;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_devices.find( device->GetDeviceId() ) != m_devices.end() )
            return false;
        m_devices[ device->GetDeviceId() ] = device;
    }

    TCapabilityVector capabilities;
    device->GetCapabilities( capabilities );
    for ( size_t i=0; i<capabilities.size(); ++i )
    {
        CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ i ] );
        if ( GUCEF_NULL != backendCapability )
            backendCapability->AttachSink( this );
    }

    if ( !Registry().RegisterDevice( device ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DeviceBackend " + GetSettings().name + ": the device id " + device->GetDeviceId() + " is taken" );
        for ( size_t i=0; i<capabilities.size(); ++i )
        {
            CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ i ] );
            if ( GUCEF_NULL != backendCapability )
                backendCapability->AttachSink( GUCEF_NULL );
        }
        MT::CScopeMutex lock( m_lock );
        m_devices.erase( device->GetDeviceId() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::UnregisterDevice( const CORE::CString& deviceId )
{GUCEF_TRACE;
    CDevicePtr device;
    {
        MT::CScopeMutex lock( m_lock );
        TDeviceMap::iterator i = m_devices.find( deviceId );
        if ( i == m_devices.end() )
            return false;
        device = (*i).second;
        m_devices.erase( i );
    }

    TCapabilityVector capabilities;
    device->GetCapabilities( capabilities );
    for ( size_t i=0; i<capabilities.size(); ++i )
    {
        CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ i ] );
        if ( GUCEF_NULL != backendCapability )
        {
            backendCapability->AttachSink( GUCEF_NULL );
            backendCapability->FailPendingCommands( "the device was removed" );
        }
    }
    Registry().UnregisterDevice( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::UnregisterAllDevices( void )
{GUCEF_TRACE;
    CORE::CString::StringVector deviceIds;
    GetDeviceIds( deviceIds );
    for ( size_t i=0; i<deviceIds.size(); ++i )
        UnregisterDevice( deviceIds[ i ] );
}

/*-------------------------------------------------------------------------*/

CDevicePtr
CDeviceBackendBase::GetOwnDevice( const CORE::CString& deviceId ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    TDeviceMap::const_iterator i = m_devices.find( deviceId );
    if ( i == m_devices.end() )
        return CDevicePtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::SetDeviceCapability( const CDevicePtr& device, const CICapabilityPtr& capability )
{GUCEF_TRACE;
    CIBackendCapability* backendCapability = ToBackendCapability( capability );
    if ( GUCEF_NULL != backendCapability )
        backendCapability->AttachSink( this );
    CDevicePtr target( device );
    target->SetCapability( capability );
    Registry().NotifyDeviceChanged( device );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::RemoveDeviceCapability( const CDevicePtr& device, const CORE::CString& capabilityId )
{GUCEF_TRACE;
    CDevicePtr target( device );
    CICapabilityPtr capability = target->GetCapability( capabilityId );
    if ( capability.IsNULL() )
        return;
    CIBackendCapability* backendCapability = ToBackendCapability( capability );
    if ( GUCEF_NULL != backendCapability )
    {
        backendCapability->AttachSink( GUCEF_NULL );
        backendCapability->FailPendingCommands( "the capability was removed" );
    }
    target->RemoveCapability( capabilityId );
    Registry().NotifyDeviceChanged( device );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::UpdateDeviceInfo( const CDevicePtr& device, const CDeviceInfo& info )
{GUCEF_TRACE;
    CDevicePtr target( device );
    if ( target->SetInfo( info ) )
        Registry().NotifyDeviceChanged( device );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::SetCapabilityAvailability( const CICapabilityPtr& capability, const CDeviceAvailability& availability )
{GUCEF_TRACE;
    CIBackendCapability* backendCapability = ToBackendCapability( capability );
    if ( GUCEF_NULL == backendCapability )
        return;
    bool stalled = false;
    {
        MT::CScopeMutex lock( m_lock );
        stalled = m_stalled;
    }
    // while stalled the devices read as unavailable; the backend refreshes them once it moves again
    if ( stalled && availability.IsAvailable() )
        return;
    if ( backendCapability->SetAvailability( availability ) )
        Registry().NotifyAvailabilityChanged( capability->GetDeviceId(), capability->GetCapabilityId(), availability );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::SetAllAvailability( const CDeviceAvailability& availability )
{GUCEF_TRACE;
    TDeviceMap devices;
    {
        MT::CScopeMutex lock( m_lock );
        devices = m_devices;
    }
    TDeviceMap::iterator i = devices.begin();
    while ( i != devices.end() )
    {
        TCapabilityVector capabilities;
        (*i).second->GetCapabilities( capabilities );
        for ( size_t c=0; c<capabilities.size(); ++c )
        {
            CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ c ] );
            if ( GUCEF_NULL != backendCapability && backendCapability->SetAvailability( availability ) )
                Registry().NotifyAvailabilityChanged( capabilities[ c ]->GetDeviceId(), capabilities[ c ]->GetCapabilityId(), availability );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::FailAllPendingCommands( const CORE::CString& reason )
{GUCEF_TRACE;
    TDeviceMap devices;
    TCommandQueue commands;
    {
        MT::CScopeMutex lock( m_lock );
        devices = m_devices;
        commands.swap( m_commands );
    }
    for ( size_t i=0; i<commands.size(); ++i )
        commands[ i ]->Fail( reason );
    TDeviceMap::iterator i = devices.begin();
    while ( i != devices.end() )
    {
        TCapabilityVector capabilities;
        (*i).second->GetCapabilities( capabilities );
        for ( size_t c=0; c<capabilities.size(); ++c )
        {
            CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ c ] );
            if ( GUCEF_NULL != backendCapability )
                backendCapability->FailPendingCommands( reason );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::NotifyStateChanged( const CDeviceStateChange& change )
{GUCEF_TRACE;
    Registry().NotifyStateChanged( change );
}

/*-------------------------------------------------------------------------*/

CIBackendCapability*
CDeviceBackendBase::ToBackendCapability( const CICapabilityPtr& capability )
{GUCEF_TRACE;
    if ( capability.IsNULL() )
        return GUCEF_NULL;
    return dynamic_cast< CIBackendCapability* >( const_cast< CICapability* >( capability.GetPointerAlways() ) );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::OnThreadStart( void* taskdata )
{GUCEF_TRACE;
    Beat();
    return OnBackendThreadStart();
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendBase::OnThreadCycle( void* taskdata )
{GUCEF_TRACE;
    Beat();

    bool recovered = false;
    {
        MT::CScopeMutex lock( m_lock );
        recovered = m_recovered;
        m_recovered = false;
    }
    if ( recovered )
        OnRecoveredFromStall();

    ProcessCommandQueue();
    m_pulseGenerator->ForceDirectPulse();

    UInt64 now = GetDeviceControlTickInMs();
    if ( now - m_lastHousekeepingInMs >= HousekeepingIntervalInMs )
    {
        m_lastHousekeepingInMs = now;
        Housekeeping();
    }
    MT::PrecisionDelay( 2 );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::OnThreadEnding( void* taskdata, bool willBeForced )
{GUCEF_TRACE;
    // CActiveObject also calls this on the thread that asks the thread to end, while the backend thread may still be
    // in a cycle: the objects of the backend thread are taken down on that thread, or here when it is about to be killed
    if ( !willBeForced && MT::GetCurrentThreadID() != GetThreadIdentity() )
        return;
    OnBackendThreadStop();
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::Beat( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_heartbeatInMs = GetDeviceControlTickInMs();
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::ProcessCommandQueue( void )
{GUCEF_TRACE;
    TCommandQueue commands;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_commands.empty() )
            return;
        commands.swap( m_commands );
    }
    for ( size_t i=0; i<commands.size(); ++i )
    {
        CDeviceCommandHandlePtr& command = commands[ i ];
        command->TimeOutIfDue();
        if ( command->IsDone() )
            continue;
        OnCommand( command );
        Beat();
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendBase::Housekeeping( void )
{GUCEF_TRACE;
    TDeviceMap devices;
    {
        MT::CScopeMutex lock( m_lock );
        devices = m_devices;
    }
    TDeviceMap::iterator i = devices.begin();
    while ( i != devices.end() )
    {
        TCapabilityVector capabilities;
        (*i).second->GetCapabilities( capabilities );
        for ( size_t c=0; c<capabilities.size(); ++c )
        {
            CIBackendCapability* backendCapability = ToBackendCapability( capabilities[ c ] );
            if ( GUCEF_NULL != backendCapability )
                backendCapability->SweepCommands();
        }
        ++i;
    }
    OnHousekeeping();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
