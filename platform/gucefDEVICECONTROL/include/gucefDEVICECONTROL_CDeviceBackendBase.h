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

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>

#include <map>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICE_H
#include "gucefDEVICECONTROL_CDevice.h"
#define GUCEF_DEVICECONTROL_CDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICE_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#include "gucefDEVICECONTROL_CDeviceRegistry.h"
#define GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H
#include "gucefDEVICECONTROL_CIDeviceBackend.h"
#define GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The base of the backends: its own thread with its own pulse generator, a queue for the commands that arrive from
 *  other threads, a heartbeat for the watchdog and the bookkeeping of the devices it registered.
 *
 *  The derived class makes its connection objects in OnBackendThreadStart() on the pulse generator of
 *  GetPulseGenerator(), so that all of its events come on the thread of the backend, and tears them down in
 *  OnBackendThreadStop(). Commands arrive in OnCommand() on that thread. The device helpers below are for that thread.
 *  A derived class calls Stop() in its destructor.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceBackendBase : public CIDeviceBackend ,
                                                         public MT::CActiveObject
{
    public:

    static const UInt32 HousekeepingIntervalInMs = 100;

    CDeviceBackendBase( void );

    virtual ~CDeviceBackendBase();

    // CIDeviceBackend

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Configure( const CDeviceBackendSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Start( CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Stop( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EDeviceBackendStatus GetStatus( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetStatusDetail( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetHeartbeatInMs( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnWatchdogVerdict( bool stalled ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SubmitCommand( const CDeviceCommandHandlePtr& command ) GUCEF_VIRTUAL_OVERRIDE;

    /** The ids of the devices it registered */
    void GetDeviceIds( CORE::CString::StringVector& deviceIds ) const;

    /** For the CILockable side of the thread: the backend does not take part in object locking */
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** Checks and takes the type specific settings; called by Configure() */
    virtual bool OnConfigure( const CDeviceBackendSettings& settings, CORE::CString& error ) = 0;

    /** On the backend thread: make the connection objects. False ends the thread */
    virtual bool OnBackendThreadStart( void ) = 0;

    /** On the backend thread: tear the connection objects down */
    virtual void OnBackendThreadStop( void ) = 0;

    /** On the backend thread: carry the command out. Accept it through the capability, or fail it on the handle */
    virtual void OnCommand( const CDeviceCommandHandlePtr& command ) = 0;

    /** On the backend thread, every HousekeepingIntervalInMs */
    virtual void OnHousekeeping( void );

    /**
     *  On the backend thread, once it moves again after the watchdog found it stalled: the devices were marked
     *  unavailable then and are to be given their availability again. Does nothing here
     */
    virtual void OnRecoveredFromStall( void );

    const CDeviceBackendSettings& GetSettings( void ) const;

    CORE::PulseGeneratorPtr GetPulseGenerator( void ) const;

    /** Tells the listeners when it changed. "Connected" while the watchdog sees a stall leaves it stalled */
    void SetStatus( EDeviceBackendStatus status, const CORE::CString& detail );

    /** The permanent device id for the backend's own permanent id of a device: "<name>:<id>" */
    CORE::CString MakeDeviceId( const CORE::CString& backendDeviceId ) const;

    /** Registers the device and connects its capabilities to this backend. False when its id is taken */
    bool RegisterDevice( const CDevicePtr& device );

    /** Takes the device out of the registry, failing its pending commands */
    bool UnregisterDevice( const CORE::CString& deviceId );

    void UnregisterAllDevices( void );

    CDevicePtr GetOwnDevice( const CORE::CString& deviceId ) const;

    /** Adds or replaces a capability of a registered device and tells the listeners */
    void SetDeviceCapability( const CDevicePtr& device, const CICapabilityPtr& capability );

    /** Removes a capability of a registered device and tells the listeners */
    void RemoveDeviceCapability( const CDevicePtr& device, const CORE::CString& capabilityId );

    /** Takes new information for a registered device and tells the listeners when it changed */
    void UpdateDeviceInfo( const CDevicePtr& device, const CDeviceInfo& info );

    /** Sets the availability of one capability and tells the listeners when it changed */
    void SetCapabilityAvailability( const CICapabilityPtr& capability, const CDeviceAvailability& availability );

    /** Sets the availability of every capability of every device of the backend */
    void SetAllAvailability( const CDeviceAvailability& availability );

    /** Fails the pending commands of every device of the backend */
    void FailAllPendingCommands( const CORE::CString& reason );

    void NotifyStateChanged( const CDeviceStateChange& change );

    /** The backend side of a capability made by this module */
    static CIBackendCapability* ToBackendCapability( const CICapabilityPtr& capability );

    private:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnThreadEnding( void* taskdata, bool willBeForced ) GUCEF_VIRTUAL_OVERRIDE;

    void Beat( void );
    void ProcessCommandQueue( void );
    void Housekeeping( void );

    typedef std::deque< CDeviceCommandHandlePtr > TCommandQueue;
    typedef std::map< CORE::CString, CDevicePtr > TDeviceMap;

    CDeviceBackendSettings m_settings;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    EDeviceBackendStatus m_status;
    CORE::CString m_statusDetail;
    bool m_stalled;
    bool m_recovered;
    UInt64 m_heartbeatInMs;
    UInt64 m_lastHousekeepingInMs;
    TCommandQueue m_commands;
    TDeviceMap m_devices;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H ? */
