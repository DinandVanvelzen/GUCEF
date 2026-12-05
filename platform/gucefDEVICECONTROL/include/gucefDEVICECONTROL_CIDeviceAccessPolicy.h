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

#ifndef GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H
#define GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_CIDEVICE_H
#include "gucefDEVICECONTROL_CIDevice.h"
#define GUCEF_DEVICECONTROL_CIDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICE_H ? */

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

enum EDeviceAccessDecision
{
    DEVICE_ACCESS_ALLOW = 0 ,
    DEVICE_ACCESS_DENY      ,       /**< the caller may know it exists, and is told why not */
    DEVICE_ACCESS_HIDE              /**< answered as if it did not exist */
};

/*-------------------------------------------------------------------------*/

/** Decides what a caller may see and do. Asked from any thread: thread safe */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDeviceAccessPolicy
{
    public:

    virtual ~CIDeviceAccessPolicy() {}

    /** Whether the caller may see the device and read its state */
    virtual EDeviceAccessDecision AuthorizeQuery( const CDeviceCaller& caller ,
                                                  const CIDevice& device      ,
                                                  CORE::CString& reason       ) const = 0;

    /** Whether the caller may give the command to the capability; only asked for a device the caller may see */
    virtual EDeviceAccessDecision AuthorizeCommand( const CDeviceCaller& caller          ,
                                                    const CIDevice& device               ,
                                                    const CICapability& capability       ,
                                                    const CORE::CString& command         ,
                                                    CORE::CString& reason                ) const = 0;
};

typedef CORE::CTSharedPtr< CIDeviceAccessPolicy, MT::CMutex > CIDeviceAccessPolicyPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H ? */
