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

#ifndef GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H
#define GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_CIDEVICE_H
#include "gucefDEVICECONTROL_CIDevice.h"
#define GUCEF_DEVICECONTROL_CIDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICE_H ? */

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

/** A change of the state of a capability, with who or what caused it */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceStateChange
{
    public:

    CORE::CString deviceId;
    CORE::CString capabilityId;
    CORE::CString capabilityType;
    CORE::CDataNode oldState;
    CORE::CDataNode newState;
    CDeviceStateCause cause;
    CORE::CDateTime changedAt;              /**< UTC */

    CDeviceStateChange( void );

    void ToDataNode( CORE::CDataNode& node ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  Told about devices coming and going and their changes. Called on the thread of the backend concerned, or of the
 *  watchdog, so an implementation is thread safe and returns quickly. Add and remove through CDeviceRegistry.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDeviceEventListener
{
    public:

    virtual ~CIDeviceEventListener() {}

    virtual void OnDeviceRegistered( const CIDevicePtr& device ) {}

    virtual void OnDeviceUnregistered( const CORE::CString& deviceId ) {}

    /** Its information or its set of capabilities changed */
    virtual void OnDeviceChanged( const CIDevicePtr& device ) {}

    virtual void OnStateChanged( const CDeviceStateChange& change ) {}

    virtual void OnAvailabilityChanged( const CORE::CString& deviceId      ,
                                        const CORE::CString& capabilityId  ,
                                        const CDeviceAvailability& availability ) {}

    virtual void OnBackendStatusChanged( const CORE::CString& backendName ,
                                         EDeviceBackendStatus status      ,
                                         const CORE::CString& detail      ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIDEVICEEVENTLISTENER_H ? */
