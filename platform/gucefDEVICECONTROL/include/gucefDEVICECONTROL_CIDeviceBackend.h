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

#ifndef GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H
#define GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECOMMAND_H
#include "gucefDEVICECONTROL_CDeviceCommand.h"
#define GUCEF_DEVICECONTROL_CDEVICECOMMAND_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECOMMAND_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H
#include "gucefDEVICECONTROL_CDeviceBackendSettings.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H ? */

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

enum EDeviceBackendStatus
{
    DEVICE_BACKEND_STOPPED = 0 ,
    DEVICE_BACKEND_CONNECTING  ,    /**< connecting or reconnecting */
    DEVICE_BACKEND_CONNECTED   ,    /**< its devices are in the registry and in step */
    DEVICE_BACKEND_FAILED      ,    /**< it will not work without a change: refused credentials, bad settings */
    DEVICE_BACKEND_STALLED          /**< its thread stopped making progress, see CDeviceBackendWatchdog */
};

GUCEF_DEVICECONTROL_EXPORT_CPP const char* DeviceBackendStatusToString( EDeviceBackendStatus status );

/*-------------------------------------------------------------------------*/

/**
 *  A connection to something that has devices: it finds them, registers them in the device registry, keeps them in
 *  step and carries out their commands. Each backend runs on its own thread (CDeviceBackendBase).
 *  Made by the backend factory of CDeviceControlGlobal by type name; a plugin adds its type when it loads.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDeviceBackend : public CIDeviceCommandSink
{
    public:

    virtual ~CIDeviceBackend() {}

    /** The type name of the backend, as registered with the factory */
    virtual CORE::CString GetType( void ) const = 0;

    /** The instance name of the settings */
    virtual CORE::CString GetName( void ) const = 0;

    /** Takes the settings before Start(); false with the reason when they are not usable */
    virtual bool Configure( const CDeviceBackendSettings& settings, CORE::CString& error ) = 0;

    virtual bool Start( CORE::CString& error ) = 0;

    /** Stops the thread and takes the devices of the backend out of the registry */
    virtual void Stop( void ) = 0;

    virtual EDeviceBackendStatus GetStatus( void ) const = 0;

    /** What the status means now: the last error, the server, ... */
    virtual CORE::CString GetStatusDetail( void ) const = 0;

    /** When the thread of the backend last made progress (GetDeviceControlTickInMs()); 0 when not running */
    virtual UInt64 GetHeartbeatInMs( void ) const = 0;

    /** The watchdog found the thread stuck (true) or moving again (false). Called on the thread of the watchdog */
    virtual void OnWatchdogVerdict( bool stalled ) = 0;
};

typedef CORE::CTAbstractFactory< CORE::CString, CIDeviceBackend, MT::CMutex >   CDeviceBackendFactory;
typedef CDeviceBackendFactory::TProductPtr                                      CIDeviceBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H ? */
