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

#ifndef GUCEF_DEVICECONTROL_CDEVICECOMMAND_H
#define GUCEF_DEVICECONTROL_CDEVICECOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_DEVICECONTROL_DEVICETYPES_H
#include "gucefDEVICECONTROL_DeviceTypes.h"
#define GUCEF_DEVICECONTROL_DEVICETYPES_H
#endif /* GUCEF_DEVICECONTROL_DEVICETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EDeviceCommandStatus
{
    DEVICE_COMMAND_PENDING = 0 ,    /**< sent or about to be; see CDeviceCommandHandle::IsAccepted() */
    DEVICE_COMMAND_CONFIRMED   ,    /**< the device did it: its state shows it, or the backend reported it done */
    DEVICE_COMMAND_FAILED      ,    /**< refused or not possible; GetError() says why */
    DEVICE_COMMAND_TIMED_OUT        /**< no confirmation in time: it may or may not have happened */
};

GUCEF_DEVICECONTROL_EXPORT_CPP const char* DeviceCommandStatusToString( EDeviceCommandStatus status );

/*-------------------------------------------------------------------------*/

/**
 *  One command for one capability. The command names and parameter names are those of the Home Assistant services of
 *  the capability type: "turn_on" with "brightness_pct" for a light, "volume_set" with "volume_level" for a media player.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceCommand
{
    public:

    static const UInt32 DefaultTimeoutInMs = 10000;

    CORE::CString commandId;                /**< unique in the process, set by the capability */
    CORE::CString deviceId;
    CORE::CString capabilityId;
    CORE::CString capabilityType;
    CORE::CString backendCapabilityId;      /**< what the backend calls the capability, its entity id for example */
    CORE::CString command;
    CORE::CDataNode params;                 /**< an object node; scalar parameters are attributes */
    CDeviceCaller caller;
    UInt32 timeoutInMs;                     /**< from the moment it is issued until it must be confirmed */

    CDeviceCommand( void );

    /** A new process wide unique command id */
    static CORE::CString NewCommandId( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  The progress of a command, shared by who issued it and the backend that carries it out. Thread safe.
 *  A command ends once: the first of Confirm(), Fail() and TimeOut() wins.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceCommandHandle
{
    public:

    explicit CDeviceCommandHandle( const CDeviceCommand& command );

    const CDeviceCommand& GetCommand( void ) const;

    /** The status; a pending command past its deadline reads as timed out */
    EDeviceCommandStatus GetStatus( void ) const;

    bool IsDone( void ) const;

    /** Whether the backend took the command on: sent and not refused */
    bool IsAccepted( void ) const;

    CORE::CString GetError( void ) const;

    /** How it was confirmed: "state" (the state of the device shows it) or "backend" (the backend reported it done) */
    CORE::CString GetConfirmedBy( void ) const;

    /** The backend's id of the change the command made, to tell its state changes apart */
    CORE::CString GetBackendContextId( void ) const;

    /** Blocks until the command ended or 'waitInMs' passed; returns the status then */
    EDeviceCommandStatus Wait( UInt32 waitInMs ) const;

    /** { "commandId", "status", "accepted", "error", "confirmedBy", "command", "capabilityId" } */
    void ToDataNode( CORE::CDataNode& node ) const;

    // For the backend and the capability

    void SetAccepted( const CORE::CString& backendContextId );

    bool Confirm( const CORE::CString& confirmedBy );

    bool Fail( const CORE::CString& error );

    /** Ends a pending command past its deadline as timed out; true when it did */
    bool TimeOutIfDue( void );

    private:

    CDeviceCommandHandle( const CDeviceCommandHandle& src );                /**< not implemented */
    CDeviceCommandHandle& operator=( const CDeviceCommandHandle& src );     /**< not implemented */

    bool End( EDeviceCommandStatus status, const CORE::CString& detail );

    CDeviceCommand m_command;
    UInt64 m_deadlineInMs;
    EDeviceCommandStatus m_status;
    bool m_accepted;
    CORE::CString m_error;
    CORE::CString m_confirmedBy;
    CORE::CString m_backendContextId;
    MT::CMutex m_lock;
};

typedef CORE::CTSharedPtr< CDeviceCommandHandle, MT::CMutex > CDeviceCommandHandlePtr;

/*-------------------------------------------------------------------------*/

/** Where a capability sends its commands: the backend that serves it */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDeviceCommandSink
{
    public:

    virtual ~CIDeviceCommandSink() {}

    /**
     *  Takes the command on to carry it out on the thread of the backend. Called from any thread.
     *  A command it cannot take is failed on the handle with the reason.
     */
    virtual void SubmitCommand( const CDeviceCommandHandlePtr& command ) = 0;
};

/** The monotonic clock of the module, in milliseconds */
GUCEF_DEVICECONTROL_EXPORT_CPP UInt64 GetDeviceControlTickInMs( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICECOMMAND_H ? */
