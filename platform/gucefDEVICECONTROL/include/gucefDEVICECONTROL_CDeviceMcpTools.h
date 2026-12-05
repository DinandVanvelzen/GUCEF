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

#ifndef GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H
#define GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPTOOLREGISTRY_H
#include "gucefCOM_CMcpToolRegistry.h"
#define GUCEF_COM_CMCPTOOLREGISTRY_H
#endif /* GUCEF_COM_CMCPTOOLREGISTRY_H ? */

#ifndef GUCEF_COM_CMCPPRINCIPAL_H
#include "gucefCOM_CMcpPrincipal.h"
#define GUCEF_COM_CMCPPRINCIPAL_H
#endif /* GUCEF_COM_CMCPPRINCIPAL_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEACCESS_H
#include "gucefDEVICECONTROL_CDeviceAccess.h"
#define GUCEF_DEVICECONTROL_CDEVICEACCESS_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEACCESS_H ? */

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

/** Who an MCP principal is for the device access policy */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDeviceCallerResolver
{
    public:

    virtual ~CIDeviceCallerResolver() {}

    virtual CDeviceCaller Resolve( const COM::CMcpPrincipal& principal ) const = 0;
};

typedef CORE::CTSharedPtr< CIDeviceCallerResolver, MT::CMutex > CIDeviceCallerResolverPtr;

/*-------------------------------------------------------------------------*/

/**
 *  The MCP tools over the device registry, for agents:
 *    devices_list    (read only)  the devices the caller may see, filtered by location, capability type or text
 *    device_get      (read only)  one device with the state of each capability
 *    device_command               a command for a capability or device; waits for the confirmation up to wait_ms
 *
 *  Every call goes through CDeviceAccess with the caller the resolver makes of the MCP principal. Without a resolver
 *  the caller is the principal's subject, with its scopes as roles.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceMcpTools
{
    public:

    static const char* ListToolName;        /**< "devices_list" */
    static const char* GetToolName;         /**< "device_get" */
    static const char* CommandToolName;     /**< "device_command" */

    static const UInt32 DefaultWaitInMs = 5000;
    static const UInt32 MaxWaitInMs = 30000;

    /** Registers the tools; false with the reason when one cannot be */
    static bool Register( COM::CMcpToolRegistry& registry                                   ,
                          CDeviceAccess& access                                             ,
                          const CIDeviceCallerResolverPtr& resolver                         ,
                          CORE::CString& error                                              );

    static void Unregister( COM::CMcpToolRegistry& registry );

    /** The caller for a principal without a resolver */
    static CDeviceCaller DefaultCaller( const COM::CMcpPrincipal& principal );

    private:

    CDeviceMcpTools( void );        /**< not implemented: static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H ? */
