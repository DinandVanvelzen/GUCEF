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

#ifndef GUCEF_DEVICECONTROL_CDEVICE_H
#define GUCEF_DEVICECONTROL_CDEVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The device class backends register: they set what they know and add the capabilities */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDevice : public CIDevice
{
    public:

    static const CORE::CString ClassTypeName;

    explicit CDevice( const CDeviceInfo& info );

    virtual ~CDevice();

    virtual const CORE::CString& GetDeviceId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceInfo GetInfo( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceAvailability GetAvailability( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( TCapabilityVector& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CICapabilityPtr GetCapability( const CORE::CString& capabilityId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CICapabilityPtr GetCapabilityOfType( const CORE::CString& capabilityType ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Takes new information; the device id stays. True when something changed */
    bool SetInfo( const CDeviceInfo& info );

    /** Adds or replaces the capability with the same id */
    void SetCapability( const CICapabilityPtr& capability );

    bool RemoveCapability( const CORE::CString& capabilityId );

    UInt32 GetCapabilityCount( void ) const;

    private:

    CDevice( const CDevice& src );                  /**< not implemented */
    CDevice& operator=( const CDevice& src );       /**< not implemented */

    const CORE::CString m_deviceId;
    CDeviceInfo m_info;
    TCapabilityVector m_capabilities;
    mutable MT::CMutex m_lock;
};

typedef CORE::CTSharedPtr< CDevice, MT::CMutex > CDevicePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICE_H ? */
