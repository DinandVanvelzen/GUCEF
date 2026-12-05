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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefDEVICECONTROL_CDeviceCommand.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static MT::CMutex g_commandIdLock;
static UInt64 g_lastCommandNumber = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt64
GetDeviceControlTickInMs( void )
{GUCEF_TRACE;
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

const char*
DeviceCommandStatusToString( EDeviceCommandStatus status )
{GUCEF_TRACE;
    switch ( status )
    {
        case DEVICE_COMMAND_CONFIRMED: return "confirmed";
        case DEVICE_COMMAND_FAILED: return "failed";
        case DEVICE_COMMAND_TIMED_OUT: return "timed_out";
        default: return "pending";
    }
}

/*-------------------------------------------------------------------------*/

CDeviceCommand::CDeviceCommand( void )
    : commandId()
    , deviceId()
    , capabilityId()
    , capabilityType()
    , backendCapabilityId()
    , command()
    , params( GUCEF_DATATYPE_OBJECT )
    , caller()
    , timeoutInMs( DefaultTimeoutInMs )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceCommand::NewCommandId( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( g_commandIdLock );
    ++g_lastCommandNumber;
    return "cmd-" + CORE::UInt64ToString( g_lastCommandNumber );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandle::CDeviceCommandHandle( const CDeviceCommand& command )
    : m_command( command )
    , m_deadlineInMs( GetDeviceControlTickInMs() + command.timeoutInMs )
    , m_status( DEVICE_COMMAND_PENDING )
    , m_accepted( false )
    , m_error()
    , m_confirmedBy()
    , m_backendContextId()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CDeviceCommand&
CDeviceCommandHandle::GetCommand( void ) const
{GUCEF_TRACE;
    return m_command;
}

/*-------------------------------------------------------------------------*/

EDeviceCommandStatus
CDeviceCommandHandle::GetStatus( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( DEVICE_COMMAND_PENDING == m_status && GetDeviceControlTickInMs() >= m_deadlineInMs )
        return DEVICE_COMMAND_TIMED_OUT;
    return m_status;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::IsDone( void ) const
{GUCEF_TRACE;
    return DEVICE_COMMAND_PENDING != GetStatus();
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::IsAccepted( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_accepted;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceCommandHandle::GetError( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( DEVICE_COMMAND_PENDING == m_status && GetDeviceControlTickInMs() >= m_deadlineInMs )
        return "no confirmation within " + CORE::UInt32ToString( m_command.timeoutInMs ) + " ms";
    return m_error;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceCommandHandle::GetConfirmedBy( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_confirmedBy;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceCommandHandle::GetBackendContextId( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_backendContextId;
}

/*-------------------------------------------------------------------------*/

EDeviceCommandStatus
CDeviceCommandHandle::Wait( UInt32 waitInMs ) const
{GUCEF_TRACE;
    UInt64 until = GetDeviceControlTickInMs() + waitInMs;
    while ( true )
    {
        EDeviceCommandStatus status = GetStatus();
        if ( DEVICE_COMMAND_PENDING != status || GetDeviceControlTickInMs() >= until )
            return status;
        MT::PrecisionDelay( 5 );
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceCommandHandle::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    EDeviceCommandStatus status = GetStatus();
    node.SetAttribute( "commandId", m_command.commandId );
    node.SetAttribute( "capabilityId", m_command.capabilityId );
    node.SetAttribute( "command", m_command.command );
    node.SetAttribute( "status", CORE::CString( DeviceCommandStatusToString( status ) ) );
    node.SetAttribute( "accepted", IsAccepted() );
    CORE::CString error = GetError();
    if ( !error.IsNULLOrEmpty() && ( DEVICE_COMMAND_FAILED == status || DEVICE_COMMAND_TIMED_OUT == status ) )
        node.SetAttribute( "error", error );
    CORE::CString confirmedBy = GetConfirmedBy();
    if ( !confirmedBy.IsNULLOrEmpty() )
        node.SetAttribute( "confirmedBy", confirmedBy );
}

/*-------------------------------------------------------------------------*/

void
CDeviceCommandHandle::SetAccepted( const CORE::CString& backendContextId )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_accepted = true;
    m_backendContextId = backendContextId;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::End( EDeviceCommandStatus status, const CORE::CString& detail )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( DEVICE_COMMAND_PENDING != m_status )
        return false;
    if ( GetDeviceControlTickInMs() >= m_deadlineInMs )
    {
        // a waiter may have read it as timed out already: it stays that
        m_status = DEVICE_COMMAND_TIMED_OUT;
        m_error = "no confirmation within " + CORE::UInt32ToString( m_command.timeoutInMs ) + " ms";
        return false;
    }
    m_status = status;
    if ( DEVICE_COMMAND_CONFIRMED == status )
        m_confirmedBy = detail;
    else
        m_error = detail;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::Confirm( const CORE::CString& confirmedBy )
{GUCEF_TRACE;
    return End( DEVICE_COMMAND_CONFIRMED, confirmedBy );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::Fail( const CORE::CString& error )
{GUCEF_TRACE;
    return End( DEVICE_COMMAND_FAILED, error );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCommandHandle::TimeOutIfDue( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( DEVICE_COMMAND_PENDING != m_status || GetDeviceControlTickInMs() < m_deadlineInMs )
        return false;
    m_status = DEVICE_COMMAND_TIMED_OUT;
    m_error = "no confirmation within " + CORE::UInt32ToString( m_command.timeoutInMs ) + " ms";
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
