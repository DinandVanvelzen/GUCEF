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

#ifndef GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#define GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CTGLOBALONREGISTRY_H
#include "gucefCORE_CTGlobalONRegistry.h"
#define GUCEF_CORE_CTGLOBALONREGISTRY_H
#endif /* GUCEF_CORE_CTGLOBALONREGISTRY_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H
#include "gucefDEVICECONTROL_CIDeviceEventListener.h"
#define GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H ? */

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
 *  Every device by its permanent id, whatever backend serves it. Backends register and unregister their devices;
 *  callers look them up and cannot tell which backend serves one. The devices of plugins go when the plugins are
 *  unregistered (CTGlobalONRegistry).
 *
 *  Also the place where listeners hear of the devices and their changes. Thread safe.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceRegistry : public CORE::CTGlobalONRegistry< CIDevice, MT::CMutex >
{
    public:

    typedef CORE::CTGlobalONRegistry< CIDevice, MT::CMutex > TBase;

    CDeviceRegistry( void );

    virtual ~CDeviceRegistry();

    CIDevicePtr GetDevice( const CORE::CString& deviceId ) const;

    void GetDevices( TDeviceVector& devices ) const;

    /** Finds the device that has the capability */
    bool FindCapability( const CORE::CString& capabilityId, CIDevicePtr& device, CICapabilityPtr& capability ) const;

    /** Registers the device and tells the listeners. False when a device with its id is registered already */
    bool RegisterDevice( const CIDevicePtr& device );

    /** Unregisters the device and tells the listeners. False when it is not registered */
    bool UnregisterDevice( const CORE::CString& deviceId );

    void AddListener( CIDeviceEventListener* listener );

    void RemoveListener( CIDeviceEventListener* listener );

    void NotifyDeviceChanged( const CIDevicePtr& device );

    void NotifyStateChanged( const CDeviceStateChange& change );

    void NotifyAvailabilityChanged( const CORE::CString& deviceId, const CORE::CString& capabilityId, const CDeviceAvailability& availability );

    void NotifyBackendStatusChanged( const CORE::CString& backendName, EDeviceBackendStatus status, const CORE::CString& detail );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDeviceRegistry( const CDeviceRegistry& src );              /**< not implemented */
    CDeviceRegistry& operator=( const CDeviceRegistry& src );   /**< not implemented */

    typedef std::vector< CIDeviceEventListener* > TListenerVector;

    TListenerVector GetListeners( void ) const;

    TListenerVector m_listeners;
    mutable MT::CMutex m_listenerLock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H ? */
