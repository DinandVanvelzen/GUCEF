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

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#include "gucefDEVICECONTROL_CDeviceRegistry.h"
#define GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEACCESS_H
#include "gucefDEVICECONTROL_CDeviceAccess.h"
#define GUCEF_DEVICECONTROL_CDEVICEACCESS_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEACCESS_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H
#include "gucefDEVICECONTROL_CDeviceBackendWatchdog.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H ? */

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

class CDeviceControlPluginManager;

/**
 *  The global systems of gucefDEVICECONTROL: the device registry, the backend factory, the plugin manager, the
 *  checked access for outside callers, the configured backend instances and the watchdog that guards them.
 *
 *  Configuration (LoadConfig()):
 *
 *    <DeviceControl stallTimeInMs="10000">
 *        <DeviceBackend type="homeassistant" name="home" settingsVersion="1"> <Settings ... /> </DeviceBackend>
 *        <DeviceAccessPolicy> <Rule ... /> </DeviceAccessPolicy>
 *    </DeviceControl>
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceControlGlobal
{
    public:

    static const CORE::CString ConfigNodeName;     /**< "DeviceControl" */

    static CDeviceControlGlobal* Instance( void );

    CDeviceRegistry& GetDeviceRegistry( void );

    CDeviceBackendFactory& GetBackendFactory( void );

    CDeviceControlPluginManager& GetPluginManager( void );

    CDeviceAccess& GetDeviceAccess( void );

    CDeviceBackendWatchdog& GetWatchdog( void );

    /**
     *  Makes the backend of the settings, configures it and, when enabled, starts it and has the watchdog watch it.
     *  False with the reason when its type is not registered (its plugin is not loaded), the name is taken or invalid,
     *  or the backend refuses the settings.
     */
    bool AddBackend( const CDeviceBackendSettings& settings, CORE::CString& error );

    /** Stops the backend, which takes its devices out of the registry, and forgets it */
    bool RemoveBackend( const CORE::CString& name );

    /** RemoveBackend() for every backend of the type */
    void RemoveBackendsOfType( const CORE::CString& backendType );

    void RemoveAllBackends( void );

    CIDeviceBackendPtr GetBackend( const CORE::CString& name ) const;

    void GetBackendNames( CORE::CString::StringVector& names ) const;

    /**
     *  Takes the DeviceControl node: the watchdog setting, the access policy (a CConfigurableDeviceAccessPolicy) and the
     *  backends, which are added. False with the reasons when a part could not be taken; the rest is taken.
     */
    bool LoadConfig( const CORE::CDataNode& config, CORE::CString& error );

    private:
    friend class CModule;

    static void Deinstance( void );

    CDeviceControlGlobal( void );
    ~CDeviceControlGlobal();
    CDeviceControlGlobal( const CDeviceControlGlobal& src );               /**< not implemented */
    CDeviceControlGlobal& operator=( const CDeviceControlGlobal& src );    /**< not implemented */

    typedef std::map< CORE::CString, CIDeviceBackendPtr > TBackendMap;

    CDeviceRegistry* m_registry;
    CDeviceBackendFactory* m_backendFactory;
    CDeviceControlPluginManager* m_pluginManager;
    CDeviceAccess* m_access;
    CDeviceBackendWatchdog* m_watchdog;
    TBackendMap m_backends;
    mutable MT::CMutex m_backendLock;

    static MT::CMutex g_dataLock;
    static CDeviceControlGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */
