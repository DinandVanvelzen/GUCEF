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

#ifndef GUCEF_DEVICECONTROL_CDEVICEACCESS_H
#define GUCEF_DEVICECONTROL_CDEVICEACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#include "gucefDEVICECONTROL_CDeviceRegistry.h"
#define GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEREGISTRY_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H
#include "gucefDEVICECONTROL_CIDeviceAccessPolicy.h"
#define GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H ? */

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
 *  The way in for callers from outside the application (agents, MCP clients, wall panels): every query and command
 *  is checked against the access policy for who is asking. Thread safe.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceAccess
{
    public:

    explicit CDeviceAccess( CDeviceRegistry& registry );

    virtual ~CDeviceAccess();

    /** Empty: nothing is visible and every command is refused */
    void SetPolicy( const CIDeviceAccessPolicyPtr& policy );

    CIDeviceAccessPolicyPtr GetPolicy( void ) const;

    /** The devices the caller may see */
    void ListDevices( const CDeviceCaller& caller, TDeviceVector& devices ) const;

    /** The device by its id, when the caller may see it; false with the reason otherwise */
    bool GetDevice( const CDeviceCaller& caller, const CORE::CString& deviceId, CIDevicePtr& device, CORE::CString& error ) const;

    /**
     *  Finds what a command is for: a capability id, or a device id of which the capability that takes the command is
     *  meant (the primary one first). False with the reason when the caller may not see it or nothing fits.
     */
    bool ResolveTarget( const CDeviceCaller& caller        ,
                        const CORE::CString& targetId      ,
                        const CORE::CString& command       ,
                        CIDevicePtr& device                ,
                        CICapabilityPtr& capability        ,
                        CORE::CString& error               ) const;

    /**
     *  Checks and issues a command. Empty with the reason when the target is not found or the caller may not;
     *  otherwise the handle, which may have failed at once (the capability's own checks).
     */
    CDeviceCommandHandlePtr Execute( const CDeviceCaller& caller        ,
                                     const CORE::CString& targetId      ,
                                     const CORE::CString& command       ,
                                     const CORE::CDataNode& params      ,
                                     UInt32 timeoutInMs                 ,
                                     CORE::CString& error               );

    private:

    CDeviceAccess( const CDeviceAccess& src );              /**< not implemented */
    CDeviceAccess& operator=( const CDeviceAccess& src );   /**< not implemented */

    EDeviceAccessDecision AuthorizeQuery( const CDeviceCaller& caller, const CIDevice& device, CORE::CString& reason ) const;

    CDeviceRegistry& m_registry;
    CIDeviceAccessPolicyPtr m_policy;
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

#endif /* GUCEF_DEVICECONTROL_CDEVICEACCESS_H ? */
